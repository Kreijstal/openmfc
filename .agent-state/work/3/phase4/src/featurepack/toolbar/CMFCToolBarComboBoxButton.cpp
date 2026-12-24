// CMFCToolBarComboBoxButton: a toolbar button with a combo box window.
//
// The button keeps the items itself, so that it also works without a window
// (on the customize page and while it is copied or stored). In the flat look
// the combo window is hidden: the button draws the box, and a separate edit
// window shows the text of an editable combo box.

#define OPENMFC_APPCORE_IMPL

#include "ToolBarControlMembers.h"
#include "detail/CbarcoreSupport.h"
#include "detail/MfccoreSupport.h"
#include "detail/ToolBarComboSupport.h"
#include "detail/ToolBarControlArchive.h"

#include <algorithm>
#include <cstddef>
#include <cwchar>
#include <new>
#include <utility>
#include <vector>

extern "C" std::int32_t impl__m_bFlat_CMFCToolBarComboBoxButton__1HA;
extern "C" std::int32_t impl__m_bCenterVert_CMFCToolBarComboBoxButton__1HA;
extern "C" std::int32_t impl__m_bCustomizeMode_CMFCToolBar__1HA;
extern "C" unsigned char impl__afxGlobalData__3UAFX_GLOBAL_DATA__A[720];
extern "C" void MS_ABI impl__Initialize_AFX_GLOBAL_DATA__QEAAXXZ(void* pThis);
extern "C" unsigned long MS_ABI impl__GetHotTextColor_CMFCToolBar__SAKXZ();
extern "C" int MS_ABI impl__GetCommandButtons_CMFCToolBar__SAHIAEAVCObList___Z(unsigned int uiCmd, CObList* pLstButtons);
extern "C" CSize* MS_ABI impl__Size_CMenuImages__SA_AVCSize__XZ(CSize* result);
extern "C" void MS_ABI impl__CopyFrom_CMFCToolBarButton__UEAAXAEBV1__Z(void* pThis, const CMFCToolBarButton* pSrc);
extern "C" SIZE* MS_ABI impl__OnCalculateSize_CMFCToolBarButton__UEAA_AUtagSIZE__PEAVCDC__AEBVCSize__H_Z(
    CMFCToolBarButton* pThis, SIZE* pRet, CDC* pDC, const SIZE* pSizeDefault, int bHorz);
extern "C" void MS_ABI impl__OnChangeParentWnd_CMFCToolBarButton__UEAAXPEAVCWnd___Z(CMFCToolBarButton* pThis, CWnd* pWndParent);
extern "C" void MS_ABI impl__OnDraw_CMFCToolBarButton__UEAAXPEAVCDC__AEBVCRect__PEAVCMFCToolBarImages__HHHHH_Z(
    CMFCToolBarButton* pThis, CDC* pDC, const RECT* pRect, CMFCToolBarImages* pImages,
    int bHorz, int bCustomizeMode, int bHighlight, int bDrawBorder, int bGrayDisabledButtons);
extern "C" int MS_ABI impl__OnDrawOnCustomizeList_CMFCToolBarButton__UEAAHPEAVCDC__AEBVCRect__H_Z(
    CMFCToolBarButton* pThis, CDC* pDC, const RECT* pRect, int bSelected);
extern "C" int MS_ABI impl__SetACCData_CMFCToolBarButton__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z(
    CMFCToolBarButton* pThis, CWnd* pParent, CAccessibilityData* pData);
extern "C" int MS_ABI impl__AddTool_CToolTipCtrl__QEAAHPEAVCWnd__PEB_WPEBUtagRECT___K_Z(
    CToolTipCtrl* pThis, CWnd* pWnd, const wchar_t* lpszText, const RECT* lpRectTool, unsigned __int64 nIDTool);
extern "C" void MS_ABI impl__FillSolidRect_CDC__QEAAXPEBUtagRECT__K_Z(CDC* pThis, const RECT* lpRect, unsigned long clr);
extern "C" void MS_ABI impl__Draw3dRect_CDC__QEAAXPEBUtagRECT__KK_Z(CDC* pThis, const RECT* lpRect, unsigned long clrTopLeft, unsigned long clrBottomRight);
extern "C" void MS_ABI impl__Initialize_CMFCToolBarComboBoxButton__IEAAXXZ(CMFCToolBarComboBoxButton* pThis);
extern "C" void* MS_ABI impl___2_YAPEAX_K_Z(std::size_t size);
extern "C" void* MS_ABI impl___0CMFCToolBarComboBoxEdit__QEAA_AEAVCMFCToolBarComboBoxButton___Z(void*, void*);

