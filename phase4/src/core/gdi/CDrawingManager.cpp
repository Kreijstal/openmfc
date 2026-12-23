// CDrawingManager: colour conversions and software drawing through 32-bit bitmaps.

#include "detail/CMFCDynamicLayoutSupport.h"
#include "detail/ManualSmallStubImplementationsSupport.h"
#include "detail/ClassTables.h"

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <cstring>

// Symbol: ?HuetoRGB@CDrawingManager@@SANNNN@Z
extern "C" MS_ABI double impl__HuetoRGB_CDrawingManager__SANNNN_Z(double m1, double m2, double h)
{
    return DM_HuetoRGB(m1, m2, h);
}
// The hue is in degrees and may be up to one turn out of range.
// Symbol: ?HueToRGB@CDrawingManager@@SAEMMM@Z
extern "C" MS_ABI BYTE impl__HueToRGB_CDrawingManager__SAEMMM_Z(float m1, float m2, float h)
{
    if (h > 360.0f) h -= 360.0f;
    else if (h < 0.0f) h += 360.0f;

    float v;
    if (h < 60.0f)       v = m1 + (m2 - m1) * h / 60.0f;
    else if (h < 180.0f) v = m2;
    else if (h < 240.0f) v = m1 + (m2 - m1) * (240.0f - h) / 60.0f;
    else                 v = m1;

    return (BYTE)(v * 255.0f);
}
// Scales every channel; values above 255 are cut off.
// Symbol: ?PixelAlpha@CDrawingManager@@SAKKH@Z
extern "C" MS_ABI COLORREF impl__PixelAlpha_CDrawingManager__SAKKH_Z(COLORREF srcPixel, int nPercent)
{
    int r = GetRValue(srcPixel) * nPercent / 100;
    int g = GetGValue(srcPixel) * nPercent / 100;
    int b = GetBValue(srcPixel) * nPercent / 100;
    if (r > 255) r = 255;
    if (g > 255) g = 255;
    if (b > 255) b = 255;
    return RGB(r, g, b);
}
// nPercent is the share of srcColor. Shares outside 0..100 are not limited.
// Symbol: ?PixelAlpha@CDrawingManager@@SAKKKH@Z
extern "C" MS_ABI COLORREF impl__PixelAlpha_CDrawingManager__SAKKKH_Z(COLORREF srcColor, COLORREF dstColor, int nPercent)
{
    const auto mix = [nPercent](int source, int other) {
        return static_cast<BYTE>((source * nPercent + other * (100 - nPercent)) / 100);
    };
    return RGB(mix(GetRValue(srcColor), GetRValue(dstColor)), mix(GetGValue(srcColor), GetGValue(dstColor)),
        mix(GetBValue(srcColor), GetBValue(dstColor)));
}
// Hue, saturation and luminance are all in [0,1]; greys have hue and saturation 0.
// Symbol: ?RGBtoHSL@CDrawingManager@@SAXKPEAN00@Z
extern "C" MS_ABI void impl__RGBtoHSL_CDrawingManager__SAXKPEAN00_Z(COLORREF rgb, double* pH, double* pS, double* pL)
{
    const double red = GetRValue(rgb) / 255.0;
    const double green = GetGValue(rgb) / 255.0;
    const double blue = GetBValue(rgb) / 255.0;
    const double high = red > green ? (red > blue ? red : blue) : (green > blue ? green : blue);
    const double low = red < green ? (red < blue ? red : blue) : (green < blue ? green : blue);
    const double range = high - low;
    const double luminance = (high + low) / 2.0;
    double hue = 0.0, saturation = 0.0;
    if (range != 0.0)
    {
        saturation = luminance <= 0.5 ? range / (high + low) : range / (2.0 - high - low);
        if (high == red)        hue = (green - blue) / range;
        else if (high == green) hue = 2.0 + (blue - red) / range;
        else                    hue = 4.0 + (red - green) / range;
        hue /= 6.0;
        if (hue < 0.0) hue += 1.0;
    }
    if (pH) *pH = hue;
    if (pS) *pS = saturation;
    if (pL) *pL = luminance;
}

extern "C" void MS_ABI impl__AfxThrowInvalidArgException__YAXXZ();
extern "C" unsigned char impl__afxGlobalData__3UAFX_GLOBAL_DATA__A[720];
extern "C" std::int32_t impl__m_bIsDrawOnGlass_CMFCToolBarImages__2HA;
extern "C" void MS_ABI impl__FillDitheredRect_CMFCToolBarImages__SAXPEAVCDC__AEBVCRect___Z(CDC* pDC, const CRect* pRect);
extern "C" HBITMAP MS_ABI impl__CreateBitmap_32_CDrawingManager__SAPEAUHBITMAP____AEBVCSize__PEAPEAX_Z(const CSize* pSize, void** pBits);
extern "C" unsigned long MS_ABI impl__HLStoRGB_ONE_CDrawingManager__SAKNNN_Z(double H, double L, double S);
extern "C" unsigned long MS_ABI impl__PixelAlpha_CDrawingManager__SAKKNNN_Z(unsigned long srcPixel, double dR, double dG, double dB);
extern "C" void MS_ABI impl__RGBtoHSV_CDrawingManager__SAXKPEAN00_Z(unsigned long rgb, double* pH, double* pS, double* pV);
extern "C" unsigned long MS_ABI impl__HSVtoRGB_CDrawingManager__SAKNNN_Z(double H, double S, double V);
extern "C" void MS_ABI impl__DrawAlpha_CDrawingManager__QEAAXPEAVCDC__AEBVCRect__01_Z(void* pThis, CDC* pDstDC, const CRect* pRectDst, CDC* pSrcDC, const CRect* pRectSrc);
extern "C" void MS_ABI impl__FillGradient_CDrawingManager__QEAAXVCRect__KKHHH_Z(void* pThis, CRect* pRect, unsigned long colorStart, unsigned long colorFinish, int bHorz, int nStartFlatPercentage, int nEndFlatPercentage);

