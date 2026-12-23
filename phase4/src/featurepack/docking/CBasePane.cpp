// CBasePane — OpenMFC implementation.
// Sources: cbarcore.cpp, mfccore.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/FeaturePackDockSite.h"
#include "detail/CbarcoreSupport.h"
#include "detail/MfccoreSupport.h"
#include "detail/SdkVirtual.h"
#include "detail/VirtualCall.h"

// Symbol: ?CreateEx@CBasePane@@UEAAHKPEB_W0KAEBUtagRECT@@PEAVCWnd@@IKPEAUCCreateContext@@@Z
extern "C" int MS_ABI impl__CreateEx_CBasePane__UEAAHKPEB_W0KAEBUtagRECT__PEAVCWnd__IKPEAUCCreateContext___Z(
    CBasePane* pThis, unsigned long dwStyleEx, const wchar_t* lpszClassName, const wchar_t* lpszWindowName, unsigned long dwStyle,
    const RECT& rect, CWnd* pParentWnd, unsigned int nID, DWORD controlBarStyle, CCreateContext* pContext) {
    (void)dwStyleEx;
    (void)lpszWindowName;
    if (pThis == nullptr) return FALSE;
    CRect useRect = NormalizeRect(&rect);
    {
        std::lock_guard<std::mutex> lock(g_paneCoreStateMutex_Cbarcore);
        PaneCoreState& state = g_paneCoreState_Cbarcore[pThis];
        state.parent = pParentWnd;
        state.recentRect = useRect;
        state.visible = (dwStyle & WS_VISIBLE) ? TRUE : FALSE;
        if (state.minSize.cx <= 0) state.minSize.cx = 32;
        if (state.minSize.cy <= 0) state.minSize.cy = 32;
    }
    pThis->m_dwControlBarStyle = controlBarStyle;
    if (!TryCreatePaneWindow(pThis, lpszClassName, dwStyle, useRect, pParentWnd, nID, pContext))
        return FALSE;
    CWnd* frame = pParentWnd->IsKindOf(RUNTIME_CLASS(CFrameWnd)) ? pParentWnd : pParentWnd->GetParentFrame();
    pThis->m_pDockSite = reinterpret_cast<CDockSite*>(frame);
    pThis->m_bIsDlgControl = pParentWnd->IsKindOf(RUNTIME_CLASS(CDialog));
    return TRUE;
}
// Symbol: ?ShowPane@CBasePane@@UEAAXHHH@Z
extern "C" void MS_ABI impl__ShowPane_CBasePane__UEAAXHHH_Z(CBasePane* pThis, int bShow, int bDelay, int) {
    if (pThis == nullptr) return;
    {
        std::lock_guard<std::mutex> lock(g_paneCoreStateMutex_Cbarcore);
        g_paneCoreState_Cbarcore[pThis].visible = bShow ? TRUE : FALSE;
    }
    if (pThis->GetSafeHwnd() != nullptr) {
        pThis->ShowWindow(bShow ? SW_SHOW : SW_HIDE);
        if (!bDelay) openmfc::detail::mfccore::RelayoutBarOwner(*pThis);
    }
}
// Symbol: ?GetRuntimeClass@CBasePane@@UEBAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetRuntimeClass_CBasePane__UEBAPEAUCRuntimeClass__XZ(const CBasePane*) {
    return CBasePane::GetThisClass();
}
// Symbol: ?GetThisClass@CBasePane@@SAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CBasePane__SAPEAUCRuntimeClass__XZ() {
    return CBasePane::GetThisClass();
}
CBasePane::CBasePane() {
    // Zero the retail member block (CWnd subobject is constructed already),
    // then apply the non-zero retail defaults.
    std::memset(reinterpret_cast<char*>(this) + sizeof(CWnd), 0,
                sizeof(CBasePane) - sizeof(CWnd));
    new (&m_AccData) CAccessibilityData();
    m_bEnableIDChecking = TRUE;
    m_dwEnabledAlignment = CBRS_ALIGN_ANY;
    std::lock_guard<std::mutex> lock(g_paneCoreStateMutex_Mfccore);
    PaneCoreState& state = g_paneCoreState_Mfccore[this];
    state.canFloat = FALSE;
    state.canAutoHide = FALSE;
    state.hasGripper = FALSE;
}
CBasePane::~CBasePane() {
    std::lock_guard<std::mutex> lock(g_paneCoreStateMutex_Mfccore);
    g_paneCoreState_Mfccore.erase(this);
}
BOOL CBasePane::CanAcceptPane(const CBasePane*) const { return TRUE; }
BOOL CBasePane::CanAutoHide() const {
    std::lock_guard<std::mutex> lock(g_paneCoreStateMutex_Mfccore);
    auto it = g_paneCoreState_Mfccore.find(this);
    return it != g_paneCoreState_Mfccore.end() ? it->second.canAutoHide : FALSE;
}
BOOL CBasePane::CanBeAttached() const { return TRUE; }
BOOL CBasePane::CanBeClosed() const { return TRUE; }
BOOL CBasePane::CanBeDocked() const { return TRUE; }
BOOL CBasePane::CanBeFloating() const { return CanFloat(); }
BOOL CBasePane::CanBeResized() const { return TRUE; }
BOOL CBasePane::CanFloat() const {
    std::lock_guard<std::mutex> lock(g_paneCoreStateMutex_Mfccore);
    auto it = g_paneCoreState_Mfccore.find(this);
    return it != g_paneCoreState_Mfccore.end() ? it->second.canFloat : FALSE;
}
BOOL CBasePane::DoesAllowSiblingBars() const { return TRUE; }
BOOL CBasePane::HasGripper() const {
    std::lock_guard<std::mutex> lock(g_paneCoreStateMutex_Mfccore);
    auto it = g_paneCoreState_Mfccore.find(this);
    return it != g_paneCoreState_Mfccore.end() ? it->second.hasGripper : FALSE;
}
BOOL CBasePane::IsAccessibilityCompatible() { return TRUE; }
void CBasePane::SetPaneAlignment(DWORD dwAlignment) {
    std::lock_guard<std::mutex> lock(g_paneCoreStateMutex_Mfccore);
    g_paneCoreState_Mfccore[this].alignment = dwAlignment;
}
DWORD CBasePane::GetPaneAlignment() const {
    std::lock_guard<std::mutex> lock(g_paneCoreStateMutex_Mfccore);
    auto it = g_paneCoreState_Mfccore.find(this);
    return it != g_paneCoreState_Mfccore.end() ? it->second.alignment : 0;
}
void* CBasePane::SetWindowPos(const CWnd* pWndInsertAfter, int x, int y, int cx, int cy, unsigned int nFlags, void* pExtra) {
    {
        std::lock_guard<std::mutex> lock(g_paneCoreStateMutex_Mfccore);
        PaneCoreState& state = g_paneCoreState_Mfccore[this];
        CRect rect = state.recentRect;
        if ((nFlags & SWP_NOMOVE) == 0) {
            rect.left = x;
            rect.top = y;
        }
        if ((nFlags & SWP_NOSIZE) == 0) {
            rect.right = rect.left + std::max(0, cx);
            rect.bottom = rect.top + std::max(0, cy);
        }
        state.recentRect = rect;
    }
    HWND hwnd = GetSafeHwnd();
    if (hwnd != nullptr) {
        HWND hwndInsertAfter = pWndInsertAfter != nullptr ? pWndInsertAfter->GetSafeHwnd() : nullptr;
        ::SetWindowPos(hwnd, hwndInsertAfter, x, y, cx, cy, nFlags);
    }
    return pExtra;
}
CSize CBasePane::CalcFixedLayout(BOOL bStretch, BOOL bHorz) {
    std::lock_guard<std::mutex> lock(g_paneCoreStateMutex_Mfccore);
    PaneCoreState& state = g_paneCoreState_Mfccore[this];

    if (state.minSize.cx <= 0) state.minSize.cx = bHorz ? 120 : 64;
    if (state.minSize.cy <= 0) state.minSize.cy = bHorz ? 64 : 120;

    if (state.recentRect.Width() <= 0 || state.recentRect.Height() <= 0) {
        state.recentRect = CRect(0, 0, state.minSize.cx, state.minSize.cy);
    }

    if (bStretch) {
        if (bHorz) {
            if (state.recentRect.Height() < state.minSize.cy) {
                state.recentRect.bottom = state.recentRect.top + state.minSize.cy;
            }
            if (state.recentRect.Width() < state.minSize.cx) {
                state.recentRect.right = state.recentRect.left + state.minSize.cx;
            }
        } else {
            if (state.recentRect.Width() < state.minSize.cx) {
                state.recentRect.right = state.recentRect.left + state.minSize.cx;
            }
            if (state.recentRect.Height() < state.minSize.cy) {
                state.recentRect.bottom = state.recentRect.top + state.minSize.cy;
            }
        }
    } else {
        state.recentRect.right = state.recentRect.left + state.minSize.cx;
        state.recentRect.bottom = state.recentRect.top + state.minSize.cy;
    }

    m_rectBar = state.recentRect;
    state.visible = (m_hWnd != nullptr) ? TRUE : FALSE;
    return CSize(m_rectBar.Width(), m_rectBar.Height());
}
void CBasePane::RecalcLayout() {
    HWND hwnd = GetSafeHwnd();
    if (hwnd) {
        ::InvalidateRect(hwnd, nullptr, TRUE);
        ::UpdateWindow(hwnd);
    }
}

// ---------------------------------------------------------------------------
// Retail decode notes for the bodies added below (2026-09).
//
// The vftable and slot-address table below uses retail mfc140.dll (the ANSI
// twin, image base 0x180000000); its RVAs are not mfc140u RVAs. The function
// bodies are byte-identical between the two images, so the control flow, member
// offsets and constants read from the ANSI twin apply to mfc140u as well, but
// an address is valid only for the image explicitly named beside it. Later
// comments that cite mfc140u addresses identify that image explicitly; never
// infer a Unicode RVA from an ANSI RVA (or vice versa).
//
// In the ANSI listings, `call *0x1802c5bd0` is the Control Flow Guard dispatch
// (__guard_dispatch_icall_fptr), i.e. an ordinary indirect call through RAX --
// not an import. The Unicode image uses a different dispatch-slot address.
// Every USER32/OLEAUT32 call named below was resolved through the import table,
// not guessed.
//
// The retail CBasePane vftable is at mfc140 RVA 0x2d9fa8; it was located from
// the CBasePane constructor (`lea 0x2cf258(%rip),%rax ; mov %rax,(%rdi)` at
// 0xad49, entry 0xad30).  Slot indices used below, read out of that table and
// cross-checked against the exported name at each slot:
//    31 (+0x0f8) 0x28a140 CWnd::OnToolHitTest
//    93 (+0x2e8) 0xb350   CBasePane::IsTabbed
//    94 (+0x2f0) 0x8780   IsFloating()  -- body is `!IsDocked()`
//   103 (+0x338) 0xce30   CBasePane::GetCurrentAlignment
//   104 (+0x340) 0x87d0   GetEnabledAlignment() -> m_dwEnabledAlignment (+0x100)
//   105 (+0x348) 0xc770   CBasePane::GetDockSiteFrameWnd
//   109 (+0x368) 0x87f0   GetRecentVisibleState() -> m_bRecentVisibleState (+0xec)
//   110 (+0x370) 0x8800   IsRestoredFromRegistry() -> +0xf0
//   114 (+0x390) 0x8840   GetPaneStyle() -> m_dwStyle (+0x104)
//   115 (+0x398) 0x8850   GetControlBarStyle() -> m_dwControlBarStyle (+0x108)
//   140 (+0x460) 0xb460   CBasePane::GetParentMiniFrame
//   147 (+0x498) 0x2820   CBasePane::OnUpdateCmdUI -- an empty `ret`
//   151 (+0x4b8) 0x3ae0   CBasePane::OnSetAccData -- `mov $1,%eax ; ret`
//   152 (+0x4c0) 0x3ae0   CBasePane::IsAccessibilityCompatible -- same folded body
//   155 (+0x4d8) 0xb230   CBasePane::DoPaint
// The slot numbering was verified end to end: slots 91..156 follow the
// declaration order of the new virtuals in the shipping afxbasepane.h, and
// every slot whose target is an exported name matches that order exactly.
//
// Other classes' vtables dispatched through below:
//   CMFCBaseTabCtrl vftable mfc140 RVA 0x2dbd88 (slot 0 = its GetThisClass at
//   0x156b0):  slot 137 (+0x448) 0x16ed0 GetTabFromHwnd,
//              slot 109 (+0x368) 0x15370 (unexported; the tab count),
//              slot 161 (+0x508) 0x16fc0 IsTabVisible.
//
// CRuntimeClass descriptors referenced below were identified by reading their
// m_lpszClassName: 0x2dba98 "CMFCBaseTabCtrl", 0x2db168 "CBaseTabbedPane",
// 0x3aa418 "CPaneFrameWnd", 0x3aa1a8 "CDockablePaneAdapter",
// 0x3aa5f8 "CMFCToolBar", 0x323910 "CDialog".
//
// Deliberate, shared deviations from retail, applied to every body below:
//  * a NULL check on `this` (and on out-pointer arguments where retail has
//    none).  Retail would fault; the rest of this file already guards that way
//    and a generated stub can hand these thunks anything.  Where retail DOES
//    already test an argument the test is reproduced exactly.
//  * where retail dispatches a virtual through the CBasePane vtable, OpenMFC's
//    CBasePane has no matching vtable, so the sibling impl__ thunk for the
//    CBasePane implementation is called instead.  That loses dispatch to a
//    derived override; each site says so.
// ---------------------------------------------------------------------------

// Thunks in other translation units.  BRIEFING S1: the C++ methods do not exist
// inside this DLL, only these extern "C" thunks.
extern "C" int MS_ABI impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(
    const CObject* pThis, const CRuntimeClass* pClass);
extern "C" CWnd* MS_ABI impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(HWND hWnd);
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCBaseTabCtrl__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CBaseTabbedPane__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CPaneFrameWnd__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CDockablePaneAdapter__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCToolBar__SAPEAUCRuntimeClass__XZ();
extern "C" unsigned long MS_ABI impl__GetStyle_CWnd__QEBAKXZ(const CWnd* pThis);
extern "C" int MS_ABI impl__GetDlgCtrlID_CWnd__QEBAHXZ(const CWnd* pThis);
extern "C" void MS_ABI impl__ScreenToClient_CWnd__QEBAXPEAUtagRECT___Z(const CWnd* pThis, RECT* pRect);
extern "C" void MS_ABI impl__MoveWindow_CWnd__QEAAXHHHHH_Z(
    CWnd* pThis, int x, int y, int nWidth, int nHeight, int bRepaint);
extern "C" void MS_ABI impl__GetWindowTextW_CWnd__QEBAXAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
    const CWnd* pThis, CString* rString);
extern "C" OLECHAR* MS_ABI impl__AllocSysString___CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__QEBAPEA_WXZ(
    void* pThis);
extern "C" int MS_ABI impl__ExecuteDlgInit_CWnd__QEAAHPEB_W_Z(CWnd* pThis, const wchar_t* name);
extern "C" int MS_ABI impl__UpdateData_CWnd__QEAAHH_Z(CWnd* pThis, int bSaveAndValidate);
extern "C" LONGLONG MS_ABI impl__OnToolHitTest_CWnd__UEBA_JVCPoint__PEAUtagTOOLINFOW___Z(
    const CWnd* pThis, CPoint point, TOOLINFOW* pTI);
extern "C" __int64 MS_ABI impl__OnGetObject_CWnd__IEAA_J_K_J_Z(
    CWnd* pThis, unsigned __int64 wParam, __int64 lParam);
extern "C" CFrameWnd* MS_ABI impl__GetParentFrame_CWnd__QEBAPEAVCFrameWnd__XZ(const CWnd* pThis);
extern "C" CDockingManager* MS_ABI impl__GetDockingManager_CGlobalUtils__QEAAPEAVCDockingManager__PEAVCWnd___Z(
    CGlobalUtils* pThis, CWnd* pWnd);
extern "C" void MS_ABI impl__OnPaneContextMenu_CDockingManager__QEAAXVCPoint___Z(
    CDockingManager* pThis, CPoint pt);
extern "C" int MS_ABI impl__GetTabFromHwnd_CMFCBaseTabCtrl__UEBAHPEAUHWND_____Z(
    const CMFCBaseTabCtrl* pThis, HWND hWnd);
extern "C" int MS_ABI impl__IsTabVisible_CMFCBaseTabCtrl__UEBAHH_Z(
    const CMFCBaseTabCtrl* pThis, int iTab);
