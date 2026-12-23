// Feature pack menus in dialogs: which clicks, keys and commands a dialog hands to the open
// menu, the mouse hook, and the activation of its caption. Runs against either library.
#include <afxwin.h>
#include <afxext.h>
#include <afxcontrolbars.h>
#include <afxdialogex.h>
#include <afxpriv.h>
#include <afxusertool.h>
#include <afxusertoolsmanager.h>

#include <cstdio>
#include <initializer_list>

namespace {
#define CHECK(test) do { if (!(test)) { std::printf("failed line %d: %s\n", __LINE__, #test); ::TerminateProcess(::GetCurrentProcess(), 1); } } while (0)

CWinAppEx app;

class Impl : public CDialogImpl {
public:
    explicit Impl(CWnd& dialog) : CDialogImpl(dialog) {}
    using CDialogImpl::DialogMouseHookProc;
    using CDialogImpl::m_hookMouse;
    using CDialogImpl::m_pMenuDlgImpl;
    using CDialogImpl::OnActivate;
    using CDialogImpl::OnCommand;
    using CDialogImpl::OnDestroy;
    using CDialogImpl::OnNcActivate;
    using CDialogImpl::PreTranslateMessage;
    using CDialogImpl::ProcessMouseClick;
    using CDialogImpl::ProcessMouseMove;
    using CDialogImpl::SetActiveMenu;
};

class Window : public CWnd {
public:
    void Create(CWnd* owner, const CRect& bounds) {
        CHECK(CreateEx(0, AfxRegisterWndClass(0), L"Dialog", WS_POPUPWINDOW | WS_CAPTION | WS_VISIBLE, bounds, owner, 0));
    }
    LRESULT WindowProc(UINT message, WPARAM wp, LPARAM lp) override {
        if (message != WM_FLOATSTATUS) return CWnd::WindowProc(message, wp, lp);
        asked += wp == FS_SYNCACTIVE;
        return answer;
    }
    bool StaysActive() const { return (m_nFlags & WF_STAYACTIVE) != 0; }
    int asked = 0;
    LRESULT answer = 0;
} dialog, other;

// The messages that reach a menu. It stays open unless it has to close.
class Menu : public CMFCPopupMenu {
public:
    LRESULT WindowProc(UINT message, WPARAM wp, LPARAM lp) override {
        if (message == WM_CLOSE) ++closed;
        if (message == WM_KEYDOWN) {
            key = wp;
            return 0;
        }
        if (message == WM_MOUSEWHEEL) {
            ++wheel;
            return 1;
        }
        return CMFCPopupMenu::WindowProc(message, wp, lp);
    }
    BOOL InCommand() override { return busy; }
    BOOL busy = FALSE;
    static int closed, wheel;
    static WPARAM key;
    using CMFCPopupMenu::m_bScrollable;
};
int Menu::closed, Menu::wheel;
WPARAM Menu::key;

} // namespace

class Button : public CMFCToolBarMenuButton {
    DECLARE_SERIAL(Button)
public:
    Button() {}
    Button(HMENU menu, LPCTSTR text) : CMFCToolBarMenuButton(0, menu, -1, text) {}
    CMFCPopupMenu* CreatePopupMenu() override { return new Menu; }
};
IMPLEMENT_SERIAL(Button, CMFCToolBarMenuButton, 1)

namespace {

class Bar : public CMFCToolBar {
public:
    static UINT Used(UINT command) { return m_UsageCount.GetCount(command); }
    using CMFCToolBar::m_bCustomizeMode;
} bar;

} // namespace

class Tool : public CUserTool {
    DECLARE_SERIAL(Tool)
public:
    BOOL Invoke() override {
        ++invoked;
        return result;
    }
    static int invoked;
    static BOOL result;
};
IMPLEMENT_SERIAL(Tool, CUserTool, 1)
int Tool::invoked;
BOOL Tool::result = TRUE;

