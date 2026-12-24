// CMFCToolBarImages — OpenMFC implementation.

#define OPENMFC_APPCORE_IMPL

#include "detail/GdicoreSupport.h"
#include "detail/CMFCToolBarImagesSupport.h"
#include "ToolBarGlobals.h"

#include <array>
#include <atomic>
#include <climits>
#include <cmath>
#include <memory>
#include <string>
#include <type_traits>
#include <utility>
#include "detail/ClassTables.h"

#undef TI_OFF_INT
#undef TI_OFF_ULONG
#undef TI_OFF_BOOL
#undef TI_OFF_PTR
#undef TI_OFF_8
#undef TI_OFF_DBL

using openmfc::detail::toolbar::Global;

extern "C" HINSTANCE MS_ABI impl__AfxFindResourceHandle__YAPEAUHINSTANCE____PEB_W0_Z(const wchar_t*, const wchar_t*);
extern "C" BOOL MS_ABI impl__Load_CPngImage__QEAAHPEB_WPEAUHINSTANCE_____Z(void*, const wchar_t*, HINSTANCE);
extern "C" void MS_ABI impl__AfxThrowInvalidArgException__YAXXZ();
extern "C" void* MS_ABI impl___0CDrawingManager__QEAA_AEAVCDC___Z(void*, void*);
extern "C" void MS_ABI impl___1CDrawingManager__UEAA_XZ(void*);
extern "C" int MS_ABI impl__GrayRect_CDrawingManager__QEAAHVCRect__HKK_Z(void*, CRect*, int, unsigned long, unsigned long);
extern "C" int MS_ABI impl__PreMultiplyAlpha_CMFCToolBarImages__SAHPEAUHBITMAP____H_Z(HBITMAP, int);
extern "C" unsigned long MS_ABI impl__MapToSysColor_CMFCToolBarImages__SAKKH_Z(unsigned long, int);

extern "C" CGdiObject* MS_ABI impl__FromHandle_CGdiObject__SAPEAV1_PEAX_Z(HGDIOBJ);
extern "C" std::int32_t impl__m_bIsDrawOnGlass_CMFCToolBarImages__2HA;
extern "C" std::int32_t impl__m_bMultiThreaded_CMFCToolBarImages__2HA;
extern "C" std::uint8_t impl__m_nDisabledImageAlpha_CMFCToolBarImages__1EA;

BOOL CMFCToolBarImages::m_bDisableTrueColorAlpha = TRUE;
BOOL CMFCToolBarImages::m_bIsDrawOnGlass = FALSE;
BOOL CMFCToolBarImages::m_bMultiThreaded = FALSE;
BOOL CMFCToolBarImages::m_bIsRTL = FALSE;
BYTE CMFCToolBarImages::m_nDisabledImageAlpha = 127;
BYTE CMFCToolBarImages::m_nFadedImageAlpha = 150;

// ---------------------------------------------------------------------------
// Bitmaps
// ---------------------------------------------------------------------------

namespace {
using OwnedBitmap = std::unique_ptr<std::remove_pointer_t<HBITMAP>, decltype(&::DeleteObject)>;
using MemoryDC = std::unique_ptr<std::remove_pointer_t<HDC>, decltype(&::DeleteDC)>;

// A memory DC with a bitmap selected as long as the object lives.
class BitmapDC {
public:
    explicit BitmapDC(HBITMAP bitmap) : dc(::CreateCompatibleDC(nullptr)) {
        if (dc) previous = ::SelectObject(dc, bitmap);
    }
    ~BitmapDC() {
        if (previous) ::SelectObject(dc, previous);
        if (dc) ::DeleteDC(dc);
    }
    BitmapDC(const BitmapDC&) = delete;
    BitmapDC& operator=(const BitmapDC&) = delete;

