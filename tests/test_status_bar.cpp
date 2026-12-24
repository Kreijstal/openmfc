// CMFCStatusBar: panes, their layout, pictures, progress bars, drawing, messages and command state.
#include <afxwin.h>
#include <afxext.h>
#include <afxcontrolbars.h>
#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <random>
#include <vector>

static int failures = 0;
#define CHECK(condition) do { if (!(condition)) { ++failures; std::printf("line %d: %s\n", __LINE__, #condition); } } while (0)

template<class Action> static bool Throws(Action action) {
    try { action(); }
    catch (CInvalidArgException* error) { error->Delete(); return true; }
    return false;
}

constexpr COLORREF kDefault = static_cast<COLORREF>(-1);
constexpr COLORREF kBackground = RGB(10, 200, 30);
static const UINT kIndicators[] = {0, ID_INDICATOR_CAPS, ID_INDICATOR_NUM, ID_INDICATOR_SCRL};

class StatusBar : public CMFCStatusBar {
public:
    using CMFCStatusBar::CalcInsideRect;
    using CMFCStatusBar::GetCurrentFont;
    using CMFCStatusBar::DoPaint;
    using CMFCStatusBar::OnDrawPane;
    using CMFCStatusBar::OnToolHitTest;
    using CMFCStatusBar::OnUpdateCmdUI;
    using CMFCStatusBar::m_cxSizeBox;
    using CMFCStatusBar::m_rectSizeBox;

    int layouts = 0;
    std::vector<CString> texts;

    void RecalcLayout() override { ++layouts; CMFCStatusBar::RecalcLayout(); }
    BOOL SetPaneText(int index, LPCTSTR text, BOOL update = TRUE) override {
        texts.push_back(text ? text : _T("(none)"));
        return CMFCStatusBar::SetPaneText(index, text, update);
    }
    CMFCStatusBarPaneInfo& Pane(int index) { return static_cast<CMFCStatusBarPaneInfo*>(m_pData)[index]; }
    int Index(CPoint point) const {
        const auto* pane = HitTest(point);
        return pane ? static_cast<int>(pane - static_cast<CMFCStatusBarPaneInfo*>(m_pData)) : -1;
    }
    void Size(int cx, int cy) { ::MoveWindow(m_hWnd, 0, 0, cx, cy, FALSE); }
    CRect Rect(int index) const { CRect rect(0, 0, 0, 0); GetItemRect(index, rect); return rect; }
};

class Frame : public CFrameWndEx {
public:
    bool handled = false;
    BOOL OnCmdMsg(UINT id, int code, void* extra, AFX_CMDHANDLERINFO* info) override {
        if (code != CN_UPDATE_COMMAND_UI || !handled) return CFrameWndEx::OnCmdMsg(id, code, extra, info);
        auto* ui = static_cast<CCmdUI*>(extra);
        ui->Enable(id != ID_INDICATOR_NUM);
        ui->SetCheck(id == ID_INDICATOR_CAPS);
        if (id == ID_INDICATOR_SCRL) ui->SetText(_T("from the frame"));
        return TRUE;
    }
};

// Records what the bar asks for, and draws nothing but the background.
struct Request { char kind; UINT id; CRect rect; int current, total; COLORREF color; BOOL text; };
static std::vector<Request> requests;
class Manager : public CMFCVisualManager {
    DECLARE_DYNCREATE(Manager)
public:
    void OnFillBarBackground(CDC* dc, CBasePane*, CRect client, CRect, BOOL) override {
        requests.push_back({'f', 0, client});
        CBrush brush(kBackground);
        ::FillRect(dc->GetSafeHdc(), client, brush);
    }
    void OnDrawStatusBarPaneBorder(CDC*, CMFCStatusBar*, CRect rect, UINT id, UINT) override { requests.push_back({'b', id, rect}); }
    COLORREF GetStatusBarPaneTextColor(CMFCStatusBar*, CMFCStatusBarPaneInfo* pane) override {
        requests.push_back({'t', pane->nID, pane->rect});
        return kBackground;
    }
    void OnDrawStatusBarProgress(CDC*, CMFCStatusBar*, CRect rect, int total, int current, COLORREF bar, COLORREF, COLORREF, BOOL text) override {
        requests.push_back({'p', 0, rect, current, total, bar, text});
    }
    void OnDrawStatusBarSizeBox(CDC*, CMFCStatusBar*, CRect rect) override { requests.push_back({'s', 0, rect}); }
};
IMPLEMENT_DYNCREATE(Manager, CMFCVisualManager)

