// CPreviewView — OpenMFC implementation.
//
// The view shows one or two printer pages at a time. Behaviour was matched to
// the SDK library by running a client that records the callbacks, page
// rectangles, scale ratios and scroll state of both (tests/test_preview_view.cpp).

#define OPENMFC_APPCORE_IMPL

#include "detail/CPreviewViewSupport.h"
#include <cmath>
#include <cstdlib>
#include <cstring>
#include <cwchar>
#include <string>
#include <vector>

extern CRuntimeClass classCPreviewView;
extern "C" {
int MS_ABI impl__OnCreate_CView__IEAAHPEAUtagCREATESTRUCTW___Z(CView*, CREATESTRUCTW*);
CRuntimeClass* MS_ABI impl__GetThisClass_CPreviewDC__SAPEAUCRuntimeClass__XZ();
CRuntimeClass* MS_ABI impl__GetThisClass_CPreviewView__SAPEAUCRuntimeClass__XZ();
CObject* MS_ABI impl__CreateObject_CPreviewView__SAPEAVCObject__XZ();
HINSTANCE MS_ABI impl__AfxFindResourceHandle__YAPEAUHINSTANCE____PEB_W0_Z(LPCWSTR, LPCWSTR);
}

namespace {
constexpr int pageMargin = 8;    // gap around each page
constexpr int pageBorder = 3;    // outline added to the scaled page
constexpr int pageShadow = 5;    // outline and shadow, counted when centering
constexpr UINT setMessageString = 0x362;

struct ScreenDC {
    HDC dc = ::GetDC(nullptr);
    ~ScreenDC() { ::ReleaseDC(nullptr, dc); }
};
SIZE ScreenPPI() {
    ScreenDC screen;
    return {::GetDeviceCaps(screen.dc, LOGPIXELSX), ::GetDeviceCaps(screen.dc, LOGPIXELSY)};
}
int TextLength(const wchar_t* text, int count) {
    return count < 0 ? static_cast<int>(std::wcslen(text)) : count;
}
}

// ---------------------------------------------------------------------------
// CPreviewDC
// ---------------------------------------------------------------------------
CRuntimeClass* CPreviewDC::GetRuntimeClass() const { return impl__GetThisClass_CPreviewDC__SAPEAUCRuntimeClass__XZ(); }

CPreviewDC::~CPreviewDC() {
    if (m_hDC) ReleaseOutputDC();
    // Neither DC belongs to this object.
    m_hDC = m_hAttribDC = nullptr;
    if (m_hFont) ::DeleteObject(m_hFont);
}

void CPreviewDC::SetAttribDC(HDC dc) {
    CDC::SetAttribDC(dc);
    MirrorMappingMode();
    MirrorFont();
    MirrorAttributes();
}

void CPreviewDC::SetOutputDC(HDC dc) {
    m_nSaveDCIndex = dc ? ::SaveDC(dc) : 0;
    CDC::SetOutputDC(dc);
    if (m_hAttribDC && dc) {
        MirrorMappingMode();
        MirrorFont();
        MirrorAttributes();
    }
}

void CPreviewDC::ReleaseOutputDC() {
    if (m_hDC && m_nSaveDCIndex) ::RestoreDC(m_hDC, m_nSaveDCIndex);
    m_nSaveDCIndex = m_nSaveDCDelta = 0;
    CDC::ReleaseOutputDC();
}

int CPreviewDC::SaveDC() {
    const int saved = m_hAttribDC ? ::SaveDC(m_hAttribDC) : 0;
    if (saved && m_hDC) m_nSaveDCDelta = ::SaveDC(m_hDC) - saved;
    return saved;
}

BOOL CPreviewDC::RestoreDC(int saved) {
    if (!m_hAttribDC || !::RestoreDC(m_hAttribDC, saved)) return FALSE;
    const BOOL result = !m_hDC || ::RestoreDC(m_hDC, saved < 0 ? saved : saved + m_nSaveDCDelta);
    MirrorMappingMode();
    MirrorFont();
    return result;
}

template<class Function> void CPreviewDC::ScreenScale(Function use) const {
    const SIZE screen = ScreenPPI();
    const double ratio = static_cast<double>(m_nScaleNum) / (m_nScaleDen ? m_nScaleDen : 1);
    const int x = ::GetDeviceCaps(m_hAttribDC, LOGPIXELSX), y = ::GetDeviceCaps(m_hAttribDC, LOGPIXELSY);
    use(ratio * screen.cx / (x ? x : screen.cx), ratio * screen.cy / (y ? y : screen.cy));
}

void CPreviewDC::PrinterDPtoScreenDP(POINT* point) const {
    if (!point || !m_hAttribDC) return;
    ScreenScale([&](double x, double y) {
        point->x = std::lround(point->x * x);
        point->y = std::lround(point->y * y);
    });
}

// Repeats the attribute DC's logical coordinate system on the output DC. The
// extents are enlarged first so that rounding does not distort small scales.
void CPreviewDC::MirrorMappingMode() {
    if (!m_hAttribDC) return;
    SIZE window{}, viewport{};
    ::GetWindowExtEx(m_hAttribDC, &window);
    ::GetViewportExtEx(m_hAttribDC, &viewport);
    ScreenScale([&](double xScale, double yScale) {
        auto fit = [](LONG& win, LONG& port, double scale) {
            double w = win, p = port * scale;
            while (std::fabs(w) < 16384 || (std::fabs(p) < 4096 && std::fabs(w) < 67108864)) {
                if (w == 0) break;
                w *= 2;
                p *= 2;
            }
            win = static_cast<LONG>(w);
            port = std::lround(p);
            if (!port) port = 1;
        };
        fit(window.cx, viewport.cx, xScale);
        fit(window.cy, viewport.cy, yScale);
    });
    m_sizeWinExt = CSize(window.cx, window.cy);
    m_sizeVpExt = CSize(viewport.cx, viewport.cy);
    if (!m_hDC) return;
    ::SetMapMode(m_hDC, MM_ANISOTROPIC);
    ::SetWindowExtEx(m_hDC, window.cx, window.cy, nullptr);
    ::SetViewportExtEx(m_hDC, viewport.cx, viewport.cy, nullptr);
    POINT origin{};
    ::GetViewportOrgEx(m_hAttribDC, &origin);
    PrinterDPtoScreenDP(&origin);
    ::SetViewportOrgEx(m_hDC, origin.x + m_sizeTopLeft.cx, origin.y + m_sizeTopLeft.cy, nullptr);
    ::GetWindowOrgEx(m_hAttribDC, &origin);
    ::SetWindowOrgEx(m_hDC, origin.x, origin.y, nullptr);
}

