// Floating frames with several panes: joining, hiding, tabs, docking back and restoring a layout.
#include <afxwin.h>
#include <afxcontrolbars.h>
#include <cstdio>
#include <initializer_list>
static int failures = 0;
#define CHECK(condition) do { if (!(condition)) { ++failures; std::printf("line %d: %s\n", __LINE__, #condition); } } while (0)

struct App : CWinAppEx {
    App() { SetRegistryKey(L"OpenMFC tests"); }
    BOOL InitInstance() override { return TRUE; }
} app;

struct Frame : CFrameWndEx {
    CDockingManager& Manager() { return m_dockManager; }
};

struct MiniFrame : CMultiPaneFrameWnd {
    DECLARE_DYNCREATE(MiniFrame)
};
IMPLEMENT_DYNCREATE(MiniFrame, CMultiPaneFrameWnd)

struct Pane : CDockablePane {
    void Open(CWnd& owner, UINT id, LPCWSTR caption) {
        CHECK(Create(caption, &owner, CRect(0, 0, 150, 150), TRUE, id,
            WS_CHILD | WS_VISIBLE | WS_CLIPSIBLINGS | WS_CLIPCHILDREN | CBRS_LEFT | CBRS_FLOAT_MULTI));
        EnableDocking(CBRS_ALIGN_ANY);
        SetMiniFrameRTC(RUNTIME_CLASS(MiniFrame));
    }
    CMultiPaneFrameWnd* Floating() {
        return DYNAMIC_DOWNCAST(CMultiPaneFrameWnd, GetParentMiniFrame(TRUE));
    }
};

static void Pump() {
    MSG message;
    while (::PeekMessageW(&message, nullptr, 0, 0, PM_REMOVE)) {
        ::TranslateMessage(&message);
        ::DispatchMessageW(&message);
    }
}

int main() {
    std::setvbuf(stdout, nullptr, _IONBF, 0);
    if (!AfxWinInit(::GetModuleHandleW(nullptr), nullptr, L"", 0) || !AfxOleInit()) return 1;
    auto& frame = *new Frame;
    CHECK(frame.Create(nullptr, L"Frame", WS_OVERLAPPEDWINDOW, CRect(50, 50, 850, 650)));
    app.m_pMainWnd = &frame;
    frame.EnableDocking(CBRS_ALIGN_ANY);
    frame.ShowWindow(SW_SHOWNOACTIVATE);

    Pane one, two, three;
    one.Open(frame, 101, L"one");
    two.Open(frame, 102, L"two");
    three.Open(frame, 103, L"three");
    for (Pane* pane : {&one, &two, &three}) frame.DockPane(pane);
    Pump();

    one.FloatPane(CRect(300, 100, 600, 400));
    two.FloatPane(CRect(650, 100, 800, 300));
    Pump();
    auto* mini = one.Floating();
    CHECK(mini && two.Floating() && mini != two.Floating());
    if (mini) {
        CHECK(mini->GetVisiblePaneCount() == 1);
        CHECK(mini->GetFirstVisiblePane() == &one && mini->GetPane() == &one);
        CHECK(mini->CanBeAttached());

        // A second pane joins the frame at its lower edge.
        CRect bounds;
        one.GetWindowRect(bounds);
        ::SetCursorPos(bounds.CenterPoint().x, bounds.bottom - 5);
        mini->DockPane(&two);
        Pump();
        CHECK(two.Floating() == mini);
        CHECK(mini->GetVisiblePaneCount() == 2);

        const HWND window = mini->m_hWnd;
        one.ShowPane(FALSE, FALSE, FALSE);
        Pump();
        CHECK(mini->GetVisiblePaneCount() == 1);
        CHECK(mini->GetFirstVisiblePane() == &two && ::IsWindowVisible(window));
        one.ShowPane(TRUE, FALSE, FALSE);
        Pump();
        CHECK(mini->GetVisiblePaneCount() == 2);

        MINMAXINFO limits{};
        mini->SendMessageW(WM_GETMINMAXINFO, 0, reinterpret_cast<LPARAM>(&limits));
        CHECK(::IsWindow(window));

        // Double click: both panes return to the main frame and the empty frame goes away.
        mini->SendMessageW(WM_LBUTTONDBLCLK, 0, MAKELPARAM(3, 3));
        Pump();
        CHECK(::GetParent(one.m_hWnd) == frame.m_hWnd && ::GetParent(two.m_hWnd) == frame.m_hWnd);
        CHECK(!::IsWindow(window) || !::IsWindowVisible(window));
    }

    // Panes in tabs survive when a layout is loaded into the running program.
    CHECK(three.AttachToTabWnd(&two, DM_SHOW, TRUE, nullptr) != nullptr);
    Pump();
    CHECK(two.IsTabbed() && three.IsTabbed());
    auto& manager = frame.Manager();
    CHECK(manager.SaveState(L"KeepMultiPaneFrame", 1));
    CHECK(manager.LoadState(L"KeepMultiPaneFrame", 1));
    manager.SetDockState();
    Pump();
    CHECK(::IsWindow(one.m_hWnd) && ::IsWindow(two.m_hWnd) && ::IsWindow(three.m_hWnd));
    CHECK(two.IsTabbed() && three.IsTabbed());
    CHECK(two.GetParentTabbedPane() == three.GetParentTabbedPane());
    app.DelRegTree(HKEY_CURRENT_USER, L"Software\\OpenMFC tests");

    std::printf("multi pane frame: %d failures\n", failures);
    ::TerminateProcess(::GetCurrentProcess(), failures ? 1 : 0);
}