static std::vector<Request> Asked(char kind) {
    std::vector<Request> found;
    for (const auto& request : requests) if (request.kind == kind) found.push_back(request);
    return found;
}

static HBITMAP SolidBitmap(int cx, int cy, COLORREF color) {
    CWindowDC screen(nullptr);
    CDC dc;
    dc.CreateCompatibleDC(&screen);
    const HBITMAP bitmap = ::CreateCompatibleBitmap(screen.GetSafeHdc(), cx, cy);
    const HGDIOBJ old = ::SelectObject(dc.GetSafeHdc(), bitmap);
    CBrush brush(color);
    const RECT all = {0, 0, cx, cy};
    ::FillRect(dc.GetSafeHdc(), &all, brush);
    ::SelectObject(dc.GetSafeHdc(), old);
    return bitmap;
}

// Paints the bar into a bitmap whose pixels can be asked for.
class Canvas {
public:
    explicit Canvas(StatusBar& bar) {
        CRect client;
        bar.GetClientRect(client);
        CWindowDC screen(nullptr);
        dc.CreateCompatibleDC(&screen);
        bitmap = ::CreateCompatibleBitmap(screen.GetSafeHdc(), client.Width(), client.Height());
        old = ::SelectObject(dc.GetSafeHdc(), bitmap);
        requests.clear();
        bar.DoPaint(&dc);
    }
    ~Canvas() { ::SelectObject(dc.GetSafeHdc(), old); ::DeleteObject(bitmap); }
    COLORREF At(int x, int y) { return ::GetPixel(dc.GetSafeHdc(), x, y); }
private:
    CDC dc;
    HBITMAP bitmap;
    HGDIOBJ old;
};

static void WithoutWindow() {
    StatusBar bar;
    CHECK(bar.GetCount() == 0 && bar.GetItemID(0) == 0 && bar.GetPaneStyle(0) == 0 && bar.GetPaneWidth(0) == 0);
    CHECK(bar.GetPaneProgress(0) == -1 && bar.CommandToIndex(0) == -1 && bar.GetPaneText(0).IsEmpty() && bar.GetTipText(0).IsEmpty());
    CHECK(!bar.SetPaneText(0, _T("text")) && !bar.GetDrawExtendedArea() && !bar.DoesAllowDynInsertBefore());
    CHECK(Throws([&] { bar.Create(nullptr); }) && Throws([&] { bar.SetIndicators(kIndicators, 2); }));
    CHECK(bar.GetCount() == 2);
    CHECK(Throws([&] { bar.GetItemRect(0, nullptr); }));
}

// The bar belongs into a frame with a docking manager.
static void Creation(StatusBar& bar, Frame& frame, bool sizable) {
    CHECK(bar.Create(&frame));
    CHECK(bar.GetDlgCtrlID() == AFX_IDW_STATUS_BAR && bar.GetParent() == &frame);
    CHECK((bar.GetStyle() & (WS_CHILD | WS_CLIPSIBLINGS)) == (WS_CHILD | WS_CLIPSIBLINGS));
    CHECK(((bar.GetStyle() & SBARS_SIZEGRIP) != 0) == sizable);
    CHECK((static_cast<CBasePane&>(bar).GetPaneStyle() & (CBRS_ALIGN_ANY | CBRS_BORDER_ANY)) == CBRS_ALIGN_BOTTOM);
    CHECK(::GetClassLongPtr(bar, GCL_STYLE) & CS_DBLCLKS);
    CHECK(bar.SetIndicators(kIndicators, 4) && bar.GetCount() == 4);
    for (int i = 0; i < 4; ++i) {
        UINT id = 1, style = 1;
        int width = -1;
        bar.GetPaneInfo(i, id, style, width);
        CHECK(id == kIndicators[i] && bar.GetItemID(i) == id && bar.CommandToIndex(id) == i && bar.GetPaneStyle(i) == style);
        CHECK(style == static_cast<UINT>(i ? 0 : SBPS_STRETCH | SBPS_NOBORDERS) && width == bar.GetPaneWidth(i));
        CString expected;
        if (kIndicators[i]) CHECK(expected.LoadString(kIndicators[i]));
        CHECK(bar.GetPaneText(i) == expected);
    }
}

