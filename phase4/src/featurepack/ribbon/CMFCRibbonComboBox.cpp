#include "detail/RibbonElementSideState.h"
#include "detail/RibbonRetailVtables.h"
// CMFCRibbonComboBox — item selection, editing, and popup tracking.

#define OPENMFC_APPCORE_IMPL
#include "detail/CMFCDropDownListBoxSupport.h"
#include "detail/CbarcoreSupport.h"
#include "detail/MfccoreSupport.h"

#include <commctrl.h>
#include <oleacc.h>
#include <algorithm>
#include <cstring>
#include <memory>
#include <new>

extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCRibbonComboBox__SAPEAUCRuntimeClass__XZ();
extern "C" unsigned int impl__AFX_WM_ON_HIGHLIGHT_RIBBON_LIST_ITEM__3IA;
extern "C" void MS_ABI impl__AfxThrowInvalidArgException__YAXXZ();

static_assert(sizeof(CMFCRibbonComboBox) == 0x330);
static_assert(offsetof(CMFCRibbonComboBox, m_rect) == 0xc8);
static_assert(offsetof(CMFCRibbonComboBox, m_pPopupMenu) == 0x108);
static_assert(offsetof(CMFCRibbonComboBox, m_nID) == 0x118);
static_assert(offsetof(CMFCRibbonComboBox, m_bIsDroppedDown) == 0x154);
static_assert(offsetof(CMFCRibbonComboBox, m_rectMenu) == 0x198);
static_assert(offsetof(CMFCRibbonComboBox, m_nWidth) == 0x270);
static_assert(offsetof(CMFCRibbonComboBox, m_strEdit) == 0x298);
static_assert(offsetof(CMFCRibbonComboBox, m_pWndEdit) == 0x2a0);
static_assert(offsetof(CMFCRibbonComboBox, m_lstItems) == 0x2b0);
static_assert(offsetof(CMFCRibbonComboBox, m_lstItemData) == 0x2e8);
static_assert(offsetof(CMFCRibbonComboBox, m_iSelIndex) == 0x320);
static_assert(offsetof(CMFCRibbonComboBox, m_nDropDownHeight) == 0x324);
static_assert(offsetof(CMFCRibbonComboBox, m_bHasEditBox) == 0x328);
static_assert(offsetof(CMFCRibbonComboBox, m_bResizeDropDownList) == 0x32c);

namespace {
const DWORD_PTR* FindData(const CMFCRibbonComboBox& combo, int index) {
    if (index < 0 || index >= combo.m_lstItemData.GetCount()) return nullptr;
    auto pos = combo.m_lstItemData.FindIndex(index);
    return &combo.m_lstItemData.GetNext(pos);
}
void ClearItemData(CMFCRibbonComboBox& combo) { combo.m_lstItemData.RemoveAll(); }

CPoint UnpackPoint(long long point) {
    POINT unpacked{};
    std::memcpy(&unpacked, &point, sizeof(unpacked));
    return CPoint(unpacked);
}

using RibbonElements = CArray<CMFCRibbonBaseElement*, CMFCRibbonBaseElement*&>;
}

extern "C" void MS_ABI impl__GetElementsByID_CMFCRibbonBar__QEAAXIAEAV__CArray_PEAVCMFCRibbonBaseElement__PEAV1____Z(
    CMFCRibbonBar* bar, UINT id, RibbonElements& elements);

