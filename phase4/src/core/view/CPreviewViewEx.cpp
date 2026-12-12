// CPreviewViewEx — OpenMFC implementation.
// Sources: manual_small_stub_implementations.cpp, viewrich.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/ManualSmallStubImplementationsSupport.h"
#include "detail/ViewrichSupport.h"
#include <cstddef>
#include "detail/PreviewRenderingSupport.h"
#include "detail/PreviewLifetimeSupport.h"

extern "C" void* MS_ABI impl___0CPreviewView__QEAA_XZ(void*);
extern "C" void MS_ABI impl___1CPreviewView__UEAA_XZ(void*);
extern "C" void* MS_ABI impl___0CMFCToolBar__QEAA_XZ(void*);
extern "C" void MS_ABI impl___1CMFCToolBar__UEAA_XZ(void*);
extern "C" void MS_ABI impl__SetPrintPreviewMode_CMFCRibbonBar__IEAAXH_Z(CMFCRibbonBar*, int);
extern "C" CFrameWnd* MS_ABI impl__AFXGetParentFrame__YAPEAVCFrameWnd__PEBVCWnd___Z(const CWnd*);
extern "C" void MS_ABI impl__ScreenToClient_CWnd__QEBAXPEAUtagRECT___Z(const CWnd*, RECT*);
extern "C" int MS_ABI impl__SetWindowPos_CWnd__QEAAHPEBV1_HHHHI_Z(CWnd*, const CWnd*, int, int, int, int, UINT);

namespace {
using openmfc::detail::WindowSlot;
using openmfc::detail::previewlifetime::PreviewExState;
using openmfc::detail::previewlifetime::DialogBarSizeImage;
// Retail module-global at RVA 0x3c3458, incremented by OnCreate (0xc013a).
int previewCount = 0;
PreviewExState& ExState(void* p) { return *static_cast<PreviewExState*>(p); }
}

// Symbol: ?m_bScaleLargeImages@CPreviewViewEx@@1HA
extern "C" int MS_ABI impl__m_bScaleLargeImages_CPreviewViewEx__1HA = 1;

// Reuse CPreviewView helpers for behavior compatibility where layouts align.
extern "C" int MS_ABI impl__OnCreate_CPreviewView__IEAAHPEAUtagCREATESTRUCTW___Z(
    void* pThis, CREATESTRUCTW* lpCreateStruct);
extern "C" CObject* MS_ABI impl__CreateObject_CPreviewView__SAPEAVCObject__XZ();
extern "C" void MS_ABI impl__OnDisplayPageNumber_CPreviewView__MEAAXII_Z(
    void* pThis, unsigned int nCurrent, unsigned int nLast);
extern "C" int MS_ABI impl__OnEraseBkgnd_CPreviewView__IEAAHPEAVCDC___Z(
    void* pThis, CDC* pDC);
extern "C" void MS_ABI impl__OnSize_CPreviewView__IEAAXIHH_Z(
    void* pThis, unsigned int nType, int cx, int cy);