namespace {

using openmfc::detail::toolbar::ComboBoxButtonMembers;

using ItemDataList = CList<DWORD_PTR, DWORD_PTR>;

struct ComboMembers : ComboBoxButtonMembers {
    CStringList m_lstItems;
    ItemDataList m_lstItemData;
};
static_assert(sizeof(ComboMembers) == sizeof(CMFCToolBarComboBoxButton));

ComboMembers& Own(CMFCToolBarComboBoxButton& button) { return reinterpret_cast<ComboMembers&>(button); }
const ComboMembers& Own(const CMFCToolBarComboBoxButton& button) { return reinterpret_cast<const ComboMembers&>(button); }
ComboMembers& Own(CMFCToolBarComboBoxButton* button) { return Own(*button); }
const ComboMembers& Own(const CMFCToolBarComboBoxButton* button) { return Own(*button); }

// The first members of the public structure AFX_GLOBAL_DATA (afxglobals.h).
struct GlobalData {
    BOOL m_bInitialized, m_bUseSystemFont, m_bDontReduceFontHeight, m_bInSettingChange;
    HBRUSH hbrBtnHilite, hbrBtnShadow, hbrWindow;
    COLORREF clrBtnFace, clrBtnShadow, clrBtnHilite, clrBtnText, clrWindowFrame, clrBtnDkShadow, clrBtnLight;
    COLORREF clrGrayedText, clrHilite, clrTextHilite;
    COLORREF clrHotLinkNormalText, clrHotLinkHoveredText, clrHotLinkVisitedText;
    COLORREF clrBarWindow, clrBarFace, clrBarShadow, clrBarHilite, clrBarDkShadow, clrBarLight, clrBarText;
    COLORREF clrWindow, clrWindowText, clrCaptionText, clrMenuText;
    COLORREF clrActiveCaption, clrInactiveCaption, clrInactiveCaptionText;
    COLORREF clrActiveCaptionGradient, clrInactiveCaptionGradient, clrActiveBorder, clrInactiveBorder;
    CBrush brBtnFace, brHilite, brLight, brBlack, brActiveCaption, brInactiveCaption, brWindow, brBarFace;
    CPen penHilite, penBarFace, penBarShadow;
    HCURSOR m_hcurStretch, m_hcurStretchVert, m_hcurHand, m_hcurSizeAll, m_hcurMoveTab, m_hcurNoMoveTab;
    HICON m_hiconTool, m_hiconLink, m_hiconColors;
    SIZE m_sizeSmallIcon;
    CFont fontRegular;
};

GlobalData& Global() {
    auto& data = reinterpret_cast<GlobalData&>(impl__afxGlobalData__3UAFX_GLOBAL_DATA__A);
    if (!data.m_bInitialized) {
        impl__Initialize_AFX_GLOBAL_DATA__QEAAXXZ(&data);
        data.m_bInitialized = TRUE;
    }
    return data;
}

constexpr DWORD kWindowStyle = WS_CHILD | WS_VISIBLE | WS_VSCROLL;
constexpr DWORD kEditStyle = WS_CHILD | WS_VISIBLE | ES_AUTOHSCROLL | ES_WANTRETURN;
constexpr DWORD kComboTypeMask = CBS_SIMPLE | CBS_DROPDOWN | CBS_DROPDOWNLIST;
constexpr UINT kDisabled = TBSTATE_ENABLED << 16;    // TBBS_DISABLED of the public headers
constexpr int kDefaultWidth = 150;
constexpr int kDefaultDropDownHeight = 150;
constexpr int kHorzMargin = 1;     // between the button and the combo box
constexpr int kBorder = 2;         // of the drawn box
constexpr int kEditInset = 3;
constexpr int kTextInset = 4;
constexpr int kArrowMargin = 5;    // the arrow button is wider than its image

bool IsFlat() { return impl__m_bFlat_CMFCToolBarComboBoxButton__1HA != FALSE; }
bool HasWindow(const CWnd* window) { return window && window->GetSafeHwnd(); }
DWORD ComboType(const ComboMembers& own) { return own.m_dwStyle & kComboTypeMask; }
bool HasLabelBelow(const CMFCToolBarButton& button) { return button.m_bTextBelow && !button.m_strText.IsEmpty(); }

int ArrowButtonWidth() {
    CSize image(0, 0);
    impl__Size_CMenuImages__SA_AVCSize__XZ(&image);
    return image.cx + kArrowMargin;
}

CString WindowText(const CWnd& window) {
    CString text;
    const int length = ::GetWindowTextLengthW(window.GetSafeHwnd());
    ::GetWindowTextW(window.GetSafeHwnd(), text.GetBuffer(length), length + 1);
    text.ReleaseBuffer();
    return text;
}

void SetWindowText(const CWnd& window, const CString& text) { ::SetWindowTextW(window.GetSafeHwnd(), text); }

// Also sends no messages for a window that already is in this state.
void Show(CWnd* window, bool show) {
    if (HasWindow(window)) ::ShowWindow(window->GetSafeHwnd(), show ? SW_SHOWNOACTIVATE : SW_HIDE);
}

void SetFont(const CWnd& window) {
    ::SendMessageW(window.GetSafeHwnd(), WM_SETFONT, reinterpret_cast<WPARAM>(Global().fontRegular.m_hObject), TRUE);
}

void ReleaseWindow(CWnd* window) {
    if (!window) return;
    window->DestroyWindow();
    delete window;
}

void ReleaseWindows(ComboMembers& own) {
    ReleaseWindow(std::exchange(own.m_pWndCombo, nullptr));
    ReleaseWindow(std::exchange(own.m_pWndEdit, nullptr));
}

// The part of the toolbar behind the hidden combo window.
void RepaintBox(const ComboMembers& own) {
    if (!HasWindow(own.m_pWndCombo)) return;
    if (const HWND parent = ::GetParent(own.m_pWndCombo->GetSafeHwnd())) {
        ::InvalidateRect(parent, own.m_rectCombo, TRUE);
        ::UpdateWindow(parent);
    }
}

void ShowTextInEdit(const ComboMembers& own) {
    if (HasWindow(own.m_pWndEdit) && WindowText(*own.m_pWndEdit) != own.m_strEdit)
        SetWindowText(*own.m_pWndEdit, own.m_strEdit);
}

// The buttons of all toolbars with a command, null for those without a combo box.
std::vector<CMFCToolBarComboBoxButton*> ButtonsOfCommand(UINT command) {
    CObList list;
    impl__GetCommandButtons_CMFCToolBar__SAHIAEAVCObList___Z(command, &list);
    std::vector<CMFCToolBarComboBoxButton*> buttons;
    for (auto position = list.GetHeadPosition(); position != nullptr;) {
        CObject* object = list.GetNext(position);
        const bool isCombo = object && object->IsKindOf(RUNTIME_CLASS(CMFCToolBarComboBoxButton));
        buttons.push_back(isCombo ? static_cast<CMFCToolBarComboBoxButton*>(object) : nullptr);
    }
    return buttons;
}

void FillWindow(const ComboMembers& own) {
    CComboBox& combo = *own.m_pWndCombo;
    combo.ResetContent();
    auto data = own.m_lstItemData.GetHeadPosition();
    for (auto position = own.m_lstItems.GetHeadPosition(); position != nullptr;) {
        const int index = combo.AddString(own.m_lstItems.GetNext(position));
        const DWORD_PTR value = data != nullptr ? own.m_lstItemData.GetNext(data) : 0;
        combo.SetItemData(index, value);
    }
}

void TakeItemsFromWindow(ComboMembers& own) {
    own.m_lstItems.RemoveAll();
    own.m_lstItemData.RemoveAll();
    for (int i = 0; i < own.m_pWndCombo->GetCount(); ++i) {
        CString text;
        own.m_pWndCombo->GetLBText(i, text);
        own.m_lstItems.AddTail(text);
        own.m_lstItemData.AddTail(own.m_pWndCombo->GetItemData(i));
    }
}

// Adds a new item to the window or finds the existing one, and selects it.
void AddItemToWindow(CComboBox& combo, const wchar_t* text, DWORD_PTR data, int position) {
    int index = static_cast<int>(::SendMessageW(combo.GetSafeHwnd(), CB_FINDSTRINGEXACT, static_cast<WPARAM>(-1),
                                                reinterpret_cast<LPARAM>(text)));
    if (index == CB_ERR) index = position < 0 ? combo.AddString(text) : combo.InsertString(position, text);
    combo.SetCurSel(index);
    combo.SetItemData(index, data);
    ::SendMessageW(combo.GetSafeHwnd(), CB_SETEDITSEL, 0, MAKELPARAM(-1, 0));
}

// The first item is the text of the button until another text is set.
void TakeFirstText(ComboMembers& own, const wchar_t* text) {
    if (!own.m_strEdit.IsEmpty()) return;
    own.m_strEdit = text;
    if (HasWindow(own.m_pWndEdit)) SetWindowText(*own.m_pWndEdit, own.m_strEdit);
}

int FindData(const ComboMembers& own, DWORD_PTR data) {
    int index = 0;
    for (auto position = own.m_lstItemData.GetHeadPosition(); position != nullptr; ++index)
        if (own.m_lstItemData.GetNext(position) == data) return index;
    return CB_ERR;
}

// The user or the program changed the text of the edit window.
void OnTextChanged(CMFCToolBarComboBoxButton& button) {
    ComboMembers& own = Own(button);
    // The combo window still has the text before the change.
    own.m_strEdit = WindowText(*own.m_pWndCombo);
    if (HasWindow(own.m_pWndEdit)) {
        const CString text = WindowText(*own.m_pWndEdit);
        CComboBox& combo = *own.m_pWndCombo;
        const int start = combo.GetCurSel() + 1;
        int index = static_cast<int>(::SendMessageW(combo.GetSafeHwnd(), CB_FINDSTRINGEXACT, start,
                                                    reinterpret_cast<LPARAM>(text.GetString())));
        if (index == CB_ERR) index = combo.FindString(start, text);
        if (index != CB_ERR) combo.SetCurSel(index);
        SetWindowText(combo, text);
    }
    for (auto* other : ButtonsOfCommand(button.m_nID)) {
        if (!other || other == &button) continue;
        ComboMembers& members = Own(other);
        members.m_strEdit = own.m_strEdit;
        if (HasWindow(members.m_pWndCombo)) SetWindowText(*members.m_pWndCombo, members.m_strEdit);
    }
}

// The user selected an item, or the program did and wants the same effect.
BOOL OnItemSelected(CMFCToolBarComboBoxButton& button) {
    ComboMembers& own = Own(button);
    const int index = own.m_pWndCombo->GetCurSel();
    if (index < 0) return FALSE;
    own.m_iSelIndex = index;
    own.m_pWndCombo->GetLBText(index, own.m_strEdit);
    if (HasWindow(own.m_pWndEdit)) SetWindowText(*own.m_pWndEdit, own.m_strEdit);
    for (auto* other : ButtonsOfCommand(button.m_nID)) {
        if (!other || other == &button) continue;
        other->SelectItem(own.m_pWndCombo->GetCurSel(), FALSE);
        RepaintBox(Own(other));
    }
    if (HasWindow(own.m_pWndEdit)) ::SetFocus(own.m_pWndEdit->GetSafeHwnd());
    return TRUE;
}

bool IsOwnerDrawn(const CComboBox& combo) {
    return (::GetWindowLongW(combo.GetSafeHwnd(), GWL_STYLE) & (CBS_OWNERDRAWFIXED | CBS_OWNERDRAWVARIABLE)) != 0;
}

void DrawSelectedItem(CComboBox& combo, CDC& dc, const CRect& bounds, bool disabled) {
    DRAWITEMSTRUCT item{};
    item.CtlType = ODT_COMBOBOX;
    item.CtlID = ::GetDlgCtrlID(combo.GetSafeHwnd());
    item.itemID = combo.GetCurSel();
    item.itemState = ODS_COMBOBOXEDIT | (disabled ? ODS_DISABLED : 0);
    item.hwndItem = combo.GetSafeHwnd();
    item.hDC = dc.GetSafeHdc();
    ::CopyRect(&item.rcItem, bounds);
    item.itemData = combo.GetItemData(item.itemID);
    combo.DrawItem(&item);
}

void DrawBox(CMFCToolBarComboBoxButton& button, CDC& dc, COLORREF textColor, bool disabled, bool hot) {
    ComboMembers& own = Own(button);
    GlobalData& global = Global();
    CMFCVisualManager* manager = CMFCVisualManager::GetInstance();

    manager->OnDrawComboBorder(&dc, own.m_rectCombo, disabled, own.m_pWndCombo->GetDroppedState(), hot, &button);

    CRect interior = own.m_rectCombo;
    interior.DeflateRect(kBorder, kBorder);
    impl__FillSolidRect_CDC__QEAAXPEBUtagRECT__K_Z(&dc, interior, disabled ? global.clrBtnFace : global.clrWindow);
    if (disabled)
        impl__Draw3dRect_CDC__QEAAXPEBUtagRECT__KK_Z(&dc, interior, global.clrBarHilite, global.clrBarHilite);

    if (!own.m_rectButton.IsRectEmpty())
        manager->OnDrawComboDropButton(&dc, own.m_rectButton, disabled, own.m_pWndCombo->GetDroppedState(), hot, &button);
    dc.SetTextColor(textColor);

    if (!own.m_pWndEdit && !own.m_strEdit.IsEmpty()) {
        CRect text = own.m_rectCombo;
        text.DeflateRect(kTextInset, kTextInset);
        text.right = own.m_rectButton.left - kBorder;
        if (IsOwnerDrawn(*own.m_pWndCombo)) {
            DrawSelectedItem(*own.m_pWndCombo, dc, text, disabled);
        } else {
            dc.SetTextColor(global.clrWindowText);
            dc.DrawText(own.m_strEdit, own.m_strEdit.GetLength(), text, DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);
            dc.SetTextColor(textColor);
        }
    }
    dc.SetTextColor(textColor);
}

} // namespace