extern "C" void MS_ABI impl__CopyFrom_CMFCRibbonEdit__UEAAXAEBVCMFCRibbonBaseElement___Z(void*,const CMFCRibbonBaseElement*);
extern "C" int MS_ABI impl__SetACCData_CMFCRibbonEdit__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z(void*,CWnd*,CAccessibilityData*);
extern "C" void MS_ABI impl__OnLButtonDown_CMFCRibbonBaseElement__MEAAXVCPoint___Z(CMFCRibbonBaseElement*,long long);
namespace {
class RibbonComboList final : public openmfc::detail::mfccore::DropDownListBox {
public:
    explicit RibbonComboList(CMFCRibbonComboBox& combo) : m_combo(combo) {}
    ~RibbonComboList() override { m_combo.OnListClosed(this); }
    void OnChangeHot(int) override { if (m_combo.m_pPopupMenu == this) m_combo.OnListHighlight(selection); }
    void OnChooseItem(UINT command) override { openmfc::ribbon_side::VSlot<void (MS_ABI*)(void*,int)>(&m_combo,0x550)(&m_combo,ItemIndex(command)); }
    void OnDrawItem(CDC* dc, CMFCToolBarMenuButton* item, BOOL hot) override {
        if (!openmfc::ribbon_side::VSlot<BOOL (MS_ABI*)(void*,CDC*,int,CMFCToolBarMenuButton*,BOOL)>(&m_combo,0x560)(&m_combo,dc,ItemIndex(item->m_nID),item,hot)) {
            DropDownListBox::OnDrawItem(dc, item, hot);
        }
    }
    CSize OnGetItemSize(CDC* dc, CMFCToolBarMenuButton* item, CSize sizeDefault) override {
        CSize size; openmfc::ribbon_side::VSlot<CSize* (MS_ABI*)(void*,CSize*,CDC*,int,CMFCToolBarMenuButton*,CSize)>(&m_combo,0x568)(&m_combo,&size,dc,ItemIndex(item->m_nID),item,sizeDefault);
        return size.cx && size.cy ? size : sizeDefault;
    }
private:
    static int ItemIndex(UINT command) { return static_cast<int>(0xffffff38u - command); }
    CMFCRibbonComboBox& m_combo;
};

LRESULT CALLBACK RibbonComboEditProc(HWND window, UINT message, WPARAM wp, LPARAM lp, UINT_PTR id, DWORD_PTR data) {
    auto& combo = *reinterpret_cast<CMFCRibbonComboBox*>(data);
    if (message == WM_NCDESTROY) {
        ::RemoveWindowSubclass(window, RibbonComboEditProc, id);
        if (combo.m_pWndEdit && combo.m_pWndEdit->GetSafeHwnd() == window) combo.m_pWndEdit->Detach();
    } else if ((message == WM_KEYDOWN && wp == VK_F4) || (message == WM_SYSKEYDOWN && wp == VK_DOWN)) {
        if (combo.m_pPopupMenu) combo.CloseDropDown();
        else openmfc::ribbon_side::VSlot<void (MS_ABI*)(void*)>(&combo,0x540)(&combo);
        return 0;
    } else if (message == WM_KEYDOWN && wp == VK_RETURN) {
        combo.SyncEditText();
        const int index = combo.FindItem(combo.GetEditText());
        if (index >= 0) openmfc::ribbon_side::VSlot<void (MS_ABI*)(void*,int)>(&combo,0x550)(&combo,index);
        return 0;
    }
    return ::DefSubclassProc(window, message, wp, lp);
}
}

CMFCRibbonComboBox::CMFCRibbonComboBox(UINT id, BOOL hasEditBox, int width, const wchar_t* label, int image)
    : CMFCRibbonEdit(id, width == -1 ? 108 : width, label, image) {
    m_bHasEditBox = hasEditBox; m_bHasDropDownList = TRUE; m_nMenuArrowMargin = 3;
    m_iSelIndex = -1; m_nDropDownHeight = 150; m_bResizeDropDownList = TRUE;
    m_nID = id;
    OpenMfcInstallRetailVft_CMFCRibbonComboBox(this);

}

CMFCRibbonComboBox::~CMFCRibbonComboBox() {
    OpenMfcInstallRetailVft_CMFCRibbonComboBox(this);
    CloseDropDown();
    DestroyEditWindow();
    ClearItemData(*this);
}

CRuntimeClass* PASCAL CMFCRibbonComboBox::GetThisClass() {
    return impl__GetThisClass_CMFCRibbonComboBox__SAPEAUCRuntimeClass__XZ();
}
CRuntimeClass* CMFCRibbonComboBox::GetRuntimeClass() const { return GetThisClass(); }

INT_PTR CMFCRibbonComboBox::AddItem(const wchar_t* text, DWORD_PTR data) {
    if (!text) AfxThrowInvalidArgException();
    if (FindItem(text) < 0) {
        CloseDropDown(); m_lstItems.AddTail(CString(text)); m_lstItemData.AddTail(data);
    }
    return GetCount() - 1;
}

INT_PTR CMFCRibbonComboBox::GetCount() const { return m_lstItems.GetCount(); }

const wchar_t* CMFCRibbonComboBox::GetItem(int index) const {
    if (index == -1) index = m_iSelIndex;
    if (index < 0) return nullptr;
    auto pos = m_lstItems.FindIndex(index);
    if (pos == CList<CString, const CString&>::POSITION(nullptr)) return nullptr;
    return const_cast<CStringList&>(m_lstItems).GetNext(pos).GetString();
}

DWORD_PTR CMFCRibbonComboBox::GetItemData(int index) const {
    if (const auto* item = FindData(*this, index == -1 ? m_iSelIndex : index)) return *item;
    return 0;
}

int CMFCRibbonComboBox::FindItem(const wchar_t* text) const {
    if (!text) {
        impl__AfxThrowInvalidArgException__YAXXZ();
        return -1;
    }
    int index = 0;
    for (auto pos = m_lstItems.GetHeadPosition(); pos != CList<CString, const CString&>::POSITION(nullptr); ++index) {
        if (m_lstItems.GetNext(pos).CompareNoCase(text) == 0) return index;
    }
    return -1;
}

