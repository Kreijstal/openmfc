// Behaviour of CMFCPopupMenuBar: import and export of menus, layout, delayed submenus,
// mouse, keyboard, commands and dragging.
#define _AFX_NOFORCE_LIBS
#define _ATL_NO_DEFAULT_LIBS
#include <afxwin.h>
#include <afxcontrolbars.h>
#include <afxole.h>
#include <afxpriv.h>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <initializer_list>
#include <string>

#define CHECK(condition) do { if (!(condition)) { \
    std::fprintf(stderr, "failed line %d: %s\n", __LINE__, #condition); std::exit(1); \
} } while (0)

namespace {
std::string calls;

void Note(const char* text, int value) {
    if (!calls.empty()) calls += ' ';
    calls += text;
    calls += std::to_string(value);
}

void CheckCalls(int line, const char* expected) {
    if (calls != expected) {
        std::fprintf(stderr, "failed line %d: calls \"%s\"\n      expected \"%s\"\n", line, calls.c_str(), expected);
#ifndef SHOW_ALL
        std::exit(1);
#endif
    }
    calls.clear();
}
#define CALLS(expected) CheckCalls(__LINE__, expected)

struct TestApp : CWinAppEx {
    using CWinApp::SetRegistryKey;
} app;

struct Frame : CFrameWnd {
    LRESULT WindowProc(UINT message, WPARAM wp, LPARAM lp) override {
        if (message == WM_SETMESSAGESTRING) Note("prompt", wp == 0xe001 ? -1 : int(wp));
        if (message == WM_INITMENUPOPUP) ++menusUpdated;
        return CFrameWnd::WindowProc(message, wp, lp);
    }
    BOOL OnCmdMsg(UINT id, int code, void* extra, AFX_CMDHANDLERINFO* handler) override {
        if (code == CN_UPDATE_COMMAND_UI && id < 1000) {
            static_cast<CCmdUI*>(extra)->Enable(id != 104);
            return TRUE;
        }
        return CFrameWnd::OnCmdMsg(id, code, extra, handler);
    }
    int menusUpdated = 0;
};

}

// An item with a fixed size and a submenu that only remembers whether it is open.
struct Item : CMFCToolBarMenuButton {
    DECLARE_SERIAL(Item)
    Item() = default;
    Item(UINT id, const wchar_t* text, UINT style = 0, CSize size = CSize(100, 20))
        : CMFCToolBarMenuButton(id, nullptr, -1, text), size(size) { m_nStyle = style; }
    void CopyFrom(const CMFCToolBarButton& source) override {
        CMFCToolBarMenuButton::CopyFrom(source);
        if (source.IsKindOf(RUNTIME_CLASS(Item))) size = static_cast<const Item&>(source).size;
    }
    SIZE OnCalculateSize(CDC* dc, const CSize& defaultSize, BOOL horizontal) override {
        LOGFONTW font{};
        dc->GetCurrentFont()->GetLogFont(&font);
        bold = font.lfWeight >= FW_BOLD;
        given = defaultSize;
        this->horizontal = horizontal;
        return size;
    }
    BOOL OnClick(CWnd* bar, BOOL delay) override {
        Note(delay ? "hover" : "click", m_nID);
        if (delay) static_cast<CMFCPopupMenuBar*>(bar)->StartPopupMenuTimer(this);
        return delay;
    }
    BOOL OpenPopupMenu(CWnd*) override {
        Note("open", m_nID);
        if (open || (m_nID && m_nID != UINT(-1))) return FALSE;
        return open = TRUE;
    }
    BOOL OnClickMenuItem() override { Note("item", m_nID); return handlesClick; }
    BOOL IsDroppedDown() const override { return open; }
    void OnCancelMode() override { if (open) Note("cancel", m_nID); open = FALSE; }

    CSize size{0, 0}, given{0, 0};
    BOOL open = FALSE, bold = FALSE, horizontal = FALSE, handlesClick = FALSE;
};
IMPLEMENT_SERIAL(Item, CMFCToolBarMenuButton, 1)