namespace {

HMENU Commands(int count) {
    HMENU menu = ::CreatePopupMenu();
    for (int i = 0; i < count; ++i) ::AppendMenuW(menu, MF_STRING, 100 + i, L"A command");
    return menu;
}

void Pump() {
    MSG message;
    while (::PeekMessageW(&message, nullptr, 0, 0, PM_REMOVE)) ::DispatchMessageW(&message);
}

HWND opened;

// A menu at a point of the screen, or the one of the first button of the tool bar.
Menu* Open(Impl& impl, bool ofButton = false) {
    if (ofButton) CHECK(static_cast<CMFCToolBarMenuButton*>(bar.GetButton(0))->OpenPopupMenu(&bar));
    Menu* menu = ofButton ? static_cast<Menu*>(static_cast<CMFCToolBarMenuButton*>(bar.GetButton(0))->GetPopupMenu()) : new Menu;
    if (!ofButton) CHECK(menu->Create(&dialog, 100, 150, Commands(5)));
    Pump();
    CHECK(menu && ::IsWindow(menu->m_hWnd));
    opened = menu->m_hWnd;
    impl.SetActiveMenu(menu);
    Menu::closed = Menu::wheel = 0;
    Menu::key = 0;
    return menu;
}

void Dispose(Impl& impl) {
    if (::IsWindow(opened)) ::DestroyWindow(opened);
    Pump();
    impl.SetActiveMenu(nullptr);
    CHECK(!::IsWindow(opened));
}

CPoint ItemOf(CMFCToolBar& items, int index) {
    CRect r = items.GetButton(index)->Rect();
    items.ClientToScreen(&r);
    return r.CenterPoint();
}

const CPoint away(900, 650);        // outside of every window

void TestActiveMenu() {
    Impl first(dialog), second(other);
    first.SetActiveMenu(nullptr);
    CHECK(!Impl::m_hookMouse && !Impl::m_pMenuDlgImpl);
    Menu* menu = Open(first);
    const HHOOK hook = Impl::m_hookMouse;
    CHECK(hook && Impl::m_pMenuDlgImpl == &first && CMFCPopupMenu::GetActiveMenu() == menu);
    second.SetActiveMenu(menu);
    CHECK(Impl::m_hookMouse == hook && Impl::m_pMenuDlgImpl == &second);
    first.OnDestroy();
    CHECK(Impl::m_pMenuDlgImpl == &second);
    second.OnDestroy();
    CHECK(!Impl::m_pMenuDlgImpl && Impl::m_hookMouse == hook && CMFCPopupMenu::GetActiveMenu() == menu);
    Dispose(first);
    CHECK(!Impl::m_hookMouse && !CMFCPopupMenu::GetActiveMenu());
}

void TestClicks() {
    Impl impl(dialog);
    CHECK(!impl.ProcessMouseClick(away) && !impl.ProcessMouseMove(away));
    for (bool ofButton : {false, true}) {
        Menu* menu = Open(impl, ofButton);
        const CPoint item = ItemOf(*menu->GetMenuBar(), 1);
        CHECK(!impl.ProcessMouseClick(item) && !Menu::closed && !impl.ProcessMouseMove(item));
        CHECK(impl.ProcessMouseMove(away));
        // The bar that opened the menu follows the mouse.
        CHECK(!impl.ProcessMouseMove(ItemOf(bar, 1)) == ofButton);
        menu->busy = TRUE;
        CHECK(!impl.ProcessMouseClick(away) && !Menu::closed);
        CHECK(!!impl.ProcessMouseClick(ItemOf(bar, 0)) == ofButton && !Menu::closed);
        menu->busy = FALSE;
        CHECK(!impl.ProcessMouseClick(away) && Menu::closed);
        Dispose(impl);
    }
    Open(impl, true);
    CHECK(impl.ProcessMouseClick(ItemOf(bar, 0)) && Menu::closed);     // must not open the menu again
    Dispose(impl);
    Open(impl, true);
    CHECK(!impl.ProcessMouseClick(ItemOf(bar, 1)) && Menu::closed);
    Dispose(impl);

    // The dialog takes the focus back from a tool bar, but not from other controls.
    CWnd edit;
    CHECK(edit.Create(L"EDIT", L"", WS_CHILD | WS_VISIBLE, CRect(10, 300, 100, 320), &dialog, 9));
    for (CWnd* focus : {static_cast<CWnd*>(&bar), &edit}) {
        Open(impl);
        focus->SetFocus();
        impl.ProcessMouseClick(away);
        CHECK(::GetFocus() == (focus == &bar ? dialog.m_hWnd : edit.m_hWnd));
        Dispose(impl);
    }
}

BOOL Send(Impl& impl, UINT message, WPARAM wp, CPoint screen = CPoint(0, 0), HWND target = nullptr) {
    MSG msg{target ? target : dialog.m_hWnd, message, wp, 0, 0, POINT{}};
    if (message >= WM_MOUSEFIRST && message <= WM_MBUTTONDBLCLK) ::ScreenToClient(msg.hwnd, &screen);
    msg.lParam = MAKELPARAM(screen.x, screen.y);
    return impl.PreTranslateMessage(&msg);
}

void TestMessages() {
    Impl impl(dialog);
    for (UINT message : {WM_KEYDOWN, WM_SYSKEYDOWN, WM_SYSKEYUP, WM_LBUTTONDOWN, WM_MOUSEMOVE, WM_MOUSEWHEEL})
        CHECK(!Send(impl, message, VK_MENU));

    Menu* menu = Open(impl);
    CHECK(Send(impl, WM_KEYDOWN, VK_DOWN) && Menu::key == VK_DOWN);
    CHECK(Send(impl, WM_KEYDOWN, 'X') && Menu::key == 'X');
    CHECK(!Send(impl, WM_KEYUP, 'X') && !Send(impl, WM_CHAR, 'x') && !Send(impl, WM_SYSCHAR, 'x'));
    CHECK(!Send(impl, WM_SYSKEYDOWN, 'X') && Send(impl, WM_SYSKEYUP, VK_MENU) && Send(impl, WM_SYSKEYUP, 'X'));
    CHECK(!Send(impl, WM_MOUSEWHEEL, WHEEL_DELTA << 16) && !Menu::wheel);
    menu->m_bScrollable = TRUE;
    CHECK(!Send(impl, WM_MOUSEWHEEL, WHEEL_DELTA << 16) && Menu::wheel == 1);
    CHECK(!Send(impl, WM_USER + 5, 0) && !Send(impl, WM_COMMAND, 5) && !Menu::closed);

    const CPoint item = ItemOf(*menu->GetMenuBar(), 1);
    CHECK(Send(impl, WM_MOUSEMOVE, 0, away) && !Send(impl, WM_MOUSEMOVE, 0, item) && !Send(impl, WM_NCMOUSEMOVE, 0, away));
    for (UINT message : {WM_LBUTTONDOWN, WM_RBUTTONDOWN, WM_MBUTTONDOWN, WM_RBUTTONUP, WM_MBUTTONUP, WM_NCLBUTTONDOWN,
                         WM_NCRBUTTONDOWN, WM_NCMBUTTONDOWN, WM_NCLBUTTONUP, WM_NCRBUTTONUP, WM_NCMBUTTONUP})
        CHECK(!Send(impl, message, 0, item));
    for (UINT message : {WM_LBUTTONUP, WM_LBUTTONDBLCLK, WM_RBUTTONDBLCLK, WM_NCLBUTTONDBLCLK})
        CHECK(!Send(impl, message, 0, away));
    CHECK(!Menu::closed);
    Bar::m_bCustomizeMode = TRUE;
    CHECK(!Send(impl, WM_LBUTTONDOWN, 0, away) && !Send(impl, WM_NCLBUTTONDOWN, 0, away) && !Send(impl, WM_MOUSEMOVE, 0, away));
    CHECK(!Menu::closed && Send(impl, WM_KEYDOWN, 'Y') && Menu::key == 'Y');
    Bar::m_bCustomizeMode = FALSE;
    Dispose(impl);

    for (UINT message : {WM_LBUTTONDOWN, WM_RBUTTONDOWN, WM_MBUTTONDOWN, WM_RBUTTONUP, WM_MBUTTONUP, WM_NCLBUTTONDOWN,
                         WM_NCRBUTTONDOWN, WM_NCMBUTTONDOWN, WM_NCLBUTTONUP, WM_NCRBUTTONUP, WM_NCMBUTTONUP}) {
        Open(impl);
        CHECK(!Send(impl, message, 0, away) && Menu::closed);
        Dispose(impl);
    }
    Open(impl);
    CHECK(Send(impl, WM_SYSKEYDOWN, VK_MENU) && Menu::closed);
    Dispose(impl);
}

void TestCommands() {
    Impl impl(dialog);
    CHECK(app.EnableUserTools(40499, 40500, 40505, RUNTIME_CLASS(Tool)));
    CUserTool* tool = app.GetUserToolsManager()->CreateNewTool();
    const UINT id = tool->GetCommandId();
    const WPARAM accelerator = MAKEWPARAM(101, 1);
    UINT used = Bar::Used(101);
    CHECK(!impl.OnCommand(101, 0) && !impl.OnCommand(MAKEWPARAM(101, 2), 0) && !impl.OnCommand(id, 0));
    CHECK(Bar::Used(101) == used && !Tool::invoked);
    CHECK(!impl.OnCommand(accelerator, 0) && Bar::Used(101) == used + 1);
    Bar::m_bCustomizeMode = TRUE;
    CHECK(!impl.OnCommand(accelerator, 0) && Bar::Used(101) == used + 1);
    Bar::m_bCustomizeMode = FALSE;
    CHECK(impl.OnCommand(MAKEWPARAM(id, 1), 0) && Tool::invoked == 1);
    Tool::result = FALSE;
    CHECK(!impl.OnCommand(MAKEWPARAM(id, 1), 0) && Tool::invoked == 2);

    Open(impl);
    CHECK(!impl.OnCommand(101, 0) && !Menu::key);
    CHECK(impl.OnCommand(MAKEWPARAM(id, 1), 0) && Menu::key == VK_ESCAPE && Tool::invoked == 2);
    Dispose(impl);
}

void TestHook() {
    Impl impl(dialog);
    CPoint cursor, now;
    CRect bounds;
    ::GetCursorPos(&cursor);
    dialog.GetWindowRect(&bounds);
    auto click = [&](CPoint point, UINT message) {
        Open(impl);
        ::SetCursorPos(point.x, point.y);
        ::GetCursorPos(&now);
        MOUSEHOOKSTRUCT data{};
        const LRESULT result = Impl::DialogMouseHookProc(HC_ACTION, message, reinterpret_cast<LPARAM>(&data));
        const bool closed = Menu::closed != 0;
        ::SetCursorPos(cursor.x, cursor.y);
        Dispose(impl);
        CHECK(!result);
        return closed;
    };
    click(away, WM_MOUSEMOVE);
    if (now != away) return;          // a session without a cursor
    for (UINT message : {WM_LBUTTONDOWN, WM_RBUTTONDOWN, WM_MBUTTONDOWN, WM_NCLBUTTONDOWN, WM_NCRBUTTONDOWN, WM_NCMBUTTONDOWN})
        CHECK(click(away, message));
    for (UINT message : {WM_MOUSEMOVE, WM_LBUTTONUP, WM_RBUTTONUP, WM_LBUTTONDBLCLK, WM_NCLBUTTONUP, WM_MOUSEWHEEL})
        CHECK(!click(away, message));
    // The dialog receives the clicks in its own area as messages.
    CHECK(!click(CPoint(bounds.right - 1, bounds.bottom - 1), WM_LBUTTONDOWN));
    CHECK(click(CPoint(bounds.right, bounds.bottom - 1), WM_LBUTTONDOWN));
    Bar::m_bCustomizeMode = TRUE;
    CHECK(!click(away, WM_LBUTTONDOWN));
    Bar::m_bCustomizeMode = FALSE;
}

void TestActivation() {
    Impl impl(dialog);
    impl.OnActivate(WA_INACTIVE, nullptr);
    CHECK(!dialog.StaysActive());
    for (UINT state : {WA_ACTIVE, WA_CLICKACTIVE}) {
        impl.OnActivate(state, &other);
        CHECK(dialog.StaysActive() && !other.asked);
        impl.OnActivate(WA_INACTIVE, nullptr);
    }
    impl.OnActivate(WA_INACTIVE, &dialog);
    CHECK(dialog.StaysActive() && !dialog.asked);
    impl.OnActivate(WA_INACTIVE, &other);
    CHECK(!dialog.StaysActive() && other.asked == 1);
    BOOL active = FALSE;
    impl.OnNcActivate(active);
    CHECK(!active);
    active = 7;
    impl.OnNcActivate(active);
    CHECK(active == 7);

    other.answer = 5;
    impl.OnActivate(WA_INACTIVE, &other);
    CHECK(dialog.StaysActive() && other.asked == 2);
    active = FALSE;
    impl.OnNcActivate(active);
    CHECK(active == TRUE);
    dialog.EnableWindow(FALSE);
    impl.OnNcActivate(active);
    CHECK(!active);
    dialog.EnableWindow(TRUE);
}
} // namespace