static void Texts(StatusBar& bar) {
    CHECK(bar.SetPaneText(1, _T("one")) && bar.SetPaneText(1, _T("one")) && bar.GetPaneText(1) == _T("one"));
    CString text(_T("kept"));
    bar.GetPaneText(9, text);
    CHECK(text == _T("kept") && !bar.SetPaneText(9, _T("x")) && !bar.SetPaneText(-1, _T("x")));
    CHECK(bar.SetPaneText(1, nullptr) && bar.GetPaneText(1).IsEmpty());
    bar.SetTipText(1, _T("tip"));
    CHECK(bar.GetTipText(1) == _T("tip"));

    // The text of the window is that of the pane without a command.
    CHECK(bar.SendMessage(WM_SETTEXT, 0, reinterpret_cast<LPARAM>(_T("window"))) == 0 && bar.GetPaneText(0) == _T("window"));
    CHECK(bar.SendMessage(WM_GETTEXTLENGTH) == 6);
    TCHAR buffer[20] = _T("untouched");
    CHECK(bar.SendMessage(WM_GETTEXT, 0, reinterpret_cast<LPARAM>(buffer)) == 0 && buffer[0] == _T('u'));
    CHECK(bar.SendMessage(WM_GETTEXT, 20, reinterpret_cast<LPARAM>(buffer)) == 7 && CString(buffer) == _T("window"));
    CHECK(bar.SendMessage(WM_GETTEXT, 4, reinterpret_cast<LPARAM>(buffer)) == 4 && CString(buffer) == _T("win"));
    bar.SetPaneInfo(0, 4321, 0, 10);
    CHECK(bar.SendMessage(WM_SETTEXT, 0, reinterpret_cast<LPARAM>(_T("nobody"))) == -1 && bar.SendMessage(WM_GETTEXTLENGTH) == 0);
}

// Computes the places of the panes and compares.
static bool LaidOut(StatusBar& bar) {
    CRect inside;
    bar.GetClientRect(inside);
    bar.CalcInsideRect(inside, TRUE);
    const int box = bar.GetStyle() & SBARS_SIZEGRIP ? std::min<int>(inside.Height(), ::GetSystemMetrics(SM_CXVSCROLL) + 1) : 0;
    const int count = bar.GetCount(), gap = 2;
    int room = inside.Width() - box - gap * (count - 1), stretched = -1;
    std::vector<int> widths(count);
    for (int i = 0; i < count; ++i) {
        const auto& pane = bar.Pane(i);
        widths[i] = pane.cxText + pane.cxIcon + (pane.cxText && pane.cxIcon ? 8 : 4);
        room -= widths[i];
        if (stretched < 0 && (pane.nStyle & SBPS_STRETCH)) stretched = i;
    }
    if (stretched >= 0 && room > 0) widths[stretched] += room;
    const int limit = box ? inside.right - box : inside.right + 1;
    int left = inside.left, end = inside.right - box;
    bool same = bar.m_cxSizeBox == box;
    for (int i = 0; i < count; ++i) {
        CRect expected(0, 0, 0, 0);
        if (left < limit) expected.SetRect(left, inside.top, end = std::min(left + widths[i], limit), inside.bottom);
        same = same && bar.Rect(i) == expected && bar.GetPaneWidth(i) == expected.Width();
        left += widths[i] + gap;
    }
    return same && (box ? bar.m_rectSizeBox == CRect(end, inside.top, end + box, inside.bottom) : bar.m_rectSizeBox.IsRectNull());
}