    operator HDC() const { return dc; }
    bool IsReady() const { return previous != nullptr; }

private:
    HDC dc;
    HGDIOBJ previous = nullptr;
};

// The library does not link with msimg32.
template<class Function>
Function* ImagingFunction(const char* name) {
    static const HMODULE module = ::LoadLibraryW(L"msimg32.dll");
    return module ? reinterpret_cast<Function*>(::GetProcAddress(module, name)) : nullptr;
}

BOOL CopyTransparent(HDC dest, const CRect& bounds, HDC source, const CRect& part, COLORREF key) {
    static auto* const copy = ImagingFunction<decltype(::TransparentBlt)>("TransparentBlt");
    return copy && copy(dest, bounds.left, bounds.top, bounds.Width(), bounds.Height(), source,
                        part.left, part.top, part.Width(), part.Height(), key);
}

decltype(::AlphaBlend)* AlphaBlendFunction() {
    static auto* const blend = ImagingFunction<decltype(::AlphaBlend)>("AlphaBlend");
    return blend;
}

BOOL BlendImage(HDC dest, const CRect& bounds, HDC source, const CRect& part, BYTE alpha) {
    const BLENDFUNCTION function{AC_SRC_OVER, 0, alpha, AC_SRC_ALPHA};
    auto* const blend = AlphaBlendFunction();
    return blend && blend(dest, bounds.left, bounds.top, bounds.Width(), bounds.Height(), source,
                          part.left, part.top, part.Width(), part.Height(), function);
}

OwnedBitmap NoBitmap() { return {nullptr, &::DeleteObject}; }

CSize BitmapSize(HBITMAP bitmap) {
    BITMAP info{};
    return bitmap && ::GetObjectW(bitmap, sizeof(info), &info) ? CSize(info.bmWidth, info.bmHeight) : CSize(0, 0);
}

int BitmapDepth(HBITMAP bitmap) {
    BITMAP info{};
    return bitmap && ::GetObjectW(bitmap, sizeof(info), &info) ? info.bmBitsPixel : 0;
}

OwnedBitmap CreateImageBitmap(int width, int height, WORD bits, void** pixels) {
    BITMAPINFO info{};
    info.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    info.bmiHeader.biWidth = width;
    info.bmiHeader.biHeight = -height;
    info.bmiHeader.biPlanes = 1;
    info.bmiHeader.biBitCount = bits;
    return {::CreateDIBSection(nullptr, &info, DIB_RGB_COLORS, pixels, nullptr, 0), &::DeleteObject};
}

OwnedBitmap CreateScreenBitmap(int width, int height) {
    const HDC screen = ::GetDC(nullptr);
    OwnedBitmap bitmap(::CreateCompatibleBitmap(screen, width, height), &::DeleteObject);
    ::ReleaseDC(nullptr, screen);
    return bitmap;
}

// A new bitmap of the kind of an existing one: a DIB section keeps its depth and colors.
OwnedBitmap CreateSimilarBitmap(HBITMAP model, int width, int height) {
    const BitmapDC source(model);
    return {source.IsReady() ? ::CreateCompatibleBitmap(source, width, height) : nullptr, &::DeleteObject};
}

OwnedBitmap CopyBitmap(HBITMAP bitmap) {
    const CSize size = BitmapSize(bitmap);
    if (size.cx <= 0 || size.cy <= 0) return NoBitmap();
    auto copy = CreateSimilarBitmap(bitmap, size.cx, size.cy);
    const BitmapDC source(bitmap), target(copy.get());
    if (!source.IsReady() || !target.IsReady()) return NoBitmap();
    ::BitBlt(target, 0, 0, size.cx, size.cy, source, 0, 0, SRCCOPY);
    return copy;
}

DWORD DibColor(COLORREF color) {
    return (DWORD(GetRValue(color)) << 16) | (DWORD(GetGValue(color)) << 8) | GetBValue(color);
}

// A part of a bitmap with 32 bits per pixel. Opaque pixels get full alpha,
// pixels of the key color become transparent.
OwnedBitmap CopyWithAlpha(HDC source, const CRect& part, COLORREF key) {
    void* bits = nullptr;
    auto copy = CreateImageBitmap(part.Width(), part.Height(), 32, &bits);
    if (!copy) return copy;
    {
        const BitmapDC target(copy.get());
        if (!target.IsReady() || !::BitBlt(target, 0, 0, part.Width(), part.Height(), source, part.left, part.top, SRCCOPY))
            return NoBitmap();
    }
    ::GdiFlush();
    auto* pixels = static_cast<DWORD*>(bits);
    const DWORD transparent = DibColor(key);
    for (size_t i = 0, count = size_t(part.Width()) * part.Height(); i < count; ++i) {
        const DWORD color = pixels[i] & 0xffffff;
        pixels[i] = key != CLR_INVALID && color == transparent ? 0 : color | 0xff000000;
    }
    return copy;
}

OwnedBitmap CopyWithAlpha(HBITMAP bitmap, COLORREF key) {
    const BitmapDC source(bitmap);
    return source.IsReady() ? CopyWithAlpha(source, CRect(CPoint(0, 0), BitmapSize(bitmap)), key) : NoBitmap();
}

OwnedBitmap CopyCell(HBITMAP well, CSize size, int index, bool alpha) {
    void* pixels = nullptr;
    auto cell = CreateImageBitmap(size.cx, size.cy, alpha ? 32 : 24, &pixels);
    const BitmapDC source(well), target(cell.get());
    if (!source.IsReady() || !target.IsReady() ||
        !::BitBlt(target, 0, 0, size.cx, size.cy, source, index * size.cx, 0, SRCCOPY)) return NoBitmap();
    return cell;
}

OwnedBitmap CellWithAlpha(HBITMAP well, CSize size, int index, bool hasAlpha, COLORREF key) {
    if (hasAlpha) return CopyCell(well, size, index, true);
    const BitmapDC source(well);
    return source.IsReady() ? CopyWithAlpha(source, CRect(CPoint(index * size.cx, 0), size), key) : NoBitmap();
}

bool WriteFileBytes(HANDLE file, const void* bytes, DWORD count) {
    DWORD written = 0;
    return ::WriteFile(file, bytes, count, &written, nullptr) && written == count;
}

BOOL SaveImageBitmap(HBITMAP bitmap, const wchar_t* path) {
    BITMAP image{};
    if (!::GetObjectW(bitmap, sizeof(image), &image) || image.bmWidth <= 0 || image.bmHeight <= 0) return FALSE;
    const WORD depth = image.bmBitsPixel * image.bmPlanes;
    const DWORD colors = depth <= 8 ? 1u << depth : 0;
    constexpr DWORD header = sizeof(BITMAPFILEHEADER) + sizeof(BITMAPINFOHEADER);
    const DWORD pixelsOffset = header + colors * sizeof(RGBQUAD);
    const uint64_t stride = (uint64_t(image.bmWidth) * depth + 31) / 32 * 4;
    const uint64_t size = stride * image.bmHeight;
    if (!stride || size > MAXDWORD - pixelsOffset) return FALSE;

    struct BitmapInfoWithPalette {
        BITMAPINFOHEADER header;
        RGBQUAD palette[256];
    } info{};
    info.header.biSize = sizeof(info.header);
    info.header.biWidth = image.bmWidth;
    info.header.biHeight = image.bmHeight;
    info.header.biPlanes = 1;
    info.header.biBitCount = depth;
    info.header.biSizeImage = static_cast<DWORD>(size);
    std::vector<BYTE> pixels(static_cast<size_t>(size));
    const MemoryDC dc(::CreateCompatibleDC(nullptr), &::DeleteDC);
    if (!dc || ::GetDIBits(dc.get(), bitmap, 0, image.bmHeight, pixels.data(),
                         reinterpret_cast<BITMAPINFO*>(&info), DIB_RGB_COLORS) != image.bmHeight)
        return FALSE;

    BITMAPFILEHEADER fileHeader{};
    fileHeader.bfType = 0x4d42;
    fileHeader.bfSize = pixelsOffset + static_cast<DWORD>(size);
    fileHeader.bfOffBits = pixelsOffset;
    const DWORD pathCapacity = ::GetFullPathNameW(path, 0, nullptr, nullptr);
    if (!pathCapacity) return FALSE;
    std::wstring target(pathCapacity, L'\0');
    const DWORD pathLength = ::GetFullPathNameW(path, pathCapacity, target.data(), nullptr);
    if (!pathLength || pathLength >= pathCapacity) return FALSE;
    target.resize(pathLength);
    const auto separator = target.find_last_of(L"\\/");
    const std::wstring directory = separator == std::wstring::npos ? L"" : target.substr(0, separator + 1);
    static std::atomic<unsigned long> sequence{};
    std::wstring temporary;
    HANDLE file = INVALID_HANDLE_VALUE;
    for (int tries = 0; tries < 16; ++tries) {
        temporary = directory + L"openmfc-" + std::to_wstring(::GetCurrentProcessId()) +
            L"-" + std::to_wstring(++sequence) + L".tmp";
        file = ::CreateFileW(temporary.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_NEW, FILE_ATTRIBUTE_NORMAL, nullptr);
        if (file != INVALID_HANDLE_VALUE) break;
        const DWORD error = ::GetLastError();
        if (error != ERROR_FILE_EXISTS && error != ERROR_ALREADY_EXISTS) return FALSE;
    }
    if (file == INVALID_HANDLE_VALUE) return FALSE;
    const bool complete = WriteFileBytes(file, &fileHeader, sizeof(fileHeader)) &&
        WriteFileBytes(file, &info, sizeof(info.header) + colors * sizeof(RGBQUAD)) &&
        WriteFileBytes(file, pixels.data(), static_cast<DWORD>(size)) &&
        ::FlushFileBuffers(file);
    ::CloseHandle(file);
    if (complete && ::MoveFileExW(temporary.c_str(), target.c_str(), MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH))
        return TRUE;
    ::DeleteFileW(temporary.c_str());
    return FALSE;
}

struct RowSpan {
    BYTE* bits;
    int stride, width, height;
    BYTE* Row(int y) const { return bits + static_cast<ptrdiff_t>(stride) * y; }
};

// The pixels of a DIB section with 32 bits per pixel.
bool GetAlphaPixels(HBITMAP bitmap, RowSpan& pixels) {
    DIBSECTION section{};
    if (!bitmap || ::GetObjectW(bitmap, sizeof(section), &section) != sizeof(section) ||
        section.dsBm.bmBitsPixel != 32 || !section.dsBm.bmBits) return false;
    ::GdiFlush();
    pixels = {static_cast<BYTE*>(section.dsBm.bmBits), section.dsBm.bmWidthBytes,
              section.dsBm.bmWidth, section.dsBm.bmHeight};
    return true;
}

std::vector<BYTE> TakeAlpha(HBITMAP bitmap) {
    std::vector<BYTE> alpha;
    RowSpan pixels{};
    if (GetAlphaPixels(bitmap, pixels))
        for (int y = 0; y < pixels.height; ++y)
            for (int x = 0; x < pixels.width; ++x) alpha.push_back(std::exchange(pixels.Row(y)[4 * x + 3], BYTE(0)));
    return alpha;
}

void RestoreAlpha(HBITMAP bitmap, const std::vector<BYTE>& alpha) {
    RowSpan pixels{};
    if (!GetAlphaPixels(bitmap, pixels)) return;
    auto value = alpha.begin();
    for (int y = 0; y < pixels.height; ++y)
        for (int x = 0; x < pixels.width && value != alpha.end(); ++x) pixels.Row(y)[4 * x + 3] = *value++;
}

// Premultiplied colors are never larger than their alpha.
bool IsPremultiplied(const RowSpan& pixels) {
    for (int y = 0; y < pixels.height; ++y) {
        const BYTE* p = pixels.Row(y);
        for (int x = 0; x < pixels.width; ++x, p += 4)
            if (p[0] > p[3] || p[1] > p[3] || p[2] > p[3]) return false;
    }
    return true;
}

// A copy with other colors. The alpha values stay as they are.
template<class Function>
OwnedBitmap MapPixels(HBITMAP bitmap, Function map) {
    auto mapped = CopyBitmap(bitmap);
    RowSpan pixels{};
    if (GetAlphaPixels(mapped.get(), pixels)) {
        for (int y = 0; y < pixels.height; ++y) {
            BYTE* p = pixels.Row(y);
            for (int x = 0; x < pixels.width; ++x, p += 4) {
                const COLORREF color = RGB(p[2], p[1], p[0]), result = map(color);
                p[2] = GetRValue(result);
                p[1] = GetGValue(result);
                p[0] = GetBValue(result);
            }
        }
        return mapped;
    }
    const BitmapDC source(bitmap), target(mapped.get());
    if (!source.IsReady() || !target.IsReady()) return NoBitmap();
    const CSize size = BitmapSize(bitmap);
    for (int y = 0; y < size.cy; ++y) {
        for (int x = 0; x < size.cx; ++x) {
            const COLORREF color = ::GetPixel(source, x, y), result = map(color);
            if (result != color) ::SetPixel(target, x, y, result);
        }
    }
    return mapped;
}

OwnedBitmap MapColors(HBITMAP bitmap, COLORREF from, COLORREF to, BOOL rgbQuad) {
    return MapPixels(bitmap, [=](COLORREF color) -> COLORREF {
        if (from == CLR_INVALID) return impl__MapToSysColor_CMFCToolBarImages__SAKKH_Z(color, rgbQuad);
        return color == from ? to : color;
    });
}

// A bitmap of more than 256 colors has no palette that LoadImage could map.
void MapTrueColors(OwnedBitmap& bitmap) {
    const int depth = BitmapDepth(bitmap.get());
    if (depth <= 8 || depth >= 32) return;
    if (auto mapped = MapColors(bitmap.get(), CLR_INVALID, CLR_INVALID, FALSE)) bitmap = std::move(mapped);
}

// PNG images come with premultiplied colors; those of bitmaps are straight.
OwnedBitmap LoadImageResource(const wchar_t* name, HINSTANCE& module, BOOL mapColors, BOOL checkPremultiplied) {
    CBitmap png;
    const auto pngModule = module ? module :
        impl__AfxFindResourceHandle__YAPEAUHINSTANCE____PEB_W0_Z(name, L"PNG");
    if (pngModule && impl__Load_CPngImage__QEAAHPEB_WPEAUHINSTANCE_____Z(&png, name, pngModule)) {
        module = pngModule;
        return {static_cast<HBITMAP>(png.Detach()), &::DeleteObject};
    }
    if (!module) module = impl__AfxFindResourceHandle__YAPEAUHINSTANCE____PEB_W0_Z(name, RT_BITMAP);
    const UINT flags = LR_CREATEDIBSECTION | (mapColors ? LR_LOADMAP3DCOLORS : 0);
    OwnedBitmap bitmap(static_cast<HBITMAP>(::LoadImageW(module, name, IMAGE_BITMAP, 0, 0, flags)), &::DeleteObject);
    impl__PreMultiplyAlpha_CMFCToolBarImages__SAHPEAUHBITMAP____H_Z(bitmap.get(), checkPremultiplied);
    return bitmap;
}

// Both DDBs and DIBs can be mirrored in place. GetBitmapBits keeps palette
// indices intact, including packed 1- and 4-bit pixels.
BOOL MirrorCells(HBITMAP bitmap, int span, bool vertical) {
    if (!bitmap) return TRUE;
    BITMAP bmp{};
    if (span <= 0 || !::GetObjectW(bitmap, sizeof(bmp), &bmp) || bmp.bmPlanes != 1) return FALSE;
    const int stride = bmp.bmWidthBytes;
    const int depth = bmp.bmBitsPixel;
    if (!stride || !depth || bmp.bmHeight > INT_MAX / stride) return FALSE;
    // Bitmaps for the screen have no pixels in memory.
    if (depth == 32 && !bmp.bmBits) return FALSE;
    const int length = stride * bmp.bmHeight;
    ::GdiFlush();
    auto* bits = static_cast<BYTE*>(bmp.bmBits);
    std::vector<BYTE> storage;
    if (!bits) {
        storage.resize(length);
        bits = storage.data();
        if (::GetBitmapBits(bitmap, length, bits) != length) return FALSE;
    }
    if (vertical) {
        // Images are counted from the top. The last row comes first in a palette bitmap in memory.
        const int rest = depth <= 8 && bmp.bmBits ? bmp.bmHeight % span : 0;
        for (int first = rest; first <= bmp.bmHeight - span; first += span) {
            for (int y = 0; y < span / 2; ++y) {
                auto* top = bits + stride * (first + y);
                auto* bottom = bits + stride * (first + span - 1 - y);
                std::swap_ranges(top, top + stride, bottom);
            }
        }
    } else {
        for (int y = 0; y < bmp.bmHeight; ++y) {
            auto* row = bits + stride * y;
            for (int first = 0; first <= bmp.bmWidth - span; first += span) {
                for (int x = 0; x < span / 2; ++x) {
                    const int a = first + x, b = first + span - x - 1;
                    if (depth >= 8) {
                        const int bytes = depth / 8;
                        std::swap_ranges(row + a * bytes, row + (a + 1) * bytes, row + b * bytes);
                    } else {
                        const int lo = 8 - depth - a * depth % 8;
                        const int hi = 8 - depth - b * depth % 8;
                        BYTE& l = row[a * depth / 8];
                        BYTE& r = row[b * depth / 8];
                        const int diff = ((l >> lo) ^ (r >> hi)) & ((1 << depth) - 1);
                        l ^= static_cast<BYTE>(diff << lo);
                        r ^= static_cast<BYTE>(diff << hi);
                    }
                }
            }
        }
    }
    return bmp.bmBits || ::SetBitmapBits(bitmap, length, bits) == length;
}

void GrayPixels(HDC dc, CRect rect, int percent, COLORREF key) {
    CDC target;
    target.m_hDC = target.m_hAttribDC = dc;
    alignas(void*) unsigned char manager[64];
    impl___0CDrawingManager__QEAA_AEAVCDC___Z(manager, &target);
    impl__GrayRect_CDrawingManager__QEAAHVCRect__HKK_Z(manager, &rect, percent, key, CLR_INVALID);
    impl___1CDrawingManager__UEAA_XZ(manager);
    target.m_hDC = target.m_hAttribDC = nullptr;
}
} // namespace

// ---------------------------------------------------------------------------
// Construction and the image well
// ---------------------------------------------------------------------------

// Symbol: ??0CMFCToolBarImages@@QEAA@XZ
CMFCToolBarImages::CMFCToolBarImages() {
    InitMembers(FALSE);
}
// Symbol: ??0CMFCToolBarImages@@QEAA@H@Z
CMFCToolBarImages::CMFCToolBarImages(BOOL delayInit) {
    InitMembers(delayInit);
}
// Symbol: ??1CMFCToolBarImages@@UEAA@XZ
CMFCToolBarImages::~CMFCToolBarImages() {
    ReleaseImageWell();
}

void CMFCToolBarImages::InitMembers(BOOL delayInit) {
    m_iCount = m_nBitsPerPixel = m_nGrayImageLuminancePercentage = m_nLightPercentage = 0;
    m_bInitialized = m_bUserImagesList = m_bModified = m_bStretch = FALSE;
    m_bReadOnly = m_bIsTemporary = m_bFadeInactive = m_bIsGray = FALSE;
    m_bMapTo3DColors = m_bAlwaysLight = m_bAutoCheckPremlt = m_bCreateMonoDC = FALSE;
    m_sizeImage = m_sizeImageOriginal = m_sizeImageDest = CSize(0, 0);
    m_rectLastDraw.SetRectEmpty();
    m_rectSubImage.SetRectEmpty();
    m_hbmImageWell = m_hbmImageLight = m_hbmImageShadow = nullptr;
    m_pBmpOriginal = nullptr;
    m_clrTransparent = m_clrTransparentOriginal = m_clrImageShadow = CLR_INVALID;
    m_dblScale = 1;
    if (!delayInit) Initialize();
}

// Symbol: ?Initialize@CMFCToolBarImages@@QEAAXXZ
void CMFCToolBarImages::Initialize() {
    if (m_bInitialized) return;
    m_sizeImage = CSize(16, 15);
    m_clrTransparent = m_clrTransparentOriginal = CLR_INVALID;
    m_nLightPercentage = 130;
    m_bMapTo3DColors = m_bCreateMonoDC = TRUE;
    // The library has image lists of its own that are constructed while it loads.
    // They must not set up the global data that early.
    const auto& global = *reinterpret_cast<const openmfc::detail::toolbar::GlobalData*>(impl__afxGlobalData__3UAFX_GLOBAL_DATA__A);
    m_clrImageShadow = global.initialized ? global.clrBtnShadow : ::GetSysColor(COLOR_BTNSHADOW);
    m_bInitialized = TRUE;
}

