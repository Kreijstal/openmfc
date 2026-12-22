#include "CMFCColorPickerCtrlSupport.h"
#include <algorithm>
#include <cmath>
#include <memory>

using namespace openmfc::detail::cmfccolorpickerctrl;

static_assert(offsetof(CColorPicker, m_hWnd) == 0x40, "m_hWnd @0x40");
static_assert(offsetof(CColorPicker, m_nType) == 0xe8, "m_nType @0xe8");
static_assert(offsetof(CColorPicker, m_dL) == 0xf0, "m_dL @0xf0");
static_assert(offsetof(CColorPicker, m_dS) == 0xf8, "m_dS @0xf8");
static_assert(offsetof(CColorPicker, m_dH) == 0x100, "m_dH @0x100");
static_assert(offsetof(CColorPicker, m_nColor) == 0x108, "m_nColor @0x108");
static_assert(offsetof(CColorPicker, m_nOriginalColor) == 0x10c, "orig @0x10c");
static_assert(offsetof(CColorPicker, m_nLumBarWidth) == 0x110, "bar width @0x110");
static_assert(offsetof(CColorPicker, m_pPalette) == 0x118, "palette @0x118");
static_assert(offsetof(CColorPicker, m_bitmap) == 0x120);
static_assert(offsetof(CColorPicker, m_arCells) == 0x130);
static_assert(offsetof(ColorCell, pts) == 0x8, "pts @0x08");
static_assert(offsetof(ColorCell, color) == 0x38, "color @0x38");
static_assert(offsetof(ColorCell, cx) == 0x40, "cx @0x40");
static_assert(offsetof(ColorCell, cy) == 0x44, "cy @0x44");
static_assert(offsetof(ColorCell, size) == 0x48, "size @0x48");
namespace openmfc { namespace detail { namespace cmfccolorpickerctrl {
COLORREF HlsToRgb_Cmfccolorpickerctrl(double H, double L, double S)
{
    if (S == 0.0) {
        const int v = static_cast<int>(L * 255.0);
        return RGB(v, v, v);
    }
    double M2;
    if (L <= 0.5) {
        M2 = L * (1.0 + S);
    } else if (L == 1.0) {
        M2 = L;
    } else {
        M2 = L + S - L * S;
    }
    const double M1 = 2.0 * L - M2;
    const int r = static_cast<int>(
        impl__HuetoRGB_CDrawingManager__SANNNN_Z(M1, M2, H + 1.0 / 3.0) * 255.0);
    const int g = static_cast<int>(
        impl__HuetoRGB_CDrawingManager__SANNNN_Z(M1, M2, H) * 255.0);
    const int b = static_cast<int>(
        impl__HuetoRGB_CDrawingManager__SANNNN_Z(M1, M2, H - 1.0 / 3.0) * 255.0);
    return RGB(r, g, b);
}
POINT GetColorDotPoint(CColorPicker* s)
{
    POINT pt = { 0, 0 };
    if (s == nullptr || s->m_hWnd == nullptr) return pt;
    RECT rc;
    ::GetClientRect(s->m_hWnd, &rc);
    switch (s->m_nType) {
    case 1:  // luminance bar: dot sits on the bar (left + 6 + width)
        pt.x = rc.left + 6 + s->m_nLumBarWidth;
        pt.y = impl__PointFromLum_CMFCColorPickerCtrl__IEAAHN_Z(s, s->m_dL);
        break;
    case 2:  // HLS plane: x = H * width, y = (1-S) * height
        pt.x = static_cast<int>(s->m_dH * static_cast<double>(rc.right - rc.left));
        pt.y = static_cast<int>((1.0 - s->m_dS) *
                                static_cast<double>(rc.bottom - rc.top));
        break;
    default:
        break;
    }
    return pt;
}
RECT GetLumBarRect(CColorPicker* s)
{
    RECT rc = { 0, 0, 0, 0 };
    if (s == nullptr) return rc;
    switch (s->m_nType) {
    case 1: {   // 9x9 box around the colour dot
        const POINT pt = GetColorDotPoint(s);
        rc.left = pt.x;
        rc.top = pt.y;
        rc.right = pt.x + 9;
        rc.bottom = pt.y + 9;
        break;
    }
    case 2: {   // 19x19 box around the colour dot
        const POINT pt = GetColorDotPoint(s);
        rc.left = pt.x;
        rc.top = pt.y;
        rc.right = pt.x + 19;
        rc.bottom = pt.y + 19;
        break;
    }
    default:
        ::SetRectEmpty(&rc);
        break;
    }
    ::OffsetRect(&rc, -(rc.right - rc.left) / 2, -(rc.bottom - rc.top) / 2);
    return rc;
}
int SelectCellHexagonImpl(CColorPicker* s, int x, int y)
{
    if (s == nullptr) return 0;
    const int n = static_cast<int>(s->m_arCells.GetCount());
    if (s->m_arCells.GetData() == nullptr) return 0;
    for (int i = 0; i < n; i++) {
        ColorCell* cell = static_cast<ColorCell*>(s->m_arCells.GetData()[i]);
        if (cell == nullptr) continue;
        // Retail: CreatePolygonRgn(cell->pts, 6, 1) into a local CRgn
        // (0x1802c6218), PtInRegion (0x1802c6210) with (x, y), then the CRgn
        // destructor.  The raw region is equivalent here.
        HRGN rgn = ::CreatePolygonRgn(cell->pts, 6, 1);
        BOOL bHit = FALSE;
        if (rgn != nullptr) {
            bHit = ::PtInRegion(rgn, x, y);
            ::DeleteObject(rgn);
        }
        if (bHit) {
            s->m_nColor = cell->color;                        // 0x108
            impl__RGBtoHSL_CDrawingManager__SAXKPEAN00_Z(     // 0x18005b8c0
                cell->color, &s->m_dH, &s->m_dS, &s->m_dL);
            return 1;
        }
    }
    return 0;
}
} } }  // namespace openmfc::detail::cmfccolorpickerctrl

