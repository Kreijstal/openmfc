// CMFCVisualManager — OpenMFC implementation.
// Sources: global_mfc-feature-56_impl.cpp, mfccore.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/VisualManagerDrawing.h"
#include <uxtheme.h>
#include <vssym32.h>
#include "detail/RibbonElementSideState.h"
#include "detail/MfccoreSupport.h"
#include "detail/VirtualCall.h"
// CMFCCaptionBar is only forward-declared in afxmfc.h; its retail layout is
// mirrored by openmfc::detail::cmfccaptionbar::CB (m_bDrawBackground at 0x404
// is the flag retail's caption-bar bodies and the two caption-bar visual-manager
// bodies below test -- retail MFC calls it m_bIsMessageBarMode).
#include "detail/CMFCCaptionBarSupport.h"

// CMFCVisualManager exports implemented for the wave2_mfc-feature-56 batch
// (30 symbols). All are virtuals of the base visual manager.
//
// Retail reference: real mfc140u.dll (14.51.36231, x64, MSVC ABI). Every
// color-returning getter reads a COLORREF field of the global AFX_GLOBAL_DATA
// object (base 0x1803c1620 in the retail image). The member offsets were
// cross-verified two ways:
//   * decoding the retail disassembly of each function, and
//   * running a wine probe (tools/harvest/family/vm56_probe.cpp) against the
//     real DLL that records each getter's return values.
// The probed values match ::GetSysColor(...) under Wine, so the impls below
// return ::GetSysColor(...) constants rather than replicating the retail
// "Initialize once, then read m_bInitialized/color field" dance. The verified
// mapping used here:
//
//   0x1648 f5f5f5 clrBtnFace        = COLOR_BTNFACE
//   0x164c a6a6a6 clrBtnShadow      = COLOR_BTNSHADOW
//   0x1650 6a6a6a clrBtnDkShadow    = COLOR_3DDKSHADOW
//   0x1654 000000 clrMenuText       = COLOR_MENUTEXT
//   0x165c 6a6a6a (btn-dkshadow variant) = COLOR_GRAYTEXT
//   0x1660 ffffff clrBtnHilite      = COLOR_BTNHIGHLIGHT
//   0x1664 6a6a6a clrGrayedText     = COLOR_GRAYTEXT
//   0x1670 fa9630 clrHotLinkNormal  = COLOR_HOTLIGHT
//   0x1674 fa9630 clrHotLinkHovered = COLOR_HOTLIGHT
//   0x1680 f5f5f5 clrBarFace        = COLOR_BTNFACE
//   0x1684 a6a6a6 clrBarShadow      = COLOR_BTNSHADOW
//   0x1688 ffffff clrBarHilite      = COLOR_BTNHIGHLIGHT
//   0x168c 6a6a6a clrBarDkShadow    = COLOR_3DDKSHADOW
//   0x1690 e3e3e3 clrBarLight       = COLOR_3DLIGHT
//   0x1694 000000 clrBarText        = COLOR_BTNTEXT
//   0x1698 ffffff clrWindow         = COLOR_WINDOW
//   0x16a8 fa9632 clrActiveCaptionGradient = COLOR_ACTIVECAPTION
//
#include "detail/CMFCTasksPaneTaskSupport.h"
#include "detail/CMFCTasksPaneTaskGroupSupport.h"
#include "openmfc/afxwin.h"
#include "openmfc/afxmfc.h"

#include <cstdint>
#include <cstring>

#ifdef __GNUC__
  #define MS_ABI __attribute__((ms_abi))
#else
  #define MS_ABI
#endif

// Sibling impl__ thunks used by the bodies below (each definition was located
// in the tree before being declared here; see the comment at each call site).
extern "C" int MS_ABI impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(
    const CObject* pThis, const CRuntimeClass* pClass);                 // core/runtime/CObject.cpp
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCBaseToolBar__SAPEAUCRuntimeClass__XZ(); // toolbar/RuntimeClasses.cpp
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCToolBar__SAPEAUCRuntimeClass__XZ();     // toolbar/RuntimeClasses.cpp
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CPane__SAPEAUCRuntimeClass__XZ();           // docking/CPane.cpp
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCShowAllButton__SAPEAUCRuntimeClass__XZ();      // controls/RuntimeClasses.cpp
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCOutlookBarPaneButton__SAPEAUCRuntimeClass__XZ(); // outlookbar/RuntimeClasses.cpp
extern "C" void* MS_ABI impl__GetPane_CPaneFrameWnd__UEBAPEAVCWnd__XZ(void* pThis);              // docking/CPaneFrameWnd.cpp
extern "C" const CObList* MS_ABI impl__GetAllToolbars_CMFCToolBar__SAAEBVCObList__XZ();       // toolbar/CMFCToolBar.cpp
// (impl__FromHandlePermanent_CWnd__SAPEAV1_PEAUHWND_____Z comes from detail/CMFCCaptionBarSupport.h)
extern "C" UINT impl__AFX_WM_CHANGEVISUALMANAGER__3IA;
extern "C" void MS_ABI impl__OnChangeVisualManager_CMFCToolBar__UEAAXXZ(CMFCToolBar* pThis);    // toolbar/CMFCToolBar.cpp
extern "C" void MS_ABI impl__RedrawAll_CPaneFrameWnd__SAXXZ();                                  // docking/CPaneFrameWnd.cpp
extern "C" CWnd* MS_ABI impl__AfxGetMainWnd__YAPEAVCWnd__XZ();                                  // detail/CWinAppSupport.cpp
extern "C" std::int32_t impl__m_bCustomizeMode_CMFCToolBar__1HA;                                // toolbar/StaticData.cpp
// Snapshot accessor for OpenMFC's CFrameImpl::m_lstFrames (the list is owned by
// core/frame/CFrameImpl.cpp and guarded there by its g_frameListMutex; this
// helper, defined there at file scope with external linkage, copies up to
// nCapacity CFrameWnd* under that lock and returns the total count -- a
// (NULL, 0) call sizes the buffer).
extern "C" size_t MS_ABI openmfc_CFrameImpl_CopyFrameList(CFrameWnd** pOut, size_t nCapacity); // core/frame/CFrameImpl.cpp
// ?AFX_WM_CHANGEVISUALMANAGER@@3IA -- the registered message id (export RVA
// 0x3c2508, mfc140u); OpenMFC defines it in core/runtime/Globals.cpp.
extern "C" unsigned int impl__AFX_WM_CHANGEVISUALMANAGER__3IA;                                   // core/runtime/Globals.cpp
extern "C" int MS_ABI impl__GetTabNumberToDetach_CMFCBaseTabCtrl__MEBAHH_Z(
    const CMFCBaseTabCtrl* pThis, int iTab);                                                    // tabs/CMFCBaseTabCtrl.cpp
extern "C" unsigned long MS_ABI impl__GetTabBkColor_CMFCBaseTabCtrl__UEBAKH_Z(
    const CMFCBaseTabCtrl* pThis, int iTab);                                                    // tabs/CMFCBaseTabCtrl.cpp
extern "C" void MS_ABI impl__FillSolidRect_CDC__QEAAXPEBUtagRECT__K_Z(
    CDC* pThis, const RECT* lpRect, unsigned long clr);                                         // core/gdi/CDC.cpp

extern "C" void impl__Draw_CMenuImages__SAXPEAVCDC__W4IMAGES_IDS_1_AEBVCRect__W4IMAGE_STATE_1_AEBVCSize___Z(
    CDC*, int, const CRect*, int, const CSize*);

namespace openmfc::detail::visual {
namespace {
COLORREF Blend(COLORREF first, COLORREF last, int weight) {
    auto part = [weight](int a, int b) { return a + (b - a) * weight / 255; };
    return RGB(part(GetRValue(first), GetRValue(last)), part(GetGValue(first), GetGValue(last)),
               part(GetBValue(first), GetBValue(last)));
}

void Gradient(HDC dc, CRect bounds, COLORREF first, COLORREF last, bool down) {
    const int count = down ? bounds.Height() : bounds.Width();
    if (!dc || count <= 0) return;
    const auto old = ::GetDCBrushColor(dc);
    auto brush = static_cast<HBRUSH>(::GetStockObject(DC_BRUSH));
    for (int i = 0; i < count; ++i) {
        CRect line(bounds);
        if (down) line.bottom = (line.top += i) + 1;
        else line.right = (line.left += i) + 1;
        ::SetDCBrushColor(dc, Blend(first, last, ::MulDiv(i, 255, (std::max)(1, count - 1))));
        ::FillRect(dc, line, brush);
    }
    ::SetDCBrushColor(dc, old);
}

}
}

extern "C" void MS_ABI impl__FillDitheredRect_CMFCToolBarImages__SAXPEAVCDC__AEBVCRect___Z(
    CDC*, const CRect*);
extern "C" void* MS_ABI impl___0CDrawingManager__QEAA_AEAVCDC___Z(void*, void*);
extern "C" void MS_ABI impl___1CDrawingManager__UEAA_XZ(void*);
extern "C" int MS_ABI impl__HighlightRect_CDrawingManager__QEAAHVCRect__HKHK_Z(
    void*, CRect*, int, unsigned long, int, unsigned long);
extern "C" unsigned long MS_ABI impl__GetHotTextColor_CMFCToolBar__SAKXZ();
namespace {
using openmfc::detail::visual::Gradient;

void VmHighlight(CDC* dc, CRect rect) {
    if (!dc || rect.IsRectEmpty()) return;
    alignas(void*) unsigned char storage[16]{};
    impl___0CDrawingManager__QEAA_AEAVCDC___Z(storage, dc);
    impl__HighlightRect_CDrawingManager__QEAAHVCRect__HKHK_Z(storage, &rect, -1, CLR_INVALID, 0, CLR_INVALID);
    impl___1CDrawingManager__UEAA_XZ(storage);
}

// The two brushes returned by GetTabFrameColors are borrowed. Keep their
// wrappers alive across calls, updating the GDI objects after color changes.
struct VmTabBrush {
    CBrush brush;
    COLORREF color = CLR_INVALID;
    CBrush* Get(COLORREF next) {
        if (next != color) {
            if (auto handle = ::CreateSolidBrush(next)) {
                if (brush.GetSafeHandle()) brush.DeleteObject();
                brush.Attach(handle);
                color = next;
            }
        }
        return &brush;
    }
};

void VmDither(CDC* dc, const CRect& rect) {
    impl__FillDitheredRect_CMFCToolBarImages__SAXPEAVCDC__AEBVCRect___Z(dc, &rect);
}
}
namespace {

// Mirror of CList<CObject*, CObject*>::CNode (include/openmfc/afx.h), the node a
// CObList::POSITION points at.  CObList::GetHeadPosition / GetNext are inline in
// retail MFC, so they have no export and no impl__ thunk; the exported FindIndex
// thunk plus this read-only view is how a CObList is walked from another
// translation unit (the same pattern docking/CDockingPanesRow.cpp uses).
struct VmObNode {
    VmObNode* pNext;
    VmObNode* pPrev;
    CObject*  data;
};
static_assert(sizeof(CObList::POSITION) == sizeof(void*), "POSITION is one pointer");

inline VmObNode* VmNodeFromPos(CObList::POSITION pos)
{
    VmObNode* p = nullptr;
    std::memcpy(&p, &pos, sizeof(p));
    return p;
}

// Walks OpenMFC's GetAllToolbars list and hands every toolbar that
// IsKindOf(pClass) and whose HWND still maps to a permanent CWnd -- the filter
// both AdjustToolbars and RedrawAll apply to retail's gAllToolbars list -- to
// `fn`.  The matching bars are snapshotted first, because OpenMFC's
// GetAllToolbars rebuilds its CObList on every call (see
// toolbar/CMFCToolBar.cpp), so a node pointer must not be held across the
// per-toolbar callbacks.  (malloc rather than std::vector: the latter drags in
// libstdc++ throw helpers this DLL does not link.)
void VmForEachLiveToolBar(CRuntimeClass* pClass, void (*fn)(CMFCToolBar*))
{
    const CObList* pList = impl__GetAllToolbars_CMFCToolBar__SAAEBVCObList__XZ();
    if (pList == nullptr) return;
    size_t n = 0;
    for (VmObNode* p = VmNodeFromPos(pList->FindIndex(0));
         p != nullptr; p = p->pNext) {
        ++n;
    }
    if (n == 0) return;
    CMFCToolBar** bars = static_cast<CMFCToolBar**>(std::malloc(n * sizeof(CMFCToolBar*)));
    if (bars == nullptr) return;
    size_t count = 0;
    for (VmObNode* p = VmNodeFromPos(pList->FindIndex(0));
         p != nullptr && count < n; p = p->pNext) {
        CObject* pObj = p->data;
        if (pObj == nullptr) continue;
        if (!impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(pObj, pClass)) continue;
        CMFCToolBar* pBar = static_cast<CMFCToolBar*>(pObj);
        if (impl__FromHandlePermanent_CWnd__SAPEAV1_PEAUHWND_____Z(pBar->m_hWnd) == nullptr) continue;
        bars[count++] = pBar;
    }
    for (size_t i = 0; i < count; ++i) fn(bars[i]);
    std::free(bars);
}

// Walks OpenMFC's copy of CFrameImpl::m_lstFrames (see the accessor declared
// above) and hands every frame whose HWND still maps to a permanent CWnd -- the
// filter retail's AdjustFrames and RedrawAll both apply per node -- to `fn`.
// The list is snapshotted first rather than walked in place because `fn`
// sends / redraws synchronously and CFrameImpl.cpp's own comment notes that
// can re-enter AddFrame / RemoveFrame (the accessor holds a non-recursive
// mutex, so walking under it would deadlock).  The FromHandlePermanent test is
// still made per frame, immediately before `fn`, as retail does.
// DEVIATIONS: a NULL entry is skipped -- AddFrame(NULL) can enqueue one, and
// retail would fault reading its m_hWnd; and the snapshot entries are not
// re-checked against the live list, so a frame that one callback removes AND
// deletes before its turn is still dereferenced (retail's live walk has the
// equivalent hazard for the node it has already stepped to).
void VmForEachLiveFrame(void (*fn)(CFrameWnd*))
{
    const size_t n = openmfc_CFrameImpl_CopyFrameList(nullptr, 0);
    if (n == 0) return;
    CFrameWnd** frames = static_cast<CFrameWnd**>(std::malloc(n * sizeof(CFrameWnd*)));
    if (frames == nullptr) return;
    size_t count = openmfc_CFrameImpl_CopyFrameList(frames, n);
    if (count > n) count = n;   // the list grew between the two calls
    for (size_t i = 0; i < count; ++i) {
        CFrameWnd* pFrame = frames[i];
        if (pFrame == nullptr) continue;   // DEVIATION: retail dereferences unconditionally
        if (impl__FromHandlePermanent_CWnd__SAPEAV1_PEAUHWND_____Z(pFrame->m_hWnd) == nullptr) continue;
        fn(pFrame);
    }
    std::free(frames);
}

} // namespace


//=============================================================================
// Color getters (all read AFX_GLOBAL_DATA color fields in retail)
//=============================================================================













//=============================================================================
// On* notifications
//=============================================================================


//=============================================================================
// OnDraw* painting routines (conservative no-ops, see header comment)
//=============================================================================

