// Symbol: ?CommonInit@CMFCToolBarImages@@QEAAXH@Z
void CMFCToolBarImages::CommonInit(BOOL delayInit) {
    ReleaseImageWell();
    ClearResources();
    m_strUDLPath.Empty();
    if (delayInit) {
        m_bInitialized = FALSE;
        m_iCount = m_nBitsPerPixel = 0;
    } else {
        InitMembers(FALSE);
    }
}

void CMFCToolBarImages::ReleaseImageWell() {
    if (!m_bIsTemporary) {
        if (m_hbmImageWell) ::DeleteObject(m_hbmImageWell);
        if (m_hbmImageLight) ::DeleteObject(m_hbmImageLight);
        if (m_hbmImageShadow) ::DeleteObject(m_hbmImageShadow);
    }
    m_hbmImageWell = m_hbmImageLight = m_hbmImageShadow = nullptr;
}

void CMFCToolBarImages::ClearResources() {
    m_lstOrigResIds.RemoveAll();
    m_lstOrigResInstances.RemoveAll();
    m_mapOrigResOffsets.Clear();
}

// Symbol: ?Clear@CMFCToolBarImages@@QEAAXXZ
void CMFCToolBarImages::Clear() {
    if (m_bIsTemporary) return;
    ReleaseImageWell();
    ClearResources();
    m_strUDLPath.Empty();
    m_iCount = m_nBitsPerPixel = m_nGrayImageLuminancePercentage = 0;
    m_bUserImagesList = m_bModified = m_bIsGray = FALSE;
    if (m_dblScale != 1) {
        m_sizeImage = m_sizeImageOriginal;
        m_sizeImageOriginal = CSize(0, 0);
        m_dblScale = 1;
    }
}

int CMFCToolBarImages::GetCount() const { return m_iCount; }
BOOL CMFCToolBarImages::IsValid() const { return m_hbmImageWell != nullptr; }
int CMFCToolBarImages::GetResourceOffset(UINT id) const { return m_mapOrigResOffsets.Lookup(id); }

void CMFCToolBarImages::SetImageSize(SIZE size, BOOL updateCount) {
    m_sizeImage = CSize(size.cx, size.cy);
    if (updateCount) m_iCount = size.cx > 0 ? BitmapSize(m_hbmImageWell).cx / size.cx : 0;
}

COLORREF CMFCToolBarImages::SetTransparentColor(COLORREF color) {
    return std::exchange(m_clrTransparent, color);
}

namespace {
// A temporary list borrows the well of another list. The new bitmap is its own.
struct ImageWell {
    HBITMAP& well;
    BOOL& borrowed;

    void Replace(OwnedBitmap bitmap) {
        if (well && !borrowed) ::DeleteObject(well);
        borrowed = FALSE;
        well = bitmap.release();
    }
};
}

// Symbol: ?UpdateCount@CMFCToolBarImages@@IEAAXXZ
extern "C" void MS_ABI impl__UpdateCount_CMFCToolBarImages__IEAAXXZ(CMFCToolBarImages* pThis) {
    if (pThis) pThis->SetImageSize(pThis->GetImageSize(), TRUE);
}

// The library keeps no lighter or shadowed copies of the images: drawing derives everything from the well.
// Symbol: ?UpdateInternalImage@CMFCToolBarImages@@IEAAHH@Z
extern "C" int MS_ABI impl__UpdateInternalImage_CMFCToolBarImages__IEAAHH_Z(
    CMFCToolBarImages* pThis, int nIndex) {
    return pThis != nullptr;
}

// Appends a strip of images to the right and returns the index of its last image. The height of the
// first strip is kept; vertical strips are a single row of high images.
int CMFCToolBarImages::StoreImageStrip(HBITMAP bitmap, BOOL append, const CSize* cellSize) {
    const CSize added = BitmapSize(bitmap);
    if (m_bIsTemporary || added.cx <= 0 || added.cy <= 0) return -1;
    if (cellSize) m_sizeImage = *cellSize;

    auto stored = NoBitmap();
    if (append && m_hbmImageWell) {
        const CSize old = BitmapSize(m_hbmImageWell);
        if (old.cx > INT_MAX - added.cx) return -1;
        stored = CreateSimilarBitmap(m_hbmImageWell, old.cx + added.cx, old.cy);
        const BitmapDC target(stored.get()), first(m_hbmImageWell), second(bitmap);
        if (!target.IsReady() || !first.IsReady() || !second.IsReady()) return -1;
        ::BitBlt(target, 0, 0, old.cx, old.cy, first, 0, 0, SRCCOPY);
        ::BitBlt(target, old.cx, 0, added.cx, old.cy, second, 0, 0, SRCCOPY);
    } else {
        stored = CopyBitmap(bitmap);
    }
    if (!stored) return -1;
    ReleaseImageWell();
    m_hbmImageWell = stored.release();
    SetImageSize(m_sizeImage, TRUE);
    return m_iCount - 1;
}

// Symbol: ?AddImage@CMFCToolBarImages@@QEAAHPEAUHBITMAP__@@H@Z
int CMFCToolBarImages::AddImage(HBITMAP hBitmap, BOOL setDepth) {
    if (m_bIsTemporary || !BitmapDepth(hBitmap)) return -1;
    const int index = StoreImageStrip(hBitmap, TRUE);
    if (setDepth) m_nBitsPerPixel = BitmapDepth(hBitmap);
    m_bModified = TRUE;
    return index;
}

// Symbol: ?AddImage@CMFCToolBarImages@@QEAAHAEBV1@H@Z
int CMFCToolBarImages::AddImage(const CMFCToolBarImages& images, int sourceIndex) {
    if (m_bIsTemporary || !images.m_hbmImageWell || sourceIndex < 0 || sourceIndex >= images.m_iCount) return -1;
    const CSize size = images.m_sizeImage;
    const CSize old = BitmapSize(m_hbmImageWell);
    const int height = m_hbmImageWell ? old.cy : size.cy;
    if (size.cx <= 0 || height <= 0 || old.cx > INT_MAX - size.cx) return -1;

    auto stored = m_hbmImageWell ? CreateSimilarBitmap(m_hbmImageWell, old.cx + size.cx, height)
                                 : CreateScreenBitmap(size.cx, height);
    {
        const BitmapDC target(stored.get()), source(images.m_hbmImageWell);
        if (!target.IsReady() || !source.IsReady()) return -1;
        if (m_hbmImageWell) {
            const BitmapDC first(m_hbmImageWell);
            ::BitBlt(target, 0, 0, old.cx, height, first, 0, 0, SRCCOPY);
        }
        ::BitBlt(target, old.cx, 0, size.cx, size.cy, source, sourceIndex * size.cx, 0, SRCCOPY);
    }
    m_nBitsPerPixel = images.m_nBitsPerPixel;
    m_clrTransparent = images.m_clrTransparent;
    ReleaseImageWell();
    m_hbmImageWell = stored.release();
    SetImageSize(size, TRUE);
    m_bModified = TRUE;
    return m_iCount - 1;
}

// Symbol: ?AddIcon@CMFCToolBarImages@@QEAAHPEAUHICON__@@H@Z
int CMFCToolBarImages::AddIcon(HICON icon, BOOL alphaBlend) {
    if (m_bIsTemporary || m_sizeImage.cx <= 0 || m_sizeImage.cy <= 0) return -1;
    const CRect bounds(CPoint(0, 0), m_sizeImage);
    void* pixels = nullptr;
    const auto image = alphaBlend ? CreateImageBitmap(bounds.Width(), bounds.Height(), 32, &pixels)
                                  : CreateScreenBitmap(bounds.Width(), bounds.Height());
    {
        const BitmapDC canvas(image.get());
        if (!canvas.IsReady()) return -1;
        if (!alphaBlend) ::FillRect(canvas, bounds, static_cast<HBRUSH>(Global().brBtnFace.m_hObject));
        if (icon) ::DrawIconEx(canvas, 0, 0, icon, 0, 0, 0, nullptr, DI_NORMAL);
    }
    if (alphaBlend) impl__PreMultiplyAlpha_CMFCToolBarImages__SAHPEAUHBITMAP____H_Z(image.get(), m_bAutoCheckPremlt);
    return AddImage(image.get(), alphaBlend);
}


namespace {
// Operations that the class declaration of this library does not list.
class ImageOperations : public CMFCToolBarImages {
public:
    static ImageOperations& Of(CMFCToolBarImages& images) { return static_cast<ImageOperations&>(images); }

    // Loads images without a record of the resource.
    BOOL ReadResource(const wchar_t* name, HINSTANCE& module, BOOL append);

    BOOL UpdateImage(int index, HBITMAP bitmap) {
        if (!m_bUserImagesList || m_bIsTemporary) return FALSE;
        {
            const BitmapDC target(m_hbmImageWell), source(bitmap);
            if (target.IsReady() && source.IsReady())
                ::BitBlt(target, index * m_sizeImage.cx, 0, m_sizeImage.cx, m_sizeImage.cy, source, 0, 0, SRCCOPY);
        }
        return m_bModified = TRUE;
    }

    void SetSingleImage() {
        if (m_hbmImageWell) SetImageSize(BitmapSize(m_hbmImageWell), TRUE);
    }

    // The copy can be drawn as long as this list exists.
    void CopyTemp(CMFCToolBarImages& destination) const {
        auto& copy = Of(destination);
        if (this == &copy) return;
        copy.Clear();
        copy.m_bIsTemporary = TRUE;
        copy.m_hbmImageWell = m_hbmImageWell;
        copy.m_hbmImageLight = copy.m_hbmImageShadow = nullptr;
        copy.m_iCount = m_iCount;
        copy.m_nBitsPerPixel = m_nBitsPerPixel;
        copy.m_sizeImage = m_sizeImage;
        copy.m_sizeImageDest = m_sizeImageDest;
        copy.m_bUserImagesList = m_bUserImagesList;
        copy.m_bReadOnly = TRUE;
    }

    BOOL MapTo3dColors(BOOL rgbQuad, COLORREF from, COLORREF to) {
        auto mapped = Mapped(m_hbmImageWell, rgbQuad, from, to);
        if (!mapped) return FALSE;
        ImageWell{m_hbmImageWell, m_bIsTemporary}.Replace(std::move(mapped));
        return TRUE;
    }

    static OwnedBitmap Mapped(HBITMAP bitmap, BOOL rgbQuad, COLORREF from, COLORREF to) {
        if (!bitmap || (from != CLR_INVALID && to == CLR_INVALID)) return NoBitmap();
        return MapColors(bitmap, from, to, rgbQuad);
    }

    BOOL CreateFromImageList(const CImageList& list) {
        IMAGEINFO info{};
        const HIMAGELIST source = list.GetSafeHandle();
        const int count = source ? ::ImageList_GetImageCount(source) : 0;
        if (count <= 0 || !::ImageList_GetImageInfo(source, 0, &info)) return FALSE;
        Clear();
        const CSize size(info.rcImage.right - info.rcImage.left, info.rcImage.bottom - info.rcImage.top);
        m_sizeImage = size;
        for (int i = 0; i < count; ++i) {
            const HICON icon = ::ImageList_GetIcon(source, i, ILD_NORMAL);
            AddIcon(icon);
            ::DestroyIcon(icon);
        }
        return TRUE;
    }

    BOOL PreMultiply(HBITMAP bitmap) const {
        return impl__PreMultiplyAlpha_CMFCToolBarImages__SAHPEAUHBITMAP____H_Z(bitmap, m_bAutoCheckPremlt);
    }
};
}

