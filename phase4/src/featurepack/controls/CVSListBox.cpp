// CVSListBox wraps a single-column editable report view.
#define OPENMFC_APPCORE_IMPL
#include "detail/DlgcommonSupport.h"
#include <algorithm>
#include <cstdlib>
#include <memory>
#include "detail/MessageMapEntries.h"

extern "C" int MS_ABI impl__UTF8ToString_CMFCControlContainer__SAHPEBDAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__H_Z(
    const char*, CString*, int);
extern "C" void* MS_ABI impl___0CTagManager__QEAA_PEB_W_Z(void*, const wchar_t*);
extern "C" void MS_ABI impl___1CTagManager__UEAA_XZ(void*);
extern "C" int MS_ABI impl__ReadBoolProp__YAHAEAVCTagManager__PEB_WAEAH_Z(void*, const wchar_t*, int*);

OPENMFC_BEGIN_MESSAGE_MAP(CVSListBox, CVSListBoxBase)
    ON_NOTIFY(LVN_KEYDOWN, 1, &CVSListBox::OnKeyDown)
    ON_NOTIFY(NM_DBLCLK, 1, &CVSListBox::OnDblclkList)
    ON_NOTIFY(LVN_ENDLABELEDITW, 1, &CVSListBox::OnEndLabelEdit)
    ON_NOTIFY(LVN_GETDISPINFOW, 1, &CVSListBox::OnGetdispinfo)
    ON_NOTIFY(LVN_ITEMCHANGED, 1, &CVSListBox::OnItemChanged)
    ON_MESSAGE(0x37c, &CVSListBox::OnInitControl)
END_MESSAGE_MAP()

namespace {
constexpr DWORD viewStyle = WS_CHILD | WS_VISIBLE | LVS_REPORT | LVS_SINGLESEL | LVS_SHOWSELALWAYS |
                            LVS_EDITLABELS | LVS_NOCOLUMNHEADER;

void SetupList(HWND window) {
    LVCOLUMNW column{};
    column.mask = LVCF_WIDTH;
    ::SendMessageW(window, LVM_INSERTCOLUMNW, 0, reinterpret_cast<LPARAM>(&column));
    ::SendMessageW(window, LVM_SETEXTENDEDLISTVIEWSTYLE, LVS_EX_FULLROWSELECT, LVS_EX_FULLROWSELECT);
}
} // namespace

CVSListBox::~CVSListBox() {
    if (m_wndEdit.GetSafeHwnd()) m_wndEdit.UnsubclassWindow();
    if (m_pWndList && m_pWndList->m_hWnd) m_pWndList->DestroyWindow();
    delete m_pWndList;
    m_pWndList = nullptr;
}

HWND CVSListBoxBase::GetListHwnd() const { return m_hWnd ? ::GetDlgItem(m_hWnd, 1) : nullptr; }

CWnd* CVSListBoxBase::OnCreateList() {
    if (!m_hWnd) return nullptr;
    auto hwnd = GetListHwnd();
    if (!hwnd) {
        hwnd = ::CreateWindowExW(WS_EX_CLIENTEDGE, WC_LISTVIEWW, L"", viewStyle, 0, 0, 0, 0, m_hWnd,
                                 reinterpret_cast<HMENU>(1), ::GetModuleHandleW(nullptr), nullptr);
        if (!hwnd) return nullptr;
        SetupList(hwnd);
    }
    return CWnd::FromHandle(hwnd);
}

CWnd* CVSListBox::OnCreateList() {
    if (!m_hWnd) return nullptr;
    if (GetListHwnd()) return m_pWndList;
    INITCOMMONCONTROLSEX init{sizeof(init), ICC_LISTVIEW_CLASSES};
    if (!::InitCommonControlsEx(&init)) return nullptr;
    auto child = std::make_unique<CListCtrl>();
    if (!child->CWnd::CreateEx(WS_EX_CLIENTEDGE, WC_LISTVIEWW, L"", viewStyle, RECT{}, this, 1)) return nullptr;
    delete m_pWndList;
    m_pWndList = child.release();
    SetupList(m_pWndList->m_hWnd);
    return m_pWndList;
}

