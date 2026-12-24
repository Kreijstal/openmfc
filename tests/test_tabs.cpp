// Tab controls: layout in every style, the order of overrides and notifications,
// inserting, removing, hiding and moving tabs, the mouse, drop target and accessibility.
#include <afxwin.h>
#include <afxext.h>
#include <afxole.h>
#include <afxcontrolbars.h>
#include <oleacc.h>
#include <cstdio>
#include <string>
#include <vector>

static int failures = 0;
#define CHECK(condition) do { if (!(condition)) { ++failures; printf("line %d: %s\n", __LINE__, #condition); } } while (0)

struct App : CWinAppEx {} app;
static std::string events;
static void Event(const char* name, int value) { events += name + std::to_string(value) + " "; }
static std::string Take() { std::string result; result.swap(events); return result; }

struct Frame : CFrameWnd {
    LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam) override {
        if (message == AFX_WM_CHANGING_ACTIVE_TAB) Event("changing", (int)wParam);
        if (message == AFX_WM_CHANGE_ACTIVE_TAB) Event("changed", (int)wParam);
        if (message == AFX_WM_ON_MOVE_TAB) { Event("moved", (int)wParam); Event("to", (int)lParam); }
        return CFrameWnd::WindowProc(message, wParam, lParam);
    }
};

struct Tabs : CMFCTabCtrl {
    using CMFCTabCtrl::m_bAutoDestroyWindow;
    using CMFCTabCtrl::m_bActivateLastActiveTab;
    using CMFCTabCtrl::m_iLastActiveTab;
    using CMFCTabCtrl::m_DropTarget;
    using CMFCTabCtrl::get_accChildCount;
    using CMFCTabCtrl::get_accName;
    using CMFCTabCtrl::get_accRole;
    using CMFCTabCtrl::accNavigate;
    void OnChangeTabs() override { Event("tabs", GetTabsNum()); CMFCTabCtrl::OnChangeTabs(); }
    void RecalcLayout() override { Event("layout", GetTabsNum()); CMFCTabCtrl::RecalcLayout(); }
    BOOL SetActiveTab(int index) override { Event("activate", index); return CMFCTabCtrl::SetActiveTab(index); }
    DROPEFFECT OnDragEnter(COleDataObject*, DWORD, CPoint point) override { Event("enter", point.x); return DROPEFFECT_COPY; }
    DROPEFFECT OnDragOver(COleDataObject*, DWORD, CPoint point) override { Event("over", point.y); return DROPEFFECT_MOVE; }
    void OnDragLeave() override { Event("leave", 0); }
    BOOL OnDrop(COleDataObject*, DROPEFFECT effect, CPoint) override { Event("drop", (int)effect); return effect == DROPEFFECT_COPY; }
};

struct ToolBar : CMFCToolBar { using CMFCToolBar::m_bCustomizeMode; };
struct Button : CMFCToolBarButton { using CMFCToolBarButton::PrepareDrag; };

static CWnd* NewPage(CWnd& parent, UINT id) {
    auto* page = new CStatic;
    page->Create(L"page", WS_CHILD | WS_VISIBLE, CRect(0, 0, 20, 10), &parent, id);
    return page;
}

static void Create(CMFCTabCtrl& tabs, CWnd& parent, int style, int count, int location = CMFCBaseTabCtrl::LOCATION_TOP) {
    tabs.Create((CMFCTabCtrl::Style)style, CRect(0, 0, 400, 200), &parent, 1, (CMFCBaseTabCtrl::Location)location);
    for (int i = 0; i < count; ++i) {
        CString label;
        label.Format(L"Label %d", i);
        tabs.AddTab(NewPage(tabs, 10 + i), label);
    }
    Take();
}

static std::wstring Labels(const CMFCTabCtrl& tabs) {
    std::wstring result;
    for (int i = 0; i < tabs.GetTabsNum(); ++i) {
        CString label;
        tabs.GetTabLabel(i, label);
        result += label[label.GetLength() - 1];
    }
    return result;
}

static bool Visible(const CMFCTabCtrl& tabs, int index) { return (tabs.GetTabWnd(index)->GetStyle() & WS_VISIBLE) != 0; }

static void Layout(CWnd& parent) {
    for (int style = 0; style < 8; ++style) for (int location = 0; location < 2; ++location) for (int count : {2, 30}) {
        Tabs tabs;
        Create(tabs, parent, style, count, location);
        CHECK(tabs.GetActiveTab() == 0 && tabs.GetTabsNum() == count);
        CRect client, page, first, second;
        tabs.GetClientRect(client);
        tabs.GetTabRect(0, first);
        tabs.GetTabRect(1, second);
        CHECK(!first.IsRectEmpty() && first.left < second.left);
        CHECK(first.top == second.top && first.bottom == second.bottom);
        const bool top = location == CMFCBaseTabCtrl::LOCATION_TOP;
        CHECK(top ? first.top < 100 : first.top > 100);
        // One page fills the rest of the control; the others are hidden.
        CHECK(Visible(tabs, 0) && !Visible(tabs, 1));
        tabs.GetTabWnd(0)->GetWindowRect(page);
        tabs.ScreenToClient(page);
        CHECK(page.Width() > 300 && (top ? page.top >= first.bottom : page.bottom <= first.top));
        CPoint inside(first.CenterPoint());
        CHECK(tabs.GetTabFromPoint(inside) == 0);
        CPoint outside(page.CenterPoint());
        CHECK(tabs.GetTabFromPoint(outside) == -1);
        // The last of many tabs is made visible when it is activated.
        CHECK(tabs.SetActiveTab(count - 1));
        CHECK(Visible(tabs, count - 1) && !Visible(tabs, 0));
    }
}

