// CPreviewView — OpenMFC implementation.
// Sources: global_other-22_impl.cpp, manual_small_stub_implementations.cpp, viewrich.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/CPreviewViewSupport.h"
#include "detail/ManualSmallStubImplementationsSupport.h"
#include "detail/ViewrichSupport.h"
#include "detail/PreviewRenderingSupport.h"
#include <cwchar>
#include "detail/AuxDataSupport.h"
#include "detail/PreviewLifetimeSupport.h"

extern "C" CWnd* MS_ABI impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(HWND);
extern "C" CWnd* MS_ABI impl__GetDlgItem_CWnd__QEBAPEAV1_H_Z(const CWnd*, int);
extern "C" CWnd* MS_ABI impl__SetFocus_CWnd__QEAAPEAV1_XZ(CWnd*);
extern "C" CFrameWnd* MS_ABI impl__GetParentFrame_CWnd__QEBAPEAVCFrameWnd__XZ(const CWnd*);
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CFrameWnd__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_COleIPFrameWnd__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_COleServerDoc__SAPEAUCRuntimeClass__XZ();
extern "C" int MS_ABI impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(const CObject*, const CRuntimeClass*);
extern "C" void MS_ABI impl__AfxThrowInvalidArgException__YAXXZ();
extern "C" void MS_ABI impl__AfxThrowResourceException__YAXXZ();
extern "C" CPoint* MS_ABI impl__GetDeviceScrollPosition_CScrollView__QEBA_AVCPoint__XZ(const CScrollView*, CPoint*);
extern "C" void MS_ABI impl__OnPrepareDC_CScrollView__UEAAXPEAVCDC__PEAUCPrintInfo___Z(CScrollView*, CDC*, void*);
extern "C" CPen* MS_ABI impl__SelectObject_CDC__QEAAPEAVCPen__PEAV2__Z(CDC*, CPen*);
extern "C" CBrush* MS_ABI impl__SelectObject_CDC__QEAAPEAVCBrush__PEAV2__Z(CDC*, CBrush*);
extern "C" CPoint* MS_ABI impl__SetWindowOrg_CDC__QEAA_AVCPoint__HH_Z(CDC*, CPoint*, int, int);
extern "C" void MS_ABI impl__SetScaleRatio_CPreviewDC__QEAAXHH_Z(void*, int, int);
extern "C" void MS_ABI impl__SetTopLeftOffset_CPreviewDC__QEAAXVCSize___Z(void*, CSize);
extern "C" void MS_ABI impl__PrinterDPtoScreenDP_CPreviewDC__QEBAXPEAUtagPOINT___Z(const void*, POINT*);
extern "C" void MS_ABI impl__MirrorViewportOrg_CPreviewDC__IEAAXXZ(void*);
extern "C" void MS_ABI impl__ClipToPage_CPreviewDC__QEAAXXZ(void*);
extern "C" int MS_ABI impl__AfxExtractSubString__YAHAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__PEB_WH_W_Z(CString*, const wchar_t*, int, wchar_t);

extern "C" void* MS_ABI impl___0CScrollView__IEAA_XZ(void*);
extern "C" void MS_ABI impl___1CScrollView__UEAA_XZ(CScrollView*);
extern "C" CDC* MS_ABI impl___0CDC__QEAA_XZ(CDC*);
extern "C" void MS_ABI impl___1CDC__UEAA_XZ(CDC*);
extern "C" HDC MS_ABI impl__Detach_CDC__QEAAPEAUHDC____XZ(CDC*);
extern "C" void MS_ABI impl___1CPrintInfo__QEAA_XZ(void*);
extern "C" BOOL MS_ABI impl__GetTrueClientSize_CScrollView__IEAAHAEAVCSize__0_Z(CScrollView*, SIZE*, SIZE*);
extern "C" void MS_ABI impl__SetScrollSizes_CScrollView__QEAAXHUtagSIZE__AEBU2_1_Z(CScrollView*, int, SIZE, const SIZE*, const SIZE*);
extern "C" void MS_ABI impl__SetScaledSize_CPreviewView__IEAAXI_Z(void*, unsigned int);

namespace {
using namespace openmfc::detail::previewrendering;
using openmfc::detail::WindowSlot;
using VoidCall = void (MS_ABI*)(void*);
using SaveCall = int (MS_ABI*)(void*);
using RestoreCall = BOOL (MS_ABI*)(void*, int);

bool PreviewIsKindOf(void* object, CRuntimeClass* type) {
    return impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(static_cast<const CObject*>(object), type) != 0;
}
CPoint PreviewScrollPosition(void* self) {
    CPoint result;
    impl__GetDeviceScrollPosition_CScrollView__QEBA_AVCPoint__XZ(static_cast<CScrollView*>(self), &result);
    return result;
}
// Retail nonvirtual CDC helpers 0x2a30c0 / 0x2a3120 update both DCs.
void PreviewMoveTo(CDC* dc, int x, int y) {
    POINT previous{};
    if (dc->m_hDC != dc->m_hAttribDC) ::MoveToEx(dc->m_hDC, x, y, &previous);
    if (dc->m_hAttribDC) ::MoveToEx(dc->m_hAttribDC, x, y, &previous);
}
void PreviewLineTo(CDC* dc, int x, int y) {
    if (dc->m_hAttribDC && dc->m_hAttribDC != dc->m_hDC)
        ::MoveToEx(dc->m_hAttribDC, x, y, nullptr);
    ::LineTo(dc->m_hDC, x, y);
}
}

