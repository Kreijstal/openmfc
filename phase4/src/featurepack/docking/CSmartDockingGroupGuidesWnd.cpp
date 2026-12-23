// CSmartDockingGroupGuidesWnd — OpenMFC implementation.
// Sources: manual_small_stub_implementations.cpp
//
// The window that paints the central smart-docking "diamond" (the five group
// markers).  Retail declaration: atlmfc/include/afxsmartdockingguide.h:113,
// `class CSmartDockingGroupGuidesWnd : public CWnd` (friend
// CSmartDockingGroupGuidesManager) with protected members m_pCentralGroup,
// m_brBaseBackground, m_brBaseBorder, in that order.  include/openmfc declares
// no such class, so every body below works on `void* pThis` through the layout
// pinned in S_SdGroupGuidesWnd.
//
// Retail layout, read from the constructor ??0CSmartDockingGroupGuidesWnd@@IEAA@XZ
// (entry RVA 0x12f7d0, mfc140u) and from OnPaint (0x12fb70) and Update
// (0x12f960), all mfc140u:
//   +0x000  CWnd base (0xe8 bytes; the ctor calls ??0CWnd@@QEAA@XZ, 0x28a700
//           mfc140u, then stores the class vftable, VA 0x18030f788 mfc140u)
//   +0x040  CWnd::m_hWnd
//   +0x0e8  CSmartDockingGroupGuidesManager* m_pCentralGroup   (ctor: NULL)
//   +0x0f0  CBrush m_brBaseBackground   (CBrush vftable VA 0x1802dde08 mfc140u,
//                                        m_hObject at +0xf8)
//   +0x100  CBrush m_brBaseBorder       (same vftable, m_hObject at +0x108)
//   sizeof == 0x110 (CSmartDockingGroupGuidesManager.cpp pins this object as
//   its 0x110-byte m_Wnd member at +0x8 .. +0x118).
// OnPaint and Update pass &m_brBaseBackground (this+0xf0) and &m_brBaseBorder
// (this+0x100) to DrawCentralGroupGuides and load m_pCentralGroup from
// this+0xe8, which agrees with the declaration order above.
//
// Where the handlers live.  mfc140u_rva_symbols.json names none of OnClose,
// OnEraseBkgnd, OnPaint or Update; mfc140u.dll's own export address table
// (ordrva.py, ordinals from mfc_complete_ordinal_mapping.json) resolves them:
//     ordinal  8881  OnClose       0x27d0     (the shared bare `ret`)
//     ordinal  9790  OnEraseBkgnd  0x3a60     (the shared `mov $1,%eax; ret`)
//     ordinal 10761  OnPaint       0x12fb70
//     ordinal 14101  Update        0x12f960
// and the retail class message map (VA 0x18030f6e8 mfc140u, returned by
// GetMessageMap at 0x12f950; base map CWnd's; dumped with msgmap_u.py) agrees:
//     WM_PAINT      sig 19  0x12fb70
//     WM_CLOSE      sig 19  0x27d0
//     WM_ERASEBKGND sig  1  0x3a60

#include "SmartDockingGroupSupport.h"
#include "detail/Pane16MsgmapSupport.h"
#include "detail/ManualSmallStubImplementationsSupport.h"
#include "detail/CMemDCSupport.h"
#include "featurepack/docking/SmartDockingThemeSupport.h"

#include <cstddef>
#include <new>
#include "detail/ClassTables.h"

extern "C" CPaintDC* MS_ABI impl___0CPaintDC__QEAA_PEAVCWnd___Z(CPaintDC* pThis, CWnd* pWnd);   // core/gdi/CPaintDC.cpp
extern "C" void MS_ABI impl___1CPaintDC__UEAA_XZ(CPaintDC* pThis);                             // core/gdi/CPaintDC.cpp
extern "C" CClientDC* MS_ABI impl___0CClientDC__QEAA_PEAVCWnd___Z(CClientDC* pThis, CWnd* pWnd);   // core/gdi/CClientDC.cpp
extern "C" void MS_ABI impl___1CClientDC__UEAA_XZ(CClientDC* pThis);                           // core/gdi/CClientDC.cpp
extern "C" CDC* MS_ABI impl___0CDC__QEAA_XZ(CDC* pThis);                                       // core/gdi/CDCMessageSupport.cpp
extern "C" void MS_ABI impl___1CDC__UEAA_XZ(CDC* pThis);                                       // core/gdi/CDCMessageSupport.cpp
extern "C" BOOL MS_ABI impl__Attach_CDC__QEAAHPEAUHDC_____Z(CDC* pThis, HDC hDC);               // core/gdi/CDCHandleMap.cpp
extern "C" HBITMAP MS_ABI impl__CreateBitmap_32_CDrawingManager__SAPEAUHBITMAP____AEBVCSize__PEAPEAX_Z(
    const CSize* pSize, void** pBits);                                                        // core/gdi/CDrawingManager.cpp