extern "C" CPaintDC* MS_ABI impl___0CPaintDC__QEAA_PEAVCWnd___Z(CPaintDC* pThis, CWnd* pWnd);
extern "C" void MS_ABI impl___1CPaintDC__UEAA_XZ(CPaintDC* pThis);
// ?afxGlobalUtils@@3VCGlobalUtils@@A, defined at
// phase4/src/featurepack/CMFC_misc_stubs.cpp:3665.  GetDockingManager reads no
// member of it (core/runtime/CGlobalUtils.cpp:156), so passing its address is
// safe even though that storage is a 16-byte placeholder.
extern "C" unsigned char impl__afxGlobalUtils__3VCGlobalUtils__A[16];
// ?AFX_WM_TOOLBARMENU@@3IA, defined at phase4/src/core/runtime/Globals.cpp:191.
extern "C" unsigned int impl__AFX_WM_TOOLBARMENU__3IA;
extern "C" __int64 MS_ABI impl__Default_CWnd__IEAA_JXZ(CWnd* pThis);
extern "C" void MS_ABI impl__OnSettingChange_CWnd__IEAAXIPEB_W_Z(
    CWnd* pThis, unsigned int nFlags, const wchar_t* lpszSection);
extern "C" void MS_ABI impl__Initialize_AFX_GLOBAL_DATA__QEAAXXZ(void* pThis);
extern "C" void MS_ABI impl__OnSettingChange_AFX_GLOBAL_DATA__QEAAXXZ(void* pThis);
extern "C" int MS_ABI impl__SetTabIcon_CMFCBaseTabCtrl__UEAAHHI_Z(
    CMFCBaseTabCtrl* pThis, int iTab, unsigned int uiIcon);
extern "C" int MS_ABI impl__GetClipBox_CDC__UEBAHPEAUtagRECT___Z(
    const CDC* pThis, RECT* pRect);
extern "C" void MS_ABI impl__OnFillBarBackground_CMFCVisualManager__UEAAXPEAVCDC__PEAVCBasePane__VCRect__2H_Z(
    CMFCVisualManager* pThis, CDC* pDC, CBasePane* pPane, CRect rectClient, CRect rectClip, int bNCArea);
extern "C" void MS_ABI impl__OnResizePane_CDockingPanesRow__UEAAXPEAVCBasePane___Z(
    void* pThis, CBasePane* pPane);
extern "C" unsigned char impl__afxGlobalData__3UAFX_GLOBAL_DATA__A[720];
// ?m_bRestoringDockState@CDockingManager@@2HA and
// ?m_dockModeGlobal@CDockingManager@@1W4AFX_DOCK_TYPE@@A, both defined at
// phase4/src/featurepack/docking/StaticData.cpp:50 and :56.
extern "C" int impl__m_bRestoringDockState_CDockingManager__2HA;
extern "C" unsigned int impl__m_dockModeGlobal_CDockingManager__1W4AFX_DOCK_TYPE__A;
extern "C" CString* MS_ABI impl__AFXGetRegPath__YA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__PEB_W0_Z(
    CString* pRet, const wchar_t* lpszPostfix, const wchar_t* lpszProfileName);
extern "C" void* MS_ABI impl__Create_CSettingsStoreSP__QEAAAEAVCSettingsStore__HH_Z(
    void* pThis, int bAdmin, int bReadOnly);
extern "C" int MS_ABI impl__Open_CSettingsStore__UEAAHPEB_W_Z(void* pThis, const wchar_t* path);
extern "C" int MS_ABI impl__CreateKey_CSettingsStore__UEAAHPEB_W_Z(void* pThis, const wchar_t* key);
extern "C" int MS_ABI impl__Read_CSettingsStore__UEAAHPEB_WAEAH_Z(
    void* pThis, const wchar_t* name, int* value);
extern "C" int MS_ABI impl__Write_CSettingsStore__UEAAHPEB_WH_Z(
    void* pThis, const wchar_t* name, int value);
extern "C" void MS_ABI impl__Format___CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__QEAAXPEB_WZZ(
    CString* pThis, const wchar_t* format, ...);
extern "C" unsigned int MS_ABI impl__Read_CArchive__QEAAIPEAXI_Z(
    CArchive* pThis, void* pBuf, unsigned int nMax);
extern "C" void MS_ABI impl__Write_CArchive__QEAAXPEBXI_Z(
    CArchive* pThis, const void* pBuf, unsigned int nMax);
extern "C" void MS_ABI impl__AfxThrowArchiveException__YAXHPEB_W_Z(
    int cause, const wchar_t* lpszArchiveName);

// Sibling thunks defined further down in THIS file.
extern "C" int MS_ABI impl__OnSetAccData_CBasePane__UEAAHJ_Z(CBasePane* pThis, long lVal);
extern "C" int MS_ABI impl__IsTabbed_CBasePane__UEBAHXZ(const CBasePane* pThis);
extern "C" int MS_ABI impl__IsDocked_CBasePane__UEBAHXZ(const CBasePane* pThis);
extern "C" void* MS_ABI impl__GetParentMiniFrame_CBasePane__UEBAPEAVCPaneFrameWnd__H_Z(
    const CBasePane* pThis, int bNoAssert);
extern "C" void* MS_ABI impl__GetParentTabWnd_CBasePane__QEBAPEAVCMFCBaseTabCtrl__AEAPEAUHWND_____Z(
    const CBasePane* pThis, HWND* phWndTab);
extern "C" void MS_ABI impl__DoPaint_CBasePane__MEAAXPEAVCDC___Z(CBasePane* pThis, CDC* pDC);
extern "C" void* MS_ABI impl__GetDockSiteFrameWnd_CBasePane__UEBAPEAVCWnd__XZ(const CBasePane* pThis);
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CFrameWndEx__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMDIFrameWndEx__SAPEAUCRuntimeClass__XZ();
extern "C" int MS_ABI impl__AddPane_CFrameWndEx__QEAAHPEAVCBasePane__H_Z(
    CFrameWndEx* pThis, CBasePane* pBar, int bSelect);
extern "C" int MS_ABI impl__AddPane_CMDIFrameWndEx__QEAAHPEAVCBasePane__H_Z(
    CMDIFrameWndEx* pThis, CBasePane* pBar, int bSelect);
extern "C" int MS_ABI impl__AddPane_CDockingManager__QEAAHPEAVCBasePane__HHH_Z(
    CDockingManager* pThis, CBasePane* pPane, int bTail, int bAutoHide, int bInsertForOuterEdge);

extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_COleIPFrameWndEx__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_COleDocIPFrameWndEx__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMDIChildWndEx__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_COleCntrFrameWndEx__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMultiPaneFrameWnd__SAPEAUCRuntimeClass__XZ();
extern "C" void MS_ABI impl__OnPaneRecalcLayout_CPaneFrameWnd__UEAAXXZ(void* pThis);
extern "C" void MS_ABI impl__OnPaneRecalcLayout_CMultiPaneFrameWnd__UEAAXXZ(void* pThis);
extern "C" void MS_ABI impl__AdjustDockingLayout_CFrameWndEx__UEAAXPEAX_Z(CFrameWndEx* pThis, void* pParam);
extern "C" void MS_ABI impl__AdjustDockingLayout_CMDIFrameWndEx__UEAAXPEAX_Z(CMDIFrameWndEx* pThis, void* pParam);
extern "C" void MS_ABI impl__AdjustDockingLayout_COleIPFrameWndEx__UEAAXPEAX_Z(void* frame, void* hdwp);
extern "C" void MS_ABI impl__AdjustDockingLayout_COleDocIPFrameWndEx__UEAAXPEAX_Z(void* frame, void* hdwp);
extern "C" void MS_ABI impl__AdjustDockingLayout_CMDIChildWndEx__UEAAXPEAX_Z(CMDIChildWndEx* pThis, void* pLayout);
extern "C" void MS_ABI impl__AdjustDockingLayout_COleCntrFrameWndEx__UEAAXPEAX_Z(void* pThis, void* hdwp);
extern "C" CFrameWnd* MS_ABI impl__AFXGetParentFrame__YAPEAVCFrameWnd__PEBVCWnd___Z(const CWnd* pWnd);
extern "C" void MS_ABI impl__DockPane_CDockingManager__QEAAXPEAVCBasePane__IPEBUtagRECT___Z(
    CDockingManager* pThis, CBasePane* pBar, unsigned int nDockBarID, const RECT* lpRect);
extern "C" void MS_ABI impl__DockPane_CMDIChildWndEx__QEAAXPEAVCBasePane__IPEBUtagRECT___Z(
    CMDIChildWndEx* pThis, CBasePane* pBar, unsigned int nDockBarID, const RECT* lpRect);
extern "C" int MS_ABI impl__InsertPane_CMultiPaneFrameWnd__UEAAHPEAVCBasePane__0H_Z(
    void* pThis, void* pControlBar, void* pTarget, int bAfter);
extern "C" int MS_ABI impl__InsertPane_CDockingManager__QEAAHPEAVCBasePane__0H_Z(
    CDockingManager* pThis, CBasePane* pControlBar, CBasePane* pTarget, int bAfter);
extern "C" void MS_ABI impl__AfxThrowInvalidArgException__YAXXZ();
extern "C" BOOL MS_ABI impl__PreTranslateMessage_CWnd__UEAAHPEAUtagMSG___Z(CWnd* self, MSG* message);
extern "C" BOOL MS_ABI impl__IsDialogMessageW_CWnd__QEAAHPEAUtagMSG___Z(CWnd* self, MSG* message);
extern "C" CFrameWnd* MS_ABI impl__GetTopLevelFrame_CWnd__QEBAPEAVCFrameWnd__XZ(const CWnd* pThis);
extern "C" void MS_ABI impl__RemovePaneFromDockManager_CDockingManager__QEAAXPEAVCBasePane__HHH0_Z(
    CDockingManager* pThis, CBasePane* pPane, int bDestroy, int bAdjustLayout, int bAutoHide,
    CBasePane* pBarReplacement);
extern "C" void MS_ABI impl__RemovePaneFromDockManager_COleCntrFrameWndEx__QEAAXPEAVCBasePane__HHH0_Z(
    void* pThis, CBasePane* pBar, int bDestroy, int bAdjustLayout, int bAutoHide, CBasePane* pBarReplacement);
extern "C" LRESULT MS_ABI impl__WindowProc_CWnd__MEAA_JI_K_J_Z(
    CWnd* pThis, UINT message, WPARAM wParam, LPARAM lParam);

extern "C" int MS_ABI impl__OnSetAccData_CMFCToolBar__UEAAHJ_Z(CMFCToolBar*, long);
extern "C" int MS_ABI impl__OnSetAccData_CMFCTasksPane__UEAAHJ_Z(CMFCTasksPane*, int);

namespace {
int LocalPaneAccessibleData(CBasePane* pane, long child) {
    if (pane->IsKindOf(RUNTIME_CLASS(CMFCToolBar)))
        return openmfc::detail::Virtual<151>(impl__OnSetAccData_CMFCToolBar__UEAAHJ_Z)(static_cast<CMFCToolBar*>(pane), child);
    if (pane->IsKindOf(RUNTIME_CLASS(CMFCTasksPane)))
        return openmfc::detail::Virtual<151>(impl__OnSetAccData_CMFCTasksPane__UEAAHJ_Z)(static_cast<CMFCTasksPane*>(pane), child);
    return openmfc::detail::Virtual<151>(impl__OnSetAccData_CBasePane__UEAAHJ_Z)(pane, child);
}

void SetPaneAccessibleData(CBasePane* pane, long child) {
    openmfc::detail::sdk::Callback(pane, 0x4b8, LocalPaneAccessibleData)(pane, child);
}

// Retail treats CHILDID_SELF as varChild.lVal == 0 with varChild.vt == VT_I4;
// the two helpers below just make the transcriptions below readable.
inline bool AccVtIsI4(const VARIANT* pv) { return pv != nullptr && pv->vt == VT_I4; }
inline long AccChildId(const VARIANT* pv) { return pv != nullptr ? pv->lVal : 0; }

// Retail reads a CString's length through the CStringData header that precedes
// the character buffer; this is the same test spelled with OpenMFC's CString.
inline bool AccStrEmpty(const CString& s) { return s.GetLength() == 0; }
inline BSTR AccStrToBSTR(const CString& s) {
    return impl__AllocSysString___CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__QEBAPEA_WXZ(
        const_cast<CString*>(&s));
}

void BasePaneStateSection(const CBasePane* pThis, const wchar_t* lpszProfileName,
                          int nIndex, unsigned int uiID, CString* pSection) {
    CString strProfile;
    impl__AFXGetRegPath__YA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__PEB_W0_Z(
        &strProfile, L"BasePanes", lpszProfileName);
    if (nIndex == -1) {
        nIndex = impl__GetDlgCtrlID_CWnd__QEBAHXZ(static_cast<const CWnd*>(pThis));
    }

    if (uiID == 0xFFFFFFFFu) {
        impl__Format___CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__QEAAXPEB_WZZ(
            pSection, L"%sBasePane-%d", strProfile.GetString(), nIndex);
    } else {
        impl__Format___CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__QEAAXPEB_WZZ(
            pSection, L"%sBasePane-%d%x", strProfile.GetString(), nIndex, uiID);
    }
}

void* BasePaneStateStore(bool bReadOnly) {
    // Match retail's separate store modes: LoadState creates a read-only store,
    // while SaveState creates a writable one. Retain one two-pointer SP for each
    // mode; callers reset the persistent store's path before CreateKey.
    // Reuse still does not preserve independent concurrent invocations.
    static void* readStorage[2] = {nullptr, nullptr};
    static void* writeStorage[2] = {nullptr, nullptr};
    void* storage = bReadOnly ? static_cast<void*>(readStorage)
                              : static_cast<void*>(writeStorage);
    return impl__Create_CSettingsStoreSP__QEAAAEAVCSettingsStore__HH_Z(
        storage, FALSE, bReadOnly ? TRUE : FALSE);
}
}  // namespace

// CBasePane::accHitTest -- transcribed from retail entry RVA 0xd620:
//     if (pvarChild == NULL) return E_INVALIDARG;
//     LONG pt = (WORD)xLeft | ((WORD)yTop << 16);
//     OnSetAccData(pt);                       // vtable slot 151
//     pvarChild->vt = VT_I4;
//     pvarChild->lVal = m_AccData.m_nAccHit != 0 ? pt : 0;   // m_nAccHit at +0x188
//     return S_OK;
// (`mov 0x188(%rsi),%eax ; neg %eax ; sbb %ecx,%ecx ; and %ebx,%ecx` is the
// conditional; note the packed point is passed to OnSetAccData, not a child id.)
// Symbol: ?accHitTest@CBasePane@@UEAAJJJPEAUtagVARIANT@@@Z
extern "C" long MS_ABI impl__accHitTest_CBasePane__UEAAJJJPEAUtagVARIANT___Z(
    CBasePane* pThis, long xLeft, long yTop, VARIANT* pvarChild) {
    if (pvarChild == nullptr) return E_INVALIDARG;
    if (pThis == nullptr) return E_INVALIDARG;
    long lPoint = static_cast<long>(
        static_cast<unsigned long>(static_cast<unsigned short>(xLeft)) |
        (static_cast<unsigned long>(static_cast<unsigned short>(yTop)) << 16));
    SetPaneAccessibleData(pThis, lPoint);
    pvarChild->vt = VT_I4;
    pvarChild->lVal = pThis->m_AccData.m_nAccHit != 0 ? lPoint : 0;
    return S_OK;
}

// CBasePane::accLocation -- transcribed from retail entry RVA 0xd520:
//     if (pxLeft == NULL || pyTop == NULL || pcxWidth == NULL || pcyHeight == NULL)
//         return E_INVALIDARG;
//     if (varChild.vt != VT_I4) return S_OK;
//     if (varChild.lVal == 0) {                       // CHILDID_SELF
//         CRect r(0,0,0,0); ::GetWindowRect(m_hWnd, &r);
//         *pxLeft = r.left; *pyTop = r.top;
//         *pcxWidth = r.right - r.left; *pcyHeight = r.bottom - r.top;
//         return S_OK;
//     }
//     if (varChild.lVal < 0) return S_OK;
//     OnSetAccData(varChild.lVal);                    // vtable slot 151
//     *pxLeft = m_AccData.m_rectAccLocation.left;     // +0x18c
//     *pyTop  = m_AccData.m_rectAccLocation.top;      // +0x190
//     *pcxWidth  = right - left;  *pcyHeight = bottom - top;
//     return S_OK;
// (0x1802c5370 resolves to USER32!GetWindowRect.)
// Symbol: ?accLocation@CBasePane@@UEAAJPEAJ000UtagVARIANT@@@Z
extern "C" long MS_ABI impl__accLocation_CBasePane__UEAAJPEAJ000UtagVARIANT___Z(
    CBasePane* pThis, long* pxLeft, long* pyTop, long* pcxWidth, long* pcyHeight,
    const VARIANT* pvarChild) {
    if (pxLeft == nullptr || pyTop == nullptr || pcxWidth == nullptr ||
        pcyHeight == nullptr || pThis == nullptr) {
        return E_INVALIDARG;
    }
    if (!AccVtIsI4(pvarChild)) return S_OK;
    const long lChild = AccChildId(pvarChild);
    if (lChild == 0) {
        RECT rectWnd = {0, 0, 0, 0};
        ::GetWindowRect(pThis->m_hWnd, &rectWnd);
        *pxLeft = rectWnd.left;
        *pyTop = rectWnd.top;
        *pcxWidth = rectWnd.right - rectWnd.left;
        *pcyHeight = rectWnd.bottom - rectWnd.top;
        return S_OK;
    }
    if (lChild < 0) return S_OK;
    SetPaneAccessibleData(pThis, lChild);
    const CRect& rectAcc = pThis->m_AccData.m_rectAccLocation;
    *pxLeft = rectAcc.left;
    *pyTop = rectAcc.top;
    *pcxWidth = rectAcc.right - rectAcc.left;
    *pcyHeight = rectAcc.bottom - rectAcc.top;
    return S_OK;
}

