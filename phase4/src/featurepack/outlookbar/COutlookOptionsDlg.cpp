// COutlookOptionsDlg — OpenMFC implementation.
#include "detail/ManualSmallStubImplementationsSupport.h"

#include <cstddef>
#include <new>

// COutlookOptionsDlg is private to the Outlook bar. Its controls and parent
// reference have fixed locations in caller-supplied storage in mfc140u.
//   ??0COutlookOptionsDlg (ctor)       0x9e850     OnDblclkList   0x9eab0
//   scalar deleting dtor (vslot 1)     0x9e8e0     OnMoveDown     0x9eb10
//   DoDataExchange       (vslot 66)    0x9e9a0     OnMoveUp       0x9eb20
//   OnSelchange                        0x9ea20     OnInitDialog   0x9eb30 (vslot 96)
//   OnOK                 (vslot 98)    0x9ed10     OnReset        0x9ee60
//   MoveItem                           0x9f0c0
//
// Layout, from the constructor (0x9e850, mfc140u):
//     CDialog::CDialog(IDD_AFXBARRES_OUTLOOKBAR_OPTIONS /*17004*/, &parent);
//     +0x130, +0x218, +0x300: CWnd::CWnd() then the CButton vftable
//     +0x3e8: CMFCToolBarsListCheckBox::CMFCToolBarsListCheckBox()
//     +0x500: the CMFCOutlookBarTabCtrl& parent (stored as a pointer)
// and the scalar deleting destructor (0x9e8e0) passes 0x508 as the size to its
// sized-delete path, destroying +0x3e8, +0x300, +0x218, +0x130 then CDialog.
// Which button is which follows from the handlers: OnSelchange enables +0x130
// when the selection is > 0 (move up) and +0x218 when it is < count-1 (move
// down); OnInitDialog hides +0x300 (reset); DoDataExchange binds them to
// IDC_AFXBARRES_MOVEUP 17025, IDC_AFXBARRES_MOVEDOWN 17026 and
// IDC_AFXBARRES_RESET 16613, and the list to IDC_AFXBARRES_LIST 16923.
//
// The parent's retail vtable calls were checked against the
// CMFCOutlookBarTabCtrl vftable (the one its constructor stores): slot 108
// (+0x360) ShowTab, slot 113 (+0x388) GetTabLabel, slot 138 (+0x450)
// GetTabByID and slot 161 (+0x508) IsTabVisible all hold the CMFCBaseTabCtrl
// implementations -- CMFCOutlookBarTabCtrl overrides none of them
// (afxoutlookbartabctrl.h).
//
extern "C" int   MS_ABI impl__OnInitDialog_CDialog__UEAAHXZ(CDialog* pThis);                                           // detail/DlgcoreSupport.cpp
extern "C" void  MS_ABI impl__OnOK_CDialog__MEAAXXZ(CDialog* pThis);                                                   // detail/DlgcoreSupport.cpp
extern "C" void  MS_ABI impl__DDX_Control__YAXPEAVCDataExchange__HAEAVCWnd___Z(void* pDX, int nIDC, void* pv);       // core/runtime/DdxExchange.cpp
extern "C" CWnd* MS_ABI impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(HWND hWnd);                                     // core/window/CWnd.cpp
extern "C" int   MS_ABI impl__ShowWindow_CWnd__QEAAHH_Z(CWnd* pThis, int nCmdShow);                                   // core/window/CWnd.cpp
extern "C" int   MS_ABI impl__EnableWindow_CWnd__QEAAHH_Z(CWnd* pThis, int bEnable);                                  // core/window/CWnd.cpp
extern "C" unsigned long MS_ABI impl__GetExStyle_CWnd__QEBAKXZ(const CWnd* pThis);                                    // core/window/Thunks.cpp
extern "C" int   MS_ABI impl__ModifyStyleEx_CWnd__QEAAHKKI_Z(CWnd* pThis, unsigned long dwRemove, unsigned long dwAdd, unsigned int nFlags);   // core/window/CWnd.cpp
extern "C" int   MS_ABI impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(const CObject* pThis, const CRuntimeClass* pClass);   // core/runtime/CObject.cpp
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCOutlookBar__SAPEAUCRuntimeClass__XZ();                        // featurepack/outlookbar/RuntimeClasses.cpp
extern "C" CWinThread* MS_ABI impl__AfxGetThread__YAPEAVCWinThread__XZ();                                             // core/app/Globals.cpp
extern "C" CWnd* MS_ABI impl__GetMainWnd_CWinThread__UEAAPEAVCWnd__XZ(CWinThread* pThis);                             // core/app/CWinThread.cpp
extern "C" void  MS_ABI impl__GetText_CListBox__QEBAXHAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(const CListBox* pThis, int nIndex, CString* rString);   // core/controls/CListBox.cpp
extern "C" int   MS_ABI impl__GetCheck_CCheckListBox__QEAAHH_Z(CCheckListBox* pThis, int nIndex);                    // core/controls/CCheckListBox.cpp
extern "C" void  MS_ABI impl__SetCheck_CCheckListBox__QEAAXHH_Z(CCheckListBox* pThis, int nIndex, int nCheck);        // core/controls/CCheckListBox.cpp
extern "C" int   MS_ABI impl__GetTabLabel_CMFCBaseTabCtrl__UEBAHHAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(const CMFCBaseTabCtrl* pThis, int iTab, CString& strLabel);   // featurepack/tabs/CMFCBaseTabCtrl.cpp
extern "C" int   MS_ABI impl__IsTabVisible_CMFCBaseTabCtrl__UEBAHH_Z(const CMFCBaseTabCtrl* pThis, int iTab);         // featurepack/tabs/CMFCBaseTabCtrl.cpp
extern "C" int   MS_ABI impl__ShowTab_CMFCBaseTabCtrl__UEAAHHHHH_Z(CMFCBaseTabCtrl* pThis, int iTab, int bShow, int bRecalcLayout, int bActivate);   // featurepack/tabs/CMFCBaseTabCtrl.cpp
extern "C" int   MS_ABI impl__GetTabByID_CMFCBaseTabCtrl__UEBAHH_Z(const CMFCBaseTabCtrl* pThis, int nID);   // featurepack/tabs/CMFCBaseTabCtrl.cpp
extern "C" void  MS_ABI impl__FillDefaultTabsOrderArray_CBaseTabbedPane__QEAAXXZ(CBaseTabbedPane* pThis);   // featurepack/docking/CBaseTabbedPane.cpp
extern "C" int   MS_ABI impl__SetTabsOrder_CMFCBaseTabCtrl__QEAAHAEBV__CArray_HH___Z(CMFCBaseTabCtrl* pThis, const CArray<int, int>& arOrder);   // featurepack/tabs/CMFCBaseTabCtrl.cpp