// featurepack/docking/CSmartDockingGroupGuidesManager.cpp
extern "C" void MS_ABI impl__DrawCentralGroupGuides_CSmartDockingGroupGuidesManager__IEAAXAEAVCDC__AEAVCBrush__1VCRect___Z(
    void* pThis, CDC* pDC, CBrush* pbrBaseBackground, CBrush* pbrBaseBorder, const RECT* prectClient);

using openmfc::detail::SmartDockingGroupWindow;
namespace openmfc::detail::pane16msgmap {
namespace {
using ThisClass = SmartDockingGroupWindow;
const AFX_MSGMAP_ENTRY groupGuideEntries[] = {
    ON_WM_PAINT()
    ON_WM_CLOSE()
    ON_WM_ERASEBKGND()
    {0, 0, 0, 0, AfxSig_end, nullptr}
};
} // namespace
const AFX_MSGMAP classCSmartDockingGroupGuidesWnd_msgmap = {gbm_CSmartDockingGroupGuidesWnd, groupGuideEntries};
} // namespace openmfc::detail::pane16msgmap

const AFX_MSGMAP* SmartDockingGroupWindow::GetMessageMap() const {
    return &classCSmartDockingGroupGuidesWnd_msgmap;
}

SmartDockingGroupWindow::SmartDockingGroupWindow() {
    COLORREF background = ::GetSysColor(COLOR_BTNFACE);
    COLORREF border = ::GetSysColor(COLOR_BTNSHADOW);
    SdGetBaseGuideColors(background, border);
    const auto& params = SdParams();
    m_brBaseBackground.Attach(::CreateSolidBrush(
        params.m_clrBaseBackground == CLR_INVALID ? background : params.m_clrBaseBackground));
    m_brBaseBorder.Attach(::CreateSolidBrush(
        params.m_clrBaseBorder == CLR_INVALID ? border : params.m_clrBaseBorder));
}

// Symbol: ??0CSmartDockingGroupGuidesWnd@@IEAA@XZ
extern "C" void* MS_ABI impl___0CSmartDockingGroupGuidesWnd__IEAA_XZ(void* pThis) {
    const openmfc::detail::tables::InstallOnReturn installTable(pThis, openmfc::detail::tables::of::CSmartDockingGroupGuidesWnd);
    return new (pThis) SmartDockingGroupWindow();
}

// Symbol: ?OnClose@CSmartDockingGroupGuidesWnd@@QEAAXXZ
// The export (ordinal 8881) resolves in mfc140u.dll's export table to RVA
// 0x27d0 (mfc140u), a COMDAT-folded body that is a single `ret 0` (bytes
// c2 00 00, i.e. a plain return); the WM_CLOSE
// entry of the retail message map points there too.  Retail therefore does
// nothing on WM_CLOSE -- in particular it does not call CWnd::OnClose /
// Default(), so the diamond window cannot be closed by WM_CLOSE.  The empty body
// below IS the complete retail behaviour, not a placeholder.
extern "C" void MS_ABI impl__OnClose_CSmartDockingGroupGuidesWnd__QEAAXXZ(void* pThis) {
    (void)pThis;
}

// Symbol: ?OnEraseBkgnd@CSmartDockingGroupGuidesWnd@@QEAAHPEAVCDC@@@Z
// The export (ordinal 9790) resolves in mfc140u.dll's export table to RVA
// 0x3a60 (mfc140u), the COMDAT-folded `mov $1,%eax; ret` (also the
// WM_ERASEBKGND entry of the retail message map): return TRUE without erasing,
// pDC unused.  Complete transcription.
extern "C" int MS_ABI impl__OnEraseBkgnd_CSmartDockingGroupGuidesWnd__QEAAHPEAVCDC___Z(
    void* pThis, CDC* pDC) {
    (void)pThis;
    (void)pDC;
    return TRUE;
}

