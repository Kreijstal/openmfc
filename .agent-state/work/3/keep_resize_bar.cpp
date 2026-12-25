// COleResizeBar: the border of an object that is edited in place. Layout,
// cursor and dragging of its handles. Runs against either library.
#include <afxwin.h>
#include <afxext.h>
#include <afxole.h>
#include <afxpriv.h>

#include <cstdio>
#include <vector>

namespace {
#define CHECK(test) do { if (!(test)) { std::printf("failed line %d: %s\n", __LINE__, #test); ::TerminateProcess(::GetCurrentProcess(), 1); } } while (0)

class App : public CWinApp {} app;

class Frame : public CFrameWnd {
public:
    void PostNcDestroy() override {}
};

class Parent : public CWnd {
public:
    LRESULT WindowProc(UINT message, WPARAM wp, LPARAM lp) override {
        if (message == WM_SIZECHILD) {
            ++count;
            id = static_cast<UINT>(wp);
            wanted = *reinterpret_cast<const RECT*>(lp);
            return 0;
        }
        return CWnd::WindowProc(message, wp, lp);
    }
    int count = 0;
    UINT id = 0;
    CRect wanted;
};

class Bar : public COleResizeBar {
public:
    using COleResizeBar::m_tracker;
};

LRESULT CALLBACK MouseHook(int code, WPARAM wp, LPARAM lp) {
    // Only the posted mouse messages count.
    auto* message = reinterpret_cast<MSG*>(lp);
    if (code == HC_ACTION && wp == PM_REMOVE && message->message == WM_MOUSEMOVE && !(message->wParam & MK_XBUTTON2))
        message->message = WM_NULL;
    return ::CallNextHookEx(nullptr, code, wp, lp);
}

void Drag(Bar& bar, CPoint from, CPoint to, bool cancel = false) {
    MSG message;
    while (::PeekMessageW(&message, nullptr, 0, 0, PM_REMOVE)) ::DispatchMessageW(&message);
    bar.PostMessage(WM_MOUSEMOVE, MK_LBUTTON | MK_XBUTTON2, MAKELPARAM((from.x + to.x) / 2, (from.y + to.y) / 2));
    bar.PostMessage(WM_MOUSEMOVE, MK_LBUTTON | MK_XBUTTON2, MAKELPARAM(to.x, to.y));
    if (cancel) bar.PostMessage(WM_KEYDOWN, VK_ESCAPE, 0);
    else bar.PostMessage(WM_LBUTTONUP, 0, MAKELPARAM(to.x, to.y));
    bar.SendMessage(WM_LBUTTONDOWN, MK_LBUTTON, MAKELPARAM(from.x, from.y));
    CHECK(!::GetCapture());
}

CRect PositionIn(const CWnd& window, const CWnd& parent) {
    CRect rect;
    window.GetWindowRect(&rect);
    parent.ScreenToClient(&rect);
    return rect;
}
}  // namespace

int main() {
    ::setvbuf(stdout, nullptr, _IONBF, 0);
    CHECK(::AfxWinInit(::GetModuleHandleW(nullptr), nullptr, ::GetCommandLineW(), 0) && ::AfxOleInit());
    CHECK(::SetWindowsHookExW(WH_GETMESSAGE, MouseHook, nullptr, ::GetCurrentThreadId()));

    Frame frame;
    CHECK(frame.Create(nullptr, L"in place", WS_OVERLAPPEDWINDOW, CRect(60, 60, 660, 460)));
    Parent parent;
    CHECK(parent.CreateEx(0, ::AfxRegisterWndClass(0), nullptr, WS_CHILD | WS_VISIBLE, CRect(10, 10, 410, 310), &frame, 5));
    frame.ShowWindow(SW_SHOWNOACTIVATE);

    Bar bar;
    CHECK(bar.m_tracker.m_nStyle == (CRectTracker::solidLine | CRectTracker::hatchedBorder | CRectTracker::resizeOutside));
    const int handle = bar.m_tracker.m_nHandleSize;
    CHECK(handle > 0);
    CHECK(bar.Create(&parent) && bar.GetDlgCtrlID() == AFX_IDW_RESIZE_BAR);

    // The other windows of the frame get the space inside the handles.
    AFX_SIZEPARENTPARAMS layout{};
    layout.hDWP = ::BeginDeferWindowPos(1);
    layout.rect = CRect(50, 40, 250, 140);
    CHECK(bar.SendMessage(WM_SIZEPARENT, 0, reinterpret_cast<LPARAM>(&layout)) == 0);
    CHECK(::EndDeferWindowPos(layout.hDWP));
    CHECK(CRect(layout.rect) == CRect(50 + handle, 40 + handle, 250 - handle, 140 - handle));
    CHECK(PositionIn(bar, parent) == CRect(50, 40, 250, 140));
    CHECK(bar.m_tracker.m_rect == CRect(handle, handle, 200 - handle, 100 - handle));
    layout.hDWP = nullptr;    // Only the space is wanted.
    layout.rect = CRect(0, 0, 100, 100);
    bar.SendMessage(WM_SIZEPARENT, 0, reinterpret_cast<LPARAM>(&layout));
    CHECK(CRect(layout.rect) == CRect(handle, handle, 100 - handle, 100 - handle));
    CHECK(PositionIn(bar, parent) == CRect(50, 40, 250, 140));

    CClientDC dc(&bar);
    CHECK(bar.SendMessage(WM_ERASEBKGND, reinterpret_cast<WPARAM>(dc.m_hDC)) == TRUE);
    bar.OnUpdateCmdUI(&frame, TRUE);
    CHECK(bar.IsWindowEnabled());

    // The new rectangle is one of the owner, without the handles.
    const CRect inside(50 + handle, 40 + handle, 250 - handle, 140 - handle);
    const CPoint corner(199, 99);
    Drag(bar, corner, corner + CSize(30, 20));
    CHECK(parent.count == 1 && parent.id == AFX_IDW_RESIZE_BAR);
    CHECK(parent.wanted == CRect(inside.left, inside.top, inside.right + 30, inside.bottom + 20));
    CHECK(bar.m_tracker.m_rect == CRect(handle, handle, 200 - handle, 100 - handle));
    Drag(bar, CPoint(1, 1), CPoint(-20, 6));
    CHECK(parent.count == 2 && parent.wanted == CRect(inside.left - 21, inside.top + 5, inside.right, inside.bottom));
    Drag(bar, CPoint(100, 50), CPoint(110, 40));
    CHECK(parent.count == 3 && parent.wanted == inside + CSize(10, -10));
    // It does not turn over.
    Drag(bar, corner, CPoint(-300, -300));
    CHECK(parent.count == 4 && parent.wanted.TopLeft() == inside.TopLeft());
    CHECK(parent.wanted.Size() == bar.m_tracker.m_sizeMin);
    Drag(bar, corner, corner + CSize(30, 20), true);
    Drag(bar, corner, corner);
    CHECK(parent.count == 4);

    Parent owner;
    CHECK(owner.Create(L"STATIC", nullptr, WS_CHILD, CRect(0, 0, 10, 10), &frame, 6));
    bar.SetOwner(&owner);
    Drag(bar, corner, corner + CSize(30, 20));
    CHECK(parent.count == 4 && owner.count == 1);
    CHECK(owner.wanted.TopLeft() == inside.TopLeft() + CSize(10, 10));
    bar.SetOwner(nullptr);

    bar.DestroyWindow();
    owner.DestroyWindow();
    parent.DestroyWindow();
    frame.DestroyWindow();
    std::puts("resize bar tests passed");
    ::TerminateProcess(::GetCurrentProcess(), 0);
}