static void Changes(CWnd& parent) {
    Tabs tabs;
    Create(tabs, parent, CMFCTabCtrl::STYLE_3D, 4);
    tabs.InsertTab(NewPage(tabs, 20), L"Label 9", 0);
    CHECK(Take() == "tabs5 layout5 ");
    CHECK(tabs.GetActiveTab() == 0 && Labels(tabs) == L"90123");

    CHECK(tabs.SetActiveTab(3));
    CHECK(Take() == "activate3 changing3 changed3 ");
    CHECK(tabs.SetActiveTab(3) && Take() == "activate3 ");
    CHECK(!tabs.SetActiveTab(77));
    Take();

    // Removing the active tab activates its successor, and reports it once more.
    CHECK(tabs.RemoveTab(3));
    CHECK(Take() == "tabs4 layout4 activate3 changing3 changed3 changed3 ");
    CHECK(tabs.GetActiveTab() == 3 && Labels(tabs) == L"9013");
    CHECK(!tabs.RemoveTab(9) && !tabs.RemoveTab(-1) && tabs.GetTabsNum() == 4);

    // The page is destroyed only when the control is told to.
    CWnd* page = tabs.GetTabWnd(0);
    tabs.m_bAutoDestroyWindow = FALSE;
    const HWND kept = page->m_hWnd;
    tabs.RemoveTab(0);
    CHECK(::IsWindow(kept));
    tabs.m_bAutoDestroyWindow = TRUE;
    const HWND gone = tabs.GetTabWnd(0)->m_hWnd;
    tabs.RemoveTab(0);
    CHECK(!::IsWindow(gone) && Labels(tabs) == L"13");

    tabs.AddTab(NewPage(tabs, 30), L"Label 5");
    tabs.AddTab(NewPage(tabs, 31), L"Label 6");
    tabs.SetActiveTab(0);
    tabs.MoveTab(0, 2);
    CHECK(Labels(tabs) == L"3516" && tabs.GetActiveTab() == 2);
    tabs.SwapTabs(0, 3);
    CHECK(Labels(tabs) == L"6513");
    Take();
    CHECK(tabs.ShowTab(2, FALSE));
    CHECK(!tabs.IsTabVisible(2) && tabs.GetActiveTab() == 3 && tabs.GetVisibleTabsNum() == 3);
    int first = -1, last = -1;
    CHECK(tabs.GetFirstVisibleTab(first) == tabs.GetTabWnd(0) && first == 0);
    CHECK(tabs.GetLastVisibleTab(last) == tabs.GetTabWnd(3) && last == 3);

    CHECK(tabs.SetTabLabel(0, L"New") && !tabs.SetTabLabel(0, L""));
    CString label;
    CHECK(tabs.GetTabLabel(0, label) && label == L"New" && !tabs.GetTabLabel(50, label));
    CHECK(!tabs.IsTabDetachable(0));   // a plain window cannot float
    Take();
    tabs.RemoveAllTabs();
    CHECK(tabs.GetTabsNum() == 0 && tabs.GetActiveTab() == -1);

    bool thrown = false;
    try { tabs.AddTab(nullptr, L"none"); } catch (CException* e) { thrown = true; e->Delete(); }
    CHECK(thrown);
}

static void LastActive(CWnd& parent) {
    Tabs tabs;
    Create(tabs, parent, CMFCTabCtrl::STYLE_3D_SCROLLED, 5);
    tabs.SetActiveTab(3);
    tabs.m_bActivateLastActiveTab = TRUE;
    tabs.m_iLastActiveTab = 1;
    tabs.RemoveTab(3);
    CHECK(tabs.GetActiveTab() == 1);
    tabs.m_iLastActiveTab = 40;   // no such tab
    tabs.SetActiveTab(2);
    tabs.RemoveTab(2);
    CHECK(tabs.GetActiveTab() == 0);
}

static void Send(CWnd& window, UINT message, WPARAM keys, CPoint point) {
    window.SendMessage(message, keys, MAKELPARAM(point.x, point.y));
}

