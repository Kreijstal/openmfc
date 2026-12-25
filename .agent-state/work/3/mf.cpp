#include <cstdio>
#include <afxwin.h>
static LONG CALLBACK Trace(EXCEPTION_POINTERS* x) { if (x->ExceptionRecord->ExceptionCode != EXCEPTION_ACCESS_VIOLATION && x->ExceptionRecord->ExceptionCode != EXCEPTION_SINGLE_STEP) return 0; int st = x->ExceptionRecord->ExceptionCode == EXCEPTION_SINGLE_STEP; void* s[40]; int n = RtlCaptureStackBackTrace(0, 40, s, nullptr); BYTE* b = (BYTE*)GetModuleHandleW(L"openmfc.dll"); if (!b) b = (BYTE*)GetModuleHandleW(L"mfc140u.dll"); printf("at"); printf(" %llx", (ULONGLONG)((BYTE*)x->ExceptionRecord->ExceptionAddress - b)); for (int i = 0; i < n; ++i) if ((BYTE*)s[i] > b && (BYTE*)s[i] < b + 0x2000000) printf(" %llx", (ULONGLONG)((BYTE*)s[i] - b)); puts(""); if (st) { x->ContextRecord->Dr6 = 0; return EXCEPTION_CONTINUE_EXECUTION; } return 0; }
static void* tr = AddVectoredExceptionHandler(1, Trace);
#define TR (std::printf("%d heap %d\n",__LINE__,HeapValidate(GetProcessHeap(),0,nullptr)),std::fflush(stdout))
// SDK-level tests for MDI documents, their client area and floating pane frames.
// Handlers are mapped the way an application maps them: the derived class
// forwards the message to the imported base implementation.
#define _AFX_NOFORCE_LIBS
#define _ATL_NO_DEFAULT_LIBS
#include <afxwin.h>
#include <afxext.h>
#include <afxole.h>
#include <afxcontrolbars.h>
#include <cstdio>

namespace {
CWinAppEx app;
int failures = 0;
#define CHECK(test) do { if (!(test)) { ++failures; std::printf("FAIL line %d: %s\n", __LINE__, #test); } } while (0)

constexpr DWORD documentStyle = WS_CHILD | WS_VISIBLE | WS_OVERLAPPEDWINDOW;
enum TabMode { NoTabs, Tabs, Groups };

void PumpMessages() {
    MSG message;
    while (::PeekMessageW(&message, nullptr, 0, 0, PM_REMOVE)) {
        ::TranslateMessage(&message);
        ::DispatchMessageW(&message);
    }
}

CRect WindowBounds(HWND window) {
    CRect rect;
    ::GetWindowRect(window, &rect);
    return rect;
}

CRect ClientBounds(HWND window) {
    CRect rect;
    ::GetClientRect(window, &rect);
    ::MapWindowPoints(window, HWND_DESKTOP, reinterpret_cast<POINT*>(&rect), 2);
    return rect;
}

CRect BoundsInParent(CWnd& window) {
    CRect rect = WindowBounds(window);
    ::MapWindowPoints(HWND_DESKTOP, ::GetParent(window), reinterpret_cast<POINT*>(&rect), 2);
    return rect;
}

}

// Dynamic creation needs external linkage.
struct VisualManager final : CMFCVisualManager {
    DECLARE_DYNCREATE(VisualManager)
public:
    static BOOL ownerDraw, erases;
    static int eraseCalls, frameBorders, toolbarBorders;
    static CWnd* shaped;
    static CSize shape;
    static CRect border, borderSize;

    BOOL IsOwnerDrawCaption() override { return ownerDraw; }
    BOOL OnSetWindowRegion(CWnd* window, CSize size) override {
        shaped = window;
        shape = size;
        return TRUE;
    }
    BOOL OnNcPaint(CWnd*, const CObList&, CRect) override { return TRUE; }
    BOOL OnEraseMDIClientArea(CDC* dc, CRect rect) override {
        CHECK(dc && dc->GetSafeHdc() && !rect.IsRectEmpty());
        ++eraseCalls;
        return erases;
    }
    void OnDrawMiniFrameBorder(CDC*, CPaneFrameWnd*, CRect rect, CRect size) override {
        ++frameBorders;
        border = rect;
        borderSize = size;
    }
    void OnDrawFloatingToolbarBorder(CDC*, CMFCBaseToolBar*, CRect rect, CRect size) override {
        ++toolbarBorders;
        border = rect;
        borderSize = size;
    }
};
IMPLEMENT_DYNCREATE(VisualManager, CMFCVisualManager)
BOOL VisualManager::ownerDraw = FALSE, VisualManager::erases = FALSE;
int VisualManager::eraseCalls = 0, VisualManager::frameBorders = 0, VisualManager::toolbarBorders = 0;
CWnd* VisualManager::shaped = nullptr;
CSize VisualManager::shape;
CRect VisualManager::border, VisualManager::borderSize;

namespace {

// The library keeps lists of live objects, so windows go before their objects do.
void Close(CWnd& window) {
    if (window.GetSafeHwnd()) window.DestroyWindow();
}

void UseVisualManager(CRuntimeClass* type) {
    CMFCVisualManager::SetDefaultManager(type);
    TR; CHECK(CMFCVisualManager::GetInstance());
}

struct Area final : CMDIClientAreaWnd {
    BOOL erased = FALSE;
    void PostNcDestroy() override {}
    BOOL OnEraseBkgnd(CDC* dc) { return erased = CMDIClientAreaWnd::OnEraseBkgnd(dc); }
    HMENU OnMDIRefreshMenu() { return CMDIClientAreaWnd::OnMDIRefreshMenu(); }
    DECLARE_MESSAGE_MAP()
};
BEGIN_MESSAGE_MAP(Area, CMDIClientAreaWnd)
END_MESSAGE_MAP()

struct Frame final : CMDIFrameWndEx {
    CMenu bar, windows;
    Area* area;                 // replaces the frame's own client window
    int closes = 0, erases = 0, titles = 0, moves = 0, miniCloses = 0;
    BOOL eraseResult = FALSE, allowMiniClose = TRUE;
    HMENU menuQuery = nullptr;

