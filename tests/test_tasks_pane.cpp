// Independent x64 client for CMFCTasksPane: pages and their history, groups,
// tasks and hosted windows, layout, scrolling, the mouse, commands and state.
#include <afxwin.h>
#include <afxext.h>
#include <afxadv.h>
#include <afxcontrolbars.h>
#include <afxtaskspane.h>

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <initializer_list>
#include <string>

namespace tasks_pane {
#define CHECK(test) do { if (!(test)) { std::printf("failed line %d: %s\n", __LINE__, #test); std::exit(1); } } while (0)

std::string events;
void Log(const char* format, int first = 0, int second = 0) {
    char text[64];
    std::snprintf(text, sizeof(text), format, first, second);
    events += text;
}
bool Took(const char* expected) {
    const bool same = events == expected;
    if (!same) std::printf("  expected %s\n  got      %s\n", expected, events.c_str());
    events.clear();
    return same;
}

template<class Action> bool Throws(Action action) {
    try {
        action();
    } catch (CException* error) {
        error->Delete();
        return true;
    }
    return false;
}

struct App : CWinAppEx {
    using CWinApp::m_pRecentFileList;
    using CWinApp::SetRegistryKey;
} app;

constexpr UINT kOpen = 102, kDisabled = 103;

struct Frame : CFrameWndEx {
    void PostNcDestroy() override {}
    void Open() { CHECK(Create(nullptr, L"Frame", WS_OVERLAPPEDWINDOW, CRect(0, 0, 700, 700))); }
    BOOL OnCmdMsg(UINT id, int code, void* extra, AFX_CMDHANDLERINFO* info) override {
        if (id < 100 || id > 199) return CFrameWndEx::OnCmdMsg(id, code, extra, info);
        if (code == CN_UPDATE_COMMAND_UI && !info) {
            auto* ui = static_cast<CCmdUI*>(extra);
            Log("ui%d.%d ", ui->m_nIndex, id);
            ui->Enable(id != kDisabled);
            if (id == kOpen) ui->SetText(L"Open file\tCtrl+O");
        }
        return TRUE;
    }
};

// Records the calls that a program can override.
struct Pane : CMFCTasksPane {
    using CMFCTasksPane::GroupCaptionHitTest;
    using CMFCTasksPane::m_arrHistoryStack;
    using CMFCTasksPane::m_iActivePage;
    using CMFCTasksPane::m_nLastAnimTime;
    using CMFCTasksPane::m_nRowHeight;
    using CMFCTasksPane::m_nVertScrollOffset;
    using CMFCTasksPane::m_nVertScrollPage;
    using CMFCTasksPane::m_nVertScrollTotal;
    using CMFCTasksPane::m_pAnimatedGroup;
    using CMFCTasksPane::m_pClickedTask;
    using CMFCTasksPane::m_pHotGroupCaption;
    using CMFCTasksPane::m_pHotTask;
    using CMFCTasksPane::m_rectScrollDn;
    using CMFCTasksPane::m_rectScrollUp;
    using CMFCTasksPane::m_rectTasks;
    using CMFCTasksPane::m_rectToolbar;
    using CMFCTasksPane::m_sizeIcon;
    using CMFCTasksPane::m_strCaption;
    using CMFCTasksPane::m_wndScrollVert;
    using CMFCTasksPane::m_wndToolBar;
    using CMFCTasksPane::ReposTasks;
    using CMFCTasksPane::TaskHitTest;

    bool logLayout = false;
    int ReposTasks(BOOL measure) override {
        if (logLayout) Log("place%d ", measure);
        return CMFCTasksPane::ReposTasks(measure);
    }
    void OnClickTask(int group, int task, UINT command, DWORD_PTR data) override {
        Log("click%d.%d ", group, task);
        Log("%d/%d ", command, static_cast<int>(data));
    }
    void OnActivateTasksPanePage() override { Log("page%d ", GetActivePage()); }
    void OnPressBackButton() override { Log("back "); CMFCTasksPane::OnPressBackButton(); }
    void OnPressForwardButton() override { Log("forward "); CMFCTasksPane::OnPressForwardButton(); }
    void OnPressHomeButton() override { Log("home "); CMFCTasksPane::OnPressHomeButton(); }
    void ShowCommandMessageString(UINT command) override { Log("message%d ", command); }
    BOOL GetMRUFileName(CRecentFileList* files, int index, CString& name) override {
        const BOOL found = CMFCTasksPane::GetMRUFileName(files, index, name);
        Log("file%d=%d ", index, found);
        return found;
    }