// Symbol: ?UpdateImage@CMFCToolBarImages@@QEAAHHPEAUHBITMAP__@@@Z
extern "C" int MS_ABI impl__UpdateImage_CMFCToolBarImages__QEAAHHPEAUHBITMAP_____Z(
    CMFCToolBarImages* pThis, int iImage, HBITMAP hbmp) {
    return pThis && ImageOperations::Of(*pThis).UpdateImage(iImage, hbmp);
}
// Symbol: ?SetSingleImage@CMFCToolBarImages@@QEAAXXZ
extern "C" void MS_ABI impl__SetSingleImage_CMFCToolBarImages__QEAAXXZ(CMFCToolBarImages* pThis) {
    if (pThis) ImageOperations::Of(*pThis).SetSingleImage();
}
// Symbol: ?CreateFromImageList@CMFCToolBarImages@@QEAAHAEBVCImageList@@@Z
extern "C" int MS_ABI impl__CreateFromImageList_CMFCToolBarImages__QEAAHAEBVCImageList___Z(
    CMFCToolBarImages* pThis, const CImageList* pList) {
    return pThis && pList && ImageOperations::Of(*pThis).CreateFromImageList(*pList);
}

BOOL CMFCToolBarImages::DeleteImage(int index) {
    if (m_bIsTemporary || !m_bUserImagesList || !m_hbmImageWell || index < 0 || index >= m_iCount) return FALSE;
    const CSize size = BitmapSize(m_hbmImageWell);
    const int width = m_sizeImage.cx, left = index * width;
    auto rest = CreateSimilarBitmap(m_hbmImageWell, std::max<int>(0, size.cx - width), size.cy);
    {
        const BitmapDC target(rest.get()), source(m_hbmImageWell);
        if (!target.IsReady() || !source.IsReady()) return FALSE;
        ::BitBlt(target, 0, 0, left, size.cy, source, 0, 0, SRCCOPY);
        ::BitBlt(target, left, 0, size.cx - left - width, size.cy, source, left + width, 0, SRCCOPY);
    }
    ReleaseImageWell();
    m_hbmImageWell = rest.release();
    --m_iCount;
    return m_bModified = TRUE;
}
// Symbol: ?DeleteImage@CMFCToolBarImages@@QEAAHH@Z
extern "C" int MS_ABI impl__DeleteImage_CMFCToolBarImages__QEAAHH_Z(CMFCToolBarImages* images, int index) {
    return images && images->DeleteImage(index);
}

// ---------------------------------------------------------------------------
// Files and resources
// ---------------------------------------------------------------------------

// A strip of images with several states below each other, used by the control renderers.
BOOL CMFCToolBarImages::LoadRenderer(const wchar_t* name, CSize frame) {
    HINSTANCE module = nullptr;
    const auto bitmap = name ? LoadImageResource(name, module, FALSE, m_bAutoCheckPremlt) : NoBitmap();
    const CSize size = BitmapSize(bitmap.get());
    if (!bitmap || size.cx < frame.cx || size.cy < frame.cy) return FALSE;
    const CSize cell(frame.cx, size.cy);
    if (StoreImageStrip(bitmap.get(), FALSE, &cell) < 0) return FALSE;
    m_nBitsPerPixel = BitmapDepth(bitmap.get());
    return TRUE;
}

// Symbol: ?Load@CMFCToolBarImages@@QEAAHIPEAUHINSTANCE__@@H@Z
BOOL CMFCToolBarImages::Load(UINT nIDResource, HINSTANCE hInstRes, BOOL bAdd) {
    return LoadStr(MAKEINTRESOURCEW(nIDResource), hInstRes, bAdd);
}

BOOL ImageOperations::ReadResource(const wchar_t* name, HINSTANCE& module, BOOL append) {
    auto bitmap = LoadImageResource(name, module, m_bMapTo3DColors, m_bAutoCheckPremlt);
    const int depth = BitmapDepth(bitmap.get());
    if (!depth) return FALSE;
    if (m_bMapTo3DColors) MapTrueColors(bitmap);
    m_nBitsPerPixel = std::max(m_nBitsPerPixel, depth);

    if (!append) {
        m_hbmImageWell = bitmap.release();
        SetImageSize(m_sizeImage, TRUE);
        return TRUE;
    }

    if (m_dblScale != 1) {
        ImageOperations scaled;
        scaled.m_hbmImageWell = bitmap.release();
        scaled.m_nBitsPerPixel = depth;
        scaled.m_clrTransparent = m_clrTransparentOriginal;
        scaled.SetImageSize(m_sizeImageOriginal, TRUE);
        scaled.SmoothResize(m_dblScale);
        bitmap.reset(std::exchange(scaled.m_hbmImageWell, nullptr));
    }
    if (impl__m_bIsRTL_CMFCToolBarImages__1HA) MirrorCells(bitmap.get(), m_sizeImage.cx, false);
    return AddImage(bitmap.get()) >= 0;
}

// Symbol: ?LoadStr@CMFCToolBarImages@@QEAAHPEB_WPEAUHINSTANCE__@@H@Z
BOOL CMFCToolBarImages::LoadStr(const wchar_t* name, HINSTANCE module, BOOL append) {
    if (m_bIsTemporary || !name) return FALSE;
    const UINT id = IS_INTRESOURCE(name) ? static_cast<UINT>(reinterpret_cast<UINT_PTR>(name)) : 0;
    if (append && id && GetResourceOffset(id) >= 0) return TRUE;
    if (!append) {
        ReleaseImageWell();
        ClearResources();
    }

    const int offset = m_iCount;
    if (!ImageOperations::Of(*this).ReadResource(name, module, append)) return FALSE;
    if (append && id) {
        m_lstOrigResIds.AddTail(id);
        m_lstOrigResInstances.AddTail(module);
        m_mapOrigResOffsets.Add(id, offset);
    }
    return TRUE;
}

// Symbol: ?Load@CMFCToolBarImages@@QEAAHPEB_WK@Z
BOOL CMFCToolBarImages::Load(const wchar_t* file, DWORD maxFileSize) {
    if (!file) impl__AfxThrowInvalidArgException__YAXXZ();
    if (m_bIsTemporary) return FALSE;
    const CString path(file);
    ReleaseImageWell();
    WIN32_FILE_ATTRIBUTE_DATA attributes{};
    if (path.IsEmpty() || !::GetFileAttributesExW(path, GetFileExInfoStandard, &attributes) ||
        (attributes.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) ||
        (maxFileSize && (attributes.nFileSizeHigh || attributes.nFileSizeLow > maxFileSize))) return FALSE;

    const UINT flags = LR_LOADFROMFILE | LR_CREATEDIBSECTION | (m_bMapTo3DColors ? LR_LOADMAP3DCOLORS : 0);
    OwnedBitmap bitmap(static_cast<HBITMAP>(::LoadImageW(nullptr, path, IMAGE_BITMAP, 0, 0, flags)), &::DeleteObject);
    if (!bitmap) return FALSE;
    m_nBitsPerPixel = BitmapDepth(bitmap.get());
    impl__PreMultiplyAlpha_CMFCToolBarImages__SAHPEAUHBITMAP____H_Z(bitmap.get(), m_bAutoCheckPremlt);
    MapTrueColors(bitmap);
    m_hbmImageWell = bitmap.release();
    SetImageSize(m_sizeImage, TRUE);
    m_bReadOnly = (attributes.dwFileAttributes & FILE_ATTRIBUTE_READONLY) != 0;
    m_bUserImagesList = TRUE;
    m_strUDLPath = path;
    return TRUE;
}

// Symbol: ?Save@CMFCToolBarImages@@QEAAHPEB_W@Z
BOOL CMFCToolBarImages::Save(const wchar_t* file) {
    if (!m_bUserImagesList || m_bReadOnly || m_bIsTemporary || !m_hbmImageWell) return FALSE;
    const CString path(file ? file : static_cast<const wchar_t*>(m_strUDLPath));
    if (!m_bModified && path.Compare(m_strUDLPath) == 0) return TRUE;
    if (path.IsEmpty()) return FALSE;
    if (!SaveImageBitmap(m_hbmImageWell, path)) return FALSE;
    m_bModified = FALSE;
    return TRUE;
}

void CMFCToolBarImages::OnSysColorChange() {
    if (m_bIsTemporary) return;
    const auto unscale = [this] {
        if (m_dblScale == 1) return;
        m_sizeImage = m_sizeImageOriginal;
        m_clrTransparent = m_clrTransparentOriginal;
        m_sizeImageOriginal = CSize(0, 0);
        m_clrTransparentOriginal = CLR_INVALID;
        m_dblScale = 1;
    };
    if (m_bUserImagesList && !m_strUDLPath.IsEmpty()) {
        unscale();
        if (!Load(CString(m_strUDLPath), 0)) return;
    } else if (!m_lstOrigResIds.IsEmpty()) {
        // Only images from resources can be loaded again.
        unscale();
        ReleaseImageWell();
        m_iCount = m_nBitsPerPixel = 0;
        auto module = m_lstOrigResInstances.GetHeadPosition();
        for (auto id = m_lstOrigResIds.GetHeadPosition(); id != nullptr && module != nullptr;) {
            const wchar_t* const name = MAKEINTRESOURCEW(m_lstOrigResIds.GetNext(id));
            HINSTANCE instance = m_lstOrigResInstances.GetNext(module);
            ImageOperations::Of(*this).ReadResource(name, instance, TRUE);
        }
    } else {
        return;
    }
    if (impl__m_bIsRTL_CMFCToolBarImages__1HA) Mirror();
    if (m_bIsGray) GrayImages(m_nGrayImageLuminancePercentage);
}

// ---------------------------------------------------------------------------
// Colors
// ---------------------------------------------------------------------------

namespace {
struct SystemColor { COLORREF fixed; COLORREF current; };

// The four grays of old toolbar bitmaps and the colors of a button that they stand for.
std::array<SystemColor, 4> SystemColors() {
    const auto& global = Global();
    return {{{RGB(0, 0, 0), global.clrBtnText}, {RGB(128, 128, 128), global.clrBtnShadow},
             {RGB(192, 192, 192), global.clrBtnFace}, {RGB(255, 255, 255), global.clrBtnHilite}}};
}

COLORREF SwapRedBlue(COLORREF color) { return RGB(GetBValue(color), GetGValue(color), GetRValue(color)); }
}

// Symbol: ?EnableRTL@CMFCToolBarImages@@SAXH@Z
extern "C" void MS_ABI impl__EnableRTL_CMFCToolBarImages__SAXH_Z(int bEnable) {
    impl__m_bIsRTL_CMFCToolBarImages__1HA = bEnable;
}
// Symbol: ?Is32BitTransparencySupported@CMFCToolBarImages@@SAHXZ
extern "C" int MS_ABI impl__Is32BitTransparencySupported_CMFCToolBarImages__SAHXZ() { return AlphaBlendFunction() != nullptr; }

// Symbol: ?MapToSysColor@CMFCToolBarImages@@SAKKH@Z
extern "C" unsigned long MS_ABI impl__MapToSysColor_CMFCToolBarImages__SAKKH_Z(unsigned long clr, int bUseRGBQUAD) {
    for (const auto& color : SystemColors())
        if (clr == color.fixed) return bUseRGBQUAD ? SwapRedBlue(color.current) : color.current;
    return clr;
}
// Symbol: ?MapFromSysColor@CMFCToolBarImages@@SAKKH@Z
extern "C" unsigned long MS_ABI impl__MapFromSysColor_CMFCToolBarImages__SAKKH_Z(unsigned long clr, int bUseRGBQUAD) {
    for (const auto& color : SystemColors())
        if (clr == (bUseRGBQUAD ? SwapRedBlue(color.current) : color.current)) return color.fixed;
    return clr;
}
// Grays follow the color of the bars: the gray of old bitmaps becomes the bar color.
// Symbol: ?MapToSysColorAlpha@CMFCToolBarImages@@SAKK@Z
extern "C" unsigned long MS_ABI impl__MapToSysColorAlpha_CMFCToolBarImages__SAKK_Z(unsigned long clr) {
    const int red = GetRValue(clr), green = GetGValue(clr), blue = GetBValue(clr);
    constexpr int tolerance = 10;
    if (std::abs(red - green) > tolerance || std::abs(green - blue) > tolerance || std::abs(blue - red) > tolerance)
        return clr;
    const COLORREF bar = Global().clrBarFace;
    const auto map = [](int channel, int face) {
        return std::min(255, static_cast<int>(std::lround((channel + 255 - 192) * face / 255.0)));
    };
    return RGB(map(red, GetRValue(bar)), map(green, GetGValue(bar)), map(blue, GetBValue(bar)));
}

