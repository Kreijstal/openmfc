// Print preview, dialog control creation, color page keys and popup menu
// commands, exercised through the SDK classes.
#define _AFX_NOFORCE_LIBS
#define _ATL_NO_DEFAULT_LIBS
#include <afxwin.h>
#include <afxext.h>
#include <afxcontrolbars.h>
#include <afxcolordialog.h>
#include <afxcolorpropertysheet.h>
#include <afxctrlcontainer.h>
#include <afxeditbrowsectrl.h>
#include <afxmaskededit.h>
#include <afxpriv.h>
#include <afxshelllistctrl.h>
#include <afxshelltreectrl.h>
#include <cstdio>
#include <cstring>
#include <initializer_list>
#include <string>
#include <vector>

namespace {
CWinAppEx app;
int failures = 0;
#define CHECK(test) do { if (!(test)) { ++failures; std::printf("FAIL line %d: %s\n", __LINE__, #test); } } while (0)

struct Frame final : CFrameWnd {
    std::wstring message;
    std::vector<UINT> commands;
    void PostNcDestroy() override {}
    LRESULT WindowProc(UINT msg, WPARAM wp, LPARAM lp) override {
        if (msg == WM_SETMESSAGESTRING && lp) message = reinterpret_cast<const wchar_t*>(lp);
        if (msg == WM_COMMAND) {
            commands.push_back(LOWORD(wp));
            return 0;
        }
        return CFrameWnd::WindowProc(msg, wp, lp);
    }
};

// A display DC stands in for the printer. The library's device queries on it
// report letter paper at 300 dpi with unprintable margins.
HDC printer;
int DeviceCap(int index) {
    switch (index) {
    case HORZRES: return 2400;
    case VERTRES: return 3120;
    case LOGPIXELSX:
    case LOGPIXELSY: return 300;
    case PHYSICALWIDTH: return 2550;
    case PHYSICALHEIGHT: return 3300;
    case PHYSICALOFFSETX: return 75;
    case PHYSICALOFFSETY: return 90;
    }
    return -1;
}
int WINAPI PrinterCaps(HDC dc, int index) {
    const int value = dc == printer ? DeviceCap(index) : -1;
    return value >= 0 ? value : ::GetDeviceCaps(dc, index);
}
int WINAPI PrinterEscape(HDC dc, int escape, int count, LPCSTR input, LPVOID output) {
    if (dc != printer || (escape != GETPHYSPAGESIZE && escape != GETPRINTINGOFFSET))
        return ::Escape(dc, escape, count, input, output);
    auto* point = static_cast<POINT*>(output);
    *point = escape == GETPHYSPAGESIZE ? POINT{2550, 3300} : POINT{75, 90};
    return 1;
}
bool ReplaceImport(const char* name, void* replacement) {
    MEMORY_BASIC_INFORMATION memory{};
    ::VirtualQuery(RUNTIME_CLASS(CView), &memory, sizeof(memory));
    auto* base = static_cast<BYTE*>(memory.AllocationBase);
    auto* headers = reinterpret_cast<IMAGE_NT_HEADERS*>(base + reinterpret_cast<IMAGE_DOS_HEADER*>(base)->e_lfanew);
    auto& directory = headers->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_IMPORT];
    bool found = false;
    for (auto* library = reinterpret_cast<IMAGE_IMPORT_DESCRIPTOR*>(base + directory.VirtualAddress); library->Name; ++library) {
        auto* names = reinterpret_cast<IMAGE_THUNK_DATA*>(base + library->OriginalFirstThunk);
        auto* slots = reinterpret_cast<IMAGE_THUNK_DATA*>(base + library->FirstThunk);
        for (; names->u1.AddressOfData; ++names, ++slots) {
            if (names->u1.Ordinal & IMAGE_ORDINAL_FLAG) continue;
            auto* import = reinterpret_cast<IMAGE_IMPORT_BY_NAME*>(base + names->u1.AddressOfData);
            if (std::strcmp(reinterpret_cast<char*>(import->Name), name)) continue;
            DWORD old;
            ::VirtualProtect(&slots->u1.Function, sizeof(slots->u1.Function), PAGE_READWRITE, &old);
            slots->u1.Function = reinterpret_cast<ULONGLONG>(replacement);
            found = true;
        }
    }
    return found;
}