namespace {
struct Bar : CMFCPopupMenuBar {
    static Bar* current;
    Bar() { current = this; }
    ~Bar() override { if (current == this) current = nullptr; }

    void OnChangeHot(int hot) override { Note("hot", hot); CMFCPopupMenuBar::OnChangeHot(hot); }
    BOOL OnSendCommand(const CMFCToolBarButton* button) override {
        Note("send", button->m_nID);
        return CMFCPopupMenuBar::OnSendCommand(button);
    }
    void AccNotifyObjectFocusEvent(int index) override { Note("focus", index); }
    void CloseDelayedSubMenu() override { Note("closeDelayed", 1); CMFCPopupMenuBar::CloseDelayedSubMenu(); }
    void AdjustLayout() override { ++layouts; CMFCPopupMenuBar::AdjustLayout(); }
    void AdjustLocations() override { ++locations; CMFCPopupMenuBar::AdjustLocations(); }

    Item& item(int index) { return *static_cast<Item*>(GetButton(index)); }
    CRect rect(int index) { return GetButton(index)->Rect(); }
    CPoint center(int index) { return rect(index).CenterPoint(); }
    void add(const Item& item) { CMFCPopupMenuBar::InsertButton(item, -1); }
    void select(int index) { m_iHighlighted = index; }
    void cursor(int index) {
        CPoint point(600, 500), now;   // outside the frame
        if (index >= 0) {
            point = center(index);
            ClientToScreen(&point);
        }
        // Windows does not always move the pointer at once.
        for (int i = 0; i < 50 && !(::SetCursorPos(point.x, point.y) && ::GetCursorPos(&now) && now == point); ++i) ::Sleep(20);
    }
    void move(int index) { cursor(index); OnMouseMove(0, center(index)); }

    // Two commands, a separator, a submenu, a disabled command and a second submenu.
    void fill() {
        RemoveAllButtons();
        add(Item(101, L"&One"));
        add(Item(102, L"&Two", TBBS_CHECKED));
        InsertSeparator();
        add(Item(UINT(-1), L"&Sub"));
        add(Item(104, L"&Disabled", TBBS_DISABLED));
        add(Item(UINT(-1), L"S&ub2"));
        const CSize size = CalcSize(TRUE);
        CHECK(size == CSize(102, 110));
        SetWindowPos(nullptr, 0, 0, size.cx, size.cy, SWP_NOZORDER);
        AdjustLocations();
        RebuildAccelerationKeys();
        calls.clear();
    }

    void checkImport(Frame& frame);
    void checkLayout();
    void checkDropIndex();
    void checkSubmenus();
    void checkKeys();
    void checkCustomizing();
    void checkMisc(Frame& frame);

    afx_msg int OnCreate(LPCREATESTRUCT create) { return CMFCPopupMenuBar::OnCreate(create); }
    DECLARE_MESSAGE_MAP()
public:

