// CMFCToolTipCtrl and CMFCReBar.
#include <afxwin.h>
#include <afxext.h>
#include <afxcontrolbars.h>
#include <cstdio>
#include <string>

static int checks, failures;
#define CHECK(condition) (++checks, (condition) ? (void)0 : (void)(++failures, printf("line %d: %s\n", __LINE__, #condition)))

static CWinApp application;

struct Frame : CFrameWndEx {
    int layouts = 0;
    void RecalcLayout(BOOL notify = TRUE) override {
        ++layouts;
        CFrameWndEx::RecalcLayout(notify);
    }
};

struct Bar : CMFCToolBar {
    int hit = -1;
    int HitTest(CPoint) override { return hit; }
    static CMFCToolBarImages& Images() { return m_Images; }
    BOOL Build(CWnd* parent, UINT id, int buttons) {
        if (!CreateEx(parent, TBSTYLE_FLAT, WS_CHILD | WS_VISIBLE | CBRS_TOP | CBRS_GRIPPER | CBRS_SIZE_DYNAMIC, CRect(1, 1, 1, 1), id)) return FALSE;
        for (int i = 0; i < buttons; ++i) InsertButton(CMFCToolBarButton(1000 + i, i, L"Button"));
        AdjustLayout();
        return TRUE;
    }
};

static void Pump() {
    MSG message;
    while (::PeekMessage(&message, nullptr, 0, 0, PM_REMOVE)) {
        ::TranslateMessage(&message);
        ::DispatchMessage(&message);
    }
}

// ---------------------------------------------------------------------------
// Tooltips
// ---------------------------------------------------------------------------

struct Tip : CMFCToolTipCtrl {
    explicit Tip(CMFCToolTipInfo* params = nullptr) : CMFCToolTipCtrl(params) {}
    using CMFCToolTipCtrl::GetFixedWidth;
    using CMFCToolTipCtrl::GetHotButton;
    using CMFCToolTipCtrl::m_pHotButton;
    using CMFCToolTipCtrl::m_pToolBarImages;
    using CMFCToolTipCtrl::m_sizeImage;
    using CMFCToolTipCtrl::m_strDescription;

    CSize icon = CSize(0, 0), label = CSize(0, 0), description = CSize(0, 0);
    CRect labelRect = CRect(0, 0, 0, 0), descriptionRect = CRect(0, 0, 0, 0), iconRect = CRect(0, 0, 0, 0), borderRect = CRect(0, 0, 0, 0);
    int separatorLeft = 0, separatorRight = 0, separatorY = 0;
    COLORREF textColor = 0, lineColor = 0;
    std::string calls;   // of the last painting

    CSize GetIconSize() override { return icon; }
    void OnFillBackground(CDC* dc, CRect rect, COLORREF& text, COLORREF& line) override {
        calls = "f";
        CMFCToolTipCtrl::OnFillBackground(dc, rect, text, line);
    }
    void OnDrawBorder(CDC* dc, CRect rect, COLORREF line) override {
        calls += 'b';
        borderRect = rect;
        lineColor = line;
        CMFCToolTipCtrl::OnDrawBorder(dc, rect, line);
    }
    BOOL OnDrawIcon(CDC* dc, CRect rect) override {
        calls += 'i';
        iconRect = rect;
        return CMFCToolTipCtrl::OnDrawIcon(dc, rect);
    }
    CSize OnDrawLabel(CDC* dc, CRect rect, BOOL calculate) override {
        const CSize size = CMFCToolTipCtrl::OnDrawLabel(dc, rect, calculate);
        if (calculate) label = size;
        else {
            calls += 'l';
            labelRect = rect;
            textColor = dc->GetTextColor();
        }
        return size;
    }
    CSize OnDrawDescription(CDC* dc, CRect rect, BOOL calculate) override {
        const CSize size = CMFCToolTipCtrl::OnDrawDescription(dc, rect, calculate);
        if (calculate) description = size;
        else {
            calls += 'd';
            descriptionRect = rect;
        }
        return size;
    }
    void OnDrawSeparator(CDC* dc, int left, int right, int y) override {
        calls += 's';
        separatorLeft = left;
        separatorRight = right;
        separatorY = y;
        CMFCToolTipCtrl::OnDrawSeparator(dc, left, right, y);
    }
};