// This file's own thunks that earlier bodies call.
extern "C" void MS_ABI impl__OnSelchange_COutlookOptionsDlg__IEAAXXZ(void* pThis);
extern "C" void MS_ABI impl__MoveItem_COutlookOptionsDlg__IEAAXH_Z(void* pThis, int bMoveUp);

namespace {

// ---------------------------------------------------------------------------
// The retail object (0x508 bytes), offsets from the constructor (0x9e850).
// ---------------------------------------------------------------------------
struct OptionsList final : CCheckListBox {
    int m_cyText = 0;
    int m_nStyle = 0;
    CArray<BOOL, BOOL> m_arCheckData;
};

struct S_OutlookOptionsDlg final : CDialog {
    explicit S_OutlookOptionsDlg(CMFCBaseTabCtrl* parent)
        : CDialog(0x426c, parent), m_pParent(parent) {}

    void DoDataExchange(CDataExchange* exchange) override;
    BOOL OnInitDialog() override;
    void OnOK() override;
    LRESULT WindowProc(UINT message, WPARAM wp, LPARAM lp) override;

    CButton m_btnMoveUp;
    CButton m_btnMoveDown;
    CButton m_btnReset;
    OptionsList m_wndList;
    CMFCBaseTabCtrl* m_pParent;
};
static_assert(offsetof(S_OutlookOptionsDlg, m_btnMoveUp) == 0x130, "ctor: lea 0x130(%rsi),%rbx; CWnd ctor");
static_assert(offsetof(S_OutlookOptionsDlg, m_btnMoveDown) == 0x218, "ctor: lea 0x218(%rsi),%rbx; CWnd ctor");
static_assert(offsetof(S_OutlookOptionsDlg, m_btnReset) == 0x300, "ctor: lea 0x300(%rsi),%rbx; CWnd ctor");
static_assert(offsetof(S_OutlookOptionsDlg, m_wndList) == 0x3e8, "ctor: lea 0x3e8(%rsi),%rcx; CMFCToolBarsListCheckBox ctor");
static_assert(offsetof(S_OutlookOptionsDlg, m_pParent) == 0x500, "ctor: mov %rdi,0x500(%rsi)");
static_assert(sizeof(S_OutlookOptionsDlg) == 0x508, "scalar deleting dtor 0x9e8e0: mov $0x508,%edx");
static_assert(sizeof(CDialog) == 0x130, "OpenMFC CDialog fills exactly the retail base block");
static_assert(sizeof(CWnd) == 0xe8, "retail CButton is a bare CWnd (0xe8)");
static_assert(offsetof(CWnd, m_hWnd) == 0x40, "retail reads m_wndList.m_hWnd at 0x428 == 0x3e8 + 0x40 and the parent's at +0x40");

// Resource IDs (afxribbonres.h, 14.51 SDK).
constexpr int kIdcMoveUp   = 17025;   // IDC_AFXBARRES_MOVEUP   (0x4281)
constexpr int kIdcMoveDown = 17026;   // IDC_AFXBARRES_MOVEDOWN (0x4282)
constexpr int kIdcList     = 16923;   // IDC_AFXBARRES_LIST     (0x421b)
constexpr int kIdcReset    = 16613;   // IDC_AFXBARRES_RESET    (0x40e5)
constexpr std::size_t kDefaultTabsOrderOffset = 0x4f0;

inline S_OutlookOptionsDlg* D(void* p) { return static_cast<S_OutlookOptionsDlg*>(p); }
inline CWnd* Wnd(void* p) { return static_cast<CWnd*>(p); }
inline CDialog* Dlg(void* p) { return static_cast<CDialog*>(p); }
inline CCheckListBox* List(S_OutlookOptionsDlg* d) { return &d->m_wndList; }
inline HWND ListHwnd(S_OutlookOptionsDlg* d) { return d->m_wndList.m_hWnd; }
inline LRESULT ListSend(S_OutlookOptionsDlg* d, UINT msg, WPARAM wParam = 0, LPARAM lParam = 0) {
    return ::SendMessage(ListHwnd(d), msg, wParam, lParam);
}
inline HWND ParentHwnd(const S_OutlookOptionsDlg* d) { return d->m_pParent->m_hWnd; }

// Read the CBaseTabbedPane default order in its fixed storage.
struct S_IntArray {
    void*          vfptr;      // +0x00
    int* m_pData;
    INT_PTR m_nSize, m_nMaxSize, m_nGrowBy;
};
static_assert(sizeof(S_IntArray) == 0x28);

CWnd* MainWnd() {
    CWinThread* pThread = impl__AfxGetThread__YAPEAVCWinThread__XZ();
    return pThread != nullptr ? impl__GetMainWnd_CWinThread__UEAAPEAVCWnd__XZ(pThread) : nullptr;
}

} // namespace

