// CStatusBar: creation, panes, layout, size grip, messages of its own, owner
// drawing and command updates. Runs against either library.
#include <afxwin.h>
#include <afxext.h>
#include <afxcmn.h>
#include <afxpriv.h>
#include <cstdio>
#include <vector>

#define CHECK(test) do { if (!(test)) { std::printf("failed line %d: %s\n", __LINE__, #test); ::TerminateProcess(::GetCurrentProcess(), 1); } } while (0)

namespace {

CWinApp application;

class Bar : public CStatusBar {
public:
    using CStatusBar::m_nMinHeight;
    using CStatusBar::UpdateAllPanes;
    std::vector<int> drawn;
    CString drawnText;
    void DrawItem(LPDRAWITEMSTRUCT item) override {
        drawn.push_back(static_cast<int>(item->itemID));
        drawnText = reinterpret_cast<const wchar_t*>(item->itemData);
    }

    // The right edges of the parts of the control.
    std::vector<int> Edges() {
        std::vector<int> edges(256);
        edges.resize(static_cast<int>(SendMessage(SB_GETPARTS, 256, reinterpret_cast<LPARAM>(edges.data()))));
        return edges;
    }
    int WidthOf(int index) const {
        UINT id, style;
        int width;
        GetPaneInfo(index, id, style, width);
        return width;
    }
    CString TextOfControl(int index) {
        wchar_t text[256] = L"";
        DefWindowProc(SB_GETTEXTW, index, reinterpret_cast<LPARAM>(text));
        return text;
    }
};

class Frame : public CFrameWnd {
public:
    BOOL OnCmdMsg(UINT id, int code, void* extra, AFX_CMDHANDLERINFO* info) override {
        if (code == CN_UPDATE_COMMAND_UI) {
            auto* ui = static_cast<CCmdUI*>(extra);
            if (id == 101) { ui->SetCheck(1); return TRUE; }
            if (id == 102) { ui->Enable(FALSE); return TRUE; }
            if (id == 103) { ui->SetText(L"updated"); return TRUE; }
        }
        return CFrameWnd::OnCmdMsg(id, code, extra, info);
    }
};

struct Borders {
    int horizontal, vertical, between;
};

Borders BordersOf(Bar& bar) {
    Borders borders{};
    bar.SendMessage(SB_GETBORDERS, 0, reinterpret_cast<LPARAM>(&borders));
    return borders;
}

int GripWidth(Bar& bar) {
    return ::GetSystemMetrics(SM_CXVSCROLL) + 2 * ::GetSystemMetrics(SM_CXBORDER) + BordersOf(bar).horizontal;
}

int TextHeight(Bar& bar, TEXTMETRIC& metrics) {
    CClientDC dc(&bar);
    CFont* old = dc.SelectObject(bar.GetFont());
    dc.GetTextMetrics(&metrics);
    dc.SelectObject(old);
    return metrics.tmHeight - metrics.tmInternalLeading + 1 + 2 * BordersOf(bar).vertical;
}

const UINT indicators[] = {ID_SEPARATOR, ID_INDICATOR_CAPS, ID_INDICATOR_NUM};

void TestCreation(Frame& frame) {
    {
        Bar bar;
        CHECK(bar.GetCount() == 0 && bar.GetBorders() == CRect(0, 2, 0, 0) && bar.m_nMinHeight == 0);
        CHECK(bar.Create(&frame));
        CHECK(bar.GetDlgCtrlID() == AFX_IDW_STATUS_BAR && (bar.GetStyle() & SBARS_SIZEGRIP));
        CHECK(bar.GetBarStyle() == CBRS_ALIGN_BOTTOM);    // The control has a border of its own.
        CRect rect(0, 0, 200, 50);
        bar.CalcInsideRect(rect, TRUE);
        CHECK(rect == CRect(0, 2, 200 - GripWidth(bar), 50));
        bar.DestroyWindow();
    }
    {
        // Without a sizing border around the parent there is no grip.
        CWnd parent;
        CHECK(parent.Create(nullptr, L"", WS_CHILD, CRect(0, 0, 100, 100), &frame, 50));
        Bar bar;
        CHECK(bar.Create(&parent, WS_CHILD | WS_VISIBLE | CBRS_TOP) && !(bar.GetStyle() & SBARS_SIZEGRIP));
        CRect rect(0, 0, 200, 50);
        bar.CalcInsideRect(rect, TRUE);
        CHECK(rect == CRect(0, 4, 200, 50));
        bar.DestroyWindow();
        parent.DestroyWindow();
    }
}

void TestIndicators(Frame& frame) {
    Bar bar;
    CHECK(bar.Create(&frame) && bar.SetIndicators(indicators, 3) && bar.GetCount() == 3);
    UINT id, style;
    int width;
    bar.GetPaneInfo(0, id, style, width);
    CHECK(id == 0 && style == (SBPS_STRETCH | SBPS_NOBORDERS) && width == ::GetSystemMetrics(SM_CXSCREEN) / 4);
    bar.GetPaneInfo(1, id, style, width);
    CString caps;
    CHECK(caps.LoadString(ID_INDICATOR_CAPS) && bar.GetPaneText(1) == caps && bar.TextOfControl(1) == caps);
    {
        CClientDC dc(&bar);
        CFont* old = dc.SelectObject(bar.GetFont());
        CHECK(id == ID_INDICATOR_CAPS && style == SBPS_NORMAL && width == dc.GetTextExtent(caps).cx);
        dc.SelectObject(old);
    }
    CHECK(bar.CommandToIndex(ID_INDICATOR_NUM) == 2 && bar.CommandToIndex(77) == -1 && bar.GetItemID(2) == ID_INDICATOR_NUM);

    const UINT unknown[] = {ID_SEPARATOR, 12345};
    CHECK(!bar.SetIndicators(unknown, 2) && bar.GetCount() == 2);    // There is no such string.
    CHECK(bar.SetIndicators(nullptr, 4) && bar.GetCount() == 4 && bar.WidthOf(3) == 0 && bar.GetItemID(3) == 0);
    CHECK(bar.SetIndicators(indicators, 0) && bar.GetCount() == 0);
    bar.DestroyWindow();
}

void TestLayout(Frame& frame) {
    Bar bar;
    CHECK(bar.Create(&frame) && bar.SetIndicators(indicators, 3));
    TEXTMETRIC metrics;
    const int height = TextHeight(bar, metrics) + 2;
    CHECK(bar.CalcFixedLayout(TRUE, TRUE) == CSize(32767, height));
    CHECK(bar.CalcFixedLayout(FALSE, TRUE) == CSize(32767, height));
    CHECK(bar.CalcFixedLayout(TRUE, FALSE) == CSize(32767, height - 2));
    frame.RecalcLayout();
    CRect window, client;
    bar.GetWindowRect(window);
    frame.GetClientRect(client);
    CHECK(window.Width() == client.Width() && window.Height() == height);

    // The other panes keep their widths, the first one gets the rest.
    const Borders borders = BordersOf(bar);
    auto edges = bar.Edges();
    CHECK(edges.size() == 3 && edges[2] == borders.horizontal + window.Width() - GripWidth(bar));
    CHECK(edges[2] - edges[1] == bar.WidthOf(2) + 6 + borders.between);
    CHECK(edges[1] - edges[0] == bar.WidthOf(1) + 6 + borders.between);

    bar.SetPaneStyle(0, SBPS_NORMAL);
    CHECK(bar.Edges()[0] == borders.horizontal + bar.WidthOf(0) + 6);
    bar.SetPaneInfo(0, 1, SBPS_STRETCH, 50);
    bar.SetPaneInfo(1, 2, SBPS_STRETCH, 50);
    bar.SetPaneInfo(2, 3, SBPS_NORMAL, 30);
    edges = bar.Edges();
    CHECK(edges[2] == borders.horizontal + window.Width() - GripWidth(bar) && edges[2] - edges[1] == 36 + borders.between);
    const int difference = (edges[1] - edges[0] - borders.between) - (edges[0] - borders.horizontal);
    CHECK(difference == 0 || difference == 1);    // Equal shares
    bar.SetPaneInfo(2, 3, SBPS_NORMAL, 5000);     // No space is left.
    CHECK(bar.Edges()[0] == borders.horizontal + 56 && bar.Edges()[1] == borders.horizontal + 112 + borders.between);

    CHECK(bar.SendMessage(SB_SETMINHEIGHT, 60) != -1 && bar.m_nMinHeight == 60);
    CHECK(bar.CalcFixedLayout(TRUE, TRUE).cy == 60);
    bar.SendMessage(SB_SETMINHEIGHT, 0);
    static_cast<CControlBar&>(bar).SetBorders(5, 6, 7, 8);
    CHECK(bar.CalcFixedLayout(TRUE, TRUE).cy == TextHeight(bar, metrics) + 14);
    NCCALCSIZE_PARAMS sizes{};
    ::SetRect(&sizes.rgrc[0], 0, 0, 200, 100);
    bar.SendMessage(WM_NCCALCSIZE, FALSE, reinterpret_cast<LPARAM>(&sizes));
    CHECK(CRect(sizes.rgrc[0]) == CRect(5, 4, 193, 92));    // The usual border is in the client area.
    bar.DestroyWindow();
}

void TestPanes(Frame& frame) {
    Bar bar;
    CHECK(bar.Create(&frame) && bar.SetIndicators(indicators, 3));
    frame.RecalcLayout();
    CHECK(bar.SetPaneText(1, L"one") && bar.GetPaneText(1) == L"one" && bar.TextOfControl(1) == L"one");
    CHECK(bar.SetPaneText(2, L"two", FALSE) && bar.GetPaneText(2) == L"two" && bar.TextOfControl(2) != L"two");
    bar.UpdateAllPanes(FALSE, TRUE);
    CHECK(bar.TextOfControl(2) == L"two");
    CHECK(bar.SetPaneText(2, nullptr) && bar.GetPaneText(2).IsEmpty());

    // The control has no text for a disabled pane, but the bar keeps it.
    bar.SetPaneStyle(1, SBPS_DISABLED | SBPS_POPOUT);
    CHECK(bar.GetPaneStyle(1) == (SBPS_DISABLED | SBPS_POPOUT));
    CHECK(bar.TextOfControl(1).IsEmpty() && bar.GetPaneText(1) == L"one");
    bar.SetPaneStyle(1, SBPS_POPOUT);
    CHECK(bar.TextOfControl(1) == L"one");
    CHECK(HIWORD(bar.SendMessage(SB_GETTEXTLENGTHW, 1)) == SBT_POPOUT);

    bar.UpdateWindow();
    CHECK(bar.drawn.empty());
    bar.SetPaneInfo(1, 9, SBPS_OWNERDRAW, 40);
    bar.Invalidate();
    bar.UpdateWindow();
    CHECK(!bar.drawn.empty() && bar.drawn[0] == 1 && bar.GetPaneText(1) == L"one");
    CHECK(bar.drawnText == L"one");
    bar.DestroyWindow();
}

void TestMessages(Frame& frame) {
    Bar bar;
    CHECK(bar.Create(&frame));
    wchar_t text[20] = L"old";
    CHECK(bar.SendMessage(WM_SETTEXT, 0, reinterpret_cast<LPARAM>(L"none")) == -1);    // No pane for messages
    CHECK(bar.SendMessage(WM_GETTEXTLENGTH) == 0);
    const UINT ids[] = {ID_INDICATOR_CAPS, ID_SEPARATOR};
    CHECK(bar.SetIndicators(ids, 2));
    CHECK(bar.GetPaneStyle(1) == SBPS_NORMAL);    // Only a first pane stretches.
    CHECK(bar.SendMessage(WM_SETTEXT, 0, reinterpret_cast<LPARAM>(L"message")) == 0);
    CHECK(bar.GetPaneText(1) == L"message" && bar.SendMessage(WM_GETTEXTLENGTH) == 7);
    CHECK(bar.SendMessage(WM_GETTEXT, 20, reinterpret_cast<LPARAM>(text)) == 8 && CString(text) == L"message");
    CHECK(bar.SendMessage(WM_GETTEXT, 5, reinterpret_cast<LPARAM>(text)) == 5 && CString(text) == L"mess");

    frame.RecalcLayout();
    CRect window;
    bar.GetWindowRect(window);
    CHECK(bar.SendMessage(WM_NCHITTEST, 0, MAKELPARAM(window.left - 30, window.top - 30)) == HTCLIENT);
    CHECK(bar.SendMessage(WM_NCHITTEST, 0, MAKELPARAM(window.left + 5, window.top + 5)) == HTCLIENT);
    CHECK(bar.SendMessage(WM_NCHITTEST, 0, MAKELPARAM(window.right - 3, window.bottom - 3)) == HTBOTTOMRIGHT);
    bar.DestroyWindow();
}

void TestUpdates(Frame& frame) {
    Bar bar;
    CHECK(bar.Create(&frame) && bar.SetIndicators(nullptr, 4));
    for (int i = 0; i < 4; ++i) bar.SetPaneInfo(i, 101 + i, SBPS_NORMAL, 40);
    bar.OnUpdateCmdUI(&frame, TRUE);
    CHECK(bar.GetPaneStyle(0) == SBPS_POPOUT && bar.GetPaneStyle(1) == SBPS_DISABLED && bar.GetPaneText(2) == L"updated");
    CHECK(bar.GetPaneStyle(3) == SBPS_NORMAL);    // Panes need no handler.
    bar.DestroyWindow();
}

} // namespace

int main() {
    std::setvbuf(stdout, nullptr, _IONBF, 0);
    CHECK(AfxWinInit(::GetModuleHandle(nullptr), nullptr, L"", SW_SHOW));
    auto* frame = new Frame;
    CHECK(frame->Create(nullptr, L"Status bar", WS_OVERLAPPEDWINDOW, CRect(20, 20, 620, 420)));
    frame->ShowWindow(SW_SHOWNOACTIVATE);
    TestCreation(*frame);
    TestIndicators(*frame);
    TestLayout(*frame);
    TestPanes(*frame);
    TestMessages(*frame);
    TestUpdates(*frame);
    frame->DestroyWindow();
    std::puts("classic status bar passed");
    ::TerminateProcess(::GetCurrentProcess(), 0);
}