namespace {

constexpr COLORREF kNoColor = static_cast<COLORREF>(-1);
constexpr double kPi = 3.14159265358979323846;
constexpr DWORD kOpaque = 0xff000000u;
constexpr int kGradientSteps = 64;

struct DrawingManager {
    const void* table;
    CDC* dc;
};
static_assert(sizeof(DrawingManager) == 16, "CDrawingManager layout");

CDC* TargetDC(void* self) { return static_cast<DrawingManager*>(self)->dc; }
HDC TargetHandle(void* self) { return TargetDC(self)->m_hDC; }

struct GlobalData {
    unsigned char before[48];
    COLORREF buttonHighlight;
    unsigned char between[596];
    int bitsPerPixel;
};
static_assert(offsetof(GlobalData, bitsPerPixel) == 648, "AFX_GLOBAL_DATA layout");

const GlobalData& Global() { return *reinterpret_cast<const GlobalData*>(impl__afxGlobalData__3UAFX_GLOBAL_DATA__A); }

// A COLORREF and a pixel of a 32-bit bitmap have red and blue exchanged.
DWORD SwapRedBlue(DWORD color) {
    return (color & 0x0000ff00u) | ((color >> 16) & 0xffu) | ((color & 0xffu) << 16);
}

COLORREF ColorOf(int red, int green, int blue) {
    return RGB(static_cast<BYTE>(red), static_cast<BYTE>(green), static_cast<BYTE>(blue));
}

CRect Normalized(const CRect& rect) {
    return CRect(std::min(rect.left, rect.right), std::min(rect.top, rect.bottom),
        std::max(rect.left, rect.right), std::max(rect.top, rect.bottom));
}

bool IsEmpty(const CRect& rect) { return rect.right <= rect.left || rect.bottom <= rect.top; }

// A 32-bit bitmap selected into a memory device context. At() counts rows from the top.
class Canvas {
public:
    Canvas(int width, int height) : width_(width), height_(height) {
        const CSize size(width, height);
        void* bits = nullptr;
        bitmap_ = impl__CreateBitmap_32_CDrawingManager__SAPEAUHBITMAP____AEBVCSize__PEAPEAX_Z(&size, &bits);
        if (!bitmap_) return;
        dc_ = ::CreateCompatibleDC(nullptr);
        if (dc_) old_ = ::SelectObject(dc_, bitmap_);
        if (old_) pixels_ = static_cast<DWORD*>(bits);
    }
    ~Canvas() {
        if (old_) ::SelectObject(dc_, old_);
        if (dc_) ::DeleteDC(dc_);
        if (bitmap_) ::DeleteObject(bitmap_);
    }
    Canvas(const Canvas&) = delete;
    Canvas& operator=(const Canvas&) = delete;

    explicit operator bool() const { return pixels_ != nullptr; }
    HDC Handle() const { return dc_; }
    int Width() const { return width_; }
    int Height() const { return height_; }
    int Count() const { return width_ * height_; }
    DWORD* Pixels() const { return pixels_; }
    bool Contains(int x, int y) const { return x >= 0 && y >= 0 && x < width_ && y < height_; }
    DWORD& At(int x, int y) const { return pixels_[(height_ - 1 - y) * width_ + x]; }
    void Set(int x, int y, DWORD pixel) const {
        if (Contains(x, y)) At(x, y) = pixel;
    }

    void CopyFrom(HDC source, int left, int top) const {
        ::BitBlt(dc_, 0, 0, width_, height_, source, left, top, SRCCOPY);
        ::GdiFlush();
    }
    void CopyTo(HDC target, int left, int top) const {
        ::BitBlt(target, left, top, width_, height_, dc_, 0, 0, SRCCOPY);
    }
    void BlendInto(void* self, int left, int top) const {
        CDC source;
        source.m_hDC = dc_;
        const CRect from(0, 0, width_, height_);
        const CRect to(left, top, left + width_, top + height_);
        impl__DrawAlpha_CDrawingManager__QEAAXPEAVCDC__AEBVCRect__01_Z(self, TargetDC(self), &to, &source, &from);
        source.m_hDC = nullptr;
    }

private:
    int width_, height_;
    HBITMAP bitmap_ = nullptr;
    HDC dc_ = nullptr;
    HGDIOBJ old_ = nullptr;
    DWORD* pixels_ = nullptr;
};

void FillSolid(HDC dc, const CRect& rect, COLORREF color) {
    const HBRUSH brush = ::CreateSolidBrush(color);
    const RECT area = {rect.left, rect.top, rect.right, rect.bottom};
    ::FillRect(dc, &area, brush);
    ::DeleteObject(brush);
}

} // namespace

// Symbol: ??0CDrawingManager@@QEAA@AEAVCDC@@@Z
extern "C" void* MS_ABI impl___0CDrawingManager__QEAA_AEAVCDC___Z(void* pThis, void* pDC)
{
    const openmfc::detail::tables::InstallOnReturn table(pThis, openmfc::detail::tables::of::CDrawingManager);
    static_cast<DrawingManager*>(pThis)->dc = static_cast<CDC*>(pDC);
    return pThis;
}
// Symbol: ??1CDrawingManager@@UEAA@XZ
extern "C" void MS_ABI impl___1CDrawingManager__UEAA_XZ(void*)
{
}

//-----------------------------------------------------------------------------
// Colour-space statics
//-----------------------------------------------------------------------------

// Hue, luminance and saturation are all in [0,1].
// Symbol: ?HLStoRGB_ONE@CDrawingManager@@SAKNNN@Z
extern "C" unsigned long MS_ABI impl__HLStoRGB_ONE_CDrawingManager__SAKNNN_Z(double H, double L, double S)
{
    if (S == 0.0) return ColorOf(static_cast<int>(L * 255), static_cast<int>(L * 255), static_cast<int>(L * 255));
    const double high = L <= 0.5 ? L * (1.0 + S) : L == 1.0 ? 1.0 : L + S - L * S;
    const double low = 2.0 * L - high;
    return ColorOf(static_cast<int>(DM_HuetoRGB(low, high, H + 1.0 / 3.0) * 255),
        static_cast<int>(DM_HuetoRGB(low, high, H) * 255),
        static_cast<int>(DM_HuetoRGB(low, high, H - 1.0 / 3.0) * 255));
}

// The hue is in degrees and the arithmetic in single precision.
// Symbol: ?HLStoRGB_TWO@CDrawingManager@@SAKNNN@Z
extern "C" unsigned long MS_ABI impl__HLStoRGB_TWO_CDrawingManager__SAKNNN_Z(double H, double L, double S)
{
    if (S == 0.0) return ColorOf(static_cast<int>(L * 255), static_cast<int>(L * 255), static_cast<int>(L * 255));
    const float high = static_cast<float>(L <= 0.5 ? L * (1.0 + S) : L + S - L * S);
    const float low = static_cast<float>(2.0 * L - high);
    const float hue = static_cast<float>(H);
    return RGB(impl__HueToRGB_CDrawingManager__SAEMMM_Z(low, high, hue + 120.0f),
        impl__HueToRGB_CDrawingManager__SAEMMM_Z(low, high, hue),
        impl__HueToRGB_CDrawingManager__SAEMMM_Z(low, high, hue - 120.0f));
}

// The hue is in degrees; a hue of 360 or more is handled like the last sixth of the circle.
// Symbol: ?HSVtoRGB@CDrawingManager@@SAKNNN@Z
extern "C" unsigned long MS_ABI impl__HSVtoRGB_CDrawingManager__SAKNNN_Z(double H, double S, double V)
{
    double red = V, green = V, blue = V;
    if (S != 0.0) {
        const double sector = std::floor(H / 60.0);
        const double part = H / 60.0 - sector;
        const double none = V * (1.0 - S);
        const double falling = V * (1.0 - S * part);
        const double rising = V * (1.0 - S * (1.0 - part));
        switch (static_cast<int>(sector)) {
        case 0: green = rising; blue = none; break;
        case 1: red = falling; blue = none; break;
        case 2: red = none; blue = rising; break;
        case 3: red = none; green = falling; break;
        case 4: red = rising; green = none; break;
        default: green = none; blue = falling; break;
        }
    }
    return ColorOf(static_cast<int>(red * 255 + 0.5), static_cast<int>(green * 255 + 0.5), static_cast<int>(blue * 255 + 0.5));
}

