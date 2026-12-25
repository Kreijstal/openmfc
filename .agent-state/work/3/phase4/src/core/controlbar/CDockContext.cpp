// CDockContext: dragging a control bar with the mouse. While the mouse is
// down, an outline on the screen shows where the bar would go: a thin one for
// a place in a dock bar, a thick dithered one for a floating frame. The same
// outline shows the new size of a floating bar that is being resized.
//
// The bar has four outlines, for a horizontal and a vertical bar in a dock bar
// and in a frame of its own. All of them follow the mouse, one is visible.
#define OPENMFC_APPCORE_IMPL
#include "detail/DockContextSupport.h"
#include "detail/ManualSmallStubImplementationsSupport.h"

#include <algorithm>
#include <memory>

extern "C" CBrush* impl__GetHalftoneBrush_CDC__SAPEAVCBrush__XZ();
extern "C" CGdiObject* impl__FromHandle_CGdiObject__SAPEAV1_PEAX_Z(HGDIOBJ object);
extern "C" void impl__DrawDragRect_CDC__QEAAXPEBUtagRECT__UtagSIZE__01PEAVCBrush__2_Z(
    CDC* dc, const RECT* rect, SIZE size, const RECT* last, SIZE lastSize, CBrush* brush, CBrush* lastBrush);
extern "C" void impl__CalcBorders_CMiniFrameWnd__SAXPEAUtagRECT__KK_Z(RECT* client, DWORD style, DWORD exStyle);
extern "C" int impl__IsFloating_CControlBar__QEBAHXZ(const CControlBar* bar);
extern "C" void impl__DockControlBar_CDockBar__QEAAXPEAVCControlBar__PEBUtagRECT___Z(
    void* dockBar, CControlBar* bar, const RECT* rect);
extern "C" void impl__AfxPostQuitMessage__YAXH_Z(int exitCode);
extern "C" void impl__AfxThrowInvalidArgException__YAXXZ();