BOOL CMFCRibbonComboBox::ApplySelection(int index) {
    if (index >= GetCount()) return FALSE;
    m_iSelIndex = (std::max)(-1, index);
    SetEditText(GetItem(m_iSelIndex));
    return TRUE;
}

BOOL CMFCRibbonComboBox::SelectItem(int index) {
    if(!ApplySelection(index)) return FALSE;
    if(!m_bDontNotify) if(auto* bar=GetTopLevelRibbonBar()) {
        RibbonElements peers;
        impl__GetElementsByID_CMFCRibbonBar__QEAAXIAEAV__CArray_PEAVCMFCRibbonBaseElement__PEAV1____Z(bar,GetID(),peers);
        for(INT_PTR i=0;i<peers.GetSize();++i) if(auto* element=peers[i]; element && element!=this && element->IsKindOf(GetThisClass())) {
            element->m_bDontNotify=TRUE; static_cast<CMFCRibbonComboBox*>(element)->SelectItem(index); element->m_bDontNotify=FALSE;
        }
    }
    openmfc::ribbon_side::CallRedraw(this); return TRUE;
}

BOOL CMFCRibbonComboBox::SelectItem(DWORD_PTR data) {
    int index = 0;
    for (auto pos = m_lstItemData.GetHeadPosition(); pos.pNode; ++index) {
        if (m_lstItemData.GetNext(pos) == data) return SelectItem(index);
    }
    return FALSE;
}

BOOL CMFCRibbonComboBox::SelectItem(const wchar_t* text) {
    const int index = FindItem(text);
    return index >= 0 && SelectItem(index);
}

BOOL CMFCRibbonComboBox::DeleteItem(int index) {
    // Retail mfc140u RVA 0xf5f40 removes list nodes without disposing item data.
    if(index<0 || index>=m_lstItems.GetCount()) return FALSE;
    auto item=m_lstItems.FindIndex(index); if(!item.pNode) return FALSE;
    m_lstItems.RemoveAt(item);
    if(index>=m_lstItemData.GetCount()) return FALSE;
    auto data=m_lstItemData.FindIndex(index); if(!data.pNode) return FALSE;
    m_lstItemData.RemoveAt(data);
    if(index==m_iSelIndex) SelectItem((std::min)(index,static_cast<int>(m_lstItems.GetCount())-1));
    return TRUE;
}

void CMFCRibbonComboBox::RemoveAllItems() {
    openmfc::ribbon_side::VSlot<void (MS_ABI*)(void*)>(this,0x558)(this);
    m_lstItems.RemoveAll(); m_lstItemData.RemoveAll(); m_strEdit.Empty(); m_iSelIndex=-1;
    openmfc::ribbon_side::CallRedraw(this);
}

void CMFCRibbonComboBox::ReleaseItemValue(DWORD_PTR value) {
    if (IsKindOf(CMFCRibbonFontComboBox::GetThisClass())) static_cast<CMFCRibbonFontComboBox*>(this)->ReleaseFontItem(value);
}

DWORD_PTR CMFCRibbonComboBox::CopyItemValue(const CMFCRibbonComboBox& source, DWORD_PTR value) const {
    if (IsKindOf(CMFCRibbonFontComboBox::GetThisClass())) return static_cast<const CMFCRibbonFontComboBox*>(this)->CopyFontItem(source,value);
    return value;
}

void CMFCRibbonComboBox::ClearItemValues() {
    for (auto pos = m_lstItemData.GetHeadPosition(); pos.pNode;) {
        DWORD_PTR& value = m_lstItemData.GetNext(pos); ReleaseItemValue(value); value = 0;
    }
}

BOOL CMFCRibbonComboBox::OnDrawDropListItem(CDC*, int, CMFCToolBarMenuButton*, BOOL) {
    return FALSE;
}

CSize CMFCRibbonComboBox::OnGetDropListItemSize(CDC*, int, CMFCToolBarMenuButton*, CSize) {
    return CSize(0, 0);
}

void CMFCRibbonComboBox::SetEditText(const wchar_t* text) {
    m_strEdit = text ? text : L"";
    if (m_pWndEdit && m_pWndEdit->GetSafeHwnd()) {
        ::SetWindowTextW(m_pWndEdit->GetSafeHwnd(), m_strEdit);
    }
    if (auto* bar = GetTopLevelRibbonBar(); bar && bar->GetSafeHwnd()) {
        ::InvalidateRect(bar->GetSafeHwnd(), m_rect, FALSE);
    }
}

void CMFCRibbonComboBox::SyncEditText() {
    const HWND window = m_pWndEdit ? m_pWndEdit->GetSafeHwnd() : nullptr;
    if (!window) return;
    const int length = ::GetWindowTextLengthW(window);
    auto* buffer = m_strEdit.GetBuffer(length + 1);
    m_strEdit.ReleaseBuffer(::GetWindowTextW(window, buffer, length + 1));
}