// Symbol: ?AddItem@CMFCToolBarComboBoxButton@@UEAA_JPEB_W_K@Z
INT_PTR CMFCToolBarComboBoxButton::AddItem(const wchar_t* lpszItem, DWORD_PTR dwData) {
    if (!lpszItem) AfxThrowInvalidArgException();
    ComboMembers& own = Own(this);
    if (FindItem(lpszItem) == CB_ERR) {
        own.m_lstItems.AddTail(lpszItem);
        own.m_lstItemData.AddTail(dwData);
    }
    TakeFirstText(own, lpszItem);
    if (HasWindow(own.m_pWndCombo)) AddItemToWindow(*own.m_pWndCombo, lpszItem, dwData, -1);
    return own.m_lstItems.GetCount() - 1;
}
// Symbol: ?AddSortedItem@CMFCToolBarComboBoxButton@@UEAA_JPEB_W_K@Z
INT_PTR CMFCToolBarComboBoxButton::AddSortedItem(const wchar_t* lpszItem, DWORD_PTR dwData) {
    if (!lpszItem) AfxThrowInvalidArgException();
    ComboMembers& own = Own(this);
    INT_PTR result = own.m_lstItems.GetCount() - 1;
    int index = -1;
    if (FindItem(lpszItem) == CB_ERR) {
        // Before the first item that is greater.
        int candidate = 0;
        auto data = own.m_lstItemData.GetHeadPosition();
        auto position = own.m_lstItems.GetHeadPosition();
        for (; position != nullptr; ++candidate) {
            const auto item = position;
            if (Compare(lpszItem, own.m_lstItems.GetNext(position)) < 0) {
                own.m_lstItems.InsertBefore(item, lpszItem);
                own.m_lstItemData.InsertBefore(data, dwData);
                index = candidate;
                break;
            }
            own.m_lstItemData.GetNext(data);
        }
        if (index < 0) {
            own.m_lstItems.AddTail(lpszItem);
            own.m_lstItemData.AddTail(dwData);
        }
        result = candidate;
    }
    TakeFirstText(own, lpszItem);
    if (HasWindow(own.m_pWndCombo)) AddItemToWindow(*own.m_pWndCombo, lpszItem, dwData, index);
    return result;
}
// Symbol: ?Compare@CMFCToolBarComboBoxButton@@UEAAHPEB_W0@Z
int CMFCToolBarComboBoxButton::Compare(const wchar_t* s1, const wchar_t* s2) {
    // Upper case letters come first, although FindItem ignores the case.
    if (!s1 || !s2) return (s1 != nullptr) - (s2 != nullptr);
    return std::wcscmp(s1, s2);
}
// Symbol: ?DeleteItem@CMFCToolBarComboBoxButton@@QEAAHH@Z
BOOL CMFCToolBarComboBoxButton::DeleteItem(int nIndex) {
    ComboMembers& own = Own(this);
    if (nIndex < 0 || nIndex >= own.m_lstItems.GetCount()) return FALSE;
    own.m_lstItems.RemoveAt(own.m_lstItems.FindIndex(nIndex));
    if (const auto data = own.m_lstItemData.FindIndex(nIndex); data != nullptr) own.m_lstItemData.RemoveAt(data);
    if (HasWindow(own.m_pWndCombo)) own.m_pWndCombo->DeleteString(nIndex);
    // The next item takes the place of the selected one, or the last item.
    if (nIndex == own.m_iSelIndex) SelectItem(std::min(nIndex, static_cast<int>(own.m_lstItems.GetCount()) - 1), FALSE);
    return TRUE;
}
// Symbol: ?DeleteItem@CMFCToolBarComboBoxButton@@QEAAH_K@Z
BOOL CMFCToolBarComboBoxButton::DeleteItem(DWORD_PTR dwData) {
    const int index = FindData(Own(this), dwData);
    return index != CB_ERR && DeleteItem(index);
}
// Symbol: ?DeleteItem@CMFCToolBarComboBoxButton@@QEAAHPEB_W@Z
BOOL CMFCToolBarComboBoxButton::DeleteItem(const wchar_t* lpszText) {
    const int index = FindItem(lpszText);
    return (index != CB_ERR) ? DeleteItem(index) : FALSE;
}
// Symbol: ?FindItem@CMFCToolBarComboBoxButton@@QEBAHPEB_W@Z
int CMFCToolBarComboBoxButton::FindItem(const wchar_t* lpszText) const {
    if (!lpszText) AfxThrowInvalidArgException();
    const CStringList& items = Own(this).m_lstItems;
    int index = 0;
    for (auto position = items.GetHeadPosition(); position != nullptr; ++index)
        if (items.GetNext(position).CompareNoCase(lpszText) == 0) return index;
    return CB_ERR;
}
// Symbol: ?GetItem@CMFCToolBarComboBoxButton@@QEBAPEB_WH@Z
const wchar_t* CMFCToolBarComboBoxButton::GetItem(int nIndex) const {
    const ComboMembers& own = Own(this);
    if (nIndex == -1) nIndex = HasWindow(own.m_pWndCombo) ? own.m_pWndCombo->GetCurSel() : own.m_iSelIndex;
    if (nIndex < 0) return nullptr;
    auto position = own.m_lstItems.FindIndex(nIndex);
    // The string belongs to the list, not to a copy of it.
    return position != nullptr ? const_cast<CStringList&>(own.m_lstItems).GetNext(position).GetString() : nullptr;
}
// Symbol: ?GetCount@CMFCToolBarComboBoxButton@@QEBA_JXZ
INT_PTR CMFCToolBarComboBoxButton::GetCount() const {
    return Own(this).m_lstItems.GetCount();
}
// Symbol: ?GetItemData@CMFCToolBarComboBoxButton@@QEBA_KH@Z
DWORD_PTR CMFCToolBarComboBoxButton::GetItemData(int nIndex) const {
    const ComboMembers& own = Own(this);
    if (HasWindow(own.m_pWndCombo)) {
        if (nIndex == -1) nIndex = own.m_pWndCombo->GetCurSel();
        return own.m_pWndCombo->GetItemData(nIndex);
    }
    if (nIndex == -1) nIndex = own.m_iSelIndex;
    if (nIndex < 0) return 0;
    const auto position = own.m_lstItemData.FindIndex(nIndex);
    return position != nullptr ? own.m_lstItemData.GetAt(position) : 0;
}
// Symbol: ?SelectItem@CMFCToolBarComboBoxButton@@QEAAHPEB_W@Z
BOOL CMFCToolBarComboBoxButton::SelectItem(const wchar_t* lpszItem) {
    const int index = FindItem(lpszItem);
    return (index != CB_ERR) ? SelectItem(index, TRUE) : FALSE;
}
// Symbol: ?SelectItem@CMFCToolBarComboBoxButton@@QEAAHHH@Z
BOOL CMFCToolBarComboBoxButton::SelectItem(int nIndex, BOOL bNotify) {
    ComboMembers& own = Own(this);
    if (nIndex >= own.m_lstItems.GetCount()) return FALSE;
    own.m_iSelIndex = nIndex < 0 ? -1 : nIndex;
    if (!HasWindow(own.m_pWndCombo)) return TRUE;

    if (nIndex < 0) own.m_strEdit.Empty();
    else own.m_pWndCombo->GetLBText(nIndex, own.m_strEdit);
    ShowTextInEdit(own);

    if (own.m_pWndCombo->GetCurSel() == nIndex) return TRUE;
    if (own.m_pWndCombo->SetCurSel(nIndex) == CB_ERR) return FALSE;
    if (bNotify) NotifyCommand(CBN_SELENDOK);
    return TRUE;
}
// Symbol: ?SelectItem@CMFCToolBarComboBoxButton@@QEAAH_K@Z
BOOL CMFCToolBarComboBoxButton::SelectItem(DWORD_PTR dwData) {
    const int index = FindData(Own(this), dwData);
    return index != CB_ERR && SelectItem(index);
}
// Symbol: ?SetText@CMFCToolBarComboBoxButton@@QEAAXPEB_W@Z
void CMFCToolBarComboBoxButton::SetText(const wchar_t* lpszText) {
    if (!lpszText) AfxThrowInvalidArgException();
    if (SelectItem(lpszText)) return;
    ComboMembers& own = Own(this);
    own.m_strEdit = lpszText;
    ShowTextInEdit(own);
    if (!IsFlat() && HasWindow(own.m_pWndCombo) && WindowText(*own.m_pWndCombo) != own.m_strEdit) {
        SetWindowText(*own.m_pWndCombo, own.m_strEdit);
        NotifyCommand(CBN_EDITCHANGE);
    }
}
// Static methods
// Symbol: ?GetByCmd@CMFCToolBarComboBoxButton@@SAPEAV1@IH@Z
CMFCToolBarComboBoxButton* CMFCToolBarComboBoxButton::GetByCmd(UINT uiCmd, BOOL bIsFocus) {
    for (auto* button : ButtonsOfCommand(uiCmd)) {
        // Another kind of button with this command is an error of the program.
        if (!button) AfxThrowInvalidArgException();
        if (!bIsFocus || button->HasFocus()) return button;
    }
    return nullptr;
}
// Symbol: ?GetCountAll@CMFCToolBarComboBoxButton@@SAHI@Z
int CMFCToolBarComboBoxButton::GetCountAll(UINT uiCmd) {
    CMFCToolBarComboBoxButton* pButton = GetByCmd(uiCmd, FALSE);
    return pButton ? static_cast<int>(pButton->GetCount()) : -1;
}
// Symbol: ?GetCurSelAll@CMFCToolBarComboBoxButton@@SAHI@Z
int CMFCToolBarComboBoxButton::GetCurSelAll(UINT uiCmd) {
    const CMFCToolBarComboBoxButton* pButton = GetByCmd(uiCmd, FALSE);
    return pButton ? Own(pButton).m_iSelIndex : -1;
}
// Symbol: ?GetItemAll@CMFCToolBarComboBoxButton@@SAPEB_WIH@Z
const wchar_t* CMFCToolBarComboBoxButton::GetItemAll(UINT uiCmd, int iIndex) {
    CMFCToolBarComboBoxButton* pButton = GetByCmd(uiCmd, FALSE);
    return pButton ? pButton->GetItem(iIndex) : nullptr;
}
// Symbol: ?GetItemDataAll@CMFCToolBarComboBoxButton@@SA_KIH@Z
DWORD_PTR CMFCToolBarComboBoxButton::GetItemDataAll(UINT uiCmd, int iIndex) {
    CMFCToolBarComboBoxButton* pButton = GetByCmd(uiCmd, FALSE);
    return pButton ? pButton->GetItemData(iIndex) : static_cast<DWORD_PTR>(-1);
}
// Symbol: ?GetTextAll@CMFCToolBarComboBoxButton@@SAPEB_WI@Z
const wchar_t* CMFCToolBarComboBoxButton::GetTextAll(UINT uiCmd) {
    const CMFCToolBarComboBoxButton* pButton = GetByCmd(uiCmd, FALSE);
    return pButton ? Own(pButton).m_strEdit.GetString() : nullptr;
}
// Symbol: ?SelectItemAll@CMFCToolBarComboBoxButton@@SAHIPEB_W@Z
BOOL CMFCToolBarComboBoxButton::SelectItemAll(UINT uiCmd, const wchar_t* lpszText) {
    CMFCToolBarComboBoxButton* pButton = GetByCmd(uiCmd, FALSE);
    if (!pButton) return FALSE;
    pButton->SelectItem(lpszText);
    return TRUE;
}
// Symbol: ?SelectItemAll@CMFCToolBarComboBoxButton@@SAHIH@Z
BOOL CMFCToolBarComboBoxButton::SelectItemAll(UINT uiCmd, int nIndex) {
    // The notification of this button selects the item in the others.
    CMFCToolBarComboBoxButton* pButton = GetByCmd(uiCmd, FALSE);
    if (!pButton) return FALSE;
    pButton->SelectItem(nIndex);
    return TRUE;
}
// Symbol: ?SelectItemAll@CMFCToolBarComboBoxButton@@SAHI_K@Z
BOOL CMFCToolBarComboBoxButton::SelectItemAll(UINT uiCmd, DWORD_PTR dwData) {
    CMFCToolBarComboBoxButton* pButton = GetByCmd(uiCmd, FALSE);
    if (!pButton) return FALSE;
    pButton->SelectItem(dwData);
    return TRUE;
}
// Symbol: ?AddItem@CMFCToolBarComboBoxButton@@UEAA_JPEB_W_K@Z
extern "C" INT_PTR MS_ABI impl__AddItem_CMFCToolBarComboBoxButton__UEAA_JPEB_W_K_Z(CMFCToolBarComboBoxButton* pThis, const wchar_t* p0, DWORD_PTR p1) {
    return pThis->CMFCToolBarComboBoxButton::AddItem(p0, p1);
}
// Symbol: ?AddSortedItem@CMFCToolBarComboBoxButton@@UEAA_JPEB_W_K@Z
extern "C" INT_PTR MS_ABI impl__AddSortedItem_CMFCToolBarComboBoxButton__UEAA_JPEB_W_K_Z(CMFCToolBarComboBoxButton* pThis, const wchar_t* p0, DWORD_PTR p1) {
    return pThis->CMFCToolBarComboBoxButton::AddSortedItem(p0, p1);
}
// Symbol: ?Compare@CMFCToolBarComboBoxButton@@UEAAHPEB_W0@Z
extern "C" int MS_ABI impl__Compare_CMFCToolBarComboBoxButton__UEAAHPEB_W0_Z(CMFCToolBarComboBoxButton* pThis, const wchar_t* p0, const wchar_t* p1) {
    return pThis->CMFCToolBarComboBoxButton::Compare(p0, p1);
}
// Symbol: ?DeleteItem@CMFCToolBarComboBoxButton@@QEAAHH@Z
extern "C" int MS_ABI impl__DeleteItem_CMFCToolBarComboBoxButton__QEAAHH_Z(CMFCToolBarComboBoxButton* pThis, int p0) {
    return pThis->DeleteItem(p0);
}
// Symbol: ?DeleteItem@CMFCToolBarComboBoxButton@@QEAAH_K@Z
extern "C" int MS_ABI impl__DeleteItem_CMFCToolBarComboBoxButton__QEAAH_K_Z(CMFCToolBarComboBoxButton* pThis, DWORD_PTR p0) {
    return pThis->DeleteItem(p0);
}
// Symbol: ?DeleteItem@CMFCToolBarComboBoxButton@@QEAAHPEB_W@Z
extern "C" int MS_ABI impl__DeleteItem_CMFCToolBarComboBoxButton__QEAAHPEB_W_Z(CMFCToolBarComboBoxButton* pThis, const wchar_t* p0) {
    return pThis->DeleteItem(p0);
}
// Symbol: ?FindItem@CMFCToolBarComboBoxButton@@QEBAHPEB_W@Z
extern "C" int MS_ABI impl__FindItem_CMFCToolBarComboBoxButton__QEBAHPEB_W_Z(const CMFCToolBarComboBoxButton* pThis, const wchar_t* p0) {
    return pThis->FindItem(p0);
}
// Symbol: ?GetByCmd@CMFCToolBarComboBoxButton@@SAPEAV1@IH@Z
extern "C" CMFCToolBarComboBoxButton* MS_ABI impl__GetByCmd_CMFCToolBarComboBoxButton__SAPEAV1_IH_Z(unsigned int p0, int p1) {
    return CMFCToolBarComboBoxButton::GetByCmd(p0, (BOOL)p1);
}
// Symbol: ?GetCount@CMFCToolBarComboBoxButton@@QEBA_JXZ
extern "C" INT_PTR MS_ABI impl__GetCount_CMFCToolBarComboBoxButton__QEBA_JXZ(const CMFCToolBarComboBoxButton* pThis) {
    return pThis->GetCount();
}
// Symbol: ?GetCountAll@CMFCToolBarComboBoxButton@@SAHI@Z
extern "C" int MS_ABI impl__GetCountAll_CMFCToolBarComboBoxButton__SAHI_Z(unsigned int p0) {
    return CMFCToolBarComboBoxButton::GetCountAll(p0);
}
// Symbol: ?GetCurSelAll@CMFCToolBarComboBoxButton@@SAHI@Z
extern "C" int MS_ABI impl__GetCurSelAll_CMFCToolBarComboBoxButton__SAHI_Z(unsigned int p0) {
    return CMFCToolBarComboBoxButton::GetCurSelAll(p0);
}
// Symbol: ?GetItem@CMFCToolBarComboBoxButton@@QEBAPEB_WH@Z
extern "C" const wchar_t* MS_ABI impl__GetItem_CMFCToolBarComboBoxButton__QEBAPEB_WH_Z(const CMFCToolBarComboBoxButton* pThis, int p0) {
    return pThis->GetItem(p0);
}
// Symbol: ?GetItemAll@CMFCToolBarComboBoxButton@@SAPEB_WIH@Z
extern "C" const wchar_t* MS_ABI impl__GetItemAll_CMFCToolBarComboBoxButton__SAPEB_WIH_Z(unsigned int p0, int p1) {
    return CMFCToolBarComboBoxButton::GetItemAll(p0, p1);
}
// Symbol: ?GetItemData@CMFCToolBarComboBoxButton@@QEBA_KH@Z
extern "C" DWORD_PTR MS_ABI impl__GetItemData_CMFCToolBarComboBoxButton__QEBA_KH_Z(const CMFCToolBarComboBoxButton* pThis, int p0) {
    return pThis->GetItemData(p0);
}
// Symbol: ?GetItemDataAll@CMFCToolBarComboBoxButton@@SA_KIH@Z
extern "C" DWORD_PTR MS_ABI impl__GetItemDataAll_CMFCToolBarComboBoxButton__SA_KIH_Z(unsigned int p0, int p1) {
    return CMFCToolBarComboBoxButton::GetItemDataAll(p0, p1);
}
// Symbol: ?GetTextAll@CMFCToolBarComboBoxButton@@SAPEB_WI@Z
extern "C" const wchar_t* MS_ABI impl__GetTextAll_CMFCToolBarComboBoxButton__SAPEB_WI_Z(unsigned int p0) {
    return CMFCToolBarComboBoxButton::GetTextAll(p0);
}
// Symbol: ?SelectItem@CMFCToolBarComboBoxButton@@QEAAHPEB_W@Z
extern "C" int MS_ABI impl__SelectItem_CMFCToolBarComboBoxButton__QEAAHPEB_W_Z(CMFCToolBarComboBoxButton* pThis, const wchar_t* p0) {
    return pThis->SelectItem(p0);
}
// Symbol: ?SelectItem@CMFCToolBarComboBoxButton@@QEAAHHH@Z
extern "C" int MS_ABI impl__SelectItem_CMFCToolBarComboBoxButton__QEAAHHH_Z(CMFCToolBarComboBoxButton* pThis, int p0, int p1) {
    return pThis->SelectItem(p0, (BOOL)p1);
}
// Symbol: ?SelectItem@CMFCToolBarComboBoxButton@@QEAAH_K@Z
extern "C" int MS_ABI impl__SelectItem_CMFCToolBarComboBoxButton__QEAAH_K_Z(CMFCToolBarComboBoxButton* pThis, DWORD_PTR p0) {
    return pThis->SelectItem(p0);
}
// Symbol: ?SelectItemAll@CMFCToolBarComboBoxButton@@SAHIPEB_W@Z
extern "C" int MS_ABI impl__SelectItemAll_CMFCToolBarComboBoxButton__SAHIPEB_W_Z(unsigned int p0, const wchar_t* p1) {
    return CMFCToolBarComboBoxButton::SelectItemAll(p0, p1);
}
// Symbol: ?SelectItemAll@CMFCToolBarComboBoxButton@@SAHIH@Z
extern "C" int MS_ABI impl__SelectItemAll_CMFCToolBarComboBoxButton__SAHIH_Z(unsigned int p0, int p1) {
    return CMFCToolBarComboBoxButton::SelectItemAll(p0, p1);
}
// Symbol: ?SelectItemAll@CMFCToolBarComboBoxButton@@SAHI_K@Z
extern "C" int MS_ABI impl__SelectItemAll_CMFCToolBarComboBoxButton__SAHI_K_Z(unsigned int p0, DWORD_PTR p1) {
    return CMFCToolBarComboBoxButton::SelectItemAll(p0, p1);
}
// Symbol: ?SetText@CMFCToolBarComboBoxButton@@QEAAXPEB_W@Z
extern "C" void MS_ABI impl__SetText_CMFCToolBarComboBoxButton__QEAAXPEB_W_Z(CMFCToolBarComboBoxButton* pThis, const wchar_t* p0) {
    pThis->SetText(p0);
}