struct PrintView final : CView {
    UINT previewPages = 2, firstPage = 1, lastPage = 5, stopAfter = 100;
    bool accept = true, prepared = false;
    int mapMode = MM_TEXT, begins = 0, ends = 0;
    std::vector<UINT> prints;
    CRect area;
    CSize inch;
    void PostNcDestroy() override {}
    void OnDraw(CDC*) override {}
    BOOL OnPreparePrinting(CPrintInfo* info) override {
        CHECK(info->m_bPreview && !info->m_bDirect && info->m_nCurPage == 1);
        CHECK(info->GetMinPage() == 1 && info->GetMaxPage() == 0xffff);
        CHECK((info->m_pPD->m_pd.Flags & (PD_PRINTSETUP | PD_RETURNDC)) == PD_PRINTSETUP);
        if (!accept) return FALSE;
        if (lastPage) info->SetMaxPage(lastPage);
        info->m_nNumPreviewPages = previewPages;
        info->m_nCurPage = firstPage;
        info->m_strPageDesc = L"Page %u\nPages %u-%u\n";
        printer = info->m_pPD->m_pd.hDC = ::CreateDCW(L"DISPLAY", nullptr, nullptr, nullptr);
        return TRUE;
    }
    void OnBeginPrinting(CDC* dc, CPrintInfo* info) override {
        ++begins;
        CHECK(dc->IsKindOf(RUNTIME_CLASS(CPreviewDC)) && dc->m_bPrinting && info->m_bPreview);
        CHECK(dc->m_hAttribDC == printer && dc->m_hDC && dc->m_hDC != printer);
    }
    void OnPrepareDC(CDC* dc, CPrintInfo* info) override {
        CView::OnPrepareDC(dc, info);
        if (!info) return;
        CHECK(info->m_bContinuePrinting == (lastPage || info->m_nCurPage == 1));
        info->m_bContinuePrinting = info->m_nCurPage <= stopAfter;
        if (mapMode != MM_TEXT) dc->SetMapMode(mapMode);
    }
    void OnPrint(CDC* dc, CPrintInfo* info) override {
        prints.push_back(info->m_nCurPage);
        area = info->m_rectDraw;
        CHECK(dc->m_bPrinting && dc->m_hAttribDC == printer && dc->GetDeviceCaps(LOGPIXELSX) > 0);
        // Logical distances have to come out scaled on the screen.
        POINT points[] = {{0, 0}, {300, 300}};
        ::LPtoDP(dc->m_hDC, points, 2);
        inch = CSize(points[1].x - points[0].x, points[1].y - points[0].y);
        dc->FillSolidRect(300, 300, 600, 300, RGB(200, 10, 10));
    }
    int previewEnds = 0;
    UINT endPage = 0;
    void OnEndPrintPreview(CDC* dc, CPrintInfo* info, POINT point, CPreviewView* preview) override {
        ++previewEnds;
        endPage = info->m_nCurPage;
        CHECK(dc && dc->IsKindOf(RUNTIME_CLASS(CPreviewDC)) && preview && !point.x && !point.y);
    }
};

struct TestUI : CCmdUI {
    BOOL enabled = -1;
    CString text;
    void Enable(BOOL on) override { enabled = on; m_bEnableChanged = TRUE; }
    void SetText(LPCTSTR value) override { text = value; }
};

class Preview : public CPreviewView {
public:
    void PostNcDestroy() override {}
    int positioned = 0;
    CSize window, actual;
    void PositionPage(UINT page) override { ++positioned; CPreviewView::PositionPage(page); }
    CSize CalcScaleRatio(CSize a, CSize b) override {
        window = a;
        actual = b;
        return CPreviewView::CalcScaleRatio(a, b);
    }
    void Open(Frame& frame, PrintView& original, PrintView& view, int cx = 500, int cy = 400) {
        CCreateContext context{};
        context.m_pCurrentFrame = &frame;
        context.m_pLastView = &original;
        CHECK(Create(nullptr, L"", WS_CHILD | WS_VISIBLE, CRect(0, 0, cx, cy), &frame, 40, &context));
        CHECK(m_pOrigView == &original);
        CHECK(SetPrintView(&view) == view.accept);
    }
    template<class Handler> BOOL Enabled(Handler handler) {
        TestUI ui;
        (this->*handler)(&ui);
        label = ui.text;
        return ui.enabled;
    }
    CString label;
    CRect Client() const { CRect r; GetClientRect(r); return r; }
    const PAGE_INFO& Page(int index) const { return m_pPageInfo[index]; }
    // The page rectangle holds the scaled paper plus a three pixel border.
    bool Fits(int index, CSize ratio) const {
        const auto& page = Page(index);
        return page.sizeScaleRatio == ratio &&
            page.rectScreen.Width() == ::MulDiv(page.sizeUnscaled.cx, ratio.cx, ratio.cy) + 3 &&
            page.rectScreen.Height() == ::MulDiv(page.sizeUnscaled.cy, ratio.cx, ratio.cy) + 3;
    }
    void Scroll(UINT code, UINT position = 0) { SendMessage(WM_VSCROLL, MAKELONG(code, position)); }

