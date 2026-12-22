// CScrollView — OpenMFC implementation.
// Sources: docview.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/DocviewSupport.h"


// Implementations this unit calls that are defined with their own class.
extern "C" void MS_ABI impl__CalcWindowRect_CView__UEAAXPEAUtagRECT__I_Z(CView* pThis, RECT* rect, unsigned int adjustType);

// Destructor
// Symbol: ??1CScrollView@@UEAA@XZ
extern "C" void MS_ABI impl___1CScrollView__UEAA_XZ(CScrollView* pThis) {
    pThis->CScrollView::~CScrollView();
}
// Symbol: ?GetRuntimeClass@CScrollView@@UEBAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetRuntimeClass_CScrollView__UEBAPEAUCRuntimeClass__XZ(const CScrollView*) { return &CScrollView::classCScrollView; }
// Symbol: ?GetThisClass@CScrollView@@SAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CScrollView__SAPEAUCRuntimeClass__XZ() { return &CScrollView::classCScrollView; }
// CScrollView residuals.
// Symbol: ?sizeDefault@CScrollView@@2UtagSIZE@@B
extern "C" SIZE impl__sizeDefault_CScrollView__2UtagSIZE__B = {0, 0};
extern "C" LPCWSTR MS_ABI impl__AfxRegisterWndClass__YAPEB_WIPEAUHICON____PEAUHBRUSH____0_Z(
    UINT, HCURSOR, HBRUSH, HICON);
extern "C" HINSTANCE MS_ABI impl__AfxFindResourceHandle__YAPEAUHINSTANCE____PEB_W0_Z(LPCWSTR, LPCWSTR);

namespace {
// The anchor owns capture while automatic scrolling is active. Its lifetime
// is tied to the scroll view, including the case where the view closes first.
class ScrollAnchor final : public CWnd {
    RECT deadZone{};
    POINT center;
    BOOL moved = FALSE;
    UINT direction;
    HCURSOR cursor;
    static constexpr UINT timer = 0xec08;

    static HCURSOR Load(WORD id, LPCWSTR fallback) {
        auto module = impl__AfxFindResourceHandle__YAPEAUHINSTANCE____PEB_W0_Z(MAKEINTRESOURCEW(id), RT_GROUP_CURSOR);
        auto loaded = ::LoadCursorW(module, MAKEINTRESOURCEW(id));
        return loaded ? loaded : ::LoadCursorW(nullptr, fallback);
    }
    void Tick() {
        POINT point{};
        if (!::GetCursorPos(&point)) return;
        auto* owner = static_cast<CScrollView*>(FromHandlePermanent(m_hWndOwner));
        if (!owner || owner->m_pAnchorWindow != this) return;
        const BOOL horizontal = direction != 0x7922, vertical = direction != 0x7921;
        int x = horizontal && (point.x < deadZone.left || point.x > deadZone.right) ? point.x - center.x : 0;
        int y = vertical && (point.y < deadZone.top || point.y > deadZone.bottom) ? point.y - center.y : 0;
        if (!x && !y) {
            ::SetCursor(cursor);
            return;
        }
        moved = TRUE;
        WORD id = y < 0 ? (x < 0 ? 0x7919 : x > 0 ? 0x791b : 0x791a) :
                  y > 0 ? (x < 0 ? 0x791e : x > 0 ? 0x7920 : 0x791f) : (x < 0 ? 0x791c : 0x791d);
        ::SetCursor(Load(id, !x ? IDC_SIZENS : !y ? IDC_SIZEWE : (x < 0) == (y < 0) ? IDC_SIZENWSE : IDC_SIZENESW));
        auto delta = owner->GetWheelScrollDistance(CSize(x, y), horizontal, vertical);
        if (owner->OnScrollBy(delta, TRUE)) ::UpdateWindow(owner->m_hWnd);
    }
    LRESULT WindowProc(UINT message, WPARAM w, LPARAM l) override {
        switch (message) {
        case WM_PAINT: {
            CPaintDC dc(this);
            RECT r{0, 0, 32, 32};
            ::FillRect(dc.GetSafeHdc(), &r, ::GetSysColorBrush(COLOR_WINDOW));
            ::DrawIconEx(dc.GetSafeHdc(), 0, 0, cursor, 32, 32, 0, nullptr, DI_NORMAL);
            return 0;
        }
        case WM_TIMER:
            if (w == timer) { Tick(); return 0; }
            break;
        case WM_MBUTTONUP:
            if (!moved) break;
            [[fallthrough]];
        case WM_LBUTTONDOWN:
        case WM_RBUTTONDOWN:
        case WM_MBUTTONDOWN:
        case WM_KEYDOWN:
        case WM_CANCELMODE:
        case WM_CAPTURECHANGED:
            if (auto* owner = static_cast<CScrollView*>(FromHandlePermanent(m_hWndOwner))) {
                if (owner->m_pAnchorWindow == this) Stop(owner);
            }
            return 0;
        }
        return CWnd::WindowProc(message, w, l);
    }
public:
    ScrollAnchor(POINT point, BOOL horizontal, BOOL vertical)
        : center(point), direction(horizontal ? (vertical ? 0x7923 : 0x7921) : 0x7922),
          cursor(Load(WORD(direction), horizontal ? (vertical ? IDC_SIZEALL : IDC_SIZEWE) : IDC_SIZENS)) {}

