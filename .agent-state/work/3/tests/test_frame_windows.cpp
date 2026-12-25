// Frame windows: tool windows, MDI child windows, help mode, menu bar, print
// preview, the end of the program. Passes with Microsoft's DLL and with ours.
#include <afxwin.h>
#include <afxext.h>
#include <afxpriv.h>
#include <afxole.h>
#include <afxcontrolbars.h>
#include <stdio.h>
#include <string>
#include <vector>

static int checks, failures;
#define CHECK(condition) \
    do { ++checks; if (!(condition)) { ++failures; printf("FAILED line %d: %s\n", __LINE__, #condition); } } while (0)

static std::string events;   // the calls that the framework made
static void Note(const char* text) { events += text; events += ' '; }
static std::string Take() { std::string all; all.swap(events); if (!all.empty()) all.pop_back(); return all; }
static bool TookQuit() {
    MSG message;
    bool quit = false;
    while (::PeekMessageW(&message, nullptr, 0, 0, PM_REMOVE)) {
        if (message.message == WM_QUIT) quit = true;
        else ::DispatchMessageW(&message);
    }
    return quit;
}

struct Application : CWinApp {
    DWORD_PTR topic = 0;
    BOOL mayClose = TRUE;
    using CWinApp::m_dwRestartManagerSupportFlags;
    void WinHelpInternal(DWORD_PTR data, UINT) override { topic = data; }
    BOOL SaveAllModified() override { Note("save"); return mayClose; }
} application;

static HMENU MakeMenu() {
    HMENU bar = ::CreateMenu();
    const UINT ids[] = {ID_FILE_NEW, ID_WINDOW_ARRANGE, ID_APP_ABOUT};
    for (UINT id : ids) {
        HMENU popup = ::CreatePopupMenu();
        ::AppendMenuW(popup, MF_STRING, id, L"item");
        ::AppendMenuW(bar, MF_POPUP, reinterpret_cast<UINT_PTR>(popup), L"popup");
    }
    return bar;
}

class Frame : public CFrameWnd {
public:
    using CFrameWnd::m_nIDTracking;
    using CFrameWnd::m_nIDLastMessage;
    using CFrameWnd::m_nIDHelp;
    using CFrameWnd::m_bHelpMode;
    using CFrameWnd::m_lpfnCloseProc;
    using CFrameWnd::OnHelp;
    bool helps = false;            // whether it handles ID_CONTEXT_HELP
    LRESULT helpResult = -1;       // of WM_COMMANDHELP, if not negative
    std::vector<LPARAM> helpAsked;
    std::vector<UINT> systemCommands;

    BOOL OnCmdMsg(UINT id, int code, void* extra, AFX_CMDHANDLERINFO* info) override {
        if (id == ID_CONTEXT_HELP && code == CN_COMMAND && helps) return TRUE;
        if (id == ID_DEFAULT_HELP && code == CN_COMMAND) { Note("defaulthelp"); return TRUE; }
        return CFrameWnd::OnCmdMsg(id, code, extra, info);
    }
    LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam) override {
        if (message == WM_COMMANDHELP) {
            helpAsked.push_back(lParam);
            if (helpResult >= 0) return helpResult;
        }
        return CFrameWnd::WindowProc(message, wParam, lParam);
    }
    LRESULT DefWindowProc(UINT message, WPARAM wParam, LPARAM lParam) override {
        if (message == WM_SYSCOMMAND) {   // nothing may open or close here
            systemCommands.push_back(static_cast<UINT>(wParam));
            return 0;
        }
        return CFrameWnd::DefWindowProc(message, wParam, lParam);
    }
    void PostNcDestroy() override {}
};

class ToolFrame : public CMiniFrameWnd {
public:
    using CMiniFrameWnd::PreCreateWindow;
    using CMiniFrameWnd::m_nFlags;
    LRESULT hit = HTNOWHERE;
    int commands = 0, defaults = 0;
    LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam) override {
        if (message == WM_SYSCOMMAND) ++commands;
        return CMiniFrameWnd::WindowProc(message, wParam, lParam);
    }
    LRESULT DefWindowProc(UINT message, WPARAM wParam, LPARAM lParam) override {
        if (message == WM_NCHITTEST && hit) return hit;
        if (message == WM_SYSCOMMAND) { ++defaults; return 0; }
        return CMiniFrameWnd::DefWindowProc(message, wParam, lParam);
    }
    LRESULT HitAt(int y) { return SendMessage(WM_NCHITTEST, 0, MAKELPARAM(150, y)); }
    void PostNcDestroy() override {}
};

static void TestToolFrame() {
    {
        ToolFrame frame;
        CREATESTRUCT cs{};
        cs.style = WS_POPUP | WS_CAPTION | MFS_4THICKFRAME;
        CHECK(frame.PreCreateWindow(cs) && (cs.style & WS_THICKFRAME) && cs.lpszClass);
        CHECK((cs.dwExStyle & WS_EX_TOOLWINDOW) && !(cs.dwExStyle & WS_EX_CLIENTEDGE));
        cs.style = WS_POPUP;
        cs.dwExStyle = 0;
        CHECK(frame.PreCreateWindow(cs) && !(cs.style & WS_THICKFRAME) && cs.dwExStyle == 0);
    }
    const DWORD styles[] = {0, WS_CAPTION, WS_THICKFRAME, WS_CAPTION | WS_THICKFRAME, WS_BORDER};
    for (DWORD style : styles) {
        CRect borders(100, 100, 200, 200), expected(borders);
        CMiniFrameWnd::CalcBorders(borders, style, 0);
        ::AdjustWindowRectEx(expected, style, FALSE, WS_EX_TOOLWINDOW);
        CHECK(borders == expected);
    }

    Frame owner;
    CHECK(owner.Create(nullptr, L"owner", WS_OVERLAPPEDWINDOW | WS_VISIBLE, CRect(300, 300, 600, 500)));
    {
        ToolFrame frame;
        CHECK(frame.Create(nullptr, L"tool", WS_POPUP | MFS_4THICKFRAME, CRect(100, 200, 300, 300), &owner));
        CHECK(frame.GetWindowTextLength() == 4 && ::GetWindow(frame, GW_OWNER) == owner.m_hWnd);
        CHECK(frame.SendMessage(WM_QUERYCENTERWND) == reinterpret_cast<LRESULT>(owner.m_hWnd));
        // The corners size in one direction only.
        frame.hit = HTTOPLEFT;
        CHECK(frame.HitAt(200) == HTTOP && frame.HitAt(250) == HTLEFT);
        frame.hit = HTTOPRIGHT;
        CHECK(frame.HitAt(200) == HTTOP && frame.HitAt(250) == HTRIGHT);
        frame.hit = HTBOTTOMLEFT;
        CHECK(frame.HitAt(299) == HTBOTTOM && frame.HitAt(250) == HTLEFT);
        frame.hit = HTBOTTOMRIGHT;
        CHECK(frame.HitAt(299) == HTBOTTOM && frame.HitAt(250) == HTRIGHT);
        frame.hit = HTCLIENT;
        CHECK(frame.HitAt(250) == HTCLIENT);

        MINMAXINFO info{};
        frame.OnGetMinMaxInfo(&info);
        CRect borders(0, 0, 0, 0);
        CMiniFrameWnd::CalcBorders(borders, frame.GetStyle(), frame.GetExStyle());
        CHECK(info.ptMinTrackSize.x == borders.Width() && info.ptMinTrackSize.y == borders.Height());

        // Without MFS_SYNCACTIVE the window has its own caption.
        CHECK(frame.SendMessage(WM_FLOATSTATUS, FS_SYNCACTIVE) == 0);
        frame.SendMessage(WM_FLOATSTATUS, FS_SHOW);
        CHECK(frame.IsWindowVisible());
        frame.SendMessage(WM_FLOATSTATUS, FS_HIDE);
        CHECK(!frame.IsWindowVisible());
        frame.SendMessage(WM_FLOATSTATUS, FS_DISABLE);
        CHECK(!frame.IsWindowEnabled());
        frame.SendMessage(WM_FLOATSTATUS, FS_ENABLE);
        CHECK(frame.IsWindowEnabled());

        // Moving with the caption reaches Windows once.
        frame.SendMessage(WM_SYSCOMMAND, SC_MOVE | HTCAPTION);
        CHECK(frame.commands == 1 && frame.defaults == 1);
        frame.SendMessage(WM_SYSCOMMAND, SC_CLOSE);
        CHECK(frame.commands == 2 && frame.defaults == 2 && owner.systemCommands.empty());
        // A letter for the menu goes to the owner.
        frame.SendMessage(WM_SYSCOMMAND, SC_KEYMENU, 'f');
        CHECK(frame.commands == 3 && frame.defaults == 2);
        CHECK(owner.systemCommands.size() == 1 && owner.systemCommands[0] == SC_KEYMENU);
        CHECK(frame.HandleFloatingSysCommand(SC_KEYMENU, 0) && owner.systemCommands.size() == 1);
        CHECK(!frame.HandleFloatingSysCommand(SC_MOVE | HTCAPTION, 0));
        CHECK(!frame.HandleFloatingSysCommand(SC_NEXTWINDOW, VK_TAB) && frame.HandleFloatingSysCommand(SC_NEXTWINDOW, VK_F6));
        frame.DestroyWindow();
    }
    {
        ToolFrame frame;
        CHECK(frame.Create(nullptr, L"", WS_POPUP | WS_CAPTION | MFS_SYNCACTIVE | MFS_MOVEFRAME, CRect(100, 200, 300, 300), &owner));
        CHECK(frame.SendMessage(WM_FLOATSTATUS, FS_SYNCACTIVE) == 1);
        CHECK(frame.OnNcActivate(FALSE) == TRUE);
        frame.m_nFlags |= WF_KEEPMINIACTIVE;
        CHECK(frame.OnNcActivate(TRUE) == FALSE);
        frame.m_nFlags &= ~WF_KEEPMINIACTIVE;
        frame.SendMessage(WM_FLOATSTATUS, FS_ACTIVATE);
        CHECK(frame.GetStyle() & MFS_SYNCACTIVE);
        frame.hit = HTLEFT;
        CHECK(frame.HitAt(250) == HTCAPTION);
        frame.DestroyWindow();
    }
    owner.DestroyWindow();
}

static void TestHelp() {
    Frame frame;
    CHECK(frame.Create(nullptr, L"help", WS_OVERLAPPEDWINDOW | WS_VISIBLE, CRect(100, 100, 400, 300)));
    CHECK(!frame.CanEnterHelpMode());
    frame.OnContextHelp();
    CHECK(!frame.m_bHelpMode);
    frame.helps = true;
    CHECK(frame.CanEnterHelpMode());
    frame.OnContextHelp();
    CHECK(frame.m_bHelpMode != 0);   // it goes on with a posted command
    frame.ExitHelpMode();
    CHECK(!frame.m_bHelpMode);
    TookQuit();

    // In help mode a command explains itself.
    frame.m_bHelpMode = TRUE;
    application.topic = 0;
    frame.SendMessage(WM_COMMAND, ID_FILE_OPEN);
    CHECK(application.topic == HID_BASE_COMMAND + ID_FILE_OPEN);
    frame.SendMessage(WM_SYSCOMMAND, SC_MINIMIZE);
    CHECK(application.topic == HID_BASE_COMMAND + ID_COMMAND_FROM_SC(SC_MINIMIZE) && frame.systemCommands.empty());
    frame.SendMessage(WM_SYSCOMMAND, SC_KEYMENU, 'f');
    CHECK(frame.systemCommands.size() == 1);
    frame.helpResult = 0;
    Take();
    frame.SendMessage(WM_COMMAND, ID_FILE_OPEN);
    CHECK(Take() == "defaulthelp");
    frame.helpResult = -1;
    frame.m_bHelpMode = FALSE;

    // The topic is the command in question, otherwise that of the frame.
    frame.m_nIDHelp = 0x81;
    frame.m_nIDTracking = AFX_IDS_IDLEMESSAGE;
    CHECK(!frame.IsTracking() && frame.SendMessage(WM_COMMANDHELP) == TRUE && application.topic == HID_BASE_RESOURCE + 0x81);
    frame.m_nIDTracking = ID_FILE_NEW;
    CHECK(frame.IsTracking() && frame.SendMessage(WM_COMMANDHELP) == TRUE && application.topic == HID_BASE_COMMAND + ID_FILE_NEW);
    CHECK(frame.SendMessage(WM_COMMANDHELP, 0, 0x12345) == TRUE && application.topic == 0x12345);
    CHECK(frame.SendMessage(WM_HELPHITTEST) == HID_BASE_RESOURCE + 0x81);
    frame.m_nIDTracking = AFX_IDS_IDLEMESSAGE;
    frame.helpResult = 0;
    frame.OnHelp();
    CHECK(Take() == "defaulthelp");
    frame.DestroyWindow();
    TookQuit();
}

static void TestMenus() {
    Frame frame;
    CHECK(frame.Create(nullptr, L"menus", WS_OVERLAPPEDWINDOW, CRect(100, 100, 400, 300)));
    HMENU first = MakeMenu(), second = MakeMenu();

    // The text of a selected item waits for the idle message of the menu.
    const auto select = [&frame, first](UINT id, UINT flags) {
        frame.SendMessage(WM_MENUSELECT, MAKEWPARAM(id, flags), reinterpret_cast<LPARAM>(first));
        return frame.m_nIDTracking;
    };
    CHECK(select(ID_FILE_NEW, 0) == ID_FILE_NEW && frame.m_nIDLastMessage != ID_FILE_NEW);
    CHECK(select(ID_FILE_NEW, MF_GRAYED) == ID_FILE_NEW);
    CHECK(select(1, MF_POPUP) == 0 && select(ID_FILE_NEW, MF_SEPARATOR) == 0);
    CHECK(select(SC_CLOSE, MF_SYSMENU) == AFX_IDS_SCCLOSE && select(AFX_IDM_FIRST_MDICHILD, 0) == AFX_IDS_MDICHILD);
    frame.SendMessage(WM_ENTERIDLE, MSGF_MENU, reinterpret_cast<LPARAM>(frame.m_hWnd));
    CHECK(frame.m_nIDLastMessage == AFX_IDS_MDICHILD);
    frame.SendMessage(WM_MENUSELECT, MAKEWPARAM(0, 0xffff), 0);
    CHECK(frame.m_nIDTracking == AFX_IDS_IDLEMESSAGE && frame.m_nIDLastMessage == AFX_IDS_IDLEMESSAGE);

    // A hidden menu bar keeps its menu.
    CHECK(frame.SetMenu(CMenu::FromHandle(first)) && frame.GetMenu()->m_hMenu == first);
    frame.SetMenuBarVisibility(AFX_MBV_DISPLAYONFOCUS);
    CHECK(!::GetMenu(frame) && frame.GetMenu() && frame.GetMenu()->m_hMenu == first);
    CHECK(frame.SetMenu(CMenu::FromHandle(second)) && !::GetMenu(frame) && frame.GetMenu()->m_hMenu == second);
    CHECK(frame.SetMenuBarState(AFX_MBS_VISIBLE) && ::GetMenu(frame) == second);
    frame.SendMessage(WM_MENUSELECT, MAKEWPARAM(0, 0xffff), 0);
    CHECK(frame.GetMenuBarState() == AFX_MBS_HIDDEN);
    frame.SetMenuBarVisibility(AFX_MBV_KEEPVISIBLE);
    CHECK(::GetMenu(frame) == second);

    // Space for the tools of an in-place active object.
    RECT border{1, 2, 3, 4}, got{};
    CHECK(frame.NegotiateBorderSpace(CFrameWnd::borderRequest, &border));
    CHECK(frame.NegotiateBorderSpace(CFrameWnd::borderSet, &border) && !frame.NegotiateBorderSpace(CFrameWnd::borderSet, &border));
    CHECK(frame.m_rectBorder == border && frame.NegotiateBorderSpace(CFrameWnd::borderSet, nullptr) && frame.m_rectBorder.IsRectNull());
    RECT client;
    frame.GetClientRect(&client);
    CHECK(frame.NegotiateBorderSpace(CFrameWnd::borderGet, &got) && ::EqualRect(&got, &client));

    // Windows that the frame hides come back.
    Frame owned, hidden;
    CHECK(owned.Create(nullptr, L"", WS_POPUP | WS_VISIBLE, CRect(0, 0, 20, 20), &frame));
    CHECK(hidden.Create(nullptr, L"", WS_POPUP, CRect(0, 0, 20, 20), &frame));
    frame.ShowOwnedWindows(FALSE);
    CHECK(!owned.IsWindowVisible() && !hidden.IsWindowVisible());
    frame.ShowOwnedWindows(TRUE);
    CHECK(owned.IsWindowVisible() && !hidden.IsWindowVisible());
    owned.DestroyWindow();
    hidden.DestroyWindow();

    // Print preview replaces the main pane.
    CStatusBar bar;
    CHECK(bar.Create(&frame));
    CWnd pane;
    CHECK(pane.Create(L"STATIC", L"", WS_CHILD | WS_VISIBLE, CRect(0, 0, 9, 9), &frame, AFX_IDW_PANE_FIRST));
    CPrintPreviewState state;
    state.nIDMainPane = AFX_IDW_PANE_FIRST;
    state.lpfnCloseProc = [](CFrameWnd*) -> BOOL { return TRUE; };
    frame.OnSetPreviewMode(TRUE, &state);
    CHECK(!::GetMenu(frame) && state.hMenu == second && frame.m_lpfnCloseProc);
    CHECK(pane.GetDlgCtrlID() == AFX_IDW_PANE_SAVE && !(pane.GetStyle() & WS_VISIBLE));
    CHECK(state.dwStates == AFX_CONTROLBAR_MASK(AFX_IDW_STATUS_BAR));
    frame.OnSetPreviewMode(FALSE, &state);
    CHECK(::GetMenu(frame) == second && !frame.m_lpfnCloseProc && bar.IsVisible());
    CHECK(pane.GetDlgCtrlID() == AFX_IDW_PANE_FIRST && (pane.GetStyle() & WS_VISIBLE));
    pane.DestroyWindow();
    bar.DestroyWindow();
    frame.DestroyWindow();
    ::DestroyMenu(first);
}

class View : public CView {
public:
    void OnDraw(CDC*) override {}
    void OnActivateView(BOOL activate, CView* now, CView* before) override {
        Note(activate ? "view+" : "view-");
        CView::OnActivateView(activate, now, before);
    }
    void PostNcDestroy() override {}
};

class Child : public CMDIChildWnd {
public:
    using CMDIChildWnd::OnMDIActivate;
    using CMDIChildWnd::UpdateClientEdge;
    BOOL tabbed = FALSE;
    void OnUpdateFrameTitle(BOOL add) override { Note(add ? "title+" : "title-"); CMDIChildWnd::OnUpdateFrameTitle(add); }
    void OnUpdateFrameMenu(BOOL active, CWnd* other, HMENU menu) override {
        Note(active ? "menu+" : "menu-");
        CMDIChildWnd::OnUpdateFrameMenu(active, other, menu);
    }
    BOOL IsTabbedMDIChild() override { return tabbed; }
    void PostNcDestroy() override {}
};
class NewChild : public CMDIChildWnd {
    DECLARE_DYNCREATE(NewChild)
public:
    using CMDIChildWnd::m_hMenuShared;
};
IMPLEMENT_DYNCREATE(NewChild, CMDIChildWnd)

class MainFrame : public CMDIFrameWnd {
public:
    HMENU menu = MakeMenu();
    using CMDIFrameWnd::m_hMenuDefault;
    BOOL PreCreateWindow(CREATESTRUCT& cs) override {
        if (!cs.hMenu) cs.hMenu = menu;
        return CMDIFrameWnd::PreCreateWindow(cs);
    }
    void PostNcDestroy() override {}
};

class ClientWindow : public CWnd {
public:
    HMENU shown = nullptr, windows = nullptr;
    int refreshed = 0;
    LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam) override {
        if (message == WM_MDISETMENU) {
            shown = reinterpret_cast<HMENU>(wParam);
            windows = reinterpret_cast<HMENU>(lParam);
        }
        if (message == WM_MDIREFRESHMENU) ++refreshed;
        return CWnd::WindowProc(message, wParam, lParam);
    }
};