void CPreviewDC::MirrorFont() {
    if (!m_hAttribDC || !m_hDC) return;
    m_hPrinterFont = static_cast<HFONT>(::GetCurrentObject(m_hAttribDC, OBJ_FONT));
    LOGFONTW font{};
    if (!::GetObjectW(m_hPrinterFont, sizeof(font), &font)) return;
    TEXTMETRICW metrics{};
    ::GetTextMetricsW(m_hAttribDC, &metrics);
    // The printer resolves default heights and faces; ask the screen for the
    // same result in logical units.
    font.lfHeight = metrics.tmInternalLeading - metrics.tmHeight;
    ::GetTextFaceW(m_hAttribDC, LF_FACESIZE, font.lfFaceName);
    HFONT scaled = ::CreateFontIndirectW(&font);
    if (!scaled) return;
    ::SelectObject(m_hDC, scaled);
    if (m_hFont) ::DeleteObject(m_hFont);
    m_hFont = scaled;
}

void CPreviewDC::MirrorAttributes() {
    if (!m_hAttribDC || !m_hDC) return;
    ::SelectObject(m_hDC, ::GetCurrentObject(m_hAttribDC, OBJ_PEN));
    ::SelectObject(m_hDC, ::GetCurrentObject(m_hAttribDC, OBJ_BRUSH));
    ::SetBkColor(m_hDC, ::GetBkColor(m_hAttribDC));
    ::SetTextColor(m_hDC, ::GetTextColor(m_hAttribDC));
    ::SetBkMode(m_hDC, ::GetBkMode(m_hAttribDC));
    ::SetTextAlign(m_hDC, ::GetTextAlign(m_hAttribDC));
    ::SetROP2(m_hDC, ::GetROP2(m_hAttribDC));
    ::SetPolyFillMode(m_hDC, ::GetPolyFillMode(m_hAttribDC));
    ::SetStretchBltMode(m_hDC, ::GetStretchBltMode(m_hAttribDC));
}

void CPreviewDC::SetScaleRatio(int numerator, int denominator) {
    m_nScaleNum = numerator;
    m_nScaleDen = denominator;
    MirrorMappingMode();
}

void CPreviewDC::SetTopLeftOffset(CSize offset) {
    m_sizeTopLeft = offset;
    MirrorMappingMode();
}

// Limits drawing to the printable area, with one pixel to spare on each side.
void CPreviewDC::ClipToPage() {
    if (!m_hAttribDC || !m_hDC) return;
    POINT size{::GetDeviceCaps(m_hAttribDC, HORZRES), ::GetDeviceCaps(m_hAttribDC, VERTRES)};
    PrinterDPtoScreenDP(&size);
    HRGN page = ::CreateRectRgn(m_sizeTopLeft.cx - 1, m_sizeTopLeft.cy - 1,
                                m_sizeTopLeft.cx + size.x + 2, m_sizeTopLeft.cy + size.y + 2);
    ::ExtSelectClipRgn(m_hDC, page, RGN_AND);
    ::DeleteObject(page);
}

CGdiObject* CPreviewDC::SelectStockObject(int index) {
    if (!m_hAttribDC) return nullptr;
    switch (index) {
    case ANSI_FIXED_FONT:
    case ANSI_VAR_FONT:
    case DEVICE_DEFAULT_FONT:
    case OEM_FIXED_FONT:
    case SYSTEM_FONT:
    case SYSTEM_FIXED_FONT:
    case DEFAULT_GUI_FONT: {
        auto* old = CGdiObject::FromHandle(::SelectObject(m_hAttribDC, ::GetStockObject(index)));
        MirrorFont();
        return old;
    }
    }
    return CDC::SelectStockObject(index);
}

CFont* CPreviewDC::SelectObject(CFont* font) {
    if (!font || !m_hAttribDC) return nullptr;
    HGDIOBJ old = ::SelectObject(m_hAttribDC, font->GetSafeHandle());
    MirrorFont();
    return reinterpret_cast<CFont*>(CGdiObject::FromHandle(old));
}

COLORREF CPreviewDC::SetBkColor(COLORREF color) {
    if (m_hDC) ::SetBkColor(m_hDC, color);
    return m_hAttribDC ? ::SetBkColor(m_hAttribDC, color) : CLR_INVALID;
}
COLORREF CPreviewDC::SetTextColor(COLORREF color) {
    if (m_hDC) ::SetTextColor(m_hDC, color);
    return m_hAttribDC ? ::SetTextColor(m_hAttribDC, color) : CLR_INVALID;
}

int CPreviewDC::SetMapMode(int mode) {
    const int old = ::SetMapMode(m_hAttribDC, mode);
    MirrorMappingMode();
    return old;
}
CPoint CPreviewDC::SetViewportOrg(int x, int y) {
    POINT old{};
    ::SetViewportOrgEx(m_hAttribDC, x, y, &old);
    MirrorMappingMode();
    return CPoint(old.x, old.y);
}
CPoint CPreviewDC::OffsetViewportOrg(int x, int y) {
    POINT old{};
    ::OffsetViewportOrgEx(m_hAttribDC, x, y, &old);
    MirrorMappingMode();
    return CPoint(old.x, old.y);
}
CSize CPreviewDC::SetViewportExt(int x, int y) {
    SIZE old{};
    ::SetViewportExtEx(m_hAttribDC, x, y, &old);
    MirrorMappingMode();
    return CSize(old.cx, old.cy);
}
CSize CPreviewDC::ScaleViewportExt(int xNum, int xDenom, int yNum, int yDenom) {
    SIZE old{};
    ::ScaleViewportExtEx(m_hAttribDC, xNum, xDenom, yNum, yDenom, &old);
    MirrorMappingMode();
    return CSize(old.cx, old.cy);
}
CSize CPreviewDC::SetWindowExt(int x, int y) {
    SIZE old{};
    ::SetWindowExtEx(m_hAttribDC, x, y, &old);
    MirrorMappingMode();
    return CSize(old.cx, old.cy);
}
CSize CPreviewDC::ScaleWindowExt(int xNum, int xDenom, int yNum, int yDenom) {
    SIZE old{};
    ::ScaleWindowExtEx(m_hAttribDC, xNum, xDenom, yNum, yDenom, &old);
    MirrorMappingMode();
    return CSize(old.cx, old.cy);
}

// Screen fonts rarely scale exactly to the printer's widths. Text is placed
// with the printer's own character advances so that lines keep their length.
BOOL CPreviewDC::TextOut(int x, int y, const wchar_t* text, int count) {
    return text && ExtTextOut(x, y, 0, nullptr, text, TextLength(text, count), nullptr);
}

