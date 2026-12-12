#pragma once
#include "detail/CPreviewViewSupport.h"
#include "detail/WindowMessageSupport.h"
#include "detail/ModuleThreadStateSupport.h"

namespace openmfc { namespace detail { namespace previewrendering {
// Retail constructor 0x2802d0 and afxpriv.h PAGE_INFO / CPreviewView.
struct PageInfo {
    RECT screen;
    SIZE unscaled;
    SIZE ratio;
    SIZE zoomOutRatio;
};
static_assert(sizeof(PageInfo) == 0x28);
static_assert(offsetof(PageInfo, ratio) == 0x18);

// afxext.h CPrintInfo; the retail methods load m_pPD->m_pd at +0x130.
struct PrintInfo {
    void* dialog;
    BOOL docObject, preview, direct, continuePrinting;
    UINT currentPage, previewPages;
    const wchar_t* pageDescription;
    void* userData;
    RECT draw;
    int jobNumber;
    UINT offsetPage;
    DWORD flags;
};
static_assert(sizeof(PrintInfo) == 0x50);
static_assert(offsetof(PrintInfo, continuePrinting) == 0x14);
static_assert(offsetof(PrintInfo, currentPage) == 0x18);
static_assert(offsetof(PrintInfo, pageDescription) == 0x20);
static_assert(offsetof(PrintInfo, draw) == 0x30);

struct PreviewState {
    BYTE scrollView[0x130];
    void* originalView;
    void* printView;
    CDC* previewDC;
    struct { void* table; HDC output, attribute; BOOL printing; } printDC;
    void* ipUIWindow;
    void* previewState;
    CWnd* toolbar;
    PageInfo* pages;
    PageInfo embeddedPages[2];
    BOOL pageNumberDisplayed;
    UINT zoomOutPages, zoomState, maxPages, currentPage, pageCount;
    int secondPageOffset;
    HCURSOR magnifyCursor;
    SIZE printerPPI;
    POINT center;
    PrintInfo* info;
};
static_assert(sizeof(PreviewState) == 0x218);
static_assert(offsetof(PreviewState, originalView) == 0x130);
static_assert(offsetof(PreviewState, printView) == 0x138);
static_assert(offsetof(PreviewState, previewDC) == 0x140);
static_assert(offsetof(PreviewState, printDC) == 0x148);
static_assert(offsetof(PreviewState, toolbar) == 0x178);
static_assert(offsetof(PreviewState, pages) == 0x180);
static_assert(offsetof(PreviewState, embeddedPages) == 0x188);
static_assert(offsetof(PreviewState, zoomState) == 0x1e0);
static_assert(offsetof(PreviewState, currentPage) == 0x1e8);
static_assert(offsetof(PreviewState, pageCount) == 0x1ec);
static_assert(offsetof(PreviewState, info) == 0x210);

struct PrintDialogImage { BYTE window[0x130]; PRINTDLGW* pd; };
static_assert(offsetof(PrintDialogImage, pd) == 0x130);
static_assert(offsetof(PRINTDLGW, nMaxPage) == 0x32);
struct InPlaceFrameImage { BYTE frame[0x26c]; BOOL previewMode; };
static_assert(offsetof(InPlaceFrameImage, previewMode) == 0x26c);
inline PreviewState& State(void* p) { return *static_cast<PreviewState*>(p); }
inline WORD MaxPage(PrintInfo* info) {
    return static_cast<PrintDialogImage*>(info->dialog)->pd->nMaxPage;
}
} } }