// CBasePane::accSelect -- transcribed from retail entry RVA 0xd4d0 (mfc140,
// ANSI twin): read CWnd::m_pStdObject at +0x50, return E_INVALIDARG when it is
// null, otherwise forward flagsSelect and the by-value VARIANT to
// IAccessible::accSelect (vtable byte offset +0xa8). OpenMFC models this field
// at CWnd +0x50 (include/openmfc/afxwin.h) and pins it in
// core/window/CWndAccessibility.cpp. Null argument guards below are defensive.
// Symbol: ?accSelect@CBasePane@@UEAAJJUtagVARIANT@@@Z
extern "C" long MS_ABI impl__accSelect_CBasePane__UEAAJJUtagVARIANT___Z(
    CBasePane* pThis, long flagsSelect, const VARIANT* pvarChild) {
    if (pThis == nullptr || pvarChild == nullptr || pThis->m_pStdObject == nullptr) {
        return E_INVALIDARG;
    }
    return pThis->m_pStdObject->accSelect(flagsSelect, *pvarChild);
}

// CBasePane::AddPane -- transcribed from retail mfc140u entry RVA 0xb710:
//     CWnd* pFrame = GetDockSiteFrameWnd();                 // vslot 105 (+0x348)
//     if (pFrame == NULL || afxGlobalUtils.m_bDialogApp) return;   // +8 of the export
//     if (pFrame->IsKindOf(RUNTIME_CLASS(CFrameWndEx)))     ((CFrameWndEx*)pFrame)->AddPane(pBar, TRUE);
//     else if (IsKindOf(CMDIFrameWndEx))                     ((CMDIFrameWndEx*)pFrame)->AddPane(pBar, TRUE);
//     else if (IsKindOf(COleIPFrameWndEx) || IsKindOf(COleDocIPFrameWndEx))  mgr at +0x428
//     else if (IsKindOf(CMDIChildWndEx))                     mgr at +0x3a8
//     else if (IsKindOf(COleCntrFrameWndEx))                 mgr at +0x1e0
//     mgr->AddPane(pBar, TRUE, FALSE, FALSE);
// The four embedded-manager branches are exactly the ones resolved by
// openmfc::detail::mfccore::DockingManagerForFrame (core/runtime/CGlobalUtils.cpp),
// in the same order, so that helper supplies OpenMFC's manager for each frame type.
// Deviation: GetDockSiteFrameWnd is called through this file's thunk (no vtable).
// Symbol: ?AddPane@CBasePane@@QEAAXPEAV1@@Z
extern "C" void MS_ABI impl__AddPane_CBasePane__QEAAXPEAV1__Z(CBasePane* pThis, CBasePane* pBar) {
    if (pThis == nullptr) return;
    CWnd* pFrame = static_cast<CWnd*>(openmfc::detail::Virtual<105>(impl__GetDockSiteFrameWnd_CBasePane__UEBAPEAVCWnd__XZ)(pThis));
    if (pFrame == nullptr) return;
    BOOL bDialogApp = FALSE;
    std::memcpy(&bDialogApp, impl__afxGlobalUtils__3VCGlobalUtils__A + 8, sizeof(bDialogApp));
    if (bDialogApp) return;
    if (impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(pFrame, impl__GetThisClass_CFrameWndEx__SAPEAUCRuntimeClass__XZ())) {
        impl__AddPane_CFrameWndEx__QEAAHPEAVCBasePane__H_Z(reinterpret_cast<CFrameWndEx*>(pFrame), pBar, TRUE);
        return;
    }
    if (impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(pFrame, impl__GetThisClass_CMDIFrameWndEx__SAPEAUCRuntimeClass__XZ())) {
        impl__AddPane_CMDIFrameWndEx__QEAAHPEAVCBasePane__H_Z(reinterpret_cast<CMDIFrameWndEx*>(pFrame), pBar, TRUE);
        return;
    }
    CDockingManager* pManager = openmfc::detail::mfccore::DockingManagerForFrame(pFrame);
    if (pManager == nullptr) return;
    impl__AddPane_CDockingManager__QEAAHPEAVCBasePane__HHH_Z(pManager, pBar, TRUE, FALSE, FALSE);
}

// CBasePane::AdjustDockingLayout -- transcribed from retail mfc140u entry RVA 0xbd30:
//     CPaneFrameWnd* pMiniFrame = GetParentMiniFrame(FALSE);   // vslot 140
//     if (pMiniFrame != NULL) { pMiniFrame->OnPaneRecalcLayout(); return; }  // frame vslot 117
//     CWnd* pFrame = GetDockSiteFrameWnd();                    // vslot 105
//     if (afxGlobalUtils.m_bDialogApp || pFrame == NULL) return;
//     CFrameWndEx        -> pFrame->AdjustDockingLayout(hdwp)   // its vslot 114
//     CMDIFrameWndEx     -> ...                                 // its vslot 116
//     COleIPFrameWndEx / COleDocIPFrameWndEx                    // vslot 123
//     CMDIChildWndEx                                            // vslot 117
//     COleCntrFrameWndEx                                        // vslot 115
// Each frame slot was resolved from that class's vftable (located from its
// constructor) to the class's own exported AdjustDockingLayout; the mini-frame
// slot 117 holds CPaneFrameWnd::OnPaneRecalcLayout, overridden by
// CMultiPaneFrameWnd::OnPaneRecalcLayout.  Deviation: no vtables are modeled,
// so those exported bodies are called directly (IsKindOf selects the
// mini-frame override); an application-derived override is not reached.
// Symbol: ?AdjustDockingLayout@CBasePane@@UEAAXPEAX@Z
extern "C" void MS_ABI impl__AdjustDockingLayout_CBasePane__UEAAXPEAX_Z(CBasePane* pThis, void* hdwp) {
    if (pThis == nullptr) return;
    void* pMiniFrame = openmfc::detail::Virtual<140>(impl__GetParentMiniFrame_CBasePane__UEBAPEAVCPaneFrameWnd__H_Z)(pThis, FALSE);
    if (pMiniFrame != nullptr) {
        if (impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(static_cast<const CObject*>(pMiniFrame),
                impl__GetThisClass_CMultiPaneFrameWnd__SAPEAUCRuntimeClass__XZ())) {
            openmfc::detail::Virtual<117>(impl__OnPaneRecalcLayout_CMultiPaneFrameWnd__UEAAXXZ)(pMiniFrame);
        } else {
            openmfc::detail::Virtual<117>(impl__OnPaneRecalcLayout_CPaneFrameWnd__UEAAXXZ)(pMiniFrame);
        }
        return;
    }
    CWnd* pFrame = static_cast<CWnd*>(openmfc::detail::Virtual<105>(impl__GetDockSiteFrameWnd_CBasePane__UEBAPEAVCWnd__XZ)(pThis));
    BOOL bDialogApp = FALSE;
    std::memcpy(&bDialogApp, impl__afxGlobalUtils__3VCGlobalUtils__A + 8, sizeof(bDialogApp));
    if (bDialogApp || pFrame == nullptr) return;
    auto isKind = [pFrame](CRuntimeClass* pClass) {
        return impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(pFrame, pClass) != 0;
    };
    if (isKind(impl__GetThisClass_CFrameWndEx__SAPEAUCRuntimeClass__XZ())) {
        openmfc::detail::Virtual<114>(impl__AdjustDockingLayout_CFrameWndEx__UEAAXPEAX_Z)(reinterpret_cast<CFrameWndEx*>(pFrame), hdwp);
    } else if (isKind(impl__GetThisClass_CMDIFrameWndEx__SAPEAUCRuntimeClass__XZ())) {
        openmfc::detail::Virtual<116>(impl__AdjustDockingLayout_CMDIFrameWndEx__UEAAXPEAX_Z)(reinterpret_cast<CMDIFrameWndEx*>(pFrame), hdwp);
    } else if (isKind(impl__GetThisClass_COleIPFrameWndEx__SAPEAUCRuntimeClass__XZ())) {
        openmfc::detail::Virtual<123>(impl__AdjustDockingLayout_COleIPFrameWndEx__UEAAXPEAX_Z)(pFrame, hdwp);
    } else if (isKind(impl__GetThisClass_COleDocIPFrameWndEx__SAPEAUCRuntimeClass__XZ())) {
        openmfc::detail::Virtual<123>(impl__AdjustDockingLayout_COleDocIPFrameWndEx__UEAAXPEAX_Z)(pFrame, hdwp);
    } else if (isKind(impl__GetThisClass_CMDIChildWndEx__SAPEAUCRuntimeClass__XZ())) {
        openmfc::detail::Virtual<117>(impl__AdjustDockingLayout_CMDIChildWndEx__UEAAXPEAX_Z)(reinterpret_cast<CMDIChildWndEx*>(pFrame), hdwp);
    } else if (isKind(impl__GetThisClass_COleCntrFrameWndEx__SAPEAUCRuntimeClass__XZ())) {
        openmfc::detail::Virtual<115>(impl__AdjustDockingLayout_COleCntrFrameWndEx__UEAAXPEAX_Z)(pFrame, hdwp);
    }
}

// CBasePane::CopyState -- transcribed from retail entry RVA 0xce40. The body
// is a straight-line copy of eight fields out of pOrgBar:
//     m_dwEnabledAlignment    = pOrgBar->GetEnabledAlignment();     // slot 104
//     m_bRecentVisibleState   = pOrgBar->GetRecentVisibleState();   // slot 109
//     m_bIsRestoredFromRegistry = pOrgBar->IsRestoredFromRegistry();// slot 110
//     m_pDockSite             = pOrgBar->GetDockSiteFrameWnd();     // slot 105
//     m_rectBar               = pOrgBar->m_rectBar;   // 16-byte movups/movdqu
//     m_bIsDlgControl         = pOrgBar->m_bIsDlgControl;           // +0xf4
//     m_dwStyle               = pOrgBar->GetPaneStyle();            // slot 114
//     m_dwControlBarStyle     = pOrgBar->GetControlBarStyle();      // slot 115
// Deviation: OpenMFC's CBasePane has no vtable slot for those six accessors.
// For a plain CBasePane, five return exactly the member read directly here
// (slots 104/109/110/114/115 are the one-instruction bodies
// at 0x87d0/0x87f0/0x8800/0x8840/0x8850), and GetDockSiteFrameWnd is called
// through this file's own thunk.  A derived override of any of them is lost.
// Symbol: ?CopyState@CBasePane@@UEAAXPEAV1@@Z
extern "C" void MS_ABI impl__CopyState_CBasePane__UEAAXPEAV1__Z(CBasePane* pThis, CBasePane* pOrgBar) {
    if (pThis == nullptr || pOrgBar == nullptr) return;
    pThis->m_dwEnabledAlignment = pOrgBar->m_dwEnabledAlignment;
    pThis->m_bRecentVisibleState = pOrgBar->m_bRecentVisibleState;
    pThis->m_bIsRestoredFromRegistry = pOrgBar->m_bIsRestoredFromRegistry;
    pThis->m_pDockSite = reinterpret_cast<CDockSite*>(
        openmfc::detail::Virtual<105>(impl__GetDockSiteFrameWnd_CBasePane__UEBAPEAVCWnd__XZ)(pOrgBar));
    pThis->m_rectBar = pOrgBar->m_rectBar;
    pThis->m_bIsDlgControl = pOrgBar->m_bIsDlgControl;
    pThis->m_dwStyle = pOrgBar->m_dwStyle;
    pThis->m_dwControlBarStyle = pOrgBar->m_dwControlBarStyle;
}

// CBasePane::DockPaneUsingRTTI -- transcribed from retail mfc140u entry RVA 0xbe70:
//     CWnd* pFrame = bUseDockSite ? (CWnd*)m_pDockSite /*+0x110*/ : AFXGetParentFrame(this);
//     if (pFrame == NULL || afxGlobalUtils.m_bDialogApp) return;
//     CFrameWndEx            -> mgr at +0x380 ->DockPane(this, 0, NULL)
//     CMDIFrameWndEx         -> mgr at +0x228 ->DockPane(this, 0, NULL)
//     COleIPFrameWndEx / COleDocIPFrameWndEx -> mgr at +0x428 ->DockPane(this, 0, NULL)
//     CMDIChildWndEx         -> ((CMDIChildWndEx*)pFrame)->DockPane(this, 0, NULL)
//     COleCntrFrameWndEx     -> mgr at +0x1e0 ->DockPane(this, 0, NULL);
//                               pFrame->AdjustDockingLayout(NULL)      // its vslot 115
// The embedded managers are the ones DockingManagerForFrame
// (core/runtime/CGlobalUtils.cpp) resolves for those frame classes.
// Deviation: COleCntrFrameWndEx's AdjustDockingLayout is called through its
// exported body (vslot 115 resolves to it), not through a vtable.
// Symbol: ?DockPaneUsingRTTI@CBasePane@@QEAAXH@Z
extern "C" void MS_ABI impl__DockPaneUsingRTTI_CBasePane__QEAAXH_Z(CBasePane* pThis, int bUseDockSite) {
    if (pThis == nullptr) return;
    CWnd* pFrame = bUseDockSite
        ? reinterpret_cast<CWnd*>(pThis->m_pDockSite)
        : static_cast<CWnd*>(impl__AFXGetParentFrame__YAPEAVCFrameWnd__PEBVCWnd___Z(pThis));
    if (pFrame == nullptr) return;
    BOOL bDialogApp = FALSE;
    std::memcpy(&bDialogApp, impl__afxGlobalUtils__3VCGlobalUtils__A + 8, sizeof(bDialogApp));
    if (bDialogApp) return;
    auto isKind = [pFrame](CRuntimeClass* pClass) {
        return impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(pFrame, pClass) != 0;
    };
    if (isKind(impl__GetThisClass_CFrameWndEx__SAPEAUCRuntimeClass__XZ()) ||
        isKind(impl__GetThisClass_CMDIFrameWndEx__SAPEAUCRuntimeClass__XZ()) ||
        isKind(impl__GetThisClass_COleIPFrameWndEx__SAPEAUCRuntimeClass__XZ()) ||
        isKind(impl__GetThisClass_COleDocIPFrameWndEx__SAPEAUCRuntimeClass__XZ())) {
        CDockingManager* pManager = openmfc::detail::mfccore::DockingManagerForFrame(pFrame);
        if (pManager != nullptr) {
            impl__DockPane_CDockingManager__QEAAXPEAVCBasePane__IPEBUtagRECT___Z(pManager, pThis, 0, nullptr);
        }
    } else if (isKind(impl__GetThisClass_CMDIChildWndEx__SAPEAUCRuntimeClass__XZ())) {
        impl__DockPane_CMDIChildWndEx__QEAAXPEAVCBasePane__IPEBUtagRECT___Z(
            reinterpret_cast<CMDIChildWndEx*>(pFrame), pThis, 0, nullptr);
    } else if (isKind(impl__GetThisClass_COleCntrFrameWndEx__SAPEAUCRuntimeClass__XZ())) {
        CDockingManager* pManager = openmfc::detail::mfccore::DockingManagerForFrame(pFrame);
        if (pManager != nullptr) {
            impl__DockPane_CDockingManager__QEAAXPEAVCBasePane__IPEBUtagRECT___Z(pManager, pThis, 0, nullptr);
        }
        openmfc::detail::Virtual<115>(impl__AdjustDockingLayout_COleCntrFrameWndEx__UEAAXPEAX_Z)(pFrame, nullptr);
    }
}