// ===========================================================================
// Construction / destruction
// ===========================================================================

CMFCToolBarComboBoxButton::CMFCToolBarComboBoxButton() {
    ComboMembers& own = Own(this);
    new (&own.m_rectCombo) CRect(0, 0, 0, 0);
    new (&own.m_rectButton) CRect(0, 0, 0, 0);
    new (&own.m_strEdit) CString;
    new (&own.m_lstItems) CStringList;
    new (&own.m_lstItemData) ItemDataList;
    own.m_iWidth = kDefaultWidth;
    own.m_dwStyle = kWindowStyle | CBS_NOINTEGRALHEIGHT | CBS_DROPDOWNLIST;
    impl__Initialize_CMFCToolBarComboBoxButton__IEAAXXZ(this);
}
CMFCToolBarComboBoxButton::~CMFCToolBarComboBoxButton() {
    ComboMembers& own = Own(this);
    ReleaseWindows(own);
    own.m_lstItemData.~ItemDataList();
    own.m_lstItems.~CStringList();
    own.m_strEdit.~CString();
}

// Symbol: ?Initialize@CMFCToolBarComboBoxButton@@IEAAXXZ
extern "C" void MS_ABI impl__Initialize_CMFCToolBarComboBoxButton__IEAAXXZ(CMFCToolBarComboBoxButton* pThis) {
    ComboMembers& own = Own(pThis);
    own.m_iSelIndex = -1;
    own.m_nDropDownHeight = kDefaultDropDownHeight;
    own.m_bHorz = TRUE;
    own.m_bIsHotEdit = FALSE;
    own.m_bIsRibbon = FALSE;
    own.m_uiMenuResID = 0;
    own.m_rectCombo.SetRectEmpty();
    own.m_rectButton.SetRectEmpty();
    own.m_pWndEdit = nullptr;
    own.m_pWndCombo = nullptr;
}