    void CheckRatio() {
        CHECK(CPreviewView::CalcScaleRatio(CSize(229, 384), CSize(816, 1056)) == CSize(229, 816));
        CHECK(CPreviewView::CalcScaleRatio(CSize(467, 384), CSize(816, 1056)) == CSize(384, 1056));
        CHECK(CPreviewView::CalcScaleRatio(CSize(467, 384), CSize(128, 96)) == CSize(467, 128));
    }
    void CheckTwoPages(Frame& frame, PrintView& original, PrintView& view);
    void CheckZoom(Frame& frame, PrintView& original, PrintView& view);
    void CheckEnd(Frame& frame, PrintView& original, PrintView& view);
    void CheckClose(Frame& frame, PrintView& original, PrintView& view, bool print);
    DECLARE_MESSAGE_MAP()
};
BEGIN_MESSAGE_MAP(Preview, CPreviewView)
END_MESSAGE_MAP()

void Preview::CheckTwoPages(Frame& frame, PrintView& original, PrintView& view) {
    CHECK(m_pPageInfo == m_pageInfoArray && m_nMaxPages == 2 && !m_nZoomState && !m_pPreviewInfo);
    const int bar = GetSystemMetrics(SM_CXVSCROLL);
    Open(frame, original, view);
    CHECK(view.begins == 1 && m_pPrintView == &view && m_pPreviewDC && m_dcPrint.m_hDC == printer);
    CHECK(m_nPages == 2 && m_nZoomOutPages == 2 && m_nCurrentPage == 1 && m_sizePrinterPPI == CSize(300, 300));
    // The scroll bar selects a page.
    SCROLLINFO scroll{sizeof(scroll)};
    GetScrollInfo(SB_VERT, &scroll, SIF_ALL);
    CHECK((GetStyle() & WS_VSCROLL) && !(GetStyle() & WS_HSCROLL));
    CHECK(scroll.nMin == 1 && scroll.nMax == 5 && scroll.nPos == 1);
    CHECK(Client().Width() == 500 - bar);
    CHECK(CalcPageDisplaySize() == CSize((500 - bar - 24) / 2, 384));
    CHECK(m_nSecondPageOffset == (500 - bar - 8) / 2);

    view.prints.clear();
    RedrawWindow();
    CHECK((view.prints == std::vector<UINT>{1, 2}) && positioned == 2);
    CHECK(window == CalcPageDisplaySize());
    const int ppi = CClientDC(this).GetDeviceCaps(LOGPIXELSX);
    CHECK(actual == CSize(::MulDiv(2550, ppi, 300), ::MulDiv(3300, ppi, 300)));
    CHECK(Page(0).sizeUnscaled == actual && Page(0).sizeZoomOutRatio == Page(0).sizeScaleRatio);
    const CSize ratio(window.cx, actual.cx);
    CHECK(Fits(0, ratio) && Fits(1, ratio));
    CRect second = Page(0).rectScreen;
    second.OffsetRect(m_nSecondPageOffset, 0);
    CHECK(Page(1).rectScreen == second);
    CHECK(frame.message == L"Pages 1-2" && view.area == CRect(0, 0, 2400, 3120));
    // Three hundred printer pixels are one inch of scaled paper.
    CHECK(abs(view.inch.cx - ::MulDiv(ppi, ratio.cx, ratio.cy)) <= 1 && view.inch.cx == view.inch.cy);
    {
        CClientDC dc(this);
        const CRect page = Page(1).rectScreen;
        CHECK(dc.GetPixel(2, 2) == GetSysColor(COLOR_APPWORKSPACE));
        CHECK(dc.GetPixel(page.left + 3, page.bottom - 5) == RGB(255, 255, 255));
        // One inch in from the printable corner, one and a half across.
        const int margin = ::MulDiv(ppi / 4, ratio.cx, ratio.cy);
        const int x = page.left + 1 + margin + 2 * view.inch.cx, y = page.top + 1 + margin + view.inch.cy * 3 / 2;
        CHECK(dc.GetPixel(x, y) == RGB(200, 10, 10) && dc.GetPixel(x, page.top + 6) == RGB(255, 255, 255));
    }
    // Nothing is measured again until the page or the window changes.
    RedrawWindow();
    CHECK(positioned == 2);

    CHECK(Enabled(&Preview::OnUpdateNextPage) && !Enabled(&Preview::OnUpdatePrevPage));
    CHECK(Enabled(&Preview::OnUpdateZoomIn) && !Enabled(&Preview::OnUpdateZoomOut));
    CHECK(Enabled(&Preview::OnUpdateNumPageChange) && label == L"&One Page");
    OnNextPage();
    CHECK(m_nCurrentPage == 2 && !Page(0).sizeScaleRatio.cx && GetScrollPos(SB_VERT) == 2);
    SetCurrentPage(4, FALSE);
    CHECK(!Enabled(&Preview::OnUpdateNextPage) && Enabled(&Preview::OnUpdatePrevPage));
    SetCurrentPage(9, TRUE);
    CHECK(m_nCurrentPage == 5);
    view.prints.clear();
    RedrawWindow();
    CHECK(view.prints == std::vector<UINT>{5} && frame.message == L"Page 5");
    OnPrevPage();
    CHECK(m_nCurrentPage == 4);
    SetCurrentPage(0, TRUE);
    CHECK(m_nCurrentPage == 1);

    SetCurrentPage(3, TRUE);
    Scroll(SB_LINEUP);
    CHECK(m_nCurrentPage == 2);
    Scroll(SB_PAGEDOWN);
    CHECK(m_nCurrentPage == 3);
    Scroll(SB_BOTTOM);
    CHECK(m_nCurrentPage == 5);
    Scroll(SB_THUMBTRACK, 2);
    CHECK(m_nCurrentPage == 5);
    Scroll(SB_THUMBPOSITION, 2);
    CHECK(m_nCurrentPage == 2);
    Scroll(SB_TOP);
    CHECK(m_nCurrentPage == 1);

    const UINT remembered = app.m_nNumPreviewPages;
    OnNumPageChange();
    CHECK(m_nPages == 1 && m_nZoomOutPages == 1 && app.m_nNumPreviewPages == 1);
    app.m_nNumPreviewPages = remembered;
    CHECK(Enabled(&Preview::OnUpdateNumPageChange) && label == L"&Two Page");
    RedrawWindow();
    CHECK(window == CSize(500 - bar - 16, 384) && Fits(0, CSize(384, actual.cy)));
    SetWindowPos(nullptr, 0, 0, 450, 380, SWP_NOMOVE | SWP_NOZORDER);
    CHECK(!Page(0).sizeScaleRatio.cx);
    RedrawWindow();
    CHECK(window == CSize(450 - bar - 16, 364));

    view.mapMode = MM_LOENGLISH;
    RedrawWindow();
    CHECK(view.area.left == 0 && view.area.right > 0 && view.area.bottom < 0 && view.inch.cy < 0);
    view.mapMode = MM_TEXT;

    m_pPreviewInfo->m_strPageDesc = L"One %u";
    frame.message.clear();
    CPreviewView::OnDisplayPageNumber(3, 2);
    CHECK(frame.message.empty());
    CPreviewView::OnDisplayPageNumber(3, 1);
    CHECK(frame.message == L"One 3");
    CHECK(DestroyWindow());
}

