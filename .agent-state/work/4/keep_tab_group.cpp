// CTabbedPane: its tab window, the settings for all groups, closing, floating
// and detaching of tabs.
#include <afxwin.h>
#include <afxole.h>
#include <afxcontrolbars.h>
#include <afxtabbedpane.h>
#include <cstdio>
#include <initializer_list>

static int checks = 0, failures = 0;
#define CHECK(condition) \
    do { \
        ++checks; \
        if (!(condition)) { ++failures; std::printf("line %d: %s\n", __LINE__, #condition); } \
    } while (0)

struct App : CWinAppEx {
    App() { SetRegistryKey(L"OpenMFC tests"); }
} app;

struct Frame : CFrameWndEx {
    void PostNcDestroy() override {}
};

struct Group : CTabbedPane {
    explicit Group(BOOL autoDestroy = FALSE) : CTabbedPane(autoDestroy) {}
    using CTabbedPane::CheckTabbedBarAlignment;
    using CTabbedPane::OnPressCloseButton;
    using CTabbedPane::m_arTabsAutoColors;
    using CTabbedPane::m_bIsTabsAutoColor;
    using CTabbedPane::m_lstTabbedControlBars;
    void PostNcDestroy() override {}
    CMFCTabCtrl& Tabs() { return *static_cast<CMFCTabCtrl*>(GetUnderlyingWindow()); }
};

struct Pane : CDockablePane {
    void PostNcDestroy() override {}
};

static Frame frame;
static UINT nextId = 300;

static BOOL CreateGroup(Group& group) {
    return group.Create(L"Group", &frame, CRect(10, 20, 210, 220), TRUE, nextId++,
        WS_CHILD | WS_VISIBLE | CBRS_LEFT | CBRS_FLOAT_MULTI);
}

static void Fill(Group& group, Pane* panes, int count) {
    for (int i = 0; i < count; ++i) {
        CString name;
        name.Format(L"Pane %d", i);
        CHECK(panes[i].Create(name, &frame, CRect(0, 0, 100, 100), TRUE, nextId++,
            WS_CHILD | WS_VISIBLE | CBRS_LEFT | CBRS_FLOAT_MULTI));
        panes[i].EnableDocking(CBRS_ALIGN_ANY);
        CHECK(group.AddTab(&panes[i]));
    }
}

static void Destroy(CWnd& window) {
    if (window.m_hWnd) window.DestroyWindow();
}

static void TestTabWindow() {
    CHECK(CTabbedPane::m_pTabWndRTC == RUNTIME_CLASS(CMFCTabCtrl));
    CHECK(CTabbedPane::m_StyleTabWnd == CMFCTabCtrl::STYLE_3D && !CTabbedPane::m_bTabsAlwaysTop);

    const INT_PTR groups = Group::m_lstTabbedControlBars.GetCount();
    for (BOOL top : {FALSE, TRUE}) {
        CTabbedPane::m_bTabsAlwaysTop = top;
        CTabbedPane::m_StyleTabWnd = top ? CMFCTabCtrl::STYLE_FLAT : CMFCTabCtrl::STYLE_3D;
        Group group;
        CHECK(CreateGroup(group));
        CHECK(Group::m_lstTabbedControlBars.GetCount() == groups + 1);
        CHECK(Group::m_lstTabbedControlBars.Find(group.m_hWnd) != nullptr);
        auto& tabs = group.Tabs();
        CHECK(tabs.IsKindOf(RUNTIME_CLASS(CMFCTabCtrl)) && tabs.GetParent() == &group);
        CHECK(!tabs.IsAutoDestroyWindow() && tabs.IsHideSingleTab());
        CHECK(tabs.IsFlatTab() == top && !tabs.IsAutoColor());
        CHECK(tabs.GetLocation() == (top ? CMFCBaseTabCtrl::LOCATION_TOP : CMFCBaseTabCtrl::LOCATION_BOTTOM));
        CHECK(group.IsTabLocationBottom() == !top && group.CheckTabbedBarAlignment());

        Pane panes[2];
        Fill(group, panes, 2);
        CRect upper(1, 2, 3, 4), lower(5, 6, 7, 8), window;
        group.GetTabArea(upper, lower);
        tabs.GetWindowRect(window);
        const CRect used = top ? upper : lower, unused = top ? lower : upper;
        CHECK(unused == CRect(0, 0, 0, 0));
        CHECK(!used.IsRectEmpty() && (used & window) == used);
        CHECK(top ? used.CenterPoint().y < window.CenterPoint().y : used.CenterPoint().y > window.CenterPoint().y);

        // The tab window decides, not the setting for new groups.
        CTabbedPane::m_bTabsAlwaysTop = !top;
        CHECK(group.IsTabLocationBottom() == !top);
        tabs.SetLocation(top ? CMFCBaseTabCtrl::LOCATION_BOTTOM : CMFCBaseTabCtrl::LOCATION_TOP);
        CHECK(group.IsTabLocationBottom() == top);

        Destroy(group);
        for (auto& pane : panes) Destroy(pane);
        CHECK(Group::m_lstTabbedControlBars.GetCount() == groups);
    }
    CTabbedPane::m_bTabsAlwaysTop = FALSE;
    CTabbedPane::m_StyleTabWnd = CMFCTabCtrl::STYLE_3D;

    // Without a class for the tabs there is no group.
    CTabbedPane::m_pTabWndRTC = RUNTIME_CLASS(CButton);
    Group none;
    CHECK(!CreateGroup(none) && !none.m_hWnd);
    CTabbedPane::m_pTabWndRTC = RUNTIME_CLASS(CMFCTabCtrl);
}

static void TestSettingsForAllGroups() {
    Group first, second;
    CHECK(CreateGroup(first) && CreateGroup(second));

    CTabbedPane::EnableTabAutoColor(TRUE);
    CHECK(Group::m_bIsTabsAutoColor);
    CHECK(first.Tabs().IsAutoColor() && second.Tabs().IsAutoColor());
    const INT_PTR standard = first.Tabs().GetAutoColors().GetSize();
    CHECK(standard > 2);

    CArray<COLORREF, COLORREF> colors;
    colors.Add(RGB(1, 2, 3));
    colors.Add(RGB(4, 5, 6));
    CTabbedPane::SetTabAutoColors(colors);
    CHECK(Group::m_arTabsAutoColors.GetSize() == 2 && Group::m_arTabsAutoColors[1] == RGB(4, 5, 6));
    CHECK(first.Tabs().GetAutoColors().GetSize() == 2 && second.Tabs().GetAutoColors()[0] == RGB(1, 2, 3));
    colors[0] = RGB(9, 9, 9);
    CHECK(Group::m_arTabsAutoColors[0] == RGB(1, 2, 3));   // a copy

    // A new group has them too.
    Group third;
    CHECK(CreateGroup(third));
    CHECK(third.Tabs().IsAutoColor() && third.Tabs().GetAutoColors().GetSize() == 2);

    // A reset takes back what was changed at a single group, and gives all the style.
    first.Tabs().EnableAutoColor(FALSE);
    CTabbedPane::m_StyleTabWnd = CMFCTabCtrl::STYLE_3D_ONENOTE;
    CTabbedPane::ResetTabs();
    CHECK(first.Tabs().IsAutoColor() && first.Tabs().GetAutoColors().GetSize() == 2);
    CHECK(first.Tabs().IsOneNoteStyle() && second.Tabs().IsOneNoteStyle());
    CTabbedPane::m_StyleTabWnd = CMFCTabCtrl::STYLE_3D;
    CTabbedPane::ResetTabs();
    CHECK(!first.Tabs().IsOneNoteStyle());

    CTabbedPane::EnableTabAutoColor(FALSE);
    CHECK(!Group::m_bIsTabsAutoColor && Group::m_arTabsAutoColors.GetSize() == 2);
    CHECK(!first.Tabs().IsAutoColor() && first.Tabs().GetAutoColors().GetSize() == standard);
    // Colors alone do not turn them on.
    CTabbedPane::SetTabAutoColors(colors);
    CHECK(!Group::m_bIsTabsAutoColor && !second.Tabs().IsAutoColor());
    colors.RemoveAll();
    CTabbedPane::SetTabAutoColors(colors);
    CHECK(Group::m_arTabsAutoColors.IsEmpty());

    Destroy(first);
    Destroy(second);
    Destroy(third);
}

static void TestClosing() {
    Group group;
    Pane panes[3];
    CHECK(CreateGroup(group));
    Fill(group, panes, 3);
    CHECK(group.GetVisibleTabsNum() == 3 && group.Tabs().GetActiveTab() == 2);
    group.OnPressCloseButton();
    CHECK(group.GetTabsNum() == 3 && group.GetVisibleTabsNum() == 2);
    CHECK(!group.Tabs().IsTabVisible(2) && (group.GetStyle() & WS_VISIBLE));
    group.OnPressCloseButton();
    CHECK(group.GetVisibleTabsNum() == 1 && (group.GetStyle() & WS_VISIBLE));
    // The group goes with its last tab.
    group.OnPressCloseButton();
    CHECK(group.GetVisibleTabsNum() == 0 && !(group.GetStyle() & WS_VISIBLE));
    group.OnPressCloseButton();
    CHECK(group.GetTabsNum() == 3);
    Destroy(group);
    for (auto& pane : panes) Destroy(pane);
}

static void TestFloating() {
    auto* group = new Group;
    auto* panes = new Pane[3];
    CHECK(CreateGroup(*group));
    group->EnableDocking(CBRS_ALIGN_ANY);
    frame.DockPane(group);
    Fill(*group, panes, 3);
    frame.RecalcLayout();

    CHECK(group->FloatTab(&panes[1], 1, DM_SHOW));
    CHECK(panes[1].IsFloating() && panes[1].GetParentMiniFrame() && group->GetTabsNum() == 2);
    CHECK(!panes[0].IsFloating() && panes[0].GetParent() == &group->Tabs());
    CHECK(group->FloatTab(&panes[0], 0, DM_SHOW, TRUE));
    CHECK(panes[0].IsFloating() && group->GetTabsNum() == 1);
    // The last pane stays.
    CHECK(!group->FloatTab(&panes[2], 0, DM_SHOW));
    CHECK(group->GetTabsNum() == 1 && panes[2].GetParent() == &group->Tabs());

    CHECK(!group->DetachPane(&frame));
    CHECK(group->GetTabsNum() == 1);
    // The frames destroy the panes with them; the objects stay until the end of the program.
}

int main() {
    std::setvbuf(stdout, nullptr, _IONBF, 0);
    if (!AfxWinInit(::GetModuleHandleW(nullptr), nullptr, L"", 0) || !AfxOleInit()) return 1;
    CHECK(frame.Create(nullptr, L"Tab groups", WS_OVERLAPPEDWINDOW | WS_CLIPCHILDREN, CRect(0, 0, 900, 600)));
    frame.EnableDocking(CBRS_ALIGN_ANY);
    frame.ShowWindow(SW_SHOWNA);

    TestTabWindow();
    TestSettingsForAllGroups();
    TestClosing();
    TestFloating();

    std::printf("tab groups: %d checks, %d failures\n", checks, failures);
    ::TerminateProcess(::GetCurrentProcess(), failures ? 1 : 0);
}