    explicit Frame(TabMode mode = NoTabs, Area* client = nullptr) : area(client) {
        bar.CreateMenu();
        windows.CreatePopupMenu();
        windows.AppendMenu(MF_STRING, 101, L"Tile");
        windows.AppendMenu(MF_SEPARATOR);
        bar.AppendMenu(MF_POPUP, reinterpret_cast<UINT_PTR>(windows.GetSafeHmenu()), L"Window");
        app.m_pMainWnd = this;
        CHECK(CWnd::CreateEx(0, AfxRegisterWndClass(0), L"Frame", WS_OVERLAPPEDWINDOW | FWS_ADDTOTITLE,
            0, 0, 640, 480, nullptr, bar.GetSafeHmenu()));
        CHECK(m_hWndMDIClient);
        if (area) return;
        // Documents keep the exact styles that they ask for.
        CHECK(::GetWindowLongPtrW(m_hWndMDIClient, GWL_STYLE) & MDIS_ALLCHILDSTYLES);
        CHECK(::GetWindowLongPtrW(m_hWndMDIClient, GWL_EXSTYLE) & WS_EX_CLIENTEDGE);
        CHECK(::GetDlgCtrlID(m_hWndMDIClient) == AFX_IDW_PANE_FIRST);
        CHECK(EnableDocking(CBRS_ALIGN_ANY));
        m_Impl.SetDockingManager(&m_dockManager);
        CMDITabInfo info;
        info.m_bTabIcons = FALSE;
        if (mode == Tabs) EnableMDITabs(TRUE, FALSE, CMFCTabCtrl::LOCATION_TOP);
        if (mode == Groups) EnableMDITabbedGroups(TRUE, info);
        ShowWindow(SW_SHOW);
        ::SetWindowPos(m_hWndMDIClient, nullptr, 0, 0, 600, 400, SWP_NOZORDER | SWP_NOACTIVATE);
    }
    ~Frame() { DestroyWindow(); }

    // The feature pack version expects the frame's resources, which this client lacks.
    BOOL PreCreateWindow(CREATESTRUCT& create) override { return CMDIFrameWnd::PreCreateWindow(create); }

    void PostNcDestroy() override {}
    BOOL OnCreateClient(LPCREATESTRUCT create, CCreateContext* context) override {
        if (!area) return CMDIFrameWndEx::OnCreateClient(create, context);
        CLIENTCREATESTRUCT client{windows.GetSafeHmenu(), 0xff00};
        const BOOL created = area->CWnd::CreateEx(0, L"MDICLIENT", nullptr,
            WS_CHILD | WS_VISIBLE | WS_CLIPCHILDREN | WS_CLIPSIBLINGS, 0, 0, 600, 400, m_hWnd,
            reinterpret_cast<HMENU>(AFX_IDW_PANE_FIRST), &client);
        m_hWndMDIClient = area->GetSafeHwnd();
        return created;
    }
    BOOL OnEraseMDIClientBackground(CDC* dc) override {
        CHECK(dc && dc->GetSafeHdc());
        ++erases;
        return eraseResult;
    }
    HMENU GetWindowMenuPopup(HMENU menu) override {
        menuQuery = menu;
        return CMDIFrameWndEx::GetWindowMenuPopup(menu);
    }
    void OnUpdateFrameTitle(BOOL add) override {
        ++titles;
        CMDIFrameWndEx::OnUpdateFrameTitle(add);
    }
    BOOL OnMoveMiniFrame(CWnd*) override {
        ++moves;
        return TRUE;
    }
    BOOL OnCloseMiniFrame(CPaneFrameWnd*) override {
        ++miniCloses;
        return allowMiniClose;
    }
    int OnCreate(LPCREATESTRUCT create) { return CMDIFrameWndEx::OnCreate(create); }
    void OnClose() { ++closes; }
    void OnSize(UINT type, int width, int height) {
        if (!area) CMDIFrameWndEx::OnSize(type, width, height);
    }
    DECLARE_MESSAGE_MAP()
};
BEGIN_MESSAGE_MAP(Frame, CMDIFrameWndEx)
    ON_WM_CREATE()
    ON_WM_CLOSE()
    ON_WM_SIZE()
END_MESSAGE_MAP()

struct Child final : CMDIChildWndEx {
    ~Child() { Close(*this); }
    int layouts = 0, activations = 0, moves = 0;
    CString taskbarText;
    using CMDIChildWndEx::OnTaskbarTabThumbnailActivate;
    using CMDIChildWndEx::OnTaskbarTabThumbnailMouseActivate;

    BOOL Open(Frame& frame, const wchar_t* title, DWORD style = documentStyle, CRect bounds = CRect(10, 10, 210, 160)) {
        return Create(nullptr, title, style, bounds, &frame);
    }
    CString Text() const {
        CString text;
        GetWindowText(text);
        return text;
    }
    void SetNumber(int number) { m_nWindow = number; }
    void PostNcDestroy() override {}
    void AdjustDockingLayout(HDWP positions) override {
        ++layouts;
        CMDIChildWndEx::AdjustDockingLayout(positions);
    }
    void ActivateTopLevelFrame() override { ++activations; }
    void SetTaskbarTabText(LPCTSTR text) override {
        taskbarText = text;
        CMDIChildWndEx::SetTaskbarTabText(text);
    }
    LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam) override {
        if (message == WM_WINDOWPOSCHANGING) ++moves;
        return CMDIChildWndEx::WindowProc(message, wParam, lParam);
    }
    int OnSetText(LPCTSTR text) { return CMDIChildWndEx::OnSetText(text); }
    HICON OnSetIcon(BOOL large, HICON icon) { return CMDIChildWndEx::OnSetIcon(large, icon); }
    void OnSizing(UINT side, LPRECT rect) { CMDIChildWndEx::OnSizing(side, rect); }
    void OnStyleChanged(int type, LPSTYLESTRUCT styles) { CMDIChildWndEx::OnStyleChanged(type, styles); }
    void OnSysCommand(UINT command, LPARAM param) { CMDIChildWndEx::OnSysCommand(command, param); }
    void OnWindowPosChanged(WINDOWPOS* position) { CMDIChildWndEx::OnWindowPosChanged(position); }
    void OnNcRButtonUp(UINT hit, CPoint point) { CMDIChildWndEx::OnNcRButtonUp(hit, point); }
    LRESULT OnChangeVisualManager(WPARAM wParam, LPARAM lParam) {
        return CMDIChildWndEx::OnChangeVisualManager(wParam, lParam);
    }
    DECLARE_MESSAGE_MAP()
};
BEGIN_MESSAGE_MAP(Child, CMDIChildWndEx)
END_MESSAGE_MAP()