BOOL CPreviewDC::ExtTextOut(int x, int y, UINT options, LPCRECT rect, const wchar_t* text, UINT count, const int* widths) {
    if (!m_hDC || !m_hAttribDC) return FALSE;
    std::vector<int> advances;
    if (!widths && text && count && !(options & ETO_GLYPH_INDEX)) {
        advances.resize(count);
        SIZE extent{};
        if (::GetTextExtentExPointW(m_hAttribDC, text, count, 0, nullptr, advances.data(), &extent)) {
            for (UINT i = count - 1; i; --i) advances[i] -= advances[i - 1];
            options &= ~ETO_PDY;   // these are horizontal advances only
            widths = advances.data();
        }
    }
    const bool usesPosition = (::GetTextAlign(m_hAttribDC) & TA_UPDATECP) != 0;
    POINT position{};
    if (usesPosition) {
        ::GetCurrentPositionEx(m_hAttribDC, &position);
        ::MoveToEx(m_hDC, position.x, position.y, nullptr);
    }
    const BOOL result = ::ExtTextOutW(m_hDC, x, y, options, rect, text, count, widths);
    if (usesPosition) {
        ::GetCurrentPositionEx(m_hDC, &position);
        ::MoveToEx(m_hAttribDC, position.x, position.y, nullptr);
    }
    return result;
}

CSize CPreviewDC::TabbedTextOut(int x, int y, const wchar_t* text, int count, int tabs, int* stops, int origin) {
    if (!m_hDC || !m_hAttribDC || !text) return CSize(0, 0);
    count = TextLength(text, count);
    TEXTMETRICW metrics{};
    ::GetTextMetricsW(m_hAttribDC, &metrics);
    const int standard = 8 * metrics.tmAveCharWidth;
    auto nextStop = [&](int at) {
        const int offset = at - origin;
        int step = standard;
        if (tabs == 1 && stops && stops[0]) step = std::abs(stops[0]);
        else if (stops) {
            for (int i = 0; i < tabs; ++i)
                if (std::abs(stops[i]) > offset) return origin + std::abs(stops[i]);
        }
        return step > 0 ? origin + (offset / step + 1) * step : at;
    };
    int at = x, height = metrics.tmHeight;
    for (int begin = 0; begin < count;) {
        int end = begin;
        while (end < count && text[end] != L'\t') ++end;
        if (end > begin) {
            SIZE extent{};
            ::GetTextExtentPoint32W(m_hAttribDC, text + begin, end - begin, &extent);
            ExtTextOut(at, y, 0, nullptr, text + begin, end - begin, nullptr);
            at += extent.cx;
            if (extent.cy > height) height = extent.cy;
        }
        if (end < count) {
            at = nextStop(at);
            ++end;
        }
        begin = end;
    }
    return CSize(at - x, height);
}

int CPreviewDC::DrawText(const wchar_t* text, int count, LPRECT rect, UINT format) {
    HDC dc = (format & DT_CALCRECT) || !m_hDC ? m_hAttribDC : m_hDC;
    return dc ? ::DrawTextW(dc, text, count, rect, format) : 0;
}
int CPreviewDC::DrawTextEx(wchar_t* text, int count, LPRECT rect, UINT format, LPDRAWTEXTPARAMS params) {
    HDC dc = (format & DT_CALCRECT) || !m_hDC ? m_hAttribDC : m_hDC;
    return dc ? ::DrawTextExW(dc, text, count, rect, format, params) : 0;
}
BOOL CPreviewDC::GrayString(CBrush* brush, GRAYSTRINGPROC proc, LPARAM data, int count, int x, int y, int width, int height) {
    return m_hDC && ::GrayStringW(m_hDC, brush ? static_cast<HBRUSH>(brush->GetSafeHandle()) : nullptr,
                                  proc, data, count, x, y, width, height);
}

// Preview must not start documents or eject pages, so only escapes that ask
// for information reach the printer.
int CPreviewDC::Escape(int escape, int count, const char* input, void* output) {
    switch (escape) {
    case QUERYESCSUPPORT:
    case GETPHYSPAGESIZE:
    case GETPRINTINGOFFSET:
    case GETSCALINGFACTOR:
    case GETTECHNOLOGY:
        return m_hAttribDC ? ::Escape(m_hAttribDC, escape, count, input, output) : 0;
    }
    return 0;
}

// ---------------------------------------------------------------------------
// CPreviewView
// ---------------------------------------------------------------------------
CRuntimeClass* CPreviewView::GetRuntimeClass() const { return impl__GetThisClass_CPreviewView__SAPEAUCRuntimeClass__XZ(); }

extern const AFX_MSGMAP_ENTRY CPreviewViewEntries[];
namespace { using ThisClass = CPreviewView; }
const AFX_MSGMAP_ENTRY CPreviewViewEntries[] = {
    ON_WM_CREATE()
    ON_WM_SIZE()
    ON_WM_HSCROLL()
    ON_WM_VSCROLL()
    ON_WM_LBUTTONDOWN()
    ON_WM_ERASEBKGND()
    ON_WM_SETCURSOR()
    ON_COMMAND(0xe300, &ThisClass::OnPreviewClose)
    ON_COMMAND(0xe301, &ThisClass::OnNumPageChange)
    ON_COMMAND(0xe302, &ThisClass::OnNextPage)
    ON_COMMAND(0xe303, &ThisClass::OnPrevPage)
    ON_COMMAND(0xe304, &ThisClass::OnPreviewPrint)
    ON_COMMAND(0xe305, &ThisClass::OnZoomIn)
    ON_COMMAND(0xe306, &ThisClass::OnZoomOut)
    ON_UPDATE_COMMAND_UI(0xe301, &ThisClass::OnUpdateNumPageChange)
    ON_UPDATE_COMMAND_UI(0xe302, &ThisClass::OnUpdateNextPage)
    ON_UPDATE_COMMAND_UI(0xe303, &ThisClass::OnUpdatePrevPage)
    ON_UPDATE_COMMAND_UI(0xe305, &ThisClass::OnUpdateZoomIn)
    ON_UPDATE_COMMAND_UI(0xe306, &ThisClass::OnUpdateZoomOut)
    {0, 0, 0, 0, AfxSig_end, nullptr}
};
const AFX_MSGMAP* CPreviewView::GetMessageMap() const {
    static const AFX_MSGMAP map = {&CScrollView::GetThisMessageMap, CPreviewViewEntries};
    return &map;
}

// The runtime class is defined with the other view classes, without a factory.
static const bool previewViewIsDynamic =
    (classCPreviewView.m_pfnCreateObject = &impl__CreateObject_CPreviewView__SAPEAVCObject__XZ, true);

CPreviewView::CPreviewView() {
    m_nMapMode = MM_TEXT;
    m_bCenter = TRUE;
}

CPreviewView::~CPreviewView() {
    delete m_pPreviewDC;
    // The print dialog in the print information owns the printer DC.
    m_dcPrint.Detach();
    delete m_pPreviewInfo;
    ::operator delete(m_pPreviewState);
}

UINT CPreviewView::MinPage() const { return m_pPreviewInfo && m_pPreviewInfo->m_pPD ? m_pPreviewInfo->m_pPD->m_pd.nMinPage : 1; }
UINT CPreviewView::MaxPage() const { return m_pPreviewInfo && m_pPreviewInfo->m_pPD ? m_pPreviewInfo->m_pPD->m_pd.nMaxPage : 0xffff; }