// ===========================================================================
// Layout
// ===========================================================================

// Symbol: ?AdjustRect@CMFCToolBarComboBoxButton@@IEAAXXZ
extern "C" void MS_ABI impl__AdjustRect_CMFCToolBarComboBoxButton__IEAAXXZ(CMFCToolBarComboBoxButton* pThis) {
    ComboMembers& own = Own(pThis);
    if (!HasWindow(own.m_pWndCombo)) return;
    if (!own.m_bHorz || pThis->m_rect.IsRectEmpty()) {
        own.m_rectCombo.SetRectEmpty();
        own.m_rectButton.SetRectEmpty();
        return;
    }

    const HWND combo = own.m_pWndCombo->GetSafeHwnd();
    const HWND parent = ::GetParent(combo);
    const bool label = HasLabelBelow(*pThis);
    if (impl__m_bCenterVert_CMFCToolBarComboBoxButton__1HA && !label) {
        auto* window = static_cast<CWnd*>(CWnd::FromHandlePermanent(parent));
        if (window && window->IsKindOf(RUNTIME_CLASS(CMFCToolBar))) {
            const int space = static_cast<CMFCToolBar*>(window)->GetRowHeight() - pThis->m_rect.Height();
            if (space > 0) pThis->m_rect.OffsetRect(0, space / 2);
        }
    }

    ::SetWindowPos(combo, nullptr, pThis->m_rect.left + kHorzMargin, pThis->m_rect.top,
                   pThis->m_rect.Width() - 2 * kHorzMargin, own.m_nDropDownHeight, SWP_NOZORDER | SWP_NOACTIVATE);
    ::SendMessageW(combo, CB_SETEDITSEL, 0, MAKELPARAM(-1, 0));
    // Without the list, the window is lower than the requested height.
    ::GetWindowRect(combo, own.m_rectCombo);
    ::MapWindowPoints(nullptr, parent, reinterpret_cast<POINT*>(&own.m_rectCombo), 2);

    if (!IsFlat()) {
        own.m_rectButton.SetRectEmpty();
        return;
    }
    own.m_rectButton = own.m_rectCombo;
    own.m_rectButton.DeflateRect(kBorder, kBorder);
    own.m_rectButton.left = own.m_rectButton.right - ArrowButtonWidth();
    if (HasWindow(own.m_pWndEdit)) {
        CRect edit = own.m_rectCombo;
        edit.DeflateRect(kEditInset, kEditInset);
        edit.right = own.m_rectButton.left - 1;
        ::SetWindowPos(own.m_pWndEdit->GetSafeHwnd(), nullptr, edit.left, edit.top, edit.Width(), edit.Height(),
                       SWP_NOZORDER | SWP_NOACTIVATE);
    }
    if (!label) {
        pThis->m_rect = own.m_rectCombo;
        pThis->m_rect.InflateRect(kHorzMargin, 0);
    }
}

// Symbol: ?OnMove@CMFCToolBarComboBoxButton@@UEAAXXZ
extern "C" void MS_ABI impl__OnMove_CMFCToolBarComboBoxButton__UEAAXXZ(CMFCToolBarComboBoxButton* pThis) {
    impl__AdjustRect_CMFCToolBarComboBoxButton__IEAAXXZ(pThis);
}

// Symbol: ?OnSize@CMFCToolBarComboBoxButton@@UEAAXH@Z
extern "C" void MS_ABI impl__OnSize_CMFCToolBarComboBoxButton__UEAAXH_Z(CMFCToolBarComboBoxButton* pThis, int iSize) {
    Own(pThis).m_iWidth = iSize;
    pThis->m_rect.right = pThis->m_rect.left + iSize;
    impl__AdjustRect_CMFCToolBarComboBoxButton__IEAAXXZ(pThis);
}

void CMFCToolBarComboBoxButton::OnMove() {
    impl__OnMove_CMFCToolBarComboBoxButton__UEAAXXZ(this);
}

void CMFCToolBarComboBoxButton::OnSize(int width) {
    impl__OnSize_CMFCToolBarComboBoxButton__UEAAXH_Z(this, width);
}

HWND CMFCToolBarComboBoxButton::GetHwnd() {
    const CComboBox* combo = Own(this).m_pWndCombo;
    return HasWindow(combo) ? combo->GetSafeHwnd() : nullptr;
}

// Symbol: ?SetDropDownHeight@CMFCToolBarComboBoxButton@@QEAAXH@Z
extern "C" void MS_ABI impl__SetDropDownHeight_CMFCToolBarComboBoxButton__QEAAXH_Z(CMFCToolBarComboBoxButton* pThis, int nHeight) {
    if (Own(pThis).m_nDropDownHeight == nHeight) return;
    Own(pThis).m_nDropDownHeight = nHeight;
    pThis->OnMove();
}

// Symbol: ?OnCalculateSize@CMFCToolBarComboBoxButton@@UEAA?AUtagSIZE@@PEAVCDC@@AEBVCSize@@H@Z
extern "C" SIZE* MS_ABI impl__OnCalculateSize_CMFCToolBarComboBoxButton__UEAA_AUtagSIZE__PEAVCDC__AEBVCSize__H_Z(
    CMFCToolBarComboBoxButton* pThis, SIZE* pRet, CDC* pDC, const SIZE* pSizeDefault, int bHorz)
{
    ComboMembers& own = Own(pThis);
    own.m_bHorz = bHorz;
    pThis->m_sizeText = CSize(0, 0);
    if (!bHorz) {
        // There is only room for the image.
        Show(own.m_pWndCombo, false);
        Show(own.m_pWndEdit, false);
        return impl__OnCalculateSize_CMFCToolBarButton__UEAA_AUtagSIZE__PEAVCDC__AEBVCSize__H_Z(
            pThis, pRet, pDC, pSizeDefault, bHorz);
    }

    int height = pSizeDefault->cy;
    if (HasWindow(own.m_pWndCombo)) {
        if (IsFlat()) Show(own.m_pWndCombo, false);
        CWnd* visible = IsFlat() ? static_cast<CWnd*>(own.m_pWndEdit) : own.m_pWndCombo;
        // The window of a button in a hidden part of the toolbar stays as it is.
        if (!pThis->m_bVisible) Show(visible, false);
        else if (!pThis->m_bIsHidden) Show(visible, true);
        // The box is as high as its arrow button.
        COMBOBOXINFO info{sizeof(info)};
        if (::GetComboBoxInfo(own.m_pWndCombo->GetSafeHwnd(), &info)) height = info.rcButton.bottom - info.rcButton.top;
    }
    if (HasLabelBelow(*pThis)) {
        CRect text(0, 0, own.m_iWidth, pSizeDefault->cy);
        pDC->DrawText(pThis->m_strText, pThis->m_strText.GetLength(), text, DT_CENTER | DT_CALCRECT | DT_WORDBREAK);
        pThis->m_sizeText = CSize(text.Width(), text.Height());
        height += text.Height();
    }
    pRet->cx = own.m_iWidth;
    pRet->cy = height;
    return pRet;
}

