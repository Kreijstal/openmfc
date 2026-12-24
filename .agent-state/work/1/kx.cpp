// Docking from end to end: where the panes and the view of a frame are after docking, hiding, floating,
// automatic hiding and dragging in the three docking modes.
// Runs with OpenMFC and with Microsoft's DLL.
#include <afxwin.h>
#include <afxext.h>
#include <afxcontrolbars.h>
#include <stdio.h>

namespace {
int failures = 0;
#define CHECK(condition) \
    do { if (!(condition)) { ++failures; printf("FAILED line %d: %s\n", __LINE__, #condition); } } while (0)

class App : public CWinAppEx {
public:
    App() { SetRegistryKey(L"OpenMfcDockingLayoutTest"); }
} app;

class Pane : public CDockablePane {
public:
    using CDockablePane::Dock;
    BOOL Make(CWnd& parent, LPCWSTR name, UINT id, CSize size = CSize(150, 120), DWORD side = CBRS_LEFT) {
        const BOOL created = Create(name, &parent, CRect(CPoint(0, 0), size), TRUE, id,
            WS_CHILD | WS_VISIBLE | WS_CLIPSIBLINGS | WS_CLIPCHILDREN | side | CBRS_FLOAT_MULTI);
        EnableDocking(CBRS_ALIGN_ANY);
        return created;
    }
};

class Frame : public CFrameWndEx {
public:
    CWnd view;
    CSize client;

    BOOL Make() {
        if (!Create(nullptr, L"Docking layout test", WS_OVERLAPPEDWINDOW, CRect(20, 20, 820, 620)) ||
            !view.Create(AfxRegisterWndClass(0), L"", WS_CHILD | WS_VISIBLE, CRect(0, 0, 1, 1), this, AFX_IDW_PANE_FIRST)) return FALSE;
        EnableDocking(CBRS_ALIGN_ANY);
        EnableAutoHidePanes(CBRS_ALIGN_ANY);
        ShowWindow(SW_SHOW);
        SetForegroundWindow();
        CRect bounds;
        GetClientRect(bounds);
        client = bounds.Size();
        RecalcLayout();
        return TRUE;
    }
    CRect Place(const CWnd& window) const {
        CRect bounds;
        window.GetWindowRect(bounds);
        ScreenToClient(bounds);
        return bounds;
    }
    CPoint Screen(int x, int y) const {
        CPoint point(x, y);
        ClientToScreen(&point);
        return point;
    }
protected:
    void PostNcDestroy() override {}
};

void Pump() {
    MSG message;
    for (int i = 0; i < 100 && ::PeekMessage(&message, nullptr, 0, 0, PM_REMOVE); ++i) {
        ::TranslateMessage(&message);
        ::DispatchMessage(&message);
    }
}

constexpr int divider = 4;

void CheckEdges(Frame& frame, Pane& left, Pane& right, Pane& bottom) {
    CHECK(left.DockToFrameWindow(CBRS_ALIGN_LEFT) && right.DockToFrameWindow(CBRS_ALIGN_RIGHT) && bottom.DockToFrameWindow(CBRS_ALIGN_BOTTOM));
    const int width = frame.client.cx, height = frame.client.cy;
    CHECK(frame.Place(left) == CRect(0, 0, 150, height));
    CHECK(frame.Place(right) == CRect(width - 150, 0, width, height));
    CHECK(frame.Place(bottom) == CRect(154, height - 120, width - 154, height));
    const CRect view(154, 0, width - 154, height - 124);
    CHECK(frame.Place(frame.view) == view);

    // A hidden pane gives its space to the others and gets it back.
    left.ShowPane(FALSE, FALSE, FALSE);
    CHECK(frame.Place(frame.view) == CRect(0, 0, width - 154, height - 124) && frame.Place(bottom).left == 0);
    CHECK(!left.GetDefaultPaneDivider()->IsWindowVisible());
    left.ShowPane(TRUE, FALSE, FALSE);
    CHECK(frame.Place(frame.view) == view && frame.Place(left).Width() == 150 && left.GetDefaultPaneDivider()->IsWindowVisible());

    // So does a floating one. It returns to its place, not into a group.
    CHECK(bottom.FloatPane(CRect(300, 300, 500, 450), DM_SHOW, true));
    CHECK(bottom.GetParentMiniFrame() && frame.Place(frame.view).bottom == height);
    CHECK(!bottom.Dock(nullptr, nullptr, DM_UNKNOWN) && bottom.GetParentMiniFrame());
    CHECK(bottom.Dock(nullptr, nullptr, DM_DBL_CLICK) && !bottom.GetParentMiniFrame());
    CHECK(frame.Place(bottom) == CRect(154, height - 120, width - 154, height) && !bottom.IsTabbed());
}

void CheckContainers(Frame& frame, Pane& left, Pane& right, Pane& bottom) {
    const int height = frame.client.cy;
    // Two panes beside each other share the space.
    CHECK(bottom.DockToWindow(&left, CBRS_ALIGN_BOTTOM));
    CRect upper = frame.Place(left), lower = frame.Place(bottom);
    CHECK(upper.TopLeft() == CPoint(0, 0) && upper.Width() == 150 && lower.Width() == 150 && lower.bottom == height);
    CHECK(lower.top == upper.bottom + divider && bottom.GetDefaultPaneDivider() == left.GetDefaultPaneDivider());
    left.ShowPane(FALSE, FALSE, FALSE);
    CHECK(frame.Place(bottom) == CRect(0, 0, 150, height));
    left.ShowPane(TRUE, FALSE, FALSE);
    CHECK(frame.Place(left).top == 0 && frame.Place(bottom).bottom == height && frame.Place(bottom).top == frame.Place(left).bottom + divider);

    // The floated pane docks back beside the other one.
    lower = frame.Place(bottom);
    CHECK(bottom.FloatPane(CRect(300, 300, 500, 450), DM_SHOW, true) && frame.Place(left) == CRect(0, 0, 150, height));
    CHECK(bottom.Dock(nullptr, nullptr, DM_DBL_CLICK) && !bottom.IsTabbed());
    CHECK(frame.Place(bottom).left == 0 && frame.Place(bottom).top == frame.Place(left).bottom + divider);

    // Tabs
    CDockablePane* group = nullptr;
    CHECK(right.AttachToTabWnd(&left, DM_SHOW, TRUE, &group) == &right && group && group->IsKindOf(RUNTIME_CLASS(CTabbedPane)));
    CHECK(frame.Place(*group).TopLeft() == CPoint(0, 0) && frame.Place(*group).Width() == 150 && group->GetDefaultPaneDivider());
    CHECK(frame.Place(frame.view).right == frame.client.cx);
    CHECK(static_cast<CTabbedPane*>(group)->DetachPane(&right) && right.GetParentMiniFrame() && !left.IsTabbed());
    CHECK(frame.Place(left).TopLeft() == CPoint(0, 0) && frame.Place(left).Width() == 150);
    CHECK(bottom.DockToFrameWindow(CBRS_ALIGN_BOTTOM) && right.DockToFrameWindow(CBRS_ALIGN_RIGHT));
}

void CheckDockPane(Frame& frame) {
    // The frame docks a pane at the side of its style, or at that of the dock bar.
    Pane top, other;
    CHECK(top.Make(frame, L"Top", 120, CSize(150, 60), CBRS_TOP) && other.Make(frame, L"Other", 121, CSize(50, 60), CBRS_BOTTOM));
    frame.DockPane(&top);
    CHECK((top.GetCurrentAlignment() & CBRS_ALIGN_ANY) == CBRS_ALIGN_TOP && frame.Place(top).Height() == 60);
    frame.DockPane(&other, AFX_IDW_DOCKBAR_RIGHT);
{CRect r=frame.Place(other);printf("other al %x %d %d %d %d\n",other.GetCurrentAlignment(),r.left,r.top,r.right,r.bottom);}
    CHECK(!frame.DockPaneLeftOf(&top, &other));   // only for toolbars
    top.DestroyWindow();
    other.DestroyWindow();
    frame.RecalcLayout();
}

void CheckAutoHide(Frame& frame, Pane& left, Pane& bottom) {
    const CRect view = frame.Place(frame.view), docked = frame.Place(left);
    left.SetAutoHideMode(TRUE, CBRS_ALIGN_LEFT, nullptr, FALSE);
    CHECK(left.IsAutoHideMode() && !left.IsWindowVisible());
    // The strip with the button needs space, and the hidden pane ends there.
    const int strip = frame.Place(frame.view).left;
    CHECK(strip > 0 && strip < 40 && frame.Place(bottom).left == strip && frame.Place(left).right == strip);
    bottom.SetAutoHideMode(TRUE, CBRS_ALIGN_BOTTOM, nullptr, FALSE);
    CHECK(frame.Place(frame.view).left == strip && frame.Place(frame.view).bottom < frame.client.cy);
    CHECK(frame.Place(bottom).left == strip);
    bottom.SetAutoHideMode(FALSE, CBRS_ALIGN_BOTTOM, nullptr, FALSE);
    left.SetAutoHideMode(FALSE, CBRS_ALIGN_LEFT, nullptr, FALSE);
    CHECK(frame.Place(frame.view) == view && frame.Place(left) == docked);
}

// Moves a floating frame like the user does. The frame looks at the position of the mouse.
class Drag {
public:
    Drag(const Frame& frame, Pane& pane) : frame_(frame), mini_(pane.GetParentMiniFrame()->m_hWnd) {
        CRect bounds;
        ::GetWindowRect(mini_, bounds);
        Send(WM_LBUTTONDOWN, bounds.TopLeft() + CPoint(30, 10));
    }
    void To(int x, int y) {
        // The guides follow a move of the frame.
        Send(WM_MOUSEMOVE, frame_.Screen(x - 1, y));
        Send(WM_MOUSEMOVE, frame_.Screen(x, y));
    }
    void Drop() {
        CPoint point;
        ::GetCursorPos(&point);
        Send(WM_LBUTTONUP, point);
        Pump();
    }
private:
    void Send(UINT message, CPoint point) {
        if (!::IsWindow(mini_)) return;
        ::SetCursorPos(point.x, point.y);
        ::ScreenToClient(mini_, &point);
        ::SendMessage(mini_, message, message == WM_LBUTTONUP ? 0 : MK_LBUTTON, MAKELPARAM(point.x, point.y));
    }
    const Frame& frame_;
    HWND mini_;
};

void CheckDragging(Frame& frame, Pane& left, Pane& right, Pane& bottom) {
    const int height = frame.client.cy;
    CDockingManager::SetDockingMode(DT_STANDARD);
    CHECK(left.FloatPane(CRect(300, 250, 450, 370), DM_SHOW, true));
    Pump();
    {
        Drag drag(frame, left);
        drag.To(300, 100);
        CRect before, after;
        left.GetParentMiniFrame()->GetWindowRect(before);
        drag.To(3, 200);
        left.GetParentMiniFrame()->GetWindowRect(after);
        CHECK(before == after);   // only an outline moves
        drag.Drop();
    }
    CHECK(!left.GetParentMiniFrame() && frame.Place(left).TopLeft() == CPoint(0, 0));
    CHECK((left.GetCurrentAlignment() & CBRS_ALIGN_ANY) == CBRS_ALIGN_LEFT);
    CHECK(frame.Place(frame.view).left == frame.Place(left).right + divider);

    CDockingManager::SetDockingMode(DT_IMMEDIATE);
    CHECK(left.FloatPane(CRect(300, 250, 450, 370), DM_SHOW, true));
    Pump();
    {
        // The frame moves at once. It docks only after some time.
        Drag drag(frame, left);
        drag.To(300, 100);
        CRect bounds;
        left.GetParentMiniFrame()->GetWindowRect(bounds);
        CHECK(bounds.TopLeft() == frame.Screen(300 - 30, 100 - 10));
        drag.Drop();
    }
    CHECK(left.GetParentMiniFrame() != nullptr);

    // The frame docks at the guide under the mouse.
    CDockingManager::SetDockingMode(DT_SMART);
    const CRect view = frame.Place(frame.view), target = frame.Place(right);
    {
        Drag drag(frame, left);
        drag.To(view.CenterPoint().x, view.CenterPoint().y);
        drag.To(31, height / 2);
        drag.Drop();
    }
    CHECK(!left.GetParentMiniFrame() && frame.Place(left).TopLeft() == CPoint(0, 0) && frame.Place(left).bottom == height);

    CHECK(left.FloatPane(CRect(300, 250, 450, 370), DM_SHOW, true));
    Pump();
    {
        Drag drag(frame, left);
        drag.To(target.CenterPoint().x, target.CenterPoint().y - 1);
        drag.To(target.CenterPoint().x, target.CenterPoint().y);
        drag.Drop();
    }
    CHECK(left.IsTabbed() && left.GetParentTabbedPane() == right.GetParentTabbedPane());
    if (left.IsTabbed()) CHECK(frame.Place(*left.GetParentTabbedPane()) == target);
    CDockingManager::SetDockingMode(DT_STANDARD);
}
}

int main() {
    setvbuf(stdout, nullptr, _IONBF, 0);
    if (!AfxWinInit(::GetModuleHandle(nullptr), nullptr, L"", 0) || !AfxOleInit()) return 1;
    app.InitInstance();
    CDockingManager::SetDockingMode(DT_STANDARD);
    Frame& frame = *new Frame;
    CHECK(frame.Make());
    app.m_pMainWnd = &frame;
    Pump();
    Pane left, right, bottom;
    CHECK(left.Make(frame, L"Left", 100) && right.Make(frame, L"Right", 101) && bottom.Make(frame, L"Bottom", 102));
    CheckEdges(frame, left, right, bottom);
    CheckContainers(frame, left, right, bottom);
    CheckDockPane(frame);
    CheckAutoHide(frame, left, bottom);
    CheckDragging(frame, left, right, bottom);
    if (failures) printf("%d checks failed\n", failures);
    else puts("Docking layout tests passed");
    ::TerminateProcess(::GetCurrentProcess(), failures ? 1 : 0);
}
