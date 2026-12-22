// Toolbar hot tracking, menu navigation, frame and pane notifications.
#define _AFX_NOFORCE_LIBS
#define _ATL_NO_DEFAULT_LIBS
#include <afxwin.h>
#include <afxcontrolbars.h>
#include <afxcustomizebutton.h>
#include <afxdockingpanesrow.h>
#include <afxole.h>
#include <afxrebar.h>
#include <cstdio>
#include <cstdlib>
#include <functional>
#include <string>
#include <vector>

#define CHECK(condition) do { if (!(condition)) { \
    std::fprintf(stderr, "failed line %d: %s\n", __LINE__, #condition); std::exit(1); \
} } while (0)

// g_pTopLevelFrame is exported data that the SDK header does not mark so.
#pragma comment(linker, "/alternatename:topLevelFrame=__imp_?g_pTopLevelFrame@@3PEAVCFrameWnd@@EA")
extern "C" CFrameWnd** topLevelFrame;

namespace toolbar_state {
constexpr UINT kSetMessageString = 0x0362;
constexpr UINT kIdleMessage = 0xe001;

struct TestApp : CWinAppEx {
    using CWinApp::SetRegistryKey;
};

std::vector<std::string> calls;
int Calls(const char* name) {
    int count = 0;
    for (const auto& call : calls) count += call == name;
    return count;
}
bool Before(const char* first, const char* second) {
    size_t a = calls.size(), b = calls.size();
    for (size_t i = calls.size(); i-- > 0;) {
        if (calls[i] == first) a = i;
        if (calls[i] == second) b = i;
    }
    return a < b && b < calls.size();
}

// Paint messages are counted below every subclass of the toolbar window.
HWND paintWindow = nullptr;
int paints = 0;
CRect painted;
LRESULT CALLBACK PaintHook(int code, WPARAM wp, LPARAM lp) {
    const auto* message = reinterpret_cast<const CWPSTRUCT*>(lp);
    if (code == HC_ACTION && message->message == WM_PAINT && message->hwnd == paintWindow) {
        ++paints;
        ::GetUpdateRect(paintWindow, &painted, FALSE);
    }
    return ::CallNextHookEx(nullptr, code, wp, lp);
}

struct FocusEvent { HWND window; LONG child; };
std::vector<FocusEvent> focusEvents;
void CALLBACK OnFocusEvent(HWINEVENTHOOK, DWORD, HWND window, LONG object, LONG child, DWORD, DWORD) {
    if (object == OBJID_CLIENT) focusEvents.push_back({window, child});
}

struct Frame : CFrameWndEx {
    using CFrameWndEx::InitUserToolbars;
    UINT prompt = 0;
    LRESULT WindowProc(UINT message, WPARAM wp, LPARAM lp) override {
        if (message == kSetMessageString) prompt = static_cast<UINT>(wp);
        return CFrameWndEx::WindowProc(message, wp, lp);
    }
};

struct Owner : CWnd {
    UINT prompt = 0;
    LRESULT WindowProc(UINT message, WPARAM wp, LPARAM lp) override {
        if (message == kSetMessageString) prompt = static_cast<UINT>(wp);
        return CWnd::WindowProc(message, wp, lp);
    }
};

struct Button : CMFCToolBarButton {
    DECLARE_SERIAL(Button)
    Button() {}
    explicit Button(UINT id) : CMFCToolBarButton(id, -1, L"Text") { m_bText = TRUE; }
    HWND control = nullptr;
    HBRUSH brush = nullptr;
    BOOL helps = FALSE;
    int parents = 0, cancels = 0, doubles = 0, resets = 0, fonts = 0, brushes = 0;
    static int saves;
    BOOL ExtraSize() const { return m_bExtraSize; }
    void OnChangeParentWnd(CWnd* parent) override { ++parents; CMFCToolBarButton::OnChangeParentWnd(parent); }
    void OnCancelMode() override { ++cancels; }
    void OnDblClk(CWnd*) override { ++doubles; }
    void ResetImageToDefault() override { ++resets; }
    void OnGlobalFontsChanged() override { ++fonts; }
    void SaveBarState() override { ++saves; }
    BOOL OnContextHelp(CWnd*) override { return helps; }
    HWND GetHwnd() override { return control; }
    HBRUSH OnCtlColor(CDC*, UINT) override { ++brushes; return brush; }
};
int Button::saves = 0;
IMPLEMENT_SERIAL(Button, CMFCToolBarButton, 1)

struct Menu : CMFCToolBarMenuButton {
    BOOL exclusive = FALSE, opened = FALSE;
    explicit Menu(HMENU items) : CMFCToolBarMenuButton(UINT(-1), items, -1, L"Menu") {}
    BOOL IsExclusive() const override { return exclusive; }
    BOOL IsDroppedDown() const override { return opened || CMFCToolBarMenuButton::IsDroppedDown(); }
};

HMENU Items(UINT id) {
    HMENU menu = ::CreatePopupMenu();
    CHECK(::AppendMenuW(menu, MF_STRING, id, L"First") && ::AppendMenuW(menu, MF_STRING, id + 1, L"Second"));
    return menu;
}

struct Row : CDockingPanesRow {
    int arranged = 0;
    explicit Row(CDockSite* site) : CDockingPanesRow(site, 0, 30) {}
    void ArrangePanes(CPane* pane) override { arranged += pane != nullptr; }
};

struct Bar : CMFCToolBar {
    BOOL extra = TRUE, keeps = FALSE, tabbed = FALSE, roundable = FALSE, fakeLayout = FALSE;
    int stretched = 0;
    BOOL lockedReload = TRUE;
    CSize moved{};