// Symbol: ?PreMultiplyAlpha@CMFCToolBarImages@@SAHPEAUHBITMAP__@@H@Z
extern "C" int MS_ABI impl__PreMultiplyAlpha_CMFCToolBarImages__SAHPEAUHBITMAP____H_Z(
    HBITMAP hbmp, int bAutoCheckPremlt) {
    RowSpan pixels{};
    if (!GetAlphaPixels(hbmp, pixels)) return FALSE;
    if (bAutoCheckPremlt && IsPremultiplied(pixels)) return TRUE;
    for (int y = 0; y < pixels.height; ++y) {
        BYTE* p = pixels.Row(y);
        for (int x = 0; x < pixels.width; ++x, p += 4)
            for (int channel = 0; channel < 3; ++channel) p[channel] = static_cast<BYTE>(p[channel] * p[3] / 255);
    }
    return TRUE;
}
// Symbol: ?PreMultiplyAlpha@CMFCToolBarImages@@IEAAHPEAUHBITMAP__@@@Z
extern "C" int MS_ABI impl__PreMultiplyAlpha_CMFCToolBarImages__IEAAHPEAUHBITMAP_____Z(
    CMFCToolBarImages* pThis, HBITMAP hbmp) {
    return pThis && ImageOperations::Of(*pThis).PreMultiply(hbmp);
}

// Symbol: ?MapTo3dColors@CMFCToolBarImages@@QEAAHHKK@Z
extern "C" int MS_ABI impl__MapTo3dColors_CMFCToolBarImages__QEAAHHKK_Z(
    CMFCToolBarImages* pThis, int bUseRGBQUAD, unsigned long clrSrc, unsigned long clrDest) {
    return pThis && ImageOperations::Of(*pThis).MapTo3dColors(bUseRGBQUAD, clrSrc, clrDest);
}
// Symbol: ?MapBmpTo3dColors@CMFCToolBarImages@@KAHAEAPEAUHBITMAP__@@HKK@Z
extern "C" int MS_ABI impl__MapBmpTo3dColors_CMFCToolBarImages__KAHAEAPEAUHBITMAP____HKK_Z(
    HBITMAP* pHBitmap, int bUseRGBQUAD, unsigned long clrSrc, unsigned long clrDest) {
    if (!pHBitmap) return FALSE;
    auto mapped = ImageOperations::Mapped(*pHBitmap, bUseRGBQUAD, clrSrc, clrDest);
    if (!mapped) return FALSE;
    ::DeleteObject(std::exchange(*pHBitmap, mapped.release()));
    return TRUE;
}

BOOL CMFCToolBarImages::GrayImages(int luminance) {
    m_bIsGray = TRUE;
    m_nGrayImageLuminancePercentage = luminance;
    if (!m_hbmImageWell) return TRUE;
    const CSize size = BitmapSize(m_hbmImageWell);
    void* pixels = nullptr;
    auto gray = CreateImageBitmap(size.cx, size.cy, 32, &pixels);
    {
        const BitmapDC target(gray.get()), source(m_hbmImageWell);
        if (!target.IsReady() || !source.IsReady()) return FALSE;
        ::BitBlt(target, 0, 0, size.cx, size.cy, source, 0, 0, SRCCOPY);
        const bool perPixelAlpha = m_nBitsPerPixel == 32;
        const auto alpha = perPixelAlpha ? TakeAlpha(gray.get()) : std::vector<BYTE>();
        constexpr int lighter = 130;
        GrayPixels(target, CRect(CPoint(0, 0), size), luminance <= 0 ? lighter : luminance,
                   perPixelAlpha ? CLR_INVALID : m_clrTransparent);
        if (perPixelAlpha) RestoreAlpha(gray.get(), alpha);
    }
    if (m_nBitsPerPixel == 32) ImageOperations::Of(*this).PreMultiply(gray.get());
    ImageWell{m_hbmImageWell, m_bIsTemporary}.Replace(std::move(gray));
    return TRUE;
}

BOOL CMFCToolBarImages::ConvertTo32Bits(COLORREF transparent) {
    if (!m_hbmImageWell) return FALSE;
    if (m_nBitsPerPixel == 32) return TRUE;
    auto converted = CopyWithAlpha(m_hbmImageWell, transparent == CLR_INVALID ? m_clrTransparent : transparent);
    if (!converted) return FALSE;
    ImageWell{m_hbmImageWell, m_bIsTemporary}.Replace(std::move(converted));
    m_nBitsPerPixel = 32;
    m_clrTransparent = CLR_INVALID;
    return TRUE;
}

extern "C" void MS_ABI impl__RGBtoHSL_CDrawingManager__SAXKPEAN00_Z(COLORREF, double*, double*, double*);
extern "C" COLORREF MS_ABI impl__HLStoRGB_ONE_CDrawingManager__SAKNNN_Z(double, double, double);

// Moves all colors by the difference between two colors.
void CMFCToolBarImages::AdaptColors(COLORREF base, COLORREF tone) {
    if (!m_hbmImageWell) return;
    struct Color {
        double hue, saturation, luminance;
        explicit Color(COLORREF color) {
            impl__RGBtoHSL_CDrawingManager__SAXKPEAN00_Z(color, &hue, &saturation, &luminance);
        }
    };
    const Color from(base & 0xffffff), to(tone & 0xffffff);
    // Tones beyond cyan keep the brightness of the image.
    const double brighter = to.hue > 0.5 ? 0 : to.luminance - from.luminance;
    const COLORREF key = m_nBitsPerPixel == 32 ? CLR_INVALID : m_clrTransparent;
    auto adapted = MapPixels(m_hbmImageWell, [&](COLORREF color) -> COLORREF {
        if (color == key) return color;
        const Color old(color);
        const auto move = [](double value, double distance) { return std::clamp(value + distance, 0.0, 1.0); };
        return impl__HLStoRGB_ONE_CDrawingManager__SAKNNN_Z(move(old.hue, to.hue - from.hue),
            move(old.luminance, brighter), move(old.saturation, to.saturation - from.saturation));
    });
    if (adapted) ImageWell{m_hbmImageWell, m_bIsTemporary}.Replace(std::move(adapted));
}
// Symbol: ?AdaptColors@CMFCToolBarImages@@QEAAXKK@Z
extern "C" void MS_ABI impl__AdaptColors_CMFCToolBarImages__QEAAXKK_Z(
    CMFCToolBarImages* images, COLORREF base, COLORREF tone) {
    if (images) images->AdaptColors(base, tone);
}

// ---------------------------------------------------------------------------
// Copies
// ---------------------------------------------------------------------------

// Symbol: ?Copy@CMFCToolBarImages@@SAPEAUHBITMAP__@@PEAU2@@Z
extern "C" HBITMAP MS_ABI impl__Copy_CMFCToolBarImages__SAPEAUHBITMAP____PEAU2__Z(HBITMAP hBitmap) {
    return CopyBitmap(hBitmap).release();
}

BOOL CMFCToolBarImages::CopyTo(CMFCToolBarImages& destination) const {
    if (destination.m_bIsTemporary) return FALSE;
    if (this == &destination) return TRUE;
    destination.Clear();
    destination.m_hbmImageWell = CopyBitmap(m_hbmImageWell).release();
    destination.m_iCount = m_iCount;
    destination.m_nBitsPerPixel = m_nBitsPerPixel;
    destination.m_bUserImagesList = m_bUserImagesList;
    destination.m_bModified = m_bModified;
    destination.m_bReadOnly = m_bReadOnly;
    destination.m_bFadeInactive = m_bFadeInactive;
    destination.m_sizeImage = m_sizeImage;
    destination.m_sizeImageOriginal = m_sizeImageOriginal;
    destination.m_sizeImageDest = m_sizeImageDest;
    destination.m_clrTransparent = m_clrTransparent;
    destination.m_clrImageShadow = m_clrImageShadow;
    destination.m_dblScale = m_dblScale;
    destination.m_strUDLPath = m_strUDLPath;
    for (auto pos = m_lstOrigResIds.GetHeadPosition(); pos != nullptr;)
        destination.m_lstOrigResIds.AddTail(m_lstOrigResIds.GetNext(pos));
    for (auto pos = m_lstOrigResInstances.GetHeadPosition(); pos != nullptr;)
        destination.m_lstOrigResInstances.AddTail(m_lstOrigResInstances.GetNext(pos));
    m_mapOrigResOffsets.ForEach([&](int id, int offset) { destination.m_mapOrigResOffsets.Add(id, offset); });
    return TRUE;
}
// Symbol: ?CopyTo@CMFCToolBarImages@@QEAAHAEAV1@@Z
extern "C" int MS_ABI impl__CopyTo_CMFCToolBarImages__QEAAHAEAV1__Z(
    CMFCToolBarImages* source, CMFCToolBarImages* destination) {
    return source && destination && source->CopyTo(*destination);
}
// Symbol: ?CopyTemp@CMFCToolBarImages@@IEAAXAEAV1@@Z
extern "C" void MS_ABI impl__CopyTemp_CMFCToolBarImages__IEAAXAEAV1__Z(
    CMFCToolBarImages* pThis, CMFCToolBarImages* pDst) {
    if (pThis && pDst) ImageOperations::Of(*pThis).CopyTemp(*pDst);
}

HICON CMFCToolBarImages::ExtractIcon(int index) const {
    if (!m_hbmImageWell || index < 0 || index >= m_iCount || m_sizeImage.cx <= 0 || m_sizeImage.cy <= 0) return nullptr;
    const auto bitmap = CopyCell(m_hbmImageWell, m_sizeImage, index, m_nBitsPerPixel == 32);
    if (!bitmap) return nullptr;
    const HIMAGELIST list = ::ImageList_Create(m_sizeImage.cx, m_sizeImage.cy, ILC_COLOR32 | ILC_MASK, 1, 1);
    if (!list) return nullptr;
    const int added = m_nBitsPerPixel == 32 ? ::ImageList_Add(list, bitmap.get(), nullptr)
        : ::ImageList_AddMasked(list, bitmap.get(), m_clrTransparent == CLR_INVALID ? Global().clrBtnFace : m_clrTransparent);
    const HICON icon = added >= 0 ? ::ImageList_GetIcon(list, added, ILD_TRANSPARENT) : nullptr;
    ::ImageList_Destroy(list);
    return icon;
}
// Symbol: ?ExtractIconW@CMFCToolBarImages@@QEAAPEAUHICON__@@H@Z
extern "C" HICON MS_ABI impl__ExtractIconW_CMFCToolBarImages__QEAAPEAUHICON____H_Z(CMFCToolBarImages* images, int index) {
    return images ? images->ExtractIcon(index) : nullptr;
}

BOOL CMFCToolBarImages::CopyImageToClipboard(int index) {
    if (!m_hbmImageWell) return FALSE;
    const CRect bounds(CPoint(0, 0), m_sizeImage);
    auto bitmap = CreateScreenBitmap(bounds.Width(), bounds.Height());
    {
        const BitmapDC canvas(bitmap.get());
        if (!canvas.IsReady()) return FALSE;
        ::FillRect(canvas, bounds, static_cast<HBRUSH>(Global().brBtnFace.m_hObject));
        CDC dc;
        dc.m_hDC = dc.m_hAttribDC = canvas;
        DrawEx(&dc, bounds, index);
        dc.m_hDC = dc.m_hAttribDC = nullptr;
    }
    const CWnd* main = AfxGetMainWnd();
    if (!::OpenClipboard(main ? main->GetSafeHwnd() : nullptr)) return FALSE;
    const bool copied = ::EmptyClipboard() && ::SetClipboardData(CF_BITMAP, bitmap.get());
    if (copied) bitmap.release();
    ::CloseClipboard();
    return copied;
}
// Symbol: ?CopyImageToClipboard@CMFCToolBarImages@@QEAAHH@Z
extern "C" int MS_ABI impl__CopyImageToClipboard_CMFCToolBarImages__QEAAHH_Z(CMFCToolBarImages* images, int index) {
    return images && images->CopyImageToClipboard(index);
}