struct Pane final : CDockablePane {
    ~Pane() { Close(*this); }
    int menus = 0, loads = 0, saves = 0;
    CPoint menuPoint;
    BOOL focusable = TRUE;
    CRect RecentBounds() { return m_recentDockInfo.m_rectRecentFloatingRect; }
    CPoint HotSpot() const { return m_ptClientHotSpot; }

    BOOL Open(CWnd& parent, UINT id) {
        return Create(L"Pane", &parent, CRect(0, 0, 100, 100), TRUE, id,
            WS_CHILD | WS_VISIBLE | CBRS_LEFT | CBRS_FLOAT_MULTI);
    }
    void PostNcDestroy() override {}
    BOOL CanFocus() const override { return focusable; }
    BOOL OnShowControlBarMenu(CPoint point) override {
        ++menus;
        menuPoint = point;
        return TRUE;
    }
    BOOL LoadState(LPCTSTR profile, int index, UINT id) override {
        CHECK(!lstrcmpW(profile, L"profile") && index == 5 && id == UINT(-1));
        ++loads;
        return FALSE;
    }
    BOOL SaveState(LPCTSTR profile, int index, UINT id) override {
        CHECK(!lstrcmpW(profile, L"profile") && index == 5 && id == UINT(-1));
        ++saves;
        return FALSE;
    }
};

struct ToolBar final : CMFCToolBar {
    ~ToolBar() { Close(*this); }
    int menus = 0;
    void PostNcDestroy() override {}
    void OnPaneContextMenu(CWnd* parent, CPoint) override {
        CHECK(parent);
        ++menus;
    }
};

// A pane frame deletes itself with its window, so it lives on the heap.
struct CloseAtEnd {
    const HWND window;
    ~CloseAtEnd() { if (::IsWindow(window)) ::DestroyWindow(window); }
};

struct MiniFrame final : CPaneFrameWnd {
    int tracks = 0, docks = 0, drags = 0;
    using CPaneFrameWnd::GetPaneList;
    using CPaneFrameWnd::MoveMiniFrame;
    using CPaneFrameWnd::OnDrawBorder;
    using CPaneFrameWnd::SaveRecentFloatingState;

    BOOL Open(CWnd& owner, CRect bounds) {
        return Create(L"Mini", WS_POPUP | WS_CAPTION | WS_SYSMENU, bounds, &owner);
    }
    UINT Hit(CPoint offset, BOOL caption) { return UINT(HitTest(WindowBounds(m_hWnd).TopLeft() + offset, caption)); }
    BOOL IsMarkedActive() const { return m_bActive; }
    void KeepActive(bool keep) {
        if (keep) m_nFlags |= WF_KEEPMINIACTIVE;
        else m_nFlags &= ~WF_KEEPMINIACTIVE;
    }
    void OnTrackCaptionButtons(CPoint point) override {
        ++tracks;
        CPaneFrameWnd::OnTrackCaptionButtons(point);
    }
    void OnDockToRecentPos() override { ++docks; }
    void EnterDragMode(HWND window) override {
        ++drags;
        CPaneFrameWnd::EnterDragMode(window);
    }
    void OnContextMenu(CWnd* window, CPoint point) { CPaneFrameWnd::OnContextMenu(window, point); }
    BOOL OnNcActivate(BOOL active) { return CPaneFrameWnd::OnNcActivate(active); }
    void OnNcMouseMove(UINT hit, CPoint point) { CPaneFrameWnd::OnNcMouseMove(hit, point); }
    void OnLButtonDown(UINT flags, CPoint point) { CPaneFrameWnd::OnLButtonDown(flags, point); }
    void OnLButtonDblClk(UINT flags, CPoint point) { CPaneFrameWnd::OnLButtonDblClk(flags, point); }
    void OnChar(UINT code, UINT count, UINT flags) { CPaneFrameWnd::OnChar(code, count, flags); }
    void OnSetFocus(CWnd* previous) { CPaneFrameWnd::OnSetFocus(previous); }
    DECLARE_MESSAGE_MAP()
};
BEGIN_MESSAGE_MAP(MiniFrame, CPaneFrameWnd)
    ON_WM_CONTEXTMENU()
    ON_WM_NCACTIVATE()
    ON_WM_NCMOUSEMOVE()
    ON_WM_LBUTTONDOWN()
    ON_WM_LBUTTONDBLCLK()
    ON_WM_CHAR()
    ON_WM_SETFOCUS()
END_MESSAGE_MAP()

struct TabGroup final : CTabbedPane {
    ~TabGroup() { Close(*this); }
    void PostNcDestroy() override {}
};

// Tab controls are looked up as windows, because the frame's client area object
// is an implementation detail of the library.
CMFCTabCtrl* FindTabs(CWnd& parent) {
    for (HWND window = ::GetTopWindow(parent); window; window = ::GetWindow(window, GW_HWNDNEXT)) {
        CWnd* object = CWnd::FromHandlePermanent(window);
        if (object && object->IsKindOf(RUNTIME_CLASS(CMFCTabCtrl)) && ::IsWindowVisible(window))
            return static_cast<CMFCTabCtrl*>(object);
    }
    return nullptr;
}

CMFCTabCtrl* DocumentTabs(Frame& frame) {
    CWnd* client = CWnd::FromHandle(frame.m_hWndMDIClient);
    CMFCTabCtrl* tabs = FindTabs(*client);
    return tabs ? tabs : FindTabs(frame);
}

CString TabText(CMFCTabCtrl* tabs, CWnd& document) {
    CString text;
    if (tabs) tabs->CMFCBaseTabCtrl::GetTabLabel(tabs->CMFCBaseTabCtrl::GetTabFromHwnd(document), text);
    return text;
}