void CMFCRibbonComboBox::SetID(UINT id) {
    CMFCRibbonBaseElement::SetID(id);
    m_nID = id;
}

extern "C" CSize* MS_ABI impl__GetIntermediateSize_CMFCRibbonComboBox__UEAA_AVCSize__PEAVCDC___Z(CMFCRibbonComboBox*,CSize*,CDC*);
CSize CMFCRibbonComboBox::GetIntermediateSize(CDC* dc) const {
    CSize result; impl__GetIntermediateSize_CMFCRibbonComboBox__UEAA_AVCSize__PEAVCDC___Z(const_cast<CMFCRibbonComboBox*>(this),&result,dc); return result;
}

void CMFCRibbonComboBox::OnDraw(CDC* dc) const {
    const HDC hdc = dc ? dc->GetSafeHdc() : nullptr;
    if (!hdc || m_rect.IsRectEmpty()) return;
    const int saved = ::SaveDC(hdc);
    CRect field = m_rect;
    const CString label = GetText();
    if (!label.IsEmpty()) {
        CRect text(0, 0, 0, 0);
        ::DrawTextW(hdc, label, label.GetLength(), text, DT_CALCRECT | DT_SINGLELINE);
        field.left = (std::min)(m_rectMenu.left, m_rect.left + text.Width() + 8);
        CRect labelRect = m_rect;
        labelRect.right = field.left;
        ::SetBkMode(hdc, TRANSPARENT);
        ::SetTextColor(hdc, ::GetSysColor(COLOR_BTNTEXT));
        ::DrawTextW(hdc, label, label.GetLength(), labelRect, DT_SINGLELINE | DT_VCENTER);
    }
    ::FillRect(hdc, field, ::GetSysColorBrush(COLOR_WINDOW));
    ::FrameRect(hdc, field, ::GetSysColorBrush(COLOR_BTNSHADOW));
    if (!m_pWndEdit || !m_pWndEdit->GetSafeHwnd()) {
        CRect text(field.left + 3, field.top, m_rectMenu.left - 2, field.bottom);
        ::SetBkMode(hdc, TRANSPARENT);
        ::SetTextColor(hdc, ::GetSysColor(COLOR_WINDOWTEXT));
        ::DrawTextW(hdc, m_strEdit, m_strEdit.GetLength(), text,
                    DT_SINGLELINE | DT_VCENTER | DT_NOPREFIX | DT_END_ELLIPSIS);
    }
    RECT arrow = *static_cast<const RECT*>(m_rectMenu);
    ::DrawFrameControl(hdc, &arrow, DFC_SCROLL, DFCS_SCROLLCOMBOBOX | (m_pPopupMenu ? DFCS_PUSHED : 0));
    if (saved) ::RestoreDC(hdc, saved);
}

void CMFCRibbonComboBox::SetRect(CRect rect) {
    CRect arrow = rect;
    arrow.left = (std::max)(rect.left, rect.right - ::GetSystemMetrics(SM_CXVSCROLL));
    if (rect == m_rect && arrow == m_rectMenu && m_pWndEdit && m_pWndEdit->GetSafeHwnd()) return;
    if (rect.IsRectEmpty() && m_pPopupMenu) CloseDropDown();
    m_rect = rect;
    m_rectMenu = arrow;
    UpdateEditWindow();
}

void CMFCRibbonComboBox::UpdateEditWindow() {
    const auto* bar = GetTopLevelRibbonBar();
    const HWND parent = bar ? bar->GetSafeHwnd() : nullptr;
    HWND edit = m_pWndEdit ? m_pWndEdit->GetSafeHwnd() : nullptr;
    if (!m_bHasEditBox || m_rect.IsRectEmpty() || !parent) {
        if (edit) ::ShowWindow(edit, SW_HIDE);
        return;
    }
    if (!edit || ::GetParent(edit) != parent) {
        DestroyEditWindow();
        auto wrapper = std::make_unique<CWnd>();
        edit = ::CreateWindowExW(0, L"EDIT", m_strEdit, WS_CHILD | WS_TABSTOP | ES_AUTOHSCROLL,
                                 0, 0, 0, 0, parent, nullptr, ::GetModuleHandleW(nullptr), nullptr);
        if (!edit) return;
        if (!wrapper->Attach(edit)) {
            ::DestroyWindow(edit);
            return;
        }
        m_pWndEdit = wrapper.release();
        ::SendMessageW(edit, WM_SETFONT, reinterpret_cast<WPARAM>(::GetStockObject(DEFAULT_GUI_FONT)), FALSE);
        ::SetWindowSubclass(edit, RibbonComboEditProc, reinterpret_cast<UINT_PTR>(this), reinterpret_cast<DWORD_PTR>(this));
    }
    CRect editRect = m_rect;
    const CString label = GetText();
    if (!label.IsEmpty()) {
        if (const HDC dc = ::GetDC(parent)) {
            const auto font = ::SelectObject(dc, ::GetStockObject(DEFAULT_GUI_FONT));
            RECT measure{};
            ::DrawTextW(dc, label, label.GetLength(), &measure, DT_CALCRECT | DT_SINGLELINE);
            editRect.left += measure.right + 8;
            if (font) ::SelectObject(dc, font);
            ::ReleaseDC(parent, dc);
        }
    }
    editRect.right = m_rectMenu.left;
    editRect.DeflateRect(2, 2);
    if (editRect.IsRectEmpty()) {
        ::ShowWindow(edit, SW_HIDE);
        return;
    }
    ::SetWindowPos(edit, nullptr, editRect.left, editRect.top, editRect.Width(), editRect.Height(),
                   SWP_NOZORDER | SWP_NOACTIVATE | SWP_SHOWWINDOW);
}