    int layouts = 0, locations = 0;
    using CMFCPopupMenuBar::m_bTrackMode;
    using CMFCPopupMenuBar::m_bInCommand;
    using CMFCPopupMenuBar::m_bFirstClick;
    using CMFCPopupMenuBar::m_bFirstMove;
    using CMFCPopupMenuBar::m_bDropDownListMode;
    using CMFCPopupMenuBar::m_nDropDownPageSize;
    using CMFCPopupMenuBar::m_bIsClickOutsideItem;
    using CMFCPopupMenuBar::m_bAreAllCommandsShown;
    using CMFCPopupMenuBar::m_HiddenItemsAccel;
    using CMFCPopupMenuBar::m_pDelayedPopupMenuButton;
    using CMFCPopupMenuBar::m_pDelayedClosePopupMenuButton;
    using CMFCToolBar::m_iHighlighted;
    using CMFCToolBar::m_iHot;
    using CMFCToolBar::m_iButtonCapture;
    using CMFCPopupMenuBar::OnMouseMove;
    using CMFCPopupMenuBar::OnLButtonDown;
    using CMFCPopupMenuBar::OnLButtonUp;
    using CMFCPopupMenuBar::OnTimer;
    using CMFCPopupMenuBar::OnKey;
    using CMFCPopupMenuBar::InvokeMenuCommand;
    using CMFCPopupMenuBar::SetInCommand;
    using CMFCPopupMenuBar::GetCommandTarget;
};
Bar* Bar::current = nullptr;
BEGIN_MESSAGE_MAP(Bar, CMFCPopupMenuBar)
    ON_WM_CREATE()
END_MESSAGE_MAP()

struct Popup : CMFCPopupMenu {
    Bar bar;
    CMFCPopupMenuBar* GetMenuBar() override { return &bar; }
    void OnChooseItem(UINT command) override { Note("choose", command); }
    void OnChangeHot(int hot) override { Note("listHot", hot); }
    BOOL DestroyWindow() override { Note("destroy", 1); return CMFCPopupMenu::DestroyWindow(); }
};

HMENU MakeMenu() {
    HMENU menu = ::CreatePopupMenu(), sub = ::CreatePopupMenu();
    ::AppendMenuW(sub, MF_STRING, 201, L"Inner");
    ::AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);
    ::AppendMenuW(menu, MF_STRING, 101, L"&New");
    ::AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);
    ::AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);
    ::AppendMenuW(menu, MF_STRING | MF_CHECKED, 102, L"&Open\tCtrl+O");
    ::AppendMenuW(menu, MF_POPUP | MF_MENUBREAK, reinterpret_cast<UINT_PTR>(sub), L"&Sub");
    ::AppendMenuW(menu, MF_STRING, 104, L"&Disabled");
    ::AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);
    return menu;
}

void Bar::checkImport(Frame& frame) {
    CHECK(m_iMaxWidth <= 0 && m_iMinWidth <= 0 && !GetOffset() && m_bAreAllCommandsShown);
    HMENU menu = MakeMenu();
    ::SetMenuDefaultItem(menu, 104, FALSE);
    const int updated = frame.menusUpdated;
    CHECK(ImportFromMenu(menu));
    // The frame decides which commands are disabled before the items are read.
    CHECK(frame.menusUpdated == updated + 1);
    CHECK(GetCount() == 5 && GetDefaultMenuId() == 104);
    CHECK(GetButton(0)->m_nID == 101 && GetButton(0)->m_strText == L"&New" && !GetButton(0)->m_nStyle);
    CHECK(GetButton(0)->m_bText && !GetButton(0)->m_bImage);
    CHECK(GetButton(1)->m_nStyle == TBBS_SEPARATOR);
    CHECK(GetButton(2)->m_nStyle == TBBS_CHECKED && GetButton(2)->m_strText == L"&Open\tCtrl+O");
    CHECK(GetButton(3)->m_nID == UINT(-1) && GetButton(3)->m_nStyle == 0x20000000u /* AFX_TBBS_BREAK */);
    CHECK(static_cast<CMFCToolBarMenuButton*>(GetButton(3))->GetCommands().GetCount() == 1);
    CHECK(GetButton(4)->m_nStyle == TBBS_DISABLED);

    HMENU copy = ExportToMenu();
    CHECK(::GetMenuItemCount(copy) == 5 && ::GetMenuDefaultItem(copy, FALSE, 0) == 104);
    CHECK(::GetMenuItemID(copy, 0) == 101 && ::GetSubMenu(copy, 3) && ::GetMenuItemCount(::GetSubMenu(copy, 3)) == 1);
    CHECK((::GetMenuState(copy, 1, MF_BYPOSITION) & MF_SEPARATOR) && !(::GetMenuState(copy, 4, MF_BYPOSITION) & MF_GRAYED));
    ::DestroyMenu(copy);

    // Rarely used commands are left out, together with the separators around them.
    CMFCMenuBar::SetRecentlyUsedMenus(TRUE);
    CList<UINT, UINT> basic;
    basic.AddTail(104);
    CMFCToolBar::SetBasicCommands(basic);
    CHECK(ImportFromMenu(menu) && GetCount() == 2 && !m_bAreAllCommandsShown);
    CHECK(GetButton(0)->m_nID == UINT(-1) && GetButton(1)->m_nID == 104 && m_HiddenItemsAccel.GetCount() == 2);
    UINT hidden = 0;
    CHECK(m_HiddenItemsAccel.Lookup('O', hidden) && hidden == 102);
    CHECK(ImportFromMenu(menu, TRUE) && GetCount() == 5 && m_bAreAllCommandsShown && m_HiddenItemsAccel.IsEmpty());
    CMFCMenuBar::SetRecentlyUsedMenus(FALSE);
    basic.RemoveAll();
    CMFCToolBar::SetBasicCommands(basic);
    CHECK(!ImportFromMenu(nullptr) && GetCount() == 0);
    CHECK(!BuildOrigItems(4711) && GetOrigButtons().IsEmpty());
    ::DestroyMenu(menu);
}