// Black has no hue (-1); other greys report 60 degrees.
// Symbol: ?RGBtoHSV@CDrawingManager@@SAXKPEAN00@Z
extern "C" void MS_ABI impl__RGBtoHSV_CDrawingManager__SAXKPEAN00_Z(unsigned long rgb, double* pH, double* pS, double* pV)
{
    const double red = GetRValue(rgb) / 255.0;
    const double green = GetGValue(rgb) / 255.0;
    const double blue = GetBValue(rgb) / 255.0;
    const double high = std::max(red, std::max(green, blue));
    const double range = high - std::min(red, std::min(green, blue));
    double hue = 60.0;
    if (high == 0.0) {
        hue = -1.0;
    } else if (range != 0.0) {
        if (high == red) hue = 60.0 * ((green - blue) / range);
        else if (high == green) hue = 60.0 * (2.0 + (blue - red) / range);
        else hue = 60.0 * (4.0 + (red - green) / range);
        if (hue < 0.0) hue += 360.0;
    }
    *pH = hue;
    *pS = high == 0.0 ? 0.0 : range / high;
    *pV = high;
}

// Symbol: ?PixelAlpha@CDrawingManager@@SAKKNNN@Z
extern "C" unsigned long MS_ABI impl__PixelAlpha_CDrawingManager__SAKKNNN_Z(unsigned long srcPixel, double dR, double dG, double dB)
{
    const auto scale = [](int channel, double factor) {
        // Lightening turns a missing channel into the excess over 100 percent.
        const double value = channel == 0 && factor > 1.0 ? 255 * (factor - 1.0) : channel * factor;
        return std::min(255, static_cast<int>(value + 0.5));
    };
    return ColorOf(scale(GetRValue(srcPixel), dR), scale(GetGValue(srcPixel), dG), scale(GetBValue(srcPixel), dB));
}

// The hue comes from the weighted mix of both colours, the brightness from the second one.
// Symbol: ?SmartMixColors@CDrawingManager@@SAKKKNHH@Z
extern "C" unsigned long MS_ABI impl__SmartMixColors_CDrawingManager__SAKKKNHH_Z(unsigned long color1, unsigned long color2, double dblLumRatio, int k1, int k2)
{
    if (k1 < 0 || k2 < 0) impl__AfxThrowInvalidArgException__YAXXZ();
    const int total = k1 + k2;
    if (total == 0) return 0;
    const COLORREF mix = ColorOf((GetRValue(color1) * k1 + GetRValue(color2) * k2) / total,
        (GetGValue(color1) * k1 + GetGValue(color2) * k2) / total,
        (GetBValue(color1) * k1 + GetBValue(color2) * k2) / total);
    double hue, mixSaturation, mixValue, hue2, saturation, value;
    impl__RGBtoHSV_CDrawingManager__SAXKPEAN00_Z(mix, &hue, &mixSaturation, &mixValue);
    impl__RGBtoHSV_CDrawingManager__SAXKPEAN00_Z(color2, &hue2, &saturation, &value);
    COLORREF result = impl__HSVtoRGB_CDrawingManager__SAKNNN_Z(hue, (mixSaturation * k1 + saturation * k2) / total, value);
    if (dblLumRatio != 1.0) {
        double luminance;
        impl__RGBtoHSL_CDrawingManager__SAXKPEAN00_Z(result, &hue, &saturation, &luminance);
        result = impl__HLStoRGB_ONE_CDrawingManager__SAKNNN_Z(hue, std::min(1.0, luminance * dblLumRatio), saturation);
    }
    return result;
}

// Rows count from 1 at the top. The caller vouches for the position.
// Symbol: ?SetPixel@CDrawingManager@@SAXPEAKHHHHK@Z
extern "C" void MS_ABI impl__SetPixel_CDrawingManager__SAXPEAKHHHHK_Z(unsigned long* pBits, int cx, int cy, int x, int y, unsigned long color)
{
    pBits[(cy - y) * cx + x] = SwapRedBlue(color & 0xffffffu);
}

//-----------------------------------------------------------------------------
// DIB helpers
//-----------------------------------------------------------------------------