// CMFCVisualManager::GetPropertyGridGroupColor(CMFCPropertyGridCtrl*) -- retail
// returns clrBtnFace (0x1648) when the grid's +0x5fc flag is zero, else
// clrBarFace (0x1680); both are COLOR_BTNFACE. The +0x5fc member is not
// modeled, so both paths collapse to the same constant.
// Symbol: ?GetPropertyGridGroupColor@CMFCVisualManager@@UEAAKPEAVCMFCPropertyGridCtrl@@@Z
extern "C" unsigned long MS_ABI impl__GetPropertyGridGroupColor_CMFCVisualManager__UEAAKPEAVCMFCPropertyGridCtrl___Z(
    CMFCVisualManager* pThis, CMFCPropertyGridCtrl* /*pGrid*/)
{
    return pThis ? ::GetSysColor(COLOR_BTNFACE) : 0;
}
// CMFCVisualManager::GetPropertyGridGroupTextColor(CMFCPropertyGridCtrl*) --
// retail returns clrBtnDkShadow (0x168c) when the grid's +0x5fc flag is
// nonzero, else the 0x165c button variant; Wine probe shows 0x6a6a6a on both
// paths (the +0x5fc member is not modeled).
// Symbol: ?GetPropertyGridGroupTextColor@CMFCVisualManager@@UEAAKPEAVCMFCPropertyGridCtrl@@@Z
extern "C" unsigned long MS_ABI impl__GetPropertyGridGroupTextColor_CMFCVisualManager__UEAAKPEAVCMFCPropertyGridCtrl___Z(
    CMFCVisualManager* pThis, CMFCPropertyGridCtrl* /*pGrid*/)
{
    return pThis ? ::GetSysColor(COLOR_GRAYTEXT) : 0;
}
// CMFCVisualManager::GetRibbonEditBackgroundColor(...) -- retail returns
// clrWindow (0x1698) when bIsHighlighted && !bIsDisabled, else clrBarFace
// (0x1680). CMFCRibbonRichEditCtrl is not declared in OpenMFC (opaque).
// Symbol: ?GetRibbonEditBackgroundColor@CMFCVisualManager@@UEAAKPEAVCMFCRibbonRichEditCtrl@@HHH@Z
extern "C" unsigned long MS_ABI impl__GetRibbonEditBackgroundColor_CMFCVisualManager__UEAAKPEAVCMFCRibbonRichEditCtrl__HHH_Z(
    CMFCVisualManager* pThis, void* /*pEdit*/, int bIsHighlighted, int /*bIsPaneHighlighted*/, int bIsDisabled)
{
    if (!pThis) return 0;
    return (bIsHighlighted && !bIsDisabled) ? ::GetSysColor(COLOR_WINDOW) : ::GetSysColor(COLOR_BTNFACE);
}
// CMFCVisualManager::GetRibbonHyperlinkTextColor(CMFCRibbonLinkCtrl*) -- retail
// asks the link for IsVisited() (vptr+0x1c8) / IsHighlighted() (vptr+0x1b0)
// and returns clrHotLinkNormalText (0x1670) / clrHotLinkHoveredText (0x1674);
// both are COLOR_HOTLIGHT and the default-constructed link probes as fa9630.
// CMFCRibbonLinkCtrl is not declared in OpenMFC (opaque).
// Symbol: ?GetRibbonHyperlinkTextColor@CMFCVisualManager@@UEAAKPEAVCMFCRibbonLinkCtrl@@@Z
extern "C" unsigned long MS_ABI impl__GetRibbonHyperlinkTextColor_CMFCVisualManager__UEAAKPEAVCMFCRibbonLinkCtrl___Z(
    CMFCVisualManager* pThis, void* /*pLink*/)
{
    return pThis ? ::GetSysColor(COLOR_HOTLIGHT) : 0;
}
// CMFCVisualManager::GetRibbonSliderColors(...) -- faithful transcription of
// the retail body (RVA 0x18dfa0). clrLine is clrBarShadow when disabled,
// else clrBarDkShadow. clrFill is clrBarShadow when hovered-and-pressed,
// clrBarHilite when just hovered, clrBarFace otherwise. Probe-verified.
// Symbol: ?GetRibbonSliderColors@CMFCVisualManager@@UEAAXPEAVCMFCRibbonSlider@@HHHAEAK1@Z
extern "C" void MS_ABI impl__GetRibbonSliderColors_CMFCVisualManager__UEAAXPEAVCMFCRibbonSlider__HHHAEAK1_Z(
    CMFCVisualManager* pThis, CMFCRibbonSlider* /*pSlider*/, int bIsHighlighted, int bIsPressed,
    int bIsDisabled, unsigned long& clrLine, unsigned long& clrFill)
{
    if (!pThis) return;
    clrLine = bIsDisabled ? ::GetSysColor(COLOR_BTNSHADOW) : ::GetSysColor(COLOR_3DDKSHADOW);
    if (bIsHighlighted && bIsPressed) {
        clrFill = ::GetSysColor(COLOR_BTNSHADOW);
    } else if (bIsHighlighted) {
        clrFill = ::GetSysColor(COLOR_BTNHIGHLIGHT);
    } else {
        clrFill = ::GetSysColor(COLOR_BTNFACE);
    }
}
// CMFCVisualManager::GetRibbonStatusBarTextColor(...) -- retail returns
// clrBarText (0x1694) unconditionally (Wine probe: 0x00000000).
// Symbol: ?GetRibbonStatusBarTextColor@CMFCVisualManager@@UEAAKPEAVCMFCRibbonStatusBar@@@Z
extern "C" unsigned long MS_ABI impl__GetRibbonStatusBarTextColor_CMFCVisualManager__UEAAKPEAVCMFCRibbonStatusBar___Z(
    CMFCVisualManager* pThis, CMFCRibbonStatusBar* /*pStatusBar*/)
{
    return pThis ? ::GetSysColor(COLOR_BTNTEXT) : 0;
}
// CMFCVisualManager::GetSmartDockingBaseGuideColors(...) -- retail writes
// clrBarFace (0x1680) then clrBarShadow (0x1684). Probe: (f5f5f5, a6a6a6).
// Symbol: ?GetSmartDockingBaseGuideColors@CMFCVisualManager@@UEAAXAEAK0@Z
extern "C" void MS_ABI impl__GetSmartDockingBaseGuideColors_CMFCVisualManager__UEAAXAEAK0_Z(
    CMFCVisualManager* pThis, unsigned long& clrBaseGroupBackground, unsigned long& clrBaseGroupBorder)
{
    if (!pThis) return;
    clrBaseGroupBackground = ::GetSysColor(COLOR_BTNFACE);
    clrBaseGroupBorder = ::GetSysColor(COLOR_BTNSHADOW);
}
// CMFCVisualManager::GetSmartDockingHighlightToneColor() -- retail returns
// clrActiveCaptionGradient (0x16a8). Probe: 0x00fa9632.
// Symbol: ?GetSmartDockingHighlightToneColor@CMFCVisualManager@@UEAAKXZ
extern "C" unsigned long MS_ABI impl__GetSmartDockingHighlightToneColor_CMFCVisualManager__UEAAKXZ(
    CMFCVisualManager* pThis)
{
    return pThis ? ::GetSysColor(COLOR_ACTIVECAPTION) : 0;
}
// CMFCVisualManager::GetStatusBarPaneTextColor(...) -- faithful transcription
// of the retail body (RVA 0x18b870). CMFCStatusBarPaneInfo is not declared in
// OpenMFC, so it is treated as an opaque buffer with the harvested offsets:
//   +0x14 dwStyle-ish flags (bit 0x04000000 => grayed text)
//   +0x24 clrText (-1 => default text color, else returned verbatim)
// Retail calls __report_rangecheckfailure on a NULL pane; we return a safe
// default instead.
// Symbol: ?GetStatusBarPaneTextColor@CMFCVisualManager@@UEAAKPEAVCMFCStatusBar@@PEAVCMFCStatusBarPaneInfo@@@Z
extern "C" unsigned long MS_ABI impl__GetStatusBarPaneTextColor_CMFCVisualManager__UEAAKPEAVCMFCStatusBar__PEAVCMFCStatusBarPaneInfo___Z(
    CMFCVisualManager* pThis, CMFCStatusBar* /*pStatusBar*/, void* pPane)
{
    if (!pThis) return 0;
    if (pPane == nullptr) return ::GetSysColor(COLOR_WINDOWTEXT); // retail would fault here
    const unsigned char* pane = static_cast<const unsigned char*>(pPane);
    DWORD dwStyle = 0;
    std::memcpy(&dwStyle, pane + 0x14, sizeof(dwStyle));
    if (dwStyle & 0x04000000) { // SBPS_DISABLED-ish flag -> grayed text (0x1664)
        return ::GetSysColor(COLOR_GRAYTEXT);
    }
    DWORD clrText = 0;
    std::memcpy(&clrText, pane + 0x24, sizeof(clrText));
    if (clrText == 0xFFFFFFFF) { // -1 -> default menu text (0x1654, probe: 0x00000000)
        return ::GetSysColor(COLOR_MENUTEXT);
    }
    return clrText; // pane carries its own explicit color
}
// Symbol: ?GetTabFrameColors@CMFCVisualManager@@UEAAXPEBVCMFCBaseTabCtrl@@AEAK11111AEAPEAVCBrush@@2@Z
extern "C" void MS_ABI impl__GetTabFrameColors_CMFCVisualManager__UEAAXPEBVCMFCBaseTabCtrl__AEAK11111AEAPEAVCBrush__2_Z(
    CMFCVisualManager* pThis, const CMFCBaseTabCtrl* pTabWnd, unsigned long& clrDark,
    unsigned long& clrBlack, unsigned long& clrHighlight, unsigned long& clrFace,
    unsigned long& clrDarkShadow, unsigned long& clrLight, CBrush*& pbrFace, CBrush*& pbrBlack) {
    if (!pThis) return;
    clrDark = ::GetSysColor(COLOR_BTNSHADOW);
    clrBlack = ::GetSysColor(COLOR_BTNTEXT);
    clrHighlight = ::GetSysColor(COLOR_BTNHIGHLIGHT);
    clrFace = ::GetSysColor(COLOR_BTNFACE);
    clrDarkShadow = ::GetSysColor(COLOR_3DDKSHADOW);
    clrLight = ::GetSysColor(COLOR_3DLIGHT);
    if (pTabWnd && pTabWnd->IsKindOf(RUNTIME_CLASS(CMFCTabCtrl)) &&
            static_cast<const CMFCTabCtrl*>(pTabWnd)->IsOneNoteStyle()) {
        const int active = pTabWnd->GetActiveTab();
        const COLORREF color = active >= 0 ? openmfc::detail::Virtual<121>(impl__GetTabBkColor_CMFCBaseTabCtrl__UEBAKH_Z)(pTabWnd, active) : CLR_INVALID;
        if (color != CLR_INVALID) clrFace = color;
    }
    static thread_local VmTabBrush face, black;
    pbrFace = face.Get(clrFace);
    pbrBlack = black.Get(clrBlack);
}
// CMFCVisualManager::GetToolTipInfo(...) -- full faithful transcription of the
// retail body (RVA 0x18f0c0); nType is unused. CMFCToolTipInfo is an opaque
// 96-byte blob in OpenMFC, so the fields are written by raw offset (verified
// byte-for-byte against the wine probe of the real CMFCToolTipInfo).
// Symbol: ?GetToolTipInfo@CMFCVisualManager@@UEAAHAEAVCMFCToolTipInfo@@I@Z
extern "C" int MS_ABI impl__GetToolTipInfo_CMFCVisualManager__UEAAHAEAVCMFCToolTipInfo__I_Z(
    CMFCVisualManager* pThis, CMFCToolTipInfo& params, unsigned int /*nType*/)
{
    if (!pThis) return 0;
    int* raw = reinterpret_cast<int*>(&params);
    raw[0x00 / 4] = 0;      // m_bBalloonTooltip = FALSE
    raw[0x04 / 4] = 1;      // m_bDrawIcon = TRUE
    raw[0x08 / 4] = 1;      // m_bDrawDescription = TRUE
    raw[0x0c / 4] = 0;      // m_bRoundedCorners = FALSE
    raw[0x10 / 4] = 1;      // m_bBoldLabel = TRUE
    raw[0x14 / 4] = 1;      // m_bDrawSeparator = TRUE
    raw[0x18 / 4] = 0;      // m_bVislManagerTheme = FALSE
    raw[0x1c / 4] = 200;    // m_nMaxDescrWidth = 200
    raw[0x20 / 4] = -1;     // m_nGradientAngle = -1
    raw[0x24 / 4] = -1;     // m_clrFill = -1
    raw[0x28 / 4] = -1;     // m_clrFillGradient = -1
    raw[0x2c / 4] = -1;     // m_clrText = -1
    raw[0x30 / 4] = -1;     // m_clrBorder = -1
    return TRUE;
}
// Symbol: ?GetToolbarButtonTextColor@CMFCVisualManager@@UEAAKPEAVCMFCToolBarButton@@W4AFX_BUTTON_STATE@1@@Z
extern "C" unsigned long MS_ABI impl__GetToolbarButtonTextColor_CMFCVisualManager__UEAAKPEAVCMFCToolBarButton__W4AFX_BUTTON_STATE_1__Z(
    CMFCVisualManager* pThis, CMFCToolBarButton* pButton, int nState) {
    if (!pThis) return 0;
    const bool disabled = pButton && !impl__m_bCustomizeMode_CMFCToolBar__1HA && (pButton->m_nStyle & 0x40000);
    if (pButton && pButton->IsKindOf(RUNTIME_CLASS(CMFCToolBarMenuButton)) && pButton->m_pWndParent &&
        pButton->m_pWndParent->IsKindOf(RUNTIME_CLASS(CMFCPopupMenuBar))) {
        if (disabled) return ::GetSysColor(COLOR_GRAYTEXT);
        return ::GetSysColor(nState == CMFCVisualManager::ButtonsIsHighlighted ? COLOR_HIGHLIGHTTEXT : COLOR_MENUTEXT);
    }
    if (disabled) return ::GetSysColor(COLOR_GRAYTEXT);
    if (nState == CMFCVisualManager::ButtonsIsHighlighted) return impl__GetHotTextColor_CMFCToolBar__SAKXZ();
    return ::GetSysColor(COLOR_BTNTEXT);
}
// CMFCVisualManager::OnActivateApp(CWnd*, BOOL) -- faithful transcription: the
// export's ordinal resolves (mfc140u export table) to RVA 0x27d0, whose body is
// a bare `ret` -- an ICF-folded empty function shared with, among others,
// OnFillTasksGroupInterior, OnUpdateSystemColors and OnDrawRibbonLabel
// (mfc140u_rva_symbols.json labels that RVA ?AddDockSite@CFrameWndEx@@QEAAXXZ).
// Symbol: ?OnActivateApp@CMFCVisualManager@@UEAAXPEAVCWnd@@H@Z
extern "C" void MS_ABI impl__OnActivateApp_CMFCVisualManager__UEAAXPEAVCWnd__H_Z(
    CMFCVisualManager* /*pThis*/, CWnd* /*pWnd*/, int /*bActive*/)
{
    // Retail is a pure no-op (RVA 0x27d0 is a bare `ret`).
}
// Symbol: ?OnDrawAutoHideButtonBorder@CMFCVisualManager@@UEAAXPEAVCDC@@VCRect@@1PEAVCMFCAutoHideButton@@@Z
extern "C" void MS_ABI impl__OnDrawAutoHideButtonBorder_CMFCVisualManager__UEAAXPEAVCDC__VCRect__1PEAVCMFCAutoHideButton___Z(
    CMFCVisualManager* pThis, CDC* pDC, CRect rectBounds, CRect rectBorderSize, void* pButton) {
    if (!pThis || !pDC || rectBounds.IsRectEmpty()) return;
    const auto color = ::GetSysColor(COLOR_BTNSHADOW);
    const int left = rectBounds.left, top = rectBounds.top;
    const int right = rectBounds.right - 1, bottom = rectBounds.bottom - 1;
    const int l = !!rectBorderSize.left, r = !!rectBorderSize.right;
    const int t = !!rectBorderSize.top, b = !!rectBorderSize.bottom;
    if (l) DrawLine(pDC, left, top + t, left, bottom + 1 - b, color);
    if (r) DrawLine(pDC, right, top + t, right, bottom + 1 - b, color);
    if (t) DrawLine(pDC, left + l, top, right + 1 - r, top, color);
    if (b) DrawLine(pDC, left + l, bottom, right + 1 - r, bottom, color);
}
// Symbol: ?OnDrawBrowseButton@CMFCVisualManager@@UEAAHPEAVCDC@@VCRect@@PEAVCMFCEditBrowseCtrl@@W4AFX_BUTTON_STATE@1@AEAK@Z
extern "C" int MS_ABI impl__OnDrawBrowseButton_CMFCVisualManager__UEAAHPEAVCDC__VCRect__PEAVCMFCEditBrowseCtrl__W4AFX_BUTTON_STATE_1_AEAK_Z(
    CMFCVisualManager* pThis, CDC* pDC, CRect rect, void* pEdit, int nState, COLORREF* pClrText) {
    if (!pThis || !pDC || !pDC->GetSafeHdc()) return FALSE;
    const bool pressed = nState == CMFCVisualManager::ButtonsIsPressed;
    FillSolid(pDC, rect, ::GetSysColor(COLOR_BTNFACE));
    const auto light = ::GetSysColor(COLOR_BTNHIGHLIGHT), shadow = ::GetSysColor(COLOR_BTNSHADOW);
    Draw3dFrame(pDC, rect, pressed ? shadow : light, pressed ? light : shadow);
    rect.DeflateRect(1, 1);
    Draw3dFrame(pDC, rect, pressed ? ::GetSysColor(COLOR_3DDKSHADOW) : light,
                pressed ? light : ::GetSysColor(COLOR_3DDKSHADOW));
    return TRUE;
}
// Symbol: ?OnDrawCaptionBarBorder@CMFCVisualManager@@UEAAXPEAVCDC@@PEAVCMFCCaptionBar@@VCRect@@KH@Z
extern "C" void MS_ABI impl__OnDrawCaptionBarBorder_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCCaptionBar__VCRect__KH_Z(
    CMFCVisualManager* pThis, CDC* pDC, CMFCCaptionBar* pBar, CRect rect,
    unsigned long clrBarBorder, int bFlatBorder) {
    if (!pThis || !pDC) return;
    FillSolid(pDC, rect, clrBarBorder == CLR_INVALID ? ::GetSysColor(COLOR_BTNFACE) : clrBarBorder);
    if (!bFlatBorder)
        Draw3dFrame(pDC, rect, ::GetSysColor(COLOR_BTNHIGHLIGHT), ::GetSysColor(COLOR_BTNSHADOW));
}
// Symbol: ?OnDrawCaptionBarButtonBorder@CMFCVisualManager@@UEAAXPEAVCDC@@PEAVCMFCCaptionBar@@VCRect@@HHHHH@Z
extern "C" void MS_ABI impl__OnDrawCaptionBarButtonBorder_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCCaptionBar__VCRect__HHHHH_Z(
    CMFCVisualManager* pThis, CDC* pDC, CMFCCaptionBar* pBar, CRect rect,
    int bIsPressed, int bIsHighlighted, int bIsDisabled, int bHasDropDownArrow, int bIsSysButton) {
    if (!pThis || !pDC || (bIsSysButton && !bIsHighlighted && !bIsPressed)) return;
    const COLORREF light = ::GetSysColor(bIsDisabled ? COLOR_BTNFACE : COLOR_BTNHIGHLIGHT);
    const COLORREF dark = ::GetSysColor(bIsDisabled ? COLOR_BTNSHADOW : COLOR_3DDKSHADOW);
    if (bIsPressed && !bIsDisabled) Draw3dFrame(pDC, rect, dark, light);
    else Draw3dFrame(pDC, rect, light, dark);
}
// Symbol: ?OnDrawCaptionBarInfoArea@CMFCVisualManager@@UEAAXPEAVCDC@@PEAVCMFCCaptionBar@@VCRect@@@Z
extern "C" void MS_ABI impl__OnDrawCaptionBarInfoArea_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCCaptionBar__VCRect___Z(
    CMFCVisualManager* pThis, CDC* pDC, CMFCCaptionBar* pBar, CRect rect) {
    if (!pThis || !pDC) return;
    auto light = ::GetSysColor(COLOR_BTNHIGHLIGHT), shadow = ::GetSysColor(COLOR_BTNSHADOW);
    Draw3dFrame(pDC, rect, light, shadow);
    rect.DeflateRect(1, 1);
    Draw3dFrame(pDC, rect, shadow, light);
}
// CMFCVisualManager::OnDrawCheckBox(...) -- retail delegates straight to
// OnDrawCheckBoxEx (vtable+0x358): nState = (bChecked != 0), bPressed = FALSE.
// The clean-room OnDrawCheckBoxEx is declared and implemented, so this wrapper
// is a faithful virtual delegation.
// Symbol: ?OnDrawCheckBox@CMFCVisualManager@@UEAAXPEAVCDC@@VCRect@@HHH@Z
extern "C" void MS_ABI impl__OnDrawCheckBox_CMFCVisualManager__UEAAXPEAVCDC__VCRect__HHH_Z(
    CMFCVisualManager* pThis, CDC* pDC, CRect rect, int bHighlighted, int bChecked, int bEnabled)
{
    if (!pThis || !pDC) return;
    pThis->OnDrawCheckBoxEx(pDC, rect, bChecked ? 1 : 0, bHighlighted, FALSE, bEnabled);
}
// Symbol: ?OnDrawDefaultRibbonImage@CMFCVisualManager@@UEAAXPEAVCDC@@VCRect@@HHH@Z
extern "C" void MS_ABI impl__OnDrawDefaultRibbonImage_CMFCVisualManager__UEAAXPEAVCDC__VCRect__HHH_Z(
    CMFCVisualManager* pThis, CDC* pDC, CRect rectImage, int bIsDisabled, int bIsPressed, int bIsHighlighted) {
    if (!pThis || !pDC || rectImage.IsRectEmpty()) return;
    const CPoint pt = rectImage.CenterPoint();
    int radius = (std::min)({8, rectImage.Width() / 2, rectImage.Height() / 2});
    CRect tile(pt.x - radius, pt.y - radius, pt.x + radius, pt.y + radius);
    if (bIsPressed) tile.OffsetRect(1, 1);
    const COLORREF ink = ::GetSysColor(bIsDisabled ? COLOR_GRAYTEXT : COLOR_BTNTEXT);
    FillAndFrame(pDC, tile, ::GetSysColor(COLOR_WINDOW), ink);
    tile.DeflateRect(2, 2);
    FillSolid(pDC, CRect(tile.left, tile.top, tile.right, tile.top + 2),
              ::GetSysColor(bIsDisabled ? COLOR_GRAYTEXT : bIsHighlighted ? COLOR_HIGHLIGHT : COLOR_ACTIVECAPTION));
    for (int y = tile.top + 4; y < tile.bottom; y += 3)
        DrawLine(pDC, tile.left, y, tile.right, y, ink);
}
// Symbol: ?OnDrawMenuLabel@CMFCVisualManager@@UEAAKPEAVCDC@@VCRect@@@Z
extern "C" unsigned long MS_ABI impl__OnDrawMenuLabel_CMFCVisualManager__UEAAKPEAVCDC__VCRect___Z(
    CMFCVisualManager* pThis, CDC* pDC, CRect rect) {
    if (!pThis || !pDC) return 0;
    FillSolid(pDC, rect, ::GetSysColor(COLOR_BTNFACE));
    CRect bar = rect;
    bar.top = (std::max)(bar.top, bar.bottom - 2);
    Gradient(pDC->GetSafeHdc(), bar, ::GetSysColor(COLOR_BTNSHADOW), ::GetSysColor(COLOR_3DDKSHADOW), true);
    return ::GetSysColor(COLOR_MENUTEXT);
}
// Symbol: ?OnDrawRibbonColorPaletteBox@CMFCVisualManager@@UEAAXPEAVCDC@@PEAVCMFCRibbonColorButton@@PEAVCMFCRibbonGalleryIcon@@KVCRect@@HHHHH@Z
extern "C" void MS_ABI impl__OnDrawRibbonColorPaletteBox_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonColorButton__PEAVCMFCRibbonGalleryIcon__KVCRect__HHHHH_Z(
    CMFCVisualManager* pThis, CDC* pDC, void* pColorButton, void* pIcon, unsigned long color,
    CRect rect, int bDrawTopEdge, int bDrawBottomEdge, int bIsHighlighted, int bIsChecked, int bIsDisabled) {
    if (!pThis || !pDC || rect.IsRectEmpty()) return;
    if (bIsHighlighted || bIsChecked) {
        FillAndFrame(pDC, rect, ButtonFillForState(bIsChecked ? CMFCVisualManager::ButtonsIsPressed :
                     CMFCVisualManager::ButtonsIsHighlighted), g_visualBorderColor);
        rect.DeflateRect(2, 2);
    }
    if (color == CLR_INVALID || bIsDisabled) VmDither(pDC, rect);
    else FillSolid(pDC, rect, color);
    const auto edge = ::GetSysColor(COLOR_BTNSHADOW);
    DrawLine(pDC, rect.left, rect.top, rect.left, rect.bottom, edge);
    DrawLine(pDC, rect.right - 1, rect.top, rect.right - 1, rect.bottom, edge);
    if (bDrawTopEdge) DrawLine(pDC, rect.left, rect.top, rect.right, rect.top, edge);
    if (bDrawBottomEdge) DrawLine(pDC, rect.left, rect.bottom - 1, rect.right, rect.bottom - 1, edge);
}
// Symbol: ?OnDrawRibbonDefaultPaneButtonIndicator@CMFCVisualManager@@UEAAXPEAVCDC@@PEAVCMFCRibbonButton@@VCRect@@HH@Z
extern "C" void MS_ABI impl__OnDrawRibbonDefaultPaneButtonIndicator_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonButton__VCRect__HH_Z(
    CMFCVisualManager* pThis, CDC* pDC, CMFCRibbonButton* pButton, CRect rect, int bIsSelected, int bHighlighted) {
    if (!pThis || !pDC) return;
    DrawArrowGlyph(pDC, rect, true, ::GetSysColor(bIsSelected && bHighlighted ? COLOR_HIGHLIGHTTEXT : COLOR_BTNTEXT));
}
// Symbol: ?OnDrawRibbonGalleryButton@CMFCVisualManager@@UEAAXPEAVCDC@@PEAVCMFCRibbonGalleryIcon@@@Z
extern "C" void MS_ABI impl__OnDrawRibbonGalleryButton_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonGalleryIcon___Z(
    CMFCVisualManager* pThis, CDC* pDC, void* pButton) {
    if (!pThis || !pDC || !pButton) return;
    using namespace openmfc::detail::visual;
    DrawRibbon(pDC, pButton, RibbonPart::Fill);
    DrawRibbon(pDC, pButton, RibbonPart::Border);
}
// Symbol: ?OnDrawRibbonKeyTip@CMFCVisualManager@@UEAAXPEAVCDC@@PEAVCMFCRibbonBaseElement@@VCRect@@V?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@@Z
extern "C" void MS_ABI impl__OnDrawRibbonKeyTip_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonBaseElement__VCRect__V__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
    CMFCVisualManager* pThis, CDC* pDC, CMFCRibbonBaseElement* pElement, CRect rect, CString str) {
    if (!pThis || !pDC) return;
    FillAndFrame(pDC, rect, ::GetSysColor(COLOR_INFOBK), ::GetSysColor(COLOR_BTNSHADOW));
    bool disabled = false;
    {
        std::lock_guard<std::recursive_mutex> lock(openmfc::ribbon_side::Mutex());
        if (auto* state = openmfc::ribbon_side::Find(pElement)) disabled = !!state->bIsDisabled;
    }
    DrawRectText(pDC, rect, str.GetString(), ::GetSysColor(disabled ? COLOR_GRAYTEXT : COLOR_INFOTEXT));
}
// Symbol: ?OnDrawRibbonLaunchButton@CMFCVisualManager@@UEAAXPEAVCDC@@PEAVCMFCRibbonLaunchButton@@PEAVCMFCRibbonPanel@@@Z
extern "C" void MS_ABI impl__OnDrawRibbonLaunchButton_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonLaunchButton__PEAVCMFCRibbonPanel___Z(
    CMFCVisualManager* pThis, CDC* pDC, void* pButton, CMFCRibbonPanel* pPanel) {
    if (!pThis || !pDC || !pButton) return;
    using namespace openmfc::detail::visual;
    const CRect rect(openmfc::ribbon_side::Rect(openmfc::ribbon_side::Element(pButton)));
    if (rect.IsRectEmpty()) return;
    const COLORREF color = DrawRibbon(pDC, pButton, RibbonPart::Fill);
    const CSize size{};
    impl__Draw_CMenuImages__SAXPEAVCDC__W4IMAGES_IDS_1_AEBVCRect__W4IMAGE_STATE_1_AEBVCSize___Z(
        pDC, 35, &rect, color == ::GetSysColor(COLOR_GRAYTEXT) ? 1 : 0, &size);
}
// Symbol: ?OnDrawRibbonMenuCheckFrame@CMFCVisualManager@@UEAAXPEAVCDC@@PEAVCMFCRibbonButton@@VCRect@@@Z
extern "C" void MS_ABI impl__OnDrawRibbonMenuCheckFrame_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonButton__VCRect___Z(
    CMFCVisualManager* pThis, CDC* pDC, CMFCRibbonButton* pButton, CRect rect) {
    if (!pThis || !pDC) return;
    VmDither(pDC, rect);
    Draw3dFrame(pDC, rect, ::GetSysColor(COLOR_BTNSHADOW), ::GetSysColor(COLOR_3DDKSHADOW));
}
// Symbol: ?OnDrawRibbonRecentFilesFrame@CMFCVisualManager@@UEAAXPEAVCDC@@PEAVCMFCRibbonMainPanel@@VCRect@@@Z
extern "C" void MS_ABI impl__OnDrawRibbonRecentFilesFrame_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonMainPanel__VCRect___Z(
    CMFCVisualManager* pThis, CDC* pDC, CMFCRibbonMainPanel* pPanel, CRect rect) {
    if (!pThis || !pDC) return;
    FillSolid(pDC, rect, ::GetSysColor(COLOR_WINDOW));
    Draw3dFrame(pDC, rect, ::GetSysColor(COLOR_BTNSHADOW), ::GetSysColor(COLOR_3DDKSHADOW));
}
// Symbol: ?OnDrawSplitterBorder@CMFCVisualManager@@UEAAXPEAVCDC@@PEAVCSplitterWndEx@@VCRect@@@Z
extern "C" void MS_ABI impl__OnDrawSplitterBorder_CMFCVisualManager__UEAAXPEAVCDC__PEAVCSplitterWndEx__VCRect___Z(
    CMFCVisualManager* pThis, CDC* pDC, void* pSplitterWnd, CRect rect) {
    if (!pThis || !pDC) return;
    Draw3dFrame(pDC, rect, ::GetSysColor(COLOR_BTNHIGHLIGHT), ::GetSysColor(COLOR_BTNSHADOW));
    rect.DeflateRect(1, 1);
    FrameSolid(pDC, rect, ::GetSysColor(COLOR_BTNFACE));
}
// Symbol: ?OnDrawSplitterBox@CMFCVisualManager@@UEAAXPEAVCDC@@PEAVCSplitterWndEx@@AEAVCRect@@@Z
extern "C" void MS_ABI impl__OnDrawSplitterBox_CMFCVisualManager__UEAAXPEAVCDC__PEAVCSplitterWndEx__AEAVCRect___Z(
    CMFCVisualManager* pThis, CDC* pDC, void* pSplitterWnd, CRect& rect) {
    if (!pThis || !pDC) return;
    Draw3dFrame(pDC, rect, ::GetSysColor(COLOR_BTNSHADOW), ::GetSysColor(COLOR_BTNFACE));
}
// CMFCVisualManager::AdjustFrames() -- transcription of the retail body
// (RVA 0x184420, mfc140u):
//     for (node = CFrameImpl::m_lstFrames.head /* qword at 0x3b1cc8 */; node; ) {
//         CFrameWnd* pFrame = node->data;                         // +0x10
//         node = node->next;                                      // +0x00
//         if (CWnd::FromHandlePermanent(pFrame->m_hWnd) != NULL)  // 0x28adc0, m_hWnd @ +0x40
//             ::SendMessage(pFrame->m_hWnd, AFX_WM_CHANGEVISUALMANAGER, 0, 0);
//     }
// (?m_lstFrames@CFrameImpl@@ is the CList exported at RVA 0x3b1cc0 (mfc140u),
// so its head pointer is the qword at +0x08; the message id is the exported
// UINT ?AFX_WM_CHANGEVISUALMANAGER@@3IA at RVA 0x3c2508 (mfc140u); the call
// goes through import slot 0x1802c7120, which iatu.py resolves to
// USER32!SendMessageW.)
// DEVIATIONS: the walk runs over a snapshot taken through
// openmfc_CFrameImpl_CopyFrameList rather than over the list's nodes in place
// (the list and its mutex belong to core/frame/CFrameImpl.cpp), and a NULL
// entry is skipped where retail would fault -- see VmForEachLiveFrame.
// Symbol: ?AdjustFrames@CMFCVisualManager@@SAXXZ
extern "C" void MS_ABI impl__AdjustFrames_CMFCVisualManager__SAXXZ() {
    VmForEachLiveFrame([](CFrameWnd* pFrame) {
        ::SendMessage(pFrame->m_hWnd, impl__AFX_WM_CHANGEVISUALMANAGER__3IA, 0, 0);
    });
}
// CMFCVisualManager::AdjustToolbars() -- transcription of the retail body
// (RVA 0x1843b0, mfc140u):
//     for (node = gAllToolbars.head /* 0x3b2098 */; node; node = node->next) {
//         CObject* p = node->data;                              // +0x10
//         if (p == NULL) continue;
//         if (!p->IsKindOf(RUNTIME_CLASS(CMFCToolBar)))          // 0x234cf0 vs 0x3b15f8
//             continue;
//         if (CWnd::FromHandlePermanent(p->m_hWnd) == NULL)      // 0x28adc0, m_hWnd @ +0x40
//             continue;
//         p->vftable[+0x778]();   // CMFCToolBar::OnChangeVisualManager (0x15b6d0)
//     }
// 0x3b2098 is the head pointer of the CObList at 0x3b2090 that
// ?GetAllToolbars@CMFCToolBar@@SAAEBVCObList@@XZ (RVA 0x159610) returns, 0x3b15f8
// is the CRuntimeClass ?GetThisClass@CMFCToolBar@@ hands out, and slot +0x778 of
// the CMFCToolBar vftable (0x3157c8) holds the OnChangeVisualManager export.
// OpenMFC's list comes from the impl__GetAllToolbars thunk (rebuilt from the
// toolbar side table on each call, see toolbar/CMFCToolBar.cpp).
// Deviation: retail dispatches OnChangeVisualManager virtually; OpenMFC's
// CMFCToolBar has no matching vtable slot, so the base thunk is called directly
// and a derived toolbar's override is not reached.
// Symbol: ?AdjustToolbars@CMFCVisualManager@@SAXXZ
extern "C" void MS_ABI impl__AdjustToolbars_CMFCVisualManager__SAXXZ() {
    VmForEachLiveToolBar(impl__GetThisClass_CMFCToolBar__SAPEAUCRuntimeClass__XZ(),
                         impl__OnChangeVisualManager_CMFCToolBar__UEAAXXZ);
}
// Symbol: ?CreateVisualManager@CMFCVisualManager@@KAPEAV1@PEAUCRuntimeClass@@@Z
extern "C" CMFCVisualManager* MS_ABI impl__CreateVisualManager_CMFCVisualManager__KAPEAV1_PEAUCRuntimeClass___Z(CRuntimeClass* pRTI) {
    return CreateVisualManagerFromRuntimeClass(pRTI);
}
// Symbol: ?DestroyInstance@CMFCVisualManager@@SAXH@Z
extern "C" void MS_ABI impl__DestroyInstance_CMFCVisualManager__SAXH_Z(int automatic) {
    if (automatic && g_pVisualManager && !g_pVisualManager->IsAutoDestroy()) return;
    delete g_pVisualManager;
    g_pVisualManager = nullptr;
    SyncVisualManagerExports();
}
// Symbol: ?CreateObject@CMFCVisualManager@@SAPEAVCObject@@XZ
extern "C" CObject* MS_ABI impl__CreateObject_CMFCVisualManager__SAPEAVCObject__XZ() { return new CMFCVisualManager(); }
// Symbol: ?GetThisClass@CMFCVisualManager@@SAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCVisualManager__SAPEAUCRuntimeClass__XZ() { return CMFCVisualManager::GetThisClass(); }
// Symbol: ?GetRuntimeClass@CMFCVisualManager@@UEBAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetRuntimeClass_CMFCVisualManager__UEBAPEAUCRuntimeClass__XZ(CMFCVisualManager* pThis) { return CMFCVisualManager::GetThisClass(); }
// Symbol: ?GetToolbarDisabledTextColor@CMFCVisualManager@@UEAAKXZ
extern "C" unsigned long MS_ABI impl__GetToolbarDisabledTextColor_CMFCVisualManager__UEAAKXZ(CMFCVisualManager* pThis) {
    return pThis ? pThis->CMFCVisualManager::GetToolbarDisabledTextColor() : ::GetSysColor(COLOR_GRAYTEXT);
}
// Symbol: ?GetToolbarHighlightColor@CMFCVisualManager@@UEAAKXZ
extern "C" unsigned long MS_ABI impl__GetToolbarHighlightColor_CMFCVisualManager__UEAAKXZ(CMFCVisualManager* pThis) {
    return pThis ? pThis->CMFCVisualManager::GetToolbarHighlightColor() : ::GetSysColor(COLOR_HIGHLIGHT);
}
// Symbol: ?GetShowAllMenuItemsHeight@CMFCVisualManager@@UEAAHPEAVCDC@@AEBVCSize@@@Z
extern "C" int MS_ABI impl__GetShowAllMenuItemsHeight_CMFCVisualManager__UEAAHPEAVCDC__AEBVCSize___Z(
    CMFCVisualManager* pThis, CDC* pDC, const CSize* pSize) {
    static const CSize defaultSize(0, 16);
    const CSize& size = pSize != nullptr ? *pSize : defaultSize;
    return pThis ? pThis->CMFCVisualManager::GetShowAllMenuItemsHeight(pDC, size) : (size.cy > 0 ? size.cy : 16);
}
// Symbol: ?OnDrawButtonBorder@CMFCVisualManager@@UEAAXPEAVCDC@@PEAVCMFCToolBarButton@@VCRect@@W4AFX_BUTTON_STATE@1@@Z
extern "C" void MS_ABI impl__OnDrawButtonBorder_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCToolBarButton__VCRect__W4AFX_BUTTON_STATE_1__Z(
    CMFCVisualManager* pThis, CDC* pDC, CMFCToolBarButton* pButton, CRect rect, CMFCVisualManager::AFX_BUTTON_STATE state) {
    if (!pThis || !pDC) return;
    pThis->CMFCVisualManager::OnDrawButtonBorder(pDC, pButton, rect, state);
}
// Symbol: ?OnDrawButtonSeparator@CMFCVisualManager@@UEAAXPEAVCDC@@PEAVCMFCToolBarButton@@VCRect@@W4AFX_BUTTON_STATE@1@H@Z
extern "C" void MS_ABI impl__OnDrawButtonSeparator_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCToolBarButton__VCRect__W4AFX_BUTTON_STATE_1_H_Z(
    CMFCVisualManager* pThis, CDC* pDC, CMFCToolBarButton* pButton, CRect rect, CMFCVisualManager::AFX_BUTTON_STATE /*state*/, int bHorz) {
    if (!pThis || !pDC) return;
    pThis->CMFCVisualManager::OnDrawButtonSeparator(pDC, pButton, rect, bHorz);
}
// Symbol: ?OnDrawCaptionButton@CMFCVisualManager@@UEAAXPEAVCDC@@PEAVCMFCCaptionButton@@HHHHH@Z
extern "C" void MS_ABI impl__OnDrawCaptionButton_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCCaptionButton__HHHHH_Z(
    CMFCVisualManager* pThis, CDC* pDC, CMFCCaptionButton* pButton, int active, int horizontal, BOOL maximized, int disabled, int image) {
    if (!pThis || !pDC) return;
    openmfc::detail::visual::DrawCaptionButton(pDC, pButton, active, horizontal, maximized, disabled, image);
}
// Symbol: ?OnDrawFloatingToolbarBorder@CMFCVisualManager@@UEAAXPEAVCDC@@PEAVCMFCBaseToolBar@@VCRect@@2@Z
extern "C" void MS_ABI impl__OnDrawFloatingToolbarBorder_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCBaseToolBar__VCRect__2_Z(
    CMFCVisualManager* pThis, CDC* pDC, CMFCBaseToolBar* pBar, CRect rectBorder, CRect rect) {
    if (!pThis || !pDC) return;
    pThis->CMFCVisualManager::OnDrawFloatingToolbarBorder(pDC, reinterpret_cast<CMFCToolBar*>(pBar), rectBorder, rect);
}
// Symbol: ?OnDrawMenuShadow@CMFCVisualManager@@UEAAXPEAVCDC@@AEBVCRect@@1HHHPEAVCBitmap@@2H@Z
extern "C" void MS_ABI impl__OnDrawMenuShadow_CMFCVisualManager__UEAAXPEAVCDC__AEBVCRect__1HHHPEAVCBitmap__2H_Z(
    CMFCVisualManager* pThis, CDC* pDC, const CRect& rectClient, const CRect& rectExclude, int nDepth, int, int,
    CBitmap* pBmp, CBitmap* pBmp2, COLORREF color) {
    if (!pThis || !pDC) return;
    pThis->CMFCVisualManager::OnDrawMenuShadow(pDC, rectClient, rectExclude, nDepth, 0, 0, pBmp, pBmp2, color);
}
// Symbol: ?OnDrawRibbonCategoryScroll@CMFCVisualManager@@UEAAXPEAVCDC@@PEAVCRibbonCategoryScroll@@@Z
extern "C" void MS_ABI impl__OnDrawRibbonCategoryScroll_CMFCVisualManager__UEAAXPEAVCDC__PEAVCRibbonCategoryScroll___Z(
    CMFCVisualManager* pThis, CDC* pDC, CMFCRibbonCategoryScroll* pScroll) {
    if (!pThis || !pDC) return;
    pThis->CMFCVisualManager::OnDrawRibbonCategoryScroll(pDC, pScroll);
}
// Symbol: ?OnDrawShowAllMenuItems@CMFCVisualManager@@UEAAXPEAVCDC@@VCRect@@W4AFX_BUTTON_STATE@1@@Z
extern "C" void MS_ABI impl__OnDrawShowAllMenuItems_CMFCVisualManager__UEAAXPEAVCDC__VCRect__W4AFX_BUTTON_STATE_1__Z(
    CMFCVisualManager* pThis, CDC* pDC, CRect rect, CMFCVisualManager::AFX_BUTTON_STATE state) {
    if (!pThis || !pDC) return;
    pThis->CMFCVisualManager::OnDrawShowAllMenuItems(pDC, rect, state);
}
// Symbol: ?OnDrawSpinButtons@CMFCVisualManager@@UEAAXPEAVCDC@@VCRect@@HHPEAVCMFCSpinButtonCtrl@@@Z
extern "C" void MS_ABI impl__OnDrawSpinButtons_CMFCVisualManager__UEAAXPEAVCDC__VCRect__HHPEAVCMFCSpinButtonCtrl___Z(
    CMFCVisualManager* pThis, CDC* pDC, CRect rect, int nState, BOOL horizontal, CMFCSpinButtonCtrl* pSpinBtn) {
    if (!pThis || !pDC) return;
    pThis->CMFCVisualManager::OnDrawSpinButtons(pDC, rect, nState, horizontal, nullptr);
}
// Symbol: ?OnDrawPropertySheetListItem@CMFCVisualManager@@UEAAKPEAVCDC@@PEAVCMFCPropertySheet@@VCRect@@HH@Z
extern "C" unsigned long MS_ABI impl__OnDrawPropertySheetListItem_CMFCVisualManager__UEAAKPEAVCDC__PEAVCMFCPropertySheet__VCRect__HH_Z(
    void* pThis, CDC* pDC, void*, const CRect& rect, int nItem, int nState) {
    (void)pThis;
    return DrawPropertySheetListItemFallback(pThis, pDC, rect, nItem, nState);
}
CMFCVisualManager::CMFCVisualManager() : CMFCVisualManager(FALSE) {}
CMFCVisualManager::CMFCVisualManager(int temporary) : m_bIsTemporary(temporary) {
    if (!temporary && g_pVisualManager == nullptr) {
        g_pVisualManager = this;
        SyncVisualManagerExports();
    }
}
CMFCVisualManager::~CMFCVisualManager() {
    if (g_pVisualManager == this) {
        g_pVisualManager = nullptr;
        SyncVisualManagerExports();
    }
}
CMFCVisualManager* CMFCVisualManager::GetInstance() {
    if (!g_pVisualManager) {
        g_pVisualManager = CreateVisualManagerFromRuntimeClass(g_pDefaultVisualManagerClass);
        SyncVisualManagerExports();
        // A manager of the program chooses its colors here.
        if (g_pVisualManager) g_pVisualManager->OnUpdateSystemColors();
    }
    SyncVisualManagerExports();
    return g_pVisualManager;
}
void CMFCVisualManager::SetDefaultManager(CRuntimeClass* pRTI) {
    g_pDefaultVisualManagerClass = pRTI;
    if (g_pDefaultVisualManagerClass == nullptr ||
        !g_pDefaultVisualManagerClass->IsDerivedFrom(RUNTIME_CLASS(CMFCVisualManager))) {
        g_pDefaultVisualManagerClass = RUNTIME_CLASS(CMFCVisualManager);
    }
    if (g_pVisualManager != nullptr) {
        if (g_pVisualManager->IsAutoDestroy()) delete g_pVisualManager;
        g_pVisualManager = nullptr;
    }
    ApplyVisualPaletteForClass(g_pDefaultVisualManagerClass);
    SyncVisualManagerExports();
    // The frames of this thread switch to the new manager right away.
    ::EnumThreadWindows(::GetCurrentThreadId(), +[](HWND window, LPARAM) -> BOOL {
        auto* frame = static_cast<CWnd*>(CWnd::FromHandlePermanent(window));
        if (frame && frame->IsKindOf(RUNTIME_CLASS(CFrameWnd)))
            ::SendMessageW(window, impl__AFX_WM_CHANGEVISUALMANAGER__3IA, 0, 0);
        return TRUE;
    }, 0);
}
void CMFCVisualManager::OnDrawMenuBorder(CDC* pDC, CMFCPopupMenu*, CRect rect) { FrameSolid(pDC, rect, g_visualBorderColor); }
void CMFCVisualManager::OnDrawMenuImage(CDC* pDC, const CRect& rect, const CRect& rectImage) {
    FillSolid(pDC, rect, ::GetSysColor(COLOR_MENU));
    FrameSolid(pDC, rectImage, ::GetSysColor(COLOR_3DSHADOW));
}
void CMFCVisualManager::OnFillBarBackground(CDC* pDC, CBasePane*, CRect rectClient, CRect rectClip, BOOL) {
    FillSolid(pDC, IsDrawableRect(rectClip) ? rectClip : rectClient, g_visualBackgroundColor);
}
void CMFCVisualManager::OnDrawBarGripper(CDC* pDC, CRect rectGripper, BOOL bHorz, CBasePane*) {
    COLORREF color = ::GetSysColor(COLOR_3DSHADOW);
    if (bHorz) {
        for (int y = rectGripper.top + 3; y + 1 < rectGripper.bottom; y += 4) {
            FillSolid(pDC, CRect(rectGripper.left + 3, y, rectGripper.left + 5, y + 2), color);
        }
    } else {
        for (int x = rectGripper.left + 3; x + 1 < rectGripper.right; x += 4) {
            FillSolid(pDC, CRect(x, rectGripper.top + 3, x + 2, rectGripper.top + 5), color);
        }
    }
}
void CMFCVisualManager::OnDrawButtonBorder(CDC* pDC, CMFCToolBarButton*, CRect rect, CMFCVisualManager::AFX_BUTTON_STATE state) {
    FillAndFrame(pDC, rect, ButtonFillForState(state), state == ButtonsIsPressed ? ::GetSysColor(COLOR_3DDKSHADOW) : g_visualBorderColor);
}
void CMFCVisualManager::OnDrawButtonSeparator(CDC* pDC, CMFCToolBarButton*, CRect rect, BOOL bHorz) {
    if (bHorz) {
        int x = (rect.left + rect.right) / 2;
        DrawLine(pDC, x, rect.top + 2, x, rect.bottom - 2, ::GetSysColor(COLOR_3DSHADOW));
    } else {
        int y = (rect.top + rect.bottom) / 2;
        DrawLine(pDC, rect.left + 2, y, rect.right - 2, y, ::GetSysColor(COLOR_3DSHADOW));
    }
}
void CMFCVisualManager::OnDrawCaptionButton(CDC* dc, CMFCCaptionButton* button, BOOL active, BOOL horizontal, BOOL disabled) {
    openmfc::detail::visual::DrawCaptionButton(dc, button, active, horizontal, FALSE, disabled, -1);
}
void CMFCVisualManager::OnDrawCaptionButtonIcon(CDC* dc, CMFCCaptionButton* button, CMenuImages::IMAGES_IDS image,
                                                 BOOL active, BOOL disabled) {
    if (!button || !dc) return;
    const auto rect = button->CMFCCaptionButton::GetRect();
    const CSize size{};
    impl__Draw_CMenuImages__SAXPEAVCDC__W4IMAGES_IDS_1_AEBVCRect__W4IMAGE_STATE_1_AEBVCSize___Z(
        dc, static_cast<int>(image), &rect, disabled ? 1 : active ? 2 : 0, &size);
}

