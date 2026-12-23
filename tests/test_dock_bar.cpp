// Independent x64 client for classic docking: rows of control bars in a CDockBar,
// their layout, place holders for floating bars and the saved state.
#include <afxwin.h>
#include <afxext.h>
#include <afxadv.h>
#include <afxpriv.h>

#include <cstdio>
#include <initializer_list>
#include <string>

namespace dock_bar {
#define CHECK(test) do { if (!(test)) { std::printf("failed line %d: %s\n", __LINE__, #test); ::TerminateProcess(::GetCurrentProcess(), 1); } } while (0)

template<class Function> bool Throws(Function function) {
    try {
        function();
    } catch (CInvalidArgException* error) {
        error->Delete();
        return true;
    }
    return false;
}

std::string events;
bool logging = false;
void Log(const char* format, int first, int second = 0) {
    if (!logging) return;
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

struct Bar : CControlBar {
    CSize size;
    UINT id;
    Bar(UINT barId, int width, int height) : size(width, height), id(barId) { m_bAutoDelete = FALSE; }
    void Open(CWnd* parent, DWORD style = WS_VISIBLE | CBRS_TOP) {
        m_dwStyle = style & CBRS_ALL;
        CString title;
        title.Format(L"bar %u", id);
        CHECK(CWnd::Create(AfxRegisterWndClass(0), title, WS_CHILD | (style & WS_VISIBLE), CRect(0, 0, 0, 0), parent, id));
        EnableDocking(CBRS_ALIGN_ANY);
    }
    CSize CalcDynamicLayout(int, DWORD mode) override {
        Log("size%u,%x ", id, mode);
        return mode & LM_HORZ ? size : CSize(size.cy, size.cx);
    }
    CSize CalcFixedLayout(BOOL, BOOL) override { return size; }
    BOOL IsVisible() const override { Log("visible%u ", id); return CControlBar::IsVisible(); }
    DWORD RecalcDelayShow(AFX_SIZEPARENTPARAMS* layout) override {
        Log("show%u,%d ", id, layout->hDWP != nullptr);
        return CControlBar::RecalcDelayShow(layout);
    }
    void OnBarStyleChange(DWORD before, DWORD after) override { Log("style%x,%x ", before, after); }
    void OnUpdateCmdUI(CFrameWnd*, BOOL) override {}
    CRect Place() const {
        CRect rect;
        GetWindowRect(rect);
        GetParent()->ScreenToClient(rect);
        return rect;
    }
};

struct Dock : CDockBar {
    using CDockBar::GetDockedControlBar;
    using CDockBar::Insert;
    explicit Dock(BOOL floating = FALSE) : CDockBar(floating) { m_bAutoDelete = FALSE; }
    void CalcInsideRect(CRect& rect, BOOL horizontal) const override {
        Log("inside%d,%d ", rect.Width(), horizontal != FALSE);
        CDockBar::CalcInsideRect(rect, horizontal);
    }
    void DoPaint(CDC* dc) override { Log("paint ", 0); CDockBar::DoPaint(dc); }
    int GetDockedVisibleCount() const override { Log("count ", 0); return CDockBar::GetDockedVisibleCount(); }
};

struct Frame : CFrameWnd {
    void PostNcDestroy() override {}
    void Open() {
        CHECK(Create(nullptr, L"Frame", WS_OVERLAPPEDWINDOW, CRect(0, 0, 600, 400)));
        EnableDocking(CBRS_ALIGN_ANY);
        ShowWindow(SW_SHOWNOACTIVATE);
    }
    CDockBar* Side(UINT id) { return static_cast<CDockBar*>(GetControlBar(id)); }
};

// The IDs in the array: | ends a row, # marks a place holder.
bool Holds(const CDockBar* dock, const char* expected) {
    std::string text;
    for (INT_PTR i = 0; i < dock->m_arrBars.GetSize(); ++i) {
        void* entry = dock->m_arrBars[i];
        char id[16] = "|";
        if (entry && IS_INTRESOURCE(entry)) std::snprintf(id, sizeof(id), "#%d", static_cast<int>(reinterpret_cast<UINT_PTR>(entry)));
        else if (entry) std::snprintf(id, sizeof(id), "%d", static_cast<CControlBar*>(entry)->GetDlgCtrlID());
        if (i && entry && dock->m_arrBars[i - 1]) text += ' ';
        text += id;
    }
    if (text != expected) std::printf("  expected %s\n  got      %s\n", expected, text.c_str());
    return text == expected;
}

// Asks for a layout in a space of this size, like a frame does.
CSize Arrange(CDockBar& dock, int width, int height, bool move = true, BOOL stretch = TRUE) {
    AFX_SIZEPARENTPARAMS layout{};
    layout.hDWP = move ? ::BeginDeferWindowPos(8) : nullptr;
    layout.rect = CRect(0, 0, width, height);
    layout.bStretch = stretch;
    dock.SendMessage(WM_SIZEPARENT, 0, reinterpret_cast<LPARAM>(&layout));
    if (layout.hDWP) ::EndDeferWindowPos(layout.hDWP);
    return layout.sizeTotal;
}

void Fill(CControlBarInfo& info, std::initializer_list<UINT> ids) {
    for (UINT id : ids) info.m_arrBarID.Add(id);
}

CRect Screen(CWnd& window, CRect rect) {
    window.ClientToScreen(rect);
    return rect;
}

void CheckEmpty() {
    Dock dock, floating(TRUE);
    CHECK(!dock.m_bFloating && floating.m_bFloating && dock.IsDockBar());
    CHECK(Holds(&dock, "|") && dock.GetDockedCount() == 0 && dock.GetDockedVisibleCount() == 0);
    CHECK(dock.FindBar(nullptr) == 0 && dock.FindBar(nullptr, 0) == -1);
    CHECK(!dock.GetDockedControlBar(0));
    CHECK(Throws([&] { dock.GetDockedControlBar(-1); }) && Throws([&] { dock.GetDockedControlBar(1); }));
    CHECK(Throws([&] { dock.DockControlBar(nullptr); }) && Throws([&] { dock.ReDockControlBar(nullptr); }));
    CHECK(Throws([&] { dock.RemoveControlBar(nullptr); }));
    CHECK(Throws([&] { dock.CDockBar::Create(nullptr, WS_CHILD | CBRS_TOP, 1); }));
    dock.RemovePlaceHolder(reinterpret_cast<CControlBar*>(7));
    dock.ShowAll(TRUE);
    CHECK(Throws([&] { dock.CalcFixedLayout(FALSE, TRUE); }));    // The size of the frame is unknown.
}

void CheckRows() {
    Frame frame;
    frame.Open();
    Dock dock;
    CHECK(dock.CDockBar::Create(&frame, WS_CHILD | WS_VISIBLE | CBRS_TOP, 500));
    CHECK(dock.CalcFixedLayout(FALSE, TRUE) == CSize(0, 0));
    CHECK(dock.CalcFixedLayout(TRUE, TRUE) == CSize(32767, 0));
    CHECK(dock.CalcFixedLayout(TRUE, FALSE) == CSize(0, 32767));
    CHECK(dock.m_dwStyle == (CBRS_ALIGN_TOP | CBRS_BORDER_TOP | CBRS_BORDER_3D));
    Bar a(1, 100, 30), b(2, 120, 26), c(3, 80, 40), hidden(4, 60, 22);
    a.Open(&frame);
    b.Open(&frame, WS_VISIBLE | CBRS_BOTTOM | CBRS_FLYBY | CBRS_SIZE_DYNAMIC);
    c.Open(&frame);
    hidden.Open(&frame, CBRS_TOP);

    // Without a rectangle each bar gets a row, and the layout decides the size.
    logging = true;
    dock.DockControlBar(&a);
    logging = false;
    CHECK(Took("style2280,2f80 "));
    CHECK(a.GetParent() == &dock && a.m_pDockBar == &dock && a.IsWindowVisible());
    CHECK(a.Place() == CRect(-2, -2, -2, -2) && Holds(&dock, "|1|"));
    dock.DockControlBar(&b);
    CHECK(b.m_dwStyle == (CBRS_ALIGN_TOP | CBRS_BORDER_ANY | CBRS_BORDER_3D | CBRS_FLYBY | CBRS_SIZE_DYNAMIC));
    CHECK(dock.m_dwStyle & CBRS_SIZE_DYNAMIC);    // that of the last bar
    dock.DockControlBar(&hidden);
    CHECK(!(dock.m_dwStyle & CBRS_SIZE_DYNAMIC) && !(hidden.GetStyle() & WS_VISIBLE));
    CHECK(Holds(&dock, "|1|2|4|") && dock.GetDockedCount() == 3 && dock.GetDockedVisibleCount() == 2);
    CHECK(dock.GetDockedControlBar(1) == &a && !dock.GetDockedControlBar(2));
    CString title;
    dock.GetWindowText(title);
    CHECK(title == L"bar 4");
    dock.DockControlBar(&a);    // is there already
    CHECK(Holds(&dock, "|1|2|4|"));

    // The query calls the same functions but moves nothing.
    logging = true;
    CHECK(Arrange(dock, 500, 300, false) == CSize(500, 52));
    logging = false;
    CHECK(Took("inside500,1 visible1 size1,a show1,0 visible2 size2,a show2,0 visible4 show4,0 inside0,1 "));
    CHECK(a.Place() == CRect(-2, -2, -2, -2));
    logging = true;
    CHECK(Arrange(dock, 500, 300) == CSize(500, 52));
    logging = false;
    CHECK(Took("inside500,1 visible1 size1,a show1,1 visible2 size2,a show2,1 visible4 show4,1 inside0,1 inside0,1 "));
    CHECK(a.Place() == CRect(-2, -2, 98, 28) && b.Place() == CRect(-2, 26, 118, 52));
    CHECK(Arrange(dock, 500, 300, true, FALSE) == CSize(116, 52));
    CHECK(a.m_pDockContext->m_rectMRUDockPos == CRect(-2, -2, 98, 28));

    // The middle selects the row, the left edge the place in the row.
    dock.DockControlBar(&c, Screen(dock, CRect(200, 0, 280, 40)));
    CHECK(Holds(&dock, "|1 3|2|4|") && c.Place() == CRect(200, 0, 280, 40));
    CHECK(Arrange(dock, 500, 300) == CSize(500, 62) && c.Place() == CRect(200, -2, 280, 38));
    dock.DockControlBar(&c, Screen(dock, CRect(-10, 0, 70, 40)));
    CHECK(Holds(&dock, "|3 1|2|4|"));
    Arrange(dock, 500, 300);
    CHECK(c.Place() == CRect(-2, -2, 78, 38) && a.Place() == CRect(76, -2, 176, 28));    // pushed aside
    dock.DockControlBar(&c, Screen(dock, CRect(0, -60, 80, -20)));
    CHECK(Holds(&dock, "|3|1|2|4|"));
    dock.DockControlBar(&c, Screen(dock, CRect(0, 160, 80, 200)));
    CHECK(Holds(&dock, "|1|2|4|3|"));

    CHECK(Throws([&] { frame.Side(AFX_IDW_DOCKBAR_LEFT)->RemoveControlBar(&a); }));
    CHECK(!dock.RemoveControlBar(&hidden) && Holds(&dock, "|1|2|3|"));
    hidden.SetParent(&frame);
    hidden.m_pDockBar = nullptr;

    // Painting asks first whether there is anything.
    dock.UpdateWindow();
    logging = true;
    dock.Invalidate();
    dock.UpdateWindow();
    logging = false;
    CHECK(events.find("count visible1 visible2 visible3 paint ") != std::string::npos);
    events.clear();
}

void CheckSpace() {
    Frame frame;
    frame.Open();
    CDockBar* top = frame.Side(AFX_IDW_DOCKBAR_TOP);
    CDockBar* left = frame.Side(AFX_IDW_DOCKBAR_LEFT);
    Bar a(1, 100, 30), b(2, 120, 26), c(3, 200, 24);
    a.Open(&frame);
    b.Open(&frame);
    c.Open(&frame);
    top->DockControlBar(&a);
    Arrange(*top, 500, 300);
    top->DockControlBar(&b, Screen(*top, CRect(100, 0, 220, 26)));
    top->DockControlBar(&c, Screen(*top, CRect(350, 0, 550, 24)));
    CHECK(Holds(top, "|1 2 3|"));

    // A bar at the end goes back as far as possible, and hangs over then.
    Arrange(*top, 500, 300);
    CHECK(c.Place() == CRect(302, -2, 502, 22));
    Arrange(*top, 300, 300);
    CHECK(c.Place() == CRect(218, -2, 418, 22) && Holds(top, "|1 2 3|"));
    // Without any space for its beginning it gets a row, also by a mere query.
    CHECK(Arrange(*top, 150, 300, false) == CSize(150, 50) && Holds(top, "|1 2|3|"));
    CHECK(c.Place() == CRect(218, -2, 418, 22));
    Arrange(*top, 150, 300);
    CHECK(c.Place() == CRect(-2, 26, 198, 50) && b.Place() == CRect(96, -2, 216, 24));
    Arrange(*top, 500, 300);
    CHECK(Holds(top, "|1 2|3|"));

    // Columns at the left. This dock bar has two borders along them.
    left->DockControlBar(&a);
    CHECK(Holds(top, "|2|3|") && Holds(left, "|1|") && (a.m_dwStyle & CBRS_ALIGN_ANY) == CBRS_ALIGN_LEFT);
    CHECK(Arrange(*left, 300, 300) == CSize(26, 300) && a.Place() == CRect(-2, -2, 28, 98));
    left->DockControlBar(&b, Screen(*left, CRect(0, 180, 26, 300)));
    CHECK(Holds(left, "|1 2|"));
    CHECK(Arrange(*left, 300, 250, true, FALSE) == CSize(26, 250) && b.Place() == CRect(-2, 128, 24, 248));
    Arrange(*left, 300, 102);
    CHECK(Holds(left, "|1|2|") && b.Place() == CRect(26, -2, 52, 118));
}

void CheckFloating() {
    Frame frame;
    frame.Open();
    CDockBar* top = frame.Side(AFX_IDW_DOCKBAR_TOP);
    CDockBar* left = frame.Side(AFX_IDW_DOCKBAR_LEFT);
    Bar a(1, 100, 30), b(2, 120, 26), c(3, 80, 40);
    a.Open(&frame);
    b.Open(&frame);
    c.Open(&frame);
    top->DockControlBar(&a);
    top->DockControlBar(&b);
    top->DockControlBar(&c);

    frame.FloatControlBar(&a, CPoint(50, 50));
    CDockBar* floating = a.m_pDockBar;
    CHECK(floating != top && floating->m_bFloating && a.IsFloating());
    CHECK(Holds(top, "|#1|2|3|") && Holds(floating, "|1|") && a.Place() == CRect(-2, -2, 98, 28));
    CHECK(top->FindBar(reinterpret_cast<CControlBar*>(1)) == 1 && top->FindBar(&a) == -1 && top->GetDockedCount() == 2);
    floating->DockControlBar(&b);
    CHECK(Holds(top, "|#1|#2|3|") && Holds(floating, "|1|2|"));
    CControlBarInfo info;
    top->GetBarInfo(&info);
    CHECK(info.m_bDockBar && info.m_bHorz && !info.m_bFloating && info.m_arrBarID.GetSize() == 7);
    CHECK(info.m_arrBarID[0] == 0 && info.m_arrBarID[1] == 0x10001 && info.m_arrBarID[3] == 0x10002 && info.m_arrBarID[5] == 3);

    // Back to the old place, or to a new one, or elsewhere.
    top->ReDockControlBar(&a);
    CHECK(Holds(top, "|1|#2|3|") && Holds(floating, "|2|") && !a.IsFloating());
    HWND window = floating->GetParentFrame()->m_hWnd;
    top->DockControlBar(&b);
    CHECK(Holds(top, "|1|3|2|") && !::IsWindow(window));    // The last bar takes the frame along.
    frame.FloatControlBar(&b, CPoint(50, 50));
    left->DockControlBar(&b);
    CHECK(Holds(top, "|1|3|#2|") && Holds(left, "|2|"));

    // A frame without visible bars is hidden.
    frame.FloatControlBar(&a, CPoint(50, 50));
    floating = a.m_pDockBar;
    floating->DockControlBar(&c);
    a.ShowWindow(SW_HIDE);
    left->DockControlBar(&c);
    CHECK(::IsWindow(floating->m_hWnd) && !floating->GetParentFrame()->IsWindowVisible());

    // The last argument: 1 leaves a place holder, -1 the array as it is.
    left->RemoveControlBar(&c, -1, 1);
    CHECK(Holds(left, "|2|#3|"));
    c.m_pDockBar = nullptr;
    c.SetParent(&frame);
    left->DockControlBar(&c);
    CHECK(Holds(left, "|2|3|"));
    top->m_arrBars.InsertAt(1, &c);
    top->m_arrBars.InsertAt(1, reinterpret_cast<void*>(3));
    top->RemoveControlBar(&c, -1, -1);
    CHECK(Holds(top, "|#3 #1|#3|#2|"));
    top->RemovePlaceHolder(&c);
    top->RemovePlaceHolder(reinterpret_cast<CControlBar*>(3));
    CHECK(Holds(top, "|#1|#2|"));
}

void CheckState() {
    Frame frame;
    frame.Open();
    CDockBar* top = frame.Side(AFX_IDW_DOCKBAR_TOP);
    CDockBar* left = frame.Side(AFX_IDW_DOCKBAR_LEFT);
    CDockBar* bottom = frame.Side(AFX_IDW_DOCKBAR_BOTTOM);
    Bar a(1, 100, 30), b(2, 120, 26), c(3, 80, 40), d(4, 60, 22);
    for (Bar* bar : {&a, &b, &c, &d}) {
        bar->Open(&frame);
        top->DockControlBar(bar);
    }

    {
        // Unknown bars become empty rows, and other bars stay at the end.
        CControlBarInfo info;
        Fill(info, {0, 3, 1, 0, 0x10009, 77, 0, 0, 0});
        top->SetBarInfo(&info, &frame);
        CHECK(Holds(top, "|3 1|#9||2|4|"));
        CString title;
        top->GetWindowText(title);
        CHECK(title == L"bar 3");
    }
    {
        CControlBarInfo info;
        Fill(info, {0, 1, 0, 4, 0});
        bottom->SetBarInfo(&info, &frame);
        CHECK(Holds(bottom, "|1|4|") && Holds(top, "|3|#9||2|"));
        CHECK(a.GetParent() == bottom && a.m_pDockBar == bottom && (a.m_dwStyle & CBRS_ALIGN_ANY) == CBRS_ALIGN_BOTTOM);
    }

    left->DockControlBar(&c);
    frame.RecalcLayout();
    frame.FloatControlBar(&b, CPoint(60, 60));
    CDockState state;
    frame.GetDockState(state);
    frame.RecalcLayout();
    const CRect first = a.Place(), second = c.Place();

    frame.DockControlBar(&a, AFX_IDW_DOCKBAR_RIGHT);
    frame.DockControlBar(&b, AFX_IDW_DOCKBAR_RIGHT);
    frame.DockControlBar(&c, AFX_IDW_DOCKBAR_RIGHT);
    frame.RecalcLayout();
    CHECK(Holds(frame.Side(AFX_IDW_DOCKBAR_RIGHT), "|1|2|3|"));
    frame.SetDockState(state);
    frame.RecalcLayout();
    CHECK(Holds(top, "|#9||#2|") && Holds(left, "|3|") && Holds(bottom, "|1|4|"));
    CHECK(b.IsFloating() && Holds(b.m_pDockBar, "|2|") && Holds(frame.Side(AFX_IDW_DOCKBAR_RIGHT), "|"));
    CHECK(a.Place() == first && c.Place() == second);

    left->ShowAll(FALSE);
    CHECK(!c.IsVisible());
    frame.RecalcLayout();
    CHECK(!c.IsWindowVisible());
    left->ShowAll(TRUE);
    frame.RecalcLayout();
    CHECK(c.IsWindowVisible());
}

int Run() {
    CheckEmpty();
    CheckRows();
    CheckSpace();
    CheckFloating();
    CheckState();
    std::puts("dock bars passed");
    return 0;
}
}

CWinApp app;

int main() {
    std::setvbuf(stdout, nullptr, _IONBF, 0);
    if (!AfxWinInit(::GetModuleHandleW(nullptr), nullptr, ::GetCommandLineW(), SW_SHOW)) return 1;
    const int result = dock_bar::Run();
    ::TerminateProcess(::GetCurrentProcess(), result);
}
