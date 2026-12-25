// CFrameWndEx and CMDIChildWndEx: the inline functions of the public headers,
// bars and panes, sizes, keys, print preview mode, full screen, saving and
// loading the state, documents with their own panes, documents that hold a
// pane, and the pictures of the taskbar tabs. Runs against either library.
#include <afxwin.h>
#include <afxext.h>
#include <afxole.h>
#include <afxpriv.h>
#include <afxcontrolbars.h>

#include <cstdio>
#include <cstdlib>
#include <initializer_list>

namespace {
#define CHECK(test) do { if (!(test)) { std::printf("failed line %d: %s\n", __LINE__, #test); ::TerminateProcess(::GetCurrentProcess(), 1); } } while (0)

LONG CALLBACK ReportCrash(EXCEPTION_POINTERS* info) {
    if (info->ExceptionRecord->ExceptionCode == EXCEPTION_ACCESS_VIOLATION) std::printf("CRASH\n");
    return EXCEPTION_CONTINUE_SEARCH;
}

const wchar_t settings[] = L"FramesExTest";
const wchar_t settingsKey[] = L"Software\\FramesExTest";
constexpr UINT fullScreenCommand = 777, plainCommand = 888, documentPane = AFX_IDW_PANE_FIRST;

class App : public CWinAppEx {
public:
    App() : CWinAppEx(FALSE) {}
} app;

void Pump() {
    MSG message;
    for (int left = 1000; left && ::PeekMessageW(&message, nullptr, 0, 0, PM_REMOVE); --left) {
        if (AfxPreTranslateMessage(&message)) continue;
        ::TranslateMessage(&message);
        ::DispatchMessageW(&message);
    }
}

CRect Bounds(HWND window) {
    CRect bounds;
    ::GetWindowRect(window, bounds);
    ::MapWindowPoints(nullptr, ::GetParent(window), reinterpret_cast<POINT*>(static_cast<RECT*>(bounds)), 2);
    return bounds;
}

CRect Client(HWND window) {
    CRect client;
    ::GetClientRect(window, client);
    return client;
}

class ToolBar : public CMFCToolBar {
public:
    bool Open(CWnd& frame, UINT id) {
        const UINT commands[] = {100, 101, 102};
        if (!CreateEx(&frame, TBSTYLE_FLAT, WS_CHILD | WS_VISIBLE | CBRS_TOP | CBRS_GRIPPER, CRect(1, 1, 1, 1), id)) return false;
        return SetButtons(commands, 3) && (EnableDocking(CBRS_ALIGN_ANY), true);
    }
    void PostNcDestroy() override {}
};

class Pane : public CDockablePane {
public:
    bool Open(CWnd& frame, UINT id, DWORD side = CBRS_LEFT) {
        if (!Create(L"Pane", &frame, CRect(0, 0, 100, 90), TRUE, id, WS_CHILD | WS_VISIBLE | side | CBRS_FLOAT_MULTI)) return false;
        EnableDocking(CBRS_ALIGN_ANY);
        return true;
    }
};

class Frame : public CFrameWndEx {
public:
    using CFrameWndEx::IsPrintPreview;
    bool Open() {
        if (!Create(nullptr, L"Frame", WS_OVERLAPPEDWINDOW, CRect(50, 60, 650, 460))) return false;
        app.m_pMainWnd = this;
        EnableDocking(CBRS_ALIGN_ANY);
        return view.Create(L"STATIC", L"", WS_CHILD | WS_VISIBLE, CRect(0, 0, 10, 10), this, documentPane) != FALSE;
    }
    void Layout() {
        RecalcLayout(TRUE);
        Pump();
    }
    void PostNcDestroy() override {}
    COleClientItem* GetInPlaceActiveItem() override {
        ++items;
        return CFrameWndEx::GetInPlaceActiveItem();
    }
    afx_msg void OnFullScreen() { ShowFullScreen(); }
    afx_msg void OnPlainCommand() { ++commands; }

