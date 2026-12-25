// CReBar: creation, bands with toolbars and other windows, layout, hidden
// bars, notifications, tool hit test and update. Runs against either library.
#include <afxwin.h>
#include <afxext.h>
#include <afxcmn.h>
#include <afxpriv.h>

#include <cstdio>
#include <initializer_list>

namespace {
#define CHECK(test) do { if (!(test)) { std::printf("failed line %d: %s\n", __LINE__, #test); ::TerminateProcess(::GetCurrentProcess(), 1); } } while (0)

class App : public CWinApp {} app;

class Frame : public CFrameWnd {
public:
    using CFrameWnd::m_bInRecalcLayout;
    void PostNcDestroy() override {}
    void RecalcLayout(BOOL notify) override {
        ++layouts;
        CFrameWnd::RecalcLayout(notify);
    }
    BOOL OnCmdMsg(UINT id, int code, void* extra, AFX_CMDHANDLERINFO* info) override {
        if (code == CN_UPDATE_COMMAND_UI && id == 900) {
            static_cast<CCmdUI*>(extra)->Enable(enable);
            return TRUE;
        }
        return CFrameWnd::OnCmdMsg(id, code, extra, info);
    }
    int layouts = 0;
    BOOL enable = FALSE;
};

class Owner : public CWnd {
public:
    LRESULT WindowProc(UINT message, WPARAM wp, LPARAM lp) override {
        if (message == WM_SETMESSAGESTRING || message == WM_POPMESSAGESTRING) {
            last = message;
            key = wp;
            return 77;
        }
        return CWnd::WindowProc(message, wp, lp);
    }
    UINT last = 0;
    WPARAM key = 0;
};

class Bar : public CReBar {
public:
    using CReBar::OnChildNotify;
    BOOL PreCreateWindow(CREATESTRUCT& create) override {
        created = create.style;
        return CReBar::PreCreateWindow(create);
    }
    LRESULT DefWindowProc(UINT message, WPARAM wp, LPARAM lp) override {
        if (message == RB_INSERTBAND) inserted = *reinterpret_cast<REBARBANDINFO*>(lp);
        return CReBar::DefWindowProc(message, wp, lp);
    }
    bool Hidden(int band) {
        REBARBANDINFO info{};
        info.cbSize = GetReBarBandInfoSize();
        info.fMask = RBBIM_STYLE;
        CHECK(GetReBarCtrl().GetBandInfo(band, &info));
        return (info.fStyle & RBBS_HIDDEN) != 0;
    }
    DWORD created = 0;
    REBARBANDINFO inserted{};
};

class ToolBar : public CToolBar {
public:
    void Make(CWnd* parent, UINT id) {
        static const UINT ids[] = {100, 101, ID_SEPARATOR, 102, 103};
        CHECK(CreateEx(parent, TBSTYLE_FLAT, WS_CHILD | WS_VISIBLE | CBRS_ALIGN_TOP, CRect(0, 0, 0, 0), id));
        CBitmap images;
        CHECK(images.CreateBitmap(64, 15, 1, 1, nullptr));
        CHECK(SetBitmap(static_cast<HBITMAP>(images.Detach())));
        CHECK(SetButtons(ids, 5));
    }
};

void Creation(Frame& frame) {
    struct { DWORD style, bar; UINT id; } cases[] = {
        {WS_CHILD | WS_VISIBLE | CBRS_TOP, CBRS_ALIGN_TOP | CBRS_BORDER_TOP | CBRS_BORDER_3D | CBRS_HIDE_INPLACE, AFX_IDW_REBAR},
        {WS_CHILD | WS_VISIBLE | CBRS_TOP, CBRS_ALIGN_TOP | CBRS_BORDER_TOP | CBRS_BORDER_3D, 300},
        {WS_CHILD | CBRS_ALIGN_BOTTOM | CBRS_TOOLTIPS, CBRS_ALIGN_BOTTOM | CBRS_TOOLTIPS, 300}
    };
    for (const auto& test : cases) {
        Bar bar;
        CHECK(bar.m_cxLeftBorder == 0 && bar.m_cyTopBorder == 0 && bar.m_cxRightBorder == 0 && bar.m_cyBottomBorder == 0);
        CHECK(bar.GetReBarBandInfoSize() <= sizeof(REBARBANDINFO));
        CHECK(bar.Create(&frame, RBS_BANDBORDERS, test.style, test.id));
        CHECK(bar.m_dwStyle == test.bar && bar.GetDlgCtrlID() == static_cast<int>(test.id));
        constexpr DWORD fixed = CCS_NOPARENTALIGN | CCS_NOMOVEY | CCS_NODIVIDER | CCS_NORESIZE | RBS_VARHEIGHT;
        CHECK((bar.created & 0xffff) == (fixed | RBS_BANDBORDERS));
        wchar_t name[40];
        ::GetClassNameW(bar, name, 40);
        CHECK(!::lstrcmpiW(name, REBARCLASSNAMEW));
        CHECK(frame.GetControlBar(test.id) == &bar);
        bar.DestroyWindow();
    }
}

void Bands(Frame& frame) {
    Bar bar;
    CHECK(bar.Create(&frame));
    frame.RecalcLayout(TRUE);
    CHECK(bar.CalcFixedLayout(FALSE, TRUE) == CSize(0, 0));

    ToolBar tools, others;
    tools.Make(&bar, 401);
    others.Make(&frame, 402);
    CEdit edit;
    CHECK(edit.Create(WS_CHILD | WS_VISIBLE | WS_BORDER, CRect(0, 0, 120, 22), &bar, 403));
    CBitmap background;
    CHECK(background.CreateBitmap(8, 8, 1, 1, nullptr));

    const CSize size = tools.CalcFixedLayout(FALSE, TRUE);
    frame.layouts = 0;
    CHECK(bar.AddBar(&tools, L"Tools"));
    CHECK(frame.layouts > 0);
    CHECK(bar.inserted.fMask == (RBBIM_CHILD | RBBIM_CHILDSIZE | RBBIM_SIZE | RBBIM_STYLE | RBBIM_TEXT));
    CHECK(bar.inserted.fStyle == (RBBS_GRIPPERALWAYS | RBBS_FIXEDBMP) && bar.inserted.hwndChild == tools);
    CHECK(bar.inserted.cx == UINT(size.cx) && bar.inserted.cxMinChild == UINT(size.cx) && bar.inserted.cyMinChild == UINT(size.cy));

    CHECK(bar.AddBar(&others, RGB(1, 2, 3), RGB(4, 5, 6), nullptr, RBBS_BREAK | RBBS_USECHEVRON));
    CHECK(bar.inserted.fMask == (RBBIM_CHILD | RBBIM_CHILDSIZE | RBBIM_SIZE | RBBIM_STYLE | RBBIM_COLORS | RBBIM_IDEALSIZE));
    CHECK(bar.inserted.clrFore == RGB(1, 2, 3) && bar.inserted.clrBack == RGB(4, 5, 6));
    CHECK(bar.inserted.cxIdeal == UINT(size.cx) && bar.inserted.cxMinChild == UINT(size.cy));
    CHECK(others.GetParent() == &bar);

    CHECK(bar.AddBar(&edit, nullptr, &background, RBBS_BREAK));
    CHECK((bar.inserted.fMask & RBBIM_BACKGROUND) && bar.inserted.hbmBack == static_cast<HBITMAP>(background));
    CHECK(bar.inserted.cx == 120 && bar.inserted.cyMinChild == 22);

    bool thrown = false;
    try {
        bar.AddBar(nullptr, L"none");
    } catch (CInvalidArgException* exception) {
        thrown = true;
        exception->Delete();
    }
    CHECK(thrown && bar.GetReBarCtrl().GetBandCount() == 3);

    // The bar is as large as its bands and its borders.
    frame.RecalcLayout(TRUE);
    auto bands = [&] {
        CRect all(0, 0, 0, 0), rect;
        for (int i = 0; i < 3; ++i) {
            if (bar.Hidden(i)) continue;
            CHECK(bar.GetReBarCtrl().GetRect(i, &rect));
            all.UnionRect(all, rect);
        }
        return all.Size();
    };
    CSize all = bands();
    CHECK(bar.CalcFixedLayout(FALSE, TRUE) == all + CSize(0, 2));
    CHECK(bar.CalcFixedLayout(TRUE, TRUE) == CSize(32767, all.cy + 2));
    CHECK(bar.CalcFixedLayout(TRUE, FALSE) == CSize(all.cx, 32767));
    CRect window, client;
    bar.GetWindowRect(&window);
    bar.GetClientRect(&client);
    CHECK(window.Height() == all.cy + 2 && client.Height() == all.cy);

    // The layout hides the band of a hidden bar.
    frame.ShowControlBar(&others, FALSE, FALSE);
    frame.RecalcLayout(TRUE);
    CHECK(bar.Hidden(1) && !bar.Hidden(0) && !bar.Hidden(2) && bands().cy < all.cy);
    others.DelayShow(TRUE);
    bar.CalcFixedLayout(TRUE, TRUE);
    CHECK(!bar.Hidden(1) && (others.GetStyle() & WS_VISIBLE));
    edit.ShowWindow(SW_HIDE);
    bar.CalcFixedLayout(TRUE, TRUE);
    CHECK(bar.Hidden(2));
    CHECK(bar.SendMessage(RB_SHOWBAND, 2, TRUE) && !bar.Hidden(2) && (edit.GetStyle() & WS_VISIBLE));
    CHECK(!bar.SendMessage(RB_SHOWBAND, 50, TRUE));
    bar.DestroyWindow();
}

void Messages(Frame& frame) {
    Bar bar;
    CHECK(bar.Create(&frame));

    NMHDR header{bar, UINT(bar.GetDlgCtrlID()), UINT(RBN_HEIGHTCHANGE)};
    for (int code : {RBN_HEIGHTCHANGE, RBN_ENDDRAG}) {
        header.code = code;
        LRESULT result = 5;
        frame.layouts = 0;
        CHECK(bar.OnChildNotify(WM_NOTIFY, header.idFrom, reinterpret_cast<LPARAM>(&header), &result));
        CHECK(result == 0 && frame.layouts == 1);
        // The bar changes its height during a layout itself.
        frame.m_bInRecalcLayout = TRUE;
        CHECK(bar.OnChildNotify(WM_NOTIFY, header.idFrom, reinterpret_cast<LPARAM>(&header), &result));
        CHECK(frame.layouts == 1);
        frame.m_bInRecalcLayout = FALSE;
    }
    header.code = RBN_BEGINDRAG;
    CHECK(!bar.OnChildNotify(WM_NOTIFY, header.idFrom, reinterpret_cast<LPARAM>(&header), nullptr));
    frame.layouts = 0;
    bar.SendMessage(WM_RECALCPARENT);
    CHECK(frame.layouts == 1);

    Owner owner;
    CHECK(owner.Create(L"STATIC", nullptr, WS_CHILD, CRect(0, 0, 1, 1), &frame, 7));
    bar.SetOwner(&owner);
    CHECK(bar.SendMessage(WM_SETMESSAGESTRING, 5) == 77 && owner.last == WM_SETMESSAGESTRING && owner.key == 5);
    CHECK(bar.SendMessage(WM_POPMESSAGESTRING, 6) == 77 && owner.last == WM_POPMESSAGESTRING && owner.key == 6);
    bar.SetOwner(nullptr);
    owner.DestroyWindow();

    // Borders outside of the client area.
    bar.m_dwStyle = CBRS_ALIGN_TOP | CBRS_BORDER_ANY;
    bar.SetBorders(3, 4, 5, 6);
    NCCALCSIZE_PARAMS params{};
    params.rgrc[0] = CRect(10, 10, 210, 60);
    bar.SendMessage(WM_NCCALCSIZE, FALSE, reinterpret_cast<LPARAM>(&params));
    CHECK(CRect(params.rgrc[0]) == CRect(15, 16, 203, 52));
    params.rgrc[0] = CRect(10, 10, 210, 60);
    bar.m_dwStyle = CBRS_ALIGN_LEFT | CBRS_BORDER_ANY;
    bar.SendMessage(WM_NCCALCSIZE, FALSE, reinterpret_cast<LPARAM>(&params));
    CHECK(CRect(params.rgrc[0]) == CRect(16, 15, 202, 53));
    bar.DestroyWindow();
}

class Child : public CWnd {
public:
    INT_PTR OnToolHitTest(CPoint point, TOOLINFO*) const override {
        asked = point;
        return 1234;
    }
    mutable CPoint asked{0, 0};
};

void Children(Frame& frame) {
    Bar bar;
    CHECK(bar.Create(&frame));
    bar.SetWindowPos(nullptr, 0, 0, 400, 60, SWP_NOZORDER | SWP_NOACTIVATE);
    Child child;
    CHECK(child.Create(L"STATIC", nullptr, WS_CHILD | WS_VISIBLE, CRect(50, 10, 90, 40), &bar, 11));
    const HWND other = ::CreateWindowW(L"EDIT", nullptr, WS_CHILD | WS_VISIBLE, 200, 10, 40, 30, bar,
                                       reinterpret_cast<HMENU>(14), nullptr, nullptr);
    CHECK(bar.OnToolHitTest(CPoint(60, 20), nullptr) == 1234 && child.asked == CPoint(60, 20));
    TOOLINFO info{};
    info.cbSize = sizeof(info);
    CHECK(bar.OnToolHitTest(CPoint(210, 20), &info) == 14 && info.uId == reinterpret_cast<UINT_PTR>(other));
    CHECK(bar.OnToolHitTest(CPoint(150, 20), nullptr) == -1);
    child.ShowWindow(SW_HIDE);
    CHECK(bar.OnToolHitTest(CPoint(60, 20), nullptr) == -1);
    ::DestroyWindow(other);
    child.DestroyWindow();

    CButton known, unknown;
    CHECK(known.Create(L"a", WS_CHILD | WS_VISIBLE, CRect(0, 0, 20, 20), &bar, 900));
    CHECK(unknown.Create(L"b", WS_CHILD | WS_VISIBLE, CRect(30, 0, 50, 20), &bar, 901));
    frame.enable = FALSE;
    bar.OnUpdateCmdUI(&frame, FALSE);
    CHECK(!known.IsWindowEnabled() && unknown.IsWindowEnabled());
    frame.enable = TRUE;
    bar.OnUpdateCmdUI(&frame, TRUE);
    CHECK(known.IsWindowEnabled() && !unknown.IsWindowEnabled());
    bar.DestroyWindow();
}
}  // namespace

int main() {
    ::setvbuf(stdout, nullptr, _IONBF, 0);
    CHECK(::AfxWinInit(::GetModuleHandleW(nullptr), nullptr, ::GetCommandLineW(), 0));
    Frame frame;
    CHECK(frame.Create(nullptr, L"rebar", WS_OVERLAPPEDWINDOW, CRect(60, 60, 760, 560)));
    frame.ShowWindow(SW_SHOWNOACTIVATE);
    Creation(frame);
    Bands(frame);
    Messages(frame);
    Children(frame);
    frame.DestroyWindow();
    std::puts("rebar tests passed");
    ::TerminateProcess(::GetCurrentProcess(), 0);
}