int CPreviewView::OnCreate(CREATESTRUCTW* create) {
    const int result = impl__OnCreate_CView__IEAAHPEAUtagCREATESTRUCTW___Z(this, create);
    if (result == -1) return -1;
    // The view being previewed gets control back when the preview closes.
    if (create && create->lpCreateParams)
        m_pOrigView = static_cast<CCreateContext*>(create->lpCreateParams)->m_pLastView;
    return result;
}

BOOL CPreviewView::SetPrintView(CView* view) {
    m_pPrintView = view;
    if (!view) return FALSE;
    if (!m_pPreviewInfo) m_pPreviewInfo = new CPrintInfo;
    if (!m_pPreviewDC) m_pPreviewDC = new CPreviewDC;
    m_pPreviewInfo->m_bPreview = TRUE;
    // A preview needs a printer DC but must not ask the user for page options.
    if (m_pPreviewInfo->m_pPD) {
        DWORD& flags = m_pPreviewInfo->m_pPD->m_pd.Flags;
        flags = (flags & ~PD_RETURNDC) | PD_PRINTSETUP;
    }
    if (!view->OnPreparePrinting(m_pPreviewInfo)) return FALSE;
    HDC printer = m_pPreviewInfo->m_pPD ? m_pPreviewInfo->m_pPD->m_pd.hDC : nullptr;
    if (!printer) return FALSE;
    m_dcPrint.Attach(printer);
    m_dcPrint.m_bPrinting = m_pPreviewDC->m_bPrinting = TRUE;
    m_pPreviewDC->SetAttribDC(printer);

    {
        CClientDC screen(this);
        m_pPreviewDC->SetOutputDC(screen.GetSafeHdc());
        view->OnBeginPrinting(m_pPreviewDC, m_pPreviewInfo);
        m_pPreviewDC->ReleaseOutputDC();
    }
    m_sizePrinterPPI = CSize(::GetDeviceCaps(printer, LOGPIXELSX), ::GetDeviceCaps(printer, LOGPIXELSY));

    m_nPages = m_pPreviewInfo->m_nNumPreviewPages;
    if (!m_nPages) m_nPages = 1;
    if (m_nPages > m_nMaxPages) m_nPages = m_nMaxPages;
    m_nZoomOutPages = m_nPages;
    SetScrollSizes(MM_TEXT, CSize(1, 1));
    ShowPageScrollBar();
    SetCurrentPage(m_pPreviewInfo->m_nCurPage, TRUE);
    return TRUE;
}

// While whole pages are shown, the vertical scroll bar selects the page. It is
// left out when there is nothing to select or the document length is unknown.
void CPreviewView::ShowPageScrollBar() {
    if (!m_hWnd) return;
    ::ShowScrollBar(m_hWnd, SB_HORZ, FALSE);
    const UINT first = MinPage(), last = MaxPage();
    const bool usable = last > first && last - first <= 32767;
    if (last - first <= 32767) {
        SCROLLINFO info{sizeof(info), SIF_RANGE | SIF_PAGE};
        info.nMin = first;
        info.nMax = last;
        info.nPage = 1;
        ::SetScrollInfo(m_hWnd, SB_VERT, &info, FALSE);
    }
    ::ShowScrollBar(m_hWnd, SB_VERT, usable);
}

void CPreviewView::SetCurrentPage(UINT page, BOOL clearRatios) {
    m_nCurrentPage = page;
    if (m_nCurrentPage > MaxPage()) m_nCurrentPage = MaxPage();
    if (m_nCurrentPage < MinPage()) m_nCurrentPage = MinPage();
    if (m_nZoomState == 0 && m_hWnd) ::SetScrollPos(m_hWnd, SB_VERT, m_nCurrentPage, TRUE);
    // A cleared ratio makes the next paint measure the page again.
    if (clearRatios)
        for (UINT i = 0; i < m_nMaxPages; ++i) m_pPageInfo[i].sizeScaleRatio.cx = 0;
    if (m_hWnd) ::InvalidateRect(m_hWnd, nullptr, TRUE);
}

CSize CPreviewView::CalcPageDisplaySize() {
    SIZE client{}, bars{};
    if (m_hWnd) GetTrueClientSize(client, bars);
    if (m_nZoomState == 0) {
        const UINT first = MinPage(), last = MaxPage();
        if (last > first && last - first <= 32767) client.cx -= bars.cx;
    }
    m_nSecondPageOffset = (client.cx - pageMargin) / 2;
    client.cx = m_nPages == 2 ? (client.cx - 3 * pageMargin) / 2 : client.cx - 2 * pageMargin;
    return CSize(client.cx, client.cy - 2 * pageMargin);
}

CSize CPreviewView::CalcScaleRatio(CSize windowSize, CSize actualSize) {
    // Fit the height unless the page would then be too wide.
    if (::MulDiv(actualSize.cx, windowSize.cy, actualSize.cy) > windowSize.cx)
        return CSize(windowSize.cx, actualSize.cx);
    return CSize(windowSize.cy, actualSize.cy);
}

void CPreviewView::PositionPage(UINT page) {
    HDC printer = m_dcPrint.m_hAttribDC;
    if (!printer) return;
    const CSize windowSize = CalcPageDisplaySize();
    POINT paper{};
    if (::Escape(printer, GETPHYSPAGESIZE, 0, nullptr, &paper) <= 0) {
        paper.x = ::GetDeviceCaps(printer, PHYSICALWIDTH);
        paper.y = ::GetDeviceCaps(printer, PHYSICALHEIGHT);
    }
    if (paper.x <= 0 || paper.y <= 0) {
        // Not a printer: treat the whole surface as the page.
        paper.x = ::GetDeviceCaps(printer, HORZRES);
        paper.y = ::GetDeviceCaps(printer, VERTRES);
    }
    const SIZE screen = ScreenPPI();
    PAGE_INFO& info = m_pPageInfo[page];
    info.sizeUnscaled = CSize(::MulDiv(paper.x, screen.cx, m_sizePrinterPPI.cx), ::MulDiv(paper.y, screen.cy, m_sizePrinterPPI.cy));
    info.sizeScaleRatio = info.sizeZoomOutRatio = CalcScaleRatio(windowSize, info.sizeUnscaled);
    SetScaledSize(page);
}

