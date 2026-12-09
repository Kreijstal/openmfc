// CMFCRibbonKeyTip — OpenMFC implementation.
// Sources: manual_small_stub_implementations.cpp

#include "detail/ManualSmallStubImplementationsSupport.h"

namespace {
// CMFCRibbonKeyTip is not declared in include/openmfc. Retail's constructor
// stores pElement/rectScreen/bIsMenu at +0xe8/+0xf0/+0x100 (mfc140u RVA
// 0x10e010); the CWnd base size is pinned in afxwin.h.
struct RibbonKeyTipLayout {
    alignas(8) unsigned char wnd[sizeof(CWnd)];
    void* pElement;
    RECT rectScreen;
    BOOL bIsMenu;
};
static_assert(sizeof(CWnd) == 0xe8, "CWnd base ends at CMFCRibbonKeyTip +0xe8");
static_assert(offsetof(RibbonKeyTipLayout, pElement) == 0xe8,
              "CMFCRibbonKeyTip::m_pElement at +0xe8 (mfc140u RVA 0x10e010)");
static_assert(offsetof(RibbonKeyTipLayout, rectScreen) == 0xf0,
              "CMFCRibbonKeyTip::m_rectScreen at +0xf0 (mfc140u RVA 0x10e010)");
static_assert(offsetof(RibbonKeyTipLayout, bIsMenu) == 0x100,
              "CMFCRibbonKeyTip::m_bIsMenu at +0x100 (mfc140u RVA 0x10e010)");
static_assert(sizeof(RibbonKeyTipLayout) == 0x108,
              "CMFCRibbonKeyTip fields extend through +0x104 (mfc140u RVA 0x10e010)");
static_assert(sizeof(CString) == 8, "retail CString is one data pointer");
}

extern "C" void* MS_ABI impl___0CWnd__QEAA_XZ(void* pThis);
extern "C" void MS_ABI impl___1CWnd__UEAA_XZ(CWnd* pThis);
extern "C" int MS_ABI impl__ShowWindow_CWnd__QEAAHH_Z(CWnd* pThis, int nCmdShow);
extern "C" void MS_ABI impl__OnDestroy_CWnd__IEAAXXZ(CWnd* pThis);
extern "C" void MS_ABI impl__UpdateMenuShadow_CMFCRibbonKeyTip__IEAAXXZ(void* pThis);
extern "C" void* impl__m_pActivePopupMenu_CMFCPopupMenu__1PEAV1_EA;
extern "C" CWnd* MS_ABI impl__FromHandlePermanent_CWnd__SAPEAV1_PEAUHWND_____Z(HWND hWnd);
extern "C" void MS_ABI impl__UpdateAllShadows_CMFCPopupMenu__SAXPEAUtagRECT___Z(RECT* pRectExclude);

// Symbol: ??0CMFCRibbonKeyTip@@QEAA@PEAVCMFCRibbonBaseElement@@H@Z
extern "C" void* MS_ABI impl___0CMFCRibbonKeyTip__QEAA_PEAVCMFCRibbonBaseElement__H_Z(
    void* pThis, void* element, int flags) {
    // Retail RVA 0x10e010 (mfc140u) constructs the CWnd base, installs the
    // derived vfptr, zeroes m_rectScreen, stores the element/flag, then calls
    // SetRectEmpty on that rectangle. The derived vfptr is unavailable here;
    // keep the OpenMFC CWnd vfptr while initializing the established state.
    impl___0CWnd__QEAA_XZ(pThis);
    auto* layout = static_cast<RibbonKeyTipLayout*>(pThis);
    layout->pElement = element;
    ::SetRectEmpty(&layout->rectScreen);
    layout->bIsMenu = flags;
    return pThis;
}
// Retail RVA 0x10e0c0 (mfc140u) writes the CMFCRibbonKeyTip vfptr and then
// tail-calls CWnd::~CWnd (RVA 0x28b740, mfc140u). OpenMFC has no declared
// CMFCRibbonKeyTip vfptr to install; the CWnd destructor immediately installs
// its own vfptr before cleanup, so call that base destructor thunk directly.
// Symbol: ??1CMFCRibbonKeyTip@@UEAA@XZ
extern "C" void MS_ABI impl___1CMFCRibbonKeyTip__UEAA_XZ(void* pThis) {
    impl___1CWnd__UEAA_XZ(static_cast<CWnd*>(pThis));
}

// Retail RVA 0x10e530 (mfc140u) returns for null this/ HWND or an invisible
// window; otherwise it calls CWnd::ShowWindow(SW_HIDE) and the private shadow
// updater (RVA 0x10e570, mfc140u). The OpenMFC CWnd thunk handles the ordinary
// HWND path but does not dispatch through a control site; the shadow updater
// remains unavailable, so that part is still omitted.
// Symbol: ?Hide@CMFCRibbonKeyTip@@QEAAXXZ
extern "C" void MS_ABI impl__Hide_CMFCRibbonKeyTip__QEAAXXZ(void* pThis) {
    if (!pThis) return;
    auto* pWnd = static_cast<CWnd*>(pThis);
    if (!pWnd->m_hWnd || !::IsWindowVisible(pWnd->m_hWnd)) return;
    impl__ShowWindow_CWnd__QEAAHH_Z(pWnd, SW_HIDE);
    impl__UpdateMenuShadow_CMFCRibbonKeyTip__IEAAXXZ(pThis);
}