void CMFCRibbonComboBox::DestroyEditWindow() {
    std::unique_ptr<CWnd> edit(m_pWndEdit);
    m_pWndEdit = nullptr;
    if (edit && edit->GetSafeHwnd()) {
        const HWND window = edit->Detach();
        ::RemoveWindowSubclass(window, RibbonComboEditProc, reinterpret_cast<UINT_PTR>(this));
        if (::IsWindow(window)) ::DestroyWindow(window);
    }
}

void CMFCRibbonComboBox::OnLButtonDown(CPoint point) {
    long long packed; std::memcpy(&packed,&point,sizeof(packed));
    impl__OnLButtonDown_CMFCRibbonBaseElement__MEAAXVCPoint___Z(this,packed);
    if(!m_rectMenu.PtInRect(point) && m_bHasEditBox) return;
    if(!openmfc::ribbon_side::VSlot<BOOL (MS_ABI*)(void*)>(this,0x1d8)(this)) openmfc::ribbon_side::VSlot<void (MS_ABI*)(void*)>(this,0x540)(this);
}

HWND CMFCRibbonComboBox::CommandWindow() const {
    auto* bar = GetTopLevelRibbonBar();
    if (!bar) return nullptr;
    return bar->m_hWndOwner ? bar->m_hWndOwner : ::GetParent(bar->GetSafeHwnd());
}

void CMFCRibbonComboBox::OnSelectItem(int index) {
    if (index < 0 || !SelectItem(index)) return;
    if (const HWND owner = CommandWindow(); owner && GetID() && GetID() != UINT(-1)) {
        ::PostMessageW(owner, WM_COMMAND, MAKEWPARAM(GetID(), 0), 0);
    }
}

void CMFCRibbonComboBox::OnListHighlight(int index) {
    if (const HWND owner = CommandWindow(); owner && impl__AFX_WM_ON_HIGHLIGHT_RIBBON_LIST_ITEM__3IA) {
        ::SendMessageW(owner, impl__AFX_WM_ON_HIGHLIGHT_RIBBON_LIST_ITEM__3IA, index, reinterpret_cast<LPARAM>(this));
    }
}

void CMFCRibbonComboBox::DropDownList() {
    auto* bar = GetTopLevelRibbonBar();
    if (!bar || !bar->GetSafeHwnd() || m_rect.IsRectEmpty() || m_pPopupMenu || !GetCount()) return;
    auto list = std::make_unique<RibbonComboList>(*this);
    list->edit = m_pWndEdit;
    list->maxHeight = m_nDropDownHeight;
    list->minWidth = m_rect.Width();
    for (auto pos = m_lstItems.GetHeadPosition(); pos != CList<CString, const CString&>::POSITION(nullptr);) list->AddString(m_lstItems.GetNext(pos));
    list->SetCurSel(m_iSelIndex);
    if (m_bResizeDropDownList) list->EnableVertResize(2 * ::GetSystemMetrics(SM_CYMENU));
    POINT anchor{m_rect.left, m_rect.bottom};
    ::ClientToScreen(bar->GetSafeHwnd(), &anchor);
    list->Track(CPoint(anchor), bar);
    if (list->GetSafeHwnd()) {
        m_pPopupMenu = list.release();
        m_bIsDroppedDown = TRUE;
        auto& state = openmfc::detail::mfccore::g_popupMenuStates.at(m_pPopupMenu);
        state.anchor = *static_cast<const RECT*>(m_rect);
        ::MapWindowPoints(bar->GetSafeHwnd(), nullptr, reinterpret_cast<POINT*>(&state.anchor), 2);
        state.awaitingButtonRelease = true;
        ::InvalidateRect(bar->GetSafeHwnd(), m_rect, FALSE);
    }
}