static void Mouse(CWnd& parent) {
    for (int style : {CMFCTabCtrl::STYLE_3D, CMFCTabCtrl::STYLE_FLAT}) {
        CMFCTabCtrl tabs;
        Create(tabs, parent, style, 4);
        CRect rect[4];
        for (int i = 0; i < 4; ++i) tabs.GetTabRect(i, rect[i]);
        // A press activates the tab, a drag swaps it, the release reports the move.
        Send(tabs, WM_LBUTTONDOWN, MK_LBUTTON, rect[2].CenterPoint());
        CHECK(tabs.GetActiveTab() == 2 && ::GetCapture() == tabs.m_hWnd);
        CHECK(Take() == "changing2 changed2 ");
        Send(tabs, WM_MOUSEMOVE, MK_LBUTTON, rect[1].CenterPoint());
        CHECK(tabs.GetActiveTab() == 1 && Labels(tabs) == L"0213");
        Take();
        Send(tabs, WM_LBUTTONUP, 0, rect[1].CenterPoint());
        CHECK(Take() == "moved2 to1 " && ::GetCapture() != tabs.m_hWnd);

        tabs.EnableTabSwap(FALSE);
        Send(tabs, WM_LBUTTONDOWN, MK_LBUTTON, rect[0].CenterPoint());
        Send(tabs, WM_MOUSEMOVE, MK_LBUTTON, rect[3].CenterPoint());
        CHECK(tabs.GetActiveTab() == 0 && Labels(tabs) == L"0213");
        tabs.SendMessage(WM_CANCELMODE);
        CHECK(::GetCapture() != tabs.m_hWnd);
        Send(tabs, WM_RBUTTONDOWN, MK_RBUTTON, rect[3].CenterPoint());
        CHECK(tabs.GetActiveTab() == 0);
        Take();
    }
}

static void Accessibility(CWnd& parent) {
    Tabs tabs;
    Create(tabs, parent, CMFCTabCtrl::STYLE_3D, 3);
    long count = 0;
    CHECK(tabs.get_accChildCount(&count) == S_OK && count == 3);
    VARIANT child{}, result{};
    child.vt = VT_I4;
    child.lVal = 2;
    BSTR name = nullptr;
    CHECK(tabs.get_accName(child, &name) == S_OK && name && !wcscmp(name, L"Label 1"));
    ::SysFreeString(name);
    CHECK(tabs.get_accRole(child, &result) == S_OK && result.vt == VT_I4 && result.lVal == ROLE_SYSTEM_PAGETAB);
    child.lVal = 0;
    CHECK(tabs.get_accRole(child, &result) == S_OK && result.lVal == ROLE_SYSTEM_PAGETABLIST);
}

static void DropTarget(CWnd& parent) {
    Tabs tabs;
    Create(tabs, parent, CMFCTabCtrl::STYLE_3D, 1);
    CHECK(!tabs.m_DropTarget.Register(&tabs));   // the control has done it already
    COleDropTarget& target = tabs.m_DropTarget;
    Button button;
    button.m_nID = 100;
    button.m_strText = L"Button";
    auto* source = new COleDataSource;
    CHECK(button.PrepareDrag(*source));
    COleDataObject data;
    data.Attach((IDataObject*)source->GetInterface(&IID_IDataObject), FALSE);

    // Toolbar buttons are passed on to the control while the toolbars are customized.
    CHECK(target.OnDragEnter(&tabs, &data, 0, CPoint(5, 6)) == DROPEFFECT_NONE && Take().empty());
    ToolBar::m_bCustomizeMode = TRUE;
    CHECK(target.OnDragEnter(&tabs, &data, 0, CPoint(5, 6)) == DROPEFFECT_COPY);
    CHECK(target.OnDragOver(&tabs, &data, 0, CPoint(-7, -8)) == DROPEFFECT_MOVE);
    CHECK(target.OnDropEx(&tabs, &data, DROPEFFECT_COPY, DROPEFFECT_LINK, CPoint(1, 2)) == DROPEFFECT_COPY);
    CHECK(target.OnDropEx(&tabs, &data, DROPEFFECT_MOVE, DROPEFFECT_LINK, CPoint(1, 2)) == DROPEFFECT_NONE);
    target.OnDragLeave(&tabs);
    ToolBar::m_bCustomizeMode = FALSE;
    CHECK(Take() == "enter5 over-8 drop1 drop2 leave0 ");
}

int main() {
    setvbuf(stdout, nullptr, _IONBF, 0);
    AfxWinInit(::GetModuleHandle(nullptr), nullptr, ::GetCommandLine(), 0);
    CHECK(AfxOleInit());
    auto* frame = new Frame;
    frame->Create(nullptr, L"tabs", WS_OVERLAPPEDWINDOW, CRect(0, 0, 500, 300));
    app.m_pMainWnd = frame;
    frame->ShowWindow(SW_SHOWNOACTIVATE);
    Layout(*frame);
    Changes(*frame);
    LastActive(*frame);
    Mouse(*frame);
    Accessibility(*frame);
    DropTarget(*frame);
    puts(failures ? "Tab control checks failed" : "Tab control checks passed");
    ::TerminateProcess(::GetCurrentProcess(), failures != 0);
}
