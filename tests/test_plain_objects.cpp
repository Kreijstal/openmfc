// Library objects without an application class. Every virtual call below goes
// through the vtable that the library installed, using the slot numbers that the
// compiler took from the public headers.
#define _AFX_NOFORCE_LIBS
#define _ATL_NO_DEFAULT_LIBS
#include <afxwin.h>
#include <afxext.h>
#include <afxole.h>
#include <afxcontrolbars.h>
#include <cstdio>

namespace {
int failures = 0;
#define CHECK(test) do { if (!(test)) { ++failures; std::printf("FAIL line %d: %s\n", __LINE__, #test); } } while (0)

struct Frame : CFrameWndEx { void PostNcDestroy() override {} };

void CheckToolBars(Frame& frame) {
    auto& bar = *new CMFCToolBar;
    CHECK(bar.Create(&frame, WS_CHILD | WS_VISIBLE | CBRS_TOP, 555));
    CHECK(bar.InsertButton(CMFCToolBarButton(7, -1, L"Button")) == 0 && bar.GetCount() == 1);
    CHECK(bar.IsDocked() && !bar.IsFloating() && bar.IsHorizontal() && bar.CanBeClosed());
    CHECK(!bar.IsResourceChanged() && bar.GetRowHeight() > 0 && bar.GetColumnWidth() > 0);
    bar.EnableDocking(CBRS_ALIGN_ANY);
    CHECK(bar.GetEnabledAlignment() == CBRS_ALIGN_ANY);
    auto& menu = *new CMFCMenuBar;
    CHECK(menu.Create(&frame, WS_CHILD | WS_VISIBLE | CBRS_TOP, 556));
    CHECK(!menu.CanBeClosed() && !menu.AllowChangeTextLabels());

    CMFCToolBarComboBoxButton combo(9, -1);
    CHECK(combo.AddItem(L"one") == 0 && combo.GetCount() == 1 && combo.GetPrompt().IsEmpty() && !combo.GetEditCtrl());
}

void CheckPanes(Frame& frame) {
    auto& pane = *new CDockablePane;
    CHECK(pane.Create(L"Pane", &frame, CRect(0, 0, 100, 100), TRUE, 557,
        WS_CHILD | WS_VISIBLE | CBRS_LEFT | CBRS_FLOAT_MULTI));
    pane.EnableDocking(CBRS_ALIGN_ANY);
    frame.DockPane(&pane);
    frame.RecalcLayout();
    CHECK(pane.CanBeClosed() && pane.IsResizable() && !pane.IsAutoHideMode() && !pane.IsHorizontal());
    CHECK((pane.GetPaneStyle() & CBRS_ALIGN_ANY) == CBRS_ALIGN_LEFT);
    CRect client, bounds;
    frame.GetClientRect(client);
    pane.GetWindowRect(bounds);
    frame.ScreenToClient(bounds);
    CHECK(bounds.left == 0 && bounds.right < client.right / 2);
    pane.SetMinSize(CSize(30, 40));
    CSize size;
    pane.GetMinSize(size);
    CHECK(size == CSize(30, 40));

    auto& tasks = *new CMFCTasksPane;
    CHECK(tasks.Create(L"Tasks", &frame, CRect(0, 0, 150, 200), TRUE, 558, WS_CHILD | WS_VISIBLE | CBRS_LEFT));
}

void CheckControls(Frame& frame) {
    auto& tabs = *new CMFCTabCtrl;
    CHECK(tabs.Create(CMFCTabCtrl::STYLE_3D, CRect(0, 0, 200, 100), &frame, 600));
    auto* first = new CWnd;
    auto* second = new CWnd;
    CHECK(first->Create(L"STATIC", L"", WS_CHILD, CRect(0, 0, 5, 5), &tabs, 1));
    CHECK(second->Create(L"STATIC", L"", WS_CHILD, CRect(0, 0, 5, 5), &tabs, 2));
    tabs.AddTab(first, L"One");
    tabs.AddTab(second, L"Two");
    CString label;
    CHECK(tabs.GetTabsNum() == 2 && tabs.GetActiveTab() == 0 && tabs.GetTabLabel(1, label) && label == L"Two");
    CHECK(tabs.SetActiveTab(1) && tabs.GetActiveTab() == 1 && tabs.GetActiveWnd() == second);

    auto& button = *new CMFCButton;
    CHECK(button.Create(L"x", WS_CHILD | WS_VISIBLE, CRect(0, 0, 30, 20), &frame, 601));
    auto& grid = *new CMFCPropertyGridCtrl;
    CHECK(grid.Create(WS_CHILD | WS_VISIBLE, CRect(0, 0, 100, 100), &frame, 602));
    auto& property = *new CMFCPropertyGridProperty(CString(L"Name"), COleVariant(L"value"), L"Description");
    CHECK(property.FormatProperty() == L"value");
    auto& popup = *new CMFCPopupMenu;
    CHECK(popup.GetMenuBar() && !popup.InCommand());
}
}

int main() {
    struct App : CWinAppEx {
        using CWinApp::SetRegistryKey;
        using CWinAppEx::m_bSaveState;
    } app;
    CHECK(AfxWinInit(::GetModuleHandleW(nullptr), nullptr, ::GetCommandLineW(), SW_SHOW));
    app.SetRegistryKey(L"OpenMFC-PlainObjects");
    app.m_bSaveState = FALSE;
    CHECK(app.InitTooltipManager());
    CHECK(!app.SupportsRestartManager() && !app.SupportsAutosaveAtInterval());
    CMFCVisualManager::SetDefaultManager(RUNTIME_CLASS(CMFCVisualManager));
    auto& frame = *new Frame;
    app.m_pMainWnd = &frame;
    CHECK(frame.Create(nullptr, L"Plain", WS_OVERLAPPEDWINDOW, CRect(0, 0, 600, 400)));
    CHECK(frame.EnableDocking(CBRS_ALIGN_ANY));
    frame.ShowWindow(SW_SHOW);
    CheckToolBars(frame);
    CheckPanes(frame);
    CheckControls(frame);
    CHECK(CMFCVisualManager::GetInstance()->GetPopupMenuBorderSize() > 0);
    if (!failures) std::puts("Plain object tests passed");
    std::fflush(stdout);
    // The windows stay open; their teardown is not part of this test.
    ::ExitProcess(failures ? 1 : 0);
}