// CBasePane::DoPaint -- transcribed from retail entry RVA 0xb1b0 (mfc140u):
// CDC vtable slot +0xb0 obtains the clip rectangle, USER32!GetClientRect gets
// this pane's client rectangle, and the visual manager's slot +0x78 receives
// (pDC, this, clientRect, clipRect, FALSE). The C++ GetInstance body exists at
// CMFCVisualManager.cpp:766, but checkfile.sh flags a direct reference as a new
// C++ undefined symbol; use the existing exported m_pVisManager mirror instead.
// This also means no lazy manager creation. CDC::GetClipBox uses its base impl__
// thunk here rather than retail's virtual slot, so a derived-CDC override is not
// dispatched. OnFillBarBackground uses its existing impl__ thunk; null checks
// are defensive (retail does not test these).
// Symbol: ?DoPaint@CBasePane@@MEAAXPEAVCDC@@@Z
extern "C" void MS_ABI impl__DoPaint_CBasePane__MEAAXPEAVCDC___Z(CBasePane* pThis, CDC* pDC) {
    if (pThis == nullptr || pDC == nullptr) return;

    RECT clipRect = {0, 0, 0, 0};
    (void)openmfc::detail::Virtual<22>(impl__GetClipBox_CDC__UEBAHPEAUtagRECT___Z)(pDC, &clipRect);
    RECT clientRect = {0, 0, 0, 0};
    (void)::GetClientRect(pThis->m_hWnd, &clientRect);

    const CRect rectClip(clipRect);
    const CRect rectClient(clientRect);
    CMFCVisualManager* pVisualManager = reinterpret_cast<CMFCVisualManager*>(
        impl__m_pVisManager_CMFCVisualManager__1PEAV1_EA);
    if (pVisualManager != nullptr) {
        openmfc::detail::Virtual<15>(impl__OnFillBarBackground_CMFCVisualManager__UEAAXPEAVCDC__PEAVCBasePane__VCRect__2H_Z)(
            pVisualManager, pDC, pThis, rectClient, rectClip, FALSE);
    }
}

// CBasePane::get_accChild -- transcribed from retail entry RVA 0xd040
// (mfc140, ANSI twin): reject a null *ppdispChild and CHILDID_SELF, otherwise
// store CWnd::m_pStdObject (+0x50) and return S_OK. Retail dereferences the
// output pointer without checking ppdispChild itself; the extra null guards are
// defensive. The field is modeled by OpenMFC at CWnd +0x50.
// Symbol: ?get_accChild@CBasePane@@UEAAJUtagVARIANT@@PEAPEAUIDispatch@@@Z
extern "C" long MS_ABI impl__get_accChild_CBasePane__UEAAJUtagVARIANT__PEAPEAUIDispatch___Z(
    CBasePane* pThis, const VARIANT* pvarChild, IDispatch** ppdispChild) {
    if (pThis == nullptr || pvarChild == nullptr || ppdispChild == nullptr ||
        *ppdispChild == nullptr || (pvarChild->vt == VT_I4 && pvarChild->lVal == 0)) {
        return E_INVALIDARG;
    }
    *ppdispChild = pThis->m_pStdObject;
    return S_OK;
}

// CBasePane::get_accChildCount -- transcribed from retail entry RVA 0xcfd0,
// whose whole body is:
//     xor %eax,%eax ; test %rdx,%rdx ; jne + ; mov $0x80070057,%eax ; ret
//     + : mov %eax,(%rdx) ; ret
// i.e. `if (pcountChildren == NULL) return E_INVALIDARG; *pcountChildren = 0;
// return S_OK;`  (The export folded onto CMFCRibbonStatusBar's identical body,
// which is why the name does not appear in the RVA map; the address came out of
// CBasePane vftable slot 41.)
// Symbol: ?get_accChildCount@CBasePane@@UEAAJPEAJ@Z
extern "C" long MS_ABI impl__get_accChildCount_CBasePane__UEAAJPEAJ_Z(
    CBasePane* pThis, long* pcountChildren) {
    (void)pThis;
    if (pcountChildren == nullptr) return E_INVALIDARG;
    *pcountChildren = 0;
    return S_OK;
}

// CBasePane::get_accDefaultAction -- transcribed from retail entry RVA 0xd460:
//     if (varChild.vt != VT_I4 && varChild.lVal != 0) return E_INVALIDARG;
//     if (varChild.vt == VT_I4 && varChild.lVal == 0) return S_FALSE;
//     OnSetAccData(varChild.lVal);                     // vtable slot 151
//     if (m_AccData.m_strAccDefAction is empty) return S_FALSE;   // +0x178
//     *pszDefaultAction = m_strAccDefAction.AllocSysString();
//     return S_OK;
// (0xd4a9 sends a non-VT_I4 varChild with lVal == 0 into the SAME OnSetAccData
// path at 0xd47f, which is why the first test is a conjunction.)
// Symbol: ?get_accDefaultAction@CBasePane@@UEAAJUtagVARIANT@@PEAPEA_W@Z
extern "C" long MS_ABI impl__get_accDefaultAction_CBasePane__UEAAJUtagVARIANT__PEAPEA_W_Z(
    CBasePane* pThis, const VARIANT* pvarChild, BSTR* pszDefaultAction) {
    if (pThis == nullptr || pszDefaultAction == nullptr) return E_INVALIDARG;
    const bool bI4 = AccVtIsI4(pvarChild);
    const long lChild = AccChildId(pvarChild);
    if (!bI4 && lChild != 0) return E_INVALIDARG;
    if (bI4 && lChild == 0) return S_FALSE;
    SetPaneAccessibleData(pThis, lChild);
    if (AccStrEmpty(pThis->m_AccData.m_strAccDefAction)) return S_FALSE;
    *pszDefaultAction = AccStrToBSTR(pThis->m_AccData.m_strAccDefAction);
    return S_OK;
}

// CBasePane::get_accDescription -- transcribed from retail entry RVA 0xd140:
//     if (varChild.vt != VT_I4) return S_FALSE;
//     if (varChild.lVal == 0) {                       // CHILDID_SELF
//         CString s; GetWindowText(s);                // 0x28a280
//         *pszDescription = s.AllocSysString(); return S_OK;
//     }
//     if (varChild.lVal < 0) return S_FALSE;
//     OnSetAccData(varChild.lVal);                    // vtable slot 151
//     if (m_AccData.m_strDescription is empty) return S_FALSE;   // +0x160
//     *pszDescription = m_strDescription.AllocSysString();
//     return S_OK;
// Symbol: ?get_accDescription@CBasePane@@UEAAJUtagVARIANT@@PEAPEA_W@Z
extern "C" long MS_ABI impl__get_accDescription_CBasePane__UEAAJUtagVARIANT__PEAPEA_W_Z(
    CBasePane* pThis, const VARIANT* pvarChild, BSTR* pszDescription) {
    if (pThis == nullptr || pszDescription == nullptr) return E_INVALIDARG;
    if (!AccVtIsI4(pvarChild)) return S_FALSE;
    const long lChild = AccChildId(pvarChild);
    if (lChild == 0) {
        CString strText;
        impl__GetWindowTextW_CWnd__QEBAXAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
            static_cast<const CWnd*>(pThis), &strText);
        *pszDescription = AccStrToBSTR(strText);
        return S_OK;
    }
    if (lChild < 0) return S_FALSE;
    SetPaneAccessibleData(pThis, lChild);
    if (AccStrEmpty(pThis->m_AccData.m_strDescription)) return S_FALSE;
    *pszDescription = AccStrToBSTR(pThis->m_AccData.m_strDescription);
    return S_OK;
}

// CBasePane::get_accFocus -- the export folded onto the body at RVA 0xd3b0
// (CBasePane vftable slot 51; the map keeps only CMFCPropertyGridCtrl's name for
// that address).  The whole body is
//     test %rdx,%rdx ; mov $0x80070057,%eax ; mov $0x80020003,%ecx
//     cmovne %ecx,%eax ; ret
// i.e. `return pvarChild == NULL ? E_INVALIDARG : DISP_E_MEMBERNOTFOUND;`
// Symbol: ?get_accFocus@CBasePane@@UEAAJPEAUtagVARIANT@@@Z
extern "C" long MS_ABI impl__get_accFocus_CBasePane__UEAAJPEAUtagVARIANT___Z(
    CBasePane* pThis, VARIANT* pvarChild) {
    (void)pThis;
    return pvarChild == nullptr ? E_INVALIDARG : DISP_E_MEMBERNOTFOUND;
}

// CBasePane::get_accHelp -- transcribed from retail entry RVA 0xd330:
//     if (varChild.vt == VT_I4 && varChild.lVal == 0) {
//         *pszHelp = ::SysAllocString(L"ControlPane");   // literal at RVA 0x33aec0
//         return S_OK;
//     }
//     if (varChild.vt != VT_I4 && varChild.lVal != 0) return E_INVALIDARG;
//     if (pszHelp == NULL) return E_INVALIDARG;
//     OnSetAccData(varChild.lVal);                       // vtable slot 151
//     if (m_AccData.m_strAccHelp is empty) return S_FALSE;   // +0x170
//     *pszHelp = m_strAccHelp.AllocSysString();
//     return S_OK;
// (0x1802c49f8 is OLEAUT32 ordinal 2 == SysAllocString; the literal is a wide
// string even in the ANSI image.)
// Symbol: ?get_accHelp@CBasePane@@UEAAJUtagVARIANT@@PEAPEA_W@Z
extern "C" long MS_ABI impl__get_accHelp_CBasePane__UEAAJUtagVARIANT__PEAPEA_W_Z(
    CBasePane* pThis, const VARIANT* pvarChild, BSTR* pszHelp) {
    if (pThis == nullptr) return E_INVALIDARG;
    const bool bI4 = AccVtIsI4(pvarChild);
    const long lChild = AccChildId(pvarChild);
    if (bI4 && lChild == 0) {
        if (pszHelp == nullptr) return E_INVALIDARG;
        *pszHelp = ::SysAllocString(L"ControlPane");
        return S_OK;
    }
    if (!bI4 && lChild != 0) return E_INVALIDARG;
    if (pszHelp == nullptr) return E_INVALIDARG;
    SetPaneAccessibleData(pThis, lChild);
    if (AccStrEmpty(pThis->m_AccData.m_strAccHelp)) return S_FALSE;
    *pszHelp = AccStrToBSTR(pThis->m_AccData.m_strAccHelp);
    return S_OK;
}

// CBasePane::get_accHelpTopic -- the export folded onto the shared
// `mov $0x1,%eax ; ret` body at RVA 0x3ae0 (CBasePane vftable slot 49), i.e. it
// returns S_FALSE and touches none of its arguments.
// Symbol: ?get_accHelpTopic@CBasePane@@UEAAJPEAPEA_WUtagVARIANT@@PEAJ@Z
extern "C" long MS_ABI impl__get_accHelpTopic_CBasePane__UEAAJPEAPEA_WUtagVARIANT__PEAJ_Z(
    CBasePane* pThis, BSTR* pszHelpFile, const VARIANT* pvarChild, long* pidTopic) {
    (void)pThis;
    (void)pszHelpFile;
    (void)pvarChild;
    (void)pidTopic;
    return S_FALSE;
}

// CBasePane::get_accKeyboardShortcut -- transcribed from retail entry RVA 0xd3d0:
//     if (varChild.vt == VT_I4 && varChild.lVal == 0) {
//         *pszKeyboardShortcut = ::SysAllocString(L"");  // empty literal, RVA 0x33aed8
//         return S_OK;
//     }
//     if (varChild.vt != VT_I4 && varChild.lVal != 0) return E_INVALIDARG;
//     if (pszKeyboardShortcut == NULL) return E_INVALIDARG;
//     if (varChild.vt != VT_I4) return S_FALSE;         // reached only with lVal == 0
//     if (varChild.lVal < 0) return S_FALSE;
//     OnSetAccData(varChild.lVal);                      // vtable slot 151
//     if (m_AccData.m_strAccKeys is empty) return S_FALSE;   // +0x168
//     *pszKeyboardShortcut = m_strAccKeys.AllocSysString();
//     return S_OK;
// Symbol: ?get_accKeyboardShortcut@CBasePane@@UEAAJUtagVARIANT@@PEAPEA_W@Z
extern "C" long MS_ABI impl__get_accKeyboardShortcut_CBasePane__UEAAJUtagVARIANT__PEAPEA_W_Z(
    CBasePane* pThis, const VARIANT* pvarChild, BSTR* pszKeyboardShortcut) {
    if (pThis == nullptr) return E_INVALIDARG;
    const bool bI4 = AccVtIsI4(pvarChild);
    const long lChild = AccChildId(pvarChild);
    if (bI4 && lChild == 0) {
        if (pszKeyboardShortcut == nullptr) return E_INVALIDARG;
        *pszKeyboardShortcut = ::SysAllocString(L"");
        return S_OK;
    }
    if (!bI4 && lChild != 0) return E_INVALIDARG;
    if (pszKeyboardShortcut == nullptr) return E_INVALIDARG;
    if (!bI4) return S_FALSE;
    if (lChild < 0) return S_FALSE;
    SetPaneAccessibleData(pThis, lChild);
    if (AccStrEmpty(pThis->m_AccData.m_strAccKeys)) return S_FALSE;
    *pszKeyboardShortcut = AccStrToBSTR(pThis->m_AccData.m_strAccKeys);
    return S_OK;
}

// CBasePane::get_accName -- transcribed from retail entry RVA 0xd070:
//     if (varChild.vt != VT_I4) return S_OK;      // note S_OK, not S_FALSE
//     if (varChild.lVal == 0) {                   // CHILDID_SELF
//         CString s; GetWindowText(s);            // 0x28a280
//         *pszName = s.AllocSysString(); return S_OK;
//     }
//     if (varChild.lVal < 0) return S_OK;
//     OnSetAccData(varChild.lVal);                // vtable slot 151
//     if (m_AccData.m_strAccName is empty) return S_FALSE;   // +0x150
//     *pszName = m_strAccName.AllocSysString();
//     return S_OK;
// (The two "return S_OK" paths jump to the shared `xor %eax,%eax` at 0xd125 and
// leave *pszName untouched -- this really does differ from get_accDescription,
// whose corresponding paths return S_FALSE.)
// Symbol: ?get_accName@CBasePane@@UEAAJUtagVARIANT@@PEAPEA_W@Z
extern "C" long MS_ABI impl__get_accName_CBasePane__UEAAJUtagVARIANT__PEAPEA_W_Z(
    CBasePane* pThis, const VARIANT* pvarChild, BSTR* pszName) {
    if (pThis == nullptr || pszName == nullptr) return E_INVALIDARG;
    if (!AccVtIsI4(pvarChild)) return S_OK;
    const long lChild = AccChildId(pvarChild);
    if (lChild == 0) {
        CString strText;
        impl__GetWindowTextW_CWnd__QEBAXAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
            static_cast<const CWnd*>(pThis), &strText);
        *pszName = AccStrToBSTR(strText);
        return S_OK;
    }
    if (lChild < 0) return S_OK;
    SetPaneAccessibleData(pThis, lChild);
    if (AccStrEmpty(pThis->m_AccData.m_strAccName)) return S_FALSE;
    *pszName = AccStrToBSTR(pThis->m_AccData.m_strAccName);
    return S_OK;
}

// CBasePane::get_accParent -- transcribed from retail entry RVA 0xcfe0
// (mfc140, ANSI twin): obtain the parent CWnd from GetParent(m_hWnd), request
// its OBJID_CLIENT accessible object with AccessibleObjectFromWindow/IID_IAccessible,
// then return S_FALSE if the output remains null and S_OK otherwise. Retail uses
// the OLEACC delay-load slot; OpenMFC links oleacc (build_phase4.sh:534) and uses
// the import directly. It discards the API HRESULT, as retail does.
// Symbol: ?get_accParent@CBasePane@@UEAAJPEAPEAUIDispatch@@@Z
extern "C" long MS_ABI impl__get_accParent_CBasePane__UEAAJPEAPEAUIDispatch___Z(
    CBasePane* pThis, IDispatch** ppdispParent) {
    if (pThis == nullptr || ppdispParent == nullptr) return E_INVALIDARG;
    CWnd* pParent = impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(
        ::GetParent(pThis->m_hWnd));
    if (pParent == nullptr) return E_INVALIDARG;
    (void)::AccessibleObjectFromWindow(
        pParent->m_hWnd, OBJID_CLIENT, IID_IAccessible,
        reinterpret_cast<void**>(ppdispParent));
    return *ppdispParent == nullptr ? S_FALSE : S_OK;
}