extern "C" CDC* MS_ABI impl__FromHandle_CDC__SAPEAV1_PEAUHDC_____Z(HDC);
extern "C" COLORREF MS_ABI impl__HLStoRGB_TWO_CDrawingManager__SAKNNN_Z(double, double, double);

void CMFCColorPickerCtrl::ClearCells() {
    for (INT_PTR i = 0; i < m_arCells.GetCount(); ++i) delete m_arCells[i];
    m_arCells.RemoveAll();
}

void CMFCColorPickerCtrl::ClearBitmap() {
    if (HGDIOBJ bitmap = m_bitmap.Detach()) ::DeleteObject(bitmap);
}

void CMFCColorPickerCtrl::AddCell(CPoint center, int width, COLORREF color) {
    auto cell = std::make_unique<ColorCell>();
    cell->color = color;
    cell->cx = center.x;
    cell->cy = center.y;
    cell->size = width;
    int x = center.x, y = center.y, r = width / 2;
    int d = static_cast<int>(width * 0.2886751345948129);
    POINT points[] = {{x - r, y - d}, {x, y - r}, {x + r, y - d},
                      {x + r, y + d}, {x, y + r}, {x - r, y + d}};
    std::copy(std::begin(points), std::end(points), cell->pts);
    m_arCells.Add(cell.get());
    cell.release();
}

void CMFCColorPickerCtrl::CreateHexagon() {
    CRect rect;
    if (!m_hWnd || !::GetClientRect(m_hWnd, rect) || rect.IsRectEmpty()) return;
    ClearCells();
    CPoint middle = rect.CenterPoint();
    int width = (std::min)(rect.Width() / 13, rect.Height() / 12);
    width = (std::max)(2, width & ~1);
    const int half = width / 2;
    const int row = (std::max)(1, static_cast<int>(0.8660254037844386 * width));
    const CPoint directions[] = {{-half, row}, {-width, 0}, {-half, -row},
                                 {half, -row}, {width, 0}, {half, row}};
    AddCell(middle, width, RGB(255, 255, 255));
    for (int ring = 1; ring <= 6; ++ring) {
        CPoint offset(width * ring, 0);
        const double light = ring < 4 ? 1.1 - ring / 7.0 : (8 - ring) / 8.0;
        for (auto step : directions) {
            for (int k = 0; k < ring; ++k) {
                double hue = std::atan2(static_cast<double>(offset.y), offset.x) * 180 / 3.14159265358979323846;
                if (hue < 0) hue += 360;
                auto color = impl__HLStoRGB_TWO_CDrawingManager__SAKNNN_Z(hue, light, 1.0);
                AddCell(CPoint(middle.x + offset.x, middle.y + offset.y), width, color);
                offset += step;
            }
        }
    }
}

