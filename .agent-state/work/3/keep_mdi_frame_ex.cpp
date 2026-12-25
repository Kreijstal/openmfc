// The extended MDI frame as a program sees it: the members behind the inline functions of the
// public class, the layout around docked bars, tabs and groups, panes as documents, menus,
// commands, sizes, print preview and closing.
#define _AFX_NOFORCE_LIBS
#define _ATL_NO_DEFAULT_LIBS
#include <afxwin.h>
#include <afxext.h>
#include <afxole.h>
#include <afxcontrolbars.h>
#include <cstdio>

// Named because the runtime class macros need external linkage.
namespace mdi_frame_ex {
int failures = 0;
#define CHECK(test) do { if (!(test)) { ++failures; std::printf("FAIL line %d: %s\n", __LINE__, #test); } } while (0)

constexpr UINT toolBarId = AFX_IDW_CONTROLBAR_FIRST + 40, paneId = 0x701, commandId = 0x7200, dialogId = 0x7300;
constexpr UINT moreWindows = 0xff09;    // the tenth document in the list of Windows

struct App : CWinAppEx {
    int closing = 0;
    // Nothing goes to the registry.
    void OnClosingMainFrame(CFrameImpl*) override { ++closing; }
    BOOL LoadWindowPlacement(CRect&, int&, int&) override { return FALSE; }
    BOOL StoreWindowPlacement(const CRect&, int, int) override { return TRUE; }
} app;

void Pump() {
    MSG message;
    while (::PeekMessageW(&message, nullptr, 0, 0, PM_REMOVE)) {
        ::TranslateMessage(&message);
        ::DispatchMessageW(&message);
    }
}

struct Look : CMFCVisualManager {
    DECLARE_DYNCREATE(Look)
public:
    static BOOL ownerDraw;
    static int regions;
    static CSize shape;
    BOOL IsOwnerDrawCaption() override { return ownerDraw; }
    BOOL OnSetWindowRegion(CWnd*, CSize size) override { ++regions; shape = size; return FALSE; }
    BOOL OnNcPaint(CWnd*, const CObList&, CRect) override { return TRUE; }
};
IMPLEMENT_DYNCREATE(Look, CMFCVisualManager)
BOOL Look::ownerDraw = FALSE;
int Look::regions = 0;
CSize Look::shape;

struct MenuBar : CMFCMenuBar { void PostNcDestroy() override {} };
struct ToolBar : CMFCToolBar { void PostNcDestroy() override {} };
struct Pane : CDockablePane { void PostNcDestroy() override {} };

struct Child : CMDIChildWndEx {
    void PostNcDestroy() override {}
    BOOL Open(CMDIFrameWnd& frame, const wchar_t* title) {
        return Create(nullptr, title, WS_CHILD | WS_VISIBLE | WS_OVERLAPPEDWINDOW, CRect(10, 10, 210, 160), &frame);
    }
};

struct Frame : CMDIFrameWndEx {
    CMenu bar, windows;
    int layouts = 0, dockings = 0, sizes = 0, popups = 0, commands = 0, items = 0;
    bool deep = true;       // whether RecalcLayout reaches the base class
    CRect place;            // of the client window, from OnSizeMDIClient
    BOOL allowPopup = TRUE;

    using CMDIFrameWndEx::m_bClosing;
    using CMDIFrameWndEx::m_bIsMinimized;
    using CMDIFrameWndEx::m_bWasMaximized;
    using CMDIFrameWndEx::m_bShowWindowsDlgAlways;
    using CMDIFrameWndEx::m_bShowWindowsDlgHelpButton;
    using CMDIFrameWndEx::m_dockManager;
    using CMDIFrameWndEx::m_hmenuWindow;
    using CMDIFrameWndEx::m_Impl;
    using CMDIFrameWndEx::m_pPrintPreviewFrame;
    using CMDIFrameWndEx::m_strWindowsDlgMenuText;
    using CMDIFrameWndEx::m_uiWindowsDlgMenuId;
    using CMDIFrameWndEx::m_wndClientArea;
    using CMDIFrameWndEx::OnCommand;
    using CMDIFrameWndEx::OnPaneCheck;
    using CMDIFrameWndEx::OnSetMenu;
    using CMDIFrameWndEx::OnToolbarContextMenu;
    using CMDIFrameWndEx::ShowPopupMenu;

