#pragma once
#include "openmfc/afxmfc.h"
#include <algorithm>
#include <new>

// Bitmap cache has two CArray members with private element types. Use the
// existing cache constructors and cleanup so the arrays have one owner.
extern "C" void* impl___0CMFCVisualManagerBitmapCache__QEAA_XZ(void*);
extern "C" void impl___1CMFCVisualManagerBitmapCache__UEAA_XZ(void*);

namespace openmfc::detail::visual {
struct alignas(8) BitmapCache {
    unsigned char storage[0x58];
    BitmapCache() { impl___0CMFCVisualManagerBitmapCache__QEAA_XZ(storage); }
    ~BitmapCache() { impl___1CMFCVisualManagerBitmapCache__UEAA_XZ(storage); }
    BitmapCache(const BitmapCache&) = delete;
    BitmapCache& operator=(const BitmapCache&) = delete;
};

struct OfficeResources {
    CSize captionButtonSize[2]{};
    CMFCToolBarImages images[20];
    CMFCControlRenderer renderers[81];
    CPen pens[6];
    CGdiObject captionFont;
    CBrush brushes[2];
    COLORREF colors[126]{};
    struct ContextCategory {
        CMFCControlRenderer renderers[4];
        COLORREF colors[3]{};
        BitmapCache caches[2];
    } categories[7];
    BitmapCache caches[16];
    int type = 0;
    unsigned char tooltipParameters[52]{};
    CMapPtrToPtr active;

    OfficeResources() {
        std::fill_n(colors, 126, CLR_INVALID);
        colors[4] = ::GetSysColor(COLOR_CAPTIONTEXT);
        colors[5] = ::GetSysColor(COLOR_INACTIVECAPTIONTEXT);
        colors[6] = colors[4];
        colors[7] = colors[5];
        colors[60] = ::GetSysColor(COLOR_WINDOW);
        std::fill_n(colors + 69, 4, COLORREF(0xff000000));
    }
};

struct WindowsResources {
    CBrush ribbonBackground;
    COLORREF colors[13]{};
    CMFCControlRenderer comboAndMenu[2];
    CMFCToolBarImages menuMarkers[2];
    CMFCControlRenderer menuAndCaption[3];
    COLORREF categoryText[3]{};
    CMFCControlRenderer categoryAndButtons[26];
    CMFCToolBarImages buttonImage;
    CMFCControlRenderer buttonGroups[3];
    CMFCToolBarImages menuImage;
    CMFCControlRenderer buttonsAndBorders[10];
    struct ContextCategory {
        CMFCControlRenderer renderers[3];
        BitmapCache cache;
        COLORREF colors[3]{};
    } categories[7];
    BitmapCache caches[13];
    CMapPtrToPtr active;
};

// Sizes and offsets measured on the x64 SDK classes. A renderer includes its
// images. The spans above cover only consecutive objects of identical type.
static_assert(sizeof(OfficeResources) == 68264 - 0x300);
static_assert(offsetof(OfficeResources, renderers) + 0x300 == 0x22f0);
static_assert(offsetof(OfficeResources, colors) + 0x300 == 0xc580);
static_assert(offsetof(OfficeResources, categories) + 0x300 == 0xc778);
static_assert(offsetof(OfficeResources, active) + 0x300 == 0x10a70);
static_assert(sizeof(WindowsResources) == 37520 - 0x250);
static_assert(offsetof(WindowsResources, comboAndMenu) + 0x250 == 0x298);
static_assert(offsetof(WindowsResources, categories) + 0x250 == 0x6108);
static_assert(offsetof(WindowsResources, active) + 0x250 == 0x9258);
}
