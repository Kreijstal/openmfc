// SDK-level tests of the Feature Pack in-place frames with private host windows.
#define _AFX_NOFORCE_LIBS
#define _ATL_NO_DEFAULT_LIBS
#include <afxwin.h>
#include <afxext.h>
#include <afxole.h>
#include <afxcontrolbars.h>
#include <afxoleipframewndex.h>
#include <afxoledocipframewndex.h>
#include <afxolecntrframewndex.h>
#include <afxpreviewviewex.h>
#include <cstdio>

// The SDK declares g_pTopLevelFrame without dllimport, so bind its import slot.
extern "C" CFrameWnd** topLevelFrameSlot;
#pragma comment(linker, "/alternatename:topLevelFrameSlot=__imp_?g_pTopLevelFrame@@3PEAVCFrameWnd@@EA")

// A client visual manager keeps the drawing callbacks on this side of the ABI.
struct FrameVisuals : CMFCVisualManager { DECLARE_DYNCREATE(FrameVisuals) };
IMPLEMENT_DYNCREATE(FrameVisuals, CMFCVisualManager)

namespace {
constexpr UINT idleUpdate = 0x363; // WM_IDLEUPDATECMDUI

struct App final : CWinAppEx {
    int closing = 0, stored = 0;
    CFrameImpl* closingFrame = nullptr;
    void Prepare() {
        SetRegistryKey(L"OpenMFC in-place frame tests");
        SetRegistryBase(L"Frames");
    }
    void OnClosingMainFrame(CFrameImpl* frame) override { ++closing; closingFrame = frame; }
    BOOL StoreWindowPlacement(const CRect&, int, int) override { ++stored; return TRUE; }
} app;
int failures = 0;
#define CHECK(test) do { if (!(test)) { ++failures; std::printf("FAIL %s line %d: %s\n", className, __LINE__, #test); } } while (0)

CFrameWnd*& TopLevel() { return *topLevelFrameSlot; }

HWND Plain(DWORD style, HWND parent, const RECT& r) {
    return ::CreateWindowW(L"STATIC", L"", style, r.left, r.top, r.right - r.left, r.bottom - r.top,
                           parent, nullptr, nullptr, nullptr);
}

// An active popup menu that only records what the frame sends to it.
struct Popup final : CMFCPopupMenu {
    int closes = 0, keys = 0;
    WPARAM key = 0;
    CFrameWnd* top = nullptr;
    LRESULT WindowProc(UINT message, WPARAM w, LPARAM l) override {
        if (message == WM_CLOSE) { ++closes; return 0; }
        if (message == WM_KEYDOWN) { ++keys; key = w; return 0; }
        return ::DefWindowProc(m_hWnd, message, w, l);
    }
    bool Show(CFrameWnd* frame) {
        const HWND window = Plain(WS_POPUP, nullptr, CRect(500, 400, 600, 500));
        if (!window || !SubclassWindow(window)) return false;
        Activate(frame);
        return true;
    }
    void Activate(CFrameWnd* frame) {
        closes = keys = 0;
        ActivatePopupMenu(top = frame, this);
    }
    void Close() {
        ActivatePopupMenu(top, nullptr);
        ::DestroyWindow(Detach());
    }
};

// An empty floating frame closes itself with a posted message.
void PumpMessages() {
    MSG message;
    while (::PeekMessageW(&message, nullptr, 0, 0, PM_REMOVE)) ::DispatchMessageW(&message);
}

struct MiniFrame final : CPaneFrameWnd {
    int idles = 0;
    LRESULT WindowProc(UINT message, WPARAM w, LPARAM l) override {
        if (message == idleUpdate) { ++idles; return 0; }
        return ::DefWindowProc(m_hWnd, message, w, l);
    }
    bool Open() { return SubclassWindow(Plain(WS_POPUP, nullptr, CRect(0, 0, 9, 9))) != FALSE; }
    void Close() { ::DestroyWindow(Detach()); }
};

struct ToolBar final : CMFCToolBar { using CMFCToolBar::RebuildAccelerationKeys; };

struct Container final : COleCntrFrameWndEx {
    using COleCntrFrameWndEx::COleCntrFrameWndEx;
    using COleCntrFrameWndEx::m_dockManager;
    void PostNcDestroy() override {}
};

// Reports the class whose geometry the frame manages during print preview.
struct Preview final : CView {
    CRuntimeClass* GetRuntimeClass() const override { return RUNTIME_CLASS(CPreviewViewEx); }
    void PostNcDestroy() override {}
    void OnDraw(CDC*) override {}
};

struct UpdateUI final : CCmdUI {
    void Enable(BOOL) override {}
    void SetCheck(int) override {}
    void SetText(LPCTSTR) override {}
};

template <class Base> struct Frame final : Base {
    using Base::OnActivate;
    using Base::OnClose;
    using Base::OnDestroy;
    using Base::OnMenuChar;
    using Base::OnToolbarCreateNew;
    using Base::OnToolbarDelete;
    using Base::OnContextHelp;
    using Base::OnIdleUpdateCmdUI;
    using Base::OnCommand;
    using Base::HtmlHelp;
    using Base::InitUserToolbars;
    using Base::GetUserToolBarByIndex;
    using Base::m_bContextHelp;
    using Base::m_hwndLastTopLevelFrame;
    using Base::m_Impl;
    using Base::m_dockManager;
    using Base::m_pMainFrame;
    using Base::m_hAccelTable;
    using Base::m_pViewActive;
    using Base::m_bInRecalcLayout;

    UINT accept = 0;
    int commands = 0, cancels = 0, menuDefaults = 0;
    LPARAM menuParam = 0;

    LRESULT DefWindowProc(UINT message, WPARAM w, LPARAM l) override {
        if (message == WM_MDISETMENU && !w) { ++menuDefaults; menuParam = l; }
        return Base::DefWindowProc(message, w, l);
    }
    void PostNcDestroy() override {}
    LRESULT WindowProc(UINT message, WPARAM w, LPARAM l) override {
        if (message == WM_CANCELMODE) ++cancels;
        return Base::WindowProc(message, w, l);
    }
    BOOL OnCmdMsg(UINT id, int code, void* extra, AFX_CMDHANDLERINFO* info) override {
        if (accept && id == accept) {
            if (code == CN_COMMAND && !info) ++commands;
            return code == CN_COMMAND;
        }
        return Base::OnCmdMsg(id, code, extra, info);
    }
    bool Open(CWnd& owner, DWORD style = WS_POPUP) {
        return this->Create(nullptr, L"in-place", style | WS_CLIPCHILDREN, CRect(20, 20, 220, 170), &owner) != FALSE;
    }
    bool OpenDocking(CWnd& owner) {
        if (!Open(owner, WS_CHILD | WS_VISIBLE)) return false;
        this->RepositionFrame(CRect(20, 20, 220, 170), CRect(0, 0, 1000, 1000));
        return m_dockManager.Create(this) && this->EnableDocking(CBRS_ALIGN_ANY);
    }
};

template <class Base> struct Tests {
    using TestFrame = Frame<Base>;
    const char* className;
    CWnd& owner;

    void Loading() {
        TestFrame frame;
        frame.LoadFrame(777, WS_CHILD | WS_BORDER | WS_CLIPSIBLINGS, &owner, nullptr);
        CHECK(frame.GetDefaultResId() == 777);
        if (frame.m_hWnd) frame.DestroyWindow();
    }

    void Activation() {
        TestFrame first, second;
        CHECK(first.Open(owner) && second.Open(owner));
        TopLevel() = nullptr;
        first.OnActivate(WA_ACTIVE, nullptr, FALSE);
        CHECK(TopLevel() == &first && !first.m_hwndLastTopLevelFrame);
        second.OnActivate(WA_CLICKACTIVE, nullptr, FALSE);
        CHECK(TopLevel() == &second && second.m_hwndLastTopLevelFrame == first.m_hWnd);
        // Only the current top-level frame gives the role back.
        first.OnActivate(WA_INACTIVE, nullptr, FALSE);
        CHECK(TopLevel() == &second);

        Popup popup;
        CHECK(popup.Show(&second));
        second.OnActivate(WA_INACTIVE, nullptr, FALSE);
        CHECK(popup.closes == 1 && TopLevel() == &first);
        first.OnActivate(WA_INACTIVE, nullptr, FALSE);
        CHECK(popup.closes == 2 && !TopLevel());

        first.OnActivate(WA_ACTIVE, nullptr, FALSE);
        first.OnActivate(WA_ACTIVE, nullptr, FALSE);
        CHECK(first.m_hwndLastTopLevelFrame == first.m_hWnd);
        first.OnActivate(WA_INACTIVE, nullptr, FALSE);
        CHECK(TopLevel() == &first);
        popup.Close();
        TopLevel() = nullptr;
        first.DestroyWindow();
        second.DestroyWindow();
    }

    void Destruction() {
        TestFrame outer, inner;
        CHECK(outer.Open(owner) && inner.Open(owner));
        TopLevel() = &outer;
        inner.OnActivate(WA_ACTIVE, nullptr, FALSE);
        ACCEL accelerator{FVIRTKEY, VK_F5, 100};
        const HACCEL table = ::CreateAcceleratorTable(&accelerator, 1);
        inner.m_hAccelTable = table;
        const HWND children[] = {Plain(WS_CHILD, inner.m_hWnd, CRect(0, 0, 5, 5)),
                                 Plain(WS_CHILD, inner.m_hWnd, CRect(5, 5, 9, 9))};
        Popup popup;
        CHECK(popup.Show(&inner));
        inner.OnDestroy();
        CHECK(popup.closes == 1);
        CHECK(TopLevel() == &outer);
        CHECK(!inner.m_hAccelTable && !::CopyAcceleratorTable(table, nullptr, 0));
        CHECK(!::IsWindow(children[0]) && !::IsWindow(children[1]));
        CHECK(::IsWindow(inner.m_hWnd));
        popup.Close();
        TopLevel() = nullptr;
        inner.DestroyWindow();
        outer.DestroyWindow();
    }

    void Closing() {
        TestFrame frame;
        CHECK(frame.Open(owner));
        app.closing = app.stored = 0;
        frame.OnClose();
        CHECK(app.closing == 1 && app.closingFrame == &frame.m_Impl);
        CHECK(app.stored == 1);
        CHECK(!frame.m_hWnd);
    }

    void Commands() {
        constexpr UINT id = 0x9100;
        const WPARAM accelerator = MAKEWPARAM(id, 1);
        TestFrame frame;
        CHECK(frame.Open(owner));
        frame.accept = id;
        CHECK(frame.OnCommand(id, 0) && frame.commands == 1);
        CHECK(frame.OnCommand(accelerator, 0) && frame.commands == 2);

        // An accelerator dismisses the open menu instead of running.
        Popup popup;
        CHECK(popup.Show(&frame));
        CHECK(frame.OnCommand(accelerator, 0) && frame.commands == 2);
        CHECK(popup.keys == 1 && popup.key == VK_ESCAPE);
        CHECK(frame.OnCommand(id, 0) && frame.commands == 3 && popup.keys == 1);
        popup.Close();

        CMFCToolBar::SetCustomizeMode(TRUE);
        CHECK(!frame.OnCommand(id, 0) && !frame.OnCommand(accelerator, 0) && frame.commands == 3);
        CMFCToolBar::SetCustomizeMode(FALSE);
        CHECK(frame.OnCommand(id, 0) && frame.commands == 4);
        frame.DestroyWindow();
    }

    void Translation() {
        TestFrame frame;
        CHECK(frame.Open(owner));
        frame.SetWindowPos(nullptr, 20, 30, 300, 200, SWP_NOZORDER | SWP_NOACTIVATE);
        Popup popup;
        CHECK(popup.Show(&frame));

        MSG message{frame.m_hWnd, WM_KEYDOWN, VK_DOWN, 1};
        CHECK(frame.PreTranslateMessage(&message));
        CHECK(popup.keys == 1 && popup.key == VK_DOWN);
        message.wParam = VK_F1;
        CHECK(!frame.PreTranslateMessage(&message) && popup.keys == 1);

        // Popup covers (500,400)-(600,500) on the screen.
        const auto send = [&](UINT id, int x, int y, bool client) {
            CPoint point(x, y);
            if (client) frame.ScreenToClient(&point);
            popup.Activate(&frame);
            message = {frame.m_hWnd, id, 0, MAKELPARAM(point.x, point.y)};
            return frame.PreTranslateMessage(&message);
        };
        CHECK(send(WM_MOUSEMOVE, 490, 450, true) && !send(WM_MOUSEMOVE, 505, 450, true));
        CHECK(!send(WM_MOUSEMOVE, 595, 450, true) && send(WM_MOUSEMOVE, 605, 450, true));
        CHECK(!send(WM_NCMOUSEMOVE, 490, 450, false));

        const struct { UINT id; bool client, dismisses; } clicks[] = {
            {WM_NCLBUTTONDOWN, false, true}, {WM_NCLBUTTONUP, false, true}, {WM_NCLBUTTONDBLCLK, false, false},
            {WM_NCRBUTTONDOWN, false, true}, {WM_NCRBUTTONUP, false, true}, {WM_NCRBUTTONDBLCLK, false, false},
            {WM_NCMBUTTONDOWN, false, true}, {WM_NCMBUTTONUP, false, true}, {WM_NCMBUTTONDBLCLK, false, false},
            {WM_LBUTTONDOWN, true, true}, {WM_LBUTTONUP, true, false}, {WM_LBUTTONDBLCLK, true, true},
            {WM_RBUTTONDOWN, true, true}, {WM_RBUTTONUP, true, true}, {WM_RBUTTONDBLCLK, true, true},
            {WM_MBUTTONDOWN, true, true}, {WM_MBUTTONUP, true, true}, {WM_MBUTTONDBLCLK, true, true}};
        for (const auto& click : clicks) {
            const bool outside = !send(click.id, 490, 450, click.client) && popup.closes == int(click.dismisses);
            const bool farSide = !send(click.id, 605, 450, click.client) && popup.closes == int(click.dismisses);
            const bool inside = !send(click.id, 505, 450, click.client) && popup.closes == 0;
            if (!outside || !farSide || !inside) {
                std::printf("click message %x\n", click.id);
                CHECK(outside && farSide && inside);
            }
        }
        popup.Close();

        message = {frame.m_hWnd, WM_LBUTTONDOWN, 0, MAKELPARAM(5, 5)};
        CHECK(!frame.PreTranslateMessage(&message));
        const HWND gone = Plain(WS_POPUP, nullptr, CRect(0, 0, 5, 5));
        ::DestroyWindow(gone);
        message.hwnd = gone;
        CHECK(frame.PreTranslateMessage(&message));
        frame.DestroyWindow();
    }

    void Help() {
        // HELP_QUIT never starts the help viewer. CWnd::WinHelp cancels modes
        // first, the context help branch does not.
        TestFrame frame;
        CHECK(frame.Open(owner));
        CHECK(!frame.m_bContextHelp);
        frame.WinHelp(0, HELP_QUIT);
        CHECK(frame.cancels > 0);
        frame.m_bContextHelp = TRUE;
        frame.cancels = 0;
        frame.WinHelp(5, HELP_QUIT);
        CHECK(frame.cancels > 0 && frame.m_bContextHelp);
        frame.cancels = 0;
        frame.WinHelp(0, HELP_QUIT);
        CHECK(!frame.cancels && !frame.m_bContextHelp);
        frame.m_bContextHelp = TRUE;
        frame.HtmlHelp(0, 0x12);
        CHECK(!frame.cancels && !frame.m_bContextHelp);
        frame.m_bContextHelp = TRUE;
        frame.OnContextHelp();
        CHECK(!frame.m_bContextHelp);
        frame.DestroyWindow();
    }

    void ToolBars() {
        TestFrame frame;
        CHECK(frame.OpenDocking(owner));
        app.m_pMainWnd = &frame;
        frame.InitUserToolbars(L"ToolBars", 0x7100, 0x7102);
        const LRESULT result = frame.OnToolbarCreateNew(0, LPARAM(L"Mine"));
        auto* bar = reinterpret_cast<CMFCToolBar*>(result);
        CHECK(bar && bar == frame.GetUserToolBarByIndex(0));
        if (bar) {
            CString name;
            bar->GetWindowText(name);
            CHECK(name == L"Mine" && bar->GetDlgCtrlID() == 0x7100);
            CHECK(frame.OnToolbarDelete(0, result));
            CHECK(!frame.GetUserToolBarByIndex(0));
            PumpMessages();
        }
        bool thrown = false;
        try {
            frame.OnToolbarCreateNew(0, 0);
        } catch (CInvalidArgException* error) {
            thrown = true;
            error->Delete();
        }
        CHECK(thrown);
        app.m_pMainWnd = nullptr;
        frame.DestroyWindow();
    }

    void IdleUpdate() {
        TestFrame frame;
        CHECK(frame.OpenDocking(owner));
        Container container(&frame);
        CHECK(container.Create(nullptr, L"", WS_POPUP, CRect(0, 0, 200, 200)));
        container.m_dockManager.Create(&container);
        MiniFrame own, contained;
        CHECK(own.Open() && contained.Open());
        CHECK(frame.m_dockManager.AddMiniFrame(&own) && container.m_dockManager.AddMiniFrame(&contained));
        CHECK(!frame.OnIdleUpdateCmdUI(TRUE, 0));
        CHECK(own.idles == 1 && contained.idles == 0);
        frame.m_pMainFrame = &container;
        CHECK(frame.GetContainerFrameWindow() == &container);
        CHECK(!frame.OnIdleUpdateCmdUI(TRUE, 0));
        CHECK(own.idles == 2 && contained.idles == 1);
        frame.m_pMainFrame = nullptr;
        frame.m_dockManager.RemoveMiniFrame(&own);
        container.m_dockManager.RemoveMiniFrame(&contained);
        own.Close();
        contained.Close();
        frame.DestroyWindow();
    }

    void MenuCharacters() {
        TestFrame frame;
        CHECK(frame.Open(owner));
        frame.accept = 0x9100;
        ToolBar bar;
        CHECK(bar.Create(&frame, WS_CHILD | WS_VISIBLE | CBRS_TOP, 0x7200));
        CMFCToolBarButton button(0x9100, -1, L"&Quit");
        button.m_bText = TRUE;
        CHECK(bar.InsertButton(button) == 0);
        bar.RebuildAccelerationKeys();
        CHECK(DWORD(frame.OnMenuChar('Q', 0, nullptr)) == 0xffff0002);
        CHECK(!frame.OnMenuChar('Z', 0, nullptr));
        bar.ShowWindow(SW_HIDE);
        CHECK(!frame.OnMenuChar('Q', 0, nullptr));
        bar.DestroyWindow();
        frame.DestroyWindow();
    }

    void Layout() {
        TestFrame frame;
        CHECK(frame.OpenDocking(owner));
        frame.RecalcLayout(TRUE);
        CRect bounds;
        frame.GetWindowRect(bounds);
        owner.ScreenToClient(bounds);
        CHECK(bounds == CRect(20, 20, 220, 170));

        Preview view;
        const CRect initial(1, 2, 31, 42);
        CHECK(view.Attach(Plain(WS_CHILD, frame.m_hWnd, initial)));
        const auto position = [&]() {
            CRect r;
            view.GetWindowRect(r);
            frame.ScreenToClient(r);
            return r;
        };
        frame.m_pViewActive = &view;
        frame.RecalcLayout(TRUE);
        CHECK(position() == initial);
        frame.m_dockManager.SetPrintPreviewMode(TRUE, nullptr);
        frame.RecalcLayout(TRUE);
        CRect client;
        frame.GetClientRect(client);
        CHECK(!client.IsRectEmpty() && position() == client);
        CHECK(!frame.m_bInRecalcLayout);

        view.MoveWindow(initial);
        frame.m_bInRecalcLayout = TRUE;
        frame.RecalcLayout(TRUE);
        CHECK(position() == initial && frame.m_bInRecalcLayout);
        frame.m_bInRecalcLayout = FALSE;
        frame.m_dockManager.SetPrintPreviewMode(FALSE, nullptr);
        frame.m_pViewActive = nullptr;
        ::DestroyWindow(view.Detach());
        frame.DestroyWindow();
    }

    void PaneCommands() {
        TestFrame frame;
        CHECK(frame.OpenDocking(owner));
        ToolBar bar;
        CHECK(bar.Create(&frame, WS_CHILD | WS_VISIBLE | CBRS_TOP, 0x7300));
        bar.SetWindowText(L"Pane");
        bar.EnableDocking(CBRS_ALIGN_ANY);
        CHECK(frame.AddPane(&bar) && frame.GetPane(0x7300) == &bar);
        frame.EnablePaneMenu(TRUE, 0x9200, L"Customize", 0x9201);
        CMenu menu;
        menu.CreatePopupMenu();
        frame.m_dockManager.BuildPanesMenu(menu, FALSE);
        CHECK(menu.GetMenuItemID(0) == 0x7300);
        const auto visible = [&]() { return (bar.GetStyle() & WS_VISIBLE) != 0; };

        UpdateUI ui;
        ui.m_nID = 0x7300;
        CHECK(!frame.OnCmdMsg(0x7300, CN_UPDATE_COMMAND_UI, &ui, nullptr) && visible());
        frame.m_dockManager.BuildPanesMenu(menu, FALSE); // each menu serves one command
        CHECK(frame.OnCmdMsg(0x7300, CN_COMMAND, nullptr, nullptr) && !visible());
        frame.m_dockManager.BuildPanesMenu(menu, FALSE);
        CHECK(frame.OnCmdMsg(0x7300, CN_COMMAND, nullptr, nullptr) && visible());
        CHECK(!frame.OnCmdMsg(0x7399, CN_COMMAND, nullptr, nullptr) && visible());
        frame.RemovePaneFromDockManager(&bar, FALSE, FALSE, FALSE, nullptr);
        bar.DestroyWindow();
        frame.DestroyWindow();
    }

    // The class maps route window messages and commands to the handlers.
    void Messages() {
        TestFrame frame;
        CHECK(frame.OpenDocking(owner));
        app.m_pMainWnd = &frame;
        TopLevel() = nullptr;
        frame.SendMessage(WM_ACTIVATE, WA_ACTIVE);
        CHECK(TopLevel() == &frame);
        frame.SendMessage(WM_ACTIVATE, WA_INACTIVE);
        CHECK(!TopLevel());

        MiniFrame mini;
        CHECK(mini.Open() && frame.m_dockManager.AddMiniFrame(&mini));
        frame.SendMessage(idleUpdate, TRUE);
        CHECK(mini.idles == 1);
        frame.m_dockManager.RemoveMiniFrame(&mini);
        mini.Close();

        frame.InitUserToolbars(L"ToolBars", 0x7100, 0x7102);
        const LRESULT made = frame.SendMessage(AFX_WM_CREATETOOLBAR, 0, LPARAM(L"Mine"));
        CHECK(made && made == LRESULT(frame.GetUserToolBarByIndex(0)));
        if (made) CHECK(frame.SendMessage(AFX_WM_DELETETOOLBAR, 0, made) && !frame.GetUserToolBarByIndex(0));
        PumpMessages();
        CHECK(frame.SendMessage(AFX_WM_TOOLBARMENU, 0, 0) == 1);

        frame.accept = 0x9100;
        ToolBar bar;
        CHECK(bar.Create(&frame, WS_CHILD | WS_VISIBLE | CBRS_TOP, 0x7200));
        CMFCToolBarButton button(0x9100, -1, L"&Quit");
        button.m_bText = TRUE;
        bar.InsertButton(button);
        bar.RebuildAccelerationKeys();
        CHECK(DWORD(frame.SendMessage(WM_MENUCHAR, 'Q')) == 0xffff0002);
        bar.DestroyWindow();

        frame.menuDefaults = 0;
        frame.SendMessage(WM_MDISETMENU, 0, 0x1234);
        CHECK(frame.menuDefaults == 1 && frame.menuParam == 0x1234);
        // Context help is a command that applications map themselves.
        CHECK(!frame.OnCmdMsg(ID_CONTEXT_HELP, CN_COMMAND, nullptr, nullptr));

        TopLevel() = &frame;
        app.closing = 0;
        frame.SendMessage(WM_CLOSE);
        CHECK(app.closing == 1 && !frame.m_hWnd && !TopLevel());
        app.m_pMainWnd = nullptr;
    }

    void DynamicCreation() {
        CRuntimeClass* type = RUNTIME_CLASS(Base);
        auto* frame = static_cast<COleIPFrameWnd*>(type->CreateObject());
        CHECK(frame && frame->IsKindOf(type));
        if (!frame) return;
        CHECK(frame->Create(nullptr, L"", WS_CHILD | WS_CLIPCHILDREN, CRect(0, 0, 90, 80), &owner));
        frame->COleIPFrameWnd::RepositionFrame(CRect(5, 6, 105, 86), CRect(0, 0, 1000, 1000));
        CRect bounds;
        frame->GetWindowRect(bounds);
        owner.ScreenToClient(bounds);
        CHECK(bounds == CRect(5, 6, 105, 86));

        Popup popup;
        CHECK(popup.Show(frame));
        MSG message{frame->m_hWnd, WM_KEYDOWN, VK_DOWN, 1};
        CHECK(frame->PreTranslateMessage(&message) && popup.key == VK_DOWN);
        popup.Close();
        const HWND window = frame->m_hWnd;
        frame->DestroyWindow(); // deletes the frame
        CHECK(!::IsWindow(window));
    }

    void Run() {
        Loading();
        Activation();
        Destruction();
        Closing();
        Commands();
        Translation();
        Help();
        ToolBars();
        IdleUpdate();
        MenuCharacters();
        Layout();
        PaneCommands();
        Messages();
        DynamicCreation();
    }
};
}

int main() {
    std::setvbuf(stdout, nullptr, _IONBF, 0);
    if (!AfxWinInit(::GetModuleHandle(nullptr), nullptr, ::GetCommandLine(), 0)) {
        std::puts("AfxWinInit failed");
        return 1;
    }
    app.Prepare();
    CMFCVisualManager::SetDefaultManager(RUNTIME_CLASS(FrameVisuals));
    CWnd owner;
    owner.Attach(Plain(WS_POPUP | WS_CLIPCHILDREN, nullptr, CRect(10, 10, 410, 310)));
    Tests<COleIPFrameWndEx>{"COleIPFrameWndEx", owner}.Run();
    Tests<COleDocIPFrameWndEx>{"COleDocIPFrameWndEx", owner}.Run();
    owner.DestroyWindow();
    CMFCVisualManager::DestroyInstance();
    app.DelRegTree(HKEY_CURRENT_USER, L"Software\\OpenMFC in-place frame tests");
    if (failures) std::printf("%d in-place frame checks failed\n", failures);
    else std::puts("Extended in-place frame tests passed");
    return failures;
}
