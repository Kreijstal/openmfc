// SDK-inline frame state and imported menu handlers must share the same fields.
#define _AFX_NOFORCE_LIBS
#define _ATL_NO_DEFAULT_LIBS
#include <afxwin.h>
#include <afxcontrolbars.h>
#include <cstdio>
#include <cstdlib>

#define CHECK(condition) do { if (!(condition)) { \
    std::fprintf(stderr, "failed line %d: %s\n", __LINE__, #condition); std::exit(1); \
} } while (0)

struct Probe : CFrameWndEx {
    using CFrameWndEx::OnSetMenu;
    using CFrameWndEx::OnUpdatePaneMenu;
    using CFrameWndEx::OnUpdateFrameMenu;
};

void checkShellManager(CShellManager& shell) {
    static_assert(sizeof(CShellManager) == 0x18);
    auto* item = shell.CreateItem(6);
    CHECK(item && !item->mkid.cb);
    item->mkid.cb = 4;
    item->mkid.abID[0] = 0x35;
    CHECK(shell.GetItemSize(item) == 6 && shell.GetItemCount(item) == 1);
    auto* end = shell.GetNextItem(item);
    CHECK(end && !end->mkid.cb && shell.GetNextItem(end) == end);
    LPITEMIDLIST parent = nullptr;
    CHECK(shell.GetParentItem(end, parent) == -1);
    CHECK(shell.GetParentItem(item, parent) == 0 && parent && !parent->mkid.cb);
    shell.FreeItem(parent);
    auto* pair = shell.ConcatenateItem(item, item);
    CHECK(pair && shell.GetItemCount(pair) == 2);
    auto* triple = shell.ConcatenateItem(pair, item);
    CHECK(triple && shell.GetItemCount(triple) == 3 && shell.GetItemSize(triple) == 14);
    CHECK(shell.GetParentItem(triple, parent) == 2 && !memcmp(parent, pair, 10));
    auto* copy = shell.CopyItem(parent);
    CHECK(copy && copy != parent && !memcmp(copy, pair, 10));
    shell.FreeItem(copy);
    shell.FreeItem(parent);
    shell.FreeItem(triple);
    shell.FreeItem(pair);
    shell.FreeItem(item);
}

int main() {
    CHECK(AfxWinInit(GetModuleHandleW(nullptr), nullptr, GetCommandLineW(), SW_SHOW));
    static_assert(sizeof(CWinAppEx) == 0x1c8);
    static_assert(sizeof(CFrameWndEx) == 0x6f0);
    CWinAppEx app(TRUE);
    CHECK(app.IsResourceSmartUpdate());
    CHECK(app.GetDataVersionMajor() == -1 && app.GetDataVersionMinor() == -1);
    CHECK(app.GetDataVersion() == -1);
    CHECK(wcscmp(app.GetRegistryBase(), L"Workspace") == 0);
    CHECK(app.GetShellManager() && app.InitShellManager());
    checkShellManager(*app.GetShellManager());
    CHECK(app.InitMouseManager() && app.GetMouseManager() && !app.InitMouseManager());
    auto* mouse = app.GetMouseManager();
    CHECK(mouse->AddView(42, L"Document", 9));
    CHECK(mouse->GetViewIdByName(L"Document") == 42 && mouse->GetViewIconId(42) == 9);
    mouse->SetCommandForDblClk(42, 0x8030);
    CHECK(mouse->GetViewDblClickCommand(42) == 0x8030);
    CHECK(app.InitKeyboardManager() && app.GetKeyboardManager() && !app.InitKeyboardManager());
    CHECK(app.InitTooltipManager() && app.GetTooltipManager() && !app.InitTooltipManager());
    CHECK(app.InitContextMenuManager() && app.GetContextMenuManager() && !app.InitContextMenuManager());
    Probe frame;
    app.m_pMainWnd = &frame;
    HWND hwnd = ::CreateWindowExW(0, L"STATIC", L"Main", WS_OVERLAPPEDWINDOW, 10, 10, 350, 240,
        nullptr, nullptr, nullptr, nullptr);
    CHECK(hwnd && frame.Attach(hwnd));
    CHECK(!frame.IsMenuBarAvailable());
    frame.ShowFullScreen();
    CHECK(!frame.IsFullScreen());
    CCmdUI update;
    update.m_nID = 0x8130;
    update.m_bContinueRouting = FALSE;
    frame.OnUpdatePaneMenu(&update);
    CHECK(update.m_bContinueRouting);

    const auto primary = ::CreateMenu();
    const auto alternate = ::CreateMenu();
    CHECK(primary && alternate);
    CHECK(::AppendMenuW(primary, MF_STRING, 101, L"First") && ::AppendMenuW(alternate, MF_STRING, 102, L"Second"));
    CHECK(::SetMenu(hwnd, primary));
    CHECK(!frame.IsMenuBarAvailable());
    CHECK(!frame.OnSetMenu(alternate));
    {
        CMFCMenuBar menu;
        CHECK(menu.Create(&frame, WS_CHILD | WS_VISIBLE, 0x8100));
        CHECK(frame.GetMenuBar() == &menu && frame.IsMenuBarAvailable());
        CHECK(::GetMenu(hwnd) == nullptr);
        CHECK(menu.GetMenuItem(0) && menu.GetMenuItem(0)->m_nID == 101);
        frame.OnUpdateFrameMenu(alternate);
        CHECK(::GetMenu(hwnd) == nullptr);
        CHECK(frame.OnSetMenu(alternate));
        CHECK(menu.GetMenuItem(0)->m_nID == 102);
        CHECK(frame.OnSetMenu(nullptr));
        CHECK(menu.GetMenuItem(0)->m_nID == 101);
    }
    app.m_pMainWnd = nullptr;
    CHECK(frame.Detach() == hwnd);
    ::DestroyWindow(hwnd);
    if (::IsMenu(primary)) ::DestroyMenu(primary);
    if (::IsMenu(alternate)) ::DestroyMenu(alternate);
    std::puts("SDI frame tests passed");
}
