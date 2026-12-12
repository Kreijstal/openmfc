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

class CMFCToolBar;
class CMFCToolBarButton;
class CDockingManager;
class CGlobalUtils;
class CBasePane;
extern "C" CFrameWnd* MS_ABI impl__GetTopLevelFrame_CWnd__QEBAPEAVCFrameWnd__XZ(const CWnd*);
extern "C" CWnd* MS_ABI impl__GetDlgItem_CWnd__QEBAPEAV1_H_Z(const CWnd*, int);
extern "C" int MS_ABI impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(const CObject*, const CRuntimeClass*);
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMDIChildWndEx__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCRibbonBar__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCStatusBar__SAPEAUCRuntimeClass__XZ();
extern "C" int MS_ABI impl__CommandToIndex_CMFCToolBar__QEBAHIH_Z(const CMFCToolBar*, unsigned int, int);
extern "C" CMFCToolBarButton* MS_ABI impl__GetButton_CMFCToolBar__QEBAPEAVCMFCToolBarButton__H_Z(const CMFCToolBar*, int);
extern "C" void MS_ABI impl__SetToolBarBtnText_CMFCToolBar__QEAAXIPEB_WHH_Z(CMFCToolBar*, unsigned int, const wchar_t*, int, int);
extern "C" CDockingManager* MS_ABI impl__GetDockingManager_CGlobalUtils__QEAAPEAVCDockingManager__PEAVCWnd___Z(CGlobalUtils*, CWnd*);
extern "C" int MS_ABI impl__AddPane_CDockingManager__QEAAHPEAVCBasePane__HHH_Z(CDockingManager*, CBasePane*, int, int, int);
extern "C" void MS_ABI impl__Initialize_AFX_GLOBAL_DATA__QEAAXXZ(void*);
extern "C" unsigned char impl__afxGlobalData__3UAFX_GLOBAL_DATA__A[720];
extern "C" unsigned char impl__afxGlobalUtils__3VCGlobalUtils__A[];
extern "C" int impl__m_bLargeIcons_CMFCToolBar__1HA;
extern "C" void MS_ABI impl__SetToolbarSize_CPreviewViewEx__IEAAXXZ(void*);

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
    if (result == -1) return -1;
    ++previewCount;
    // Retail 0xc0141-0xc0415: MDI children use their top-level frame's UI.
    auto& state = ExState(pThis);
    CFrameWnd* parent = impl__AFXGetParentFrame__YAPEAVCFrameWnd__PEBVCWnd___Z(static_cast<CWnd*>(pThis));
    CFrameWnd* frame = parent;
    if (impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(parent,
            impl__GetThisClass_CMDIChildWndEx__SAPEAUCRuntimeClass__XZ()))
        frame = impl__GetTopLevelFrame_CWnd__QEBAPEAVCFrameWnd__XZ(parent);
    CWnd* ribbon = impl__GetDlgItem_CWnd__QEBAPEAV1_H_Z(frame, 0xe806);
    if (ribbon && !impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(ribbon,
            impl__GetThisClass_CMFCRibbonBar__SAPEAUCRuntimeClass__XZ())) ribbon = nullptr;
    state.ribbonBar = reinterpret_cast<CMFCRibbonBar*>(ribbon);
    if (ribbon) {
        if (previewCount == 1)
            impl__SetPrintPreviewMode_CMFCRibbonBar__IEAAXH_Z(state.ribbonBar, TRUE);
    } else {
        using namespace openmfc::detail::previewlifetime;
        auto& global = *reinterpret_cast<GlobalSetupImage*>(impl__afxGlobalData__3UAFX_GLOBAL_DATA__A);
        if (!global.initialized) {
            impl__Initialize_AFX_GLOBAL_DATA__QEAAXXZ(&global);
            global.initialized = TRUE;
        }
        const bool colorImages = global.builtIn32BitIcons && global.bitsPerPixel >= 16 &&
            !global.blackHighContrast && !global.whiteHighContrast;
        auto* toolbar = reinterpret_cast<CMFCToolBar*>(state.toolbar);
        using Create = int (MS_ABI*)(void*, CWnd*, DWORD, UINT);
        if (!WindowSlot<Create>(toolbar, 0x650 / 8)(toolbar, state.base.toolbar, 0x50402808, 0xe800)) return 0;
        using Load = int (MS_ABI*)(void*, UINT, UINT, UINT, BOOL, UINT, UINT, UINT);
        if (!WindowSlot<Load>(toolbar, 0x670 / 8)(toolbar, 0x4240, 0, 0, TRUE, 0, 0,
                colorImages ? 0x423d : 0)) return 0;
        auto& setup = *reinterpret_cast<ToolbarSetupImage*>(toolbar);
        setup.owner = static_cast<CWnd*>(pThis)->m_hWnd;
        state.pagesButton = impl__CommandToIndex_CMFCToolBar__QEBAHIH_Z(toolbar, 0xe301, 0);
        auto* button = reinterpret_cast<ButtonSetupImage*>(
            impl__GetButton_CMFCToolBar__QEBAPEAVCMFCToolBarButton__H_Z(toolbar, state.pagesButton));
        state.onePageImage = button->userButton ? button->userImage : button->image;
        int index = impl__CommandToIndex_CMFCToolBar__QEBAHIH_Z(toolbar, 0x423f, 0);
        button = reinterpret_cast<ButtonSetupImage*>(
            impl__GetButton_CMFCToolBar__QEBAPEAVCMFCToolBarButton__H_Z(toolbar, index));
        state.twoPageImage = button->userButton ? button->userImage : button->image;
        using Remove = int (MS_ABI*)(void*, int);
        WindowSlot<Remove>(toolbar, 0x6a8 / 8)(toolbar, index);
        index = impl__CommandToIndex_CMFCToolBar__QEBAHIH_Z(toolbar, 0xe304, 0);
        impl__SetToolBarBtnText_CMFCToolBar__QEAAXIPEB_WHH_Z(toolbar, index, nullptr, TRUE, TRUE);
        index = impl__CommandToIndex_CMFCToolBar__QEBAHIH_Z(toolbar, 0xe300, 0);
        impl__SetToolBarBtnText_CMFCToolBar__QEAAXIPEB_WHH_Z(toolbar, index, nullptr, TRUE, FALSE);
        auto* manager = impl__GetDockingManager_CGlobalUtils__QEAAPEAVCDockingManager__PEAVCWnd___Z(
            reinterpret_cast<CGlobalUtils*>(impl__afxGlobalUtils__3VCGlobalUtils__A), parent);
        impl__AddPane_CDockingManager__QEAAHPEAVCBasePane__HHH_Z(manager,
            reinterpret_cast<CBasePane*>(toolbar), FALSE, FALSE, FALSE);
        if (!impl__m_bScaleLargeImages_CPreviewViewEx__1HA && impl__m_bLargeIcons_CMFCToolBar__1HA) {
            setup.currentButtonSize = setup.buttonSize;
            setup.currentImageSize = setup.imageSize;
        }
        impl__SetToolbarSize_CPreviewViewEx__IEAAXXZ(pThis);
    }
    CWnd* status = impl__GetDlgItem_CWnd__QEBAPEAV1_H_Z(frame, 0xe801);
    if (status && !impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(status,
            impl__GetThisClass_CMFCStatusBar__SAPEAUCRuntimeClass__XZ())) status = nullptr;
    state.statusBar = status;
    if (status && previewCount == 1) {
        using Simple = void (MS_ABI*)(void*, int, int, int);
        WindowSlot<Simple>(status, 0x650 / 8)(status, 0xff, 0, TRUE);
    }
    return 0;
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