// Symbol: ?CreateBitmap_32@CDrawingManager@@SAPEAUHBITMAP__@@AEBVCSize@@PEAPEAX@Z
extern "C" HBITMAP MS_ABI impl__CreateBitmap_32_CDrawingManager__SAPEAUHBITMAP____AEBVCSize__PEAPEAX_Z(const CSize* pSize, void** pBits)
{
    BITMAPINFO info = {};
    info.bmiHeader.biSize = sizeof info.bmiHeader;
    info.bmiHeader.biWidth = pSize->cx;
    info.bmiHeader.biHeight = pSize->cy;
    info.bmiHeader.biPlanes = 1;
    info.bmiHeader.biBitCount = 32;
    info.bmiHeader.biCompression = BI_RGB;
    void* bits = nullptr;
    const HBITMAP bitmap = ::CreateDIBSection(nullptr, &info, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (pBits) *pBits = bitmap ? bits : nullptr;
    return bitmap;
}

// Accepts DIB sections only. 32-bit pixels are copied as they are, others become opaque
// except for the transparent colour.
// Symbol: ?CreateBitmap_32@CDrawingManager@@SAPEAUHBITMAP__@@PEAU2@K@Z
extern "C" HBITMAP MS_ABI impl__CreateBitmap_32_CDrawingManager__SAPEAUHBITMAP____PEAU2_K_Z(HBITMAP hBitmap, unsigned long clrTransparent)
{
    BITMAP source = {};
    if (!hBitmap || !::GetObjectW(hBitmap, sizeof source, &source) || !source.bmBits) return nullptr;
    const CSize size(source.bmWidth, std::abs(source.bmHeight));
    void* bits = nullptr;
    const HBITMAP result = impl__CreateBitmap_32_CDrawingManager__SAPEAUHBITMAP____AEBVCSize__PEAPEAX_Z(&size, &bits);
    if (!result) return nullptr;

    const std::size_t count = static_cast<std::size_t>(size.cx) * size.cy;
    ::GdiFlush();
    if (source.bmBitsPixel == 32) {
        std::memcpy(bits, source.bmBits, count * sizeof(DWORD));
        return result;
    }

    const HDC from = ::CreateCompatibleDC(nullptr);
    const HDC to = ::CreateCompatibleDC(nullptr);
    // A bitmap that is selected into another device context cannot be read; the result stays empty.
    const HGDIOBJ oldFrom = from ? ::SelectObject(from, hBitmap) : nullptr;
    const HGDIOBJ oldTo = to ? ::SelectObject(to, result) : nullptr;
    if (oldFrom && oldTo) {
        ::BitBlt(to, 0, 0, size.cx, size.cy, from, 0, 0, SRCCOPY);
        ::GdiFlush();
        const DWORD transparent = SwapRedBlue(clrTransparent & 0xffffffu);
        DWORD* pixels = static_cast<DWORD*>(bits);
        for (std::size_t i = 0; i < count; ++i) {
            const DWORD color = pixels[i] & 0xffffffu;
            pixels[i] = clrTransparent != kNoColor && color == transparent ? 0 : color | kOpaque;
        }
    }
    if (oldTo) ::SelectObject(to, oldTo);
    if (oldFrom) ::SelectObject(from, oldFrom);
    if (to) ::DeleteDC(to);
    if (from) ::DeleteDC(from);
    return result;
}

// A round spot whose opacity falls from the maximum in the middle to the minimum
// along a bell curve. The colour is stored at a quarter of its strength.
// Symbol: ?PrepareShadowMask@CDrawingManager@@SAPEAUHBITMAP__@@HKHH@Z
extern "C" HBITMAP MS_ABI impl__PrepareShadowMask_CDrawingManager__SAPEAUHBITMAP____HKHH_Z(int nDepth, unsigned long clrBase, int iMinBrightness, int iMaxBrightness)
{
    if (nDepth == 0) return nullptr;
    const int middle = std::max(nDepth, 3);
    const int side = 2 * middle + 1;
    const CSize size(side, side);
    void* bits = nullptr;
    const HBITMAP bitmap = impl__CreateBitmap_32_CDrawingManager__SAPEAUHBITMAP____AEBVCSize__PEAPEAX_Z(&size, &bits);
    if (!bitmap) return nullptr;

    const double low = std::min(iMinBrightness, iMaxBrightness);
    const double range = iMaxBrightness - low;
    const double radiusSquared = side * side / 4.0;
    DWORD* pixel = static_cast<DWORD*>(bits);
    for (int y = -middle; y <= middle; ++y) {
        for (int x = -middle; x <= middle; ++x, ++pixel) {
            const double distanceSquared = x * x + y * y;
            if (distanceSquared > radiusSquared) continue;
            const double level = (low + range * std::exp(-2.0 * distanceSquared / radiusSquared)) / 100.0;
            const auto channel = [level](int value) { return static_cast<BYTE>(static_cast<int>(value * level)); };
            *pixel = static_cast<DWORD>(channel(255)) << 24 | static_cast<DWORD>(channel(GetRValue(clrBase) / 4)) << 16 |
                static_cast<DWORD>(channel(GetGValue(clrBase) / 4)) << 8 | channel(GetBValue(clrBase) / 4);
        }
    }
    return bitmap;
}

//-----------------------------------------------------------------------------
// Blitting members
//-----------------------------------------------------------------------------

// Symbol: ?DrawAlpha@CDrawingManager@@QEAAXPEAVCDC@@AEBVCRect@@01@Z
extern "C" void MS_ABI impl__DrawAlpha_CDrawingManager__QEAAXPEAVCDC__AEBVCRect__01_Z(void*, CDC* pDstDC, const CRect* pRectDst, CDC* pSrcDC, const CRect* pRectSrc)
{
    if (!pDstDC || !pSrcDC) return;
    const BLENDFUNCTION blend = {AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
    ::GdiAlphaBlend(pDstDC->m_hDC, pRectDst->left, pRectDst->top, pRectDst->right - pRectDst->left, pRectDst->bottom - pRectDst->top,
        pSrcDC->m_hDC, pRectSrc->left, pRectSrc->top, pRectSrc->right - pRectSrc->left, pRectSrc->bottom - pRectSrc->top, blend);
}

// Adds opacity to the pixels of a 32-bit target and leaves their colour alone.
// Symbol: ?FillAlpha@CDrawingManager@@QEAAXAEBVCRect@@E@Z
extern "C" void MS_ABI impl__FillAlpha_CDrawingManager__QEAAXAEBVCRect__E_Z(void* pThis, const CRect* pRect, unsigned char bValue)
{
    if (IsEmpty(*pRect)) return;
    const Canvas canvas(pRect->right - pRect->left, pRect->bottom - pRect->top);
    if (!canvas) return;
    std::fill_n(canvas.Pixels(), canvas.Count(), static_cast<DWORD>(bValue) << 24);
    ::BitBlt(TargetHandle(pThis), pRect->left, pRect->top, canvas.Width(), canvas.Height(), canvas.Handle(), 0, 0, SRCPAINT);
}

// Symbol: ?DrawRotated@CDrawingManager@@QEAAXVCRect@@AEAVCDC@@H@Z
extern "C" void MS_ABI impl__DrawRotated_CDrawingManager__QEAAXVCRect__AEAVCDC__H_Z(void* pThis, CRect* pRect, CDC* pSrcDC, int bClockWise)
{
    const CRect rect = *pRect;
    if (IsEmpty(rect)) return;
    // One more row and column than the rectangle has.
    const int width = rect.right - rect.left + 1, height = rect.bottom - rect.top + 1;
    const Canvas source(height, width), rotated(width, height);
    if (!source || !rotated) return;
    source.CopyFrom(pSrcDC->m_hDC, 0, bClockWise ? -1 : 0);
    for (int y = 0; y < height; ++y)
        for (int x = 0; x < width; ++x) rotated.At(x, y) = source.At(y, bClockWise ? width - 1 - x : x) & 0xffffffu;
    rotated.CopyTo(TargetHandle(pThis), rect.left, rect.top);
}

// Symbol: ?Fill4ColorsGradient@CDrawingManager@@QEAAXVCRect@@KKKKHH@Z
extern "C" void MS_ABI impl__Fill4ColorsGradient_CDrawingManager__QEAAXVCRect__KKKKHH_Z(void* pThis, CRect* pRect, unsigned long c1, unsigned long c2, unsigned long c3, unsigned long c4, int bHorz, int nPercentage)
{
    CRect first = *pRect, second = *pRect;
    if (bHorz)
        first.bottom = second.top = pRect->top + (pRect->bottom - pRect->top) * nPercentage / 100;
    else
        first.right = second.left = pRect->left + (pRect->right - pRect->left) * nPercentage / 100;
    impl__FillGradient_CDrawingManager__QEAAXVCRect__KKHHH_Z(pThis, &first, c1, c2, bHorz, 0, 0);
    impl__FillGradient_CDrawingManager__QEAAXVCRect__KKHHH_Z(pThis, &second, c3, c4, bHorz, 0, 0);
}

namespace {

COLORREF GradientColor(COLORREF start, COLORREF finish, int step) {
    const auto channel = [step](int from, int to) { return (from * (kGradientSteps - step) + to * step) / kGradientSteps; };
    return ColorOf(channel(GetRValue(start), GetRValue(finish)), channel(GetGValue(start), GetGValue(finish)),
        channel(GetBValue(start), GetBValue(finish)));
}

// Splits the rectangle of a straight gradient into bands of one colour. A vertical
// gradient (bHorz) runs from the finish colour at the top to the start colour at the bottom.
template<class Fill>
void ForEachGradientBand(CRect rect, COLORREF start, COLORREF finish, bool vertical, int startFlat, int endFlat, Fill fill) {
    int& low = vertical ? rect.top : rect.left;
    int& high = vertical ? rect.bottom : rect.right;
    if (startFlat > 0) {
        CRect flat = rect;
        const int size = (high - low) * startFlat / 100;
        (vertical ? flat.bottom : flat.right) = low + size;
        fill(flat, vertical ? finish : start);
        low += size;
    }
    if (endFlat > 0) {
        CRect flat = rect;
        const int size = (high - low) * endFlat / 100;
        (vertical ? flat.top : flat.left) = high - size;
        fill(flat, vertical ? start : finish);
        high -= size;
    }
    if (startFlat + endFlat > 100) return;
    const int extent = high - low;
    for (int step = 0; step < kGradientSteps; ++step) {
        const int begin = static_cast<int>(static_cast<long long>(step) * extent / kGradientSteps);
        const int end = static_cast<int>(static_cast<long long>(step + 1) * extent / kGradientSteps);
        if (end <= begin) continue;
        CRect band = rect;
        if (vertical) {
            band.top = rect.bottom - end;
            band.bottom = rect.bottom - begin;
        } else {
            band.left = rect.left + begin;
            band.right = rect.left + end;
        }
        fill(band, GradientColor(start, finish, step));
    }
}

} // namespace

// Symbol: ?FillGradient@CDrawingManager@@QEAAXVCRect@@KKHHH@Z
extern "C" void MS_ABI impl__FillGradient_CDrawingManager__QEAAXVCRect__KKHHH_Z(void* pThis, CRect* pRect, unsigned long colorStart, unsigned long colorFinish, int bHorz, int nStartFlatPercentage, int nEndFlatPercentage)
{
    const HDC target = TargetHandle(pThis);
    if (!impl__m_bIsDrawOnGlass_CMFCToolBarImages__2HA) {
        ForEachGradientBand(*pRect, colorStart, colorFinish, bHorz != 0, nStartFlatPercentage, nEndFlatPercentage,
            [target](const CRect& band, COLORREF color) { FillSolid(target, band, color); });
        return;
    }

    // Glass needs opaque pixels, which GDI brushes do not write.
    const CRect rect = Normalized(*pRect);
    if (IsEmpty(rect)) return;
    const Canvas canvas(rect.right - rect.left, rect.bottom - rect.top);
    if (!canvas) return;
    std::fill_n(canvas.Pixels(), canvas.Count(), kOpaque);
    ForEachGradientBand(CRect(0, 0, canvas.Width(), canvas.Height()), colorStart, colorFinish, bHorz != 0,
        nStartFlatPercentage, nEndFlatPercentage, [&canvas](const CRect& band, COLORREF color) {
            const DWORD pixel = SwapRedBlue(color) | kOpaque;
            for (int y = std::max(0, band.top); y < std::min(canvas.Height(), band.bottom); ++y)
                for (int x = std::max(0, band.left); x < std::min(canvas.Width(), band.right); ++x)
                    canvas.At(x, y) = pixel;
        });
    canvas.CopyTo(target, rect.left, rect.top);
}

// Symbol: ?FillGradient2@CDrawingManager@@QEAAXVCRect@@KKH@Z
extern "C" void MS_ABI impl__FillGradient2_CDrawingManager__QEAAXVCRect__KKH_Z(void* pThis, CRect* pRect, unsigned long colorStart, unsigned long colorFinish, int nAngle)
{
    const CRect rect = *pRect;
    if (IsEmpty(rect)) return;
    switch (nAngle) {
    case 0:
    case 360:
        return impl__FillGradient_CDrawingManager__QEAAXVCRect__KKHHH_Z(pThis, pRect, colorStart, colorFinish, FALSE, 0, 0);
    case 90:
        return impl__FillGradient_CDrawingManager__QEAAXVCRect__KKHHH_Z(pThis, pRect, colorStart, colorFinish, TRUE, 0, 0);
    case 180:
        return impl__FillGradient_CDrawingManager__QEAAXVCRect__KKHHH_Z(pThis, pRect, colorFinish, colorStart, FALSE, 0, 0);
    case 270:
        return impl__FillGradient_CDrawingManager__QEAAXVCRect__KKHHH_Z(pThis, pRect, colorFinish, colorStart, TRUE, 0, 0);
    }

    // Slanted bands. The angle changes the slant only; the colours always run from left to right.
    const int width = rect.right - rect.left, height = rect.bottom - rect.top;
    const Canvas canvas(width, height);
    if (!canvas) return;
    const int slant = static_cast<int>(height * std::cos((nAngle + 180) * kPi / 180.0));
    const int offset = std::abs(slant);
    const int topShift = std::min(0, -slant), bottomShift = std::min(0, slant);
    const HDC dc = canvas.Handle();
    const HGDIOBJ oldPen = ::SelectObject(dc, ::GetStockObject(NULL_PEN));
    for (int step = 0; step < kGradientSteps; ++step) {
        const int begin = step * (width + offset) / kGradientSteps;
        const int end = (step + 1) * (width + offset) / kGradientSteps;
        const POINT band[4] = {{begin + topShift, 0}, {end + topShift, 0}, {end + bottomShift, height}, {begin + bottomShift, height}};
        const HBRUSH brush = ::CreateSolidBrush(GradientColor(colorStart, colorFinish, step));
        const HGDIOBJ oldBrush = ::SelectObject(dc, brush);
        ::Polygon(dc, band, 4);
        ::SelectObject(dc, oldBrush);
        ::DeleteObject(brush);
    }
    ::SelectObject(dc, oldPen);
    canvas.CopyTo(TargetHandle(pThis), rect.left, rect.top);
}

// The two middle columns or rows of an even size stay in place.
// Symbol: ?MirrorRect@CDrawingManager@@QEAAXVCRect@@H@Z
extern "C" void MS_ABI impl__MirrorRect_CDrawingManager__QEAAXVCRect__H_Z(void* pThis, CRect* pRect, int bHorz)
{
    const CRect rect = *pRect;
    if (IsEmpty(rect)) return;
    CDC* dc = TargetDC(pThis);
    RECT clip = {};
    dc->GetClipBox(&clip);
    // Without all pixels at hand the hidden part cannot be mirrored into view.
    if (clip.left > rect.left || clip.top > rect.top || clip.right < rect.right || clip.bottom < rect.bottom) return;

    const Canvas canvas(rect.right - rect.left, rect.bottom - rect.top);
    if (!canvas) return;
    canvas.CopyFrom(dc->m_hDC, rect.left, rect.top);
    const int width = canvas.Width(), height = canvas.Height();
    if (bHorz) {
        for (int y = 0; y < height; ++y)
            for (int x = 0; x < (width - 1) / 2; ++x) std::swap(canvas.At(x, y), canvas.At(width - 1 - x, y));
    } else {
        for (int y = 0; y < (height - 1) / 2; ++y)
            for (int x = 0; x < width; ++x) std::swap(canvas.At(x, y), canvas.At(x, height - 1 - y));
    }
    canvas.CopyTo(dc->m_hDC, rect.left, rect.top);
}

namespace {

// Rewrites every pixel of the rectangle that is not transparent and makes it opaque.
template<class Transparent, class Change>
BOOL ChangePixels(void* self, const CRect& rect, Transparent transparent, Change change) {
    if (IsEmpty(rect)) return TRUE;
    if (Global().bitsPerPixel <= 8) {
        impl__FillDitheredRect_CMFCToolBarImages__SAXPEAVCDC__AEBVCRect___Z(TargetDC(self), &rect);
        return TRUE;
    }
    const Canvas canvas(rect.right - rect.left, rect.bottom - rect.top);
    if (!TargetHandle(self) || !canvas) return FALSE;
    canvas.CopyFrom(TargetHandle(self), rect.left, rect.top);
    DWORD* const pixels = canvas.Pixels();
    for (int i = 0, count = canvas.Count(); i < count; ++i)
        if (!transparent(pixels[i])) pixels[i] = SwapRedBlue(change(SwapRedBlue(pixels[i]))) | kOpaque;
    canvas.CopyTo(TargetHandle(self), rect.left, rect.top);
    return TRUE;
}

DWORD TransparentPixel(COLORREF color) { return color == kNoColor ? kNoColor : SwapRedBlue(color); }

COLORREF MapChannels(COLORREF color, COLORREF other, int (*combine)(int, int, int), int parameter) {
    return ColorOf(combine(GetRValue(color), GetRValue(other), parameter), combine(GetGValue(color), GetGValue(other), parameter),
        combine(GetBValue(color), GetBValue(other), parameter));
}

int Lighten(int channel, int highlight, int) { return (2 * channel + highlight) / 3; }
int Average(int channel, int other, int) { return channel + (other - channel) / 2; }
int BlendPercent(int channel, int other, int percent) {
    const int change = (other - channel) * percent;
    return std::min(255, channel + (change >= 0 ? change + 50 : change - 50) / 100);
}

} // namespace

// Symbol: ?GrayRect@CDrawingManager@@QEAAHVCRect@@HKK@Z
extern "C" int MS_ABI impl__GrayRect_CDrawingManager__QEAAHVCRect__HKK_Z(void* pThis, CRect* pRect, int nPercentage, unsigned long clrTransparent, unsigned long clrDisabledColor)
{
    const DWORD skipped = TransparentPixel(clrTransparent);
    const COLORREF disabled = clrDisabledColor == kNoColor ? Global().buttonHighlight : clrDisabledColor;
    const double factor = nPercentage * 0.01;
    return ChangePixels(pThis, *pRect, [=](DWORD pixel) { return pixel == skipped; }, [=](COLORREF color) {
        double hue, saturation, luminance;
        impl__RGBtoHSL_CDrawingManager__SAXKPEAN00_Z(color, &hue, &saturation, &luminance);
        const COLORREF gray = impl__HLStoRGB_ONE_CDrawingManager__SAKNNN_Z(hue, luminance, 0.0);
        return nPercentage == -1 ? MapChannels(gray, disabled, Average, 0)
            : static_cast<COLORREF>(impl__PixelAlpha_CDrawingManager__SAKKNNN_Z(gray, factor, factor, factor));
    });
}

// Symbol: ?HighlightRect@CDrawingManager@@QEAAHVCRect@@HKHK@Z
extern "C" int MS_ABI impl__HighlightRect_CDrawingManager__QEAAHVCRect__HKHK_Z(void* pThis, CRect* pRect, int nPercentage, unsigned long clrTransparent, int nTolerance, unsigned long clrBlend)
{
    if (nPercentage == 100) return TRUE;
    if (IsEmpty(*pRect)) return TRUE;
    if (nPercentage > 100 && clrBlend != kNoColor) return FALSE;

    const DWORD skipped = TransparentPixel(clrTransparent);
    const auto transparent = [=](DWORD pixel) {
        if (nTolerance <= 0) return pixel == skipped;
        const auto isNear = [=](int shift) {
            return std::abs(static_cast<int>(pixel >> shift & 0xff) - static_cast<int>(skipped >> shift & 0xff)) < nTolerance;
        };
        return isNear(0) && isNear(8) && isNear(16);
    };
    const COLORREF highlight = Global().buttonHighlight;
    const double factor = nPercentage * 0.01;
    return ChangePixels(pThis, *pRect, transparent, [=](COLORREF color) {
        if (nPercentage == -1) return MapChannels(color, highlight, Lighten, 0);
        if (clrBlend != kNoColor) return MapChannels(color, clrBlend, BlendPercent, nPercentage);
        return static_cast<COLORREF>(impl__PixelAlpha_CDrawingManager__SAKKNNN_Z(color, factor, factor, factor));
    });
}

// Symbol: ?DrawRect@CDrawingManager@@QEAAXAEBVCRect@@KK@Z
extern "C" void MS_ABI impl__DrawRect_CDrawingManager__QEAAXAEBVCRect__KK_Z(void* pThis, const CRect* pRect, unsigned long clrFill, unsigned long clrLine)
{
    const CRect rect = Normalized(*pRect);
    if (IsEmpty(rect) || (clrFill == kNoColor && clrLine == kNoColor)) return;
    const Canvas canvas(rect.right - rect.left, rect.bottom - rect.top);
    if (!canvas) return;
    if (clrFill != kNoColor) std::fill_n(canvas.Pixels(), canvas.Count(), SwapRedBlue(clrFill) | kOpaque);
    if (clrLine != kNoColor) {
        const DWORD line = SwapRedBlue(clrLine) | kOpaque;
        const int right = canvas.Width() - 1, bottom = canvas.Height() - 1;
        for (int x = 0; x <= right; ++x) canvas.At(x, 0) = canvas.At(x, bottom) = line;
        for (int y = 0; y <= bottom; ++y) canvas.At(0, y) = canvas.At(right, y) = line;
    }
    canvas.BlendInto(pThis, rect.left, rect.top);
}

// Symbol: ?DrawLine@CDrawingManager@@QEAAXHHHHK@Z
extern "C" void MS_ABI impl__DrawLine_CDrawingManager__QEAAXHHHHK_Z(void* pThis, int x1, int y1, int x2, int y2, unsigned long clrLine)
{
    if (clrLine == kNoColor || (x1 == x2 && y1 == y2)) return;
    const int left = std::min(x1, x2), top = std::min(y1, y2);
    const int dx = std::abs(x2 - x1), dy = std::abs(y2 - y1);
    const Canvas canvas(dx + 1, dy + 1);
    if (!canvas) return;
    const DWORD line = SwapRedBlue(clrLine) | kOpaque;
    const int length = std::max(dx, dy);
    for (int i = 0; i <= length; ++i) {
        const int x = (2 * i * dx + length) / (2 * length), y = (2 * i * dy + length) / (2 * length);
        canvas.Set(x2 > x1 ? x : dx - x, y2 > y1 ? y : dy - y, line);
    }
    canvas.BlendInto(pThis, left, top);
}

// A shadow lies below the rectangle and on one of its sides. It begins two depths away from
// the outer corners and its brightness changes in steps of one pixel. Rows are one pixel higher
// than the geometry suggests, so the darkest row covers the last row of the rectangle.
// Symbol: ?DrawShadow@CDrawingManager@@QEAAHVCRect@@HHHPEAVCBitmap@@1KH@Z
extern "C" int MS_ABI impl__DrawShadow_CDrawingManager__QEAAHVCRect__HHHPEAVCBitmap__1KH_Z(void* pThis, CRect* pRect, int nDepth, int iMinBrightness, int iMaxBrightness, CBitmap* pBmpSaveBottom, CBitmap* pBmpSaveRight, unsigned long clrBase, int bRightShadow)
{
    const CRect rect = *pRect;
    if (nDepth <= 0 || IsEmpty(rect)) return TRUE;
    const HDC target = TargetHandle(pThis);
    const int width = rect.right - rect.left, height = rect.bottom - rect.top;
    const int left = bRightShadow ? rect.left : rect.left - nDepth;
    const bool haveBottom = pBmpSaveBottom && pBmpSaveBottom->m_hObject;
    const bool haveRight = pBmpSaveRight && pBmpSaveRight->m_hObject;
    if (haveBottom != haveRight) {
        impl__AfxThrowInvalidArgException__YAXXZ();
        return FALSE;
    }
    if (haveBottom) {
        // A shadow that was saved before is only painted again.
        const HDC memory = target ? ::CreateCompatibleDC(target) : nullptr;
        if (!memory) return FALSE;
        const auto restore = [&](CBitmap* bitmap, int x, int y, int cx, int cy) {
            const HGDIOBJ old = ::SelectObject(memory, bitmap->m_hObject);
            ::BitBlt(target, x, y, cx, cy, memory, 0, 0, SRCCOPY);
            ::SelectObject(memory, old);
        };
        restore(pBmpSaveRight, bRightShadow ? rect.right : left, rect.top, nDepth, height + nDepth);
        restore(pBmpSaveBottom, left, rect.bottom, width + nDepth, nDepth);
        ::DeleteDC(memory);
        return TRUE;
    }
    const Canvas canvas(width + nDepth, height + nDepth);
    if (!target || !canvas) return FALSE;
    canvas.CopyFrom(target, left, rect.top);

    const int step = (iMinBrightness - iMaxBrightness) / nDepth;
    const auto darken = [&](int x, int y, int distance) {
        const int column = bRightShadow ? x : canvas.Width() - x;
        if (!canvas.Contains(column, y - 1)) return;
        DWORD& pixel = canvas.At(column, y - 1);
        COLORREF color = impl__PixelAlpha_CDrawingManager__SAKKH_Z(SwapRedBlue(pixel & 0xffffffu), iMaxBrightness + step * distance);
        if (clrBase != kNoColor) color = impl__PixelAlpha_CDrawingManager__SAKKKH_Z(color, clrBase, 75);
        pixel = SwapRedBlue(color);
    };
    // One line around the corner per distance, and the rounded ends of these lines.
    for (int i = 0; i < nDepth; ++i) {
        const int inset = 2 * nDepth - i;
        for (int y = inset; y <= height + i; ++y) darken(width + i, y, i);
        for (int x = inset; x < width + i; ++x) darken(x, height + i, i);
    }
    for (int i = 1; i <= nDepth; ++i) {
        const int inset = 2 * nDepth - i;
        for (int k = 0; k < i; ++k) {
            darken(width + k, inset, i);
            darken(inset, height + k, i);
        }
    }
    canvas.CopyTo(target, left, rect.top);

    const auto save = [target](CBitmap* bitmap, int x, int y, int cx, int cy, int extraX, int extraY) {
        if (!bitmap) return;
        const HDC memory = ::CreateCompatibleDC(target);
        if (!memory) return;
        if (bitmap->Attach(::CreateCompatibleBitmap(target, cx + extraX, cy + extraY))) {
            const HGDIOBJ old = ::SelectObject(memory, bitmap->m_hObject);
            ::BitBlt(memory, 0, 0, cx, cy, target, x, y, SRCCOPY);
            ::SelectObject(memory, old);
        }
        ::DeleteDC(memory);
    };
    save(pBmpSaveBottom, left, rect.bottom, width + nDepth, nDepth, 0, 1);
    save(pBmpSaveRight, bRightShadow ? rect.right : 0, rect.top, nDepth, height + nDepth, 1, 0);
    return TRUE;
}

namespace {

DWORD OpaqueMix(COLORREF line, COLORREF fill, double share) {
    const auto channel = [share](int a, int b) { return static_cast<int>(static_cast<int>(a * share) + b * (1.0 - share)); };
    return SwapRedBlue(ColorOf(channel(GetRValue(line), GetRValue(fill)), channel(GetGValue(line), GetGValue(fill)),
        channel(GetBValue(line), GetBValue(fill)))) | kOpaque;
}

DWORD Premultiplied(COLORREF color, double share) {
    const auto channel = [share](int value) { return static_cast<DWORD>(static_cast<int>(value * share)); };
    return channel(255) << 24 | channel(GetRValue(color)) << 16 | channel(GetGValue(color)) << 8 | channel(GetBValue(color));
}

// What Premultiplied leaves of the whole colour; the two always add up to it.
DWORD PremultipliedRest(COLORREF color, double share) {
    return (SwapRedBlue(color) | kOpaque) - Premultiplied(color, share);
}

} // namespace

// The outline is one pixel wide and shared between two neighbours for a smooth edge.
// Symbol: ?DrawEllipse@CDrawingManager@@QEAAXAEBVCRect@@KK@Z
extern "C" void MS_ABI impl__DrawEllipse_CDrawingManager__QEAAXAEBVCRect__KK_Z(void* pThis, const CRect* pRect, unsigned long clrFill, unsigned long clrLine)
{
    const CRect rect = Normalized(*pRect);
    if (IsEmpty(rect) || (clrFill == kNoColor && clrLine == kNoColor)) return;
    const Canvas canvas(rect.right - rect.left, rect.bottom - rect.top);
    if (!canvas) return;
    const int width = canvas.Width(), height = canvas.Height();
    const COLORREF line = clrLine == kNoColor ? clrFill : clrLine;
    if (width == 1 || height == 1) {
        std::fill_n(canvas.Pixels(), canvas.Count(), SwapRedBlue(line) | kOpaque);
        canvas.BlendInto(pThis, rect.left, rect.top);
        return;
    }

    const double a = (width - 1) / 2.0, b = (height - 1) / 2.0;
    const auto edge = [](double extent, double offset, double crossExtent) {
        const double ratio = offset / crossExtent;
        return extent - extent * std::sqrt(std::max(0.0, 1.0 - ratio * ratio));
    };
    const auto inner = [=](double share) { return clrFill == kNoColor ? Premultiplied(line, share) : OpaqueMix(line, clrFill, share); };

    if (clrFill != kNoColor) {
        for (int y = 0; y < height; ++y)
            for (int first = static_cast<int>(edge(a, y - b, b)) + 1, x = first; x < width - first; ++x)
                canvas.At(x, y) = SwapRedBlue(clrFill) | kOpaque;
    }

    // Steep parts of the outline are drawn by rows, flat ones by columns. The longer side
    // decides which of the two comes last where they meet.
    const auto rows = [&](bool leftLast, double limit) {
        for (int y = 0; y < height; ++y) {
            if (std::fabs(y - b) > limit) continue;
            const double x = edge(a, y - b, b);
            const int whole = static_cast<int>(x);
            const DWORD outside = PremultipliedRest(line, x - whole), inside = inner(x - whole);
            for (int pass = 0; pass < 2; ++pass) {
                const bool atLeft = (pass == 1) == leftLast;
                canvas.Set(atLeft ? whole : width - 1 - whole, y, outside);
                canvas.Set(atLeft ? whole + 1 : width - 2 - whole, y, inside);
            }
        }
    };
    const auto columns = [&](bool topLast, double limit) {
        for (int x = 0; x < width; ++x) {
            if (std::fabs(x - a) > limit) continue;
            const double y = edge(b, x - a, a);
            const int whole = static_cast<int>(y);
            const DWORD outside = PremultipliedRest(line, y - whole), inside = inner(y - whole);
            for (int pass = 0; pass < 2; ++pass) {
                const bool atTop = (pass == 1) == topLast;
                canvas.Set(x, atTop ? whole : height - 1 - whole, outside);
                canvas.Set(x, atTop ? whole + 1 : height - 2 - whole, inside);
            }
        }
    };
    const double diagonal = std::sqrt(a * a + b * b);
    if (width >= height) {
        rows(true, b);
        columns(true, a * a / diagonal);
    } else {
        columns(false, a);
        rows(false, b * b / diagonal);
    }
    canvas.BlendInto(pThis, rect.left, rect.top);
}

// A ring of square ends: half circles, joined by straight lines when the sides differ. Both
// halves run from the start colour at nAngle to the finish colour on the opposite side.
// Symbol: ?DrawGradientRing@CDrawingManager@@QEAAHVCRect@@KKKHHK@Z
extern "C" int MS_ABI impl__DrawGradientRing_CDrawingManager__QEAAHVCRect__KKKHHK_Z(void* pThis, CRect* pRect, unsigned long colorStart, unsigned long colorFinish, unsigned long colorBorder, int nAngle, int nSize, unsigned long clrFace)
{
    const CRect rect = *pRect;
    const int width = rect.right - rect.left, height = rect.bottom - rect.top;
    if (width < 5 || height < 5) return FALSE;
    const HDC target = TargetHandle(pThis);
    const Canvas canvas(width, height);
    if (!target || !canvas) return FALSE;
    canvas.CopyFrom(target, rect.left, rect.top);

    if (clrFace != kNoColor && nSize > 0) {
        const HBRUSH brush = ::CreateSolidBrush(clrFace);
        const HPEN pen = ::CreatePen(PS_SOLID, 1, clrFace);
        const HGDIOBJ oldBrush = ::SelectObject(canvas.Handle(), brush);
        const HGDIOBJ oldPen = ::SelectObject(canvas.Handle(), pen);
        const int side = std::min(width, height);
        ::Ellipse(canvas.Handle(), 0, 0, side, side);
        if (width != height) {
            ::Ellipse(canvas.Handle(), width - side, height - side, width, height);
            const CRect between = width > height ? CRect(side / 2, 0, width - side / 2, height - 1)
                : CRect(0, side / 2, width - 1, height - side / 2);
            FillSolid(canvas.Handle(), between, clrFace);
        }
        ::SelectObject(canvas.Handle(), oldPen);
        ::SelectObject(canvas.Handle(), oldBrush);
        ::DeleteObject(pen);
        ::DeleteObject(brush);
        ::GdiFlush();
    }

    // A position past the right edge continues on the next line, as in SetPixel.
    const auto put = [&canvas, width, height](int x, int y, COLORREF color) {
        const int index = (height - y) * width + x;
        if (index >= 0 && index < canvas.Count())
            impl__SetPixel_CDrawingManager__SAXPEAKHHHHK_Z(canvas.Pixels(), width, height, x, y, color);
    };

    constexpr int half = 180;
    constexpr double step = kPi / half;
    const int radius = std::min(width, height) / 2;
    const int spreadX = std::max(0, (width - height) / 2), spreadY = std::max(0, (height - width) / 2);
    const int leftCenter = width / 2 - spreadX, rightCenter = width / 2 + spreadX;
    const int topCenter = height / 2 - spreadY, bottomCenter = height / 2 + spreadY;

    for (int layer = 0; layer < nSize; ++layer) {
        const double first = nAngle * kPi / half, last = first + 2 * kPi;
        double angle = first;
        bool wasRight = false, wasLow = false;
        for (int i = 0;; ++i, angle += step) {
            const int position = i <= half ? i : 2 * half - i;
            const auto channel = [position, half](int from, int to) {
                return std::min(255, static_cast<int>(from + 0.5 + position * ((to - from + 0.5) / half)));
            };
            const COLORREF color = layer == 0 && colorBorder != kNoColor ? colorBorder
                : ColorOf(channel(GetRValue(colorStart), GetRValue(colorFinish)), channel(GetGValue(colorStart), GetGValue(colorFinish)),
                    channel(GetBValue(colorStart), GetBValue(colorFinish)));
            const int dx = static_cast<int>((radius - layer) * std::cos(angle)), dy = static_cast<int>((radius - layer) * std::sin(angle));
            const bool right = dx > 0, low = dy > 0;
            const int x = (right ? rightCenter : leftCenter) + dx, y = (low ? bottomCenter : topCenter) + dy;
            if (i > 0 && right != wasRight && width > height)
                for (int column = leftCenter; column <= rightCenter; ++column) put(column, y, color);
            if (i > 0 && low != wasLow && height > width)
                for (int row = topCenter; row <= bottomCenter; ++row) put(x, row, color);
            put(x, y, color);
            wasRight = right;
            wasLow = low;
            if (angle >= last) break;
        }
    }
    canvas.CopyTo(target, rect.left, rect.top);
    return TRUE;
}

// A line of one pixel width whose pixels share their weight with a neighbour (Xiaolin Wu's method).
// Symbol: ?DrawLineA@CDrawingManager@@QEAAXNNNNK@Z
extern "C" void MS_ABI impl__DrawLineA_CDrawingManager__QEAAXNNNNK_Z(void* pThis, double x1, double y1, double x2, double y2, unsigned long clrLine)
{
    if (clrLine == kNoColor || (x1 == x2 && y1 == y2)) return;
    // The ends of a line between whole pixels can touch one more row or column.
    const auto whole = [](double value) { return value == std::floor(value); };
    const int margin = whole(x1) && whole(y1) && whole(x2) && whole(y2) ? 0 : 1;
    const int left = static_cast<int>(std::floor(std::min(x1, x2))) - margin;
    const int top = static_cast<int>(std::floor(std::min(y1, y2))) - margin;
    const int right = static_cast<int>(std::ceil(std::max(x1, x2))) + 2, bottom = static_cast<int>(std::ceil(std::max(y1, y2))) + 2;
    const Canvas canvas(right - left, bottom - top);
    if (!canvas) return;

    const bool steep = std::fabs(y2 - y1) > std::fabs(x2 - x1);
    if (steep) {
        std::swap(x1, y1);
        std::swap(x2, y2);
    }
    if (x1 > x2) {
        std::swap(x1, x2);
        std::swap(y1, y2);
    }
    const auto put = [&](int along, int across, DWORD pixel) {
        if (steep) canvas.Set(across - left, along - top, pixel);
        else canvas.Set(along - left, across - top, pixel);
    };
    const auto fraction = [](double value) { return value - std::floor(value); };

    const double gradient = (y2 - y1) / (x2 - x1);
    const auto end = [&](double x, double y) {
        const int column = static_cast<int>(std::floor(x + 0.5));
        const double across = y + gradient * (column - x);
        const double weight = 1.0 - fraction(x + 0.5);
        const int row = static_cast<int>(std::floor(across));
        put(column, row, Premultiplied(clrLine, (1.0 - fraction(across)) * weight));
        put(column, row + 1, Premultiplied(clrLine, fraction(across) * weight));
        return column;
    };
    const int firstColumn = end(x1, y1);
    const int lastColumn = end(x2, y2);
    double across = y1 + gradient * (firstColumn - x1) + gradient;
    for (int column = firstColumn + 1; column < lastColumn; ++column, across += gradient) {
        const int row = static_cast<int>(std::floor(across));
        put(column, row, PremultipliedRest(clrLine, fraction(across)));
        put(column, row + 1, Premultiplied(clrLine, fraction(across)));
    }
    canvas.BlendInto(pThis, left, top);
}
