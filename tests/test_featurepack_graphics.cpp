// Build against the x64 MSVC headers to exercise the exported ABI, including
// inline field access and virtual dispatch in renderer and bitmap cache calls.
#define _AFX_NOFORCE_LIBS
#define _ATL_NO_DEFAULT_LIBS
#include <afxwin.h>
#include <afxvisualmanageroffice2007.h>
#include <cstdio>
#include <cstdlib>
#include <cwchar>
#include <cstring>

namespace {
#define CHECK(condition) do { if (!(condition)) { \
    std::fprintf(stderr, "failed line %d: %s\n", __LINE__, #condition); std::exit(1); \
} } while (0)

HBITMAP bitmap(int width, int height, int depth, void** data) {
    BITMAPINFO info{};
    auto& h = info.bmiHeader;
    h.biSize = sizeof(h);
    h.biWidth = width;
    h.biHeight = -height;
    h.biPlanes = 1;
    h.biBitCount = static_cast<WORD>(depth);
    auto result = ::CreateDIBSection(nullptr, &info, DIB_RGB_COLORS, data, nullptr, 0);
    CHECK(result && *data);
    return result;
}

void shadows() {
    CMFCControlRendererInfo params;
    CHECK(params.GetResourceID() == nullptr && params.m_bPreMultiplyCheck);
    params.SetResourceID(MAKEINTRESOURCEW(471));
    CHECK(params.GetResourceID() == MAKEINTRESOURCEW(471));
    params.SetResourceID(L"Panel");
    CMFCControlRendererInfo copy(params);
    params.CommonInit();
    CHECK(!std::wcscmp(copy.GetResourceID(), L"Panel"));

    CMFCShadowRenderer shadow;
    CMFCControlRenderer& renderer = shadow;
    CHECK(!renderer.Create(params));
    CHECK(shadow.Create(3, RGB(14,32,8), 10, 90));
    CHECK(renderer.IsValid() && renderer.GetImageCount() == 1);
    CHECK(renderer.GetParams().m_rectImage == CRect(0,0,7,7));
    CHECK(renderer.GetParams().m_rectInter == CRect(3,3,4,4));

    CDC dc;
    CHECK(dc.CreateCompatibleDC(nullptr));
    void* data = nullptr;
    auto output = bitmap(12, 12, 32, &data);
    auto old = ::SelectObject(dc.GetSafeHdc(), output);
    CHECK(old);
    auto alpha = [data](int x, int y) {
        ::GdiFlush();
        return static_cast<DWORD*>(data)[12 * y + x] >> 24;
    };
    const CRect rect(0,0,12,12);
    std::memset(data, 0, 12 * 12 * sizeof(DWORD));
    renderer.DrawFrame(&dc, rect);
    CHECK(alpha(0,5) == 0 && alpha(9,5) > alpha(11,5) && alpha(11,5) > 0);
    CHECK(alpha(5,9) > alpha(5,11) && alpha(6,6) == 0);
    renderer.Draw(&dc, rect);
    CHECK(alpha(6,6) == 229 && alpha(5,5) == 0);
    CMFCToolBarImages::EnableRTL(TRUE);
    std::memset(data, 0, 12 * 12 * sizeof(DWORD));
    renderer.Draw(&dc, rect);
    CHECK(alpha(2,5) > 0 && alpha(9,5) == 0 && alpha(3,6) == 229);
    CMFCToolBarImages::EnableRTL(FALSE);

    CMFCVisualManagerBitmapCache cache;
    CHECK(cache.CacheY(12, renderer) == 0);
    CHECK(cache.IsCached(CSize(7,12)) && cache.CacheY(12, renderer) == -1);
    CHECK(cache.Cache(CSize(12,12), renderer) == 1);
    auto* entry = cache.Get(CSize(12,12));
    CHECK(entry && entry == cache.Get(1));
    std::memset(data, 0, 12 * 12 * sizeof(DWORD));
    entry->Draw(&dc, rect);
    CHECK(alpha(6,6) == 229 && alpha(5,5) == 0);
    cache.Clear();
    CHECK(!cache.IsCached(CSize(12,12)));
    ::SelectObject(dc.GetSafeHdc(), old);
    CHECK(::DeleteObject(output));
    renderer.CleanUp();
    CHECK(!renderer.IsValid());
}

void toolbarImages() {
    void* data;
    auto image = bitmap(4, 2, 32, &data);
    auto* pixels = static_cast<DWORD*>(data);
    for (int i = 0; i < 8; ++i) pixels[i] = i % 4 < 2 ? 0xffff0000 : 0x80000080;
    CMFCToolBarImages strip;
    CHECK(!strip.SmoothResize(2.0));
    strip.SetImageSize(CSize(2,2));
    CHECK(strip.AddImage(image, TRUE) >= 0);
    CHECK(::DeleteObject(image));
    CHECK(strip.GetCount() == 2 && !strip.SmoothResize(0.0));
    CHECK(strip.SmoothResize(1.0) && strip.SmoothResize(2.0));
    CHECK(strip.GetScale() == 2.0 && strip.GetCount() == 2);
    BITMAP bmp{};
    CHECK(::GetObjectW(strip.GetImageWell(), sizeof(bmp), &bmp) && bmp.bmBits);
    CHECK(bmp.bmWidth == 8 && bmp.bmHeight == 4 && bmp.bmBitsPixel == 32);
    pixels = static_cast<DWORD*>(bmp.bmBits);
    for (int i = 0; i < 32; ++i) {
        DWORD pixel = pixels[i];
        if (i % 8 < 4) CHECK(!(pixel & 0xffff) && (pixel >> 24) >= 254);
        else CHECK(!(pixel & 0x00ffff00) && (pixel >> 24) >= 127 && (pixel >> 24) <= 128);
    }
    CHECK(strip.SmoothResize(0.5) && strip.GetImageSize().cx == 2);
    CHECK(strip.GrayImages(100));
    CHECK(::GetObjectW(strip.GetImageWell(), sizeof(bmp), &bmp) && bmp.bmBits);
    ::GdiFlush();
    auto pixel = *static_cast<DWORD*>(bmp.bmBits);
    CHECK(GetRValue(pixel) == GetGValue(pixel) && GetRValue(pixel) == GetBValue(pixel));

    CMFCToolBarImages legacy;
    legacy.SetImageSize(CSize(2,2));
    image = bitmap(2,2,24,&data);
    const BYTE rows[] = {0, 0, 255, 0, 255, 0, 0, 0, 255, 0, 0, 255, 255, 255, 0, 0};
    std::memcpy(data, rows, sizeof(rows));
    CHECK(legacy.AddImage(image, TRUE) >= 0);
    CHECK(::DeleteObject(image));
    legacy.SetTransparentColor(RGB(255,0,0));
    HBITMAP mask = legacy.GetMask(0);
    CHECK(mask && ::GetObjectW(mask, sizeof(bmp), &bmp) && bmp.bmBitsPixel == 1);
    CHECK(::DeleteObject(mask));
    CHECK(legacy.Mirror() && legacy.MirrorVert());
    CHECK(legacy.ConvertTo32Bits(RGB(255,0,0)));
    CHECK(::GetObjectW(legacy.GetImageWell(), sizeof(bmp), &bmp) && bmp.bmBitsPixel == 32);
}
} // namespace

int main() {
    CHECK(AfxWinInit(::GetModuleHandleW(nullptr), nullptr, ::GetCommandLineW(), SW_SHOWNORMAL));
    shadows();
    toolbarImages();
    std::puts("Feature Pack shadow drawing, bitmap cache and toolbar image transformations passed");
}