static void Layout(StatusBar& bar) {
    std::mt19937 random(5);
    const auto pick = [&](int low, int high) { return low + static_cast<int>(random() % (high - low + 1)); };
    bool same = true;
    for (int i = 0; i < 300 && same; ++i) {
        CHECK(bar.SetIndicators(kIndicators, pick(1, 4)));
        for (int k = 0; k < bar.GetCount(); ++k) {
            bar.Pane(k).cxText = pick(0, 3) ? pick(1, 60) : 0;
            bar.Pane(k).cxIcon = pick(0, 2) ? 0 : pick(1, 30);
            bar.SetPaneStyle(k, pick(0, 2) ? 0 : SBPS_STRETCH);
        }
        bar.Size(pick(1, 300), pick(5, 40));
        bar.RecalcLayout();
        same = LaidOut(bar);
    }
    CHECK(same);

    bar.SetIndicators(kIndicators, 3);
    bar.Size(300, 25);
    bar.SetPaneInfo(0, 0, SBPS_NOBORDERS, 30);
    bar.SetPaneWidth(1, 40);
    CHECK(bar.Pane(1).cxText == 40 && bar.GetPaneWidth(1) == 44 && bar.GetPaneWidth(0) == 34);
    const int layouts = bar.layouts;
    bar.SetPaneWidth(1, 40);
    bar.SetPaneStyle(1, SBPS_POPOUT);
    CHECK(bar.layouts == layouts && bar.GetPaneStyle(1) == SBPS_POPOUT);
    bar.SetPaneWidth(1, -5);
    CHECK(bar.layouts == layouts + 1 && bar.Pane(1).cxText == 0);

    // The height follows the font and the highest picture.
    CRect borders(0, 0, 0, 0);
    bar.CalcInsideRect(borders, TRUE);
    CClientDC dc(&bar);
    const HGDIOBJ old = ::SelectObject(dc.GetSafeHdc(), bar.GetCurrentFont());
    TEXTMETRIC metrics;
    dc.GetTextMetrics(&metrics);
    ::SelectObject(dc.GetSafeHdc(), old);
    CHECK(bar.CalcFixedLayout(TRUE, TRUE) == CSize(32767, metrics.tmHeight + 4 - borders.Height()));
    bar.Pane(1).cyIcon = metrics.tmHeight + 30;
    CHECK(bar.CalcFixedLayout(FALSE, TRUE).cy == metrics.tmHeight + 34 - borders.Height());
    bar.Pane(1).cyIcon = 0;
}

static void Places(StatusBar& bar) {
    bar.SetIndicators(kIndicators, 3);
    bar.Size(300, 25);
    bar.SetPaneInfo(0, 0, SBPS_STRETCH, 30);
    bar.SetPaneWidth(1, 40);
    const CRect first = bar.Rect(0), second = bar.Rect(1);
    CHECK(bar.Index(first.TopLeft()) == 0 && bar.Index(CPoint(first.right, first.top)) == -1 && bar.Index(second.CenterPoint()) == 1);
    CHECK(bar.Index(CPoint(first.left, first.top - 1)) == -1);

    TOOLINFO info = {sizeof info};
    CHECK(bar.OnToolHitTest(second.CenterPoint(), &info) == -1);
    bar.SetTipText(1, _T("tip"));
    CHECK(bar.OnToolHitTest(second.CenterPoint(), &info) == ID_INDICATOR_CAPS);
    CHECK(info.hwnd == bar.m_hWnd && second == info.rect && info.lpszText && CString(info.lpszText) == _T("tip"));
    std::free(info.lpszText);

    CRect area(1, 2, 3, 4);
    CHECK(!bar.GetExtendedArea(area) && area == CRect(1, 2, 3, 4));
    bar.SetDrawExtendedArea();
    CHECK(bar.GetExtendedArea(area) && area == CRect(first.right, 0, 300, 25));
    bar.SetPaneStyle(0, 0);
    CHECK(!bar.GetExtendedArea(area));
    bar.SetPaneStyle(0, SBPS_STRETCH);
    bar.SetDrawExtendedArea(FALSE);

    const auto hit = [&](int x, int y) {
        CPoint point(x, y);
        bar.ClientToScreen(&point);
        return bar.SendMessage(WM_NCHITTEST, 0, MAKELPARAM(point.x, point.y));
    };
    CHECK(hit(20, 10) == HTCLIENT);
    CHECK(hit(298, 20) == (bar.GetStyle() & SBARS_SIZEGRIP ? HTBOTTOMRIGHT : HTCLIENT));
}