void CPreviewView::SetScaledSize(UINT page) {
    PAGE_INFO& info = m_pPageInfo[page];
    const CSize windowSize = CalcPageDisplaySize();
    const int num = info.sizeZoomOutRatio.cx, den = info.sizeZoomOutRatio.cy;
    if (m_nZoomState == 0) info.sizeScaleRatio = info.sizeZoomOutRatio;
    else if (num < den) {
        // Up to actual size, with one step half way there.
        info.sizeScaleRatio = m_nZoomState == 1 ? CSize((num + den) / 2, den) : CSize(1, 1);
    } else {
        // Already enlarged: grow by the same amount again.
        info.sizeScaleRatio = CSize(m_nZoomState == 1 ? (3 * num - den) / 2 : 2 * num - den, den);
    }
    const CSize scaled(::MulDiv(info.sizeUnscaled.cx, info.sizeScaleRatio.cx, info.sizeScaleRatio.cy),
                       ::MulDiv(info.sizeUnscaled.cy, info.sizeScaleRatio.cx, info.sizeScaleRatio.cy));
    info.rectScreen.SetRect(pageMargin, pageMargin, pageMargin + scaled.cx + pageBorder, pageMargin + scaled.cy + pageBorder);
    if (m_nZoomState == 0) {
        info.rectScreen.OffsetRect((windowSize.cx - scaled.cx - pageShadow) / 2, (windowSize.cy - scaled.cy - pageShadow) / 2);
        if (page) info.rectScreen.OffsetRect(m_nSecondPageOffset, 0);
        return;
    }

    const CSize total(info.rectScreen.right + pageMargin, info.rectScreen.bottom + pageMargin);
    SIZE client{}, bars{};
    if (m_hWnd) GetTrueClientSize(client, bars);
    bool wide = total.cx > client.cx, tall = total.cy > client.cy;
    if (wide) tall = total.cy > client.cy - bars.cy;
    if (tall) wide = total.cx > client.cx - bars.cx;
    CSize step = windowSize;
    if (tall) step.cx = client.cx - bars.cx + 2;
    if (wide) step.cy = client.cy - bars.cy + 2;
    SetScrollSizes(MM_TEXT, total, step);
}

BOOL CPreviewView::FindPageRect(CPoint& point, UINT& page) {
    if (m_nZoomState != 0) {
        const CPoint scroll = GetDeviceScrollPosition();
        point.x += scroll.x;
        point.y += scroll.y;
    }
    for (page = 0; page < m_nPages; ++page) {
        const PAGE_INFO& info = m_pPageInfo[page];
        if (!info.rectScreen.PtInRect(point)) continue;
        // Hand back the position on the page at actual size.
        point.x = ::MulDiv(point.x - info.rectScreen.left, info.sizeScaleRatio.cy, info.sizeScaleRatio.cx);
        point.y = ::MulDiv(point.y - info.rectScreen.top, info.sizeScaleRatio.cy, info.sizeScaleRatio.cx);
        return TRUE;
    }
    return FALSE;
}

void CPreviewView::SetZoomState(UINT state, UINT page, CPoint point) {
    if (m_nZoomState == state) return;
    m_nZoomState = state;
    DoZoom(page, point);
}

void CPreviewView::DoZoom(UINT page, CPoint point) {
    if (m_nZoomState == 0) {
        m_nPages = m_nZoomOutPages;
        ShowPageScrollBar();
        SetCurrentPage(m_nCurrentPage, TRUE);
        return;
    }
    // Only the page the user picked stays visible.
    m_nPages = 1;
    if (page) m_pPageInfo[0] = m_pPageInfo[page];
    SetCurrentPage(m_nCurrentPage + page, FALSE);
    SetScaledSize(0);
    const CSize ratio = m_pPageInfo[page].sizeScaleRatio;
    if (ratio.cx) {
        CenterOnPoint(CPoint(::MulDiv(point.x, ratio.cx, ratio.cy) + pageMargin,
                             ::MulDiv(point.y, ratio.cx, ratio.cy) + pageMargin));
    }
}

void CPreviewView::OnPrepareDC(CDC* dc, void* info) {
    if (!dc) return;
    if (m_nZoomState != 0 && m_pPageInfo[0].sizeScaleRatio.cx) {
        CScrollView::OnPrepareDC(dc, info);
        return;
    }
    // The scroll position is a page number while whole pages are shown, so it
    // must not move the origin.
    if (info) CView::OnPrepareDC(dc, info);
}

void CPreviewView::OnDraw(void* target) {
    auto* dc = static_cast<CDC*>(target);
    if (!dc || !dc->GetSafeHdc() || !m_pPrintView || !m_dcPrint.m_hDC || !m_pPreviewDC || !m_pPreviewInfo) return;
    HDC screen = dc->GetSafeHdc();
    HDC printer = m_dcPrint.m_hDC;
    HPEN frame = ::CreatePen(PS_SOLID, 2, ::GetSysColor(COLOR_WINDOWFRAME));
    HPEN shadow = ::CreatePen(PS_SOLID, 3, ::GetSysColor(COLOR_BTNSHADOW));
    HDC attached = nullptr;
    const int savedPrinter = ::SaveDC(printer);
    auto finish = [&] {
        if (attached) m_pPreviewDC->ReleaseOutputDC();
        ::RestoreDC(printer, savedPrinter);
        ::DeleteObject(frame);
        ::DeleteObject(shadow);
    };
    try {
        for (UINT index = 0; index < m_nPages; ++index) {
            const UINT page = m_nCurrentPage + index;
            const bool exists = page <= MaxPage();
            bool more = true;
            if (exists) {
                m_pPreviewInfo->m_nCurPage = page;
                ::RestoreDC(printer, savedPrinter);
                ::SaveDC(printer);
                m_pPreviewDC->SetOutputDC(attached = screen);
                m_pPrintView->OnPrepareDC(m_pPreviewDC, m_pPreviewInfo);
                RECT area{0, 0, ::GetDeviceCaps(printer, HORZRES), ::GetDeviceCaps(printer, VERTRES)};
                ::DPtoLP(printer, reinterpret_cast<POINT*>(&area), 2);
                m_pPreviewInfo->m_rectDraw = CRect(area);
                more = m_pPreviewInfo->m_bContinuePrinting;
                m_pPreviewDC->ReleaseOutputDC();
                attached = nullptr;
            }

            if (!m_pPageInfo[index].sizeScaleRatio.cx) {
                PositionPage(index);
                // Zooming settles the scroll range, which can move the origin.
                if (m_nZoomState != 0) CPreviewView::OnPrepareDC(dc, nullptr);
            }
            const PAGE_INFO& info = m_pPageInfo[index];
            const CRect& rect = info.rectScreen;
            HGDIOBJ oldPen = ::SelectObject(screen, frame);
            HGDIOBJ oldBrush = ::SelectObject(screen, ::GetStockObject(NULL_BRUSH));
            ::Rectangle(screen, rect.left, rect.top, rect.right, rect.bottom);
            ::SelectObject(screen, shadow);
            ::MoveToEx(screen, rect.right + 1, rect.top + 3, nullptr);
            ::LineTo(screen, rect.right + 1, rect.bottom + 1);
            ::MoveToEx(screen, rect.left + 3, rect.bottom + 1, nullptr);
            ::LineTo(screen, rect.right + 1, rect.bottom + 1);
            ::SelectObject(screen, oldPen);
            ::SelectObject(screen, oldBrush);
            const RECT paper{rect.left + 1, rect.top + 1, rect.right - 2, rect.bottom - 2};
            ::FillRect(screen, &paper, static_cast<HBRUSH>(::GetStockObject(WHITE_BRUSH)));

            if (!exists) continue;
            if (!more) {
                // The print view ran out of pages. Step back to one it can
                // print; the page after the last stays blank in two-page mode.
                if (index == 0 && m_nCurrentPage > MinPage()) SetCurrentPage(m_nCurrentPage - 1, TRUE);
                break;
            }

            OnDisplayPageNumber(m_nCurrentPage, index + 1);
            // Printing starts at the edge of the printable area.
            POINT offset{};
            if (::Escape(printer, GETPRINTINGOFFSET, 0, nullptr, &offset) <= 0) {
                offset.x = ::GetDeviceCaps(printer, PHYSICALOFFSETX);
                offset.y = ::GetDeviceCaps(printer, PHYSICALOFFSETY);
            }
            const SIZE ppi = ScreenPPI();
            POINT origin{};
            ::GetViewportOrgEx(screen, &origin);
            auto place = [&](int printerOffset, int screenPPI, int printerPPI) {
                return ::MulDiv(printerPPI ? printerOffset * screenPPI / printerPPI : 0, info.sizeScaleRatio.cx, info.sizeScaleRatio.cy);
            };
            m_pPreviewDC->SetScaleRatio(info.sizeScaleRatio.cx, info.sizeScaleRatio.cy);
            m_pPreviewDC->SetTopLeftOffset(CSize(origin.x + rect.left + 1 + place(offset.x, ppi.cx, m_sizePrinterPPI.cx),
                                                 origin.y + rect.top + 1 + place(offset.y, ppi.cy, m_sizePrinterPPI.cy)));
            m_pPreviewDC->SetOutputDC(attached = screen);
            m_pPreviewDC->ClipToPage();
            m_pPrintView->OnPrint(m_pPreviewDC, m_pPreviewInfo);
            m_pPreviewDC->ReleaseOutputDC();
            attached = nullptr;
        }
    } catch (...) {
        finish();
        throw;
    }
    finish();
}

