// COleResizeBar: the hatched border with handles around an object that is
// edited in place in an in-place frame window. The bar lies under the other
// windows of the frame and leaves them the space inside its handles. When the
// user drags it, the owner gets the wanted rectangle and does the resizing.
#define OPENMFC_APPCORE_IMPL
#include "detail/ControlBarLayoutSupport.h"
#include "openmfc/afxole.h"

extern "C" int impl__AfxEndDeferRegisterClass__YAHJ_Z(long classes);
extern "C" void* impl___0CRectTracker__QEAA_PEBUtagRECT__I_Z(void* tracker, const RECT* rect, UINT style);
extern "C" void impl___1CRectTracker__UEAA_XZ(void* tracker);
extern "C" void impl__Draw_CRectTracker__QEBAXPEAVCDC___Z(const void* tracker, CDC* dc);
extern "C" int impl__HitTest_CRectTracker__QEBAHVCPoint___Z(const void* tracker, POINT point);
extern "C" int impl__SetCursor_CRectTracker__QEBAHPEAVCWnd__I_Z(const void* tracker, CWnd* window, UINT hitTest);
extern "C" int impl__Track_CRectTracker__QEAAHPEAVCWnd__VCPoint__H0_Z(
    void* tracker, CWnd* window, CPoint point, BOOL allowInvert, CWnd* clipTo);

namespace {
constexpr long controlBarClass = 0x02;    // for AfxEndDeferRegisterClass
constexpr UINT sizeChildMessage = 0x0369;
enum TrackerStyle : UINT { solidLine = 1, hatchedBorder = 4, resizeOutside = 16 };
}

COleResizeBar::COleResizeBar() {
    const RECT empty{};
    impl___0CRectTracker__QEAA_PEBUtagRECT__I_Z(&m_tracker, &empty, solidLine | hatchedBorder | resizeOutside);
}

COleResizeBar::~COleResizeBar() {
    DestroyWindow();
    impl___1CRectTracker__UEAA_XZ(&m_tracker);
}

BOOL COleResizeBar::Create(CWnd* parent, DWORD style, UINT id) {
    if (!impl__AfxEndDeferRegisterClass__YAHJ_Z(controlBarClass)) return FALSE;
    const RECT empty{};
    return CWnd::Create(L"AfxControlBar140u", nullptr, style | WS_CLIPSIBLINGS, empty, parent, id, nullptr);
}

struct ResizeBarHandlers {
    static BOOL SetCursor(COleResizeBar* bar, CWnd* window, UINT hitTest) {
        POINT point{};
        ::GetCursorPos(&point);
        ::ScreenToClient(bar->m_hWnd, &point);
        // The tracker looks at the position again, in the window of the message.
        if (impl__HitTest_CRectTracker__QEBAHVCPoint___Z(&bar->m_tracker, point) >= 0)
            return impl__SetCursor_CRectTracker__QEBAHPEAVCWnd__I_Z(&bar->m_tracker, window, hitTest);
        return static_cast<BOOL>(bar->Default());
    }

    static void Paint(COleResizeBar* bar) {
        CPaintDC dc(bar);
        // The hatches of neighbouring windows fit together.
        POINT origin{};
        ::ClientToScreen(bar->m_hWnd, &origin);
        ::SetBrushOrgEx(dc.m_hDC, origin.x % 8, origin.y % 8, nullptr);
        impl__Draw_CRectTracker__QEBAXPEAVCDC___Z(&bar->m_tracker, &dc);
    }

    static void Size(COleResizeBar* bar, int width, int height) {
        // The handles are drawn outside of the tracked rectangle.
        const int handle = bar->m_tracker.m_nHandleSize;
        bar->m_tracker.m_rect = {handle, handle, width - handle, height - handle};
    }