// Retail RVA 0xbff90: construct the base view and embedded print toolbar.
// Symbol: ??0CPreviewViewEx@@IEAA@XZ
extern "C" void* MS_ABI impl___0CPreviewViewEx__IEAA_XZ(void* pThis) {
    impl___0CPreviewView__QEAA_XZ(pThis);
    *static_cast<void* const**>(pThis) = g_retailVft_CPreviewViewEx;
    auto& state = ExState(pThis);
    impl___0CMFCToolBar__QEAA_XZ(state.toolbar);
    *reinterpret_cast<void* const**>(state.toolbar) = g_retailVft_CMFCPrintPreviewToolBar;
    state.pagesButton = state.onePageImage = state.twoPageImage = -1;
    state.statusBar = state.numPageButton = nullptr;
    state.ribbonBar = nullptr;
    state.simpleType = 0;
    state.statusBarSimple = FALSE;
    state.base.currentPage = 1;
    state.recentSize = {-1, -1};
    return pThis;
}
// Symbol: ?OnUpdatePreviewNumPage@CPreviewViewEx@@IEAAXPEAVCCmdUI@@@Z
extern "C" void MS_ABI impl__OnUpdatePreviewNumPage_CPreviewViewEx__IEAAXPEAVCCmdUI___Z(void*, CCmdUI* ui) {
    if (ui) impl__Enable_CCmdUI__UEAAXH_Z(ui, TRUE);
}
// Retail RVA 0xc0080: restore shared preview UI on the final view, then
// destroy the toolbar and the base in that order.
// Symbol: ??1CPreviewViewEx@@MEAA@XZ
extern "C" void MS_ABI impl___1CPreviewViewEx__MEAA_XZ(void* pThis) {
    *static_cast<void* const**>(pThis) = g_retailVft_CPreviewViewEx;
    auto& state = ExState(pThis);
    if (--previewCount == 0) {
        if (state.statusBar) {
            using Simple = void (MS_ABI*)(void*, int, int, int);
            WindowSlot<Simple>(state.statusBar, 0x650 / 8)(state.statusBar, 0xff, 0, 1);
        }
        if (state.ribbonBar)
            impl__SetPrintPreviewMode_CMFCRibbonBar__IEAAXH_Z(state.ribbonBar, FALSE);
    }
    impl___1CMFCToolBar__UEAA_XZ(state.toolbar);
    impl___1CPreviewView__UEAA_XZ(pThis);
}
// Symbol: ?CreateObject@CPreviewViewEx@@SAPEAVCObject@@XZ
extern "C" CObject* MS_ABI impl__CreateObject_CPreviewViewEx__SAPEAVCObject__XZ()
{
    // The CPreviewViewEx runtime-class descriptor reports 0x15a0 bytes.
    void* p = ::operator new(0x15a0, std::nothrow);
    if (p) {
        impl___0CPreviewViewEx__IEAA_XZ(p);
    }
    return static_cast<CObject*>(p);
}
// Symbol: ?OnCreate@CPreviewViewEx@@IEAAHPEAUtagCREATESTRUCTW@@@Z
extern "C" int MS_ABI impl__OnCreate_CPreviewViewEx__IEAAHPEAUtagCREATESTRUCTW___Z(
    void* pThis, CREATESTRUCTW* lpCreateStruct)
{
    const int result = impl__OnCreate_CPreviewView__IEAAHPEAUtagCREATESTRUCTW___Z(pThis, lpCreateStruct);
    if (result != -1) ++previewCount; // Retail RVA 0xc013a.
    return result;
}
// Symbol: ?OnDisplayPageNumber@CPreviewViewEx@@MEAAXII@Z
extern "C" void MS_ABI impl__OnDisplayPageNumber_CPreviewViewEx__MEAAXII_Z(
    void* pThis, unsigned int nCurrent, unsigned int nLast)
{
    impl__OnDisplayPageNumber_CPreviewView__MEAAXII_Z(pThis, nCurrent, nLast);
}
// Symbol: ?OnEraseBkgnd@CPreviewViewEx@@IEAAHPEAVCDC@@@Z
extern "C" int MS_ABI impl__OnEraseBkgnd_CPreviewViewEx__IEAAHPEAVCDC___Z(
    void* pThis, CDC* pDC)
{
    return impl__OnEraseBkgnd_CPreviewView__IEAAHPEAVCDC___Z(pThis, pDC);
}
// Symbol: ?OnSize@CPreviewViewEx@@IEAAXIHH@Z
extern "C" void MS_ABI impl__OnSize_CPreviewViewEx__IEAAXIHH_Z(
    void* pThis, unsigned int nType, int cx, int cy)
{
    impl__OnSize_CPreviewView__IEAAXIHH_Z(pThis, nType, cx, cy);
}
// Retail RVA 0xc07c0: size both toolbar windows to the parent client width,
// cache the extent, and recalculate the frame only when that extent changes.
// Symbol: ?SetToolbarSize@CPreviewViewEx@@IEAAXXZ
extern "C" void MS_ABI impl__SetToolbarSize_CPreviewViewEx__IEAAXXZ(void* pThis) {
    auto& state = ExState(pThis);
    auto* toolbar = reinterpret_cast<CWnd*>(state.toolbar);
    if (!toolbar->m_hWnd) return;
    CSize size;
    using FixedLayout = CSize* (MS_ABI*)(void*, CSize*, BOOL, BOOL);
    WindowSlot<FixedLayout>(toolbar, 0x4d0 / 8)(toolbar, &size, TRUE, TRUE);
    CFrameWnd* frame = impl__AFXGetParentFrame__YAPEAVCFrameWnd__PEBVCWnd___Z(static_cast<CWnd*>(pThis));
    RECT client{}, rect{};
    ::GetClientRect(frame->m_hWnd, &client);
    size.cx = client.right - client.left;
    ::GetWindowRect(toolbar->m_hWnd, &rect);
    impl__ScreenToClient_CWnd__QEBAXPEAUtagRECT___Z(frame, &rect);
    impl__SetWindowPos_CWnd__QEAAHPEBV1_HHHHI_Z(
        state.base.toolbar, nullptr, rect.left, rect.top, size.cx, size.cy, 0x54);
    using PanePosition = void* (MS_ABI*)(void*, const CWnd*, int, int, int, int, UINT, void*);
    WindowSlot<PanePosition>(toolbar, 0x480 / 8)(
        toolbar, nullptr, 0, 0, size.cx, size.cy, 0x54, nullptr);
    reinterpret_cast<DialogBarSizeImage*>(state.base.toolbar)->defaultSize.cy = size.cy;
    if (state.recentSize.cx != size.cx || state.recentSize.cy != size.cy) {
        state.recentSize = size;
        using Recalc = void (MS_ABI*)(void*, BOOL);
        WindowSlot<Recalc>(frame, 0x300 / 8)(frame, TRUE);
        ::UpdateWindow(frame->m_hWnd);
    }
}
