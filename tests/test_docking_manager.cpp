// The docking manager of a frame: lists of panes and mini frames, geometry, hiding, preview and docking.
#include <afxwin.h>
#include <afxcontrolbars.h>
#include <cstdio>

#include <cstdio>
#include <cstring>
namespace diag {
inline LONG CALLBACK Report(EXCEPTION_POINTERS* info) {
    const DWORD code = info->ExceptionRecord->ExceptionCode;
    if (code != 0xc0000005 && code != 0xe06d7363 && code != 0xc0000374 && code != 0xc0000409 && code != 0xc00000fd) return 0;
    void* frames[40]; const int count = ::RtlCaptureStackBackTrace(0, 40, frames, nullptr);
    std::printf("DIAG exception %lx at %p kind %llx address %llx\n", code, info->ExceptionRecord->ExceptionAddress, (unsigned long long)info->ExceptionRecord->ExceptionInformation[0], (unsigned long long)info->ExceptionRecord->ExceptionInformation[1]);
    for (int i = 0; i < count; ++i) { HMODULE m = nullptr; char name[MAX_PATH] = ""; ::GetModuleHandleExA(6, (LPCSTR)frames[i], &m); ::GetModuleFileNameA(m, name, MAX_PATH); const char* s = std::strrchr(name, '\\'); std::printf("DIAG   %s+%llx\n", s ? s + 1 : name, (unsigned long long)((char*)frames[i] - (char*)m)); }
    std::fflush(stdout); return 0;
}
struct Install { Install() { std::setvbuf(stdout, nullptr, _IONBF, 0); ::AddVectoredExceptionHandler(1, Report); } }; static Install install;
}

static int failures = 0;
#define CHECK_(condition) do { if (!(condition)) { ++failures; std::printf("line %d: %s\n", __LINE__, #condition); } } while (0)
#define CHECK(...) do { std::printf("DIAG line %d\n", __LINE__); CHECK_((__VA_ARGS__)); } while (0)

struct App : CWinAppEx {
    App() { SetRegistryKey(L"OpenMFC tests"); }
    BOOL InitInstance() override { return TRUE; }
} app;

struct Manager : CDockingManager {
    using CDockingManager::AlignByRect;
    using CDockingManager::m_lstControlBars;
    using CDockingManager::m_lstHiddenMDITabbedBars;
};

struct Frame : CFrameWndEx {
    Manager& Docking() { return static_cast<Manager&>(m_dockManager); }
};

struct Pane : CDockablePane {
    void Open(CWnd& owner, UINT id) {
        CHECK(Create(L"pane", &owner, CRect(0, 0, 150, 150), TRUE, id,
            WS_CHILD | WS_VISIBLE | WS_CLIPSIBLINGS | WS_CLIPCHILDREN | CBRS_LEFT | CBRS_FLOAT_MULTI));
        EnableDocking(CBRS_ALIGN_ANY);
    }
};

