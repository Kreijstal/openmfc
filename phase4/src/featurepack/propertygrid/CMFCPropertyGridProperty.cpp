// CMFCPropertyGridProperty — OpenMFC implementation.

#define OPENMFC_APPCORE_IMPL

#include "detail/CtrlcoreSupport.h"
#include "detail/MfccoreSupport.h"
#include "CMFCPropertyGridMembers.h"

#include <algorithm>
#include <cstdlib>
#include <cwchar>
#include <new>

using namespace openmfc::detail::propertygrid;

extern "C" void MS_ABI impl__Draw3dRect_CDC__QEAAXPEBUtagRECT__KK_Z(
    CDC* pThis, const RECT* lpRect, unsigned long clrTopLeft, unsigned long clrBottomRight);
extern "C" void* MS_ABI impl___0CMFCMaskedEdit__QEAA_XZ(void* pThis);
extern "C" void MS_ABI impl__EnableMask_CMFCMaskedEdit__QEAAXPEB_W0_W0_Z(
    void* pThis, const wchar_t* lpszMask, const wchar_t* lpszInputTemplate, wchar_t chMaskInputTemplate, const wchar_t* lpszValid);
extern "C" void MS_ABI impl__SetValidChars_CMFCMaskedEdit__QEAAXPEB_W_Z(void* pThis, const wchar_t* lpszValid);
extern "C" void* MS_ABI impl___0CMFCSpinButtonCtrl__QEAA_XZ(void* pThis);

// Functions of this class that the definitions above them use.
extern "C" void MS_ABI impl__Init_CMFCPropertyGridProperty__IEAAXXZ(CMFCPropertyGridProperty* pThis);
extern "C" void MS_ABI impl__SetFlags_CMFCPropertyGridProperty__IEAAXXZ(CMFCPropertyGridProperty* pThis);
extern "C" void MS_ABI impl__OnDestroyWindow_CMFCPropertyGridProperty__MEAAXXZ(CMFCPropertyGridProperty* pThis);

// Functions of the color and file properties.
void DestroyGridColorMembers(CMFCPropertyGridProperty* prop);
void CloseGridColorPopup(CMFCPropertyGridProperty* prop);
void DestroyGridFileMembers(CMFCPropertyGridProperty* prop);

namespace {
constexpr int TextMargin = 4;
constexpr int EditorId = 3;          // AFX_PROPLIST_ID_INPLACE
constexpr int ComboListHeight = 400;

// CMFCMaskedEdit as the public header declares it.
struct MaskedEditMembers {
    alignas(8) unsigned char window[sizeof(CEdit)];
    CString m_str, m_strMask, m_strInputTemplate;
    wchar_t m_chMaskInputTemplate;
    CString m_strValid;
    BOOL m_bGetMaskedCharsOnly, m_bSetMaskedCharsOnly, m_bSelectByGroup;
    BOOL m_bMaskKeyInProgress, m_bPasteProcessing, m_bSetTextProcessing;
};
static_assert(sizeof(CEdit) == 232 && sizeof(MaskedEditMembers) == 296);
constexpr size_t SpinButtonSize = 256;

void Assign(COleVariant& target, const VARIANT& source) {
    AssignPropertyGridVariant(target, source);
}

// The color, font and file properties still keep some state in a table beside the objects.
// They find there what the members of this class say.
void ShowToDerivedClasses(const CMFCPropertyGridProperty* property) {
    auto* state = FindMutablePropertyGridPropertyState(property);
    if (!state || state->kind == PropertyGridKind::Value) return;
    const auto& me = Of(property);
    state->owner = me.m_pWndList;
    state->row = me.m_Rect;
    state->button = me.m_rectButton;
    state->buttonDown = me.m_bButtonIsDown != FALSE;
    if (state->edit.get() != me.m_pWndInPlace) {
        state->edit.release();
        state->edit.reset(me.m_pWndInPlace);
    }
}

// Their constructors do not set the flags of the button either.
void TakeButtonOfDerivedClass(CMFCPropertyGridProperty* property) {
    const auto* state = FindPropertyGridPropertyState(property);
    auto& me = Of(property);
    if (!state || (me.m_dwFlags & (HasList | HasButton))) return;
    switch (state->kind) {
    case PropertyGridKind::Color: me.m_dwFlags |= HasList; break;
    case PropertyGridKind::Font: me.m_bAllowEdit = FALSE; me.m_dwFlags |= HasButton; break;
    case PropertyGridKind::File: me.m_dwFlags |= HasButton; break;
    default: break;
    }
}

bool IsColor(const CMFCPropertyGridProperty* property) {
    const auto* state = FindPropertyGridPropertyState(property);
    return state && state->kind == PropertyGridKind::Color;
}

// The color property leaves its editor to this class. It takes hexadecimal numbers and the
// names that the property itself shows.
LRESULT CALLBACK ColorEditProc(HWND window, UINT message, WPARAM wParam, LPARAM lParam, UINT_PTR id, DWORD_PTR data) {
    const wchar_t* digits = L"0123456789ABCDEFabcdef";
    if (message == WM_NCDESTROY) {
        ::RemoveWindowSubclass(window, ColorEditProc, id);
    } else if (message == WM_CHAR && wParam >= L' ') {
        if (!std::wcschr(digits, static_cast<wchar_t>(wParam))) return 0;
    } else if (message == WM_SETTEXT && lParam) {
        const auto* text = reinterpret_cast<const wchar_t*>(lParam);
        if (text[std::wcsspn(text, digits)] &&
            reinterpret_cast<CMFCPropertyGridProperty*>(data)->FormatProperty().Compare(text) != 0) return FALSE;
    }
    return ::DefSubclassProc(window, message, wParam, lParam);
}

CString WindowText(CWnd* window) {
    CString text;
    if (!window || !::IsWindow(window->m_hWnd)) return text;
    const int length = ::GetWindowTextLengthW(window->m_hWnd);
    ::GetWindowTextW(window->m_hWnd, text.GetBuffer(length + 1), length + 1);
    text.ReleaseBuffer();    // a masked edit reports more characters than it copies
    return text;
}

// Windows still uses the list after it has told that the focus is gone. A list that is closed
// by this notification is destroyed when the message is over; Microsoft's library crashes here.
thread_local CWnd* losingFocus;
thread_local bool closeAfterFocus;

LRESULT CALLBACK ComboProc(HWND window, UINT message, WPARAM wParam, LPARAM lParam, UINT_PTR id, DWORD_PTR data) {
    if (message == WM_NCDESTROY) ::RemoveWindowSubclass(window, ComboProc, id);
    if (message != WM_KILLFOCUS || losingFocus) return ::DefSubclassProc(window, message, wParam, lParam);
    auto* combo = reinterpret_cast<CWnd*>(data);
    losingFocus = combo;
    closeAfterFocus = false;
    const LRESULT result = ::DefSubclassProc(window, message, wParam, lParam);
    losingFocus = nullptr;
    if (closeAfterFocus) {
        combo->DestroyWindow();
        delete combo;
    }
    return result;
}

// Messages of the closing window find the property without an editor.
template<class Window> void Close(Window*& window) {
    Window* closing = window;
    window = nullptr;
    if (!closing) return;
    if (closing == losingFocus) {
        closeAfterFocus = true;
        closing->ShowWindow(SW_HIDE);
        return;
    }
    closing->DestroyWindow();
    delete closing;
}

void DrawLabel(CDC* dc, const wchar_t* text, CRect rect, UINT format) {
    ::DrawTextW(dc->GetSafeHdc(), text, -1, rect, format);
}

int TextWidth(CDC* dc, const CString& text) {
    CRect size(0, 0, 0, 0);
    ::DrawTextW(dc->GetSafeHdc(), text, -1, size, DT_SINGLELINE | DT_NOPREFIX | DT_CALCRECT);
    return size.Width();
}

bool HasOptions(const PropertyMembers& me) {
    return me.m_lstOptions.GetCount() != 0;
}

// Shows another option in the editor and takes it as the value.
BOOL SetEditorText(CMFCPropertyGridProperty* property, const CString& text) {
    ::SetWindowTextW(Of(property).m_pWndInPlace->m_hWnd, text);
    property->OnUpdateValue();
    return TRUE;
}

// The option after or before the one in the editor. An own text has no neighbours.
BOOL SelectNextOption(CMFCPropertyGridProperty* property, BOOL forward) {
    auto& me = Of(property);
    const int count = static_cast<int>(me.m_lstOptions.GetCount());
    if (!me.m_pWndCombo || !me.m_pWndInPlace || !count) return FALSE;
    const CString current = WindowText(me.m_pWndInPlace);
    int index = 0;
    while (index < count && current.Compare(property->GetOption(index)) != 0) ++index;
    if (index == count) return FALSE;
    index = (index + (forward ? 1 : count - 1)) % count;
    return SetEditorText(property, CString(property->GetOption(index)));
}

// The next option that starts with the character, without the current one.
void SelectOptionByCharacter(CMFCPropertyGridProperty* property, UINT character) {
    auto& me = Of(property);
    const int count = me.m_pWndInPlace ? static_cast<int>(me.m_lstOptions.GetCount()) : 0;
    const CString current = WindowText(me.m_pWndInPlace);
    int start = 0;
    while (start < count && current.Compare(property->GetOption(start)) != 0) ++start;
    for (int step = 1; step <= count; ++step) {
        const int index = (start + step) % count;
        const CString option(property->GetOption(index));
        if (index == start || option.IsEmpty()) continue;
        if (towupper(option.GetString()[0]) == towupper(static_cast<wchar_t>(character))) {
            SetEditorText(property, option);
            return;
        }
    }
}

// The next element of a list as the user typed it. Removes it from the text.
CString TakeElement(CString& text, wchar_t delimiter) {
    const std::wstring all(text.GetString());
    const auto end = all.find(delimiter);
    CString element(all.substr(0, end).c_str());
    text = end == std::wstring::npos ? L"" : all.substr(end + 1).c_str();
    element.TrimLeft();
    element.TrimRight();
    return element;
}

void MarkParents(const PropertyMembers& me) {
    for (auto* parent = me.m_pParent; parent && Of(parent).m_bIsValueList; parent = Of(parent).m_pParent)
        Of(parent).m_bIsModified = TRUE;
}
} // namespace