void Preview::CheckZoom(Frame& frame, PrintView& original, PrintView& view) {
    Open(frame, original, view, 700, 300);
    RedrawWindow();
    const CRect first = Page(0).rectScreen, second = Page(1).rectScreen;
    const CSize whole = Page(0).sizeZoomOutRatio, paper = Page(0).sizeUnscaled;
    CHECK(whole == CSize(284, paper.cy));

    UINT page = 77;
    CPoint point(second.left + 40, second.top + 94);
    CHECK(FindPageRect(point, page) && page == 1);
    CHECK(point == CPoint(::MulDiv(40, whole.cy, whole.cx), ::MulDiv(94, whole.cy, whole.cx)));
    point = CPoint(2, 2);
    CHECK(!FindPageRect(point, page) && page == 2 && point == CPoint(2, 2));

    SendMessage(WM_LBUTTONDOWN, 0, MAKELPARAM(2, 2));
    CHECK(m_nZoomState == 0);
    SendMessage(WM_LBUTTONDOWN, 0, MAKELPARAM(second.left + 40, second.top + 144));
    CHECK(m_nZoomState == 1 && m_nPages == 1 && m_nZoomOutPages == 2 && m_nCurrentPage == 2);
    const CSize half((whole.cx + whole.cy) / 2, whole.cy);
    CHECK(Fits(0, half) && Page(0).rectScreen.TopLeft() == CPoint(8, 8));
    CHECK(m_totalDev == CSize(Page(0).rectScreen.right + 8, Page(0).rectScreen.bottom + 8));
    CHECK((GetStyle() & WS_VSCROLL) && !Enabled(&Preview::OnUpdateNumPageChange));
    CHECK(Enabled(&Preview::OnUpdateZoomIn) && Enabled(&Preview::OnUpdateZoomOut));
    view.prints.clear();
    RedrawWindow();
    CHECK(view.prints == std::vector<UINT>{2} && Fits(0, half));

    // The next click enlarges around the clicked position.
    const CPoint before = GetDeviceScrollPosition();
    SendMessage(WM_LBUTTONDOWN, 0, MAKELPARAM(200, 150));
    CHECK(m_nZoomState == 2 && Fits(0, CSize(1, 1)));
    const int target = ::MulDiv(150 + before.y - 8, half.cy, half.cx) + 8 - Client().Height() / 2;
    CHECK(GetDeviceScrollPosition().y == target);
    CHECK(!Enabled(&Preview::OnUpdateZoomIn));
    point = CPoint(100, 100);
    CHECK(FindPageRect(point, page) && page == 0 && point == CPoint(92, 92 + target));
    RedrawWindow();
    {
        CClientDC dc(this);
        CPreviewView::OnPrepareDC(&dc);
        CHECK(dc.GetViewportOrg() == CPoint(0, -target));
    }
    Scroll(SB_LINEDOWN);
    CHECK(GetDeviceScrollPosition().y == target + m_lineDev.cy && m_nCurrentPage == 2);
    SendMessage(WM_HSCROLL, SB_PAGEDOWN);
    CHECK(GetDeviceScrollPosition().x > 0);

    SendMessage(WM_LBUTTONDOWN, 0, MAKELPARAM(200, 150));
    CHECK(m_nZoomState == 0 && m_nPages == 2 && !Page(0).sizeScaleRatio.cx);
    CHECK(!(GetStyle() & WS_HSCROLL) && GetScrollPos(SB_VERT) == 2);
    RedrawWindow();
    CHECK(Page(0).rectScreen == first && Page(1).rectScreen == second);
    {
        CClientDC dc(this);
        dc.SetViewportOrg(5, 6);
        CPreviewView::OnPrepareDC(&dc);
        CHECK(dc.GetViewportOrg() == CPoint(5, 6) && dc.GetMapMode() == MM_TEXT);
    }

    OnZoomIn();
    OnZoomIn();
    OnZoomIn();
    CHECK(m_nZoomState == 2);
    OnZoomOut();
    CHECK(m_nZoomState == 1);
    SetZoomState(0, 0, CPoint(0, 0));
    OnZoomOut();
    CHECK(m_nZoomState == 0);

    // A pointer over a page offers to zoom.
    RedrawWindow();
    CPoint cursor(Page(0).rectScreen.CenterPoint());
    ClientToScreen(&cursor);
    HCURSOR arrow = ::LoadCursorW(nullptr, IDC_ARROW);
    if (::SetCursorPos(cursor.x, cursor.y)) {
        CPoint actualPosition;
        ::GetCursorPos(&actualPosition);
        if (actualPosition == cursor) {
            CHECK(!OnSetCursor(this, HTCLIENT, WM_MOUSEMOVE));
            CHECK(m_hMagnifyCursor && m_hMagnifyCursor != arrow && ::GetCursor() == m_hMagnifyCursor);
            cursor = CPoint(1, 1);
            ClientToScreen(&cursor);
            ::SetCursorPos(cursor.x, cursor.y);
            CHECK(!OnSetCursor(this, HTCLIENT, WM_MOUSEMOVE) && ::GetCursor() == arrow);
        }
    }
    CHECK(DestroyWindow());
}