    static void SizeParent(COleResizeBar* bar, AFX_SIZEPARENTPARAMS* layout) {
        if (layout->hDWP)
            impl__AfxRepositionWindow__YAXPEAUAFX_SIZEPARENTPARAMS__PEAUHWND____PEBUtagRECT___Z(
                layout, bar->m_hWnd, &layout->rect);
        const int handle = bar->m_tracker.m_nHandleSize;
        ::InflateRect(&layout->rect, -handle, -handle);
    }

    static void Track(COleResizeBar* bar, CPoint point) {
        const RECT before = bar->m_tracker.m_rect;
        CFrameWnd* frame = bar->GetParentFrame();
        if (!impl__Track_CRectTracker__QEAAHPEAVCWnd__VCPoint__H0_Z(&bar->m_tracker, bar, point, FALSE, frame)) return;
        RECT wanted = bar->m_tracker.m_rect;
        // The owner decides about the new size. WM_SIZE brings it back here.
        bar->m_tracker.m_rect = before;
        const HWND owner = bar->m_hWndOwner ? bar->m_hWndOwner : ::GetParent(bar->m_hWnd);
        ::MapWindowPoints(bar->m_hWnd, owner, reinterpret_cast<POINT*>(&wanted), 2);
        ::SendMessageW(owner, sizeChildMessage, static_cast<UINT>(::GetDlgCtrlID(bar->m_hWnd)),
                       reinterpret_cast<LPARAM>(&wanted));
    }
};

// Symbol: ?OnEraseBkgnd@COleResizeBar@@IEAAHPEAVCDC@@@Z
extern "C" int impl__OnEraseBkgnd_COleResizeBar__IEAAHPEAVCDC___Z(COleResizeBar*, CDC*) {
    return TRUE;    // The windows of the object cover the inside.
}

// Symbol: ?OnLButtonDown@COleResizeBar@@IEAAXIVCPoint@@@Z
extern "C" void impl__OnLButtonDown_COleResizeBar__IEAAXIVCPoint___Z(COleResizeBar* pThis, unsigned int, CPoint point) {
    ResizeBarHandlers::Track(pThis, point);
}

// Symbol: ?OnPaint@COleResizeBar@@IEAAXXZ
extern "C" void impl__OnPaint_COleResizeBar__IEAAXXZ(COleResizeBar* pThis) {
    ResizeBarHandlers::Paint(pThis);
}

// Symbol: ?OnSetCursor@COleResizeBar@@IEAAHPEAVCWnd@@II@Z
extern "C" int impl__OnSetCursor_COleResizeBar__IEAAHPEAVCWnd__II_Z(
    COleResizeBar* pThis, CWnd* pWnd, unsigned int nHitTest, unsigned int) {
    return ResizeBarHandlers::SetCursor(pThis, pWnd, nHitTest);
}

// Symbol: ?OnSize@COleResizeBar@@IEAAXIHH@Z
extern "C" void impl__OnSize_COleResizeBar__IEAAXIHH_Z(COleResizeBar* pThis, unsigned int, int cx, int cy) {
    ResizeBarHandlers::Size(pThis, cx, cy);
}

// Symbol: ?OnSizeParent@COleResizeBar@@IEAA_J_K_J@Z
extern "C" __int64 impl__OnSizeParent_COleResizeBar__IEAA_J_K_J_Z(COleResizeBar* pThis, unsigned __int64, __int64 lParam) {
    ResizeBarHandlers::SizeParent(pThis, reinterpret_cast<AFX_SIZEPARENTPARAMS*>(lParam));
    return 0;
}

void COleResizeBar::OnUpdateCmdUI(CFrameWnd*, BOOL) {
}

// Symbol: ?OnUpdateCmdUI@COleResizeBar@@UEAAXPEAVCFrameWnd@@H@Z
extern "C" void impl__OnUpdateCmdUI_COleResizeBar__UEAAXPEAVCFrameWnd__H_Z(
    COleResizeBar* pThis, CFrameWnd* pTarget, int bDisableIfNoHndler) {
    pThis->COleResizeBar::OnUpdateCmdUI(pTarget, bDisableIfNoHndler);
}