// Symbol: ?OnPaint@CSmartDockingGroupGuidesWnd@@QEAAXXZ
// Transcribed from retail entry RVA 0x12fb70 (mfc140u):
//     CPaintDC dc(this);                                        // 0x2a3d20
//     CMemDC memDC(dc, this);                                   // 0x69f50
//     CDC* pDC = &memDC.GetDC();     // inlined: m_bMemDC (+0x10) ? &m_dcMem (+0x20) : m_dc (+0x8)
//     CRect rectClient(0, 0, 0, 0);
//     ::GetClientRect(m_hWnd, &rectClient);                     // IAT 0x1802c7330
//     CBrush br;  br.Attach(::CreateSolidBrush(                 // IAT 0x1802c6298; Attach 0x2a3ed0
//         CDockingManager::m_SDParams.m_clrTransparent));       // m_SDParams + 0x14
//     ::FillRect(pDC->m_hDC, &rectClient, (HBRUSH)br.m_hObject);   // IAT 0x1802c7208
//     m_pCentralGroup->DrawCentralGroupGuides(*pDC, m_brBaseBackground,
//                                             m_brBaseBorder, rectClient);  // 0x130a70, no NULL test
//     // ~CBrush (~CGdiObject 0x1c6f0: DeleteObject); ~CMemDC (0x6a380); ~CPaintDC (0x2a3dd0)
// DEVIATION: the temporary CBrush is a raw HBRUSH; CGdiObject::Attach / DeleteObject
// only add and remove its permanent handle-map entry in between, which nothing
// observes.
extern "C" void MS_ABI impl__OnPaint_CSmartDockingGroupGuidesWnd__QEAAXXZ(void* pThis) {
    auto* w = static_cast<SmartDockingGroupWindow*>(pThis);
    alignas(void*) unsigned char dcStorage[sizeof(CPaintDC)] = {};
    CPaintDC* pPaintDC = reinterpret_cast<CPaintDC*>(dcStorage);
    impl___0CPaintDC__QEAA_PEAVCWnd___Z(pPaintDC, static_cast<CWnd*>(pThis));
    alignas(void*) unsigned char memStorage[sizeof(S_Cmemdc)] = {};
    S_Cmemdc* pMemDC = reinterpret_cast<S_Cmemdc*>(memStorage);
    impl___0CMemDC__QEAA_AEAVCDC__PEAVCWnd___Z(pMemDC, pPaintDC, pThis);
    CDC* pDC = pMemDC->m_bMemDC ? reinterpret_cast<CDC*>(&pMemDC->m_dcMem) : static_cast<CDC*>(pMemDC->m_dc);
    RECT rectClient = {0, 0, 0, 0};
    ::GetClientRect(w->m_hWnd, &rectClient);
    HBRUSH hbr = ::CreateSolidBrush(SdParams().m_clrTransparent);
    ::FillRect(pDC->m_hDC, &rectClient, hbr);
    RECT rectArg = rectClient;
    impl__DrawCentralGroupGuides_CSmartDockingGroupGuidesManager__IEAAXAEAVCDC__AEAVCBrush__1VCRect___Z(
        w->m_pCentralGroup, pDC, &w->m_brBaseBackground, &w->m_brBaseBorder, &rectArg);
    if (hbr != nullptr) ::DeleteObject(hbr);
    impl___1CMemDC__UEAA_XZ(pMemDC);
    impl___1CPaintDC__UEAA_XZ(pPaintDC);
}