void CheckTitle() {
    Frame frame;
    Child child;
    TR; CHECK(child.Open(frame, L"Alpha"));
    int titles = frame.titles;
    child.OnUpdateFrameTitle(TRUE);
    TR; CHECK(frame.titles > titles && child.Text() == L"Alpha");
    titles = frame.titles;
    child.OnUpdateFrameTitle(FALSE);
    TR; CHECK(frame.titles > titles && child.Text() == L"Alpha");
    child.ModifyStyle(0, FWS_ADDTOTITLE);
    child.OnUpdateFrameTitle(FALSE);
    TR; CHECK(child.Text() == L"Alpha");
    child.SetNumber(2);
    child.OnUpdateFrameTitle(TRUE);
    TR; CHECK(child.Text() == L":2" && child.taskbarText == L":2");
}

void CheckPlacement() {
    Frame frame;
    const HWND client = frame.m_hWndMDIClient;
    Child child;
    // Without a system menu the document covers the client area.
    TR; CHECK(child.Open(frame, L"Alpha", documentStyle & ~WS_SYSMENU, CRect(12, 14, 212, 164)));
    TR; CHECK(!(child.GetStyle() & WS_SYSMENU));
    TR; CHECK(ClientBounds(child) == ClientBounds(client));
    child.ModifyStyle(0, WS_SYSMENU);
    TR; CHECK(BoundsInParent(child) == CRect(12, 14, 212, 164));
    TR; CHECK(::GetWindowLongPtrW(client, GWL_EXSTYLE) & WS_EX_CLIENTEDGE);
    child.SetWindowPos(nullptr, 20, 25, 220, 170, SWP_NOZORDER);
    child.ModifyStyle(WS_SYSMENU, 0);
    TR; CHECK(!(::GetWindowLongPtrW(client, GWL_EXSTYLE) & WS_EX_CLIENTEDGE));
    TR; CHECK(ClientBounds(child) == ClientBounds(client));
    child.SetWindowPos(nullptr, 30, 35, 230, 180, SWP_NOZORDER);
    child.ModifyStyle(WS_MINIMIZEBOX, 0);
    TR; CHECK(BoundsInParent(child) == CRect(30, 35, 260, 215));
    child.ActivateFrame(SW_SHOWNORMAL);
    TR; CHECK(child.IsZoomed());
    child.ShowWindow(SW_RESTORE);
    child.ModifyStyle(0, WS_SYSMENU);
    TR; CHECK(BoundsInParent(child) == CRect(20, 25, 240, 195));
    child.ActivateFrame(SW_SHOWNORMAL);
    TR; CHECK(!child.IsZoomed());

    // Only a change of size lays out the docked panes.
    CRect rect = WindowBounds(child);
    int layouts = child.layouts;
    child.SendMessage(WM_SIZING, WMSZ_RIGHT, reinterpret_cast<LPARAM>(&rect));
    rect.OffsetRect(4, 3);
    child.SendMessage(WM_SIZING, WMSZ_RIGHT, reinterpret_cast<LPARAM>(&rect));
    TR; CHECK(child.layouts == layouts);
    rect.right += 5;
    child.SendMessage(WM_SIZING, WMSZ_RIGHT, reinterpret_cast<LPARAM>(&rect));
    TR; CHECK(child.layouts == layouts + 1);

    child.OnTaskbarTabThumbnailActivate(WA_INACTIVE, nullptr, FALSE);
    child.OnTaskbarTabThumbnailActivate(WA_CLICKACTIVE, nullptr, FALSE);
    TR; CHECK(child.activations == 0);
    child.OnTaskbarTabThumbnailActivate(WA_ACTIVE, nullptr, FALSE);
    TR; CHECK(child.activations == 1);
    TR; CHECK(child.OnTaskbarTabThumbnailMouseActivate(nullptr, HTCLIENT, WM_LBUTTONDOWN) == TRUE);
    TR; CHECK(child.activations == 1);
    TR; CHECK(child.OnTaskbarTabThumbnailMouseActivate(nullptr, HTCLIENT, WM_LBUTTONUP) == TRUE);
    TR; CHECK(child.activations == 2);
}

void CheckDocumentTabs(TabMode mode) {
    Frame frame(mode);
    Child first, second;
    TR; CHECK(first.Open(frame, L"Alpha") && second.Open(frame, L"Beta"));
    PumpMessages();
    first.OnUpdateFrameTitle(TRUE);
    second.OnUpdateFrameTitle(TRUE);
    PumpMessages();
    CMFCTabCtrl* tabs = DocumentTabs(frame);
    TR; CHECK(tabs);
    first.SendMessage(WM_SETTEXT, 0, reinterpret_cast<LPARAM>(L"Gamma"));
    TR; CHECK(first.taskbarText == L"Gamma" && TabText(tabs, first) == L"Gamma" && TabText(tabs, second) == L"Beta");
    second.SetWindowText(L"Delta");
    TR; CHECK(second.taskbarText == L"Delta" && TabText(tabs, second) == L"Delta");

    // The tabs also show a text that arrived without a notification.
    ::DefMDIChildProcW(first, WM_SETTEXT, 0, reinterpret_cast<LPARAM>(L"Quiet"));
    const HICON icon = ::LoadIconW(nullptr, IDI_ERROR);
    TR; CHECK(!first.SetIcon(icon, FALSE));
    TR; CHECK(TabText(tabs, first) == L"Quiet");
    TR; CHECK(first.SetIcon(nullptr, FALSE) == icon);
    ::DefMDIChildProcW(first, WM_SETTEXT, 0, reinterpret_cast<LPARAM>(L"Title"));
    first.OnUpdateFrameTitle(TRUE);
    TR; CHECK(TabText(tabs, first) == L"Title");

    // Documents in groups keep the bounds of their page and have no caption to restyle.
    frame.MDIActivate(&first);
    PumpMessages();
    if (mode == Groups) {
        first.ActivateFrame(SW_SHOWMAXIMIZED);
        CHECK(!first.IsZoomed());
    }
    ::RedrawWindow(first, nullptr, nullptr, RDW_VALIDATE | RDW_ALLCHILDREN);
    first.moves = 0;
    TR; CHECK(first.SendMessage(AFX_WM_CHANGEVISUALMANAGER) == 0);
    const bool restyled = first.moves || ::GetUpdateRect(first, nullptr, FALSE);
    TR; CHECK(restyled == (mode != Groups));

    first.SendMessage(WM_SYSCOMMAND, SC_CLOSE);
    TR; CHECK(!first.GetSafeHwnd());
}