// The base constructor and destructor of the class in include/openmfc handle members that
// lie elsewhere. These two functions put the real members in their place.
static void ConstructMembers(CMFCPropertyGridProperty* property, CString& name, COleVariant& value, CString& description) {
    name.~CString();
    value.Clear();
    description.~CString();
    auto& me = Of(property);
    std::memset(reinterpret_cast<unsigned char*>(&me) + sizeof(me.table), 0, sizeof(me) - sizeof(me.table));
    new (&me.m_varValue) COleVariant;
    new (&me.m_varValueOrig) COleVariant;
    for (CString* text : {&me.m_strName, &me.m_strDescr, &me.m_strEditMask, &me.m_strEditTempl, &me.m_strValidChars})
        new (text) CString;
    new (&me.m_lstOptions) CStringList;
    new (&me.m_lstSubItems) PropertyList;
}

static void DestroyMembers(CMFCPropertyGridProperty* property, CString& name, COleVariant& value, CString& description) {
    auto& me = Of(property);
    me.m_lstSubItems.~PropertyList();
    me.m_lstOptions.~CStringList();
    for (CString* text : {&me.m_strValidChars, &me.m_strEditTempl, &me.m_strEditMask, &me.m_strDescr, &me.m_strName})
        text->~CString();
    me.m_varValueOrig.Clear();
    me.m_varValue.Clear();
    new (&name) CString;
    new (&value) COleVariant;
    new (&description) CString;
}

CMFCPropertyGridProperty::CMFCPropertyGridProperty(const CString& strName, const COleVariant& varValue,
                                                   const wchar_t* lpszDescr, DWORD_PTR dwData,
                                                   const wchar_t* lpszEditMask, const wchar_t* lpszEditTemplate,
                                                   const wchar_t* lpszValidChars) {
    ConstructMembers(this, m_strName, m_varValue, m_strDescr);
    auto& me = Of(this);
    Assign(me.m_varValue, varValue);
    Assign(me.m_varValueOrig, varValue);
    me.m_strName = strName;
    me.m_strDescr = lpszDescr ? lpszDescr : L"";
    me.m_strEditMask = lpszEditMask ? lpszEditMask : L"";
    me.m_strEditTempl = lpszEditTemplate ? lpszEditTemplate : L"";
    me.m_strValidChars = lpszValidChars ? lpszValidChars : L"";
    impl__Init_CMFCPropertyGridProperty__IEAAXXZ(this);
    me.m_dwData = dwData;
    impl__SetFlags_CMFCPropertyGridProperty__IEAAXXZ(this);
}

CMFCPropertyGridProperty::CMFCPropertyGridProperty(const CString& strName, DWORD_PTR dwData, int bIsValueList) {
    ConstructMembers(this, m_strName, m_varValue, m_strDescr);
    auto& me = Of(this);
    me.m_strName = strName;
    impl__Init_CMFCPropertyGridProperty__IEAAXXZ(this);
    me.m_dwData = dwData;
    me.m_bGroup = TRUE;
    me.m_bIsValueList = bIsValueList;
    me.m_bExpanded = !bIsValueList;
}

CMFCPropertyGridProperty::~CMFCPropertyGridProperty() {
    auto& me = Of(this);
    if (const auto* state = FindPropertyGridPropertyState(this)) {
        const auto kind = state->kind;
        if (kind == PropertyGridKind::Color) DestroyGridColorMembers(this);
        if (kind == PropertyGridKind::File) DestroyGridFileMembers(this);
    }
    if (me.m_pWndList) {
        auto& list = Of(me.m_pWndList);
        if (list.m_pSel == this) list.m_pSel = nullptr;
        if (list.m_pAccProp == this) list.m_pAccProp = nullptr;
        const auto terminal = list.m_lstTerminalProps.Find(this);
        if (terminal != nullptr) list.m_lstTerminalProps.RemoveAt(terminal);
    }
    me.m_bInPlaceEdit = FALSE;
    impl__OnDestroyWindow_CMFCPropertyGridProperty__MEAAXXZ(this);
    while (!me.m_lstSubItems.IsEmpty()) delete me.m_lstSubItems.RemoveHead();
    if (auto* state = FindMutablePropertyGridPropertyState(this)) {
        state->edit.release();
        RemovePropertyGridPropertyReferences(this);
    }
    DestroyMembers(this, m_strName, m_varValue, m_strDescr);
}

// Symbol: ??0CMFCPropertyGridProperty@@QEAA@AEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@AEBVCOleVariant@@PEB_W_K222@Z
extern "C" void* MS_ABI impl___0CMFCPropertyGridProperty__QEAA_AEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__AEBVCOleVariant__PEB_W_K222_Z(
    CMFCPropertyGridProperty* pThis, const CString* strName, const COleVariant* varValue,
    const wchar_t* lpszDescr, DWORD_PTR dwData, const wchar_t* lpszEditMask,
    const wchar_t* lpszEditTemplate, const wchar_t* lpszValidChars) {
    return new (pThis) CMFCPropertyGridProperty(*strName, *varValue, lpszDescr, dwData,
                                                lpszEditMask, lpszEditTemplate, lpszValidChars);
}

// Symbol: ??0CMFCPropertyGridProperty@@QEAA@AEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@_KH@Z
extern "C" void* MS_ABI impl___0CMFCPropertyGridProperty__QEAA_AEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___KH_Z(
    CMFCPropertyGridProperty* pThis, const CString* strName, DWORD_PTR dwData, int bIsValueList) {
    return new (pThis) CMFCPropertyGridProperty(*strName, dwData, bIsValueList);
}

// Symbol: ?Init@CMFCPropertyGridProperty@@IEAAXXZ
extern "C" void MS_ABI impl__Init_CMFCPropertyGridProperty__IEAAXXZ(CMFCPropertyGridProperty* pThis) {
    auto& me = Of(pThis);
    me.m_dwData = 0;
    me.m_dwFlags = 0;
    me.m_Rect.SetRectEmpty();
    me.m_rectButton.SetRectEmpty();
    me.m_bButtonIsDown = me.m_bButtonIsFocused = me.m_bInPlaceEdit = FALSE;
    me.m_bGroup = me.m_bIsValueList = FALSE;
    me.m_bExpanded = me.m_bEnabled = me.m_bAllowEdit = me.m_bIsVisible = TRUE;
    me.m_bNameIsTruncated = me.m_bValueIsTruncated = me.m_bIsModified = FALSE;
    me.m_nMinValue = me.m_nMaxValue = 0;
    me.m_pWndInPlace = nullptr;
    me.m_pWndCombo = nullptr;
    me.m_pWndSpin = nullptr;
    me.m_pWndList = nullptr;
    me.m_pParent = nullptr;
}