void CMFCVisualManager::OnDrawCheckBoxEx(CDC* pDC, CRect rect, int nState, BOOL bHighlighted, BOOL bPressed, BOOL bEnabled) {
    FillAndFrame(pDC, rect, bEnabled ? ::GetSysColor(COLOR_WINDOW) : ::GetSysColor(COLOR_BTNFACE),
                 (bHighlighted || bPressed) ? g_visualAccentColor : g_visualBorderColor);
    if (nState != 0) {
        COLORREF markColor = ::GetSysColor(bEnabled ? COLOR_BTNTEXT : COLOR_GRAYTEXT);
        DrawLine(pDC, rect.left + 3, (rect.top + rect.bottom) / 2, rect.left + rect.Width() / 2, rect.bottom - 4, markColor);
        DrawLine(pDC, rect.left + rect.Width() / 2, rect.bottom - 4, rect.right - 3, rect.top + 3, markColor);
    }
}
void CMFCVisualManager::OnDrawComboBorder(CDC* pDC, CRect rect, BOOL bDisabled, BOOL bIsDropped, BOOL bIsHighlighted, CMFCToolBarComboBoxButton*) {
    FrameSolid(pDC, rect, bDisabled ? ::GetSysColor(COLOR_GRAYTEXT) : (bIsDropped || bIsHighlighted ? g_visualAccentColor : g_visualBorderColor));
}
void CMFCVisualManager::OnDrawComboDropButton(CDC* pDC, CRect rect, BOOL bDisabled, BOOL bIsDropped, BOOL bIsHighlighted, CMFCToolBarComboBoxButton*) {
    FillAndFrame(pDC, rect, (bIsDropped || bIsHighlighted) ? ButtonFillForState(ButtonsIsHighlighted) : ::GetSysColor(COLOR_BTNFACE),
                 bDisabled ? ::GetSysColor(COLOR_GRAYTEXT) : g_visualBorderColor);
    DrawArrowGlyph(pDC, rect, true, bDisabled ? ::GetSysColor(COLOR_GRAYTEXT) : ::GetSysColor(COLOR_BTNTEXT));
}
void CMFCVisualManager::OnDrawControlBorder(CWnd* pWndCtrl) {
    if (!pWndCtrl || !pWndCtrl->GetSafeHwnd()) return;
    HDC hdc = ::GetWindowDC(pWndCtrl->GetSafeHwnd());
    if (!hdc) return;
    RECT rect{};
    ::GetWindowRect(pWndCtrl->GetSafeHwnd(), &rect);
    ::OffsetRect(&rect, -rect.left, -rect.top);
    HBRUSH brush = ::CreateSolidBrush(g_visualBorderColor);
    if (brush) {
        ::FrameRect(hdc, &rect, brush);
        ::DeleteObject(brush);
    }
    ::ReleaseDC(pWndCtrl->GetSafeHwnd(), hdc);
}
void CMFCVisualManager::OnDrawDockingBarScrollButton(CDC* pDC, CMFCToolBarButton*, BOOL bUp, BOOL bHorz) {
    CRect rect(0, 0, 16, 16);
    FillAndFrame(pDC, rect, ::GetSysColor(COLOR_BTNFACE), g_visualBorderColor);
    DrawArrowGlyph(pDC, rect, bHorz ? false : !bUp, ::GetSysColor(COLOR_BTNTEXT));
}
void CMFCVisualManager::OnDrawEditBorder(CDC* pDC, CRect rect, BOOL bDisabled, BOOL bIsHighlighted, CMFCToolBarEditBoxButton*) {
    FrameSolid(pDC, rect, bDisabled ? ::GetSysColor(COLOR_GRAYTEXT) : (bIsHighlighted ? g_visualAccentColor : g_visualBorderColor));
}
void CMFCVisualManager::OnDrawExpandingBox(CDC* pDC, CRect rect, BOOL bIsOpened, COLORREF colorBox) { DrawPlusMinus(pDC, rect, bIsOpened, colorBox); }
void CMFCVisualManager::OnDrawFloatingToolbarBorder(CDC* pDC, CMFCToolBar*, CRect rectBorder, CRect) { Draw3dFrame(pDC, rectBorder, ::GetSysColor(COLOR_3DHILIGHT), ::GetSysColor(COLOR_3DSHADOW)); }
void CMFCVisualManager::OnDrawHeaderCtrlBorder(CMFCHeaderCtrl*, CDC* pDC, CRect& rect, BOOL bIsPressed, BOOL bIsHighlighted) {
    FillAndFrame(pDC, rect, bIsPressed ? ::GetSysColor(COLOR_3DLIGHT) : (bIsHighlighted ? ButtonFillForState(ButtonsIsHighlighted) : ::GetSysColor(COLOR_BTNFACE)), g_visualBorderColor);
}
void CMFCVisualManager::OnDrawHeaderCtrlSortArrow(CMFCHeaderCtrl*, CDC* pDC, CRect& rect, BOOL bIsAscending) { DrawArrowGlyph(pDC, rect, !bIsAscending, ::GetSysColor(COLOR_BTNTEXT)); }
void CMFCVisualManager::OnDrawMenuArrowOnCustomizeList(CDC* pDC, CRect rect, BOOL bSelected) { DrawArrowGlyph(pDC, rect, true, bSelected ? ::GetSysColor(COLOR_HIGHLIGHTTEXT) : ::GetSysColor(COLOR_MENUTEXT)); }
void CMFCVisualManager::OnDrawMenuCheck(CDC* pDC, CMFCToolBarMenuButton*, CRect rect, BOOL bHighlight, BOOL bIsRadio) {
    FillAndFrame(pDC, rect, bHighlight ? ButtonFillForState(ButtonsIsHighlighted) : ::GetSysColor(COLOR_MENU), g_visualBorderColor);
    if (bIsRadio) {
        HDC hdc = SafeHdc(pDC);
        if (hdc) {
            COLORREF markColor = ::GetSysColor(COLOR_MENUTEXT);
            HBRUSH brush = ::CreateSolidBrush(markColor);
            HPEN pen = ::CreatePen(PS_SOLID, 1, markColor);
            HGDIOBJ oldBrush = brush ? ::SelectObject(hdc, brush) : nullptr;
            HGDIOBJ oldPen = pen ? ::SelectObject(hdc, pen) : nullptr;
            ::Ellipse(hdc, rect.left + 4, rect.top + 4, rect.right - 4, rect.bottom - 4);
            if (oldPen) ::SelectObject(hdc, oldPen);
            if (oldBrush) ::SelectObject(hdc, oldBrush);
            if (pen) ::DeleteObject(pen);
            if (brush) ::DeleteObject(brush);
        }
    } else {
        OnDrawCheckBoxEx(pDC, rect, 1, bHighlight, FALSE, TRUE);
    }
}
void CMFCVisualManager::OnDrawMenuItemButton(CDC* pDC, CMFCToolBarMenuButton*, CRect rectButton, BOOL bHighlight, BOOL bDisabled) {
    FillAndFrame(pDC, rectButton, bHighlight ? ButtonFillForState(ButtonsIsHighlighted) : ::GetSysColor(COLOR_MENU),
                 bDisabled ? ::GetSysColor(COLOR_GRAYTEXT) : g_visualBorderColor);
}
void CMFCVisualManager::OnDrawMenuResizeBar(CDC* pDC, CRect rect, int flags) {
    FillSolid(pDC, rect, ::GetSysColor(COLOR_MENU));
    const COLORREF shadow = ::GetSysColor(COLOR_3DSHADOW);
    if ((flags & 1) == 0) {
        const auto center = rect.CenterPoint();
        DrawLine(pDC, center.x - 6, center.y - 1, center.x + 7, center.y - 1, shadow);
        DrawLine(pDC, center.x - 6, center.y + 1, center.x + 7, center.y + 1, shadow);
        return;
    }
    const bool top = (flags & 2) != 0;
    const int edge = top ? rect.top + 2 : rect.bottom - 2;
    const int direction = top ? 1 : -1;
    for (int i = 0; i < 3; ++i) {
        const int length = 2 + i * 4;
        DrawLine(pDC, rect.right - 2 - length, edge, rect.right - 2, edge + direction * length, shadow);
    }
}