static CRect Show(Tip& tip, CWnd& owner, const wchar_t* text) {
    TOOLINFO tool = {};
    tool.cbSize = TTTOOLINFO_V1_SIZE;
    tool.hwnd = owner.m_hWnd;
    tool.uId = 1;
    tool.uFlags = TTF_TRACK | TTF_ABSOLUTE;
    tool.lpszText = const_cast<wchar_t*>(text);
    tip.SendMessage(TTM_ADDTOOL, 0, reinterpret_cast<LPARAM>(&tool));
    tip.SendMessage(TTM_TRACKPOSITION, 0, MAKELPARAM(120, 130));
    tip.SendMessage(TTM_TRACKACTIVATE, TRUE, reinterpret_cast<LPARAM>(&tool));
    tip.RedrawWindow(nullptr, nullptr, RDW_INVALIDATE | RDW_ERASE | RDW_UPDATENOW);
    CRect rect;
    tip.GetWindowRect(rect);
    return rect;
}

static void Hide(Tip& tip, CWnd& owner) {
    TOOLINFO tool = {};
    tool.cbSize = TTTOOLINFO_V1_SIZE;
    tool.hwnd = owner.m_hWnd;
    tool.uId = 1;
    tip.SendMessage(TTM_TRACKACTIVATE, FALSE, reinterpret_cast<LPARAM>(&tool));
    tip.SendMessage(TTM_DELTOOL, 0, reinterpret_cast<LPARAM>(&tool));
}

static int Larger(int a, int b) { return a > b ? a : b; }

static void TestTipParameters() {
    CMFCToolTipInfo info;
    info.m_nMaxDescrWidth = 77;
    info.m_clrFill = RGB(1, 2, 3);
    Tip tip(&info);
    CHECK(tip.GetParams().m_nMaxDescrWidth == 77 && tip.GetParams().m_clrFill == RGB(1, 2, 3));
    tip.SetParams(nullptr);
    CHECK(tip.GetParams().m_nMaxDescrWidth == 200 && tip.GetParams().m_clrFill == static_cast<COLORREF>(-1));
    CHECK(tip.GetParams().m_bBoldLabel && tip.GetParams().m_bDrawSeparator && !tip.GetParams().m_bBalloonTooltip);
    tip.SetFixedWidth(100, 220);
    CHECK(tip.GetFixedWidth() == 100);
    tip.m_sizeImage = CSize(32, 32);
    CHECK(tip.GetFixedWidth() == 100);
    tip.m_sizeImage = CSize(33, 32);
    CHECK(tip.GetFixedWidth() == 220);
}

