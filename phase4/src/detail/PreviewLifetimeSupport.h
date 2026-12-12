#pragma once
#include "detail/PreviewRenderingSupport.h"

class CMFCRibbonBar;
namespace openmfc { namespace detail { namespace previewlifetime {
// afxpreviewviewex.h and retail constructor RVA 0xbff90.
struct PreviewExState {
    openmfc::detail::previewrendering::PreviewState base;
    BYTE toolbar[0x1350];
    void* statusBar;
    CMFCRibbonBar* ribbonBar;
    void* numPageButton;
    int onePageImage, twoPageImage, pagesButton, simpleType;
    BOOL statusBarSimple;
    SIZE recentSize;
};
static_assert(offsetof(PreviewExState, toolbar) == 0x218);
static_assert(offsetof(PreviewExState, statusBar) == 0x1568);
static_assert(offsetof(PreviewExState, ribbonBar) == 0x1570);
static_assert(offsetof(PreviewExState, numPageButton) == 0x1578);
static_assert(offsetof(PreviewExState, onePageImage) == 0x1580);
static_assert(offsetof(PreviewExState, simpleType) == 0x158c);
static_assert(offsetof(PreviewExState, recentSize) == 0x1594);
static_assert(sizeof(PreviewExState) == 0x15a0);
// Retail OnCreate RVA 0xc0290 and 0xc0394; retail header member offsets.
struct ToolbarSetupImage {
    BYTE prefix[0xa0];
    HWND owner;
    BYTE gap[0x1158 - 0xa8];
    SIZE buttonSize, imageSize, currentButtonSize, currentImageSize;
};
static_assert(offsetof(ToolbarSetupImage, owner) == 0xa0);
static_assert(offsetof(ToolbarSetupImage, buttonSize) == 0x1158);
static_assert(offsetof(ToolbarSetupImage, currentImageSize) == 0x1170);
struct ButtonSetupImage {
    void* vtable;
    BOOL userButton;
    BYTE gap[0x48 - 0xc];
    int image, userImage;
};
static_assert(offsetof(ButtonSetupImage, userButton) == 8);
static_assert(offsetof(ButtonSetupImage, image) == 0x48);
static_assert(offsetof(ButtonSetupImage, userImage) == 0x4c);
struct GlobalSetupImage {
    BOOL initialized;
    BYTE gap[0x260 - 4];
    BOOL blackHighContrast, whiteHighContrast, builtIn32BitIcons;
    BYTE gap2[0x288 - 0x26c];
    int bitsPerPixel;
};
static_assert(offsetof(GlobalSetupImage, blackHighContrast) == 0x260);
static_assert(offsetof(GlobalSetupImage, builtIn32BitIcons) == 0x268);
static_assert(offsetof(GlobalSetupImage, bitsPerPixel) == 0x288);
struct DialogBarSizeImage { BYTE prefix[0x148]; SIZE defaultSize; };
static_assert(offsetof(DialogBarSizeImage, defaultSize) + offsetof(SIZE, cy) == 0x14c);
} } }

// Primary retail vftables: mfc140u RVAs 0x334e38, 0x2fa218, 0x2f9998.
extern void* const g_retailVft_CPreviewView[115];
extern void* const g_retailVft_CPreviewViewEx[115];
extern void* const g_retailVft_CMFCPrintPreviewToolBar[271];