// CBasePane::get_accRole -- transcribed from retail entry RVA 0xd210:
//     if (pvarRole == NULL) return E_INVALIDARG;
//     if (varChild.vt != VT_I4)  { pvarRole->lVal = 0x2b; pvarRole->vt = VT_I4; return S_OK; }
//     if (varChild.lVal == 0)    { pvarRole->lVal = 0x0a; pvarRole->vt = VT_I4; return S_OK; }
//     if (varChild.lVal < 0)     { pvarRole->lVal = 0x2b; pvarRole->vt = VT_I4; return S_OK; }
//     pvarRole->vt = VT_I4;
//     OnSetAccData(varChild.lVal);                 // vtable slot 151
//     pvarRole->lVal = m_AccData.m_nAccRole;       // +0x180
//     return S_OK;
// (0x0a is ROLE_SYSTEM_CLIENT and 0x2b is ROLE_SYSTEM_PUSHBUTTON in oleacc; the
// `mov %ax,(%r8)` that stores vt happens BEFORE the OnSetAccData call on the
// last path, which is why it is written first here too.)
// Symbol: ?get_accRole@CBasePane@@UEAAJUtagVARIANT@@PEAU2@@Z
extern "C" long MS_ABI impl__get_accRole_CBasePane__UEAAJUtagVARIANT__PEAU2__Z(
    CBasePane* pThis, const VARIANT* pvarChild, VARIANT* pvarRole) {
    if (pvarRole == nullptr || pThis == nullptr) return E_INVALIDARG;
    const long lChild = AccChildId(pvarChild);
    if (!AccVtIsI4(pvarChild) || lChild < 0) {
        pvarRole->lVal = 0x2b;
        pvarRole->vt = VT_I4;
        return S_OK;
    }
    if (lChild == 0) {
        pvarRole->lVal = 0x0a;
        pvarRole->vt = VT_I4;
        return S_OK;
    }
    pvarRole->vt = VT_I4;
    SetPaneAccessibleData(pThis, lChild);
    pvarRole->lVal = static_cast<long>(pThis->m_AccData.m_nAccRole);
    return S_OK;
}

// CBasePane::get_accSelection -- the export folded onto the same body as
// get_accFocus at RVA 0xd3b0 (CBasePane vftable slot 52), so it is
//     return pvarChildren == NULL ? E_INVALIDARG : DISP_E_MEMBERNOTFOUND;
// Symbol: ?get_accSelection@CBasePane@@UEAAJPEAUtagVARIANT@@@Z
extern "C" long MS_ABI impl__get_accSelection_CBasePane__UEAAJPEAUtagVARIANT___Z(
    CBasePane* pThis, VARIANT* pvarChildren) {
    (void)pThis;
    return pvarChildren == nullptr ? E_INVALIDARG : DISP_E_MEMBERNOTFOUND;
}

// CBasePane::get_accState -- transcribed from retail entry RVA 0xd290:
//     if (pvarState == NULL) return E_INVALIDARG;
//     if (varChild.vt != VT_I4) return S_FALSE;
//     if (varChild.lVal == 0) {                       // CHILDID_SELF
//         pvarState->vt = VT_I4;
//         pvarState->lVal = IsKindOf(RUNTIME_CLASS(CMFCToolBar)) ? 0 : 0x100;
//         return S_OK;
//     }
//     if (varChild.lVal < 0) return S_FALSE;
//     OnSetAccData(varChild.lVal);                    // vtable slot 151
//     pvarState->vt = VT_I4;
//     pvarState->lVal = m_AccData.m_bAccState;        // +0x184
//     return S_OK;
// (The descriptor at RVA 0x3aa5f8 has m_lpszClassName "CMFCToolBar" and
// m_nObjectSize 4944.  `neg %rbx ; sbb %eax,%eax ; not %eax ; and $0x100,%eax`
// yields 0 when the IsKindOf succeeded and 0x100 -- STATE_SYSTEM_DEFAULT --
// when it did not.)
// Symbol: ?get_accState@CBasePane@@UEAAJUtagVARIANT@@PEAU2@@Z
extern "C" long MS_ABI impl__get_accState_CBasePane__UEAAJUtagVARIANT__PEAU2__Z(
    CBasePane* pThis, const VARIANT* pvarChild, VARIANT* pvarState) {
    if (pvarState == nullptr || pThis == nullptr) return E_INVALIDARG;
    if (!AccVtIsI4(pvarChild)) return S_FALSE;
    const long lChild = AccChildId(pvarChild);
    if (lChild == 0) {
        pvarState->vt = VT_I4;
        pvarState->lVal = impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(
                              static_cast<const CObject*>(pThis),
                              impl__GetThisClass_CMFCToolBar__SAPEAUCRuntimeClass__XZ())
                              ? 0
                              : 0x100;
        return S_OK;
    }
    if (lChild < 0) return S_FALSE;
    SetPaneAccessibleData(pThis, lChild);
    pvarState->vt = VT_I4;
    pvarState->lVal = pThis->m_AccData.m_bAccState;
    return S_OK;
}

// CBasePane::get_accValue -- transcribed from retail entry RVA 0xd690:
//     if (varChild.vt != VT_I4) return S_FALSE;
//     if (varChild.lVal <= 0)   return S_FALSE;
//     OnSetAccData(varChild.lVal);                 // vtable slot 151
//     if (m_AccData.m_strAccValue is empty) return S_FALSE;   // +0x158
//     *pszValue = m_strAccValue.AllocSysString();
//     return S_OK;
// (There is no CHILDID_SELF special case here: `jle` at 0xd6ab takes lVal == 0
// down the S_FALSE path with the negatives.)
// Symbol: ?get_accValue@CBasePane@@UEAAJUtagVARIANT@@PEAPEA_W@Z
extern "C" long MS_ABI impl__get_accValue_CBasePane__UEAAJUtagVARIANT__PEAPEA_W_Z(
    CBasePane* pThis, const VARIANT* pvarChild, BSTR* pszValue) {
    if (pThis == nullptr || pszValue == nullptr) return E_INVALIDARG;
    if (!AccVtIsI4(pvarChild)) return S_FALSE;
    const long lChild = AccChildId(pvarChild);
    if (lChild <= 0) return S_FALSE;
    SetPaneAccessibleData(pThis, lChild);
    if (AccStrEmpty(pThis->m_AccData.m_strAccValue)) return S_FALSE;
    *pszValue = AccStrToBSTR(pThis->m_AccData.m_strAccValue);
    return S_OK;
}

// CBasePane::GetCurrentAlignment -- retail entry RVA 0xce30 is three
// instructions: `mov 0x104(%rcx),%eax ; and $0xf000,%eax ; ret`, i.e.
// `return m_dwStyle & CBRS_ALIGN_ANY;`  (m_dwStyle is the CBasePane member at
// +0x104, not CWnd's cached style.)
// Symbol: ?GetCurrentAlignment@CBasePane@@UEBAKXZ
extern "C" unsigned long MS_ABI impl__GetCurrentAlignment_CBasePane__UEBAKXZ(const CBasePane* pThis) {
    if (pThis == nullptr) return 0;
    return pThis->m_dwStyle & 0xF000UL;
}

// CBasePane::GetDockingMode -- retail entry RVA 0xc820:
//     mov 0x138(%rcx),%edx            ; m_dockMode
//     test %edx,%edx
//     mov 0x39e29a(%rip),%eax         ; CDockingManager::m_dockModeGlobal
//     cmovne %edx,%eax
// i.e. `return m_dockMode != 0 ? m_dockMode : CDockingManager::m_dockModeGlobal;`
// (The datum at RVA 0x3aaac8 is ?m_dockModeGlobal@CDockingManager@@1W4AFX_DOCK_TYPE@@A;
// OpenMFC defines it at phase4/src/featurepack/docking/StaticData.cpp:56.)
// Symbol: ?GetDockingMode@CBasePane@@UEBA?AW4AFX_DOCK_TYPE@@XZ
extern "C" int MS_ABI impl__GetDockingMode_CBasePane__UEBA_AW4AFX_DOCK_TYPE__XZ(const CBasePane* pThis) {
    if (pThis == nullptr) {
        return static_cast<int>(impl__m_dockModeGlobal_CDockingManager__1W4AFX_DOCK_TYPE__A);
    }
    return pThis->m_dockMode != 0
               ? pThis->m_dockMode
               : static_cast<int>(impl__m_dockModeGlobal_CDockingManager__1W4AFX_DOCK_TYPE__A);
}

// CBasePane::GetDockSiteFrameWnd -- retail entry RVA 0xc770.  The value the
// function returns is always `m_pDockSite` (the member at +0x110): the entry
// tests it and jumps straight to the shared `mov 0x110(%rbx),%rax` epilogue when
// it is non-NULL, and the only other path also falls into that epilogue.
// Everything between is a diagnostic that runs when m_pDockSite is NULL: if the
// parent window is a CDialog (descriptor at RVA 0x323910) and that parent's own
// HWND is the current thread's main window -- AfxGetModuleThreadState (0x1346a0),
// then the CWinThread at thread-state +0x8, then its vtable slot 31 (+0xf8,
// GetMainWnd), then that window's m_hWnd at +0x40 -- it sets the module-level
// DWORD at RVA 0x3aad00 to 1.  That is the same flag AddPane (0xb790, tested at
// 0xb7b9), InsertPane, AdjustDockingLayout and DockPaneUsingRTTI read to
// suppress docking for panes hosted in a dialog.
// Deviation: OpenMFC models no such global, so only the return value is
// reproduced and the flag is never set.  Nothing in this DLL reads it.
// Symbol: ?GetDockSiteFrameWnd@CBasePane@@UEBAPEAVCWnd@@XZ
extern "C" void* MS_ABI impl__GetDockSiteFrameWnd_CBasePane__UEBAPEAVCWnd__XZ(const CBasePane* pThis) {
    if (pThis == nullptr) return nullptr;
    return pThis->m_pDockSite;
}

// CBasePane::GetParentMiniFrame -- transcribed from retail entry RVA 0xb460:
//     HWND h = m_hWnd;
//     for (;;) {
//         CWnd* p = CWnd::FromHandle(::GetParent(h));
//         if (p == NULL) return NULL;
//         if (p->IsKindOf(RUNTIME_CLASS(CPaneFrameWnd))) return p;
//         h = p->m_hWnd;
//     }
// The bNoAssert argument is not read anywhere in the body.  (Retail re-tests
// IsKindOf once more at 0xb4a1 before returning; that second test can only
// succeed, so it is not reproduced.)
// Symbol: ?GetParentMiniFrame@CBasePane@@UEBAPEAVCPaneFrameWnd@@H@Z
extern "C" void* MS_ABI impl__GetParentMiniFrame_CBasePane__UEBAPEAVCPaneFrameWnd__H_Z(
    const CBasePane* pThis, int bNoAssert) {
    (void)bNoAssert;
    if (pThis == nullptr) return nullptr;
    HWND hWnd = pThis->m_hWnd;
    for (;;) {
        CWnd* pParent = impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(::GetParent(hWnd));
        if (pParent == nullptr) return nullptr;
        if (impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(
                static_cast<const CObject*>(pParent),
                impl__GetThisClass_CPaneFrameWnd__SAPEAUCRuntimeClass__XZ())) {
            return pParent;
        }
        hWnd = pParent->m_hWnd;
    }
}

// CBasePane::GetParentTabbedPane -- transcribed from retail entry RVA 0xc9b0:
//     if (!IsTabbed()) return NULL;                   // vtable slot 93
//     HWND hWndTab = NULL;
//     CMFCBaseTabCtrl* pTab = GetParentTabWnd(hWndTab);
//     if (hWndTab == NULL || pTab == NULL) return NULL;
//     CWnd* p = CWnd::FromHandle(::GetParent(pTab->m_hWnd));
//     if (p == NULL || !p->IsKindOf(RUNTIME_CLASS(CBaseTabbedPane))) return NULL;
//     return (CBaseTabbedPane*)p;
// (The descriptor at RVA 0x2db168 reads "CBaseTabbedPane", m_nObjectSize 1304.)
// Deviations: IsTabbed is called through this file's own thunk, so a derived
// override is not seen.
// Symbol: ?GetParentTabbedPane@CBasePane@@QEBAPEAVCBaseTabbedPane@@XZ
extern "C" void* MS_ABI impl__GetParentTabbedPane_CBasePane__QEBAPEAVCBaseTabbedPane__XZ(
    const CBasePane* pThis) {
    if (pThis == nullptr) return nullptr;
    if (!openmfc::detail::Virtual<93>(impl__IsTabbed_CBasePane__UEBAHXZ)(pThis)) return nullptr;
    HWND hWndTab = nullptr;
    CWnd* pTab = static_cast<CWnd*>(
        impl__GetParentTabWnd_CBasePane__QEBAPEAVCMFCBaseTabCtrl__AEAPEAUHWND_____Z(pThis, &hWndTab));
    if (hWndTab == nullptr || pTab == nullptr) return nullptr;
    CWnd* pParent = impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(::GetParent(pTab->m_hWnd));
    if (pParent == nullptr) return nullptr;
    if (!impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(
            static_cast<const CObject*>(pParent),
            impl__GetThisClass_CBaseTabbedPane__SAPEAUCRuntimeClass__XZ())) {
        return nullptr;
    }
    return pParent;
}

// CBasePane::GetParentTabWnd -- transcribed from retail entry RVA 0xc8d0:
//     CWnd* pBase = this;
//     CWnd* p = CWnd::FromHandle(::GetParent(m_hWnd));
//     if (p != NULL && p->IsKindOf(RUNTIME_CLASS(CDockablePaneAdapter)))
//         pBase = p;
//     hWndTab = pBase->m_hWnd;                      // written unconditionally
//     CWnd* q = CWnd::FromHandle(::GetParent(pBase->m_hWnd));
//     if (q != NULL && q->IsKindOf(RUNTIME_CLASS(CMFCBaseTabCtrl)))
//         return (CMFCBaseTabCtrl*)q;
//     CWnd* r = CWnd::FromHandle(::GetParent(pBase->m_hWnd));
//     if (r == NULL || !r->IsKindOf(RUNTIME_CLASS(CBaseTabbedPane))) return NULL;
//     return r->{CBaseTabbedPane vtable slot 234}();
// (Descriptors: 0x3aa1a8 "CDockablePaneAdapter", 0x2dba98 "CMFCBaseTabCtrl",
// 0x2db168 "CBaseTabbedPane".)
// Symbol: ?GetParentTabWnd@CBasePane@@QEBAPEAVCMFCBaseTabCtrl@@AEAPEAUHWND__@@@Z
extern "C" void* MS_ABI impl__GetParentTabWnd_CBasePane__QEBAPEAVCMFCBaseTabCtrl__AEAPEAUHWND_____Z(
    const CBasePane* pThis, HWND* phWndTab) {
    if (pThis == nullptr || phWndTab == nullptr) return nullptr;
    const CWnd* pBase = static_cast<const CWnd*>(pThis);
    CWnd* pParent = impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(::GetParent(pThis->m_hWnd));
    if (pParent != nullptr &&
        impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(
            static_cast<const CObject*>(pParent),
            impl__GetThisClass_CDockablePaneAdapter__SAPEAUCRuntimeClass__XZ())) {
        pBase = pParent;
    }
    *phWndTab = pBase->m_hWnd;
    CWnd* pTabCandidate = impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(::GetParent(pBase->m_hWnd));
    if (pTabCandidate != nullptr &&
        impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(
            static_cast<const CObject*>(pTabCandidate),
            impl__GetThisClass_CMFCBaseTabCtrl__SAPEAUCRuntimeClass__XZ())) {
        return pTabCandidate;
    }
    if (pTabCandidate && pTabCandidate->IsKindOf(RUNTIME_CLASS(CBaseTabbedPane)))
        return static_cast<CBaseTabbedPane*>(pTabCandidate)->GetTabs();
    return nullptr;
}

// CBasePane::HandleInitDialog -- transcribed from retail entry RVA 0xcca0.
// Both message parameters are ignored; the body is
//     if (m_lpszBarTemplateName != NULL &&           // +0x140
//         !ExecuteDlgInit(m_lpszBarTemplateName))    // 0x28f850
//         return 0;
//     return UpdateData(FALSE) != 0;                 // 0x28f530
// Symbol: ?HandleInitDialog@CBasePane@@IEAA_J_K_J@Z
extern "C" __int64 MS_ABI impl__HandleInitDialog_CBasePane__IEAA_J_K_J_Z(
    CBasePane* pThis, unsigned __int64 wParam, __int64 lParam) {
    (void)wParam;
    (void)lParam;
    if (pThis == nullptr) return 0;
    if (pThis->m_lpszBarTemplateName != nullptr &&
        !impl__ExecuteDlgInit_CWnd__QEAAHPEB_W_Z(
            static_cast<CWnd*>(pThis),
            pThis->m_lpszBarTemplateName)) {
        return 0;
    }
    return impl__UpdateData_CWnd__QEAAHH_Z(static_cast<CWnd*>(pThis), FALSE) != 0 ? 1 : 0;
}