void CheckDocumentPanes() {
    Frame frame;
    Child host, floating, preview;
    TR; CHECK(host.Open(frame, L"Host") && floating.Open(frame, L"Floating"));
    {
        Pane pane;
        TR; CHECK(pane.Open(frame, 770));
        TR; host.AddTabbedPane(&pane);
        TR; CHECK(::GetParent(pane) == host.GetSafeHwnd());
        TR; host.SendMessage(WM_NCRBUTTONUP, HTCAPTION, MAKELPARAM(33, 44));
        TR; CHECK(pane.menus == 1 && pane.menuPoint == CPoint(33, 44));
        TR; host.SendMessage(WM_NCRBUTTONUP, HTBORDER, MAKELPARAM(33, 44));
        TR; CHECK(pane.menus == 1);
        TR; host.ShowWindow(SW_MAXIMIZE);
        TR; CHECK(host.IsZoomed());
        TR; host.SendMessage(WM_NCRBUTTONUP, HTCAPTION, MAKELPARAM(33, 44));
        TR; CHECK(pane.menus == 1);
        TR; host.ShowWindow(SW_RESTORE);
        TR; host.DestroyWindow();
        TR; if (pane.GetSafeHwnd()) pane.DestroyWindow();
    }
    {
        // A mini-frame outlives the document window unless the document destroys it.
        Pane pane;
        TR; CHECK(floating.EnableDocking(CBRS_ALIGN_ANY));
        TR; CHECK(pane.Open(floating, 771));
        TR; pane.EnableDocking(CBRS_ALIGN_ANY);
        TR; CHECK(floating.AddPane(&pane));
        TR; CHECK(pane.FloatPane(CRect(300, 300, 450, 420)));
        const HWND mini = ::GetParent(pane);
        TR; CHECK(::IsWindow(mini) && mini != floating.GetSafeHwnd());
        TR; CHECK(floating.DestroyWindow());
        TR; CHECK(!::IsWindow(mini) && !pane.GetSafeHwnd());
    }
    {
        // Opening or closing a document ends the frame's print preview.
        TR; CHECK(preview.Open(frame, L"Before") && preview.DestroyWindow() && frame.closes == 0);
        CPrintPreviewState state;
        TR; frame.OnSetPreviewMode(TRUE, &state);
        TR; CHECK(preview.Open(frame, L"Preview"));
        TR; CHECK(frame.closes == 1);
        TR; CHECK(preview.DestroyWindow());
        TR; CHECK(frame.closes == 2);
        TR; frame.OnSetPreviewMode(FALSE, &state);
    }
}

void CheckFrameShape() {
    Frame frame;
    Child child;
    TR; CHECK(child.Open(frame, L"Shape"));
    PumpMessages();
    UseVisualManager(RUNTIME_CLASS(VisualManager));
    constexpr UINT flags = SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE;
    VisualManager::ownerDraw = TRUE;
    VisualManager::shaped = nullptr;
    child.SetWindowPos(nullptr, 0, 0, 0, 0, flags);
    TR; CHECK(!VisualManager::shaped);
    child.SetWindowPos(nullptr, 0, 0, 0, 0, flags | SWP_FRAMECHANGED);
    TR; CHECK(VisualManager::shaped == &child && VisualManager::shape == WindowBounds(child).Size());
    VisualManager::ownerDraw = FALSE;
    VisualManager::shaped = nullptr;
    child.SetWindowPos(nullptr, 0, 0, 0, 0, flags | SWP_FRAMECHANGED);
    TR; CHECK(!VisualManager::shaped);
    UseVisualManager(nullptr);
}

struct TabFlags : CMFCTabCtrl {
    static void Check(CMFCTabCtrl& tabs, const CMDITabInfo& info) {
        CHECK(!(tabs.*(&TabFlags::m_bAutoSizeWindow)) && tabs.*(&TabFlags::m_bTransparent));
        CHECK(tabs.*(&TabFlags::m_bTopEdge) && tabs.*(&TabFlags::m_bIsActiveTabBold));
        CHECK(!(tabs.*(&TabFlags::m_bHideInactiveWnd)) && !(tabs.*(&TabFlags::m_bAutoDestroyWindow)));
        CHECK(tabs.*(&TabFlags::m_bActivateTabOnRightClick) && tabs.*(&TabFlags::m_bActivateLastVisibleTab));
        CHECK(tabs.*(&TabFlags::m_bLabelNoPrefix) && tabs.IsMDITab());
        CHECK(tabs.*(&TabFlags::m_bCloseBtn) == info.m_bTabCloseButton);
        CHECK(tabs.*(&TabFlags::m_bActiveTabCloseButton) == info.m_bActiveTabCloseButton);
        CHECK(tabs.*(&TabFlags::m_bFlatFrame) == info.m_bFlatFrame && tabs.IsTabSwapEnabled() == info.m_bEnableTabSwap);
        CHECK(tabs.IsAutoColor() == info.m_bAutoColor && tabs.IsTabDocumentsMenu() == info.m_bDocumentMenu);
        CHECK(tabs.*(&TabFlags::m_nTabBorderSize) == (info.m_nTabBorderSize < 0 ? 2 : info.m_nTabBorderSize));
    }
};

