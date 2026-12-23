// The shortcut bar of the feature pack: CMFCOutlookBar, its tab control and
// toolbar, the adapter of its pages and the dialog with its options.
#include <afxwin.h>
#include <afxcontrolbars.h>
#include <afxole.h>
#include <afxoutlookbarpaneadapter.h>
#include <cstdio>
#include <vector>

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
    Bar bar;
    CHECK(!bar.IsMode2003() && !bar.GetButtonsFont() && bar.m_bSetCaptionTextToTabName);
    CHECK(bar.GetEnabledAlignment() == CBRS_ALIGN_ANY);
    bar.SetMode2003();
    CHECK(bar.IsMode2003());
    bar.SetMode2003(FALSE);
    CHECK(bar.Create(L"Shortcuts", &frame, CRect(0, 0, 150, 300), 900, WS_CHILD | WS_VISIBLE | CBRS_LEFT,
                     AFX_CBRS_FLOAT | AFX_CBRS_RESIZE));
    CHECK(bar.docking == 1 && bar.GetParent() == &frame);
    CHECK(bar.GetControlBarStyle() == AFX_CBRS_RESIZE);
    CString name;
    bar.GetPaneName(name);
    CHECK(name == L"Shortcuts");
    CHECK(bar.Control()->IsKindOf(RUNTIME_CLASS(CMFCOutlookBarTabCtrl)) && !bar.Control()->IsHideSingleTab());
    bar.SetMode2003();
    CHECK(!bar.IsMode2003());   // the window keeps its mode
    CFont font;
    font.CreatePointFont(90, L"Arial");
    bar.SetButtonsFont(&font);
    CHECK(bar.GetButtonsFont() == &font);
    CHECK(bar.DestroyWindow());

    Bar fixed;
    CHECK(fixed.Create(L"Fixed", &frame, CRect(0, 0, 150, 300), 901, WS_CHILD | WS_VISIBLE | CBRS_LEFT, 0));
    CHECK(!fixed.docking);   // only a bar that can be resized is docked
    CHECK(fixed.DestroyWindow());

    const BOOL animation = CMFCOutlookBarTabCtrl::IsAnimation();
    CMFCOutlookBarTabCtrl::EnableAnimation(TRUE);
    CHECK(CMFCOutlookBarTabCtrl::IsAnimation());
    CMFCOutlookBarTabCtrl::EnableAnimation(animation);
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
    CHECK(!buttons);

    Bar other;
    other.SetMode2003();
    CHECK(other.Create(L"2003", &frame, CRect(0, 0, 150, 300), 903, WS_CHILD | WS_VISIBLE | CBRS_LEFT));
    CHECK(!other.CreateCustomPage(L"None") && !other.RemoveCustomPage(0, other.Control()));
    CHECK(other.DestroyWindow());
}

void CheckState(Frame& frame) {
    UINT id = 0;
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
    Bar bar;
    CHECK(bar.Create(L"State", &frame, CRect(0, 0, 150, 300), 904, WS_CHILD | WS_VISIBLE | CBRS_LEFT));
    CHECK(!bar.LoadState(nullptr, 4, 7) && !bar.Control()->GetTabsNum());
    CHECK(bar.LoadState(nullptr, 3, 7));
    auto* tabs = bar.Control();
    CString label;
    CHECK(tabs->GetTabsNum() == 1 && tabs->GetTabLabel(0, label) && label == L"Title");
    CHECK(static_cast<UINT>(tabs->GetTabWndNoWrapper(0)->GetDlgCtrlID()) == id && tabs->GetVisiblePageButtons() == 5);
    CHECK(bar.m_lstCustomPages.GetCount() == 1);
    CHECK(bar.DestroyWindow());
}