// Without a known length, the print view ends the document.
void Preview::CheckEnd(Frame& frame, PrintView& original, PrintView& view) {
    Open(frame, original, view);
    CHECK(!(GetStyle() & WS_VSCROLL) && m_nCurrentPage == 5);
    view.prints.clear();
    for (int i = 0; i < 4; ++i) RedrawWindow();
    CHECK(m_nCurrentPage == 3 && m_pPreviewInfo->GetMaxPage() == 0xffff);
    CHECK(!view.prints.empty() && view.prints.front() == 3 && view.prints.back() == 3);
    CHECK(DestroyWindow());
}

struct ToolBar : CDialogBar {
    void PostNcDestroy() override {}
};
void Preview::CheckClose(Frame& frame, PrintView& original, PrintView& view, bool print) {
    Open(frame, original, view);
    ToolBar bar;
    CHECK(bar.CWnd::Create(L"STATIC", L"", WS_CHILD | WS_VISIBLE, CRect(0, 410, 300, 440), &frame, AFX_IDW_PREVIEW_BAR));
    HWND button = ::CreateWindowW(L"BUTTON", L"Print", WS_CHILD | WS_VISIBLE, 0, 0, 60, 20, bar,
                                  reinterpret_cast<HMENU>(static_cast<UINT_PTR>(AFX_ID_PREVIEW_PRINT)), nullptr, nullptr);
    m_pToolBar = &bar;
    ::SetFocus(frame);
    OnActivateView(FALSE, this, this);
    CHECK(::GetFocus() == frame.m_hWnd);
    OnActivateView(TRUE, this, this);
    CHECK(::GetFocus() == button);
    SetCurrentPage(4, FALSE);
    original.previewEnds = 0;
    frame.commands.clear();
    if (print) OnPreviewPrint();
    else OnPreviewClose();
    CHECK(!m_pToolBar && !bar.GetSafeHwnd() && !::IsWindow(button));
    CHECK(original.previewEnds == 1 && original.endPage == 4 && !view.previewEnds);
    CHECK(print ? frame.commands == std::vector<UINT>{ID_FILE_PRINT} : frame.commands.empty());
    CHECK(DestroyWindow());
}

