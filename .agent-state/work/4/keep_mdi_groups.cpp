// The MDI client area of CMDIFrameWndEx: document tabs, tab groups beside and
// below each other, moving tabs with commands and with the mouse, resizing with
// the splitter, closing, switching the modes and the saved state. Runs against
// either library.
#include <afxwin.h>
#include <afxext.h>
#include <afxcontrolbars.h>

#include <cstdio>
#include <cstdlib>
#include <string>

namespace {
#define CHECK(test) do { if (!(test)) { std::printf("failed line %d: %s\n", __LINE__, #test); ::TerminateProcess(::GetCurrentProcess(), 1); } } while (0)

LONG CALLBACK ReportCrash(EXCEPTION_POINTERS* info) {
    if (info->ExceptionRecord->ExceptionCode == EXCEPTION_ACCESS_VIOLATION) std::printf("CRASH\n");
    return EXCEPTION_CONTINUE_SEARCH;
}

const wchar_t profile[] = L"Software\\MdiGroupsTest";

class App : public CWinAppEx {
public:
    App() : CWinAppEx(FALSE) {}
} app;

class Document : public CMDIChildWndEx {
public:
    bool Open(CMDIFrameWnd& frame, const wchar_t* title) {
        name = title;
        return Create(nullptr, title, WS_CHILD | WS_VISIBLE | WS_OVERLAPPEDWINDOW, CRect(20, 30, 260, 210), &frame) != FALSE;
    }
    const wchar_t* GetDocumentName(CObject** object) override {
        if (object) *object = nullptr;
        return name;
    }
    CString name;
};

class Frame : public CMDIFrameWndEx {
public:
    BOOL PreCreateWindow(CREATESTRUCT& create) override { return CMDIFrameWnd::PreCreateWindow(create); }
    void PostNcDestroy() override {}

    void Open() {
        app.m_pMainWnd = this;
        CHECK(windows.CreatePopupMenu() && windows.AppendMenuW(MF_STRING, 1, L"Tile"));
        CHECK(bar.CreateMenu() && bar.AppendMenuW(MF_POPUP, reinterpret_cast<UINT_PTR>(windows.GetSafeHmenu()), L"Window"));
        CHECK(CreateEx(0, AfxRegisterWndClass(0), L"Groups", WS_OVERLAPPEDWINDOW, 0, 0, 900, 700, nullptr, bar.GetSafeHmenu()));
        windows.Detach();
        bar.Detach();
        ShowWindow(SW_SHOW);
    }
    // The client area is only found with its window in both libraries.
    CMDIClientAreaWnd& Area() {
        auto* area = static_cast<CMDIClientAreaWnd*>(CWnd::FromHandlePermanent(m_hWndMDIClient));
        CHECK(area);
        return *area;
    }
    Document* OpenDocument(const wchar_t* title) {
        auto* document = new Document;
        CHECK(document->Open(*this, title));
        Pump();
        return document;
    }
    // An application updates the tabs with the titles of its documents.
    void Pump() {
        Area().UpdateTabs();
        MSG message;
        for (int i = 0; i < 500 && ::PeekMessageW(&message, nullptr, 0, 0, PM_REMOVE); ++i) {
            ::TranslateMessage(&message);
            ::DispatchMessageW(&message);
        }
    }
    CMFCTabCtrl* Group(int index) {
        const CObList& groups = Area().GetMDITabGroups();
        const POSITION position = groups.FindIndex(index);
        return position ? static_cast<CMFCTabCtrl*>(const_cast<CObject*>(groups.GetAt(position))) : nullptr;
    }
    int Groups() { return static_cast<int>(Area().GetMDITabGroups().GetCount()); }