// ---------------------------------------------------------------------------
// Drawing
// ---------------------------------------------------------------------------

namespace {
// Device contexts that all lists share. PrepareDrawImage selects the images of
// a list into the first and a mask for one image into the second.
struct ImageDCs {
    HDC glyphs = nullptr;
    HDC mono = nullptr;
    CRITICAL_SECTION section;

    ImageDCs() { ::InitializeCriticalSection(&section); }
    ~ImageDCs() {
        Reset();
        ::DeleteCriticalSection(&section);
    }
    void Ensure() {
        if (!glyphs) glyphs = ::CreateCompatibleDC(nullptr);
        if (!mono) mono = ::CreateCompatibleDC(nullptr);
    }
    void Reset() {
        if (glyphs) ::DeleteDC(glyphs);
        if (mono) ::DeleteDC(mono);
        glyphs = mono = nullptr;
    }
};

ImageDCs& SharedDCs() {
    static ImageDCs dcs;
    return dcs;
}

// Held from PrepareDrawImage to EndDrawImage.
void LockDrawing() {
    if (impl__m_bMultiThreaded_CMFCToolBarImages__2HA) ::EnterCriticalSection(&SharedDCs().section);
}
void UnlockDrawing() {
    if (impl__m_bMultiThreaded_CMFCToolBarImages__2HA) ::LeaveCriticalSection(&SharedDCs().section);
}

// The masks are larger than the image because the embossed look shifts them by a pixel.
CSize MaskSize(CSize image) { return CSize(image.cx + 2, image.cy + 2); }

// Pixels that are transparent, and with highlight those of the highlight color, become white.
BOOL DrawImageMask(HDC mono, HDC source, int index, CSize size, COLORREF key, BOOL highlight, BOOL shadow) {
    if (!mono || !source) return FALSE;
    const CSize all = MaskSize(size);
    ::PatBlt(mono, 0, 0, all.cx, all.cy, WHITENESS);
    const COLORREF previous = ::SetBkColor(source, key == CLR_INVALID ? Global().clrBtnFace : key);
    ::BitBlt(mono, 0, 0, size.cx, size.cy, source, index * size.cx, 0, SRCCOPY);
    if (highlight) {
        ::SetBkColor(source, Global().clrBtnHilite);
        ::BitBlt(mono, 0, 0, size.cx, size.cy, source, index * size.cx, 0, SRCPAINT);
        if (shadow) ::BitBlt(mono, 1, 1, all.cx - 1, all.cy - 1, mono, 0, 0, SRCAND);
    }
    ::SetBkColor(source, previous);
    return TRUE;
}

void FillWithColor(HDC dc, const CRect& rect, COLORREF color) {
    const HBRUSH brush = ::CreateSolidBrush(color);
    ::FillRect(dc, rect, brush);
    ::DeleteObject(brush);
}

// Paints a brush through a mask.
constexpr DWORD kBrushWhereWhite = 0x00e20746;
constexpr DWORD kBrushWhereBlack = 0x00b8074a;

void PaintThroughMask(HDC dc, int x, int y, CSize size, HBRUSH brush, HDC mask, DWORD operation) {
    const auto old = ::SelectObject(dc, brush);
    ::BitBlt(dc, x, y, size.cx, size.cy, mask, 0, 0, operation);
    ::SelectObject(dc, old);
}

void PaintColorThroughMask(HDC dc, int x, int y, CSize size, COLORREF color, HDC mask) {
    const HBRUSH brush = ::CreateSolidBrush(color);
    PaintThroughMask(dc, x, y, size, brush, mask, kBrushWhereBlack);
    ::DeleteObject(brush);
}

struct ImageState {
    BOOL highlighted, disabled, indeterminate;
    BYTE alpha;
};

// One image of a list on its way to a device context.
class ImagePainter {
public:
    ImagePainter(HDC glyphs, HDC mask, int index, CSize cell, CRect part, int depth, COLORREF key)
        : glyphs(glyphs), mask(mask), index(index), cell(cell), part(part), depth(depth), key(key) {}

    // Without true colors a disabled image is embossed.
    bool Embossed(const ImageState& state) const { return state.disabled && depth < 24; }
    bool Masked(const ImageState& state) const { return state.highlighted || Embossed(state); }

    void Paint(HDC dc, int x, int y, const ImageState& state) const {
        if (Masked(state)) {
            PaintMasks(dc, x, y, state);
            return;
        }
        const CSize size = part.Size();
        ::BitBlt(dc, x, y, size.cx, size.cy, glyphs, index * cell.cx + part.left, part.top, SRCCOPY);
        if (state.disabled) GrayPixels(dc, CRect(CPoint(x, y), MaskSize(size)), -1, KeyColor());
    }

    void PaintMasks(HDC dc, int x, int y, const ImageState& state) const {
        const CSize size = MaskSize(part.Size());
        if (Embossed(state) || state.indeterminate) {
            DrawImageMask(mask, glyphs, index, cell, key, TRUE, FALSE);
            ::SetTextColor(dc, RGB(0, 0, 0));
            ::SetBkColor(dc, RGB(255, 255, 255));
            if (state.disabled) PaintColorThroughMask(dc, x + 1, y + 1, size, Global().clrBtnHilite, mask);
            PaintColorThroughMask(dc, x, y, size, Global().clrBtnShadow, mask);
        }
        if (state.highlighted || state.indeterminate) {
            DrawImageMask(mask, glyphs, index, cell, key, !state.indeterminate, Embossed(state));
            ::SetTextColor(dc, RGB(0, 0, 0));
            ::SetBkColor(dc, RGB(255, 255, 255));
            PaintThroughMask(dc, x, y, part.Size(), static_cast<HBRUSH>(Global().brLight.m_hObject), mask, kBrushWhereWhite);
        }
    }

    COLORREF KeyColor() const { return key == CLR_INVALID ? Global().clrBtnFace : key; }

private:
    HDC glyphs, mask;
    int index;
    CSize cell;
    CRect part;
    int depth;
    COLORREF key;
};
} // namespace

// Symbol: ?FillDitheredRect@CMFCToolBarImages@@SAXPEAVCDC@@AEBVCRect@@@Z
extern "C" void MS_ABI impl__FillDitheredRect_CMFCToolBarImages__SAXPEAVCDC__AEBVCRect___Z(CDC* dc, const CRect* bounds) {
    if (dc && dc->GetSafeHdc() && bounds)
        ::FillRect(dc->GetSafeHdc(), *bounds, static_cast<HBRUSH>(Global().brLight.m_hObject));
}

BOOL CMFCToolBarImages::PrepareDrawImage(tagAFXDrawState& state, CSize size, BOOL) {
    if (!m_hbmImageWell || m_sizeImage.cx <= 0 || m_sizeImage.cy <= 0) return FALSE;
    m_sizeImageDest = size.cx > 0 && size.cy > 0 ? size : m_sizeImage;
    m_bStretch = m_sizeImageDest.cx != m_sizeImage.cx || m_sizeImageDest.cy != m_sizeImage.cy;

    LockDrawing();
    auto& dcs = SharedDCs();
    dcs.Ensure();
    state.hbmOldGlyphs = ::SelectObject(dcs.glyphs, m_hbmImageWell);
    if (!state.hbmOldGlyphs) {
        m_sizeImageDest = CSize(0, 0);
        UnlockDrawing();
        return FALSE;
    }
    const CSize all = MaskSize(m_sizeImage);
    state.hbmMono = m_bCreateMonoDC ? ::CreateBitmap(all.cx, all.cy, 1, 1, nullptr) : nullptr;
    state.hbmMonoOld = state.hbmMono ? ::SelectObject(dcs.mono, state.hbmMono) : nullptr;
    // Transparent images are composed in memory first.
    if (!m_dcMem.m_hDC && m_nBitsPerPixel != 32 && (m_clrTransparent != CLR_INVALID || m_bStretch)) {
        m_dcMem.m_hDC = m_dcMem.m_hAttribDC = ::CreateCompatibleDC(nullptr);
        m_bmpMem.m_hObject = CreateScreenBitmap(all.cx, all.cy).release();
        m_pBmpOriginal = impl__FromHandle_CGdiObject__SAPEAV1_PEAX_Z(::SelectObject(m_dcMem.m_hDC, m_bmpMem.m_hObject));
    }
    return TRUE;
}

void CMFCToolBarImages::EndDrawImage(tagAFXDrawState& state) {
    auto& dcs = SharedDCs();
    if (!m_hbmImageWell || !dcs.glyphs || ::GetCurrentObject(dcs.glyphs, OBJ_BITMAP) != m_hbmImageWell) return;
    if (state.hbmMono) {
        ::SelectObject(dcs.mono, state.hbmMonoOld);
        ::DeleteObject(state.hbmMono);
        state.hbmMono = nullptr;
    }
    ::SelectObject(dcs.glyphs, state.hbmOldGlyphs);
    if (m_dcMem.m_hDC) {
        ::DeleteDC(std::exchange(m_dcMem.m_hDC, nullptr));
        m_dcMem.m_hAttribDC = nullptr;
        ::DeleteObject(std::exchange(m_bmpMem.m_hObject, nullptr));
        m_pBmpOriginal = nullptr;
    }
    m_sizeImageDest = CSize(0, 0);
    m_rectLastDraw.SetRectEmpty();
    UnlockDrawing();
}

// Symbol: ?PrepareDrawImage@CMFCToolBarImages@@QEAAHAEAUtagAFXDrawState@@VCSize@@H@Z
extern "C" int MS_ABI impl__PrepareDrawImage_CMFCToolBarImages__QEAAHAEAUtagAFXDrawState__VCSize__H_Z(
    CMFCToolBarImages* pThis, tagAFXDrawState* pDrawState, long long sizeImageDest, int bFadeInactive) {
    SIZE size;
    std::memcpy(&size, &sizeImageDest, sizeof(size));
    return pThis && pDrawState && pThis->PrepareDrawImage(*pDrawState, CSize(size.cx, size.cy), bFadeInactive);
}
// Symbol: ?EndDrawImage@CMFCToolBarImages@@QEAAXAEAUtagAFXDrawState@@@Z
extern "C" void MS_ABI impl__EndDrawImage_CMFCToolBarImages__QEAAXAEAUtagAFXDrawState___Z(
    CMFCToolBarImages* pThis, tagAFXDrawState* pState) {
    if (pThis && pState) pThis->EndDrawImage(*pState);
}

