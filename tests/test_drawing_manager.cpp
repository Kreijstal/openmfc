// CDrawingManager: colour conversions and the pixels of every drawing function.
// Runs against either library.
#include <afxwin.h>
#include <afxcontrolbarutil.h>
#include <afxdrawmanager.h>
#include <afxglobals.h>
#include <afxtoolbarimages.h>

#include <cmath>
#include <cstdio>
#include <cstring>

namespace {
#define CHECK(test) do { if (!(test)) { std::printf("failed line %d: %s\n", __LINE__, #test); ::TerminateProcess(::GetCurrentProcess(), 1); } } while (0)

typedef CDrawingManager Manager;
constexpr COLORREF none = static_cast<COLORREF>(-1);
const COLORREF red = RGB(255, 0, 0), green = RGB(0, 255, 0), blue = RGB(0, 0, 255);

class App : public CWinApp {} app;

// Tells which of its functions the manager calls.
class Target : public CDC {
public:
    int GetClipBox(LPRECT rect) const override {
        ++asked;
        return CDC::GetClipBox(rect);
    }
    mutable int asked = 0;
};

// A 32-bit picture with a known background; rows count from the top.
class Picture {
public:
    explicit Picture(DWORD background = 0x80402010) : draw(dc) {
        BITMAPINFO info = {};
        info.bmiHeader.biSize = sizeof info.bmiHeader;
        info.bmiHeader.biWidth = Width;
        info.bmiHeader.biHeight = -Height;
        info.bmiHeader.biPlanes = 1;
        info.bmiHeader.biBitCount = 32;
        bitmap = ::CreateDIBSection(nullptr, &info, DIB_RGB_COLORS, reinterpret_cast<void**>(&bits), nullptr, 0);
        const HDC memory = ::CreateCompatibleDC(nullptr);
        CHECK(bitmap && memory);
        old = ::SelectObject(memory, bitmap);
        dc.Attach(memory);
        for (int i = 0; i < Width * Height; ++i) bits[i] = background;
    }
    ~Picture() {
        ::SelectObject(dc.m_hDC, old);
        dc.DeleteDC();
        ::DeleteObject(bitmap);
    }
    DWORD& At(int x, int y) {
        ::GdiFlush();
        return bits[y * Width + x];
    }
    // Different colours everywhere.
    void Paint() {
        for (int y = 0; y < Height; ++y)
            for (int x = 0; x < Width; ++x) At(x, y) = Mark(x, y);
    }
    static DWORD Mark(int x, int y) { return 0x80000000u | x << 16 | y << 8 | 7; }
    int Changed(DWORD background) {
        int count = 0;
        for (int i = 0; i < Width * Height; ++i) count += At(i % Width, i / Width) != background;
        return count;
    }