    Frame() {
        windows.CreatePopupMenu();
        windows.AppendMenuW(MF_STRING, ID_WINDOW_NEW, L"New");
        CMenu file, help;
        file.CreatePopupMenu();
        file.AppendMenuW(MF_STRING, commandId, L"Command");
        help.CreatePopupMenu();
        help.AppendMenuW(MF_STRING, commandId + 1, L"About");
        bar.CreateMenu();
        bar.AppendMenuW(MF_POPUP, reinterpret_cast<UINT_PTR>(file.Detach()), L"File");
        bar.AppendMenuW(MF_POPUP, reinterpret_cast<UINT_PTR>(windows.GetSafeHmenu()), L"Window");
        bar.AppendMenuW(MF_POPUP, reinterpret_cast<UINT_PTR>(help.Detach()), L"Help");
    }
    ~Frame() {
        if (m_hWnd) DestroyWindow();
        windows.Detach();    // belonged to the menu of the frame
        bar.Detach();
    }
    void Open() {
        app.m_pMainWnd = this;
        CHECK(CWnd::CreateEx(0, AfxRegisterWndClass(0), L"Frame", WS_OVERLAPPEDWINDOW, 40, 30, 700, 500, nullptr, bar.GetSafeHmenu()));
        CHECK(EnableDocking(CBRS_ALIGN_ANY));
        ShowWindow(SW_SHOWNORMAL);
        Pump();
    }
    CRect Client() const {
        CRect bounds;
        ::GetWindowRect(m_hWndMDIClient, bounds);
        ScreenToClient(bounds);
        return bounds;
    }