// Retail RVA 0x10e5c0 (mfc140u) tests IsWindowVisible(m_hWnd), conditionally
// hides the window and updates its shadow, then unconditionally calls
// CWnd::OnDestroy. OpenMFC reproduces the visible-window/base teardown path,
// but ShowWindow does not dispatch through a control site and the shadow updater
// remains a stub. A null-this guard is an additional safety check.
// Symbol: ?OnDestroy@CMFCRibbonKeyTip@@IEAAXXZ
extern "C" void MS_ABI impl__OnDestroy_CMFCRibbonKeyTip__IEAAXXZ(void* pThis) {
    if (!pThis) return;
    auto* pWnd = static_cast<CWnd*>(pThis);
    if (::IsWindowVisible(pWnd->m_hWnd)) {
        impl__ShowWindow_CWnd__QEAAHH_Z(pWnd, SW_HIDE);
        impl__UpdateMenuShadow_CMFCRibbonKeyTip__IEAAXXZ(pThis);
    }
    impl__OnDestroy_CWnd__IEAAXXZ(pWnd);
}

// Retail mfc140u RVA 0x3a60 is the shared identical-code-folded `return TRUE`
// body (mov eax, 1; ret): the key tip paints its whole client area in OnPaint.
// Symbol: ?OnEraseBkgnd@CMFCRibbonKeyTip@@IEAAHPEAVCDC@@@Z
extern "C" int MS_ABI impl__OnEraseBkgnd_CMFCRibbonKeyTip__IEAAHPEAVCDC___Z(
    void* pThis, CDC* pDC) {
    (void)pThis;
    (void)pDC;
    return TRUE;
}

// The matching ANSI-twin entry (mfc140 RVA 0xdbf0) is exactly `mov eax, 3; ret`;
// this policy is independent of the three message arguments.
// Symbol: ?OnMouseActivate@CMFCRibbonKeyTip@@IEAAHPEAVCWnd@@II@Z
extern "C" int MS_ABI impl__OnMouseActivate_CMFCRibbonKeyTip__IEAAHPEAVCWnd__II_Z(
    void* pThis, CWnd* pDesktopWnd, unsigned int nHitTest, unsigned int message) {
    (void)pThis;
    (void)pDesktopWnd;
    (void)nHitTest;
    (void)message;
    return 3;
}

// STUB: retail mfc140u RVA 0x10e0f0 builds a CPaintDC and draws through the
// element's CMFCRibbonBaseElement vtable (slot +0x3b0, OnDrawKeyTip), which
// OpenMFC's CMFCRibbonBaseElement (CObject virtuals only) does not have.
// Symbol: ?OnPaint@CMFCRibbonKeyTip@@IEAAXXZ
extern "C" void MS_ABI impl__OnPaint_CMFCRibbonKeyTip__IEAAXXZ(void* pThis) {
    (void)pThis;
}

// STUB: retail mfc140u RVA 0x10e230 gets the parent window and key-tip rect
// from the element through CMFCRibbonBaseElement vtable slots +0x158
// (GetParentWnd), +0x3c0 (GetKeyTipRect) and +0x1c8 before CreateEx; OpenMFC's
// CMFCRibbonBaseElement has no such slots, so the geometry cannot be obtained.
// Symbol: ?Show@CMFCRibbonKeyTip@@QEAAHH@Z
extern "C" int MS_ABI impl__Show_CMFCRibbonKeyTip__QEAAHH_Z(void* pThis, int bRepos) {
    (void)pThis;
    (void)bRepos;
    return 0;
}

// Retail mfc140u RVA 0x10e570:
//   if (CMFCPopupMenu::m_pActivePopupMenu != NULL &&
//       CWnd::FromHandlePermanent(m_pActivePopupMenu->m_hWnd) != NULL &&
//       !m_rectScreen.IsRectEmpty())
//       CMFCPopupMenu::UpdateAllShadows(m_rectScreen);
// Symbol: ?UpdateMenuShadow@CMFCRibbonKeyTip@@IEAAXXZ
extern "C" void MS_ABI impl__UpdateMenuShadow_CMFCRibbonKeyTip__IEAAXXZ(void* pThis) {
    CWnd* pActive = static_cast<CWnd*>(impl__m_pActivePopupMenu_CMFCPopupMenu__1PEAV1_EA);
    if (pActive == nullptr) return;
    if (impl__FromHandlePermanent_CWnd__SAPEAV1_PEAUHWND_____Z(pActive->m_hWnd) == nullptr) return;
    RECT* rect = &static_cast<RibbonKeyTipLayout*>(pThis)->rectScreen;
    if (::IsRectEmpty(rect)) return;
    impl__UpdateAllShadows_CMFCPopupMenu__SAXPEAUtagRECT___Z(rect);
}

// Data export (mfc140u RVA 0x3c2498). Retail's static initializer only
// default-constructs it (empty); Show (RVA 0x10e230) assigns the
// AfxRegisterWndClass(CS_SAVEBITS, IDC_ARROW cursor, COLOR_BTNFACE+1) name
// before every CreateEx.  The default-constructed CString here matches that
// initial state.
// Symbol: ?m_strClassName@CMFCRibbonKeyTip@@1V?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@A
extern "C" CString impl__m_strClassName_CMFCRibbonKeyTip__1V__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__A{};