    CWnd view;
    int items = 0, commands = 0;
    DECLARE_MESSAGE_MAP()
};
BEGIN_MESSAGE_MAP(Frame, CFrameWndEx)
    ON_COMMAND(fullScreenCommand, &Frame::OnFullScreen)
    ON_COMMAND(plainCommand, &Frame::OnPlainCommand)
END_MESSAGE_MAP()

void CheckBars() {
    Frame frame;
    CHECK(frame.GetDockingManager() && !frame.IsMenuBarAvailable() && !frame.GetRibbonBar() && !frame.IsFullScreen());
    CHECK(frame.GetTearOffBars().IsEmpty() && frame.GetDockingManager()->GetMiniFrames().IsEmpty());
    CHECK(frame.Open());
    frame.ShowWindow(SW_SHOW);
    CHECK(frame.GetDefaultResId() == 0 && !frame.IsPrintPreview() && !frame.GetActivePopup());

    // The menu bar stands above the caption bar. It needs no docking.
    CMFCMenuBar menu;
    CHECK(menu.Create(&frame, AFX_DEFAULT_TOOLBAR_STYLE, AFX_IDW_MENUBAR));
    CMenu commands;
    commands.CreateMenu();
    commands.AppendMenuW(MF_STRING, plainCommand, L"&File");
    menu.CreateFromMenu(commands, TRUE);
    frame.DockPane(&menu);
    CHECK(frame.IsMenuBarAvailable() && frame.GetMenuBar() == &menu && frame.GetPane(AFX_IDW_MENUBAR) == &menu);
    frame.Layout();
    const int menuHeight = Bounds(menu).Height();
    CHECK(menuHeight > 0 && Bounds(menu).TopLeft() == CPoint(0, 0) && Bounds(menu).Width() == Client(frame).Width());
    CHECK(frame.GetDockingManager()->GetClientAreaBounds().top == menuHeight && Bounds(frame.view).top == menuHeight);

    ToolBar bar;
    CHECK(bar.Open(frame, 501));
    frame.DockPane(&bar);
    Pane left, right;
    CHECK(left.Open(frame, 601) && right.Open(frame, 602, CBRS_RIGHT));
    frame.DockPane(&left);
    frame.DockPane(&right);
    CHECK(frame.GetPane(601) == &left && left.IsDocked() && right.IsDocked() && bar.IsDocked());
    frame.Layout();
    CRect view = Bounds(frame.view);
    CHECK(Bounds(left).left == 0 && Bounds(right).right == Client(frame).right);
    CHECK(view.left >= Bounds(left).right && view.right <= Bounds(right).left && view.top > menuHeight);

    // Hiding or showing a bar changes the layout at once, or with the next layout.
    frame.ShowPane(&left, FALSE, FALSE, FALSE);
    CHECK(Bounds(frame.view).left == 0 && !left.IsVisible());
    frame.ShowPane(&left, TRUE, FALSE, FALSE);
    CHECK(Bounds(frame.view) == view && left.IsVisible());
    CMFCStatusBar status;
    const UINT panes[] = {0};
    CHECK(status.Create(&frame) && status.SetIndicators(panes, 1));
    frame.Layout();
    const int statusHeight = view.bottom - Bounds(frame.view).bottom;
    CHECK(statusHeight > 0);
    frame.ShowPane(&status, FALSE, FALSE, FALSE);
    CHECK(Bounds(frame.view) == view);
    frame.ShowPane(&status, TRUE, TRUE, FALSE);
    frame.Layout();
    CHECK(Bounds(frame.view).bottom == view.bottom - statusHeight);

    // Each layout asks for an object that is edited in place.
    frame.items = 0;
    frame.RecalcLayout(TRUE);
    CHECK(frame.items == 1);

    // Panes keep their sizes in a minimized frame.
    const CRect before = Bounds(left);
    frame.ShowWindow(SW_MINIMIZE);
    frame.RecalcLayout(TRUE);
    Pump();
    CHECK(frame.IsIconic() && Bounds(left) == before);
    frame.ShowWindow(SW_RESTORE);
    Pump();
    CHECK(Bounds(left) == before);

    // The preview hides the bars and brings them back.
    view = Bounds(frame.view);
    CPrintPreviewState state;
    state.dwStates = 0;
    frame.OnSetPreviewMode(TRUE, &state);
    CHECK(frame.IsPrintPreview() && !left.IsWindowVisible() && !bar.IsWindowVisible());
    frame.OnSetPreviewMode(FALSE, &state);
    frame.Layout();
    CHECK(!frame.IsPrintPreview() && left.IsWindowVisible() && bar.IsWindowVisible() && Bounds(frame.view) == view);
    CHECK(frame.DestroyWindow());
}

void CheckRibbonBars() {
    Frame frame;
    CHECK(frame.Open());
    CMFCRibbonBar ribbon;
    CMFCRibbonStatusBar status;
    CHECK(ribbon.Create(&frame) && status.Create(&frame));
    CHECK(frame.GetRibbonBar() == &ribbon);
    frame.AddPane(&status);
    CHECK(frame.GetRibbonBar() == &ribbon);     // not the status bar, which is a ribbon bar as well
    CHECK(frame.DestroyWindow());
}

// An accelerator does not work while a control in a toolbar has the focus.
void CheckKeys() {
    Frame frame;
    CHECK(frame.Open());
    ACCEL keys[] = {{FVIRTKEY, VK_F8, plainCommand}};
    frame.m_hAccelTable = ::CreateAcceleratorTableW(keys, 1);
    frame.ShowWindow(SW_SHOW);
    MSG key{frame.m_hWnd, WM_KEYDOWN, VK_F8, 1};
    CHECK(frame.PreTranslateMessage(&key) && frame.commands == 1);
    key.wParam = VK_F9;
    CHECK(!frame.PreTranslateMessage(&key) && frame.commands == 1);
    CHECK(frame.DestroyWindow());
    ::DestroyAcceleratorTable(frame.m_hAccelTable);
    frame.m_hAccelTable = nullptr;
}

CMFCToolBar* FullScreenBar(CDockingManager& manager) {
    const CObList& frames = manager.GetMiniFrames();
    for (POSITION at = frames.GetHeadPosition(); at;) {
        auto* mini = static_cast<CPaneFrameWnd*>(const_cast<CObject*>(frames.GetNext(at)));
        auto* bar = DYNAMIC_DOWNCAST(CMFCToolBar, mini->GetPane());
        if (bar && bar->GetCount() == 1 && bar->GetButton(0)->m_nID == fullScreenCommand) return bar;
    }
    return nullptr;
}

void CheckFullScreen() {
    Frame frame;
    CHECK(frame.Open());
    ToolBar bar, hidden;
    Pane pane;
    CHECK(bar.Open(frame, 501) && hidden.Open(frame, 502) && pane.Open(frame, 601));
    frame.DockPane(&bar);
    frame.DockPane(&hidden);
    frame.DockPane(&pane);
    frame.ShowWindow(SW_SHOW);
    frame.ShowPane(&hidden, FALSE, FALSE, FALSE);
    frame.Layout();
    CRect placement;
    frame.GetWindowRect(placement);
    const CRect view = Bounds(frame.view);

    frame.ShowFullScreen();     // without a command there is no way back
    CHECK(!frame.IsFullScreen());
    frame.EnableFullScreenMode(fullScreenCommand);
    for (int round = 0; round < 3; ++round) {
        frame.ShowFullScreen();
        Pump();
        CHECK(frame.IsFullScreen() && !bar.IsWindowVisible() && !pane.IsWindowVisible());
        MONITORINFO monitor{sizeof(monitor)};
        CHECK(::GetMonitorInfoW(::MonitorFromWindow(frame, MONITOR_DEFAULTTONEAREST), &monitor));
        CRect client = Client(frame);
        frame.ClientToScreen(client);
        CHECK(client == CRect(monitor.rcMonitor));
        auto* close = FullScreenBar(*frame.GetDockingManager());
        CHECK(close && close->IsWindowVisible());
        if (round == 1) frame.ShowPane(&hidden, TRUE, FALSE, FALSE);
        if (round == 2) {   // a click on the button
            CRect button;
            close->OnUpdateCmdUI(&frame, TRUE);
            close->GetItemRect(0, button);
            const CPoint point = button.CenterPoint();
            CPoint screen = point;
            close->ClientToScreen(&screen);
            ::SetCursorPos(screen.x, screen.y);
            const HWND window = *close;
            const LPARAM at = MAKELPARAM(point.x, point.y);
            ::SendMessageW(window, WM_MOUSEMOVE, 0, at);
            ::SendMessageW(window, WM_LBUTTONDOWN, MK_LBUTTON, at);
            ::SendMessageW(window, WM_LBUTTONUP, 0, at);
        } else {
            frame.ShowFullScreen();
        }
        Pump();
        CRect restored;
        frame.GetWindowRect(restored);
        CHECK(!frame.IsFullScreen() && restored == placement && !FullScreenBar(*frame.GetDockingManager()));
        CHECK(bar.IsWindowVisible() && bar.IsDocked() && pane.IsWindowVisible() && pane.IsDocked() && !hidden.IsWindowVisible());
        CHECK(Bounds(frame.view) == view);
    }
    CHECK(frame.DestroyWindow());
}

struct Workplace {
    Frame frame;
    ToolBar top, bottom;
    Pane docked, floating, slider;
    void Open() {
        CHECK(frame.Open());
        frame.EnableAutoHidePanes(CBRS_ALIGN_ANY);
        CHECK(top.Open(frame, 501) && bottom.Open(frame, 502));
        frame.DockPane(&top);
        frame.DockPane(&bottom);
        CHECK(docked.Open(frame, 601) && floating.Open(frame, 602) && slider.Open(frame, 603));
        for (auto* pane : {&docked, &floating, &slider}) frame.DockPane(pane);
    }
};

void CheckState(int show) {
    ::RegDeleteTreeW(HKEY_CURRENT_USER, settingsKey);
    app.m_nCmdShow = SW_SHOWNORMAL;
    CRect placement(80, 90, 720, 540), floating(200, 180, 360, 330), docked, view;
    {
        Workplace work;
        std::printf("%d %u\n", __LINE__, ::GetTickCount()); work.Open();
        std::printf("%d %u\n", __LINE__, ::GetTickCount()); work.frame.ShowWindow(SW_SHOW);
        std::printf("%d %u\n", __LINE__, ::GetTickCount()); work.frame.DockPane(&work.bottom, AFX_IDW_DOCKBAR_BOTTOM);
        std::printf("%d %u\n", __LINE__, ::GetTickCount()); work.floating.FloatPane(floating);
        std::printf("%d %u\n", __LINE__, ::GetTickCount()); work.slider.SetAutoHideMode(TRUE, CBRS_ALIGN_LEFT);
        std::printf("%d %u\n", __LINE__, ::GetTickCount()); work.frame.SetWindowPos(nullptr, placement.left, placement.top, placement.Width(), placement.Height(), SWP_NOZORDER);
        std::printf("%d %u\n", __LINE__, ::GetTickCount()); work.frame.Layout();
        std::printf("%d %u\n", __LINE__, ::GetTickCount()); docked = Bounds(work.docked);
        std::printf("%d %u\n", __LINE__, ::GetTickCount()); view = Bounds(work.frame.view);
        std::printf("%d %u\n", __LINE__, ::GetTickCount()); if (show != SW_SHOW) work.frame.ShowWindow(show);
        std::printf("%d %u\n", __LINE__, ::GetTickCount()); work.frame.SendMessage(WM_CLOSE);
        std::printf("%d %u\n", __LINE__, ::GetTickCount()); CHECK(!::IsWindow(work.frame.GetSafeHwnd()));
    }
    for (int round = 0; round < 2; ++round) {   // the state does not change when it is only loaded and saved
        Workplace work;
        std::printf("%d %u\n", __LINE__, ::GetTickCount()); work.Open();
        std::printf("%d %u\n", __LINE__, ::GetTickCount()); CHECK(app.LoadState(&work.frame));
        std::printf("%d %u\n", __LINE__, ::GetTickCount()); work.frame.ShowWindow(app.m_nCmdShow);
        std::printf("%d %u\n", __LINE__, ::GetTickCount()); work.frame.Layout();
        std::printf("%d %u\n", __LINE__, ::GetTickCount()); CHECK(work.top.IsDocked() && work.top.GetCurrentAlignment() == CBRS_ALIGN_TOP);
        std::printf("%d %u\n", __LINE__, ::GetTickCount()); CHECK(work.bottom.IsDocked() && work.bottom.GetCurrentAlignment() == CBRS_ALIGN_BOTTOM);
        std::printf("%d %u\n", __LINE__, ::GetTickCount()); CHECK(work.docked.IsDocked() && work.docked.IsWindowVisible() && work.slider.IsAutoHideMode() && work.floating.IsFloating());
        std::printf("%d %u\n", __LINE__, ::GetTickCount()); CRect bounds;
        std::printf("%d %u\n", __LINE__, ::GetTickCount()); work.floating.GetParentMiniFrame()->GetWindowRect(bounds);
        std::printf("%d %u\n", __LINE__, ::GetTickCount()); CHECK(bounds == floating);
        std::printf("%d %u\n", __LINE__, ::GetTickCount()); CHECK(!work.frame.IsIconic() && (work.frame.IsZoomed() != FALSE) == (show == SW_MAXIMIZE));
        if (show != SW_MAXIMIZE) {
            work.frame.GetWindowRect(bounds);
            CHECK(bounds == placement && Bounds(work.docked) == docked && Bounds(work.frame.view) == view);
        }
        std::printf("%d %u\n", __LINE__, ::GetTickCount()); work.frame.SendMessage(WM_CLOSE);
        std::printf("%d %u\n", __LINE__, ::GetTickCount()); CHECK(!::IsWindow(work.frame.GetSafeHwnd()));
    }
    ::RegDeleteTreeW(HKEY_CURRENT_USER, settingsKey);
}

class MainFrame : public CMDIFrameWndEx {
public:
    MainFrame() {
        bar.CreateMenu();
        windows.CreatePopupMenu();
        windows.AppendMenuW(MF_STRING, 101, L"Tile");
        bar.AppendMenuW(MF_POPUP, reinterpret_cast<UINT_PTR>(windows.GetSafeHmenu()), L"Window");
        windows.Detach();
        CHECK(CreateEx(0, AfxRegisterWndClass(0), L"Main", WS_OVERLAPPEDWINDOW, 0, 0, 800, 600, nullptr, bar.Detach()));
        app.m_pMainWnd = this;
        ShowWindow(SW_SHOW);
    }
    void PostNcDestroy() override {}
    CMenu bar, windows;
};

class Document : public CMDIChildWndEx {
public:
    bool Open(MainFrame& frame, const wchar_t* title) {
        if (!Create(nullptr, title, WS_CHILD | WS_VISIBLE | WS_OVERLAPPEDWINDOW, CRect(20, 30, 420, 330), &frame)) return false;
        EnableDocking(CBRS_ALIGN_ANY);
        return true;
    }
    void OpenView() { CHECK(view.Create(L"STATIC", L"", WS_CHILD | WS_VISIBLE, CRect(0, 0, 100, 80), this, documentPane)); }
    void PostNcDestroy() override {}
    CWnd view;
};

void CheckDocument() {
    MainFrame frame;
    Document document;
    CHECK(document.GetDockingManager() && !document.IsTabbedPane() && !document.GetTabbedPane() && !document.GetMDIFrameWndEx());
    CHECK(document.CanShowOnWindowsList() && !document.IsReadOnly() && document.CanShowOnTaskBarTabs());
    CHECK(!document.IsRegisteredWithTaskbarTabs() && document.GetTabProxyWnd() && !document.GetTabProxyWnd()->GetSafeHwnd());
    CHECK(document.Open(frame, L"Document"));
    document.OpenView();
    CHECK(document.GetMDIFrameWndEx() == &frame && document.GetFrameText() == L"Document" && document.CanShowOnMDITabs());
    CHECK(document.GetTaskbarPreviewWnd() == &document.view && !document.GetRelatedTabGroup());

    // A document has panes of its own.
    Pane pane;
    CHECK(pane.Open(document, 601));
    document.DockPane(&pane);
    CHECK(document.GetPane(601) == &pane && !frame.GetPane(601) && pane.IsDocked() && ::GetParent(pane) == document.m_hWnd);
    document.RecalcLayout(TRUE);
    Pump();
    CHECK(Bounds(pane).left == 0 && Bounds(document.view).left >= Bounds(pane).right);
    CHECK(document.GetDockingManager()->GetClientAreaBounds().left == Bounds(document.view).left);
    document.ShowPane(&pane, FALSE, FALSE, FALSE);
    CHECK(Bounds(document.view).left == 0);
    document.RemovePaneFromDockManager(&pane, TRUE, TRUE, FALSE, nullptr);
    CHECK(!pane.GetSafeHwnd() && !document.GetPane(601));

    document.ShowWindow(SW_MAXIMIZE);
    CHECK(document.IsZoomed());
    document.ShowWindow(SW_MINIMIZE);
    CHECK(document.IsIconic());
    document.ShowWindow(SW_RESTORE);
    CHECK(!document.IsIconic());
    CHECK(document.DestroyWindow() && frame.DestroyWindow());
}

// The document around a dockable pane that is shown as a document.
void CheckTabbedPane() {
    MainFrame frame;
    Document document;
    CHECK(document.Open(frame, L"Host"));
    Pane pane;
    CHECK(pane.Open(frame, 601));
    document.AddTabbedPane(&pane);
    CHECK(document.IsTabbedPane() && document.GetTabbedPane() == &pane && document.IsTabbedMDIChild());
    CHECK(::GetParent(pane) == document.m_hWnd);
    document.RecalcLayout(TRUE);
    CHECK(Bounds(pane) == Client(document));
    CHECK(document.GetTaskbarPreviewWnd() == &pane);
    CHECK(document.DestroyWindow());
    if (pane.GetSafeHwnd()) pane.DestroyWindow();
    CHECK(frame.DestroyWindow());
}

void CheckTabs() {
    MainFrame frame;
    frame.EnableMDITabs(TRUE);
    Document first, second;
    CHECK(first.Open(frame, L"First") && second.Open(frame, L"Second"));
    Pump();
    frame.MDIActivate(&first);
    CMFCTabCtrl& tabs = frame.GetMDITabs();
    CHECK(tabs.GetTabsNum() == 2 && tabs.GetTabWnd(tabs.GetActiveTab()) == &first);
    first.SetWindowText(L"Renamed");
    CString label;
    CHECK(tabs.GetTabLabel(tabs.GetTabFromHwnd(first), label) && label == L"Renamed");
    CHECK(first.DestroyWindow() && tabs.GetTabsNum() == 1);
    CHECK(second.DestroyWindow() && frame.DestroyWindow());
}

CSize PictureSize(CMDITabProxyWnd& proxy, int width, int height) {
    const HBITMAP picture = proxy.GetClientBitmap(width, height, TRUE);
    BITMAP data{};
    if (picture) ::GetObjectW(picture, sizeof(data), &data);
    ::DeleteObject(picture);
    return CSize(data.bmWidth, data.bmHeight);
}

// The pictures for the taskbar keep the proportions of the view.
void CheckPictures() {
    MainFrame frame;
    Document document;
    CHECK(document.Open(frame, L"Document"));
    document.OpenView();
    document.view.SetWindowPos(nullptr, 0, 0, 200, 100, SWP_NOZORDER);
    CMDITabProxyWnd proxy;
    proxy.SetRelatedMDIChildFrame(&document);
    const CSize wide = PictureSize(proxy, 100, 100), low = PictureSize(proxy, 100, 20);
    CHECK(abs(wide.cx - 100) <= 1 && abs(wide.cy - 50) <= 1);
    CHECK(abs(low.cx - 40) <= 1 && abs(low.cy - 20) <= 1);
    CHECK(document.DestroyWindow() && frame.DestroyWindow());
}
}

int main() {
    std::setvbuf(stdout, nullptr, _IONBF, 0);
    ::AddVectoredExceptionHandler(1, ReportCrash);
    CHECK(AfxWinInit(::GetModuleHandleW(nullptr), nullptr, ::GetCommandLineW(), SW_SHOW) && AfxOleInit());
    std::free(const_cast<wchar_t*>(app.m_pszRegistryKey));
    app.m_pszRegistryKey = _wcsdup(settings);
    std::free(const_cast<wchar_t*>(app.m_pszProfileName));
    app.m_pszProfileName = _wcsdup(settings);
    ::RegDeleteTreeW(HKEY_CURRENT_USER, settingsKey);
    CheckState(SW_SHOW);
    CheckState(SW_MINIMIZE);
    CheckState(SW_MAXIMIZE);
    CheckDocument();
    CheckTabbedPane();
    CheckTabs();
    CheckPictures();
    ::RegDeleteTreeW(HKEY_CURRENT_USER, settingsKey);
    std::printf("extended frames and documents passed\n");
    ::TerminateProcess(::GetCurrentProcess(), 0);
}