// ===========================================================================
// Window creation / parent changes
// ===========================================================================

// The default combo has the button's style and command ID.
// Symbol: ?CreateCombo@CMFCToolBarComboBoxButton@@UEAAPEAVCComboBox@@PEAVCWnd@@AEBVCRect@@@Z
extern "C" CComboBox* MS_ABI impl__CreateCombo_CMFCToolBarComboBoxButton__UEAAPEAVCComboBox__PEAVCWnd__AEBVCRect___Z(
    CMFCToolBarComboBoxButton* pThis, CWnd* pWndParent, const RECT* pRect)
{
    auto* combo = new CComboBox;
    if (!combo->Create(Own(pThis).m_dwStyle, *pRect, pWndParent, pThis->m_nID)) {
        delete combo;
        return nullptr;
    }
    return combo;
}

// Symbol: ?CreateEdit@CMFCToolBarComboBoxButton@@UEAAPEAVCMFCToolBarComboBoxEdit@@PEAVCWnd@@AEBVCRect@@K@Z
extern "C" CEdit* MS_ABI impl__CreateEdit_CMFCToolBarComboBoxButton__UEAAPEAVCMFCToolBarComboBoxEdit__PEAVCWnd__AEBVCRect__K_Z(
    CMFCToolBarComboBoxButton* button, CWnd* parent, const RECT* bounds, unsigned long style)
{
    // The class CMFCToolBarComboBoxEdit of the public headers: an edit window,
    // its button and a flag.
    struct EditMembers { CEdit base; CMFCToolBarComboBoxButton& m_combo; BOOL m_bTracked; };
    auto* edit = static_cast<CEdit*>(impl___0CMFCToolBarComboBoxEdit__QEAA_AEAVCMFCToolBarComboBoxButton___Z(
        impl___2_YAPEAX_K_Z(sizeof(EditMembers)), button));
    if (!edit->Create(style, *bounds, parent, button->m_nID)) {
        delete edit;
        return nullptr;
    }
    return edit;
}

void openmfc::detail::RefreshToolBarComboItems(CMFCToolBarComboBoxButton& button) {
    if (HasWindow(Own(button).m_pWndCombo)) FillWindow(Own(button));
}

void openmfc::detail::ReleaseToolBarComboWindows(CMFCToolBarComboBoxButton& button) { ReleaseWindows(Own(button)); }

// Symbol: ?OnChangeParentWnd@CMFCToolBarComboBoxButton@@UEAAXPEAVCWnd@@@Z
extern "C" void MS_ABI impl__OnChangeParentWnd_CMFCToolBarComboBoxButton__UEAAXPEAVCWnd___Z(CMFCToolBarComboBoxButton* pThis, CWnd* pWndParent) {
    impl__OnChangeParentWnd_CMFCToolBarButton__UEAAXPEAVCWnd___Z(pThis, pWndParent);
    ComboMembers& own = Own(pThis);
    if (HasWindow(own.m_pWndCombo)) {
        const HWND parent = ::GetParent(own.m_pWndCombo->GetSafeHwnd());
        if (parent && pWndParent && parent == pWndParent->GetSafeHwnd()) return;
    }
    ReleaseWindows(own);
    if (!HasWindow(pWndParent)) return;

    CRect bounds = pThis->m_rect;
    bounds.DeflateRect(2 * kHorzMargin, 0);
    bounds.bottom = bounds.top + own.m_nDropDownHeight;
    own.m_pWndCombo = pThis->CreateCombo(pWndParent, bounds);
    if (!own.m_pWndCombo) return;
    ::UpdateWindow(own.m_pWndCombo->GetSafeHwnd());
    // CreateCombo of the program decides what kind of combo box it is.
    const LONG style = ::GetWindowLongW(own.m_pWndCombo->GetSafeHwnd(), GWL_STYLE);
    if (IsFlat() && (style & kComboTypeMask) == CBS_DROPDOWN) {
        own.m_pWndEdit = reinterpret_cast<CEdit*>(pThis->CreateEdit(pWndParent, bounds, kEditStyle));
        if (!own.m_pWndEdit) return;
        if (HasWindow(own.m_pWndEdit)) {
            ::ShowWindow(own.m_pWndEdit->GetSafeHwnd(), SW_SHOWNOACTIVATE);
            SetFont(*own.m_pWndEdit);
            ::UpdateWindow(own.m_pWndEdit->GetSafeHwnd());
        }
    }
    impl__AdjustRect_CMFCToolBarComboBoxButton__IEAAXXZ(pThis);
    SetFont(*own.m_pWndCombo);

    if (own.m_pWndCombo->GetCount() > 0) {
        // The items come from CreateCombo.
        pThis->ClearData();
        TakeItemsFromWindow(own);
        own.m_iSelIndex = own.m_pWndCombo->GetCurSel();
        return;
    }
    FillWindow(own);
    if (own.m_iSelIndex == CB_ERR) return;
    own.m_pWndCombo->SetCurSel(own.m_iSelIndex);
    if (own.m_iSelIndex >= 0 && own.m_iSelIndex < own.m_pWndCombo->GetCount())
        own.m_pWndCombo->GetLBText(own.m_iSelIndex, own.m_strEdit);
    SetWindowText(*own.m_pWndCombo, own.m_strEdit);
    if (HasWindow(own.m_pWndEdit)) SetWindowText(*own.m_pWndEdit, own.m_strEdit);
}

// Symbol: ?OnShow@CMFCToolBarComboBoxButton@@UEAAXH@Z
extern "C" void MS_ABI impl__OnShow_CMFCToolBarComboBoxButton__UEAAXH_Z(CMFCToolBarComboBoxButton* pThis, int bShow) {
    ComboMembers& own = Own(pThis);
    if (!HasWindow(own.m_pWndCombo)) return;
    const bool show = bShow && own.m_bHorz;
    if (show) pThis->OnMove();
    Show(own.m_pWndCombo, show && !IsFlat());
    Show(own.m_pWndEdit, show);
}

// Symbol: ?SetStyle@CMFCToolBarComboBoxButton@@UEAAXI@Z
extern "C" void MS_ABI impl__SetStyle_CMFCToolBarComboBoxButton__UEAAXI_Z(CMFCToolBarComboBoxButton* pThis, unsigned int nStyle) {
    pThis->m_nStyle = nStyle;
    ComboMembers& own = Own(pThis);
    const BOOL enable = !impl__m_bCustomizeMode_CMFCToolBar__1HA && pThis->IsEditable() && !(nStyle & kDisabled);
    for (const CWnd* window : {static_cast<const CWnd*>(own.m_pWndCombo), static_cast<const CWnd*>(own.m_pWndEdit)}) {
        if (!HasWindow(window)) continue;
        ::EnableWindow(window->GetSafeHwnd(), enable);
        ::RedrawWindow(window->GetSafeHwnd(), nullptr, nullptr, RDW_INVALIDATE | RDW_UPDATENOW | RDW_ERASE);
    }
}

void openmfc::detail::SetToolBarComboEnabled(CMFCToolBarComboBoxButton& button, BOOL enabled) { button.EnableWindow(enabled); }

// Symbol: ?SetHotEdit@CMFCToolBarComboBoxButton@@IEAAXH@Z
extern "C" void MS_ABI impl__SetHotEdit_CMFCToolBarComboBoxButton__IEAAXH_Z(CMFCToolBarComboBoxButton* pThis, int bHot) {
    ComboMembers& own = Own(pThis);
    if (own.m_bIsHotEdit == bHot) return;
    own.m_bIsHotEdit = bHot;
    RepaintBox(own);
}

// Symbol: ?OnGlobalFontsChanged@CMFCToolBarComboBoxButton@@UEAAXXZ
extern "C" void MS_ABI impl__OnGlobalFontsChanged_CMFCToolBarComboBoxButton__UEAAXXZ(CMFCToolBarComboBoxButton* pThis) {
    ComboMembers& own = Own(pThis);
    if (HasWindow(own.m_pWndEdit)) SetFont(*own.m_pWndEdit);
    if (HasWindow(own.m_pWndCombo)) SetFont(*own.m_pWndCombo);
}

// ===========================================================================
// Painting
// ===========================================================================

// Symbol: ?OnCtlColor@CMFCToolBarComboBoxButton@@UEAAPEAUHBRUSH__@@PEAVCDC@@I@Z
extern "C" HBRUSH MS_ABI impl__OnCtlColor_CMFCToolBarComboBoxButton__UEAAPEAUHBRUSH____PEAVCDC__I_Z(
    CMFCToolBarComboBoxButton* pThis, CDC* pDC, unsigned int nCtlColor)
{
    GlobalData& global = Global();
    pDC->SetTextColor(global.clrWindowText);
    pDC->SetBkColor(global.clrWindow);
    return static_cast<HBRUSH>(global.brWindow.m_hObject);
}