void CMFCColorPickerCtrl::CreateHexGreyScaleBar() {
    CRect rect;
    if (!m_hWnd || !::GetClientRect(m_hWnd, rect) || rect.IsRectEmpty()) return;
    ClearCells();
    int width = (std::max)(2, (std::min)(rect.Width() / 13, rect.Height() / 2) & ~1);
    int half = width / 2, delta = static_cast<int>(width * 0.4330127018922193);
    CPoint center = rect.CenterPoint();
    AddCell(CPoint(center.x - 11 * half, center.y), 2 * width, RGB(255, 255, 255));
    for (int i = 1; i < 16; ++i) {
        const int gray = i == 4 ? 192 : 255 - 15 * i;
        AddCell(CPoint(center.x + (i - 8) * half, center.y + (i % 2 ? -delta : delta)),
                width, RGB(gray, gray, gray));
    }
    AddCell(CPoint(center.x + 11 * half - 1, center.y), 2 * width, 0);
}

void CMFCColorPickerCtrl::DrawHex(CDC* dc) {
    if (!dc || !dc->GetSafeHdc()) return;
    if (m_arCells.IsEmpty()) {
        if (m_nType == HEX_GREYSCALE) CreateHexGreyScaleBar();
        else CreateHexagon();
    }
    HDC hdc = dc->GetSafeHdc();
    int saved = ::SaveDC(hdc);
    ::SelectObject(hdc, ::GetStockObject(DC_BRUSH));
    ::SelectObject(hdc, ::GetStockObject(DC_PEN));
    ::SetDCPenColor(hdc, ::GetSysColor(COLOR_BTNFACE));
    ColorCell* selected = nullptr;
    for (INT_PTR i = 0; i < m_arCells.GetCount(); ++i) {
        auto* cell = static_cast<ColorCell*>(m_arCells[i]);
        ::SetDCBrushColor(hdc, cell->color);
        ::Polygon(hdc, cell->pts, 6);
        if (cell->color == m_nColor) selected = cell;
    }
    if (selected) {
        ::SelectObject(hdc, ::GetStockObject(NULL_BRUSH));
        ::SelectObject(hdc, ::GetStockObject(BLACK_PEN));
        ::Polygon(hdc, selected->pts, 6);
        if (m_hWnd && ::GetFocus() == m_hWnd) {
            const int r = selected->size / 2 + 1;
            RECT focus = {selected->cx - r, selected->cy - r, selected->cx + r, selected->cy + r};
            ::DrawFocusRect(hdc, &focus);
        }
    }
    ::RestoreDC(hdc, saved);
}

void CMFCColorPickerCtrl::DrawPicker(CDC* dc) {
    CRect rect;
    if (!dc || !m_hWnd || !::GetClientRect(m_hWnd, rect) || rect.IsRectEmpty()) return;
    HDC hdc = dc->GetSafeHdc();
    if (!m_bitmap.GetSafeHandle()) {
        BITMAPINFO info{};
        auto& header = info.bmiHeader;
        header.biSize = sizeof(header);
        header.biWidth = rect.Width();
        header.biHeight = -rect.Height();
        header.biBitCount = 32;
        header.biPlanes = 1;
        void* data = nullptr;
        HBITMAP image = ::CreateDIBSection(hdc, &info, DIB_RGB_COLORS, &data, nullptr, 0);
        if (!image) return;
        DWORD* pixel = static_cast<DWORD*>(data);
        for (int y = 0; y < rect.Height(); ++y) {
            double saturation = 1.0 - static_cast<double>(y) / rect.Height();
            for (int x = 0; x < rect.Width(); ++x) {
                double hue = static_cast<double>(x) / rect.Width();
                auto color = HlsToRgb_Cmfccolorpickerctrl(hue, 0.5, saturation);
                *pixel++ = RGB(GetBValue(color), GetGValue(color), GetRValue(color));
            }
        }
        m_bitmap.Attach(image);
    }
    if (HDC memory = ::CreateCompatibleDC(hdc)) {
        auto previous = ::SelectObject(memory, m_bitmap.GetSafeHandle());
        ::BitBlt(hdc, 0, 0, rect.Width(), rect.Height(), memory, 0, 0, SRCCOPY);
        ::SelectObject(memory, previous);
        ::DeleteDC(memory);
    }
    DrawCursor(dc, CRect(GetLumBarRect(this)));
}