void CheckDocking(Frame& frame) {
    Bar bar, second;
    CHECK(bar.Create(L"Target", &frame, CRect(0, 0, 150, 300), 905, WS_CHILD | WS_VISIBLE | CBRS_LEFT));
    CHECK(second.Create(L"Second", &frame, CRect(0, 0, 150, 300), 906, WS_CHILD | WS_VISIBLE | CBRS_LEFT));
    CMFCToolBar toolbar;
    CMFCOutlookBarPane page;
    CHECK(toolbar.Create(&frame) && page.Create(&frame));
    CHECK(bar.CanAcceptPane(&page) && bar.CanAcceptPane(&second) && !bar.CanAcceptPane(&toolbar));
    bar.floats = TRUE;
    CHECK(!bar.CanAcceptPane(&page) && bar.CanAcceptPane(&second) && !bar.CanAcceptPane(&toolbar));
    bar.floats = FALSE;

    // An empty bar takes pages from everywhere.
    CHECK(bar.GetDockingStatus(CPoint(-500, -500), 5) == CS_DELAY_DOCK_TO_TAB);
    auto* tabs = bar.Control();
    for (int i = 0; i < 3; ++i) bar.CreateCustomPage(L"Page", i == 1);
    CRect window, top, bottom;
    bar.GetWindowRect(window);
    bar.GetTabArea(top, bottom);
    CHECK(top == window && bottom.IsRectEmpty());
    CHECK(bar.GetDockingStatus(window.CenterPoint(), 5) == CS_DELAY_DOCK_TO_TAB);
    CHECK(bar.GetDockingStatus(CPoint(window.left + 5, window.bottom + 4), 5) == CS_DELAY_DOCK_TO_TAB);
    CHECK(bar.GetDockingStatus(CPoint(window.left + 5, window.bottom + 5), 5) == CS_NOTHING);
    CHECK(bar.GetDockingStatus(CPoint(window.left - 1, window.top + 5), 5) == CS_NOTHING);

    bar.floats = TRUE;
    CRect tabsTop, tabsBottom;
    tabs->GetTabArea(tabsTop, tabsBottom);
    bar.GetTabArea(top, bottom);
    CHECK(top == tabsTop && bottom == tabsBottom && !top.IsRectEmpty() && !bottom.IsRectEmpty());
    CHECK(tabs->IsPtInTabArea(top.CenterPoint()) && tabs->IsPtInTabArea(bottom.CenterPoint()));
    CHECK(!tabs->IsPtInTabArea(CPoint(top.left + 5, (top.bottom + bottom.top) / 2)));
    CHECK(bar.GetDockingStatus(CPoint(top.left + 40, top.bottom + 4), 5) == CS_DELAY_DOCK_TO_TAB);
    bar.floats = FALSE;
    CHECK(toolbar.DestroyWindow() && page.DestroyWindow() && second.DestroyWindow() && bar.DestroyWindow());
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
    ModernBar modern(frame);
    auto& tabs = *modern.tabs;
    CHECK(tabs.IsMode2003() && tabs.GetVisiblePageButtons() == 4 && tabs.m_nMaxVisiblePageButtons == 4);
    CHECK(!tabs.IsTabDetachable(0) && tabs.GetTabNumberToDetach(2) == 2 && tabs.GetTabNumberToDetach(-1) == tabs.m_iPressed);
    CHECK(!tabs.CanShowMorePageButtons() && tabs.CanShowFewerPageButtons());
    CHECK(tabs.SendMessage(WM_COMMAND, 0xf200) && !tabs.moreButtons);
    CHECK(tabs.SendMessage(WM_COMMAND, 0xf201) && tabs.fewerButtons == 1 && tabs.GetVisiblePageButtons() == 3);
    CHECK(tabs.CanShowMorePageButtons() && tabs.SendMessage(WM_COMMAND, 0xf200) && tabs.moreButtons == 1);
    CHECK(tabs.GetVisiblePageButtons() == 4 && !tabs.SendMessage(WM_COMMAND, 0xf20b));

    tabs.SetVisiblePageButtons(2);
    tabs.RecalcLayout();
    auto& toolbar = static_cast<CMFCToolBar&>(tabs.m_wndToolBar);
    CHECK(toolbar.GetCount() == 3 && toolbar.GetButton(0)->m_strText == L"Page 2" && toolbar.GetButton(1)->GetImage() == 1);
    CHECK(!toolbar.GetButton(0)->Rect().IsRectEmpty() && toolbar.GetButton(0)->Rect().right < toolbar.GetButton(2)->Rect().right);
    static_cast<ToolBar&>(toolbar).OnCustomizeMode(TRUE);
    CHECK(!toolbar.IsWindowEnabled());
    static_cast<ToolBar&>(toolbar).OnCustomizeMode(FALSE);
    CHECK(toolbar.IsWindowEnabled());

    // The splitter above the buttons changes their number.
    const CPoint splitter = tabs.m_rectSplitter.CenterPoint();
    PlaceCursor(tabs, splitter);
    CHECK(tabs.SendMessage(WM_SETCURSOR, reinterpret_cast<WPARAM>(tabs.m_hWnd), MAKELPARAM(HTCLIENT, WM_MOUSEMOVE)));
    CHECK(::GetCursor() == ::LoadCursor(nullptr, IDC_SIZENS));
    tabs.SendMessage(WM_LBUTTONDOWN, MK_LBUTTON, MAKELPARAM(splitter.x, splitter.y));
    CHECK(tabs.m_bIsTracking && CWnd::GetCapture() == &tabs);
    tabs.SendMessage(WM_MOUSEMOVE, MK_LBUTTON, MAKELPARAM(splitter.x, splitter.y + tabs.GetTabsHeight() + 6));
    CHECK(tabs.GetVisiblePageButtons() == 1);
    tabs.SendMessage(WM_LBUTTONUP, 0, MAKELPARAM(splitter.x, splitter.y));
    CHECK(!tabs.m_bIsTracking && CWnd::GetCapture() != &tabs);
    const CPoint again = tabs.m_rectSplitter.CenterPoint();
    tabs.SendMessage(WM_LBUTTONDOWN, MK_LBUTTON, MAKELPARAM(again.x, again.y));
    CHECK(tabs.m_bIsTracking);
    tabs.SendMessage(WM_CANCELMODE);
    CHECK(!tabs.m_bIsTracking && CWnd::GetCapture() != &tabs);

    CHECK(tabs.SendMessage(WM_ERASEBKGND));
    tabs.SetPageButtonTextAlign(TA_RIGHT);
    CHECK(tabs.m_nPageButtonTextAlign == TA_RIGHT);
    tabs.OnChangeTabs();
    CHECK(tabs.GetVisiblePageButtons() == -1);
}