// Symbol: ?SetFlags@CMFCPropertyGridProperty@@IEAAXXZ
extern "C" void MS_ABI impl__SetFlags_CMFCPropertyGridProperty__IEAAXXZ(CMFCPropertyGridProperty* pThis) {
    auto& me = Of(pThis);
    me.m_dwFlags = 0;
    if (me.m_varValue.vt == VT_BOOL) {
        me.m_dwFlags = HasList;
        me.m_bAllowEdit = FALSE;
    }
}

// Tree

int CMFCPropertyGridProperty::AddSubItem(CMFCPropertyGridProperty* pProp) {
    if (!pProp || pProp == this) return FALSE;
    auto& me = Of(this);
    Of(pProp).m_pParent = this;
    pProp->SetOwnerList(me.m_pWndList);
    me.m_lstSubItems.AddTail(pProp);
    return TRUE;
}

// Symbol: ?AddSubItem@CMFCPropertyGridProperty@@QEAAHPEAV1@@Z
extern "C" int MS_ABI impl__AddSubItem_CMFCPropertyGridProperty__QEAAHPEAV1__Z(
    CMFCPropertyGridProperty* pThis, CMFCPropertyGridProperty* pProp) {
    return pThis->AddSubItem(pProp);
}

BOOL CMFCPropertyGridProperty::RemoveSubItem(CMFCPropertyGridProperty*& pProp, BOOL bDelete) {
    if (!pProp) return FALSE;
    auto& me = Of(this);
    for (auto position = me.m_lstSubItems.GetHeadPosition(); position != nullptr;) {
        const auto current = position;
        CMFCPropertyGridProperty* item = me.m_lstSubItems.GetNext(position);
        if (item != pProp) {
            if (item->RemoveSubItem(pProp, bDelete)) return TRUE;
            continue;
        }
        if (me.m_pWndList) {
            auto& selected = Of(me.m_pWndList).m_pSel;
            if (selected == item || (selected && item->IsSubItem(selected))) selected = nullptr;
        }
        me.m_lstSubItems.RemoveAt(current);
        if (bDelete) {
            delete item;
            pProp = nullptr;
        }
        return TRUE;
    }
    return FALSE;
}

BOOL CMFCPropertyGridProperty::RemoveSubItem(void*& pProp, BOOL bDelete) {
    auto* property = static_cast<CMFCPropertyGridProperty*>(pProp);
    const BOOL removed = RemoveSubItem(property, bDelete);
    pProp = property;
    return removed;
}

void CMFCPropertyGridProperty::RemoveAllSubItems() {
    while (!Of(this).m_lstSubItems.IsEmpty()) {
        CMFCPropertyGridProperty* first = Of(this).m_lstSubItems.GetHead();
        RemoveSubItem(first, TRUE);
    }
}

int CMFCPropertyGridProperty::GetSubItemsCount() const {
    return static_cast<int>(Of(this).m_lstSubItems.GetCount());
}

CMFCPropertyGridProperty* CMFCPropertyGridProperty::GetSubItem(int nIndex) const {
    const auto& items = Of(this).m_lstSubItems;
    if (nIndex < 0 || nIndex >= items.GetCount()) return nullptr;
    return items.GetAt(items.FindIndex(nIndex));
}

int CMFCPropertyGridProperty::GetExpandedSubItems(BOOL bIncludeHidden) const {
    if (!Of(this).m_bExpanded) return 0;
    int count = 0;
    ForEach(Of(this).m_lstSubItems, [&](CMFCPropertyGridProperty* item) {
        if (bIncludeHidden || Of(item).m_bIsVisible) count += 1 + item->GetExpandedSubItems(bIncludeHidden);
    });
    return count;
}

int CMFCPropertyGridProperty::GetHierarchyLevel() const {
    int level = 0;
    for (auto* parent = Of(this).m_pParent; parent; parent = Of(parent).m_pParent) ++level;
    return level;
}

BOOL CMFCPropertyGridProperty::IsParentExpanded() const {
    for (auto* parent = Of(this).m_pParent; parent; parent = Of(parent).m_pParent)
        if (!Of(parent).m_bExpanded) return FALSE;
    return TRUE;
}

BOOL CMFCPropertyGridProperty::IsSubItem(CMFCPropertyGridProperty* pProp) const {
    BOOL found = FALSE;
    ForEach(Of(this).m_lstSubItems, [&](CMFCPropertyGridProperty* item) {
        found = found || item == pProp || item->IsSubItem(pProp);
    });
    return found;
}

BOOL CMFCPropertyGridProperty::IsSubItem(void* pProp) const {
    return IsSubItem(static_cast<CMFCPropertyGridProperty*>(pProp));
}

CMFCPropertyGridProperty* CMFCPropertyGridProperty::FindSubItemByData(DWORD_PTR dwData) const {
    CMFCPropertyGridProperty* found = nullptr;
    ForEach(Of(this).m_lstSubItems, [&](CMFCPropertyGridProperty* item) {
        if (!found) found = Of(item).m_dwData == dwData ? item : item->FindSubItemByData(dwData);
    });
    return found;
}

// Symbol: ?AddTerminalProp@CMFCPropertyGridProperty@@IEAAXAEAV?$CList@PEAVCMFCPropertyGridProperty@@PEAV1@@@@Z
extern "C" void MS_ABI impl__AddTerminalProp_CMFCPropertyGridProperty__IEAAXAEAV__CList_PEAVCMFCPropertyGridProperty__PEAV1____Z(
    CMFCPropertyGridProperty* pThis, CList<CMFCPropertyGridProperty*, CMFCPropertyGridProperty*>* pList) {
    const auto& me = Of(pThis);
    if (me.IsTitle()) {
        ForEach(me.m_lstSubItems, [&](CMFCPropertyGridProperty* item) {
            impl__AddTerminalProp_CMFCPropertyGridProperty__IEAAXAEAV__CList_PEAVCMFCPropertyGridProperty__PEAV1____Z(item, pList);
        });
        return;
    }
    if (me.m_pWndList) {
        for (auto position = pList->GetHeadPosition(); position != nullptr;) {
            const auto current = position;
            if (me.m_pWndList->CompareProps(pList->GetNext(position), pThis) > 0) {
                pList->InsertBefore(current, pThis);
                return;
            }
        }
    }
    pList->AddTail(pThis);
}

void CMFCPropertyGridProperty::SetOwnerList(CMFCPropertyGridCtrl* pWndList) {
    Of(this).m_pWndList = pWndList;
    TakeButtonOfDerivedClass(this);
    ShowToDerivedClasses(this);
    ForEach(Of(this).m_lstSubItems, [&](CMFCPropertyGridProperty* item) { item->SetOwnerList(pWndList); });
}

// Attributes

const CString& CMFCPropertyGridProperty::GetName() const { return Of(this).m_strName; }
BOOL CMFCPropertyGridProperty::IsModified() const { return Of(this).m_bIsModified; }
BOOL CMFCPropertyGridProperty::IsEnabled() const { return Of(this).m_bEnabled; }
BOOL CMFCPropertyGridProperty::IsVisible() const { return Of(this).m_bIsVisible; }
BOOL CMFCPropertyGridProperty::IsExpanded() const { return Of(this).m_bExpanded; }
DWORD_PTR CMFCPropertyGridProperty::GetData() const { return Of(this).m_dwData; }
void CMFCPropertyGridProperty::SetData(DWORD_PTR dwData) { Of(this).m_dwData = dwData; }
void CMFCPropertyGridProperty::SetEnabled(BOOL bEnable) { Enable(bEnable); }
void CMFCPropertyGridProperty::Show(BOOL bShow) { Show(bShow, FALSE); }
const COleVariant& CMFCPropertyGridProperty::GetValue() const { return Of(this).m_varValue; }

void CMFCPropertyGridProperty::SetModified(BOOL bModified) {
    Of(this).m_bIsModified = bModified;
    Redraw();
}

