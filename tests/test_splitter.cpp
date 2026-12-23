// Splitter windows: layout, splitting and deleting, tracking, shared scroll bars and the
// order of the calls that a program can override. Runs against either library.
#include <afxwin.h>
#include <afxext.h>
#include <afxpriv.h>

#include <cstdio>
#include <string>

namespace test {
#define CHECK(test) do { if (!(test)) { std::printf("failed line %d: %s\n", __LINE__, #test); ::TerminateProcess(::GetCurrentProcess(), 1); } } while (0)

CWinApp app;
std::string calls;

bool Took(const char* expected) {
    const std::string got = calls;
    calls.clear();
    if (got == expected) return true;
    std::printf("got \"%s\"\n", got.c_str());
    return false;
}

class Pane : public CScrollView {
    DECLARE_DYNCREATE(Pane)
public:
    static bool fail;
    BOOL Create(LPCTSTR cls, LPCTSTR title, DWORD style, const RECT& rect, CWnd* parent, UINT id, CCreateContext* context) override {
        last = context->m_pLastView;
        return !fail && CScrollView::Create(cls, title, style, rect, parent, id, context);
    }
    void OnInitialUpdate() override {
        SetScrollSizes(MM_TEXT, CSize(2000, 2000));
        CScrollView::OnInitialUpdate();
        ++updates;
    }
    void OnDraw(CDC*) override {}
    CView* last = nullptr;
    int updates = 0;
};
IMPLEMENT_DYNCREATE(Pane, CScrollView)
bool Pane::fail = false;

class Splitter : public CSplitterWnd {
public:
    using CSplitterWnd::m_bTracking;
    using CSplitterWnd::m_cxBorderShare;
    using CSplitterWnd::m_cxSplitter;
    using CSplitterWnd::m_cxSplitterGap;
    using CSplitterWnd::m_htTrack;
    using CSplitterWnd::m_nMaxRows;
    using CSplitterWnd::m_pColInfo;
    using CSplitterWnd::m_pRowInfo;
    using CSplitterWnd::m_rectTracker;
    using CSplitterWnd::m_rectTracker2;
    using CSplitterWnd::splitBorder;
    using CSplitterWnd::splitBox;
    using CSplitterWnd::GetSizingParent;
    using CSplitterWnd::OnDraw;

    BOOL CreateView(int row, int col, CRuntimeClass* type, SIZE size, CCreateContext* context) override { Note("view", row * 10 + col); return CSplitterWnd::CreateView(row, col, type, size, context); }
    void RecalcLayout() override { Note("layout"); CSplitterWnd::RecalcLayout(); }
    BOOL CreateScrollBarCtrl(DWORD style, UINT id) override { Note("bar", id - AFX_IDW_HSCROLL_FIRST); return !failBars && CSplitterWnd::CreateScrollBarCtrl(style, id); }
    void DeleteView(int row, int col) override { Note("delete", row * 10 + col); CSplitterWnd::DeleteView(row, col); }
    BOOL SplitRow(int before) override { Note("splitrow", before); return CSplitterWnd::SplitRow(before); }
    BOOL SplitColumn(int before) override { Note("splitcolumn", before); return CSplitterWnd::SplitColumn(before); }
    void DeleteRow(int row) override { Note("deleterow", row); CSplitterWnd::DeleteRow(row); }
    void DeleteColumn(int col) override { Note("deletecolumn", col); CSplitterWnd::DeleteColumn(col); }
    void SetActivePane(int row, int col, CWnd* pane) override { Note("activate", row * 10 + col); CSplitterWnd::SetActivePane(row, col, pane); }
    int HitTest(CPoint point) const override { return CSplitterWnd::HitTest(point); }
    void GetHitRect(int hit, CRect& rect) override { Note("rect", hit); CSplitterWnd::GetHitRect(hit, rect); }
    void StartTracking(int hit) override { Note("start", hit); CSplitterWnd::StartTracking(hit); }
    void StopTracking(BOOL accept) override { Note("stop", accept); CSplitterWnd::StopTracking(accept); }
    void TrackRowSize(int y, int row) override { Note("trackrow", y); CSplitterWnd::TrackRowSize(y, row); }
    void TrackColumnSize(int x, int col) override { Note("trackcolumn", x); CSplitterWnd::TrackColumnSize(x, col); }
    void OnInvertTracker(const CRect& rect) override { Note("invert"); CSplitterWnd::OnInvertTracker(rect); }
    void SetSplitCursor(int hit) override { Note("cursor", hit); CSplitterWnd::SetSplitCursor(hit); }
    void OnDrawSplitter(CDC* dc, ESplitType type, const CRect& rect) override {
        if (dc) ++drawn[type];
        CSplitterWnd::OnDrawSplitter(dc, type, rect);
    }