void CheckPreview() {
    CHECK(ReplaceImport("GetDeviceCaps", &PrinterCaps) && ReplaceImport("Escape", &PrinterEscape));
    Frame frame;
    CHECK(frame.Create(nullptr, L"Preview", WS_POPUP | WS_VISIBLE, CRect(0, 0, 760, 560)));
    app.m_pMainWnd = &frame;
    PrintView original, view;
    CHECK(original.Create(nullptr, L"", WS_CHILD, CRect(0, 0, 50, 50), &frame, 41));
    CHECK(view.Create(nullptr, L"", WS_CHILD, CRect(0, 0, 50, 50), &frame, 42));
    {
        Preview preview;
        preview.CheckRatio();
        preview.CheckTwoPages(frame, original, view);
        CHECK(::GetObjectType(printer) != 0);
    }
    CHECK(!::GetCurrentObject(printer, OBJ_BITMAP));   // the DC is gone
    {
        Preview preview;
        preview.CheckZoom(frame, original, view);
    }
    for (bool print : {false, true}) {
        Preview preview;
        preview.CheckClose(frame, original, view, print);
    }
    view.lastPage = 0;
    view.firstPage = 5;
    view.stopAfter = 3;
    view.previewPages = 1;
    // This view decides for itself, whatever the base class assumed.
    {
        Preview preview;
        preview.CheckEnd(frame, original, view);
    }
    view.accept = false;
    {
        Preview preview;
        preview.Open(frame, original, view);
        CHECK(preview.DestroyWindow());
    }
    CObject* object = RUNTIME_CLASS(CPreviewView)->CreateObject();
    CHECK(object && object->IsKindOf(RUNTIME_CLASS(CPreviewView)) && object->IsKindOf(RUNTIME_CLASS(CScrollView)));
    delete object;
    original.DestroyWindow();
    view.DestroyWindow();
    app.m_pMainWnd = nullptr;
    frame.DestroyWindow();
}

struct ColorDialog final : CMFCColorDialog {
    ColorDialog() : CMFCColorDialog(0x123456) {}
    BOOL OnInitDialog() override {
        CMFCColorDialog::OnInitDialog();
        ShowWindow(SW_SHOW);
        UpdateWindow();
        auto& hexagon = m_pColourSheetOne->m_hexpicker;
        auto& gray = m_pColourSheetOne->m_hexpicker_greyscale;
        auto press = [](UINT key) { ::SendMessageW(::GetFocus(), WM_KEYDOWN, key, 1); };
        const COLORREF white = RGB(255, 255, 255);
        hexagon.SetColor(white);
        hexagon.SetFocus();
        for (int i = 0; i < 6; ++i) press(VK_DOWN);
        CHECK(::GetFocus() == hexagon.m_hWnd && hexagon.GetColor() != white);
        press(VK_DOWN);
        CHECK(::GetFocus() == gray.m_hWnd && gray.GetColor() == white && hexagon.GetColor() == white && m_NewColor == white);
        press(VK_DOWN);
        CHECK(gray.GetColor() == RGB(240, 240, 240) && m_NewColor == RGB(240, 240, 240));
        press(VK_RIGHT);
        CHECK(gray.GetColor() == RGB(225, 225, 225));
        press(VK_UP);
        press(VK_LEFT);
        CHECK(::GetFocus() == gray.m_hWnd && gray.GetColor() == white);
        for (UINT key : {static_cast<UINT>(VK_UP), static_cast<UINT>(VK_LEFT)}) {
            gray.SetColor(white);
            gray.SetFocus();
            press(key);
            CHECK(::GetFocus() == hexagon.m_hWnd && hexagon.GetColor() == RGB(255, 233, 233));
            CHECK(m_NewColor == RGB(255, 233, 233));
        }
        gray.SetColor(0);
        gray.SetFocus();
        press(VK_DOWN);
        CHECK(::GetFocus() == gray.m_hWnd && gray.GetColor() == 0);
        EndDialog(IDCANCEL);
        return TRUE;
    }
};