// Symbol: ?OnDraw@CMFCToolBarComboBoxButton@@UEAAXPEAVCDC@@AEBVCRect@@PEAVCMFCToolBarImages@@HHHHH@Z
extern "C" void MS_ABI impl__OnDraw_CMFCToolBarComboBoxButton__UEAAXPEAVCDC__AEBVCRect__PEAVCMFCToolBarImages__HHHHH_Z(
    CMFCToolBarComboBoxButton* pThis, CDC* pDC, const RECT* pRect, CMFCToolBarImages* pImages,
    int bHorz, int bCustomizeMode, int bHighlight, int bDrawBorder, int bGrayDisabledButtons)
{
    ComboMembers& own = Own(pThis);
    if (!HasWindow(own.m_pWndCombo) || !bHorz) {
        impl__OnDraw_CMFCToolBarButton__UEAAXPEAVCDC__AEBVCRect__PEAVCMFCToolBarImages__HHHHH_Z(
            pThis, pDC, pRect, pImages, bHorz, bCustomizeMode, bHighlight, bDrawBorder, bGrayDisabledButtons);
        return;
    }

    const bool disabled = bCustomizeMode ? !pThis->IsEditable() : (pThis->m_nStyle & kDisabled) != 0;
    const COLORREF color = disabled ? Global().clrGrayedText
                         : bHighlight ? impl__GetHotTextColor_CMFCToolBar__SAKXZ() : Global().clrBarText;
    pDC->SetTextColor(color);
    if (IsFlat()) DrawBox(*pThis, *pDC, color, disabled, bHighlight || own.m_bIsHotEdit);

    if (HasLabelBelow(*pThis)) {
        CRect text = pThis->m_rect;
        text.top = (own.m_rectCombo.bottom + pThis->m_rect.bottom - pThis->m_sizeText.cy) / 2;
        pDC->DrawText(pThis->m_strText, pThis->m_strText.GetLength(), text, DT_CENTER | DT_WORDBREAK);
    }
}

// Symbol: ?OnDrawOnCustomizeList@CMFCToolBarComboBoxButton@@UEAAHPEAVCDC@@AEBVCRect@@H@Z
extern "C" int MS_ABI impl__OnDrawOnCustomizeList_CMFCToolBarComboBoxButton__UEAAHPEAVCDC__AEBVCRect__H_Z(
    CMFCToolBarComboBoxButton* pThis, CDC* pDC, const RECT* pRect, int bSelected)
{
    constexpr int kGap = 10;        // between the text and the box
    constexpr int kMinimumBox = 20;
    const int used = impl__OnDrawOnCustomizeList_CMFCToolBarButton__UEAAHPEAVCDC__AEBVCRect__H_Z(pThis, pDC, pRect, bSelected);

    GlobalData& global = Global();
    CRect box = *pRect;
    box.left = std::min<int>(box.left + used + kGap, box.right - kMinimumBox);
    box.DeflateRect(1, 1);
    ::FillRect(pDC->GetSafeHdc(), box, static_cast<HBRUSH>(global.brWindow.m_hObject));
    impl__Draw3dRect_CDC__QEAAXPEBUtagRECT__KK_Z(pDC, box, global.clrBarShadow, global.clrBarShadow);

    CRect arrow = box;
    arrow.DeflateRect(1, 1);
    arrow.left = arrow.right - ArrowButtonWidth();
    CMFCVisualManager::GetInstance()->OnDrawComboDropButton(pDC, arrow, FALSE, FALSE, FALSE, pThis);
    return pRect->right - pRect->left;
}

// ===========================================================================
// Input / notifications
// ===========================================================================

// Symbol: ?OnClick@CMFCToolBarComboBoxButton@@UEAAHPEAVCWnd@@H@Z
extern "C" int MS_ABI impl__OnClick_CMFCToolBarComboBoxButton__UEAAHPEAVCWnd__H_Z(CMFCToolBarComboBoxButton* pThis, CWnd* pWnd, int bDelay) {
    ComboMembers& own = Own(pThis);
    if (!HasWindow(own.m_pWndCombo)) return FALSE;
    if (!IsFlat()) return TRUE;
    const CWnd& input = HasWindow(own.m_pWndEdit) ? static_cast<const CWnd&>(*own.m_pWndEdit) : *own.m_pWndCombo;
    ::SetFocus(input.GetSafeHwnd());
    own.m_pWndCombo->ShowDropDown();
    if (pWnd) pWnd->InvalidateRect(own.m_rectCombo);
    return TRUE;
}

// Symbol: ?HasFocus@CMFCToolBarComboBoxButton@@UEBAHXZ
extern "C" int MS_ABI impl__HasFocus_CMFCToolBarComboBoxButton__UEBAHXZ(const CMFCToolBarComboBoxButton* pThis) {
    const ComboMembers& own = Own(pThis);
    if (HasWindow(own.m_pWndCombo) && own.m_pWndCombo->GetDroppedState()) return TRUE;
    const HWND focus = ::GetFocus();
    if (!focus) return FALSE;
    for (const CWnd* window : {static_cast<const CWnd*>(own.m_pWndCombo), static_cast<const CWnd*>(own.m_pWndEdit)})
        if (HasWindow(window) && (window->GetSafeHwnd() == focus || ::IsChild(window->GetSafeHwnd(), focus))) return TRUE;
    return FALSE;
}

// Symbol: ?NotifyCommand@CMFCToolBarComboBoxButton@@UEAAHH@Z
extern "C" int MS_ABI impl__NotifyCommand_CMFCToolBarComboBoxButton__UEAAHH_Z(CMFCToolBarComboBoxButton* pThis, int iNotifyCode) {
    ComboMembers& own = Own(pThis);
    if (!HasWindow(own.m_pWndCombo)) return FALSE;
    if (iNotifyCode == 0) return IsFlat();
    if (IsFlat()) RepaintBox(own);

    switch (iNotifyCode) {
    case CBN_SELCHANGE:
        if (HasWindow(own.m_pWndEdit)) {
            CString text;
            own.m_pWndCombo->GetLBText(own.m_pWndCombo->GetCurSel(), text);
            SetWindowText(*own.m_pWndEdit, text);
        }
        return TRUE;
    case CBN_SETFOCUS:
        if (HasWindow(own.m_pWndEdit)) ::SetFocus(own.m_pWndEdit->GetSafeHwnd());
        return TRUE;
    case CBN_KILLFOCUS:
    case CBN_EDITUPDATE:
        return TRUE;
    case CBN_EDITCHANGE:
        OnTextChanged(*pThis);
        return TRUE;
    case CBN_SELENDOK:
        return OnItemSelected(*pThis);
    }
    return FALSE;
}

bool openmfc::detail::IsFlatToolBarCombo(const CMFCToolBarComboBoxButton& button) {
    const ComboMembers& own = Own(button);
    return IsFlat() && own.m_bHorz && HasWindow(own.m_pWndCombo);
}

bool openmfc::detail::HitToolBarComboArrow(const CMFCToolBarComboBoxButton& button, POINT point) {
    // The whole button opens the list, not only the arrow.
    return IsFlatToolBarCombo(button) && button.m_bVisible && !button.m_bIsHidden &&
           !(button.m_nStyle & kDisabled) && button.m_rect.PtInRect(point);
}

// Notifications of the edit window. The toolbar treats those of the combo box
// like the notifications of any other control.
bool openmfc::detail::HandleToolBarComboCommand(CMFCToolBarComboBoxButton& button, HWND source, int code) {
    const CEdit* edit = Own(button).m_pWndEdit;
    if (!HasWindow(edit) || edit->GetSafeHwnd() != source) return false;
    const HWND toolbar = ::GetParent(source);
    const auto* window = static_cast<const CWnd*>(CWnd::FromHandlePermanent(toolbar));
    const HWND owner = window && window->m_hWndOwner ? window->m_hWndOwner : ::GetParent(toolbar);
    ::SendMessageW(owner, WM_COMMAND, MAKEWPARAM(button.m_nID, code), reinterpret_cast<LPARAM>(source));
    CWnd::ReflectLastMsg(source, nullptr);
    return true;
}

// Symbol: ?OnUpdateToolTip@CMFCToolBarComboBoxButton@@UEAAHPEAVCWnd@@HAEAVCToolTipCtrl@@AEAV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@@Z
extern "C" int MS_ABI impl__OnUpdateToolTip_CMFCToolBarComboBoxButton__UEAAHPEAVCWnd__HAEAVCToolTipCtrl__AEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
    CMFCToolBarComboBoxButton* pThis, CWnd* pWndParent, int iButtonIndex, CToolTipCtrl* pWndToolTip, CString* pStr)
{
    ComboMembers& own = Own(pThis);
    CEdit* edit = own.m_pWndEdit ? pThis->GetEditCtrl() : nullptr;
    if (IsFlat()) {
        if (HasWindow(edit)) impl__AddTool_CToolTipCtrl__QEAAHPEAVCWnd__PEB_WPEBUtagRECT___K_Z(pWndToolTip, edit, *pStr, nullptr, 0);
        else impl__AddTool_CToolTipCtrl__QEAAHPEAVCWnd__PEB_WPEBUtagRECT___K_Z(pWndToolTip, pWndParent, *pStr, pThis->m_rect, iButtonIndex + 1);
    } else if (HasWindow(own.m_pWndCombo)) {
        impl__AddTool_CToolTipCtrl__QEAAHPEAVCWnd__PEB_WPEBUtagRECT___K_Z(pWndToolTip, own.m_pWndCombo, *pStr, nullptr, 0);
    }
    return TRUE;
}

// Symbol: ?SetACCData@CMFCToolBarComboBoxButton@@UEAAHPEAVCWnd@@AEAVCAccessibilityData@@@Z
extern "C" int MS_ABI impl__SetACCData_CMFCToolBarComboBoxButton__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z(
    CMFCToolBarComboBoxButton* pThis, CWnd* pParent, CAccessibilityData* pData)
{
    impl__SetACCData_CMFCToolBarButton__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z(pThis, pParent, pData);
    const ComboMembers& own = Own(pThis);
    pData->m_nAccRole = ComboType(own) == CBS_DROPDOWNLIST ? ROLE_SYSTEM_DROPLIST : ROLE_SYSTEM_COMBOBOX;
    pData->m_strAccValue = own.m_strEdit;
    pData->m_strAccDefAction = L"Open";
    pData->m_bAccState = STATE_SYSTEM_FOCUSABLE;
    if (pThis->HasFocus()) pData->m_bAccState |= STATE_SYSTEM_FOCUSED;
    return TRUE;
}