    void AdjustLayout() override { calls.push_back("layout"); if (!fakeLayout) CMFCToolBar::AdjustLayout(); }
    void AdjustLocations() override { calls.push_back("locations"); CMFCToolBar::AdjustLocations(); }
    void AdjustSizeImmediate(BOOL relayout) override { CHECK(relayout); calls.push_back("size"); }
    void Deactivate() override { calls.push_back("deactivate"); CMFCToolBar::Deactivate(); }
    void RestoreFocus() override { calls.push_back("focus"); CMFCToolBar::RestoreFocus(); }
    void OnChangeHot(int hot) override { calls.push_back("hot"); CMFCToolBar::OnChangeHot(hot); }
    void OnGlobalFontsChanged() override { calls.push_back("fonts"); CMFCToolBar::OnGlobalFontsChanged(); }
    void SetButtonStyle(int index, UINT style) override { calls.push_back("style"); CMFCToolBar::SetButtonStyle(index, style); }
    CPaneFrameWnd* GetParentMiniFrame(BOOL quiet) const override { calls.push_back("mini"); return CMFCToolBar::GetParentMiniFrame(quiet); }
    CSize StretchPane(int length, BOOL vertical) override {
        CHECK(length == 32767 && !vertical);
        calls.push_back("stretch");
        return CMFCToolBar::StretchPane(length, vertical);
    }
    BOOL IsButtonExtraSizeAvailable() const override { return extra; }
    BOOL AlwaysSaveSelection() const override { return keeps; }
    BOOL IsTabbed() const override { return tabbed; }
    CDockSite* GetParentDockSite() const override { return reinterpret_cast<CDockSite*>(static_cast<INT_PTR>(roundable)); }
    BOOL RestoreOriginalState() override { calls.push_back("restore"); return TRUE; }
    BOOL LoadToolBar(UINT id, UINT, UINT, BOOL locked, UINT, UINT, UINT) override {
        CHECK(id == 123);
        lockedReload = locked;
        calls.push_back("load");
        return TRUE;
    }
    CSize CalcFixedLayout(BOOL stretch, BOOL horizontal) override {
        return fakeLayout ? CSize(120, 33) : CMFCToolBar::CalcFixedLayout(stretch, horizontal);
    }
    HDWP SetWindowPos(const CWnd* after, int x, int y, int cx, int cy, UINT flags, HDWP deferred) override {
        if (!fakeLayout) return CMFCToolBar::SetWindowPos(after, x, y, cx, cy, flags, deferred);
        CHECK(!after && flags == (SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE));
        moved = CSize(cx, cy);
        return nullptr;
    }

    int Add(CMFCToolBarButton* button) { return CMFCToolBar::InsertButton(button, -1); }
    void Create(CWnd& parent, UINT id = 500) {
        CHECK(CMFCToolBar::Create(&parent, WS_CHILD | WS_VISIBLE | CBRS_TOP, id));
        ::SetWindowPos(m_hWnd, nullptr, 0, 0, 400, 40, SWP_NOZORDER);
    }
    CRect WindowRegion() const {
        HRGN region = ::CreateRectRgn(0, 0, 0, 0);
        CRect box(0, 0, 0, 0);
        if (::GetWindowRgn(m_hWnd, region) != ERROR) {
            ::GetRgnBox(region, &box);
            CHECK(!::PtInRegion(region, 0, 0) && ::PtInRegion(region, 10, 0));
        }
        ::DeleteObject(region);
        return box;
    }