// CBasePane::InsertPane -- transcribed from retail mfc140u entry RVA 0xbbd0:
//     CPaneFrameWnd* pMiniFrame = GetParentMiniFrame(FALSE);          // vslot 140
//     if (pMiniFrame != NULL && pMiniFrame->IsKindOf(RUNTIME_CLASS(CMultiPaneFrameWnd)))
//         return pMiniFrame->InsertPane(pControlBar, pTarget, bAfter);  // vslot 152
//     CWnd* pFrame = GetDockSiteFrameWnd();                            // vslot 105
//     if (pFrame == NULL || afxGlobalUtils.m_bDialogApp) return TRUE;
//     CFrameWndEx +0x380 / CMDIFrameWndEx +0x228 / COleIPFrameWndEx,
//     COleDocIPFrameWndEx +0x428 / CMDIChildWndEx +0x3a8 / COleCntrFrameWndEx +0x1e0:
//         return mgr->InsertPane(pControlBar, pTarget, bAfter);
//     return FALSE;
// Slot 152 of the CMultiPaneFrameWnd vftable (mfc140u RVA 0x2f07e8) is
// ?InsertPane@CMultiPaneFrameWnd@@, called here through its thunk.  The six
// embedded managers are exactly the frame classes DockingManagerForFrame
// resolves (core/runtime/CGlobalUtils.cpp), so it supplies the manager.
// Symbol: ?InsertPane@CBasePane@@QEAAHPEAV1@0H@Z
extern "C" int MS_ABI impl__InsertPane_CBasePane__QEAAHPEAV1_0H_Z(
    CBasePane* pThis, CBasePane* pControlBar, CBasePane* pTarget, int bAfter) {
    if (pThis == nullptr) return FALSE;
    void* pMiniFrame = openmfc::detail::Virtual<140>(impl__GetParentMiniFrame_CBasePane__UEBAPEAVCPaneFrameWnd__H_Z)(pThis, FALSE);
    if (pMiniFrame != nullptr &&
        impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(static_cast<const CObject*>(pMiniFrame),
            impl__GetThisClass_CMultiPaneFrameWnd__SAPEAUCRuntimeClass__XZ())) {
        return openmfc::detail::Virtual<152>(impl__InsertPane_CMultiPaneFrameWnd__UEAAHPEAVCBasePane__0H_Z)(
            pMiniFrame, pControlBar, pTarget, bAfter);
    }
    CWnd* pFrame = static_cast<CWnd*>(openmfc::detail::Virtual<105>(impl__GetDockSiteFrameWnd_CBasePane__UEBAPEAVCWnd__XZ)(pThis));
    if (pFrame == nullptr) return TRUE;
    BOOL bDialogApp = FALSE;
    std::memcpy(&bDialogApp, impl__afxGlobalUtils__3VCGlobalUtils__A + 8, sizeof(bDialogApp));
    if (bDialogApp) return TRUE;
    CDockingManager* pManager = openmfc::detail::mfccore::DockingManagerForFrame(pFrame);
    if (pManager == nullptr) return FALSE;
    return impl__InsertPane_CDockingManager__QEAAHPEAVCBasePane__0H_Z(pManager, pControlBar, pTarget, bAfter);
}

// CBasePane::IsDocked -- the export folded onto the body at RVA 0xb300 that the
// map names ?IsDocked@CDockablePane@@UEBAHXZ (CBasePane vftable slot 92):
//     CPaneFrameWnd* p = GetParentMiniFrame(FALSE);   // vtable slot 140
//     if (p == NULL) return TRUE;
//     return p->{CPaneFrameWnd vtable slot 106}() != 1;
// (`xor %ecx,%ecx ; cmp $0x1,%eax ; setne %cl` -- it is != 1, not > 1.)
// Deviation: slot 106 of CPaneFrameWnd is the pane count, which this DLL does
// not export and whose vtable it does not reproduce, so the "inside a mini
// frame" branch returns FALSE -- what retail returns for the ordinary
// single-pane mini frame.  This matches the identical decision already taken in
// CDockablePane::IsDocked (phase4/src/featurepack/docking/CDockablePane.cpp:868).
// Symbol: ?IsDocked@CBasePane@@UEBAHXZ
extern "C" int MS_ABI impl__IsDocked_CBasePane__UEBAHXZ(const CBasePane* pThis) {
    if (pThis == nullptr) return FALSE;
    if (openmfc::detail::Virtual<140>(impl__GetParentMiniFrame_CBasePane__UEBAPEAVCPaneFrameWnd__H_Z)(pThis, FALSE) == nullptr) {
        return TRUE;
    }
    return FALSE;
}

// Symbol: ?IsPointNearDockSite@CBasePane@@QEBAHVCPoint@@AEAKAEAH@Z
extern "C" BOOL MS_ABI impl__IsPointNearDockSite_CBasePane__QEBAHVCPoint__AEAKAEAH_Z(
    const CBasePane* pane, CPoint point, DWORD* alignment, BOOL* outerEdge) {
    if (!pane) return FALSE;
    auto* frame = static_cast<CWnd*>(openmfc::detail::Virtual<105>(impl__GetDockSiteFrameWnd_CBasePane__UEBAPEAVCWnd__XZ)(pane));
    if (!frame) return TRUE;
    const auto* manager = openmfc::detail::mfccore::DockingManagerForFrame(frame);
    return manager && impl__IsPointNearDockSite_CDockingManager__QEBAHVCPoint__AEAKAEAH_Z(
        manager, point, alignment, outerEdge);
}

// CBasePane::IsMDITabbed -- retail entry RVA 0xb380 is two instructions:
// `mov 0xf8(%rcx),%eax ; ret`, i.e. `return m_bIsMDITabbed;` (+0xf8).
// Symbol: ?IsMDITabbed@CBasePane@@UEBAHXZ
extern "C" int MS_ABI impl__IsMDITabbed_CBasePane__UEBAHXZ(const CBasePane* pThis) {
    if (pThis == nullptr) return FALSE;
    return pThis->m_bIsMDITabbed;
}

// CBasePane::IsTabbed -- transcribed from retail entry RVA 0xb350, whose whole
// body is a tail jump:
//     return CWnd::FromHandle(::GetParent(m_hWnd))
//                ->IsKindOf(RUNTIME_CLASS(CMFCBaseTabCtrl));
// (0x1802c5300 is USER32!GetParent, 0x289180 is CWnd::FromHandle, 0x233310 is
// CObject::IsKindOf, and the descriptor at 0x2dba98 reads "CMFCBaseTabCtrl".)
// Note retail passes the FromHandle result straight to IsKindOf. IsKindOf tests
// its `this` pointer for NULL but then enters the invalid-argument/assert path;
// it does not return FALSE for a NULL parent. OpenMFC's IsKindOf thunk likewise
// throws on NULL, so this path is not a successful FALSE result.
// Symbol: ?IsTabbed@CBasePane@@UEBAHXZ
extern "C" int MS_ABI impl__IsTabbed_CBasePane__UEBAHXZ(const CBasePane* pThis) {
    if (pThis == nullptr) return FALSE;
    CWnd* pParent = impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(::GetParent(pThis->m_hWnd));
    if (!pParent) return FALSE;
    return impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(
        static_cast<const CObject*>(pParent),
        impl__GetThisClass_CMFCBaseTabCtrl__SAPEAUCRuntimeClass__XZ());
}

// CBasePane::IsVisible -- transcribed from retail entry RVA 0xb390:
//     if (IsTabbed()) {                                  // vtable slot 93
//         HWND hWndTab = NULL;
//         CMFCBaseTabCtrl* pTab = GetParentTabWnd(hWndTab);      // 0xc8d0
//         if (!::IsWindowVisible(pTab->m_hWnd)) return FALSE;
//         int i = pTab->GetTabFromHwnd(hWndTab);         // tab vtable slot 137
//         if (i < 0 || i >= pTab->{tab slot 109}()) return FALSE;   // tab count
//         return pTab->IsTabVisible(i);                  // tab vtable slot 161
//     }
//     if (CDockingManager::m_bRestoringDockState)        // DWORD at RVA 0x3b6f50
//         return GetRecentVisibleState();                // vtable slot 109
//     return (GetStyle() & WS_VISIBLE) != 0;             // 0x2a75a0, bit 28
// Deviations: IsTabbed and GetParentTabWnd are called through this file's own
// thunks (a derived override is lost), GetRecentVisibleState is read directly as
// m_bRecentVisibleState (+0xec -- that is exactly what slot 109's one-instruction
// body at 0x87f0 does for CBasePane), and the tab-count bound is dropped because
// the tab count is an unexported inline; OpenMFC's
// impl__IsTabVisible_CMFCBaseTabCtrl__UEBAHH_Z range-checks the index itself.
// Symbol: ?IsVisible@CBasePane@@UEBAHXZ
extern "C" int MS_ABI impl__IsVisible_CBasePane__UEBAHXZ(const CBasePane* pThis) {
    if (pThis == nullptr) return FALSE;
    if (openmfc::detail::Virtual<93>(impl__IsTabbed_CBasePane__UEBAHXZ)(pThis)) {
        HWND hWndTab = nullptr;
        CWnd* pTab = static_cast<CWnd*>(
            impl__GetParentTabWnd_CBasePane__QEBAPEAVCMFCBaseTabCtrl__AEAPEAUHWND_____Z(pThis, &hWndTab));
        if (pTab == nullptr) return FALSE;
        if (!::IsWindowVisible(pTab->m_hWnd)) return FALSE;
        int iTab = openmfc::detail::Virtual<137>(impl__GetTabFromHwnd_CMFCBaseTabCtrl__UEBAHPEAUHWND_____Z)(
            reinterpret_cast<const CMFCBaseTabCtrl*>(pTab), hWndTab);
        if (iTab < 0) return FALSE;
        return openmfc::detail::Virtual<161>(impl__IsTabVisible_CMFCBaseTabCtrl__UEBAHH_Z)(
            reinterpret_cast<const CMFCBaseTabCtrl*>(pTab), iTab);
    }
    if (impl__m_bRestoringDockState_CDockingManager__2HA) {
        return pThis->m_bRecentVisibleState;
    }
    return (impl__GetStyle_CWnd__QEBAKXZ(static_cast<const CWnd*>(pThis)) & WS_VISIBLE) != 0;
}

// CBasePane::LoadState -- retail entry RVA 0xc410 (mfc140u). It builds the
// BasePanes profile section, substitutes GetDlgCtrlID() for nIndex == -1, opens
// the settings store, reads "IsVisible" into m_bRecentVisibleState (+0xec),
// then sets m_bIsRestoredFromRegistry (+0xf0) and returns TRUE. A failed Open
// returns FALSE; the retail body ignores the Read result.
// Deviation: like CPane::SaveState in CPane.cpp, this retains a static
// CSettingsStoreSP instead of constructing/destroying one per call; Open resets
// the reused store's section. A null store returns FALSE instead of faulting.
// Symbol: ?LoadState@CBasePane@@UEAAHPEB_WHI@Z
extern "C" int MS_ABI impl__LoadState_CBasePane__UEAAHPEB_WHI_Z(
    CBasePane* pThis, const wchar_t* lpszProfileName, int nIndex, unsigned int uiID) {
    if (pThis == nullptr) return FALSE;
    CString strSection;
    BasePaneStateSection(pThis, lpszProfileName, nIndex, uiID, &strSection);
    void* pStore = BasePaneStateStore(TRUE);
    if (pStore == nullptr ||
        !openmfc::detail::Virtual<6>(impl__Open_CSettingsStore__UEAAHPEB_W_Z)(pStore, strSection.GetString())) {
        return FALSE;
    }
    (void)openmfc::detail::Virtual<23>(impl__Read_CSettingsStore__UEAAHPEB_WAEAH_Z)(
        pStore, L"IsVisible", &pThis->m_bRecentVisibleState);
    pThis->m_bIsRestoredFromRegistry = TRUE;
    return TRUE;
}

// CBasePane::MoveWindow -- transcribed from retail entry RVA 0xb580:
//     CRect rectWnd(0,0,0,0);
//     ::GetWindowRect(m_hWnd, &rectWnd);
//     CWnd* pParent = IsFloating()                      // vtable slot 94
//                       ? (CWnd*)GetParentMiniFrame(FALSE)   // vtable slot 140
//                       : m_pDockSite;                       // +0x110
//     if (pParent != NULL) pParent->ScreenToClient(&rectWnd);
//     if (::EqualRect(&rectWnd, &rect)) return hdwp;
// -- with one caveat: retail tests for NULL only on the m_pDockSite branch (at
// 0xb5f6).  The mini-frame result is handed to ScreenToClient unchecked, so
// retail would fault there; the guard below covers both branches instead.
//     if (hdwp != NULL)
//         return ::DeferWindowPos(hdwp, m_hWnd, NULL, rect.left, rect.top,
//                                 rect.Width(), rect.Height(),
//                                 SWP_NOZORDER | SWP_NOACTIVATE);
//     CWnd::MoveWindow(rect.left, rect.top, rect.Width(), rect.Height(), bRepaint);
//     return NULL;
// (0x1802c5370/0x1802c52e8/0x1802c52e0 resolve to USER32 GetWindowRect,
// EqualRect and DeferWindowPos; the literal 0x14 in the DeferWindowPos frame is
// SWP_NOZORDER|SWP_NOACTIVATE.  Slot 94's body at 0x8780 is `!IsDocked()`, so
// IsFloating is spelled that way below.)
// Deviation: IsDocked and GetParentMiniFrame go through this file's own thunks,
// losing dispatch to a derived override.
// Symbol: ?MoveWindow@CBasePane@@UEAAPEAXAEBVCRect@@HPEAX@Z
extern "C" void* MS_ABI impl__MoveWindow_CBasePane__UEAAPEAXAEBVCRect__HPEAX_Z(
    CBasePane* pThis, const RECT* lpRect, int bRepaint, void* hdwp) {
    if (pThis == nullptr || lpRect == nullptr) return hdwp;
    RECT rectWnd = {0, 0, 0, 0};
    ::GetWindowRect(pThis->m_hWnd, &rectWnd);
    CWnd* pParent = nullptr;
    if (!openmfc::detail::Virtual<92>(impl__IsDocked_CBasePane__UEBAHXZ)(pThis)) {
        pParent = static_cast<CWnd*>(
            openmfc::detail::Virtual<140>(impl__GetParentMiniFrame_CBasePane__UEBAPEAVCPaneFrameWnd__H_Z)(pThis, FALSE));
    } else {
        pParent = reinterpret_cast<CWnd*>(pThis->m_pDockSite);
    }
    if (pParent != nullptr) {
        impl__ScreenToClient_CWnd__QEBAXPEAUtagRECT___Z(pParent, &rectWnd);
    }
    if (::EqualRect(&rectWnd, lpRect)) return hdwp;
    const int cx = lpRect->right - lpRect->left;
    const int cy = lpRect->bottom - lpRect->top;
    if (hdwp != nullptr) {
        return ::DeferWindowPos(static_cast<HDWP>(hdwp), pThis->m_hWnd, nullptr,
                                lpRect->left, lpRect->top, cx, cy,
                                SWP_NOZORDER | SWP_NOACTIVATE);
    }
    impl__MoveWindow_CWnd__QEAAXHHHHH_Z(static_cast<CWnd*>(pThis), lpRect->left,
                                        lpRect->top, cx, cy, bRepaint);
    return nullptr;
}

// mfc140u RVA 0x3a60 returns TRUE without inspecting the DC.
// Symbol: ?OnEraseBkgnd@CBasePane@@IEAAHPEAVCDC@@@Z
extern "C" int MS_ABI impl__OnEraseBkgnd_CBasePane__IEAAHPEAVCDC___Z(CBasePane* pThis, CDC* pDC) {
    (void)pThis;
    (void)pDC;
    return TRUE;
}