// ===========================================================================
// Copy / serialization / customization
// ===========================================================================

// Symbol: ?CopyFrom@CMFCToolBarComboBoxButton@@UEAAXAEBVCMFCToolBarButton@@@Z
extern "C" void MS_ABI impl__CopyFrom_CMFCToolBarComboBoxButton__UEAAXAEBVCMFCToolBarButton___Z(
    CMFCToolBarComboBoxButton* pThis, const CMFCToolBarButton* pSrc)
{
    impl__CopyFrom_CMFCToolBarButton__UEAAXAEBV1__Z(pThis, pSrc);
    ComboMembers& own = Own(pThis);
    pThis->ClearData();
    own.m_lstItems.RemoveAll();
    own.m_lstItemData.RemoveAll();

    if (!pSrc->IsKindOf(RUNTIME_CLASS(CMFCToolBarComboBoxButton))) return;
    const ComboMembers& source = Own(static_cast<const CMFCToolBarComboBoxButton&>(*pSrc));
    for (auto position = source.m_lstItems.GetHeadPosition(); position != nullptr;)
        own.m_lstItems.AddTail(source.m_lstItems.GetNext(position));
    for (auto position = source.m_lstItemData.GetHeadPosition(); position != nullptr;)
        own.m_lstItemData.AddTail(source.m_lstItemData.GetNext(position));
    own.m_dwStyle = source.m_dwStyle;
    own.m_iWidth = source.m_iWidth;
    own.m_iSelIndex = source.m_iSelIndex;
    own.m_nDropDownHeight = source.m_nDropDownHeight;
    own.m_uiMenuResID = source.m_uiMenuResID;
    own.m_bIsRibbon = source.m_bIsRibbon;
    pThis->DuplicateData();
}

void CMFCToolBarComboBoxButton::Serialize(CArchive& archive) {
    ComboMembers& own = Own(this);
    if (archive.IsStoring() && HasWindow(own.m_pWndCombo)) {
        // The program may have changed the items of the window.
        ClearData();
        TakeItemsFromWindow(own);
    }

    CMFCToolBarButton::Serialize(archive);
    if (archive.IsStoring()) {
        archive << own.m_iWidth << own.m_dwStyle << own.m_iSelIndex << own.m_strEdit
                << own.m_nDropDownHeight << own.m_uiMenuResID;
        own.m_lstItems.Serialize(archive);
        for (auto position = own.m_lstItemData.GetHeadPosition(); position != nullptr;)
            archive << static_cast<DWORD>(own.m_lstItemData.GetNext(position));
        return;
    }

    archive >> own.m_iWidth;
    m_rect.right = m_rect.left + own.m_iWidth;
    archive >> own.m_dwStyle >> own.m_iSelIndex;
    openmfc::detail::ReadToolBarControlText(archive, own.m_strEdit);
    archive >> own.m_nDropDownHeight >> own.m_uiMenuResID;
    own.m_lstItems.Serialize(archive);
    ClearData();
    own.m_lstItemData.RemoveAll();
    for (INT_PTR i = 0; i < own.m_lstItems.GetCount(); ++i) {
        DWORD data = 0;
        archive >> data;
        own.m_lstItemData.AddTail(data);
    }
    DuplicateData();
    SelectItem(own.m_iSelIndex);
}

// Symbol: ?Serialize@CMFCToolBarComboBoxButton@@UEAAXAEAVCArchive@@@Z
extern "C" void MS_ABI impl__Serialize_CMFCToolBarComboBoxButton__UEAAXAEAVCArchive___Z(CMFCToolBarComboBoxButton* button, CArchive* archive) {
    if (button && archive) button->CMFCToolBarComboBoxButton::Serialize(*archive);
}

// Symbol: ?OnAddToCustomizePage@CMFCToolBarComboBoxButton@@UEAAXXZ
extern "C" void MS_ABI impl__OnAddToCustomizePage_CMFCToolBarComboBoxButton__UEAAXXZ(CMFCToolBarComboBoxButton* pThis) {
    // Take the items from a button on a toolbar.
    const auto buttons = ButtonsOfCommand(pThis->m_nID);
    if (!buttons.empty() && buttons.front() && buttons.front() != pThis) pThis->CopyFrom(*buttons.front());
}

// Symbol: ?ExportToMenuButton@CMFCToolBarComboBoxButton@@UEBAHAEAVCMFCToolBarMenuButton@@@Z
extern "C" int MS_ABI impl__ExportToMenuButton_CMFCToolBarComboBoxButton__UEBAHAEAVCMFCToolBarMenuButton___Z(
    const CMFCToolBarComboBoxButton* pThis, CMFCToolBarMenuButton* pMenuButton)
{
    // The resource string of a command is "description\nname".
    CString text;
    if (text.LoadString(pThis->m_nID)) {
        const int separator = text.Find(L'\n');
        if (separator >= 0) pMenuButton->m_strText = text.Mid(separator + 1);
    }
    return TRUE;
}

// Symbol: ?RemoveAllItems@CMFCToolBarComboBoxButton@@QEAAXXZ
extern "C" void MS_ABI impl__RemoveAllItems_CMFCToolBarComboBoxButton__QEAAXXZ(CMFCToolBarComboBoxButton* pThis) {
    pThis->ClearData();
    ComboMembers& own = Own(pThis);
    own.m_lstItems.RemoveAll();
    own.m_lstItemData.RemoveAll();
    if (HasWindow(own.m_pWndCombo)) own.m_pWndCombo->ResetContent();
    own.m_strEdit.Empty();
    if (HasWindow(own.m_pWndEdit)) SetWindowText(*own.m_pWndEdit, own.m_strEdit);
}

// Symbol: ?GetItemDataPtrAll@CMFCToolBarComboBoxButton@@SAPEAXIH@Z
extern "C" void* MS_ABI impl__GetItemDataPtrAll_CMFCToolBarComboBoxButton__SAPEAXIH_Z(unsigned int uiCmd, int iIndex) {
    const CMFCToolBarComboBoxButton* button = CMFCToolBarComboBoxButton::GetByCmd(uiCmd, FALSE);
    if (!button) return nullptr;
    const ComboMembers& own = Own(button);
    // Unlike GetItemDataAll, -1 does not mean the selected item here.
    return HasWindow(own.m_pWndCombo) ? reinterpret_cast<void*>(own.m_pWndCombo->GetItemData(iIndex)) : nullptr;
}

CMFCToolBarComboBoxButton::CMFCToolBarComboBoxButton(UINT id,int image,ULONG style,int width):CMFCToolBarComboBoxButton() {
    m_nID = id;
    m_iImage = image;
    Own(this).m_dwStyle = style | kWindowStyle;
    Own(this).m_iWidth = width ? width : kDefaultWidth;
}
// Symbol: ??0CMFCToolBarComboBoxButton@@QEAA@IHKH@Z
// Constructor: CMFCToolBarComboBoxButton::CMFCToolBarComboBoxButton
extern "C" void* MS_ABI impl___0CMFCToolBarComboBoxButton__QEAA_IHKH_Z(void* pThis, unsigned int p0, int p1, unsigned long p2, int p3) {
    return new(pThis) CMFCToolBarComboBoxButton(p0, p1, p2, p3);
}
// Symbol: ??0CMFCToolBarComboBoxButton@@QEAA@XZ
// Constructor: CMFCToolBarComboBoxButton::CMFCToolBarComboBoxButton
extern "C" void* MS_ABI impl___0CMFCToolBarComboBoxButton__QEAA_XZ(void* pThis) {
    return new(pThis) CMFCToolBarComboBoxButton();
}
// Symbol: ??1CMFCToolBarComboBoxButton@@UEAA@XZ
// Destructor: CMFCToolBarComboBoxButton::~CMFCToolBarComboBoxButton
extern "C" void MS_ABI impl___1CMFCToolBarComboBoxButton__UEAA_XZ(void* pThis) {
    ((CMFCToolBarComboBoxButton*)pThis)->CMFCToolBarComboBoxButton::~CMFCToolBarComboBoxButton();
}

// ---- functions that the public header defines inline ---------------------------
namespace {
bool IsShown(const CWnd* window) { return window && window->m_hWnd && (::GetWindowLongW(window->m_hWnd, GWL_STYLE) & WS_VISIBLE); }
bool IsPartOf(const CWnd* window, HWND target) { return window && window->m_hWnd && (window->m_hWnd == target || ::IsChild(window->m_hWnd, target)); }
}
CEdit* CMFCToolBarComboBoxButton::GetEditCtrl() { return Own(this).m_pWndEdit; }
CString CMFCToolBarComboBoxButton::GetPrompt() const { return CString(); }
void CMFCToolBarComboBoxButton::EnableWindow(BOOL enable) {
    if (auto* combo = Own(this).m_pWndCombo; combo && combo->m_hWnd) ::EnableWindow(combo->m_hWnd, enable);
    if (auto* edit = Own(this).m_pWndEdit; edit && edit->m_hWnd) ::EnableWindow(edit->m_hWnd, enable);
}
BOOL CMFCToolBarComboBoxButton::IsWindowVisible() { return IsShown(Own(this).m_pWndCombo) || IsShown(Own(this).m_pWndEdit); }
BOOL CMFCToolBarComboBoxButton::IsOwnerOf(HWND window) { return IsPartOf(Own(this).m_pWndCombo, window) || IsPartOf(Own(this).m_pWndEdit, window); }