int main() {
    std::setvbuf(stdout, nullptr, _IONBF, 0);
    CHECK(AfxWinInit(::GetModuleHandle(nullptr), nullptr, ::GetCommandLine(), 0) && AfxOleInit());
    app.InitContextMenuManager();
    app.InitKeyboardManager();
    CMFCPopupMenu::SetAnimationType(CMFCPopupMenu::NO_ANIMATION);
    CMFCMenuBar::SetRecentlyUsedMenus(FALSE);
    dialog.Create(nullptr, CRect(20, 20, 520, 420));
    other.Create(&dialog, CRect(560, 20, 760, 220));
    CHECK(bar.Create(&dialog, AFX_DEFAULT_TOOLBAR_STYLE, 77));
    bar.SetOwner(&dialog);
    bar.SetRouteCommandsViaFrame(FALSE);
    bar.InsertButton(Button(Commands(3), L"Menu"));
    bar.InsertButton(CMFCToolBarButton(50, -1, L"Plain"));
    bar.GetButton(0)->m_bText = bar.GetButton(1)->m_bText = TRUE;
    bar.SetWindowPos(nullptr, 0, 0, 300, 30, SWP_NOZORDER);
    bar.AdjustLayout();
    dialog.SetActiveWindow();
    TestActiveMenu();
    TestClicks();
    TestMessages();
    TestCommands();
    TestHook();
    TestActivation();
    std::puts("dialog menus: passed");
    ::TerminateProcess(::GetCurrentProcess(), 0);
}