// The page description holds one format for a single page and, after a line
// break, one for a range.
CString CPreviewView::PageNumberText(UINT page, UINT displayed) const {
    CString text;
    if (!m_pPreviewInfo) return text;
    const wchar_t* format = m_pPreviewInfo->m_strPageDesc.GetString();
    if (displayed != 1) {
        format = std::wcschr(format, L'\n');
        if (!format) return text;
        ++format;
    }
    const std::wstring part(format, std::wcscspn(format, L"\n"));
    if (!part.empty()) text.Format(part.c_str(), page, page + displayed - 1);
    return text;
}

void CPreviewView::OnDisplayPageNumber(UINT page, UINT displayed) {
    auto* app = AfxGetApp();
    CWnd* main = app ? app->m_pMainWnd : nullptr;
    if (!main || !main->m_hWnd) return;
    const CString text = PageNumberText(page, displayed);
    if (!text.IsEmpty()) ::SendMessageW(main->m_hWnd, setMessageString, 0, reinterpret_cast<LPARAM>(text.GetString()));
}

void CPreviewView::OnActivateView(BOOL activate, CView*, CView*) {
    // The preview has no text focus of its own; the keyboard drives its tool bar.
    if (!activate || !m_pToolBar || !m_pToolBar->m_hWnd) return;
    HWND focus = ::GetFocus();
    if (focus == m_pToolBar->m_hWnd || ::IsChild(m_pToolBar->m_hWnd, focus)) return;
    if (HWND print = ::GetDlgItem(m_pToolBar->m_hWnd, 0xe304)) ::SetFocus(print);
}

void CPreviewView::OnPreviewClose() {
    if (m_pToolBar) {
        m_pToolBar->DestroyWindow();
        m_pToolBar = nullptr;
    }
    if (!m_pPreviewInfo || !m_pOrigView) return;
    m_pPreviewInfo->m_nCurPage = m_nCurrentPage;
    m_pOrigView->OnEndPrintPreview(m_pPreviewDC, m_pPreviewInfo, POINT{0, 0}, this);
}

void CPreviewView::OnPreviewPrint() {
    // Closing normally deletes this view, so find the frame first.
    CFrameWnd* frame = m_pOrigView ? m_pOrigView->GetParentFrame() : nullptr;
    HWND target = frame ? frame->m_hWnd : nullptr;
    OnPreviewClose();
    if (target) ::SendMessageW(target, WM_COMMAND, 0xe107, 0);
}

BOOL CPreviewView::OnEraseBkgnd(CDC* dc) {
    if (!dc || !dc->GetSafeHdc()) return FALSE;
    RECT clip{};
    ::GetClipBox(dc->GetSafeHdc(), &clip);
    ::FillRect(dc->GetSafeHdc(), &clip, ::GetSysColorBrush(COLOR_APPWORKSPACE));
    return TRUE;
}

void CPreviewView::OnSize(UINT type, int cx, int cy) {
    if (m_nZoomState != 0) {
        m_pageDev = {cx, cy};
        m_lineDev = {cx / 10, cy / 10};
        CScrollView::OnSize(type, cx, cy);
        return;
    }
    for (UINT i = 0; i < m_nMaxPages; ++i) m_pPageInfo[i].sizeScaleRatio.cx = 0;
    Default();
}

void CPreviewView::OnHScroll(UINT code, UINT pos, CScrollBar* bar) {
    if (m_nZoomState != 0) CScrollView::OnHScroll(code, pos, bar);
}

void CPreviewView::OnVScroll(UINT code, UINT pos, CScrollBar* bar) {
    if (m_nZoomState != 0) {
        CScrollView::OnVScroll(code, pos, bar);
        return;
    }
    switch (code) {
    case SB_TOP: SetCurrentPage(MinPage(), TRUE); break;
    case SB_BOTTOM: SetCurrentPage(MaxPage(), TRUE); break;
    case SB_LINEUP:
    case SB_PAGEUP: SetCurrentPage(m_nCurrentPage - 1, TRUE); break;
    case SB_LINEDOWN:
    case SB_PAGEDOWN: SetCurrentPage(m_nCurrentPage + 1, TRUE); break;
    case SB_THUMBPOSITION: SetCurrentPage(pos, TRUE); break;
    }
}

void CPreviewView::OnLButtonDown(UINT, CPoint point) {
    UINT page;
    if (FindPageRect(point, page)) SetZoomState(m_nZoomState == 2 ? 0 : m_nZoomState + 1, page, point);
}