void CheckClientArea(bool vertical) {
    Area area;
    CMFCMenuBar bar; // destroyed with the frame's window
    Frame frame(NoTabs, &area);
    frame.ShowWindow(SW_SHOW);
    PumpMessages();
    TR; CHECK(::IsWindow(area));
    {
        // The frame paints first, then the visual manager, then the system.
        CClientDC dc(&area);
        auto erase = [&] { return area.SendMessage(WM_ERASEBKGND, reinterpret_cast<WPARAM>(dc.GetSafeHdc())); };
        UseVisualManager(RUNTIME_CLASS(VisualManager));
        frame.erases = VisualManager::eraseCalls = 0;
        frame.eraseResult = TRUE;
        CHECK(erase() == TRUE && frame.erases == 1 && VisualManager::eraseCalls == 0);
        frame.eraseResult = FALSE;
        VisualManager::erases = TRUE;
        dc.SetPixel(300, 200, RGB(1, 2, 3));
        CHECK(erase() == TRUE && frame.erases == 2 && VisualManager::eraseCalls == 1);
        CHECK(dc.GetPixel(300, 200) == RGB(1, 2, 3));
        VisualManager::erases = FALSE;
        CHECK(erase() && frame.erases == 3 && VisualManager::eraseCalls == 2);
        CHECK(dc.GetPixel(300, 200) != RGB(1, 2, 3));
    }

    CMDITabInfo info;
    info.m_bTabIcons = FALSE;
    if (!vertical) {
        info.m_bTabCustomTooltips = info.m_bAutoColor = info.m_bDocumentMenu = info.m_bActiveTabCloseButton = TRUE;
        info.m_bEnableTabSwap = info.m_bFlatFrame = info.m_bTabCloseButton = FALSE;
        info.m_nTabBorderSize = 3;
        info.m_style = CMFCTabCtrl::STYLE_3D_ROUNDED;
    }
    area.EnableMDITabbedGroups(TRUE, info);
    TR; CHECK(area.GetMDITabsContextMenuAllowedItems() == 0);
    Child documents[3];
    for (auto& document : documents) CHECK(document.Open(frame, L"Document"));
    PumpMessages();
    area.UpdateTabs(TRUE);
    CMFCTabCtrl* tabs = FindTabs(area);
    TR; CHECK(tabs);
    if (tabs) TabFlags::Check(*tabs, info);
    TR; CHECK(area.GetMDITabsContextMenuAllowedItems() == (AFX_MDI_CREATE_VERT_GROUP | AFX_MDI_CREATE_HORZ_GROUP));

    Pane pane;
    TR; CHECK(pane.Open(frame, 772));
    auto* active = static_cast<Child*>(frame.MDIGetActive());
    TR; CHECK(active);
    active->AddTabbedPane(&pane);
    TR; CHECK(area.GetMDITabsContextMenuAllowedItems() ==
        (AFX_MDI_CREATE_VERT_GROUP | AFX_MDI_CREATE_HORZ_GROUP | AFX_MDI_CAN_BE_DOCKED));
    area.MDITabNewGroup(vertical);
    PumpMessages();
    TR; CHECK(frame.MDIGetActive() == active);
    TR; CHECK(area.GetMDITabsContextMenuAllowedItems() == (AFX_MDI_CAN_MOVE_PREV | AFX_MDI_CAN_BE_DOCKED));
    area.SendMessage(WM_MDIACTIVATE, reinterpret_cast<WPARAM>(
        documents[active == &documents[0] ? 1 : 0].GetSafeHwnd()));
    PumpMessages();
    TR; CHECK(area.GetMDITabsContextMenuAllowedItems() ==
        ((vertical ? AFX_MDI_CREATE_VERT_GROUP : AFX_MDI_CREATE_HORZ_GROUP) | AFX_MDI_CAN_MOVE_NEXT));
    {
        // Visible documents cover the window, so nothing paints behind them.
        CClientDC dc(&area);
        frame.erases = VisualManager::eraseCalls = 0;
        CHECK(area.SendMessage(WM_ERASEBKGND, reinterpret_cast<WPARAM>(dc.GetSafeHdc())) == TRUE);
        CHECK(frame.erases == 0 && VisualManager::eraseCalls == 0);
        UseVisualManager(nullptr);
    }

    frame.menuQuery = nullptr;
    const LRESULT menu = area.SendMessage(WM_MDIREFRESHMENU);
    TR; CHECK(menu && !frame.menuQuery);
    TR; CHECK(bar.Create(&frame, WS_CHILD | WS_VISIBLE, 0x8100));
    frame.AddPane(&bar);
    frame.menuQuery = nullptr;
    area.SendMessage(WM_MDIREFRESHMENU);   // the menu bar took the place of the menu
    TR; CHECK(frame.menuQuery == bar.GetDefaultMenu() && ::IsMenu(frame.menuQuery));
}

void CheckMiniHits(Frame& frame) {
    MiniFrame& mini = *new MiniFrame;
    TR; CHECK(mini.Open(frame, CRect(200, 150, 400, 300)));
    CloseAtEnd closeMini{mini.m_hWnd};
    TR; CHECK(mini.Hit(CPoint(-1, 40), TRUE) == HTNOWHERE && mini.Hit(CPoint(200, 40), TRUE) == HTNOWHERE);
    TR; CHECK(mini.Hit(CPoint(0, 0), TRUE) == HTTOPLEFT && mini.Hit(CPoint(15, 0), TRUE) == HTTOPLEFT);
    TR; CHECK(mini.Hit(CPoint(16, 0), TRUE) == HTTOP && mini.Hit(CPoint(184, 0), TRUE) == HTTOPRIGHT);
    TR; CHECK(mini.Hit(CPoint(0, 16), TRUE) == HTLEFT && mini.Hit(CPoint(199, 70), TRUE) == HTRIGHT);
    TR; CHECK(mini.Hit(CPoint(0, 134), TRUE) == HTBOTTOMLEFT && mini.Hit(CPoint(199, 134), TRUE) == HTBOTTOMRIGHT);
    TR; CHECK(mini.Hit(CPoint(100, 149), TRUE) == HTBOTTOM);
    TR; CHECK(mini.Hit(CPoint(100, 12), TRUE) == HTCAPTION && mini.Hit(CPoint(100, 12), FALSE) == HTCLIENT);
    TR; CHECK(mini.Hit(CPoint(100, 90), TRUE) == HTCLIENT);
    TR; CHECK(mini.LoadState(L"profile", 5) && mini.SaveState(L"profile", 5));
    TR; CHECK(mini.DestroyWindow());
}

