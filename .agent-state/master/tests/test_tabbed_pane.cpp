// CTabbedPane and CBaseTabbedPane: groups of tabs that a program creates and groups that panes form.
// Runs with OpenMFC and with Microsoft's DLL.
#include <afxwin.h>
#include <afxext.h>
#include <afxcontrolbars.h>
#include <stdio.h>
#include <string>

namespace {
int failures = 0;
#define CHECK(condition) \
    do { if (!(condition)) { ++failures; printf("FAILED line %d: %s\n", __LINE__, #condition); } } while (0)

class App : public CWinAppEx {
public:
    App() { SetRegistryKey(L"OpenMfcTabbedPaneTest"); }
} app;

class Frame : public CFrameWndEx {
protected:
    void PostNcDestroy() override {}
};

class Pane : public CDockablePane {
public:
    std::string calls;
    BOOL mayFloat = TRUE;
    using CDockablePane::m_nLastPercent;

    BOOL Make(CWnd& parent, LPCWSTR name, UINT id) {
        const BOOL created = Create(name, &parent, CRect(0, 0, 150, 120), TRUE, id,
            WS_CHILD | WS_VISIBLE | WS_CLIPSIBLINGS | WS_CLIPCHILDREN | CBRS_LEFT | CBRS_FLOAT_MULTI);
        EnableDocking(CBRS_ALIGN_ANY);
        calls.clear();
        return created;
    }
    BOOL CanFloat() const override { return mayFloat && CDockablePane::CanFloat(); }
    void GetMinSize(CSize& size) const override { size = CSize(31, 34); }
    void EnableGripper(BOOL enable) override {
        calls += enable ? "grip " : "nogrip ";
        CDockablePane::EnableGripper(enable);
    }
    void ShowPane(BOOL show, BOOL delay, BOOL activate) override {
        calls += show ? "show " : "hide ";
        CDockablePane::ShowPane(show, delay, activate);
    }
    CMFCAutoHideBar* SetAutoHideMode(BOOL mode, DWORD alignment, CMFCAutoHideBar* bar, BOOL timer) override {
        calls += mode ? "autohide " : "pin ";
        return CDockablePane::SetAutoHideMode(mode, alignment, bar, timer);
    }
};

}

class Group : public CTabbedPane {   // IMPLEMENT_SERIAL needs a class with a public name
    DECLARE_SERIAL(Group)
public:
    std::string calls;
    int active = -2;
    static int alive;
    Group() { ++alive; }
    ~Group() override { --alive; }

    using CBaseTabbedPane::m_bAutoDestroy;
    using CBaseTabbedPane::m_pTabWnd;
    using CBaseTabbedPane::m_arDefaultTabsOrder;
    using CBaseTabbedPane::StoreRecentDockSiteInfo;
    using CDockablePane::Dock;

    BOOL Make(CWnd& parent) {
        const BOOL created = Create(L"Group", &parent, CRect(10, 10, 210, 190), TRUE, 300,
            WS_CHILD | WS_VISIBLE | CBRS_LEFT | CBRS_FLOAT_MULTI);
        EnableDocking(CBRS_ALIGN_ANY);
        return created;
    }
    void OnActivateTab(int tab) override { active = tab; }
    BOOL FloatTab(CWnd* window, int tab, AFX_DOCK_METHOD method, BOOL hide) override {
        calls += "float ";
        return CTabbedPane::FloatTab(window, tab, method, hide);
    }
    CString Text() const {
        CString text;
        GetWindowText(text);
        return text;
    }
    std::wstring Tabs() const {
        std::wstring names;
        for (int i = 0; i < m_pTabWnd->GetTabsNum(); ++i) {
            CString name;
            m_pTabWnd->GetTabWnd(i)->GetWindowText(name);
            names += name;
            if (!m_pTabWnd->IsTabVisible(i)) names += L"-";
            if (i == m_pTabWnd->GetActiveTab()) names += L"*";
        }
        return names;
    }
};
int Group::alive = 0;
IMPLEMENT_SERIAL(Group, CTabbedPane, VERSIONABLE_SCHEMA | 1)

namespace {

void Pump() {
    MSG message;
    while (::PeekMessage(&message, nullptr, 0, 0, PM_REMOVE)) {
        ::TranslateMessage(&message);
        ::DispatchMessage(&message);
    }
}

CRect In(const CWnd& frame, const CWnd& window) {
    CRect bounds;
    window.GetWindowRect(bounds);
    frame.ScreenToClient(bounds);
    return bounds;
}

void CheckEmpty(Frame& frame) {
    Group& group = *new Group;
    CHECK(!group.m_bAutoDestroy && !group.m_pTabWnd && group.CanSetCaptionTextToTabName());
    int tab = 5;
    CHECK(!group.GetFirstVisibleTab(tab) && tab == -1 && !group.GetTabsNum() && !group.IsHideSingleTab());
    CHECK(group.Make(frame) && group.m_pTabWnd && group.IsHideSingleTab() && group.CanFloat());
    CHECK(group.Text() == L"Group" && !group.FindPaneByID(1) && !group.FindBarByTabNumber(0));
    group.SetControlBarStyle(0);
    CHECK(!group.CanFloat());
    group.DestroyWindow();
    CHECK(Group::alive == 1);   // it does not delete itself
    delete &group;
    CHECK(Group::alive == 0);
    CTabbedPane other(TRUE);
    CHECK(other.CanSetCaptionTextToTabName());
}

void CheckTabs(Frame& frame) {
    Pane a, b, c, outside;
    CHECK(a.Make(frame, L"A", 100) && b.Make(frame, L"B", 101) && c.Make(frame, L"C", 102) && outside.Make(frame, L"D", 103));
    Group& group = *new Group;
    group.SetAutoDestroy(TRUE);
    CHECK(group.Make(frame));

    CHECK(group.AddTab(&a) && group.Tabs() == L"A*" && group.Text() == L"A" && group.active == 0);
    CHECK(a.IsTabbed() && a.GetParentTabbedPane() == &group && a.calls == "nogrip " && a.GetParent() == group.m_pTabWnd);
    outside.SetFocus();
    CHECK(group.AddTab(&b) && group.Tabs() == L"AB*" && group.active == 1 && ::GetFocus() == b.m_hWnd);
    CHECK(group.AddTab(&c, TRUE, FALSE) && group.Tabs() == L"AB*C" && ::GetFocus() == b.m_hWnd);
    CHECK(!a.IsWindowVisible() && a.IsVisible() && b.IsWindowVisible());

    // The caption is that of the active tab.
    group.EnableSetCaptionTextToTabName(FALSE);
    group.m_pTabWnd->SetActiveTab(0);
    CHECK(group.Text() == L"B" && group.active == 0);
    group.EnableSetCaptionTextToTabName(TRUE);
    group.m_pTabWnd->SetActiveTab(2);
    CHECK(group.Text() == L"C" && group.active == 2);
    group.active = -2;
    group.SendMessage(AFX_WM_CHANGE_ACTIVE_TAB, 1, 0);
    CHECK(group.active == 1 && group.Text() == L"B");

    // Tabs, their numbers and their windows.
    int tab = 9;
    CHECK(group.GetFirstVisibleTab(tab) == &a && tab == 0);
    CHECK(group.FindPaneByID(101) == &b && !group.FindPaneByID(103) && group.FindBarByTabNumber(1) == &b && !group.FindBarByTabNumber(3));
    CObList panes;
    group.GetPaneList(panes);
    CHECK(panes.GetCount() == 3 && panes.GetHead() == &a);
    const auto& order = group.GetDefaultTabsOrder();
    CHECK(order.GetSize() == 3 && order[0] == 1 && order[2] == 3);

    // The smallest size of the active pane counts only when the program asks for it.
    struct Setting : CPane { static BOOL& HandleMinSize() { return m_bHandleMinSize; } };
    CSize smallest;
    group.GetMinSize(smallest);
    CHECK(smallest == CSize(1, 1));
    Setting::HandleMinSize() = TRUE;
    group.GetMinSize(smallest);
    CHECK(smallest == CSize(31, 34));
    Setting::HandleMinSize() = FALSE;

    // The tabs are at the bottom of the group.
    CRect top, bottom, window;
    group.GetTabArea(top, bottom);
    group.GetWindowRect(window);
    CHECK(top.IsRectEmpty() && bottom.Height() > 0 && bottom.bottom == window.bottom && bottom.left >= window.left);
    CHECK(group.IsTabLocationBottom());

    CHECK(group.ShowTab(&a, FALSE, FALSE, FALSE) && group.Tabs() == L"A-BC*" && !a.IsVisible());
    CHECK(group.ShowTab(&a, TRUE, FALSE, FALSE) && group.Tabs() == L"ABC*" && a.IsVisible());
    CHECK(!group.ShowTab(&outside, TRUE, FALSE, FALSE) && !group.ShowTab(nullptr, TRUE, FALSE, FALSE));

    group.SetFocus();
    CHECK(::GetFocus() == c.m_hWnd);
    CHECK(group.SendMessage(WM_ERASEBKGND, 0, 0) == TRUE);

    // A removed pane stays where it is until it gets a new place.
    CHECK(group.RemovePane(&c) && group.Tabs() == L"AB*" && group.active == 1 && c.GetParent() == group.m_pTabWnd);
    CHECK(!group.RemovePane(&c) && !group.RemovePane(&outside));
    CHECK(group.AddTab(&c) && group.Tabs() == L"ABC*");
    CHECK(group.GetDefaultTabsOrder().GetSize() == 3);
    group.FillDefaultTabsOrderArray();
    CHECK(group.m_arDefaultTabsOrder[2] == 4);

    // A pane without a divider or a frame has no place for a group.
    CDockablePane* created = &a;
    CHECK(!outside.AttachToTabWnd(&outside, DM_SHOW, TRUE, nullptr));
    Pane free;
    CHECK(free.Make(frame, L"F", 104));
    CHECK(!outside.AttachToTabWnd(&free, DM_SHOW, TRUE, &created) && !outside.IsTabbed());

    group.DestroyWindow();
    CHECK(!a.m_hWnd && !b.m_hWnd && !c.m_hWnd && Group::alive == 0);
    outside.DestroyWindow();
    free.DestroyWindow();
}

void CheckDetach(Frame& frame) {
    Pane a, b, c;
    CHECK(a.Make(frame, L"A", 100) && b.Make(frame, L"B", 101) && c.Make(frame, L"C", 102));
    Group& group = *new Group;
    CHECK(group.Make(frame));
    group.AddTab(&a);
    group.AddTab(&b);
    group.AddTab(&c, TRUE, TRUE, FALSE);
    CHECK(group.DockToFrameWindow(CBRS_ALIGN_LEFT));
    const CRect place = In(frame, group);

    // Tabs that have to stay are no failure.
    CHECK(group.DetachPane(&c) && group.GetTabsNum() == 3 && group.calls.empty());
    b.mayFloat = FALSE;
    CHECK(group.DetachPane(&b) && group.GetTabsNum() == 3 && group.calls.empty());
    b.mayFloat = TRUE;
    group.m_pTabWnd->EnableTabDetach(2, TRUE);

    CHECK(group.DetachPane(&b) && group.calls == "float " && group.Tabs() == L"AC*");
    CHECK(b.GetParentMiniFrame() && !b.IsTabbed() && b.IsWindowVisible());
    // The last pane takes the place of the group.
    a.calls.clear();
    CHECK(group.DetachPane(&c, TRUE) && c.GetParentMiniFrame() && !c.IsWindowVisible());
    CHECK(group.GetTabsNum() == 0 && !group.IsWindowVisible() && group.active == -1);
    CHECK(!a.IsTabbed() && a.IsWindowVisible() && In(frame, a) == place && a.calls == "grip show ");
    CHECK(a.GetDefaultPaneDivider() != nullptr);

    a.DestroyWindow();
    b.DestroyWindow();
    c.DestroyWindow();
    group.DestroyWindow();
    delete &group;
}

void CheckAutoHide(Frame& frame) {
    Pane a, b, c;
    CHECK(a.Make(frame, L"A", 100) && b.Make(frame, L"B", 101) && c.Make(frame, L"C", 102));
    Group& group = *new Group;
    CHECK(group.Make(frame));
    group.AddTab(&a);
    group.AddTab(&b);
    group.AddTab(&c);
    CHECK(group.DockToFrameWindow(CBRS_ALIGN_LEFT));
    group.m_pTabWnd->SetActiveTab(1);
    const CRect place = In(frame, group);

    // The panes are hidden one by one, and one of them brings back all.
    a.calls.clear();
    CHECK(!group.SetAutoHideMode(TRUE, CBRS_ALIGN_LEFT, nullptr, FALSE));
    CHECK(group.GetTabsNum() == 0 && !group.IsWindowVisible() && a.calls == "grip autohide ");
    CHECK(a.IsAutoHideMode() && b.IsAutoHideMode() && c.IsAutoHideMode() && !a.IsTabbed());
    c.SetAutoHideMode(FALSE, CBRS_ALIGN_LEFT, nullptr, FALSE);
    CHECK(!a.IsAutoHideMode() && !b.IsAutoHideMode() && !c.IsAutoHideMode());
    CHECK(group.Tabs() == L"AB*C" && group.IsWindowVisible() && In(frame, group) == place);

    // A hidden tab stays in the group.
    group.ShowTab(&a, FALSE, FALSE, FALSE);
    group.SetAutoHideMode(TRUE, CBRS_ALIGN_LEFT, nullptr, FALSE);
    CHECK(group.Tabs().substr(0, 2) == L"A-" && group.GetTabsNum() == 1 && !a.IsAutoHideMode() && b.IsAutoHideMode());
    b.SetAutoHideMode(FALSE, CBRS_ALIGN_LEFT, nullptr, FALSE);
    CHECK(group.Tabs() == L"A-B*C");

    group.SetAutoDestroy(TRUE);
    group.DestroyWindow();
}
}

int main() {
    setvbuf(stdout, nullptr, _IONBF, 0);
    if (!AfxWinInit(::GetModuleHandle(nullptr), nullptr, L"", 0) || !AfxOleInit()) return 1;
    app.InitInstance();
    Frame& frame = *new Frame;
    CHECK(frame.Create(nullptr, L"Tabbed pane test", WS_OVERLAPPEDWINDOW, CRect(20, 20, 820, 620)));
    app.m_pMainWnd = &frame;
    frame.EnableDocking(CBRS_ALIGN_ANY);
    frame.EnableAutoHidePanes(CBRS_ALIGN_ANY);
    frame.ShowWindow(SW_SHOW);
    frame.SetForegroundWindow();
    Pump();
    CheckEmpty(frame);
    CheckTabs(frame);
    CheckDetach(frame);
    CheckAutoHide(frame);
    Pump();
    if (failures) printf("%d checks failed\n", failures);
    else puts("Tabbed pane tests passed");
    ::TerminateProcess(::GetCurrentProcess(), failures ? 1 : 0);
}