    CRect Rect(int id) {
        CRect rect(0, 0, 0, 0);
        if (CWnd* child = GetDlgItem(id)) child->GetWindowRect(rect);
        ScreenToClient(rect);
        return rect;
    }
    Pane* View(int row, int col) { return static_cast<Pane*>(GetPane(row, col)); }
    void Note(const char* name, int value = -1) const {
        if (!noted) return;
        calls += name;
        if (value != -1) calls += std::to_string(value);
        calls += ' ';
    }
    bool noted = false, failBars = false;
    int drawn[4] = {};
};

struct Frame : CFrameWnd {
    void PostNcDestroy() override {}
    BOOL OnCommand(WPARAM wp, LPARAM lp) override { return LOWORD(wp) == 77 ? ++commands != 0 : CFrameWnd::OnCommand(wp, lp); }
    BOOL OnNotify(WPARAM wp, LPARAM lp, LRESULT* result) override {
        if (wp != 77) return CFrameWnd::OnNotify(wp, lp, result);
        *result = 55;
        return TRUE;
    }
    int commands = 0;
};

void CreateDynamic(Splitter& splitter, Frame& frame, int rows, int cols) {
    CCreateContext context;
    context.m_pNewViewClass = RUNTIME_CLASS(Pane);
    CHECK(splitter.Create(&frame, rows, cols, CSize(30, 20), &context));
    splitter.View(0, 0)->SendMessage(WM_INITIALUPDATE);
    splitter.MoveWindow(0, 0, 400, 300);
}

void CheckLayout(Frame& frame) {
    Splitter splitter;
    CHECK(splitter.CreateStatic(&frame, 3, 2) && splitter.GetRowCount() == 3 && splitter.GetColumnCount() == 2);
    for (int i = 0; i < 6; ++i) CHECK(splitter.CreateView(i / 2, i % 2, RUNTIME_CLASS(Pane), CSize(50, 40), nullptr));
    CHECK(splitter.View(2, 1)->updates == 1 && !splitter.GetPane(3, 0));
    splitter.MoveWindow(0, 0, 200, 200);
    CHECK(splitter.Rect(splitter.IdFromRowCol(1, 1)) == CRect(59, 49, 198, 89));
    // The part where the space runs out gets the rest.
    const auto sizes = [&](int total, int ideal, int minimum) {
        for (int i = 0; i < 3; ++i) splitter.SetRowInfo(i, ideal, minimum);
        splitter.MoveWindow(0, 0, 200, total + 4, FALSE);
        splitter.RecalcLayout();
        char text[60];
        std::snprintf(text, sizeof text, "%d %d %d", splitter.m_pRowInfo[0].nCurSize, splitter.m_pRowInfo[1].nCurSize, splitter.m_pRowInfo[2].nCurSize);
        return std::string(text);
    };
    CHECK(sizes(47, 40, 0) == "42 0 0" && sizes(48, 40, 0) == "40 1 0" && sizes(5, 40, 0) == "5 0 0" && sizes(6, 40, 0) == "1 0 0");
    CHECK(sizes(56, 40, 10) == "51 0 0" && sizes(57, 40, 10) == "40 5 0" && sizes(154, 40, 10) == "40 40 60");
    CHECK(sizes(154, 10, 20) == "0 0 140");
    int size, minimum;
    splitter.GetRowInfo(0, size, minimum);
    CHECK(size == 0 && minimum == 20 && splitter.m_pRowInfo[0].nIdealSize == 0 && splitter.m_pRowInfo[2].nIdealSize == 10);

    CHECK(!splitter.GetScrollStyle());
    splitter.SetScrollStyle(WS_HSCROLL | WS_VSCROLL | WS_BORDER);
    CHECK(splitter.GetScrollStyle() == (WS_HSCROLL | WS_VSCROLL) && splitter.GetDlgItem(AFX_IDW_SIZE_BOX));
    splitter.SetScrollStyle(WS_VSCROLL);
    CHECK(!splitter.GetDlgItem(AFX_IDW_SIZE_BOX) && !(splitter.GetDlgItem(AFX_IDW_HSCROLL_FIRST)->GetStyle() & WS_VISIBLE));

    // Create reports what fails.
    Splitter other;
    Pane::fail = true;
    CHECK(other.CreateStatic(&frame, 1, 1) && !other.CreateView(0, 0, RUNTIME_CLASS(Pane), CSize(9, 8), nullptr) && other.m_pRowInfo[0].nIdealSize == 8);
    CHECK(!other.CreateView(0, 0, RUNTIME_CLASS(CSplitterWnd), CSize(9, 8), nullptr));
    Pane::fail = false;
    Splitter bars;
    bars.failBars = true;
    CHECK(!bars.CreateStatic(&frame, 1, 1, WS_CHILD | WS_VSCROLL) && !bars.m_hWnd);
}

void CheckSplitting(Frame& frame) {
    Splitter splitter;
    CreateDynamic(splitter, frame, 3, 3);
    CHECK(splitter.Rect(AFX_IDW_VSCROLL_FIRST).top == 9 && splitter.Rect(AFX_IDW_HSCROLL_FIRST).left == 9);
    auto* first = splitter.View(0, 0);
    splitter.SetActivePane(0, 0, nullptr);
    CHECK(frame.GetActiveView() == first);

    splitter.noted = true;
    CHECK(splitter.SplitRow(100) && Took("splitrow100 bar17 view10 layout "));
    CHECK(splitter.m_pRowInfo[0].nCurSize == 98 && splitter.View(1, 0)->last == first && splitter.View(1, 0)->updates == 1);
    CHECK(splitter.SplitColumn(150) && Took("splitcolumn150 bar1 view1 view11 layout "));
    CHECK(!splitter.SplitRow(21) && !splitter.SplitRow(170) && Took("splitrow21 splitrow170 "));
    Pane::fail = true;
    CHECK(!splitter.SplitRow(60) && Took("splitrow60 bar18 view20 ") && splitter.GetRowCount() == 2 && !splitter.GetDlgItem(AFX_IDW_VSCROLL_FIRST + 2));
    Pane::fail = false;

    // The parts behind a deleted one move up, and the active pane is never deleted.
    auto* below = splitter.View(1, 0);
    splitter.DeleteRow(0);
    CHECK(Took("deleterow0 activate10 delete0 delete1 layout ") && splitter.View(0, 0) == below && frame.GetActiveView() == below);
    CHECK(splitter.GetRowCount() == 1 && !splitter.GetDlgItem(AFX_IDW_VSCROLL_FIRST + 1));
    int row, col;
    CHECK(splitter.GetActivePane(&row, &col) == below && row == 0 && col == 0);
    splitter.ActivateNext();
    CHECK(Took("activate1 ") && splitter.CanActivateNext());
    frame.SetActiveView(nullptr);
    frame.SetFocus();
    CHECK(!splitter.GetActivePane(&row, &col) && row == -1 && col == -1);
}

void CheckTracking(Frame& frame) {
    Splitter splitter;
    CreateDynamic(splitter, frame, 3, 3);
    const auto mouse = [&](UINT message, int x, int y) { splitter.SendMessage(message, message == WM_LBUTTONUP ? 0 : MK_LBUTTON, MAKELPARAM(x, y)); };
    CHECK(splitter.HitTest(CPoint(385, 5)) == 1 && splitter.HitTest(CPoint(5, 285)) == 2 && splitter.HitTest(CPoint(385, 8)) == 0);
    CRect rect;
    splitter.GetHitRect(1, rect);
    CHECK(rect == CRect(2, 2, 398, 6));
    splitter.SetActivePane(0, 0, nullptr);
    splitter.noted = true;

    mouse(WM_LBUTTONDOWN, 385, 4);
    CHECK(Took("start1 rect1 invert cursor1 ") && splitter.m_bTracking && splitter.m_htTrack == 1 && ::GetFocus() == splitter.m_hWnd);
    mouse(WM_MOUSEMOVE, 385, 100);
    CHECK(Took("invert invert ") && splitter.m_rectTracker == CRect(2, 98, 398, 102));
    mouse(WM_LBUTTONUP, 385, 100);
    CHECK(Took("stop1 invert splitrow97 bar17 view10 layout activate-11 ") && !splitter.m_bTracking && ::GetFocus() == splitter.GetPane(0, 0)->m_hWnd);
    CHECK(splitter.HitTest(CPoint(20, 97)) == 101 && splitter.HitTest(CPoint(20, 103)) == 101 && splitter.HitTest(CPoint(20, 104)) == 0);
    CHECK(splitter.SplitColumn(100) && splitter.HitTest(CPoint(103, 100)) == 301 && splitter.HitTest(CPoint(103, 5)) == 201);
    calls.clear();

    // The keys move the mouse, which moves the tracker.
    CHECK(splitter.DoKeyboardSplit() && Took("start301 rect101 rect201 invert invert cursor301 "));
    POINT cursor;
    ::GetCursorPos(&cursor);
    const LONG x = cursor.x;
    splitter.SendMessage(WM_KEYDOWN, VK_RIGHT);
    ::GetCursorPos(&cursor);
    CHECK(cursor.x == x + 16);
    splitter.SendMessage(WM_KEYDOWN, VK_ESCAPE);
    CHECK(Took("stop0 invert invert activate-11 "));

    // A part below its minimum disappears.
    mouse(WM_LBUTTONDOWN, 20, 100);
    mouse(WM_MOUSEMOVE, 20, 290);
    calls.clear();
    mouse(WM_LBUTTONUP, 20, 290);
    CHECK(Took("stop1 invert trackrow276 deleterow1 delete10 delete11 layout layout activate-11 ") && splitter.GetRowCount() == 1);
    mouse(WM_LBUTTONDBLCLK, 385, 4);
    CHECK(Took("stop0 splitrow139 bar17 view10 view11 layout ") && splitter.GetRowCount() == 2);
    splitter.SetActivePane(1, 0, nullptr);
    calls.clear();
    mouse(WM_LBUTTONDBLCLK, 20, 142);
    CHECK(Took("stop0 deleterow0 delete0 delete1 layout "));
    mouse(WM_LBUTTONDOWN, 103, 20);
    calls.clear();
    splitter.SendMessage(WM_CANCELMODE);
    CHECK(Took("stop0 invert activate-11 ") && splitter.GetColumnCount() == 2);
}

void CheckDrawing(Frame& frame) {
    Splitter splitter;
    CreateDynamic(splitter, frame, 3, 3);
    CHECK(splitter.SplitRow(80) && splitter.SplitColumn(80));
    CClientDC dc(&splitter);
    splitter.OnDraw(&dc);
    CHECK(splitter.drawn[0] == 2 && splitter.drawn[1] == 2 && splitter.drawn[2] == 0 && splitter.drawn[3] == 4);
    CDC memory;
    CHECK(memory.CreateCompatibleDC(&dc));
    CBitmap bitmap;
    CHECK(bitmap.CreateCompatibleBitmap(&dc, 20, 20));
    CBitmap* old = memory.SelectObject(&bitmap);
    memory.FillSolidRect(0, 0, 20, 20, RGB(1, 2, 3));
    splitter.OnDrawSplitter(&memory, Splitter::splitBorder, CRect(2, 2, 14, 12));
    CHECK(memory.GetPixel(2, 5) == ::GetSysColor(COLOR_BTNSHADOW) && memory.GetPixel(13, 5) == ::GetSysColor(COLOR_BTNHIGHLIGHT));
    CHECK(memory.GetPixel(3, 5) == ::GetSysColor(COLOR_WINDOWFRAME) && memory.GetPixel(5, 5) == RGB(1, 2, 3));
    splitter.OnDrawSplitter(&memory, Splitter::splitBox, CRect(2, 2, 14, 12));
    CHECK(memory.GetPixel(13, 5) == ::GetSysColor(COLOR_WINDOWFRAME) && memory.GetPixel(12, 5) == ::GetSysColor(COLOR_BTNSHADOW));
    memory.SelectObject(old);
}

void CheckMessages(Frame& frame) {
    Splitter splitter;
    CreateDynamic(splitter, frame, 2, 2);
    CHECK(splitter.SplitRow(100) && splitter.SplitColumn(150));
    // Panes at a shared scroll bar move together.
    CWnd* bar = splitter.GetDlgItem(AFX_IDW_VSCROLL_FIRST);
    splitter.SendMessage(WM_VSCROLL, SB_LINEDOWN, reinterpret_cast<LPARAM>(bar->m_hWnd));
    const int y = splitter.View(0, 0)->GetDeviceScrollPosition().y;
    CHECK(y > 0 && splitter.View(0, 1)->GetDeviceScrollPosition().y == y && ::GetScrollPos(bar->m_hWnd, SB_CTL) == y);
    CHECK(splitter.View(1, 0)->GetDeviceScrollPosition().y == 0);
    CHECK(splitter.SendMessage(WM_MOUSEWHEEL, MAKEWPARAM(0, -WHEEL_DELTA), 0) == TRUE);
    const int wheel = splitter.View(1, 0)->GetDeviceScrollPosition().y;
    CHECK(wheel > 0 && splitter.View(1, 1)->GetDeviceScrollPosition().y == wheel);
    CHECK(splitter.View(0, 0)->GetDeviceScrollPosition().y == y + wheel && splitter.View(0, 1)->GetDeviceScrollPosition().y == y + wheel);

    splitter.SendMessage(WM_COMMAND, 77);
    NMHDR header = {splitter.m_hWnd, 77, 5};
    CHECK(frame.commands == 1 && splitter.SendMessage(WM_NOTIFY, 77, reinterpret_cast<LPARAM>(&header)) == 55);
    CHECK(splitter.SendMessage(WM_SETCURSOR, reinterpret_cast<WPARAM>(splitter.m_hWnd), MAKELPARAM(HTCLIENT, WM_MOUSEMOVE)) == TRUE);

    // The box in the corner of the frame sizes the frame.
    CHECK(!splitter.GetSizingParent() && !(splitter.GetDlgItem(AFX_IDW_SIZE_BOX)->GetStyle() & SBS_SIZEGRIP));
    CRect client;
    frame.GetClientRect(client);
    splitter.MoveWindow(client);
    CHECK(splitter.GetSizingParent() == &frame && (splitter.GetDlgItem(AFX_IDW_SIZE_BOX)->GetStyle() & SBS_SIZEGRIP));

    // The parent of a splitter loses its sunken edge.
    CWnd parent;
    CHECK(parent.CreateEx(WS_EX_CLIENTEDGE, AfxRegisterWndClass(0), nullptr, WS_CHILD, CRect(0, 0, 50, 50), &frame, 5));
    Splitter inner;
    CHECK(inner.CreateStatic(&parent, 1, 1) && !(parent.GetExStyle() & WS_EX_CLIENTEDGE));
}

// Panes of a row or column share a scroll bar and scroll together.
void CheckSharedScrolling(CFrameWnd& frame) {
    CCreateContext context;
    context.m_pNewViewClass = RUNTIME_CLASS(Pane);
    Splitter splitter;
    CHECK(splitter.Create(&frame, 2, 2, CSize(10, 10), &context));
    splitter.SetWindowPos(nullptr, 0, 0, 400, 300, 0);
    CHECK(splitter.SplitRow(120) && splitter.SplitColumn(150));
    auto position = [&](int row, int column) {
        return static_cast<Pane*>(splitter.GetPane(row, column))->GetScrollPosition();
    };
    for (int row = 0; row < 2; ++row)
        for (int column = 0; column < 2; ++column)
            static_cast<Pane*>(splitter.GetPane(row, column))->SetScrollSizes(MM_TEXT, CSize(2000, 2000));
    CHECK(splitter.DoScrollBy(static_cast<CView*>(splitter.GetPane(0, 0)), CSize(57, 33), TRUE));
    CHECK(position(0, 0) == CPoint(57, 33) && position(0, 1) == CPoint(0, 33));
    CHECK(position(1, 0) == CPoint(57, 0) && position(1, 1) == CPoint(0, 0));
    CHECK(splitter.DoScrollBy(static_cast<CView*>(splitter.GetPane(1, 1)), CSize(5, 6), TRUE));
    CHECK(position(0, 0) == CPoint(57, 33) && position(0, 1) == CPoint(5, 33));
    CHECK(position(1, 0) == CPoint(57, 6) && position(1, 1) == CPoint(5, 6));
}

// Some panes cover the border of the splitter.
void CheckNesting(CFrameWnd& frame) {
    CCreateContext context;
    Splitter outer, inner;
    CHECK(outer.CreateStatic(&frame, 2, 1));
    CHECK(inner.CreateStatic(&outer, 1, 2, WS_CHILD | WS_VISIBLE, outer.IdFromRowCol(0, 0)));
    CHECK(inner.CreateView(0, 0, RUNTIME_CLASS(Pane), CSize(150, 100), &context));
    CHECK(inner.CreateView(0, 1, RUNTIME_CLASS(Pane), CSize(100, 100), &context));
    CHECK(outer.CreateView(1, 0, RUNTIME_CLASS(Pane), CSize(100, 100), &context));
    outer.SetRowInfo(0, 120, 10);
    outer.SetWindowPos(nullptr, 0, 0, 400, 300, 0);
    CRect nested, plain;
    inner.GetWindowRect(nested);
    outer.GetPane(1, 0)->GetWindowRect(plain);
    outer.ScreenToClient(nested);
    outer.ScreenToClient(plain);
    CHECK(nested == CRect(0, 0, 400, 124) && plain == CRect(2, 129, 398, 298));

    // A pane with a sunken edge does the same.
    outer.GetPane(1, 0)->ModifyStyleEx(0, WS_EX_CLIENTEDGE);
    outer.RecalcLayout();
    outer.GetPane(1, 0)->GetWindowRect(plain);
    outer.ScreenToClient(plain);
    CHECK(plain == CRect(0, 127, 400, 300));
}
}
using namespace test;

int main() {
    setvbuf(stdout, nullptr, _IONBF, 0);
    CHECK(AfxWinInit(::GetModuleHandle(nullptr), nullptr, ::GetCommandLine(), SW_SHOW));
    Frame frame;
    CHECK(frame.Create(nullptr, L"Splitter", WS_OVERLAPPEDWINDOW, CRect(0, 0, 600, 500)));
    app.m_pMainWnd = &frame;
    frame.ShowWindow(SW_SHOW);
    CheckLayout(frame);
    CheckSplitting(frame);
    CheckTracking(frame);
    CheckDrawing(frame);
    CheckMessages(frame);
    CheckNesting(frame);
    CheckSharedScrolling(frame);
    frame.DestroyWindow();
    app.m_pMainWnd = nullptr;
    std::puts("splitter windows ok");
    ::TerminateProcess(::GetCurrentProcess(), 0);
}