    void Insertion();
    void Menus();
    void Hot(Frame& frame);
    void Pointer(Frame& frame);
    void Notifications(Frame& frame);
    void Keyboard();
    void Reset();
    void Shape();
    void Customize(Frame& frame);
    void UserRange(Frame& frame);
    void Host(CWnd& parent, bool rebar);
    void SystemMenu(CFrameWnd& frame, BOOL permanent, bool mini);
};

void Bar::Insertion() {
    auto* first = new Button(101);
    CHECK(Add(first) == 0 && first->parents == 1 && first->GetParentWnd() == this && first->ExtraSize());
    extra = FALSE;
    auto* second = new Button(102);
    CHECK(Add(second) == 1 && second->parents == 1 && !second->ExtraSize());
    extra = TRUE;
    CList<UINT, UINT> banned;
    banned.AddTail(777);
    SetNonPermittedCommands(banned);
    auto* refused = new Button(777);
    CHECK(!IsCommandPermitted(777) && Add(refused) == -1 && GetCount() == 2 && !refused->parents);
    delete refused;
    banned.RemoveAll();
    SetNonPermittedCommands(banned);
    auto* allowed = new Button(777);
    CHECK(Add(allowed) == 2);

    m_iSelected = m_iButtonCapture = 1;
    second->m_nStyle = TBBS_PRESSED;
    ::SetCapture(m_hWnd);
    calls.clear();
    CMFCToolBar::OnCancelMode();
    CHECK(::GetCapture() != m_hWnd && !second->m_nStyle && Calls("style") == 1);
    CHECK(m_iButtonCapture == -1 && m_iHighlighted == -1 && m_iHot == -1 && Before("style", "hot"));
    CHECK(first->cancels == 1 && second->cancels == 1 && allowed->cancels == 1);

    CMFCToolBar::ResetImages();
    CHECK(first->resets == 1 && second->resets == 1 && !Calls("layout"));
    m_bFloating = TRUE;
    CMFCToolBar::ResetImages();
    CHECK(first->resets == 2 && Calls("layout") == 1);
    m_bLocked = TRUE;
    CMFCToolBar::ResetImages();
    CHECK(first->resets == 2);
    m_bLocked = m_bFloating = FALSE;
}

void Bar::Menus() {
    CHECK(!CMFCToolBar::NextMenu() && !CMFCToolBar::PrevMenu());
    auto* a = new Menu(Items(900));
    auto* b = new Menu(Items(910));
    auto* disabled = new Menu(Items(920));
    Add(a);
    Add(new Button(101));
    Add(disabled);
    Add(b);
    CMFCToolBar::AdjustLayout();
    UpdateWindow();
    disabled->m_nStyle = TBBS_DISABLED;
    m_iSelected = 0;
    CHECK(!CMFCToolBar::NextMenu() && m_iHot == -1);

    printf("DBG drop %d", DropDownMenu(a)); printf(" dropped %d hot %d high %d\n", a->IsDroppedDown(), m_iHot, m_iHighlighted);
    CHECK(a->IsDroppedDown() && m_iHot == 0 && m_iHighlighted == 0);
    int index = -1;
    CHECK(GetDroppedDownMenu(&index) == a && index == 0);

    // An exclusive menu does not give way to another button.
    a->exclusive = TRUE;
    CHECK(!CMFCToolBar::NextMenu() && !CMFCToolBar::PrevMenu() && a->IsDroppedDown());
    CHECK(SetHot(GetButton(1)) && m_iHot == 0);
    a->exclusive = FALSE;

    CHECK(CMFCToolBar::NextMenu() && !a->IsDroppedDown() && b->IsDroppedDown());
    CHECK(m_iHot == 3 && m_iHighlighted == 3 && GetDroppedDownMenu() == b);
    CHECK(CMFCToolBar::NextMenu() && a->IsDroppedDown() && !b->IsDroppedDown() && m_iHot == 0);
    CHECK(CMFCToolBar::PrevMenu() && b->IsDroppedDown() && m_iHot == 3);

    // Only keyboard navigation selects the first entry of the new menu.
    const auto selected = [](Menu& menu) {
        auto* items = static_cast<CMFCToolBar*>(CWnd::FromHandlePermanent(::GetWindow(menu.GetPopupMenu()->m_hWnd, GW_CHILD)));
        CHECK(items);
        const auto* button = items->GetHighlightedButton();
        return button ? button->m_nID : 0;
    };
    CHECK(selected(*b) == 910);
    CMFCToolBar::OnChangeHot(0);
    CHECK(a->IsDroppedDown() && !b->IsDroppedDown() && !selected(*a));
    CMFCToolBar::OnCancelMode();

    // A plain button becoming hot closes the menu, clearing the hot button does not.
    m_iHot = m_iHighlighted = -1;
    CHECK(DropDownMenu(b));
    CMFCToolBar::OnChangeHot(-1);
    CHECK(m_iHot == -1 && b->IsDroppedDown() && m_iHighlighted == 3);
    CMFCToolBar::OnChangeHot(1);
    CHECK(m_iHot == 1 && m_iHighlighted == 1 && !GetDroppedDownMenu());

    m_iHot = m_iHighlighted = -1;
    CHECK(DropDownMenu(a));
    CMFCToolBar::OnCancelMode();
    CHECK(!a->IsDroppedDown() && m_iHot == -1);
}

void Bar::Hot(Frame& frame) {
    auto* button = new Button(101);
    Add(button);
    Add(new Button(102));
    CMFCToolBar::AdjustLayout();
    CMFCToolBar::OnChangeHot(1);
    CHECK(m_iHot == 1 && m_iHighlighted == -1);
    CMFCToolBar::OnChangeHot(1);
    CHECK(m_iHot == -1);
    CHECK(SetHot(button) && m_iHot == 0 && SetHot(button) && m_iHot == 0);
    CHECK(SetHot(nullptr) && m_iHot == -1);
    Button stranger(5);
    CHECK(!SetHot(&stranger));

    // The owner chosen with SetOwner takes the idle message.
    Owner owner;
    CHECK(owner.CreateEx(0, L"STATIC", L"", WS_POPUP, 0, 0, 10, 10, frame.m_hWnd, nullptr));
    SetOwner(&owner);
    frame.prompt = 0;
    m_iHighlighted = m_iHot = 1;
    calls.clear();
    CMFCToolBar::Deactivate();
    CHECK(m_iHighlighted == -1 && m_iHot == -1 && Calls("focus") == 1);
    CHECK(owner.prompt == kIdleMessage && !frame.prompt);
    owner.prompt = 0;
    CMFCToolBar::OnMouseMove(0, GetButton(1)->Rect().CenterPoint());
    CHECK(m_bTracked && m_iHighlighted == 1 && m_iHot == 1 && owner.prompt == 102);
    CMFCToolBar::OnMouseLeave();
    CHECK(!m_bTracked && m_iHighlighted == -1 && m_iHot == -1 && owner.prompt == kIdleMessage);
    SetOwner(nullptr);
    owner.DestroyWindow();
    m_iHighlighted = 1;
    CMFCToolBar::Deactivate();
    CHECK(frame.prompt == kIdleMessage);
}

void Bar::Pointer(Frame& frame) {
    auto* first = new Button(101);
    auto* second = new Button(102);
    Add(first);
    Add(second);
    CMFCToolBar::AdjustLayout();
    const CPoint a = first->Rect().CenterPoint(), b = second->Rect().CenterPoint(), empty(390, 10);

    CMFCToolBar::OnMouseMove(0, a);
    CHECK(m_iHighlighted == 0 && m_iHot == 0 && frame.prompt == 101 && m_ptLastMouse == a);
    CMFCToolBar::OnMouseMove(0, b);
    CHECK(m_iHighlighted == 1 && m_iHot == 1 && frame.prompt == 102);
    CMFCToolBar::OnMouseMove(0, empty);
    CHECK(m_iHighlighted == -1 && m_iHot == -1 && frame.prompt == kIdleMessage);
    SetFocus();
    CMFCToolBar::OnMouseMove(0, b);
    CMFCToolBar::OnMouseMove(0, empty);
    CHECK(m_iHighlighted == 1 && m_iHot == 1);
    CMFCToolBar::OnMouseLeave();
    CHECK(m_iHighlighted == 1 && m_iHot == 1);
    frame.SetFocus();
    CMFCToolBar::OnMouseMove(0, b);
    first->m_nStyle = TBBS_DISABLED;
    CMFCToolBar::OnMouseMove(0, a);
    CHECK(m_iHighlighted == -1 && m_iHot == -1 && frame.prompt == 101);
    first->m_nStyle = 0;

    CMFCToolBar::OnMouseMove(0, b);
    keeps = TRUE;
    CMFCToolBar::OnMouseLeave();
    CHECK(m_iHighlighted == 1 && m_iHot == 1);
    keeps = FALSE;
    CMFCToolBar::OnMouseLeave();
    CHECK(m_iHighlighted == -1 && m_iHot == -1);

    // The help mode hook tracks the toolbar below the pointer.
    CPoint screen = b;
    ClientToScreen(&screen);
    MOUSEHOOKSTRUCT mouse{screen, m_hWnd, HTCLIENT, 0};
    CHECK(::WindowFromPoint(screen) == m_hWnd);
    CHECK(!ToolBarMouseHookProc(HC_ACTION, WM_MOUSEMOVE, reinterpret_cast<LPARAM>(&mouse)));
    CHECK(m_iHighlighted == 1 && m_iHot == 1 && m_bTracked && m_pLastHookedToolbar == this);
    mouse.pt = CPoint(-500, -500);
    CHECK(!ToolBarMouseHookProc(HC_ACTION, WM_LBUTTONDOWN, reinterpret_cast<LPARAM>(&mouse)));
    CHECK(m_iHighlighted == 1 && m_pLastHookedToolbar == this);
    CHECK(!ToolBarMouseHookProc(HC_ACTION, WM_MOUSEMOVE, reinterpret_cast<LPARAM>(&mouse)));
    CHECK(m_iHighlighted == -1 && m_iHot == -1 && !m_bTracked && !m_pLastHookedToolbar);
    CHECK(m_ptLastMouse == CPoint(-1, -1));

    CMFCToolBar::OnLButtonDblClk(0, b);
    CHECK(second->doubles == 1 && !first->doubles);
    if (::GetCapture() == m_hWnd) ::ReleaseCapture();
    m_iButtonCapture = -1;
    second->m_nStyle = 0;

    CHECK(CMFCToolBar::OnHelpHitTest(0, MAKELPARAM(b.x, b.y)) == 0x10000 + 102);
    second->helps = TRUE;
    CHECK(CMFCToolBar::OnHelpHitTest(0, MAKELPARAM(b.x, b.y)) == -1);
}

void Bar::Notifications(Frame& frame) {
    auto* button = new Button(101);
    Add(button);
    CMFCToolBar::AdjustLayout();

    // Only the icon font, the metrics and the work area change the layout.
    for (UINT action = 0; action < 0x40; ++action) {
        calls.clear();
        const int fonts = button->fonts;
        SendMessage(WM_SETTINGCHANGE, action, reinterpret_cast<LPARAM>(L""));
        const bool relevant = action == SPI_SETICONTITLELOGFONT || action == SPI_SETNONCLIENTMETRICS || action == SPI_SETWORKAREA;
        CHECK(Calls("fonts") == relevant && Calls("layout") == relevant && button->fonts == fonts + relevant);
        if (relevant) CHECK(Before("fonts", "layout"));
    }

    CWnd control;
    CHECK(control.Create(L"STATIC", L"", WS_CHILD, CRect(0, 0, 5, 5), this, 1));
    button->control = control.m_hWnd;
    button->brush = static_cast<HBRUSH>(::GetStockObject(GRAY_BRUSH));
    CClientDC dc(this);
    CHECK(CMFCToolBar::OnCtlColor(&dc, &control, CTLCOLOR_EDIT) != button->brush && !button->brushes);
    m_bCustomizeMode = TRUE;
    CHECK(CMFCToolBar::OnCtlColor(&dc, &control, CTLCOLOR_EDIT) == button->brush && button->brushes == 1);
    // The class map routes the message to the same handler.
    CHECK(SendMessage(WM_CTLCOLOREDIT, reinterpret_cast<WPARAM>(dc.m_hDC), reinterpret_cast<LPARAM>(control.m_hWnd)) ==
          reinterpret_cast<LRESULT>(button->brush) && button->brushes == 2);
    button->brushes = 1;
    CHECK(CMFCToolBar::OnCtlColor(&dc, this, CTLCOLOR_EDIT) != button->brush && button->brushes == 1);
    m_bLocked = TRUE;
    CHECK(CMFCToolBar::OnCtlColor(&dc, &control, CTLCOLOR_EDIT) != button->brush && button->brushes == 1);
    m_bCustomizeMode = m_bLocked = FALSE;
    button->control = nullptr;
    control.DestroyWindow();

    calls.clear();
    CMFCToolBar::OnSize(SIZE_RESTORED, 400, 40);
    CHECK(Calls("locations") >= 1);
    m_bInUpdateShadow = TRUE;
    calls.clear();
    CMFCToolBar::OnSize(SIZE_RESTORED, 400, 40);
    CHECK(!Calls("locations"));
    m_bInUpdateShadow = FALSE;

    calls.clear();
    CMFCToolBar::OnAfterButtonDelete();
    CHECK(Calls("size") == 1 && !Calls("layout"));
    m_bFloating = TRUE;
    CMFCToolBar::OnAfterButtonDelete();
    CHECK(Calls("size") == 1 && Calls("layout") == 1);
    CMFCToolBar::OnBeforeChangeParent(&frame, FALSE);
    CHECK(!m_bFloating);
    CPaneFrameWnd mini;
    CMFCToolBar::OnBeforeChangeParent(&mini, TRUE);
    CHECK(m_bFloating);
    CMFCToolBar::OnBeforeChangeParent(nullptr, FALSE);
    CHECK(!m_bFloating);
    calls.clear();
    CMFCToolBar::OnAfterFloat();
    CHECK(m_bFloating && Calls("stretch") == 1 && Before("mini", "stretch"));
    m_bFloating = FALSE;
}

void Bar::Keyboard() {
    auto* menu = new Menu(Items(900));
    Add(menu);
    CMFCToolBar::AdjustLayout();
    MSG escape{m_hWnd, WM_KEYDOWN, VK_ESCAPE, 0};
    calls.clear();
    CHECK(CMFCToolBar::PreTranslateMessage(&escape));
    CHECK(Calls("deactivate") == 1 && Before("deactivate", "focus"));
    menu->opened = TRUE;
    calls.clear();
    CHECK(CMFCToolBar::PreTranslateMessage(&escape));
    CHECK(!Calls("deactivate") && Calls("focus") == 1);
    menu->opened = FALSE;

    // The prompt names the toolbar. Only OK restores it.
    SetWindowTextW(L" Drawing ");
    static UINT answer;
    static bool named;
    MSG reset{m_hWnd, AFX_WM_RESETRPROMPT, 0, 0};
    const auto reply = [](HWND, UINT, UINT_PTR timer, DWORD) {
        ::KillTimer(nullptr, timer);
        const HWND dialog = ::GetActiveWindow();
        for (HWND child = ::GetWindow(dialog, GW_CHILD); child; child = ::GetWindow(child, GW_HWNDNEXT)) {
            wchar_t text[256]{};
            ::GetWindowTextW(child, text, 256);
            named |= ::wcsstr(text, L"'Drawing'") != nullptr;
        }
        ::PostMessageW(dialog, WM_COMMAND, answer, 0);
    };
    for (UINT button : {IDCANCEL, IDOK}) {
        answer = button;
        named = false;
        calls.clear();
        ::SetTimer(nullptr, 0, 200, reply);
        CHECK(CMFCToolBar::PreTranslateMessage(&reset));
        CHECK(named && Calls("restore") == (button == IDOK));
    }
}

void Bar::Reset() {
    Add(new Button(101));
    CMFCToolBar::AdjustLayout();
    CHECK(!CMFCToolBar::RestoreOriginalState());
    m_uiOriginalResID = 123;
    m_bLocked = TRUE;
    fakeLayout = TRUE;
    calls.clear();
    CHECK(CMFCToolBar::RestoreOriginalState() && !lockedReload);
    CHECK(Before("load", "layout") && moved == CSize(0, 0));

    // A docked toolbar takes its original size and the row makes room for it.
    {
        CDockSite site;
        Row row(&site);
        m_pParentDockBar = &site;
        m_pDockBarRow = &row;
        CHECK(CMFCToolBar::RestoreOriginalState());
        CHECK(moved == CSize(120, 33) && row.arranged == 1);
        m_pParentDockBar = nullptr;
        m_pDockBarRow = nullptr;
    }
    m_uiOriginalResID = 0;
    m_bLocked = fakeLayout = FALSE;
}

struct Rounded : CMFCVisualManagerOffice2003 {
    DECLARE_DYNCREATE(Rounded)
    static BOOL round;
    static int colors;
    BOOL IsToolbarRoundShape(CMFCToolBar*) override { return round; }
    void OnUpdateSystemColors() override { ++colors; CMFCVisualManagerOffice2003::OnUpdateSystemColors(); }
};
BOOL Rounded::round = TRUE;
int Rounded::colors = 0;
IMPLEMENT_DYNCREATE(Rounded, CMFCVisualManagerOffice2003)

void Bar::Shape() {
    Add(new Button(101));
    CMFCToolBar::AdjustLayout();
    CMFCVisualManager::SetDefaultManager(RUNTIME_CLASS(Rounded));
    CHECK(CMFCVisualManager::GetInstance()->IsKindOf(RUNTIME_CLASS(Rounded)));
    calls.clear();
    CMFCToolBar::OnChangeVisualManager();
    CHECK(m_bRoundShape && Calls("size") == 1 && WindowRegion().IsRectEmpty());

    // Only a docked toolbar is cut out.
    CRect bounds;
    GetWindowRect(&bounds);
    roundable = TRUE;
    SetRoundedRgn();
    CHECK(WindowRegion().Size() == bounds.Size());
    roundable = FALSE;
    CMFCToolBar::OnSize(SIZE_RESTORED, bounds.Width(), bounds.Height());
    CHECK(WindowRegion().IsRectEmpty());

    const int colors = Rounded::colors;
    CMFCToolBar::OnSysColorChange();
    CHECK(Rounded::colors == colors + 1);

    calls.clear();
    m_bLocked = TRUE;
    CMFCToolBar::OnChangeVisualManager();
    m_bLocked = FALSE;
    tabbed = TRUE;
    CMFCToolBar::OnChangeVisualManager();
    tabbed = FALSE;
    CHECK(!Calls("size"));
    Rounded::round = FALSE;
    CMFCToolBar::OnChangeVisualManager();
    CHECK(!m_bRoundShape && Calls("size") == 1);
    Rounded::round = TRUE;
    CMFCVisualManager::DestroyInstance(TRUE);
    CMFCVisualManager::SetDefaultManager(RUNTIME_CLASS(CMFCVisualManager));
    CHECK(!CMFCVisualManager::GetInstance()->IsKindOf(RUNTIME_CLASS(Rounded)));
    CMFCToolBar::OnChangeVisualManager();
    CHECK(!m_bRoundShape);
}

struct CustomizeDialog : CMFCToolBarsCustomizeDialog {
    explicit CustomizeDialog(CFrameWnd* frame) : CMFCToolBarsCustomizeDialog(frame, TRUE) {}
    // The toolbar only needs the registration, not the property sheet window.
    void Open() {
        CREATESTRUCT create{};
        CHECK(OnCreate(&create) != -1);
    }
    void Close() { PostNcDestroy(); }
};

void Bar::Customize(Frame& frame) {
    auto* button = new Button(101);
    Add(button);
    CMFCToolBar::AdjustLayout();

    COleDataSource source;
    CHECK(button->PrepareDrag(source));
    COleDataObject data;
    data.Attach(static_cast<IDataObject*>(source.GetInterface(&IID_IDataObject)), FALSE);
    m_bCustomizeMode = TRUE;
    for (BOOL quick : {FALSE, TRUE}) {
        // A button dropped in the quick mode stores its bar at once.
        m_bAltCustomizeMode = quick;
        m_iDragIndex = 0;
        Button::saves = 0;
        const int count = GetCount();
        CHECK(CMFCToolBar::OnDrop(&data, DROPEFFECT_COPY, CPoint(390, 5)));
        CHECK(GetCount() == count + 1 && GetButton(0)->m_nID == 101 && Button::saves == quick);
    }
    m_bAltCustomizeMode = FALSE;

    // Without the dialog the selection stays.
    m_pSelToolbar = this;
    m_iSelected = 0;
    CMFCToolBar::OnShowWindow(FALSE, 0);
    CHECK(m_pSelToolbar == this && m_iSelected == 0);
    m_bCustomizeMode = FALSE;
    m_pSelToolbar = nullptr;

    EnableCustomizeButton(TRUE, 555, L"Customize", TRUE);
    CMFCToolBar::AdjustLayout();
    ::SetWindowPos(m_hWnd, nullptr, 0, 0, 400, 60, SWP_NOZORDER);
    CHECK(m_pCustomizeBtn);
    UpdateWindow();
    const auto repaint = [&](CSize extraSize) {
        const CRect rect = m_pCustomizeBtn->Rect();
        CRect client;
        GetClientRect(&client);
        CRect expected(rect.left - extraSize.cx, rect.top - extraSize.cy, rect.right + extraSize.cx + 10, rect.bottom + extraSize.cy + 10);
        CHECK(expected.IntersectRect(expected, client) && !rect.IsRectEmpty());
        ValidateRect(nullptr);
        paintWindow = m_hWnd;
        paints = 0;
        RedrawCustomizeButton();
        paintWindow = nullptr;
        CHECK(paints == 1 && painted == expected);
    };
    repaint(CSize(0, 0));
    m_pCustomizeBtn->SetExtraSize(3, 4);
    repaint(CSize(3, 4));
    m_pCustomizeBtn->SetPipeStyle(FALSE);
    repaint(CSize(0, 0));

    // With the dialog the hidden toolbar loses the selection.
    auto* dialog = new CustomizeDialog(&frame);
    dialog->Open();
    m_bCustomizeMode = TRUE;
    m_pSelToolbar = this;
    m_iSelected = 0;
    m_bLocked = TRUE;
    CMFCToolBar::OnShowWindow(FALSE, 0);
    CHECK(m_pSelToolbar == this && m_iSelected == 0);
    m_bLocked = FALSE;
    CMFCToolBar::OnShowWindow(FALSE, 0);
    CHECK(!m_pSelToolbar && m_iSelected == -1);
    dialog->Close();
    m_bCustomizeMode = FALSE;
}

void Bar::UserRange(Frame& frame) {
    CHECK(!IsUserDefined());
    frame.InitUserToolbars(nullptr, 600, 610);
    CHECK(!IsUserDefined());
    SetDlgCtrlID(605);
    CHECK(IsUserDefined());
    // The registered top level frame decides.
    CFrameWnd* const previous = *topLevelFrame;
    CFrameWnd plain;
    *topLevelFrame = &plain;
    CHECK(!IsUserDefined());
    *topLevelFrame = &frame;
    CHECK(IsUserDefined());
    *topLevelFrame = previous;
    SetDlgCtrlID(500);
}

void Bar::Host(CWnd& parent, bool rebar) {
    Create(parent);
    Add(new Button(101));
    CMFCToolBar::AdjustLayout();
    UpdateWindow();
    WINDOWPOS position{m_hWnd, nullptr, 0, 0, 10, 10, 0};
    m_sizeLast = CSize(400, 400);
    paintWindow = m_hWnd;
    paints = 0;
    CMFCToolBar::OnWindowPosChanged(&position);
    CHECK(paints == rebar && m_sizeLast == CSize(10, 10));
    position.cx = 300;
    paints = 0;
    CMFCToolBar::OnWindowPosChanged(&position);
    CHECK(paints == 1 && m_sizeLast == CSize(300, 10));
    paintWindow = nullptr;
    calls.clear();
    CMFCToolBar::OnWindowPosChanging(&position);
    CHECK(Calls("layout") == rebar);
}

void Bar::SystemMenu(CFrameWnd& frame, BOOL permanent, bool mini) {
    Create(frame);
    m_bPermament = permanent;
    const auto state = [&](UINT command) {
        return ::GetMenuState(::GetSystemMenu(frame.m_hWnd, FALSE), command, MF_BYCOMMAND);
    };
    CMFCToolBar::OnSize(SIZE_RESTORED, 400, 40);
    CHECK(state(SC_MINIMIZE) != UINT(-1) && state(SC_RESTORE) != UINT(-1));
    m_bFloating = TRUE;
    CMFCToolBar::OnSize(SIZE_RESTORED, 400, 40);
    for (UINT command : {SC_RESTORE, SC_MINIMIZE, SC_MAXIMIZE}) CHECK((state(command) == UINT(-1)) == mini);
    CHECK(state(SC_MOVE) != UINT(-1) && !!(state(SC_CLOSE) & MF_GRAYED) == (mini && permanent));
}

struct Pane : CPane {
    void AdjustLayout() override { calls.push_back("pane"); }
};

void CheckHosts(Frame& frame) {
    struct Rebar : CMFCReBar { virtual void Anchor() {} } rebar;
    CHECK(rebar.Create(&frame));
    ::SetWindowPos(rebar.m_hWnd, nullptr, 0, 0, 450, 100, SWP_NOZORDER);
    { Bar bar; bar.Host(rebar, true); bar.DestroyWindow(); }
    rebar.DestroyWindow();

    Pane pane;
    CHECK(pane.Create(AfxRegisterWndClass(0), WS_CHILD | WS_VISIBLE | CBRS_TOP, CRect(0, 0, 450, 100), &frame, 700));
    {
        Bar bar;
        bar.Host(pane, false);
        // The parent of a locked toolbar makes room for the new images.
        for (BOOL large : {TRUE, FALSE}) {
            calls.clear();
            CMFCToolBar::SetLargeIcons(large);
            CHECK(Calls("layout") == 1 && !Calls("pane"));
        }
        bar.SetLockedSizes(CSize(23, 22), CSize(16, 15));
        struct Lock : Bar { static BOOL& Get(Bar& bar) { return bar.*&Lock::m_bLocked; } };
        Lock::Get(bar) = TRUE;
        for (BOOL large : {TRUE, FALSE}) {
            calls.clear();
            CMFCToolBar::SetLargeIcons(large);
            CHECK(Before("layout", "pane") && Calls("pane") == 1);
        }
        Lock::Get(bar) = FALSE;
        bar.DestroyWindow();
    }
    pane.DestroyWindow();

    for (int kind = 0; kind < 3; ++kind) {
        CFrameWnd* host;
        if (kind == 2) {
            host = new CFrameWnd;
            CHECK(host->Create(nullptr, L"Plain", WS_OVERLAPPEDWINDOW, CRect(0, 0, 450, 200), &frame));
        } else {
            auto* mini = new CMiniFrameWnd;
            CHECK(mini->Create(AfxRegisterWndClass(0), L"Mini", WS_OVERLAPPEDWINDOW, CRect(0, 0, 450, 200), &frame));
            host = mini;
        }
        { Bar bar; bar.SystemMenu(*host, kind == 1, kind != 2); bar.DestroyWindow(); }
        host->DestroyWindow();
    }
}

struct MenuBar : CMFCMenuBar {
    void check(Frame& frame) {
        CHECK(Create(&frame));
        HMENU menu = ::CreateMenu();
        ::AppendMenuW(menu, MF_POPUP, reinterpret_cast<UINT_PTR>(Items(900)), L"&One");
        ::AppendMenuW(menu, MF_POPUP, reinterpret_cast<UINT_PTR>(Items(910)), L"&Two");
        CreateFromMenu(menu, TRUE);
        CHECK(GetCount() == 2);
        // Accessibility clients hear about the hot item of the focused bar.
        HWINEVENTHOOK hook = ::SetWinEventHook(EVENT_OBJECT_FOCUS, EVENT_OBJECT_FOCUS, ::GetModuleHandleW(nullptr),
                                               OnFocusEvent, ::GetCurrentProcessId(), 0, WINEVENT_INCONTEXT);
        CHECK(hook);
        for (bool focused : {false, true}) {
            ::SetFocus(focused ? m_hWnd : frame.m_hWnd);
            CHECK((::GetFocus() == m_hWnd) == focused);
            m_iHot = -1;
            focusEvents.clear();
            CMFCToolBar::OnChangeHot(1);
            CMFCToolBar::OnChangeHot(1);
            CMFCToolBar::OnChangeHot(-1);
            CMFCToolBar::OnChangeHot(0);
            CHECK(focusEvents.size() == (focused ? 2u : 0u));
            if (focused) CHECK(focusEvents[0].window == m_hWnd && focusEvents[0].child == 2 && focusEvents[1].child == 1);
        }
        ::UnhookWinEvent(hook);
        ::SetFocus(frame.m_hWnd);
        DestroyWindow();
        ::DestroyMenu(menu);
    }
};

struct DrawnCombo : CComboBox {
    std::vector<DRAWITEMSTRUCT> items;
    void DrawItem(DRAWITEMSTRUCT* item) override { items.push_back(*item); }
    void MeasureItem(MEASUREITEMSTRUCT* item) override { item->itemHeight = 14; }
};

struct ComboButton : CMFCToolBarComboBoxButton {
    explicit ComboButton(DWORD style) : CMFCToolBarComboBoxButton(321, -1, style | WS_VSCROLL, 120) {}
    CComboBox* CreateCombo(CWnd* parent, const CRect& rect) override {
        auto* combo = new DrawnCombo;
        CHECK(combo->Create(m_dwStyle, rect, parent, m_nID));
        return combo;
    }
    std::vector<DRAWITEMSTRUCT> Draw(CDC& dc) {
        auto* combo = static_cast<DrawnCombo*>(m_pWndCombo);
        combo->items.clear();
        OnDraw(&dc, m_rect, nullptr, TRUE, FALSE, FALSE, TRUE, TRUE);
        return combo->items;
    }
    void check(CWnd& bar, bool ownerDraw) {
        CClientDC screen(&bar);
        CDC dc;
        CHECK(dc.CreateCompatibleDC(&screen));
        CBitmap bitmap;
        CHECK(bitmap.CreateCompatibleBitmap(&screen, 200, 40));
        CBitmap* previous = dc.SelectObject(&bitmap);
        for (int selected : {0, 1}) {
            CHECK(SelectItem(selected, FALSE));
            for (bool disabled : {false, true}) {
                m_nStyle = disabled ? TBBS_DISABLED : 0;
                const auto items = Draw(dc);
                CHECK(items.size() == (ownerDraw ? 1u : 0u));
                if (!ownerDraw) continue;
                const auto& item = items[0];
                CHECK(item.CtlType == ODT_COMBOBOX && item.CtlID == 321 && item.itemID == UINT(selected) && !item.itemAction);
                CHECK(item.itemState == UINT(ODS_COMBOBOXEDIT | (disabled ? ODS_DISABLED : 0)));
                CHECK(item.hwndItem == m_pWndCombo->m_hWnd && item.hDC == dc.m_hDC && item.itemData == ULONG_PTR(11 * (selected + 1)));
                CRect expected = m_rectCombo;
                expected.DeflateRect(2, 2);
                expected.right = m_rectButton.left;
                expected.DeflateRect(2, 2);
                CHECK(expected == item.rcItem);
            }
            m_nStyle = 0;
        }
        SetFlatMode(FALSE);
        CHECK(Draw(dc).empty());
        SetFlatMode(TRUE);
        dc.SelectObject(previous);
    }
};

struct ComboBar : CMFCToolBar {
    void check(DWORD style, bool ownerDraw) {
        auto* button = new ComboButton(style);
        button->AddItem(L"alpha", 11);
        button->AddItem(L"beta", 22);
        CHECK(CMFCToolBar::InsertButton(button, -1) == 0);
        CMFCToolBar::AdjustLayout();
        CHECK(button->GetComboBox());
        button->check(*this, ownerDraw);
        RemoveAllButtons();
    }
};
}