void CVSListBoxBase::OnSizeList() {
    const auto list = GetListHwnd();
    RECT client{};
    if (list && ::GetClientRect(list, &client))
        ::SendMessageW(list, LVM_SETCOLUMNWIDTH, 0, (std::max)(0L, client.right - ::GetSystemMetrics(SM_CXVSCROLL)));
}

int CVSListBoxBase::AddItem(const CString& text, DWORD_PTR data, int index) {
    const auto list = GetListHwnd();
    if (!list) return -1;
    LVITEMW item{};
    item.mask = LVIF_TEXT | LVIF_PARAM | LVIF_IMAGE;
    item.iItem = index < 0 ? GetCount() : index;
    item.pszText = const_cast<LPWSTR>(text.GetString());
    item.lParam = static_cast<LPARAM>(data);
    item.iImage = I_IMAGECALLBACK;
    const int inserted = static_cast<int>(::SendMessageW(list, LVM_INSERTITEMW, 0, reinterpret_cast<LPARAM>(&item)));
    if (inserted == 0) SelectItem(0);
    return inserted;
}

BOOL CVSListBoxBase::RemoveItem(int index) {
    const auto list = GetListHwnd();
    const int selected = GetSelItem();
    if (!list || !::SendMessageW(list, LVM_DELETEITEM, index, 0)) return FALSE;
    // The native return value indicates reselection, including after a
    // deletion of the last row, which removes it but cannot select another.
    const int remaining = GetCount();
    if (selected != index || !remaining) return FALSE;
    SelectItem((std::min)(index, remaining - 1));
    return TRUE;
}

int CVSListBoxBase::GetCount() const {
    auto list = GetListHwnd();
    return list ? static_cast<int>(::SendMessageW(list, LVM_GETITEMCOUNT, 0, 0)) : 0;
}

int CVSListBoxBase::GetSelItem() const {
    auto list = GetListHwnd();
    return list ? static_cast<int>(::SendMessageW(list, LVM_GETNEXTITEM, -1, LVNI_SELECTED)) : -1;
}

BOOL CVSListBoxBase::SelectItem(int index) {
    const auto list = GetListHwnd();
    if (!list || index < 0 || index >= GetCount()) return FALSE;
    LVITEMW item{};
    item.state = item.stateMask = LVIS_SELECTED | LVIS_FOCUSED;
    if (!::SendMessageW(list, LVM_SETITEMSTATE, index, reinterpret_cast<LPARAM>(&item))) return FALSE;
    return static_cast<BOOL>(::SendMessageW(list, LVM_ENSUREVISIBLE, index, FALSE));
}

CString CVSListBoxBase::GetItemText(int index) const {
    CString text;
    auto list = GetListHwnd();
    if (!list || index < 0 || index >= GetCount()) return text;
    LVITEMW item{};
    for (int cap = 256; ; cap *= 2) {
        item.cchTextMax = cap;
        item.pszText = text.GetBuffer(cap);
        const int length = static_cast<int>(::SendMessageW(list, LVM_GETITEMTEXTW, index, reinterpret_cast<LPARAM>(&item)));
        text.ReleaseBuffer(length);
        if (length < cap - 1 || cap > INT_MAX / 2) break;
    }
    return text;
}

void CVSListBoxBase::SetItemText(int index, const CString& text) {
    LVITEMW item{};
    item.pszText = const_cast<LPWSTR>(text.GetString());
    if (auto list = GetListHwnd()) ::SendMessageW(list, LVM_SETITEMTEXTW, index, reinterpret_cast<LPARAM>(&item));
}

DWORD_PTR CVSListBoxBase::GetItemData(int index) const {
    LVITEMW item{};
    item.mask = LVIF_PARAM;
    item.iItem = index;
    if (auto list = GetListHwnd()) ::SendMessageW(list, LVM_GETITEMW, 0, reinterpret_cast<LPARAM>(&item));
    return static_cast<DWORD_PTR>(item.lParam);
}

void CVSListBoxBase::SetItemData(int index, DWORD_PTR data) {
    LVITEMW item{};
    item.mask = LVIF_PARAM;
    item.iItem = index;
    item.lParam = static_cast<LPARAM>(data);
    if (auto list = GetListHwnd()) ::SendMessageW(list, LVM_SETITEMW, 0, reinterpret_cast<LPARAM>(&item));
}