void CMFCVisualManager::OnDrawMenuScrollButton(CDC* pDC, CRect rect, BOOL bIsScrollDown, BOOL bIsHighlited, BOOL bIsPressed, BOOL bIsDisabled) {
    FillAndFrame(pDC, rect, bIsPressed ? ButtonFillForState(ButtonsIsPressed) : (bIsHighlited ? ButtonFillForState(ButtonsIsHighlighted) : ::GetSysColor(COLOR_MENU)), g_visualBorderColor);
    DrawArrowGlyph(pDC, rect, bIsScrollDown, bIsDisabled ? ::GetSysColor(COLOR_GRAYTEXT) : ::GetSysColor(COLOR_MENUTEXT));
}
void CMFCVisualManager::OnDrawMenuShadow(CDC* pDC, const CRect& rectClient, const CRect& rectExclude, int nDepth, int, int, CBitmap*, CBitmap*, COLORREF color) {
    CRect right(rectClient.right, rectClient.top + nDepth, rectClient.right + nDepth, rectClient.bottom + nDepth);
    CRect bottom(rectClient.left + nDepth, rectClient.bottom, rectClient.right + nDepth, rectClient.bottom + nDepth);
    FillSolid(pDC, right, color);
    FillSolid(pDC, bottom, color);
    if (IsDrawableRect(rectExclude)) FillSolid(pDC, rectExclude, ::GetSysColor(COLOR_MENU));
}
void CMFCVisualManager::OnDrawMenuSystemButton(CDC* dc, CRect bounds, UINT command, UINT style, BOOL hot) {
    const BOOL active = !(style & (UINT(TBSTATE_ENABLED) << 16));
    const auto state = (style & (UINT(TBSTATE_PRESSED) << 16)) ? ButtonsIsPressed :
                       hot ? ButtonsIsHighlighted : ButtonsIsRegular;
    openmfc::detail::visual::DrawNcButton(dc, bounds, command, state, active);
}
void CMFCVisualManager::OnDrawMiniFrameBorder(CDC* pDC, CPaneFrameWnd*, CRect rectBorder, CRect) { FrameSolid(pDC, rectBorder, g_visualBorderColor); }
void CMFCVisualManager::OnDrawOutlookBarSplitter(CDC* pDC, CRect rect) { FillSolid(pDC, rect, ::GetSysColor(COLOR_3DSHADOW)); }
void CMFCVisualManager::OnDrawOutlookPageButtonBorder(CDC* pDC, CRect& rect, BOOL bIsHighlighted, BOOL bIsPressed) {
    FillAndFrame(pDC, rect, bIsPressed ? ButtonFillForState(ButtonsIsPressed) : (bIsHighlighted ? ButtonFillForState(ButtonsIsHighlighted) : g_visualBackgroundColor), g_visualBorderColor);
}
void CMFCVisualManager::OnDrawPaneBorder(CDC* pDC, CBasePane*, CRect& rect) { FrameSolid(pDC, rect, g_visualBorderColor); }
unsigned long CMFCVisualManager::OnDrawPaneCaption(CDC* pDC, CDockablePane*, BOOL active, CRect rect, CRect) {
    if (pDC) ::FillRect(pDC->GetSafeHdc(), rect, ::GetSysColorBrush(active ? COLOR_ACTIVECAPTION : COLOR_INACTIVECAPTION));
    return active ? ::GetSysColor(COLOR_CAPTIONTEXT) : ::GetSysColor(COLOR_INACTIVECAPTIONTEXT);
}
void CMFCVisualManager::OnDrawPaneDivider(CDC* pDC, CPaneDivider*, CRect rect, BOOL) { FillSolid(pDC, rect, ::GetSysColor(COLOR_3DFACE)); FrameSolid(pDC, rect, ::GetSysColor(COLOR_3DSHADOW)); }
void CMFCVisualManager::OnDrawPopupWindowBorder(CDC* pDC, CRect rect) { FrameSolid(pDC, rect, g_visualBorderColor); }
void CMFCVisualManager::OnDrawPopupWindowButtonBorder(CDC* pDC, CRect rectClient, CMFCDesktopAlertWndButton*) { FillAndFrame(pDC, rectClient, ButtonFillForState(ButtonsIsHighlighted), g_visualBorderColor); }
COLORREF CMFCVisualManager::OnDrawPopupWindowCaption(CDC* pDC, CRect rectCaption, CMFCDesktopAlertWnd*) { FillSolid(pDC, rectCaption, g_visualAccentColor); return ::GetSysColor(COLOR_CAPTIONTEXT); }
void CMFCVisualManager::OnDrawRibbonApplicationButton(CDC* pDC, CMFCRibbonButton* button) {
    using namespace openmfc::detail::visual;
    DrawRibbon(pDC, button, RibbonPart::Caption);
}
void CMFCVisualManager::OnDrawRibbonButtonBorder(CDC* pDC, CMFCRibbonButton* button) {
    using namespace openmfc::detail::visual;
    DrawRibbon(pDC, button, RibbonPart::Border);
}
unsigned long CMFCVisualManager::OnDrawRibbonButtonsGroup(CDC* pDC, CMFCRibbonButtonsGroup*, CRect rect) { FillAndFrame(pDC, rect, ::GetSysColor(COLOR_3DFACE), g_visualBorderColor); return ::GetSysColor(COLOR_BTNTEXT); }
void CMFCVisualManager::OnDrawRibbonCaption(CDC* pDC, CMFCRibbonBar*, CRect rectCaption, CRect rectText) {
    FillSolid(pDC, rectCaption, g_visualAccentColor);
    DrawRectText(pDC, rectText, L"", ::GetSysColor(COLOR_CAPTIONTEXT));
}
void CMFCVisualManager::OnDrawRibbonCaptionButton(CDC* pDC, CMFCRibbonCaptionButton* button) {
    using namespace openmfc::detail::visual;
    DrawRibbon(pDC, button, RibbonPart::Caption);
}
void CMFCVisualManager::OnDrawRibbonCategory(CDC* pDC, CMFCRibbonCategory*, CRect rect) { FillSolid(pDC, rect, g_visualBackgroundColor); }
unsigned long CMFCVisualManager::OnDrawRibbonCategoryCaption(CDC* pDC, CMFCRibbonContextCaption* button) {
    using namespace openmfc::detail::visual;
    return DrawRibbon(pDC, button, RibbonPart::Caption);
}
void CMFCVisualManager::OnDrawRibbonCategoryScroll(CDC* pDC, CMFCRibbonCategoryScroll* button) {
    using namespace openmfc::detail::visual;
    DrawRibbon(pDC, button, RibbonPart::Scroll);
}
COLORREF CMFCVisualManager::OnDrawRibbonCategoryTab(CDC* pDC, CMFCRibbonTab* tab, BOOL active) {
    if (!pDC || !tab) return CLR_INVALID;
    const CRect rect(openmfc::ribbon_side::Rect(tab));
    if (active) FillAndFrame(pDC, rect, ::GetSysColor(COLOR_WINDOW), g_visualBorderColor);
    else openmfc::detail::visual::DrawRibbon(pDC, tab, openmfc::detail::visual::RibbonPart::Fill);
    return ::GetSysColor(COLOR_BTNTEXT);
}
void CMFCVisualManager::OnDrawRibbonCheckBoxOnList(CDC* pDC, CMFCRibbonCheckBox*, CRect rect, BOOL bIsSelected, BOOL bHighlighted) { OnDrawCheckBoxEx(pDC, rect, bIsSelected, bHighlighted, FALSE, TRUE); }
void CMFCVisualManager::OnDrawRibbonDefaultPaneButton(CDC* pDC, CMFCRibbonButton* button) {
    using namespace openmfc::detail::visual;
    DrawRibbon(pDC, button, RibbonPart::Fill);
}
void CMFCVisualManager::OnDrawRibbonDefaultPaneButtonContext(CDC* pDC, CMFCRibbonButton*) { OnDrawRibbonDefaultPaneButton(pDC, nullptr); }
void CMFCVisualManager::OnDrawRibbonDesign(CDC* pDC, CMFCRibbonBar*, CRect rect) { FillSolid(pDC, rect, g_visualBackgroundColor); }
void CMFCVisualManager::OnDrawRibbonEdit(CDC* pDC, CMFCRibbonEdit*, CRect rect, BOOL bIsHighlighted, BOOL, BOOL bIsDisabled) {
    FillAndFrame(pDC, rect, bIsDisabled ? ::GetSysColor(COLOR_BTNFACE) : ::GetSysColor(COLOR_WINDOW), bIsHighlighted ? g_visualAccentColor : g_visualBorderColor);
}
void CMFCVisualManager::OnDrawRibbonGalleryBorder(CDC* pDC, CMFCRibbonGallery*, CRect rect) { FrameSolid(pDC, rect, g_visualBorderColor); }
void CMFCVisualManager::OnDrawRibbonLabel(CDC* pDC, CMFCRibbonLabel*, CRect rect) {
    FillSolid(pDC, rect, g_visualBackgroundColor);
    DrawLine(pDC, rect.left, rect.bottom - 1, rect.right, rect.bottom - 1, ::GetSysColor(COLOR_3DLIGHT));
}
void CMFCVisualManager::OnDrawRibbonMainPanelButtonBorder(CDC* pDC, CMFCRibbonButton* button) {
    using namespace openmfc::detail::visual;
    DrawRibbon(pDC, button, RibbonPart::Border);
}
void CMFCVisualManager::OnDrawRibbonMainPanelFrame(CDC* pDC, CMFCRibbonMainPanel*, CRect rect) { FillAndFrame(pDC, rect, ::GetSysColor(COLOR_MENU), g_visualBorderColor); }
COLORREF CMFCVisualManager::OnDrawRibbonPanel(CDC* pDC, CMFCRibbonPanel*, CRect rectPanel, CRect rectCaption) { FillAndFrame(pDC, rectPanel, ::GetSysColor(COLOR_3DFACE), g_visualBorderColor); if (IsDrawableRect(rectCaption)) FillSolid(pDC, rectCaption, ::GetSysColor(COLOR_3DLIGHT)); return ::GetSysColor(COLOR_BTNTEXT); }
void CMFCVisualManager::OnDrawRibbonPanelCaption(CDC* pDC, CMFCRibbonPanel*, CRect rectCaption) { FillSolid(pDC, rectCaption, ::GetSysColor(COLOR_3DLIGHT)); }
void CMFCVisualManager::OnDrawRibbonProgressBar(CDC* pDC, CMFCRibbonProgressBar*, CRect rectProgress, CRect rectChunk, BOOL bInfiniteMode) {
    FillAndFrame(pDC, rectProgress, ::GetSysColor(COLOR_WINDOW), g_visualBorderColor);
    FillSolid(pDC, bInfiniteMode ? rectProgress : rectChunk, g_visualAccentColor);
}
void CMFCVisualManager::OnDrawRibbonQATSeparator(CDC* pDC, CMFCRibbonSeparator*, CRect rect) { OnDrawSeparator(pDC, nullptr, rect, TRUE); }
void CMFCVisualManager::OnDrawRibbonQuickAccessToolBarSeparator(CDC* pDC, CMFCRibbonSeparator*, CRect rect) { OnDrawSeparator(pDC, nullptr, rect, TRUE); }
void CMFCVisualManager::OnDrawRibbonSliderChannel(CDC* pDC, CMFCRibbonSlider*, CRect rect) { FillAndFrame(pDC, rect, ::GetSysColor(COLOR_3DLIGHT), ::GetSysColor(COLOR_3DSHADOW)); }
void CMFCVisualManager::OnDrawRibbonSliderThumb(CDC* pDC, CMFCRibbonSlider*, CRect rect, BOOL bIsHighlighted, BOOL bIsPressed, BOOL bIsDisabled) {
    FillAndFrame(pDC, rect, bIsPressed ? ButtonFillForState(ButtonsIsPressed) : (bIsHighlighted ? ButtonFillForState(ButtonsIsHighlighted) : ::GetSysColor(COLOR_BTNFACE)), bIsDisabled ? ::GetSysColor(COLOR_GRAYTEXT) : g_visualBorderColor);
}
void CMFCVisualManager::OnDrawRibbonSliderZoomButton(CDC* pDC, CMFCRibbonSlider*, CRect rect, BOOL bIsZoomOut, BOOL bIsHighlighted, BOOL bIsPressed, BOOL bIsDisabled) {
    OnDrawRibbonSliderThumb(pDC, nullptr, rect, bIsHighlighted, bIsPressed, bIsDisabled);
    DrawPlusMinus(pDC, CRect(rect.left + 4, rect.top + 4, rect.right - 4, rect.bottom - 4), bIsZoomOut, ::GetSysColor(COLOR_BTNTEXT));
}
COLORREF CMFCVisualManager::OnDrawRibbonStatusBarPane(CDC* pDC, CMFCRibbonStatusBar*, CMFCRibbonStatusBarPane* button) {
    using namespace openmfc::detail::visual;
    return DrawRibbon(pDC, button, RibbonPart::Pane);
}
COLORREF CMFCVisualManager::OnDrawRibbonTabsFrame(CDC* pDC, CMFCRibbonBar*, CRect rectTab) { FillAndFrame(pDC, rectTab, g_visualBackgroundColor, g_visualBorderColor); return ::GetSysColor(COLOR_BTNTEXT); }
void CMFCVisualManager::OnDrawScrollButtons(CDC* pDC, const CRect& rect, const int, int iImage, BOOL bHilited) { FillAndFrame(pDC, rect, bHilited ? ButtonFillForState(ButtonsIsHighlighted) : ::GetSysColor(COLOR_BTNFACE), g_visualBorderColor); DrawArrowGlyph(pDC, rect, iImage != 0, ::GetSysColor(COLOR_BTNTEXT)); }
void CMFCVisualManager::OnDrawSeparator(CDC* pDC, CBasePane*, CRect rect, BOOL bHorz) { OnDrawButtonSeparator(pDC, nullptr, rect, bHorz); }
void CMFCVisualManager::OnDrawShowAllMenuItems(CDC* pDC, CRect rect, CMFCVisualManager::AFX_BUTTON_STATE state) { FillAndFrame(pDC, rect, ButtonFillForState(state), g_visualBorderColor); DrawArrowGlyph(pDC, rect, true, ::GetSysColor(COLOR_BTNTEXT)); }
void CMFCVisualManager::OnDrawSpinButtons(CDC* dc, CRect bounds, int state, BOOL horizontal, CMFCSpinButtonCtrl*) {
    auto hdc = dc ? dc->GetSafeHdc() : nullptr;
    if (!hdc || bounds.IsRectEmpty()) return;
    CRect up(bounds), down(bounds);
    if (horizontal) down.right = up.left = bounds.CenterPoint().x;
    else up.bottom = down.top = bounds.CenterPoint().y;
    const UINT common = state & 0x10 ? DFCS_INACTIVE : 0;
    ::DrawFrameControl(hdc, up, DFC_SCROLL, common | (horizontal ? DFCS_SCROLLRIGHT : DFCS_SCROLLUP) |
                       (state & 1 ? DFCS_PUSHED : state & 4 ? DFCS_HOT : 0));
    ::DrawFrameControl(hdc, down, DFC_SCROLL, common | (horizontal ? DFCS_SCROLLLEFT : DFCS_SCROLLDOWN) |
                       (state & 2 ? DFCS_PUSHED : state & 8 ? DFCS_HOT : 0));
}
void CMFCVisualManager::OnDrawStatusBarPaneBorder(CDC* pDC, CMFCStatusBar*, CRect rectPane, UINT, UINT) { Draw3dFrame(pDC, rectPane, ::GetSysColor(COLOR_3DSHADOW), ::GetSysColor(COLOR_3DHILIGHT)); }
void CMFCVisualManager::OnDrawStatusBarProgress(CDC* pDC, CMFCStatusBar*, CRect rectProgress, int nProgressTotal, int nProgressCurr, COLORREF clrBar, COLORREF, COLORREF, BOOL) {
    FillAndFrame(pDC, rectProgress, ::GetSysColor(COLOR_WINDOW), g_visualBorderColor);
    if (nProgressTotal > 0) {
        int innerWidth = std::max(0, rectProgress.Width() - 2);
        int width = static_cast<int>(std::max(0LL, std::min<long long>(innerWidth,
            (static_cast<long long>(innerWidth) * nProgressCurr) / nProgressTotal)));
        COLORREF bar = (clrBar != static_cast<COLORREF>(-1)) ? clrBar : g_visualAccentColor;
        FillSolid(pDC, CRect(rectProgress.left + 1, rectProgress.top + 1, rectProgress.left + 1 + width, rectProgress.bottom - 1), bar);
    }
}
void CMFCVisualManager::OnDrawStatusBarSizeBox(CDC* pDC, CMFCStatusBar*, CRect rect) { OnDrawMenuResizeBar(pDC, rect, 1); }
void CMFCVisualManager::OnDrawTab(CDC* dc, CRect bounds, int index, BOOL active, const CMFCBaseTabCtrl* tabs) {
    using namespace openmfc::detail::visual;
    DrawTab(TabStyle::Classic, dc, bounds, index, active, tabs);
    OnDrawTabContent(dc, bounds, index, active, tabs, CLR_INVALID);
}
void CMFCVisualManager::OnDrawTabButton(CDC* pDC, CRect rect, const CMFCBaseTabCtrl*, int, BOOL bIsHilited, BOOL bIsPressed) { FillAndFrame(pDC, rect, bIsPressed ? ButtonFillForState(ButtonsIsPressed) : (bIsHilited ? ButtonFillForState(ButtonsIsHighlighted) : ::GetSysColor(COLOR_BTNFACE)), g_visualBorderColor); }
void CMFCVisualManager::OnDrawTabCloseButton(CDC* pDC, CRect rect, const CMFCBaseTabCtrl*, BOOL bIsHilited, BOOL bIsPressed, BOOL bIsDisabled) { OnDrawTabButton(pDC, rect, nullptr, 0, bIsHilited, bIsPressed); DrawRectText(pDC, rect, L"x", bIsDisabled ? ::GetSysColor(COLOR_GRAYTEXT) : ::GetSysColor(COLOR_BTNTEXT)); }
void CMFCVisualManager::OnDrawTabContent(CDC* dc, CRect bounds, int index, BOOL active,
                                         const CMFCBaseTabCtrl* tabs, COLORREF text) {
    openmfc::detail::visual::DrawTabContent(dc, bounds, index, active, tabs, text);
}
void CMFCVisualManager::OnDrawTabsButtonBorder(CDC* pDC, CRect& rect, CMFCButton*, UINT uiState, CMFCBaseTabCtrl*) { FillAndFrame(pDC, rect, uiState ? ButtonFillForState(ButtonsIsHighlighted) : ::GetSysColor(COLOR_BTNFACE), g_visualBorderColor); }
extern "C" void MS_ABI impl__OnDrawTasksGroupIcon_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCTasksPaneTaskGroup__HHHH_Z(
    CMFCVisualManager* pThis, CDC* pDC, CMFCTasksPaneTaskGroup* pGroup,
    int nIconHOffset, int bIsHighlighted, int bIsSelected, int bCanCollapse);