void Bar::checkLayout() {
    fill();
    CHECK(item(0).given == CMFCToolBar::GetMenuImageSize() + CSize(2, 2) && item(0).horizontal);
    CHECK(rect(0) == CRect(0, 1, 102, 21) && rect(1) == CRect(0, 21, 102, 41));
    // Separators start at the images and end before the edge.
    const int image = CMFCToolBar::GetMenuImageSize().cx;
    CHECK(rect(2) == CRect(image / 2 + 3, 41, 93, 49) && rect(5) == CRect(0, 89, 102, 109));
    CRect separator;
    OnCalcSeparatorRect(GetButton(2), separator, TRUE);
    CHECK(separator == rect(2));
    SetOffset(1);
    const int row = GetRowHeight();
    CHECK(rect(0).top == 1 - row && rect(1).top == 21 - row);
    SetOffset(0);

    // The default command is measured in bold.
    m_uiDefaultMenuCmdId = 102;
    CalcSize(TRUE);
    CHECK(item(1).bold && !item(0).bold);
    m_uiDefaultMenuCmdId = 0;

    m_iMaxWidth = 101;
    CHECK(CalcSize(TRUE) == CSize(101, 110) && !item(0).m_bWholeText);
    m_iMaxWidth = 102;
    CHECK(CalcSize(TRUE) == CSize(102, 110) && item(0).m_bWholeText);
    m_iMaxWidth = 40;
    m_iMinWidth = 150;
    CHECK(CalcSize(TRUE) == CSize(150, 110));
    AdjustLocations();
    CHECK(rect(0).right == 150 && rect(2).right == 141);
    m_iMaxWidth = m_iMinWidth = -1;

    // Columns.
    GetButton(3)->m_nStyle |= 0x20000000u;
    item(4).size = CSize(60, 90);
    CHECK(CalcSize(TRUE) == CSize(203, 132) && m_arColumns.GetSize() == 2);
    AdjustLocations();
    CHECK(rect(1) == CRect(0, 21, 101, 41) && rect(3) == CRect(102, 1, 203, 21) && rect(4) == CRect(102, 21, 203, 111));

    RemoveAllButtons();
    CHECK(CalcSize(TRUE) == CSize(52, 22));
    CHECK(GetGutterWidth() == image + 2 * CMFCVisualManager::GetInstance()->GetMenuImageMargin() + 2);
    m_bDisableSideBarInXPMode = TRUE;
    CHECK(GetGutterWidth() == 0);
    m_bDisableSideBarInXPMode = FALSE;
}

void Bar::checkDropIndex() {
    CRect marker, client;
    GetClientRect(&client);
    CHECK(FindDropIndex(CPoint(5, 5), marker) == 0 && marker == CRect(0, 0, client.right, 6));
    fill();
    SetWindowPos(nullptr, 0, 0, 200, 150, SWP_NOZORDER);
    CHECK(FindDropIndex(CPoint(5, -3), marker) == 0 && marker == CRect(0, -2, 200, 4));
    // The horizontal position does not matter.
    for (int x : {-20, 50, 150}) {
        CHECK(FindDropIndex(CPoint(x, 5), marker) == 0 && marker == CRect(0, -2, 102, 4));
        CHECK(FindDropIndex(CPoint(x, 15), marker) == 1 && marker == CRect(0, 18, 102, 24));
    }
    CHECK(FindDropIndex(CPoint(5, 48), marker) == 3 && marker.top == 46 && marker.left == rect(2).left);
    CHECK(FindDropIndex(CPoint(5, 130), marker) == 6 && marker == CRect(0, 141, 200, 147));
}