    void PostNcDestroy() override {}
    void RecalcLayout(BOOL notify) override {
        ++layouts;
        if (deep) CMDIFrameWndEx::RecalcLayout(notify);
    }
    COleClientItem* GetInPlaceActiveItem() override {
        ++items;
        return nullptr;
    }
    void AdjustDockingLayout(HDWP positions) override {
        ++dockings;
        CMDIFrameWndEx::AdjustDockingLayout(positions);
    }
    void OnSizeMDIClient(const CRect&, const CRect& current) override {
        ++sizes;
        place = current;
    }
    BOOL OnShowPopupMenu(CMFCPopupMenu* popup) override {
        ++popups;
        return allowPopup && CMDIFrameWndEx::OnShowPopupMenu(popup);
    }
    BOOL OnCmdMsg(UINT id, int code, void* extra, AFX_CMDHANDLERINFO* info) override {
        if (id == commandId && code == CN_COMMAND) {
            if (!info) ++commands;
            return TRUE;
        }
        return CMDIFrameWndEx::OnCmdMsg(id, code, extra, info);
    }
    void OnSize(UINT type, int width, int height) { CMDIFrameWndEx::OnSize(type, width, height); }
};

void CheckMembers() {
    CHECK(RUNTIME_CLASS(CMDIFrameWndEx)->m_nObjectSize == int(sizeof(CMDIFrameWndEx)));
    Frame frame;
    CHECK(!frame.GetRibbonBar() && !frame.IsMenuBarAvailable() && !frame.IsPrintPreview() && !frame.IsFullScreen());
    CHECK(!frame.AreMDITabs() && !frame.IsMDITabbedGroup() && frame.GetMDITabGroups().IsEmpty());
    CHECK(frame.GetTearOffBars().IsEmpty() && !frame.CanConvertControlBarToMDIChild());
    frame.Open();
    CHECK(frame.m_wndClientArea.GetSafeHwnd() && frame.m_wndClientArea.GetSafeHwnd() == frame.m_hWndMDIClient);
    CHECK(CWnd::FromHandlePermanent(frame.m_hWndMDIClient) == &frame.m_wndClientArea);
    CHECK(frame.GetMDITabs().GetSafeHwnd() && !frame.GetMDITabs().IsWindowVisible());
    CHECK(frame.sizes > 0 && frame.layouts > 0);

    frame.EnablePaneMenu(TRUE, 0x7400, L"Customize", 0x7100);
    CHECK(frame.GetPaneMenuEntryID() == 0x7100);
    CHECK(frame.DestroyWindow());
    CHECK(!frame.m_wndClientArea.GetSafeHwnd());
}

void CheckLayout() {
    Frame frame;
    frame.Open();
    CRect inner;
    frame.GetClientRect(inner);
    CHECK(frame.Client() == inner && frame.place == inner);
    ToolBar bar;
    Pane pane;
    CHECK(bar.CreateEx(&frame, TBSTYLE_FLAT, WS_CHILD | WS_VISIBLE | CBRS_TOP | CBRS_GRIPPER | CBRS_SIZE_DYNAMIC, CRect(1, 1, 1, 1), toolBarId));
    bar.InsertButton(CMFCToolBarButton(commandId, -1, L"Button"));
    bar.EnableDocking(CBRS_ALIGN_ANY);
    frame.DockPane(&bar);
    CHECK(pane.Create(L"Pane", &frame, CRect(0, 0, 130, 100), TRUE, paneId, WS_CHILD | WS_VISIBLE | CBRS_LEFT | CBRS_FLOAT_MULTI));
    pane.EnableDocking(CBRS_ALIGN_ANY);
    frame.DockPane(&pane);
    Pump();
    CHECK(frame.GetPane(toolBarId) == &bar && frame.GetPane(paneId) == &pane && !frame.GetPane(0x6ff));
    CRect client = frame.Client();
    CHECK(client.top > 0 && client.left > 130 && client.BottomRight() == inner.BottomRight() && client == frame.place);
    CRect space;
    CHECK(frame.NegotiateBorderSpace(CFrameWnd::borderGet, space) && space == client);
    CHECK(frame.NegotiateBorderSpace(CFrameWnd::borderRequest, space));

    CHECK(frame.OnPaneCheck(toolBarId) && !bar.IsVisible() && frame.Client().top == 0);
    CHECK(frame.OnPaneCheck(toolBarId) && bar.IsVisible() && frame.Client() == client);
    CHECK(!frame.OnPaneCheck(0x6ff));
    frame.ShowPane(&pane, FALSE, FALSE, FALSE);
    CHECK(frame.Client().left == 0);
    frame.ShowPane(&pane, TRUE, FALSE, FALSE);
    CHECK(frame.Client() == client);

    // A layout inside of a layout does nothing. AdjustClientArea alone puts the client back.
    ::SetWindowPos(frame.m_hWndMDIClient, nullptr, 0, 0, 20, 20, SWP_NOZORDER | SWP_NOACTIVATE);
    frame.AdjustClientArea();
    CHECK(frame.Client() == client);
    CHECK(frame.DestroyWindow());
}

void CheckSizes() {
    Frame frame;
    frame.Open();
    frame.deep = false;
    const auto size = [&](UINT type, int layouts, int dockings) {
        frame.layouts = frame.dockings = 0;
        frame.OnSize(type, 300, 200);
        return frame.layouts == layouts && frame.dockings == dockings;
    };
    CHECK(size(SIZE_RESTORED, 2, 1) && !frame.m_bWasMaximized);
    CHECK(size(SIZE_MAXIMIZED, 2, 0) && frame.m_bWasMaximized && !frame.m_bIsMinimized);
    CHECK(size(SIZE_RESTORED, 2, 0) && !frame.m_bWasMaximized);
    CHECK(size(SIZE_MINIMIZED, 0, 0) && frame.m_bIsMinimized && !frame.m_bWasMaximized);
    CHECK(size(SIZE_RESTORED, 2, 1) && !frame.m_bIsMinimized);
    frame.m_bClosing = TRUE;
    CHECK(size(SIZE_RESTORED, 1, 0));
    frame.m_bClosing = FALSE;

    // The visual manager shapes a frame whose caption it draws.
    CMFCVisualManager::SetDefaultManager(RUNTIME_CLASS(Look));
    CMFCVisualManager::GetInstance();
    Look::regions = 0;
    CHECK(size(SIZE_RESTORED, 2, 1) && Look::regions == 0);
    Look::ownerDraw = TRUE;
    CHECK(size(SIZE_RESTORED, 2, 1));
    CRect bounds;
    frame.GetWindowRect(bounds);
    CHECK(Look::regions > 0 && Look::shape == bounds.Size());
    frame.ShowWindow(SW_HIDE);
    Look::regions = 0;
    CHECK(size(SIZE_RESTORED, 2, 1) && Look::regions > 0);
    Look::ownerDraw = FALSE;
    CMFCVisualManager::SetDefaultManager(nullptr);
    CHECK(frame.DestroyWindow());
}

void CheckTabs() {
    Frame frame;
    frame.Open();
    CRect inner;
    frame.GetClientRect(inner);
    Child children[3];
    int type = -1;
    frame.EnableMDITabs(TRUE, FALSE, CMFCTabCtrl::LOCATION_TOP);
    CHECK(frame.AreMDITabs(&type) && type == 1 && !frame.IsMDITabbedGroup());
    for (auto& child : children) CHECK(child.Open(frame, L"Document"));
    Pump();
    frame.m_wndClientArea.UpdateTabs();
    frame.items = 0;
    frame.RecalcLayout(TRUE);
    CHECK(frame.items == 1);    // each layout asks for an object that is edited in place
    CMFCTabCtrl& tabs = frame.GetMDITabs();
    CHECK(tabs.IsWindowVisible() && tabs.GetTabsNum() == 3);
    CHECK(frame.Client().top > 0);      // below the tabs
    frame.MDIActivate(&children[0]);
    Pump();
    CHECK(tabs.GetTabWnd(tabs.GetActiveTab()) == &children[0]);
    frame.EnableMDITabs(FALSE);
    CHECK(!frame.AreMDITabs(&type) && type == 0);

    CMDITabInfo info;
    frame.EnableMDITabbedGroups(TRUE, info);
    CHECK(frame.AreMDITabs(&type) && type == 2 && frame.IsMDITabbedGroup());
    Pump();
    frame.m_wndClientArea.UpdateTabs();
    CHECK(frame.GetMDITabGroups().GetCount() == 1);
    CHECK(frame.IsMemberOfMDITabGroup(static_cast<CWnd*>(const_cast<CObject*>(frame.GetMDITabGroups().GetHead()))));
    CHECK(!frame.IsMemberOfMDITabGroup(&children[1]));
    CHECK(frame.GetMDITabsContextMenuAllowedItems() == (AFX_MDI_CREATE_VERT_GROUP | AFX_MDI_CREATE_HORZ_GROUP));
    frame.MDITabNewGroup();
    Pump();
    CHECK(frame.GetMDITabGroups().GetCount() == 2);
    CHECK(frame.GetMDITabsContextMenuAllowedItems() & AFX_MDI_CAN_MOVE_PREV);
    frame.MDITabMoveToNextGroup(FALSE);
    Pump();
    CHECK(frame.GetMDITabGroups().GetCount() == 1);
    for (auto& child : children) child.DestroyWindow();
    CHECK(frame.DestroyWindow());
}

void CheckPaneAsDocument(bool floating) {
    Frame frame;
    frame.Open();
    Pane pane;
    CHECK(pane.Create(L"Files", &frame, CRect(0, 0, 130, 100), TRUE, paneId, WS_CHILD | WS_VISIBLE | CBRS_LEFT | CBRS_FLOAT_MULTI));
    pane.EnableDocking(CBRS_ALIGN_ANY);
    frame.DockPane(&pane);
    if (floating) pane.FloatPane(CRect(300, 200, 500, 400));
    Pump();
    CRect before, after;
    pane.GetWindowRect(before);
    CMDIChildWndEx* document = frame.ControlBarToTabbedDocument(&pane);
    CHECK(document && pane.GetParent() == document && pane.IsWindowVisible());
    if (!document) return;
    CString title;
    document->GetWindowTextW(title);
    CHECK(title == L"Files" && frame.MDIGetActive() == document && frame.Client().left == 0);
    CHECK(frame.TabbedDocumentToControlBar(document));
    CHECK(!frame.MDIGetActive() && pane.IsWindowVisible());
    pane.GetWindowRect(after);
    CHECK(after == before);
    Child plain;
    CHECK(plain.Open(frame, L"Plain") && !frame.TabbedDocumentToControlBar(&plain));
    CHECK(!frame.CreateDocumentWindow(L"none", nullptr));
    CHECK(plain.DestroyWindow());
    CHECK(frame.DestroyWindow());
}

// Creates a popup menu with two commands and counts the item for the windows dialog.
int DialogItems(Frame& frame, UINT command) {
    const HMENU menu = ::CreatePopupMenu();
    ::AppendMenuW(menu, MF_STRING, 1, L"One");
    ::AppendMenuW(menu, MF_STRING, command, L"Two");
    auto* popup = new CMFCPopupMenu;
    popup->SetAutoDestroy(FALSE);
    if (!popup->Create(&frame, 100, 100, menu, FALSE, TRUE)) return -1;
    int count = 0;
    for (int i = 0; i < popup->GetMenuItemCount(); ++i) count += popup->GetMenuItem(i)->m_nID == dialogId;
    popup->SendMessage(WM_CLOSE);
    Pump();
    return count;
}

void CheckMenus() {
    Frame frame;
    frame.Open();
    MenuBar bar;
    CHECK(bar.Create(&frame));
    bar.EnableDocking(CBRS_ALIGN_ANY);
    frame.DockPane(&bar);
    CHECK(frame.IsMenuBarAvailable() && frame.GetMenuBar() == &bar && !::GetMenu(frame) && bar.GetCount() == 3);
    CHECK(frame.OnSetMenu(frame.windows) && bar.GetCount() == 1);
    CHECK(frame.OnSetMenu(nullptr) && bar.GetCount() == 3);

    // The item for the windows dialog appears in the menu of the window commands.
    CMenu list;
    list.CreatePopupMenu();
    frame.m_hmenuWindow = list;
    CHECK(DialogItems(frame, ID_WINDOW_NEW) == 0);
    frame.EnableWindowsDialog(dialogId, L"Windows", TRUE, TRUE);
    CHECK(frame.m_uiWindowsDlgMenuId == dialogId && frame.m_strWindowsDlgMenuText == L"Windows");
    CHECK(frame.m_bShowWindowsDlgAlways && frame.m_bShowWindowsDlgHelpButton);
    CHECK(DialogItems(frame, ID_WINDOW_NEW) == 1 && DialogItems(frame, ID_WINDOW_TILE_HORZ) == 1 && DialogItems(frame, 2) == 0);
    frame.EnableWindowsDialog(dialogId, L"Windows", FALSE);
    CHECK(DialogItems(frame, ID_WINDOW_NEW) == 0);
    list.AppendMenuW(MF_STRING, moreWindows, L"More");
    CHECK(DialogItems(frame, ID_WINDOW_NEW) == 1);
    frame.m_hmenuWindow = nullptr;
    CHECK(DialogItems(frame, ID_WINDOW_NEW) == 0);
    bool thrown = false;
    try { frame.EnableWindowsDialog(0, L"No command"); }
    catch (CException* error) { thrown = true; error->Delete(); }
    CHECK(thrown && frame.m_uiWindowsDlgMenuId == dialogId);

    frame.popups = 0;
    frame.allowPopup = FALSE;
    CHECK(DialogItems(frame, 2) == -1 && frame.popups > 0);
    CHECK(frame.OnToolbarContextMenu(0, 0) == TRUE && !CMFCPopupMenu::GetActiveMenu());

    // A maximized document has its buttons in the menu bar.
    Child child;
    CHECK(child.Open(frame, L"Document"));
    frame.MDIMaximize(&child);
    bar.SetMaximizeMode(FALSE);
    CHECK(bar.GetCount() == 3);
    frame.OnUpdateFrameMenu(nullptr);
    CHECK(bar.GetCount() > 3);
    frame.MDIRestore(&child);
    frame.OnUpdateFrameMenu(nullptr);
    CHECK(bar.GetCount() == 3);
    child.DestroyWindow();
    CHECK(frame.DestroyWindow());
}

void CheckCommands() {
    Frame frame;
    frame.Open();
    CHECK(frame.OnCommand(commandId, 0) && frame.OnCommand(MAKEWPARAM(commandId, 1), 0));
    const int commands = frame.commands;
    CHECK(commands > 0);
    CMFCToolBar::SetCustomizeMode(TRUE);
    CHECK(!frame.OnCommand(commandId, 0) && frame.commands == commands);
    CMFCToolBar::SetCustomizeMode(FALSE);
    CHECK(frame.DestroyWindow());
}

void CheckPreviewAndClosing() {
    Frame frame;
    frame.Open();
    ToolBar bar;
    CHECK(bar.CreateEx(&frame, TBSTYLE_FLAT, WS_CHILD | WS_VISIBLE | CBRS_TOP | CBRS_SIZE_DYNAMIC, CRect(1, 1, 1, 1), toolBarId));
    bar.EnableDocking(CBRS_ALIGN_ANY);
    frame.DockPane(&bar);
    CPrintPreviewState state;
    const DWORD bars = state.dwStates;
    frame.OnSetPreviewMode(TRUE, &state);
    CHECK(frame.IsPrintPreview() && !bar.IsWindowVisible() && !::IsWindowVisible(frame.m_hWndMDIClient) && !::GetMenu(frame));
    CHECK(state.hMenu && state.dwStates == bars);
    frame.OnSetPreviewMode(FALSE, &state);
    CHECK(!frame.IsPrintPreview() && bar.IsWindowVisible() && ::IsWindowVisible(frame.m_hWndMDIClient));

    // With a preview open, closing the frame closes only the preview.
    struct Preview : CFrameWnd {
        int closes = 0;
        void PostNcDestroy() override {}
        LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam) override {
            if (message != WM_CLOSE) return CFrameWnd::WindowProc(message, wParam, lParam);
            ++closes;
            return 0;
        }
    } preview;
    CHECK(preview.Create(nullptr, L"Preview", WS_OVERLAPPEDWINDOW));
    frame.SetPrintPreviewFrame(&preview);
    app.closing = 0;
    frame.SendMessage(WM_CLOSE);
    CHECK(preview.closes == 1 && !frame.m_pPrintPreviewFrame && frame.m_hWnd && !frame.m_bClosing && app.closing == 0);
    preview.DestroyWindow();
    frame.SendMessage(WM_CLOSE);
    CHECK(!frame.m_hWnd && app.closing == 1);
}
}

int main() {
    using namespace mdi_frame_ex;
    std::setvbuf(stdout, nullptr, _IONBF, 0);
    if (!AfxWinInit(::GetModuleHandleW(nullptr), nullptr, ::GetCommandLineW(), SW_SHOWNORMAL) || !AfxOleInit()) {
        std::puts("MFC did not start");
        ::TerminateProcess(::GetCurrentProcess(), 1);
    }
    app.InitContextMenuManager();
    CheckMembers();
    CheckLayout();
    CheckSizes();
    CheckTabs();
    CheckPaneAsDocument(false);
    CheckPaneAsDocument(true);
    CheckMenus();
    CheckCommands();
    CheckPreviewAndClosing();
    std::printf(failures ? "%d checks failed\n" : "Extended MDI frame checks passed\n", failures);
    ::TerminateProcess(::GetCurrentProcess(), failures != 0);
}