void CMFCColorPickerCtrl::DrawLuminanceBar(CDC* dc) {
    CRect rect;
    if (!dc || !m_hWnd || !::GetClientRect(m_hWnd, rect) || rect.IsRectEmpty()) return;
    HDC hdc = dc->GetSafeHdc();
    rect.DeflateRect(0, 5);
    rect.right = (std::min)(rect.right, rect.left + m_nLumBarWidth);
    const int saved = ::SaveDC(hdc);
    ::SelectObject(hdc, ::GetStockObject(DC_PEN));
    for (int y = rect.top; y < rect.bottom; ++y) {
        double light = static_cast<double>(rect.bottom - y) / rect.Height();
        ::SetDCPenColor(hdc, HlsToRgb_Cmfccolorpickerctrl(m_dH, light, m_dS));
        ::MoveToEx(hdc, rect.left, y, nullptr);
        ::LineTo(hdc, rect.right, y);
    }
    ::RestoreDC(hdc, saved);
    DrawCursor(dc, CRect(GetLumBarRect(this)));
}

void CMFCColorPickerCtrl::DrawCursor(CDC* dc, const CRect& rect) {
    if (!dc || rect.IsRectEmpty()) return;
    HDC hdc = dc->GetSafeHdc();
    auto center = rect.CenterPoint();
    int saved = ::SaveDC(hdc);
    if (m_nType == LUMINANCE) {
        POINT arrow[] = {{rect.left, center.y}, {rect.right - 1, rect.top}, {rect.right - 1, rect.bottom - 1}};
        ::SelectObject(hdc, ::GetStockObject(BLACK_BRUSH));
        ::Polygon(hdc, arrow, 3);
    } else {
        ::SelectObject(hdc, ::GetStockObject(BLACK_PEN));
        ::SetROP2(hdc, R2_NOT);
        constexpr int gap = 3;
        ::MoveToEx(hdc, rect.left, center.y, nullptr);
        ::LineTo(hdc, center.x - gap, center.y);
        ::MoveToEx(hdc, center.x + gap, center.y, nullptr);
        ::LineTo(hdc, rect.right, center.y);
        ::MoveToEx(hdc, center.x, rect.top, nullptr);
        ::LineTo(hdc, center.x, center.y - gap);
        ::MoveToEx(hdc, center.x, center.y + gap, nullptr);
        ::LineTo(hdc, center.x, rect.bottom);
    }
    ::RestoreDC(hdc, saved);
}

void CMFCColorPickerCtrl::DrawItem(DRAWITEMSTRUCT* item) {
    if (!item || !item->hDC) return;
    HDC hdc = item->hDC;
    auto* dc = impl__FromHandle_CDC__SAPEAV1_PEAUHDC_____Z(hdc);
    if (!dc) return;
    const int saved = ::SaveDC(hdc);
    if (m_pPalette && m_pPalette->GetSafeHandle()) {
        ::SelectPalette(hdc, static_cast<HPALETTE>(m_pPalette->GetSafeHandle()), FALSE);
        ::RealizePalette(hdc);
    }
    ::FillRect(hdc, &item->rcItem, ::GetSysColorBrush(COLOR_BTNFACE));
    switch (m_nType) {
    case CURRENT: {
        CRect current(item->rcItem), original(item->rcItem);
        current.bottom = original.top = current.CenterPoint().y;
        auto brush = static_cast<HBRUSH>(::GetStockObject(DC_BRUSH));
        ::SetDCBrushColor(hdc, m_nColor);
        ::FillRect(hdc, current, brush);
        ::SetDCBrushColor(hdc, m_nOriginalColor);
        ::FillRect(hdc, original, brush);
        break;
    }
    case LUMINANCE: DrawLuminanceBar(dc); break;
    case PICKER: DrawPicker(dc); break;
    case HEX:
    case HEX_GREYSCALE: DrawHex(dc); break;
    }
    ::RestoreDC(hdc, saved);
}