void Bar::checkSubmenus() {
    fill();
    Item& first = item(3);
    Item& second = item(5);
    cursor(-1);

    CloseDelayedSubMenu();
    RestoreDelayedSubMenu();
    CALLS("closeDelayed1");
    StartPopupMenuTimer(&first);
    CHECK(m_pDelayedPopupMenuButton == &first);
    StartPopupMenuTimer(nullptr);
    CHECK(!m_pDelayedPopupMenuButton);

    // The submenu opens if its item is still highlighted.
    select(3);
    OnChangeHot(3);
    CALLS("hot3 hover-1");
    CHECK(m_iHot == 3 && m_pDelayedPopupMenuButton == &first);
    select(0);
    OnTimer(0xec17);
    CALLS("closeDelayed1");
    CHECK(!m_pDelayedPopupMenuButton && !first.open);
    select(3);
    OnChangeHot(3);
    OnTimer(0xec17);
    CALLS("hot3 hover-1 closeDelayed1 open-1");
    CHECK(first.open && !m_pDelayedPopupMenuButton);

    // Leaving the item closes the submenu later, returning keeps it.
    OnChangeHot(0);
    CHECK(m_pDelayedClosePopupMenuButton == &first && first.open);
    OnChangeHot(3);
    CHECK(!m_pDelayedClosePopupMenuButton && first.open);
    CALLS("hot0 hot3");
    select(0);
    OnChangeHot(0);
    RestoreDelayedSubMenu();
    CHECK(m_iHighlighted == 3 && m_iHot == 3 && !m_pDelayedClosePopupMenuButton);
    CALLS("hot0 hot3");

    // With the pointer above the item it stays open, and no other submenu opens.
    OnChangeHot(5);
    select(5);
    CHECK(m_pDelayedClosePopupMenuButton == &first && m_pDelayedPopupMenuButton == &second);
    cursor(3);
    OnTimer(0xec17);
    CHECK(!second.open && m_pDelayedPopupMenuButton == &second);
    OnTimer(0xec18);
    CHECK(first.open && m_pDelayedClosePopupMenuButton == &first);
    CALLS("hot5 hover-1");
    cursor(5);
    OnTimer(0xec18);
    CHECK(!first.open && !m_pDelayedClosePopupMenuButton);
    CALLS("cancel-1");
    first.open = TRUE;
    m_pDelayedClosePopupMenuButton = &first;
    OnTimer(0xec17);
    CHECK(second.open && !first.open);
    CALLS("closeDelayed1 cancel-1 open-1");
    second.open = FALSE;

    // The item below the pointer stays the hot one.
    OnChangeHot(-1);
    CHECK(m_iHot == 5 && m_iHighlighted == 5);
    cursor(-1);
    OnChangeHot(-1);
    CHECK(m_iHot == -1);
    CALLS("hot-1 hot-1");
    select(-1);
}

void Bar::checkKeys() {
    fill();
    select(-1);
    CHECK(OnKey(VK_DOWN) && m_iHighlighted == 0);
    CALLS("focus0 prompt101");
    CHECK(OnKey(VK_UP) && m_iHighlighted == 5);
    // Submenus have no prompt.
    CALLS("focus5");
    CHECK(OnKey(VK_HOME) && OnKey(VK_TAB) && OnKey(VK_DOWN) && m_iHighlighted == 3);
    CALLS("focus0 prompt101 focus1 prompt102 focus3");
    CHECK(OnKey(VK_END) && m_iHighlighted == 5 && OnKey(VK_DOWN) && m_iHighlighted == 0);
    calls.clear();
    for (UINT key : {VK_LEFT, VK_RIGHT, VK_ESCAPE, VK_SPACE, VK_NEXT, VK_PRIOR, int('Q')}) CHECK(!OnKey(key));
    CALLS("");

    // Return and a mnemonic open a submenu, the mnemonic reports that the key can be used otherwise.
    select(3);
    CHECK(OnKey(VK_RETURN) && item(3).open);
    CALLS("open-1");
    item(3).open = FALSE;
    select(-1);
    CHECK(!OnKey('S') && item(3).open && m_iHighlighted == 3);
    CALLS("open-1");
    item(3).open = FALSE;

    // An item that does its work itself keeps the menu open.
    item(1).handlesClick = TRUE;
    CHECK(OnKey('T'));
    CALLS("open102 send102 item102");
    select(1);
    CHECK(OnKey(VK_RETURN));
    CALLS("open102 prompt-1 send102 item102");
    CHECK(!OnSendCommand(GetButton(4)) && !OnSendCommand(GetButton(3)));
    CALLS("send104 send-1");
    select(-1);
}

