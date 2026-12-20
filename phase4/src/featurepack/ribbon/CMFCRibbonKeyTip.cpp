// CMFCRibbonKeyTip — OpenMFC implementation.
// Sources: manual_small_stub_implementations.cpp

#include "detail/ManualSmallStubImplementationsSupport.h"

#include "detail/RibbonElementSideState.h"

namespace rs = openmfc::ribbon_side;

// The retail constructor stores pElement/rectScreen/bIsMenu at
// +0xe8/+0xf0/+0x100 (mfc140u RVA 0x10e010).
class CMFCRibbonKeyTip final : public CWnd {
public:
    CMFCRibbonKeyTip(CMFCRibbonBaseElement* element, BOOL menu)
        : pElement(element), bIsMenu(menu) {}
    ~CMFCRibbonKeyTip() override {
        if (m_hWnd) {
            ::DestroyWindow(m_hWnd);
            m_hWnd = nullptr;
        }
    }
    CMFCRibbonBaseElement* pElement;
    RECT rectScreen{};
    BOOL bIsMenu;
};
static_assert(offsetof(CMFCRibbonKeyTip, pElement) == 0xe8);
static_assert(offsetof(CMFCRibbonKeyTip, rectScreen) == 0xf0);
static_assert(offsetof(CMFCRibbonKeyTip, bIsMenu) == 0x100);
static_assert(sizeof(CMFCRibbonKeyTip) == 0x108);

extern "C" CWnd* MS_ABI impl__GetParentWnd_CMFCRibbonBaseElement__UEBAPEAVCWnd__XZ(
    const CMFCRibbonBaseElement*);
extern "C" void MS_ABI impl__OnDrawKeyTip_CMFCRibbonBaseElement__UEAAXPEAVCDC__AEBVCRect__H_Z(
    CMFCRibbonBaseElement*, CDC*, const CRect&, int);
extern "C" CString impl__m_strClassName_CMFCRibbonKeyTip__1V__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__A;
extern "C" int MS_ABI impl__ShowWindow_CWnd__QEAAHH_Z(CWnd* pThis, int nCmdShow);
extern "C" void MS_ABI impl__OnDestroy_CWnd__IEAAXXZ(CWnd* pThis);
extern "C" void MS_ABI impl__UpdateMenuShadow_CMFCRibbonKeyTip__IEAAXXZ(void* pThis);
extern "C" void* impl__m_pActivePopupMenu_CMFCPopupMenu__1PEAV1_EA;
extern "C" CWnd* MS_ABI impl__FromHandlePermanent_CWnd__SAPEAV1_PEAUHWND_____Z(HWND hWnd);
extern "C" void MS_ABI impl__UpdateAllShadows_CMFCPopupMenu__SAXPEAUtagRECT___Z(RECT* pRectExclude);

// Symbol: ??0CMFCRibbonKeyTip@@QEAA@PEAVCMFCRibbonBaseElement@@H@Z
extern "C" void* MS_ABI impl___0CMFCRibbonKeyTip__QEAA_PEAVCMFCRibbonBaseElement__H_Z(
    void* pThis, void* element, int flags) {
    if (!pThis) return nullptr;
    return new (pThis) CMFCRibbonKeyTip(static_cast<CMFCRibbonBaseElement*>(element), flags);
}
// Symbol: ??1CMFCRibbonKeyTip@@UEAA@XZ
extern "C" void MS_ABI impl___1CMFCRibbonKeyTip__UEAA_XZ(void* pThis) {
    if (pThis) static_cast<CMFCRibbonKeyTip*>(pThis)->CMFCRibbonKeyTip::~CMFCRibbonKeyTip();
}

// Retail RVA 0x10e530 (mfc140u) returns for null this/ HWND or an invisible
// window; otherwise it calls CWnd::ShowWindow(SW_HIDE) and the private shadow
// updater (RVA 0x10e570, mfc140u).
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
// CWnd::OnDestroy.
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

namespace openmfc::ribbon_side {
CMFCRibbonKeyTip* NewKeyTip(CMFCRibbonBaseElement* element, BOOL menu) {
    return new CMFCRibbonKeyTip(element, menu);
}

CSize MeasureKeys(CMFCRibbonBaseElement* element, CDC* dc, BOOL menu) {
    const auto* state = Find(element);
    if (!state) return CSize();
    const CString& keys = menu ? state->menuKeys : state->keys;
    if (keys.IsEmpty()) return CSize();
    SIZE size{keys.GetLength() * 7, 16};
    if (dc && dc->GetSafeHdc())
        ::GetTextExtentPoint32W(dc->GetSafeHdc(), keys.GetString(), keys.GetLength(), &size);
    return CSize(std::max(size.cx + 8, size.cy + 4), size.cy + 4);
}

CRect KeyTipRect(CMFCRibbonBaseElement* element, CDC* dc, BOOL menu) {
    const RECT bounds = Rect(element);
    if (RectIsEmpty(bounds)) return CRect();
    const auto size = MeasureKeys(element, dc, menu);
    if (size.cx == 0 || size.cy == 0) return CRect();
    const int center = menu ? bounds.right : (bounds.left + bounds.right) / 2;
    return CRect(CPoint(center - size.cx / 2, bounds.bottom - size.cy / 2), size);
}
} // namespace openmfc::ribbon_side