void CMFCRibbonComboBox::CloseDropDown() {
    if (m_pPopupMenu) m_pPopupMenu->CloseMenu(TRUE);
}

void CMFCRibbonComboBox::OnListClosed(const CMFCPopupMenu* popup) {
    if (m_pPopupMenu != popup) return;
    m_pPopupMenu = nullptr;
    m_bIsDroppedDown = FALSE;
    if (auto* bar = GetTopLevelRibbonBar(); bar && bar->GetSafeHwnd()) {
        ::InvalidateRect(bar->GetSafeHwnd(), m_rect, FALSE);
    }
}

void CMFCRibbonComboBox::CopyFrom(const CMFCRibbonComboBox& source) {
    impl__CopyFrom_CMFCRibbonEdit__UEAAXAEBVCMFCRibbonBaseElement___Z(this,&source);
    m_strEdit=source.m_strEdit; m_bHasEditBox=source.m_bHasEditBox;
    DestroyEditWindow();
    m_lstItems.RemoveAll(); m_lstItems.AddTail(const_cast<CStringList*>(&source.m_lstItems));
    m_lstItemData.RemoveAll();
    for(auto pos=source.m_lstItemData.GetHeadPosition();pos.pNode;) m_lstItemData.AddTail(source.m_lstItemData.GetNext(pos));
    m_iSelIndex=source.m_iSelIndex; m_nDropDownHeight=source.m_nDropDownHeight; m_bResizeDropDownList=source.m_bResizeDropDownList;
}

// Retail mfc140u RVA 0xf5a80.
extern "C" void* MS_ABI impl__GetIntermediateSize_CMFCRibbonEdit__UEAA_AVCSize__PEAVCDC___Z(const CMFCRibbonEdit*,void*,CDC*);
// Retail mfc140u RVA 0xf5a80.
// Symbol: ??0CMFCRibbonComboBox@@IEAA@XZ
extern "C" void* MS_ABI impl___0CMFCRibbonComboBox__IEAA_XZ(void* storage) {
    auto* p = new(storage) CMFCRibbonComboBox(0,FALSE);
    p->m_nWidth = p->m_nWidthFloaty = 0; return p;
}

// Retail mfc140u RVA 0xf5930.
// Symbol: ??0CMFCRibbonComboBox@@QEAA@IHHPEB_WH@Z
extern "C" void* MS_ABI impl___0CMFCRibbonComboBox__QEAA_IHHPEB_WH_Z(
    void* storage, UINT id, BOOL hasEditBox, int width, const wchar_t* label, int image) {
    return storage ? new (storage) CMFCRibbonComboBox(id, hasEditBox, width, label, image) : nullptr;
}

// Symbol: ??1CMFCRibbonComboBox@@UEAA@XZ
extern "C" void MS_ABI impl___1CMFCRibbonComboBox__UEAA_XZ(CMFCRibbonComboBox* combo) {
    if (combo) combo->CMFCRibbonComboBox::~CMFCRibbonComboBox();
}

// Retail mfc140u RVA 0xf58e0.
// Symbol: ?CreateObject@CMFCRibbonComboBox@@SAPEAVCObject@@XZ
extern "C" CObject* MS_ABI impl__CreateObject_CMFCRibbonComboBox__SAPEAVCObject__XZ() {
    auto* p = new CMFCRibbonComboBox(0,FALSE); p->m_nWidth = p->m_nWidthFloaty = 0; return p;
}

// Symbol: ?AddItem@CMFCRibbonComboBox@@UEAA_JPEB_W_K@Z
extern "C" INT_PTR MS_ABI impl__AddItem_CMFCRibbonComboBox__UEAA_JPEB_W_K_Z(
    CMFCRibbonComboBox* combo, const wchar_t* text, DWORD_PTR data) {
    return combo ? combo->CMFCRibbonComboBox::AddItem(text, data) : -1;
}

// Base version has no item-data destructor callback.
// Symbol: ?ClearData@CMFCRibbonComboBox@@MEAAXXZ
extern "C" void MS_ABI impl__ClearData_CMFCRibbonComboBox__MEAAXXZ(CMFCRibbonComboBox*) {}

// Retail mfc140u RVA 0xf5b50.
// Symbol: ?CommonInit@CMFCRibbonComboBox@@IEAAXXZ
extern "C" void MS_ABI impl__CommonInit_CMFCRibbonComboBox__IEAAXXZ(CMFCRibbonComboBox* combo) {
    combo->m_bHasDropDownList=TRUE; combo->m_iSelIndex=-1; combo->m_nDropDownHeight=150;
    combo->m_bHasEditBox=FALSE; combo->m_bResizeDropDownList=TRUE; combo->m_nMenuArrowMargin=3;
}