void CheckMiniFrames() {
    Frame frame;
    CheckMiniHits(frame);
    Pane pane;
    ToolBar toolbar;
    MiniFrame& mini = *new MiniFrame;
    MiniFrame& tools = *new MiniFrame;
    TR; CHECK(mini.Open(frame, CRect(200, 150, 400, 300)) && tools.Open(frame, CRect(450, 150, 650, 250)));
    CloseAtEnd closeMini{mini.m_hWnd};
    CloseAtEnd closeTools{tools.m_hWnd};
    TR; CHECK(pane.Open(frame, 773));
    pane.SetParent(&mini);
    mini.AddPane(&pane);
    TR; CHECK(toolbar.CreateEx(&tools, TBSTYLE_FLAT, WS_CHILD | WS_VISIBLE | CBRS_TOP, CRect(1, 1, 1, 1), 774));
    const UINT commands[] = {101, 102, 103};
    TR; CHECK(toolbar.SetButtons(commands, 3));
    tools.AddPane(&toolbar);
    mini.ShowWindow(SW_SHOWNOACTIVATE);
    tools.ShowWindow(SW_SHOWNOACTIVATE);
    PumpMessages();

    // A toolbar's frame has no corners to resize.
    TR; CHECK(mini.Hit(CPoint(0, 0), TRUE) == HTTOPLEFT);
    TR; CHECK(tools.Hit(CPoint(0, 0), TRUE) == HTTOP && tools.Hit(CPoint(0, 40), TRUE) == HTLEFT);
    TR; CHECK(!mini.LoadState(L"profile", 5) && pane.loads == 1);
    TR; CHECK(!mini.SaveState(L"profile", 5) && pane.saves == 1);
    TR; CHECK(mini.MoveMiniFrame() == TRUE && frame.moves == 1);

    const CPoint inside(260, 220);
    ::SetCursorPos(inside.x, inside.y);
    mini.SaveRecentFloatingState();
    CPoint hotSpot = inside;
    pane.ScreenToClient(&hotSpot);
    TR; CHECK(pane.RecentBounds() == CRect(200, 150, 400, 300) && mini.GetRecentFloatingRect() == pane.RecentBounds());
    TR; CHECK(pane.HotSpot() == hotSpot);

    mini.SendMessage(WM_CONTEXTMENU, reinterpret_cast<WPARAM>(mini.GetSafeHwnd()), MAKELPARAM(250, 162));
    TR; CHECK(pane.menus == 1 && pane.menuPoint == CPoint(250, 162));
    mini.SendMessage(WM_CONTEXTMENU, reinterpret_cast<WPARAM>(pane.GetSafeHwnd()), MAKELPARAM(250, 250));
    TR; CHECK(pane.menus == 2);
    const CPoint corner = WindowBounds(tools).TopLeft();
    tools.SendMessage(WM_CONTEXTMENU, reinterpret_cast<WPARAM>(tools.GetSafeHwnd()),
        MAKELPARAM(corner.x + 30, corner.y + 12));
    TR; CHECK(toolbar.menus == 1);
    tools.SendMessage(WM_CONTEXTMENU, reinterpret_cast<WPARAM>(tools.GetSafeHwnd()),
        MAKELPARAM(corner.x + 1, corner.y + 30));
    TR; CHECK(toolbar.menus == 1);

    UseVisualManager(RUNTIME_CLASS(VisualManager));
    {
        CWindowDC dc(&mini);
        CRect expected;
        VisualManager::frameBorders = VisualManager::toolbarBorders = 0;
        mini.OnDrawBorder(&dc);
        mini.CalcBorderSize(expected);
        CHECK(VisualManager::frameBorders == 1 && VisualManager::toolbarBorders == 0);
        CHECK(VisualManager::border.Size() == CSize(200, 150) && VisualManager::borderSize == expected);
        tools.OnDrawBorder(&dc);
        CHECK(VisualManager::frameBorders == 1 && VisualManager::toolbarBorders == 1);
        CHECK(VisualManager::border.Size() == WindowBounds(tools).Size());
    }
    UseVisualManager(nullptr);

    mini.SetFocus();
    TR; CHECK(::GetFocus() == pane.GetSafeHwnd());
    pane.focusable = FALSE;
    frame.SetFocus();
    mini.SetFocus();
    TR; CHECK(::GetFocus() == mini.GetSafeHwnd());
    TR; CHECK(mini.SendMessage(WM_NCACTIVATE, FALSE) == TRUE);
    mini.KeepActive(true);
    TR; CHECK(mini.SendMessage(WM_NCACTIVATE, FALSE) == FALSE);
    mini.ModifyStyle(MFS_SYNCACTIVE, 0);
    TR; CHECK(mini.SendMessage(WM_NCACTIVATE, FALSE) == TRUE && mini.IsMarkedActive());
    mini.KeepActive(false);
    frame.SetFocus();
    TR; CHECK(mini.SendMessage(WM_NCACTIVATE, TRUE) == TRUE && !mini.IsMarkedActive());
    tools.SetFocus();
    TR; CHECK(::GetFocus() == tools.GetSafeHwnd());
    frame.SetFocus();

    mini.tracks = 0;
    mini.SendMessage(WM_NCMOUSEMOVE, HTCAPTION, MAKELPARAM(260, 162));
    TR; CHECK(mini.tracks == 1);
    mini.m_bBlockMove = true;
    mini.SendMessage(WM_NCMOUSEMOVE, HTCAPTION, MAKELPARAM(260, 162));
    TR; CHECK(mini.tracks == 1);
    mini.m_bBlockMove = false;

    CPoint point(260, 162);
    ::SetCursorPos(point.x, point.y);
    mini.ScreenToClient(&point);
    const LPARAM position = MAKELPARAM(point.x, point.y);
    mini.SendMessage(WM_LBUTTONDBLCLK, MK_LBUTTON, position);
    TR; CHECK(mini.docks == 1 && mini.drags == 0);
    mini.SendMessage(WM_LBUTTONDOWN, MK_LBUTTON, position);
    TR; CHECK(mini.drags == 1 && mini.IsCaptured() && ::GetCapture() == mini.GetSafeHwnd());
    mini.SendMessage(WM_NCMOUSEMOVE, HTCAPTION, MAKELPARAM(260, 162));
    TR; CHECK(mini.tracks == 1);
    mini.SendMessage(WM_CHAR, 'a');
    TR; CHECK(mini.IsCaptured() && ::GetCapture() == mini.GetSafeHwnd());
    mini.SendMessage(WM_CHAR, VK_ESCAPE);
    TR; CHECK(!mini.IsCaptured() && !::GetCapture() && WindowBounds(mini) == CRect(200, 150, 400, 300));

    // The pressed button is the one under tracking. It acts on release.
    mini.SetCaptionButtons(AFX_CAPTION_BTN_CLOSE);
    CPoint button(-1, -1);
    struct Buttons : CPaneFrameWnd {
        static CMFCCaptionButton* Find(CPaneFrameWnd& frame, CPoint point) {
            return static_cast<Buttons&>(frame).FindButton(point);
        }
    };
    for (int y = 60; y < 300 && button.x < 0; y += 3)
        for (int x = 180; x < 420; x += 3)
            if (Buttons::Find(mini, CPoint(x, y))) {
                button = CPoint(x, y);
                break;
            }
    TR; CHECK(button.x >= 0);
    CPoint client = button;
    mini.ScreenToClient(&client);
    const LPARAM press = MAKELPARAM(client.x, client.y);
    ::SetCursorPos(button.x, button.y);
    mini.SendMessage(WM_LBUTTONDBLCLK, MK_LBUTTON, press);
    TR; CHECK(mini.docks == 1);
    frame.allowMiniClose = FALSE;
    mini.SendMessage(WM_NCMOUSEMOVE, HTCAPTION, MAKELPARAM(button.x, button.y));
    mini.SendMessage(WM_LBUTTONDOWN, MK_LBUTTON, press);
    TR; CHECK(mini.drags == 1 && Buttons::Find(mini, button)->m_bPushed);
    mini.SendMessage(WM_LBUTTONUP, 0, press);
    PumpMessages();
    TR; CHECK(frame.miniCloses == 1 && mini.IsWindowVisible() && (pane.GetStyle() & WS_VISIBLE));
    frame.allowMiniClose = TRUE;
    mini.SendMessage(WM_CLOSE);
    TR; CHECK(frame.miniCloses == 2 && !mini.IsWindowVisible() && ::IsWindow(mini));

    {
        CObList list;
        MiniFrame::GetPaneList(list, nullptr, FALSE);
        CHECK(list.GetCount() == 2 && list.Find(&pane) && list.Find(&toolbar));
        list.RemoveAll();
        MiniFrame::GetPaneList(list, RUNTIME_CLASS(CMFCToolBar), FALSE);
        CHECK(list.GetCount() == 1 && list.GetHead() == &toolbar);
        list.RemoveAll();
        MiniFrame::GetPaneList(list, RUNTIME_CLASS(CBasePane), FALSE);
        CHECK(list.IsEmpty());
    }
    TR; CHECK(mini.DestroyWindow() && tools.DestroyWindow());
}