static void Pictures(StatusBar& bar) {
    bar.SetIndicators(kIndicators, 2);
    bar.Size(300, 25);
    bar.SetPaneInfo(0, 0, 0, 0);
    bar.SetPaneInfo(1, ID_INDICATOR_CAPS, 0, 50);
    const HBITMAP red = SolidBitmap(8, 6, RGB(255, 0, 0));
    bar.SetPaneIcon(1, red);
    CHECK(bar.Pane(1).hImage && bar.Pane(1).cxIcon == 8 && bar.Pane(1).cyIcon == 6 && bar.GetPaneWidth(1) == 66);
    CRect rect = bar.Rect(1);
    const int middle = rect.CenterPoint().y;
    {
        Canvas canvas(bar);
        CHECK(canvas.At(rect.left + 2, middle) == RGB(255, 0, 0) && canvas.At(rect.left + 9, middle) == RGB(255, 0, 0));
        CHECK(canvas.At(rect.left + 1, middle) == kBackground && canvas.At(rect.left + 10, middle) == kBackground);
        CHECK(canvas.At(rect.left + 5, middle - 5) == kBackground && canvas.At(rect.left + 5, middle + 5) == kBackground);
    }
    bar.SetPaneIcon(1, red, RGB(255, 0, 0));
    CHECK(Canvas(bar).At(rect.left + 5, middle) == kBackground);
    CHECK(::GetObjectType(red) == OBJ_BITMAP);
    bar.SetPaneIcon(1, static_cast<HICON>(nullptr));
    CHECK(!bar.Pane(1).hImage && bar.Pane(1).cxIcon == 8);

    // An animation shows its pictures one after the other.
    const HBITMAP blue = SolidBitmap(8, 6, RGB(0, 0, 255));
    const HIMAGELIST images = ::ImageList_Create(8, 6, ILC_COLOR24, 2, 1);
    ::ImageList_Add(images, red, nullptr);
    ::ImageList_Add(images, blue, nullptr);
    bar.SetPaneAnimation(1, images, 1000000);
    CHECK(bar.Pane(1).nFrameCount == 2 && bar.Pane(1).nCurrFrame == 0 && bar.Pane(1).hImage != images);
    CHECK(Canvas(bar).At(rect.left + 5, middle) == RGB(255, 0, 0));
    bar.SendMessage(WM_TIMER, ID_INDICATOR_CAPS);
    CHECK(bar.Pane(1).nCurrFrame == 1 && Canvas(bar).At(rect.left + 5, middle) == RGB(0, 0, 255));
    bar.SendMessage(WM_TIMER, ID_INDICATOR_CAPS);
    CHECK(bar.Pane(1).nCurrFrame == 0);
    bar.SetPaneAnimation(1, nullptr);
    CHECK(!bar.Pane(1).hImage && bar.Pane(1).nFrameCount == 0 && ::ImageList_GetImageCount(images) == 2);
    ::ImageList_Destroy(images);
    ::DeleteObject(red);
    ::DeleteObject(blue);
}

static void Drawing(StatusBar& bar) {
    bar.SetIndicators(kIndicators, 3);
    bar.Size(300, 25);
    bar.SetPaneInfo(0, 0, SBPS_STRETCH, 30);
    bar.SetPaneText(1, nullptr);
    bar.SetPaneBackgroundColor(1, RGB(1, 2, 3));
    const CRect rect = bar.Rect(1);
    CHECK(Canvas(bar).At(rect.left, rect.top) == RGB(1, 2, 3));
    CHECK(Asked('f').size() == 1 && Asked('f')[0].rect == CRect(0, 0, 300, 25));
    CHECK(Asked('b').size() == 3 && Asked('b')[1].id == ID_INDICATOR_CAPS && Asked('b')[1].rect == rect);
    CHECK(Asked('t').size() == 1 && Asked('t')[0].id == ID_INDICATOR_NUM);
    CHECK(Asked('s').size() == (bar.GetStyle() & SBARS_SIZEGRIP ? 1u : 0u));

    bar.EnablePaneProgressBar(1, 50, TRUE, RGB(4, 5, 6));
    bar.SetPaneProgress(1, 20);
    CHECK(bar.GetPaneProgress(1) == 20);
    Canvas{bar};
    auto progress = Asked('p');
    CHECK(progress.size() == 1 && progress[0].current == 20 && progress[0].total == 50 && progress[0].color == RGB(4, 5, 6) && progress[0].text);
    CRect inner(rect);
    inner.DeflateRect(3, 2);
    CHECK(progress.size() == 1 && progress[0].rect == inner);
    bar.SetPaneProgress(1, 70);
    CHECK(bar.GetPaneProgress(1) == 50);
    bar.SetPaneProgress(1, -3);
    CHECK(bar.GetPaneProgress(1) == 0);
    bar.EnablePaneProgressBar(1, 50, TRUE, kDefault, RGB(7, 8, 9));
    Canvas{bar};
    progress = Asked('p');
    CHECK(progress.size() == 1 && !progress[0].text && progress[0].color == afxGlobalData.clrHilite);
    bar.EnablePaneProgressBar(1, -1);
    CHECK(bar.GetPaneProgress(1) == 0);
    Canvas{bar};
    CHECK(Asked('p').empty());
    CHECK(Throws([&] { CClientDC dc(&bar); bar.OnDrawPane(&dc, nullptr); }));
}