void CMFCVisualManager::OnDrawTask(CDC* dc, CMFCTasksPaneTask* item, CImageList* images, BOOL hot, BOOL selected) {
    if (!dc || !item) return;
    const auto& task = *reinterpret_cast<const S_Cmfctaskspanetask*>(item);
    const auto hdc = dc->GetSafeHdc();
    CRect bounds(task.m_rect);
    if (!hdc || !task.m_bVisible || bounds.IsRectEmpty() || task.m_hwndTask) return;
    if (task.m_bIsSeparator) {
        OnDrawSeparator(dc, nullptr, bounds, FALSE);
        return;
    }
    if (selected) FillSolid(dc, bounds, ::GetSysColor(COLOR_HIGHLIGHT));
    if (images && images->GetSafeHandle() && task.m_nIcon >= 0) {
        int cx, cy;
        if (::ImageList_GetIconSize(images->GetSafeHandle(), &cx, &cy)) {
            ::ImageList_Draw(images->GetSafeHandle(), task.m_nIcon, hdc, bounds.left, bounds.top, ILD_TRANSPARENT);
            bounds.left += cx + m_nTasksIconHorzOffset;
        }
    }
    COLORREF text = hot ? task.m_clrTextHot : task.m_clrText;
    if (text == CLR_INVALID) text = ::GetSysColor(hot && task.m_uiCommandID ? COLOR_HOTLIGHT : COLOR_WINDOWTEXT);
    if (!task.m_bEnabled || selected) text = ::GetSysColor(selected ? COLOR_HIGHLIGHTTEXT : COLOR_GRAYTEXT);
    const auto old = ::SetTextColor(hdc, text);
    const int mode = ::SetBkMode(hdc, TRANSPARENT);
    ::DrawTextW(hdc, static_cast<LPCWSTR>(task.m_strName), -1, bounds, DT_WORDBREAK | DT_NOPREFIX);
    ::SetBkMode(hdc, mode);
    ::SetTextColor(hdc, old);
}
void CMFCVisualManager::OnDrawTasksGroupCaption(CDC* dc, CMFCTasksPaneTaskGroup* item, BOOL hot, BOOL selected, BOOL collapse) {
    if (!dc || !item) return;
    const auto& group = *reinterpret_cast<const S_Cmfctaskspanetaskgroup*>(item);
    CRect bounds(group.m_rect);
    if (bounds.IsRectEmpty()) return;
    FillSolid(dc, bounds, ::GetSysColor(group.m_bIsSpecial ? COLOR_HIGHLIGHT : COLOR_BTNFACE));
    openmfc::detail::Virtual<93>(impl__OnDrawTasksGroupIcon_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCTasksPaneTaskGroup__HHHH_Z)(
        this, dc, item, m_nGroupCaptionHorzOffset, hot, selected, collapse);
    bounds.left += m_nGroupCaptionHorzOffset + (group.m_hIcon ? group.m_sizeIcon.cx : 0);
    COLORREF text = hot ? group.m_clrTextHot : group.m_clrText;
    if (text == CLR_INVALID) text = ::GetSysColor(group.m_bIsSpecial ? COLOR_HIGHLIGHTTEXT : COLOR_BTNTEXT);
    if (collapse) {
        CRect arrow(bounds);
        arrow.left = arrow.right - arrow.Height();
        DrawArrowGlyph(dc, arrow, !!group.m_bIsCollapsed, text);
        bounds.right = arrow.left;
    }
    const auto hdc = dc->GetSafeHdc();
    const auto old = ::SetTextColor(hdc, text);
    const int mode = ::SetBkMode(hdc, TRANSPARENT);
    ::DrawTextW(hdc, static_cast<LPCWSTR>(group.m_strName), -1, bounds, DT_SINGLELINE | DT_VCENTER | DT_END_ELLIPSIS);
    ::SetBkMode(hdc, mode);
    ::SetTextColor(hdc, old);
}
void CMFCVisualManager::OnDrawTasksGroupAreaBorder(CDC* pDC, CRect rect, BOOL special, BOOL) { FrameSolid(pDC, rect, ::GetSysColor(special ? COLOR_HIGHLIGHT : COLOR_BTNFACE)); }
void CMFCVisualManager::OnDrawTearOffCaption(CDC* pDC, CRect rect, BOOL bIsActive) { FillSolid(pDC, rect, bIsActive ? g_visualAccentColor : ::GetSysColor(COLOR_INACTIVEBORDER)); }
void CMFCVisualManager::OnDrawToolBoxFrame(CDC* pDC, const CRect& rect) { FrameSolid(pDC, rect, g_visualBorderColor); }
COLORREF CMFCVisualManager::GetToolbarDisabledTextColor() {
    return GetHighlightedColor(COLOR_GRAYTEXT);
}
COLORREF CMFCVisualManager::GetToolbarHighlightColor() {
    return GetHighlightedColor(COLOR_HIGHLIGHT);
}
extern "C" CSize* MS_ABI impl__Size_CMenuImages__SA_AVCSize__XZ(CSize*);
int CMFCVisualManager::GetShowAllMenuItemsHeight(CDC*, const CSize&) {
    CSize glyph;
    impl__Size_CMenuImages__SA_AVCSize__XZ(&glyph);
    return glyph.cy + 6;
}
COLORREF CMFCVisualManager::GetHighlightedColor(UINT nColorIndex) const {
    COLORREF clr = ::GetSysColor(static_cast<int>(nColorIndex));
    if (clr == 0) {
        clr = RGB(0, 120, 215);
    }
    return clr;
}
COLORREF CMFCVisualManager::GetThemeColor(COLORREF clrBase, int nIntensity) {
    auto clampByte = [](int v) -> BYTE {
        if (v < 0) return 0;
        if (v > 255) return 255;
        return static_cast<BYTE>(v);
    };
    const int delta = (nIntensity * 255) / 100;
    return RGB(
        clampByte(static_cast<int>(GetRValue(clrBase)) + delta),
        clampByte(static_cast<int>(GetGValue(clrBase)) + delta),
        clampByte(static_cast<int>(GetBValue(clrBase)) + delta));
}
//=============================================================================
// wave: base-class defaults decoded from retail mfc140u.dll (14.51.36231, x64)
//
// Every body below was transcribed from the retail disassembly.  The retail
// bodies read their colors out of the global `?afxGlobalData@@3UAFX_GLOBAL_DATA@@A`
// object, which lives at RVA 0x3c1620 (mfc140u); each read is preceded by the
// inlined "if (!afxGlobalData.<+0x00>) { afxGlobalData.Initialize(); ... }"
// guard, which is pure lazy-init bookkeeping and is not modeled here.
//
// The color fields themselves are nothing but cached ::GetSysColor() results:
// AFX_GLOBAL_DATA's color initializer (RVA 0x6b1c0, called from
// ?Initialize@AFX_GLOBAL_DATA@@QEAAXXZ at 0x6a790) fills them like this --
// this table was read straight off that function and is the authority used by
// the implementations below:
//
//   +0x28 = GetSysColor(COLOR_BTNFACE)        +0x60 = GetSysColor(COLOR_BTNFACE)
//   +0x2c = GetSysColor(COLOR_BTNSHADOW)      +0x64 = GetSysColor(COLOR_BTNSHADOW)
//   +0x30 = GetSysColor(COLOR_BTNHIGHLIGHT)   +0x68 = GetSysColor(COLOR_BTNHIGHLIGHT)
//   +0x34 = GetSysColor(COLOR_BTNTEXT)        +0x6c = GetSysColor(COLOR_3DDKSHADOW)
//   +0x38 = GetSysColor(COLOR_WINDOWFRAME)    +0x70 = GetSysColor(COLOR_3DLIGHT)
//   +0x3c = GetSysColor(COLOR_3DDKSHADOW)     +0x74 = GetSysColor(COLOR_BTNTEXT)
//   +0x40 = GetSysColor(COLOR_3DLIGHT)        +0x78 = GetSysColor(COLOR_WINDOW)
//   +0x44 = GetSysColor(COLOR_GRAYTEXT)       +0x7c = GetSysColor(COLOR_WINDOWTEXT)
//   +0x48 = GetSysColor(COLOR_HIGHLIGHT)      +0x80 = GetSysColor(COLOR_CAPTIONTEXT)
//   +0x4c = GetSysColor(COLOR_HIGHLIGHTTEXT)  +0x84 = GetSysColor(COLOR_MENUTEXT)
//   +0x50 = GetSysColor(COLOR_HOTLIGHT)       +0x88 = GetSysColor(COLOR_ACTIVECAPTION)
//   +0x54 = 0x00ff0000 (blue)                 +0x8c = GetSysColor(COLOR_INACTIVECAPTION)
//   +0x58 = 0x00800080 (purple)               +0x90 = GetSysColor(COLOR_INACTIVECAPTIONTEXT)
//   +0x5c = GetSysColor(COLOR_WINDOW)         +0x94 = GetSysColor(COLOR_GRADIENTACTIVECAPTION)
//                                             +0x98 = GetSysColor(COLOR_GRADIENTINACTIVECAPTION)
//   (+0x50/+0x54/+0x58 all collapse to GetSysColor(COLOR_WINDOWTEXT) when the
//    black-high-contrast flag at +0x260 is set)
//   +0x260 = (GetSysColor(COLOR_3DLIGHT)==0xffffff && GetSysColor(COLOR_BTNFACE)==0)
//   +0x264 = (GetSysColor(COLOR_3DDKSHADOW)==0 && GetSysColor(COLOR_BTNFACE)==0xffffff)
//   +0x288 = GetDeviceCaps(screen DC, BITSPIXEL)
//
// Cached solid brushes (CBrush objects; the HBRUSH sits at +8 inside each):
//   brush at +0xa8 (handle +0xb0) = CreateSolidBrush(field +0x28) -> COLOR_BTNFACE
//   brush at +0xb8 (handle +0xc0) = CreateSolidBrush(field +0x48) -> COLOR_HIGHLIGHT
//   brush at +0x108 (handle +0x110) = CreateSolidBrush(field +0x78) -> COLOR_WINDOW
//   brush at +0x118 (handle +0x120) = CreateSolidBrush(field +0x60) -> COLOR_BTNFACE
//
// NOTE on the older offset table at the top of this file: those "0x16xx"
// numbers are the low 16 bits of the ABSOLUTE addresses (afxGlobalData base
// 0x1803c1620 + the offsets above), not member offsets -- 0x1648 is +0x28,
// 0x1694 is +0x74, and so on.  Two of its color names disagree with the
// initializer decoded above: 0x1654 (+0x34) is GetSysColor(COLOR_BTNTEXT), not
// COLOR_MENUTEXT, and 0x1674 (+0x54) is the constant 0x00ff0000, not
// COLOR_HOTLIGHT.  Bodies written before this batch were not touched.
//=============================================================================

namespace {

// Retail draws through ::FillRect with the cached afxGlobalData brushes and
// through CDC/CPen; OpenMFC models neither afxGlobalData nor the in-DLL CDC
// method symbols, so these file-local helpers go straight to GDI with the
// equivalent handles.
inline HDC VmHdc(CDC* pDC) { return pDC != nullptr ? pDC->GetSafeHdc() : nullptr; }

inline RECT VmRect(const CRect& rect)
{
    return RECT{ rect.left, rect.top, rect.right, rect.bottom };
}

// ::FillRect(pDC->m_hDC, rect, <cached solid brush of ::GetSysColor(nSysColor)>)
void VmFillSysColor(CDC* pDC, const CRect& rect, int nSysColor)
{
    HDC hdc = VmHdc(pDC);
    if (hdc == nullptr) return;
    RECT r = VmRect(rect);
    HBRUSH hbr = ::CreateSolidBrush(::GetSysColor(nSysColor));
    if (hbr != nullptr) {
        ::FillRect(hdc, &r, hbr);
        ::DeleteObject(hbr);
    }
}

// CDC::MoveTo/LineTo with a 1px PS_SOLID pen of `clr` (LineTo excludes the
// end point, exactly as the retail sequence does).
void VmLine(CDC* pDC, int x1, int y1, int x2, int y2, COLORREF clr)
{
    HDC hdc = VmHdc(pDC);
    if (hdc == nullptr) return;
    HPEN hpen = ::CreatePen(PS_SOLID, 1, clr);
    if (hpen == nullptr) return;
    HGDIOBJ hOld = ::SelectObject(hdc, hpen);
    ::MoveToEx(hdc, x1, y1, nullptr);
    ::LineTo(hdc, x2, y2);
    ::SelectObject(hdc, hOld);
    ::DeleteObject(hpen);
}

// afxGlobalData +0x260 / +0x264, recomputed live (retail caches them).
bool VmIsBlackHighContrast()
{
    return ::GetSysColor(COLOR_3DLIGHT) == 0x00ffffff && ::GetSysColor(COLOR_BTNFACE) == 0;
}
bool VmIsWhiteHighContrast()
{
    return ::GetSysColor(COLOR_3DDKSHADOW) == 0 && ::GetSysColor(COLOR_BTNFACE) == 0x00ffffff;
}

// afxGlobalData +0x288: GetDeviceCaps(BITSPIXEL) of a screen DC.
int VmScreenBitsPerPixel()
{
    HDC hdc = ::GetDC(nullptr);
    if (hdc == nullptr) return 32;
    int bpp = ::GetDeviceCaps(hdc, BITSPIXEL);
    ::ReleaseDC(nullptr, hdc);
    return bpp;
}

} // namespace

// CMFCVisualManager::DoDrawHeaderSortArrow(CDC*, CRect, int, int) -- faithful
// transcription of the retail body at RVA 0x18b530 (mfc140u).  Retail builds
// two 1px PS_SOLID CPens and walks a three-segment triangle:
//   light pen = afxGlobalData +0x30 (p3 != 0) or +0x68 (p3 == 0); both are
//               ::GetSysColor(COLOR_BTNHIGHLIGHT)
//   dark pen  = afxGlobalData +0x3c (p3 != 0) or +0x6c (p3 == 0); both are
//               ::GetSysColor(COLOR_3DDKSHADOW)
// p2 != 0 (up):   MoveTo(left,bottom) -light-> (right,bottom) -light-> (mid,top)
//                 -dark-> (left,bottom)
// p2 == 0 (down): MoveTo(right,top) -light-> (mid,bottom) -dark-> (left,top)
//                 -dark-> (right,top)
// where mid == (left + right) / 2 truncated toward zero.  The p3 palette pair
// only picks between two fields that hold the same system color, so the two
// palettes are indistinguishable here.
// Symbol: ?DoDrawHeaderSortArrow@CMFCVisualManager@@QEAAXPEAVCDC@@VCRect@@HH@Z
extern "C" void MS_ABI impl__DoDrawHeaderSortArrow_CMFCVisualManager__QEAAXPEAVCDC__VCRect__HH_Z(
    CMFCVisualManager* pThis, CDC* pDC, CRect rect, int bIsUp, int /*bUseBtnPalette*/)
{
    if (!pThis || !pDC) return;
    const COLORREF clrLight = ::GetSysColor(COLOR_BTNHIGHLIGHT);
    const COLORREF clrDark = ::GetSysColor(COLOR_3DDKSHADOW);
    const int mid = (rect.left + rect.right) / 2;
    if (bIsUp) {
        VmLine(pDC, rect.left, rect.bottom, rect.right, rect.bottom, clrLight);
        VmLine(pDC, rect.right, rect.bottom, mid, rect.top, clrLight);
        VmLine(pDC, mid, rect.top, rect.left, rect.bottom, clrDark);
    } else {
        VmLine(pDC, rect.right, rect.top, mid, rect.bottom, clrLight);
        VmLine(pDC, mid, rect.bottom, rect.left, rect.top, clrDark);
        VmLine(pDC, rect.left, rect.top, rect.right, rect.top, clrDark);
    }
}

// CMFCVisualManager::DrawTextOnGlass(CDC*, CString, CRect, DWORD, int, COLORREF)
// -- retail (RVA 0x18f1d0, mfc140u) saves ::GetTextColor(pDC->m_hAttribDC),
// calls the virtual CDC::SetTextColor(0), forwards to
// ?DrawTextOnGlass@AFX_GLOBAL_DATA@@QEAAH... (RVA 0x6c500) passing the theme
// handle cached at CMFCVisualManager+0x20 with iPartId/iStateId = 0, then
// restores the saved text color and returns that call's result.
// CMFCVisualManager+0x20 is not modeled here (OpenMFC's CMFCVisualManager
// carries only _visualmanager_padding), so the NULL-theme terminal of
// AFX_GLOBAL_DATA::DrawTextOnGlass (its entry test at 0x6c536 / the
// IsDwmCompositionEnabled test at 0x6c53f, both landing on 0x6c711) is what is
// transcribed: CDC::DrawText(str, str.GetLength(), rect, dwFlags) followed by
// `return FALSE`.  On that path nGlowSize and clrText are unused by retail too.
// Symbol: ?DrawTextOnGlass@CMFCVisualManager@@UEAAHPEAVCDC@@V?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@VCRect@@KHK@Z
extern "C" int MS_ABI impl__DrawTextOnGlass_CMFCVisualManager__UEAAHPEAVCDC__V__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__VCRect__KHK_Z(
    CMFCVisualManager* pThis, CDC* pDC, const CString& strText, CRect rect,
    unsigned long dwFlags, int /*nGlowSize*/, unsigned long /*clrText*/)
{
    if (!pThis) return FALSE;
    HDC hdc = VmHdc(pDC);
    if (hdc == nullptr) return FALSE;
    const COLORREF clrOld = ::SetTextColor(hdc, RGB(0, 0, 0));
    RECT r = VmRect(rect);
    ::DrawTextW(hdc, strText.GetString(), strText.GetLength(), &r, static_cast<UINT>(dwFlags));
    ::SetTextColor(hdc, clrOld);
    return FALSE; // retail's NULL-theme terminal returns FALSE (0x6c760)
}

// CMFCVisualManager::GetAutoHideButtonTextColor(CMFCAutoHideButton*) -- retail
// body (RVA 0x18ae00, mfc140u; ICF-folded with GetRibbonStatusBarTextColor)
// returns afxGlobalData +0x74 unconditionally; pButton is unused.
// Symbol: ?GetAutoHideButtonTextColor@CMFCVisualManager@@UEAAKPEAVCMFCAutoHideButton@@@Z
extern "C" unsigned long MS_ABI impl__GetAutoHideButtonTextColor_CMFCVisualManager__UEAAKPEAVCMFCAutoHideButton___Z(
    CMFCVisualManager* pThis, void* /*pButton*/)
{
    return pThis ? ::GetSysColor(COLOR_BTNTEXT) : 0;
}

// CMFCVisualManager::GetCaptionBarTextColor(CMFCCaptionBar*) -- faithful
// transcription of the retail body (RVA 0x1885a0, mfc140u):
//     if (pBar->[+0x404] != 0) return ::GetSysColor(COLOR_INFOTEXT);  // tail jmp, ecx = 0x17
//     return afxGlobalData +0x78;                                    // COLOR_WINDOW
// +0x404 is the flag the CMFCCaptionBar shadow struct in
// detail/CMFCCaptionBarSupport.h names m_bDrawBackground (retail MFC's
// m_bIsMessageBarMode; the caption bar's own OnDrawBackground at RVA 0x208a0
// gates on the same slot).  Retail dereferences pBar unconditionally; the NULL
// guard is OpenMFC's and yields the default-state (flag clear) answer.
// Symbol: ?GetCaptionBarTextColor@CMFCVisualManager@@UEAAKPEAVCMFCCaptionBar@@@Z
extern "C" unsigned long MS_ABI impl__GetCaptionBarTextColor_CMFCVisualManager__UEAAKPEAVCMFCCaptionBar___Z(
    CMFCVisualManager* pThis, CMFCCaptionBar* pBar)
{
    if (!pThis) return 0;
    const CB* pShadow = reinterpret_cast<const CB*>(pBar);
    if (pShadow != nullptr && pShadow->m_bDrawBackground != 0) {
        return ::GetSysColor(COLOR_INFOTEXT);
    }
    return ::GetSysColor(COLOR_WINDOW);
}

// CMFCVisualManager::GetHighlightedMenuItemTextColor(CMFCToolBarMenuButton*)
// -- faithful transcription of the retail body (RVA 0x184db0, mfc140u):
//     if (pButton->[+0x28] & 0x40000) return afxGlobalData +0x44;  // COLOR_GRAYTEXT
//     return afxGlobalData +0x4c;                                  // COLOR_HIGHLIGHTTEXT
// CMFCToolBarButton::m_nStyle is the member at retail +0x28 (the same test the
// already-implemented GetToolbarButtonTextColor in this file uses).
// Symbol: ?GetHighlightedMenuItemTextColor@CMFCVisualManager@@UEAAKPEAVCMFCToolBarMenuButton@@@Z
extern "C" unsigned long MS_ABI impl__GetHighlightedMenuItemTextColor_CMFCVisualManager__UEAAKPEAVCMFCToolBarMenuButton___Z(
    CMFCVisualManager* pThis, CMFCToolBarMenuButton* pButton)
{
    if (!pThis) return 0;
    if (pButton != nullptr && (pButton->m_nStyle & 0x40000)) {
        return ::GetSysColor(COLOR_GRAYTEXT);
    }
    return ::GetSysColor(COLOR_HIGHLIGHTTEXT);
}

// CMFCVisualManager::GetMenuItemTextColor(CMFCToolBarMenuButton*, BOOL, BOOL)
// -- faithful transcription of the retail body (RVA 0x18b7c0, mfc140u).  The
// button pointer is never dereferenced; the result is a pure 2x2 table:
//     bHighlighted && bDisabled  -> afxGlobalData +0x28  (COLOR_BTNFACE)
//     bHighlighted && !bDisabled -> afxGlobalData +0x4c  (COLOR_HIGHLIGHTTEXT)
//     !bHighlighted && bDisabled -> afxGlobalData +0x44  (COLOR_GRAYTEXT)
//     neither                    -> afxGlobalData +0x7c  (COLOR_WINDOWTEXT)
// Symbol: ?GetMenuItemTextColor@CMFCVisualManager@@UEAAKPEAVCMFCToolBarMenuButton@@HH@Z
extern "C" unsigned long MS_ABI impl__GetMenuItemTextColor_CMFCVisualManager__UEAAKPEAVCMFCToolBarMenuButton__HH_Z(
    CMFCVisualManager* pThis, CMFCToolBarMenuButton* /*pButton*/, int bHighlighted, int bDisabled)
{
    if (!pThis) return 0;
    if (bHighlighted) {
        return bDisabled ? ::GetSysColor(COLOR_BTNFACE) : ::GetSysColor(COLOR_HIGHLIGHTTEXT);
    }
    return bDisabled ? ::GetSysColor(COLOR_GRAYTEXT) : ::GetSysColor(COLOR_WINDOWTEXT);
}

// CMFCVisualManager::GetNcBtnSize(BOOL) const -- faithful transcription of the
// retail body (RVA 0x88e0, mfc140u, ICF-folded with CMFCRibbonTab::GetRegularSize):
//     movq $0,(%rdx) ; mov %rdx,%rax ; ret
// i.e. it writes CSize(0, 0) into the hidden return slot (rdx, because rcx
// carries `this`) and returns that slot.  The BOOL argument is ignored.
// Symbol: ?GetNcBtnSize@CMFCVisualManager@@UEBA?AVCSize@@H@Z
extern "C" CSize* MS_ABI impl__GetNcBtnSize_CMFCVisualManager__UEBA_AVCSize__H_Z(
    const CMFCVisualManager* /*pThis*/, CSize* pRet, int /*bHorz*/)
{
    if (pRet != nullptr) {
        pRet->cx = 0;
        pRet->cy = 0;
    }
    return pRet;
}

// CMFCVisualManager::OnDrawTabResizeBar(CDC*, CMFCBaseTabCtrl*, BOOL, CRect,
// CBrush*, CPen*) -- faithful transcription of the retail body (RVA 0x187280,
// mfc140u):
//     ::FillRect(pDC->m_hDC, &rect, pbrFace ? pbrFace->m_hObject : NULL);
//     pOld = pDC->SelectObject(pPen);
//     pDC->MoveTo(rect.left, rect.top);
//     pDC->LineTo(bIsHorz ? rect.left  : rect.right,
//                 bIsHorz ? rect.bottom : rect.top);
//     pDC->SelectObject(pOld);
// The tab control is not touched at all.  Retail passes the brush handle to
// ::FillRect even when it is NULL, so a NULL pbrFace simply paints nothing.
// Symbol: ?OnDrawTabResizeBar@CMFCVisualManager@@UEAAXPEAVCDC@@PEAVCMFCBaseTabCtrl@@HVCRect@@PEAVCBrush@@PEAVCPen@@@Z
extern "C" void MS_ABI impl__OnDrawTabResizeBar_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCBaseTabCtrl__HVCRect__PEAVCBrush__PEAVCPen___Z(
    CMFCVisualManager* pThis, CDC* pDC, CMFCBaseTabCtrl* /*pTabWnd*/, int bIsHorz,
    CRect rect, CBrush* pbrFace, CPen* pPen)
{
    if (!pThis) return;
    HDC hdc = VmHdc(pDC);
    if (hdc == nullptr) return;
    RECT r = VmRect(rect);
    ::FillRect(hdc, &r, pbrFace != nullptr ? static_cast<HBRUSH>(pbrFace->GetSafeHandle()) : nullptr);
    HGDIOBJ hOld = nullptr;
    if (pPen != nullptr && pPen->GetSafeHandle() != nullptr) {
        hOld = ::SelectObject(hdc, pPen->GetSafeHandle());
    }
    ::MoveToEx(hdc, rect.left, rect.top, nullptr);
    if (bIsHorz) {
        ::LineTo(hdc, rect.left, rect.bottom);
    } else {
        ::LineTo(hdc, rect.right, rect.top);
    }
    if (hOld != nullptr) ::SelectObject(hdc, hOld);
}