// Symbol: ??0COutlookOptionsDlg@@QEAA@AEAVCMFCOutlookBarTabCtrl@@@Z
extern "C" void* MS_ABI impl___0COutlookOptionsDlg__QEAA_AEAVCMFCOutlookBarTabCtrl___Z(void* pThis, void* pTabCtrl) {
    return pThis ? ::new(pThis) S_OutlookOptionsDlg(static_cast<CMFCBaseTabCtrl*>(pTabCtrl)) : nullptr;
}

// Retail (RVA 0x9e9a0, mfc140u -- vslot 66), transcribed:
//     DDX_Control(pDX, IDC_AFXBARRES_MOVEUP,   m_btnMoveUp);     // +0x130
//     DDX_Control(pDX, IDC_AFXBARRES_MOVEDOWN, m_btnMoveDown);   // +0x218
//     DDX_Control(pDX, IDC_AFXBARRES_LIST,     m_wndList);       // +0x3e8
//     DDX_Control(pDX, IDC_AFXBARRES_RESET,    m_btnReset);      // +0x300 (tail call)
// Symbol: ?DoDataExchange@COutlookOptionsDlg@@MEAAXPEAVCDataExchange@@@Z
extern "C" void MS_ABI impl__DoDataExchange_COutlookOptionsDlg__MEAAXPEAVCDataExchange___Z(void* pThis, void* pDX) {
    if (pThis == nullptr) return;
    S_OutlookOptionsDlg* d = D(pThis);
    impl__DDX_Control__YAXPEAVCDataExchange__HAEAVCWnd___Z(pDX, kIdcMoveUp, &d->m_btnMoveUp);
    impl__DDX_Control__YAXPEAVCDataExchange__HAEAVCWnd___Z(pDX, kIdcMoveDown, &d->m_btnMoveDown);
    impl__DDX_Control__YAXPEAVCDataExchange__HAEAVCWnd___Z(pDX, kIdcList, &d->m_wndList);
    impl__DDX_Control__YAXPEAVCDataExchange__HAEAVCWnd___Z(pDX, kIdcReset, &d->m_btnReset);
}