BOOL CPreviewView::OnSetCursor(CWnd*, UINT hit, UINT) {
    if (hit != HTCLIENT) return static_cast<BOOL>(Default());
    POINT position{};
    ::GetCursorPos(&position);
    ::ScreenToClient(m_hWnd, &position);
    CPoint point(position);
    UINT page;
    HCURSOR cursor = ::LoadCursorW(nullptr, IDC_ARROW);
    if (m_nZoomState != 2 && FindPageRect(point, page)) {
        if (!m_hMagnifyCursor) {
            LPCWSTR id = MAKEINTRESOURCEW(30978);   // AFX_IDC_MAGNIFY
            m_hMagnifyCursor = ::LoadCursorW(impl__AfxFindResourceHandle__YAPEAUHINSTANCE____PEB_W0_Z(id, RT_GROUP_CURSOR), id);
            // Without the SDK resources any distinct pointer marks the page.
            if (!m_hMagnifyCursor) m_hMagnifyCursor = ::LoadCursorW(nullptr, IDC_CROSS);
        }
        cursor = m_hMagnifyCursor;
    }
    ::SetCursor(cursor);
    return FALSE;
}

void CPreviewView::OnNumPageChange() {
    m_nPages = 3 - m_nPages;
    m_nZoomOutPages = m_nPages;
    if (auto* app = AfxGetApp()) app->m_nNumPreviewPages = m_nPages;
    SetCurrentPage(m_nCurrentPage, TRUE);
}
void CPreviewView::OnNextPage() { SetCurrentPage(m_nCurrentPage + 1, TRUE); }
void CPreviewView::OnPrevPage() { SetCurrentPage(m_nCurrentPage - 1, TRUE); }
void CPreviewView::OnZoomIn() {
    if (m_nZoomState < 2) SetZoomState(m_nZoomState + 1, 0, CPoint(0, 0));
}
void CPreviewView::OnZoomOut() {
    if (m_nZoomState > 0) SetZoomState(m_nZoomState - 1, 0, CPoint(0, 0));
}

void CPreviewView::OnUpdateNumPageChange(CCmdUI* ui) {
    if (!ui) return;
    const bool one = m_nZoomOutPages == 1;
    // AFX_IDS_ONEPAGE and AFX_IDS_TWOPAGE
    CString text;
    if (!text.LoadStringW(one ? 0xf042 : 0xf041)) text = one ? L"&Two Page" : L"&One Page";
    ui->SetText(text.GetString());
    ui->Enable(m_nZoomState == 0 && m_nMaxPages != 1 && (!one || MaxPage() > MinPage()));
}
void CPreviewView::OnUpdateNextPage(CCmdUI* ui) {
    if (ui) ui->Enable(m_nCurrentPage + m_nPages - 1 < MaxPage());
}
void CPreviewView::OnUpdatePrevPage(CCmdUI* ui) {
    if (ui) ui->Enable(m_nCurrentPage > MinPage());
}
void CPreviewView::OnUpdateZoomIn(CCmdUI* ui) {
    if (ui) ui->Enable(m_nZoomState != 2);
}
void CPreviewView::OnUpdateZoomOut(CCmdUI* ui) {
    if (ui) ui->Enable(m_nZoomState != 0);
}

