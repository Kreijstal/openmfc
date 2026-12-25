// CDockContext: dragging toolbars and dialog bars with the mouse, floating,
// docking at each side, the keys, resizing a floating toolbar and double
// clicks. Runs against either library.
#include <afxwin.h>
#include <afxext.h>
#include <afxcmn.h>
#include <afxpriv.h>

#include <cstdio>
#include <vector>

namespace {
#define CHECK(test) do { if (!(test)) { std::printf("failed line %d: %s\n", __LINE__, #test); ::TerminateProcess(::GetCurrentProcess(), 1); } } while (0)

class App : public CWinApp {} app;

class Frame : public CFrameWnd {
public:
    void PostNcDestroy() override {}
};

class ToolBar : public CToolBar {
public:
    void Make(CFrameWnd& frame, UINT id, DWORD style, int buttons = 5) {
        static const UINT ids[] = {100, 101, ID_SEPARATOR, 102, 103, 104, ID_SEPARATOR, 105, 106, 107};
        CHECK(CreateEx(&frame, TBSTYLE_FLAT, WS_CHILD | WS_VISIBLE | style, CRect(6, 1, 6, 1), id));
        CBitmap images;
        CHECK(images.CreateBitmap(16 * 8, 15, 1, 1, nullptr));
        CHECK(SetBitmap(static_cast<HBITMAP>(images.Detach())));
        CHECK(SetButtons(ids, buttons));
        EnableDocking(CBRS_ALIGN_ANY | (style & CBRS_FLOAT_MULTI));
    }
};

// The messages of a drag. The hook gives them their mouse position and drops
// the messages of the real mouse.
struct Step {
    UINT message;
    WPARAM key;
    CPoint point;
};
std::vector<Step> script;
size_t played = 0;
constexpr LPARAM scripted = 0x1234;

LRESULT CALLBACK MouseHook(int code, WPARAM wp, LPARAM lp) {
    auto* message = reinterpret_cast<MSG*>(lp);
    if (code == HC_ACTION && wp == PM_REMOVE && !script.empty()) {
        const bool mine = message->lParam == scripted;
        if (mine && played < script.size()) message->pt = script[played++].point;
        else if (message->message >= WM_MOUSEFIRST && message->message <= WM_MOUSELAST) message->message = WM_NULL;
    }
    return ::CallNextHookEx(nullptr, code, wp, lp);
}

void Pump() {
    MSG message;
    while (::PeekMessageW(&message, nullptr, 0, 0, PM_REMOVE)) ::DispatchMessageW(&message);
}

void Prepare(HWND window, const std::vector<Step>& steps) {
    Pump();
    ::ReleaseCapture();
    script = steps;
    played = 0;
    for (const Step& step : steps) ::PostMessageW(window, step.message, step.key, scripted);
}

void Finish() {
    CHECK(!::GetCapture());
    script.clear();
    Pump();
}

Step Move(CPoint point) { return {WM_MOUSEMOVE, MK_LBUTTON, point}; }
Step Release(CPoint point) { return {WM_LBUTTONUP, 0, point}; }
Step Press(UINT key) { return {WM_KEYDOWN, key, CPoint(0, 0)}; }
Step Let(UINT key) { return {WM_KEYUP, key, CPoint(0, 0)}; }

CRect WindowRect(const CWnd& window) {
    CRect rect;
    window.GetWindowRect(&rect);
    return rect;
}

// Presses the button on the bar, two pixels from its corner, and plays the rest.
void Drag(CControlBar& bar, const std::vector<Step>& steps) {
    const CRect rect = WindowRect(bar);
    CPoint point(rect.left + 2, rect.top + 2);
    Prepare(bar, steps);
    bar.ScreenToClient(&point);
    bar.SendMessage(WM_LBUTTONDOWN, MK_LBUTTON, MAKELPARAM(point.x, point.y));
    Finish();
    bar.GetDockingFrame()->RecalcLayout();
}

UINT DockOf(const CControlBar& bar) { return bar.m_pDockBar ? bar.m_pDockBar->GetDlgCtrlID() : 0; }

void DoubleClick(CControlBar& bar) {
    const CRect rect = WindowRect(bar);
    CPoint point(rect.left + 2, rect.top + 2);
    bar.ScreenToClient(&point);
    bar.SendMessage(WM_LBUTTONDBLCLK, MK_LBUTTON, MAKELPARAM(point.x, point.y));
    bar.GetDockingFrame()->RecalcLayout();
    Pump();
}

void CreateFrame(Frame& frame) {
    CHECK(frame.Create(nullptr, L"docking", WS_OVERLAPPEDWINDOW, CRect(60, 60, 760, 560)));
    frame.EnableDocking(CBRS_ALIGN_ANY);
    frame.ShowWindow(SW_SHOWNOACTIVATE);
    Pump();
}

struct Places {
    explicit Places(CFrameWnd& frame) {
        CRect client;
        frame.GetClientRect(&client);
        frame.ClientToScreen(&client);
        middle = client.CenterPoint();
        top = CPoint(middle.x - 100, client.top + 1);
        bottom = CPoint(middle.x - 100, client.bottom - 3);
        left = CPoint(client.left + 1, middle.y - 60);
        right = CPoint(client.right - 3, middle.y - 60);
    }
    CPoint middle, top, bottom, left, right;
};

void NewContext(Frame& frame) {
    struct { DWORD style, floatStyle; } cases[] = {
        {CBRS_ALIGN_TOP, CBRS_ALIGN_TOP}, {CBRS_ALIGN_BOTTOM, CBRS_ALIGN_TOP}, {CBRS_ALIGN_RIGHT, CBRS_ALIGN_LEFT},
        {CBRS_ALIGN_TOP | CBRS_SIZE_DYNAMIC, CBRS_ALIGN_TOP | CBRS_SIZE_DYNAMIC},
        {CBRS_ALIGN_LEFT | CBRS_SIZE_DYNAMIC, CBRS_SIZE_DYNAMIC},
        {CBRS_ALIGN_LEFT | CBRS_FLOAT_MULTI, CBRS_ALIGN_LEFT | CBRS_FLOAT_MULTI}
    };
    ToolBar bar;
    bar.Make(frame, 400, CBRS_TOP);
    for (const auto& test : cases) {
        bar.m_dwStyle = test.style;
        CDockContext context(&bar);
        CHECK(context.m_pBar == &bar && context.m_pDockSite == &frame && !context.m_pDC);
        CHECK(context.m_dwMRUFloatStyle == test.floatStyle);
        CHECK(context.m_uMRUDockID == 0 && context.m_rectMRUDockPos.IsRectNull());
        CHECK(context.m_ptMRUFloatPos == CPoint(CW_USEDEFAULT, 0));
    }
    CDockContext* context = bar.m_pDockContext;
    bar.EnableDocking(CBRS_ALIGN_TOP);
    CHECK(bar.m_pDockContext == context && bar.m_dwDockStyle == CBRS_ALIGN_TOP);
    bar.DestroyWindow();
}

void DragToEachSide(Frame& frame, DWORD sizeStyle) {
    ToolBar bar;
    bar.Make(frame, 400, CBRS_TOP | sizeStyle);
    frame.DockControlBar(&bar);
    frame.RecalcLayout();
    CDockContext& context = *bar.m_pDockContext;
    const Places to(frame);

    Drag(bar, {Move(to.middle), Release(to.middle)});
    CHECK(bar.IsFloating() && context.m_uMRUDockID == 0);
    CHECK(WindowRect(*bar.GetParentFrame()).TopLeft() == context.m_ptMRUFloatPos);
    CHECK(WindowRect(bar).PtInRect(to.middle));

    struct { CPoint point; UINT dock; DWORD align; } sides[] = {
        {to.bottom, AFX_IDW_DOCKBAR_BOTTOM, CBRS_ALIGN_BOTTOM}, {to.right, AFX_IDW_DOCKBAR_RIGHT, CBRS_ALIGN_RIGHT},
        {to.left, AFX_IDW_DOCKBAR_LEFT, CBRS_ALIGN_LEFT}, {to.top, AFX_IDW_DOCKBAR_TOP, CBRS_ALIGN_TOP}
    };
    for (const auto& side : sides) {
        Drag(bar, {Move(to.middle), Move(side.point), Release(side.point)});
        CHECK(!bar.IsFloating() && DockOf(bar) == side.dock && context.m_uMRUDockID == side.dock);
        CHECK((bar.m_dwStyle & CBRS_ALIGN_ANY) == side.align);
        const CRect rect = WindowRect(bar);
        CHECK((rect.Width() > rect.Height()) == ((side.align & CBRS_ORIENT_HORZ) != 0));
    }

    // Two double clicks bring it back to the same place.
    const CRect docked = WindowRect(bar);
    const CPoint floating = context.m_ptMRUFloatPos;
    DoubleClick(bar);
    CHECK(bar.IsFloating() && WindowRect(*bar.GetParentFrame()).TopLeft() == floating);
    DoubleClick(bar);
    CHECK(!bar.IsFloating() && DockOf(bar) == AFX_IDW_DOCKBAR_TOP && WindowRect(bar) == docked);
    bar.DestroyWindow();
}

void Keys(Frame& frame) {
    ToolBar bar;
    bar.Make(frame, 400, CBRS_TOP);
    frame.DockControlBar(&bar);
    frame.RecalcLayout();
    CDockContext& context = *bar.m_pDockContext;
    const Places to(frame);
    const CRect before = WindowRect(bar);

    // Escape and the right button leave the bar where it is.
    Drag(bar, {Move(to.middle), Press(VK_ESCAPE)});
    CHECK(played == 2 && !bar.IsFloating() && WindowRect(bar) == before && !context.m_pDC);
    Drag(bar, {Move(to.middle), {WM_RBUTTONDOWN, MK_RBUTTON, to.middle}});
    CHECK(!bar.IsFloating() && WindowRect(bar) == before);

    // Control keeps the bar from docking while it is down.
    Drag(bar, {Move(to.middle), Move(to.bottom), Press(VK_CONTROL), Release(to.bottom)});
    CHECK(bar.IsFloating() && context.m_bForceFrame && !context.m_dwOverDockStyle);
    Drag(bar, {Move(to.bottom), Press(VK_CONTROL), Let(VK_CONTROL), Release(to.bottom)});
    CHECK(DockOf(bar) == AFX_IDW_DOCKBAR_BOTTOM && !context.m_bForceFrame);

    // Shift turns it.
    Drag(bar, {Move(to.middle), Press(VK_SHIFT), Release(to.middle)});
    CHECK(bar.IsFloating() && context.m_dwMRUFloatStyle == CBRS_ALIGN_LEFT);
    CRect rect = WindowRect(bar);
    CHECK(rect.Height() > rect.Width());
    Drag(bar, {Move(to.middle), Press(VK_SHIFT), Release(to.middle)});
    rect = WindowRect(bar);
    CHECK(rect.Width() > rect.Height());

    // A bar that is allowed at two sides only floats at the others.
    bar.EnableDocking(CBRS_ALIGN_TOP | CBRS_ALIGN_BOTTOM);
    Drag(bar, {Move(to.middle), Move(to.left), Release(to.left)});
    CHECK(bar.IsFloating());
    bar.DestroyWindow();
}

// The outlines of a bar whose size depends on the way it is asked for.
class SizedBar : public ToolBar {
public:
    CSize CalcDynamicLayout(int length, DWORD mode) override {
        modes.push_back(mode);
        if (!fixedSizes) return ToolBar::CalcDynamicLayout(length, mode);
        if (mode & LM_VERTDOCK) return CSize(33, 91);
        return CSize(mode & LM_HORZDOCK ? 120 : 130, 31);
    }
    bool fixedSizes = false;
    std::vector<DWORD> modes;
};

void Outlines(Frame& frame) {
    for (DWORD style : {DWORD(CBRS_SIZE_DYNAMIC), DWORD(CBRS_SIZE_FIXED), DWORD(0)}) {
        SizedBar bar;
        bar.Make(frame, 400, CBRS_TOP | style);
        frame.DockControlBar(&bar);
        frame.RecalcLayout();
        Pump();
        CDockContext& context = *bar.m_pDockContext;
        const CRect rect = WindowRect(bar);
        const CPoint point(rect.left + 2, rect.top + 5);
        bar.fixedSizes = true;
        bar.modes.clear();
        Prepare(bar, {Press(VK_ESCAPE)});
        context.StartDrag(point);
        Finish();

        CHECK(context.m_bDragging && context.m_ptLast == point && (context.m_dwStyle & CBRS_ALIGN_TOP));
        CHECK(context.m_dwDockStyle == CBRS_ALIGN_ANY && !context.m_bFlip && !context.m_bForceFrame);
        CHECK(context.m_rectDragHorz.TopLeft() == rect.TopLeft());
        CHECK(context.m_rectDragVert.Size() == CSize(33, 91));
        // The frame needs the same space around each bar.
        const CSize border = context.m_rectFrameDragVert.Size() -
            (style & CBRS_SIZE_DYNAMIC ? CSize(130, 31) : CSize(33, 91));
        CHECK(border.cx >= 0 && border.cy > border.cx);
        if (style & CBRS_SIZE_DYNAMIC) {
            CHECK(bar.modes == (std::vector<DWORD>{LM_HORZ | LM_HORZDOCK, LM_VERTDOCK, LM_HORZ | LM_MRUWIDTH}));
            CHECK(context.m_rectDragHorz.Size() == CSize(120, 31));
            CHECK(context.m_rectFrameDragHorz == context.m_rectFrameDragVert);
        } else if (style & CBRS_SIZE_FIXED) {
            CHECK(bar.modes == (std::vector<DWORD>{LM_HORZ | LM_HORZDOCK, LM_VERTDOCK}));
            CHECK(context.m_rectDragVert.TopLeft() == rect.TopLeft());
            CHECK(context.m_rectFrameDragHorz.Size() == CSize(120, 31) + border);
        } else {
            CHECK(bar.modes == (std::vector<DWORD>{LM_VERTDOCK}));
            CHECK(context.m_rectDragHorz == rect);
            CHECK(context.m_rectDragVert.left == point.x - rect.Height() / 2);
            CHECK(context.m_rectFrameDragHorz.Size() == rect.Size() + border);
        }
        CHECK(context.m_sizeLast == CSize(0, 0));    // The outline is gone.
        bar.fixedSizes = false;
        bar.DestroyWindow();
    }
}

void DockStyles(Frame& frame) {
    ToolBar bar;
    bar.Make(frame, 400, CBRS_TOP);
    frame.DockControlBar(&bar);
    frame.RecalcLayout();
    CDockContext& context = *bar.m_pDockContext;
    const CRect left = WindowRect(*frame.GetControlBar(AFX_IDW_DOCKBAR_LEFT));
    const CRect top = WindowRect(*frame.GetControlBar(AFX_IDW_DOCKBAR_TOP));
    auto outlines = [&](CPoint horizontal, CPoint vertical) {
        context.m_rectDragHorz = CRect(horizontal, CSize(100, 26));
        context.m_rectDragVert = CRect(vertical, CSize(26, 100));
    };
    context.m_dwDockStyle = CBRS_ALIGN_ANY;
    context.m_dwStyle = CBRS_ALIGN_TOP;
    context.m_bFlip = FALSE;

    const CPoint atTop(top.left + 200, top.top + 2), atLeft(left.left - 5, left.CenterPoint().y);
    const CPoint nowhere(left.left + 200, left.CenterPoint().y);
    outlines(atTop, atLeft);
    CHECK(context.CanDock() == CBRS_ALIGN_TOP);
    CHECK(context.GetDockBar(CBRS_ALIGN_TOP) == frame.GetControlBar(AFX_IDW_DOCKBAR_TOP));
    CHECK(context.GetDockBar(CBRS_ALIGN_LEFT) == frame.GetControlBar(AFX_IDW_DOCKBAR_LEFT));
    CHECK(!context.GetDockBar(CBRS_ALIGN_BOTTOM));
    context.m_bFlip = TRUE;
    CHECK(context.CanDock() == CBRS_ALIGN_LEFT);
    context.m_bFlip = FALSE;

    // It turns at another side when both outlines touch it.
    outlines(atLeft, atLeft);
    CHECK(context.CanDock() == CBRS_ALIGN_LEFT);
    outlines(nowhere, atLeft);
    CHECK(!context.CanDock());
    context.m_dwDockStyle = CBRS_ALIGN_LEFT;
    CHECK(context.CanDock() == CBRS_ALIGN_LEFT);
    context.m_dwDockStyle = 0;
    CHECK(!context.CanDock());
    bar.DestroyWindow();
}

void Resize(Frame& frame) {
    ToolBar bar;
    bar.Make(frame, 400, CBRS_TOP | CBRS_SIZE_DYNAMIC, 10);
    frame.FloatControlBar(&bar, CPoint(200, 200));
    Pump();
    CDockContext& context = *bar.m_pDockContext;
    const CRect wide = WindowRect(bar);
    CRect outer = WindowRect(*bar.GetParentFrame());

    // Narrower, so the buttons need more rows.
    CPoint edge(outer.right - 1, wide.CenterPoint().y);
    CPoint target(wide.left + wide.Width() / 2, edge.y);
    Prepare(bar, {Move(target), Press(VK_ESCAPE)});
    context.StartResize(HTRIGHT, edge);
    Finish();
    CHECK(WindowRect(bar) == wide && context.m_nHitTest == HTRIGHT && !context.m_bDragging);
    CHECK(context.m_rectDragVert.Width() < wide.Width() && context.m_rectDragVert.Height() > wide.Height());

    Prepare(bar, {Move(target), Release(target)});
    context.StartResize(HTRIGHT, edge);
    Finish();
    const CRect narrow = WindowRect(bar);
    CHECK(narrow.Width() < wide.Width() && narrow.Height() > wide.Height());
    CHECK(WindowRect(*bar.GetParentFrame()).TopLeft() == outer.TopLeft());

    // From the left the right edge stays.
    outer = WindowRect(*bar.GetParentFrame());
    edge = CPoint(outer.left, narrow.CenterPoint().y);
    target = CPoint(edge.x - wide.Width(), edge.y);
    Prepare(bar, {Move(target), Release(target)});
    context.StartResize(HTLEFT, edge);
    Finish();
    CHECK(WindowRect(bar).Size() == wide.Size());
    CHECK(WindowRect(*bar.GetParentFrame()).right == outer.right);

    // Higher.
    outer = WindowRect(*bar.GetParentFrame());
    edge = CPoint(outer.CenterPoint().x, outer.bottom - 1);
    target = CPoint(edge.x, edge.y + 2 * wide.Height());
    Prepare(bar, {Move(target), Release(target)});
    CWnd* outerFrame = bar.GetParentFrame();
    outerFrame->SendMessage(WM_NCLBUTTONDOWN, HTBOTTOM, MAKELPARAM(edge.x, edge.y));
    Finish();
    CHECK(WindowRect(bar).Height() > wide.Height() && WindowRect(bar).Width() < wide.Width());

    // The caption moves the frame, a double click on it docks the bar.
    outer = WindowRect(*outerFrame);
    edge = CPoint(outer.left + 10, outer.top + 5);
    Prepare(bar, {Move(edge + CSize(15, 25)), Release(edge + CSize(15, 25))});
    outerFrame->SendMessage(WM_NCLBUTTONDOWN, HTCAPTION, MAKELPARAM(edge.x, edge.y));
    Finish();
    CHECK(bar.IsFloating() && WindowRect(*bar.GetParentFrame()).TopLeft() == outer.TopLeft() + CSize(15, 25));
    bar.GetParentFrame()->SendMessage(WM_NCLBUTTONDBLCLK, HTCAPTION, MAKELPARAM(edge.x, edge.y));
    CHECK(!bar.IsFloating());
    bar.DestroyWindow();
}

void DialogBar(Frame& frame) {
    struct { DLGTEMPLATE dialog; WORD menu, type, title; } resource{};
    resource.dialog.style = WS_CHILD;
    resource.dialog.cx = 90;
    resource.dialog.cy = 20;
    class Bar : public CDialogBar {
    public:
        BOOL Make(CWnd* parent, DLGTEMPLATE* source) {
            m_dwStyle = CBRS_TOP;
            if (!CreateDlgIndirect(source, parent, ::AfxGetInstanceHandle())) return FALSE;
            CRect rect;
            GetWindowRect(&rect);
            m_sizeDefault = rect.Size();
            SetDlgCtrlID(500);
            return TRUE;
        }
    } bar;
    CHECK(bar.Make(&frame, &resource.dialog));
    bar.ShowWindow(SW_SHOWNOACTIVATE);
    bar.EnableDocking(CBRS_ALIGN_ANY);
    frame.DockControlBar(&bar);
    frame.RecalcLayout();
    const Places to(frame);
    const CSize size = WindowRect(bar).Size();
    Drag(bar, {Move(to.middle), Release(to.middle)});
    CHECK(bar.IsFloating());
    Drag(bar, {Move(to.bottom), Release(to.bottom)});
    CHECK(DockOf(bar) == AFX_IDW_DOCKBAR_BOTTOM && WindowRect(bar).Size() == size);
    bar.DestroyWindow();
}

void SharedFrame(Frame& frame) {
    ToolBar first, second;
    for (ToolBar* bar : {&first, &second}) {
        bar->Make(frame, bar == &first ? 401 : 402, CBRS_TOP | CBRS_FLOAT_MULTI);
        frame.DockControlBar(bar);
    }
    frame.RecalcLayout();
    const Places to(frame);
    Drag(first, {Move(to.middle), Release(to.middle)});
    CHECK(first.IsFloating() && (first.m_pDockBar->m_dwStyle & CBRS_FLOAT_MULTI));

    const CPoint below(WindowRect(first).left + 5, WindowRect(first).bottom - 3);
    Drag(second, {Move(to.top), Move(below), Release(below)});
    CHECK(second.m_pDockBar == first.m_pDockBar && second.m_pDockContext->m_uMRUDockID == 0);
    CHECK((second.m_pDockContext->m_dwOverDockStyle & CBRS_FLOAT_MULTI));
    Drag(second, {Move(to.bottom), Release(to.bottom)});
    CHECK(first.IsFloating() && DockOf(second) == AFX_IDW_DOCKBAR_BOTTOM);
    first.DestroyWindow();
    second.DestroyWindow();
}

// The program can replace the context, and it may go before the bar.
class CountingContext : public CDockContext {
public:
    using CDockContext::CDockContext;
    void StartDrag(CPoint point) override { started = point; }
    void ToggleDocking() override { ++toggled; }
    CPoint started{0, 0};
    int toggled = 0;
};

void Lifetime(Frame& frame) {
    auto* dock = static_cast<CDockBar*>(frame.GetControlBar(AFX_IDW_DOCKBAR_TOP));
    const int before = dock->GetDockedCount();
    const INT_PTR entries = dock->m_arrBars.GetSize();
    {
        ToolBar bar;
        bar.Make(frame, 400, CBRS_TOP);
        delete bar.m_pDockContext;
        auto* context = new CountingContext(&bar);
        bar.m_pDockContext = context;
        frame.DockControlBar(&bar);
        frame.RecalcLayout();
        CHECK(dock->GetDockedCount() == before + 1);
        const CRect rect = WindowRect(bar);
        CPoint point(rect.left + 2, rect.top + 2);
        bar.ScreenToClient(&point);
        bar.SendMessage(WM_LBUTTONDOWN, MK_LBUTTON, MAKELPARAM(point.x, point.y));
        CHECK(context->started == rect.TopLeft() + CSize(2, 2));
        bar.SendMessage(WM_LBUTTONDBLCLK, MK_LBUTTON, MAKELPARAM(point.x, point.y));
        CHECK(context->toggled == 1);
        bar.DestroyWindow();
    }
    CHECK(dock->GetDockedCount() == before);
    CHECK(dock->m_arrBars.GetSize() == entries);
}
}  // namespace

int main() {
    ::setvbuf(stdout, nullptr, _IONBF, 0);
    CHECK(::AfxWinInit(::GetModuleHandleW(nullptr), nullptr, ::GetCommandLineW(), 0));
    CHECK(::SetWindowsHookExW(WH_GETMESSAGE, MouseHook, nullptr, ::GetCurrentThreadId()));
    void (*tests[])(Frame&) = {
        NewContext, [](Frame& frame) { DragToEachSide(frame, CBRS_SIZE_DYNAMIC); },
        [](Frame& frame) { DragToEachSide(frame, 0); }, Keys, Outlines, DockStyles, Resize, DialogBar,
        SharedFrame, Lifetime
    };
    Frame frame;
    CreateFrame(frame);
    for (const auto test : tests) {
        test(frame);
        Pump();
    }
    frame.DestroyWindow();
    std::puts("dock context tests passed");
    ::TerminateProcess(::GetCurrentProcess(), 0);
}
