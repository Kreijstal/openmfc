// Behaviour of CMFCToolBarImages that a program can observe.
#include <afxwin.h>
#include <afxcontrolbars.h>
#include <atlimage.h>
#include <cstdio>
#include <functional>

static int failures = 0;
#define CHECK(condition) \
    do { if (!(condition)) { ++failures; std::printf("failed line %d: %s\n", __LINE__, #condition); } } while (0)

class Images : public CMFCToolBarImages {
public:
    Images(int width, int height) { SetImageSize(CSize(width, height)); }
    using CMFCToolBarImages::m_bModified;
    using CMFCToolBarImages::m_dblScale;
    using CMFCToolBarImages::PreMultiplyAlpha;
};

class ScopedBitmap {
public:
    ScopedBitmap(int width, int height, int depth, const std::function<COLORREF(int, int)>& color) {
        BITMAPINFO info{};
        info.bmiHeader = {sizeof(BITMAPINFOHEADER), width, -height, 1, static_cast<WORD>(depth), BI_RGB};
        void* bits = nullptr;
        bitmap_ = ::CreateDIBSection(nullptr, &info, DIB_RGB_COLORS, &bits, nullptr, 0);
        BYTE* row = static_cast<BYTE*>(bits);
        for (int y = 0; y < height; ++y, row += (width * depth + 31) / 32 * 4) {
            for (int x = 0; x < width; ++x) {
                const COLORREF c = color(x, y);
                BYTE* const pixel = row + x * depth / 8;
                pixel[0] = GetBValue(c);
                pixel[1] = GetGValue(c);
                pixel[2] = GetRValue(c);
                if (depth == 32) pixel[3] = static_cast<BYTE>(c >> 24);
            }
        }
    }
    ~ScopedBitmap() { ::DeleteObject(bitmap_); }
    ScopedBitmap(const ScopedBitmap&) = delete;
    ScopedBitmap& operator=(const ScopedBitmap&) = delete;
    operator HBITMAP() const { return bitmap_; }
    DWORD At(int x, int y) const {
        DIBSECTION section{};
        ::GetObjectW(bitmap_, sizeof section, &section);
        return *reinterpret_cast<const DWORD*>(static_cast<const BYTE*>(section.dsBm.bmBits) +
                                               y * section.dsBm.bmWidthBytes + x * 4);
    }

private:
    HBITMAP bitmap_;
};

const COLORREF kRed = RGB(200, 0, 0), kGreen = RGB(0, 180, 0), kBlue = RGB(0, 0, 160), kKey = RGB(255, 0, 255);
const COLORREF kColors[] = {kRed, kGreen, kBlue};

// The colour of a pixel after an image was drawn on a white 32-bit bitmap.
static COLORREF DrawnPixel(CMFCToolBarImages& images, int index, int x, int y,
                           BOOL disabled = FALSE) {
    ScopedBitmap target(16, 16, 32, [](int, int) { return RGB(255, 255, 255); });
    CDC dc;
    dc.CreateCompatibleDC(nullptr);
    const HGDIOBJ old = ::SelectObject(dc, target);
    CAfxDrawState state;
    COLORREF result = CLR_INVALID;
    if (images.PrepareDrawImage(state)) {
        images.Draw(&dc, 0, 0, index, FALSE, disabled);
        images.EndDrawImage(state);
        ::GdiFlush();
        result = dc.GetPixel(x, y);
    }
    ::SelectObject(dc, old);
    return result;
}

static void TestStrips() {
    const ScopedBitmap wide(12, 4, 24, [](int x, int) { return kColors[x / 4]; });
    Images images(4, 4);
    CHECK(images.GetCount() == 0);
    CHECK(images.AddImage(wide, TRUE) == 2);
    CHECK(images.GetCount() == 3 && images.GetBitsPerPixel() == 24 && images.m_bModified);
    for (int i = 0; i < 3; ++i) CHECK(DrawnPixel(images, i, 1, 1) == kColors[i]);
    CHECK(images.AddImage(wide) == 5 && images.GetCount() == 6);

    // Only the images of the user can be deleted.
    CHECK(!images.DeleteImage(1) && images.GetCount() == 6);

    images.Clear();
    CHECK(images.GetCount() == 0 && !images.GetImageWell());
}

// The Office styles keep the states of a system button below each other.
static void TestVerticalStrip() {
    const ScopedBitmap tall(4, 12, 24, [](int, int y) { return kColors[y / 4]; });
    Images images(4, 4);
    CHECK(images.AddImage(tall, TRUE) == 0);
    CHECK(images.GetCount() == 1);
    CHECK(DrawnPixel(images, 0, 1, 1) == kRed);
}

static void TestTransparentColor() {
    const ScopedBitmap strip(8, 4, 24, [](int x, int y) { return (x + y) % 2 ? kKey : kGreen; });
    Images images(4, 4);
    CHECK(images.SetTransparentColor(kKey) == CLR_INVALID || images.GetTransparentColor() == kKey);
    images.AddImage(strip, TRUE);
    CHECK(images.GetTransparentColor() == kKey);
    CHECK(DrawnPixel(images, 1, 0, 0) == kGreen);
    CHECK(DrawnPixel(images, 1, 1, 0) == RGB(255, 255, 255));
}

static void TestAlpha() {
    const ScopedBitmap strip(4, 4, 32, [](int x, int) {
        return x < 2 ? 0xff000000 | kBlue : 0u;
    });
    Images images(4, 4);
    images.AddImage(strip, TRUE);
    CHECK(images.GetBitsPerPixel() == 32);
    CHECK(DrawnPixel(images, 0, 0, 0) == kBlue);
    CHECK(DrawnPixel(images, 0, 3, 0) == RGB(255, 255, 255));

    ScopedBitmap half(1, 1, 32, [](int, int) { return 0x80000000 | RGB(255, 0, 255); });
    CHECK(Images::PreMultiplyAlpha(half, FALSE));
    const DWORD pixel = half.At(0, 0);
    CHECK((pixel >> 24) == 0x80 && ((pixel >> 16) & 0xff) >= 0x7e && ((pixel >> 16) & 0xff) <= 0x81);
    CHECK(((pixel >> 8) & 0xff) == 0);
}

static void TestCopyAndMirror() {
    const ScopedBitmap strip(8, 4, 24, [](int x, int) { return x % 4 == 0 ? kRed : kBlue; });
    Images images(4, 4), copy(9, 9);
    images.AddImage(strip, TRUE);
    CHECK(images.CopyTo(copy));
    CHECK(copy.GetCount() == 2 && CSize(copy.GetImageSize()) == CSize(4, 4));
    CHECK(copy.GetImageWell() != images.GetImageWell());

    CHECK(images.Mirror());
    CHECK(DrawnPixel(images, 0, 3, 1) == kRed && DrawnPixel(images, 0, 0, 1) == kBlue);
    CHECK(DrawnPixel(copy, 0, 0, 1) == kRed && DrawnPixel(copy, 1, 0, 1) == kRed);
}

static void TestUserImages() {
    wchar_t folder[MAX_PATH], path[MAX_PATH];
    ::GetTempPathW(MAX_PATH, folder);
    ::GetTempFileNameW(folder, L"tbi", 0, path);
    const ScopedBitmap strip(8, 4, 24, [](int x, int) { return kColors[x / 4]; });
    {
        CImage file;
        file.Attach(strip);
        file.Save(path, Gdiplus::ImageFormatBMP);
        file.Detach();
    }

    Images images(4, 4);
    CHECK(images.Load(path) && images.GetCount() == 2);
    CHECK(images.IsUserImagesList() && !images.IsReadOnly());
    const ScopedBitmap changed(4, 4, 24, [](int, int) { return kBlue; });
    CHECK(images.UpdateImage(0, changed) && images.Save());

    Images again(4, 4);
    CHECK(again.Load(path) && DrawnPixel(again, 0, 1, 1) == kBlue && DrawnPixel(again, 1, 1, 1) == kGreen);
    CHECK(!again.DeleteImage(2) && !again.DeleteImage(-1) && again.GetCount() == 2);
    CHECK(again.DeleteImage(0) && again.GetCount() == 1 && DrawnPixel(again, 0, 1, 1) == kGreen);
    again.Clear();
    CHECK(::DeleteFileW(path));

    Images program(4, 4);
    program.AddImage(strip, TRUE);
    CHECK(!program.IsUserImagesList() && !program.UpdateImage(0, changed) && !program.Save(path));
    CHECK(!program.Load(L"Z:\\no folder\\no file.bmp"));
}

static void TestScaling() {
    const ScopedBitmap strip(16, 8, 32, [](int x, int) { return 0xff000000 | (x < 8 ? kRed : kGreen); });
    Images images(8, 8);
    images.AddImage(strip, TRUE);
    CHECK(images.SmoothResize(2.0));
    CHECK(images.GetCount() == 2 && CSize(images.GetImageSize()) == CSize(16, 16) && images.IsScaled());
    CHECK(DrawnPixel(images, 1, 8, 8) == kGreen);
}

int main() {
    std::setvbuf(stdout, nullptr, _IONBF, 0);
    if (!AfxWinInit(::GetModuleHandleW(nullptr), nullptr, ::GetCommandLineW(), 0)) return 1;
    TestStrips();
    TestVerticalStrip();
    TestTransparentColor();
    TestAlpha();
    TestCopyAndMirror();
    TestUserImages();
    TestScaling();
    std::puts(failures ? "Toolbar image tests FAILED" : "Toolbar image tests passed");
    ::TerminateProcess(::GetCurrentProcess(), failures ? 1 : 0);
}
