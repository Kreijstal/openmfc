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
struct DialogBarSizeImage { BYTE prefix[0x148]; SIZE defaultSize; };
static_assert(offsetof(DialogBarSizeImage, defaultSize) + offsetof(SIZE, cy) == 0x14c);
} } }

// Primary retail vftables: mfc140u RVAs 0x334e38, 0x2fa218, 0x2f9998.
extern void* const g_retailVft_CPreviewView[115];
extern void* const g_retailVft_CPreviewViewEx[115];
extern void* const g_retailVft_CMFCPrintPreviewToolBar[271];
