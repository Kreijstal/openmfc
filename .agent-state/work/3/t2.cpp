// The shortcut bar of the feature pack: CMFCOutlookBar, its tab control and
// toolbar, the adapter of its pages and the dialog with its options.
#include <afxwin.h>
#include <afxcontrolbars.h>
#include <afxole.h>
#include <afxoutlookbarpaneadapter.h>
#include <cstdio>
#include <vector>

#define P printf
static BOOL CALLBACK EnW(HWND h, LPARAM) { wchar_t t[300]{}, c[60]; ::SendMessageTimeoutW(h, WM_GETTEXT, 300, (LPARAM)t, SMTO_ABORTIFHUNG, 300, 0); ::GetClassNameW(h, c, 60); P("  !! %S '%S' vis %d\n", c, t, ::IsWindowVisible(h)); return TRUE; }
static DWORD WINAPI WatchProc(void* ms) { ::Sleep((DWORD)(UINT_PTR)ms); P("!! still running\n"); ::EnumWindows([](HWND h, LPARAM l) -> BOOL { DWORD p; ::GetWindowThreadProcessId(h, &p); if (p == ::GetCurrentProcessId() && ::IsWindowVisible(h)) { EnW(h, 0); ::EnumChildWindows(h, EnW, 0); } return TRUE; }, 0); ::TerminateProcess(::GetCurrentProcess(), 0); return 0; }
static void Watch(int ms) { ::CloseHandle(::CreateThread(0, 0, WatchProc, (void*)(UINT_PTR)ms, 0, 0)); }
namespace {
int failures = 0;
#define CHECK(test) do { if (!(test)) { ++failures; std::printf("%d: %s failed\n", __LINE__, #test); } } while (0)

struct App : CWinAppEx {
    App() : CWinAppEx(TRUE) {}
    using CWinAppEx::SetRegistryKey;
} app;
constexpr wchar_t registryKey[] = L"Software\\OpenMFC outlook bar test";

struct Frame : CFrameWndEx {
    void PostNcDestroy() override {}
};

struct Tabs : CMFCOutlookBarTabCtrl {
    using CMFCOutlookBarTabCtrl::m_nMaxVisiblePageButtons;
    using CMFCOutlookBarTabCtrl::m_bIsTracking;
    using CMFCOutlookBarTabCtrl::m_nPageButtonTextAlign;
    using CMFCOutlookBarTabCtrl::m_rectSplitter;
    using CMFCOutlookBarTabCtrl::m_wndToolBar;
    using CMFCOutlookBarTabCtrl::m_iPressed;
    using CMFCOutlookBarTabCtrl::GetTabNumberToDetach;
    int moreButtons = 0, fewerButtons = 0;
    void OnShowMorePageButtons() override { ++moreButtons; CMFCOutlookBarTabCtrl::OnShowMorePageButtons(); }
    void OnShowFewerPageButtons() override { ++fewerButtons; CMFCOutlookBarTabCtrl::OnShowFewerPageButtons(); }
};

struct ToolBar : CMFCToolBar {
    using CMFCToolBar::OnCustomizeMode;
};

struct Bar : CMFCOutlookBar {
    using CMFCOutlookBar::FindAvailablePageID;
    using CMFCOutlookBar::m_bSetCaptionTextToTabName;
    using CMFCOutlookBar::m_lstCustomPages;
    int docking = 0;
    BOOL floats = FALSE;
    void PostNcDestroy() override {}
    void EnableDocking(DWORD alignment) override {
        ++docking;
        CMFCOutlookBar::EnableDocking(alignment);
    }
    BOOL CanFloat() const override { return floats; }
    Tabs* Control() { return static_cast<Tabs*>(m_pTabWnd); }

    // A tab control that counts its calls
    Tabs* Replace() {
        m_pTabWnd->DestroyWindow();
        delete m_pTabWnd;
        auto* tabs = new Tabs;
        m_pTabWnd = tabs;
        tabs->SetDockingBarWrapperRTC(RUNTIME_CLASS(CMFCOutlookBarPaneAdapter));
        CHECK(tabs->Create(CRect(0, 0, 0, 0), this, 101));
        return tabs;
    }
};

int adapters = 0, buttons = 0;
} // namespace