static void TestTipLayout(Frame& frame) {
    const int marginX = 6, marginY = 4;
    {
        Tip tip;
        CHECK(tip.Create(&frame));
        CHECK(!(tip.GetStyle() & WS_BORDER));

        // Only a label.
        CRect rect = Show(tip, frame, L"Label");
        CHECK(tip.label.cx > 0 && tip.label.cy > 0);
        CHECK(rect.Size() == CSize(tip.label.cx + 2 * marginX, tip.label.cy + 2 * marginY));
        CHECK(tip.calls == "fbl");
        CHECK(tip.borderRect == CRect(CPoint(0, 0), rect.Size()));
        CHECK(tip.labelRect == CRect(CPoint(marginX, marginY), tip.label));
        Hide(tip, frame);

        // A description below it.
        tip.SetDescription(L"This text explains what the command does. It is long enough to need several lines.");
        rect = Show(tip, frame, L"Label");
        CHECK(tip.description.cx <= 200 && tip.description.cy > tip.label.cy);
        CHECK(rect.Size() == CSize(Larger(tip.label.cx, tip.description.cx) + 2 * marginX,
                                   tip.label.cy + tip.description.cy + 4 * marginY));
        CHECK(tip.calls == "fblsd");
        CHECK(tip.separatorLeft == marginX && tip.separatorRight == rect.Width() - marginX);
        CHECK(tip.separatorY == 2 * marginY + tip.label.cy);
        CHECK(tip.descriptionRect.top == tip.separatorY + marginY / 2 && tip.descriptionRect.left == marginX);
        Hide(tip, frame);
        CHECK(tip.m_strDescription.IsEmpty());   // it belonged to the hidden tool

        // An icon on the left, higher than the text.
        tip.icon = CSize(24, 90);
        rect = Show(tip, frame, L"Label");
        CHECK(rect.Size() == CSize(24 + tip.label.cx + 3 * marginX, 90 + 2 * marginY));
        CHECK(tip.calls == "fbil");
        CHECK(tip.iconRect == CRect(marginX, marginY, marginX + 24, marginY + 90));
        CHECK(tip.labelRect.left == 24 + 2 * marginX);
        Hide(tip, frame);
        tip.DestroyWindow();
    }
    {
        // Switched off: icon, description, separator. Colors of the program.
        CMFCToolTipInfo info;
        info.m_bDrawIcon = FALSE;
        info.m_bDrawSeparator = FALSE;
        info.m_clrText = RGB(1, 2, 3);
        info.m_clrBorder = RGB(4, 5, 6);
        info.m_clrFill = RGB(200, 210, 220);
        Tip tip(&info);
        tip.icon = CSize(16, 16);
        CHECK(tip.Create(&frame));
        tip.SetDescription(L"Text");
        Show(tip, frame, L"Label");
        CHECK(tip.calls == "fbld");
        CHECK(tip.textColor == RGB(1, 2, 3) && tip.lineColor == RGB(4, 5, 6));
        Hide(tip, frame);

        info.m_bDrawDescription = FALSE;
        tip.SetParams(&info);
        tip.SetDescription(L"Text");
        const CRect rect = Show(tip, frame, L"Label");
        CHECK(tip.calls == "fbl" && rect.Height() == tip.label.cy + 2 * marginY);
        Hide(tip, frame);

        // A fixed width counts for the whole window.
        info.m_bDrawDescription = TRUE;
        tip.SetParams(&info);
        tip.SetFixedWidth(300, 400);
        tip.SetDescription(L"Text");
        CHECK(Show(tip, frame, L"Label").Width() == 300);
        Hide(tip, frame);
        tip.DestroyWindow();
    }
    {
        Tip tip;
        CHECK(tip.Create(&frame));
        tip.SetDescription(L"Text");
        tip.SetLocation(CPoint(60, 70));
        // The tooltip makes room for a pointer in the lower part of the screen.
        const CRect rect = Show(tip, frame, L"Label");
        POINT pointer = {};
        if (::GetCursorPos(&pointer) && pointer.x >= 0 && pointer.x < 300 && pointer.y >= 0 && pointer.y < 300)
            CHECK(rect.TopLeft() == CPoint(60, 70));
        Hide(tip, frame);
        tip.DestroyWindow();
    }
    {
        CMFCToolTipInfo info;
        info.m_bBalloonTooltip = TRUE;
        Tip tip(&info);
        CHECK(tip.Create(&frame));
        CHECK(tip.GetStyle() & TTS_BALLOON);
        Show(tip, frame, L"Label");
        CHECK(tip.calls.find('l') == std::string::npos);   // the control paints it
        Hide(tip, frame);
        tip.DestroyWindow();
    }
}