// Symbol: ?OnDrawTasksGroupIcon@CMFCVisualManager@@UEAAXPEAVCDC@@PEAVCMFCTasksPaneTaskGroup@@HHHH@Z
extern "C" void MS_ABI impl__OnDrawTasksGroupIcon_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCTasksPaneTaskGroup__HHHH_Z(
    CMFCVisualManager* pThis, CDC* pDC, CMFCTasksPaneTaskGroup* pGroup,
    int nIconHOffset, int bIsHighlighted, int bIsSelected, int bCanCollapse) {
    if (!pThis || !pDC || !pGroup) return;
    const auto& group = *reinterpret_cast<const S_Cmfctaskspanetaskgroup*>(pGroup);
    CRect bounds(group.m_rect);
    if (!group.m_hIcon || bounds.IsRectEmpty()) return;
    ::DrawIconEx(pDC->GetSafeHdc(), bounds.left + nIconHOffset, bounds.bottom - group.m_sizeIcon.cy,
                 static_cast<HICON>(group.m_hIcon), group.m_sizeIcon.cx, group.m_sizeIcon.cy, 0, nullptr, DI_NORMAL);
}

// CMFCVisualManager::OnEraseMDIClientArea(CDC*, CRect) -- faithful
// transcription: the retail body is `xor %eax,%eax ; ret` at RVA 0x71e0
// (mfc140u), i.e. it draws nothing and returns FALSE so the caller falls back
// to its own erase.  (That two-instruction body is ICF-folded and shared with
// several other "return FALSE" exports, e.g. CPageSetupDialog::OnDrawPage.)
// Symbol: ?OnEraseMDIClientArea@CMFCVisualManager@@UEAAHPEAVCDC@@VCRect@@@Z
extern "C" int MS_ABI impl__OnEraseMDIClientArea_CMFCVisualManager__UEAAHPEAVCDC__VCRect___Z(
    CMFCVisualManager* /*pThis*/, CDC* /*pDC*/, CRect /*rect*/)
{
    return FALSE; // retail: xor eax,eax; ret
}

// Symbol: ?OnErasePopupWindowButton@CMFCVisualManager@@UEAAXPEAVCDC@@VCRect@@PEAVCMFCDesktopAlertWndButton@@@Z
extern "C" void MS_ABI impl__OnErasePopupWindowButton_CMFCVisualManager__UEAAXPEAVCDC__VCRect__PEAVCMFCDesktopAlertWndButton___Z(
    CMFCVisualManager* pThis, CDC* pDC, CRect rectClient, CMFCDesktopAlertWndButton* pButton) {
    if (!pThis || !pDC || !pButton) return;
    if (!pButton->m_bIsCaptionButton) {
        const auto button = pButton->GetSafeHwnd();
        const auto parent = button ? ::GetParent(button) : nullptr;
        if (parent && ::GetClientRect(parent, rectClient))
            ::MapWindowPoints(parent, button, reinterpret_cast<POINT*>(&rectClient), 2);
    }
    VmFillSysColor(pDC, rectClient, COLOR_BTNFACE);
}

// CMFCVisualManager::OnEraseTabsArea(CDC*, CRect, const CMFCBaseTabCtrl*) --
// faithful transcription of the retail body at RVA 0x185680 (mfc140u), a body
// ICF-shared by OnEraseTabsArea, OnEraseTabsButton, OnFillAutoHideButtonBackground
// and OnFillPopupWindowBackground (it is also CMFCVisualManager vftable +0x3c8):
//     ::FillRect(pDC->m_hDC, &rect, <brush at afxGlobalData+0x120>);
// where that brush is CreateSolidBrush(afxGlobalData+0x60) == COLOR_BTNFACE.
// The tab control is never touched.
// Symbol: ?OnEraseTabsArea@CMFCVisualManager@@UEAAXPEAVCDC@@VCRect@@PEBVCMFCBaseTabCtrl@@@Z
extern "C" void MS_ABI impl__OnEraseTabsArea_CMFCVisualManager__UEAAXPEAVCDC__VCRect__PEBVCMFCBaseTabCtrl___Z(
    CMFCVisualManager* pThis, CDC* pDC, CRect rect, const CMFCBaseTabCtrl* /*pTabWnd*/)
{
    if (!pThis) return;
    VmFillSysColor(pDC, rect, COLOR_BTNFACE);
}

// CMFCVisualManager::OnEraseTabsButton(...) -- same retail body as
// OnEraseTabsArea (RVA 0x185680, mfc140u; the two exports are ICF-folded onto
// it): fill the rect with the cached COLOR_BTNFACE brush at afxGlobalData+0x120.
// Neither the button nor the tab control is touched.
// Symbol: ?OnEraseTabsButton@CMFCVisualManager@@UEAAXPEAVCDC@@VCRect@@PEAVCMFCButton@@PEAVCMFCBaseTabCtrl@@@Z
extern "C" void MS_ABI impl__OnEraseTabsButton_CMFCVisualManager__UEAAXPEAVCDC__VCRect__PEAVCMFCButton__PEAVCMFCBaseTabCtrl___Z(
    CMFCVisualManager* pThis, CDC* pDC, CRect rect, CMFCButton* /*pButton*/,
    CMFCBaseTabCtrl* /*pTabWnd*/)
{
    if (!pThis) return;
    VmFillSysColor(pDC, rect, COLOR_BTNFACE);
}

// CMFCVisualManager::OnEraseTabsFrame(CDC*, CRect, const CMFCBaseTabCtrl*) --
// retail body (RVA 0x186c10, mfc140u):
//     int n = pTabWnd->vftable[+0x428]();          // active-tab getter
//     COLORREF clr = pTabWnd->vftable[+0x3c8](n);  // per-tab background color
//     if (clr == (COLORREF)-1) return FALSE;
//     pDC->FillSolidRect(&rect, clr);
//     return TRUE;
// (FillSolidRect is ?FillSolidRect@CDC@@QEAAXPEBUtagRECT@@K@Z, RVA 0x2a5aa0
// (mfc140u).)  Both tab-control calls are virtual in retail.  Transcribed
// non-virtually through the exported thunks, since OpenMFC's CMFCBaseTabCtrl
// has no MSVC-layout vtable to index:
//   * the active tab comes from impl__GetTabNumberToDetach(pTabWnd, -1) --
//     retail's GetTabNumberToDetach (RVA 0x17040, mfc140u) substitutes
//     the +0x154 active-tab index for -1, the same field retail's slot +0x428
//     reads (in the CMFCBaseTabCtrl vftable at 0x1802dde38 (mfc140u) that
//     slot points at RVA 0xdf30, an unexported `mov 0x154(%rcx),%eax; ret`),
//     and OpenMFC's thunk returns GetActiveTab() there;
//   * the colour comes from impl__GetTabBkColor -- slot +0x3c8 of that same
//     vftable is ?GetTabBkColor@CMFCBaseTabCtrl@@UEBAKH@Z, RVA 0x199e0 (mfc140u).
// DEVIATIONS: a derived control's override of either virtual is not reached,
// and a NULL pTabWnd returns FALSE where retail would fault.  NOTE: OpenMFC's
// GetTabBkColor thunk currently returns -1 for every tab (the per-tab record
// +0x44 is unmodeled in tabs/CMFCBaseTabCtrl.cpp), so today this always takes
// retail's FALSE branch; it paints once that colour is modeled.
// Symbol: ?OnEraseTabsFrame@CMFCVisualManager@@UEAAHPEAVCDC@@VCRect@@PEBVCMFCBaseTabCtrl@@@Z
extern "C" int MS_ABI impl__OnEraseTabsFrame_CMFCVisualManager__UEAAHPEAVCDC__VCRect__PEBVCMFCBaseTabCtrl___Z(
    CMFCVisualManager* /*pThis*/, CDC* pDC, CRect rect, const CMFCBaseTabCtrl* pTabWnd)
{
    if (pTabWnd == nullptr) return FALSE;
    const int iActive = openmfc::detail::Virtual<178>(impl__GetTabNumberToDetach_CMFCBaseTabCtrl__MEBAHH_Z)(pTabWnd, -1);
    const unsigned long clr = openmfc::detail::Virtual<121>(impl__GetTabBkColor_CMFCBaseTabCtrl__UEBAKH_Z)(pTabWnd, iActive);
    if (clr == static_cast<unsigned long>(-1)) return FALSE;
    const RECT r = VmRect(rect);
    impl__FillSolidRect_CDC__QEAAXPEBUtagRECT__K_Z(pDC, &r, clr);
    return TRUE;
}

// CMFCVisualManager::OnFillAutoHideButtonBackground(CDC*, CRect, CMFCAutoHideButton*)
// -- same retail body as OnEraseTabsArea (RVA 0x185680, mfc140u, ICF-folded):
// fill the rect with the cached COLOR_BTNFACE brush at afxGlobalData+0x120.
// The button is not touched.
// Symbol: ?OnFillAutoHideButtonBackground@CMFCVisualManager@@UEAAXPEAVCDC@@VCRect@@PEAVCMFCAutoHideButton@@@Z
extern "C" void MS_ABI impl__OnFillAutoHideButtonBackground_CMFCVisualManager__UEAAXPEAVCDC__VCRect__PEAVCMFCAutoHideButton___Z(
    CMFCVisualManager* pThis, CDC* pDC, CRect rect, void* /*pButton*/)
{
    if (!pThis) return;
    VmFillSysColor(pDC, rect, COLOR_BTNFACE);
}

// Symbol: ?OnFillButtonInterior@CMFCVisualManager@@UEAAXPEAVCDC@@PEAVCMFCToolBarButton@@VCRect@@W4AFX_BUTTON_STATE@1@@Z
extern "C" void MS_ABI impl__OnFillButtonInterior_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCToolBarButton__VCRect__W4AFX_BUTTON_STATE_1__Z(
    CMFCVisualManager* pThis, CDC* pDC, CMFCToolBarButton* pButton, CRect rect, int nState) {
    if (!pThis || !pDC || !pButton) return;
    if (pButton->IsKindOf(impl__GetThisClass_CMFCShowAllButton__SAPEAUCRuntimeClass__XZ())) {
        if (nState == CMFCVisualManager::ButtonsIsHighlighted) VmHighlight(pDC, rect);
        return;
    }
    if (!pThis->IsToolbarButtonFillEnabled() &&
        (!pButton->IsKindOf(RUNTIME_CLASS(CMFCToolBarMenuButton)) || !pButton->m_pWndParent ||
         !pButton->m_pWndParent->IsKindOf(RUNTIME_CLASS(CMFCPopupMenuBar)))) return;
    if (pButton->IsKindOf(impl__GetThisClass_CMFCOutlookBarPaneButton__SAPEAUCRuntimeClass__XZ()) ||
        impl__m_bCustomizeMode_CMFCToolBar__1HA || nState == CMFCVisualManager::ButtonsIsHighlighted ||
        !(pButton->m_nStyle & 0x110000)) return;
    rect.DeflateRect(2, 2);
    VmDither(pDC, rect);
}

// CMFCVisualManager::OnFillCaptionBarButton(CDC*, CMFCCaptionBar*, CRect,
// BOOL bIsPressed, BOOL bIsHighlighted, BOOL bIsDisabled, BOOL bHasDropDownArrow,
// BOOL bIsSysButton) -- faithful transcription of the retail body (RVA 0x188810,
// mfc140u):
//     if (pBar->[+0x404] == 0) return (COLORREF)-1;   // nothing painted
//     ::FillRect(pDC->m_hDC, &rect, <brush at afxGlobalData+0x120>);  // COLOR_BTNFACE
//     return bIsDisabled ? afxGlobalData+0x44   // COLOR_GRAYTEXT
//                        : afxGlobalData+0x74;  // COLOR_BTNTEXT
// bIsDisabled is the 7th argument (stack slot 0x60 after the 0x20 prologue
// shift); bIsPressed / bIsHighlighted / bHasDropDownArrow / bIsSysButton are not
// read.  +0x404 is the CMFCCaptionBar flag the shadow struct in
// detail/CMFCCaptionBarSupport.h calls m_bDrawBackground (retail's
// m_bIsMessageBarMode), the same slot GetCaptionBarTextColor tests.  Retail
// dereferences pBar unconditionally; the NULL guard is OpenMFC's and takes the
// flag-clear arm.
// Symbol: ?OnFillCaptionBarButton@CMFCVisualManager@@UEAAKPEAVCDC@@PEAVCMFCCaptionBar@@VCRect@@HHHHH@Z
extern "C" unsigned long MS_ABI impl__OnFillCaptionBarButton_CMFCVisualManager__UEAAKPEAVCDC__PEAVCMFCCaptionBar__VCRect__HHHHH_Z(
    CMFCVisualManager* pThis, CDC* pDC, CMFCCaptionBar* pBar, CRect rect,
    int /*bIsPressed*/, int /*bIsHighlighted*/, int bIsDisabled,
    int /*bHasDropDownArrow*/, int /*bIsSysButton*/)
{
    if (!pThis) return static_cast<unsigned long>(-1);
    const CB* pShadow = reinterpret_cast<const CB*>(pBar);
    if (pShadow == nullptr || pShadow->m_bDrawBackground == 0) {
        return static_cast<unsigned long>(-1);
    }
    VmFillSysColor(pDC, rect, COLOR_BTNFACE);
    return bIsDisabled ? ::GetSysColor(COLOR_GRAYTEXT) : ::GetSysColor(COLOR_BTNTEXT);
}

// CMFCVisualManager::OnFillCommandsListBackground(CDC*, CRect, BOOL bIsSelected)
// -- faithful transcription of the retail body (RVA 0x187320, mfc140u):
//   bIsSelected:
//     ::FillRect(pDC->m_hDC, &rect, <brush at afxGlobalData+0xc0>);  // COLOR_HIGHLIGHT
//     ::InflateRect(&rect, -1, -1);  rect.bottom--;  rect.right--;
//     four ::PatBlt(hdc, ..., PATINVERT) calls trace a 1px frame:
//       (left,        top+1, 1,            bottom-top)
//       (left,        top,   right-left,   1)
//       (right,       top,   1,            bottom-top)
//       (left+1,      bottom, right-left,  1)
//     return afxGlobalData+0x4c;   // COLOR_HIGHLIGHTTEXT
//   otherwise:
//     ::FillRect(pDC->m_hDC, &rect, <brush at afxGlobalData+0x120>);  // COLOR_BTNFACE
//     return afxGlobalData+0x74;   // COLOR_BTNTEXT
// Symbol: ?OnFillCommandsListBackground@CMFCVisualManager@@UEAAKPEAVCDC@@VCRect@@H@Z
extern "C" unsigned long MS_ABI impl__OnFillCommandsListBackground_CMFCVisualManager__UEAAKPEAVCDC__VCRect__H_Z(
    CMFCVisualManager* pThis, CDC* pDC, CRect rect, int bIsSelected)
{
    if (!pThis) return 0;
    if (!bIsSelected) {
        VmFillSysColor(pDC, rect, COLOR_BTNFACE);
        return ::GetSysColor(COLOR_BTNTEXT);
    }
    VmFillSysColor(pDC, rect, COLOR_HIGHLIGHT);
    HDC hdc = VmHdc(pDC);
    if (hdc != nullptr) {
        RECT r = VmRect(rect);
        ::InflateRect(&r, -1, -1);
        r.bottom -= 1;
        r.right -= 1;
        const int cy = r.bottom - r.top;
        const int cx = r.right - r.left;
        ::PatBlt(hdc, r.left, r.top + 1, 1, cy, PATINVERT);
        ::PatBlt(hdc, r.left, r.top, cx, 1, PATINVERT);
        ::PatBlt(hdc, r.right, r.top, 1, cy, PATINVERT);
        ::PatBlt(hdc, r.left + 1, r.bottom, cx, 1, PATINVERT);
    }
    return ::GetSysColor(COLOR_HIGHLIGHTTEXT);
}

// CMFCVisualManager::OnFillHeaderCtrlBackground(CMFCHeaderCtrl*, CDC*, CRect)
// -- faithful transcription of the retail body (RVA 0x188c40, mfc140u):
//     HBRUSH hbr = pCtrl->[+0x130] != 0 ? <brush at afxGlobalData+0xb0>
//                                       : <brush at afxGlobalData+0x120>;
//     ::FillRect(pDC->m_hDC, &rect, hbr);
// Both cached brushes are CreateSolidBrush(::GetSysColor(COLOR_BTNFACE)) --
// the first from field +0x28, the second from field +0x60 -- so the two arms
// paint the same color and the unmodeled CMFCHeaderCtrl +0x130 selector makes
// no visible difference.
// Symbol: ?OnFillHeaderCtrlBackground@CMFCVisualManager@@UEAAXPEAVCMFCHeaderCtrl@@PEAVCDC@@VCRect@@@Z
extern "C" void MS_ABI impl__OnFillHeaderCtrlBackground_CMFCVisualManager__UEAAXPEAVCMFCHeaderCtrl__PEAVCDC__VCRect___Z(
    CMFCVisualManager* pThis, CMFCHeaderCtrl* /*pCtrl*/, CDC* pDC, CRect rect)
{
    if (!pThis) return;
    VmFillSysColor(pDC, rect, COLOR_BTNFACE);
}

// CMFCVisualManager::OnFillMiniFrameCaption(CDC*, CRect, CPaneFrameWnd*, BOOL)
// -- transcription of the retail body (RVA 0x187d80, mfc140u):
//     CObject* p = pFrameWnd->vftable[+0x360]();          // CPaneFrameWnd::GetPane (0xaf340)
//     if (p != NULL && !p->IsKindOf(<CRuntimeClass at 0x2deb80>)) p = NULL;
//     BOOL bAct = (p != NULL) ? TRUE : bActive;            // cmove 0x80(%rsp),%ebx
//     CBrush br(bAct ? afxGlobalData+0x88 : afxGlobalData+0x8c);
//     ::FillRect(pDC->m_hDC, &rectCaption, br);
//     return bAct ? afxGlobalData+0x80 : afxGlobalData+0x90;
// i.e. COLOR_ACTIVECAPTION / COLOR_INACTIVECAPTION for the fill and
// COLOR_CAPTIONTEXT / COLOR_INACTIVECAPTIONTEXT for the returned text color.
// Slot +0x360 of the CPaneFrameWnd vftable (0x2f7b88) holds the GetPane export,
// and 0x2deb80 is the CRuntimeClass ?GetThisClass@CMFCBaseToolBar@@ returns
// (read from that getter's `lea`), so a floating toolbar's caption always
// paints active.  OpenMFC has both pieces: the impl__GetPane_CPaneFrameWnd thunk
// (docking/CPaneFrameWnd.cpp, side-table backed) and the CMFCBaseToolBar RTTI
// descriptor (toolbar/RuntimeClasses.cpp).
// Deviation: retail dispatches GetPane virtually; OpenMFC's CPaneFrameWnd has
// no matching vtable slot, so the base thunk is called directly and a derived
// frame's override is not reached.  The NULL guards are OpenMFC's.
// Symbol: ?OnFillMiniFrameCaption@CMFCVisualManager@@UEAAKPEAVCDC@@VCRect@@PEAVCPaneFrameWnd@@H@Z
extern "C" unsigned long MS_ABI impl__OnFillMiniFrameCaption_CMFCVisualManager__UEAAKPEAVCDC__VCRect__PEAVCPaneFrameWnd__H_Z(
    CMFCVisualManager* pThis, CDC* pDC, CRect rectCaption, CPaneFrameWnd* pFrameWnd, int bActive)
{
    if (!pThis) return 0;
    if (pFrameWnd != nullptr) {
        void* pPane = openmfc::detail::Virtual<108>(impl__GetPane_CPaneFrameWnd__UEBAPEAVCWnd__XZ)(pFrameWnd);
        if (pPane != nullptr &&
            impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(
                reinterpret_cast<const CObject*>(pPane),
                impl__GetThisClass_CMFCBaseToolBar__SAPEAUCRuntimeClass__XZ())) {
            bActive = TRUE;
        }
    }
    VmFillSysColor(pDC, rectCaption, bActive ? COLOR_ACTIVECAPTION : COLOR_INACTIVECAPTION);
    return bActive ? ::GetSysColor(COLOR_CAPTIONTEXT) : ::GetSysColor(COLOR_INACTIVECAPTIONTEXT);
}

// CMFCVisualManager::OnFillOutlookBarCaption(CDC*, CRect, COLORREF&) --
// faithful transcription of the retail body (RVA 0x18aee0, mfc140u):
//     pDC->FillSolidRect(&rectCaption, afxGlobalData+0x64);  // COLOR_BTNSHADOW
//     clrText = afxGlobalData+0x68;                          // COLOR_BTNHIGHLIGHT
// Symbol: ?OnFillOutlookBarCaption@CMFCVisualManager@@UEAAXPEAVCDC@@VCRect@@AEAK@Z
extern "C" void MS_ABI impl__OnFillOutlookBarCaption_CMFCVisualManager__UEAAXPEAVCDC__VCRect__AEAK_Z(
    CMFCVisualManager* pThis, CDC* pDC, CRect rectCaption, unsigned long& clrText)
{
    if (!pThis) return;
    VmFillSysColor(pDC, rectCaption, COLOR_BTNSHADOW);
    clrText = ::GetSysColor(COLOR_BTNHIGHLIGHT);
}

// CMFCVisualManager::OnFillOutlookPageButton(CDC*, const CRect&, BOOL, BOOL,
// COLORREF&) -- faithful transcription of the retail body (RVA 0x188380,
// mfc140u):
//     ::FillRect(pDC->m_hDC, &rect, <brush at afxGlobalData+0x120>);  // COLOR_BTNFACE
//     clrText = afxGlobalData+0x74;                                   // COLOR_BTNTEXT
// The two BOOLs are read into registers but never used by the base body.
// Symbol: ?OnFillOutlookPageButton@CMFCVisualManager@@UEAAXPEAVCDC@@AEBVCRect@@HHAEAK@Z
extern "C" void MS_ABI impl__OnFillOutlookPageButton_CMFCVisualManager__UEAAXPEAVCDC__AEBVCRect__HHAEAK_Z(
    CMFCVisualManager* pThis, CDC* pDC, const CRect& rect, int /*bIsHighlighted*/,
    int /*bIsPressed*/, unsigned long& clrText)
{
    if (!pThis) return;
    VmFillSysColor(pDC, rect, COLOR_BTNFACE);
    clrText = ::GetSysColor(COLOR_BTNTEXT);
}