int main() {
    using namespace toolbar_state;
    TestApp app;
    if (!AfxWinInit(::GetModuleHandleW(nullptr), nullptr, ::GetCommandLineW(), 0) || !AfxOleInit()) return 2;
    app.SetRegistryKey(L"OpenMFCToolbarState");
    HHOOK hook = ::SetWindowsHookExW(WH_CALLWNDPROC, PaintHook, nullptr, ::GetCurrentThreadId());
    CHECK(hook);
    auto* frame = new Frame;
    CHECK(frame->Create(nullptr, L"Toolbars", WS_OVERLAPPEDWINDOW | WS_VISIBLE, CRect(0, 0, 500, 300)));
    app.m_pMainWnd = frame;

    const std::function<void(Bar&)> checks[] = {
        [&](Bar& bar) { bar.Insertion(); }, [&](Bar& bar) { bar.Menus(); },
        [&](Bar& bar) { bar.Hot(*frame); }, [&](Bar& bar) { bar.Pointer(*frame); },
        [&](Bar& bar) { bar.Notifications(*frame); }, [&](Bar& bar) { bar.Keyboard(); },
        [&](Bar& bar) { bar.Reset(); }, [&](Bar& bar) { bar.Shape(); },
        [&](Bar& bar) { bar.UserRange(*frame); }, [&](Bar& bar) { bar.Customize(*frame); }};
    for (const auto& check : checks) {
        Bar bar;
        bar.Create(*frame);
        check(bar);
        bar.DestroyWindow();
    }
    CheckHosts(*frame);
    MenuBar().check(*frame);
    {
        ComboBar bar;
        CHECK(bar.Create(frame, WS_CHILD | WS_VISIBLE | CBRS_TOP, 502));
        bar.check(CBS_DROPDOWNLIST, false);
        bar.check(CBS_DROPDOWNLIST | CBS_OWNERDRAWFIXED | CBS_HASSTRINGS, true);
        bar.check(CBS_DROPDOWNLIST | CBS_OWNERDRAWVARIABLE | CBS_HASSTRINGS, true);
        bar.DestroyWindow();
    }
    ::UnhookWindowsHookEx(hook);
    frame->DestroyWindow();
    std::puts("Toolbar state checks passed");
    return 0;
}