struct ControlContainer : CMFCControlContainer {
    using CMFCControlContainer::CMFCControlContainer;
    using CMFCControlContainer::CreateDlgControl;
};
void CheckControls() {
    AfxRegisterMFCCtrlClasses();
    Frame frame;
    CHECK(frame.Create(nullptr, L"Controls", WS_POPUP, CRect(0, 0, 400, 300)));
    ControlContainer container(&frame);
    struct { const wchar_t* name; CRuntimeClass* type; } controls[] = {
        {L"MFCButton", RUNTIME_CLASS(CMFCButton)},
        {L"MFCColorButton", RUNTIME_CLASS(CMFCColorButton)},
        {L"MFCEditBrowse", RUNTIME_CLASS(CMFCEditBrowseCtrl)},
        {L"MFCFontComboBox", RUNTIME_CLASS(CComboBox)},
        {L"MFCLink", RUNTIME_CLASS(CMFCLinkCtrl)},
        {L"MFCMaskedEdit", RUNTIME_CLASS(CMFCMaskedEdit)},
        {L"MFCMenuButton", RUNTIME_CLASS(CMFCMenuButton)},
        {L"MFCPropertyGrid", RUNTIME_CLASS(CMFCPropertyGridCtrl)},
        {L"MFCShellList", RUNTIME_CLASS(CMFCShellListCtrl)},
        {L"MFCShellTree", RUNTIME_CLASS(CMFCShellTreeCtrl)},
        {L"MFCVSListBox", RUNTIME_CLASS(CVSListBox)},
    };
    for (auto& control : controls) {
        CWnd* window = container.CreateDlgControl(control.name);
        CHECK(window && window->GetRuntimeClass() == control.type && !window->GetSafeHwnd());
        delete window;
    }
    for (auto name : {L"mfcbutton", L"MFCVSListbox", L"Button", L""}) CHECK(!container.CreateDlgControl(name));
    CHECK(!container.CreateDlgControl(nullptr));

    UINT id = 100;
    HWND windows[4]{};
    const wchar_t* names[] = {L"MFCEditBrowse", L"MFCMaskedEdit", L"MFCShellList", L"MFCShellTree"};
    for (auto name : names) {
        const DWORD style = id == 102 ? WS_CHILD | LVS_REPORT : WS_CHILD;
        windows[id - 100] = ::CreateWindowW(name, L"", style, 0, 0, 200, 100, frame, reinterpret_cast<HMENU>(static_cast<UINT_PTR>(id)), nullptr, nullptr);
        CHECK(windows[id - 100]);
        ++id;
    }
    HWND plain = ::CreateWindowW(L"BUTTON", L"", WS_CHILD, 0, 0, 20, 20, frame, nullptr, nullptr, nullptr);
    CHECK(container.SubclassDlgControls());
    for (HWND window : windows) CHECK(container.IsSubclassedFeaturePackControl(window));
    CHECK(!container.IsSubclassedFeaturePackControl(plain));

    auto* browse = static_cast<CMFCEditBrowseCtrl*>(CWnd::FromHandlePermanent(windows[0]));
    CHECK(browse && browse->GetMode() == CMFCEditBrowseCtrl::BrowseMode_None);
    if (browse) {
        CRect before, after;
        browse->GetClientRect(before);
        browse->EnableFileBrowseButton(L"txt");
        browse->GetClientRect(after);
        CHECK(browse->GetMode() == CMFCEditBrowseCtrl::BrowseMode_File && after.Width() < before.Width());
    }
    auto* masked = static_cast<CMFCMaskedEdit*>(CWnd::FromHandlePermanent(windows[1]));
    CHECK(masked != nullptr);
    if (masked) {
        masked->EnableMask(L"dd dd", L"__-__", L'_');
        masked->EnableGetMaskedCharsOnly(FALSE);
        masked->SetWindowText(L"__-__");
        masked->SetSel(0, 0);
        for (wchar_t key : {L'1', L'x', L'2', L'3', L'4'}) masked->SendMessage(WM_CHAR, key, 1);
        CString text;
        masked->GetWindowText(text);
        CHECK(text == L"12-34");
        CHECK(masked->SendMessage(WM_GETTEXTLENGTH) == 5);
    }
    auto* list = static_cast<CMFCShellListCtrl*>(CWnd::FromHandlePermanent(windows[2]));
    CHECK(list != nullptr);
    if (list) {
        CWnd* header = CWnd::FromHandle(reinterpret_cast<HWND>(list->SendMessage(LVM_GETHEADER)));
        CHECK(header && header->SendMessage(HDM_GETITEMCOUNT) == 4 && list->GetItemCount() > 0);
        wchar_t folder[MAX_PATH];
        ::GetWindowsDirectoryW(folder, MAX_PATH);
        CHECK(list->DisplayFolder(folder) == S_OK && list->GetItemCount() > 0);
        CString path;
        CHECK(list->GetCurrentFolder(path) && !path.CompareNoCase(folder));
        list->Sort(0, FALSE);
        CHECK(list->GetItemCount() > 0);
    }
    auto* tree = static_cast<CMFCShellTreeCtrl*>(CWnd::FromHandlePermanent(windows[3]));
    CHECK(tree && tree->GetCount() > 0);
    CHECK(frame.DestroyWindow());
    container.FreeSubclassedControls();
}