namespace {
using openmfc::detail::dock::DockContext;

constexpr UINT firstDockBarId = 0xE81B, lastDockBarId = 0xE81E;    // AFX_IDW_DOCKBAR_TOP, _BOTTOM

constexpr DWORD layoutHorizontal = 0x02;
constexpr DWORD layoutMruWidth = 0x04;
constexpr DWORD layoutHorizontalDock = 0x08;
constexpr DWORD layoutVerticalDock = 0x10;
constexpr DWORD layoutLengthIsHeight = 0x20;
constexpr DWORD layoutCommit = 0x40;
constexpr DWORD dockedHorizontally = layoutHorizontal | layoutHorizontalDock;
constexpr DWORD dockedVertically = layoutVerticalDock;

// The edges of a docked or floating bar lie over the border around it.
constexpr int overlap = 2;

DockContext& Context(void* context) { return *static_cast<DockContext*>(context); }

POINT TopLeft(const RECT& rect) { return {rect.left, rect.top}; }

RECT RectAt(POINT position, SIZE size) {
    return {position.x, position.y, position.x + size.cx, position.y + size.cy};
}

RECT WindowRect(const CControlBar& bar) {
    RECT rect{};
    ::GetWindowRect(bar.m_hWnd, &rect);
    return rect;
}

SIZE LayoutSize(CControlBar& bar, int length, DWORD mode) {
    const CSize size = bar.CalcDynamicLayout(length, mode);
    return {size.cx, size.cy};
}

RECT FrameAround(RECT bar) {
    ::InflateRect(&bar, -overlap, -overlap);
    impl__CalcBorders_CMiniFrameWnd__SAXPEAUtagRECT__KK_Z(&bar, WS_THICKFRAME | WS_CAPTION, WS_EX_TOOLWINDOW);
    return bar;
}

// The mouse must hold every outline, also one that is smaller than the bar.
void MoveUnderMouse(RECT& rect, POINT mouse) {
    const int x = mouse.x < rect.left ? mouse.x - rect.left : mouse.x > rect.right ? mouse.x - rect.right : 0;
    const int y = mouse.y < rect.top ? mouse.y - rect.top : mouse.y > rect.bottom ? mouse.y - rect.bottom : 0;
    ::OffsetRect(&rect, x, y);
}

// Shift turns the bar.
bool WantsHorizontal(const DockContext& context) {
    return ((context.m_dwStyle & CBRS_ORIENT_HORZ) != 0) != (context.m_bFlip != FALSE);
}

bool FloatsHorizontally(const DockContext& context) {
    return (context.m_dwStyle & (context.m_bFlip ? CBRS_ORIENT_VERT : CBRS_ORIENT_HORZ)) != 0;
}

RECT& FloatingOutline(DockContext& context) {
    return FloatsHorizontally(context) ? context.m_rectFrameDragHorz : context.m_rectFrameDragVert;
}

DWORD DockBarAt(const DockContext& context, const RECT& rect, DWORD style, CDockBar** dockBar = nullptr) {
    return context.m_pDockSite ? context.m_pDockSite->CanDock(CRect(rect), style, dockBar) : 0;
}

DWORD DockStyleAtOutline(const DockContext& context) {
    const DWORD horizontal = context.m_dwDockStyle & (CBRS_ORIENT_HORZ | CBRS_FLOAT_MULTI);
    const DWORD vertical = context.m_dwDockStyle & (CBRS_ORIENT_VERT | CBRS_FLOAT_MULTI);
    const bool horizontalFirst = WantsHorizontal(context) && (horizontal & CBRS_ORIENT_HORZ);

    const DWORD found = horizontalFirst ? DockBarAt(context, context.m_rectDragHorz, horizontal)
                                        : DockBarAt(context, context.m_rectDragVert, vertical);
    if (found || context.m_bFlip) return found;

    // Without Shift the bar turns by itself, but only where both outlines
    // agree. A long bar would change to and fro between them otherwise.
    const DWORD other = horizontalFirst ? vertical : horizontal;
    const DWORD style = DockBarAt(context, context.m_rectDragHorz, other);
    return style == DockBarAt(context, context.m_rectDragVert, other) ? style : 0;
}

CDockBar* DockBarFor(const DockContext& context, DWORD style) {
    CDockBar* dockBar = nullptr;
    if (style & CBRS_ORIENT_HORZ)
        DockBarAt(context, context.m_rectDragHorz, style & (CBRS_ORIENT_HORZ | CBRS_FLOAT_MULTI), &dockBar);
    else
        DockBarAt(context, context.m_rectDragVert, style & (CBRS_ORIENT_VERT | CBRS_FLOAT_MULTI), &dockBar);
    return dockBar;
}

CBrush* OutlineBrush(BOOL dithered) {
    if (dithered) return impl__GetHalftoneBrush_CDC__SAPEAVCBrush__XZ();
    return static_cast<CBrush*>(impl__FromHandle_CGdiObject__SAPEAV1_PEAX_Z(::GetStockObject(WHITE_BRUSH)));
}

void DrawOutline(DockContext& context, bool remove) {
    const SIZE border{::GetSystemMetrics(SM_CXBORDER), ::GetSystemMetrics(SM_CYBORDER)};
    SIZE size{::GetSystemMetrics(SM_CXFRAME) - border.cx, ::GetSystemMetrics(SM_CYFRAME) - border.cy};
    RECT rect = FloatingOutline(context);
    const DWORD over = context.m_dwOverDockStyle & CBRS_ORIENT_ANY;
    if (over) {
        rect = over & CBRS_ORIENT_HORZ ? context.m_rectDragHorz : context.m_rectDragVert;
        ::InflateRect(&rect, -border.cx, -border.cy);
        size = border;
    }
    if (remove) size = {0, 0};

    const BOOL dithered = !over;
    if (context.m_pDC) {
        impl__DrawDragRect_CDC__QEAAXPEBUtagRECT__UtagSIZE__01PEAVCBrush__2_Z(
            context.m_pDC, &rect, size, &context.m_rectLast, context.m_sizeLast,
            OutlineBrush(dithered), OutlineBrush(context.m_bDitherLast));
    }
    context.m_rectLast = rect;
    context.m_sizeLast = size;
    context.m_bDitherLast = dithered;
}

void UpdateOutline(DockContext& context) {
    context.m_dwOverDockStyle = context.m_bForceFrame ? 0 : DockStyleAtOutline(context);
    DrawOutline(context, false);
}

void SetKeyState(DockContext& context, BOOL& flag, BOOL value) {
    flag = value;
    UpdateOutline(context);
}

void HandleKey(DockContext& context, int key, BOOL down) {
    if (key == VK_CONTROL) SetKeyState(context, context.m_bForceFrame, down);
    if (key == VK_SHIFT) SetKeyState(context, context.m_bFlip, down != FALSE);
}

// A window that is painted under the outline would leave parts of it on the screen.
void PaintPendingWindows() {
    MSG message;
    for (int count = 0; count < 1000 && ::PeekMessageW(&message, nullptr, WM_PAINT, WM_PAINT, PM_REMOVE); ++count) {
        if (message.message == WM_QUIT) {    // The filter does not hold it back.
            impl__AfxPostQuitMessage__YAXH_Z(static_cast<int>(message.wParam));
            return;
        }
        ::DispatchMessageW(&message);
    }
}

void Begin(DockContext& context) {
    PaintPendingWindows();
    context.m_dwDockStyle = context.m_pBar->m_dwDockStyle;
    context.m_dwStyle = context.m_pBar->m_dwStyle & CBRS_ALIGN_ANY;
    context.m_rectLast = {};
    context.m_sizeLast = {};
    context.m_bDitherLast = FALSE;
    context.m_bFlip = context.m_bForceFrame = FALSE;

    const HWND desktop = ::GetDesktopWindow();
    const DWORD flags = DCX_WINDOW | DCX_CACHE | (::LockWindowUpdate(desktop) ? DCX_LOCKWINDOWUPDATE : 0);
    std::unique_ptr<CDC> dc(new CDC);
    if (!dc->Attach(::GetDCEx(desktop, nullptr, flags))) {
        ::LockWindowUpdate(nullptr);
        AfxThrowResourceException();
    }
    context.m_pDC = dc.release();
}

void Cancel(DockContext& context) {
    DrawOutline(context, true);
    ::ReleaseCapture();
    ::LockWindowUpdate(nullptr);
    if (context.m_pDC) {
        ::ReleaseDC(::GetDesktopWindow(), context.m_pDC->Detach());
        delete context.m_pDC;
        context.m_pDC = nullptr;
    }
}

void MoveTo(DockContext& context, POINT point) {
    const POINT offset{point.x - context.m_ptLast.x, point.y - context.m_ptLast.y};
    for (RECT* rect : {&context.m_rectDragHorz, &context.m_rectDragVert,
                       &context.m_rectFrameDragHorz, &context.m_rectFrameDragVert})
        ::OffsetRect(rect, offset.x, offset.y);
    context.m_ptLast = point;
    UpdateOutline(context);
}

// Lays the bar out for the size the mouse has given it. The outline shows the
// result, m_rectDragHorz follows the mouse and m_rectDragVert is the new bar.
void StretchTo(DockContext& context, POINT point) {
    const POINT offset{point.x - context.m_ptLast.x, point.y - context.m_ptLast.y};
    const int edge = context.m_nHitTest;
    RECT& wanted = context.m_rectDragHorz;
    if (edge == HTLEFT) wanted.left += offset.x;
    else if (edge == HTRIGHT) wanted.right += offset.x;
    else if (edge == HTTOP) wanted.top += offset.y;
    else wanted.bottom += offset.y;

    const bool byWidth = edge == HTLEFT || edge == HTRIGHT;
    const int length = (std::max)(0, static_cast<int>(byWidth ? wanted.right - wanted.left : wanted.bottom - wanted.top));
    const SIZE size = LayoutSize(*context.m_pBar, length, layoutHorizontal | (byWidth ? 0 : layoutLengthIsHeight));

    // The opposite edge stays where it is.
    RECT& result = context.m_rectDragVert;
    if (edge == HTLEFT || edge == HTTOP)
        result = {wanted.right - size.cx, wanted.bottom - size.cy, wanted.right, wanted.bottom};
    else
        result = RectAt(TopLeft(wanted), size);
    context.m_rectFrameDragHorz = FrameAround(result);
    context.m_ptLast = point;
    DrawOutline(context, false);
}

void DropBar(DockContext& context) {
    Cancel(context);
    CFrameWnd* site = context.m_pDockSite;
    if (!site) return;

    if (context.m_dwOverDockStyle) {
        CDockBar* target = DockBarFor(context, context.m_dwOverDockStyle);
        if (!target) return;
        const HWND window = reinterpret_cast<CControlBar*>(target)->m_hWnd;
        const RECT place = context.m_dwOverDockStyle & CBRS_ORIENT_HORZ ? context.m_rectDragHorz : context.m_rectDragVert;
        const UINT id = static_cast<UINT>(::GetDlgCtrlID(window));
        if (id >= firstDockBarId && id <= lastDockBarId) {
            context.m_uMRUDockID = id;
            context.m_rectMRUDockPos = place;
            ::MapWindowPoints(nullptr, window, reinterpret_cast<POINT*>(&context.m_rectMRUDockPos), 2);
        }
        impl__DockControlBar_CDockBar__QEAAXPEAVCControlBar__PEBUtagRECT___Z(target, context.m_pBar, &place);
        site->RecalcLayout(TRUE);
        return;
    }

    context.m_dwMRUFloatStyle = (FloatsHorizontally(context) ? CBRS_ALIGN_TOP : CBRS_ALIGN_LEFT) |
                                (context.m_dwDockStyle & CBRS_FLOAT_MULTI);
    context.m_ptMRUFloatPos = TopLeft(FloatingOutline(context));
    site->FloatControlBar(context.m_pBar, CPoint(context.m_ptMRUFloatPos), context.m_dwMRUFloatStyle);
}

void ApplySize(DockContext& context) {
    Cancel(context);
    CControlBar& bar = *context.m_pBar;
    const RECT& size = context.m_rectDragVert;
    LayoutSize(bar, size.right - size.left, layoutHorizontal | layoutCommit);
    CFrameWnd* frame = bar.GetParentFrame();
    if (!frame) return;
    ::SetWindowPos(frame->m_hWnd, nullptr, context.m_rectFrameDragHorz.left, context.m_rectFrameDragHorz.top, 0, 0,
                   SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
    frame->RecalcLayout(TRUE);
}

enum class Outcome { dropped, cancelled, pending };

Outcome HandleMessage(DockContext& context, const MSG& message) {
    const bool dragging = context.m_bDragging != FALSE;
    switch (message.message) {
    case WM_LBUTTONUP:
        if (dragging) DropBar(context);
        else ApplySize(context);
        return Outcome::dropped;
    case WM_MOUSEMOVE:
        if (dragging) MoveTo(context, message.pt);
        else StretchTo(context, message.pt);
        return Outcome::pending;
    case WM_KEYDOWN:
    case WM_KEYUP:
        if (message.message == WM_KEYDOWN && message.wParam == VK_ESCAPE) return Outcome::cancelled;
        if (dragging) HandleKey(context, static_cast<int>(message.wParam), message.message == WM_KEYDOWN);
        return Outcome::pending;
    case WM_RBUTTONDOWN:
        return Outcome::cancelled;
    default:
        ::DispatchMessageW(&message);
        return Outcome::pending;
    }
}

// The context this thread is waiting in. Null when a message has destroyed it.
thread_local DockContext* tracked = nullptr;

BOOL TrackMouse(DockContext& context) {
    if (::GetCapture()) return FALSE;
    const HWND window = context.m_pBar->m_hWnd;
    ::SetCapture(window);
    tracked = &context;
    Outcome outcome = Outcome::pending;
    while (outcome == Outcome::pending && ::GetCapture() == window) {
        MSG message;
        const BOOL result = ::GetMessageW(&message, nullptr, 0, 0);
        if (result <= 0) {
            if (!result) impl__AfxPostQuitMessage__YAXH_Z(static_cast<int>(message.wParam));
            break;
        }
        outcome = HandleMessage(context, message);
        if (!tracked) return TRUE;    // There is nothing left to cancel.
    }
    tracked = nullptr;
    if (outcome == Outcome::dropped) return TRUE;
    Cancel(context);
    return FALSE;
}

void Track(DockContext& context) {
    // Another window can have the mouse already. The outline must not stay then.
    if (!TrackMouse(context) && context.m_pDC) Cancel(context);
}
}  // namespace

void openmfc::detail::dock::ContextIsGoing(DockContext& context) {
    if (tracked == &context) tracked = nullptr;
    if (context.m_pDC) Cancel(context);
}

// Symbol: ?CanDock@CDockContext@@QEAAKXZ
extern "C" unsigned long impl__CanDock_CDockContext__QEAAKXZ(void* pThis) {
    return DockStyleAtOutline(Context(pThis));
}

// Symbol: ?CancelLoop@CDockContext@@QEAAXXZ
extern "C" void impl__CancelLoop_CDockContext__QEAAXXZ(void* pThis) {
    Cancel(Context(pThis));
}

// Symbol: ?DrawFocusRect@CDockContext@@QEAAXH@Z
extern "C" void impl__DrawFocusRect_CDockContext__QEAAXH_Z(void* pThis, int bRemoveRect) {
    DrawOutline(Context(pThis), bRemoveRect != FALSE);
}

// Symbol: ?EndDrag@CDockContext@@QEAAXXZ
extern "C" void impl__EndDrag_CDockContext__QEAAXXZ(void* pThis) {
    DropBar(Context(pThis));
}

// Symbol: ?EndResize@CDockContext@@QEAAXXZ
extern "C" void impl__EndResize_CDockContext__QEAAXXZ(void* pThis) {
    ApplySize(Context(pThis));
}

// Symbol: ?GetDockBar@CDockContext@@QEAAPEAVCDockBar@@K@Z
extern "C" CDockBar* impl__GetDockBar_CDockContext__QEAAPEAVCDockBar__K_Z(void* pThis, unsigned long dwOverDockStyle) {
    return DockBarFor(Context(pThis), dwOverDockStyle);
}

// Symbol: ?InitLoop@CDockContext@@QEAAXXZ
extern "C" void impl__InitLoop_CDockContext__QEAAXXZ(void* pThis) {
    Begin(Context(pThis));
}

// Symbol: ?Move@CDockContext@@QEAAXVCPoint@@@Z
extern "C" void impl__Move_CDockContext__QEAAXVCPoint___Z(void* pThis, CPoint pt) {
    MoveTo(Context(pThis), pt);
}

// Symbol: ?OnKey@CDockContext@@QEAAXHH@Z
extern "C" void impl__OnKey_CDockContext__QEAAXHH_Z(void* pThis, int nChar, int bDown) {
    HandleKey(Context(pThis), nChar, bDown);
}

// Symbol: ?StartDrag@CDockContext@@UEAAXVCPoint@@@Z
extern "C" void impl__StartDrag_CDockContext__UEAAXVCPoint___Z(void* pThis, CPoint pt) {
    auto& context = Context(pThis);
    auto& bar = *context.m_pBar;
    context.m_bDragging = TRUE;
    Begin(context);

    const RECT current = WindowRect(bar);
    const POINT corner = TopLeft(current);
    if (bar.m_dwStyle & CBRS_SIZE_DYNAMIC) {
        const SIZE horizontal = LayoutSize(bar, 0, dockedHorizontally);
        const SIZE vertical = LayoutSize(bar, 0, dockedVertically);
        const SIZE floating = LayoutSize(bar, 0, layoutHorizontal | layoutMruWidth);
        context.m_rectDragHorz = RectAt(corner, horizontal);
        context.m_rectDragVert = RectAt(corner, vertical);
        // Such a bar floats in the same frame wherever it comes from.
        context.m_rectFrameDragHorz = context.m_rectFrameDragVert = FrameAround(RectAt(corner, floating));
    } else {
        if (bar.m_dwStyle & CBRS_SIZE_FIXED) {
            context.m_rectDragHorz = RectAt(corner, LayoutSize(bar, -1, dockedHorizontally));
            context.m_rectDragVert = RectAt(corner, LayoutSize(bar, -1, dockedVertically));
        } else if (context.m_dwStyle & CBRS_ORIENT_HORZ) {
            // A turned toolbar is as thick as before, so the mouse is in the
            // middle of its outline.
            const int thickness = current.bottom - current.top;
            context.m_rectDragHorz = current;
            context.m_rectDragVert = RectAt({pt.x - thickness / 2, current.top}, LayoutSize(bar, -1, dockedVertically));
        } else {
            const int thickness = current.right - current.left;
            context.m_rectDragVert = current;
            context.m_rectDragHorz = RectAt({current.left, pt.y - thickness / 2}, LayoutSize(bar, -1, dockedHorizontally));
        }
        context.m_rectFrameDragHorz = FrameAround(context.m_rectDragHorz);
        context.m_rectFrameDragVert = FrameAround(context.m_rectDragVert);
    }
    for (RECT* rect : {&context.m_rectDragHorz, &context.m_rectDragVert,
                       &context.m_rectFrameDragHorz, &context.m_rectFrameDragVert})
        MoveUnderMouse(*rect, pt);

    context.m_ptLast = pt;
    UpdateOutline(context);
    Track(context);
}

// Symbol: ?StartResize@CDockContext@@UEAAXHVCPoint@@@Z
extern "C" void impl__StartResize_CDockContext__UEAAXHVCPoint___Z(void* pThis, int nHitTest, CPoint pt) {
    auto& context = Context(pThis);
    auto& bar = *context.m_pBar;
    context.m_bDragging = FALSE;
    Begin(context);
    context.m_nHitTest = nHitTest;
    context.m_ptLast = pt;
    context.m_dwOverDockStyle = 0;
    context.m_rectDragHorz = RectAt(TopLeft(WindowRect(bar)), LayoutSize(bar, 0, layoutHorizontal | layoutMruWidth));
    StretchTo(context, pt);
    Track(context);
}

// Symbol: ?Stretch@CDockContext@@QEAAXVCPoint@@@Z
extern "C" void impl__Stretch_CDockContext__QEAAXVCPoint___Z(void* pThis, CPoint pt) {
    StretchTo(Context(pThis), pt);
}

// Symbol: ?ToggleDocking@CDockContext@@UEAAXXZ
extern "C" void impl__ToggleDocking_CDockContext__UEAAXXZ(void* pThis) {
    auto& context = Context(pThis);
    CControlBar* bar = context.m_pBar;
    CFrameWnd* site = context.m_pDockSite;
    if (!site) return;

    if (impl__IsFloating_CControlBar__QEBAHXZ(bar)) {
        // Back to the last place. The frame knows it when the user has not
        // dragged the bar to a dock bar yet.
        RECT place = context.m_rectMRUDockPos;
        CControlBar* dockBar = nullptr;
        if (context.m_uMRUDockID) {
            dockBar = site->GetControlBar(context.m_uMRUDockID);
            if (!dockBar) impl__AfxThrowInvalidArgException__YAXXZ();
            ::MapWindowPoints(dockBar->m_hWnd, nullptr, reinterpret_cast<POINT*>(&place), 2);
        }
        site->ReDockControlBar(bar, reinterpret_cast<CDockBar*>(dockBar), &place);
        site->RecalcLayout(TRUE);
        return;
    }

    POINT position = context.m_ptMRUFloatPos;
    if (position.x < 0) {
        // It has not floated yet, so it gets a frame at its place in the dock bar.
        position = TopLeft(context.m_rectMRUDockPos);
        if (bar->m_pDockBar) ::ClientToScreen(static_cast<CControlBar*>(bar->m_pDockBar)->m_hWnd, &position);
    }
    site->FloatControlBar(bar, CPoint(position), context.m_dwMRUFloatStyle);
}

// Symbol: ?Track@CDockContext@@QEAAHXZ
extern "C" int impl__Track_CDockContext__QEAAHXZ(void* pThis) {
    return TrackMouse(Context(pThis));
}

// Symbol: ?UpdateState@CDockContext@@QEAAXPEAHH@Z
extern "C" void impl__UpdateState_CDockContext__QEAAXPEAHH_Z(void* pThis, int* pFlag, int bNewValue) {
    SetKeyState(Context(pThis), *pFlag, bNewValue);
}