void CMFCPropertyGridProperty::SetName(const wchar_t* lpszName, BOOL bRedraw) {
    if (!lpszName) return;
    Of(this).m_strName = lpszName;
    if (bRedraw) Redraw();
}

void CMFCPropertyGridProperty::Enable(BOOL bEnable) {
    auto& me = Of(this);
    me.m_bEnabled = bEnable;
    if (me.m_pWndList && me.m_pWndList->m_hWnd) ::InvalidateRect(me.m_pWndList->m_hWnd, me.m_Rect, TRUE);
}

void CMFCPropertyGridProperty::Show(BOOL bShow, BOOL bAdjustLayout) {
    auto& me = Of(this);
    me.m_bIsVisible = bShow;
    ForEach(me.m_lstSubItems, [&](CMFCPropertyGridProperty* item) { item->Show(bShow, FALSE); });
    if (bAdjustLayout && me.m_pWndList && me.m_pWndList->m_hWnd) me.m_pWndList->AdjustLayout();
}

void CMFCPropertyGridProperty::Expand(BOOL bExpand) {
    auto& me = Of(this);
    if (!me.m_bExpanded == !bExpand) return;
    me.m_bExpanded = bExpand;
    if (me.m_pWndList && me.m_pWndList->m_hWnd) {
        me.m_pWndList->AdjustLayout();
        ::RedrawWindow(me.m_pWndList->m_hWnd, nullptr, nullptr, RDW_INVALIDATE | RDW_UPDATENOW | RDW_ERASE);
    }
}

void CMFCPropertyGridProperty::ExpandDeep(BOOL bExpand) {
    Of(this).m_bExpanded = bExpand;
    ForEach(Of(this).m_lstSubItems, [&](CMFCPropertyGridProperty* item) { item->ExpandDeep(bExpand); });
}

void CMFCPropertyGridProperty::Redraw() {
    const auto& me = Of(this);
    if (!me.m_pWndList || !me.m_pWndList->m_hWnd) return;
    const HWND list = me.m_pWndList->m_hWnd;
    ::InvalidateRect(list, me.m_Rect, TRUE);
    // The row of a value list shows the values of its elements.
    for (auto* parent = me.m_pParent; parent && Of(parent).m_bIsValueList; parent = Of(parent).m_pParent)
        ::InvalidateRect(list, Of(parent).m_Rect, TRUE);
    ::UpdateWindow(list);
}

BOOL CMFCPropertyGridProperty::AddOption(const wchar_t* lpszOption, BOOL bInsertUnique) {
    if (!lpszOption) return FALSE;
    auto& me = Of(this);
    if (bInsertUnique) {
        for (int i = 0; i < GetOptionCount(); ++i)
            if (std::wcscmp(GetOption(i), lpszOption) == 0) return FALSE;
    }
    me.m_lstOptions.AddTail(lpszOption);
    me.m_dwFlags |= HasList;
    return TRUE;
}

const wchar_t* CMFCPropertyGridProperty::GetOption(int nIndex) const {
    auto& options = Of(this).m_lstOptions;
    if (nIndex < 0 || nIndex >= options.GetCount()) return nullptr;
    auto position = options.FindIndex(nIndex);
    return options.GetNext(position).GetString();
}

int CMFCPropertyGridProperty::GetOptionCount() const {
    return static_cast<int>(Of(this).m_lstOptions.GetCount());
}

void CMFCPropertyGridProperty::RemoveAllOptions() {
    Of(this).m_lstOptions.RemoveAll();
    Of(this).m_dwFlags &= ~HasList;
}

// Symbol: ?EnableSpinControl@CMFCPropertyGridProperty@@QEAAXHHH@Z
extern "C" void MS_ABI impl__EnableSpinControl_CMFCPropertyGridProperty__QEAAXHHH_Z(
    CMFCPropertyGridProperty* pThis, int bEnable, int nMin, int nMax) {
    auto& me = Of(pThis);
    me.m_nMinValue = nMin;
    me.m_nMaxValue = nMax;
    if (bEnable) me.m_dwFlags |= HasSpin;
    else me.m_dwFlags &= ~HasSpin;
}

// Symbol: ?Show@CMFCPropertyGridProperty@@QEAAXHH@Z
extern "C" void MS_ABI impl__Show_CMFCPropertyGridProperty__QEAAXHH_Z(
    CMFCPropertyGridProperty* pThis, int bShow, int bAdjustLayout) {
    pThis->Show(bShow, bAdjustLayout);
}

// Symbol: ?IsSelected@CMFCPropertyGridProperty@@UEBAHXZ
extern "C" int MS_ABI impl__IsSelected_CMFCPropertyGridProperty__UEBAHXZ(CMFCPropertyGridProperty* pThis) {
    const auto* list = Of(pThis).m_pWndList;
    return list && Of(list).m_pSel == pThis;
}

// Symbol: ?HasButton@CMFCPropertyGridProperty@@MEBAHXZ
extern "C" int MS_ABI impl__HasButton_CMFCPropertyGridProperty__MEBAHXZ(CMFCPropertyGridProperty* pThis) {
    TakeButtonOfDerivedClass(pThis);
    return (Of(pThis).m_dwFlags & (HasList | HasButton)) != 0;
}

// Symbol: ?GetNameTooltip@CMFCPropertyGridProperty@@UEAA?AV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@XZ
extern "C" CString* MS_ABI impl__GetNameTooltip_CMFCPropertyGridProperty__UEAA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ(
    CMFCPropertyGridProperty*, CString* pRet) {
    return new (pRet) CString;
}
CString CMFCPropertyGridProperty::GetNameTooltip() { return CString(); }

// Symbol: ?GetValueTooltip@CMFCPropertyGridProperty@@UEAA?AV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@XZ
extern "C" CString* MS_ABI impl__GetValueTooltip_CMFCPropertyGridProperty__UEAA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ(
    CMFCPropertyGridProperty*, CString* pRet) {
    return new (pRet) CString;
}
CString CMFCPropertyGridProperty::GetValueTooltip() { return CString(); }

// Values

void CMFCPropertyGridProperty::SetValue(const COleVariant& varValue) {
    auto& me = Of(this);
    if (me.m_varValue.vt != VT_EMPTY && me.m_varValue.vt != varValue.vt) return;
    const BOOL editing = me.m_bInPlaceEdit;
    if (editing) OnEndEdit();
    if (&varValue != &me.m_varValue) Assign(me.m_varValue, varValue);
    Redraw();
    if (editing && me.m_pWndList) me.m_pWndList->EditItem(this, nullptr);
}

void CMFCPropertyGridProperty::SetOriginalValue(const COleVariant& varValue) {
    auto& me = Of(this);
    if (me.m_varValueOrig.vt != VT_EMPTY && me.m_varValueOrig.vt != varValue.vt) return;
    if (&varValue != &me.m_varValueOrig) Assign(me.m_varValueOrig, varValue);
}

void CMFCPropertyGridProperty::ResetOriginalValue() {
    auto& me = Of(this);
    SetValue(me.m_varValueOrig);
    ForEach(me.m_lstSubItems, [](CMFCPropertyGridProperty* item) { item->ResetOriginalValue(); });
    me.m_bIsModified = FALSE;
}

BOOL CMFCPropertyGridProperty::IsValueChanged() const {
    const auto& me = Of(this);
    return !PropertyGridValuesEqual(me.m_varValue, me.m_varValueOrig);
}

void CMFCPropertyGridProperty::SetModifiedFlag() {
    auto& me = Of(this);
    const BOOL before = me.m_bIsModified;
    me.m_bIsModified = IsValueChanged();
    if (me.m_bIsModified) MarkParents(me);
    ForEach(me.m_lstSubItems, [](CMFCPropertyGridProperty* item) { item->SetModifiedFlag(); });
    if (me.m_pWndList && Of(me.m_pWndList).m_bMarkModifiedProperties && !before != !me.m_bIsModified) Redraw();
}