static void TestMdi() {
    MainFrame frame;
    CHECK(frame.Create(nullptr, L"mdi", WS_OVERLAPPEDWINDOW | WS_VISIBLE, CRect(50, 50, 650, 500)));
    frame.m_hMenuDefault = frame.menu;
    CHECK(::GetDlgCtrlID(frame.m_hWndMDIClient) == AFX_IDW_PANE_FIRST);
    CHECK(frame.GetWindowMenuPopup(frame.menu) == ::GetSubMenu(frame.menu, 1) && !frame.GetWindowMenuPopup(nullptr));
    ClientWindow client;
    CHECK(client.SubclassWindow(frame.m_hWndMDIClient));

    Child first, second;
    const DWORD style = WS_CHILD | WS_VISIBLE | WS_OVERLAPPEDWINDOW;
    CHECK(first.Create(nullptr, L"first", style, CRect(0, 0, 200, 150), &frame));
    CHECK(first.GetMDIFrame() == &frame && first.IsWindowVisible() && (first.GetExStyle() & WS_EX_CLIENTEDGE));
    CHECK(second.Create(nullptr, L"second", style, CRect(0, 0, 200, 150), &frame));
    CHECK(frame.MDIGetActive() == &second);
    View view;
    CHECK(view.Create(nullptr, nullptr, WS_CHILD | WS_VISIBLE, CRect(0, 0, 9, 9), &first, AFX_IDW_PANE_FIRST));
    first.SetActiveView(&view, FALSE);

    // The order of the calls while a child becomes active and inactive.
    Take();
    first.OnMDIActivate(TRUE, &first, &second);
    CHECK(Take() == "title+ view+ menu+");
    first.OnMDIActivate(FALSE, &second, &first);
    CHECK(Take() == "view- title+ menu-");
    first.OnMDIActivate(FALSE, nullptr, &first);
    CHECK(Take() == "view- title- menu-");

    // The menu of the active child.
    HMENU shared = MakeMenu();
    first.SetHandles(shared, nullptr);
    first.CMDIChildWnd::OnUpdateFrameMenu(TRUE, &first, nullptr);
    CHECK(client.shown == shared && client.windows == ::GetSubMenu(shared, 1));
    client.refreshed = 0;
    first.CMDIChildWnd::OnUpdateFrameMenu(FALSE, &second, nullptr);
    CHECK(client.shown == shared && client.refreshed == 1);
    first.CMDIChildWnd::OnUpdateFrameMenu(FALSE, nullptr, nullptr);
    CHECK(client.shown == frame.menu && !client.windows);

    // A maximized child without an edge takes that of the client window.
    const auto hasEdge = [&client] { return (client.GetExStyle() & WS_EX_CLIENTEDGE) != 0; };
    frame.MDIActivate(&second);
    CHECK(hasEdge() && !second.UpdateClientEdge());
    client.ModifyStyleEx(WS_EX_CLIENTEDGE, 0);
    CHECK(!first.UpdateClientEdge() && !hasEdge());   // it is not the active one
    second.tabbed = TRUE;
    CHECK(!second.UpdateClientEdge() && !hasEdge());
    second.tabbed = FALSE;
    CRect changed(0, 0, 0, 0), area;
    CHECK(second.UpdateClientEdge(changed) && hasEdge());
    client.GetClientRect(area);
    CHECK(changed == area);

    // A hidden child hands on the activation.
    second.ActivateFrame(SW_HIDE);
    CHECK(frame.MDIGetActive() == &first);
    second.ActivateFrame();
    CHECK(second.IsWindowVisible() && frame.MDIGetActive() == &second);

    application.m_pMainWnd = &frame;
    auto* created = static_cast<NewChild*>(frame.CreateNewChild(RUNTIME_CLASS(NewChild), 0, shared, nullptr));
    CHECK(created && created->m_hMenuShared == shared && frame.MDIGetActive() == created && client.shown == shared);
    if (created) created->DestroyWindow();
    application.m_pMainWnd = nullptr;

    // The menu of an MDI frame cannot come and go with the focus.
    bool thrown = false;
    try { frame.SetMenuBarVisibility(AFX_MBV_DISPLAYONFOCUS); }
    catch (CInvalidArgException* error) { error->Delete(); thrown = true; }
    CHECK(thrown);

    CHECK(second.DestroyWindow() && first.DestroyWindow() && !frame.MDIGetActive());
    client.UnsubclassWindow();
    frame.DestroyWindow();
    TookQuit();
}