// Retail (RVA 0x9f0c0, mfc140u), transcribed:
//     int nSel = m_wndList.GetCurSel();                           // LB_GETCURSEL
//     CString str;  m_wndList.GetText(nSel, str);
//     DWORD_PTR dwData = m_wndList.GetItemData(nSel);             // LB_GETITEMDATA
//     int nCheck = m_wndList.GetCheck(nSel);
//     m_wndList.DeleteString(nSel);                               // LB_DELETESTRING
//     int nNew = m_wndList.InsertString(nSel + (bMoveUp ? -1 : 1), str);   // LB_INSERTSTRING
//     m_wndList.SetItemData(nNew, dwData);                        // LB_SETITEMDATA
//     m_wndList.SetCheck(nNew, nCheck);
//     m_wndList.SetCurSel(nNew);                                  // LB_SETCURSEL
//     OnSelchange();
// The list messages are raw SendMessageW calls on m_wndList.m_hWnd (+0x428);
// nSel is not range-checked (the buttons are disabled at the ends by
// OnSelchange).  The step is computed as `neg; sbb; and $-2; inc`.
// Symbol: ?MoveItem@COutlookOptionsDlg@@IEAAXH@Z
extern "C" void MS_ABI impl__MoveItem_COutlookOptionsDlg__IEAAXH_Z(void* pThis, int bMoveUp) {
    if (pThis == nullptr) return;
    S_OutlookOptionsDlg* d = D(pThis);
    const int nSel = static_cast<int>(ListSend(d, LB_GETCURSEL));
    const int nInsertAt = nSel + (bMoveUp ? -1 : 1);
    if (nSel < 0 || nInsertAt < 0 || nInsertAt >= ListSend(d, LB_GETCOUNT)) return;
    const int neighbor = d->m_wndList.GetCheck(nInsertAt);
    CString str;
    impl__GetText_CListBox__QEBAXHAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
        &d->m_wndList, nSel, &str);
    const LRESULT dwData = ListSend(d, LB_GETITEMDATA, static_cast<WPARAM>(static_cast<INT_PTR>(nSel)));
    const int nCheck = impl__GetCheck_CCheckListBox__QEAAHH_Z(List(d), nSel);
    ListSend(d, LB_DELETESTRING, static_cast<WPARAM>(static_cast<unsigned int>(nSel)));   // retail: mov %ebx,%r8d (zero-extended)
    const int nNew = static_cast<int>(ListSend(d, LB_INSERTSTRING, static_cast<WPARAM>(static_cast<INT_PTR>(nInsertAt)),
                                               reinterpret_cast<LPARAM>(static_cast<LPCTSTR>(str))));
    ListSend(d, LB_SETITEMDATA, static_cast<WPARAM>(static_cast<INT_PTR>(nNew)), dwData);
    d->m_wndList.SetCheck(nSel, neighbor);
    d->m_wndList.SetCheck(nNew, nCheck);
    ListSend(d, LB_SETCURSEL, static_cast<WPARAM>(static_cast<INT_PTR>(nNew)));
    impl__OnSelchange_COutlookOptionsDlg__IEAAXXZ(pThis);
}