void Bar::checkCustomizing() {
    fill();
    CMenu menu;
    CHECK(menu.CreatePopupMenu());
    for (UINT id = 0x4210; id <= 0x4215; ++id) CHECK(menu.AppendMenu(MF_STRING, id, L"x"));
    CHECK(!EnableContextMenuItems(GetButton(0), &menu));
    CMFCToolBar::SetCustomizeMode(TRUE);
    CHECK(EnableContextMenuItems(GetButton(0), &menu));
    // An item without an image can only show its label.
    CHECK(menu.GetMenuState(ID_AFXBARRES_TOOLBAR_IMAGE, MF_BYCOMMAND) == MF_GRAYED);
    CHECK(menu.GetMenuState(ID_AFXBARRES_TOOLBAR_TEXT, MF_BYCOMMAND) == MF_CHECKED);
    CHECK(menu.GetMenuState(ID_AFXBARRES_TOOLBAR_IMAGE_AND_TEXT, MF_BYCOMMAND) == MF_GRAYED);
    calls.clear();

    // Submenus close at once and mnemonics do nothing.
    item(3).open = TRUE;
    OnChangeHot(0);
    CHECK(!item(3).open && !m_pDelayedClosePopupMenuButton && !OnKey('O'));
    CALLS("hot0 cancel-1");
    CMFCToolBar::SetCustomizeMode(FALSE);

    int before = layouts;
    OnAfterButtonDelete();
    CHECK(layouts == before + 1);

    add(Item(105, L"&Image"));
    GetButton(6)->SetImage(0);
    m_iSelected = 6;
    before = layouts;
    OnToolbarText();
    CHECK(GetCmdMgr()->IsMenuItemWithoutImage(105));
    OnToolbarImageAndText();
    CHECK(!GetCmdMgr()->IsMenuItemWithoutImage(105) && layouts == before + 2);
    m_iSelected = -1;
    calls.clear();
}