// CMFCVisualManager::OnFillPopupWindowBackground(CDC*, CRect) -- same retail
// body as OnEraseTabsArea (RVA 0x185680, mfc140u, ICF-folded; it is also the
// virtual sitting at CMFCVisualManager vftable +0x3c8):
//     ::FillRect(pDC->m_hDC, &rect, <brush at afxGlobalData+0x120>);  // COLOR_BTNFACE
// Symbol: ?OnFillPopupWindowBackground@CMFCVisualManager@@UEAAXPEAVCDC@@VCRect@@@Z
extern "C" void MS_ABI impl__OnFillPopupWindowBackground_CMFCVisualManager__UEAAXPEAVCDC__VCRect___Z(
    CMFCVisualManager* pThis, CDC* pDC, CRect rect)
{
    if (!pThis) return;
    VmFillSysColor(pDC, rect, COLOR_BTNFACE);
}

// Symbol: ?OnFillRibbonButton@CMFCVisualManager@@UEAAKPEAVCDC@@PEAVCMFCRibbonButton@@@Z
extern "C" unsigned long MS_ABI impl__OnFillRibbonButton_CMFCVisualManager__UEAAKPEAVCDC__PEAVCMFCRibbonButton___Z(
    CMFCVisualManager* pThis, CDC* pDC, CMFCRibbonButton* pButton) {
    using namespace openmfc::detail::visual;
    return DrawRibbon(pDC, pButton, RibbonPart::Fill);
}

// Symbol: ?OnFillRibbonEdit@CMFCVisualManager@@UEAAXPEAVCDC@@PEAVCMFCRibbonRichEditCtrl@@VCRect@@HHHAEAK33@Z
extern "C" void MS_ABI impl__OnFillRibbonEdit_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonRichEditCtrl__VCRect__HHHAEAK33_Z(
    CMFCVisualManager* pThis, CDC* pDC, void* pEdit, CRect rect,
    int bIsHighlighted, int bIsPaneHighlighted, int bIsDisabled,
    unsigned long& clrText, unsigned long& clrSelBackground, unsigned long& clrSelText) {
    if (!pThis || !pDC) return;
    bool focused = bIsHighlighted && !bIsDisabled;
    VmFillSysColor(pDC, rect, focused ? COLOR_WINDOW : COLOR_BTNFACE);
    if (!focused) VmHighlight(pDC, rect);
}

// CMFCVisualManager::OnFillRibbonMainPanelButton(CDC*, CMFCRibbonButton*) --
// faithful transcription of the retail body (RVA 0x18d3a0, mfc140u), which is
// three instructions:
//     mov (%rcx),%rax ; mov 0x480(%rax),%rax ; jmp <cfg dispatch>
// i.e. an unconditional tail-call through CMFCVisualManager vftable +0x480.
// That slot holds OnFillRibbonButton (verified: the vftable at 0x31c128 stores
// 0x18d090 there, which is the OnFillRibbonButton export).  OpenMFC's
// CMFCVisualManager declares no such virtual, so the base thunk is called
// directly -- a derived visual manager's override is therefore NOT picked up,
// which is a deviation from retail's virtual dispatch.
// Symbol: ?OnFillRibbonMainPanelButton@CMFCVisualManager@@UEAAKPEAVCDC@@PEAVCMFCRibbonButton@@@Z
extern "C" unsigned long MS_ABI impl__OnFillRibbonMainPanelButton_CMFCVisualManager__UEAAKPEAVCDC__PEAVCMFCRibbonButton___Z(
    CMFCVisualManager* pThis, CDC* pDC, CMFCRibbonButton* pButton)
{
    return openmfc::detail::Virtual<144>(impl__OnFillRibbonButton_CMFCVisualManager__UEAAKPEAVCDC__PEAVCMFCRibbonButton___Z)(pThis, pDC, pButton);
}

// CMFCVisualManager::OnFillRibbonMenuFrame(CDC*, CMFCRibbonMainPanel*, CRect)
// -- faithful transcription of the retail body (RVA 0x18da70, mfc140u):
//     ::FillRect(pDC->m_hDC, &rect, <brush at afxGlobalData+0x110>);
// where that brush is CreateSolidBrush(afxGlobalData+0x78) == COLOR_WINDOW.
// The panel pointer is not touched.
// Symbol: ?OnFillRibbonMenuFrame@CMFCVisualManager@@UEAAXPEAVCDC@@PEAVCMFCRibbonMainPanel@@VCRect@@@Z
extern "C" void MS_ABI impl__OnFillRibbonMenuFrame_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonMainPanel__VCRect___Z(
    CMFCVisualManager* pThis, CDC* pDC, CMFCRibbonMainPanel* /*pPanel*/, CRect rect)
{
    if (!pThis) return;
    VmFillSysColor(pDC, rect, COLOR_WINDOW);
}

// CMFCVisualManager::OnFillRibbonQuickAccessToolBarPopup(CDC*,
// CMFCRibbonPanelMenuBar*, CRect) -- faithful transcription of the retail body
// (RVA 0x18e670, mfc140u):
//     ::FillRect(pDC->m_hDC, &rect, <brush at afxGlobalData+0x120>);  // COLOR_BTNFACE
// The menu bar pointer is not touched.
// Symbol: ?OnFillRibbonQuickAccessToolBarPopup@CMFCVisualManager@@UEAAXPEAVCDC@@PEAVCMFCRibbonPanelMenuBar@@VCRect@@@Z
extern "C" void MS_ABI impl__OnFillRibbonQuickAccessToolBarPopup_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonPanelMenuBar__VCRect___Z(
    CMFCVisualManager* pThis, CDC* pDC, void* /*pMenuBar*/, CRect rect)
{
    if (!pThis) return;
    VmFillSysColor(pDC, rect, COLOR_BTNFACE);
}

// CMFCVisualManager::OnFillSplitterBackground(CDC*, CSplitterWndEx*, CRect) --
// faithful transcription of the retail body (RVA 0x189fe0, mfc140u):
//     pDC->FillSolidRect(&rect, afxGlobalData+0x60);   // COLOR_BTNFACE
// The splitter pointer is not touched.
// Symbol: ?OnFillSplitterBackground@CMFCVisualManager@@UEAAXPEAVCDC@@PEAVCSplitterWndEx@@VCRect@@@Z
extern "C" void MS_ABI impl__OnFillSplitterBackground_CMFCVisualManager__UEAAXPEAVCDC__PEAVCSplitterWndEx__VCRect___Z(
    CMFCVisualManager* pThis, CDC* pDC, void* /*pSplitterWnd*/, CRect rect)
{
    if (!pThis) return;
    VmFillSysColor(pDC, rect, COLOR_BTNFACE);
}

// Symbol: ?OnFillTab@CMFCVisualManager@@UEAAXPEAVCDC@@VCRect@@PEAVCBrush@@HHPEBVCMFCBaseTabCtrl@@@Z
extern "C" void MS_ABI impl__OnFillTab_CMFCVisualManager__UEAAXPEAVCDC__VCRect__PEAVCBrush__HHPEBVCMFCBaseTabCtrl___Z(
    CMFCVisualManager* pThis, CDC* pDC, CRect rectFill, CBrush* pbrFill,
    int iTab, int bIsActive, const CMFCBaseTabCtrl* pTabWnd) {
    if (pThis) openmfc::detail::visual::FillTab(pDC, rectFill, pbrFill, iTab, bIsActive, pTabWnd);
}

// CMFCVisualManager::OnFillTasksGroupInterior(CDC*, CRect, BOOL) -- faithful
// transcription: the export's ordinal resolves (mfc140u export table) to RVA
// 0x27d0, a bare `ret` that the linker folded together with other empty
// functions (OnActivateApp, OnUpdateSystemColors and OnDrawRibbonLabel resolve
// there too; mfc140u_rva_symbols.json labels it ?AddDockSite@CFrameWndEx@@QEAAXXZ).
// Symbol: ?OnFillTasksGroupInterior@CMFCVisualManager@@UEAAXPEAVCDC@@VCRect@@H@Z
extern "C" void MS_ABI impl__OnFillTasksGroupInterior_CMFCVisualManager__UEAAXPEAVCDC__VCRect__H_Z(
    CMFCVisualManager* /*pThis*/, CDC* /*pDC*/, CRect /*rect*/, int /*bIsSpecial*/)
{
    // Retail draws nothing here (RVA 0x27d0 is a bare `ret`).
}

// CMFCVisualManager::OnFillTasksPaneBackground(CDC*, CRect) -- faithful
// transcription of the retail body (RVA 0x189020, mfc140u):
//     ::FillRect(pDC->m_hDC, &rect, <brush at afxGlobalData+0x110>);  // COLOR_WINDOW
// Symbol: ?OnFillTasksPaneBackground@CMFCVisualManager@@UEAAXPEAVCDC@@VCRect@@@Z
extern "C" void MS_ABI impl__OnFillTasksPaneBackground_CMFCVisualManager__UEAAXPEAVCDC__VCRect___Z(
    CMFCVisualManager* pThis, CDC* pDC, CRect rect)
{
    if (!pThis) return;
    VmFillSysColor(pDC, rect, COLOR_WINDOW);
}

// CMFCVisualManager::OnFillToolTip(CDC*, CMFCToolTipCtrl*, CRect, COLORREF&
// clrText, COLORREF& clrLine) -- retail body (RVA 0x18f100, mfc140u):
//     HTHEME h = this->[+0x88];
//     if (h != NULL) {
//         ::DrawThemeBackground(h, pDC->m_hDC, 1, 0, &rect, NULL);
//         ::GetThemeColor(h, 1, 0, 0xedb, &clrText);
//         ::GetThemeColor(h, 1, 0, 0xedf, &clrLine);
//     } else {
//         ::FillRect(pDC->m_hDC, &rect, ::GetSysColorBrush(COLOR_INFOBK));
//     }
// CMFCVisualManager+0x88 (the tooltip theme handle) is not modeled by OpenMFC,
// so the NULL-theme arm is the terminal: fill with the COLOR_INFOBK system
// brush and leave both COLORREF& out-parameters untouched, exactly as retail
// does on that path.  The tooltip control pointer is never dereferenced.
// Symbol: ?OnFillToolTip@CMFCVisualManager@@UEAAXPEAVCDC@@PEAVCMFCToolTipCtrl@@VCRect@@AEAK3@Z
extern "C" void MS_ABI impl__OnFillToolTip_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCToolTipCtrl__VCRect__AEAK3_Z(
    CMFCVisualManager* pThis, CDC* pDC, void* /*pToolTip*/, CRect rect,
    unsigned long& /*clrText*/, unsigned long& /*clrLine*/)
{
    if (!pThis) return;
    HDC hdc = VmHdc(pDC);
    if (hdc == nullptr) return;
    RECT r = VmRect(rect);
    ::FillRect(hdc, &r, ::GetSysColorBrush(COLOR_INFOBK));
}

// CMFCVisualManager::OnHighlightMenuItem(CDC*, CMFCToolBarMenuButton*, CRect,
// COLORREF& clrText) -- faithful transcription of the retail body (RVA
// 0x184d60, mfc140u):
//     ::FillRect(pDC->m_hDC, &rect, <brush at afxGlobalData+0xc0>);  // COLOR_HIGHLIGHT
// The button is never dereferenced and clrText is NOT written by the base
// implementation (derived managers override that).
// Symbol: ?OnHighlightMenuItem@CMFCVisualManager@@UEAAXPEAVCDC@@PEAVCMFCToolBarMenuButton@@VCRect@@AEAK@Z
extern "C" void MS_ABI impl__OnHighlightMenuItem_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCToolBarMenuButton__VCRect__AEAK_Z(
    CMFCVisualManager* pThis, CDC* pDC, CMFCToolBarMenuButton* /*pButton*/, CRect rect,
    unsigned long& /*clrText*/)
{
    if (!pThis) return;
    VmFillSysColor(pDC, rect, COLOR_HIGHLIGHT);
}

// Symbol: ?OnHighlightRarelyUsedMenuItems@CMFCVisualManager@@UEAAXPEAVCDC@@VCRect@@@Z
extern "C" void MS_ABI impl__OnHighlightRarelyUsedMenuItems_CMFCVisualManager__UEAAXPEAVCDC__VCRect___Z(
    CMFCVisualManager* pThis, CDC* pDC, CRect rect) {
    if (!pThis || !pDC || rect.IsRectEmpty()) return;
    VmHighlight(pDC, rect);
    Draw3dFrame(pDC, rect, ::GetSysColor(COLOR_BTNSHADOW), ::GetSysColor(COLOR_BTNHIGHLIGHT));
}

// CMFCVisualManager::OnNcActivate(CWnd*, BOOL) -- faithful transcription: the
// retail body is `xor %eax,%eax ; ret` at RVA 0x71e0 (mfc140u), returning FALSE.
// Symbol: ?OnNcActivate@CMFCVisualManager@@UEAAHPEAVCWnd@@H@Z
extern "C" int MS_ABI impl__OnNcActivate_CMFCVisualManager__UEAAHPEAVCWnd__H_Z(
    CMFCVisualManager* /*pThis*/, CWnd* /*pWnd*/, int /*bActive*/)
{
    return FALSE;
}

// CMFCVisualManager::OnNcPaint(CWnd*, const CObList&, CRect) -- faithful
// transcription: the retail body is `xor %eax,%eax ; ret` at RVA 0x71e0
// (mfc140u), returning FALSE without drawing.
// Symbol: ?OnNcPaint@CMFCVisualManager@@UEAAHPEAVCWnd@@AEBVCObList@@VCRect@@@Z
extern "C" int MS_ABI impl__OnNcPaint_CMFCVisualManager__UEAAHPEAVCWnd__AEBVCObList__VCRect___Z(
    CMFCVisualManager* /*pThis*/, CWnd* /*pWnd*/, const CObList& /*lstSysButtons*/, CRect /*rect*/)
{
    return FALSE;
}

// Symbol: ?OnSetWindowRegion@CMFCVisualManager@@UEAAHPEAVCWnd@@VCSize@@@Z
extern "C" int MS_ABI impl__OnSetWindowRegion_CMFCVisualManager__UEAAHPEAVCWnd__VCSize___Z(
    CMFCVisualManager* pThis, CWnd* pWnd, CSize sizeWindow) {
    return openmfc::detail::visual::SetWindowRegion(pWnd, sizeWindow);
}

// CMFCVisualManager::OnUpdateSystemColors() -- faithful transcription: the
// export's ordinal resolves (mfc140u export table) to RVA 0x27d0, the same
// folded bare-`ret` body OnFillTasksGroupInterior and OnActivateApp resolve
// to, so the base manager does nothing here.
// Symbol: ?OnUpdateSystemColors@CMFCVisualManager@@UEAAXXZ
extern "C" void MS_ABI impl__OnUpdateSystemColors_CMFCVisualManager__UEAAXXZ(
    CMFCVisualManager* /*pThis*/)
{
    // Retail is a pure no-op (RVA 0x27d0 is a bare `ret`).
}

// CMFCVisualManager::RedrawAll() -- retail body (RVA 0x1842b0, mfc140u):
//     CWinThread* pThread = AfxGetModuleThreadState()->[+0x08];   // 0x133a20
//     CWnd* pMain = pThread ? pThread->vftable[+0xf8]() : NULL;    // GetMainWnd
//     for each node of CFrameImpl::m_lstFrames (head qword at 0x3b1cc8):
//         if (CWnd::FromHandlePermanent(pFrame->m_hWnd))           // 0x28adc0
//             ::RedrawWindow(pFrame->m_hWnd, NULL, NULL, 0x585);   // 0x1802c7130
//     if (pMain && pMain->m_hWnd && CWnd::FromHandlePermanent(pMain->m_hWnd))
//         ::RedrawWindow(pMain->m_hWnd, NULL, NULL, 0x585);
//     for each node of gAllToolbars (head qword at 0x3b2098):
//         if (p && p->IsKindOf(<CRuntimeClass at 0x2f5918>)        // CPane
//               && CWnd::FromHandlePermanent(p->m_hWnd))
//             ::RedrawWindow(p->m_hWnd, NULL, NULL, 0x185);
//     tail-jump ?RedrawAll@CPaneFrameWnd@@SAXXZ (0xb3060).
// (0x585 = RDW_INVALIDATE|RDW_ERASE|RDW_ALLCHILDREN|RDW_UPDATENOW|RDW_FRAME,
//  0x185 = the same without RDW_ALLCHILDREN.  0x2f5918 is the CRuntimeClass
//  ?GetThisClass@CPane@@ returns -- note it is CPane here, not the CMFCToolBar
//  class AdjustToolbars filters on.)
// Transcribed, in retail order: the main window is fetched first (through the
// impl__AfxGetMainWnd thunk, since the module-thread-state / CWinThread vtable
// path is not modeled), then the CFrameImpl::m_lstFrames walk (over the
// openmfc_CFrameImpl_CopyFrameList snapshot, as in AdjustFrames -- a NULL
// entry is skipped where retail would fault), the main-window redraw, the
// toolbar walk (through impl__GetAllToolbars, IsKindOf CPane) and the
// CPaneFrameWnd::RedrawAll tail call (whose OpenMFC thunk in
// docking/CPaneFrameWnd.cpp is still an empty stub, so floating pane frames
// are not repainted from here yet).
// Symbol: ?RedrawAll@CMFCVisualManager@@SAXXZ
extern "C" void MS_ABI impl__RedrawAll_CMFCVisualManager__SAXXZ() {
    CWnd* pMain = impl__AfxGetMainWnd__YAPEAVCWnd__XZ();
    VmForEachLiveFrame([](CFrameWnd* pFrame) {
        ::RedrawWindow(pFrame->m_hWnd, nullptr, nullptr, 0x585);
    });
    if (pMain != nullptr && pMain->m_hWnd != nullptr &&
        impl__FromHandlePermanent_CWnd__SAPEAV1_PEAUHWND_____Z(pMain->m_hWnd) != nullptr) {
        ::RedrawWindow(pMain->m_hWnd, nullptr, nullptr, 0x585);
    }
    VmForEachLiveToolBar(impl__GetThisClass_CPane__SAPEAUCRuntimeClass__XZ(), [](CMFCToolBar* pBar) {
        ::RedrawWindow(pBar->m_hWnd, nullptr, nullptr, 0x185);
    });
    impl__RedrawAll_CPaneFrameWnd__SAXXZ();
}

// CMFCVisualManager::RibbonCategoryColorToRGB(AFX_RibbonCategoryColor) --
// faithful transcription of the retail body (RVA 0x18dc60, mfc140u).  Retail
// picks between two palettes: the pastel one when the display is deeper than
// 8bpp (afxGlobalData+0x288) and neither high-contrast flag (+0x264, +0x260) is
// set, the saturated one otherwise.  Both flags and the bit depth are just
// cached ::GetSysColor / ::GetDeviceCaps results (see the table at the top of
// this batch), so they are recomputed live here.  Any value outside 1..7 --
// including AFX_CategoryColor_None (0) -- returns (COLORREF)-1 on both paths.
// Symbol: ?RibbonCategoryColorToRGB@CMFCVisualManager@@UEAAKW4AFX_RibbonCategoryColor@@@Z
extern "C" unsigned long MS_ABI impl__RibbonCategoryColorToRGB_CMFCVisualManager__UEAAKW4AFX_RibbonCategoryColor___Z(
    CMFCVisualManager* pThis, int nColor)
{
    if (!pThis) return static_cast<unsigned long>(-1);
    const bool bRichColors = VmScreenBitsPerPixel() > 8 &&
                             !VmIsWhiteHighContrast() && !VmIsBlackHighContrast();
    if (bRichColors) {
        switch (nColor) {
        case 1: return 0x00a0a0ff; // Red
        case 2: return 0x0037bdef; // Orange
        case 3: return 0x001be5fd; // Yellow
        case 4: return 0x0059be71; // Green
        case 5: return 0x00c4b580; // Blue
        case 6: return 0x00e0a372; // Indigo
        case 7: return 0x00d1b2d6; // Violet
        default: return static_cast<unsigned long>(-1);
        }
    }
    switch (nColor) {
    case 1: return 0x000000ff; // Red
    case 2: return 0x000080ff; // Orange
    case 3: return 0x0000ffff; // Yellow
    case 4: return 0x0000ff00; // Green
    case 5: return 0x00ff0000; // Blue
    case 6: return 0x00800000; // Indigo
    case 7: return 0x00ff00ff; // Violet
    default: return static_cast<unsigned long>(-1);
    }
}