// Retail (RVA 0x9eab0, mfc140u), transcribed:
//     int nSel = m_wndList.GetCurSel();
//     if (nSel >= 0) m_wndList.SetCheck(nSel, !m_wndList.GetCheck(nSel));
// Symbol: ?OnDblclkList@COutlookOptionsDlg@@IEAAXXZ
extern "C" void MS_ABI impl__OnDblclkList_COutlookOptionsDlg__IEAAXXZ(void* pThis) {
    if (pThis == nullptr) return;
    S_OutlookOptionsDlg* d = D(pThis);
    const int nSel = static_cast<int>(ListSend(d, LB_GETCURSEL));
    if (nSel < 0) return;
    const int nCheck = impl__GetCheck_CCheckListBox__QEAAHH_Z(List(d), nSel);
    impl__SetCheck_CCheckListBox__QEAAXHH_Z(List(d), nSel, nCheck == 0 ? 1 : 0);
}

// Retail (RVA 0x9eb30, mfc140u -- vslot 96), transcribed:
//     CDialog::OnInitDialog();                                    // called directly, result dropped
//     if (AfxGetMainWnd() != NULL && (AfxGetMainWnd()->GetExStyle() & WS_EX_LAYOUTRTL))
//         ModifyStyleEx(0, WS_EX_LAYOUTRTL);                      // nFlags 0
//     for (int i = 0; i < m_parent.m_iTabsNum /*+0x150*/; i++) {
//         CString strLabel;  m_parent.GetTabLabel(i, strLabel);   // vslot 113
//         int nIndex = m_wndList.AddString(strLabel);             // LB_ADDSTRING
//         m_wndList.SetItemData(nIndex, i);                       // LB_SETITEMDATA
//         m_wndList.SetCheck(nIndex, m_parent.IsTabVisible(i));   // vslot 161
//     }
//     m_wndList.SetCurSel(0);
//     OnSelchange();
//     CWnd* pParentBar = CWnd::FromHandle(::GetParent(m_parent.m_hWnd));
//     if (pParentBar == NULL || !pParentBar->IsKindOf(RUNTIME_CLASS(CMFCOutlookBar))) {
//         m_btnReset.EnableWindow(FALSE);
//         m_btnReset.ShowWindow(SW_HIDE);
//     }
//     return TRUE;
// Retail fetches the main window twice (once for the NULL test, once for
// GetExStyle); it is fetched once here.
// Symbol: ?OnInitDialog@COutlookOptionsDlg@@MEAAHXZ
extern "C" int MS_ABI impl__OnInitDialog_COutlookOptionsDlg__MEAAHXZ(void* pThis) {
    if (pThis == nullptr) return FALSE;
    S_OutlookOptionsDlg* d = D(pThis);
    impl__OnInitDialog_CDialog__UEAAHXZ(Dlg(pThis));
    if (CWnd* pMainWnd = MainWnd()) {
        if ((impl__GetExStyle_CWnd__QEBAKXZ(pMainWnd) & WS_EX_LAYOUTRTL) != 0) {
            impl__ModifyStyleEx_CWnd__QEAAHKKI_Z(Wnd(pThis), 0, WS_EX_LAYOUTRTL, 0);
        }
    }
    if (d->m_pParent != nullptr) {
        for (int i = 0; i < d->m_pParent->GetTabsCount(); i++) {
            CString strLabel;
            impl__GetTabLabel_CMFCBaseTabCtrl__UEBAHHAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
                d->m_pParent, i, strLabel);
            const int nIndex = static_cast<int>(ListSend(d, LB_ADDSTRING, 0,
                                                         reinterpret_cast<LPARAM>(static_cast<LPCTSTR>(strLabel))));
            ListSend(d, LB_SETITEMDATA, static_cast<WPARAM>(static_cast<INT_PTR>(nIndex)),
                     static_cast<LPARAM>(static_cast<INT_PTR>(i)));
            impl__SetCheck_CCheckListBox__QEAAXHH_Z(List(d), nIndex,
                                                    impl__IsTabVisible_CMFCBaseTabCtrl__UEBAHH_Z(d->m_pParent, i));
        }
    }
    ListSend(d, LB_SETCURSEL, 0);
    impl__OnSelchange_COutlookOptionsDlg__IEAAXXZ(pThis);
    CWnd* pParentBar = (d->m_pParent != nullptr)
        ? impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(::GetParent(ParentHwnd(d)))
        : nullptr;
    if (pParentBar == nullptr ||
        !impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(pParentBar, impl__GetThisClass_CMFCOutlookBar__SAPEAUCRuntimeClass__XZ())) {
        impl__EnableWindow_CWnd__QEAAHH_Z(&d->m_btnReset, FALSE);
        impl__ShowWindow_CWnd__QEAAHH_Z(&d->m_btnReset, SW_HIDE);
    }
    return TRUE;
}
static_assert(WS_EX_LAYOUTRTL == 0x400000, "OnInitDialog: mov $0x400000,%r8d");

