// CControlBar: styles, layout, painting, delayed visibility, messages for the
// owner, status bar text and docking. Runs against either library.
#include <afxwin.h>
#include <afxext.h>
#include <afxcmn.h>
#include <afxpriv.h>

#include <cstdio>
#include <string>
#include <utility>
#include <vector>

namespace {
#define CHECK(test) do { if (!(test)) { std::printf("failed line %d: %s\n", __LINE__, #test); ::TerminateProcess(::GetCurrentProcess(), 1); } } while (0)

class App : public CWinApp {} app;

constexpr UINT_PTR waitTimer = 0xEC09, checkTimer = 0xEC0A;

std::vector<std::string> calls;
std::string Take() {
    std::string text;
    for (auto& call : calls) text += (text.empty() ? "" : " ") + call;
    calls.clear();
    return text;
}

class Frame : public CFrameWnd {
public:
    using CFrameWnd::m_bHelpMode;
    using CFrameWnd::m_listControlBars;
    LRESULT WindowProc(UINT message, WPARAM wp, LPARAM lp) override {
        if (message == WM_COMMAND) return calls.push_back("frame.command"), 11;
        return CFrameWnd::WindowProc(message, wp, lp);
    }
    BOOL PreTranslateMessage(MSG*) override { return calls.push_back("frame.pre"), takes; }
    BOOL takes = FALSE;
};

class Owner : public CWnd {
public:
    LRESULT WindowProc(UINT message, WPARAM wp, LPARAM lp) override {
        if (message == WM_SETMESSAGESTRING) text = wp;
        if (message == WM_POPMESSAGESTRING) {
            CHECK(wp == AFX_IDS_IDLEMESSAGE);
            text = -1;
        }
        if (message == WM_COMMAND) return calls.push_back("owner"), 12;
        if (message == WM_NOTIFY) {
            calls.push_back("owner.notify");
            if (tip) wcscpy_s(reinterpret_cast<TOOLTIPTEXTW*>(lp)->szText, tip);
            return 13;
        }
        return CWnd::WindowProc(message, wp, lp);
    }
    INT_PTR text = -2;
    const wchar_t* tip = nullptr;
};

class Bar : public CControlBar {
public:
    BOOL Create(CWnd* parent, DWORD style, UINT id, CRect rect = CRect(0, 0, 100, 40)) {
        m_dwStyle = style & CBRS_ALL;
        return CWnd::Create(nullptr, L"", (style & ~CBRS_ALL) | WS_CHILD, rect, parent, id);
    }
    void OnUpdateCmdUI(CFrameWnd* target, BOOL disable) override { updated = target; disabled = disable; }
    CSize CalcFixedLayout(BOOL stretch, BOOL horizontal) override {
        return size.cx ? size : CControlBar::CalcFixedLayout(stretch, horizontal);
    }
    CSize CalcDynamicLayout(int length, DWORD mode) override {
        lastLength = length;
        lastMode = mode;
        return CControlBar::CalcDynamicLayout(length, mode);
    }
    void OnBarStyleChange(DWORD before, DWORD after) override {
        CHECK(after == m_dwStyle);
        styleBefore = before;
    }
    BOOL IsVisible() const override { return calls.push_back("visible"), CControlBar::IsVisible(); }
    void DoPaint(CDC* dc) override { calls.push_back("paint"); CControlBar::DoPaint(dc); }
    void DrawBorders(CDC* dc, CRect& rect) override { calls.push_back("borders"); CControlBar::DrawBorders(dc, rect); }
    void DrawGripper(CDC* dc, const CRect& rect) override { calls.push_back("gripper"); CControlBar::DrawGripper(dc, rect); }
    void DrawNCGripper(CDC* dc, const CRect& rect) override { calls.push_back("ncgripper"); CControlBar::DrawNCGripper(dc, rect); }
    INT_PTR OnToolHitTest(CPoint, TOOLINFO* tool) const override {
        if (tool) tool->uFlags |= toolFlags;
        return hit;
    }
    BOOL SetStatusText(int item) override { return calls.push_back(item > 0 ? "item" : "none"), takesStatus; }
    BOOL SetStatusText(INT_PTR item) override { return CControlBar::SetStatusText(item); }
    BOOL OnCommand(WPARAM, LPARAM) override { return takesCommand; }
    int Timers() { return KillTimer(waitTimer) + 2 * KillTimer(checkTimer); }