static void TestTipDrawing() {
    BITMAPINFO header = {};
    header.bmiHeader.biSize = sizeof(header.bmiHeader);
    header.bmiHeader.biWidth = 40;
    header.bmiHeader.biHeight = -30;
    header.bmiHeader.biPlanes = 1;
    header.bmiHeader.biBitCount = 32;
    void* pixels = nullptr;
    CBitmap bitmap;
    bitmap.Attach(::CreateDIBSection(nullptr, &header, DIB_RGB_COLORS, &pixels, nullptr, 0));
    CDC dc;
    dc.CreateCompatibleDC(nullptr);
    CBitmap* const oldBitmap = dc.SelectObject(&bitmap);

    CMFCToolTipInfo info;
    info.m_clrFill = RGB(10, 20, 30);
    {
        Tip tip(&info);
        COLORREF text = RGB(1, 1, 1), line = RGB(2, 2, 2);
        tip.CMFCToolTipCtrl::OnFillBackground(&dc, CRect(0, 0, 40, 30), text, line);
        CHECK(dc.GetPixel(0, 0) == RGB(10, 20, 30) && dc.GetPixel(39, 29) == RGB(10, 20, 30));
        CHECK(text == RGB(1, 1, 1) && line == RGB(2, 2, 2));
        tip.CMFCToolTipCtrl::OnDrawBorder(&dc, CRect(5, 5, 30, 25), RGB(7, 8, 9));
        CHECK(dc.GetPixel(15, 5) == RGB(7, 8, 9) && dc.GetPixel(15, 24) == RGB(7, 8, 9));
        CHECK(dc.GetPixel(5, 15) == RGB(7, 8, 9) && dc.GetPixel(29, 15) == RGB(7, 8, 9));
        CHECK(dc.GetPixel(15, 15) == RGB(10, 20, 30));
        CPen pen(PS_SOLID, 1, RGB(90, 91, 92));
        CPen* const oldPen = dc.SelectObject(&pen);
        tip.CMFCToolTipCtrl::OnDrawSeparator(&dc, 8, 20, 15);
        CHECK(dc.GetPixel(8, 15) == RGB(90, 91, 92) && dc.GetPixel(19, 15) == RGB(90, 91, 92) && dc.GetPixel(20, 15) == RGB(10, 20, 30));
        dc.SelectObject(oldPen);
        CHECK(!tip.CMFCToolTipCtrl::OnDrawIcon(&dc, CRect(0, 0, 16, 16)));
    }
    // The gradient begins with the fill color at the top, but at the right for an angle of 0.
    info.m_clrFillGradient = RGB(210, 220, 230);
    for (int angle = -1; angle <= 0; ++angle) {
        info.m_nGradientAngle = angle;
        Tip tip(&info);
        COLORREF text = 0, line = 0;
        tip.CMFCToolTipCtrl::OnFillBackground(&dc, CRect(0, 0, 40, 30), text, line);
        const int topLeft = GetRValue(dc.GetPixel(1, 1)), topRight = GetRValue(dc.GetPixel(38, 1)), bottomLeft = GetRValue(dc.GetPixel(1, 28));
        if (angle == -1) CHECK(topLeft == topRight && bottomLeft > topLeft + 100);
        else CHECK(topLeft == bottomLeft && topLeft > topRight + 100);
    }
    dc.SelectObject(oldBitmap);
}

static void TestTipOfToolbar(Frame& frame) {
    static Bar bar;
    CHECK(bar.Build(&frame, 900, 3));
    CBitmap strip;
    {
        CClientDC screen(&frame);
        strip.CreateCompatibleBitmap(&screen, 48, 15);
    }
    Bar::Images().SetImageSize(CSize(16, 15));
    Bar::Images().AddImage(static_cast<HBITMAP>(strip.GetSafeHandle()));
    Tip tip;
    CHECK(tip.Create(&bar));
    bar.hit = 1;
    tip.GetHotButton();
    CHECK(tip.m_pHotButton == bar.GetButton(1) && tip.m_pToolBarImages == &Bar::Images());
    CHECK(tip.CMFCToolTipCtrl::GetIconSize() == CSize(16, 15));
    bar.hit = -1;
    tip.GetHotButton();
    CHECK(!tip.m_pHotButton && tip.CMFCToolTipCtrl::GetIconSize() == CSize(0, 0));
    tip.DestroyWindow();
    bar.DestroyWindow();
}