BOOL CMFCToolBarImages::Draw(CDC* dc, int x, int y, int index, BOOL highlighted, BOOL disabled,
                           BOOL indeterminate, BOOL shadow, BOOL inactive, BYTE alpha) {
    const HDC dest = dc ? dc->GetSafeHdc() : nullptr;
    if (!dest || !m_hbmImageWell || index < 0 || index >= m_iCount) return FALSE;

    const bool perPixelAlpha = m_nBitsPerPixel == 32;
    const CRect cell(CPoint(0, 0), m_sizeImage);
    const CRect part = m_rectSubImage.IsRectEmpty() ? cell : m_rectSubImage;
    const bool prepared = m_sizeImageDest.cx > 0 && m_sizeImageDest.cy > 0;
    const CSize size = prepared && (m_bStretch || perPixelAlpha) ? m_sizeImageDest : part.Size();
    const CRect bounds(CPoint(x, y), size);
    m_rectLastDraw = bounds;
    if (shadow) return TRUE;

    // Drawing also works without PrepareDrawImage.
    auto& dcs = SharedDCs();
    const bool selected = dcs.glyphs && ::GetCurrentObject(dcs.glyphs, OBJ_BITMAP) == m_hbmImageWell;
    const BitmapDC ownGlyphs(selected ? nullptr : m_hbmImageWell);
    const HDC glyphs = selected ? dcs.glyphs : static_cast<HDC>(ownGlyphs);
    const CSize all = MaskSize(m_sizeImage);
    const bool hasMask = selected && BitmapSize(static_cast<HBITMAP>(::GetCurrentObject(dcs.mono, OBJ_BITMAP))).cx == all.cx;
    const OwnedBitmap ownMask(hasMask ? nullptr : ::CreateBitmap(all.cx, all.cy, 1, 1, nullptr), &::DeleteObject);
    const BitmapDC ownMono(ownMask.get());
    const ImagePainter painter(glyphs, hasMask ? dcs.mono : static_cast<HDC>(ownMono), index, m_sizeImage, part,
                               m_nBitsPerPixel, m_clrTransparent);

    const bool stretched = prepared && m_bStretch;
    const ImageState state{!stretched && highlighted, disabled, !stretched && indeterminate, alpha};
    const CRect source(CPoint(index * m_sizeImage.cx + part.left, part.top), part.Size());
    const bool masked = painter.Masked(state);
    const BYTE opacity = disabled ? impl__m_nDisabledImageAlpha_CMFCToolBarImages__1EA : alpha;
    if (!masked && perPixelAlpha) return BlendImage(dest, bounds, glyphs, source, opacity);
    if (!masked && impl__m_bIsDrawOnGlass_CMFCToolBarImages__2HA) {
        const auto image = CopyWithAlpha(glyphs, source, m_clrTransparent);
        const BitmapDC converted(image.get());
        return converted.IsReady() && BlendImage(dest, bounds, converted, CRect(CPoint(0, 0), part.Size()), opacity);
    }
    if (perPixelAlpha || impl__m_bIsDrawOnGlass_CMFCToolBarImages__2HA || (m_clrTransparent == CLR_INVALID && !stretched)) {
        painter.Paint(dest, x, y, state);
        return TRUE;
    }

    const auto ownCanvas = m_dcMem.m_hDC ? NoBitmap() : CreateScreenBitmap(all.cx, all.cy);
    const BitmapDC ownMemory(ownCanvas.get());
    const HDC canvas = m_dcMem.m_hDC ? m_dcMem.m_hDC : static_cast<HDC>(ownMemory);
    const COLORREF key = painter.KeyColor();
    FillWithColor(canvas, CRect(CPoint(0, 0), all), key);
    painter.Paint(canvas, 0, 0, state);
    CopyTransparent(dest, bounds, canvas, CRect(CPoint(0, 0), part.Size()), key);
    return TRUE;
}
// Symbol: ?Draw@CMFCToolBarImages@@QEAAHPEAVCDC@@HHHHHHHHE@Z
extern "C" int MS_ABI impl__Draw_CMFCToolBarImages__QEAAHPEAVCDC__HHHHHHHHE_Z(
    CMFCToolBarImages* images, CDC* dc, int x, int y, int index, BOOL highlighted, BOOL disabled,
    BOOL indeterminate, BOOL shadow, BOOL inactive, BYTE alpha) {
    return images && images->Draw(dc, x, y, index, highlighted, disabled, indeterminate, shadow, inactive, alpha);
}

namespace {
void AlignImageAxis(int boundStart, int boundEnd, int& destStart, int& destEnd,
                    int& sourceStart, int& sourceEnd, int align) {
    if (align < 0 || align > 2) return;
    const int extent = sourceEnd - sourceStart;
    const int unused = boundEnd - boundStart - extent;
    const int anchor = boundStart + (align == 1 ? unused / 2 : align == 2 ? unused : 0);
    destStart = std::max(boundStart, anchor);
    destEnd = std::min(boundEnd, anchor + extent);
    sourceStart += destStart - anchor;
    sourceEnd = sourceStart + destEnd - destStart;
}
}

BOOL CMFCToolBarImages::DrawEx(CDC* dc, CRect bounds, int index, int horizontal, int vertical,
                              CRect source, BYTE alpha) {
    const HDC dest = dc ? dc->GetSafeHdc() : nullptr;
    if (!dest || !m_hbmImageWell) return FALSE;
    if (bounds.IsRectEmpty()) return FALSE;
    if (source.IsRectEmpty()) source = CRect(CPoint(0, 0), m_sizeImage);
    CRect rect = bounds;
    AlignImageAxis(bounds.left, bounds.right, rect.left, rect.right, source.left, source.right, horizontal);
    AlignImageAxis(bounds.top, bounds.bottom, rect.top, rect.bottom, source.top, source.bottom, vertical);
    source.OffsetRect(index * m_sizeImage.cx, 0);

    auto& dcs = SharedDCs();
    const bool selected = dcs.glyphs && ::GetCurrentObject(dcs.glyphs, OBJ_BITMAP) == m_hbmImageWell;
    const BitmapDC ownGlyphs(selected ? nullptr : m_hbmImageWell);
    const HDC glyphs = selected ? dcs.glyphs : static_cast<HDC>(ownGlyphs);
    if (m_nBitsPerPixel == 32) return BlendImage(dest, rect, glyphs, source, alpha);
    if (m_clrTransparent == CLR_INVALID)
        return ::StretchBlt(dest, rect.left, rect.top, rect.Width(), rect.Height(), glyphs,
                            source.left, source.top, source.Width(), source.Height(), SRCCOPY);

    // The key color is compared in the format of the screen.
    const CRect part(CPoint(0, 0), source.Size());
    const auto image = CreateScreenBitmap(part.right, part.bottom);
    const BitmapDC canvas(image.get());
    if (!canvas.IsReady()) return FALSE;
    FillWithColor(canvas, part, m_clrTransparent);
    ::BitBlt(canvas, 0, 0, part.right, part.bottom, glyphs, source.left, source.top, SRCCOPY);
    return CopyTransparent(dest, rect, canvas, part, m_clrTransparent);
}
// Symbol: ?DrawEx@CMFCToolBarImages@@QEAAHPEAVCDC@@VCRect@@HW4ImageAlignHorz@1@W4ImageAlignVert@1@1E@Z
extern "C" int MS_ABI impl__DrawEx_CMFCToolBarImages__QEAAHPEAVCDC__VCRect__HW4ImageAlignHorz_1_W4ImageAlignVert_1_1E_Z(
    CMFCToolBarImages* images, CDC* dc, CRect bounds, int index, int horizontal, int vertical,
    CRect source, BYTE alpha) {
    return images && images->DrawEx(dc, bounds, index, horizontal, vertical, source, alpha);
}

// Symbol: ?TransparentBlt@CMFCToolBarImages@@KAXPEAUHDC__@@HHHHPEAVCDC@@HHKHH@Z
extern "C" void MS_ABI impl__TransparentBlt_CMFCToolBarImages__KAXPEAUHDC____HHHHPEAVCDC__HHKHH_Z(
    HDC hdcDest, int nXDest, int nYDest, int nWidth, int nHeight, CDC* pDcSrc,
    int nXSrc, int nYSrc, unsigned long colorTransparent, int nWidthDest, int nHeightDest) {
    if (!pDcSrc) return;
    const CSize dest(nWidthDest == -1 ? nWidth : nWidthDest, nHeightDest == -1 ? nHeight : nHeightDest);
    CopyTransparent(hdcDest, CRect(CPoint(nXDest, nYDest), dest), pDcSrc->GetSafeHdc(),
                    CRect(CPoint(nXSrc, nYSrc), CSize(nWidth, nHeight)), colorTransparent);
}

// Symbol: ?CleanUp@CMFCToolBarImages@@SAXXZ
extern "C" void MS_ABI impl__CleanUp_CMFCToolBarImages__SAXXZ() {
    LockDrawing();
    SharedDCs().Reset();
    UnlockDrawing();
}

void CMFCToolBarImages::CreateMask(int index, BOOL highlight, BOOL shadow) {
    const auto& dcs = SharedDCs();
    DrawImageMask(dcs.mono, dcs.glyphs, index, m_sizeImage, m_clrTransparent, highlight, shadow);
}
// Symbol: ?CreateMask@CMFCToolBarImages@@IEAAXHHH@Z
extern "C" void MS_ABI impl__CreateMask_CMFCToolBarImages__IEAAXHHH_Z(
    CMFCToolBarImages* images, int index, int highlight, int shadow) {
    if (images) images->CreateMask(index, highlight, shadow);
}

HBITMAP CMFCToolBarImages::GetMask(int index) {
    if (!m_hbmImageWell) return nullptr;
    OwnedBitmap mask(::CreateBitmap(m_sizeImage.cx, m_sizeImage.cy, 1, 1, nullptr), &::DeleteObject);
    {
        const BitmapDC mono(mask.get()), source(m_hbmImageWell);
        if (!mono.IsReady() || !source.IsReady() ||
            !DrawImageMask(mono, source, index, m_sizeImage, m_clrTransparent, FALSE, FALSE)) return nullptr;
    }
    return mask.release();
}
// Symbol: ?GetMask@CMFCToolBarImages@@QEAAPEAUHBITMAP__@@H@Z
extern "C" HBITMAP MS_ABI impl__GetMask_CMFCToolBarImages__QEAAPEAUHBITMAP____H_Z(CMFCToolBarImages* images, int index) {
    return images ? images->GetMask(index) : nullptr;
}
// Symbol: ?CreateRegionFromImage@CMFCToolBarImages@@SAPEAUHRGN__@@PEAUHBITMAP__@@K@Z
extern "C" HRGN MS_ABI impl__CreateRegionFromImage_CMFCToolBarImages__SAPEAUHRGN____PEAUHBITMAP____K_Z(
    HBITMAP hBitmap, COLORREF clrTransparent)
{
    BITMAP bitmap{};
    if (!hBitmap || !::GetObjectW(hBitmap, sizeof(bitmap), &bitmap)) return nullptr;
    MemoryDC source(::CreateCompatibleDC(nullptr), &::DeleteDC);
    if (!source) return nullptr;
    const auto previous = ::SelectObject(source.get(), hBitmap);
    if (!previous) return nullptr;

    // Start with the entire image and subtract transparent runs. An entirely
    // transparent bitmap produces a valid empty region.
    HRGN result = ::CreateRectRgn(0, 0, bitmap.bmWidth, bitmap.bmHeight);
    const HRGN run = ::CreateRectRgn(0, 0, 0, 0);
    bool ok = result && run;
    for (int y = 0; ok && y < bitmap.bmHeight; ++y) {
        int start = -1;
        for (int x = 0; x <= bitmap.bmWidth; ++x) {
            if (x < bitmap.bmWidth && ::GetPixel(source.get(), x, y) == clrTransparent) {
                if (start < 0) start = x;
            } else if (start >= 0) {
                if (!::SetRectRgn(run, start, y, x, y + 1) || ::CombineRgn(result, result, run, RGN_DIFF) == ERROR) {
                    ok = false;
                    break;
                }
                start = -1;
            }
        }
    }
    ::SelectObject(source.get(), previous);
    if (run) ::DeleteObject(run);
    if (ok) return result;
    if (result) ::DeleteObject(result);
    return nullptr;
}


// ---------------------------------------------------------------------------
// Mirrored and scaled images
// ---------------------------------------------------------------------------

// Symbol: ?MirrorBitmap@CMFCToolBarImages@@SAHAEAPEAUHBITMAP__@@H@Z
extern "C" int MS_ABI impl__MirrorBitmap_CMFCToolBarImages__SAHAEAPEAUHBITMAP____H_Z(HBITMAP* bitmap, int width) {
    return bitmap && MirrorCells(*bitmap, width, false);
}
// Symbol: ?MirrorBitmapVert@CMFCToolBarImages@@SAHAEAPEAUHBITMAP__@@H@Z
extern "C" int MS_ABI impl__MirrorBitmapVert_CMFCToolBarImages__SAHAEAPEAUHBITMAP____H_Z(HBITMAP* bitmap, int height) {
    return bitmap && MirrorCells(*bitmap, height, true);
}

BOOL CMFCToolBarImages::Mirror() { return MirrorCells(m_hbmImageWell, m_sizeImage.cx, false); }
BOOL CMFCToolBarImages::MirrorVert() { return MirrorCells(m_hbmImageWell, m_sizeImage.cy, true); }

// Symbol: ?Mirror@CMFCToolBarImages@@QEAAHXZ
extern "C" int MS_ABI impl__Mirror_CMFCToolBarImages__QEAAHXZ(CMFCToolBarImages* images) {
    return images && images->Mirror();
}
// Symbol: ?MirrorVert@CMFCToolBarImages@@QEAAHXZ
extern "C" int MS_ABI impl__MirrorVert_CMFCToolBarImages__QEAAHXZ(CMFCToolBarImages* images) {
    return images && images->MirrorVert();
}