static void TestEnd() {
    // The main window ends the program unless a client still uses an object.
    const auto destroyMain = [] {
        Frame frame;
        frame.Create(nullptr, L"main");
        application.m_pMainWnd = &frame;
        TookQuit();
        frame.DestroyWindow();
        const bool cleared = !application.m_pMainWnd;
        application.m_pMainWnd = nullptr;
        return cleared && TookQuit();
    };
    CHECK(destroyMain());
    AfxOleLockApp();
    CHECK(!AfxOleCanExitApp() && !destroyMain());
    AfxOleSetUserCtrl(TRUE);
    AfxOleUnlockApp();
    CHECK(AfxOleCanExitApp() && !TookQuit());
    AfxOleLockApp();
    AfxOleSetUserCtrl(FALSE);
    AfxOleUnlockApp();
    CHECK(TookQuit() && AfxOleGetUserCtrl());

    Frame frame;
    CHECK(frame.Create(nullptr, L"session"));
    Take();
    application.mayClose = FALSE;
    CHECK(frame.SendMessage(WM_QUERYENDSESSION) == TRUE && Take().empty());   // not the main window
    application.m_pMainWnd = &frame;
    CHECK(frame.SendMessage(WM_QUERYENDSESSION) == FALSE && Take() == "save");
    // The restart manager asks whether the program can restart.
    application.m_dwRestartManagerSupportFlags = 0;
    CHECK(frame.SendMessage(WM_QUERYENDSESSION, 0, ENDSESSION_CLOSEAPP) == FALSE && Take().empty());
    application.m_dwRestartManagerSupportFlags = AFX_RESTART_MANAGER_SUPPORT_RESTART;
    CHECK(frame.SendMessage(WM_QUERYENDSESSION, 0, ENDSESSION_CLOSEAPP) == TRUE && Take().empty());
    application.m_dwRestartManagerSupportFlags = 0;
    application.mayClose = TRUE;
    application.m_pMainWnd = nullptr;
    frame.DestroyWindow();
    TookQuit();
}

