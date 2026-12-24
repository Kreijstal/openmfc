// Popup menus: items, submenus, keyboard, commands, sizes on the screen, refusal by the frame and lifetime.
#include <afxwin.h>
#include <afxcontrolbars.h>
#include <cstdio>
#include <cstdlib>
#include <string>

#define CHECK(condition) do { if (!(condition)) { \
    std::printf("failed line %d: %s\n", __LINE__, #condition); std::fflush(stdout); \
    ::TerminateProcess(::GetCurrentProcess(), 1); } } while (0)

namespace {
struct App : CWinAppEx {
    using CWinApp::SetRegistryKey;
} app;

int alive;   // Menus that are not deleted yet

struct Popup : CMFCPopupMenu {
    int states = 0;
    int* saved = nullptr;
    using CMFCPopupMenu::m_bScrollable;
    using CMFCPopupMenu::m_pParentBtn;
    using CMFCPopupMenu::m_rectResize;
    using CMFCPopupMenu::m_iShadowSize;
    using CMFCPopupMenu::get_accChildCount;
    using CMFCPopupMenu::get_accName;
    using CMFCPopupMenu::get_accRole;

    Popup() { ++alive; }
    ~Popup() override { --alive; }
    CMFCPopupMenuBar& bar() { return *GetMenuBar(); }
    int highlighted() {
        const auto* item = bar().GetHighlightedButton();
        return item ? static_cast<int>(item->m_nID) : 0;
    }
    void SaveState() override {
        if (saved) ++*saved;
        CMFCPopupMenu::SaveState();
    }
};

}

// The macros need a class outside of the unnamed namespace.
struct Item : CMFCToolBarMenuButton {
    DECLARE_SERIAL(Item)
public:
    using CMFCToolBarMenuButton::m_bMenuMode;
    Item() = default;
    Item(UINT id, HMENU menu, const wchar_t* text) : CMFCToolBarMenuButton(id, menu, -1, text) {}
    CMFCPopupMenu* CreatePopupMenu() override { return new Popup; }
    Popup* popup() { return static_cast<Popup*>(m_pPopupMenu); }
};
IMPLEMENT_SERIAL(Item, CMFCToolBarMenuButton, 1)

namespace {
struct Frame : CFrameWndEx {
    int opened = 0, closed = 0, command = 0;
    BOOL allow = TRUE;
    BOOL OnShowPopupMenu(CMFCPopupMenu* menu) override {
        opened += menu != nullptr;
        return CFrameWndEx::OnShowPopupMenu(menu) && allow;
    }
    void OnClosePopupMenu(CMFCPopupMenu* menu) override {
        ++closed;
        CFrameWndEx::OnClosePopupMenu(menu);
    }
    BOOL OnCmdMsg(UINT id, int code, void* extra, AFX_CMDHANDLERINFO* handler) override {
        if (id > 100 && id < 400) {
            if (code == CN_COMMAND) command = static_cast<int>(id);
            if (code == CN_UPDATE_COMMAND_UI) static_cast<CCmdUI*>(extra)->Enable(id != 103);
            return TRUE;
        }
        return CFrameWndEx::OnCmdMsg(id, code, extra, handler);
    }
};

Frame* frame;

void Pump() {
    MSG message;
    for (int i = 0; i < 20 && ::PeekMessageW(&message, nullptr, 0, 0, PM_NOREMOVE); ++i) AfxGetThread()->PumpMessage();
}

HMENU MakeMenu() {
    HMENU menu = ::CreatePopupMenu(), sub = ::CreatePopupMenu();
    ::AppendMenuW(sub, MF_STRING, 201, L"&Inner");
    ::AppendMenuW(sub, MF_STRING, 202, L"&Second");
    ::AppendMenuW(menu, MF_STRING, 101, L"&One");
    ::AppendMenuW(menu, MF_STRING, 102, L"&Two");
    ::AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);
    ::AppendMenuW(menu, MF_STRING, 103, L"&Disabled");
    ::AppendMenuW(menu, MF_POPUP, reinterpret_cast<UINT_PTR>(sub), L"&Sub");
    return menu;
}