// Retail (RVA 0x9eb10, mfc140u): `xor %edx,%edx; jmp MoveItem` -- MoveItem(FALSE).
// Symbol: ?OnMoveDown@COutlookOptionsDlg@@IEAAXXZ
extern "C" void MS_ABI impl__OnMoveDown_COutlookOptionsDlg__IEAAXXZ(void* pThis) {
    impl__MoveItem_COutlookOptionsDlg__IEAAXH_Z(pThis, FALSE);
}

// Retail (RVA 0x9eb20, mfc140u): `mov $1,%edx; jmp MoveItem` -- MoveItem(TRUE).
// Symbol: ?OnMoveUp@COutlookOptionsDlg@@IEAAXXZ
extern "C" void MS_ABI impl__OnMoveUp_COutlookOptionsDlg__IEAAXXZ(void* pThis) {
    impl__MoveItem_COutlookOptionsDlg__IEAAXH_Z(pThis, TRUE);
}

// Retail (RVA 0x9ed10, mfc140u -- vslot 98), transcribed:
//     CArray<int,int> arTabsOrder;
//     for (int i = 0; i < m_wndList.GetCount(); i++) {            // LB_GETCOUNT, re-sent each test
//         int iTab = (int)m_wndList.GetItemData(i);               // LB_GETITEMDATA
//         BOOL bCheck = m_wndList.GetCheck(i);
//         if (bCheck != m_parent.IsTabVisible(iTab))              // vslot 161
//             m_parent.ShowTab(iTab, bCheck, FALSE, FALSE);       // vslot 108
//         arTabsOrder.Add(iTab);
//     }
//     m_parent.SetTabsOrder(arTabsOrder);                         // result dropped
//     CDialog::OnOK();                                            // called directly
//     // ~CArray: free(m_pData)
// Symbol: ?OnOK@COutlookOptionsDlg@@MEAAXXZ
extern "C" void MS_ABI impl__OnOK_COutlookOptionsDlg__MEAAXXZ(void* pThis) {
    if (pThis == nullptr) return;
    S_OutlookOptionsDlg* d = D(pThis);
    CArray<int, int> arTabsOrder;
    for (int i = 0; i < static_cast<int>(ListSend(d, LB_GETCOUNT)); i++) {
        const int iTab = static_cast<int>(ListSend(d, LB_GETITEMDATA, static_cast<WPARAM>(static_cast<INT_PTR>(i))));
        const int bCheck = impl__GetCheck_CCheckListBox__QEAAHH_Z(List(d), i);
        if (d->m_pParent != nullptr &&
            bCheck != impl__IsTabVisible_CMFCBaseTabCtrl__UEBAHH_Z(d->m_pParent, iTab)) {
            impl__ShowTab_CMFCBaseTabCtrl__UEAAHHHHH_Z(d->m_pParent, iTab, bCheck, FALSE, FALSE);
        }
        arTabsOrder.Add(iTab);
    }
    if (d->m_pParent != nullptr) {
        impl__SetTabsOrder_CMFCBaseTabCtrl__QEAAHAEBV__CArray_HH___Z(
            d->m_pParent, arTabsOrder);
    }
    impl__OnOK_CDialog__MEAAXXZ(Dlg(pThis));
}

