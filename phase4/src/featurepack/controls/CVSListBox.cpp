// CVSListBox — OpenMFC implementation.
// Sources: dlgcommon.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/DlgcommonSupport.h"
#include "detail/RetailControlDispatch.h"
extern "C" int MS_ABI impl__PreTranslateMessage_CWnd__UEAAHPEAUtagMSG___Z(CWnd*, MSG*);

// GetMessageMap/GetThisMessageMap for CVSListBox live in featurepack/controls/MessageMaps.cpp
// (classCVSListBox_msgmap, base map CVSListBoxBase). Retail agrees: ?GetThisMessageMap@
// CVSListBox@@KAPEBUAFX_MSGMAP@@XZ in mfc140.dll returns the AFX_MSGMAP at 0x18031d498,
// whose pfnGetBaseMap is ?GetThisMessageMap@CVSListBoxBase@@KAPEBUAFX_MSGMAP@@XZ. The
// copies that used to be here returned CListBox's map; retail's CVSListBox derives from
// CVSListBoxBase (itself over CStatic), so CListBox is nowhere in the chain.
// Symbol: ?GetRuntimeClass@CVSListBox@@UEBAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetRuntimeClass_CVSListBox__UEBAPEAUCRuntimeClass__XZ(const CVSListBox* pThis) {
    return pThis ? pThis->CVSListBox::GetRuntimeClass() : CVSListBox::GetThisClass();
}
// Symbol: ?GetThisClass@CVSListBox@@SAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CVSListBox__SAPEAUCRuntimeClass__XZ() {
    return CVSListBox::GetThisClass();
}
// Symbol: ?OnCreateList@CVSListBox@@MEAAPEAVCWnd@@XZ
extern "C" CWnd* MS_ABI impl__OnCreateList_CVSListBox__MEAAPEAVCWnd__XZ(CVSListBox* pThis) {
    return pThis;
}
// Symbol: ?OnDblclkList@CVSListBox@@IEAAXPEAUtagNMHDR@@PEA_J@Z
extern "C" void MS_ABI impl__OnDblclkList_CVSListBox__IEAAXPEAUtagNMHDR__PEA_J_Z(CVSListBox* pThis, NMHDR* pNMHDR, __int64* pResult) {
    (void)pThis;
    (void)pNMHDR;
    if (pResult) *pResult = 0;
}
// Symbol: ?OnEndLabelEdit@CVSListBox@@IEAAXPEAUtagNMHDR@@PEA_J@Z
extern "C" void MS_ABI impl__OnEndLabelEdit_CVSListBox__IEAAXPEAUtagNMHDR__PEA_J_Z(CVSListBox* pThis, NMHDR* pNMHDR, __int64* pResult) {
    (void)pThis;
    (void)pNMHDR;
    if (pResult) *pResult = 0;
}
// Symbol: ?OnGetdispinfo@CVSListBox@@IEAAXPEAUtagNMHDR@@PEA_J@Z
extern "C" void MS_ABI impl__OnGetdispinfo_CVSListBox__IEAAXPEAUtagNMHDR__PEA_J_Z(CVSListBox* pThis, NMHDR* pNMHDR, __int64* pResult) {
    (void)pThis;
    (void)pNMHDR;
    if (pResult) *pResult = 0;
}
// Symbol: ?OnInitControl@CVSListBox@@IEAA_J_K_J@Z
extern "C" __int64 MS_ABI impl__OnInitControl_CVSListBox__IEAA_J_K_J_Z(CVSListBox* pThis, unsigned __int64, __int64) {
    return pThis ? TRUE : FALSE;
}
// Symbol: ?OnItemChanged@CVSListBox@@IEAAXPEAUtagNMHDR@@PEA_J@Z
extern "C" void MS_ABI impl__OnItemChanged_CVSListBox__IEAAXPEAUtagNMHDR__PEA_J_Z(CVSListBox* pThis, NMHDR* pNMHDR, __int64* pResult) {
    (void)pThis;
    (void)pNMHDR;
    if (pResult) *pResult = 0;
}
// Symbol: ?OnKeyDown@CVSListBox@@IEAAXPEAUtagNMHDR@@PEA_J@Z
extern "C" void MS_ABI impl__OnKeyDown_CVSListBox__IEAAXPEAUtagNMHDR__PEA_J_Z(CVSListBox* pThis, NMHDR* pNMHDR, __int64* pResult) {
    (void)pThis;
    (void)pNMHDR;
    if (pResult) *pResult = 0;
}
// Symbol: ?OnSizeList@CVSListBox@@MEAAXXZ
extern "C" void MS_ABI impl__OnSizeList_CVSListBox__MEAAXXZ(CVSListBox* pThis) {
    if (pThis && pThis->GetSafeHwnd()) {
        ::InvalidateRect(pThis->GetSafeHwnd(), nullptr, TRUE);
    }
}
// Retail mfc140u RVA 0x1c6f80.
// Symbol: ?PreTranslateMessage@CVSListBox@@UEAAHPEAUtagMSG@@@Z
extern "C" int MS_ABI impl__PreTranslateMessage_CVSListBox__UEAAHPEAUtagMSG___Z(CVSListBox* pThis, MSG* pMsg) {
    CWnd* list = pThis->m_pWndList;
    if (pMsg->message == WM_LBUTTONDOWN && list && !::SendMessageW(list->m_hWnd, LVM_GETEDITCONTROL, 0, 0) && ::GetFocus() == list->m_hWnd) {
        pThis->m_ptClick = CPoint(-1, -1);
        LVHITTESTINFO hit = {}; hit.pt = pMsg->pt; ::ScreenToClient(list->m_hWnd, &hit.pt);
        int item = int(::SendMessageW(list->m_hWnd, LVM_HITTEST, 0, LPARAM(&hit)));
        if (item >= 0 && (hit.flags & LVHT_ONITEMLABEL) && (::SendMessageW(list->m_hWnd, LVM_GETITEMSTATE, item, 3) & 3) == 3) {
            pThis->m_ptClick = CPoint(hit.pt.x, hit.pt.y);
            ::SetCapture(pThis->m_hWnd); return TRUE;
        }
    } else if (pMsg->message == WM_LBUTTONUP && (pThis->m_ptClick.x != -1 || pThis->m_ptClick.y != -1)) {
        ::ReleaseCapture();
        LVHITTESTINFO hit = {}; hit.pt = pMsg->pt; ::ScreenToClient(list->m_hWnd, &hit.pt);
        int item = int(::SendMessageW(list->m_hWnd, LVM_HITTEST, 0, LPARAM(&hit)));
        BOOL edit = item >= 0 && std::abs(hit.pt.x - pThis->m_ptClick.x) < ::GetSystemMetrics(SM_CXDRAG) && std::abs(hit.pt.y - pThis->m_ptClick.y) < ::GetSystemMetrics(SM_CYDRAG);
        pThis->m_ptClick = CPoint(-1, -1);
        if (edit) RetailControlCall<BOOL>(pThis, 102, item);
        return TRUE;
    }
    return impl__PreTranslateMessage_CWnd__UEAAHPEAUtagMSG___Z(pThis, pMsg);
}
// Symbol: ?AddItem@CVSListBox@@UEAAHAEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@_KH@Z
extern "C" int MS_ABI impl__AddItem_CVSListBox__UEAAHAEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___KH_Z(
    CVSListBox* pThis, const CString* p0, uintptr_t p1, int p2) {
    return pThis && p0 ? pThis->CVSListBox::AddItem(*p0, p1, p2) : LB_ERR;
}
// Symbol: ?RemoveItem@CVSListBox@@UEAAHH@Z
extern "C" int MS_ABI impl__RemoveItem_CVSListBox__UEAAHH_Z(CVSListBox* pThis, int p0) {
    return pThis ? pThis->CVSListBox::RemoveItem(p0) : LB_ERR;
}
// Symbol: ?GetCount@CVSListBox@@UEBAHXZ
extern "C" int MS_ABI impl__GetCount_CVSListBox__UEBAHXZ(const CVSListBox* pThis) {
    return pThis ? pThis->CVSListBox::GetCount() : 0;
}
// Symbol: ?GetSelItem@CVSListBox@@UEBAHXZ
extern "C" int MS_ABI impl__GetSelItem_CVSListBox__UEBAHXZ(const CVSListBox* pThis) {
    return pThis ? pThis->CVSListBox::GetSelItem() : LB_ERR;
}
// Symbol: ?SelectItem@CVSListBox@@UEAAHH@Z
extern "C" int MS_ABI impl__SelectItem_CVSListBox__UEAAHH_Z(CVSListBox* pThis, int p0) {
    return pThis ? pThis->CVSListBox::SelectItem(p0) : LB_ERR;
}
// Symbol: ?EditItem@CVSListBox@@UEAAHH@Z
extern "C" int MS_ABI impl__EditItem_CVSListBox__UEAAHH_Z(CVSListBox* pThis, int p0) {
    return pThis ? pThis->CVSListBox::EditItem(p0) : LB_ERR;
}
// Symbol: ?GetItemData@CVSListBox@@UEBA_KH@Z
extern "C" uintptr_t MS_ABI impl__GetItemData_CVSListBox__UEBA_KH_Z(const CVSListBox* pThis, int p0) {
    return pThis ? pThis->CVSListBox::GetItemData(p0) : 0;
}
// Symbol: ?SetItemData@CVSListBox@@UEAAXH_K@Z
extern "C" void MS_ABI impl__SetItemData_CVSListBox__UEAAXH_K_Z(CVSListBox* pThis, int p0, uintptr_t p1) {
    if (pThis) pThis->CVSListBox::SetItemData(p0, p1);
}
// Symbol: ?GetItemText@CVSListBox@@UEBA?AV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@H@Z
extern "C" void MS_ABI impl__GetItemText_CVSListBox__UEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__H_Z(
    const CVSListBox* pThis, CString* __ret, int p0) {
    new(__ret) CString(pThis ? pThis->CVSListBox::GetItemText(p0) : CString());
}
// Symbol: ?SetItemText@CVSListBox@@MEAAXHAEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@@Z
extern "C" void MS_ABI impl__SetItemText_CVSListBox__MEAAXHAEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
    CVSListBox* pThis, int p0, const CString* p1) {
    if (pThis && p1) pThis->CVSListBox::SetItemText(p0, *p1);
}
namespace {
HWND VsListWindow(const CVSListBox* p) { return p && p->m_hWnd && p->m_pWndList ? p->m_pWndList->m_hWnd : nullptr; }
template<class R, class... A> R VsVirtual(CVSListBox* p, size_t slot, A... args) {
    return reinterpret_cast<R (MS_ABI*)(CVSListBox*, A...)>((*reinterpret_cast<void***>(p))[slot])(p, args...);
}
}
// Retail RVAs 0x1c66e0..0x1c6bca: all item state belongs to m_pWndList.
int CVSListBox::AddItem(const CString& text, uintptr_t data, int index) {
    HWND list = VsListWindow(this);
    if (!list) return -1;
    if (index < 0) index = static_cast<int>(::SendMessageW(list, LVM_GETITEMCOUNT, 0, 0));
    LVITEMW item{};
    item.mask = LVIF_TEXT | LVIF_IMAGE;
    item.iItem = index;
    item.pszText = const_cast<wchar_t*>(text.GetString());
    item.iImage = -1;
    int inserted = static_cast<int>(::SendMessageW(list, LVM_INSERTITEMW, 0, reinterpret_cast<LPARAM>(&item)));
    item = {};
    item.mask = LVIF_PARAM;
    item.iItem = inserted;
    item.lParam = data;
    ::SendMessageW(list, LVM_SETITEMW, 0, reinterpret_cast<LPARAM>(&item));
    if (inserted == 0) VsVirtual<BOOL>(this, 97, 0);
    return inserted;
}
int CVSListBox::RemoveItem(int index) {
    HWND list = VsListWindow(this);
    if (!list) return FALSE;
    int selected = VsVirtual<int>(this, 96);
    if (!::SendMessageW(list, LVM_DELETEITEM, index, 0) || selected != index) return FALSE;
    int count = VsVirtual<int>(this, 95);
    if (!count) return FALSE;
    VsVirtual<BOOL>(this, 97, index < VsVirtual<int>(this, 95) ? index : index - 1);
    return TRUE;
}
int CVSListBox::GetCount() const {
    HWND list = VsListWindow(this);
    return list ? static_cast<int>(::SendMessageW(list, LVM_GETITEMCOUNT, 0, 0)) : -1;
}
int CVSListBox::GetSelItem() const {
    HWND list = VsListWindow(this);
    return list ? static_cast<int>(::SendMessageW(list, LVM_GETNEXTITEM, -1, LVNI_SELECTED)) : -1;
}
int CVSListBox::SelectItem(int index) {
    HWND list = VsListWindow(this);
    if (!list) return FALSE;
    LVITEMW item{};
    item.state = item.stateMask = LVIS_SELECTED | LVIS_FOCUSED;
    if (!::SendMessageW(list, LVM_SETITEMSTATE, index, reinterpret_cast<LPARAM>(&item))) return FALSE;
    return static_cast<int>(::SendMessageW(list, LVM_ENSUREVISIBLE, index, FALSE));
}
extern "C" int MS_ABI impl__SubclassWindow_CWnd__QEAAHPEAUHWND_____Z(CWnd*, HWND);
extern "C" void MS_ABI impl__EnableBrowseButton_CMFCEditBrowseCtrl__QEAAXH_Z(void*, int);
int CVSListBox::EditItem(int index) {
    m_wndEdit.m_pParentList = nullptr;
    m_wndEdit.m_bLocked = FALSE;
    HWND list = VsListWindow(this);
    if (!list) return FALSE;
    ::SetFocus(list);
    HWND edit = reinterpret_cast<HWND>(::SendMessageW(list, LVM_EDITLABELW, index, 0));
    if (!edit) return FALSE;
    impl__SubclassWindow_CWnd__QEAAHPEAUHWND_____Z(&m_wndEdit, edit);
    impl__EnableBrowseButton_CMFCEditBrowseCtrl__QEAAXH_Z(&m_wndEdit, m_bBrowseButton);
    RECT item{};
    item.left = LVIR_LABEL;
    ::SendMessageW(list, LVM_GETITEMRECT, index, reinterpret_cast<LPARAM>(&item));
    RECT client{};
    ::GetClientRect(edit, &client);
    ::SetWindowPos(edit, nullptr, -1, -1, item.right - item.left, client.bottom - client.top, SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE);
    m_wndEdit.m_pParentList = this;
    m_wndEdit.m_bLocked = TRUE;
    auto position = m_lstButtons.GetTailPosition();
    while (position != decltype(position)()) {
        CMFCButton* button = m_lstButtons.GetPrev(position);
        if (button) ::EnableWindow(button->m_hWnd, FALSE);
    }
    return TRUE;
}
uintptr_t CVSListBox::GetItemData(int index) const {
    HWND list = VsListWindow(this);
    if (!list) return 0;
    LVITEMW item{};
    item.mask = LVIF_PARAM;
    item.iItem = index;
    ::SendMessageW(list, LVM_GETITEMW, 0, reinterpret_cast<LPARAM>(&item));
    return item.lParam;
}
void CVSListBox::SetItemData(int index, uintptr_t data) {
    HWND list = VsListWindow(this);
    if (!list) return;
    LVITEMW item{};
    item.mask = LVIF_PARAM;
    item.iItem = index;
    item.lParam = data;
    ::SendMessageW(list, LVM_SETITEMW, 0, reinterpret_cast<LPARAM>(&item));
}
CString CVSListBox::GetItemText(int index) const {
    CString text;
    HWND list = VsListWindow(this);
    if (!list) return text;
    int capacity = 128;
    for (;;) {
        LVITEMW item{};
        item.iSubItem = 0;
        item.pszText = text.GetBuffer(capacity);
        item.cchTextMax = capacity;
        int copied = static_cast<int>(::SendMessageW(list, LVM_GETITEMTEXTW, index, reinterpret_cast<LPARAM>(&item)));
        text.ReleaseBuffer(copied);
        if (copied < capacity - 1) return text;
        capacity *= 2;
    }
}
void CVSListBox::SetItemText(int index, const CString& text) {
    HWND list = VsListWindow(this);
    if (!list) return;
    LVITEMW item{};
    item.pszText = const_cast<wchar_t*>(text.GetString());
    ::SendMessageW(list, LVM_SETITEMTEXTW, index, reinterpret_cast<LPARAM>(&item));
}