HMENU LongMenu(int count) {
    HMENU menu = ::CreatePopupMenu();
    for (int i = 0; i < count; ++i) ::AppendMenuW(menu, MF_STRING, 110 + i, (L"Item " + std::to_wstring(i)).c_str());
    return menu;
}

Popup* Open(HMENU menu, int x = 100, int y = 100) {
    auto* popup = new Popup;
    CHECK(popup->Create(frame, x, y, menu));
    Pump();
    CHECK(CMFCPopupMenu::GetActiveMenu() == popup && ::IsWindowVisible(popup->m_hWnd));
    return popup;
}

void Press(Popup& popup, UINT key) { popup.SendMessage(WM_KEYDOWN, key); }

void CheckItems() {
    auto* popup = Open(MakeMenu());
    CHECK(popup->GetMenuItemCount() == 5 && !popup->GetSelItem() && !popup->GetParentPopupMenu());
    CHECK(popup->GetMenuItem(0)->m_nID == 101 && popup->GetMenuItem(4)->m_nID == UINT(-1));
    CHECK(!popup->GetMenuItem(-1) && !popup->GetMenuItem(5));
    CHECK(popup->GetMenuItem(0)->m_bText && !popup->GetMenuItem(0)->m_bImage);
    // A command is found in the submenus only.
    CHECK(popup->FindSubItemByCommand(202) == popup->GetMenuItem(4) && !popup->FindSubItemByCommand(101));

    // The items are arranged one below the other.
    CRect first = popup->bar().GetButton(0)->Rect(), second = popup->bar().GetButton(1)->Rect();
    CHECK(first.left == second.left && first.right == second.right && first.bottom == second.top);

    CHECK(popup->InsertItem(CMFCToolBarMenuButton(150, nullptr, -1, L"Last")) == 5);
    CHECK(popup->InsertItem(CMFCToolBarMenuButton(151, nullptr, -1, L"Second"), 1) == 1);
    CHECK(popup->InsertItem(CMFCToolBarMenuButton(152, nullptr, -1, L"Far"), 50) == -1);
    CHECK(popup->InsertSeparator() == 7 && popup->GetMenuItemCount() == 8);
    CHECK(popup->RemoveItem(1) && !popup->RemoveItem(-1) && !popup->RemoveItem(100));
    CHECK(popup->GetMenuItem(1)->m_nID == 102);
    CRect before, after;
    popup->GetWindowRect(before);
    popup->InsertItem(CMFCToolBarMenuButton(153, nullptr, -1, L"An item that is much wider than all the others"));
    popup->RecalcLayout();
    popup->GetWindowRect(after);
    CHECK(after.TopLeft() == before.TopLeft() && after.Width() > before.Width() && after.Height() > before.Height());
    popup->RemoveAllItems();
    CHECK(!popup->GetMenuItemCount());
    popup->CloseMenu();
    CHECK(!alive && !CMFCPopupMenu::GetActiveMenu());
}

void CheckKeyboard() {
    auto* popup = Open(MakeMenu());
    Press(*popup, VK_DOWN);
    CHECK(popup->highlighted() == 101);
    Press(*popup, VK_END);
    CHECK(popup->highlighted() == -1 && popup->GetSelItem() == popup->GetMenuItem(4));
    Press(*popup, VK_HOME);
    CHECK(popup->highlighted() == 101);

    frame->command = 0;
    const int closed = frame->closed;
    Press(*popup, VK_DOWN);
    Press(*popup, VK_RETURN);
    Pump();
    CHECK(frame->command == 102 && !alive && frame->closed == closed + 1);

    // The underlined letter runs a command.
    popup = Open(MakeMenu());
    Press(*popup, 'O');
    Pump();
    CHECK(frame->command == 101 && !alive);

    popup = Open(MakeMenu());
    Press(*popup, VK_ESCAPE);
    CHECK(!alive && !CMFCPopupMenu::GetSafeActivePopupMenu());
}