// CBasePane::OnGetObject -- transcribed from retail entry RVA 0xcdb0:
//     if (afxGlobalData not yet initialised) AFX_GLOBAL_DATA::Initialize();
//     if (<accessibility-support flag inside afxGlobalData, at RVA 0x3ba5f8> &&
//         IsAccessibilityCompatible())               // vtable slot 152
//         return CWnd::OnGetObject(wParam, lParam);  // 0x28da30
//     return 0;
// (0x3ba380 is ?afxGlobalData@@3UAFX_GLOBAL_DATA@@A and 0x6a5c0 is
// AFX_GLOBAL_DATA::Initialize; the tested DWORD at 0x3ba5f8 sits inside that
// structure, 0x278 bytes in.)
// Deviations: OpenMFC has no AFX_GLOBAL_DATA lazy-initialisation entry point and
// does not model that flag, so both are treated as "already initialised" and
// "accessibility available".  IsAccessibilityCompatible IS dispatched virtually
// here -- OpenMFC declares it on CBasePane (include/openmfc/afxmfc.h:375) and it
// is defined in this file -- so a derived override is honoured.
// Symbol: ?OnGetObject@CBasePane@@IEAA_J_K_J@Z
extern "C" __int64 MS_ABI impl__OnGetObject_CBasePane__IEAA_J_K_J_Z(
    CBasePane* pThis, unsigned __int64 wParam, __int64 lParam) {
    if (pThis == nullptr) return 0;
    if (!pThis->IsAccessibilityCompatible()) return 0;
    return impl__OnGetObject_CWnd__IEAA_J_K_J_Z(static_cast<CWnd*>(pThis), wParam, lParam);
}

// CBasePane::OnHelpHitTest -- transcribed from retail entry RVA 0xca30.  wParam
// is ignored; the body is
//     CPoint pt((short)LOWORD(lParam), (short)HIWORD(lParam));
//     LRESULT hit = OnToolHitTest(pt, NULL);       // vtable slot 31 == CWnd's
//     if (hit != -1) return hit + 0x10000;         // HID_BASE_COMMAND
//     UINT id = ::GetDlgCtrlID(m_hWnd);
//     return id != 0 ? id + 0x50000 : 0;           // HID_BASE_CONTROL
// (`neg %rax ; sbb %rax,%rax ; and %rcx,%rax` at 0xca86 is the final ternary;
// 0x1802c52d0 resolves to USER32!GetDlgCtrlID.)
// Symbol: ?OnHelpHitTest@CBasePane@@IEAA_J_K_J@Z
extern "C" __int64 MS_ABI impl__OnHelpHitTest_CBasePane__IEAA_J_K_J_Z(
    CBasePane* pThis, unsigned __int64 wParam, __int64 lParam) {
    (void)wParam;
    if (pThis == nullptr) return 0;
    CPoint point(static_cast<short>(LOWORD(lParam)), static_cast<short>(HIWORD(lParam)));
    LONGLONG hit = openmfc::detail::Virtual<31>(impl__OnToolHitTest_CWnd__UEBA_JVCPoint__PEAUtagTOOLINFOW___Z)(
        static_cast<const CWnd*>(pThis), point, nullptr);
    if (hit != -1) return static_cast<__int64>(hit) + 0x10000;
    unsigned long nID = static_cast<unsigned long>(
        impl__GetDlgCtrlID_CWnd__QEBAHXZ(static_cast<const CWnd*>(pThis)));
    return nID != 0 ? static_cast<__int64>(nID) + 0x50000 : 0;
}

// CBasePane::OnIdleUpdateCmdUI -- transcribed from retail entry RVA 0xc270:
//     if (!(GetStyle() & WS_VISIBLE)) return 0;                  // bit 28
//     if (m_pParentDockBar != NULL &&                            // +0x128
//         !(m_pParentDockBar->GetStyle() & WS_VISIBLE)) return 0;
//     CWnd* pOwner = CWnd::FromHandle(m_hWndOwner != NULL ? m_hWndOwner
//                                                         : ::GetParent(m_hWnd));
//     CWnd* pTarget = (pOwner != NULL && pOwner->{CWnd vtable slot 86}())
//                       ? pOwner : AFXGetParentFrame(this);      // 0x6bb10
//     if (pTarget == NULL) return 0;
//     OnUpdateCmdUI((CFrameWnd*)pTarget, (BOOL)wParam);          // vtable slot 147
//     return 0;
// Slot 86 is a CWnd virtual whose CWnd body is the shared `xor %eax,%eax ; ret`
// at 0x7260; the "owner is itself a frame" role matches CWnd::IsFrameWnd.  That
// identification is by role and by the FALSE-returning CWnd body, not by a name
// read out of the map, and nothing below calls it -- see the deviation note.
// (+0xa0 is CWnd::m_hWndOwner: CControlBar::SetOwner, RVA 0x1d93a0, stores the
// owner HWND to that offset at 0x1d93ef.)
// Deviation: only the two visibility guards are reproduced.  OpenMFC's CBasePane
// has no vtable slot 147, and slot 147 for a plain CBasePane is the empty `ret`
// at 0x2820, so the target lookup would have nothing to hand the result to; both
// it and the OnUpdateCmdUI call are therefore omitted, which loses the update
// pass for a derived pane that overrides OnUpdateCmdUI.  (For the record the
// lookup itself is: CWnd::FromHandle(m_hWndOwner ? m_hWndOwner
// : ::GetParent(m_hWnd)), then that window if its slot 86 -- the CWnd virtual
// whose CWnd body is the FALSE-returning 0x7260, i.e. the "is this a frame"
// test -- says yes, else AFXGetParentFrame(this).)
// Symbol: ?OnIdleUpdateCmdUI@CBasePane@@IEAA_J_K_J@Z
extern "C" __int64 MS_ABI impl__OnIdleUpdateCmdUI_CBasePane__IEAA_J_K_J_Z(
    CBasePane* pThis, unsigned __int64 wParam, __int64) {
    if (pThis == nullptr) return 0;
    if ((impl__GetStyle_CWnd__QEBAKXZ(static_cast<const CWnd*>(pThis)) & WS_VISIBLE) == 0) {
        return 0;
    }
    CWnd* pParentDockBar = reinterpret_cast<CWnd*>(pThis->m_pParentDockBar);
    if (pParentDockBar != nullptr &&
        (impl__GetStyle_CWnd__QEBAKXZ(pParentDockBar) & WS_VISIBLE) == 0) {
        return 0;
    }
    // The frame decides about the commands of the pane.
    auto* target = static_cast<CWnd*>(CWnd::FromHandlePermanent(pThis->m_hWndOwner ? pThis->m_hWndOwner : ::GetParent(pThis->m_hWnd)));
    if (!target || !target->IsFrameWnd()) target = impl__GetParentFrame_CWnd__QEBAPEAVCFrameWnd__XZ(pThis);
    if (target) pThis->OnUpdateCmdUI(static_cast<CFrameWnd*>(target), wParam != 0);
    return 0;
}

// CBasePane::OnPaint -- transcribed from retail entry RVA 0xb4d0:
//     if (CBasePane::m_bMultiThreaded)                 // DWORD at RVA 0x3b6f00
//         ::EnterCriticalSection(&CBasePane::m_CriticalSection);   // 0x3aabd0
//     CPaintDC dc(this);                               // 0x2a1c60
//     if (GetStyle() & WS_VISIBLE) DoPaint(&dc);       // vtable slot 155
//     if (CBasePane::m_bMultiThreaded)
//         ::LeaveCriticalSection(&CBasePane::m_CriticalSection);
//     // ~CPaintDC runs last, AFTER the LeaveCriticalSection (0x2a1d10)
// Deviations: OpenMFC does not model CBasePane::m_CriticalSection (the static
// CCriticalSection declared in the shipping afxbasepane.h), so the two guarded
// critical-section calls are omitted; m_bMultiThreaded defaults to FALSE, which
// is the path where retail omits them too.  DoPaint is called through this
// file's own thunk (implemented above), losing derived dispatch.
// Symbol: ?OnPaint@CBasePane@@IEAAXXZ
extern "C" void MS_ABI impl__OnPaint_CBasePane__IEAAXXZ(CBasePane* pThis) {
    if (pThis == nullptr) return;
    alignas(void*) unsigned char dcStorage[sizeof(CPaintDC)] = {};
    CPaintDC* pDC = reinterpret_cast<CPaintDC*>(dcStorage);
    impl___0CPaintDC__QEAA_PEAVCWnd___Z(pDC, static_cast<CWnd*>(pThis));
    if ((impl__GetStyle_CWnd__QEBAKXZ(static_cast<const CWnd*>(pThis)) & WS_VISIBLE) != 0) {
        pThis->DoPaint(static_cast<CDC*>(pDC));
    }
    impl___1CPaintDC__UEAA_XZ(pDC);
}

// CBasePane::OnPaneContextMenu -- transcribed from retail entry RVA 0xcf50:
//     LRESULT lr = ::SendMessage(pParentFrame->m_hWnd, AFX_WM_TOOLBARMENU,
//                                (WPARAM)(this != NULL ? m_hWnd : NULL),
//                                MAKELPARAM(point.x, point.y));
//     if (lr == 0) return;                              // note: work happens when != 0
//     CFrameWnd* pFrame = GetParentFrame();             // 0x28c680
//     CDockingManager* p = afxGlobalUtils.GetDockingManager(pFrame);   // 0x6ccc0
//     if (p != NULL) p->OnPaneContextMenu(point);       // 0x4e720
// (0x1802c5378 is USER32!SendMessageA in this ANSI image, i.e. SendMessageW in
// mfc140u -- ::SendMessage below picks the right one under UNICODE.  The message
// id at RVA 0x3bb21c is ?AFX_WM_TOOLBARMENU@@3IA.)
// Symbol: ?OnPaneContextMenu@CBasePane@@UEAAXPEAVCWnd@@VCPoint@@@Z
extern "C" void MS_ABI impl__OnPaneContextMenu_CBasePane__UEAAXPEAVCWnd__VCPoint___Z(
    CBasePane* pThis, CWnd* pParentFrame, long long point) {
    if (pParentFrame == nullptr) return;
    const int ptx = static_cast<int>(static_cast<long>(point & 0xFFFFFFFFll));
    const int pty = static_cast<int>(static_cast<long>((point >> 32) & 0xFFFFFFFFll));
    LRESULT lr = ::SendMessage(
        pParentFrame->m_hWnd, impl__AFX_WM_TOOLBARMENU__3IA,
        reinterpret_cast<WPARAM>(pThis != nullptr ? pThis->m_hWnd : nullptr),
        static_cast<LPARAM>(MAKELONG(static_cast<unsigned short>(ptx),
                                     static_cast<unsigned short>(pty))));
    if (lr == 0) return;
    if (pThis == nullptr) return;
    CFrameWnd* pFrame = impl__GetParentFrame_CWnd__QEBAPEAVCFrameWnd__XZ(
        static_cast<const CWnd*>(pThis));
    CDockingManager* pManager = impl__GetDockingManager_CGlobalUtils__QEAAPEAVCDockingManager__PEAVCWnd___Z(
        reinterpret_cast<CGlobalUtils*>(impl__afxGlobalUtils__3VCGlobalUtils__A),
        static_cast<CWnd*>(pFrame));
    if (pManager == nullptr) return;
    impl__OnPaneContextMenu_CDockingManager__QEAAXVCPoint___Z(pManager, CPoint(ptx, pty));
}

// CBasePane::OnPrintClient -- transcribed from retail entry RVA 0xd6f0:
//     if (nFlags & PRF_ERASEBKGND)                        // 0x8
//         ::SendMessage(m_hWnd, WM_ERASEBKGND,
//                       (WPARAM)(pDC != NULL ? pDC->m_hDC : NULL), 0);
//     if (nFlags & PRF_CLIENT)                            // 0x4
//         DoPaint(pDC);                                   // vtable slot 155
//     return 0;
// (`lea 0x14(%r9),%edx` with %r9 == 0 materialises WM_ERASEBKGND; the wParam is
// read from pDC+0x8, the CDC::m_hDC member.  0x1802c5378 is USER32!SendMessageA
// in this ANSI image, so ::SendMessage is correct for mfc140u.)
// Deviation: DoPaint goes through this file's own thunk, losing derived dispatch.
// Symbol: ?OnPrintClient@CBasePane@@IEAA_JPEAVCDC@@I@Z
extern "C" __int64 MS_ABI impl__OnPrintClient_CBasePane__IEAA_JPEAVCDC__I_Z(
    CBasePane* pThis, CDC* pDC, unsigned int nFlags) {
    if (pThis == nullptr) return 0;
    if ((nFlags & 0x8u) != 0) {
        ::SendMessage(pThis->m_hWnd, WM_ERASEBKGND,
                      reinterpret_cast<WPARAM>(pDC != nullptr ? pDC->GetSafeHdc() : nullptr), 0);
    }
    if ((nFlags & 0x4u) != 0) {
        openmfc::detail::Virtual<155>(impl__DoPaint_CBasePane__MEAAXPEAVCDC___Z)(pThis, pDC);
    }
    return 0;
}

// mfc140u RVA 0x3a60 returns TRUE for every child ID.
// Symbol: ?OnSetAccData@CBasePane@@UEAAHJ@Z
extern "C" int MS_ABI impl__OnSetAccData_CBasePane__UEAAHJ_Z(CBasePane* pThis, long lVal) {
    (void)pThis;
    (void)lVal;
    return TRUE;
}

// CBasePane::OnSetIcon -- transcribed from the ANSI twin's entry RVA 0xcce0
// (mfc140; the Unicode map does not resolve this symbol). It saves
// CWnd::Default(), then, if this pane is tabbed and its tab index is in range,
// sends WM_GETICON to the pane HWND and forwards the returned icon value to
// CMFCBaseTabCtrl::SetTabIcon. nType and hIcon are not read by retail. The
// SendMessageA IAT slot 0x1802c5378 was resolved in mfc140; ::SendMessage here
// selects its Unicode counterpart.
// Deviation: OpenMFC's SetTabIcon thunk range-checks but does not model the
// per-tab icon storage, so this preserves the dispatch but not the icon update.
// Symbol: ?OnSetIcon@CBasePane@@IEAAPEAUHICON__@@HPEAU2@@Z
extern "C" HICON MS_ABI impl__OnSetIcon_CBasePane__IEAAPEAUHICON____HPEAU2__Z(
    CBasePane* pThis, int nType, HICON hIcon) {
    (void)nType;
    (void)hIcon;
    if (pThis == nullptr) return nullptr;

    HICON hPrevious = reinterpret_cast<HICON>(
        impl__Default_CWnd__IEAA_JXZ(static_cast<CWnd*>(pThis)));
    if (!openmfc::detail::Virtual<93>(impl__IsTabbed_CBasePane__UEBAHXZ)(pThis)) return hPrevious;

    HWND hWndTab = nullptr;
    CMFCBaseTabCtrl* pTab = static_cast<CMFCBaseTabCtrl*>(
        impl__GetParentTabWnd_CBasePane__QEBAPEAVCMFCBaseTabCtrl__AEAPEAUHWND_____Z(
            pThis, &hWndTab));
    if (pTab == nullptr) return hPrevious;
    const int iTab = openmfc::detail::Virtual<137>(impl__GetTabFromHwnd_CMFCBaseTabCtrl__UEBAHPEAUHWND_____Z)(
        pTab, hWndTab);
    if (iTab < 0) return hPrevious;

    const HICON hTabIcon = reinterpret_cast<HICON>(
        ::SendMessage(pThis->m_hWnd, WM_GETICON, 0, 0));
    (void)openmfc::detail::Virtual<116>(impl__SetTabIcon_CMFCBaseTabCtrl__UEAAHHI_Z)(
        pTab, iTab, static_cast<unsigned int>(reinterpret_cast<UINT_PTR>(hTabIcon)));
    return hPrevious;
}

// CBasePane::OnSettingChange -- transcribed from the ANSI twin's entry RVA
// 0xcf10 (mfc140; the Unicode map does not resolve this symbol): call the CWnd
// handler, initialize AFX_GLOBAL_DATA if its first DWORD is zero, set that
// initialized flag, then call AFX_GLOBAL_DATA::OnSettingChange. The existing
// OpenMFC thunks provide the two global-data operations.
// Symbol: ?OnSettingChange@CBasePane@@IEAAXIPEB_W@Z
extern "C" void MS_ABI impl__OnSettingChange_CBasePane__IEAAXIPEB_W_Z(
    CBasePane* pThis, unsigned int nFlags, const wchar_t* lpszSection) {
    if (pThis == nullptr) return;
    impl__OnSettingChange_CWnd__IEAAXIPEB_W_Z(
        static_cast<CWnd*>(pThis), nFlags, lpszSection);

    int bInitialized = 0;
    std::memcpy(&bInitialized, impl__afxGlobalData__3UAFX_GLOBAL_DATA__A,
                sizeof(bInitialized));
    if (bInitialized == 0) {
        impl__Initialize_AFX_GLOBAL_DATA__QEAAXXZ(
            impl__afxGlobalData__3UAFX_GLOBAL_DATA__A);
        bInitialized = TRUE;
        std::memcpy(impl__afxGlobalData__3UAFX_GLOBAL_DATA__A,
                    &bInitialized, sizeof(bInitialized));
    }
    impl__OnSettingChange_AFX_GLOBAL_DATA__QEAAXXZ(
        impl__afxGlobalData__3UAFX_GLOBAL_DATA__A);
}