struct Adapter : CMFCOutlookBarPaneAdapter {
    DECLARE_DYNCREATE(Adapter)
    Adapter() { ++adapters; }
    ~Adapter() override { --adapters; }
};
IMPLEMENT_DYNCREATE(Adapter, CMFCOutlookBarPaneAdapter)

namespace {
struct PageButton : CMFCOutlookBarPaneButton {
    PageButton() { ++buttons; }
    ~PageButton() override { --buttons; }
};
struct Page : CMFCOutlookBarPane {
    using CMFCToolBar::InsertButton;
};

void Resize(CWnd& window, int width, int height) {
    window.CWnd::SetWindowPos(nullptr, 0, 0, width, height, SWP_NOZORDER | SWP_NOACTIVATE);
}

void PlaceCursor(CWnd& window, CPoint point) {
    window.ClientToScreen(&point);
    for (int attempt = 0; attempt < 50; ++attempt) {
        CPoint place;
        if (::SetCursorPos(point.x, point.y) && ::GetCursorPos(&place) && place == point) return;
        ::Sleep(20);
    }
}

void CheckCreation(Frame& frame) {
    std::printf("@Bar bar;\n");    Bar bar;
    std::printf("@CHECK(!bar.IsMode2003() && !bar.GetButtonsFont() &\n");    CHECK(!bar.IsMode2003() && !bar.GetButtonsFont() && bar.m_bSetCaptionTextToTabName);
    std::printf("@CHECK(bar.GetEnabledAlignment() == CBRS_ALIGN_ANY)\n");    CHECK(bar.GetEnabledAlignment() == CBRS_ALIGN_ANY);
    std::printf("@bar.SetMode2003();\n");    bar.SetMode2003();
    std::printf("@CHECK(bar.IsMode2003());\n");    CHECK(bar.IsMode2003());
    std::printf("@bar.SetMode2003(FALSE);\n");    bar.SetMode2003(FALSE);
    CHECK(bar.Create(L"Shortcuts", &frame, CRect(0, 0, 150, 300), 900, WS_CHILD | WS_VISIBLE | CBRS_LEFT,
                     AFX_CBRS_FLOAT | AFX_CBRS_RESIZE));
    std::printf("@CHECK(bar.docking == 1 && bar.GetParent() == &fram\n");    CHECK(bar.docking == 1 && bar.GetParent() == &frame);
    std::printf("@CHECK(bar.GetControlBarStyle() == AFX_CBRS_RESIZE)\n");    CHECK(bar.GetControlBarStyle() == AFX_CBRS_RESIZE);
    std::printf("@CString name;\n");    CString name;
    std::printf("@bar.GetPaneName(name);\n");    bar.GetPaneName(name);
    std::printf("@CHECK(name == LShortcuts);\n");    CHECK(name == L"Shortcuts");
    std::printf("@CHECK(bar.Control()->IsKindOf(RUNTIME_CLASS(CMFCOu\n");    CHECK(bar.Control()->IsKindOf(RUNTIME_CLASS(CMFCOutlookBarTabCtrl)) && !bar.Control()->IsHideSingleTab());
    std::printf("@bar.SetMode2003();\n");    bar.SetMode2003();
    std::printf("@CHECK(!bar.IsMode2003());   // the window keeps it\n");    CHECK(!bar.IsMode2003());   // the window keeps its mode
    std::printf("@CFont font;\n");    CFont font;
    std::printf("@font.CreatePointFont(90, LArial);\n");    font.CreatePointFont(90, L"Arial");
    std::printf("@bar.SetButtonsFont(&font);\n");    bar.SetButtonsFont(&font);
    std::printf("@CHECK(bar.GetButtonsFont() == &font);\n");    CHECK(bar.GetButtonsFont() == &font);
    std::printf("@CHECK(bar.DestroyWindow());\n");    CHECK(bar.DestroyWindow());

    std::printf("@Bar fixed;\n");    Bar fixed;
    std::printf("@CHECK(fixed.Create(LFixed, &frame, CRect(0, 0, 1\n");    CHECK(fixed.Create(L"Fixed", &frame, CRect(0, 0, 150, 300), 901, WS_CHILD | WS_VISIBLE | CBRS_LEFT, 0));
    std::printf("@CHECK(!fixed.docking);   // only a bar that can be\n");    CHECK(!fixed.docking);   // only a bar that can be resized is docked
    std::printf("@CHECK(fixed.DestroyWindow());\n");    CHECK(fixed.DestroyWindow());

    std::printf("@const BOOL animation = CMFCOutlookBarTabCtrl::IsAn\n");    const BOOL animation = CMFCOutlookBarTabCtrl::IsAnimation();
    std::printf("@CMFCOutlookBarTabCtrl::EnableAnimation(TRUE);\n");    CMFCOutlookBarTabCtrl::EnableAnimation(TRUE);
    std::printf("@CHECK(CMFCOutlookBarTabCtrl::IsAnimation());\n");    CHECK(CMFCOutlookBarTabCtrl::IsAnimation());
    std::printf("@CMFCOutlookBarTabCtrl::EnableAnimation(animation);\n");    CMFCOutlookBarTabCtrl::EnableAnimation(animation);
}

void CheckPages(Frame& frame) {
    {
        Bar bar;
        CHECK(bar.Create(L"Pages", &frame, CRect(0, 0, 150, 300), 902, WS_CHILD | WS_VISIBLE | CBRS_LEFT));
        auto* tabs = bar.Control();
        tabs->SetDockingBarWrapperRTC(RUNTIME_CLASS(Adapter));
        const UINT first = bar.FindAvailablePageID();
        CHECK(!bar.RemoveCustomPage(0, tabs));
        auto* one = bar.CreateCustomPage(L"One");
        auto* two = bar.CreateCustomPage(L"Two", FALSE, CBRS_ALIGN_LEFT, FALSE);
        CHECK(one && two && tabs->GetTabsNum() == 2 && tabs->GetActiveTab() == 0 && adapters == 2);
        CHECK(static_cast<UINT>(one->GetDlgCtrlID()) == first && static_cast<UINT>(two->GetDlgCtrlID()) == first + 1);
        CHECK(one->AreTextLabels() && !two->AreTextLabels());
        CHECK(one->GetEnabledAlignment() == CBRS_ALIGN_ANY && two->GetEnabledAlignment() == CBRS_ALIGN_LEFT);
        CHECK(tabs->GetTabWndNoWrapper(1) == two && tabs->IsTabDetachable(1));
        static_cast<Page*>(one)->InsertButton(new PageButton, -1);
        static_cast<Page*>(two)->InsertButton(new PageButton, -1);

        CHECK(!bar.RemoveCustomPage(7, tabs));
        const HWND window = one->m_hWnd;
        CHECK(bar.RemoveCustomPage(0, tabs) && !::IsWindow(window));
        CHECK(tabs->GetTabsNum() == 1 && adapters == 1 && buttons == 1);
        CHECK(bar.m_lstCustomPages.GetCount() == 1 && bar.FindAvailablePageID() == first);

        // The last page stays.
        CHECK(!bar.FloatTab(tabs->GetTabWnd(0), 0, DM_DBL_CLICK, FALSE) && tabs->GetTabsNum() == 1);
        CHECK(bar.DestroyWindow() && !adapters && buttons == 1);
    }
    std::printf("@CHECK(!buttons);\n");    CHECK(!buttons);

    std::printf("@Bar other;\n");    Bar other;
    std::printf("@other.SetMode2003();\n");    other.SetMode2003();
    std::printf("@CHECK(other.Create(L2003, &frame, CRect(0, 0, 15\n");    CHECK(other.Create(L"2003", &frame, CRect(0, 0, 150, 300), 903, WS_CHILD | WS_VISIBLE | CBRS_LEFT));
    std::printf("@CHECK(!other.CreateCustomPage(LNone) && !other.R\n");    CHECK(!other.CreateCustomPage(L"None") && !other.RemoveCustomPage(0, other.Control()));
    std::printf("@CHECK(other.DestroyWindow());\n");    CHECK(other.DestroyWindow());
}

void CheckState(Frame& frame) {
    std::printf("@UINT id = 0;\n");    UINT id = 0;
    {
        Bar bar;
        CHECK(bar.Create(L"State", &frame, CRect(0, 0, 150, 300), 904, WS_CHILD | WS_VISIBLE | CBRS_LEFT));
        auto* page = bar.CreateCustomPage(L"Label");
        id = page->GetDlgCtrlID();
        page->SetWindowText(L"Title");
        bar.Control()->SetVisiblePageButtons(5);
        CHECK(bar.SaveState(nullptr, 3, 7));
        CHECK(bar.DestroyWindow());
    }
    std::printf("@Bar bar;\n");    Bar bar;
    std::printf("@CHECK(bar.Create(LState, &frame, CRect(0, 0, 150\n");    CHECK(bar.Create(L"State", &frame, CRect(0, 0, 150, 300), 904, WS_CHILD | WS_VISIBLE | CBRS_LEFT));
    std::printf("@CHECK(!bar.LoadState(nullptr, 4, 7) && !bar.Contro\n");    CHECK(!bar.LoadState(nullptr, 4, 7) && !bar.Control()->GetTabsNum());
    std::printf("@CHECK(bar.LoadState(nullptr, 3, 7));\n");    CHECK(bar.LoadState(nullptr, 3, 7));
    std::printf("@auto* tabs = bar.Control();\n");    auto* tabs = bar.Control();
    std::printf("@CString label;\n");    CString label;
    std::printf("@CHECK(tabs->GetTabsNum() == 1 && tabs->GetTabLabel\n");    CHECK(tabs->GetTabsNum() == 1 && tabs->GetTabLabel(0, label) && label == L"Title");
    std::printf("@CHECK(static_cast<UINT>(tabs->GetTabWndNoWrapper(0\n");    CHECK(static_cast<UINT>(tabs->GetTabWndNoWrapper(0)->GetDlgCtrlID()) == id && tabs->GetVisiblePageButtons() == 5);
    std::printf("@CHECK(bar.m_lstCustomPages.GetCount() == 1);\n");    CHECK(bar.m_lstCustomPages.GetCount() == 1);
    std::printf("@CHECK(bar.DestroyWindow());\n");    CHECK(bar.DestroyWindow());
}

void CheckDocking(Frame& frame) {
    std::printf("@Bar bar, second;\n");    Bar bar, second;
    std::printf("@CHECK(bar.Create(LTarget, &frame, CRect(0, 0, 15\n");    CHECK(bar.Create(L"Target", &frame, CRect(0, 0, 150, 300), 905, WS_CHILD | WS_VISIBLE | CBRS_LEFT));
    std::printf("@CHECK(second.Create(LSecond, &frame, CRect(0, 0,\n");    CHECK(second.Create(L"Second", &frame, CRect(0, 0, 150, 300), 906, WS_CHILD | WS_VISIBLE | CBRS_LEFT));
    std::printf("@CMFCToolBar toolbar;\n");    CMFCToolBar toolbar;
    std::printf("@CMFCOutlookBarPane page;\n");    CMFCOutlookBarPane page;
    std::printf("@CHECK(toolbar.Create(&frame) && page.Create(&frame\n");    CHECK(toolbar.Create(&frame) && page.Create(&frame));
    std::printf("@CHECK(bar.CanAcceptPane(&page) && bar.CanAcceptPan\n");    CHECK(bar.CanAcceptPane(&page) && bar.CanAcceptPane(&second) && !bar.CanAcceptPane(&toolbar));
    std::printf("@bar.floats = TRUE;\n");    bar.floats = TRUE;
    std::printf("@CHECK(!bar.CanAcceptPane(&page) && bar.CanAcceptPa\n");    CHECK(!bar.CanAcceptPane(&page) && bar.CanAcceptPane(&second) && !bar.CanAcceptPane(&toolbar));
    std::printf("@bar.floats = FALSE;\n");    bar.floats = FALSE;

    // An empty bar takes pages from everywhere.
    std::printf("@CHECK(bar.GetDockingStatus(CPoint(-500, -500), 5) \n");    CHECK(bar.GetDockingStatus(CPoint(-500, -500), 5) == CS_DELAY_DOCK_TO_TAB);
    std::printf("@auto* tabs = bar.Control();\n");    auto* tabs = bar.Control();
    std::printf("@for (int i = 0; i < 3; ++i) bar.CreateCustomPage(L\n");    for (int i = 0; i < 3; ++i) bar.CreateCustomPage(L"Page", i == 1);
    std::printf("@CRect window, top, bottom;\n");    CRect window, top, bottom;
    std::printf("@bar.GetWindowRect(window);\n");    bar.GetWindowRect(window);
    std::printf("@bar.GetTabArea(top, bottom);\n");    bar.GetTabArea(top, bottom);
    std::printf("@CHECK(top == window && bottom.IsRectEmpty());\n");    CHECK(top == window && bottom.IsRectEmpty());
    std::printf("@CHECK(bar.GetDockingStatus(window.CenterPoint(), 5\n");    CHECK(bar.GetDockingStatus(window.CenterPoint(), 5) == CS_DELAY_DOCK_TO_TAB);
    std::printf("@CHECK(bar.GetDockingStatus(CPoint(window.left + 5,\n");    CHECK(bar.GetDockingStatus(CPoint(window.left + 5, window.bottom + 4), 5) == CS_DELAY_DOCK_TO_TAB);
    std::printf("@CHECK(bar.GetDockingStatus(CPoint(window.left + 5,\n");    CHECK(bar.GetDockingStatus(CPoint(window.left + 5, window.bottom + 5), 5) == CS_NOTHING);
    std::printf("@CHECK(bar.GetDockingStatus(CPoint(window.left - 1,\n");    CHECK(bar.GetDockingStatus(CPoint(window.left - 1, window.top + 5), 5) == CS_NOTHING);

    std::printf("@bar.floats = TRUE;\n");    bar.floats = TRUE;
    std::printf("@CRect tabsTop, tabsBottom;\n");    CRect tabsTop, tabsBottom;
    std::printf("@tabs->GetTabArea(tabsTop, tabsBottom);\n");    tabs->GetTabArea(tabsTop, tabsBottom);
    std::printf("@bar.GetTabArea(top, bottom);\n");    bar.GetTabArea(top, bottom);
    std::printf("@CHECK(top == tabsTop && bottom == tabsBottom && !t\n");    CHECK(top == tabsTop && bottom == tabsBottom && !top.IsRectEmpty() && !bottom.IsRectEmpty());
    std::printf("@CHECK(tabs->IsPtInTabArea(top.CenterPoint()) && ta\n");    CHECK(tabs->IsPtInTabArea(top.CenterPoint()) && tabs->IsPtInTabArea(bottom.CenterPoint()));
    std::printf("@CHECK(!tabs->IsPtInTabArea(CPoint(top.left + 5, (t\n");    CHECK(!tabs->IsPtInTabArea(CPoint(top.left + 5, (top.bottom + bottom.top) / 2)));
    std::printf("@CHECK(bar.GetDockingStatus(CPoint(top.left + 40, t\n");    CHECK(bar.GetDockingStatus(CPoint(top.left + 40, top.bottom + 4), 5) == CS_DELAY_DOCK_TO_TAB);
    std::printf("@bar.floats = FALSE;\n");    bar.floats = FALSE;
    std::printf("@CHECK(toolbar.DestroyWindow() && page.DestroyWindo\n");    CHECK(toolbar.DestroyWindow() && page.DestroyWindow() && second.DestroyWindow() && bar.DestroyWindow());
}

// Four pages in a bar with the look of Office 2003
struct ModernBar {
    Bar bar;
    CButton pages[4];
    Tabs* tabs;