    static constexpr int Width = 60, Height = 50;
    Target dc;
    Manager draw;

private:
    HBITMAP bitmap;
    HGDIOBJ old;
    DWORD* bits = nullptr;
};

bool Near(double a, double b) { return std::fabs(a - b) < 1e-12; }

void CheckColors() {
    double h = 0, s = 0, v = 0;
    Manager::RGBtoHSV(RGB(0, 0, 0), &h, &s, &v);
    CHECK(h == -1 && s == 0 && v == 0);
    Manager::RGBtoHSV(RGB(128, 128, 128), &h, &s, &v);
    CHECK(h == 60 && s == 0 && Near(v, 128 / 255.0));
    Manager::RGBtoHSV(RGB(0, 64, 128), &h, &s, &v);
    CHECK(Near(h, 210) && s == 1 && Near(v, 128 / 255.0));
    Manager::RGBtoHSL(RGB(0, 64, 128), &h, &s, &v);
    CHECK(Near(h, 210 / 360.0) && s == 1 && Near(v, 64 / 255.0));

    CHECK(Manager::HSVtoRGB(30, 1, 1) == RGB(255, 128, 0) && Manager::HSVtoRGB(200, .3, 1) == RGB(179, 229, 255));
    CHECK(Manager::HSVtoRGB(360, 1, 1) == RGB(255, 0, 255));
    CHECK(Manager::HLStoRGB_ONE(.25, .5, 1) == RGB(127, 255, 0) && Manager::HLStoRGB_ONE(.7, .6, 0) == RGB(153, 153, 153));
    CHECK(Manager::HLStoRGB_TWO(240, .5, .6) == RGB(50, 50, 204) && Manager::HLStoRGB_ONE(.1, 1, .58) == RGB(255, 255, 255));

    CHECK(Manager::PixelAlpha(RGB(86, 52, 18), .3, .5, 1.5) == RGB(26, 26, 27));
    CHECK(Manager::PixelAlpha(RGB(0, 10, 200), 1.5, 1.5, 1.5) == RGB(128, 15, 255));
    CHECK(Manager::PixelAlpha(RGB(10, 200, 30), 150) == RGB(15, 255, 45));
    CHECK(Manager::PixelAlpha(RGB(200, 100, 0), RGB(0, 100, 50), 25) == RGB(50, 100, 37));
    CHECK(Manager::PixelAlpha(RGB(255, 0, 0), RGB(128, 0, 0), 116) == RGB(19, 0, 0));

    CHECK(Manager::SmartMixColors(RGB(1, 2, 3), RGB(4, 5, 6), 1, 0, 0) == 0);
    CHECK(Manager::SmartMixColors(blue, RGB(10, 20, 30), 1, 0, 1) == RGB(10, 20, 30));
    CHECK(Manager::SmartMixColors(RGB(255, 255, 255), RGB(0x56, 0x34, 0x12)) == RGB(0x56, 0x41, 0x2b));
    bool thrown = false;
    try {
        Manager::SmartMixColors(red, blue, 1, -1, 3);
    } catch (CInvalidArgException* error) {
        error->Delete();
        thrown = true;
    }
    CHECK(thrown);
}

DWORD* Bits(HBITMAP bitmap, int width, int height) {
    BITMAP data = {};
    CHECK(bitmap && ::GetObject(bitmap, sizeof data, &data) && data.bmBitsPixel == 32 && data.bmWidth == width && data.bmHeight == height);
    return static_cast<DWORD*>(data.bmBits);
}

void CheckBitmaps() {
    void* bits = nullptr;
    HBITMAP bitmap = Manager::CreateBitmap_32(CSize(3, 2), &bits);
    CHECK(bits && Bits(bitmap, 3, 2) == bits && !*static_cast<DWORD*>(bits));
    // The top row is row 1 and the last one in memory.
    Manager::SetPixel(static_cast<COLORREF*>(bits), 3, 2, 1, 1, RGB(1, 2, 3));
    CHECK(static_cast<DWORD*>(bits)[4] == 0x010203);
    static_cast<DWORD*>(bits)[0] = 0x12345678;
    HBITMAP copy = Manager::CreateBitmap_32(bitmap, RGB(1, 2, 3));
    CHECK(!std::memcmp(Bits(copy, 3, 2), bits, 24));
    ::DeleteObject(copy);
    ::DeleteObject(bitmap);
    CHECK(!Manager::CreateBitmap_32(CSize(0, 2), &bits) && !bits && !Manager::CreateBitmap_32(static_cast<HBITMAP>(nullptr)));

    BITMAPINFO info = {};
    info.bmiHeader.biSize = sizeof info.bmiHeader;
    info.bmiHeader.biWidth = 2;
    info.bmiHeader.biHeight = info.bmiHeader.biPlanes = 1;
    info.bmiHeader.biBitCount = 24;
    bitmap = ::CreateDIBSection(nullptr, &info, DIB_RGB_COLORS, &bits, nullptr, 0);
    const BYTE colors[6] = {1, 2, 3, 0, 0, 255};
    std::memcpy(bits, colors, sizeof colors);
    copy = Manager::CreateBitmap_32(bitmap, red);
    CHECK(Bits(copy, 2, 1)[0] == 0xff030201 && Bits(copy, 2, 1)[1] == 0);
    ::DeleteObject(copy);
    ::DeleteObject(bitmap);

    CHECK(!Manager::PrepareShadowMask(0, 0));
    bitmap = Manager::PrepareShadowMask(1, RGB(255, 128, 64));
    const DWORD* mask = Bits(bitmap, 7, 7);
    CHECK(!mask[0] && mask[3] == 0x3a0e0703 && mask[24] == 0xff3f2010 && mask[25] == 0xd8351b0d);
    ::DeleteObject(bitmap);
    bitmap = Manager::PrepareShadowMask(5, 0, 100, 50);
    CHECK(Bits(bitmap, 11, 11)[60] == 0x7f000000 && Bits(bitmap, 11, 11)[4] == 0x7f000000);
    ::DeleteObject(bitmap);
}

void CheckGradients() {
    const COLORREF start = RGB(240, 32, 16), finish = RGB(48, 160, 208);
    const CRect rect(5, 4, 17, 13);
    {
        Picture picture;
        picture.draw.FillGradient(rect, start, finish);
        CHECK(picture.At(5, 4) == 0x339ecd && picture.At(16, 12) == 0xdb2e25 && picture.Changed(0x80402010) == 108);
        picture.draw.FillGradient(rect, start, finish, TRUE, 25, 25);
        CHECK(picture.At(5, 5) == 0x30a0d0 && picture.At(5, 6) == 0x339ecd && picture.At(5, 12) == 0xf02010);
        picture.draw.FillGradient(rect, start, finish, FALSE, 25, 25);
        CHECK(picture.At(7, 4) == 0xf02010 && picture.At(8, 4) == 0xd5322b && picture.At(15, 4) == 0x30a0d0);
    }
    {
        // More than 100 percent leaves the middle alone.
        Picture picture;
        picture.draw.FillGradient(rect, start, finish, TRUE, 60, 60);
        CHECK(picture.At(5, 8) == 0x30a0d0 && picture.At(5, 9) == 0x80402010 && picture.At(5, 11) == 0xf02010);
    }
    {
        Picture picture;
        CMFCToolBarImages::m_bIsDrawOnGlass = TRUE;
        picture.draw.FillGradient(CRect(17, 13, 5, 4), start, finish, FALSE);
        CMFCToolBarImages::m_bIsDrawOnGlass = FALSE;
        CHECK(picture.At(5, 4) == 0xffe12a1f && picture.At(16, 12) == 0xff339ecd);
    }
    {
        Picture picture;
        picture.draw.Fill4ColorsGradient(rect, start, finish, green, RGB(64, 0, 128), FALSE, 50);
        CHECK(picture.At(5, 4) == 0xd2342e && picture.At(10, 4) == 0x339ecd && picture.At(11, 4) == 0x0ad714 && picture.At(16, 12) == 0x3f037e);
    }
    {
        Picture picture;
        picture.draw.FillGradient2(rect, start, finish, 180);
        CHECK(picture.At(5, 4) == 0x3f96c1 && picture.At(16, 4) == 0xed2213);
        picture.draw.FillGradient2(rect, start, finish, 45);
        CHECK(picture.At(5, 4) == 0xe72619 && picture.At(16, 4) == 0x72748e && picture.At(16, 12) == 0x3c98c4);
        picture.draw.FillGradient2(rect, start, finish, 135);
        CHECK(picture.At(5, 4) != picture.At(16, 4) && picture.At(5, 4) != picture.At(5, 12));
    }
}

void CheckEffects() {
    const CRect rect(10, 10, 14, 12);
    const DWORD plain = 0x80402010;
    {
        Picture picture;
        CHECK(picture.draw.HighlightRect(rect, 50) && picture.At(10, 10) == 0xff201008 && picture.Changed(plain) == 8);
        CHECK(picture.draw.HighlightRect(rect, 50, none, 0, RGB(255, 0, 9)) && picture.At(13, 11) == 0xff900809);
        CHECK(picture.draw.HighlightRect(rect, 100) && !picture.draw.HighlightRect(rect, 101, none, 0, red));
        CHECK(picture.draw.HighlightRect(CRect(5, 5, 5, 9), 50) && picture.At(5, 5) == plain);
    }
    {
        Picture picture;
        CHECK(picture.draw.HighlightRect(rect, 50, RGB(66, 34, 18), 3) && picture.At(10, 10) == plain);
        CHECK(picture.draw.HighlightRect(rect, 50, RGB(66, 34, 18), 2) && picture.At(10, 10) == 0xff201008);
        CHECK(picture.draw.GrayRect(rect, -1, none, RGB(100, 20, 0)) && picture.At(10, 10) == 0xff3c140a);
    }
    {
        Picture picture;
        CHECK(picture.draw.GrayRect(rect, 50) && picture.At(10, 10) == 0xff141414);
        CHECK(picture.draw.HighlightRect(rect) && picture.At(10, 10) == (0xff000000 | (40 + GetRValue(GetGlobalData()->clrBtnHilite)) / 3 << 16 |
            (40 + GetGValue(GetGlobalData()->clrBtnHilite)) / 3 << 8 | (40 + GetBValue(GetGlobalData()->clrBtnHilite)) / 3));
    }
    {
        Picture picture;
        picture.Paint();
        picture.draw.MirrorRect(CRect(10, 10, 15, 12));
        CHECK(picture.dc.asked == 1);
        CHECK(picture.At(10, 11) == Picture::Mark(14, 11) && picture.At(12, 11) == Picture::Mark(12, 11) && picture.At(14, 10) == Picture::Mark(10, 10));
        // The middle pair stays when the size is even.
        picture.draw.MirrorRect(CRect(20, 20, 21, 24), FALSE);
        CHECK(picture.At(20, 20) == Picture::Mark(20, 23) && picture.At(20, 21) == Picture::Mark(20, 21));
        picture.draw.MirrorRect(CRect(-2, 30, 5, 34));
        CHECK(picture.At(0, 30) == Picture::Mark(0, 30));
    }
    {
        Picture picture(0x40010203);
        picture.draw.FillAlpha(rect, 0x81);
        CHECK(picture.At(10, 10) == 0xc1010203 && picture.Changed(0x40010203) == 8);
    }
    {
        Picture from, to;
        from.Paint();
        to.draw.DrawRotated(CRect(10, 10, 14, 13), from.dc, TRUE);
        CHECK(to.At(10, 10) == (Picture::Mark(0, 3) & 0xffffff) && to.At(13, 10) == (Picture::Mark(0, 0) & 0xffffff));
        CHECK(to.At(13, 13) == (Picture::Mark(3, 0) & 0xffffff));
        to.draw.DrawRotated(CRect(10, 10, 14, 13), from.dc, FALSE);
        CHECK(to.At(10, 10) == (Picture::Mark(0, 0) & 0xffffff) && to.At(14, 12) == (Picture::Mark(2, 4) & 0xffffff));

        from.At(1, 1) = 0xff112233;
        from.At(2, 1) = 0;
        to.draw.DrawAlpha(&to.dc, CRect(30, 30, 32, 31), &from.dc, CRect(1, 1, 3, 2));
        CHECK(to.At(30, 30) == 0xff112233 && to.At(31, 30) == plain);
    }
}

void CheckShapes() {
    const COLORREF line = RGB(128, 160, 255), fill = RGB(64, 48, 32);
    {
        Picture picture(0);
        picture.draw.DrawRect(CRect(14, 13, 10, 10), fill, line);
        CHECK(picture.At(10, 10) == 0xff80a0ff && picture.At(13, 12) == 0xff80a0ff && picture.At(11, 11) == 0xff403020 && picture.Changed(0) == 12);
        picture.draw.DrawRect(CRect(20, 10, 24, 14), none, none);
        CHECK(picture.Changed(0) == 12);
    }
    {
        Picture picture(0);
        picture.draw.DrawLine(3, 3, 20, 8, line);
        CHECK(picture.Changed(0) == 18 && picture.At(3, 3) == 0xff80a0ff && picture.At(5, 4) == 0xff80a0ff && picture.At(20, 8) == 0xff80a0ff);
        // Halves are rounded towards the end of the line.
        picture.draw.DrawLine(30, 30, 22, 26, line);
        CHECK(picture.At(29, 29) && !picture.At(29, 30));
        picture.draw.DrawLine(22, 36, 30, 40, line);
        CHECK(picture.At(23, 37) && !picture.At(23, 36));
        const int count = picture.Changed(0);
        picture.draw.DrawLine(1, 1, 1, 1, line);
        picture.draw.DrawLine(1, 1, 5, 5, none);
        CHECK(picture.Changed(0) == count);
    }
    {
        Picture picture(0);
        picture.draw.DrawLineA(3, 3, 20, 15, line);
        CHECK(picture.At(3, 3) == 0x7f40507f && picture.At(4, 3) == 0x4b26304b && picture.At(4, 4) == 0xb45a70b4 && picture.At(20, 15) == 0x7f40507f);
    }
    {
        Picture picture(0);
        picture.draw.DrawEllipse(CRect(3, 3, 14, 14), fill, line);
        CHECK(!picture.At(3, 3) && picture.At(6, 3) == 0x954b5e95 && picture.At(8, 3) == 0xff80a0ff);
        CHECK(picture.At(6, 4) == 0xff5a5d7c && picture.At(8, 8) == 0xff403020 && picture.At(3, 6) == 0x954b5e95);
        picture.draw.DrawEllipse(CRect(20, 3, 31, 14), none, line);
        CHECK(picture.At(23, 4) == 0x6a35426a && !picture.At(25, 8));
    }
    {
        Picture picture;
        const COLORREF start = RGB(240, 32, 16), finish = RGB(48, 160, 208);
        CHECK(!picture.draw.DrawGradientRing(CRect(0, 0, 4, 10), start, finish, none, 0, 1) && picture.Changed(0x80402010) == 0);
        CHECK(picture.draw.DrawGradientRing(CRect(0, 0, 41, 41), start, finish, none, 0, 1));
        CHECK(picture.At(40, 19) == 0xf02010 && picture.At(0, 19) == 0x31a1d1 && picture.At(20, 39) == 0x906070 && picture.At(20, 20) == 0x80402010);
        CHECK(picture.draw.DrawGradientRing(CRect(0, 0, 41, 41), start, finish, red, 0, 2, green));
        CHECK(picture.At(40, 19) == 0xff0000 && picture.At(39, 19) == 0xf02010 && picture.At(20, 20) == 0x00ff00 && picture.At(0, 0) == 0x80402010);
    }
}

void CheckShadows() {
    const CRect rect(10, 8, 26, 20);
    {
        Picture picture(0xffffffff);
        CHECK(picture.draw.DrawShadow(rect, 0) && picture.Changed(0xffffffff) == 0);
        CHECK(picture.draw.DrawShadow(rect, 3));
        CHECK(picture.At(26, 9) == 0xffffffff);
        CHECK(picture.At(26, 10) == 0xf9f9f9 && picture.At(26, 13) == 0x7f7f7f && picture.At(28, 13) == 0xd1d1d1);
        CHECK(picture.At(16, 19) == 0x7f7f7f && picture.At(13, 19) == 0xf9f9f9 && picture.At(28, 21) == 0xd1d1d1);
    }
    {
        Picture picture(0xffffffff);
        CBitmap bottom, right;
        CHECK(picture.draw.DrawShadow(rect, 3, 100, 50, &bottom, &right, RGB(255, 128, 64), FALSE));
        CHECK(picture.At(10, 13) == 0x9f7f6f && picture.At(8, 13) == 0xdcbcac && picture.At(20, 19) == 0x9f7f6f);
        BITMAP size = {};
        CHECK(bottom.GetBitmap(&size) && size.bmWidth == 19 && size.bmHeight == 4);
        CHECK(right.GetBitmap(&size) && size.bmWidth == 4 && size.bmHeight == 15);
        // With both bitmaps the saved shadow is painted again; one alone is an error.
        Picture other(0xffffffff);
        CHECK(other.draw.DrawShadow(rect, 3, 100, 50, &bottom, &right, RGB(255, 128, 64), TRUE));
        CHECK(other.At(16, 20) == picture.At(13, 20) && other.At(20, 21) == picture.At(17, 21));
        bool thrown = false;
        try {
            other.draw.DrawShadow(rect, 3, 100, 50, &bottom, nullptr);
        } catch (CInvalidArgException* error) {
            thrown = true;
            error->Delete();
        }
        CHECK(thrown);
    }
}
}

int main() {
    std::setvbuf(stdout, nullptr, _IONBF, 0);
    CHECK(AfxWinInit(::GetModuleHandle(nullptr), nullptr, L"", 0));
    CHECK(GetGlobalData()->m_nBitsPerPixel > 8);
    CheckColors();
    CheckBitmaps();
    CheckGradients();
    CheckEffects();
    CheckShapes();
    CheckShadows();
    std::puts("CDrawingManager passed");
    ::TerminateProcess(::GetCurrentProcess(), 0);
}