void CheckSubmenus() {
    CMFCToolBar toolbar;
    CHECK(toolbar.Create(frame, WS_CHILD | WS_VISIBLE | CBRS_TOP, 1001));
    toolbar.InsertButton(Item(UINT(-1), MakeMenu(), L"Menu"));
    toolbar.GetButton(0)->m_bText = TRUE;
    toolbar.AdjustLayout();
    frame->RecalcLayout();
    auto& button = *static_cast<Item*>(toolbar.GetButton(0));
    CHECK(!button.m_bMenuMode && button.OpenPopupMenu(&toolbar));
    auto* popup = button.popup();
    int saved = 0;
    popup->saved = &saved;
    CHECK(popup && button.IsDroppedDown() && popup->GetParentButton() == &button && popup->GetParentToolBar() == &toolbar);
    CRect area, window;
    CHECK(popup->GetParentArea(area) == &toolbar && area == button.Rect() && !area.IsRectEmpty());
    // The menu opens below the button.
    toolbar.ClientToScreen(area);
    popup->GetWindowRect(window);
    CHECK(window.left == area.left && window.top == area.bottom - 1);
    CHECK(popup->GetDropDirection() == CMFCPopupMenu::DROP_DIRECTION_BOTTOM);

    // The right key opens the submenu and selects its first item, the left key closes it.
    auto* item = popup->GetMenuItem(4);
    CHECK(static_cast<Item*>(item)->m_bMenuMode);
    Press(*popup, VK_END);
    Press(*popup, VK_RIGHT);
    auto* sub = item->GetPopupMenu();
    CHECK(sub && sub->GetParentPopupMenu() == popup && CMFCPopupMenu::GetActiveMenu() == sub);
    CHECK(sub->GetMenuItemCount() == 2 && sub->GetSelItem() == sub->GetMenuItem(0));
    CRect parent;
    sub->GetWindowRect(window);
    popup->GetWindowRect(parent);
    CHECK(window.left > parent.left && window.top > parent.top);
    CHECK(::GetWindow(sub->m_hWnd, GW_OWNER) == frame->m_hWnd);
    sub->SendMessage(WM_KEYDOWN, VK_LEFT);
    CHECK(!item->GetPopupMenu() && CMFCPopupMenu::GetActiveMenu() == popup && ::IsWindow(popup->m_hWnd));

    // Escape closes one level.
    Press(*popup, VK_RIGHT);
    sub = item->GetPopupMenu();
    CHECK(sub);
    sub->SendMessage(WM_KEYDOWN, VK_ESCAPE);
    CHECK(!item->GetPopupMenu() && CMFCPopupMenu::GetActiveMenu() == popup);

    // A command of the submenu closes all of them.
    Press(*popup, VK_RIGHT);
    sub = item->GetPopupMenu();
    CHECK(sub);
    sub->SendMessage(WM_KEYDOWN, VK_DOWN);
    sub->SendMessage(WM_KEYDOWN, VK_RETURN);
    Pump();
    CHECK(frame->command == 202 && !alive && !button.IsDroppedDown() && saved > 0);

    CHECK(button.OpenPopupMenu(&toolbar) && button.IsDroppedDown());
    button.OnCancelMode();
    CHECK(!alive && !button.IsDroppedDown());
    toolbar.DestroyWindow();
}