// CBasePane::OnSize -- transcribed from the ANSI twin's entry RVA 0xc320
// (mfc140; the Unicode map does not resolve this symbol): call CWnd::Default(),
// then invoke m_pDockBarRow (+0x130) vtable slot +0xb8 with this pane. That slot
// is CDockingPanesRow::OnResizePane, whose verified retail body is an empty ret
// (CDockingPanesRow.cpp); OpenMFC has the corresponding thunk.
// Symbol: ?OnSize@CBasePane@@IEAAXIHH@Z
extern "C" void MS_ABI impl__OnSize_CBasePane__IEAAXIHH_Z(
    CBasePane* pThis, unsigned int nType, int cx, int cy) {
    (void)nType;
    (void)cx;
    (void)cy;
    if (pThis == nullptr) return;
    (void)impl__Default_CWnd__IEAA_JXZ(static_cast<CWnd*>(pThis));
    if (pThis->m_pDockBarRow != nullptr) {
        openmfc::detail::Virtual<23>(impl__OnResizePane_CDockingPanesRow__UEAAXPEAVCBasePane___Z)(
            pThis->m_pDockBarRow, pThis);
    }
}

// Symbol: ?PaneFromPoint@CBasePane@@QEBAPEAV1@VCPoint@@H_NPEAUCRuntimeClass@@@Z
extern "C" CBasePane* MS_ABI impl__PaneFromPoint_CBasePane__QEBAPEAV1_VCPoint__H_NPEAUCRuntimeClass___Z(
    const CBasePane* pane, long long packedPoint, int sensitivity, bool exact, CRuntimeClass* filter) {
    if (!pane) return nullptr;
    CGlobalUtils utils;
    auto* manager = utils.GetDockingManager(
        static_cast<CWnd*>(openmfc::detail::Virtual<105>(impl__GetDockSiteFrameWnd_CBasePane__UEBAPEAVCWnd__XZ)(pane)));
    if (!manager) manager = utils.GetDockingManager(pane->GetParentFrame());
    CPoint point;
    std::memcpy(&point, &packedPoint, sizeof(point));
    return openmfc::detail::Virtual<6>(impl__PaneFromPoint_CDockingManager__UEBAPEAVCBasePane__VCPoint__H_NPEAUCRuntimeClass__HPEBV2__Z)(
        manager, point, sensitivity, exact, filter, FALSE, nullptr);
}

// CBasePane::PreTranslateMessage -- transcribed from retail mfc140u entry RVA 0xcb30:
//     if (m_hWnd == NULL) AfxThrowInvalidArgException();             // ENSURE
//     if (CWnd::PreTranslateMessage(pMsg)) return TRUE;               // 0x28bc00
//     CWnd* pOwner = CWnd::FromHandle(m_hWndOwner /*+0xa0*/ != NULL
//                                     ? m_hWndOwner : ::GetParent(m_hWnd));
//     CFrameWnd* pTop = GetTopLevelFrame();                           // 0x28e490
//     if (pTop != NULL && pTop->m_bHelpMode /*+0x104*/) return FALSE;
//     while (pOwner != NULL) {
//         if (pOwner->PreTranslateMessage(pMsg)) return TRUE;         // CWnd vslot 69
//         if (!::IsWindow(pOwner->m_hWnd)) break;
//         pOwner = pOwner->GetParentFrame();                          // 0x28e200
//     }
//     if ((pMsg->message >= WM_KEYFIRST && pMsg->message <= WM_KEYFIRST + 9) ||
//         (pMsg->message >= WM_MOUSEFIRST && pMsg->message <= WM_MOUSEFIRST + 9))
//         return IsDialogMessage(pMsg);                               // 0x2a9630
//     return FALSE;
// (GetParent / IsWindow resolved through the import table.)
// Symbol: ?PreTranslateMessage@CBasePane@@UEAAHPEAUtagMSG@@@Z
extern "C" int MS_ABI impl__PreTranslateMessage_CBasePane__UEAAHPEAUtagMSG___Z(
    CBasePane* pThis, MSG* pMsg) {
    if (pThis == nullptr || pThis->m_hWnd == nullptr) {
        impl__AfxThrowInvalidArgException__YAXXZ();
        return FALSE;
    }
    if (impl__PreTranslateMessage_CWnd__UEAAHPEAUtagMSG___Z(pThis, pMsg)) return TRUE;
    HWND hOwner = pThis->m_hWndOwner;
    if (hOwner == nullptr) hOwner = ::GetParent(pThis->m_hWnd);
    CWnd* pOwner = impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(hOwner);
    const CFrameWnd* pTop = impl__GetTopLevelFrame_CWnd__QEBAPEAVCFrameWnd__XZ(pThis);
    if (pTop != nullptr && pTop->m_retailMiddle.m_bHelpMode) return FALSE;
    while (pOwner != nullptr) {
        if (pOwner->PreTranslateMessage(pMsg)) return TRUE;   // CWnd vslot 69
        if (!::IsWindow(pOwner->m_hWnd)) break;
        pOwner = impl__GetParentFrame_CWnd__QEBAPEAVCFrameWnd__XZ(pOwner);
    }
    const UINT message = pMsg->message;
    if ((message >= WM_KEYFIRST && message <= WM_KEYFIRST + 9) ||
        (message >= WM_MOUSEFIRST && message <= WM_MOUSEFIRST + 9)) {
        return impl__IsDialogMessageW_CWnd__QEAAHPEAUtagMSG___Z(pThis, pMsg);
    }
    return FALSE;
}

// CBasePane::RemovePaneFromDockManager -- transcribed from retail mfc140u entry RVA 0xb820:
//     CWnd* pFrame = GetDockSiteFrameWnd();                         // vslot 105
//     if (pFrame == NULL || afxGlobalUtils.m_bDialogApp) return;
//     CFrameWndEx +0x380 / CMDIFrameWndEx +0x228 / COleIPFrameWndEx,
//     COleDocIPFrameWndEx +0x428 / CMDIChildWndEx +0x3a8:
//         mgr->RemovePaneFromDockManager(pBar, bDestroy, bAdjustLayout,
//                                        bAutoHide, pBarReplacement);
//     COleCntrFrameWndEx: ((COleCntrFrameWndEx*)pFrame)->RemovePaneFromDockManager(
//                                        pBar, bDestroy, bAdjustLayout, bAutoHide, pBarReplacement);
// The embedded managers are the ones DockingManagerForFrame resolves.
// Symbol: ?RemovePaneFromDockManager@CBasePane@@QEAAXPEAV1@HHH0@Z
extern "C" void MS_ABI impl__RemovePaneFromDockManager_CBasePane__QEAAXPEAV1_HHH0_Z(
    CBasePane* pThis, CBasePane* pBar, int bDestroy, int bAdjustLayout,
    int bAutoHide, CBasePane* pBarReplacement) {
    if (pThis == nullptr) return;
    CWnd* pFrame = static_cast<CWnd*>(openmfc::detail::Virtual<105>(impl__GetDockSiteFrameWnd_CBasePane__UEBAPEAVCWnd__XZ)(pThis));
    if (pFrame == nullptr) return;
    BOOL bDialogApp = FALSE;
    std::memcpy(&bDialogApp, impl__afxGlobalUtils__3VCGlobalUtils__A + 8, sizeof(bDialogApp));
    if (bDialogApp) return;
    auto isKind = [pFrame](CRuntimeClass* pClass) {
        return impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(pFrame, pClass) != 0;
    };
    if (!isKind(impl__GetThisClass_CFrameWndEx__SAPEAUCRuntimeClass__XZ()) &&
        !isKind(impl__GetThisClass_CMDIFrameWndEx__SAPEAUCRuntimeClass__XZ()) &&
        !isKind(impl__GetThisClass_COleIPFrameWndEx__SAPEAUCRuntimeClass__XZ()) &&
        !isKind(impl__GetThisClass_COleDocIPFrameWndEx__SAPEAUCRuntimeClass__XZ()) &&
        !isKind(impl__GetThisClass_CMDIChildWndEx__SAPEAUCRuntimeClass__XZ())) {
        if (isKind(impl__GetThisClass_COleCntrFrameWndEx__SAPEAUCRuntimeClass__XZ())) {
            impl__RemovePaneFromDockManager_COleCntrFrameWndEx__QEAAXPEAVCBasePane__HHH0_Z(
                pFrame, pBar, bDestroy, bAdjustLayout, bAutoHide, pBarReplacement);
        }
        return;
    }
    CDockingManager* pManager = openmfc::detail::mfccore::DockingManagerForFrame(pFrame);
    if (pManager == nullptr) return;
    impl__RemovePaneFromDockManager_CDockingManager__QEAAXPEAVCBasePane__HHH0_Z(
        pManager, pBar, bDestroy, bAdjustLayout, bAutoHide, pBarReplacement);
}

// CBasePane::SaveState -- the symbol has no mapped RVA, but CBasePane vtable
// slot 142 points at retail entry RVA 0xc580 (mfc140u). It builds the same
// BasePanes section as LoadState; when CreateKey succeeds it stores the result
// of vtable slot 97 (IsVisible) under "IsVisible". The body returns TRUE even
// when the store operation fails. OpenMFC calls the base IsVisible thunk, so a
// derived override is not dispatched.
// Deviation: use the same persistent-store strategy as CPane::SaveState; Open("")
// resets the path before CreateKey appends the pane section. A null store is
// treated as a failed optional write, while preserving retail's TRUE result.
// Symbol: ?SaveState@CBasePane@@UEAAHPEB_WHI@Z
extern "C" int MS_ABI impl__SaveState_CBasePane__UEAAHPEB_WHI_Z(
    CBasePane* pThis, const wchar_t* lpszProfileName, int nIndex, unsigned int uiID) {
    if (pThis == nullptr) return FALSE;
    CString strSection;
    BasePaneStateSection(pThis, lpszProfileName, nIndex, uiID, &strSection);
    void* pStore = BasePaneStateStore(FALSE);
    if (pStore != nullptr &&
        openmfc::detail::Virtual<6>(impl__Open_CSettingsStore__UEAAHPEB_W_Z)(pStore, L"") &&
        openmfc::detail::Virtual<5>(impl__CreateKey_CSettingsStore__UEAAHPEB_W_Z)(pStore, strSection.GetString())) {
        (void)openmfc::detail::Virtual<16>(impl__Write_CSettingsStore__UEAAHPEB_WH_Z)(
            pStore, L"IsVisible", openmfc::detail::Virtual<97>(impl__IsVisible_CBasePane__UEBAHXZ)(pThis));
    }
    return TRUE;
}

// CBasePane::Serialize -- transcribed from retail entry RVA 0xc2e0 (mfc140u).
// Retail loads two DWORDs: OR the first into m_dwStyle, then assign the second
// to m_bRecentVisibleState. When storing, it writes m_dwStyle & CBRS_ALIGN_ANY,
// then the result of virtual slot 97 (IsVisible). The retail body accesses
// CArchive's private buffer at +0x20/+0x38/+0x40, but that does not prevent an
// equivalent implementation through OpenMFC's own IsLoading/Read/Write API;
// those methods operate on the local CArchive layout. Short reads are converted
// to the same end-of-file archive exception. Deviation: IsVisible uses this
// file's base thunk, so a derived override is not dispatched.
// Symbol: ?Serialize@CBasePane@@UEAAXAEAVCArchive@@@Z
extern "C" void MS_ABI impl__Serialize_CBasePane__UEAAXAEAVCArchive___Z(
    CBasePane* pThis, CArchive& archive) {
    if (pThis == nullptr) return;
    if (archive.IsLoading()) {
        DWORD dwAlignment = 0;
        if (impl__Read_CArchive__QEAAIPEAXI_Z(
                &archive, &dwAlignment, sizeof(dwAlignment)) != sizeof(dwAlignment)) {
            impl__AfxThrowArchiveException__YAXHPEB_W_Z(3 /* endOfFile */, nullptr);
        }
        pThis->m_dwStyle |= dwAlignment;

        BOOL bRecentVisible = FALSE;
        if (impl__Read_CArchive__QEAAIPEAXI_Z(
                &archive, &bRecentVisible, sizeof(bRecentVisible)) != sizeof(bRecentVisible)) {
            impl__AfxThrowArchiveException__YAXHPEB_W_Z(3 /* endOfFile */, nullptr);
        }
        pThis->m_bRecentVisibleState = bRecentVisible;
    } else {
        const DWORD dwAlignment = pThis->m_dwStyle & 0xF000UL;
        impl__Write_CArchive__QEAAXPEBXI_Z(
            &archive, &dwAlignment, sizeof(dwAlignment));
        const BOOL bVisible = openmfc::detail::Virtual<97>(impl__IsVisible_CBasePane__UEBAHXZ)(pThis);
        impl__Write_CArchive__QEAAXPEBXI_Z(
            &archive, &bVisible, sizeof(bVisible));
    }
}

// CBasePane::WindowProc -- transcribed from retail mfc140u entry RVA 0xca20:
//     switch (message) {
//     case WM_DRAWITEM: case WM_MEASUREITEM: case WM_DELETEITEM:
//     case WM_VKEYTOITEM: case WM_CHARTOITEM: case WM_COMPAREITEM:
//     case WM_NOTIFY: case WM_COMMAND: {
//         LRESULT lResult;
//         if (OnWndMsg(message, wParam, lParam, &lResult)) return lResult;   // CWnd vslot 72
//         lResult = ::SendMessage(CWnd::FromHandle(m_hWndOwner /*+0xa0*/ != NULL
//                       ? m_hWndOwner : ::GetParent(m_hWnd))->m_hWnd, message, wParam, lParam);
//         if (message != WM_NOTIFY) return lResult;
//         NMHDR* p = (NMHDR*)lParam;
//         if (p->code == TTN_GETDISPINFOA) {                 // -520
//             if (((NMTTDISPINFOA*)p)->hinst /*+0x70*/ != NULL) return lResult;
//             if (lpszText /*+0x18*/ != NULL && *lpszText != 0) return lResult;
//         } else if (p->code == TTN_GETDISPINFOW) {          // -530
//             if (((NMTTDISPINFOW*)p)->hinst /*+0xc0*/ != NULL) return lResult;
//             if (lpszText != NULL && *lpszText != 0) return lResult;
//         } else return lResult;
//     }   }
//     return CWnd::WindowProc(message, wParam, lParam);       // 0x28d140
// OnWndMsg is dispatched through slot 72 of the object's own vtable, as
// core/window/CWndMessageDispatch.cpp does for CWnd::WindowProc.
// Symbol: ?WindowProc@CBasePane@@MEAA_JI_K_J@Z
extern "C" __int64 MS_ABI impl__WindowProc_CBasePane__MEAA_JI_K_J_Z(
    CBasePane* pThis, unsigned int message, unsigned __int64 wParam, __int64 lParam) {
    switch (message) {
    case WM_DRAWITEM:
    case WM_MEASUREITEM:
    case WM_DELETEITEM:
    case WM_VKEYTOITEM:
    case WM_CHARTOITEM:
    case WM_COMPAREITEM:
    case WM_NOTIFY:
    case WM_COMMAND: {
        LRESULT lResult = 0;
        using OnWndMsgFn = BOOL (MS_ABI*)(void*, UINT, WPARAM, LPARAM, LRESULT*);
        OnWndMsgFn pfnOnWndMsg = reinterpret_cast<OnWndMsgFn>((*reinterpret_cast<void***>(pThis))[72]);
        if (pfnOnWndMsg(pThis, message, wParam, lParam, &lResult)) return lResult;
        HWND hOwner = pThis->m_hWndOwner;
        if (hOwner == nullptr) hOwner = ::GetParent(pThis->m_hWnd);
        CWnd* pOwner = impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(hOwner);
        lResult = ::SendMessageW(pOwner->m_hWnd, message, wParam, lParam);
        if (message != WM_NOTIFY) return lResult;
        const NMHDR* pHdr = reinterpret_cast<const NMHDR*>(lParam);
        if (pHdr->code == TTN_GETDISPINFOA) {
            const auto* pInfo = reinterpret_cast<const NMTTDISPINFOA*>(pHdr);
            if (pInfo->hinst != nullptr) return lResult;
            if (pInfo->lpszText != nullptr && *pInfo->lpszText != 0) return lResult;
        } else if (pHdr->code == TTN_GETDISPINFOW) {
            const auto* pInfo = reinterpret_cast<const NMTTDISPINFOW*>(pHdr);
            if (pInfo->hinst != nullptr) return lResult;
            if (pInfo->lpszText != nullptr && *pInfo->lpszText != 0) return lResult;
        } else {
            return lResult;
        }
        break;
    }
    default:
        break;
    }
    return impl__WindowProc_CWnd__MEAA_JI_K_J_Z(pThis, message, wParam, lParam);
}