static void TestTabInfo() {
    CMDITabInfo info;
    CHECK(info.m_tabLocation == CMFCTabCtrl::LOCATION_TOP && info.m_style == CMFCTabCtrl::STYLE_3D_SCROLLED);
    info.m_tabLocation = CMFCTabCtrl::LOCATION_BOTTOM;
    info.m_bTabIcons = TRUE;
    info.m_bTabCloseButton = FALSE;
    info.m_bAutoColor = TRUE;
    info.m_bEnableTabSwap = FALSE;
    info.m_nTabBorderSize = 7;
    info.m_bReuseRemovedTabGroups = TRUE;
    CMemFile file;
    {
        CArchive archive(&file, CArchive::store);
        info.Serialize(archive);
    }
    CHECK(file.GetLength() == 32);
    file.SeekToBegin();
    CMDITabInfo read;
    {
        CArchive archive(&file, CArchive::load);
        read.Serialize(archive);
    }
    CHECK(read.m_tabLocation == CMFCTabCtrl::LOCATION_BOTTOM && read.m_bTabIcons && !read.m_bTabCloseButton);
    CHECK(read.m_bAutoColor && !read.m_bEnableTabSwap && read.m_nTabBorderSize == 7 && !read.m_bReuseRemovedTabGroups);
}

int main() {
    setvbuf(stdout, nullptr, _IONBF, 0);
    AfxWinInit(::GetModuleHandleW(nullptr), nullptr, ::GetCommandLineW(), 0);
    AfxGetModuleState()->m_bDLL = FALSE;   // what the startup code of a program does
    CHECK(AfxOleInit());
    TestToolFrame();
    TestHelp();
    TestMenus();
    TestMdi();
    TestEnd();
    TestTabInfo();
    printf("%s: %d checks, %d failures\n", failures ? "FAILED" : "passed", checks, failures);
    ::TerminateProcess(::GetCurrentProcess(), failures != 0);
}