void CheckSizes() {
    // Menus stay on the screen. Those that are too high can be scrolled.
    CRect work, window;
    ::SystemParametersInfoW(SPI_GETWORKAREA, 0, work, 0);
    auto* popup = Open(MakeMenu(), work.right - 5, work.bottom - 5);
    popup->GetWindowRect(window);
    CHECK(window.left >= work.left && window.right - popup->m_iShadowSize <= work.right && window.top >= work.top &&
          window.bottom - popup->m_iShadowSize <= work.bottom && !popup->m_bScrollable);
    popup->CloseMenu();

    popup = Open(LongMenu(200));
    popup->GetWindowRect(window);
    CHECK(popup->IsScrollable() && window.top >= work.top &&
          window.bottom - popup->m_iShadowSize <= work.bottom);
    CHECK(!popup->bar().GetOffset());
    Press(*popup, VK_END);
    CHECK(popup->highlighted() == 309 && popup->bar().GetOffset() > 0);
    Press(*popup, VK_HOME);
    CHECK(popup->highlighted() == 110 && !popup->bar().GetOffset());
    popup->CloseMenu();

    popup = new Popup;
    popup->SetMaxWidth(90);
    HMENU menu = ::CreatePopupMenu();
    ::AppendMenuW(menu, MF_STRING, 101, L"An item that is much wider than the limit of the menu");
    CHECK(popup->Create(frame, 100, 100, menu) && popup->bar().GetButton(0)->Rect().Width() <= 90);
    popup->CloseMenu();

    popup = new Popup;
    popup->EnableResize(CSize(60, 50));
    CHECK(popup->Create(frame, 100, 100, MakeMenu()) && popup->IsResizeble() && !popup->m_rectResize.IsRectEmpty());
    CHECK(!popup->HasBeenResized());
    CPoint grip(popup->m_rectResize.right - 2, popup->m_rectResize.bottom - 2);
    popup->ClientToScreen(&grip);
    CHECK(popup->SendMessage(WM_NCHITTEST, 0, MAKELPARAM(grip.x, grip.y)) == HTBOTTOMRIGHT);
    popup->CloseMenu();
    CHECK(!alive);
}

void CheckFrame() {
    // The frame can refuse a menu, which is deleted then.
    frame->allow = FALSE;
    const int opened = frame->opened;
    CHECK(!(new Popup)->Create(frame, 100, 100, MakeMenu()));
    CHECK(!alive && frame->opened == opened + 1 && !CMFCPopupMenu::GetSafeActivePopupMenu());
    frame->allow = TRUE;

    HMENU menu = MakeMenu();
    auto* popup = new Popup;
    popup->SetAutoDestroy(FALSE);
    CHECK(popup->Create(frame, 100, 100, menu));
    popup->SendMessage(WM_CLOSE);
    CHECK(!alive && ::IsMenu(menu));
    popup = Open(menu);
    popup->CloseMenu();
    CHECK(!alive && !::IsMenu(menu));
}

void CheckAccessibility() {
    auto* popup = Open(MakeMenu());
    long count = 0;
    CHECK(popup->get_accChildCount(&count) == S_OK && count == 4);
    CHECK(popup->get_accChildCount(nullptr) == E_INVALIDARG);
    CComVariant role;
    CHECK(popup->get_accRole(CComVariant(CHILDID_SELF), &role) == S_OK && role.lVal == ROLE_SYSTEM_MENUPOPUP);
    CHECK(popup->get_accRole(CComVariant(1), &role) == S_OK && role.lVal == ROLE_SYSTEM_MENUITEM);
    CComBSTR name;
    CHECK(popup->get_accName(CComVariant(1), &name) == S_OK && name == L"One");
    popup->CloseMenu();
}
}

int wmain() {
    CHECK(AfxWinInit(::GetModuleHandleW(nullptr), nullptr, ::GetCommandLineW(), SW_SHOW) && AfxOleInit());
    app.SetRegistryKey(L"OpenMFC tests");
    app.InitContextMenuManager();
    app.InitKeyboardManager();
    app.InitTooltipManager();
    CMFCPopupMenu::SetForceMenuFocus(TRUE);
    CMFCPopupMenu::SetAnimationType(CMFCPopupMenu::NO_ANIMATION);
    frame = new Frame;
    CHECK(frame->Create(nullptr, L"Popup menus", WS_OVERLAPPEDWINDOW, CRect(50, 50, 550, 450)));
    app.m_pMainWnd = frame;
    frame->ShowWindow(SW_SHOW);
    Pump();
    CheckItems();
    CheckKeyboard();
    CheckSubmenus();
    CheckSizes();
    CheckFrame();
    CheckAccessibility();
    frame->DestroyWindow();
    std::puts("Popup menu tests passed");
    std::fflush(stdout);
    ::TerminateProcess(::GetCurrentProcess(), 0);
}