CString CMFCPropertyGridProperty::FormatProperty() {
    const auto& me = Of(this);
    const auto* list = me.m_pWndList ? &Of(me.m_pWndList) : nullptr;
    CString text;
    if (me.m_bIsValueList) {
        const wchar_t separator[] = {list ? list->m_cListDelimeter : L',', L' ', 0};
        ForEach(me.m_lstSubItems, [&](CMFCPropertyGridProperty* item) {
            if (item != me.m_lstSubItems.GetHead()) text += separator;
            text += item->FormatProperty();
        });
        return text;
    }
    const auto& value = me.m_varValue;
    switch (value.vt) {
    case VT_BSTR: text = value.bstrVal ? value.bstrVal : L""; break;
    case VT_I2: text.Format(L"%d", static_cast<int>(value.iVal)); break;
    case VT_I4: case VT_INT: text.Format(L"%d", static_cast<int>(value.lVal)); break;
    case VT_UI2: text.Format(L"%u", static_cast<unsigned>(value.uiVal)); break;
    case VT_UI4: case VT_UINT: text.Format(L"%u", static_cast<unsigned>(value.ulVal)); break;
    case VT_R4: text.Format(L"%f", static_cast<double>(value.fltVal)); break;
    case VT_R8: text.Format(L"%f", value.dblVal); break;
    case VT_UI1: {
        const wchar_t character[] = {value.bVal, 0};
        text = character;
        break;
    }
    case VT_BOOL:
        if (list) text = value.boolVal == VARIANT_TRUE ? list->m_strTrue : list->m_strFalse;
        else text = value.boolVal == VARIANT_TRUE ? L"True" : L"False";
        break;
    default: text = L"*** error ***"; break;
    }
    return text;
}

// Symbol: ?FormatProperty@CMFCPropertyGridProperty@@UEAA?AV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@XZ
extern "C" CString* MS_ABI impl__FormatProperty_CMFCPropertyGridProperty__UEAA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ(
    CMFCPropertyGridProperty* pThis, CString* pRet) {
    return new (pRet) CString(pThis->CMFCPropertyGridProperty::FormatProperty());
}

// Symbol: ?TextToVar@CMFCPropertyGridProperty@@MEAAHAEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@@Z
extern "C" int MS_ABI impl__TextToVar_CMFCPropertyGridProperty__MEAAHAEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
    CMFCPropertyGridProperty* pThis, const CString* pstrText) {
    auto& me = Of(pThis);
    auto& value = me.m_varValue;
    const wchar_t* text = pstrText->GetString();
    switch (value.vt) {
    case VT_BSTR: {
        BSTR copy = ::SysAllocString(text);
        if (!copy) return FALSE;
        ::SysFreeString(value.bstrVal);
        value.bstrVal = copy;
        break;
    }
    case VT_I2: value.iVal = static_cast<short>(_wtoi(text)); break;
    case VT_I4: case VT_INT:
        value.lVal = _wtol(text);
        value.vt = VT_I4;
        break;
    case VT_UI1: value.bVal = static_cast<BYTE>(text[0]); break;
    case VT_UI2: value.uiVal = static_cast<USHORT>(_wtoi(text)); break;
    case VT_UI4: case VT_UINT: value.ulVal = std::wcstoul(text, nullptr, 10); break;
    case VT_R4: value.fltVal = std::wcstof(text, nullptr); break;
    case VT_R8: value.dblVal = std::wcstod(text, nullptr); break;
    case VT_BOOL: {
        CString label(text);
        label.TrimRight();
        const CString yes = me.m_pWndList ? Of(me.m_pWndList).m_strTrue : CString(L"True");
        value.boolVal = label == yes ? VARIANT_TRUE : VARIANT_FALSE;
        break;
    }
    default: return FALSE;
    }
    return TRUE;
}

BOOL CMFCPropertyGridProperty::OnUpdateValue() {
    auto& me = Of(this);
    if (!me.m_pWndInPlace || !::IsWindow(me.m_pWndInPlace->m_hWnd)) return FALSE;
    CString text = WindowText(me.m_pWndInPlace);
    const bool changed = FormatProperty() != text;
    if (me.m_bIsValueList) {
        const wchar_t delimiter = me.m_pWndList ? Of(me.m_pWndList).m_cListDelimeter : L',';
        ForEach(me.m_lstSubItems, [&](CMFCPropertyGridProperty* item) {
            if (!text.IsEmpty()) item->TextToVar(TakeElement(text, delimiter));
        });
    } else if (!TextToVar(text)) {
        return FALSE;
    }
    if (changed && me.m_pWndList) me.m_pWndList->OnPropertyChanged(this);
    return TRUE;
}

// Editing

// Symbol: ?AdjustButtonRect@CMFCPropertyGridProperty@@UEAAXXZ
extern "C" void MS_ABI impl__AdjustButtonRect_CMFCPropertyGridProperty__UEAAXXZ(CMFCPropertyGridProperty* pThis) {
    auto& me = Of(pThis);
    me.m_rectButton = me.m_Rect;
    ++me.m_rectButton.top;
    me.m_rectButton.left = std::max(me.m_rectButton.left, me.m_rectButton.right - (me.m_rectButton.Height() - 2));
    ShowToDerivedClasses(pThis);
}

// Symbol: ?AdjustInPlaceEditRect@CMFCPropertyGridProperty@@UEAAXAEAVCRect@@0@Z
extern "C" void MS_ABI impl__AdjustInPlaceEditRect_CMFCPropertyGridProperty__UEAAXAEAVCRect__0_Z(
    CMFCPropertyGridProperty* pThis, CRect* rectEdit, CRect* rectSpin) {
    auto& me = Of(pThis);
    rectSpin->SetRectEmpty();
    CRect edit = me.m_Rect;
    if (me.m_pWndList) {
        // The text in the editor begins where the grid draws it.
        const auto& list = Of(me.m_pWndList);
        const bool bold = list.m_bMarkModifiedProperties && me.m_bIsModified;
        edit.left = list.Split() + 1 + TextMargin - (bold ? list.m_nBoldEditLeftMargin : list.m_nEditLeftMargin);
    }
    if (IsColor(pThis)) edit.left += me.m_Rect.Height();    // for the color itself
    edit.top += 2;
    edit.bottom -= 2;
    if (pThis->HasButton()) {
        pThis->AdjustButtonRect();
        edit.right = me.m_rectButton.left;
    }
    if ((me.m_dwFlags & HasSpin) && me.m_pWndList) {
        CRect spin = me.m_Rect;
        spin.right = edit.right;
        spin.left = spin.right - Of(me.m_pWndList).m_nRowHeight;
        ++spin.top;
        edit.right = spin.left;
        *rectSpin = spin;
    }
    *rectEdit = edit;
}

// Symbol: ?CreateInPlaceEdit@CMFCPropertyGridProperty@@UEAAPEAVCWnd@@VCRect@@AEAH@Z
extern "C" void* MS_ABI impl__CreateInPlaceEdit_CMFCPropertyGridProperty__UEAAPEAVCWnd__VCRect__AEAH_Z(
    CMFCPropertyGridProperty* pThis, const RECT* pRectEdit, int* pbDefaultFormat) {
    const auto& me = Of(pThis);
    if (!me.m_pWndList) return nullptr;
    if (!me.m_bIsValueList) {
        switch (me.m_varValue.vt) {
        case VT_BSTR: case VT_R4: case VT_R8: case VT_UI1: case VT_I2: case VT_I4:
        case VT_INT: case VT_UINT: case VT_UI2: case VT_UI4: case VT_BOOL: break;
        default: return nullptr;
        }
    }
    CEdit* edit;
    if (me.m_strEditMask.IsEmpty() && me.m_strEditTempl.IsEmpty() && me.m_strValidChars.IsEmpty()) {
        edit = new CEdit;
    } else {
        void* memory = ::operator new(sizeof(MaskedEditMembers));
        edit = static_cast<CEdit*>(impl___0CMFCMaskedEdit__QEAA_XZ(memory));
        const wchar_t* valid = me.m_strValidChars.IsEmpty() ? nullptr : me.m_strValidChars.GetString();
        if (!me.m_strEditMask.IsEmpty() && !me.m_strEditTempl.IsEmpty())
            impl__EnableMask_CMFCMaskedEdit__QEAAXPEB_W0_W0_Z(edit, me.m_strEditMask, me.m_strEditTempl, L' ', valid);
        impl__SetValidChars_CMFCMaskedEdit__QEAAXPEB_W_Z(edit, valid);
        static_cast<MaskedEditMembers*>(memory)->m_bGetMaskedCharsOnly = FALSE;
    }
    DWORD style = WS_VISIBLE | WS_CHILD | ES_AUTOHSCROLL;
    if (!me.m_bEnabled || !me.m_bAllowEdit) style |= ES_READONLY;
    if (!edit->Create(style, *pRectEdit, me.m_pWndList, EditorId)) {
        delete edit;
        return nullptr;
    }
    if (IsColor(pThis)) ::SetWindowSubclass(edit->m_hWnd, ColorEditProc, 1, reinterpret_cast<DWORD_PTR>(pThis));
    *pbDefaultFormat = TRUE;
    return static_cast<CWnd*>(edit);
}