void CheckTabbedPaneList() {
    Frame frame;
    Pane first, second;
    TabGroup group;
    MiniFrame& mini = *new MiniFrame;
    TR; CHECK(mini.Open(frame, CRect(200, 150, 400, 300)));
    CloseAtEnd closeMini{mini.m_hWnd};
    TR; CHECK(first.Open(frame, 780) && second.Open(frame, 781));
    TR; CHECK(group.Create(L"Tabs", &frame, CRect(0, 0, 100, 100), TRUE, 782,
        WS_CHILD | WS_VISIBLE | CBRS_LEFT | CBRS_FLOAT_MULTI));
    TR; CHECK(group.AddTab(&first) && group.AddTab(&second));
    group.SetParent(&mini);
    mini.AddPane(&group);
    CObList list;
    MiniFrame::GetPaneList(list, nullptr, FALSE);
    TR; CHECK(list.GetCount() == 1 && list.GetHead() == &group);
    list.RemoveAll();
    MiniFrame::GetPaneList(list, nullptr, TRUE);
    TR; CHECK(list.GetCount() == 2 && list.Find(&first) && list.Find(&second));
    list.RemoveAll();
    MiniFrame::GetPaneList(list, RUNTIME_CLASS(CTabbedPane), TRUE);
    TR; CHECK(list.IsEmpty());
    mini.RemovePane(&group, FALSE, TRUE);
    MiniFrame::GetPaneList(list, nullptr, TRUE);
    TR; CHECK(list.IsEmpty());
    TR; CHECK(mini.DestroyWindow());
}

LONG WINAPI ReportCrash(EXCEPTION_POINTERS* info) {
    std::printf("FAIL: exception %08lx at %p\n", info->ExceptionRecord->ExceptionCode,
        info->ExceptionRecord->ExceptionAddress);
    std::fflush(stdout);
    ::ExitProcess(3);
}
}

int main() {
    ::SetUnhandledExceptionFilter(ReportCrash);
    if (!AfxWinInit(GetModuleHandle(nullptr), nullptr, GetCommandLine(), SW_SHOW)) return 2;
    CMDIFrameWndEx::m_bDisableSetRedraw = TRUE;
    puts(R"(CheckTitle();)"); fflush(stdout); CheckTitle();
    puts(R"(CheckPlacement();)"); fflush(stdout); CheckPlacement();
    puts(R"(CheckDocumentTabs(Tabs);)"); fflush(stdout); CheckDocumentTabs(Tabs);
    puts(R"(CheckDocumentTabs(Groups);)"); fflush(stdout); CheckDocumentTabs(Groups);
    puts(R"(CheckDocumentPanes();)"); fflush(stdout); CheckDocumentPanes();
    puts(R"(CheckFrameShape();)"); fflush(stdout); CheckFrameShape();
    puts(R"(CheckClientArea(true);)"); fflush(stdout); CheckClientArea(true);
    puts(R"(CheckClientArea(false);)"); fflush(stdout); CheckClientArea(false);
    puts(R"(CheckMiniFrames();)"); fflush(stdout); CheckMiniFrames();
    puts(R"(CheckTabbedPaneList();)"); fflush(stdout); CheckTabbedPaneList();
    if (!failures) std::puts("MDI and pane frame checks passed");
    return failures ? 1 : 0;
}