BOOL CVSListBoxBase::EditItem(int index) {
    const HWND list = GetListHwnd();
    if (!list || !SelectItem(index)) return FALSE;
    ::SetFocus(list);
    return ::SendMessageW(list, LVM_EDITLABELW, index, 0) != 0;
}

BOOL CVSListBox::EditItem(int index) {
    if (!CVSListBoxBase::EditItem(index)) return FALSE;
    auto edit = ListView_GetEditControl(GetListHwnd());
    if (edit && !m_wndEdit.GetSafeHwnd() && m_wndEdit.SubclassWindow(edit))
        m_wndEdit.LockSize(this, m_bBrowseButton);
    return edit != nullptr;
}

void CVSListBox::OnDblclkList(NMHDR*, LRESULT* result) {
    if (result) *result = 0;
    const int selected = GetSelItem();
    if (selected == -1) CreateNewItem();
    else EditItem(selected);
}

void CVSListBox::OnEndLabelEdit(NMHDR* header, LRESULT* result) {
    if (result) *result = 0;
    if (!header) return;
    if (m_wndEdit.GetSafeHwnd()) m_wndEdit.UnsubclassWindow();
    OnEndEditLabel(reinterpret_cast<NMLVDISPINFOW*>(header)->item.pszText);
}

void CVSListBox::OnGetdispinfo(NMHDR* header, LRESULT* result) {
    if (result) *result = 0;
    if (!header) return;
    auto& item = reinterpret_cast<NMLVDISPINFOW*>(header)->item;
    if (item.mask & LVIF_IMAGE) item.iImage = OnGetImage(&item);
}

void CVSListBox::OnItemChanged(NMHDR* header, LRESULT* result) {
    if (result) *result = 0;
    if (!header) return;
    const auto& change = *reinterpret_cast<NMLISTVIEW*>(header);
    if ((change.uNewState & LVIS_SELECTED) && !(change.uOldState & LVIS_SELECTED)) OnSelectionChanged();
}

void CVSListBox::OnKeyDown(NMHDR* header, LRESULT* result) {
    if (result) *result = 0;
    if (!header) return;
    const WORD key = reinterpret_cast<NMLVKEYDOWN*>(header)->wVKey;
    BYTE flags = 0;
    if (::GetKeyState(VK_CONTROL) < 0) flags |= FCONTROL;
    if (::GetKeyState(VK_SHIFT) < 0) flags |= FSHIFT;
    if (::GetKeyState(VK_MENU) < 0) flags |= FALT;
    auto pos = m_lstKeyAccell.GetHeadPosition();
    for (int i = 0; pos.pNode; ++i) {
        const auto accel = m_lstKeyAccell.GetNext(pos);
        if (accel && LOWORD(accel) == key && LOBYTE(HIWORD(accel)) == flags) {
            OnClickButton(i);
            return;
        }
    }
    OnKey(key, flags);
}

BOOL CVSListBox::PreTranslateMessage(MSG* message) {
    if (!message) return FALSE;
    const HWND list = GetListHwnd();
    if (message->message == WM_LBUTTONDOWN && list && !ListView_GetEditControl(list) && list == ::GetFocus()) {
        m_ptClick = CPoint(-1, -1);
        LVHITTESTINFO hit{};
        hit.pt = message->pt;
        ::ScreenToClient(list, &hit.pt);
        const int index = ListView_HitTest(list, &hit);
        constexpr UINT both = LVIS_SELECTED | LVIS_FOCUSED;
        if (index >= 0 && (hit.flags & LVHT_ONITEMLABEL) && (ListView_GetItemState(list, index, both) & both) == both) {
            m_ptClick = CPoint(hit.pt.x, hit.pt.y);
            ::SetCapture(m_hWnd);
            return TRUE;
        }
    } else if (message->message == WM_LBUTTONUP && list && (m_ptClick.x != -1 || m_ptClick.y != -1)) {
        ::ReleaseCapture();
        LVHITTESTINFO hit{};
        hit.pt = message->pt;
        ::ScreenToClient(list, &hit.pt);
        const int index = ListView_HitTest(list, &hit);
        const bool same = index >= 0 && std::abs(hit.pt.x - m_ptClick.x) < ::GetSystemMetrics(SM_CXDRAG) &&
                                      std::abs(hit.pt.y - m_ptClick.y) < ::GetSystemMetrics(SM_CYDRAG);
        m_ptClick = CPoint(-1, -1);
        if (same) EditItem(index);
        return TRUE;
    }
    return CWnd::PreTranslateMessage(message);
}