namespace openmfc::detail::visual {
namespace {
const CMFCTabCtrl* StyledTabs(const CMFCBaseTabCtrl* tabs) {
    return tabs && tabs->IsKindOf(RUNTIME_CLASS(CMFCTabCtrl)) ? static_cast<const CMFCTabCtrl*>(tabs) : nullptr;
}

bool UseGradients(HDC dc) {
    HIGHCONTRASTW contrast{sizeof(contrast)};
    return ::GetDeviceCaps(dc, BITSPIXEL) > 8 &&
        (!::SystemParametersInfoW(SPI_GETHIGHCONTRAST, sizeof(contrast), &contrast, 0) ||
         !(contrast.dwFlags & HCF_HIGHCONTRASTON));
}

COLORREF TabBackground(const CMFCBaseTabCtrl* tabs, int index, BOOL active) {
    if (!tabs || index < 0) return CLR_INVALID;
    const auto color = openmfc::detail::Virtual<121>(impl__GetTabBkColor_CMFCBaseTabCtrl__UEBAKH_Z)(tabs, index);
    return color != CLR_INVALID || !active ? color : tabs->GetActiveTabColor();
}
}

void DrawTabContent(CDC* dc, CRect bounds, int index, BOOL active, const CMFCBaseTabCtrl* tabs, COLORREF text) {
    HDC hdc = dc ? dc->GetSafeHdc() : nullptr;
    CString label;
    if (!hdc || !tabs || bounds.IsRectEmpty() || !tabs->GetTabLabel(index, label)) return;
    const int saved = ::SaveDC(hdc);
    if (!saved) return;
    ::IntersectClipRect(hdc, bounds.left, bounds.top, bounds.right, bounds.bottom);
    bounds.DeflateRect(6, 0);
    if (active && tabs->IsActiveTabCloseButton() && !tabs->GetTabCloseButton().IsRectEmpty())
        bounds.right = (std::min)(bounds.right, tabs->GetTabCloseButton().left - 1);

    const CSize smallIcon(::GetSystemMetrics(SM_CXSMICON), ::GetSystemMetrics(SM_CYSMICON));
    const auto* list = tabs->GetImageList();
    const HIMAGELIST images = list ? list->GetSafeHandle() : nullptr;
    const UINT image = tabs->GetTabIcon(index);
    HICON icon = tabs->GetTabHicon(index);
    CSize size(0, 0);
    bool listed = false;
    if (icon) {
        const CSize imageSize = tabs->GetImageSize();
        size = CSize((std::max)(imageSize.cx, smallIcon.cx), (std::max)(imageSize.cy, smallIcon.cy));
    } else if (images && image < static_cast<UINT>(::ImageList_GetImageCount(images))) {
        int width = 0, height = 0;
        listed = ::ImageList_GetIconSize(images, &width, &height) && width > 0 && height > 0;
        size = CSize(width, height);
    }
    if (const auto* entry = !icon && !listed ? tabs->GetTabInfo(index) : nullptr; entry && entry->m_hIcon) {
        icon = entry->m_hIcon;   // the icon of the document window
        size = smallIcon;
    }
    const bool iconOnly = tabs->IsTabIconOnly(index) != FALSE;
    if ((icon || listed) && size.cx <= bounds.Width()) {
        const int x = iconOnly ? bounds.left + (bounds.Width() - size.cx) / 2 : bounds.left;
        const int y = bounds.top + (bounds.Height() - size.cy) / 2;
        const int clip = ::SaveDC(hdc);
        ::IntersectClipRect(hdc, bounds.left, bounds.top, bounds.right, bounds.bottom);
        if (icon) ::DrawIconEx(hdc, x, y, icon, size.cx, size.cy, 0, nullptr, DI_NORMAL);
        else ::ImageList_Draw(images, image, hdc, x, y, ILD_TRANSPARENT);
        ::RestoreDC(hdc, clip);
        bounds.left += size.cx + 4;
    }
    if (!iconOnly) {
        if (text == CLR_INVALID) text = tabs->GetTabTextColor(index);
        if (text == CLR_INVALID) text = active ? tabs->GetActiveTabTextColor() : ::GetSysColor(COLOR_BTNTEXT);
        ::SetTextColor(hdc, text);
        ::SetBkMode(hdc, TRANSPARENT);
        ::DrawTextW(hdc, label.GetString(), -1, bounds, DT_SINGLELINE | DT_VCENTER |
            DT_CENTER | DT_END_ELLIPSIS | (tabs->LabelNoPrefix() ? DT_NOPREFIX : 0));
    }
    ::RestoreDC(hdc, saved);
}

void DrawTab(TabStyle style, CDC* dc, CRect bounds, int index, BOOL active,
             const CMFCBaseTabCtrl* tabs) {
    HDC hdc = dc ? dc->GetSafeHdc() : nullptr;
    if (!hdc || bounds.IsRectEmpty()) return;
    const int saved = ::SaveDC(hdc);
    if (!saved) return;
    const auto* styled = StyledTabs(tabs);
    const bool flat = styled && styled->IsFlatTab();
    const bool sloped = styled && (styled->IsOneNoteStyle() || styled->IsVS2005Style());
    const bool rounded = styled && styled->IsLeftRightRounded();
    const bool top = !tabs || tabs->GetLocation() == CMFCBaseTabCtrl::LOCATION_TOP;
    const auto face = ::GetSysColor(COLOR_BTNFACE);
    const auto light = ::GetSysColor(COLOR_BTNHIGHLIGHT);
    const auto dark = ::GetSysColor(COLOR_BTNSHADOW);
    auto fill = TabBackground(tabs, index, active);
    if (fill == CLR_INVALID) fill = active ? ::GetSysColor(COLOR_WINDOW) : face;
    const int x = bounds.left, y = bounds.top, right = bounds.right - 1, bottom = bounds.bottom - 1;
    const int slope = (std::min)(bounds.Height() / 2, bounds.Width() / 3);
    const int base = top ? bottom : y, edge = top ? y : bottom;
    POINT points[] = {{x, base}, {x + (sloped || flat ? slope : 0), edge},
                      {right - (flat ? slope : 0), edge}, {right, base}};
    HRGN region = rounded ? ::CreateRoundRectRgn(x, y, right + 2, bottom + 2, 8, 8)
                          : ::CreatePolygonRgn(points, 4, ALTERNATE);
    if (region) ::ExtSelectClipRgn(hdc, region, RGN_AND);
    if (style >= TabStyle::VS2005 && !flat && UseGradients(hdc)) {
        const COLORREF first = active ? light : Blend(face, light, 155);
        const COLORREF last = active ? fill : Blend(fill, dark, 52);
        Gradient(hdc, bounds, top ? first : last, top ? last : first, true);
    } else {
        FillSolid(dc, bounds, fill);
    }
    if (region) {
        ::FrameRgn(hdc, region, ::GetSysColorBrush(active ? COLOR_3DDKSHADOW : COLOR_BTNSHADOW), 1, 1);
        ::DeleteObject(region);
    }
    ::RestoreDC(hdc, saved);
}

void EraseTabs(TabStyle style, CDC* dc, CRect bounds, const CMFCBaseTabCtrl* tabs, CMFCButton* button) {
    HDC hdc = dc ? dc->GetSafeHdc() : nullptr;
    if (!hdc || bounds.IsRectEmpty()) return;
    const UINT state = button && button->m_hWnd ? static_cast<UINT>(::SendMessageW(button->m_hWnd, BM_GETSTATE, 0, 0)) : 0;
    const auto* ctrl = StyledTabs(tabs);
    const bool gradient = style >= TabStyle::VS2005 && ctrl && !ctrl->IsFlatTab() && UseGradients(hdc);
    if (state & (BST_PUSHED | BST_HOT)) {
        FillSolid(dc, bounds, ButtonFillForState(state & BST_PUSHED ? CMFCVisualManager::ButtonsIsPressed :
                                                CMFCVisualManager::ButtonsIsHighlighted));
    } else if (gradient) {
        const int saved = ::SaveDC(hdc);
        if (!saved) return;
        ::IntersectClipRect(hdc, bounds.left, bounds.top, bounds.right, bounds.bottom);
        if (tabs->m_hWnd) {
            RECT parent{};
            const HWND frame = ::GetAncestor(tabs->m_hWnd, GA_ROOT);
            if (::GetWindowRect(frame, &parent)) {
                ::MapWindowPoints(nullptr, tabs->m_hWnd, reinterpret_cast<POINT*>(&parent), 2);
                bounds.left = parent.left;
                bounds.right = parent.right;
            }
        }
        Gradient(hdc, bounds, ::GetSysColor(COLOR_BTNFACE), ::GetSysColor(COLOR_WINDOW), false);
        ::RestoreDC(hdc, saved);
    } else FillSolid(dc, bounds, ::GetSysColor(COLOR_BTNFACE));
}

BOOL EraseTabFrame(CDC* dc, CRect bounds, const CMFCBaseTabCtrl* tabs) {
    if (!dc || !dc->GetSafeHdc() || !tabs || bounds.IsRectEmpty()) return FALSE;
    auto color = TabBackground(tabs, tabs->GetActiveTab(), FALSE);
    auto* ctrl = StyledTabs(tabs);
    if (color == CLR_INVALID && (!ctrl || !ctrl->IsVS2005Style())) return FALSE;
    FillSolid(dc, bounds, color == CLR_INVALID ? ::GetSysColor(COLOR_HIGHLIGHT) : color);
    return TRUE;
}

void DrawTabButton(CDC* dc, CRect bounds, CMFCButton* button, UINT state) {
    if (!dc || !dc->GetSafeHdc()) return;
    const UINT flags = button && button->m_hWnd ? static_cast<UINT>(::SendMessageW(button->m_hWnd, BM_GETSTATE, 0, 0)) : 0;
    if ((state & (ODS_HOTLIGHT | ODS_SELECTED | ODS_FOCUS)) || (flags & (BST_HOT | BST_PUSHED)))
        FrameSolid(dc, bounds, g_visualBorderColor);
}

void DrawResizeBar(CDC* dc, CRect bounds, const CMFCBaseTabCtrl* tabs, BOOL vertical, CBrush* brush, CPen* pen) {
    HDC hdc = dc ? dc->GetSafeHdc() : nullptr;
    if (!hdc || bounds.IsRectEmpty()) return;
    auto* ctrl = StyledTabs(tabs);
    if (ctrl && !ctrl->IsFlatTab() && UseGradients(hdc)) {
        EraseTabs(TabStyle::VS2008, dc, bounds, tabs);
        return;
    }
    ::FillRect(hdc, bounds, brush && brush->m_hObject ? static_cast<HBRUSH>(brush->m_hObject)
                                                   : ::GetSysColorBrush(COLOR_BTNFACE));
    const auto old = ::SelectObject(hdc, pen && pen->m_hObject ? pen->m_hObject : ::GetStockObject(BLACK_PEN));
    ::MoveToEx(hdc, bounds.left, bounds.top, nullptr);
    ::LineTo(hdc, vertical ? bounds.left : bounds.right, vertical ? bounds.bottom : bounds.top);
    if (old) ::SelectObject(hdc, old);
}

void FillTab(CDC* dc, CRect bounds, CBrush* brush, int index, BOOL active, const CMFCBaseTabCtrl* tabs) {
    if (!dc || !dc->GetSafeHdc()) return;
    const auto color = TabBackground(tabs, index, active);
    if (color != CLR_INVALID) FillSolid(dc, bounds, color);
    else if (brush && brush->m_hObject) ::FillRect(dc->GetSafeHdc(), bounds, static_cast<HBRUSH>(brush->m_hObject));
    else FillSolid(dc, bounds, ::GetSysColor(active ? COLOR_WINDOW : COLOR_BTNFACE));
}

void DrawCaptionButton(CDC* dc, CMFCCaptionButton* button, BOOL active, BOOL horizontal,
                       BOOL maximized, BOOL disabled, int image) {
    if (!button || !dc || !dc->GetSafeHdc() || button->m_bHidden) return;
    const CRect bounds = button->CMFCCaptionButton::GetRect();
    const bool down = button->m_bPushed || button->m_bDroppedDown;
    disabled = disabled || !button->m_bEnabled;
    if (!disabled && (down || button->m_bFocused))
        FillAndFrame(dc, bounds, ButtonFillForState(down ? CMFCVisualManager::ButtonsIsPressed :
            CMFCVisualManager::ButtonsIsHighlighted), g_visualBorderColor);
    if (image < 0) image = button->CMFCCaptionButton::GetIconID(horizontal, maximized);
    if (image < 0) return;
    const CSize size{};
    impl__Draw_CMenuImages__SAXPEAVCDC__W4IMAGES_IDS_1_AEBVCRect__W4IMAGE_STATE_1_AEBVCSize___Z(
        dc, image, &bounds, disabled ? 1 : active && !button->m_bFocused && !down ? 2 : 0, &size);
}

void ExtendMenuButton(CMFCToolBarMenuButton* button, CRect* rect) {
    auto* popup = button ? button->GetOpenPopup() : nullptr;
    if (!popup || !popup->m_hWnd || !button->m_pWndParent || !rect) return;
    RECT menu{};
    if (!::GetWindowRect(popup->m_hWnd, &menu)) return;
    ::MapWindowPoints(nullptr, button->m_pWndParent->m_hWnd, reinterpret_cast<POINT*>(&menu), 2);
    const int dy = menu.right - menu.left >= rect->Width() ? 4 : 1;
    const int dx = menu.bottom - menu.top >= rect->Height() ? 4 : 1;
    if (menu.top >= rect->bottom - 2) rect->bottom += dy;
    else if (menu.bottom <= rect->top + 2) rect->top -= dy;
    else if (menu.left >= rect->right - 2) rect->right += dx;
    else if (menu.right <= rect->left + 2) rect->left -= dx;
}
}

namespace openmfc::detail::visual {
namespace {
// Keep the visual manager usable on systems without the desktop compositor.
bool Composed() {
    using Query = HRESULT (WINAPI*)(BOOL*);
    static const Query query = [] {
        auto module = ::LoadLibraryExW(L"dwmapi.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
        return module ? reinterpret_cast<Query>(::GetProcAddress(module, "DwmIsCompositionEnabled")) : nullptr;
    }();
    BOOL enabled = FALSE;
    return query && SUCCEEDED(query(&enabled)) && enabled;
}
}

CMFCRibbonBar* RibbonBar(CWnd* window) {
    const HWND frame = window ? window->GetSafeHwnd() : nullptr;
    if (!frame) return nullptr;
    for (HWND child = ::GetWindow(frame, GW_CHILD); child; child = ::GetWindow(child, GW_HWNDNEXT)) {
        auto* bar = static_cast<CWnd*>(CWnd::FromHandlePermanent(child));
        if (bar && bar->IsKindOf(RUNTIME_CLASS(CMFCRibbonBar))) return static_cast<CMFCRibbonBar*>(bar);
    }
    return nullptr;
}

BOOL HasRibbon(CWnd* window) {
    auto* bar = RibbonBar(window);
    return bar && bar->m_bReplaceFrameCaption && ::IsWindowVisible(bar->m_hWnd);
}

BOOL SetWindowRegion(CWnd* window, CSize size) {
    if (!HasRibbon(window) || Composed() || size.cx <= 0 || size.cy <= 0) return FALSE;
    auto outline = ::CreateRoundRectRgn(0, 0, size.cx + 1, size.cy + 1, 10, 10);
    if (!outline) return FALSE;
    if (auto body = ::CreateRectRgn(0, (std::min)(5L, static_cast<LONG>(size.cy)), size.cx, size.cy)) {
        ::CombineRgn(outline, outline, body, RGN_OR);
        ::DeleteObject(body);
    }
    if (::SetWindowRgn(window->m_hWnd, outline, TRUE)) return TRUE;
    ::DeleteObject(outline);
    return FALSE;
}

BOOL IsActive(const CMapPtrToPtr& active, CWnd* window) {
    if (!window || !window->m_hWnd) return FALSE;
    void* flag = nullptr;
    return !active.Lookup(window->m_hWnd, flag) || flag;
}

BOOL Activate(CMapPtrToPtr& active, CWnd* window, BOOL state) {
    if (!window || !window->m_hWnd || Composed()) return FALSE;
    const auto hwnd = window->m_hWnd;
    state = ::IsWindowEnabled(hwnd) && (state || (window->m_nFlags & 0x20));
    active.SetAt(hwnd, reinterpret_cast<void*>(static_cast<UINT_PTR>(state)));
    ::SendMessageW(hwnd, WM_NCPAINT, 0, 0);
    return TRUE;
}

void DrawNcButton(CDC* dc, CRect rect, UINT command, int state, BOOL active, HANDLE theme) {
    HDC hdc = dc ? dc->GetSafeHdc() : nullptr;
    if (!hdc || rect.IsRectEmpty()) return;
    UINT flags;
    int part;
    switch (command) {
    case SC_MINIMIZE: flags = DFCS_CAPTIONMIN; part = WP_MINBUTTON; break;
    case SC_MAXIMIZE: flags = DFCS_CAPTIONMAX; part = WP_MAXBUTTON; break;
    case SC_RESTORE: flags = DFCS_CAPTIONRESTORE; part = WP_RESTOREBUTTON; break;
    case SC_CLOSE: flags = DFCS_CAPTIONCLOSE; part = WP_CLOSEBUTTON; break;
    case SC_CONTEXTHELP: flags = DFCS_CAPTIONHELP; part = WP_HELPBUTTON; break;
    default: return;
    }
    const bool hot = state == CMFCVisualManager::ButtonsIsHighlighted;
    const bool pressed = state == CMFCVisualManager::ButtonsIsPressed;
    const int style = hot ? 2 : pressed ? 3 : active ? 1 : 4;
    if (theme && SUCCEEDED(::DrawThemeBackground(theme, hdc, part, style, rect, nullptr))) return;
    if (!active) flags |= DFCS_INACTIVE;
    if (hot) flags |= DFCS_HOT;
    if (pressed) flags |= DFCS_PUSHED;
    ::DrawFrameControl(hdc, rect, DFC_CAPTION, flags);
}

void DrawNcText(CDC* dc, CRect bounds, const CString* title, const CString* document, BOOL prefix,
                BOOL active, BOOL rtl, BOOL center, COLORREF glassText) {
    HDC hdc = dc ? dc->GetSafeHdc() : nullptr;
    if (!hdc || bounds.IsRectEmpty()) return;
    const wchar_t* first = title ? title->GetString() : L"";
    const wchar_t* second = document ? document->GetString() : L"";
    if (prefix) std::swap(first, second);
    std::wstring text(first);
    text += second;
    if (text.empty()) return;
    const int saved = ::SaveDC(hdc);
    if (!saved) return;
    ::SetBkMode(hdc, TRANSPARENT);
    ::SetTextColor(hdc, glassText == CLR_INVALID ?
        ::GetSysColor(active ? COLOR_CAPTIONTEXT : COLOR_INACTIVECAPTIONTEXT) : glassText);
    const UINT flags = DT_END_ELLIPSIS | DT_NOPREFIX | DT_SINGLELINE | DT_VCENTER |
        (rtl ? DT_RTLREADING : 0) | (center ? DT_CENTER : 0);
    ::DrawTextW(hdc, text.c_str(), static_cast<int>(text.size()), bounds, flags);
    ::RestoreDC(hdc, saved);
}

void DrawNcCaption(CDC* dc, CRect bounds, DWORD style, DWORD extended, const CString* title,
                   const CString* document, HICON icon, BOOL prefix, BOOL active, BOOL center,
                   const CObList* buttons) {
    HDC hdc = dc ? dc->GetSafeHdc() : nullptr;
    if (!hdc || bounds.IsRectEmpty()) return;
    Gradient(hdc, bounds, ::GetSysColor(active ? COLOR_ACTIVECAPTION : COLOR_INACTIVECAPTION),
             ::GetSysColor(active ? COLOR_GRADIENTACTIVECAPTION : COLOR_GRADIENTINACTIVECAPTION), false);
    bounds.DeflateRect(4, 0);
    if (icon && (style & WS_SYSMENU) && !(extended & WS_EX_TOOLWINDOW)) {
        const int edge = (std::min)(bounds.Height(), ::GetSystemMetrics(SM_CYSMICON));
        ::DrawIconEx(hdc, bounds.left, bounds.top + (bounds.Height() - edge) / 2, icon, edge, edge, 0, nullptr, DI_NORMAL);
        bounds.left += edge + 4;
    }
    if (buttons) {
        auto position = buttons->GetHeadPosition();
        while (position.pNode) {
            auto* button = static_cast<CMFCCaptionButton*>(buttons->GetNext(position));
            if (!button || button->m_bHidden) continue;
            const auto rect = button->CMFCCaptionButton::GetRect();
            const auto command = button->m_nHit == HTMINBUTTON ? SC_MINIMIZE :
                button->m_nHit == HTMAXBUTTON ? (style & WS_MAXIMIZE ? SC_RESTORE : SC_MAXIMIZE) : SC_CLOSE;
            const int state = button->m_bPushed ? CMFCVisualManager::ButtonsIsPressed :
                button->m_bFocused ? CMFCVisualManager::ButtonsIsHighlighted : CMFCVisualManager::ButtonsIsRegular;
            DrawNcButton(dc, rect, command, state, active && button->m_bEnabled);
            bounds.right = (std::min)(bounds.right, rect.left - 2);
        }
    }
    DrawNcText(dc, bounds, title, document, prefix, active, extended & WS_EX_LAYOUTRTL, center, CLR_INVALID);
}

BOOL PaintFrame(CWnd* window, const CObList* buttons, CRect redraw, BOOL active) {
    HWND hwnd = window ? window->GetSafeHwnd() : nullptr;
    RECT bounds{};
    if (!hwnd || Composed() || !::GetWindowRect(hwnd, &bounds)) return FALSE;
    const auto style = static_cast<DWORD>(::GetWindowLongPtrW(hwnd, GWL_STYLE));
    const auto extended = static_cast<DWORD>(::GetWindowLongPtrW(hwnd, GWL_EXSTYLE));
    if (!(style & WS_CAPTION)) return FALSE;
    ::OffsetRect(&bounds, -bounds.left, -bounds.top);
    std::wstring text(::GetWindowTextLengthW(hwnd) + 1, L'\0');
    ::GetWindowTextW(hwnd, text.data(), static_cast<int>(text.size()));
    const CString title(text.c_str());
    const auto icon = reinterpret_cast<HICON>(::SendMessageW(hwnd, WM_GETICON, ICON_SMALL, 0));
    HDC hdc = ::GetWindowDC(hwnd);
    if (!hdc) return FALSE;
    CDC dc;
    if (!dc.Attach(hdc)) {
        ::ReleaseDC(hwnd, hdc);
        return FALSE;
    }
    const int saved = ::SaveDC(hdc);
    if (saved && !redraw.IsRectEmpty()) ::IntersectClipRect(hdc, redraw.left, redraw.top, redraw.right, redraw.bottom);
    ::FrameRect(hdc, &bounds, ::GetSysColorBrush(active ? COLOR_ACTIVEBORDER : COLOR_INACTIVEBORDER));
    bounds.bottom = ::GetSystemMetrics((extended & WS_EX_TOOLWINDOW) ? SM_CYSMCAPTION : SM_CYCAPTION)
                    + ::GetSystemMetrics(SM_CYFRAME);
    DrawNcCaption(&dc, bounds, style, extended, &title, nullptr, icon, FALSE, active, FALSE, buttons);
    if (saved) ::RestoreDC(hdc, saved);
    dc.Detach();
    ::ReleaseDC(hwnd, hdc);
    return TRUE;
}

COLORREF DrawRibbon(CDC* dc, const void* element, RibbonPart part, const CRect* bounds) {
    const HDC hdc = dc ? dc->GetSafeHdc() : nullptr;
    if (!hdc || !element) return CLR_INVALID;
    CRect rect;
    bool pressed = false, checked = false, highlighted = false, disabled = false, menu = false, left = false;
    if (part == RibbonPart::Scroll) {
        const auto* scroll = static_cast<const CMFCRibbonCategoryScroll*>(element);
        rect = scroll->rect;
        left = scroll->left != FALSE;
        highlighted = scroll->IsHighlighted() != FALSE;
        pressed = scroll->IsPressed() != FALSE;
        disabled = scroll->IsDisabled() != FALSE;
    } else {
        std::lock_guard<std::recursive_mutex> lock(openmfc::ribbon_side::Mutex());
        const auto* state = openmfc::ribbon_side::Find(openmfc::ribbon_side::Element(element));
        if (!state) return CLR_INVALID;
        rect = bounds ? *bounds : CRect(state->rect);
        const auto* item = openmfc::ribbon_side::Element(element);
        pressed = item->IsPressed() || item->IsDroppedDown();
        checked = item->IsChecked() != FALSE;
        highlighted = item->IsHighlighted() || item->IsFocused();
        disabled = item->IsDisabled() != FALSE;
        menu = state->pParentMenu != nullptr;
        if (part == RibbonPart::Group) {
            const auto items = openmfc::ribbon_side::Items(openmfc::ribbon_side::Element(element));
            const auto* first = items.empty() ? nullptr : openmfc::ribbon_side::Find(items.front());
            if (!first || !first->bShowGroupBorder) return CLR_INVALID;
        }
    }
    if (rect.IsRectEmpty()) return CLR_INVALID;
    if (part == RibbonPart::Scroll) {
        UINT flags = left ? DFCS_SCROLLLEFT : DFCS_SCROLLRIGHT;
        if (pressed) flags |= DFCS_PUSHED;
        if (highlighted) flags |= DFCS_HOT;
        if (disabled) flags |= DFCS_INACTIVE;
        ::DrawFrameControl(hdc, rect, DFC_SCROLL, flags);
        return CLR_INVALID;
    }
    if (part == RibbonPart::Group || part == RibbonPart::Border) {
        if (part == RibbonPart::Group || pressed || checked || highlighted) FrameSolid(dc, rect, g_visualBorderColor);
        return CLR_INVALID;
    }
    if (disabled) return ::GetSysColor(COLOR_GRAYTEXT);
    if (!pressed && !checked && !highlighted && part != RibbonPart::Caption) return CLR_INVALID;
    const auto fill = pressed || checked ? ButtonFillForState(CMFCVisualManager::ButtonsIsPressed) :
        menu ? ::GetSysColor(COLOR_HIGHLIGHT) : ButtonFillForState(CMFCVisualManager::ButtonsIsHighlighted);
    FillAndFrame(dc, rect, fill, g_visualBorderColor);
    return ::GetSysColor(menu ? COLOR_HIGHLIGHTTEXT : COLOR_BTNTEXT);
}
}