// Retail mfc140u RVA 0xf6400.
// Symbol: ?CopyFrom@CMFCRibbonComboBox@@MEAAXAEBVCMFCRibbonBaseElement@@@Z
extern "C" void MS_ABI impl__CopyFrom_CMFCRibbonComboBox__MEAAXAEBVCMFCRibbonBaseElement___Z(
    CMFCRibbonComboBox* combo, const CMFCRibbonBaseElement* source) {
    if (combo && source) {
        combo->CMFCRibbonComboBox::CopyFrom(*static_cast<const CMFCRibbonComboBox*>(source));
    }
}

// Retail mfc140u RVA 0xf6000.
// Symbol: ?DeleteItem@CMFCRibbonComboBox@@QEAAH_K@Z
extern "C" BOOL MS_ABI impl__DeleteItem_CMFCRibbonComboBox__QEAAH_K_Z(CMFCRibbonComboBox* combo, DWORD_PTR data) {
    if (!combo) return FALSE;
    int index = 0;
    for (auto pos = combo->m_lstItemData.GetHeadPosition(); pos.pNode; ++index) {
        if (combo->m_lstItemData.GetNext(pos) == data) return combo->DeleteItem(index);
    }
    return FALSE;
}

// Retail mfc140u RVA 0xf5f40.
// Symbol: ?DeleteItem@CMFCRibbonComboBox@@QEAAHH@Z
extern "C" BOOL MS_ABI impl__DeleteItem_CMFCRibbonComboBox__QEAAHH_Z(CMFCRibbonComboBox* combo, int index) {
    return combo && combo->DeleteItem(index);
}

// Retail mfc140u RVA 0xf6030.
// Symbol: ?DeleteItem@CMFCRibbonComboBox@@QEAAHPEB_W@Z
extern "C" BOOL MS_ABI impl__DeleteItem_CMFCRibbonComboBox__QEAAHPEB_W_Z(CMFCRibbonComboBox* combo, const wchar_t* text) {
    return combo && combo->DeleteItem(combo->FindItem(text));
}

// Symbol: ?DropDownList@CMFCRibbonComboBox@@MEAAXXZ
extern "C" void MS_ABI impl__DropDownList_CMFCRibbonComboBox__MEAAXXZ(CMFCRibbonComboBox* combo) {
    if (combo) combo->CMFCRibbonComboBox::DropDownList();
}

// Symbol: ?FindItem@CMFCRibbonComboBox@@QEBAHPEB_W@Z
extern "C" int MS_ABI impl__FindItem_CMFCRibbonComboBox__QEBAHPEB_W_Z(const CMFCRibbonComboBox* combo, const wchar_t* text) {
    return combo ? combo->FindItem(text) : -1;
}

// Retail mfc140u RVA 0xf60e0.
// Symbol: ?GetIntermediateSize@CMFCRibbonComboBox@@UEAA?AVCSize@@PEAVCDC@@@Z
extern "C" CSize* MS_ABI impl__GetIntermediateSize_CMFCRibbonComboBox__UEAA_AVCSize__PEAVCDC___Z(
    CMFCRibbonComboBox* combo, CSize* result, CDC* dc) {
    impl__GetIntermediateSize_CMFCRibbonEdit__UEAA_AVCSize__PEAVCDC___Z(combo,result,dc);
    result->cx+=2*combo->m_nMenuArrowMargin+1+openmfc::ribbon_side::VSlot<int (MS_ABI*)(const void*)>(combo,0x490)(combo); return result;
}

// Symbol: ?GetItem@CMFCRibbonComboBox@@QEBAPEB_WH@Z
extern "C" const wchar_t* MS_ABI impl__GetItem_CMFCRibbonComboBox__QEBAPEB_WH_Z(const CMFCRibbonComboBox* combo, int index) {
    return combo ? combo->GetItem(index) : nullptr;
}

// Symbol: ?GetItemData@CMFCRibbonComboBox@@QEBA_KH@Z
extern "C" DWORD_PTR MS_ABI impl__GetItemData_CMFCRibbonComboBox__QEBA_KH_Z(const CMFCRibbonComboBox* combo, int index) {
    return combo ? combo->GetItemData(index) : 0;
}

// Symbol: ?OnAfterChangeRect@CMFCRibbonComboBox@@MEAAXPEAVCDC@@@Z
extern "C" void MS_ABI impl__OnAfterChangeRect_CMFCRibbonComboBox__MEAAXPEAVCDC___Z(CMFCRibbonComboBox* combo, CDC*) {
    if (combo) combo->SetRect(combo->GetRect());
}

// Symbol: ?OnDraw@CMFCRibbonComboBox@@MEAAXPEAVCDC@@@Z
extern "C" void MS_ABI impl__OnDraw_CMFCRibbonComboBox__MEAAXPEAVCDC___Z(CMFCRibbonComboBox* combo, CDC* dc) {
    if (combo) combo->CMFCRibbonComboBox::OnDraw(dc);
}