LRESULT CVSListBox::OnInitControl(WPARAM size, LPARAM data) {
    if (!data || size > INT_MAX) return 0;
    CString xml;
    impl__UTF8ToString_CMFCControlContainer__SAHPEBDAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__H_Z(
        reinterpret_cast<const char*>(data), &xml, static_cast<int>(size));
    alignas(CTagManager) BYTE properties[sizeof(CTagManager)]{};
    impl___0CTagManager__QEAA_PEB_W_Z(properties, xml.GetString());
    const std::unique_ptr<void, decltype(&impl___1CTagManager__UEAA_XZ)> release(properties, impl___1CTagManager__UEAA_XZ);
    BOOL enabled = FALSE;
    if (impl__ReadBoolProp__YAHAEAVCTagManager__PEB_WAEAH_Z(properties, L"MFCVSListbox_BrowseButton", &enabled))
        EnableBrowseButton(enabled);
    const wchar_t* attrs[] = {L"MFCVSListbox_NewButton", L"MFCVSListbox_RemoveButton",
                              L"MFCVSListbox_UpButton", L"MFCVSListbox_DownButton"};
    UINT mask = 0;
    for (int i = 0; i < 4; ++i) {
        enabled = FALSE;
        if (impl__ReadBoolProp__YAHAEAVCTagManager__PEB_WAEAH_Z(properties, attrs[i], &enabled) &&
            enabled && GetButtonNum(UINT(-11 - i)) == -1) mask |= 1U << i;
    }
    if (mask) SetStandardButtons(mask);
    return 0;
}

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
    return pThis ? pThis->CVSListBox::OnCreateList() : nullptr;
}
// Symbol: ?OnDblclkList@CVSListBox@@IEAAXPEAUtagNMHDR@@PEA_J@Z
extern "C" void MS_ABI impl__OnDblclkList_CVSListBox__IEAAXPEAUtagNMHDR__PEA_J_Z(CVSListBox* pThis, NMHDR* pNMHDR, __int64* pResult) {
    if (pThis) pThis->CVSListBox::OnDblclkList(pNMHDR, pResult);
}
// Symbol: ?OnEndLabelEdit@CVSListBox@@IEAAXPEAUtagNMHDR@@PEA_J@Z
extern "C" void MS_ABI impl__OnEndLabelEdit_CVSListBox__IEAAXPEAUtagNMHDR__PEA_J_Z(CVSListBox* pThis, NMHDR* pNMHDR, __int64* pResult) {
    if (pThis) pThis->CVSListBox::OnEndLabelEdit(pNMHDR, pResult);
}
// Symbol: ?OnGetdispinfo@CVSListBox@@IEAAXPEAUtagNMHDR@@PEA_J@Z
extern "C" void MS_ABI impl__OnGetdispinfo_CVSListBox__IEAAXPEAUtagNMHDR__PEA_J_Z(CVSListBox* pThis, NMHDR* pNMHDR, __int64* pResult) {
    if (pThis) pThis->CVSListBox::OnGetdispinfo(pNMHDR, pResult);
}
// Symbol: ?OnInitControl@CVSListBox@@IEAA_J_K_J@Z
extern "C" __int64 MS_ABI impl__OnInitControl_CVSListBox__IEAA_J_K_J_Z(CVSListBox* pThis, WPARAM size, LPARAM data) {
    return pThis ? pThis->CVSListBox::OnInitControl(size, data) : 0;
}
// Symbol: ?OnItemChanged@CVSListBox@@IEAAXPEAUtagNMHDR@@PEA_J@Z
extern "C" void MS_ABI impl__OnItemChanged_CVSListBox__IEAAXPEAUtagNMHDR__PEA_J_Z(CVSListBox* pThis, NMHDR* pNMHDR, __int64* pResult) {
    if (pThis) pThis->CVSListBox::OnItemChanged(pNMHDR, pResult);
}
// Symbol: ?OnKeyDown@CVSListBox@@IEAAXPEAUtagNMHDR@@PEA_J@Z
extern "C" void MS_ABI impl__OnKeyDown_CVSListBox__IEAAXPEAUtagNMHDR__PEA_J_Z(CVSListBox* pThis, NMHDR* pNMHDR, __int64* pResult) {
    if (pThis) pThis->CVSListBox::OnKeyDown(pNMHDR, pResult);
}
// Symbol: ?OnSizeList@CVSListBox@@MEAAXXZ
extern "C" void MS_ABI impl__OnSizeList_CVSListBox__MEAAXXZ(CVSListBox* pThis) {
    if (pThis) pThis->CVSListBoxBase::OnSizeList();
}
// Symbol: ?PreTranslateMessage@CVSListBox@@UEAAHPEAUtagMSG@@@Z
extern "C" int MS_ABI impl__PreTranslateMessage_CVSListBox__UEAAHPEAUtagMSG___Z(CVSListBox* pThis, MSG* pMsg) {
    return pThis ? pThis->CVSListBox::PreTranslateMessage(pMsg) : FALSE;
}
// Symbol: ?AddItem@CVSListBox@@UEAAHAEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@_KH@Z
extern "C" int MS_ABI impl__AddItem_CVSListBox__UEAAHAEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___KH_Z(
    CVSListBox* pThis, const CString* p0, uintptr_t p1, int p2) {
    return pThis && p0 ? pThis->CVSListBoxBase::AddItem(*p0, p1, p2) : LB_ERR;
}
// Symbol: ?RemoveItem@CVSListBox@@UEAAHH@Z
extern "C" int MS_ABI impl__RemoveItem_CVSListBox__UEAAHH_Z(CVSListBox* pThis, int p0) {
    return pThis ? pThis->CVSListBoxBase::RemoveItem(p0) : LB_ERR;
}
// Symbol: ?GetCount@CVSListBox@@UEBAHXZ
extern "C" int MS_ABI impl__GetCount_CVSListBox__UEBAHXZ(const CVSListBox* pThis) {
    return pThis ? pThis->CVSListBoxBase::GetCount() : 0;
}
// Symbol: ?GetSelItem@CVSListBox@@UEBAHXZ
extern "C" int MS_ABI impl__GetSelItem_CVSListBox__UEBAHXZ(const CVSListBox* pThis) {
    return pThis ? pThis->CVSListBoxBase::GetSelItem() : LB_ERR;
}
// Symbol: ?SelectItem@CVSListBox@@UEAAHH@Z
extern "C" int MS_ABI impl__SelectItem_CVSListBox__UEAAHH_Z(CVSListBox* pThis, int p0) {
    return pThis ? pThis->CVSListBoxBase::SelectItem(p0) : LB_ERR;
}
// Symbol: ?EditItem@CVSListBox@@UEAAHH@Z
extern "C" int MS_ABI impl__EditItem_CVSListBox__UEAAHH_Z(CVSListBox* pThis, int p0) {
    return pThis ? pThis->CVSListBox::EditItem(p0) : LB_ERR;
}
// Symbol: ?GetItemData@CVSListBox@@UEBA_KH@Z
extern "C" uintptr_t MS_ABI impl__GetItemData_CVSListBox__UEBA_KH_Z(const CVSListBox* pThis, int p0) {
    return pThis ? pThis->CVSListBoxBase::GetItemData(p0) : 0;
}
// Symbol: ?SetItemData@CVSListBox@@UEAAXH_K@Z
extern "C" void MS_ABI impl__SetItemData_CVSListBox__UEAAXH_K_Z(CVSListBox* pThis, int p0, uintptr_t p1) {
    if (pThis) pThis->CVSListBoxBase::SetItemData(p0, p1);
}
// Symbol: ?GetItemText@CVSListBox@@UEBA?AV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@H@Z
extern "C" CString* MS_ABI impl__GetItemText_CVSListBox__UEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__H_Z(
    const CVSListBox* pThis, CString* result, int p0) {
    return new(result) CString(pThis ? pThis->CVSListBoxBase::GetItemText(p0) : CString());
}
// Symbol: ?SetItemText@CVSListBox@@MEAAXHAEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@@Z
extern "C" void MS_ABI impl__SetItemText_CVSListBox__MEAAXHAEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
    CVSListBox* pThis, int p0, const CString* p1) {
    if (pThis && p1) pThis->CVSListBoxBase::SetItemText(p0, *p1);
}