static void Commands(StatusBar& bar, Frame& frame) {
    CHECK(bar.SetIndicators(kIndicators, 4));
    frame.handled = true;
    bar.OnUpdateCmdUI(&frame, TRUE);
    frame.handled = false;
    CHECK(bar.GetPaneStyle(0) == (SBPS_STRETCH | SBPS_NOBORDERS) && bar.GetPaneStyle(1) == SBPS_POPOUT);
    CHECK(bar.GetPaneStyle(2) == SBPS_DISABLED && bar.GetPaneStyle(3) == 0 && bar.GetPaneText(3) == _T("from the frame"));

    // Nobody handles this command.
    bar.SetPaneInfo(1, 4321, 0, 20);
    bar.OnUpdateCmdUI(&frame, FALSE);
    CHECK(bar.GetPaneStyle(1) == 0);
    bar.OnUpdateCmdUI(&frame, TRUE);
    CHECK(bar.GetPaneStyle(1) == SBPS_DISABLED);

    bar.Size(300, 25);
    bar.SetPaneInfo(0, 0, 0, 20);
    const CPoint point = bar.Rect(1).CenterPoint();
    const auto posted = [&] {
        bar.SendMessage(WM_LBUTTONDBLCLK, 0, MAKELPARAM(point.x, point.y));
        MSG message;
        return ::PeekMessage(&message, frame, WM_COMMAND, WM_COMMAND, PM_REMOVE) ? static_cast<int>(message.wParam) : -1;
    };
    CHECK(posted() == -1);
    bar.EnablePaneDoubleClick();
    CHECK(posted() == 4321);
    bar.EnablePaneDoubleClick(FALSE);
}

static void Messages(StatusBar& bar) {
    int layouts = bar.layouts;
    bar.SendMessage(WM_SETFONT, reinterpret_cast<WPARAM>(::GetStockObject(SYSTEM_FONT)), FALSE);
    CHECK(bar.layouts == layouts + 1 && bar.SendMessage(WM_GETFONT) == reinterpret_cast<LRESULT>(::GetStockObject(SYSTEM_FONT)));
    bar.SendMessage(WM_SETFONT, 0, FALSE);
    CHECK(bar.GetCurrentFont() == afxGlobalData.fontRegular.GetSafeHandle());

    const bool sizable = (bar.GetStyle() & SBARS_SIZEGRIP) != 0;
    bar.ModifyStyle(SBARS_SIZEGRIP, 0);
    layouts = bar.layouts;
    bar.ModifyStyle(0, SBARS_SIZEGRIP);
    CHECK(bar.layouts == layouts + 1 && bar.m_cxSizeBox > 0);
    if (!sizable) bar.ModifyStyle(SBARS_SIZEGRIP, 0);
}

int main() {
    std::setvbuf(stdout, nullptr, _IONBF, 0);
    static CWinApp application;
    if (!AfxWinInit(::GetModuleHandle(nullptr), nullptr, ::GetCommandLine(), 0)) return 1;
    CMFCVisualManager::SetDefaultManager(RUNTIME_CLASS(Manager));

    WithoutWindow();
    static StatusBar bars[2];
    for (int i = 0; i < 2; ++i) {
        auto* frame = new Frame;
        CHECK(frame->Create(nullptr, _T("frame"), i ? WS_OVERLAPPEDWINDOW : WS_POPUP, CRect(0, 0, 400, 300)));
        auto& bar = bars[i];
        Creation(bar, *frame, i == 1);
        Texts(bar);
        Layout(bar);
        Places(bar);
        Pictures(bar);
        Drawing(bar);
        Commands(bar, *frame);
        Messages(bar);
        bar.texts.clear();
        frame->DestroyWindow();
        CHECK(!bar.m_hWnd);
        // The bar takes the text of its panes back when it goes.
        CHECK(bar.texts.size() == 4 && bar.texts[3] == _T("(none)"));
    }

    auto* plain = new CFrameWnd;
    CHECK(plain->Create(nullptr, _T("plain"), WS_POPUP, CRect(0, 0, 100, 100)));
    {
        StatusBar bar;
        CHECK(Throws([&] { bar.Create(plain); }));
    }
    plain->DestroyWindow();

    std::printf(failures ? "status bar: %d checks failed\n" : "status bar: all checks passed\n", failures);
    ::TerminateProcess(::GetCurrentProcess(), failures ? 1 : 0);
}