    // The titles in all groups, with the visible document of a group in capitals.
    std::wstring Layout() {
        std::wstring all;
        for (int g = 0; g < Groups(); ++g) {
            if (g) all += L'|';
            CMFCTabCtrl* tabs = Group(g);
            for (int i = 0; i < tabs->GetTabsNum(); ++i) {
                CString label;
                tabs->GetTabLabel(i, label);
                all += i == tabs->GetActiveTab() ? label.MakeUpper().GetString() : label.MakeLower().GetString();
            }
        }
        return all;
    }
    CString Active() {
        CString title;
        if (auto* document = MDIGetActive()) document->GetWindowText(title);
        return title;
    }
    CMDIChildWndEx* CreateDocumentWindow(const wchar_t* title, CObject*) override {
        ++created;
        return OpenDocument(title);
    }
    BOOL OnShowMDITabContextMenu(CPoint, DWORD items, BOOL drop) override {
        ++menus;
        menuItems = items;
        dropped = drop;
        return keepDropped;
    }
    void Close() {
        while (auto* document = MDIGetActive()) document->DestroyWindow();
        CHECK(DestroyWindow());
        app.m_pMainWnd = nullptr;
    }
    CMenu bar, windows;
    int created = 0;
    int menus = 0;
    DWORD menuItems = 0;
    BOOL dropped = FALSE;
    BOOL keepDropped = TRUE;
};

CRect Bounds(const CWnd& window) {
    CRect bounds;
    window.GetWindowRect(bounds);
    return bounds;
}

bool Close(int one, int other) { return std::abs(one - other) <= 12; }

// The visible document of a group lies in it, below the tabs.
bool Fits(Frame& frame, int group) {
    CMFCTabCtrl* tabs = frame.Group(group);
    CWnd* page = tabs->GetTabWnd(tabs->GetActiveTab());
    const CRect outer = Bounds(*tabs), inner = Bounds(*page);
    CRect both;
    both.UnionRect(outer, inner);
    return page->IsWindowVisible() && ::EqualRect(both, outer) && Close(inner.Width(), outer.Width()) &&
        inner.Height() > outer.Height() / 2 && inner.Height() < outer.Height();
}

CPoint TabCenter(CMFCTabCtrl& tabs, int index) {
    CRect tab;
    CHECK(tabs.GetTabRect(index, tab));
    return tab.CenterPoint();
}

// The cursor goes along, because the message alone does not tell where it is.
void Mouse(CMFCTabCtrl& tabs, UINT message, CPoint point, WPARAM keys) {
    CPoint screen = point;
    tabs.ClientToScreen(&screen);
    ::SetCursorPos(screen.x, screen.y);
    tabs.SendMessage(message, keys, MAKELPARAM(point.x, point.y));
}

void Drag(Frame& frame, CMFCTabCtrl& tabs, int index, CPoint screen) {
    Mouse(tabs, WM_LBUTTONDOWN, TabCenter(tabs, index), MK_LBUTTON);
    tabs.ScreenToClient(&screen);
    Mouse(tabs, WM_MOUSEMOVE, screen, MK_LBUTTON);
    Mouse(tabs, WM_LBUTTONUP, screen, 0);
    frame.Pump();
}

CMDITabInfo Settings() {
    CMDITabInfo settings;
    settings.m_tabLocation = CMFCTabCtrl::LOCATION_TOP;
    return settings;
}

void TestPlainTabs() {
    Frame frame;
    frame.Open();
    frame.EnableMDITabs(TRUE, FALSE, CMFCTabCtrl::LOCATION_TOP);
    CMDIClientAreaWnd& area = frame.Area();
    CMFCTabCtrl& tabs = area.GetMDITabs();
    CHECK(area.DoesMDITabExist() && !area.IsMDITabbedGroup() && tabs.GetTabsNum() == 0);
    auto* a = frame.OpenDocument(L"a");
    frame.OpenDocument(L"b");
    auto* c = frame.OpenDocument(L"c");
    frame.Pump();
    CHECK(tabs.GetTabsNum() == 3 && tabs.IsWindowVisible() && tabs.GetTabWnd(tabs.GetActiveTab()) == c);
    CHECK(area.GetMDITabsContextMenuAllowedItems() == 0 && !area.IsMemberOfMDITabGroup(&tabs));

    frame.MDIActivate(a);
    frame.Pump();
    CHECK(tabs.GetTabWnd(tabs.GetActiveTab()) == a);
    const int last = tabs.GetTabFromHwnd(c->m_hWnd);
    Mouse(tabs, WM_LBUTTONDOWN, TabCenter(tabs, last), MK_LBUTTON);
    Mouse(tabs, WM_LBUTTONUP, TabCenter(tabs, last), 0);
    frame.Pump();
    CHECK(frame.MDIGetActive() == c);

    c->SetWindowText(L"renamed");
    frame.Pump();
    CString label;
    CHECK(tabs.GetTabLabel(tabs.GetTabFromHwnd(c->m_hWnd), label) && label == L"renamed");
    c->SendMessage(WM_CLOSE);
    frame.Pump();
    CHECK(tabs.GetTabsNum() == 2);

    frame.EnableMDITabs(FALSE);
    frame.Pump();
    CHECK(!area.DoesMDITabExist() && !tabs.IsWindowVisible());
    frame.Close();
}

void TestCommands(bool besides) {
    Frame frame;
    frame.Open();
    frame.EnableMDITabbedGroups(TRUE, Settings());
    CMDIClientAreaWnd& area = frame.Area();
    Document* documents[4];
    const wchar_t* titles[] = {L"a", L"b", L"c", L"d"};
    for (int i = 0; i < 4; ++i) documents[i] = frame.OpenDocument(titles[i]);
    frame.Pump();
    CHECK(area.IsMDITabbedGroup() && frame.Layout() == L"abcD" && Fits(frame, 0));
    CHECK(!(documents[0]->GetStyle() & WS_CAPTION));
    CHECK(area.GetMDITabsContextMenuAllowedItems() == (AFX_MDI_CREATE_HORZ_GROUP | AFX_MDI_CREATE_VERT_GROUP));

    area.MDITabNewGroup(besides);
    frame.Pump();
    CHECK(frame.Layout() == L"abC|D" && frame.Active() == L"d" && Fits(frame, 0) && Fits(frame, 1));
    CHECK(area.GetMDITabsContextMenuAllowedItems() == AFX_MDI_CAN_MOVE_PREV);
    const CRect first = Bounds(*frame.Group(0)), second = Bounds(*frame.Group(1));
    CHECK(besides ? Close(first.Width(), second.Width()) && first.right == second.left && first.top == second.top
                  : Close(first.Height(), second.Height()) && first.bottom == second.top && first.left == second.left);

    // The groups stay in one direction.
    frame.MDIActivate(documents[1]);
    area.MDITabNewGroup(!besides);
    frame.Pump();
    CHECK(frame.Layout() == L"aC|B|D");
    const CRect middle = Bounds(*frame.Group(1));
    CHECK(besides ? middle.top == second.top : middle.left == second.left);
    CHECK(area.GetMDITabsContextMenuAllowedItems() & AFX_MDI_CAN_MOVE_NEXT);
    CHECK(area.GetMDITabsContextMenuAllowedItems() & AFX_MDI_CAN_MOVE_PREV);

    // The last tab leaves its group, whose space goes to the group before it.
    const CRect before = Bounds(*frame.Group(0));
    area.MDITabMoveToNextGroup(TRUE);
    frame.Pump();
    CHECK(frame.Layout() == L"aC|dB" && frame.Active() == L"b");
    CHECK(besides ? Bounds(*frame.Group(0)).Width() > before.Width() : Bounds(*frame.Group(0)).Height() > before.Height());
    area.MDITabMoveToNextGroup(FALSE);
    frame.Pump();
    CHECK(frame.Layout() == L"acB|D" && area.IsMemberOfMDITabGroup(frame.Group(0)));
    int index = -1;
    CHECK(area.FindTabWndByChild(documents[1]->m_hWnd, index) == frame.Group(0) && index == 2);

    // Closing the last document of a group removes the group, too.
    documents[3]->SendMessage(WM_CLOSE);
    frame.Pump();
    CHECK(frame.Groups() == 1 && frame.Group(0)->GetTabsNum() == 3 && Fits(frame, 0));

    // Without the groups the documents get their captions and places back.
    frame.EnableMDITabbedGroups(FALSE, Settings());
    frame.Pump();
    CHECK(!area.IsMDITabbedGroup() && (documents[0]->GetStyle() & WS_CAPTION) == WS_CAPTION);
    CHECK(Bounds(*documents[0]).Size() == CSize(240, 180));
    frame.Close();
}

void TestMouse() {
    Frame frame;
    frame.Open();
    frame.EnableMDITabbedGroups(TRUE, Settings());
    for (const wchar_t* title : {L"a", L"b", L"c", L"d"}) frame.OpenDocument(title);
    frame.Pump();

    // Near the right edge a tab gets a new group.
    CRect group = Bounds(*frame.Group(0));
    Drag(frame, *frame.Group(0), 3, CPoint(group.right - 20, group.CenterPoint().y));
    CHECK(frame.Layout() == L"abC|D" && frame.menus == 0);
    CHECK(Bounds(*frame.Group(0)).right == Bounds(*frame.Group(1)).left);

    // Over the tabs of another group it moves there.
    CMFCTabCtrl* other = frame.Group(1);
    CPoint target = TabCenter(*other, 0);
    other->ClientToScreen(&target);
    Drag(frame, *frame.Group(0), 0, target);
    CHECK(frame.Layout() == L"bC|dA" && frame.menus == 0 && frame.Active() == L"a");

    // Elsewhere the frame shows its menu. Without one the tab moves.
    Drag(frame, *frame.Group(0), 0, Bounds(*frame.Group(1)).CenterPoint());
    CHECK(frame.menus == 1 && frame.dropped && frame.Layout() == L"Bc|dA" && frame.Active() == L"b");
    CHECK(frame.menuItems == (AFX_MDI_CREATE_VERT_GROUP | AFX_MDI_CAN_MOVE_NEXT));
    frame.keepDropped = FALSE;
    Drag(frame, *frame.Group(0), 0, Bounds(*frame.Group(1)).CenterPoint());
    CHECK(frame.menus == 2 && frame.Layout() == L"C|daB");

    // Outside of the frame nothing happens.
    Drag(frame, *frame.Group(1), 1, Bounds(frame).BottomRight() + CSize(50, 50));
    CHECK(frame.menus == 2 && frame.Layout() == L"C|dAb");

    // Dragging ends with the capture.
    CMFCTabCtrl* tabs = frame.Group(1);
    CPoint edge = Bounds(*tabs).BottomRight() - CSize(20, 100);
    tabs->ScreenToClient(&edge);
    Mouse(*tabs, WM_LBUTTONDOWN, TabCenter(*tabs, 1), MK_LBUTTON);
    Mouse(*tabs, WM_MOUSEMOVE, edge, MK_LBUTTON);
    tabs->SendMessage(WM_CANCELMODE);
    Mouse(*tabs, WM_LBUTTONUP, edge, 0);
    frame.Pump();
    CHECK(frame.Groups() == 2 && frame.menus == 2);
    frame.Close();
}

void TestSplitter() {
    Frame frame;
    frame.Open();
    frame.EnableMDITabbedGroups(TRUE, Settings());
    for (const wchar_t* title : {L"a", L"b"}) frame.OpenDocument(title);
    frame.Area().MDITabNewGroup(TRUE);
    frame.Pump();
    CMFCTabCtrl* first = frame.Group(0);
    CMFCTabCtrl* second = frame.Group(1);
    CHECK(first->GetResizeMode() == CMFCTabCtrl::RESIZE_VERT && second->GetResizeMode() == CMFCTabCtrl::RESIZE_NO);

    CRect limits;
    CHECK(frame.Area().SendMessage(AFX_WM_GETDRAGBOUNDS, reinterpret_cast<WPARAM>(first), reinterpret_cast<LPARAM>(&limits)));
    const CRect left = Bounds(*first), right = Bounds(*second);
    CHECK(limits.left > left.left && limits.right < right.right);
    CRect wanted = left;
    wanted.right -= 100;
    frame.Area().SendMessage(AFX_WM_ON_DRAGCOMPLETE, reinterpret_cast<WPARAM>(first), reinterpret_cast<LPARAM>(&wanted));
    frame.Pump();
    CHECK(Close(Bounds(*first).Width(), left.Width() - 100) && Close(Bounds(*second).left, Bounds(*first).right));
    CHECK(Close(Bounds(*second).right, right.right) && Fits(frame, 0) && Fits(frame, 1));

    // The groups keep their shares in a frame of another size.
    const double share = double(Bounds(*first).Width()) / (Bounds(*first).Width() + Bounds(*second).Width());
    frame.SetWindowPos(nullptr, 0, 0, 700, 600, SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE);
    frame.Pump();
    const double after = double(Bounds(*first).Width()) / (Bounds(*first).Width() + Bounds(*second).Width());
    CHECK(share - after < 0.03 && after - share < 0.03 && Fits(frame, 0) && Fits(frame, 1));
    frame.Close();
}

void TestOrderOfDocuments() {
    Frame frame;
    frame.Open();
    frame.EnableMDITabbedGroups(TRUE, Settings());
    auto* a = frame.OpenDocument(L"a");
    for (const wchar_t* title : {L"b", L"c", L"d"}) frame.OpenDocument(title);
    frame.Area().MDITabNewGroup(FALSE);
    frame.Pump();
    frame.MDIActivate(a);
    std::wstring order;
    for (int i = 0; i < 5; ++i) {
        order += frame.Active();
        frame.MDINext();
        frame.Pump();
    }
    CHECK(order == L"abcda");

    // A click besides the tabs of a group returns to its document.
    frame.MDIActivate(a);
    frame.Pump();
    CMFCTabCtrl* tabs = frame.Group(1);
    CHECK(frame.Active() == L"a" && tabs->GetTabsNum() == 1);
    CRect tab;
    tabs->GetTabRect(0, tab);
    const CPoint besides(tab.right + 60, tab.CenterPoint().y);
    Mouse(*tabs, WM_LBUTTONDOWN, besides, MK_LBUTTON);
    Mouse(*tabs, WM_LBUTTONUP, besides, 0);
    frame.Pump();
    CHECK(frame.Active() == L"d");
    frame.Close();
}

void TestState() {
    std::wstring saved;
    {
        Frame frame;
        frame.Open();
        frame.EnableMDITabbedGroups(TRUE, Settings());
        Document* documents[5];
        const wchar_t* titles[] = {L"a", L"b", L"c", L"d", L"e"};
        for (int i = 0; i < 5; ++i) documents[i] = frame.OpenDocument(titles[i]);
        frame.Area().MDITabNewGroup(TRUE);
        frame.MDIActivate(documents[1]);
        frame.Area().MDITabNewGroup(TRUE);
        frame.Pump();
        CHECK(frame.Groups() == 3);
        saved = frame.Layout();
        CHECK(frame.Area().SaveState(profile, 0));
        frame.Close();
    }
    {
        Frame frame;
        frame.Open();
        frame.EnableMDITabs(TRUE, FALSE, CMFCTabCtrl::LOCATION_TOP);
        frame.OpenDocument(L"old");
        CHECK(frame.Area().LoadState(profile, 0));
        frame.Pump();
        CHECK(frame.created == 5 && frame.Area().IsMDITabbedGroup() && !frame.Area().DoesMDITabExist());
        CHECK(frame.Layout() == saved);
        for (int i = 0; i < 3; ++i) CHECK(Fits(frame, i));
        CHECK(!frame.Area().LoadState(L"Software\\MdiGroupsTest\\Missing", 0));
        frame.Close();
    }
}
}  // namespace

int main() {
    std::setvbuf(stdout, nullptr, _IONBF, 0);
    ::AddVectoredExceptionHandler(1, ReportCrash);
    CHECK(AfxOleInit());
    CHECK(AfxWinInit(::GetModuleHandleW(nullptr), nullptr, ::GetCommandLineW(), SW_SHOW));
    ::RegDeleteTreeW(HKEY_CURRENT_USER, profile);
    TestPlainTabs();
    TestCommands(true);
    TestCommands(false);
    TestMouse();
    TestSplitter();
    TestOrderOfDocuments();
    TestState();
    ::RegDeleteTreeW(HKEY_CURRENT_USER, profile);
    std::printf("mdi groups passed\n");
    ::TerminateProcess(::GetCurrentProcess(), 0);
}