// The default list renderer handles rows when the combo supplies no override.
// Symbol: ?OnDrawDropListItem@CMFCRibbonComboBox@@MEAAHPEAVCDC@@HPEAVCMFCToolBarMenuButton@@H@Z
extern "C" BOOL MS_ABI impl__OnDrawDropListItem_CMFCRibbonComboBox__MEAAHPEAVCDC__HPEAVCMFCToolBarMenuButton__H_Z(
    void*, void*, int, void*, int) { return FALSE; }

// Symbol: ?OnGetDropListItemSize@CMFCRibbonComboBox@@MEAA?AVCSize@@PEAVCDC@@HPEAVCMFCToolBarMenuButton@@V2@@Z
extern "C" CSize* MS_ABI impl__OnGetDropListItemSize_CMFCRibbonComboBox__MEAA_AVCSize__PEAVCDC__HPEAVCMFCToolBarMenuButton__V2__Z(
    void*, CSize* result, void*, int, void*, long long) {
    if (result) *result = CSize(0, 0);
    return result;
}

// Retail mfc140u RVA 0xf6390.
// Symbol: ?OnLButtonDown@CMFCRibbonComboBox@@MEAAXVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonDown_CMFCRibbonComboBox__MEAAXVCPoint___Z(CMFCRibbonComboBox* combo, long long point) {
    if (combo) combo->CMFCRibbonComboBox::OnLButtonDown(UnpackPoint(point));
}

// Symbol: ?OnLButtonUp@CMFCRibbonComboBox@@MEAAXVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonUp_CMFCRibbonComboBox__MEAAXVCPoint___Z(CMFCRibbonComboBox*, long long) {}

// Symbol: ?OnSelectItem@CMFCRibbonComboBox@@UEAAXH@Z
extern "C" void MS_ABI impl__OnSelectItem_CMFCRibbonComboBox__UEAAXH_Z(CMFCRibbonComboBox* combo, int index) {
    if (combo) combo->CMFCRibbonComboBox::OnSelectItem(index);
}

// Retail mfc140u RVA 0xf5cd0.
// Symbol: ?RemoveAllItems@CMFCRibbonComboBox@@QEAAXXZ
extern "C" void MS_ABI impl__RemoveAllItems_CMFCRibbonComboBox__QEAAXXZ(CMFCRibbonComboBox* combo) {
    if (combo) combo->RemoveAllItems();
}

// Symbol: ?SelectItem@CMFCRibbonComboBox@@QEAAH_K@Z
extern "C" BOOL MS_ABI impl__SelectItem_CMFCRibbonComboBox__QEAAH_K_Z(CMFCRibbonComboBox* combo, DWORD_PTR data) {
    return combo && combo->SelectItem(data);
}

// Symbol: ?SelectItem@CMFCRibbonComboBox@@QEAAHH@Z
extern "C" BOOL MS_ABI impl__SelectItem_CMFCRibbonComboBox__QEAAHH_Z(CMFCRibbonComboBox* combo, int index) {
    return combo && combo->SelectItem(index);
}

// Symbol: ?SelectItem@CMFCRibbonComboBox@@QEAAHPEB_W@Z
extern "C" BOOL MS_ABI impl__SelectItem_CMFCRibbonComboBox__QEAAHPEB_W_Z(CMFCRibbonComboBox* combo, const wchar_t* text) {
    return combo && combo->SelectItem(text);
}

// Retail mfc140u RVA 0xf6bb0.
// Symbol: ?SetACCData@CMFCRibbonComboBox@@MEAAHPEAVCWnd@@AEAVCAccessibilityData@@@Z
extern "C" BOOL MS_ABI impl__SetACCData_CMFCRibbonComboBox__MEAAHPEAVCWnd__AEAVCAccessibilityData___Z(
    CMFCRibbonComboBox* combo, CWnd* parent, CAccessibilityData* data) {
    impl__SetACCData_CMFCRibbonEdit__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z(combo,parent,data);
    data->m_nAccRole=ROLE_SYSTEM_COMBOBOX;
    if(!combo->m_bHasEditBox) data->m_bAccState=STATE_SYSTEM_READONLY;
    if(combo->m_bIsDisabled) data->m_bAccState=STATE_SYSTEM_UNAVAILABLE;
    return TRUE;
}

// Symbol: ?SetDropDownHeight@CMFCRibbonComboBox@@QEAAXH@Z
extern "C" void MS_ABI impl__SetDropDownHeight_CMFCRibbonComboBox__QEAAXH_Z(CMFCRibbonComboBox* combo, int height) {
    if (combo) combo->SetDropDownHeight(height);
}