void Bar::checkMisc(Frame& frame) {
    fill();
    CHECK(GetCommandTarget() == &frame);
    m_bTrackMode = TRUE;
    CHECK(!GetCommandTarget());
    m_bTrackMode = FALSE;
    ShowCommandMessageString(55);
    m_bDropDownListMode = TRUE;
    ShowCommandMessageString(55);
    m_bDropDownListMode = FALSE;
    CALLS("prompt55 prompt-1");
    SetInCommand(TRUE);
    CHECK(m_bInCommand);
    SetInCommand(FALSE);
    CHECK(!m_bInCommand && !FindDestintationToolBar(CPoint(1, 1)));
    HMENU unsaved = MakeMenu();
    CHECK(!LoadFromHash(unsaved) && GetCount() == 6);
    ::DestroyMenu(unsaved);

    VARIANT child{}, value{};
    child.vt = VT_I4;
    CHECK(get_accRole(child, &value) == S_OK && value.lVal == ROLE_SYSTEM_TOOLBAR);
    // Children do not include separators.
    child.lVal = 3;
    CHECK(get_accRole(child, &value) == S_OK && value.lVal == ROLE_SYSTEM_MENUITEM);
    child.lVal = 2;
    CHECK(get_accState(child, &value) == S_OK && (value.lVal & STATE_SYSTEM_CHECKED));

    CHECK(OnToolHitTest(center(2), nullptr) == -1 && OnToolHitTest(center(1), nullptr) == 102);
    TOOLINFO tool{};
    tool.cbSize = sizeof(tool);
    CHECK(OnToolHitTest(center(1), &tool) == 102 && tool.uId == 102 && tool.hwnd == m_hWnd && CRect(tool.rect) == rect(1));

    NCCALCSIZE_PARAMS frameSize{};
    frameSize.rgrc[0] = CRect(10, 20, 110, 220);
    OnNcCalcSize(TRUE, &frameSize);
    CHECK(CRect(frameSize.rgrc[0]) == CRect(10, 20, 110, 220));

    // Dropped buttons become menu items.
    CMFCToolBarButton::SetClipboardFormatName(L"OpenMFC popup menu bar test");
    CMFCToolBarButton button(301, 2, L"Dropped");
    COleDataSource source;
    CHECK(button.PrepareDrag(source));
    COleDataObject data;
    data.Attach(static_cast<IDataObject*>(source.GetInterface(&IID_IDataObject)), FALSE);
    CMFCToolBarButton* dropped = CreateDroppedButton(&data);
    CHECK(dropped && dropped->GetRuntimeClass() == RUNTIME_CLASS(CMFCToolBarMenuButton));
    CHECK(dropped->m_nID == 301 && dropped->m_strText == L"Dropped" && dropped->GetImage() == 2);
    delete dropped;
    CHECK(OnDragOver(&data, 0, CPoint(5, 15)) == DROPEFFECT_MOVE && m_iDragIndex == 1);
    CHECK(OnDragOver(&data, MK_CONTROL, CPoint(5, 5)) == DROPEFFECT_COPY && m_iDragIndex == 0);
    OnDragLeave();
    calls.clear();
}

// The parts of the bar that close its popup.
Popup* Open(Frame& frame) {
    auto* popup = new Popup;
    ::SetCursorPos(600, 500);
    CHECK(popup->Create(&frame, 20, 20, MakeMenu()));
    popup->bar.fill();
    popup->bar.m_bFirstClick = popup->bar.m_bFirstMove = FALSE;
    popup->bar.m_iHighlighted = popup->bar.m_iHot = -1;
    popup->bar.cursor(-1);
    calls.clear();
    return popup;
}

// Some popups delete themselves together with their window.
bool Closed() { return !Bar::current || !Bar::current->GetSafeHwnd(); }

int PostedCommand(HWND window) {
    MSG message;
    if (!::PeekMessageW(&message, window, WM_COMMAND, WM_COMMAND, PM_REMOVE)) return 0;
    return static_cast<int>(message.wParam);
}

