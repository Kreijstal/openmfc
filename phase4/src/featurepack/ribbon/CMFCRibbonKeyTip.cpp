// CMFCRibbonKeyTip — OpenMFC implementation.
// Sources: manual_small_stub_implementations.cpp

#include "detail/ManualSmallStubImplementationsSupport.h"
#include "detail/RibbonContainerSupport.h"
extern "C" CPaintDC* impl___0CPaintDC__QEAA_PEAVCWnd___Z(CPaintDC*,CWnd*);
extern "C" void impl___1CPaintDC__UEAA_XZ(CPaintDC*);
extern "C" CClientDC* impl___0CClientDC__QEAA_PEAVCWnd___Z(CClientDC*,CWnd*);
extern "C" void impl___1CClientDC__UEAA_XZ(CClientDC*);
extern "C" void* impl___0CMemDC__QEAA_AEAVCDC__PEAVCWnd___Z(void*,void*,void*);
extern "C" void impl___1CMemDC__UEAA_XZ(void*);
extern "C" CFont* impl__SelectObject_CDC__UEAAPEAVCFont__PEAV2__Z(CDC*,CFont*);
extern "C" CFont* impl__FromHandle_CFont__SAPEAV1_PEAUHFONT_____Z(HFONT);
extern "C" void impl__Initialize_AFX_GLOBAL_DATA__QEAAXXZ(void*);
extern "C" unsigned char impl__afxGlobalData__3UAFX_GLOBAL_DATA__A[720];
extern "C" CWnd* impl__GetParentWnd_CMFCRibbonBaseElement__UEBAPEAVCWnd__XZ(const CMFCRibbonBaseElement*);
extern "C" const wchar_t* impl__AfxRegisterWndClass__YAPEB_WIPEAUHICON____PEAUHBRUSH____0_Z(UINT,HCURSOR,HBRUSH,HICON);
extern "C" CString impl__m_strClassName_CMFCRibbonKeyTip__1V__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__A;
namespace {
CFont* KeyTipFont() {
 auto* data=impl__afxGlobalData__3UAFX_GLOBAL_DATA__A;
 if(!openmfc::ribbon::Field<int>(data,0)) {impl__Initialize_AFX_GLOBAL_DATA__QEAAXXZ(data);openmfc::ribbon::Field<int>(data,0)=TRUE;}
 return reinterpret_cast<CFont*>(data+0x1a8); // retail afxGlobalData.fontTooltip
}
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
    // Retail mfc140u RVA 0x10e010.
    impl___0CWnd__QEAA_XZ(pThis);
    auto* layout = static_cast<CMFCRibbonKeyTip*>(pThis);
    layout->m_pElement = static_cast<CMFCRibbonBaseElement*>(element);
    layout->m_rectScreen.SetRectEmpty();
    layout->m_bIsMenu = flags;
    *static_cast<void* const**>(pThis)=g_retailVft_CMFCRibbonKeyTip;
    return pThis;
}
// Retail RVA 0x10e0c0 (mfc140u) writes the CMFCRibbonKeyTip vfptr and then
// tail-calls CWnd::~CWnd (RVA 0x28b740, mfc140u). OpenMFC has no declared
// CMFCRibbonKeyTip vfptr to install; the CWnd destructor immediately installs
// its own vfptr before cleanup, so call that base destructor thunk directly.
// Symbol: ??1CMFCRibbonKeyTip@@UEAA@XZ
extern "C" void MS_ABI impl___1CMFCRibbonKeyTip__UEAA_XZ(void* pThis) {
    *static_cast<void* const**>(pThis)=g_retailVft_CMFCRibbonKeyTip;
    // Retail mfc140u RVA 0x10e0c0.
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

// Retail 0x10e0e0: buffered painting through the element OnDrawKeyTip slot.
// Symbol: ?OnPaint@CMFCRibbonKeyTip@@IEAAXXZ
extern "C" void MS_ABI impl__OnPaint_CMFCRibbonKeyTip__IEAAXXZ(void* pThis) {
    // Retail 0x10e0e0.
    using namespace openmfc::ribbon;
    auto* tip=static_cast<CMFCRibbonKeyTip*>(pThis);
    alignas(CPaintDC) unsigned char paintStorage[sizeof(CPaintDC)];
    auto* paint=impl___0CPaintDC__QEAA_PEAVCWnd___Z(reinterpret_cast<CPaintDC*>(paintStorage),tip);
    alignas(8) unsigned char buffer[0x68];impl___0CMemDC__QEAA_AEAVCDC__PEAVCWnd___Z(buffer,paint,tip);
    auto* dc=Field<BOOL>(buffer,0x10)?reinterpret_cast<CDC*>(buffer+0x20):static_cast<CDC*>(paint);
    // The local CMemDC backend supplies GDI handles but leaves its CDC vfptr
    // empty. Reuse the paint CDC method table for native element callbacks.
    if(!Field<void*>(dc,0)) Field<void*>(dc,0)=Field<void*>(paint,0);
    CFont* old=impl__SelectObject_CDC__UEAAPEAVCFont__PEAV2__Z(dc,KeyTipFont());
    if(!old) {impl___1CMemDC__UEAA_XZ(buffer);impl___1CPaintDC__UEAA_XZ(paint);AfxThrowInvalidArgException();}
    ::SetBkMode(dc->m_hDC,TRANSPARENT);RECT rect{};::GetClientRect(tip->m_hWnd,&rect);
    if(!IsCompactElement(tip->m_pElement)) Call<void>(tip->m_pElement,0x3b0,dc,&rect,tip->m_bIsMenu);
    impl__SelectObject_CDC__UEAAPEAVCFont__PEAV2__Z(dc,old);
    impl___1CMemDC__UEAA_XZ(buffer);impl___1CPaintDC__UEAA_XZ(paint);
}

// Retail 0x10e230: measure, clamp to the monitor work area and create/show.
// Symbol: ?Show@CMFCRibbonKeyTip@@QEAAHH@Z
extern "C" int MS_ABI impl__Show_CMFCRibbonKeyTip__QEAAHH_Z(void* pThis, int bRepos) {
    // Retail 0x10e230.
    using namespace openmfc::ribbon;
    auto* tip=static_cast<CMFCRibbonKeyTip*>(pThis);
    if(tip->m_hWnd&&!bRepos) {impl__ShowWindow_CWnd__QEAAHH_Z(tip,SW_SHOWNOACTIVATE);return TRUE;}
    auto* element=tip->m_pElement;
    CWnd* parent=IsCompactElement(element)?impl__GetParentWnd_CMFCRibbonBaseElement__UEBAPEAVCWnd__XZ(element):Call<CWnd*>(element,0x158);
    if(!parent||!parent->m_hWnd) return FALSE;
    alignas(CClientDC) unsigned char storage[sizeof(CClientDC)];auto* dc=impl___0CClientDC__QEAA_PEAVCWnd___Z(reinterpret_cast<CClientDC*>(storage),nullptr);
    auto* old=impl__SelectObject_CDC__UEAAPEAVCFont__PEAV2__Z(dc,KeyTipFont());
    if(!old) {impl___1CClientDC__UEAA_XZ(dc);AfxThrowInvalidArgException();}
    RECT rect{};
    if(!IsCompactElement(element)) Call<void*>(element,0x3c0,&rect,dc,tip->m_bIsMenu);
    // Compact elements have no independent key-tip rectangle virtual.
    impl__SelectObject_CDC__UEAAPEAVCFont__PEAV2__Z(dc,old);
    if(::IsRectEmpty(&rect)) {impl___1CClientDC__UEAA_XZ(dc);return FALSE;}
    ::MapWindowPoints(parent->m_hWnd,nullptr,reinterpret_cast<POINT*>(&rect),2);
    RECT work{};MONITORINFO info{};info.cbSize=sizeof(info);
    if(::GetMonitorInfoW(::MonitorFromPoint(POINT{rect.left,rect.top},MONITOR_DEFAULTTONEAREST),&info)) work=info.rcWork;
    else ::SystemParametersInfoW(SPI_GETWORKAREA,0,&work,0);
    if(rect.right>work.right) ::OffsetRect(&rect,work.right-rect.right,0);else if(rect.left<work.left) ::OffsetRect(&rect,work.left-rect.left,0);
    if(rect.bottom>work.bottom) ::OffsetRect(&rect,0,work.bottom-rect.bottom);else if(rect.top<work.top) ::OffsetRect(&rect,0,work.top-rect.top);
    impl__m_strClassName_CMFCRibbonKeyTip__1V__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__A=impl__AfxRegisterWndClass__YAPEB_WIPEAUHICON____PEAUHBRUSH____0_Z(CS_SAVEBITS,::LoadCursorW(nullptr,IDC_ARROW),reinterpret_cast<HBRUSH>(COLOR_BTNFACE+1),nullptr);
    DWORD extended=0x88;
    if(ElementTest(element,0x1c8)) {
      auto* manager=CMFCVisualManager::GetInstance();
      if(!IsCompactElement(manager)&&Call<BOOL>(manager,0x570)) extended|=WS_EX_LAYERED;
      // The local visual manager uses retail's default FALSE inline policy.
    }
    BOOL created=Call<BOOL>(tip,0xc0,extended,impl__m_strClassName_CMFCRibbonKeyTip__1V__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__A.GetString(),L"",DWORD(WS_POPUP),&rect,static_cast<CWnd*>(nullptr),UINT(0),static_cast<void*>(nullptr));
    if(created) {
      tip->m_rectScreen=CRect(rect);
      if(extended&WS_EX_LAYERED) ::SetLayeredWindowAttributes(tip->m_hWnd,0,128,LWA_ALPHA);
      impl__ShowWindow_CWnd__QEAAHH_Z(tip,SW_SHOWNOACTIVATE);
    }
    impl___1CClientDC__UEAA_XZ(dc);return created?TRUE:FALSE;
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
    RECT* rect = reinterpret_cast<RECT*>(&static_cast<CMFCRibbonKeyTip*>(pThis)->m_rectScreen);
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