// ---------------------------------------------------------------------------
// SDK exports. Objects returned by value follow the C++ member convention:
// `this` first, then the caller's result storage.
// ---------------------------------------------------------------------------
// Symbol: ??0CPreviewView@@QEAA@XZ
extern "C" CPreviewView* MS_ABI impl___0CPreviewView__QEAA_XZ(CPreviewView* self) { return new (self) CPreviewView; }
// Symbol: ??1CPreviewView@@UEAA@XZ
extern "C" void MS_ABI impl___1CPreviewView__UEAA_XZ(CPreviewView* self) { self->CPreviewView::~CPreviewView(); }
// Symbol: ??0PAGE_INFO@CPreviewView@@QEAA@XZ
extern "C" void* MS_ABI impl___0PAGE_INFO_CPreviewView__QEAA_XZ(void* self) { return new (self) CPreviewView::PAGE_INFO; }
// Symbol: ?CreateObject@CPreviewView@@SAPEAVCObject@@XZ
extern "C" CObject* MS_ABI impl__CreateObject_CPreviewView__SAPEAVCObject__XZ() { return new CPreviewView; }
// Symbol: ?SetPrintView@CPreviewView@@QEAAHPEAVCView@@@Z
extern "C" int MS_ABI impl__SetPrintView_CPreviewView__QEAAHPEAVCView___Z(CPreviewView* self, CView* view) { return self->SetPrintView(view); }
// Symbol: ?CalcScaleRatio@CPreviewView@@MEAA?AVCSize@@V2@0@Z
extern "C" CSize* MS_ABI impl__CalcScaleRatio_CPreviewView__MEAA_AVCSize__V2_0_Z(CPreviewView* self, CSize* result, CSize window, CSize actual) {
    return new (result) CSize(self->CPreviewView::CalcScaleRatio(window, actual));
}
// Symbol: ?CalcPageDisplaySize@CPreviewView@@IEAA?AVCSize@@XZ
extern "C" CSize* MS_ABI impl__CalcPageDisplaySize_CPreviewView__IEAA_AVCSize__XZ(CPreviewView* self, CSize* result) {
    return new (result) CSize(self->CalcPageDisplaySize());
}
// Symbol: ?PositionPage@CPreviewView@@MEAAXI@Z
extern "C" void MS_ABI impl__PositionPage_CPreviewView__MEAAXI_Z(CPreviewView* self, UINT page) { self->CPreviewView::PositionPage(page); }
// Symbol: ?SetScaledSize@CPreviewView@@IEAAXI@Z
extern "C" void MS_ABI impl__SetScaledSize_CPreviewView__IEAAXI_Z(CPreviewView* self, UINT page) { self->SetScaledSize(page); }
// Symbol: ?SetCurrentPage@CPreviewView@@IEAAXIH@Z
extern "C" void MS_ABI impl__SetCurrentPage_CPreviewView__IEAAXIH_Z(CPreviewView* self, UINT page, BOOL clear) { self->SetCurrentPage(page, clear); }
// Symbol: ?SetZoomState@CPreviewView@@IEAAXIIVCPoint@@@Z
extern "C" void MS_ABI impl__SetZoomState_CPreviewView__IEAAXIIVCPoint___Z(CPreviewView* self, UINT state, UINT page, CPoint point) { self->SetZoomState(state, page, point); }
// Symbol: ?DoZoom@CPreviewView@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__DoZoom_CPreviewView__IEAAXIVCPoint___Z(CPreviewView* self, UINT page, CPoint point) { self->DoZoom(page, point); }
// Symbol: ?FindPageRect@CPreviewView@@IEAAHAEAVCPoint@@AEAI@Z
extern "C" int MS_ABI impl__FindPageRect_CPreviewView__IEAAHAEAVCPoint__AEAI_Z(CPreviewView* self, CPoint* point, UINT* page) { return self->FindPageRect(*point, *page); }
// Symbol: ?OnPrepareDC@CPreviewView@@UEAAXPEAVCDC@@PEAUCPrintInfo@@@Z
extern "C" void MS_ABI impl__OnPrepareDC_CPreviewView__UEAAXPEAVCDC__PEAUCPrintInfo___Z(CPreviewView* self, CDC* dc, void* info) { self->CPreviewView::OnPrepareDC(dc, info); }
// Symbol: ?OnDraw@CPreviewView@@MEAAXPEAVCDC@@@Z
extern "C" void MS_ABI impl__OnDraw_CPreviewView__MEAAXPEAVCDC___Z(CPreviewView* self, void* dc) { self->CPreviewView::OnDraw(dc); }
// Symbol: ?OnDisplayPageNumber@CPreviewView@@MEAAXII@Z
extern "C" void MS_ABI impl__OnDisplayPageNumber_CPreviewView__MEAAXII_Z(CPreviewView* self, UINT page, UINT displayed) { self->CPreviewView::OnDisplayPageNumber(page, displayed); }
// Symbol: ?OnActivateView@CPreviewView@@MEAAXHPEAVCView@@0@Z
extern "C" void MS_ABI impl__OnActivateView_CPreviewView__MEAAXHPEAVCView__0_Z(CPreviewView* self, BOOL activate, CView* activated, CView* deactivated) {
    self->CPreviewView::OnActivateView(activate, activated, deactivated);
}
// Symbol: ?OnCreate@CPreviewView@@IEAAHPEAUtagCREATESTRUCTW@@@Z
extern "C" int MS_ABI impl__OnCreate_CPreviewView__IEAAHPEAUtagCREATESTRUCTW___Z(CPreviewView* self, CREATESTRUCTW* create) { return self->OnCreate(create); }
// Symbol: ?OnSize@CPreviewView@@IEAAXIHH@Z
extern "C" void MS_ABI impl__OnSize_CPreviewView__IEAAXIHH_Z(CPreviewView* self, UINT type, int cx, int cy) { self->OnSize(type, cx, cy); }
// Symbol: ?OnHScroll@CPreviewView@@IEAAXIIPEAVCScrollBar@@@Z
extern "C" void MS_ABI impl__OnHScroll_CPreviewView__IEAAXIIPEAVCScrollBar___Z(CPreviewView* self, UINT code, UINT pos, CScrollBar* bar) { self->OnHScroll(code, pos, bar); }
// Symbol: ?OnVScroll@CPreviewView@@IEAAXIIPEAVCScrollBar@@@Z
extern "C" void MS_ABI impl__OnVScroll_CPreviewView__IEAAXIIPEAVCScrollBar___Z(CPreviewView* self, UINT code, UINT pos, CScrollBar* bar) { self->OnVScroll(code, pos, bar); }
// Symbol: ?OnLButtonDown@CPreviewView@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonDown_CPreviewView__IEAAXIVCPoint___Z(CPreviewView* self, UINT flags, CPoint point) { self->OnLButtonDown(flags, point); }
// Symbol: ?OnEraseBkgnd@CPreviewView@@IEAAHPEAVCDC@@@Z
extern "C" int MS_ABI impl__OnEraseBkgnd_CPreviewView__IEAAHPEAVCDC___Z(CPreviewView* self, CDC* dc) { return self->OnEraseBkgnd(dc); }
// Symbol: ?OnSetCursor@CPreviewView@@IEAAHPEAVCWnd@@II@Z
extern "C" int MS_ABI impl__OnSetCursor_CPreviewView__IEAAHPEAVCWnd__II_Z(CPreviewView* self, CWnd* window, UINT hit, UINT message) { return self->OnSetCursor(window, hit, message); }
// Symbol: ?OnPreviewClose@CPreviewView@@IEAAXXZ
extern "C" void MS_ABI impl__OnPreviewClose_CPreviewView__IEAAXXZ(CPreviewView* self) { self->OnPreviewClose(); }
// Symbol: ?OnPreviewPrint@CPreviewView@@IEAAXXZ
extern "C" void MS_ABI impl__OnPreviewPrint_CPreviewView__IEAAXXZ(CPreviewView* self) { self->OnPreviewPrint(); }
// Symbol: ?OnNumPageChange@CPreviewView@@IEAAXXZ
extern "C" void MS_ABI impl__OnNumPageChange_CPreviewView__IEAAXXZ(CPreviewView* self) { self->OnNumPageChange(); }
// Symbol: ?OnNextPage@CPreviewView@@IEAAXXZ
extern "C" void MS_ABI impl__OnNextPage_CPreviewView__IEAAXXZ(CPreviewView* self) { self->OnNextPage(); }
// Symbol: ?OnPrevPage@CPreviewView@@IEAAXXZ
extern "C" void MS_ABI impl__OnPrevPage_CPreviewView__IEAAXXZ(CPreviewView* self) { self->OnPrevPage(); }
// Symbol: ?OnZoomIn@CPreviewView@@IEAAXXZ
extern "C" void MS_ABI impl__OnZoomIn_CPreviewView__IEAAXXZ(CPreviewView* self) { self->OnZoomIn(); }
// Symbol: ?OnZoomOut@CPreviewView@@IEAAXXZ
extern "C" void MS_ABI impl__OnZoomOut_CPreviewView__IEAAXXZ(CPreviewView* self) { self->OnZoomOut(); }
// Symbol: ?OnUpdateNumPageChange@CPreviewView@@IEAAXPEAVCCmdUI@@@Z
extern "C" void MS_ABI impl__OnUpdateNumPageChange_CPreviewView__IEAAXPEAVCCmdUI___Z(CPreviewView* self, CCmdUI* ui) { self->OnUpdateNumPageChange(ui); }
// Symbol: ?OnUpdateNextPage@CPreviewView@@IEAAXPEAVCCmdUI@@@Z
extern "C" void MS_ABI impl__OnUpdateNextPage_CPreviewView__IEAAXPEAVCCmdUI___Z(CPreviewView* self, CCmdUI* ui) { self->OnUpdateNextPage(ui); }
// Symbol: ?OnUpdatePrevPage@CPreviewView@@IEAAXPEAVCCmdUI@@@Z
extern "C" void MS_ABI impl__OnUpdatePrevPage_CPreviewView__IEAAXPEAVCCmdUI___Z(CPreviewView* self, CCmdUI* ui) { self->OnUpdatePrevPage(ui); }
// Symbol: ?OnUpdateZoomIn@CPreviewView@@IEAAXPEAVCCmdUI@@@Z
extern "C" void MS_ABI impl__OnUpdateZoomIn_CPreviewView__IEAAXPEAVCCmdUI___Z(CPreviewView* self, CCmdUI* ui) { self->OnUpdateZoomIn(ui); }
// Symbol: ?OnUpdateZoomOut@CPreviewView@@IEAAXPEAVCCmdUI@@@Z
extern "C" void MS_ABI impl__OnUpdateZoomOut_CPreviewView__IEAAXPEAVCCmdUI___Z(CPreviewView* self, CCmdUI* ui) { self->OnUpdateZoomOut(ui); }