    explicit ModernBar(Frame& frame) {
        bar.SetMode2003();
        CHECK(bar.Create(L"Modern", &frame, CRect(0, 0, 200, 400), 907, WS_CHILD | WS_VISIBLE));
        tabs = bar.Replace();
        Resize(bar, 220, 420);
        for (int i = 0; i < 4; ++i) {
            CString name;
            name.Format(L"Page %d", i);
            CHECK(pages[i].Create(name, WS_CHILD, CRect(0, 0, 10, 10), tabs, 300 + i));
            tabs->AddControl(&pages[i], name, -1, TRUE);
        }
        tabs->RecalcLayout();
    }
    ~ModernBar() { CHECK(bar.DestroyWindow()); }
};

void CheckPageButtons(Frame& frame) {
    std::printf("@ModernBar modern(frame);\n");    ModernBar modern(frame);
    std::printf("@auto& tabs = *modern.tabs;\n");    auto& tabs = *modern.tabs;
    std::printf("@CHECK(tabs.IsMode2003() && tabs.GetVisiblePageButt\n");    CHECK(tabs.IsMode2003() && tabs.GetVisiblePageButtons() == 4 && tabs.m_nMaxVisiblePageButtons == 4);
    std::printf("@CHECK(!tabs.IsTabDetachable(0) && tabs.GetTabNumbe\n");    CHECK(!tabs.IsTabDetachable(0) && tabs.GetTabNumberToDetach(2) == 2 && tabs.GetTabNumberToDetach(-1) == tabs.m_iPressed);
    std::printf("@CHECK(!tabs.CanShowMorePageButtons() && tabs.CanSh\n");    CHECK(!tabs.CanShowMorePageButtons() && tabs.CanShowFewerPageButtons());
    std::printf("@CHECK(tabs.SendMessage(WM_COMMAND, 0xf200) && !tab\n");    CHECK(tabs.SendMessage(WM_COMMAND, 0xf200) && !tabs.moreButtons);
    std::printf("@CHECK(tabs.SendMessage(WM_COMMAND, 0xf201) && tabs\n");    CHECK(tabs.SendMessage(WM_COMMAND, 0xf201) && tabs.fewerButtons == 1 && tabs.GetVisiblePageButtons() == 3);
    std::printf("@CHECK(tabs.CanShowMorePageButtons() && tabs.SendMe\n");    CHECK(tabs.CanShowMorePageButtons() && tabs.SendMessage(WM_COMMAND, 0xf200) && tabs.moreButtons == 1);
    std::printf("@CHECK(tabs.GetVisiblePageButtons() == 4 && !tabs.S\n");    CHECK(tabs.GetVisiblePageButtons() == 4 && !tabs.SendMessage(WM_COMMAND, 0xf20b));

    std::printf("@tabs.SetVisiblePageButtons(2);\n");    tabs.SetVisiblePageButtons(2);
    std::printf("@tabs.RecalcLayout();\n");    tabs.RecalcLayout();
    std::printf("@auto& toolbar = static_cast<CMFCToolBar&>(tabs.m_w\n");    auto& toolbar = static_cast<CMFCToolBar&>(tabs.m_wndToolBar);
    std::printf("@CHECK(toolbar.GetCount() == 3 && toolbar.GetButton\n");    CHECK(toolbar.GetCount() == 3 && toolbar.GetButton(0)->m_strText == L"Page 2" && toolbar.GetButton(1)->GetImage() == 1);
    std::printf("@CHECK(!toolbar.GetButton(0)->Rect().IsRectEmpty() \n");    CHECK(!toolbar.GetButton(0)->Rect().IsRectEmpty() && toolbar.GetButton(0)->Rect().right < toolbar.GetButton(2)->Rect().right);
    std::printf("@static_cast<ToolBar&>(toolbar).OnCustomizeMode(TRU\n");    static_cast<ToolBar&>(toolbar).OnCustomizeMode(TRUE);
    std::printf("@CHECK(!toolbar.IsWindowEnabled());\n");    CHECK(!toolbar.IsWindowEnabled());
    std::printf("@static_cast<ToolBar&>(toolbar).OnCustomizeMode(FAL\n");    static_cast<ToolBar&>(toolbar).OnCustomizeMode(FALSE);
    std::printf("@CHECK(toolbar.IsWindowEnabled());\n");    CHECK(toolbar.IsWindowEnabled());

    // The splitter above the buttons changes their number.
    std::printf("@const CPoint splitter = tabs.m_rectSplitter.Center\n");    const CPoint splitter = tabs.m_rectSplitter.CenterPoint();
    std::printf("@PlaceCursor(tabs, splitter);\n");    PlaceCursor(tabs, splitter);
    std::printf("@CHECK(tabs.SendMessage(WM_SETCURSOR, reinterpret_c\n");    CHECK(tabs.SendMessage(WM_SETCURSOR, reinterpret_cast<WPARAM>(tabs.m_hWnd), MAKELPARAM(HTCLIENT, WM_MOUSEMOVE)));
    std::printf("@CHECK(::GetCursor() == ::LoadCursor(nullptr, IDC_S\n");    CHECK(::GetCursor() == ::LoadCursor(nullptr, IDC_SIZENS));
    std::printf("@tabs.SendMessage(WM_LBUTTONDOWN, MK_LBUTTON, MAKEL\n");    tabs.SendMessage(WM_LBUTTONDOWN, MK_LBUTTON, MAKELPARAM(splitter.x, splitter.y));
    std::printf("@CHECK(tabs.m_bIsTracking && CWnd::GetCapture() == \n");    CHECK(tabs.m_bIsTracking && CWnd::GetCapture() == &tabs);
    std::printf("@tabs.SendMessage(WM_MOUSEMOVE, MK_LBUTTON, MAKELPA\n");    tabs.SendMessage(WM_MOUSEMOVE, MK_LBUTTON, MAKELPARAM(splitter.x, splitter.y + tabs.GetTabsHeight() + 6));
    std::printf("@CHECK(tabs.GetVisiblePageButtons() == 1);\n");    CHECK(tabs.GetVisiblePageButtons() == 1);
    std::printf("@tabs.SendMessage(WM_LBUTTONUP, 0, MAKELPARAM(split\n");    tabs.SendMessage(WM_LBUTTONUP, 0, MAKELPARAM(splitter.x, splitter.y));
    std::printf("@CHECK(!tabs.m_bIsTracking && CWnd::GetCapture() !=\n");    CHECK(!tabs.m_bIsTracking && CWnd::GetCapture() != &tabs);
    std::printf("@const CPoint again = tabs.m_rectSplitter.CenterPoi\n");    const CPoint again = tabs.m_rectSplitter.CenterPoint();
    std::printf("@tabs.SendMessage(WM_LBUTTONDOWN, MK_LBUTTON, MAKEL\n");    tabs.SendMessage(WM_LBUTTONDOWN, MK_LBUTTON, MAKELPARAM(again.x, again.y));
    std::printf("@CHECK(tabs.m_bIsTracking);\n");    CHECK(tabs.m_bIsTracking);
    std::printf("@tabs.SendMessage(WM_CANCELMODE);\n");    tabs.SendMessage(WM_CANCELMODE);
    std::printf("@CHECK(!tabs.m_bIsTracking && CWnd::GetCapture() !=\n");    CHECK(!tabs.m_bIsTracking && CWnd::GetCapture() != &tabs);

    std::printf("@CHECK(tabs.SendMessage(WM_ERASEBKGND));\n");    CHECK(tabs.SendMessage(WM_ERASEBKGND));
    std::printf("@tabs.SetPageButtonTextAlign(TA_RIGHT);\n");    tabs.SetPageButtonTextAlign(TA_RIGHT);
    std::printf("@CHECK(tabs.m_nPageButtonTextAlign == TA_RIGHT);\n");    CHECK(tabs.m_nPageButtonTextAlign == TA_RIGHT);
    std::printf("@tabs.OnChangeTabs();\n");    tabs.OnChangeTabs();
    std::printf("@CHECK(tabs.GetVisiblePageButtons() == -1);\n");    CHECK(tabs.GetVisiblePageButtons() == -1);
}

// The options dialog runs its own message loop. A timer works through a list
// of steps in it.
constexpr int moveUp = 17025, moveDown = 17026, reset = 16613, pageList = 16923;
struct Step {
    int command;     // a button, or 0 to select or LBN_DBLCLK to double-click a line
    int line;
    const wchar_t* expected;   // the last digit of each page, with '-' behind the hidden ones
};
const std::vector<Step>* steps;
std::size_t nextStep;

BOOL CALLBACK FindDialog(HWND window, LPARAM result) {
    wchar_t name[16];
    ::GetClassNameW(window, name, 16);
    if (std::wcscmp(name, L"#32770") || !::IsWindowVisible(window)) return TRUE;
    *reinterpret_cast<HWND*>(result) = window;
    return FALSE;
}

void CALLBACK RunSteps(HWND, UINT, UINT_PTR, DWORD) {
    HWND dialog = nullptr;
    ::EnumThreadWindows(::GetCurrentThreadId(), FindDialog, reinterpret_cast<LPARAM>(&dialog));
    if (!dialog || nextStep == steps->size()) return;
    const HWND window = ::GetDlgItem(dialog, pageList);
    auto* list = static_cast<CCheckListBox*>(CWnd::FromHandlePermanent(window));
    while (nextStep < steps->size()) {
        const auto& step = (*steps)[nextStep++];
        const bool closes = step.command == IDOK || step.command == IDCANCEL;
        if (step.command == LBN_DBLCLK || !step.command) {
            ::SendMessage(window, LB_SETCURSEL, step.line, 0);
            ::SendMessage(dialog, WM_COMMAND, MAKEWPARAM(pageList, step.command ? LBN_DBLCLK : LBN_SELCHANGE), reinterpret_cast<LPARAM>(window));
        } else ::SendMessage(dialog, WM_COMMAND, step.command, reinterpret_cast<LPARAM>(::GetDlgItem(dialog, step.command)));
        if (closes) return;
        CString found;
        for (int i = 0; i < list->GetCount(); ++i) {
            CString text;
            list->GetText(i, text);
            found += text.Right(1);
            if (!list->GetCheck(i)) found += L'-';
        }
        if (found != step.expected) std::printf("step %d: %ls\n", static_cast<int>(nextStep), found.GetString());
        CHECK(found == step.expected);
        const int selected = list->GetCurSel();
        CHECK((::IsWindowEnabled(::GetDlgItem(dialog, moveUp)) != 0) == (selected > 0));
        CHECK((::IsWindowEnabled(::GetDlgItem(dialog, moveDown)) != 0) == (selected < list->GetCount() - 1));
    }
}

void ShowOptions(Tabs& tabs, const std::vector<Step>& work) {
    steps = &work;
    nextStep = 0;
    const UINT_PTR timer = ::SetTimer(nullptr, 0, 30, RunSteps);
    tabs.OnShowOptions();
    ::KillTimer(nullptr, timer);
    CHECK(nextStep == work.size());
}

CString Order(Tabs& tabs) {
    CString order;
    for (int i = 0; i < tabs.GetTabsNum(); ++i) {
        CString label;
        tabs.GetTabLabel(i, label);
        order += label.Right(1);
        if (!tabs.IsTabVisible(i)) order += L'-';
    }
    return order;
}

void CheckOptions(Frame& frame) {
    std::printf("@ModernBar modern(frame);\n");    ModernBar modern(frame);
    std::printf("@auto& tabs = *modern.tabs;\n");    auto& tabs = *modern.tabs;
    std::printf("@modern.bar.GetDefaultTabsOrder();\n");    modern.bar.GetDefaultTabsOrder();
    std::printf("@ShowOptions(tabs, {{0, 0, L0123}, {moveDown, 0, \n");    ShowOptions(tabs, {{0, 0, L"0123"}, {moveDown, 0, L"1023"}, {LBN_DBLCLK, 3, L"1023-"}, {IDCANCEL}});
    std::printf("@CHECK(Order(tabs) == L0123);\n");    CHECK(Order(tabs) == L"0123");
    ShowOptions(tabs, {{0, 0, L"0123"}, {moveDown, 0, L"1023"}, {moveDown, 0, L"1203"}, {moveUp, 0, L"1023"},
                       {LBN_DBLCLK, 3, L"1023-"}, {LBN_DBLCLK, 2, L"102-3-"}, {IDOK}});
    std::printf("@CHECK(Order(tabs) == L102-3- && tabs.GetVisibleT\n");    CHECK(Order(tabs) == L"102-3-" && tabs.GetVisibleTabsNum() == 2);
    std::printf("@ShowOptions(tabs, {{0, 3, L102-3-}, {reset, 0, L\n");    ShowOptions(tabs, {{0, 3, L"102-3-"}, {reset, 0, L"0123"}, {IDOK}});
    std::printf("@CHECK(Order(tabs) == L0123 && tabs.GetVisibleTab\n");    CHECK(Order(tabs) == L"0123" && tabs.GetVisibleTabsNum() == 4);
}
} // namespace

int main() {
    std::setvbuf(stdout, nullptr, _IONBF, 0);
    CHECK(AfxWinInit(::GetModuleHandleW(nullptr), nullptr, ::GetCommandLineW(), SW_SHOW));
    CHECK(AfxOleInit()); Watch(15000);
    ::RegDeleteTreeW(HKEY_CURRENT_USER, registryKey);
    app.SetRegistryKey(L"OpenMFC outlook bar test");
    app.InitContextMenuManager();
    {
        Frame frame;
        CHECK(frame.Create(nullptr, L"Outlook bar", WS_POPUP | WS_VISIBLE, CRect(0, 0, 640, 520)));
        frame.EnableDocking(CBRS_ALIGN_ANY);
        CheckCreation(frame);
        CheckPages(frame);
        CheckState(frame);
        CheckDocking(frame);
        CheckPageButtons(frame);
        CheckOptions(frame);
        CHECK(frame.DestroyWindow());
    }
    ::RegDeleteTreeW(HKEY_CURRENT_USER, registryKey);
    if (failures) std::printf("%d outlook bar checks failed\n", failures);
    else std::puts("Outlook bar tests passed");
    std::fflush(stdout);
    ::TerminateProcess(::GetCurrentProcess(), failures ? 1 : 0);
}