// Symbol: ?CreateSpinControl@CMFCPropertyGridProperty@@UEAAPEAVCSpinButtonCtrl@@VCRect@@@Z
extern "C" void* MS_ABI impl__CreateSpinControl_CMFCPropertyGridProperty__UEAAPEAVCSpinButtonCtrl__VCRect___Z(
    CMFCPropertyGridProperty* pThis, const RECT* pRectSpin) {
    const auto& me = Of(pThis);
    if (!me.m_pWndList) return nullptr;
    auto* spin = static_cast<CSpinButtonCtrl*>(impl___0CMFCSpinButtonCtrl__QEAA_XZ(::operator new(SpinButtonSize)));
    if (!spin->Create(WS_CHILD | WS_VISIBLE | UDS_ARROWKEYS | UDS_SETBUDDYINT | UDS_NOTHOUSANDS,
                      *pRectSpin, me.m_pWndList, EditorId)) {
        delete spin;
        return nullptr;
    }
    ::SendMessageW(spin->m_hWnd, UDM_SETBUDDY, reinterpret_cast<WPARAM>(me.m_pWndInPlace->GetSafeHwnd()), 0);
    if (me.m_nMinValue || me.m_nMaxValue)
        ::SendMessageW(spin->m_hWnd, UDM_SETRANGE32, me.m_nMinValue, me.m_nMaxValue);
    return spin;
}

// Symbol: ?CreateCombo@CMFCPropertyGridProperty@@MEAAPEAVCComboBox@@PEAVCWnd@@VCRect@@@Z
extern "C" void* MS_ABI impl__CreateCombo_CMFCPropertyGridProperty__MEAAPEAVCComboBox__PEAVCWnd__VCRect___Z(
    CMFCPropertyGridProperty*, CWnd* pWndParent, RECT* pRect) {
    auto* combo = new CComboBox;
    CRect rect(*pRect);
    rect.bottom = rect.top + ComboListHeight;
    if (!combo->Create(WS_CHILD | CBS_NOINTEGRALHEIGHT | CBS_DROPDOWNLIST | WS_VSCROLL, NativeRect(rect), pWndParent, EditorId)) {
        delete combo;
        return nullptr;
    }
    return combo;
}