    CSize size{0, 0};
    CFrameWnd* updated = nullptr;
    BOOL disabled = FALSE, takesStatus = FALSE, takesCommand = FALSE;
    int lastLength = 0;
    DWORD lastMode = 0, styleBefore = 0;
    UINT toolFlags = 0;
    INT_PTR hit = -1;
};

bool HasStyle(const CWnd& window) { return (window.GetStyle() & WS_VISIBLE) != 0; }

class Pixels {
public:
    Pixels() {
        dc.CreateCompatibleDC(nullptr);
        BITMAPINFO info{};
        info.bmiHeader = {sizeof(BITMAPINFOHEADER), 100, -40, 1, 32};
        bitmap.Attach(::CreateDIBSection(dc, &info, 0, &bits, nullptr, 0));
        old = dc.SelectObject(&bitmap);
        dc.FillSolidRect(0, 0, 100, 40, RGB(1, 2, 3));
    }
    ~Pixels() { dc.SelectObject(old); }
    // S shadow, H highlight, . nothing
    char At(int x, int y) {
        const COLORREF color = dc.GetPixel(x, y);
        return color == RGB(1, 2, 3) ? '.' : color == ::GetSysColor(COLOR_BTNSHADOW) ? 'S' :
               color == ::GetSysColor(COLOR_BTNHIGHLIGHT) ? 'H' : '?';
    }
    CDC dc;
private:
    CBitmap bitmap;
    CBitmap* old;
    void* bits;
};

void TestValues() {
    Bar bar;
    CHECK(bar.GetBorders() == CRect(6, 1, 6, 1) && bar.GetCount() == 0 && bar.m_nMRUWidth == 32767);
    CHECK(!bar.IsDockBar() && !bar.IsFloating() && !bar.GetDockingFrame());

    bar.styleBefore = 77;
    bar.SetBarStyle(CBRS_TOP);
    CHECK(bar.GetBarStyle() == CBRS_TOP && bar.styleBefore == 0);
    bar.styleBefore = 77;
    bar.SetBarStyle(CBRS_TOP);
    CHECK(bar.styleBefore == 77);

    CHECK(bar.CalcFixedLayout(FALSE, TRUE) == CSize(0, 0));
    CHECK(bar.CalcFixedLayout(TRUE, TRUE) == CSize(32767, 0));
    CHECK(bar.CalcDynamicLayout(5, LM_STRETCH) == CSize(0, 32767));
    CHECK(bar.CalcDynamicLayout(5, LM_STRETCH | LM_HORZ | LM_COMMIT) == CSize(32767, 0) && bar.m_nMRUWidth == 32767);

    bar.SetBorders(10, 20, 30, 40);
    bar.m_dwStyle = CBRS_GRIPPER | CBRS_BORDER_ANY;
    CRect rect(100, 200, 300, 400);
    bar.CalcInsideRect(rect, TRUE);
    CHECK(rect == CRect(119, 222, 268, 358));
    rect = CRect(100, 200, 300, 400);
    bar.CalcInsideRect(rect, FALSE);
    CHECK(rect == CRect(122, 219, 258, 368));
    bar.m_dwStyle = CBRS_GRIPPER | CBRS_FLOATING;
    rect = CRect(100, 200, 300, 400);
    bar.CalcInsideRect(rect, TRUE);
    CHECK(rect == CRect(110, 220, 270, 360));

    CHECK(bar.AllocElements(3, 4) && bar.GetCount() == 3 && static_cast<int*>(bar.m_pData)[2] == 0);
    CHECK(!bar.AllocElements(0x7fffffff, 16) && bar.GetCount() == 3 && bar.m_pData);
    for (auto [count, bytes] : {std::pair{-1, 4}, {2, 0}, {2, -4}, {0, -4}}) {
        bool thrown = false;
        try {
            bar.AllocElements(count, bytes);
        } catch (CInvalidArgException* error) {
            error->Delete();
            thrown = true;
        }
        CHECK(thrown && bar.GetCount() == 3);
    }
    CHECK(bar.AllocElements(0, 4) && bar.GetCount() == 0 && !bar.m_pData);

    // The plain styles get the lines of a toolbar.
    const std::pair<DWORD, DWORD> styles[] = {
        {CBRS_TOP, CBRS_ALIGN_TOP | CBRS_BORDER_TOP | CBRS_BORDER_3D},
        {CBRS_BOTTOM | CBRS_GRIPPER, CBRS_ALIGN_BOTTOM | CBRS_BORDER_BOTTOM | CBRS_BORDER_3D | CBRS_GRIPPER},
        {CBRS_LEFT, CBRS_ALIGN_LEFT | CBRS_BORDER_TOP | CBRS_BORDER_BOTTOM | CBRS_BORDER_3D},
        {CBRS_RIGHT, CBRS_ALIGN_RIGHT | CBRS_BORDER_TOP | CBRS_BORDER_BOTTOM | CBRS_BORDER_3D},
        {CBRS_TOP | CBRS_BORDER_3D, CBRS_TOP | CBRS_BORDER_3D},
        {CBRS_ALIGN_TOP, CBRS_ALIGN_TOP}};
    for (auto [before, after] : styles) {
        CREATESTRUCT create{};
        create.style = WS_CHILD;
        bar.m_dwStyle = before;
        CHECK(bar.PreCreateWindow(create) && create.style == (WS_CHILD | WS_CLIPSIBLINGS) && create.lpszClass);
        CHECK(bar.m_dwStyle == after);
    }
}

void TestWindow(Frame& frame) {
    CWnd child;
    CHECK(child.Create(nullptr, L"", WS_CHILD, CRect(0, 0, 50, 50), &frame, 70));
    {
        Bar bar;
        CHECK(bar.Create(&child, CBRS_TOP, 100) && !bar.m_pDockSite && bar.GetDockingFrame() == &frame);
        bar.DestroyWindow();
    }
    Bar bar;
    const INT_PTR bars = frame.m_listControlBars.GetCount();
    CHECK(bar.Create(&frame, WS_VISIBLE | CBRS_TOP, 100));
    CHECK(bar.m_pDockSite == &frame && frame.m_listControlBars.GetCount() == bars + 1);

    // Update of the user interface, with delayed show and hide
    bar.SendMessage(WM_IDLEUPDATECMDUI, 5, 0);
    CHECK(bar.updated == &frame && bar.disabled == 5);
    bar.updated = nullptr;
    bar.DelayShow(FALSE);
    CHECK(!bar.IsVisible() && HasStyle(bar));
    bar.SendMessage(WM_IDLEUPDATECMDUI, TRUE, 0);
    CHECK(!bar.updated && !HasStyle(bar) && !bar.m_nStateFlags);
    bar.DelayShow(TRUE);
    bar.SendMessage(WM_INITIALUPDATE);
    CHECK(bar.updated == &frame && bar.disabled == TRUE && HasStyle(bar) && !bar.m_nStateFlags);

    // Layout
    bar.size = CSize(50, 30);
    struct { DWORD style; CRect space, window; CSize total; DWORD mode; } sides[] = {
        {CBRS_ALIGN_TOP, {10, 50, 300, 200}, {10, 20, 60, 50}, {50, 39}, LM_HORZ | LM_HORZDOCK},
        {CBRS_ALIGN_BOTTOM, {10, 20, 300, 170}, {10, 170, 60, 200}, {50, 39}, LM_HORZ | LM_HORZDOCK},
        {CBRS_ALIGN_LEFT, {60, 20, 300, 200}, {10, 20, 60, 50}, {57, 30}, LM_VERTDOCK},
        {CBRS_ALIGN_RIGHT, {10, 20, 250, 200}, {250, 20, 300, 50}, {57, 30}, LM_VERTDOCK},
        {CBRS_ALIGN_LEFT | CBRS_FLOATING | CBRS_SIZE_DYNAMIC, {60, 20, 300, 200}, {10, 20, 60, 50}, {57, 30}, LM_HORZ | LM_MRUWIDTH}};
    for (auto& side : sides) {
        bar.m_dwStyle = side.style;
        AFX_SIZEPARENTPARAMS layout{::BeginDeferWindowPos(1), CRect(10, 20, 300, 200), {7, 9}, FALSE};
        CHECK(bar.SendMessage(WM_SIZEPARENT, 0, reinterpret_cast<LPARAM>(&layout)) == 0);
        ::EndDeferWindowPos(layout.hDWP);
        CRect window;
        bar.GetWindowRect(window);
        frame.ScreenToClient(window);
        CHECK(side.space == layout.rect && side.window == window && side.total == layout.sizeTotal);
        CHECK(bar.lastLength == -1 && bar.lastMode == side.mode);
    }
    bar.m_dwStyle = CBRS_ALIGN_TOP | CBRS_BORDER_TOP | CBRS_FLOAT_MULTI;
    AFX_SIZEPARENTPARAMS query{nullptr, CRect(0, 0, 40, 20), {0, 0}, TRUE};
    bar.DelayShow(FALSE);
    CHECK(bar.RecalcDelayShow(&query) == (CBRS_ALIGN_TOP | CBRS_BORDER_TOP) && HasStyle(bar) && bar.m_nStateFlags);
    bar.DelayShow(TRUE);
    bar.SendMessage(WM_SIZEPARENT, 0, reinterpret_cast<LPARAM>(&query));
    CHECK(CRect(0, 20, 40, 20) == query.rect && CSize(40, 20) == query.sizeTotal && bar.lastMode & LM_STRETCH);

    // Help
    bar.hit = 0xE105;
    CHECK(bar.SendMessage(WM_HELPHITTEST) == HID_BASE_COMMAND + 0xE105);
    bar.hit = -1;
    CHECK(bar.SendMessage(WM_HELPHITTEST) == HID_BASE_CONTROL + 100);

    bar.DestroyWindow();
    CHECK(!bar.m_pDockSite && frame.m_listControlBars.GetCount() == bars);
}

void TestPainting(Frame& frame) {
    Bar bar;
    CHECK(bar.Create(&frame, WS_VISIBLE | CBRS_TOP, 100));
    bar.SetWindowPos(&CWnd::wndTop, 0, 0, 100, 40, 0);
    frame.UpdateWindow();
    bar.UpdateWindow();
    Take();
    bar.RedrawWindow();
    CHECK(Take() == "visible paint borders gripper");
    bar.m_nStateFlags = CControlBar::delayHide;
    bar.RedrawWindow();
    CHECK(Take() == "visible");
    bar.m_nStateFlags = 0;
    bar.EraseNonClient();
    CHECK(Take() == "borders ncgripper");

    {
        Pixels pixels;
        bar.m_dwStyle = CBRS_BORDER_ANY | CBRS_BORDER_3D | CBRS_GRIPPER | CBRS_ALIGN_TOP;
        bar.DoPaint(&pixels.dc);
        CHECK(pixels.At(20, 0) == 'S' && pixels.At(20, 1) == 'H' && pixels.At(20, 2) == '.');
        CHECK(pixels.At(20, 38) == 'S' && pixels.At(20, 39) == 'H' && pixels.At(98, 20) == 'S' && pixels.At(99, 20) == 'H');
        CHECK(pixels.At(0, 20) == 'S' && pixels.At(1, 20) == 'H' && pixels.At(3, 20) == '.');
        CHECK(pixels.At(4, 20) == 'H' && pixels.At(5, 20) == '.' && pixels.At(6, 20) == 'S');
        CHECK(pixels.At(4, 2) == '.' && pixels.At(4, 3) == 'H' && pixels.At(4, 36) == 'S' && pixels.At(4, 37) == '.');
    }
    {
        Pixels pixels;
        bar.m_dwStyle = CBRS_BORDER_BOTTOM | CBRS_GRIPPER | CBRS_ALIGN_LEFT;
        bar.DoPaint(&pixels.dc);
        CHECK(pixels.At(20, 39) == 'S' && pixels.At(20, 38) == '.' && pixels.At(20, 0) == '.');
        CHECK(pixels.At(50, 2) == 'H' && pixels.At(50, 3) == '.' && pixels.At(50, 4) == 'S' && pixels.At(0, 3) == '.');
    }

    // The lines at the right and at the bottom are painted again when they move.
    bar.m_dwStyle = CBRS_BORDER_ANY;
    bar.ValidateRect(nullptr);
    WINDOWPOS position{bar, nullptr, 0, 0, 90, 40, SWP_NOSIZE};
    bar.OnWindowPosChanging(&position);
    CHECK(!bar.GetUpdateRect(nullptr));
    position.flags = 0;
    bar.OnWindowPosChanging(&position);
    CRect update;
    CHECK(bar.GetUpdateRect(update) && update == CRect(88, 0, 100, 40));

    CEdit edit;
    CStatic text;
    CHECK(edit.Create(WS_CHILD, CRect(0, 0, 9, 9), &bar, 1) && text.Create(L"", WS_CHILD, CRect(0, 0, 9, 9), &bar, 2));
    CClientDC dc(&bar);
    dc.SetBkColor(1);
    CHECK(!bar.OnCtlColor(&dc, &edit, CTLCOLOR_EDIT) && dc.GetBkColor() == 1);
    CHECK(bar.OnCtlColor(&dc, &text, CTLCOLOR_STATIC) == ::GetSysColorBrush(COLOR_BTNFACE));
    CHECK(dc.GetBkColor() == ::GetSysColor(COLOR_BTNFACE) && dc.GetTextColor() == ::GetSysColor(COLOR_BTNTEXT));
}

void TestOwner(Frame& frame) {
    Owner owner;
    CHECK(owner.Create(AfxRegisterWndClass(0), L"", WS_CHILD | WS_VISIBLE, CRect(0, 0, 200, 100), &frame, 80));
    owner.SetWindowPos(&CWnd::wndTop, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE);
    Bar bar;
    CHECK(bar.Create(&owner, WS_VISIBLE | CBRS_ALIGN_TOP | CBRS_FLYBY, 100));

    Take();
    CHECK(bar.SendMessage(WM_COMMAND, 5) == 12 && Take() == "owner");
    bar.SetInPlaceOwner(&frame);
    CHECK(bar.SendMessage(WM_COMMAND, 5) == 11 && Take() == "frame.command");
    bar.SetInPlaceOwner(nullptr);
    bar.takesCommand = TRUE;
    bar.SendMessage(WM_COMMAND, 5);
    CHECK(Take() == "");

    TOOLTIPTEXTW tip{};
    tip.hdr.code = TTN_NEEDTEXTW;
    tip.hdr.idFrom = 9999;
    tip.lpszText = tip.szText;
    CHECK(bar.SendMessage(WM_NOTIFY, 9999, reinterpret_cast<LPARAM>(&tip)) == 0 && Take() == "owner.notify");
    owner.tip = L"tip";
    CHECK(bar.SendMessage(WM_NOTIFY, 9999, reinterpret_cast<LPARAM>(&tip)) == 13 && Take() == "owner.notify");

    // Status bar text
    CHECK(!bar.SetStatusText(INT_PTR(-1)) && owner.text == -2);
    CHECK(bar.SetStatusText(INT_PTR(0xE100)) && owner.text == 0xE100 && bar.m_nStateFlags == CControlBar::statusSet);
    CHECK(bar.Timers() == 2 && Take() == "none item");
    CHECK(bar.SetStatusText(INT_PTR(-1)) && owner.text == -1 && !bar.m_nStateFlags);
    bar.takesStatus = TRUE;
    CHECK(bar.SetStatusText(INT_PTR(0xE100)) && owner.text == -1);
    bar.takesStatus = FALSE;

    CPoint point(10, 10);
    bar.ClientToScreen(&point);
    const auto mouse = [&](UINT message, INT_PTR hit) {
        MSG msg{bar, message, 0, MAKELPARAM(10, 10), 0, point};
        bar.hit = hit;
        return bar.PreTranslateMessage(&msg);
    };
    // The text appears after a while, and at once when there was one already.
    mouse(WM_MOUSEMOVE, 0xE101);
    CHECK(owner.text == -1 && bar.Timers() == 1);
    mouse(WM_MOUSEMOVE, 0xE101);
    CHECK(bar.Timers() == 0);
    bar.SetStatusText(INT_PTR(0xE102));
    mouse(WM_MOUSEMOVE, 0xE103);
    CHECK(owner.text == 0xE103 && bar.Timers() == 2);
    CHECK(!bar.SetStatusText(INT_PTR(0xE103)));
    mouse(WM_LBUTTONUP, 0xE103);
    CHECK(owner.text == -1 && bar.Timers() == 2);
    bar.toolFlags = TTF_NOTBUTTON;
    bar.SetStatusText(INT_PTR(0xE102));
    mouse(WM_LBUTTONDOWN, 0xE104);
    CHECK(owner.text == -1);
    bar.toolFlags = 0;
    bar.m_dwStyle &= ~CBRS_FLYBY;
    mouse(WM_MOUSEMOVE, 0xE105);
    CHECK(bar.Timers() == 0);
    mouse(WM_LBUTTONDOWN, 0xE105);
    CHECK(bar.Timers() == 1);

    // Frames see the message, but not in help mode.
    Take();
    frame.takes = TRUE;
    CHECK(mouse(WM_KEYDOWN, -1) && Take() == "frame.pre");
    frame.m_bHelpMode = TRUE;
    CHECK(!mouse(WM_KEYDOWN, -1) && Take() == "");
    frame.m_bHelpMode = FALSE;
    frame.takes = FALSE;

    bar.SetStatusText(INT_PTR(0xE106));
    bar.DestroyWindow();
    CHECK(owner.text == -1);
}

class Context : public CDockContext {
public:
    using CDockContext::CDockContext;
    void StartDrag(CPoint point) override { dragged = point; }
    void ToggleDocking() override { ++toggled; }
    CPoint dragged{-1, -1};
    int toggled = 0;
};

void TestDocking(Frame& frame) {
    frame.EnableDocking(CBRS_ALIGN_ANY);
    Bar bar;
    bar.size = CSize(60, 25);
    CHECK(bar.Create(&frame, WS_VISIBLE | CBRS_TOP | CBRS_GRIPPER, AFX_IDW_TOOLBAR, CRect(0, 0, 60, 25)));
    CHECK(bar.OnMouseActivate(&frame, HTCLIENT, WM_LBUTTONDOWN) != MA_NOACTIVATE);
    auto* const context = new Context(&bar);    // The bar deletes it.
    bar.m_pDockContext = context;
    bar.EnableDocking(CBRS_ALIGN_ANY);
    CHECK(bar.m_pDockContext == context);

    bar.SendMessage(WM_LBUTTONDOWN, 0, MAKELPARAM(3, 4));
    CHECK(context->dragged == CPoint(-1, -1));
    frame.DockControlBar(&bar);
    frame.RecalcLayout();
    bar.hit = 5;
    bar.SendMessage(WM_LBUTTONDBLCLK, 0, MAKELPARAM(3, 4));
    CHECK(!context->toggled);
    bar.hit = -1;
    bar.SendMessage(WM_LBUTTONDBLCLK, 0, MAKELPARAM(3, 4));
    bar.SendMessage(WM_LBUTTONDOWN, 0, MAKELPARAM(3, 4));
    CPoint point(3, 4);
    bar.ClientToScreen(&point);
    CHECK(context->toggled == 1 && context->dragged == point);

    bar.m_nMRUWidth = 99;
    context->m_ptMRUFloatPos = CPoint(44, 55);
    CControlBarInfo info;
    bar.GetBarInfo(&info);
    CHECK(info.m_nBarID == AFX_IDW_TOOLBAR && info.m_bVisible && info.m_pBar == &bar && info.m_nMRUWidth == 99);
    CHECK(info.m_bDocking && !info.m_bDockBar && info.m_ptMRUFloatPos == CPoint(44, 55));
    CRect window;
    bar.GetWindowRect(window);
    bar.m_pDockBar->ScreenToClient(window);
    CHECK(info.m_pointPos == window.TopLeft());

    info.m_nMRUWidth = 123;
    info.m_bVisible = FALSE;
    info.m_pointPos = CPoint(33, 44);
    info.m_dwMRUFloatStyle = CBRS_LEFT;
    bar.SetBarInfo(&info, &frame);
    bar.GetWindowRect(window);
    bar.m_pDockBar->ScreenToClient(window);
    CHECK(window == CRect(33, 44, 93, 69) && !HasStyle(bar) && bar.m_nMRUWidth == 123);
    CHECK(bar.lastLength == 0 && bar.lastMode == (LM_HORZ | LM_MRUWIDTH | LM_COMMIT) && context->m_dwMRUFloatStyle == CBRS_LEFT);

    bar.ShowWindow(SW_SHOWNA);
    frame.FloatControlBar(&bar, CPoint(100, 100));
    CHECK(bar.IsFloating() && bar.GetDockingFrame() == bar.GetParentFrame() && bar.GetDockingFrame() != &frame);
    CHECK(bar.OnMouseActivate(&frame, HTCLIENT, WM_LBUTTONDOWN) == MA_NOACTIVATE);
    frame.DockControlBar(&bar);

    // Only toolbars and the bars for docking look like the bands of a rebar.
    CToolBar toolbar;
    CHECK(toolbar.CreateEx(&frame) && !bar.m_hReBarTheme);
    CControlBar* dock = frame.GetControlBar(AFX_IDW_DOCKBAR_TOP);
    CHECK(dock && !dock->m_hReBarTheme == !toolbar.m_hReBarTheme);
}

} // namespace

int main() {
    std::setvbuf(stdout, nullptr, _IONBF, 0);
    CHECK(AfxWinInit(::GetModuleHandle(nullptr), nullptr, L"", SW_SHOW));
    TestValues();
    auto* frame = new Frame;
    CHECK(frame->Create(nullptr, L"Control bars", WS_OVERLAPPEDWINDOW, CRect(20, 20, 420, 320)));
    frame->ShowWindow(SW_SHOW);
    TestWindow(*frame);
    TestPainting(*frame);
    TestOwner(*frame);
    TestDocking(*frame);
    frame->DestroyWindow();
    std::puts("control bars passed");
    ::TerminateProcess(::GetCurrentProcess(), 0);
}