// Retail (RVA 0x9ee60, mfc140u), transcribed:
//     CWnd* pWnd = CWnd::FromHandle(::GetParent(m_parent.m_hWnd));
//     if (pWnd == NULL || !pWnd->IsKindOf(RUNTIME_CLASS(CMFCOutlookBar))) return;
//     CMFCOutlookBar* pBar = (CMFCOutlookBar*)pWnd;
//     CArray<int,int> arTabsOrder;
//     for (int i = 0; i < pBar->GetDefaultTabsOrder().GetSize(); i++) {
//         // GetDefaultTabsOrder() is inline: FillDefaultTabsOrderArray() (0x14b10)
//         // when m_arDefaultTabsOrder (+0x4f0: m_pData +0x4f8, m_nSize +0x500)
//         // is empty; the element access is bounds-checked (AfxThrowInvalidArgException).
//         int iTab = m_parent.GetTabByID(pBar->GetDefaultTabsOrder()[i]);   // vslot 138 (+0x450)
//         if (iTab < 0) return;                                    // array freed, list untouched
//         arTabsOrder.Add(iTab);                                   // SetSize 0x15034
//     }
//     m_wndList.ResetContent();                                    // LB_RESETCONTENT
//     for (int i = 0; i < arTabsOrder.GetSize(); i++) {
//         int iTab = arTabsOrder[i];
//         CString strLabel;  m_parent.GetTabLabel(iTab, strLabel); // vslot 113 (+0x388)
//         int nIndex = m_wndList.AddString(strLabel);              // LB_ADDSTRING
//         m_wndList.SetItemData(nIndex, iTab);                     // LB_SETITEMDATA
//         m_wndList.SetCheck(nIndex, TRUE);                        // 0x2977c0
//     }
//     m_wndList.SetCurSel(0);
//     OnSelchange();                                               // 0x9ea20
// The CBaseTabbedPane default-order array lives in OpenMFC's CBaseTabbedPane
// storage at the retail offsets (m_pTabWnd is asserted at +0x4e8 in
// featurepack/docking/CBaseTabbedPane.cpp, followed by the 0x28-byte
// CArray<int,int> block ending at sizeof == 0x518, asserted below).
// Symbol: ?OnReset@COutlookOptionsDlg@@IEAAXXZ
extern "C" void MS_ABI impl__OnReset_COutlookOptionsDlg__IEAAXXZ(void* pThis) {
    if (pThis == nullptr) return;
    S_OutlookOptionsDlg* d = D(pThis);
    if (d->m_pParent == nullptr) return;
    CWnd* pWnd = impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(::GetParent(ParentHwnd(d)));
    if (pWnd == nullptr ||
        !impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(pWnd, impl__GetThisClass_CMFCOutlookBar__SAPEAUCRuntimeClass__XZ())) {
        return;
    }
    static_assert(sizeof(CBaseTabbedPane) == 0x518, "default-order CArray<int,int> occupies +0x4f0..+0x518");
    CBaseTabbedPane* pBar = reinterpret_cast<CBaseTabbedPane*>(pWnd);
    const S_IntArray& arDefault = *reinterpret_cast<const S_IntArray*>(
        reinterpret_cast<const unsigned char*>(pBar) + kDefaultTabsOrderOffset);

    CArray<int, int> arTabsOrder;
    if (!arDefault.m_nSize) impl__FillDefaultTabsOrderArray_CBaseTabbedPane__QEAAXXZ(pBar);
    for (INT_PTR i = 0; i < arDefault.m_nSize; ++i) {
        const int iTab = impl__GetTabByID_CMFCBaseTabCtrl__UEBAHH_Z(d->m_pParent, arDefault.m_pData[i]);
        if (iTab < 0) return;
        arTabsOrder.Add(iTab);
    }

    ListSend(d, LB_RESETCONTENT);
    for (std::ptrdiff_t i = 0; i < arTabsOrder.GetSize(); i++) {
        const int iTab = arTabsOrder[i];
        CString strLabel;
        impl__GetTabLabel_CMFCBaseTabCtrl__UEBAHHAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
            d->m_pParent, iTab, strLabel);
        const int nIndex = static_cast<int>(ListSend(d, LB_ADDSTRING, 0,
                                                     reinterpret_cast<LPARAM>(static_cast<LPCTSTR>(strLabel))));
        ListSend(d, LB_SETITEMDATA, static_cast<WPARAM>(static_cast<INT_PTR>(nIndex)),
                 static_cast<LPARAM>(static_cast<INT_PTR>(iTab)));
        impl__SetCheck_CCheckListBox__QEAAXHH_Z(List(d), nIndex, TRUE);
    }
    ListSend(d, LB_SETCURSEL, 0);
    impl__OnSelchange_COutlookOptionsDlg__IEAAXXZ(pThis);
}