// Symbol: ?Update@CSmartDockingGroupGuidesWnd@@QEAAXXZ
// Transcribed from retail entry RVA 0x12f960 (mfc140u):
//     if (!CDockingManager::m_SDParams.m_bIsAlphaMarkers         // m_SDParams + 0x58
//         && Theme() != 2) {                                     // unexported 0x12ee88
//         ::RedrawWindow(m_hWnd, NULL, NULL,
//                        RDW_INVALIDATE | RDW_ERASE | RDW_UPDATENOW);   // IAT 0x1802c7130, 0x105
//         return;
//     }
//     CRect rectClient(0, 0, 0, 0);  ::GetClientRect(m_hWnd, &rectClient);   // IAT 0x1802c7330
//     CPoint point(0, 0);  CSize size(rectClient.Width(), rectClient.Height());
//     LPVOID pBits = NULL;
//     HBITMAP hBitmap = CDrawingManager::CreateBitmap_32(size, &pBits);   // 0x56580
//     if (hBitmap == NULL) return;
//     CBitmap bitmap;  bitmap.Attach(hBitmap);                   // 0x2a3ed0
//     CClientDC clientDC(this);                                  // 0x2a3b20
//     CDC dc;  dc.Attach(::CreateCompatibleDC(clientDC.m_hDC));  // IAT 0x1802c6288; 0x2a2480
//     CBitmap* pOld = (CBitmap*)CGdiObject::FromHandle(
//         ::SelectObject(dc.m_hDC, bitmap.m_hObject));           // IAT 0x1802c64f8; 0x2a3ea0
//     m_pCentralGroup->DrawCentralGroupGuides(dc, m_brBaseBackground,
//                                             m_brBaseBorder, rectClient);  // 0x130a70
//     BLENDFUNCTION bf = { AC_SRC_OVER, 0, 255, AC_SRC_ALPHA };  // dword 0x01ff0000
//     ::UpdateLayeredWindow(m_hWnd, NULL, NULL, &size, dc.m_hDC, &point,
//                           0, &bf, ULW_ALPHA);                  // IAT 0x1802c6dd8; result ignored
//     CGdiObject::FromHandle(::SelectObject(dc.m_hDC, pOld ? pOld->m_hObject : NULL));
//     // ~CDC (inlined): if (dc.m_hDC != NULL) ::DeleteDC(dc.Detach());   // 0x2a24d0, IAT 0x1802c6148
//     // ~CClientDC (0x2a3be0); ~CBitmap (~CGdiObject 0x1c6f0: DeleteObject)
// The memory DC is a real CDC (DrawCentralGroupGuides draws through it); its ~CDC
// thunk performs the DeleteDC.  DEVIATION: the CBitmap is a raw HBITMAP and the
// FromHandle wrappers are skipped (pOld->m_hObject is the old handle itself); the
// handle-map traffic they cause is not observable.
extern "C" void MS_ABI impl__Update_CSmartDockingGroupGuidesWnd__QEAAXXZ(void* pThis) {
    auto* w = static_cast<SmartDockingGroupWindow*>(pThis);
    if (!w || !w->m_hWnd || !w->m_pCentralGroup) return;
    if (SdParams().m_bIsAlphaMarkers == 0 && SdTheme() != 2) {
        ::RedrawWindow(w->m_hWnd, nullptr, nullptr, RDW_INVALIDATE | RDW_ERASE | RDW_UPDATENOW);
        return;
    }
    RECT rectClient = {0, 0, 0, 0};
    ::GetClientRect(w->m_hWnd, &rectClient);
    POINT point = {0, 0};
    SIZE size = {rectClient.right - rectClient.left, rectClient.bottom - rectClient.top};
    void* pBits = nullptr;
    const CSize csize(size);
    HBITMAP hBitmap = impl__CreateBitmap_32_CDrawingManager__SAPEAUHBITMAP____AEBVCSize__PEAPEAX_Z(&csize, &pBits);
    if (hBitmap == nullptr) {
        return;
    }
    alignas(void*) unsigned char clientStorage[sizeof(CClientDC)] = {};
    CClientDC* pClientDC = reinterpret_cast<CClientDC*>(clientStorage);
    impl___0CClientDC__QEAA_PEAVCWnd___Z(pClientDC, static_cast<CWnd*>(pThis));
    alignas(void*) unsigned char dcStorage[sizeof(CDC)] = {};
    CDC* pDC = reinterpret_cast<CDC*>(dcStorage);
    impl___0CDC__QEAA_XZ(pDC);
    impl__Attach_CDC__QEAAHPEAUHDC_____Z(pDC, ::CreateCompatibleDC(pClientDC->m_hDC));
    HGDIOBJ hOld = ::SelectObject(pDC->m_hDC, hBitmap);
    RECT rectArg = rectClient;
    impl__DrawCentralGroupGuides_CSmartDockingGroupGuidesManager__IEAAXAEAVCDC__AEAVCBrush__1VCRect___Z(
        w->m_pCentralGroup, pDC, &w->m_brBaseBackground, &w->m_brBaseBorder, &rectArg);
    BLENDFUNCTION bf;
    bf.BlendOp = AC_SRC_OVER;
    bf.BlendFlags = 0;
    bf.SourceConstantAlpha = 255;
    bf.AlphaFormat = AC_SRC_ALPHA;
    ::UpdateLayeredWindow(w->m_hWnd, nullptr, nullptr, &size, pDC->m_hDC, &point, 0, &bf, ULW_ALPHA);
    ::SelectObject(pDC->m_hDC, hOld);
    impl___1CDC__UEAA_XZ(pDC);
    impl___1CClientDC__UEAA_XZ(pClientDC);
    ::DeleteObject(hBitmap);
}

void SmartDockingGroupWindow::OnPaint() {
    impl__OnPaint_CSmartDockingGroupGuidesWnd__QEAAXXZ(this);
}
void SmartDockingGroupWindow::OnClose() {
    impl__OnClose_CSmartDockingGroupGuidesWnd__QEAAXXZ(this);
}
BOOL SmartDockingGroupWindow::OnEraseBkgnd(CDC* dc) {
    return impl__OnEraseBkgnd_CSmartDockingGroupGuidesWnd__QEAAHPEAVCDC___Z(this, dc);
}