struct ToolBar : CMFCToolBar {
    int undocked = 0, dockedInRect = 0;
    void UndockPane(BOOL delay) override {
        undocked += delay ? 1 : 0;
        CMFCToolBar::UndockPane(delay);
    }
    BOOL DockPane(CBasePane* target, LPCRECT rect, AFX_DOCK_METHOD method) override {
        dockedInRect += method == DM_RECT ? 1 : 0;
        return CMFCToolBar::DockPane(target, rect, method);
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
    auto& manager = frame.Docking();
    frame.EnableDocking(CBRS_ALIGN_ANY);
    frame.ShowWindow(SW_SHOWNOACTIVATE);

    ToolBar bar;
    CHECK(bar.Create(&frame, AFX_DEFAULT_TOOLBAR_STYLE, 501));
    bar.EnableDocking(CBRS_ALIGN_ANY);
    frame.DockPane(&bar);
    CHECK(bar.undocked == 1 && bar.dockedInRect == 1);
    CHECK(manager.FindDockSite(CBRS_ALIGN_TOP, TRUE) != nullptr);
    CHECK(manager.FindDockSiteByPane(&bar) == manager.FindDockSite(CBRS_ALIGN_TOP, TRUE));

    Pane left, floating;
    left.Open(frame, 101);
    floating.Open(frame, 102);
    frame.DockPane(&left);
    frame.DockPane(&floating);
    floating.FloatPane(CRect(300, 150, 550, 350));
    Pump();
    CHECK(manager.FindPaneByID(101) == &left && manager.FindPaneByID(501) == &bar);
    CHECK(manager.FindPaneByID(9999) == nullptr);

    CObList panes;
    manager.GetPaneList(panes, TRUE, RUNTIME_CLASS(CMFCToolBar), TRUE);
    CHECK(panes.GetCount() == 1 && panes.GetHead() == &bar);
    panes.RemoveAll();
    manager.GetPaneList(panes, TRUE, nullptr, TRUE);
    CHECK(panes.Find(&left) && panes.Find(&floating) && panes.Find(&bar));

    auto* mini = floating.GetParentMiniFrame();
    CHECK(mini && manager.GetMiniFrames().Find(mini));
    if (mini) {
        const auto count = manager.GetMiniFrames().GetCount();
        CHECK(manager.RemoveMiniFrame(mini) && !manager.RemoveMiniFrame(mini));
        CHECK(manager.GetMiniFrames().GetCount() == count - 1);
        CHECK(manager.AddMiniFrame(mini) && !manager.AddMiniFrame(mini));

        // An embedded object takes the place of the toolbars only.
        manager.ShowPanes(FALSE);
        CHECK(left.IsWindowVisible() && !bar.IsWindowVisible() && mini->IsWindowVisible());
        manager.ShowPanes(TRUE);
        CHECK(left.IsWindowVisible() && bar.IsWindowVisible() && mini->IsWindowVisible());
    }

    CPrintPreviewState state;
    manager.SetPrintPreviewMode(TRUE, &state);
    CHECK(manager.IsPrintPreviewValid());
    CHECK(!left.IsWindowVisible() && !bar.IsWindowVisible());
    manager.SetPrintPreviewMode(FALSE, &state);
    CHECK(left.IsWindowVisible() && bar.IsWindowVisible());

    // Geometry.
    CRect aligned(10, 20, 40, 80);
    manager.AlignByRect(CRect(100, 200, 300, 600), aligned, CBRS_ALIGN_LEFT, TRUE, FALSE);
    CHECK(aligned.left == 100);
    CRect bounds;
    frame.GetClientRect(bounds);
    frame.ClientToScreen(bounds);
    DWORD side = 0;
    BOOL outer = FALSE;
    CHECK(manager.IsPointNearDockSite(CPoint(bounds.left - 2, bounds.CenterPoint().y), side, outer));
    CHECK(side == CBRS_ALIGN_LEFT);
    CHECK(!manager.IsPointNearDockSite(CPoint(bounds.left - 300, bounds.top - 300), side, outer));

    CHECK(manager.m_lstHiddenMDITabbedBars.IsEmpty());
    manager.AddHiddenMDITabbedBar(&left);
    CHECK(manager.m_lstHiddenMDITabbedBars.GetCount() == 1);
    manager.RemoveHiddenMDITabbedBar(&left);
    CHECK(manager.m_lstHiddenMDITabbedBars.IsEmpty());

    // The menu of panes.
    CMenu menu;
    CHECK(menu.CreatePopupMenu());
    manager.EnablePaneContextMenu(TRUE, 777, L"Customize", FALSE);
    manager.BuildPanesMenu(menu, TRUE);
    CHECK(menu.GetMenuState(501, MF_BYCOMMAND) != UINT(-1) && menu.GetMenuState(101, MF_BYCOMMAND) == UINT(-1));
    CMenu all;
    CHECK(all.CreatePopupMenu());
    manager.BuildPanesMenu(all, FALSE);
    CHECK(all.GetMenuState(501, MF_BYCOMMAND) != UINT(-1) && all.GetMenuState(101, MF_BYCOMMAND) != UINT(-1));

    Pane extra;
    extra.Open(frame, 103);
    CHECK(manager.AddPane(&extra) && !manager.AddPane(&extra));
    CHECK(manager.m_lstControlBars.GetTail() == &extra);
    manager.RemovePaneFromDockManager(&extra, FALSE, FALSE, FALSE, nullptr);
    CHECK(!manager.m_lstControlBars.Find(&extra) && ::IsWindow(extra.m_hWnd));

    std::printf("docking manager: %d failures\n", failures);
    ::TerminateProcess(::GetCurrentProcess(), failures ? 1 : 0);
}