// Retail (RVA 0x9ea20, mfc140u), transcribed:
//     m_btnMoveUp.EnableWindow(m_wndList.GetCurSel() > 0);
//     int nSel = m_wndList.GetCurSel();                           // sent a second time
//     m_btnMoveDown.EnableWindow(nSel < m_wndList.GetCount() - 1);
// Symbol: ?OnSelchange@COutlookOptionsDlg@@IEAAXXZ
extern "C" void MS_ABI impl__OnSelchange_COutlookOptionsDlg__IEAAXXZ(void* pThis) {
    if (pThis == nullptr) return;
    S_OutlookOptionsDlg* d = D(pThis);
    impl__EnableWindow_CWnd__QEAAHH_Z(&d->m_btnMoveUp, static_cast<int>(ListSend(d, LB_GETCURSEL)) > 0);
    const int nSel = static_cast<int>(ListSend(d, LB_GETCURSEL));
    const int nCount = static_cast<int>(ListSend(d, LB_GETCOUNT));
    impl__EnableWindow_CWnd__QEAAHH_Z(&d->m_btnMoveDown, nSel < nCount - 1);
}

void S_OutlookOptionsDlg::DoDataExchange(CDataExchange* exchange) {
    impl__DoDataExchange_COutlookOptionsDlg__MEAAXPEAVCDataExchange___Z(this, exchange);
    for (auto item : {kIdcMoveUp, kIdcMoveDown, kIdcReset, kIdcList}) {
        CWnd* child = item == kIdcList ? static_cast<CWnd*>(&m_wndList)
            : item == kIdcMoveUp ? &m_btnMoveUp : item == kIdcMoveDown ? &m_btnMoveDown : &m_btnReset;
        if (!child->m_hWnd) {
            if (HWND wnd = ::GetDlgItem(m_hWnd, item)) child->Attach(wnd);
        }
    }
}

BOOL S_OutlookOptionsDlg::OnInitDialog() {
    return impl__OnInitDialog_COutlookOptionsDlg__MEAAHXZ(this);
}

void S_OutlookOptionsDlg::OnOK() {
    impl__OnOK_COutlookOptionsDlg__MEAAXXZ(this);
}

LRESULT S_OutlookOptionsDlg::WindowProc(UINT message, WPARAM wp, LPARAM lp) {
    if (message == WM_COMMAND) {
        const auto id = LOWORD(wp);
        const auto code = HIWORD(wp);
        if (id == kIdcList && code == LBN_SELCHANGE) {
            impl__OnSelchange_COutlookOptionsDlg__IEAAXXZ(this);
            return 0;
        }
        if (id == kIdcList && code == LBN_DBLCLK) {
            impl__OnDblclkList_COutlookOptionsDlg__IEAAXXZ(this);
            return 0;
        }
        if (code == BN_CLICKED) {
            switch (id) {
            case kIdcMoveUp: impl__OnMoveUp_COutlookOptionsDlg__IEAAXXZ(this); return 0;
            case kIdcMoveDown: impl__OnMoveDown_COutlookOptionsDlg__IEAAXXZ(this); return 0;
            case kIdcReset: impl__OnReset_COutlookOptionsDlg__IEAAXXZ(this); return 0;
            }
        }
    }
    return CDialog::WindowProc(message, wp, lp);
}

INT_PTR OpenMfcShowOutlookOptions(CMFCBaseTabCtrl* parent) {
    S_OutlookOptionsDlg dialog(parent);
    return dialog.DoModal();
}