// ---------------------------------------------------------------------------
// Rebars
// ---------------------------------------------------------------------------

struct ReBar : CMFCReBar {
    REBARBANDINFO Band(int index) {
        REBARBANDINFO band = {};
        band.cbSize = GetReBarBandInfoSize();
        band.fMask = RBBIM_STYLE | RBBIM_CHILD | RBBIM_CHILDSIZE | RBBIM_IDEALSIZE;
        GetReBarCtrl().GetBandInfo(index, &band);
        return band;
    }
    // The height of all visible bands.
    int BandsHeight() {
        int height = 0;
        for (UINT i = 0; i < GetReBarCtrl().GetBandCount(); ++i) {
            CRect rect(0, 0, 0, 0);
            if (Band(i).fStyle & RBBS_HIDDEN) continue;
            GetReBarCtrl().GetRect(i, rect);
            height = Larger(height, rect.bottom);
        }
        return height;
    }
};

struct Child : CStatic {
    mutable CPoint point = CPoint(-1, -1);
    INT_PTR OnToolHitTest(CPoint position, TOOLINFO*) const override {
        point = position;
        return 77;
    }
};

template<class Action>
static bool Throws(Action action) {
    try {
        action();
    } catch (CInvalidArgException* error) {
        error->Delete();
        return true;
    }
    return false;
}

static CRect InFrame(CWnd& window, CWnd& frame) {
    CRect rect;
    ::GetWindowRect(window.m_hWnd, rect);
    frame.ScreenToClient(rect);
    return rect;
}