struct MenuManager : CContextMenuManager {
    using CContextMenuManager::m_nLastCommandID;
};
struct VisualManager : CMFCVisualManager {
    static bool Exists() { return m_pVisManager != nullptr; }
};
struct MenuBar : CMFCPopupMenuBar {
    using CMFCPopupMenuBar::DrawSeparator;
    using CMFCPopupMenuBar::InvokeMenuCommand;
    using CMFCPopupMenuBar::m_bTrackMode;
    using CMFCPopupMenuBar::m_bPaletteMode;
};
struct Popup : CMFCPopupMenu {
    void PostNcDestroy() override {}
    using CMFCPopupMenu::m_pParentBtn;
};
void CheckMenuBar() {
    MenuManager manager;
    {
        Frame frame;
        CHECK(frame.Create(nullptr, L"Menu", WS_POPUP, CRect(0, 0, 200, 100)));
        MenuBar bar;
        CHECK(bar.Create(&frame));
        // Drawing creates the default visual manager on demand.
        CMFCVisualManager::DestroyInstance();
        CHECK(!VisualManager::Exists());
        CBitmap bitmap;
        CClientDC screen(&frame);
        CDC memory;
        CHECK(memory.CreateCompatibleDC(&screen) && bitmap.CreateCompatibleBitmap(&screen, 60, 20));
        CBitmap* old = memory.SelectObject(&bitmap);
        memory.FillSolidRect(0, 0, 60, 20, RGB(1, 2, 3));
        bar.DrawSeparator(&memory, CRect(5, 4, 55, 16), FALSE);
        CHECK(VisualManager::Exists());
        int changed = 0;
        for (int x = 0; x < 60; ++x) for (int y = 0; y < 20; ++y) changed += memory.GetPixel(x, y) != RGB(1, 2, 3);
        CHECK(changed > 0);
        memory.SelectObject(old);
        // A tracked menu reports its command instead of sending it.
        bar.m_bTrackMode = TRUE;
        manager.m_nLastCommandID = 0;
        bar.InvokeMenuCommand(301, nullptr);
        CHECK(manager.m_nLastCommandID == 301 && !frame.GetSafeHwnd() && frame.commands.empty());
    }
    Frame frame;
    CHECK(frame.Create(nullptr, L"Palette", WS_POPUP, CRect(0, 0, 200, 100)));
    CMFCToolBar toolbar;
    CHECK(toolbar.CreateEx(&frame));
    toolbar.InsertButton(CMFCToolBarMenuButton(40, nullptr, 2));
    auto* parent = static_cast<CMFCToolBarMenuButton*>(toolbar.GetButton(0));
    CHECK(parent);
    GetCmdMgr()->SetCmdImage(301, 5, FALSE);
    for (UINT id : {301u, 302u}) {
        CMenu menu;
        CHECK(menu.CreatePopupMenu() && menu.AppendMenu(MF_STRING, 301, L"First"));
        Popup popup;
        CHECK(popup.Create(&frame, 10, 10, menu.Detach(), TRUE));
        popup.m_pParentBtn = parent;
        // The palette button takes over the chosen command and its image.
        auto* bar = static_cast<MenuBar*>(popup.GetMenuBar());
        bar->m_bPaletteMode = TRUE;
        bar->InvokeMenuCommand(id, nullptr);
        CHECK(parent->m_nID == id && parent->GetImage() == (id == 301 ? 5 : -1));
        CHECK(!popup.GetSafeHwnd());
        popup.m_pParentBtn = nullptr;
    }
    frame.DestroyWindow();
}
}

int main() {
    setvbuf(stdout, nullptr, _IONBF, 0);
    if (!AfxWinInit(GetModuleHandle(nullptr), nullptr, GetCommandLine(), 0) || FAILED(OleInitialize(nullptr))) return 2;
    CheckMenuBar();
    CheckControls();
    ColorDialog colors;
    CHECK(colors.DoModal() == IDCANCEL);
    CheckPreview();
    if (!failures) std::puts("Preview view tests passed");
    return failures ? 1 : 0;
}