    bool Start(CScrollView* owner) {
        ::ClientToScreen(owner->m_hWnd, &center);
        deadZone = {center.x, center.y, center.x, center.y};
        ::InflateRect(&deadZone, ::GetSystemMetrics(SM_CXDOUBLECLK), ::GetSystemMetrics(SM_CYDOUBLECLK));
        LPCWSTR cls = impl__AfxRegisterWndClass__YAPEB_WIPEAUHICON____PEAUHBRUSH____0_Z(
            CS_SAVEBITS, nullptr, nullptr, nullptr);
        if (!CreateEx(WS_EX_TOPMOST | WS_EX_TOOLWINDOW, cls, nullptr, WS_POPUP,
                      center.x - 16, center.y - 16, 32, 32, nullptr, nullptr)) return false;
        m_hWndOwner = owner->m_hWnd;
        HRGN r = ::CreateEllipticRgn(0, 0, 32, 32);
        if (r && !::SetWindowRgn(m_hWnd, r, TRUE)) ::DeleteObject(r);
        ::SetCapture(m_hWnd);
        ::SetTimer(m_hWnd, timer, 50, nullptr);
        ::ShowWindow(m_hWnd, SW_SHOWNA);
        return true;
    }
    static void Stop(CScrollView* owner) {
        auto* anchor = static_cast<ScrollAnchor*>(owner->m_pAnchorWindow);
        if (!anchor) return;
        owner->m_pAnchorWindow = nullptr;
        if (anchor->m_hWnd) anchor->DestroyWindow();
        delete anchor;
    }
};
static_assert(sizeof(ScrollAnchor) == 0x110);
}

// Symbol: ?HandleMButtonDown@CScrollView@@QEAA_J_K_J@Z
extern "C" LRESULT MS_ABI impl__HandleMButtonDown_CScrollView__QEAA_J_K_J_Z(
    CScrollView* self, WPARAM flags, LPARAM point) {
    if (!self || !self->m_hWnd) return FALSE;
    if (flags & (MK_SHIFT | MK_CONTROL)) {
        self->Default();
        return FALSE;
    }
    if (!::GetSystemMetrics(SM_MOUSEWHEELPRESENT)) {
        self->Default();
        return TRUE;
    }
    if (self->m_pAnchorWindow) {
        ScrollAnchor::Stop(self);
        return TRUE;
    }
    BOOL horizontal = FALSE, vertical = FALSE;
    self->CheckScrollBars(horizontal, vertical);
    if (!horizontal && !vertical) {
        self->Default();
        return FALSE;
    }
    auto* anchor = new ScrollAnchor({SHORT(LOWORD(point)), SHORT(HIWORD(point))}, horizontal, vertical);
    self->m_pAnchorWindow = anchor;
    if (!anchor->Start(self)) ScrollAnchor::Stop(self);
    return TRUE;
}
CScrollView::CScrollView() { impl___0CScrollView__QEAA_XZ(this); }
CScrollView::~CScrollView() { ScrollAnchor::Stop(this); }
void CScrollView::OnInitialUpdate() { impl__OnInitialUpdate_CScrollView__UEAAXXZ(this); }
void CScrollView::OnDraw(void* pDC) { impl__OnDraw_CScrollView__UEAAXPEAX_Z(this, pDC); }
void CScrollView::OnUpdate(CView* pSender, LPARAM lHint, CObject* pHint) { impl__OnUpdate_CView__UEAAXPEAV1_KPEAVCObject___Z(this, pSender, lHint, pHint); }