// Retail RVA 0x280b60: choose the limiting dimension; member aggregate
// returns put this in RCX and the result pointer in RDX.
// Symbol: ?CalcScaleRatio@CPreviewView@@MEAA?AVCSize@@V2@0@Z
extern "C" CSize* MS_ABI impl__CalcScaleRatio_CPreviewView__MEAA_AVCSize__V2_0_Z(
    void* /*pThis*/, CSize* result, CSize windowSize, CSize actualSize)
{
    const int width = ::MulDiv(actualSize.cx, windowSize.cy, actualSize.cy);
    *result = width > windowSize.cx ? CSize(windowSize.cx, actualSize.cx)
                                     : CSize(windowSize.cy, actualSize.cy);
    return result;
}
// Retail RVA 0x280c90: recover the true client extent, reserve the page
// navigation scrollbar in fit mode, then remove the display margins.
// Symbol: ?CalcPageDisplaySize@CPreviewView@@IEAA?AVCSize@@XZ
extern "C" CSize* MS_ABI impl__CalcPageDisplaySize_CPreviewView__IEAA_AVCSize__XZ(
    void* pThis, CSize* result)
{
    SIZE scrollbars{};
    *result = CSize(0, 0);
    impl__GetTrueClientSize_CScrollView__IEAAHAEAVCSize__0_Z(
        static_cast<CScrollView*>(pThis), reinterpret_cast<SIZE*>(result), &scrollbars);
    auto& state = State(pThis);
    if (state.zoomState == 0) {
        const PRINTDLGW* pd = static_cast<PrintDialogImage*>(state.info->dialog)->pd;
        if (pd->nMaxPage != 0xffff && pd->nMaxPage != pd->nMinPage)
            result->cx -= scrollbars.cx;
    }
    state.secondPageOffset = (result->cx - 8) / 2;
    result->cx = state.pageCount == 2 ? (result->cx - 24) / 2 : result->cx - 16;
    result->cy -= 16;
    return result;
}
// Retail (0x180281cc0): store nPage into m_nCurrentPage (0x1E8), clamp it to
// the PDC page range (words at +0x30/+0x32 of the vslot 0x130 object), and in
// fit mode run a recalc helper (0x18028e6c0).  When bUpdate and the page count
// (0x1E4) is non-zero the per-page flag array (0x180, stride 40, flag at
// +0x18) is cleared.  Finally the window is invalidated.  The PDC object and
// the per-page array are unmodeled; the clamp is approximated with
// [1, pageCount] and the flags/recalc are skipped.
// Symbol: ?SetCurrentPage@CPreviewView@@IEAAXIH@Z
extern "C" void MS_ABI impl__SetCurrentPage_CPreviewView__IEAAXIH_Z(
    void* pThis, unsigned int nPage, int bUpdate)
{
    if (!pThis) return;

    unsigned int& cur = PV_UINT(pThis, 0x1E8);
    cur = nPage;

    const int nCount = PV_INT(pThis, 0x1E4);
    if (nCount > 0) {
        if (cur > static_cast<unsigned int>(nCount)) cur = static_cast<unsigned int>(nCount);
        if (cur < 1) cur = 1;
    }

    // TODO(clean-room): retail clamps against the PDC page range (0x210 vslot
    // 0x130, words +0x30/+0x32), runs the recalc helper (0x18028e6c0) when the
    // zoom state (0x1E0) is zero, and clears the per-page flag array at 0x180
    // when bUpdate; those structures are not modeled.
    (void)bUpdate;

    HWND hwnd = PV_HWND(pThis);
    if (hwnd) ::InvalidateRect(hwnd, nullptr, TRUE);
}
// Retail (0x180281780): tail-jump to SetCurrentPage(cur + 1, TRUE).
// Symbol: ?OnNextPage@CPreviewView@@IEAAXXZ
extern "C" void MS_ABI impl__OnNextPage_CPreviewView__IEAAXXZ(void* pThis)
{
    if (!pThis) return;
    impl__SetCurrentPage_CPreviewView__IEAAXIH_Z(
        pThis, PV_UINT(pThis, 0x1E8) + 1, 1);
}
// Retail (0x1802817a0): tail-jump to SetCurrentPage(cur - 1, TRUE).
// Symbol: ?OnPrevPage@CPreviewView@@IEAAXXZ
extern "C" void MS_ABI impl__OnPrevPage_CPreviewView__IEAAXXZ(void* pThis)
{
    if (!pThis) return;
    impl__SetCurrentPage_CPreviewView__IEAAXIH_Z(
        pThis, PV_UINT(pThis, 0x1E8) - 1, 1);
}
// Retail (0x180281720): toggle the two-up/page-change flag at 0x1EC
// (0x1EC = 3 - 0x1EC), latch it into 0x1DC, mirror it into the frame window
// state ([frame + 0x134], frame from the 0x180133930 singleton), then
// tail-jump to SetCurrentPage(cur, TRUE).  The frame mirror is unmodeled.
// Symbol: ?OnNumPageChange@CPreviewView@@IEAAXXZ
extern "C" void MS_ABI impl__OnNumPageChange_CPreviewView__IEAAXXZ(void* pThis)
{
    if (!pThis) return;

    PV_INT(pThis, 0x1EC) = 3 - PV_INT(pThis, 0x1EC);
    PV_INT(pThis, 0x1DC) = PV_INT(pThis, 0x1EC);

    // TODO(clean-room): retail also copies 0x1EC into the main-frame state
    // ([frame + 0x134], frame resolved through the 0x180133930 singleton);
    // not modeled.

    impl__SetCurrentPage_CPreviewView__IEAAXIH_Z(
        pThis, PV_UINT(pThis, 0x1E8), 1);
}
// Retail (0x180281a60): if the zoom state (0x1E0) is not 2, increment it and
// call DoZoom(0, CPoint(0,0)); a saturated state (2) is left alone.
// Symbol: ?OnZoomIn@CPreviewView@@IEAAXXZ
extern "C" void MS_ABI impl__OnZoomIn_CPreviewView__IEAAXXZ(void* pThis)
{
    if (!pThis) return;
    const int zoom = PV_INT(pThis, 0x1E0);
    if (zoom == 2) return;
    PV_INT(pThis, 0x1E0) = zoom + 1;
    impl__DoZoom_CPreviewView__IEAAXIVCPoint___Z(pThis, 0, CPoint(0, 0));
}
// Retail (0x180281aa0): if the zoom state (0x1E0) is not 0, decrement it and
// call DoZoom(0, CPoint(0,0)); a saturated state (0) is left alone.
// Symbol: ?OnZoomOut@CPreviewView@@IEAAXXZ
extern "C" void MS_ABI impl__OnZoomOut_CPreviewView__IEAAXXZ(void* pThis)
{
    if (!pThis) return;
    const int zoom = PV_INT(pThis, 0x1E0);
    if (zoom == 0) return;
    PV_INT(pThis, 0x1E0) = zoom - 1;
    impl__DoZoom_CPreviewView__IEAAXIVCPoint___Z(pThis, 0, CPoint(0, 0));
}
// Retail (0x180281a30): if the new zoom state differs from the stored one
// (0x1E0), store it and call DoZoom(nPage, pt).
// Symbol: ?SetZoomState@CPreviewView@@IEAAXIIVCPoint@@@Z
extern "C" void MS_ABI impl__SetZoomState_CPreviewView__IEAAXIIVCPoint___Z(
    void* pThis, unsigned int nNewState, unsigned int nPage, CPoint pt)
{
    if (!pThis) return;
    if (PV_INT(pThis, 0x1E0) == static_cast<int>(nNewState)) return;
    PV_INT(pThis, 0x1E0) = static_cast<int>(nNewState);
    impl__DoZoom_CPreviewView__IEAAXIVCPoint___Z(pThis, nPage, pt);
}
// Retail (0x180281ae0): in fit mode (zoom state 0x1E0 == 0) the 0x1DC latch is
// copied into 0x1EC and the scroll bars are configured from the PDC page range
// (ShowScrollBar calls); the function then runs SetCurrentPage(cur, TRUE).  In
// zoomed mode 0x1EC is set to 1, the per-page state array (0x180) is shuffled
// and SetCurrentPage(cur + nPage, TRUE) is called.  The scroll/array plumbing
// is unmodeled; the member writes and page transitions are transcribed.
// Symbol: ?DoZoom@CPreviewView@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__DoZoom_CPreviewView__IEAAXIVCPoint___Z(
    void* pThis, unsigned int nPage, CPoint /*pt*/)
{
    if (!pThis) return;

    // TODO(clean-room): retail also configures the scroll ranges through the
    // PDC object (0x210 vslot 0x130) and ShowScrollBar (0x1802c6e48), and in
    // zoomed mode reshuffles the per-page state array at 0x180; unmodeled.
    if (PV_INT(pThis, 0x1E0) == 0) {
        // Fit mode: latch 0x1DC into 0x1EC, then re-show the current page.
        PV_INT(pThis, 0x1EC) = PV_INT(pThis, 0x1DC);
        impl__SetCurrentPage_CPreviewView__IEAAXIH_Z(
            pThis, PV_UINT(pThis, 0x1E8), 1);
    } else {
        // Zoomed mode: mark the page-change flag and jump nPage from the
        // current page.
        PV_INT(pThis, 0x1EC) = 1;
        impl__SetCurrentPage_CPreviewView__IEAAXIH_Z(
            pThis, PV_UINT(pThis, 0x1E8) + nPage, 1);
    }
}
// Retail (0x180280500): delegate to CView::OnCreate (0x180277660); on success
// store lpCreateStruct->lpCreateParams[0x18] (CCreateContext::m_pCurrentFrame)
// at +0x130 and return the base result.
// Symbol: ?OnCreate@CPreviewView@@IEAAHPEAUtagCREATESTRUCTW@@@Z
extern "C" int MS_ABI impl__OnCreate_CPreviewView__IEAAHPEAUtagCREATESTRUCTW___Z(
    void* pThis, CREATESTRUCTW* lpCreateStruct)
{
    if (!pThis) return -1;

    const int nRet = impl__OnCreate_CView__IEAAHPEAUtagCREATESTRUCTW___Z(
        static_cast<CView*>(pThis), lpCreateStruct);
    if (nRet == -1) return -1;

    if (lpCreateStruct && lpCreateStruct->lpCreateParams) {
        // Retail reads [lpCreateParams + 0x18] = CCreateContext::m_pCurrentFrame
        // and stores it at +0x130 (used by the preview-frame navigation).
        PV_PTR(pThis, 0x130) = *reinterpret_cast<void**>(
            static_cast<char*>(lpCreateStruct->lpCreateParams) + 0x18);
    }
    return nRet;
}
// Retail (0x180282130): allocate sizeof(CPreviewView) = 0x218 bytes and call
// the constructor (0x1802802d0, the exported ??0CPreviewView stub).  The
// clean-room class is not declared, so the allocation is a raw 0x218 buffer.
// Symbol: ?CreateObject@CPreviewView@@SAPEAVCObject@@XZ
extern "C" CObject* MS_ABI impl__CreateObject_CPreviewView__SAPEAVCObject__XZ()
{
    void* p = ::operator new(0x218, std::nothrow);
    if (p) {
        impl___0CPreviewView__QEAA_XZ(p);
    }
    return static_cast<CObject*>(p);
}
// Retail (0x180280540): store m_pPrintView at +0x138, allocate the print-info
// wrapper (0x50 bytes) at +0x210 and a preview-font object at +0x140, seed the
// PDC page range flags, then drive the print view's setup virtuals.  Only the
// +0x138 store is modeled; the allocated objects and setup are unmodeled.
// Symbol: ?SetPrintView@CPreviewView@@QEAAHPEAVCView@@@Z
extern "C" int MS_ABI impl__SetPrintView_CPreviewView__QEAAHPEAVCView___Z(
    void* pThis, CView* pPrintView)
{
    if (!pThis) return 0;

    PV_PTR(pThis, 0x138) = pPrintView;

    // TODO(clean-room): retail also allocates and initialises the print-info
    // wrapper (0x210, 0x50 bytes), the preview-font object (0x140, 0x57 bytes)
    // and configures the PDC page-range flags and print-view setup virtuals;
    // not modeled.  Returns TRUE on success.
    return 1;
}
// Retail (0x1802815e0): only does anything in zoom mode (zoom state 0x1E0 != 0),
// where it delegates to the scroll helper 0x1802894a0.
// Symbol: ?OnHScroll@CPreviewView@@IEAAXIIPEAVCScrollBar@@@Z
extern "C" void MS_ABI impl__OnHScroll_CPreviewView__IEAAXIIPEAVCScrollBar___Z(
    void* pThis, unsigned int /*nSBCode*/, unsigned int /*nPos*/, void* /*pScrollBar*/)
{
    if (!pThis) return;
    if (PV_INT(pThis, 0x1E0) != 0) {
        // TODO(clean-room): retail delegates to the zoom-mode scroll helper
        // (0x1802894a0); not modeled.
    }
}
// Retail (0x180282080): for HTCLIENT hits resolves the page under the cursor
// via FindPageRect and installs a cached zoom-hand cursor (loaded lazily into
// 0x1F8), otherwise falls back to IDC_ARROW; non-client hits go to the base
// CWnd::OnSetCursor.  FindPageRect and the base are unmodeled, so the arrow
// cursor is always installed for client hits.
// Symbol: ?OnSetCursor@CPreviewView@@IEAAHPEAVCWnd@@II@Z
extern "C" int MS_ABI impl__OnSetCursor_CPreviewView__IEAAHPEAVCWnd__II_Z(
    void* pThis, void* /*pWnd*/, unsigned int nHitTest, unsigned int /*nMessage*/)
{
    if (!pThis) return 0;

    if (nHitTest == 1 /*HTCLIENT*/) {
        // TODO(clean-room): retail resolves the page under the cursor with
        // FindPageRect and uses a zoom-hand cursor (0x7902) when the cursor is
        // over a page; the page array is unmodeled, so always use IDC_ARROW.
        ::SetCursor(::LoadCursorW(nullptr, MAKEINTRESOURCEW(0x7F00)));
    } else {
        // TODO(clean-room): retail forwards to the base CWnd::OnSetCursor
        // (0x18028ac80); not modeled.
    }
    return 0;
}
// Retail (0x1802808b0): in fit mode clears the per-page flag array (0x180,
// stride 40, +0x18) and tail-jumps to CScrollView::OnSize (0x18028ac80); in
// zoom mode stores the client size (0x114/0x118) and tenths (0x11C/0x120) and
// tail-jumps to CView::OnSize (0x1802888f0).  Both the base handlers and the
// array are unmodeled.
// Symbol: ?OnSize@CPreviewView@@IEAAXIHH@Z
extern "C" void MS_ABI impl__OnSize_CPreviewView__IEAAXIHH_Z(
    void* pThis, unsigned int /*nType*/, int /*cx*/, int /*cy*/)
{
    if (!pThis) return;
    // TODO(clean-room): transcribed partially -- the per-page flag reset and
    // the base OnSize dispatches (0x18028ac80 / 0x1802888f0) depend on
    // unmodeled scroll state; not modeled.
}
// Retail RVA 0x280940: keep focus in the preview toolbar on activation.
// Symbol: ?OnActivateView@CPreviewView@@MEAAXHPEAVCView@@0@Z
extern "C" void MS_ABI impl__OnActivateView_CPreviewView__MEAAXHPEAVCView__0_Z(
    void* pThis, int bActivate, void* /*pActivateView*/, void* /*pDeactiveView*/)
{
    if (!pThis || !bActivate) return;
    CWnd* focus = impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(::GetFocus());
    auto& state = State(pThis);
    if (focus && (!state.toolbar || !::IsWindow(state.toolbar->m_hWnd))) return;
    if (!::IsChild(state.toolbar->m_hWnd, focus ? focus->m_hWnd : nullptr))
        impl__SetFocus_CWnd__QEAAPEAV1_XZ(
            impl__GetDlgItem_CWnd__QEBAPEAV1_H_Z(state.toolbar, 0xe304));
}
// Retail RVA 0x2809d0: destroy the toolbar, restore in-place UI when needed,
// and let the original view end preview (the callback may destroy this view).
// Symbol: ?OnPreviewClose@CPreviewView@@IEAAXXZ
extern "C" void MS_ABI impl__OnPreviewClose_CPreviewView__IEAAXXZ(void* pThis)
{
    if (!pThis) return;
    auto& state = State(pThis);
    void* frame = impl__GetParentFrame_CWnd__QEBAPEAVCFrameWnd__XZ(static_cast<CWnd*>(pThis));
    auto* frameClass = impl__GetThisClass_CFrameWnd__SAPEAUCRuntimeClass__XZ();
    if (!frame || !PreviewIsKindOf(frame, frameClass)) {
        auto* thread = impl__AfxGetModuleThreadState__YAPEAVAFX_MODULE_THREAD_STATE__XZ()->m_pCurrentWinThread;
        using MainWindow = void* (MS_ABI*)(void*);
        frame = thread ? WindowSlot<MainWindow>(thread, 0xf8 / 8)(thread) : nullptr;
    }
    if (!frame || !PreviewIsKindOf(frame, frameClass)) frame = nullptr;

    if (state.toolbar && PV_PTR(state.toolbar, 0xe8) && frame &&
        PreviewIsKindOf(frame, impl__GetThisClass_COleIPFrameWnd__SAPEAUCRuntimeClass__XZ())) {
        void* document = PV_PTR(pThis, 0xe8);
        if (document && PreviewIsKindOf(document, impl__GetThisClass_COleServerDoc__SAPEAUCRuntimeClass__XZ())) {
            WindowSlot<SaveCall>(state.toolbar, 0xd0 / 8)(state.toolbar);
            state.toolbar = nullptr;
            static_cast<InPlaceFrameImage*>(frame)->previewMode = FALSE;
            using ActivateUI = void (MS_ABI*)(void*, BOOL);
            WindowSlot<ActivateUI>(document, 0x2f0 / 8)(document, TRUE);
        }
    }
    if (state.toolbar) WindowSlot<SaveCall>(state.toolbar, 0xd0 / 8)(state.toolbar);
    state.toolbar = nullptr;
    state.info->currentPage = state.currentPage;
    using EndPreview = void (MS_ABI*)(void*, CDC*, void*, POINT, void*);
    WindowSlot<EndPreview>(state.originalView, 0x370 / 8)(
        state.originalView, state.previewDC, state.info, POINT{0, 0}, pThis);
}
// Retail RVA 0x2817c0: resolve the original frame before closing preview.
// Symbol: ?OnPreviewPrint@CPreviewView@@IEAAXXZ
extern "C" void MS_ABI impl__OnPreviewPrint_CPreviewView__IEAAXXZ(void* pThis)
{
    if (!pThis) return;
    CFrameWnd* frame = impl__GetParentFrame_CWnd__QEBAPEAVCFrameWnd__XZ(
        static_cast<CWnd*>(State(pThis).originalView));
    if (!frame) { impl__AfxThrowInvalidArgException__YAXXZ(); return; }
    impl__OnPreviewClose_CPreviewView__IEAAXXZ(pThis);
    impl__AfxGetModuleThreadState__YAPEAVAFX_MODULE_THREAD_STATE__XZ();
    PreviewIsKindOf(frame, impl__GetThisClass_COleIPFrameWnd__SAPEAUCRuntimeClass__XZ());
    ::SendMessageW(frame->m_hWnd, WM_COMMAND, 0xe107, 0);
}
// Retail RVA 0x280ff0: prepare, frame, scale and print each displayed page.
// Symbol: ?OnDraw@CPreviewView@@MEAAXPEAVCDC@@@Z
extern "C" void MS_ABI impl__OnDraw_CPreviewView__MEAAXPEAVCDC___Z(
    void* pThis, void* pDC)
{
    if (!pThis) return;
    auto& state = State(pThis);
    if (!state.printView || !state.printDC.output) return;
    auto* dc = static_cast<CDC*>(pDC);
    auto* printDC = reinterpret_cast<CDC*>(&state.printDC);
    POINT viewport;
    ::GetViewportOrgEx(dc->m_hAttribDC, &viewport);
    int originX = viewport.x, originY = viewport.y;
    CPen border;
    border.Attach(::CreatePen(PS_SOLID, 2, ::GetSysColor(COLOR_WINDOWFRAME)));
    CPen shadow;
    shadow.Attach(::CreatePen(PS_SOLID, 3, ::GetSysColor(COLOR_BTNSHADOW)));
    state.info->continuePrinting = TRUE;
    UINT pageIndex = 0;
    while (pageIndex < state.pageCount) {
        const int savedPrintDC = WindowSlot<SaveCall>(printDC, 0x48 / 8)(printDC);
        using OutputDC = void (MS_ABI*)(void*, HDC);
        WindowSlot<OutputDC>(state.previewDC, 0x30 / 8)(state.previewDC, dc->m_hDC);
        const UINT current = state.currentPage;
        const UINT page = current + pageIndex;
        state.info->currentPage = page;
        using PrintCallback = void (MS_ABI*)(void*, CDC*, void*);
        if (page >= current && page >= pageIndex && page <= MaxPage(state.info))
            WindowSlot<PrintCallback>(state.printView, 0x320 / 8)(state.printView, state.previewDC, state.info);

        auto* info = state.info;
        const int height = ::GetDeviceCaps(state.previewDC->m_hAttribDC, VERTRES);
        const int width = ::GetDeviceCaps(state.previewDC->m_hAttribDC, HORZRES);
        ::SetRect(&info->draw, 0, 0, width, height);
        ::DPtoLP(state.previewDC->m_hAttribDC, reinterpret_cast<POINT*>(&state.info->draw), 2);
        WindowSlot<SaveCall>(dc, 0x48 / 8)(dc);
        PageInfo* pages = state.pages;
        if (pages[pageIndex].ratio.cx == 0) {
            using PositionPage = void (MS_ABI*)(void*, UINT);
            WindowSlot<PositionPage>(pThis, 0x388 / 8)(pThis, pageIndex);
            if (state.zoomState != 0) {
                CPoint position = PreviewScrollPosition(pThis);
                originX = -position.x;
                originY = -position.y;
                if (PV_INT(pThis, 0x124)) {
                    RECT client{};
                    ::GetClientRect(PV_HWND(pThis), &client);
                    if (PV_INT(pThis, 0x10c) < client.right - client.left)
                        originX = (client.right - client.left - PV_INT(pThis, 0x10c)) / 2;
                    if (PV_INT(pThis, 0x110) < client.bottom - client.top)
                        originY = (client.bottom - client.top - PV_INT(pThis, 0x110)) / 2;
                }
            }
        }
        using MapMode = int (MS_ABI*)(void*, int);
        WindowSlot<MapMode>(dc, 0x78 / 8)(dc, MM_TEXT);
        using ViewportOrigin = CPoint* (MS_ABI*)(void*, CPoint*, int, int);
        CPoint previous;
        WindowSlot<ViewportOrigin>(dc, 0x80 / 8)(dc, &previous, originX, originY);
        impl__SetWindowOrg_CDC__QEAA_AVCPoint__HH_Z(dc, &previous, 0, 0);
        using StockObject = CGdiObject* (MS_ABI*)(void*, int);
        WindowSlot<StockObject>(dc, 0x58 / 8)(dc, NULL_BRUSH);
        impl__SelectObject_CDC__QEAAPEAVCPen__PEAV2__Z(dc, &border);
        const RECT& rect = pages[pageIndex].screen;
        ::Rectangle(dc->m_hDC, rect.left, rect.top, rect.right, rect.bottom);
        impl__SelectObject_CDC__QEAAPEAVCPen__PEAV2__Z(dc, &shadow);
        PreviewMoveTo(dc, rect.right + 1, rect.top + 3);
        PreviewLineTo(dc, rect.right + 1, rect.bottom + 1);
        PreviewMoveTo(dc, rect.left + 3, rect.bottom + 1);
        PreviewLineTo(dc, rect.right + 1, rect.bottom + 1);
        RECT interior = rect;
        ++interior.left; ++interior.top;
        interior.right -= 2; interior.bottom -= 2;
        ::FillRect(dc->m_hDC, &interior, static_cast<HBRUSH>(::GetStockObject(WHITE_BRUSH)));
        WindowSlot<RestoreCall>(dc, 0x50 / 8)(dc, -1);

        if (!state.info->continuePrinting || state.currentPage + pageIndex > MaxPage(state.info)) {
            WindowSlot<VoidCall>(state.previewDC, 0x40 / 8)(state.previewDC);
            WindowSlot<RestoreCall>(printDC, 0x50 / 8)(printDC, savedPrintDC);
            if (!pageIndex && state.currentPage > 1)
                impl__SetCurrentPage_CPreviewView__IEAAXIH_Z(pThis, state.currentPage - 1, TRUE);
            break;
        }
        ++pageIndex;
        using DisplayPage = void (MS_ABI*)(void*, UINT, UINT);
        WindowSlot<DisplayPage>(pThis, 0x390 / 8)(pThis, state.currentPage, pageIndex);
        const PageInfo& pageInfo = pages[pageIndex - 1];
        impl__SetScaleRatio_CPreviewDC__QEAAXHH_Z(state.previewDC, pageInfo.ratio.cx, pageInfo.ratio.cy);
        POINT offset{};
        using Escape = int (MS_ABI*)(void*, int, int, const char*, void*);
        WindowSlot<Escape>(state.previewDC, 0xf8 / 8)(state.previewDC, GETPRINTINGOFFSET, 0, nullptr, &offset);
        impl__PrinterDPtoScreenDP_CPreviewDC__QEBAXPEAUtagPOINT___Z(state.previewDC, &offset);
        offset.x += pageInfo.screen.left + originX + 1;
        offset.y += pageInfo.screen.top + originY + 1;
        impl__SetTopLeftOffset_CPreviewDC__QEAAXVCSize___Z(state.previewDC, CSize(offset.x, offset.y));
        // The current offset thunk stores the offset; mirror it as at 0x2814c5.
        impl__MirrorViewportOrg_CPreviewDC__IEAAXXZ(state.previewDC);
        impl__ClipToPage_CPreviewDC__QEAAXXZ(state.previewDC);
        WindowSlot<PrintCallback>(state.printView, 0x360 / 8)(state.printView, state.previewDC, state.info);
        WindowSlot<VoidCall>(state.previewDC, 0x40 / 8)(state.previewDC);
        WindowSlot<RestoreCall>(printDC, 0x50 / 8)(printDC, savedPrintDC);
    }
    // Retail deletes border, then shadow, before the C++ destructors run.
    border.DeleteObject();
    shadow.DeleteObject();
}
// Retail RVA 0x280f10: paint the DC's logical clip box with COLOR_APPWORKSPACE.
// Symbol: ?OnEraseBkgnd@CPreviewView@@IEAAHPEAVCDC@@@Z
extern "C" int MS_ABI impl__OnEraseBkgnd_CPreviewView__IEAAHPEAVCDC___Z(
    void* pThis, void* pDC)
{
    if (!pThis) return 0;
    auto* dc = static_cast<CDC*>(pDC);
    CBrush brush;
    if (!brush.Attach(::CreateSolidBrush(::GetSysColor(COLOR_APPWORKSPACE))))
        impl__AfxThrowResourceException__YAXXZ();
    CBrush* previous = impl__SelectObject_CDC__QEAAPEAVCBrush__PEAV2__Z(dc, &brush);
    RECT clip{};
    using ClipBox = int (MS_ABI*)(const void*, RECT*);
    WindowSlot<ClipBox>(dc, 0xb0 / 8)(dc, &clip);
    ::PatBlt(dc->m_hDC, clip.left, clip.top, clip.right - clip.left, clip.bottom - clip.top, PATCOPY);
    impl__SelectObject_CDC__QEAAPEAVCBrush__PEAV2__Z(dc, previous);
    return 1;
}
// Retail RVA 0x280eb0: unknown page count permits only page one in fit mode;
// scroll mapping starts only after the zoomed page has a scale ratio.
// Symbol: ?OnPrepareDC@CPreviewView@@UEAAXPEAVCDC@@PEAUCPrintInfo@@@Z
extern "C" void MS_ABI impl__OnPrepareDC_CPreviewView__UEAAXPEAVCDC__PEAUCPrintInfo___Z(
    void* pThis, void* pDC, void* pInfo)
{
    if (!pThis) return;
    auto& state = State(pThis);
    if (state.zoomState == 0) {
        if (pInfo) {
            auto* info = static_cast<PrintInfo*>(pInfo);
            info->continuePrinting = MaxPage(info) != 0xffff || info->currentPage == 1;
        }
    } else if (state.pages[0].ratio.cx != 0) {
        impl__OnPrepareDC_CScrollView__UEAAXPEAVCDC__PEAUCPrintInfo___Z(
            static_cast<CScrollView*>(pThis), static_cast<CDC*>(pDC), pInfo);
    }
}
// Retail RVA 0x281d80: select the one-page or range format and send status text.
// Symbol: ?OnDisplayPageNumber@CPreviewView@@MEAAXII@Z
extern "C" void MS_ABI impl__OnDisplayPageNumber_CPreviewView__MEAAXII_Z(
    void* pThis, unsigned int nCurrent, unsigned int nLast)
{
    if (!pThis) return;
    auto* thread = impl__AfxGetModuleThreadState__YAPEAVAFX_MODULE_THREAD_STATE__XZ()->m_pCurrentWinThread;
    CWnd* mainWindow = thread->m_pMainWnd;
    CString format;
    if (impl__AfxExtractSubString__YAHAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__PEB_WH_W_Z(
            &format, State(pThis).info->pageDescription, nLast == 1 ? 0 : 1, L'\n')) {
        wchar_t text[80];
        const int count = nLast == 1
            ? swprintf_s(text, 80, format.GetString(), nCurrent)
            : swprintf_s(text, 80, format.GetString(), nCurrent, nCurrent + nLast - 1);
        if (count > 0) ::SendMessageW(mainWindow->m_hWnd, 0x362, 0, reinterpret_cast<LPARAM>(text));
    }
}
// Retail RVA 0x281830: hit-test displayed page rectangles, including zoom
// centering, then convert the point using the inverse page scale.
// Symbol: ?FindPageRect@CPreviewView@@IEAAHAEAVCPoint@@AEAI@Z
extern "C" int MS_ABI impl__FindPageRect_CPreviewView__IEAAHAEAVCPoint__AEAI_Z(
    void* pThis, CPoint* pPoint, unsigned int* pPage)
{
    if (!pThis) return 0;
    auto& state = State(pThis);
    if (state.zoomState != 0) {
        const CPoint scroll = PreviewScrollPosition(pThis);
        pPoint->x += scroll.x;
        pPoint->y += scroll.y;
    }
    RECT client{};
    ::GetClientRect(PV_HWND(pThis), &client);
    *pPage = 0;
    while (*pPage < state.pageCount) {
        RECT rect = state.pages[*pPage].screen;
        if (state.zoomState != 0) {
            int x = (client.right - client.left - (rect.right - rect.left) - 16) / 2 - 1;
            int y = (client.bottom - client.top - (rect.bottom - rect.top) - 16) / 2 - 1;
            ::OffsetRect(&rect, x < 0 ? 0 : x, y < 0 ? 0 : y);
        }
        if (::PtInRect(&rect, *pPoint)) {
            const PageInfo& page = state.pages[*pPage];
            pPoint->x -= page.screen.left;
            pPoint->y -= page.screen.top;
            pPoint->x = ::MulDiv(pPoint->x, page.ratio.cy, page.ratio.cx);
            pPoint->y = ::MulDiv(pPoint->y, page.ratio.cy, page.ratio.cx);
            return TRUE;
        }
        ++*pPage;
    }
    return 0;
}
// Retail RVA 0x2819d0: only a hit on a page advances the zoom state.
// Symbol: ?OnLButtonDown@CPreviewView@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonDown_CPreviewView__IEAAXIVCPoint___Z(
    void* pThis, unsigned int /*nFlags*/, CPoint point)
{
    unsigned int page;
    if (impl__FindPageRect_CPreviewView__IEAAHAEAVCPoint__AEAI_Z(pThis, &point, &page)) {
        const unsigned int zoom = State(pThis).zoomState;
        impl__SetZoomState_CPreviewView__IEAAXIIVCPoint___Z(
            pThis, zoom == 2 ? 0 : zoom + 1, page, point);
    }
}
// Retail (0x180281600): zoom mode delegates to the scroll helper (0x180289510);
// fit mode runs a scroll-code switch that moves the current page and calls
// SetCurrentPage.  The page movement is coupled to the unmodeled page array.
// Symbol: ?OnVScroll@CPreviewView@@IEAAXIIPEAVCScrollBar@@@Z
extern "C" void MS_ABI impl__OnVScroll_CPreviewView__IEAAXIIPEAVCScrollBar___Z(
    void* pThis, unsigned int /*nSBCode*/, unsigned int /*nPos*/, void* /*pScrollBar*/)
{
    if (!pThis) return;
    // TODO(clean-room): transcribed partially -- retail (0x180281600) handles
    // the scroll-bar codes through the page-state array and scroll helpers
    // (0x180289510); not modeled.
}
// Retail RVA 0x280bb0: get the physical page extent, convert printer pixels
// to screen pixels, and obtain the fit ratio through the overridable slot.
// Symbol: ?PositionPage@CPreviewView@@MEAAXI@Z
extern "C" void MS_ABI impl__PositionPage_CPreviewView__MEAAXI_Z(
    void* pThis, unsigned int nPage)
{
    CSize display;
    impl__CalcPageDisplaySize_CPreviewView__IEAA_AVCSize__XZ(pThis, &display);
    auto& state = State(pThis);
    using Escape = int (MS_ABI*)(void*, int, int, const char*, void*);
    WindowSlot<Escape>(&state.printDC, 0xf8 / 8)(
        &state.printDC, GETPHYSPAGESIZE, 0, nullptr, &state.pages[nPage].unscaled);
    PageInfo& page = state.pages[nPage];
    const auto& metrics = openmfc::detail::GetAuxData();
    page.unscaled.cx = ::MulDiv(page.unscaled.cx, metrics.cxPixelsPerInch, state.printerPPI.cx);
    page.unscaled.cy = ::MulDiv(page.unscaled.cy, metrics.cyPixelsPerInch, state.printerPPI.cy);
    using ScaleRatio = CSize* (MS_ABI*)(void*, CSize*, CSize, CSize);
    const CSize ratio = *WindowSlot<ScaleRatio>(pThis, 0x380 / 8)(
        pThis, &display, display, CSize(page.unscaled.cx, page.unscaled.cy));
    state.pages[nPage].zoomOutRatio = ratio;
    impl__SetScaledSize_CPreviewView__IEAAXI_Z(pThis, nPage);
}
// Retail RVA 0x280d30: interpolate the zoom ratio and position the page,
// updating scroll extents when zoomed in.
// Symbol: ?SetScaledSize@CPreviewView@@IEAAXI@Z
extern "C" void MS_ABI impl__SetScaledSize_CPreviewView__IEAAXI_Z(
    void* pThis, unsigned int nPage)
{
    auto& state = State(pThis);
    PageInfo& page = state.pages[nPage];
    CSize display;
    impl__CalcPageDisplaySize_CPreviewView__IEAA_AVCSize__XZ(pThis, &display);
    const int numerator = page.zoomOutRatio.cx, denominator = page.zoomOutRatio.cy;
    switch (state.zoomState) {
    case 0: page.ratio = page.zoomOutRatio; break;
    case 1:
        page.ratio.cy = denominator;
        page.ratio.cx = (numerator < denominator ? numerator + denominator
                                                : 3 * numerator - denominator) / 2;
        break;
    case 2:
        page.ratio = numerator < denominator ? SIZE{1, 1}
                                             : SIZE{2 * numerator - denominator, denominator};
        break;
    }
    const int width = ::MulDiv(page.unscaled.cx, page.ratio.cx, page.ratio.cy);
    const int height = ::MulDiv(page.unscaled.cy, page.ratio.cx, page.ratio.cy);
    // Retail reloads m_pPageInfo after the arithmetic.
    RECT& rect = state.pages[nPage].screen;
    ::SetRect(&rect, 8, 8, width + 11, height + 11);
    if (state.zoomState == 0) {
        ::OffsetRect(&rect, (display.cx - (rect.right - rect.left)) / 2 - 1,
                           (display.cy - (rect.bottom - rect.top)) / 2 - 1);
        if (nPage == 1) ::OffsetRect(&rect, state.secondPageOffset, 0);
    } else {
        const SIZE total{rect.right - rect.left + 16, rect.bottom - rect.top + 16};
        const SIZE line{};
        impl__SetScrollSizes_CScrollView__QEAAXHUtagSIZE__AEBU2_1_Z(
            static_cast<CScrollView*>(pThis), MM_TEXT, total, reinterpret_cast<const SIZE*>(&display), &line);
    }
}
// Retail RVA 0x280430: release print resources before destroying the bases.
// Symbol: ??1CPreviewView@@UEAA@XZ
extern "C" void MS_ABI impl___1CPreviewView__UEAA_XZ(void* pThis) {
    *static_cast<void* const**>(pThis) = g_retailVft_CPreviewView;
    auto& state = State(pThis);
    auto* printDC = reinterpret_cast<CDC*>(&state.printDC);
    impl__Detach_CDC__QEAAPEAUHDC____XZ(printDC);
    if (state.info) {
        impl___1CPrintInfo__QEAA_XZ(state.info);
        ::operator delete(state.info);
    }
    ::operator delete(state.previewState);
    if (state.previewDC) {
        using Delete = void* (MS_ABI*)(void*, unsigned int);
        WindowSlot<Delete>(state.previewDC, 1)(state.previewDC, 1);
    }
    if (state.magnifyCursor) {
        ::SetCursor(::LoadCursorW(nullptr, IDC_ARROW));
        ::DestroyCursor(state.magnifyCursor);
    }
    impl___1CDC__UEAA_XZ(printDC);
    impl___1CScrollView__UEAA_XZ(static_cast<CScrollView*>(pThis));
}
// Retail RVA 0x2802d0: the page array is embedded; untouched scalar fields
// retain their incoming storage just as in the retail constructor.
// Symbol: ??0CPreviewView@@QEAA@XZ
extern "C" void* MS_ABI impl___0CPreviewView__QEAA_XZ(void* pThis) {
    impl___0CScrollView__IEAA_XZ(pThis);
    *static_cast<void* const**>(pThis) = g_retailVft_CPreviewView;
    auto& state = State(pThis);
    impl___0CDC__QEAA_XZ(reinterpret_cast<CDC*>(&state.printDC));
    for (auto& page : state.embeddedPages) page = {};
    state.printerPPI = {};
    state.center = {};
    state.toolbar = nullptr;
    state.printView = state.originalView = nullptr;
    state.info = nullptr;
    state.previewDC = nullptr;
    state.previewState = nullptr;
    state.magnifyCursor = nullptr;
    state.pageNumberDisplayed = FALSE;
    state.zoomState = 0;
    state.pages = state.embeddedPages;
    state.maxPages = 2;
    static_cast<CScrollView*>(pThis)->m_bCenter = TRUE;
    static_cast<CScrollView*>(pThis)->m_nMapMode = MM_TEXT;
    return pThis;
}
// Symbol: ??0PAGE_INFO@CPreviewView@@QEAA@XZ
extern "C" void* MS_ABI impl___0PAGE_INFO_CPreviewView__QEAA_XZ(void* pThis) {
    return pThis;
}
// Symbol: ?OnUpdateNextPage@CPreviewView@@IEAAXPEAVCCmdUI@@@Z
extern "C" void MS_ABI impl__OnUpdateNextPage_CPreviewView__IEAAXPEAVCCmdUI___Z(void*, CCmdUI* ui) {
    if (ui) impl__Enable_CCmdUI__UEAAXH_Z(ui, TRUE);
}
// Symbol: ?OnUpdateNumPageChange@CPreviewView@@IEAAXPEAVCCmdUI@@@Z
extern "C" void MS_ABI impl__OnUpdateNumPageChange_CPreviewView__IEAAXPEAVCCmdUI___Z(void*, CCmdUI* ui) {
    if (ui) impl__Enable_CCmdUI__UEAAXH_Z(ui, TRUE);
}
// Symbol: ?OnUpdatePrevPage@CPreviewView@@IEAAXPEAVCCmdUI@@@Z
extern "C" void MS_ABI impl__OnUpdatePrevPage_CPreviewView__IEAAXPEAVCCmdUI___Z(void*, CCmdUI* ui) {
    if (ui) impl__Enable_CCmdUI__UEAAXH_Z(ui, TRUE);
}
// Symbol: ?OnUpdateZoomIn@CPreviewView@@IEAAXPEAVCCmdUI@@@Z
extern "C" void MS_ABI impl__OnUpdateZoomIn_CPreviewView__IEAAXPEAVCCmdUI___Z(void*, CCmdUI* ui) {
    if (ui) impl__Enable_CCmdUI__UEAAXH_Z(ui, TRUE);
}
// Symbol: ?OnUpdateZoomOut@CPreviewView@@IEAAXPEAVCCmdUI@@@Z
extern "C" void MS_ABI impl__OnUpdateZoomOut_CPreviewView__IEAAXPEAVCCmdUI___Z(void*, CCmdUI* ui) {
    if (ui) impl__Enable_CCmdUI__UEAAXH_Z(ui, TRUE);
}