// Symbol: ?OnPaint@CMFCRibbonKeyTip@@IEAAXXZ
extern "C" void MS_ABI impl__OnPaint_CMFCRibbonKeyTip__IEAAXXZ(void* pThis)
{
    auto* tip = static_cast<CMFCRibbonKeyTip*>(pThis);
    if (!tip || !tip->m_hWnd) return;
    CPaintDC dc(tip);
    RECT client{};
    ::GetClientRect(tip->m_hWnd, &client);
    if (!tip->pElement || !dc.GetSafeHdc()) return;
    const auto old = ::SelectObject(dc.GetSafeHdc(), ::GetStockObject(DEFAULT_GUI_FONT));
    if (rs::IsOwnObject(tip->pElement)) {
        impl__OnDrawKeyTip_CMFCRibbonBaseElement__UEAAXPEAVCDC__AEBVCRect__H_Z(
            tip->pElement, &dc, CRect(client), tip->bIsMenu);
    } else {
        rs::VSlot<void (*)(void*, CDC*, const CRect&, BOOL)>(tip->pElement, 0x3b0)(
            tip->pElement, &dc, CRect(client), tip->bIsMenu);
    }
    if (old) ::SelectObject(dc.GetSafeHdc(), old);
}

namespace {
LRESULT CALLBACK KeyTipSubclass(HWND hwnd, UINT message, WPARAM wp, LPARAM lp, UINT_PTR id, DWORD_PTR data) {
    auto* tip = reinterpret_cast<CMFCRibbonKeyTip*>(data);
    switch (message) {
    case WM_MOUSEACTIVATE: return MA_NOACTIVATE;
    case WM_ERASEBKGND: return TRUE;
    case WM_PAINT:
        impl__OnPaint_CMFCRibbonKeyTip__IEAAXXZ(tip);
        return 0;
    case WM_DESTROY:
        impl__OnDestroy_CMFCRibbonKeyTip__IEAAXXZ(tip);
        break;
    case WM_NCDESTROY:
        ::RemoveWindowSubclass(hwnd, KeyTipSubclass, id);
        tip->m_hWnd = nullptr;
        break;
    }
    return ::DefSubclassProc(hwnd, message, wp, lp);
}
} // namespace

// Symbol: ?Show@CMFCRibbonKeyTip@@QEAAHH@Z
extern "C" int MS_ABI impl__Show_CMFCRibbonKeyTip__QEAAHH_Z(void* pThis, int bRepos)
{
    auto* tip = static_cast<CMFCRibbonKeyTip*>(pThis);
    if (!tip || !tip->pElement) return FALSE;
    auto* element = tip->pElement;
    const bool own = rs::IsOwnObject(element);
    auto* parent = own ? impl__GetParentWnd_CMFCRibbonBaseElement__UEBAPEAVCWnd__XZ(element)
        : rs::VSlot<CWnd* (*)(void*)>(element, 0x158)(element);
    if (!parent || !::IsWindow(parent->GetSafeHwnd())) return FALSE;
    if (bRepos || !tip->m_hWnd) {
        CClientDC dc(parent);
        const auto old = ::SelectObject(dc.GetSafeHdc(), ::GetStockObject(DEFAULT_GUI_FONT));
        CRect bounds;
        if (own) bounds = rs::KeyTipRect(element, &dc, tip->bIsMenu);
        else rs::VSlot<CRect* (*)(void*, CRect*, CDC*, BOOL)>(element, 0x3c0)(
            element, &bounds, &dc, tip->bIsMenu);
        if (old) ::SelectObject(dc.GetSafeHdc(), old);
        if (bounds.IsRectEmpty()) {
            impl__Hide_CMFCRibbonKeyTip__QEAAXXZ(tip);
            return FALSE;
        }
        tip->rectScreen = {bounds.left, bounds.top, bounds.right, bounds.bottom};
        ::MapWindowPoints(parent->GetSafeHwnd(), nullptr, reinterpret_cast<POINT*>(&tip->rectScreen), 2);
    }
    if (!tip->m_hWnd) {
        auto& className = impl__m_strClassName_CMFCRibbonKeyTip__1V__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__A;
        className = L"STATIC";
        tip->m_hWnd = ::CreateWindowExW(WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE,
            className.GetString(), nullptr, WS_POPUP, 0, 0, 0, 0,
            parent->GetSafeHwnd(), nullptr, ::GetModuleHandleW(nullptr), nullptr);
        if (!tip->m_hWnd) return FALSE;
        if (!::SetWindowSubclass(tip->m_hWnd, KeyTipSubclass, 1, reinterpret_cast<DWORD_PTR>(tip))) {
            ::DestroyWindow(tip->m_hWnd);
            tip->m_hWnd = nullptr;
            return FALSE;
        }
    }
    const RECT& rect = tip->rectScreen;
    ::InvalidateRect(tip->m_hWnd, nullptr, TRUE);
    return ::SetWindowPos(tip->m_hWnd, HWND_TOP, rect.left, rect.top,
                          rect.right - rect.left, rect.bottom - rect.top, SWP_NOACTIVATE | SWP_SHOWWINDOW);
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
    RECT* rect = &static_cast<CMFCRibbonKeyTip*>(pThis)->rectScreen;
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