namespace {
struct Contribution { int pixel; double weight; };
using Weights = std::vector<std::vector<Contribution>>;

double Sinc(double x) {
    constexpr double pi = 3.14159265358979323846;
    return x == 0 ? 1 : std::sin(pi * x) / (pi * x);
}

// The filter of Mitchell and Netravali enlarges images, a Lanczos filter with three lobes reduces them.
double MitchellFilter(double x) {
    x = std::abs(x);
    if (x < 1) return (7 * x * x * x - 12 * x * x + 16.0 / 3) / 6;
    return x < 2 ? (-7.0 / 3 * x * x * x + 12 * x * x - 20 * x + 32.0 / 3) / 6 : 0;
}
double LanczosFilter(double x) { return std::abs(x) < 3 ? Sinc(x) * Sinc(x / 3) : 0; }

// How much each source pixel counts for each new pixel. The edges are mirrored,
// so that the neighbor images of the strip do not matter.
Weights ResizeWeights(int source, int dest, bool enlarge) {
    const double ratio = static_cast<double>(source) / dest;
    const double shift = dest < source ? 0.25 : -0.25;
    const double width = enlarge ? 1 : ratio;
    const double radius = enlarge ? 2 : 3 * width;
    Weights result(dest);
    for (int i = 0; i < dest; ++i) {
        const double center = (i + 0.5) * ratio - 0.5 * ratio + shift;
        double sum = 0;
        for (int j = static_cast<int>(std::ceil(center - radius)); j <= center + radius; ++j) {
            const double distance = (j - center) / width;
            const double weight = enlarge ? MitchellFilter(distance) : LanczosFilter(distance);
            const int mirrored = j < 0 ? -j : j < source ? j : 2 * source - j - 1;
            const int pixel = (mirrored % source + source) % source;
            const auto known = std::find_if(result[i].begin(), result[i].end(),
                                            [=](const Contribution& other) { return other.pixel == pixel; });
            if (known != result[i].end()) known->weight += weight;
            else result[i].push_back({pixel, weight});
            sum += weight;
        }
        for (auto& contribution : result[i]) contribution.weight /= sum;
    }
    return result;
}

using Sample = std::array<double, 4>;

// The filters overshoot. Premultiplied colors must not exceed the alpha value.
DWORD PixelOf(const Sample& sample) {
    const DWORD alpha = static_cast<DWORD>(std::clamp(sample[3], 0.0, 255.0));
    DWORD pixel = alpha << 24;
    for (int channel = 0; channel < 3; ++channel)
        pixel |= std::min(alpha, static_cast<DWORD>(std::max(sample[channel], 0.0))) << (channel * 8);
    return pixel;
}

// One image with 32 bits per pixel, resized into the pixels of a strip.
void ResizeImage(const DWORD* source, CSize size, DWORD* dest, CSize newSize, int stride,
                 const Weights& horizontal, const Weights& vertical) {
    std::vector<Sample> rows(static_cast<size_t>(size.cy) * newSize.cx);
    for (int y = 0; y < size.cy; ++y) {
        for (int x = 0; x < newSize.cx; ++x) {
            Sample sample{};
            for (const auto& part : horizontal[x])
                for (int channel = 0; channel < 4; ++channel)
                    sample[channel] += part.weight * (source[size_t(y) * size.cx + part.pixel] >> (channel * 8) & 255);
            rows[size_t(y) * newSize.cx + x] = sample;
        }
    }
    // Rows are counted from the bottom.
    for (int y = 0; y < newSize.cy; ++y) {
        for (int x = 0; x < newSize.cx; ++x) {
            Sample sample{};
            for (const auto& part : vertical[newSize.cy - 1 - y])
                for (int channel = 0; channel < 4; ++channel)
                    sample[channel] += part.weight * rows[size_t(size.cy - 1 - part.pixel) * newSize.cx + x][channel];
            dest[size_t(y) * stride + x] = PixelOf(sample);
        }
    }
}
} // namespace

BOOL CMFCToolBarImages::SmoothResize(double scale) {
    if (!m_hbmImageWell || m_nBitsPerPixel < 24 || !std::isfinite(scale)) return FALSE;
    const CSize size = m_sizeImage;
    if (scale == 1 || scale <= 0 || size.cx <= 0 || size.cy <= 0 || m_iCount <= 0) return scale != 0;
    if (size.cx * scale * m_iCount > INT_MAX || size.cy * scale > INT_MAX) return FALSE;
    const CSize newSize(static_cast<int>(std::lround(size.cx * scale)), static_cast<int>(std::lround(size.cy * scale)));
    if (newSize.cx <= 0 || newSize.cy <= 0 || (newSize.cx == size.cx && newSize.cy == size.cy)) return TRUE;

    const int stride = newSize.cx * m_iCount;
    void* pixels = nullptr;
    auto strip = CreateImageBitmap(stride, newSize.cy, 32, &pixels);
    if (!strip) return FALSE;
    const auto horizontal = ResizeWeights(size.cx, newSize.cx, scale > 1);
    const auto vertical = ResizeWeights(size.cy, newSize.cy, scale > 1);
    for (int i = 0; i < m_iCount; ++i) {
        const auto image = CellWithAlpha(m_hbmImageWell, size, i, BitmapDepth(m_hbmImageWell) == 32, m_clrTransparent);
        RowSpan source{};
        if (!GetAlphaPixels(image.get(), source)) return FALSE;
        ResizeImage(reinterpret_cast<const DWORD*>(source.bits), size, static_cast<DWORD*>(pixels) + i * newSize.cx,
                    newSize, stride, horizontal, vertical);
    }

    if (m_dblScale == 1) m_sizeImageOriginal = size;
    m_clrTransparentOriginal = m_clrTransparent;
    ImageWell{m_hbmImageWell, m_bIsTemporary}.Replace(std::move(strip));
    m_nBitsPerPixel = 32;
    m_sizeImage = newSize;
    m_clrTransparent = CLR_INVALID;
    m_dblScale *= scale;
    return TRUE;
}

// ---------------------------------------------------------------------------
// Exported members
// ---------------------------------------------------------------------------

// Symbol: ?SmoothResize@CMFCToolBarImages@@QEAAHN@Z
extern "C" int MS_ABI impl__SmoothResize_CMFCToolBarImages__QEAAHN_Z(CMFCToolBarImages* images, double scale) {
    return images && images->SmoothResize(scale);
}
// Symbol: ?ConvertTo32Bits@CMFCToolBarImages@@QEAAHK@Z
extern "C" int MS_ABI impl__ConvertTo32Bits_CMFCToolBarImages__QEAAHK_Z(CMFCToolBarImages* images, COLORREF transparent) {
    return images && images->ConvertTo32Bits(transparent);
}
// Symbol: ?GrayImages@CMFCToolBarImages@@QEAAHH@Z
extern "C" int MS_ABI impl__GrayImages_CMFCToolBarImages__QEAAHH_Z(CMFCToolBarImages* images, int luminance) {
    return images && images->GrayImages(luminance);
}
// Symbol: ?OnSysColorChange@CMFCToolBarImages@@QEAAXXZ
extern "C" void MS_ABI impl__OnSysColorChange_CMFCToolBarImages__QEAAXXZ(CMFCToolBarImages* images) {
    if (images) images->OnSysColorChange();
}
// Symbol: ??0CMFCToolBarImages@@QEAA@XZ
extern "C" void* MS_ABI impl___0CMFCToolBarImages__QEAA_XZ(void* pThis) {
    const openmfc::detail::tables::InstallOnReturn installTable(pThis, openmfc::detail::tables::of::CMFCToolBarImages);
    return new(pThis) CMFCToolBarImages();
}
// Symbol: ??0CMFCToolBarImages@@QEAA@H@Z
extern "C" void* MS_ABI impl___0CMFCToolBarImages__QEAA_H_Z(void* pThis, int p0) {
    const openmfc::detail::tables::InstallOnReturn installTable(pThis, openmfc::detail::tables::of::CMFCToolBarImages);
    return new(pThis) CMFCToolBarImages((BOOL)p0);
}
// Symbol: ??1CMFCToolBarImages@@UEAA@XZ
extern "C" void MS_ABI impl___1CMFCToolBarImages__UEAA_XZ(void* pThis) {
    ((CMFCToolBarImages*)pThis)->CMFCToolBarImages::~CMFCToolBarImages();
}
// Symbol: ?Load@CMFCToolBarImages@@QEAAHIPEAUHINSTANCE__@@H@Z
extern "C" int MS_ABI impl__Load_CMFCToolBarImages__QEAAHIPEAUHINSTANCE____H_Z(CMFCToolBarImages* pThis, unsigned int nID, HINSTANCE hInst, int bAdd) {
    return pThis->Load(nID, hInst, (BOOL)bAdd);
}
// Symbol: ?Load@CMFCToolBarImages@@QEAAHPEB_WK@Z
extern "C" int MS_ABI impl__Load_CMFCToolBarImages__QEAAHPEB_WK_Z(CMFCToolBarImages* pThis, const wchar_t* lpszFile, unsigned long dwMax) {
    return pThis->Load(lpszFile, dwMax);
}
// Symbol: ?LoadStr@CMFCToolBarImages@@QEAAHPEB_WPEAUHINSTANCE__@@H@Z
extern "C" int MS_ABI impl__LoadStr_CMFCToolBarImages__QEAAHPEB_WPEAUHINSTANCE____H_Z(CMFCToolBarImages* pThis, const wchar_t* lpszName, HINSTANCE hInst, int bAdd) {
    return pThis->LoadStr(lpszName, hInst, (BOOL)bAdd);
}
// Symbol: ?Save@CMFCToolBarImages@@QEAAHPEB_W@Z
extern "C" int MS_ABI impl__Save_CMFCToolBarImages__QEAAHPEB_W_Z(CMFCToolBarImages* pThis, const wchar_t* lpszFile) {
    return pThis && pThis->Save(lpszFile);
}
// Symbol: ?AddImage@CMFCToolBarImages@@QEAAHPEAUHBITMAP__@@H@Z
extern "C" int MS_ABI impl__AddImage_CMFCToolBarImages__QEAAHPEAUHBITMAP____H_Z(CMFCToolBarImages* pThis, HBITMAP hBmp, int bSet) {
    return pThis->AddImage(hBmp, (BOOL)bSet);
}
// Symbol: ?AddImage@CMFCToolBarImages@@QEAAHAEBV1@H@Z
extern "C" int MS_ABI impl__AddImage_CMFCToolBarImages__QEAAHAEBV1_H_Z(CMFCToolBarImages* pThis, const CMFCToolBarImages* pImages, int index) {
    return pThis && pImages ? pThis->AddImage(*pImages, index) : -1;
}
// Symbol: ?AddIcon@CMFCToolBarImages@@QEAAHPEAUHICON__@@H@Z
extern "C" int MS_ABI impl__AddIcon_CMFCToolBarImages__QEAAHPEAUHICON____H_Z(CMFCToolBarImages* pThis, HICON hIcon, int alphaBlend) {
    return pThis ? pThis->AddIcon(hIcon, alphaBlend) : -1;
}
// Symbol: ?Clear@CMFCToolBarImages@@QEAAXXZ
extern "C" void MS_ABI impl__Clear_CMFCToolBarImages__QEAAXXZ(CMFCToolBarImages* pThis) {
    pThis->Clear();
}
// Symbol: ?Initialize@CMFCToolBarImages@@QEAAXXZ
extern "C" void MS_ABI impl__Initialize_CMFCToolBarImages__QEAAXXZ(CMFCToolBarImages* pThis) {
    pThis->Initialize();
}
// Symbol: ?CommonInit@CMFCToolBarImages@@QEAAXH@Z
extern "C" void MS_ABI impl__CommonInit_CMFCToolBarImages__QEAAXH_Z(CMFCToolBarImages* pThis, int bFree) {
    pThis->CommonInit((BOOL)bFree);
}