// The options dialog runs its own message loop. A timer works through a list
// of steps in it.
constexpr int moveUp = 17025, moveDown = 17026, reset = 16613, pageList = 16923, doubleClick = -1;
struct Step {
    int command;     // a button, 0 to select or -1 to double-click a line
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
        if (step.command == doubleClick || !step.command) {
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
        if (step.command == doubleClick) continue;   // sent without a change of the selection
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
    ModernBar modern(frame);
    auto& tabs = *modern.tabs;
    modern.bar.GetDefaultTabsOrder();
    ShowOptions(tabs, {{0, 0, L"0123"}, {moveDown, 0, L"1023"}, {doubleClick, 3, L"1023-"}, {IDCANCEL}});
    CHECK(Order(tabs) == L"0123");
    ShowOptions(tabs, {{0, 0, L"0123"}, {moveDown, 0, L"1023"}, {moveDown, 0, L"1203"}, {moveUp, 0, L"1023"},
                       {doubleClick, 3, L"1023-"}, {doubleClick, 2, L"102-3-"}, {IDOK}});
    CHECK(Order(tabs) == L"102-3-" && tabs.GetVisibleTabsNum() == 2);
    ShowOptions(tabs, {{0, 3, L"102-3-"}, {reset, 0, L"0123"}, {IDOK}});
    CHECK(Order(tabs) == L"0123" && tabs.GetVisibleTabsNum() == 4);
}
} // namespace

int main() {
    std::setvbuf(stdout, nullptr, _IONBF, 0);
    CHECK(AfxWinInit(::GetModuleHandleW(nullptr), nullptr, ::GetCommandLineW(), SW_SHOW));
    CHECK(AfxOleInit());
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