// Symbol: ?OnEdit@CMFCPropertyGridProperty@@UEAAHPEAUtagPOINT@@@Z
extern "C" int MS_ABI impl__OnEdit_CMFCPropertyGridProperty__UEAAHPEAUtagPOINT___Z(
    CMFCPropertyGridProperty* pThis, POINT*) {
    auto& me = Of(pThis);
    if (!me.m_pWndList || !::IsWindow(me.m_pWndList->m_hWnd) || !pThis->HasValueField()) return FALSE;
    auto& list = Of(me.m_pWndList);
    me.m_pWndInPlace = nullptr;

    CRect rectEdit, rectSpin;
    pThis->AdjustInPlaceEditRect(rectEdit, rectSpin);
    BOOL defaultFormat = FALSE;
    me.m_pWndInPlace = pThis->CreateInPlaceEdit(rectEdit, defaultFormat);
    if (!me.m_pWndInPlace) return FALSE;
    const HWND editor = me.m_pWndInPlace->m_hWnd;

    HFONT font = list.m_hFont ? list.m_hFont : static_cast<HFONT>(::GetStockObject(DEFAULT_GUI_FONT));
    if (me.m_bIsModified && list.m_bMarkModifiedProperties) font = static_cast<HFONT>(list.m_fontBold.m_hObject);
    ::SendMessageW(editor, WM_SETFONT, reinterpret_cast<WPARAM>(font), TRUE);
    CString text;
    if (defaultFormat) {
        text = pThis->FormatProperty();
        ::SetWindowTextW(editor, text);
    }

    if (me.m_dwFlags & HasSpin) {
        me.m_pWndSpin = pThis->CreateSpinControl(rectSpin);
        // The control writes its own number into the editor.
        if (me.m_pWndSpin && defaultFormat) ::SetWindowTextW(editor, text);
    }
    if (me.m_varValue.vt == VT_BOOL && !HasOptions(me)) {
        me.m_lstOptions.AddTail(list.m_strTrue);
        me.m_lstOptions.AddTail(list.m_strFalse);
    }
    if ((me.m_dwFlags & HasList) && HasOptions(me)) {
        const CRect rectCombo(rectEdit.left - TextMargin, me.m_Rect.top, me.m_Rect.right, me.m_Rect.bottom);
        me.m_pWndCombo = pThis->CreateCombo(me.m_pWndList, rectCombo);
        if (me.m_pWndCombo) {
            const HWND combo = me.m_pWndCombo->m_hWnd;
            ::SetWindowSubclass(combo, ComboProc, 1, reinterpret_cast<DWORD_PTR>(static_cast<CWnd*>(me.m_pWndCombo)));
            ::SendMessageW(combo, WM_SETFONT, reinterpret_cast<WPARAM>(font), TRUE);
            for (int i = 0; i < pThis->GetOptionCount(); ++i)
                ::SendMessageW(combo, CB_ADDSTRING, 0, reinterpret_cast<LPARAM>(pThis->GetOption(i)));
            // The list opens at the lower edge of the row.
            CRect closed;
            ::GetWindowRect(combo, closed);
            ::SetWindowPos(combo, nullptr, rectCombo.left, rectCombo.bottom + 1 - closed.Height(), 0, 0,
                           SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
        }
    }
    me.m_bInPlaceEdit = TRUE;
    ShowToDerivedClasses(pThis);
    return TRUE;
}

// Symbol: ?OnDestroyWindow@CMFCPropertyGridProperty@@MEAAXXZ
extern "C" void MS_ABI impl__OnDestroyWindow_CMFCPropertyGridProperty__MEAAXXZ(CMFCPropertyGridProperty* pThis) {
    auto& me = Of(pThis);
    CloseGridColorPopup(pThis);
    CWnd* editor = me.m_pWndInPlace;
    me.m_pWndInPlace = nullptr;
    ShowToDerivedClasses(pThis);
    if (editor && me.m_pWndList && ::GetCapture() == me.m_pWndList->m_hWnd) ::ReleaseCapture();
    Close(me.m_pWndCombo);
    Close(me.m_pWndSpin);
    Close(editor);
    // A boolean value has its options only while it is edited.
    if (me.m_varValue.vt == VT_BOOL) me.m_lstOptions.RemoveAll();
}

BOOL CMFCPropertyGridProperty::OnEndEdit() {
    OnDestroyWindow();
    Of(this).m_bInPlaceEdit = FALSE;
    return TRUE;
}

// Symbol: ?OnClickButton@CMFCPropertyGridProperty@@UEAAXVCPoint@@@Z
extern "C" void MS_ABI impl__OnClickButton_CMFCPropertyGridProperty__UEAAXVCPoint___Z(
    CMFCPropertyGridProperty* pThis, CPoint) {
    auto& me = Of(pThis);
    if (!me.m_pWndCombo) return;
    me.m_bButtonIsDown = TRUE;
    pThis->Redraw();
    const CString current = WindowText(me.m_pWndInPlace);
    const HWND combo = me.m_pWndCombo->m_hWnd;
    if (!current.IsEmpty()) {
        const LRESULT index = ::SendMessageW(combo, CB_FINDSTRINGEXACT, WPARAM(-1), reinterpret_cast<LPARAM>(current.GetString()));
        if (index != CB_ERR) ::SendMessageW(combo, CB_SETCURSEL, index, 0);
    }
    ::SetFocus(combo);
    ::SendMessageW(combo, CB_SHOWDROPDOWN, TRUE, 0);
}

// Symbol: ?OnClickValue@CMFCPropertyGridProperty@@UEAAHIVCPoint@@@Z
extern "C" int MS_ABI impl__OnClickValue_CMFCPropertyGridProperty__UEAAHIVCPoint___Z(
    CMFCPropertyGridProperty* pThis, unsigned int uiMsg, CPoint point) {
    const auto& me = Of(pThis);
    if (!me.m_bInPlaceEdit || !me.m_pWndInPlace || !me.m_pWndList) return FALSE;
    // The editor did not exist when the button was pressed.
    const HWND editor = me.m_pWndInPlace->m_hWnd;
    POINT position{point.x, point.y};
    ::MapWindowPoints(me.m_pWndList->m_hWnd, editor, &position, 1);
    ::SendMessageW(editor, uiMsg, 0, MAKELPARAM(position.x, position.y));
    return TRUE;
}

// Symbol: ?OnDblClk@CMFCPropertyGridProperty@@UEAAHVCPoint@@@Z
extern "C" int MS_ABI impl__OnDblClk_CMFCPropertyGridProperty__UEAAHVCPoint___Z(CMFCPropertyGridProperty* pThis, CPoint) {
    return SelectNextOption(pThis, TRUE);
}

BOOL CMFCPropertyGridProperty::OnRotateListValue(BOOL bForward) {
    return SelectNextOption(this, bForward);
}

void CMFCPropertyGridProperty::OnSelectCombo() {
    auto& me = Of(this);
    if (!me.m_pWndCombo || !me.m_pWndInPlace) return;
    const HWND combo = me.m_pWndCombo->m_hWnd;
    const LRESULT index = ::SendMessageW(combo, CB_GETCURSEL, 0, 0);
    if (index < 0) return;
    const LRESULT length = ::SendMessageW(combo, CB_GETLBTEXTLEN, index, 0);
    std::wstring text(static_cast<size_t>(std::max<LRESULT>(length, 0)) + 1, L'\0');
    ::SendMessageW(combo, CB_GETLBTEXT, index, reinterpret_cast<LPARAM>(text.data()));
    SetEditorText(this, CString(text.c_str()));
}

void CMFCPropertyGridProperty::OnCloseCombo() {
    auto& me = Of(this);
    me.m_bButtonIsDown = FALSE;
    Redraw();
    if (me.m_pWndInPlace) ::SetFocus(me.m_pWndInPlace->m_hWnd);
}

// Symbol: ?PushChar@CMFCPropertyGridProperty@@UEAAHI@Z
extern "C" int MS_ABI impl__PushChar_CMFCPropertyGridProperty__UEAAHI_Z(CMFCPropertyGridProperty* pThis, unsigned int nChar) {
    auto& me = Of(pThis);
    if (me.m_bAllowEdit && me.m_bEnabled) {
        if (!me.m_pWndInPlace) return FALSE;
        const HWND editor = me.m_pWndInPlace->m_hWnd;
        ::SetWindowTextW(editor, L"");
        ::SendMessageW(editor, WM_CHAR, nChar, 0);
        return TRUE;
    }
    if (nChar == VK_SPACE) pThis->OnDblClk(CPoint(-1, -1));
    else if (me.m_varValue.vt == VT_BOOL) SelectOptionByCharacter(pThis, nChar);
    else if (me.m_pWndCombo) return FALSE;
    pThis->OnEndEdit();
    return FALSE;
}

// Symbol: ?OnActivateByTab@CMFCPropertyGridProperty@@MEAAHXZ
extern "C" int MS_ABI impl__OnActivateByTab_CMFCPropertyGridProperty__MEAAHXZ(CMFCPropertyGridProperty* pThis) {
    const auto& me = Of(pThis);
    if (me.m_bInPlaceEdit || !me.m_bEnabled || !me.m_pWndList) return FALSE;
    return me.m_pWndList->EditItem(pThis, nullptr);
}

// Symbol: ?OnSetCursor@CMFCPropertyGridProperty@@UEBAHXZ
extern "C" int MS_ABI impl__OnSetCursor_CMFCPropertyGridProperty__UEBAHXZ(CMFCPropertyGridProperty*) {
    ::SetCursor(::LoadCursorW(nullptr, IDC_ARROW));
    return TRUE;
}

// Symbol: ?OnCtlColor@CMFCPropertyGridProperty@@MEAAPEAUHBRUSH__@@PEAVCDC@@I@Z
extern "C" HBRUSH MS_ABI impl__OnCtlColor_CMFCPropertyGridProperty__MEAAPEAUHBRUSH____PEAVCDC__I_Z(
    CMFCPropertyGridProperty* pThis, CDC* pDC, unsigned int) {
    const auto& me = Of(pThis);
    if (!me.m_pWndList) return nullptr;
    const auto& list = Of(me.m_pWndList);
    HBRUSH brush = nullptr;
    if (!me.m_bEnabled || !me.m_bAllowEdit) {
        ::SetBkColor(pDC->GetSafeHdc(), Global().clrWindow);
        brush = static_cast<HBRUSH>(Global().brWindow.m_hObject);
    }
    if (list.m_clrBackground != CLR_INVALID) {
        ::SetBkColor(pDC->GetSafeHdc(), list.m_clrBackground);
        brush = static_cast<HBRUSH>(list.m_brBackground.m_hObject);
    }
    if (list.m_clrText != CLR_INVALID) ::SetTextColor(pDC->GetSafeHdc(), list.m_clrText);
    return brush;
}

// Layout

// Symbol: ?Reposition@CMFCPropertyGridProperty@@IEAAXAEAH@Z
extern "C" void MS_ABI impl__Reposition_CMFCPropertyGridProperty__IEAAXAEAH_Z(CMFCPropertyGridProperty* pThis, int* pY) {
    auto& me = Of(pThis);
    if (!me.m_pWndList) return;
    const auto& list = Of(me.m_pWndList);
    const CRect before = me.m_Rect;
    // The alphabetic list shows no titles, so it does not matter which of them are expanded.
    bool shown = me.m_bIsVisible != FALSE;
    if (list.m_bAlphabeticMode) {
        shown = shown && !me.IsTitle();
        for (auto* parent = me.m_pParent; parent; parent = Of(parent).m_pParent)
            shown = shown && (Of(parent).IsTitle() || Of(parent).m_bExpanded);
    } else {
        shown = shown && pThis->IsParentExpanded();
    }
    if (shown) {
        const int indent = list.m_bAlphabeticMode ? (me.m_bGroup ? 0 : 1) : pThis->GetHierarchyLevel();
        me.m_Rect.SetRect(list.m_rectList.left + indent * list.m_nRowHeight, *pY,
                          list.m_rectList.right, *pY + list.m_nRowHeight);
        *pY += list.m_nRowHeight;
    } else {
        me.m_Rect.SetRectEmpty();
    }
    ForEach(me.m_lstSubItems, [&](CMFCPropertyGridProperty* item) {
        impl__Reposition_CMFCPropertyGridProperty__IEAAXAEAH_Z(item, pY);
    });
    ShowToDerivedClasses(pThis);
    pThis->OnPosSizeChanged(before);
}

// Symbol: ?HitTest@CMFCPropertyGridProperty@@QEAAPEAV1@VCPoint@@PEAW4ClickArea@1@@Z
extern "C" CMFCPropertyGridProperty* MS_ABI impl__HitTest_CMFCPropertyGridProperty__QEAAPEAV1_VCPoint__PEAW4ClickArea_1__Z(
    CMFCPropertyGridProperty* pThis, CPoint point, int* pClickArea) {
    const auto& me = Of(pThis);
    enum { ExpandBox, Name, Value };
    if (me.m_Rect.PtInRect(point)) {
        if (pClickArea && me.m_pWndList) {
            const auto& list = Of(me.m_pWndList);
            if (me.m_bGroup && point.x < me.m_Rect.left + list.m_nRowHeight) *pClickArea = ExpandBox;
            else *pClickArea = point.x > list.Split() ? Value : Name;
        }
        return pThis;
    }
    if (!me.m_bExpanded) return nullptr;
    CMFCPropertyGridProperty* hit = nullptr;
    ForEach(me.m_lstSubItems, [&](CMFCPropertyGridProperty* item) {
        if (!hit) hit = impl__HitTest_CMFCPropertyGridProperty__QEAAPEAV1_VCPoint__PEAW4ClickArea_1__Z(item, point, pClickArea);
    });
    return hit;
}

// Drawing

// Symbol: ?OnDrawName@CMFCPropertyGridProperty@@UEAAXPEAVCDC@@VCRect@@@Z
extern "C" void MS_ABI impl__OnDrawName_CMFCPropertyGridProperty__UEAAXPEAVCDC__VCRect___Z(
    CMFCPropertyGridProperty* pThis, CDC* pDC, CRect rect) {
    auto& me = Of(pThis);
    if (!me.m_pWndList) return;
    auto& list = Of(me.m_pWndList);
    const HDC dc = pDC->GetSafeHdc();
    const bool title = me.IsTitle();
    const bool grayTitle = title && list.m_bVSDotNetLook;
    HGDIOBJ oldFont = title ? ::SelectObject(dc, list.m_fontBold.m_hObject) : nullptr;

    COLORREF oldText = CLR_INVALID;
    const BOOL selected = pThis->IsSelected();
    if (grayTitle) {
        oldText = ::SetTextColor(dc, list.m_clrGroupText == CLR_INVALID
            ? CMFCVisualManager::GetInstance()->GetPropertyGridGroupTextColor(me.m_pWndList) : list.m_clrGroupText);
    } else if (selected) {
        oldText = ::SetTextColor(dc, list.m_bFocused ? Global().clrTextHilite : Global().clrBtnText);
        CRect fill = rect;
        ++fill.top;
        ::FillRect(dc, fill, list.m_bFocused ? static_cast<HBRUSH>(Global().brHilite.m_hObject) : FaceColors(list).brush);
    }

    // The elements of a value list have an indent of one more level.
    if (me.m_pParent && Of(me.m_pParent).m_bIsValueList) rect.left += list.m_nRowHeight;
    rect.left += TextMargin;
    rect.right -= TextMargin;
    DrawLabel(pDC, me.m_strName, rect, DT_LEFT | DT_SINGLELINE | DT_VCENTER | DT_NOPREFIX | DT_END_ELLIPSIS);
    const int width = TextWidth(pDC, me.m_strName);
    me.m_bNameIsTruncated = width > rect.Width();

    if (pThis->IsSelected() && grayTitle) {
        CRect text = rect;
        const int height = ::DrawTextW(dc, me.m_strName, -1, text, DT_SINGLELINE | DT_NOPREFIX | DT_CALCRECT);
        text.top = rect.top + (rect.Height() - height) / 2;
        text.bottom = text.top + height;
        text.right = std::min<LONG>(rect.left + width, rect.right);
        text.InflateRect(2, 1);
        impl__Draw3dRect_CDC__QEAAXPEBUtagRECT__KK_Z(pDC, text, FaceColors(list).shadow, FaceColors(list).shadow);
    }
    if (oldText != CLR_INVALID) ::SetTextColor(dc, oldText);
    if (oldFont) ::SelectObject(dc, oldFont);
}

// Symbol: ?OnDrawValue@CMFCPropertyGridProperty@@UEAAXPEAVCDC@@VCRect@@@Z
extern "C" void MS_ABI impl__OnDrawValue_CMFCPropertyGridProperty__UEAAXPEAVCDC__VCRect___Z(
    CMFCPropertyGridProperty* pThis, CDC* pDC, CRect rect) {
    auto& me = Of(pThis);
    if (!me.m_pWndList || me.IsTitle() || !pThis->HasValueField()) return;
    auto& list = Of(me.m_pWndList);
    const HDC dc = pDC->GetSafeHdc();
    HGDIOBJ oldFont = me.m_bIsModified && list.m_bMarkModifiedProperties
        ? ::SelectObject(dc, list.m_fontBold.m_hObject) : nullptr;
    rect.left += TextMargin;
    rect.right -= TextMargin;
    const CString text = pThis->FormatProperty();
    DrawLabel(pDC, text, rect, DT_LEFT | DT_SINGLELINE | DT_VCENTER | DT_NOPREFIX | DT_END_ELLIPSIS);
    me.m_bValueIsTruncated = TextWidth(pDC, text) > rect.Width();
    if (oldFont) ::SelectObject(dc, oldFont);
}

// Symbol: ?OnDrawExpandBox@CMFCPropertyGridProperty@@UEAAXPEAVCDC@@VCRect@@@Z
extern "C" void MS_ABI impl__OnDrawExpandBox_CMFCPropertyGridProperty__UEAAXPEAVCDC__VCRect___Z(
    CMFCPropertyGridProperty* pThis, CDC* pDC, CRect rect) {
    const auto& me = Of(pThis);
    if (!me.m_pWndList) return;
    auto& list = Of(me.m_pWndList);
    const HDC dc = pDC->GetSafeHdc();
    constexpr int size = 9, gap = 2;
    const CPoint center((rect.left + rect.right) / 2, (rect.top + rect.bottom) / 2);
    const CRect box(center.x - size / 2, center.y - size / 2, center.x - size / 2 + size, center.y - size / 2 + size);
    if (me.m_bIsValueList) {
        const CBrush& back = list.m_clrBackground == CLR_INVALID ? Global().brWindow : list.m_brBackground;
        ::FillRect(dc, box, static_cast<HBRUSH>(back.m_hObject));
    }
    const FaceColors face(list);
    const COLORREF border = list.m_bVSDotNetLook ? face.text : face.shadow;
    impl__Draw3dRect_CDC__QEAAXPEBUtagRECT__KK_Z(pDC, box, border, border);

    const HPEN pen = ::CreatePen(PS_SOLID, 1, Global().clrBarText);
    const HGDIOBJ oldPen = ::SelectObject(dc, pen);
    ::MoveToEx(dc, box.left + gap, center.y, nullptr);
    ::LineTo(dc, box.right - gap, center.y);
    if (!me.m_bExpanded || me.m_lstSubItems.IsEmpty()) {
        ::MoveToEx(dc, center.x, box.top + gap, nullptr);
        ::LineTo(dc, center.x, box.bottom - gap);
    }
    ::SelectObject(dc, oldPen);
    ::DeleteObject(pen);
}

// Symbol: ?OnDrawButton@CMFCPropertyGridProperty@@UEAAXPEAVCDC@@VCRect@@@Z
extern "C" void MS_ABI impl__OnDrawButton_CMFCPropertyGridProperty__UEAAXPEAVCDC__VCRect___Z(
    CMFCPropertyGridProperty* pThis, CDC* pDC, CRect rect) {
    const auto& me = Of(pThis);
    if (!me.m_pWndList) return;
    const HDC dc = pDC->GetSafeHdc();
    ::FillRect(dc, rect, FaceColors(Of(me.m_pWndList)).brush);
    const auto* state = FindPropertyGridPropertyState(pThis);
    const BOOL down = me.m_bButtonIsDown || (state && state->buttonDown);
    if (me.m_dwFlags & HasList) {
        const COLORREF oldText = ::GetTextColor(dc);
        CMFCToolBarComboBoxButton button;
        CMFCVisualManager::GetInstance()->OnDrawComboDropButton(pDC, rect, !me.m_bEnabled, down, down, &button);
        ::SetTextColor(dc, oldText);
    } else if (me.m_dwFlags & HasButton) {
        DrawLabel(pDC, L"...", rect, DT_CENTER | DT_SINGLELINE | DT_VCENTER);
        if (down) impl__Draw3dRect_CDC__QEAAXPEBUtagRECT__KK_Z(pDC, rect, Global().clrBarShadow, Global().clrBarHilite);
        if (me.m_bButtonIsFocused) {
            rect.DeflateRect(2, 2);
            ::DrawFocusRect(dc, rect);
        }
    }
}

// Symbol: ?OnDrawDescription@CMFCPropertyGridProperty@@UEAAXPEAVCDC@@VCRect@@@Z
extern "C" void MS_ABI impl__OnDrawDescription_CMFCPropertyGridProperty__UEAAXPEAVCDC__VCRect___Z(
    CMFCPropertyGridProperty* pThis, CDC* pDC, CRect rect) {
    auto& me = Of(pThis);
    if (!me.m_pWndList) return;
    const HDC dc = pDC->GetSafeHdc();
    const HGDIOBJ oldFont = ::SelectObject(dc, Of(me.m_pWndList).m_fontBold.m_hObject);
    CRect name = rect;
    const int height = ::DrawTextW(dc, me.m_strName, -1, name, DT_SINGLELINE | DT_NOPREFIX);
    ::SelectObject(dc, oldFont);
    rect.top += height + 2;
    ::DrawTextW(dc, me.m_strDescr, -1, rect, DT_WORDBREAK | DT_END_ELLIPSIS | DT_NOPREFIX);
}