    // Margins that do not depend on the visual manager
    void Open(CWnd& parent, const RECT& bounds, UINT id = 50) {
        CHECK(Create(L"Tasks", &parent, bounds, TRUE, id, WS_CHILD | WS_VISIBLE | CBRS_LEFT));
        SetMargins();
    }
    void SetMargins() {
        SetVertMargin(10);
        SetHorzMargin(8);
        SetGroupVertOffset(12);
        SetGroupCaptionHeight(60);
        SetGroupCaptionVertOffset(0);
        SetTasksHorzOffset(6);
        SetTasksIconHorzOffset(5);
        SetTasksIconVertOffset(4);
        CMFCTasksPane::RecalcLayout();
    }
    CRect Caption(int group) const { return GetTaskGroup(group)->m_rect; }
    CRect Body(int group) const { return GetTaskGroup(group)->m_rectGroup; }
    CRect Place(int group, int task) const { return GetTask(group, task)->m_rect; }
    CRect Place(HWND window) {
        CRect bounds;
        ::GetWindowRect(window, bounds);
        ScreenToClient(bounds);
        return bounds;
    }
    void Mouse(UINT message, CPoint point) { SendMessage(message, message == WM_LBUTTONDOWN ? MK_LBUTTON : 0, MAKELPARAM(point.x, point.y)); }
    void Resize(int width, int height) { SetWindowPos(nullptr, 0, 0, width, height, SWP_NOMOVE | SWP_NOZORDER); }
    std::string History() const {
        std::string text;
        for (int i = 0; i < m_arrHistoryStack.GetSize(); ++i) {
            if (i == m_iActivePage) text += '*';
            text += std::to_string(m_arrHistoryStack[i]) + ' ';
        }
        return text;
    }
};

HWND MakeButton(CWnd& parent, int id) {
    return ::CreateWindowW(L"BUTTON", L"", WS_CHILD, 0, 0, 1, 1, parent, reinterpret_cast<HMENU>(static_cast<INT_PTR>(id)), nullptr, nullptr);
}
BOOL Shown(HWND window) { return (::GetWindowLongW(window, GWL_STYLE) & WS_VISIBLE) != 0; }

void CheckWithoutWindow() {
    Pane pane;
    CHECK(pane.IsGroupCollapseEnabled() && pane.IsAnimationEnabled() && !pane.IsWrapTasksEnabled() && !pane.IsNavigationToolbarEnabled());
    CHECK(pane.GetVertMargin() == -1 && pane.GetPagesCount() == 0 && pane.GetActivePage() == 0);
    CHECK(Throws([&] { pane.AddGroup(L"No page"); }) && pane.GetGroupCount() == 0);
    CHECK(Throws([&] { pane.AddPage(nullptr); }) && pane.AddPage(L"One") == 0 && pane.AddPage(L"Two") == 1);
    CHECK(pane.AddGroup(L"A") == 0 && pane.AddGroup(1, L"B", TRUE, TRUE) == 1 && pane.AddGroup(1, L"C", TRUE) == 2);
    CHECK(!pane.GetTaskGroup(1)->m_bIsBottom && pane.GetTaskGroup(1)->m_bIsSpecial && pane.GetTaskGroup(2)->m_bIsBottom);
    CHECK(pane.AddTask(0, L"Task", 3, kOpen, 77) == 0 && pane.AddSeparator(0) == 1 && pane.AddLabel(0, L"Label", -1, TRUE) == 2);
    CHECK(pane.AddTask(9, L"Lost") == -1 && pane.AddTask(-1, L"Lost") == -1);
    const auto* task = pane.GetTask(0, 0);
    CHECK(task->m_strName == L"Task" && task->m_nIcon == 3 && task->m_uiCommandID == kOpen && task->m_dwUserData == 77);
    CHECK(task->m_pGroup == pane.GetTaskGroup(0) && task->m_clrText == CLR_INVALID && task->m_bEnabled && task->m_bVisible);
    CHECK(pane.GetTask(0, 1)->m_bIsSeparator && !pane.GetTask(0, 2)->m_bIsSeparator && pane.GetTask(0, 2)->m_bIsBold);
    CHECK(!pane.GetTask(0, 3) && !pane.GetTaskGroup(3) && !pane.GetTaskGroup(-1));
    CHECK(pane.ReposTasks(TRUE) == 0 && !pane.GetScrollBarCtrl(SB_VERT));
    CHECK(Throws([&] { pane.SetCaption(L"No window"); }));

    int group = 7, index = 7;
    CHECK(pane.GetTaskLocation(kOpen, group, index) && group == 0 && index == 0);
    CHECK(!pane.GetTaskLocation(999u, group, index) && group == -1 && index == -1);
    CHECK(pane.GetTaskLocation(pane.GetTask(0, 2), group, index) && group == 0 && index == 2);
    CHECK(pane.GetGroupLocation(pane.GetTaskGroup(2), group) && group == 2);
    CHECK(pane.GetPageByGroup(2, index) && index == 1);
    events.clear();
}

void CheckPages(Frame& frame) {
    Pane pane;
    pane.Open(frame, CRect(0, 0, 250, 300));
    CHECK(pane.GetPagesCount() == 1);
    for (const wchar_t* name : {L"b", L"c", L"d"}) pane.AddPage(name);
    pane.SetPageCaption(0, L"a");
    CHECK(Throws([&] { pane.SetPageCaption(4, L"x"); }) && Throws([&] { pane.SetPageCaption(0, nullptr); }));
    events.clear();

    pane.SetActivePage(1);
    pane.SetActivePage(1);
    pane.SetActivePage(2);
    CHECK(Took("page1 page2 ") && pane.History() == "0 1 *2 ");
    pane.OnPressBackButton();
    CHECK(Took("back page1 ") && pane.IsBackButtonEnabled() && pane.IsForwardButtonEnabled());
    pane.OnPressForwardButton();
    pane.OnPressForwardButton();
    CHECK(Took("forward page2 forward ") && pane.History() == "0 1 *2 ");
    pane.SendMessage(WM_COMMAND, ID_AFXBARRES_TASKPANE_BACK);
    pane.SetActivePage(3);   // drops what was in front
    CHECK(Took("back page1 page3 ") && pane.History() == "0 1 *3 ");
    CStringList names;
    names.AddTail(L"old");
    pane.GetPreviousPages(names);
    CHECK(names.GetCount() == 2 && names.GetHead() == L"b" && names.GetTail() == L"a");
    pane.GetNextPages(names);
    CHECK(names.IsEmpty());
    pane.OnPressHomeButton();
    pane.OnPressHomeButton();
    CHECK(Took("home page0 home ") && pane.History() == "0 1 3 *0 ");
    for (int i = 0; i < 12; ++i) pane.SetActivePage(1 + i % 2);
    CHECK(pane.History() == "1 2 1 2 1 2 1 2 1 *2 ");

    // Visits of a removed page go, and neighbours that are the same page merge.
    const auto removed = [&](std::initializer_list<int> visits, int back, int page) {
        pane.RemoveAllPages();
        CHECK(pane.GetPagesCount() == 1 && pane.History() == "*0 ");
        for (const wchar_t* name : {L"b", L"c", L"d"}) pane.AddPage(name);
        for (int visit : visits) pane.SetActivePage(visit);
        while (back--) pane.OnPressBackButton();
        events.clear();
        pane.RemovePage(page);
        return pane.History();
    };
    CHECK(removed({1, 2, 1, 3}, 0, 2) == "0 1 *2 " && Took(""));
    CHECK(removed({1, 2, 1, 3}, 1, 2) == "0 *1 2 " && Took(""));
    CHECK(removed({1, 2, 1, 3}, 2, 2) == "0 1 *2 " && Took("page3 "));
    CHECK(removed({1, 2, 1, 3}, 0, 3) == "0 1 2 *1 " && Took("page1 "));
    CHECK(removed({1}, 0, 1) == "*0 " && Took("page0 "));
    CHECK(removed({2}, 0, 0) == "0 *2 " && pane.GetPagesCount() == 4);
    CHECK(Throws([&] { pane.RemovePage(9); }));

    // A page takes its groups along.
    pane.RemoveAllPages();
    pane.AddPage(L"b");
    pane.AddGroup(L"stays");
    pane.AddGroup(1, L"goes");
    pane.RemovePage(1);
    CHECK(pane.GetGroupCount() == 1 && pane.GetTaskGroup(0)->m_strName == L"stays");

    // One page gives the pane its name.
    CString text;
    pane.SetPageCaption(0, L"Only");
    pane.GetWindowText(text);
    CHECK(text == L"Only" && pane.m_strCaption == L"Only");
    pane.AddPage(L"b");
    pane.SetCaption(L"Caption");
    pane.GetWindowText(text);
    CHECK(text == L"Caption");
    pane.SetWindowText(L"Text");
    CHECK(pane.m_strCaption == L"Text");

    HMENU menu = pane.CreateMenu();
    CHECK(::GetMenuItemCount(menu) == 2 && ::GetMenuItemID(menu, 1) == ID_AFXBARRES_TASKPANE_OTHER);
    CHECK((::GetMenuState(menu, 0, MF_BYPOSITION) & MF_CHECKED) && !(::GetMenuState(menu, 1, MF_BYPOSITION) & MF_CHECKED));
    ::DestroyMenu(menu);
    events.clear();
}

void CheckLayout(Frame& frame) {
    Pane pane;
    pane.EnableAnimation(FALSE);
    pane.Open(frame, CRect(0, 0, 250, 600));
    CRect client;
    pane.GetClientRect(client);
    CHECK(pane.m_rectTasks == client);
    pane.logLayout = true;
    pane.AddGroup(L"First");
    CHECK(Took("place0 "));
    pane.AddGroup(L"Second");
    CHECK(Took("place1 place0 "));
    const HWND window = MakeButton(pane, 900), other = MakeButton(pane, 901);
    pane.AddTask(0, L"Task", -1, kOpen);
    pane.AddTask(0, L"Next", -1, kOpen);
    CHECK(pane.AddWindow(0, window, 30) == 2 && pane.AddWindow(9, window, 30) == -1);
    pane.AddTask(0, L"Last", -1, kOpen);
    pane.AddTask(1, L"Below", -1, kOpen);
    events.clear();
    pane.CMFCTasksPane::RecalcLayout(FALSE);
    CHECK(Took("place1 place0 "));
    pane.logLayout = false;

    const int row = pane.Place(0, 0).Height();
    CHECK(row > 0 && pane.Caption(0) == CRect(8, 10, client.right - 8, 70));
    CHECK(pane.Place(0, 0) == CRect(14, 74, client.right - 14, 74 + row));
    CHECK(pane.Place(0, 1).top == pane.Place(0, 0).bottom + 4);
    CHECK(pane.Place(0, 2) == CRect(14, pane.Place(0, 1).bottom + 4, client.right - 14, pane.Place(0, 1).bottom + 34));
    CHECK(pane.Place(0, 3).top == pane.Place(0, 2).bottom + 8);   // more space below a window
    CHECK(pane.Body(0) == CRect(8, 70, client.right - 8, pane.Place(0, 3).bottom + 4));
    CHECK(pane.Caption(1).top == pane.Body(0).bottom + 12);
    CHECK(pane.ReposTasks(TRUE) == pane.Body(1).bottom + 10 && pane.ReposTasks(FALSE) == pane.Body(1).bottom + 10);
    CHECK(Shown(window) && pane.Place(window) == pane.Place(0, 2));

    // Hidden tasks leave no gap.
    const CRect last = pane.Place(0, 3);
    CHECK(pane.ShowTask(0, 1, FALSE) && pane.Place(0, 1).IsRectNull() && pane.Place(0, 3).top == last.top - row - 4);
    CHECK(pane.ShowTask(0, 2, FALSE) && !Shown(window) && pane.Place(0, 2).IsRectEmpty());
    CHECK(pane.Place(0, 3).top == pane.Place(0, 0).bottom + 4);
    CHECK(pane.ShowTask(0, 1) && pane.ShowTask(0, 2) && pane.Place(0, 3) == last && !pane.ShowTask(0, 9));
    CHECK(pane.SetWindowHeight(window, 50) && pane.Place(0, 2).Height() == 50 && !pane.SetWindowHeight(1, window, 9));
    CHECK(Throws([&] { pane.SetWindowHeight(nullptr, 5); }));

    // Windows can use the width of the group, up to its border.
    pane.EnableOffsetCustomControls(FALSE);
    pane.CMFCTasksPane::RecalcLayout();
    CHECK(pane.Place(0, 2).left == 9 && pane.Place(0, 2).right == client.right - 9);
    CHECK(pane.Place(0, 2).top == pane.Place(0, 1).bottom + 4 && pane.Place(0, 3).top == pane.Place(0, 2).bottom + 5);
    pane.EnableOffsetCustomControls(TRUE);
    pane.CMFCTasksPane::RecalcLayout();

    // Collapsed groups
    const CRect second = pane.Caption(1);
    CHECK(pane.CollapseGroup(0) && pane.Body(0).Height() == 0 && pane.Place(0, 0).IsRectNull() && !Shown(window));
    CHECK(pane.Caption(1).top == pane.Caption(0).bottom + 12);
    CHECK(pane.CollapseGroup(0, FALSE) && pane.Caption(1) == second && Shown(window));
    pane.CollapseAllGroups();
    CHECK(pane.GetTaskGroup(0)->m_bIsCollapsed && pane.GetTaskGroup(1)->m_bIsCollapsed);
    pane.EnableGroupCollapse(FALSE);
    CHECK(!pane.GetTaskGroup(0)->m_bIsCollapsed && !pane.GroupCaptionHitTest(pane.Caption(0).CenterPoint()));
    pane.EnableGroupCollapse(TRUE);
    CHECK(pane.GroupCaptionHitTest(pane.Caption(0).CenterPoint()) == pane.GetTaskGroup(0));

    // A group without a name has no caption.
    CHECK(pane.SetGroupName(0, L"") && pane.Caption(0).Height() == 0 && pane.Place(0, 0).top == 14);
    CHECK(pane.SetGroupName(0, L"First") && pane.Caption(0).Height() == 60 && !pane.SetGroupName(5, L"x"));

    // The bottom group needs a task to go down.
    CHECK(pane.AddGroup(L"Bottom", TRUE) == 2 && pane.Caption(2).top == pane.Body(1).bottom + 12);
    pane.AddWindow(2, other, 20);
    CHECK(pane.Body(2).bottom == client.bottom - 10 && pane.Place(other) == pane.Place(2, 0));

    // Icons set the height of a row and the indent of the text.
    CImageList icons;
    CHECK(icons.Create(40, 48, ILC_COLOR32, 1, 1));
    CBitmap bitmap;
    CHECK(bitmap.CreateBitmap(40, 48, 1, 1, nullptr) && icons.Add(&bitmap, static_cast<CBitmap*>(nullptr)) == 0);
    pane.SetIconsList(icons.m_hImageList);
    CHECK(pane.m_sizeIcon == CSize(40, 48) && pane.Place(0, 0).Height() == 48);
    icons.DeleteImageList();   // the pane has a copy
    pane.CMFCTasksPane::RecalcLayout();
    CHECK(pane.Place(0, 0).Height() == 48);
    pane.SetIconsList(static_cast<HIMAGELIST>(nullptr));
    CHECK(pane.Place(0, 0).Height() == row);

    // Wrapping
    const wchar_t words[] = L"many words many words many words many words many words many words many words";
    CHECK(pane.SetTaskName(0, 0, words));
    pane.CMFCTasksPane::RecalcLayout();
    CHECK(pane.Place(0, 0).Height() == row);
    pane.EnableWrapLabels();
    pane.CMFCTasksPane::RecalcLayout();
    CHECK(pane.Place(0, 0).Height() == row);
    pane.EnableWrapTasks();
    pane.CMFCTasksPane::RecalcLayout();
    CHECK(pane.Place(0, 0).Height() >= 2 * row);

    // Other pages hide the windows.
    pane.AddPage(L"Two");
    pane.SetActivePage(1);
    CHECK(!Shown(window) && !Shown(other));
    pane.SetActivePage(0);
    CHECK(Shown(window) && Shown(other));

    CHECK(pane.RemoveTask(0, 2) && ::IsWindow(window) && !pane.RemoveTask(0, 9));
    pane.AddWindow(0, window, 10, TRUE);
    pane.RemoveAllTasks(0);
    CHECK(!::IsWindow(window) && pane.GetTaskCount(0) == 0);
    pane.RemoveGroup(0);
    CHECK(pane.GetGroupCount() == 2 && pane.GetTaskGroup(0)->m_strName == L"Second");
    pane.RemoveAllGroups(0);
    CHECK(pane.GetGroupCount() == 0);
    events.clear();
}

// Two panes that are plain children, with a border, in a window with scroll bars
void CheckNested(Frame& frame) {
    CWnd host;
    CHECK(host.Create(AfxRegisterWndClass(0), L"", WS_CHILD | WS_VISIBLE | WS_BORDER | WS_VSCROLL | WS_HSCROLL, CRect(30, 20, 530, 520), &frame, 60));
    Pane left, right;
    CHECK(left.CWnd::Create(nullptr, L"Left", WS_CHILD | WS_VISIBLE | WS_BORDER, CRect(5, 5, 205, 305), &host, 61));
    CHECK(right.CWnd::Create(nullptr, L"Right", WS_CHILD | WS_VISIBLE, CRect(210, 5, 410, 105), &host, 62));
    CStringList names;
    for (Pane* pane : {&left, &right}) {
        pane->SetMargins();
        pane->AddGroup(L"g");
        for (int i = 0; i < 3; ++i) pane->AddTask(0, L"Task", -1, kOpen + i, i);
        CRect client;
        pane->GetClientRect(client);
        CHECK(pane->Caption(0) == CRect(8, 10, client.right - 8, 70));
    }
    CHECK(left.m_strCaption == L"Left" && left.m_nVertScrollTotal == 0 && right.m_nVertScrollTotal > 0);
    const HWND button = MakeButton(left, 70);
    left.AddWindow(0, button, 25);
    CHECK(left.Place(button) == left.Place(0, 3));
    right.SendMessage(WM_VSCROLL, SB_LINEDOWN);
    CHECK(right.m_nVertScrollOffset == 1 && left.m_nVertScrollOffset == 0);
    left.Mouse(WM_MOUSEMOVE, left.Place(0, 1).CenterPoint());
    CHECK(left.m_pHotTask == left.GetTask(0, 1) && !right.m_pHotTask);
    left.Mouse(WM_MOUSEMOVE, CPoint(1, 1));
    CHECK(!left.m_pHotTask);
    events.clear();
}

void CheckScrolling(Frame& frame) {
    Pane pane;
    pane.Open(frame, CRect(0, 0, 250, 600));
    pane.AddGroup(L"g");
    for (int i = 0; i < 20; ++i) pane.AddTask(0, L"Task", -1, kOpen);
    const int row = pane.m_nRowHeight;
    pane.Resize(250, 12 * row + 20);
    CRect client;
    pane.GetClientRect(client);

    // Buttons above and below the tasks
    const int button = pane.m_rectScrollDn.Height();
    CHECK(button > 0 && pane.m_rectScrollUp.IsRectNull() && pane.m_rectScrollDn == CRect(0, client.bottom - button, client.right, client.bottom));
    CHECK(pane.m_rectTasks == CRect(0, 0, client.right, client.bottom - button - 1));
    CHECK(pane.m_nVertScrollTotal == pane.ReposTasks(TRUE) / row - 1 && pane.m_nVertScrollPage == (client.bottom - button - 1) / row - 1);
    const CRect caption = pane.Caption(0);
    pane.SendMessage(WM_VSCROLL, SB_LINEDOWN);
    CHECK(pane.m_nVertScrollOffset == 1 && pane.m_rectScrollUp == CRect(0, 1, client.right, 1 + button));
    CHECK(pane.m_rectTasks.top == 1 + button && pane.Caption(0).top == caption.top - row + 1 + button);
    CHECK(!pane.TaskHitTest(CPoint(20, 5)) && !pane.GroupCaptionHitTest(CPoint(20, 5)));
    const int most = pane.m_nVertScrollTotal - pane.m_nVertScrollPage + 1;
    pane.SendMessage(WM_VSCROLL, SB_PAGEDOWN);
    CHECK(pane.m_nVertScrollOffset == (std::min)(1 + pane.m_nVertScrollPage, most));
    pane.SendMessage(WM_VSCROLL, SB_BOTTOM);
    CHECK(pane.m_nVertScrollOffset == most && pane.m_rectScrollDn.IsRectNull() && !pane.m_rectScrollUp.IsRectNull());
    CHECK(pane.Body(0).bottom <= pane.m_rectTasks.bottom);
    pane.SendMessage(WM_VSCROLL, MAKEWPARAM(SB_THUMBPOSITION, 1));
    CHECK(pane.m_nVertScrollOffset == 1);
    pane.SendMessage(WM_VSCROLL, MAKEWPARAM(SB_THUMBTRACK, 2));
    CHECK(pane.m_nVertScrollOffset == 2);
    pane.SendMessage(WM_MOUSEWHEEL, MAKEWPARAM(0, -2 * WHEEL_DELTA));
    CHECK(pane.m_nVertScrollOffset == 4);
    pane.SendMessage(WM_MOUSEWHEEL, MAKEWPARAM(0, WHEEL_DELTA / 2));   // a part counts as a whole line
    CHECK(pane.m_nVertScrollOffset == 3);

    // A scroll bar
    pane.EnableScrollButtons(FALSE);
    pane.CMFCTasksPane::RecalcLayout();
    const int width = ::GetSystemMetrics(SM_CXVSCROLL);
    CHECK(pane.m_rectScrollUp.IsRectNull() && pane.m_rectScrollDn.IsRectNull() && Shown(pane.m_wndScrollVert));
    CHECK(pane.m_rectTasks == CRect(0, 0, client.right - width, client.bottom) && pane.Caption(0).right == client.right - width - 8);
    CHECK(pane.GetScrollBarCtrl(SB_VERT) == &pane.m_wndScrollVert && !pane.GetScrollBarCtrl(SB_HORZ));
    SCROLLINFO info{sizeof(info), SIF_ALL};
    CHECK(::GetScrollInfo(pane.m_wndScrollVert, SB_CTL, &info) && info.nPos == 3 && info.nMax == pane.m_nVertScrollTotal);

    // The position follows the size, and another page starts at the top.
    pane.Resize(250, 900);
    CHECK(pane.m_nVertScrollOffset == 0 && pane.m_nVertScrollTotal == 0 && !Shown(pane.m_wndScrollVert));
    pane.Resize(250, 12 * row + 20);
    pane.SendMessage(WM_VSCROLL, SB_LINEDOWN);
    pane.AddPage(L"Two");
    pane.SetActivePage(1);
    pane.SetActivePage(0);
    CHECK(pane.m_nVertScrollOffset == 0);

    // The navigation toolbar takes its place at the top.
    CHECK(pane.m_rectToolbar.IsRectNull() && !Shown(pane.m_wndToolBar));
    pane.EnableNavigationToolbar();
    pane.CMFCTasksPane::RecalcLayout();
    CHECK(pane.m_wndToolBar.GetCount() == 6 && Shown(pane.m_wndToolBar) && pane.m_rectToolbar.Width() == client.right);
    CHECK(pane.m_rectTasks.top == pane.m_rectToolbar.bottom && pane.Caption(0).top == pane.m_rectToolbar.bottom + 10);
    pane.EnableHistoryMenuButtons();
    CHECK(pane.IsHistoryMenuButtonsEnabled() && pane.m_wndToolBar.GetCount() == 6);
    events.clear();
}

void CheckMouse(Frame& frame) {
    Pane pane;
    pane.EnableAnimation(FALSE);
    pane.Open(frame, CRect(0, 0, 250, 500));
    pane.AddGroup(L"First");
    pane.AddGroup(L"Second");
    pane.AddTask(0, L"Task", -1, kOpen, 5);
    pane.AddTask(0, L"Next", -1, kDisabled, 6);
    pane.AddLabel(0, L"Label");
    pane.AddSeparator(0);
    pane.CMFCTasksPane::RecalcLayout();
    pane.UpdateWindow();
    const CPoint task = pane.Place(0, 0).CenterPoint(), next = pane.Place(0, 1).CenterPoint();
    const CPoint label = pane.Place(0, 2).CenterPoint(), line = pane.Place(0, 3).CenterPoint();
    const CPoint first = pane.Caption(0).CenterPoint(), second = pane.Caption(1).CenterPoint(), empty(2, 2);
    CHECK(pane.TaskHitTest(task) == pane.GetTask(0, 0) && !pane.TaskHitTest(label) && !pane.TaskHitTest(line) && !pane.TaskHitTest(first));
    events.clear();
    const auto press = [&](CPoint from, CPoint to) {
        pane.Mouse(WM_MOUSEMOVE, empty);
        pane.Mouse(WM_MOUSEMOVE, from);
        pane.Mouse(WM_LBUTTONDOWN, from);
        if (from != to) pane.Mouse(WM_MOUSEMOVE, to);
        pane.Mouse(WM_LBUTTONUP, to);
    };

    pane.Mouse(WM_MOUSEMOVE, task);
    CHECK(Took("message102 ") && pane.m_pHotTask == pane.GetTask(0, 0) && ::GetCapture() == pane);
    pane.Mouse(WM_MOUSEMOVE, task);
    CHECK(Took(""));
    pane.Mouse(WM_MOUSEMOVE, next);
    CHECK(Took("message103 ") && pane.m_pHotTask == pane.GetTask(0, 1));
    pane.Mouse(WM_MOUSEMOVE, first);   // only the empty space between them ends the highlight
    CHECK(pane.m_pHotTask && !pane.m_pHotGroupCaption);
    pane.Mouse(WM_MOUSEMOVE, label);
    CHECK(!pane.m_pHotTask && ::GetCapture() != pane);
    pane.Mouse(WM_MOUSEMOVE, first);
    CHECK(pane.m_pHotGroupCaption == pane.GetTaskGroup(0));
    pane.Mouse(WM_MOUSEMOVE, second);
    CHECK(pane.m_pHotGroupCaption == pane.GetTaskGroup(1));
    pane.Mouse(WM_MOUSEMOVE, empty);
    CHECK(!pane.m_pHotGroupCaption && Took(""));

    press(task, task);
    CHECK(Took("message102 click0.0 102/5 ") && !pane.m_pHotTask && !pane.m_pClickedTask);
    press(task, next);
    CHECK(Took("message102 message103 "));
    press(task, empty);
    CHECK(Took("message102 "));
    press(label, label);
    CHECK(Took(""));
    pane.GetTask(0, 0)->m_bEnabled = FALSE;
    press(task, task);
    CHECK(Took("") && !pane.m_pHotTask);
    pane.GetTask(0, 0)->m_bEnabled = TRUE;

    press(first, first);
    CHECK(pane.GetTaskGroup(0)->m_bIsCollapsed);
    press(first, first);
    CHECK(!pane.GetTaskGroup(0)->m_bIsCollapsed);
    press(first, second);
    CHECK(!pane.GetTaskGroup(0)->m_bIsCollapsed && !pane.GetTaskGroup(1)->m_bIsCollapsed);
    pane.Mouse(WM_MOUSEMOVE, empty);
    pane.Mouse(WM_MOUSEMOVE, task);
    pane.Mouse(WM_LBUTTONDOWN, task);
    pane.SendMessage(WM_CANCELMODE);
    CHECK(!pane.m_pHotTask && !pane.m_pClickedTask && ::GetCapture() != pane);
    events.clear();

    // Animation: a row of the group for each period of the timer
    pane.EnableAnimation(TRUE);
    auto* group = pane.GetTaskGroup(0);
    const auto step = [&](int milliseconds) {
        pane.m_nLastAnimTime = clock() - milliseconds;
        pane.SendMessage(WM_TIMER, AFX_TIMER_ID_TASK_ANIMATION);
    };
    const CRect full = pane.Body(0);
    press(first, first);
    CHECK(pane.m_pAnimatedGroup == group && group->m_bIsCollapsed && pane.Body(0) == full);
    step(30);
    CHECK(pane.m_pAnimatedGroup == group && pane.Body(0).Height() < full.Height() && pane.Body(0).Height() > 0);
    CHECK(pane.Caption(1).top == pane.Body(0).bottom + 12);
    step(5000);
    CHECK(!pane.m_pAnimatedGroup && pane.Body(0).Height() == 0);
    press(first, first);
    CHECK(pane.m_pAnimatedGroup == group && pane.Body(0).Height() == 0);
    step(5000);
    CHECK(!pane.m_pAnimatedGroup && pane.Body(0) == full);
    events.clear();
}

void CheckCommands(Frame& frame) {
    Pane pane;
    pane.Open(frame, CRect(0, 0, 250, 500));
    pane.AddPage(L"Two");
    pane.AddGroup(L"First");
    pane.AddGroup(1, L"Hidden page");
    pane.AddTask(0, L"Open", -1, kOpen);
    pane.AddTask(0, L"Off", -1, kDisabled);
    pane.AddLabel(0, L"Label");
    pane.AddTask(1, L"Open", -1, kOpen);
    events.clear();
    pane.OnUpdateCmdUI(&frame, FALSE);
    CHECK(Took("ui0.102 ui0.103 ui1.102 "));
    CHECK(pane.GetTask(0, 0)->m_strName == L"Open file" && pane.GetTask(1, 0)->m_strName == L"Open file");
    CHECK(pane.GetTask(0, 0)->m_bEnabled && !pane.GetTask(0, 1)->m_bEnabled && pane.GetTask(0, 2)->m_bEnabled);
    CHECK(pane.SetTaskTextColor(0, 0, RGB(1, 2, 3), RGB(4, 5, 6)) && pane.GetTask(0, 0)->m_clrTextHot == RGB(4, 5, 6));
    CHECK(pane.SetGroupTextColor(0, RGB(7, 8, 9)) && pane.GetTaskGroup(0)->m_clrTextHot == CLR_INVALID);
    CHECK(pane.ShowTaskByCmdId(kDisabled, FALSE) && !pane.GetTask(0, 1)->m_bVisible && !pane.ShowTaskByCmdId(999));

    // Recent files
    CRecentFileList files(0, L"Files", L"File%d", 4);
    files.m_arrNames[0] = L"C:\\folder\\one.txt";
    files.m_arrNames[2] = L"C:\\folder\\two.txt";
    auto* const before = app.m_pRecentFileList;
    app.m_pRecentFileList = &files;
    CHECK(pane.AddMRUFilesList(0) == 4 && Took("file0=1 file1=0 file2=1 file3=0 "));
    CHECK(pane.GetTask(0, 4)->m_uiCommandID == ID_FILE_MRU_FILE1 + 2);
    pane.AddTask(0, L"After", -1, kOpen);
    CHECK(pane.AddMRUFilesList(0, 1) == 4 && Took("file0=1 "));   // in the same place
    CHECK(pane.GetTask(0, 3)->m_uiCommandID == ID_FILE_MRU_FILE1 && pane.GetTask(0, 4)->m_strName == L"After");
    CHECK(pane.AddMRUFilesList(9) == -1);
    CString name;
    CHECK(Throws([&] { pane.GetMRUFileName(nullptr, 0, name); }));
    CHECK(Throws([&] { pane.GetMRUFileName(&files, 4, name); }));
    app.m_pRecentFileList = nullptr;
    CHECK(pane.AddMRUFilesList(0) == 3);
    app.m_pRecentFileList = before;

    // The groups go with the window, the pages stay.
    pane.DestroyWindow();
    CHECK(pane.GetGroupCount() == 0 && pane.GetPagesCount() == 2);
    events.clear();
}

void CheckState(Frame& frame) {
    Pane saved, same, more;
    int id = 80;
    for (Pane* pane : {&saved, &same, &more}) {
        pane->Open(frame, CRect(0, 0, 200, 200), id++);
        pane->AddPage(L"page");
    }
    more.AddPage(L"third");
    saved.SetPageCaption(1, L"Renamed");
    saved.SetCaption(L"Saved");
    saved.SetActivePage(1);
    CMemFile file;
    {
        CArchive archive(&file, CArchive::store);
        saved.Serialize(archive);
    }
    for (Pane* pane : {&same, &more}) {
        events.clear();
        file.SeekToBegin();
        CArchive archive(&file, CArchive::load);
        pane->Serialize(archive);
        CString text;
        pane->GetWindowText(text);
        CHECK(Took("page1 ") && pane->GetActivePage() == 1 && text == L"Saved");
        // Names are for a pane with as many pages.
        HMENU menu = pane->CreateMenu();
        ::GetMenuStringW(menu, 1, text.GetBuffer(50), 50, MF_BYPOSITION);
        text.ReleaseBuffer();
        ::DestroyMenu(menu);
        CHECK(text == (pane == &same ? L"Renamed" : L"page"));
    }
    CHECK(!same.LoadState(L"Software\\OpenMFC tasks pane test\\none\\"));
    events.clear();
}
}

int main() {
    using namespace tasks_pane;
    std::setvbuf(stdout, nullptr, _IONBF, 0);
    CHECK(AfxWinInit(::GetModuleHandle(nullptr), nullptr, ::GetCommandLine(), 0) && AfxOleInit());
    app.SetRegistryKey(L"OpenMFC tasks pane tests");
    CheckWithoutWindow();
    {
        Frame frame;
        app.m_pMainWnd = &frame;
        frame.Open();
        frame.ShowWindow(SW_SHOWNA);
        CheckPages(frame);
        CheckLayout(frame);
        CheckNested(frame);
        CheckScrolling(frame);
        CheckMouse(frame);
        CheckCommands(frame);
        CheckState(frame);
    }
    CMFCVisualManager::DestroyInstance();
    std::puts("Tasks pane tests passed");
    std::fflush(stdout);
    ::TerminateProcess(::GetCurrentProcess(), 0);
}