static void TestReBar(Frame& frame) {
    // The windows live as long as the frame.
    static ReBar rebar;
    static Child child;
    static Bar bar;
    CHECK(Throws([] { rebar.Create(nullptr); }));
    CHECK(rebar.Create(&frame));
    const DWORD style = CCS_NOPARENTALIGN | CCS_NOMOVEY | CCS_NODIVIDER | CCS_NORESIZE | RBS_VARHEIGHT | RBS_BANDBORDERS;
    CHECK((rebar.GetStyle() & style) == style);
    CHECK(rebar.GetPaneStyle() == (CBRS_TOP | CBRS_HIDE_INPLACE) && !rebar.CanFloat());
    CHECK(static_cast<void*>(&rebar.GetReBarCtrl()) == static_cast<void*>(&rebar));
    CHECK(Throws([] { rebar.AddBar(nullptr); }));
    CHECK(rebar.CalcFixedLayout(FALSE, TRUE) == CSize(32767, 0));

    CHECK(child.Create(L"", WS_CHILD | WS_VISIBLE, CRect(0, 0, 30, 40), &frame, 700));
    int layouts = frame.layouts;
    CHECK(rebar.AddBar(&child, RGB(1, 2, 3), RGB(4, 5, 6), L"Text", RBBS_GRIPPERALWAYS));
    CHECK(frame.layouts > layouts);
    CHECK(rebar.GetReBarCtrl().GetBandCount() == 1 && child.GetParent() == &rebar);
    REBARBANDINFO band = rebar.Band(0);
    CHECK(band.hwndChild == child.m_hWnd && band.cxMinChild == 30 && band.cyMinChild == 40);

    CHECK(bar.Build(&frame, 901, 4));
    CHECK(rebar.AddBar(&bar, nullptr, nullptr, RBBS_GRIPPERALWAYS | RBBS_BREAK));
    band = rebar.Band(1);
    const CSize toolbar = bar.CalcFixedLayout(FALSE, TRUE);
    CHECK(band.hwndChild == bar.m_hWnd && static_cast<int>(band.cxIdeal) == toolbar.cx);
    CHECK(static_cast<int>(band.cxMinChild) == bar.GetButtonSize().cx && static_cast<int>(band.cyMinChild) == toolbar.cy);
    bar.InsertButton(CMFCToolBarButton(1100, 0, L"Button"));
    bar.AdjustLayout();
    CHECK(static_cast<int>(rebar.Band(1).cxIdeal) == bar.CalcFixedLayout(FALSE, TRUE).cx && bar.CalcFixedLayout(FALSE, TRUE).cx > toolbar.cx);

    // In the frame, below its docked toolbars. The border adds a pixel.
    static Bar docked;
    CHECK(docked.Build(&frame, 902, 2));
    docked.EnableDocking(CBRS_ALIGN_ANY);
    frame.DockPane(&docked);
    frame.DockPane(&rebar);
    frame.RecalcLayout();
    Pump();
    CRect client;
    frame.GetClientRect(client);
    CRect rect = InFrame(rebar, frame);
    CHECK(rect.left == 0 && rect.Width() == client.Width());
    CHECK(rect.top >= InFrame(docked, frame).bottom);
    CHECK(rect.Height() == rebar.BandsHeight() + 1 && rebar.BandsHeight() > 40);
    CHECK(rebar.CalcFixedLayout(FALSE, TRUE) == CSize(32767, rect.Height()));
    CRect inside;
    rebar.GetClientRect(inside);
    CHECK(inside.Size() == CSize(rect.Width(), rect.Height() - 1));

    // The child is asked with the position in the rebar.
    CRect place;
    child.GetWindowRect(place);
    rebar.ScreenToClient(place);
    const CPoint position = place.TopLeft() + CSize(2, 3);
    CHECK(rebar.OnToolHitTest(position, nullptr) == 77 && child.point == position);
    CHECK(rebar.OnToolHitTest(CPoint(-5, -5), nullptr) == -1);

    // The alignment goes to the panes in the bands.
    rebar.SetPaneAlignment(CBRS_ALIGN_BOTTOM);
    CHECK(bar.GetCurrentAlignment() == CBRS_ALIGN_BOTTOM && rebar.GetCurrentAlignment() == CBRS_ALIGN_TOP);
    rebar.SetPaneAlignment(CBRS_ALIGN_TOP);
    CHECK(bar.GetCurrentAlignment() == CBRS_ALIGN_TOP);

    // A hidden toolbar takes its band with it, and the frame closes the gap.
    const int height = rect.Height();
    bar.ShowPane(FALSE, FALSE, FALSE);
    CHECK(rebar.Band(1).fStyle & RBBS_HIDDEN);
    CHECK(!bar.IsVisible() && InFrame(rebar, frame).Height() < height);
    bar.ShowPane(TRUE, FALSE, FALSE);
    CHECK(!(rebar.Band(1).fStyle & RBBS_HIDDEN) && bar.IsVisible());
    CHECK(InFrame(rebar, frame).Height() == rebar.BandsHeight() + 1);
    Pump();
}

int main() {
    setvbuf(stdout, nullptr, _IONBF, 0);
    if (!AfxWinInit(::GetModuleHandle(nullptr), nullptr, ::GetCommandLine(), 0) || !AfxOleInit()) return 1;
    Frame* const frame = new Frame;
    application.m_pMainWnd = frame;
    CHECK(frame->Create(nullptr, L"Tooltips and rebars", WS_OVERLAPPEDWINDOW, CRect(20, 20, 620, 420)));
    frame->ShowWindow(SW_SHOWNOACTIVATE);
    frame->EnableDocking(CBRS_ALIGN_ANY);
    ::SetCursorPos(5, 5);
    Pump();
    TestTipParameters();
    TestTipLayout(*frame);
    TestTipDrawing();
    TestTipOfToolbar(*frame);
    TestReBar(*frame);
    if (failures) printf("tooltips and rebars: %d of %d checks failed\n", failures, checks);
    else printf("Tooltip and rebar tests passed\n");
    ::TerminateProcess(::GetCurrentProcess(), failures ? 1 : 0);
}
