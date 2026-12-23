// Independent x64 client for the layout of an extended frame: status bars,
// ribbons, toolbars in rows, docked panes and caption bars, and for toolbars
// that draw their buttons and handle the mouse themselves.
#include <afxwin.h>
#include <afxcontrolbars.h>
#include <afxglobalutils.h>

#include <cstdio>
#include <cstdlib>
#include <initializer_list>
#include <string>

// Named because the runtime class macros need external linkage.
namespace frame_docking {
#define CHECK(test) do { if (!(test)) { std::printf("failed line %d: %s\n", __LINE__, #test); std::exit(1); } } while (0)

std::string events;
void Log(const char* format, int value) {
    char text[64];
    std::snprintf(text, sizeof(text), format, value);
    events += text;
}
bool Took(const char* expected) {
    const bool same = events == expected;
    if (!same) std::printf("  expected %s\n  got      %s\n", expected, events.c_str());
    events.clear();
    return same;
}

struct TestApp : CWinAppEx {
    using CWinApp::SetRegistryKey;
} app;

constexpr UINT kFirst = 100, kCheck = 101, kDisabled = 102;

struct Button : CMFCToolBarButton {
    DECLARE_DYNCREATE(Button)
public:
    using CMFCToolBarButton::CMFCToolBarButton;
    BOOL OnClick(CWnd*, BOOL) override { Log("click%d ", m_nID); return FALSE; }
    BOOL OnClickUp() override { Log("up%d ", m_nID); return FALSE; }
    void OnDraw(CDC*, const CRect&, CMFCToolBarImages*, BOOL, BOOL, BOOL, BOOL, BOOL) override { ++draws; }
    static int draws;
};
IMPLEMENT_DYNCREATE(Button, CMFCToolBarButton)
int Button::draws = 0;

struct Bar : CMFCToolBar {
    using CMFCToolBar::CalcSize;
    using CMFCToolBar::m_iButtonCapture;
    BOOL OnSendCommand(const CMFCToolBarButton* button) override { Log("send%d ", button->m_nID); return FALSE; }
    void Fill(int count) {
        for (int i = 0; i < count; ++i) InsertButton(Button(kFirst + i, -1, L"Text", FALSE, FALSE));
    }
};

struct Pane : CDockablePane {};

struct Frame : CFrameWndEx {
    DECLARE_MESSAGE_MAP()
public:
    using CFrameWnd::m_hAccelTable;
    CWnd view;
    CRect client;
    void PostNcDestroy() override {}
    void Open() {
        CHECK(Create(nullptr, L"Frame", WS_OVERLAPPEDWINDOW, CRect(0, 0, 700, 500)));
        CHECK(view.Create(AfxRegisterWndClass(0), L"view", WS_CHILD | WS_VISIBLE, CRect(0, 0, 9, 9), this, AFX_IDW_PANE_FIRST));
        Layout();
    }
    void Layout() {
        RecalcLayout();
        GetClientRect(client);
    }
    CRect Place(CWnd& window) {
        CRect bounds;
        window.GetWindowRect(bounds);
        ScreenToClient(bounds);
        return bounds;
    }
    CDockSite* Site(UINT id) { return DYNAMIC_DOWNCAST(CDockSite, GetDlgItem(id)); }
    afx_msg void OnCommandRange(UINT id) { Log("command%d ", id); }
    afx_msg void OnUpdateRange(CCmdUI* ui) { ui->Enable(ui->m_nID != kDisabled); }
};
BEGIN_MESSAGE_MAP(Frame, CFrameWndEx)
    ON_COMMAND_RANGE(kFirst, kFirst + 9, &Frame::OnCommandRange)
    ON_UPDATE_COMMAND_UI_RANGE(kFirst, kFirst + 9, &Frame::OnUpdateRange)
END_MESSAGE_MAP()

void CheckBars() {
    Frame frame;
    app.m_pMainWnd = &frame;
    frame.Open();
    CHECK(frame.Place(frame.view) == frame.client);

    CMFCMenuBar menu;
    CHECK(menu.Create(&frame));
    menu.InsertButton(CMFCToolBarMenuButton(0, nullptr, -1, L"&File"));
    menu.InsertButton(CMFCToolBarMenuButton(0, nullptr, -1, L"&Edit"));
    Bar one, two, three;
    const DWORD style = WS_CHILD | WS_VISIBLE | CBRS_TOP | CBRS_GRIPPER;
    CHECK(one.CreateEx(&frame, TBSTYLE_FLAT, style, CRect(1, 1, 1, 1), 0x500));
    CHECK(two.CreateEx(&frame, TBSTYLE_FLAT, style, CRect(1, 1, 1, 1), 0x501));
    CHECK(three.CreateEx(&frame, TBSTYLE_FLAT, style, CRect(1, 1, 1, 1), 0x502));
    wchar_t name[64]{};
    ::GetClassNameW(one, name, 64);
    CHECK(!wcsncmp(name, L"Afx:ToolBar", 11));
    CHECK(one.CalcSize(FALSE) == one.GetButtonSize());   // room for one button
    one.Fill(5);
    two.Fill(3);
    three.Fill(4);

    CMFCStatusBar status;
    const UINT indicators[] = {ID_SEPARATOR, ID_INDICATOR_CAPS, ID_INDICATOR_NUM};
    CHECK(status.Create(&frame) && status.SetIndicators(indicators, 3) && status.GetCount() == 3);
    CHECK(!status.GetPaneText(1).IsEmpty() && !status.GetPaneText(2).IsEmpty());
    frame.Layout();
    // The status bar takes the bottom. The other bars wait for a dock site.
    const CRect bottom = frame.Place(status);
    CHECK(bottom.Width() == frame.client.Width() && bottom.bottom == frame.client.bottom && bottom.Height() > 8);
    CHECK(frame.Place(frame.view) == CRect(0, 0, frame.client.right, bottom.top));
    CHECK(frame.Place(one).IsRectEmpty() && frame.Place(menu).IsRectEmpty());

    for (CBasePane* bar : {static_cast<CBasePane*>(&menu), static_cast<CBasePane*>(&one),
                           static_cast<CBasePane*>(&two), static_cast<CBasePane*>(&three)})
        bar->EnableDocking(CBRS_ALIGN_ANY);
    CHECK(frame.EnableDocking(CBRS_ALIGN_ANY));
    auto* top = frame.Site(AFX_IDW_DOCKBAR_TOP);
    auto* low = frame.Site(AFX_IDW_DOCKBAR_BOTTOM);
    CHECK(top && low && !top->IsWindowVisible());

    // Each bar gets a row of its own.
    frame.DockPane(&menu);
    frame.DockPane(&one);
    frame.DockPane(&two);
    frame.Layout();
    const CRect first = frame.Place(menu), second = frame.Place(one), third = frame.Place(two);
    CHECK(menu.GetParent() == top && one.GetParent() == top && one.GetParentDockSite() == top);
    CHECK(first.TopLeft() == CPoint(0, 0) && first.Width() == frame.client.Width() && first.Height() > 10);
    CHECK(second.TopLeft() == CPoint(0, first.bottom) && second.Size() == one.CalcFixedLayout(FALSE, TRUE));
    CHECK(third.TopLeft() == CPoint(0, second.bottom) && third.Width() < second.Width());
    CHECK(frame.Place(*top) == CRect(0, 0, frame.client.right, third.bottom));
    CHECK(frame.Place(frame.view) == CRect(0, third.bottom, frame.client.right, bottom.top));
    // The gripper and the borders are not part of the client area.
    CRect inside;
    one.GetClientRect(inside);
    CHECK(inside.Size() == one.CalcSize(FALSE) && one.GetButton(0)->Rect().TopLeft() == CPoint(1, 0));

    CHECK(frame.DockPaneLeftOf(&two, &one));
    frame.Layout();
    CHECK(frame.Place(two).TopLeft() == second.TopLeft());
    CHECK(frame.Place(one) == second + CPoint(third.Width(), 0));
    CHECK(frame.Place(*top).bottom == second.bottom);

    frame.ShowPane(&menu, FALSE, FALSE, FALSE);
    CHECK(frame.Place(*top).Height() == second.Height() && frame.Place(two).top == 0);
    frame.ShowPane(&menu, TRUE, FALSE, FALSE);
    CHECK(frame.Place(two).TopLeft() == second.TopLeft());

    frame.DockPane(&three, AFX_IDW_DOCKBAR_BOTTOM);
    frame.Layout();
    CHECK(three.GetParent() == low && frame.Place(three).bottom == bottom.top);
    CHECK(frame.Place(frame.view).bottom == frame.Place(three).top);

    // Panes go inside the toolbars.
    Pane left, below, fixed;
    const DWORD paneStyle = WS_CHILD | WS_VISIBLE | CBRS_FLOAT_MULTI;
    CHECK(left.Create(L"Left", &frame, CRect(0, 0, 120, 90), TRUE, 0x600, paneStyle | CBRS_LEFT));
    CHECK(below.Create(L"Below", &frame, CRect(0, 0, 120, 90), TRUE, 0x601, paneStyle | CBRS_BOTTOM));
    CHECK(fixed.Create(L"Fixed", &frame, CRect(0, 0, 40, 90), TRUE, 0x602, paneStyle | CBRS_RIGHT, AFX_CBRS_REGULAR_TABS, 0));
    left.EnableDocking(CBRS_ALIGN_ANY);
    below.EnableDocking(CBRS_ALIGN_ANY);
    frame.DockPane(&left);
    frame.DockPane(&below);
    frame.Layout();
    const CRect rest(0, frame.Place(*top).bottom, frame.client.right, frame.Place(three).top);
    CHECK(frame.Place(left) == CRect(0, rest.top, 120, rest.bottom));
    CHECK(frame.Place(below).bottom == rest.bottom && frame.Place(below).right == rest.right && frame.Place(below).Height() == 90);
    CHECK(frame.Place(below).left > 120 && frame.Place(frame.view).left == frame.Place(below).left);   // a divider between them
    const CRect view = frame.Place(frame.view);
    frame.ShowPane(&left, FALSE, FALSE, FALSE);
    frame.Layout();
    CHECK(frame.Place(frame.view).left == 0 && frame.Place(below).left == 0);
    frame.ShowPane(&left, TRUE, FALSE, FALSE);
    frame.Layout();
    CHECK(frame.Place(frame.view) == view);
    // A pane that can neither float nor be resized has no divider.
    int dividers = 0, after = 0;
    const auto count = [&] {
        int found = 0;
        for (CWnd* window = frame.GetWindow(GW_CHILD); window; window = window->GetNextWindow())
            found += window->IsKindOf(RUNTIME_CLASS(CPaneDivider)) != FALSE;
        return found;
    };
    dividers = count();
    frame.DockPane(&fixed);
    frame.Layout();
    after = count();
    CHECK(dividers == 2 && after == 2 && frame.Place(fixed).Width() == 40 && fixed.IsWindowVisible() == frame.IsWindowVisible());

    // A bar can go before its frame.
    CHECK(two.DestroyWindow());
    frame.Layout();
    CHECK(frame.Place(one).top == second.top);
    CHECK(frame.DestroyWindow());
    app.m_pMainWnd = nullptr;
}

void CheckRibbon() {
    Frame frame;
    app.m_pMainWnd = &frame;
    frame.Open();
    CMFCRibbonBar ribbon;
    CMFCRibbonStatusBar status;
    CHECK(ribbon.Create(&frame) && status.Create(&frame));
    CHECK((ribbon.GetPaneStyle() & CBRS_ALIGN_ANY) == CBRS_ALIGN_TOP && frame.GetPane(AFX_IDW_RIBBON_BAR) == &ribbon);
    frame.Layout();
    const CRect top = frame.Place(ribbon), bottom = frame.Place(status);
    CHECK(top.TopLeft() == CPoint(0, 0) && top.Width() == frame.client.Width() && top.Height() > 20);
    CHECK(bottom.bottom == frame.client.bottom && bottom.Width() == frame.client.Width() && bottom.Height() > 10);
    CHECK(frame.Place(frame.view) == CRect(0, top.bottom, frame.client.right, bottom.top));
    CHECK(frame.DestroyWindow());
    app.m_pMainWnd = nullptr;
}

void CheckClicks() {
    Frame frame;
    app.m_pMainWnd = &frame;
    frame.Open();
    Bar bar;
    CHECK(bar.CreateEx(&frame, TBSTYLE_FLAT, WS_CHILD | WS_VISIBLE | CBRS_TOP | CBRS_GRIPPER));
    bar.Fill(4);
    bar.EnableDocking(CBRS_ALIGN_ANY);
    CHECK(frame.EnableDocking(CBRS_ALIGN_ANY));
    frame.DockPane(&bar);
    bar.SetButtonStyle(1, TBBS_CHECKBOX);
    frame.Layout();
    frame.ShowWindow(SW_SHOWNOACTIVATE);
    // The frame decides which commands are available.
    bar.SendMessage(WM_IDLEUPDATECMDUI, TRUE);
    CHECK((bar.GetButton(2)->m_nStyle & TBBS_DISABLED) && !(bar.GetButton(0)->m_nStyle & TBBS_DISABLED));
    Button::draws = 0;
    bar.RedrawWindow(nullptr, nullptr, RDW_INVALIDATE | RDW_UPDATENOW);
    CHECK(Button::draws == 4);

    const auto send = [&](UINT message, int index) {
        const CPoint point = bar.GetButton(index)->Rect().CenterPoint();
        bar.SendMessage(message, message == WM_LBUTTONUP ? 0 : MK_LBUTTON, MAKELPARAM(point.x, point.y));
    };
    const auto pressed = [&](int index) { return (bar.GetButton(index)->m_nStyle & TBBS_PRESSED) != 0; };
    events.clear();
    send(WM_LBUTTONDOWN, 0);
    CHECK(Took("click100 ") && pressed(0) && bar.m_iButtonCapture == 0 && ::GetCapture() == bar.m_hWnd);
    send(WM_MOUSEMOVE, 1);
    CHECK(!pressed(0) && !pressed(1));
    send(WM_MOUSEMOVE, 0);
    CHECK(pressed(0));
    send(WM_LBUTTONUP, 0);
    CHECK(Took("send100 up100 command100 ") && !pressed(0) && bar.m_iButtonCapture == -1 && ::GetCapture() != bar.m_hWnd);
    // Released elsewhere the button does nothing.
    send(WM_LBUTTONDOWN, 0);
    send(WM_LBUTTONUP, 3);
    CHECK(Took("click100 ") && !pressed(0));
    // A check box changes with each click.
    for (bool checked : {true, false}) {
        send(WM_LBUTTONDOWN, 1);
        send(WM_LBUTTONUP, 1);
        CHECK(Took("click101 send101 up101 command101 "));
        CHECK(((bar.GetButton(1)->m_nStyle & TBBS_CHECKED) != 0) == checked);
    }
    send(WM_LBUTTONDOWN, 2);
    send(WM_LBUTTONUP, 2);
    CHECK(Took("") && !pressed(2));
    CHECK(frame.DestroyWindow());
    app.m_pMainWnd = nullptr;
}

// A menu shows the keys of the accelerator table instead of those in its text.
void CheckMenuKeys() {
    Frame frame;
    app.m_pMainWnd = &frame;
    frame.Open();
    ACCEL keys[] = {{FVIRTKEY | FCONTROL, 'O', kFirst}, {FVIRTKEY, VK_F5, kCheck}};
    frame.m_hAccelTable = ::CreateAcceleratorTable(keys, 2);
    HMENU menu = ::CreatePopupMenu();
    ::AppendMenu(menu, MF_STRING, kFirst, L"&Open\tCtrl+X");
    ::AppendMenu(menu, MF_SEPARATOR, 0, nullptr);
    ::AppendMenu(menu, MF_STRING, kCheck, L"Reload");
    ::AppendMenu(menu, MF_STRING, kDisabled, L"A longer label\tHint");
    CMFCPopupMenu::SetAnimationType(CMFCPopupMenu::NO_ANIMATION);
    auto* popup = new CMFCPopupMenu;
    CHECK(popup->Create(&frame, 50, 50, menu, FALSE, TRUE) && popup->GetMenuItemCount() == 4);
    const auto text = [&](int index) { return popup->GetMenuItem(index)->m_strText; };
    CHECK(text(0).Left(6) == L"&Open\t" && text(0).GetLength() > 7 && text(0).Find(L'X') < 0);
    CHECK(text(2).Left(7) == L"Reload\t" && text(2).Right(1) == L"5");
    CHECK(text(3) == L"A longer label");
    popup->SendMessage(WM_CLOSE);
    CHECK(frame.DestroyWindow());
    app.m_pMainWnd = nullptr;
}

// A menu never takes the focus. The frame passes the keys on to it.
void CheckMenuKeyboard() {
    Frame frame;
    app.m_pMainWnd = &frame;
    frame.Open();
    HMENU bar = ::CreateMenu(), file = ::CreatePopupMenu(), more = ::CreatePopupMenu(), edit = ::CreatePopupMenu();
    ::AppendMenu(file, MF_STRING, kFirst, L"&Open");
    ::AppendMenu(file, MF_STRING, kDisabled, L"&Disabled");
    ::AppendMenu(file, MF_POPUP, reinterpret_cast<UINT_PTR>(more), L"&More");
    ::AppendMenu(more, MF_STRING, kFirst + 3, L"&Sub");
    ::AppendMenu(edit, MF_STRING, kFirst + 4, L"&Undo");
    ::AppendMenu(bar, MF_POPUP, reinterpret_cast<UINT_PTR>(file), L"&File");
    ::AppendMenu(bar, MF_POPUP, reinterpret_cast<UINT_PTR>(edit), L"&Edit");
    CMFCMenuBar menu;
    CHECK(menu.Create(&frame));
    menu.CreateFromMenu(bar, TRUE, TRUE);
    menu.EnableDocking(CBRS_ALIGN_ANY);
    CHECK(frame.EnableDocking(CBRS_ALIGN_ANY));
    frame.DockPane(&menu);
    frame.Layout();
    frame.ShowWindow(SW_SHOWNOACTIVATE);
    frame.view.SetFocus();
    CHECK(::GetFocus() == frame.view.m_hWnd);

    const auto send = [](UINT message, WPARAM key) {
        MSG input{::GetFocus(), message, key, 0};
        return app.PreTranslateMessage(&input);
    };
    const auto selected = [](const wchar_t* text) {
        auto* popup = CMFCPopupMenu::GetSafeActivePopupMenu();
        auto* item = popup ? popup->GetSelItem() : nullptr;
        return item && item->m_strText == text;
    };
    // Alt moves the focus to the menu bar and back.
    CHECK(send(WM_SYSKEYUP, VK_MENU) && ::GetFocus() == menu.m_hWnd);
    CHECK(send(WM_SYSKEYUP, VK_MENU) && ::GetFocus() == frame.view.m_hWnd);
    // A menu opened by a key starts with its first item.
    send(WM_SYSKEYUP, VK_MENU);
    CHECK(send(WM_KEYDOWN, VK_DOWN) && selected(L"&Open") && ::GetFocus() == menu.m_hWnd);
    // Left and Right go to the other menus.
    CHECK(send(WM_KEYDOWN, VK_RIGHT) && selected(L"&Undo"));
    CHECK(send(WM_KEYDOWN, VK_LEFT) && selected(L"&Open"));
    // The frame has disabled a command. The keys reach it, but cannot carry it out.
    auto* popup = CMFCPopupMenu::GetSafeActivePopupMenu();
    CHECK(popup->GetMenuItem(1)->m_nStyle & TBBS_DISABLED);
    CHECK(send(WM_KEYDOWN, VK_DOWN) && selected(L"&Disabled") && send(WM_KEYDOWN, VK_RETURN));
    CHECK(CMFCPopupMenu::GetSafeActivePopupMenu() == popup);
    CHECK(send(WM_KEYDOWN, 'M') && selected(L"&Sub") && CMFCPopupMenu::GetSafeActivePopupMenu() != popup);
    CHECK(send(WM_KEYDOWN, VK_LEFT) && CMFCPopupMenu::GetSafeActivePopupMenu() == popup && selected(L"&More"));
    // Escape closes the menu, and then leaves the menu bar.
    CHECK(send(WM_KEYDOWN, VK_ESCAPE) && !CMFCPopupMenu::GetSafeActivePopupMenu() && ::GetFocus() == menu.m_hWnd);
    CHECK(send(WM_KEYDOWN, VK_ESCAPE) && ::GetFocus() == frame.view.m_hWnd);

    popup = new CMFCPopupMenu;
    CHECK(popup->Create(&frame, 60, 60, file, FALSE, TRUE) && ::GetFocus() == frame.view.m_hWnd);
    events.clear();
    CHECK(send(WM_KEYDOWN, VK_DOWN) && selected(L"&Open"));
    CHECK(send(WM_KEYDOWN, VK_RETURN) && !CMFCPopupMenu::GetSafeActivePopupMenu());
    MSG command;
    CHECK(::PeekMessage(&command, frame, WM_COMMAND, WM_COMMAND, PM_REMOVE) && command.wParam == kFirst);
    CHECK(frame.DestroyWindow());
    app.m_pMainWnd = nullptr;
}

void CheckBorders() {
    CGlobalUtils utils;
    const int padding = ::GetSystemMetrics(SM_CXPADDEDBORDER);
    const CSize fixed(::GetSystemMetrics(SM_CXFIXEDFRAME), ::GetSystemMetrics(SM_CYFIXEDFRAME));
    const CSize sizing(::GetSystemMetrics(SM_CXSIZEFRAME) + padding, ::GetSystemMetrics(SM_CYSIZEFRAME) + padding);
    CHECK(utils.GetSystemBorders(WS_CHILD) == CSize(0, 0) && utils.GetSystemBorders(WS_OVERLAPPEDWINDOW) == sizing);
    CHECK(utils.GetSystemBorders(WS_CAPTION) == fixed && utils.GetSystemBorders(WS_POPUP | WS_THICKFRAME) == fixed + CSize(padding, padding));
}

// Programs create these classes by their runtime class.
void CheckCreation() {
    for (CRuntimeClass* type : {RUNTIME_CLASS(CFrameWndEx), RUNTIME_CLASS(CMDIFrameWndEx), RUNTIME_CLASS(CMDIChildWndEx),
                                RUNTIME_CLASS(CMFCButton), RUNTIME_CLASS(CMFCOutlookBar), RUNTIME_CLASS(CMFCTasksPane),
                                RUNTIME_CLASS(CPane), RUNTIME_CLASS(CMenu), RUNTIME_CLASS(CWnd)}) {
        CObject* object = type->CreateObject();
        if (!object || !object->IsKindOf(type)) std::printf("  %s\n", type->m_lpszClassName);
        CHECK(object && object->IsKindOf(type));
        delete object;
    }
}
}

int main() {
    using namespace frame_docking;
    std::setvbuf(stdout, nullptr, _IONBF, 0);
    CHECK(AfxWinInit(::GetModuleHandle(nullptr), nullptr, ::GetCommandLine(), 0) && AfxOleInit());
    app.SetRegistryKey(L"OpenMFC docking tests");
    app.InitKeyboardManager();
    app.InitContextMenuManager();
    CMFCVisualManager::SetDefaultManager(RUNTIME_CLASS(CMFCVisualManagerWindows));
    CheckBars();
    CheckRibbon();
    CheckClicks();
    CheckMenuKeys();
    CheckMenuKeyboard();
    CheckBorders();
    CheckCreation();
    CMFCVisualManager::DestroyInstance();
    std::puts("Frame docking tests passed");
    return 0;
}