void checkPopup(Frame& frame) {
    Popup* popup = Open(frame);
    Bar* bar = &popup->bar;
    CHECK(bar->GetCommandTarget() == &frame);
    CHECK(bar->OnSendCommand(bar->GetButton(0)));
    CHECK(Closed() && PostedCommand(frame) == 101 && !PostedCommand(frame));
    CHECK(CMFCPopupMenuBar::GetLastCommandIndex() == 0);
    CALLS("send101 item101 prompt-1 destroy1");

    // A command without an ID only closes the menu.
    bar = &Open(frame)->bar;
    bar->InvokeMenuCommand(0, nullptr);
    CHECK(Closed() && !PostedCommand(frame) && CMFCPopupMenuBar::GetLastCommandIndex() == -1);

    // Disabled items close it as well when their mnemonic is typed.
    bar = &Open(frame)->bar;
    CHECK(bar->OnKey('D') && Closed() && !PostedCommand(frame));

    bar = &Open(frame)->bar;
    bar->m_HiddenItemsAccel.SetAt('Q', 120);
    CHECK(!bar->OnKey('Q'));
    bar->m_bAreAllCommandsShown = FALSE;
    CHECK(!bar->OnKey('Q'));
    CMFCMenuBar::SetRecentlyUsedMenus(TRUE);
    CHECK(bar->OnKey('Q') && Closed() && PostedCommand(frame) == 120);
    CMFCMenuBar::SetRecentlyUsedMenus(FALSE);
    calls.clear();

    // A tracked menu returns its command instead of sending it.
    bar = &Open(frame)->bar;
    bar->m_bTrackMode = TRUE;
    bar->OnSendCommand(bar->GetButton(1));
    CHECK(Closed() && !PostedCommand(frame));

    popup = Open(frame);
    popup->SetMessageWnd(&frame);
    CHECK(popup->bar.GetCommandTarget() == popup);
    popup->bar.InvokeMenuCommand(130, nullptr);
    CHECK(Closed() && PostedCommand(frame) == 130);
    calls.clear();

    // Lists stop at their ends, know pages and tell their owner about the choice.
    bar = &Open(frame)->bar;
    bar->m_bDropDownListMode = TRUE;
    bar->m_nDropDownPageSize = 2;
    CHECK(bar->OnKey(VK_HOME) && bar->OnKey(VK_UP) && bar->m_iHighlighted == 0);
    calls.clear();
    CHECK(bar->OnKey(VK_NEXT) && bar->m_iHighlighted == 3);
    CALLS("prompt-1 focus3");
    CHECK(bar->OnKey(VK_END) && bar->OnKey(VK_DOWN) && bar->m_iHighlighted == 5);
    CHECK(bar->OnKey(VK_PRIOR) && bar->m_iHighlighted == 3);
    calls.clear();
    bar->OnChangeHot(0);
    CALLS("hot0 listHot0");
    bar->OnSendCommand(bar->GetButton(0));
    CHECK(Closed() && !PostedCommand(frame));
    CALLS("send101 item101 prompt-1 choose101 destroy1");

    // The first release belongs to the click that opened the menu.
    bar = &Open(frame)->bar;
    bar->m_bFirstClick = TRUE;
    bar->OnLButtonUp(0, CPoint(-30, -30));
    CHECK(!Closed() && !bar->m_bFirstClick);
    bar->OnLButtonUp(0, CPoint(-30, -30));
    CHECK(Closed());
    bar = &Open(frame)->bar;
    bar->select(0);
    bar->m_bIsClickOutsideItem = FALSE;
    bar->OnLButtonUp(0, bar->center(0));
    CHECK(!Closed() && bar->m_iButtonCapture == 0);
    bar->SendMessage(WM_CANCELMODE);

    // The pointer has to move before it selects an item.
    bar->m_bFirstMove = TRUE;
    bar->m_iHighlighted = bar->m_iHot = -1;
    bar->move(0);
    CHECK(!bar->m_bFirstMove && bar->m_iHighlighted == -1);
    bar->move(1);
    CHECK(bar->m_iHighlighted == 1 && bar->m_iHot == 1);
    bar->OnMouseMove(0, CPoint(-30, 5));
    CHECK(bar->m_iHighlighted == 1);
    bar->GetParent()->DestroyWindow();
    CHECK(Closed());
}
}

int main() {
    std::setvbuf(stdout, nullptr, _IONBF, 0);
    CHECK(AfxWinInit(::GetModuleHandleW(nullptr), nullptr, L"", 0) && AfxOleInit());
    app.SetRegistryKey(L"OpenMFC popup menu bar test");
    CHECK(app.InitInstance() && app.InitContextMenuManager());
    CMFCPopupMenu::SetAnimationType(CMFCPopupMenu::NO_ANIMATION);
    static Frame frame;
    CHECK(frame.Create(nullptr, L"Menus", WS_OVERLAPPEDWINDOW, CRect(0, 0, 500, 400)));
    app.m_pMainWnd = &frame;
    frame.ShowWindow(SW_SHOWNOACTIVATE);
    {
        Bar bar;
        CHECK(bar.Create(&frame, WS_CHILD | WS_VISIBLE | CBRS_TOP, 1));
        bar.checkImport(frame);
        bar.checkLayout();
        bar.checkDropIndex();
        bar.checkSubmenus();
        bar.checkKeys();
        bar.checkCustomizing();
        bar.checkMisc(frame);
        bar.DestroyWindow();
    }
    checkPopup(frame);
    std::puts("ok");
    ::TerminateProcess(::GetCurrentProcess(), 0);
}
