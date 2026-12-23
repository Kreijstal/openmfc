// CMFCPopupMenu — OpenMFC implementation.
// Sources: global_cmfcpopupmenu.cpp, mfccore.cpp, ole_olectors_exports.cpp
//
// Both constructors initialize the inline toolbar, scrollbar, bitmaps,
// tooltip and caption. SDK accessors read these members directly.

#define OPENMFC_APPCORE_IMPL

#include "detail/FeaturePackDockSite.h"
#include "detail/MenuFrame.h"
#include "detail/MessageMapEntries.h"
#include "detail/CMFCPopupMenuSupport.h"
#include "detail/CMFCToolBarImagesSupport.h"
#include "detail/CMFCCustomizeMenuButtonSupport.h"
#include "detail/CMFCCustomizeButtonSupport.h"
#include "detail/CMFCDropDownListBoxSupport.h"
#include "detail/MfccoreSupport.h"
#include "detail/SdkVirtual.h"
#include "detail/MenuTearOffSupport.h"
#include "detail/RibbonElementSideState.h"

#include "openmfc/afxole.h"
#include "openmfc/afxmfc.h"
#include "detail/VirtualCall.h"

#ifdef __GNUC__
  #define MS_ABI __attribute__((ms_abi))
#else
  #define MS_ABI
#endif

#include <algorithm>
#include <iterator>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <cwchar>
#include <cwctype>
#include <cstdlib>
#include <commctrl.h>
#include <windowsx.h>
#include <oleacc.h>

// ---------------------------------------------------------------------------
// Retail CMFCPopupMenu member offsets used by the bodies below.
//
// Names follow the on-host MSVC 14.51 afxpopupmenu.h declaration order; every
// offset was read from the retail body that uses it (mfc140u.dll, cited at the
// function).  They agree with the offsets pinned by detail/CMFCPopupMenuSupport.h
// (static_asserts below), but several of that header's field NAMES are
// best-effort guesses that do not match afxpopupmenu.h -- e.g. its
// "m_pMenuBar @0x19b8" is really m_pParentRibbonElement (SetParentRibbonElement,
// RVA 0xbae80 stores its argument there and PostNcDestroy calls vslot 0x340 =
// CMFCRibbonBaseElement::ClosePopupMenu on it), and its "m_pFadeBmp @0x1984" is
// BOOL m_bIsResizable (EnableResize, RVA 0xbb560, stores the result of
// `sizeMinResize != (0,0)` there).  The embedded CMFCPopupMenuBar m_wndMenuBar
// lives at +0x230 (the non-exported GetMenuBar body at RVA 0x34cf0 is
// `lea 0x230(%rcx),%rax; ret`), which is why the 0x230..0x1650 span is opaque.
// ---------------------------------------------------------------------------
namespace {
// A derived menu can have a bar of its own class.
CMFCPopupMenuBar& Bar(CMFCPopupMenu& popup) {
    auto* bar = popup.GetMenuBar();
    return bar ? *bar : popup.m_wndMenuBar;
}
}

namespace {
constexpr int kOffHWnd                    = 0x40;    // CWnd::m_hWnd
constexpr int kOffMessageWnd              = 0x1f8;   // CWnd*  m_pMessageWnd
constexpr int kOffPtLocation              = 0x200;   // CPoint m_ptLocation
constexpr int kOffPtLocationInitial       = 0x208;   // CPoint m_ptLocationInitial (afxpopupmenu.h order; ShowAllCommands copies it into m_ptLocation)
constexpr int kOffFinalSize               = 0x210;   // CSize  m_FinalSize
constexpr int kOffParentBtn               = 0x228;   // CMFCToolBarMenuButton* m_pParentBtn
constexpr int kOffShown                   = 0x1670;  // BOOL m_bShown
constexpr int kOffLogoWidth               = 0x1680;  // int  m_iLogoWidth
constexpr int kOffLogoLocation            = 0x1688;  // LOGO_LOCATION m_nLogoLocation
constexpr int kOffAnimationIsDone         = 0x169c;  // BOOL m_bAnimationIsDone
constexpr int kOffScrollable              = 0x16a4;  // BOOL m_bScrollable
constexpr int kOffRectScrollUp            = 0x16ac;  // CRect m_rectScrollUp
constexpr int kOffRectScrollDn            = 0x16bc;  // CRect m_rectScrollDn
constexpr int kOffScrollMode              = 0x16cc;  // int  m_iScrollMode (-1 up, 0 none, 1 down)
constexpr int kOffScrollBarVert           = 0x16e0;  // CScrollBar m_wndScrollBarVert (embedded)
constexpr int kOffShadowSize              = 0x1810;  // int  m_iShadowSize
constexpr int kOffBmpShadowRight         = 0x1818;  // CBitmap m_bmpShadowRight (UpdateShadow, RVA 0xba8a0)
constexpr int kOffBmpShadowBottom        = 0x1828;  // CBitmap m_bmpShadowBottom
constexpr int kOffWndShadow               = 0x1838;  // CMFCShadowWnd* m_pWndShadow
constexpr int kOffTearOffTracking         = 0x1840;  // BOOL m_bTearOffTracking
constexpr int kOffTearOffCaptionActive    = 0x1844;  // BOOL m_bIsTearOffCaptionActive
constexpr int kOffRectTearOffCaption      = 0x1848;  // CRect m_rectTearOffCaption
constexpr int kOffToolTip                 = 0x1858;  // CToolTipCtrl m_wndToolTip (embedded, 0x120 bytes)
constexpr int kOffResizeTracking          = 0x1978;  // BOOL m_bResizeTracking
constexpr int kOffResizeBarOnTop          = 0x1980;  // BOOL m_bIsResizeBarOnTop
constexpr int kOffSizeMinResize           = 0x1988;  // CSize m_sizeMinResize
constexpr int kOffRectResize              = 0x1998;  // CRect m_rectResize
constexpr int kOffQuickCustomize          = 0x19a8;  // BOOL m_bQuickCusomize (retail spelling)
constexpr int kOffParentRibbonElement     = 0x19b8;  // CMFCRibbonBaseElement* m_pParentRibbonElement
constexpr int kOffConnectedFloaty         = 0x19c0;  // HWND m_hwndConnectedFloaty

static_assert(offsetof(PopupMenu, m_hWnd)          == kOffHWnd,                "CWnd::m_hWnd");
static_assert(offsetof(PopupMenu, m_pOwnerWnd)     == kOffMessageWnd,          "m_pMessageWnd");
static_assert(offsetof(PopupMenu, m_pParentButton) == kOffParentBtn,           "m_pParentBtn");
static_assert(offsetof(PopupMenu, m_nFadeX)        == kOffShown,               "m_bShown");
static_assert(offsetof(PopupMenu, m_bShowLogo)     == kOffLogoWidth,           "m_iLogoWidth");
static_assert(offsetof(PopupMenu, m_nLogoLocation) == kOffLogoLocation,        "m_nLogoLocation");
static_assert(offsetof(PopupMenu, m_bMenuSound)    == kOffAnimationIsDone,     "m_bAnimationIsDone");
static_assert(offsetof(PopupMenu, m_rcParent)      == kOffRectScrollUp,        "m_rectScrollUp");
static_assert(offsetof(PopupMenu, m_rcScreen)      == kOffRectScrollDn,        "m_rectScrollDn");
static_assert(offsetof(PopupMenu, m_nLogoHeight)   == kOffScrollMode,          "m_iScrollMode");
static_assert(offsetof(PopupMenu, m_nMenuBorder)   == kOffShadowSize,          "m_iShadowSize");
static_assert(offsetof(PopupMenu, m_pMenuBarFrame) == kOffWndShadow,           "m_pWndShadow");
static_assert(offsetof(PopupMenu, m_pToolTip)      == kOffTearOffTracking,     "m_bTearOffTracking");
static_assert(offsetof(PopupMenu, m_rcLastMenuBar) == kOffRectTearOffCaption,  "m_rectTearOffCaption");
static_assert(offsetof(PopupMenu, m_pDelayedPopup) == kOffResizeTracking,      "m_bResizeTracking");
static_assert(offsetof(PopupMenu, m_bCustomizing)  == kOffResizeBarOnTop,      "m_bIsResizeBarOnTop");
static_assert(offsetof(PopupMenu, m_rcScroll)      == kOffRectResize,          "m_rectResize");
static_assert(offsetof(PopupMenu, m_pMenuBarList)  == kOffQuickCustomize,      "m_bQuickCusomize");
static_assert(offsetof(PopupMenu, m_pMenuBar)      == kOffParentRibbonElement, "m_pParentRibbonElement");
static_assert(offsetof(PopupMenu, m_pParentFloaty) == kOffConnectedFloaty,     "m_hwndConnectedFloaty");
static_assert(sizeof(PopupMenu) == 0x19c8, "retail CMFCPopupMenu is 0x19c8 bytes");

template <class T> inline T& At(void* pThis, int off) {
    return *reinterpret_cast<T*>(static_cast<char*>(pThis) + off);
}
template <class T> inline const T& At(const void* pThis, int off) {
    return *reinterpret_cast<const T*>(static_cast<const char*>(pThis) + off);
}
inline HWND HWndOf(const void* pThis) { return At<HWND>(pThis, kOffHWnd); }
inline CWnd* AsWnd(void* pThis) { return static_cast<CWnd*>(static_cast<CMFCPopupMenu*>(pThis)); }
inline CFrameWnd* AsFrame(void* pThis) { return static_cast<CFrameWnd*>(static_cast<CMFCPopupMenu*>(pThis)); }

// CPoint passed BY VALUE is an 8-byte aggregate in a register under the MS x64
// ABI: x in the low dword, y in the high dword.
inline POINT UnpackPoint(long long v) {
    POINT pt;
    pt.x = static_cast<LONG>(static_cast<std::uint32_t>(v & 0xffffffffu));
    pt.y = static_cast<LONG>(static_cast<std::uint32_t>(static_cast<std::uint64_t>(v) >> 32));
    return pt;
}
inline long long PackPoint(POINT pt) {
    return static_cast<long long>((static_cast<std::uint64_t>(static_cast<std::uint32_t>(pt.y)) << 32) |
                                  static_cast<std::uint32_t>(pt.x));
}

// afxGlobalData, as CPaneDivider.cpp reads it: +0x000 is the one-time init gate
// every retail reader tests, +0x170 is HCURSOR m_hcurSizeAll (afxglobals.h
// order: m_hcurStretch +0x158, m_hcurStretchVert +0x160, m_hcurHand +0x168,
// m_hcurSizeAll +0x170).
constexpr int kGlobalDataInitGate  = 0x000;
constexpr int kGlobalDataCurSizeAll = 0x170;
} // namespace

// Class statics with storage in featurepack/menu/StaticData.cpp,
// featurepack/toolbar/StaticData.cpp and core/runtime/StaticData.cpp.  The
// retail addresses are the mfc140u ones read by the bodies below.
extern "C" UINT impl__m_AnimationType_CMFCPopupMenu__1W4ANIMATION_TYPE_1_A;
extern "C" BOOL impl__m_bMenuShadows_CMFCMenuBar__1HA;
extern "C" CSize* MS_ABI impl__Size_CMenuImages__SA_AVCSize__XZ(CSize*);
extern "C" void MS_ABI impl__SetActiveMenu_CDialogEx__IEAAXPEAVCMFCPopupMenu___Z(CDialogEx*, void*);
extern "C" void MS_ABI impl__SetActiveMenu_CMFCPropertyPage__IEAAXPEAVCMFCPopupMenu___Z(void*, void*);
extern "C" int MS_ABI impl__SetHot_CMFCToolBar__QEAAHPEAVCMFCToolBarButton___Z(CMFCToolBar*, CMFCToolBarButton*);
extern "C" void MS_ABI impl__SetDroppedDown_CMFCRibbonBaseElement__IEAAXPEAVCMFCPopupMenu___Z(
    CMFCRibbonBaseElement*, CMFCPopupMenu*);
extern CRuntimeClass classCMFCPropertyPage;
extern "C" std::uint32_t impl__m_AnimationSpeed_CMFCPopupMenu__1IA;                 // 0x1803b1b30
extern "C" std::int32_t  impl__m_bForceShadow_CMFCPopupMenu__1HA;                   // 0x1803b1b34
extern "C" void*         impl__m_pActivePopupMenu_CMFCPopupMenu__1PEAV1_EA;         // 0x1803be288
extern "C" void*         impl__m_pCurrent_CMFCRibbonMiniToolBar__1PEAV1_EA;         // 0x1803be2a8
extern "C" std::int32_t  impl__m_bCustomizeMode_CMFCToolBar__1HA;                   // 0x1803be35c
extern "C" std::int32_t  impl__m_bRecentlyUsedMenus_CMFCMenuBar__1HA;               // 0x1803b1b08
extern "C" std::int32_t  impl__m_bShowAllCommands_CMFCMenuBar__1HA;                // 0x1803be254
extern "C" std::int32_t  impl__m_bRecentlyUsedOld_CMFCCustomizeMenuButton__2HA;     // 0x1803be1d0
extern "C" void*         impl__m_pVisManager_CMFCVisualManager__1PEAV1_EA;          // 0x1803be3c0
extern "C" unsigned char impl__afxGlobalData__3UAFX_GLOBAL_DATA__A[720];            // 0x1803c1620

// Cross-file thunks.  Each was grepped to its definition; parameter lists are
// derived from the mangled names.
//   core/runtime/CObject.cpp        : IsKindOf
//   core/window/CWnd.cpp            : FromHandle, FromHandlePermanent, ShowWindow, SetWindowPos, OnNotify
//   core/window/Thunks.cpp          : Default, GetExStyle, ClientToScreen(RECT*), GetTopLevelParent
//   core/frame/Thunks.cpp           : CFrameWnd::OnSetCursor / OnSize
//   core/frame/CFrameWnd.cpp        : CFrameWnd::PreTranslateMessage
//   core/frame/CMiniFrameWnd.cpp    : CMiniFrameWnd::OnNcHitTest
//   core/gdi/CPaintDC.cpp           : CPaintDC ctor/dtor
//   core/runtime/AFX_GLOBAL_DATA.cpp: AFX_GLOBAL_DATA::Initialize
//   detail/MfcExceptionsSupport.cpp : AfxThrowInvalidArgException
//   featurepack/CMFC_misc_stubs.cpp : AFXGetParentFrame
//   featurepack/menu/RuntimeClasses.cpp / toolbar/RuntimeClasses.cpp : GetThisClass getters
//   featurepack/ribbon/CMFCRibbonBaseElement.cpp : GetParentWnd
//   featurepack/visualmanager/CMFCShadowWnd.cpp  : Repos
//   featurepack/CMFC_misc_stubs.cpp : AFXPlaySystemSound (::MessageBeep)
//   featurepack/toolbar/CMFCToolBarMenuButton.cpp : OnCancelMode
//   featurepack/ribbon/CMFCRibbonBaseElement.cpp : ClosePopupMenu
//   featurepack/toolbar/RuntimeClasses.cpp : CMFCToolBarMenuButton::GetThisClass
extern "C" int MS_ABI impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(const CObject* pThis, const CRuntimeClass* pClass);
extern "C" CWnd* MS_ABI impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(HWND hWnd);
extern "C" CWnd* MS_ABI impl__FromHandlePermanent_CWnd__SAPEAV1_PEAUHWND_____Z(HWND hWnd);
extern "C" int MS_ABI impl__ShowWindow_CWnd__QEAAHH_Z(CWnd* pThis, int nCmdShow);
extern "C" int MS_ABI impl__SetWindowPos_CWnd__QEAAHPEBV1_HHHHI_Z(
    CWnd* pThis, const CWnd* pWndInsertAfter, int x, int y, int cx, int cy, unsigned int nFlags);
extern "C" int MS_ABI impl__OnNotify_CWnd__MEAAH_K_JPEA_J_Z(CWnd* pThis, WPARAM wParam, LPARAM lParam, LRESULT* pResult);
extern "C" __int64 MS_ABI impl__Default_CWnd__IEAA_JXZ(CWnd* pThis);
extern "C" unsigned long MS_ABI impl__GetExStyle_CWnd__QEBAKXZ(const CWnd* pThis);
extern "C" void MS_ABI impl__ScreenToClient_CWnd__QEBAXPEAUtagRECT___Z(const CWnd* pThis, RECT* lpRect);
extern "C" int MS_ABI impl__DeleteObject_CGdiObject__QEAAHXZ(CGdiObject* pThis);
extern "C" void MS_ABI impl__ClientToScreen_CWnd__QEBAXPEAUtagRECT___Z(const CWnd* pThis, RECT* pRect);
extern "C" void* MS_ABI impl__GetTopLevelParent_CWnd__QEBAPEAV1_XZ(const CWnd* pThis);
extern "C" int MS_ABI impl__OnSetCursor_CFrameWnd__IEAAHPEAVCWnd__II_Z(CFrameWnd* pThis, CWnd* pWnd, unsigned int nHitTest, unsigned int message);
extern "C" void MS_ABI impl__OnSize_CFrameWnd__IEAAXIHH_Z(CFrameWnd* pThis, unsigned int nType, int cx, int cy);
extern "C" int MS_ABI impl__PreTranslateMessage_CFrameWnd__UEAAHPEAUtagMSG___Z(CFrameWnd* pThis, MSG* pMsg);
extern "C" __int64 MS_ABI impl__OnNcHitTest_CMiniFrameWnd__QEAA_JVCPoint___Z(void* pThis, long long point);
extern "C" CPaintDC* MS_ABI impl___0CPaintDC__QEAA_PEAVCWnd___Z(CPaintDC* pThis, CWnd* pWnd);
extern "C" void MS_ABI impl___1CPaintDC__UEAA_XZ(CPaintDC* pThis);
extern "C" void MS_ABI impl__Initialize_AFX_GLOBAL_DATA__QEAAXXZ(void* pThis);
extern "C" void MS_ABI impl__AfxThrowInvalidArgException__YAXXZ();
extern "C" CFrameWnd* MS_ABI impl__AFXGetParentFrame__YAPEAVCFrameWnd__PEBVCWnd___Z(const CWnd* pWnd);
extern "C" void* impl__g_pTopLevelFrame__3PEAVCFrameWnd__EA;
extern "C" void impl__ShowCommandMessageString_CMFCToolBar__MEAAXI_Z(CMFCToolBar*, UINT);
extern "C" LRESULT impl__AfxCallWndProc__YA_JPEAVCWnd__PEAUHWND____I_K_J_Z(CWnd*, HWND, UINT, WPARAM, LPARAM);
extern "C" CMFCToolBarImages impl__m_Images_CMFCToolBar__1VCMFCToolBarImages__A;
extern "C" CMFCToolBarImages impl__m_MenuImages_CMFCToolBar__1VCMFCToolBarImages__A;
extern "C" openmfc::detail::ButtonIndexMap impl__m_DefaultImages_CMFCToolBar__1V__CMap_IIHH__A;
extern "C" BOOL MS_ABI impl__FindDefaultAccelerator_CKeyboardManager__SAHIAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__PEAVCFrameWnd__H_Z(
    UINT, CString*, CFrameWnd*, BOOL);
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCToolBar__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCPopupMenuBar__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCPopupMenu__SAPEAUCRuntimeClass__XZ();
extern "C" void* MS_ABI impl__GetParentWnd_CMFCRibbonBaseElement__UEBAPEAVCWnd__XZ(const void* pElem);
extern "C" void MS_ABI impl__Repos_CMFCShadowWnd__AEAAXXZ(void* pShadow);
extern "C" void MS_ABI impl__AFXPlaySystemSound__YAXH_Z(int nSound);
extern "C" void MS_ABI impl__PostNcDestroy_CMFCPopupMenu__MEAAXXZ(void* pThis);
extern "C" void MS_ABI impl__ClosePopupMenu_CMFCRibbonBaseElement__UEAAXXZ(CMFCRibbonBaseElement* pElem);
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCToolBarMenuButton__SAPEAUCRuntimeClass__XZ();

// Exports of this class defined elsewhere in THIS file and called by the bodies
// below (retail reaches most of them through vtable slots; see each call site).
extern "C" int MS_ABI impl__IsScrollUpAvailable_CMFCPopupMenu__MEAAHXZ(void* pThis);
extern "C" int MS_ABI impl__IsScrollDnAvailable_CMFCPopupMenu__MEAAHXZ(void* pThis);
extern "C" void MS_ABI impl__DoPaint_CMFCPopupMenu__MEAAXPEAVCDC___Z(void* pThis, CDC* pDC);
extern "C" void MS_ABI impl__DrawFade_CMFCPopupMenu__MEAAXPEAVCDC___Z(void* pThis, CDC* pDC);
extern "C" int MS_ABI impl__GetBorderSize_CMFCPopupMenu__MEBAHXZ(const void* pThis);
extern "C" void* MS_ABI impl__GetParentPopupMenu_CMFCPopupMenu__QEBAPEAV1_XZ(const void* pThis);
extern "C" int MS_ABI impl__TearOff_CMFCPopupMenu__MEAAHVCPoint___Z(void* pThis, long long point);
extern "C" int MS_ABI impl__StartResize_CMFCPopupMenu__IEAAHXZ(void* pThis);
extern "C" void MS_ABI impl__OnVScroll_CMFCPopupMenu__IEAAXIIPEAVCScrollBar___Z(
    void* pThis, unsigned int nSBCode, unsigned int nPos, CScrollBar* pScrollBar);
extern "C" void MS_ABI impl__OnMouseMove_CMFCPopupMenu__IEAAXIVCPoint___Z(void* pThis, unsigned int nFlags, long long point);
extern "C" void MS_ABI impl__UpdateShadow_CMFCPopupMenu__QEAAXPEAUtagRECT___Z(void* pThis, RECT* lprectScreen);
extern "C" int MS_ABI impl__InitMenuBar_CMFCPopupMenu__MEAAHXZ(void* pThis);
extern "C" void MS_ABI impl__CloseContextMenu_CMFCToolBarsMenuPropertyPage__QEAAXPEAVCMFCPopupMenu___Z(void*, void*);
extern "C" int MS_ABI impl__AdjustScroll_CMFCPopupMenu__IEAAHH_Z(void* pThis, int bForceMenuBarResize);
extern "C" void MS_ABI impl__SetScrollBar_CMFCPopupMenu__IEAAXXZ(void* pThis);
extern "C" void MS_ABI impl__UpdateBottomWindows_CMFCPopupMenu__IEAAXH_Z(void* pThis, int bCheckOnly);

namespace {
// The afxGlobalData init gate, exactly as every retail reader inlines it:
//     if (afxGlobalData.<+0> == 0) { afxGlobalData.Initialize(); afxGlobalData.<+0> = 1; }
inline void EnsureGlobalDataInitialized() {
    int gate = 0;
    std::memcpy(&gate, impl__afxGlobalData__3UAFX_GLOBAL_DATA__A + kGlobalDataInitGate, sizeof gate);
    if (gate == 0) {
        impl__Initialize_AFX_GLOBAL_DATA__QEAAXXZ(impl__afxGlobalData__3UAFX_GLOBAL_DATA__A);
        const int one = 1;
        std::memcpy(impl__afxGlobalData__3UAFX_GLOBAL_DATA__A + kGlobalDataInitGate, &one, sizeof one);
    }
}
inline HCURSOR GlobalDataCursor(int off) {
    HCURSOR h = nullptr;
    std::memcpy(&h, impl__afxGlobalData__3UAFX_GLOBAL_DATA__A + off, sizeof h);
    return h;
}
inline void SetGlobalDataCursor(int off, HCURSOR h) {
    std::memcpy(impl__afxGlobalData__3UAFX_GLOBAL_DATA__A + off, &h, sizeof h);
}

} // namespace

























extern "C" void MS_ABI impl__RecalcLayout_CMFCPopupMenu__UEAAXH_Z(void*, int);
extern "C" int impl__m_nMinWidth_CMFCPopupMenu__1HA;
extern "C" void MS_ABI impl__OnPaint_CMFCPopupMenu__IEAAXXZ(void*);
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_COleIPFrameWndEx__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_COleDocIPFrameWndEx__SAPEAUCRuntimeClass__XZ();

namespace {
void PaintPopup(CMFCPopupMenu& popup, const PopupMenuState& state, HDC hdc, const RECT& bounds, bool frame = true);
bool CreatePopupBar(CMFCPopupMenu& popup);
bool PaintAnimatedPopup(CMFCPopupMenu& popup, CDC& dc);
CRect TakeLogoArea(const CMFCPopupMenu& popup, RECT& client, int border = 0) {
    CRect logo(client);
    if (popup.m_iLogoWidth <= 0) return CRect();
    const int size = popup.m_iLogoWidth + border;
    switch (popup.m_nLogoLocation) {
    case 0: client.left = logo.right = (std::min)(client.right, client.left + size); break;
    case 1: client.right = logo.left = (std::max)(client.left, client.right - size); break;
    case 2: client.top = logo.bottom = (std::min)(client.bottom, client.top + size); break;
    case 3: client.bottom = logo.top = (std::max)(client.top, client.bottom - size); break;
    default: return CRect();
    }
    return logo;
}

void RelayoutPopup(CMFCPopupMenu* popup, PopupMenuState& state);
void BindPopupItems(CMFCPopupMenu& popup, const PopupMenuState& state);
bool UpdatePopupViewport(HWND window, PopupMenuState& state, bool force);
UINT PopupResizeHit(const PopupMenuState& state, POINT client);
bool BeginPopupResize(CMFCPopupMenu& popup, POINT screen, UINT hit);
UINT PopupResizeHitAtScreen(const CMFCPopupMenu& popup, POINT screen);
CPane* CreateTearOffBar(CMFCPopupMenu& popup, CFrameWnd& frame, UINT id, const wchar_t* title);
bool TearOffPopup(CMFCPopupMenu& popup, POINT screen, bool drag);
}

// Symbol: ?AdjustScroll@CMFCPopupMenu@@IEAAHH@Z
extern "C" int MS_ABI impl__AdjustScroll_CMFCPopupMenu__IEAAHH_Z(
    void* pThis, int bForceMenuBarResize)
{
    auto* popup = static_cast<CMFCPopupMenu*>(pThis);
    if (!HasManagedPopupWindow(popup)) return FALSE;
    return UpdatePopupViewport(popup->GetSafeHwnd(), g_popupMenuStates.at(popup), bForceMenuBarResize != FALSE);
}

bool openmfc::detail::mfccore::HasManagedPopupWindow(const CMFCPopupMenu* popup) {
    return popup && g_popupMenuStates.find(popup) != g_popupMenuStates.end() && ::IsWindow(popup->GetSafeHwnd());
}

// Symbol: ?CheckArea@CMFCPopupMenu@@QEBA?AW4MENUAREA_TYPE@1@AEBVCPoint@@@Z
extern "C" int MS_ABI impl__CheckArea_CMFCPopupMenu__QEBA_AW4MENUAREA_TYPE_1_AEBVCPoint___Z(
    const void* pThis, const CPoint& ptScreen)
{
    const auto* popup = static_cast<const CMFCPopupMenu*>(pThis);
    POINT point = ptScreen;
    RECT client{};
    if (!popup || !::GetClientRect(popup->GetSafeHwnd(), &client) ||
        !::ScreenToClient(popup->GetSafeHwnd(), &point) || !::PtInRect(&client, point)) return 4;
    if (TakeLogoArea(*popup, client).PtInRect(point)) return 3;
    if (point.x >= client.right - popup->m_iShadowSize) return 1;
    if (point.y >= client.bottom - popup->m_iShadowSize) return 2;
    return popup->m_rectTearOffCaption.PtInRect(point) ? 5 : 0;
}
// Retail (RVA 0xb80f0, mfc140u): walks the menu bar's button list and closes every
// delayed sub-menu through the per-button vslot-0xc0.  The list/vslot are not
// modeled.
// Symbol: ?CollapseSubmenus@CMFCPopupMenu@@IEAAXXZ
extern "C" void MS_ABI impl__CollapseSubmenus_CMFCPopupMenu__IEAAXXZ(void* pThis)
{
    if (!pThis) return;
    const auto it = g_popupMenuStates.find(static_cast<const CMFCPopupMenu*>(pThis));
    if (it != g_popupMenuStates.end() && it->second.childPopup) it->second.childPopup->CloseMenu();
}
// Symbol: ?CreateTearOffBar@CMFCPopupMenu@@MEAAPEAVCPane@@PEAVCFrameWnd@@IPEB_W@Z
extern "C" CPane* MS_ABI impl__CreateTearOffBar_CMFCPopupMenu__MEAAPEAVCPane__PEAVCFrameWnd__IPEB_W_Z(
    void* pThis, CFrameWnd* frame, UINT id, const wchar_t* title)
{
    return pThis && frame ? CreateTearOffBar(*static_cast<CMFCPopupMenu*>(pThis), *frame, id, title) : nullptr;
}

// Symbol: ?DoPaint@CMFCPopupMenu@@MEAAXPEAVCDC@@@Z
extern "C" void MS_ABI impl__DoPaint_CMFCPopupMenu__MEAAXPEAVCDC___Z(
    void* pThis, CDC* pDC)
{
    auto* popup = static_cast<CMFCPopupMenu*>(pThis);
    auto it = g_popupMenuStates.find(popup);
    RECT client{};
    if (it != g_popupMenuStates.end() && pDC && pDC->GetSafeHdc() &&
        ::GetClientRect(popup->GetSafeHwnd(), &client))
        PaintPopup(*popup, it->second, pDC->GetSafeHdc(), client);
}
// Symbol: ?DrawFade@CMFCPopupMenu@@MEAAXPEAVCDC@@@Z
extern "C" void MS_ABI impl__DrawFade_CMFCPopupMenu__MEAAXPEAVCDC___Z(
    void* pThis, CDC* pDC)
{
    auto* popup = static_cast<CMFCPopupMenu*>(pThis);
    if (!popup || !pDC || !pDC->GetSafeHdc()) return;
    if (!PaintAnimatedPopup(*popup, *pDC))
        openmfc::detail::Virtual<125>(impl__DoPaint_CMFCPopupMenu__MEAAXPEAVCDC___Z)(popup, pDC);
}
// Symbol: ?EnableMenuLogo@CMFCPopupMenu@@QEAAXHW4LOGO_LOCATION@1@@Z
extern "C" void MS_ABI impl__EnableMenuLogo_CMFCPopupMenu__QEAAXHW4LOGO_LOCATION_1__Z(
    void* pThis, int logoWidth, int location)
{
    auto* popup = static_cast<CMFCPopupMenu*>(pThis);
    if (!popup) return;
    popup->m_iLogoWidth = logoWidth;
    popup->m_nLogoLocation = location;
    openmfc::detail::sdk::Callback(popup, 0x300, impl__RecalcLayout_CMFCPopupMenu__UEAAXH_Z)(popup, TRUE);
}
// Retail (RVA 0xbb990, mfc140u), fully transcribed:
//     if (CMFCRibbonMiniToolBar::m_pCurrent == NULL) return NULL;          // 0x3be2a8
//     for (CMFCPopupMenu* p = m_pActivePopupMenu; p != NULL;              // 0x3be288
//          p = p->GetParentPopupMenu()) {                                  // 0xb7550
//         if (CWnd::FromHandlePermanent(p->m_hWnd) != NULL                 // 0x28adc0
//             && p->m_hwndConnectedFloaty != NULL)                         // +0x19c0
//             return p;
//     }
//     return NULL;
// (Both globals resolve through the mfc140u export table: 0x3be2a8 is
// ?m_pCurrent@CMFCRibbonMiniToolBar@@ and 0x3be288 is
// ?m_pActivePopupMenu@CMFCPopupMenu@@, not a "torn-off menu" pointer.)
// Symbol: ?FindMenuWithConnectedFloaty@CMFCPopupMenu@@KAPEAV1@XZ
extern "C" void* MS_ABI impl__FindMenuWithConnectedFloaty_CMFCPopupMenu__KAPEAV1_XZ()
{
    if (impl__m_pCurrent_CMFCRibbonMiniToolBar__1PEAV1_EA == nullptr) return nullptr;
    for (void* p = impl__m_pActivePopupMenu_CMFCPopupMenu__1PEAV1_EA; p != nullptr;
         p = impl__GetParentPopupMenu_CMFCPopupMenu__QEBAPEAV1_XZ(p)) {
        if (impl__FromHandlePermanent_CWnd__SAPEAV1_PEAUHWND_____Z(HWndOf(p)) != nullptr &&
            At<HWND>(p, kOffConnectedFloaty) != nullptr) {
            return p;
        }
    }
    return nullptr;
}
// Symbol: ?GetBorderSize@CMFCPopupMenu@@MEBAHXZ
extern "C" int MS_ABI impl__GetBorderSize_CMFCPopupMenu__MEBAHXZ(const void* pThis)
{
    (void)pThis;
    auto* manager = CMFCVisualManager::GetInstance();
    return manager ? manager->GetMenuBorderSize() : 0;
}
// mfc140u 0xbb3a0 uses the toolbar button, or the ribbon element when
// the popup originated in the ribbon.
// Symbol: ?GetParentArea@CMFCPopupMenu@@UEAAPEAVCWnd@@AEAVCRect@@@Z
extern "C" CWnd* MS_ABI impl__GetParentArea_CMFCPopupMenu__UEAAPEAVCWnd__AEAVCRect___Z(
    void* pThis, CRect& rectArea)
{
    auto* popup = static_cast<CMFCPopupMenu*>(pThis);
    if (!popup) return nullptr;
    if (auto* button = popup->m_pParentBtn) {
        if (button->m_pWndParent) rectArea = button->m_rect;
        return button->m_pWndParent;
    }
    auto* element = popup->m_pParentRibbonElement;
    if (!element) return nullptr;
    namespace rs = openmfc::ribbon_side;
    const bool internal = rs::IsOwnObject(element);
    auto* parent = internal
        ? static_cast<CWnd*>(openmfc::detail::Virtual<43>(impl__GetParentWnd_CMFCRibbonBaseElement__UEBAPEAVCWnd__XZ)(element))
        : rs::VSlot<CWnd* (*)(CMFCRibbonBaseElement*)>(element, 0x158)(element);
    if (parent) rectArea = (internal || rs::Find(element)) ? rs::Rect(element) : At<RECT>(element, 0xc8);
    return parent;
}
// Retail (RVA 0xb7550, mfc140u), fully transcribed:
//     CWnd* pWnd;
//     if (m_pParentBtn != NULL) {                                          // +0x228
//         pWnd = m_pParentBtn->m_pWndParent;                               // +0x80
//     } else {
//         if (m_pParentRibbonElement == NULL) return NULL;                 // +0x19b8
//         pWnd = m_pParentRibbonElement->GetParentWnd();                   // vslot 0x158 (vtable 0x1802dc5c0 slot 43)
//     }
//     if (pWnd == NULL || !pWnd->IsKindOf(RUNTIME_CLASS(CMFCPopupMenuBar))) return NULL;   // 0x234cf0, RTC 0x1803b1478 "CMFCPopupMenuBar"
//     CFrameWnd* pFrame = AFXGetParentFrame(pWnd);                         // 0x6bd00
//     if (pFrame == NULL || !pFrame->IsKindOf(RUNTIME_CLASS(CMFCPopupMenu))) return NULL;  // RTC 0x1803b1448 "CMFCPopupMenu"
//     return pFrame;
// Symbol: ?GetParentPopupMenu@CMFCPopupMenu@@QEBAPEAV1@XZ
extern "C" void* MS_ABI impl__GetParentPopupMenu_CMFCPopupMenu__QEBAPEAV1_XZ(
    const void* pThis)
{
    if (!pThis) return nullptr;
    const auto state = g_popupMenuStates.find(static_cast<const CMFCPopupMenu*>(pThis));
    if (state != g_popupMenuStates.end() && state->second.parentPopup) return state->second.parentPopup;
    CWnd* pWnd = nullptr;
    const CMFCToolBarButton* pBtn = At<const CMFCToolBarButton*>(pThis, kOffParentBtn);
    if (pBtn) {
        pWnd = pBtn->m_pWndParent;
    } else {
        const void* pElem = At<const void*>(pThis, kOffParentRibbonElement);
        if (!pElem) return nullptr;
        pWnd = static_cast<CWnd*>(openmfc::detail::sdk::Callback(
            pElem, 0x158, impl__GetParentWnd_CMFCRibbonBaseElement__UEBAPEAVCWnd__XZ)(pElem));
    }
    if (!pWnd) return nullptr;
    if (!impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(pWnd, impl__GetThisClass_CMFCPopupMenuBar__SAPEAUCRuntimeClass__XZ()))
        return nullptr;
    CFrameWnd* pFrame = impl__AFXGetParentFrame__YAPEAVCFrameWnd__PEBVCWnd___Z(pWnd);
    if (!pFrame) return nullptr;
    if (!impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(pFrame, impl__GetThisClass_CMFCPopupMenu__SAPEAUCRuntimeClass__XZ()))
        return nullptr;
    return pFrame;
}
// Retail (RVA 0xb75f0, mfc140u), fully transcribed:
//     if (m_pParentBtn == NULL) return NULL;                               // +0x228
//     CWnd* pWnd = m_pParentBtn->m_pWndParent;                             // +0x80
//     if (pWnd == NULL || !pWnd->IsKindOf(RUNTIME_CLASS(CMFCToolBar))) return NULL;   // 0x234cf0, RTC 0x1803b15f8 "CMFCToolBar"
//     return (CMFCToolBar*)pWnd;
// Symbol: ?GetParentToolBar@CMFCPopupMenu@@QEBAPEAVCMFCToolBar@@XZ
extern "C" CMFCToolBar* MS_ABI impl__GetParentToolBar_CMFCPopupMenu__QEBAPEAVCMFCToolBar__XZ(
    const void* pThis)
{
    if (!pThis) return nullptr;
    const CMFCToolBarButton* pBtn = At<const CMFCToolBarButton*>(pThis, kOffParentBtn);
    if (!pBtn) return nullptr;
    CWnd* pWnd = pBtn->m_pWndParent;
    if (!pWnd) return nullptr;
    if (!impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(pWnd, impl__GetThisClass_CMFCToolBar__SAPEAUCRuntimeClass__XZ()))
        return nullptr;
    return static_cast<CMFCToolBar*>(pWnd);
}
// Symbol: ?InitMenuBar@CMFCPopupMenu@@MEAAHXZ
extern "C" int MS_ABI impl__InitMenuBar_CMFCPopupMenu__MEAAHXZ(void* pThis)
{
    auto* popup = static_cast<CMFCPopupMenu*>(pThis);
    if (!popup) return FALSE;
    const auto entry = g_popupMenuStates.find(popup);
    if (entry != g_popupMenuStates.end() && entry->second.creating && !entry->second.items.empty()) {
        BindPopupItems(*popup, entry->second);   // the items came with the menu
        return TRUE;
    }
    return ReloadPopupItems(*popup, popup->m_hMenu, true);
}
// mfc140u 0xb4fa0. Global colors, accessibility and system animation
// preferences are populated in AFX_GLOBAL_DATA::Initialize.
// Symbol: ?Initialize@CMFCPopupMenu@@IEAAXXZ
extern "C" void MS_ABI impl__Initialize_CMFCPopupMenu__IEAAXXZ(void* pThis)
{
    if (!pThis) return;
    auto& popup = *static_cast<CMFCPopupMenu*>(pThis);
    auto* data = impl__afxGlobalData__3UAFX_GLOBAL_DATA__A;
    if (!At<int>(data, kGlobalDataInitGate)) {
        impl__Initialize_AFX_GLOBAL_DATA__QEAAXXZ(data);
        At<int>(data, kGlobalDataInitGate) = 1;
    }
    if (At<BOOL>(data, 0x278)) popup.EnableActiveAccessibility();
    auto& animation = impl__m_AnimationType_CMFCPopupMenu__1W4ANIMATION_TYPE_1_A;
    const auto bits = At<int>(data, 0x288);
    if (At<BOOL>(data, 0x25c) || (animation == 3 && bits <= 8)) animation = 0;
    auto* visual = CMFCVisualManager::GetInstance();
    CSize arrow;
    impl__Size_CMenuImages__SA_AVCSize__XZ(&arrow);
    const int margin = visual && visual->IsKindOf(RUNTIME_CLASS(CMFCVisualManagerOfficeXP)) ? 3 : 2;
    popup.m_hMenu = nullptr;
    popup.m_ptLocation = popup.m_ptLocationInitial = CPoint();
    popup.m_bAutoDestroyParent = popup.m_bAutoDestroy = TRUE;
    popup.m_pParentBtn = nullptr;
    popup.m_FinalSize = popup.m_AnimSize = CSize();
    popup.m_nMenuBarHeight = 0;
    popup.m_bDisableAnimation = popup.m_bScrollable = popup.m_bShowScrollBar = FALSE;
    popup.m_bShown = popup.m_bTobeDstroyed = FALSE;
    popup.m_bAnimationIsDone = animation == 0 || (animation == 999 && !At<BOOL>(data, 0x26c));
    popup.m_nMaxHeight = popup.m_iMaxWidth = -1;
    popup.m_iLogoWidth = popup.m_nLogoLocation = popup.m_iScrollMode = popup.m_iFadePercent = 0;
    popup.m_rectScrollUp.SetRectEmpty();
    popup.m_rectScrollDn.SetRectEmpty();
    popup.m_iScrollBtnHeight = arrow.cy + 2 * margin;
    popup.m_bIsAnimRight = popup.m_bIsAnimDown = TRUE;
    popup.m_iShadowSize = visual && impl__m_bMenuShadows_CMFCMenuBar__1HA &&
        !impl__m_bCustomizeMode_CMFCToolBar__1HA && bits > 8 ? visual->GetMenuShadowDepth() : 0;
    popup.m_rectTearOffCaption.SetRectEmpty();
    popup.m_rectResize.SetRectEmpty();
    popup.m_bTearOffTracking = popup.m_bIsTearOffCaptionActive = FALSE;
    popup.m_DropDirection = 0;
    popup.m_pMessageWnd = nullptr;
    popup.m_bTrackMode = popup.m_bRightAlign = FALSE;
    popup.m_bQuickCusomize = popup.m_bEscClose = FALSE;
    popup.m_QuickType = 2;
    popup.m_pParentRibbonElement = nullptr;
    popup.m_hwndConnectedFloaty = nullptr;
    popup.m_nLastCommandID = 0;
    popup.m_bIsResizable = popup.m_bResizeTracking = popup.m_bWasResized = FALSE;
    popup.m_sizeMinResize = popup.m_sizeCurrent = CSize();
    popup.m_bIsResizeBarOnTop = popup.m_bHasBeenResized = FALSE;
    popup.m_pWndShadow = nullptr;
}
// Symbol: ?IsScrollDnAvailable@CMFCPopupMenu@@MEAAHXZ
extern "C" int MS_ABI impl__IsScrollDnAvailable_CMFCPopupMenu__MEAAHXZ(void* pThis)
{
    const auto* popup = static_cast<const CMFCPopupMenu*>(pThis);
    if (!HasManagedPopupWindow(popup)) return FALSE;
    const auto& state = g_popupMenuStates.at(popup);
    return state.scrollOffset < state.maxScrollOffset;
}

// Symbol: ?IsScrollUpAvailable@CMFCPopupMenu@@MEAAHXZ
extern "C" int MS_ABI impl__IsScrollUpAvailable_CMFCPopupMenu__MEAAHXZ(void* pThis)
{
    const auto* popup = static_cast<const CMFCPopupMenu*>(pThis);
    return HasManagedPopupWindow(popup) && g_popupMenuStates.at(popup).scrollOffset > 0;
}

// Symbol: ?NotifyParentDlg@CMFCPopupMenu@@IEAAHH@Z
extern "C" int MS_ABI impl__NotifyParentDlg_CMFCPopupMenu__IEAAHH_Z(
    void* pThis, int bMsgWhat)
{
    auto* popup = static_cast<CMFCPopupMenu*>(pThis);
    if (!popup || !popup->m_pMessageWnd ||
        (!bMsgWhat && impl__m_pActivePopupMenu_CMFCPopupMenu__1PEAV1_EA != popup)) return FALSE;
    CWnd* owner = popup->m_pMessageWnd;
    if (owner->IsKindOf(RUNTIME_CLASS(CDialogEx))) {
        impl__SetActiveMenu_CDialogEx__IEAAXPEAVCMFCPopupMenu___Z(
            static_cast<CDialogEx*>(owner), bMsgWhat ? popup : nullptr);
    } else if (owner->IsKindOf(&classCMFCPropertyPage)) {
        impl__SetActiveMenu_CMFCPropertyPage__IEAAXPEAVCMFCPopupMenu___Z(
            owner, bMsgWhat ? popup : nullptr);
    } else return FALSE;
    return TRUE;
}
// Symbol: ?OnActivateApp@CMFCPopupMenu@@IEAAXHK@Z
extern "C" void MS_ABI impl__OnActivateApp_CMFCPopupMenu__IEAAXHK_Z(
    void* pThis, int bActive, unsigned long dwThreadID)
{
    (void)dwThreadID;
    auto* popup = static_cast<CMFCPopupMenu*>(pThis);
    if (!popup || bActive || impl__m_bCustomizeMode_CMFCToolBar__1HA || Bar(*popup).m_bInCommand)
        return;
    if (popup->m_bTrackMode) popup->m_bTobeDstroyed = TRUE;
    ::PostMessageW(popup->GetSafeHwnd(), WM_CLOSE, 0, 0);
}
// Retail (RVA 0xb9740):
//     if (CFrameWnd::OnCmdMsg(this, nID, nCode, pExtra, pHandlerInfo))
//         return TRUE;
//     pParent = this->+0x1f8;
//     if (pParent) return pParent->vtable[0x28](pParent, nID, nCode, pExtra,
//                                               pHandlerInfo);  // OnCmdMsg slot 5
//     return FALSE;
// Symbol: ?OnCmdMsg@CMFCPopupMenu@@UEAAHIHPEAXPEAUAFX_CMDHANDLERINFO@@@Z
extern "C" int MS_ABI impl__OnCmdMsg_CMFCPopupMenu__UEAAHIHPEAXPEAUAFX_CMDHANDLERINFO___Z(
    void* pThis, unsigned int nID, int nCode, void* pExtra, void* pHandlerInfo)
{
    if (!pThis) return 0;

    if (impl__OnCmdMsg_CFrameWnd__UEAAHIHPEAXPEAUAFX_CMDHANDLERINFO___Z(
            pThis, nID, nCode, pExtra, pHandlerInfo)) {
        return TRUE;
    }

    void* pParent = *reinterpret_cast<void**>(static_cast<char*>(pThis) + 0x1f8);
    if (pParent) {
        void** vtbl = *reinterpret_cast<void***>(pParent);
        OnCmdMsgFn fn = reinterpret_cast<OnCmdMsgFn>(vtbl[VT_ONCMDMSG_SLOT]);
        return fn(pParent, nID, nCode, pExtra, pHandlerInfo);
    }
    return FALSE;
}
// Symbol: ?OnCreate@CMFCPopupMenu@@IEAAHPEAUtagCREATESTRUCTW@@@Z
extern "C" int MS_ABI impl__OnCreate_CMFCPopupMenu__IEAAHPEAUtagCREATESTRUCTW___Z(
    void* pThis, CREATESTRUCTW* lpCreateStruct)
{
    auto* popup = static_cast<CMFCPopupMenu*>(pThis);
    if (!popup || !lpCreateStruct) return -1;
    // Our window class passes the popup itself via lpCreateParams. A caller
    // using the MFC creation path passes the usual frame create context.
    auto* context = lpCreateStruct->lpCreateParams == popup ? nullptr :
        static_cast<CCreateContext*>(lpCreateStruct->lpCreateParams);
    if (impl__OnCreateHelper_CFrameWnd__IEAAHPEAUtagCREATESTRUCTW__PEAUCCreateContext___Z(
            popup, lpCreateStruct, context) == -1) return -1;
    return CreatePopupBar(*popup) ? 0 : -1;
}
// Symbol: ?OnDestroy@CMFCPopupMenu@@IEAAXXZ
extern "C" void MS_ABI impl__OnDestroy_CMFCPopupMenu__IEAAXXZ(void* pThis)
{
    auto* popup = static_cast<CMFCPopupMenu*>(pThis);
    if (!popup) return;
    auto it = g_popupMenuStates.find(popup);
    if (it != g_popupMenuStates.end() && it->second.childPopup) it->second.childPopup->CloseMenu();
    if (popup->m_pMenuCustomizationPage)
        impl__CloseContextMenu_CMFCToolBarsMenuPropertyPage__QEAAXPEAVCMFCPopupMenu___Z(
            popup->m_pMenuCustomizationPage, popup);
    openmfc::detail::menu::Frame(*popup).Closed(*popup);
    impl__NotifyParentDlg_CMFCPopupMenu__IEAAHH_Z(popup, FALSE);
    Bar(*popup).m_iHighlighted = -1;
    popup->m_bShown = FALSE;
}
// Symbol: ?ActivatePopupMenu@CMFCPopupMenu@@SAHPEAVCFrameWnd@@PEAV1@@Z
extern "C" int MS_ABI impl__ActivatePopupMenu_CMFCPopupMenu__SAHPEAVCFrameWnd__PEAV1__Z(CFrameWnd* pTopFrame, CMFCPopupMenu* pPopupMenu) {
    return CMFCPopupMenu::ActivatePopupMenu(pTopFrame, pPopupMenu);
}
// Symbol: ?GetSafeActivePopupMenu@CMFCPopupMenu@@SAPEAV1@XZ
extern "C" CMFCPopupMenu* MS_ABI impl__GetSafeActivePopupMenu_CMFCPopupMenu__SAPEAV1_XZ() {
    return CMFCPopupMenu::GetSafeActivePopupMenu();
}
// Symbol: ?GetMenuItemCount@CMFCPopupMenu@@QEBAHXZ
extern "C" int MS_ABI impl__GetMenuItemCount_CMFCPopupMenu__QEBAHXZ(const CMFCPopupMenu* pThis) {
    return pThis ? pThis->GetMenuItemCount() : 0;
}
// Symbol: ?GetMenuItem@CMFCPopupMenu@@QEBAPEAVCMFCToolBarMenuButton@@H@Z
extern "C" CMFCToolBarMenuButton* MS_ABI impl__GetMenuItem_CMFCPopupMenu__QEBAPEAVCMFCToolBarMenuButton__H_Z(const CMFCPopupMenu* pThis, int nIndex) {
    return pThis ? pThis->GetMenuItem(nIndex) : nullptr;
}
// Symbol: ?GetSelItem@CMFCPopupMenu@@QEAAPEAVCMFCToolBarMenuButton@@XZ
extern "C" CMFCToolBarMenuButton* MS_ABI impl__GetSelItem_CMFCPopupMenu__QEAAPEAVCMFCToolBarMenuButton__XZ(CMFCPopupMenu* pThis) {
    return pThis ? pThis->GetSelItem() : nullptr;
}
// Symbol: ?FindSubItemByCommand@CMFCPopupMenu@@QEBAPEAVCMFCToolBarMenuButton@@I@Z
extern "C" CMFCToolBarMenuButton* MS_ABI impl__FindSubItemByCommand_CMFCPopupMenu__QEBAPEAVCMFCToolBarMenuButton__I_Z(const CMFCPopupMenu* pThis, unsigned int uiCmd) {
    return pThis ? pThis->FindSubItemByCommand(uiCmd) : nullptr;
}
// Symbol: ?InsertItem@CMFCPopupMenu@@QEAAHAEBVCMFCToolBarMenuButton@@H@Z
extern "C" int MS_ABI impl__InsertItem_CMFCPopupMenu__QEAAHAEBVCMFCToolBarMenuButton__H_Z(CMFCPopupMenu* pThis, const CMFCToolBarMenuButton* pButton, int iInsertAt) {
    return (pThis && pButton) ? pThis->InsertItem(*pButton, iInsertAt) : FALSE;
}
// Symbol: ?InsertSeparator@CMFCPopupMenu@@QEAAHH@Z
extern "C" int MS_ABI impl__InsertSeparator_CMFCPopupMenu__QEAAHH_Z(CMFCPopupMenu* pThis, int iInsertAt) {
    return pThis ? pThis->InsertSeparator(iInsertAt) : FALSE;
}
// Symbol: ?CloseMenu@CMFCPopupMenu@@QEAAXH@Z
extern "C" void MS_ABI impl__CloseMenu_CMFCPopupMenu__QEAAXH_Z(CMFCPopupMenu* pThis, int bSetFocusToBar) {
    if (pThis) pThis->CloseMenu(bSetFocusToBar);
}
// Symbol: ?EnableResize@CMFCPopupMenu@@QEAAXVCSize@@@Z
extern "C" void MS_ABI impl__EnableResize_CMFCPopupMenu__QEAAXVCSize___Z(CMFCPopupMenu* pThis, CSize sizeMinResize) {
    if (pThis) pThis->EnableResize(sizeMinResize);
}
// Symbol: ?EnableVertResize@CMFCPopupMenu@@QEAAXH@Z
extern "C" void MS_ABI impl__EnableVertResize_CMFCPopupMenu__QEAAXH_Z(CMFCPopupMenu* pThis, int nMinResize) {
    if (pThis) pThis->EnableVertResize(nMinResize);
}
// Symbol: ?HideRarelyUsedCommands@CMFCPopupMenu@@QEBAHXZ
extern "C" int MS_ABI impl__HideRarelyUsedCommands_CMFCPopupMenu__QEBAHXZ(const CMFCPopupMenu* pThis) {
    return pThis ? pThis->HideRarelyUsedCommands() : FALSE;
}
namespace {
constexpr wchar_t kPopupWindowClass[] = L"OpenMFC.FeaturePopupMenu";
constexpr UINT_PTR kOpenSubmenuTimer = 1;
constexpr UINT_PTR kPopupScrollTimer = 0xec16;
constexpr UINT_PTR kPopupAnimationTimer = 0xec15;
extern "C" int MS_ABI impl__DropDownMenu_CMFCToolBar__IEAAHPEAVCMFCToolBarButton___Z(CMFCToolBar*, CMFCToolBarButton*);
extern "C" void MS_ABI impl__Deactivate_CMFCToolBar__UEAAXXZ(CMFCToolBar*);
extern "C" void MS_ABI impl__RestoreFocus_CMFCToolBar__UEAAXXZ(CMFCToolBar*);
constexpr DWORD kPopupStyle = WS_POPUP | WS_BORDER;
constexpr DWORD kPopupExStyle = WS_EX_TOOLWINDOW;
constexpr int kTearOffGripHeight = 12;

extern "C" CMenuHash impl__afxMenuHash__3VCMenuHash__A;
extern "C" int MS_ABI impl__InsertButton_CMFCToolBar__MEAAHPEAVCMFCToolBarButton__H_Z(
    CMFCToolBar*, CMFCToolBarButton*, int);
extern "C" int MS_ABI impl__AddPane_CDockingManager__QEAAHPEAVCBasePane__HHH_Z(
    CDockingManager*, CBasePane*, int, int, int);
extern "C" CBasePane* MS_ABI impl__FindPaneByID_CDockingManager__UEAAPEAVCBasePane__IH_Z(
    CDockingManager*, UINT, int);
extern "C" void MS_ABI impl__RemovePaneFromDockManager_CDockingManager__QEAAXPEAVCBasePane__HHH0_Z(
    CDockingManager*, CBasePane*, int, int, int, CBasePane*);
extern "C" int MS_ABI impl__StartTearOff_CPaneFrameWnd__QEAAHPEAVCMFCPopupMenu___Z(void*, void*);

std::wstring TearOffLabel(const CString& text, bool removeMnemonics) {
    std::wstring label;
    for (const wchar_t* p = text; *p && *p != L'\t'; ++p) {
        if (removeMnemonics && *p == L'&') {
            if (p[1] == L'&') ++p;
            else continue;
        }
        label.push_back(*p);
    }
    return label;
}

void SetPopupTearOff(PopupMenuState& state, const CMFCToolBarMenuButton& button) {
    state.tearOffId = button.GetTearOff();
    if (state.tearOffId) state.tearOffTitle = TearOffLabel(button.m_strText, true).c_str();
}

constexpr UINT kDisabledMenuItem = UINT(TBSTATE_ENABLED) << 16;

CMFCPopupMenu* RootPopup(CMFCPopupMenu* popup) {
    while (popup) {
        const auto it = g_popupMenuStates.find(popup);
        if (it == g_popupMenuStates.end()) return nullptr;
        if (!it->second.parentPopup) return popup;
        popup = it->second.parentPopup;
    }
    return nullptr;
}

void SetActivePopup(CMFCPopupMenu* popup) {
    if (impl__m_pActivePopupMenu_CMFCPopupMenu__1PEAV1_EA == g_pActivePopupMenu || popup) {
        impl__m_pActivePopupMenu_CMFCPopupMenu__1PEAV1_EA = popup;
    }
    g_pActivePopupMenu = popup;
}

CMFCToolBarImages* PopupImages() {
    auto& menu = impl__m_MenuImages_CMFCToolBar__1VCMFCToolBarImages__A;
    auto& toolbar = impl__m_Images_CMFCToolBar__1VCMFCToolBarImages__A;
    return menu.GetCount() > 0 ? &menu : toolbar.GetCount() > 0 ? &toolbar : nullptr;
}

bool CanSelectMenuRow(const CMFCToolBarMenuButton* item) {
    return item && item->m_bVisible && !item->m_bIsHidden &&
        !(item->m_nStyle & (TBSTYLE_SEP | kDisabledMenuItem));
}

// Menus show the keys of the accelerator table, whatever the menu resource says
// after a tab, and the images that toolbars have for the commands.
void UpdateCommandLooks(PopupMenuState& state) {
    if (state.dropDownList) return;
    auto* top = static_cast<CFrameWnd*>(impl__g_pTopLevelFrame__3PEAVCFrameWnd__EA);
    if (!top && state.parent) top = state.parent->GetTopLevelFrame();
    for (auto* item : state.items) {
        const UINT command = item->m_nID;
        if ((item->m_nStyle & TBSTYLE_SEP) || !command || command == UINT(-1)) continue;
        if (item->GetImage() < 0) {
            const int image = impl__m_DefaultImages_CMFCToolBar__1V__CMap_IIHH__A.Lookup(command);
            if (image >= 0) item->SetImage(image);
        }
        if (!top) continue;
        const int tab = item->m_strText.Find(L'\t');
        if (tab >= 0) item->m_strText = item->m_strText.Left(tab);
        CString keys;
        auto find = &impl__FindDefaultAccelerator_CKeyboardManager__SAHIAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__PEAVCFrameWnd__H_Z;
        if (find(command, &keys, top, TRUE) || find(command, &keys, top->GetActiveFrame(), FALSE))
            item->m_strText += L"\t" + keys;
    }
}

// The arrow keys also stop at disabled items, the mouse does not.
bool CanReachMenuRow(const CMFCToolBarMenuButton* item) {
    return item && item->m_bVisible && !item->m_bIsHidden && !(item->m_nStyle & TBSTYLE_SEP);
}

SIZE LayoutPopupRows(PopupMenuState& state) {
    const HDC hdc = ::GetDC(nullptr);
    const auto menuFont = GlobalMenuFont(TRUE).GetSafeHandle();
    const HGDIOBJ font = hdc ? ::SelectObject(hdc, menuFont ? menuFont : ::GetStockObject(DEFAULT_GUI_FONT)) : nullptr;
    const auto* images = PopupImages();
    const int rowHeight = state.dropDownList ? (std::max)(20, ::GetSystemMetrics(SM_CYMENU)) :
        (std::max)(16, images ? int(images->GetImageSize().cy) : 0) + 6;
    int width = state.dropDownList ? (std::max)(64, state.dropDownList->minWidth) : 0;
    const int margin = state.dropDownList ? 0 : 1;
    int y = margin;
    CDC dc;
    dc.m_hDC = hdc;
    state.rows.clear();
    for (auto* item : state.items) {
        if (!item->m_bVisible || item->m_bIsHidden) {
            state.rows.emplace_back(0, y, 0, y);
            continue;
        }
        const bool separator = (item->m_nStyle & TBSTYLE_SEP) != 0;
        int height = separator ? (state.dropDownList ? (std::max)(5, rowHeight / 3) : 8) : rowHeight;
        const wchar_t* label = item->m_strText;
        RECT text{};
        if (hdc && !separator) {
            ::DrawTextW(hdc, label, item->m_strText.GetLength(), &text, DT_CALCRECT | DT_SINGLELINE | DT_EXPANDTABS);
            if (state.dropDownList) {
                const CSize itemSize = state.dropDownList->OnGetItemSize(&dc, item, CSize(text.right + 12, height));
                width = (std::max)(width, static_cast<int>(itemSize.cx));
                height = (std::max)(1, static_cast<int>(itemSize.cy));
            } else {
                // The image, the label, the keys and the arrow of a submenu.
                const wchar_t* tab = std::wcschr(label, L'\t');
                RECT keys{};
                if (tab) {
                    text = {};
                    ::DrawTextW(hdc, label, static_cast<int>(tab - label), &text, DT_CALCRECT | DT_SINGLELINE);
                    ::DrawTextW(hdc, tab + 1, -1, &keys, DT_CALCRECT | DT_SINGLELINE | DT_NOPREFIX);
                    keys.right += 21;
                }
                width = (std::max)(width, static_cast<int>(text.right + keys.right) + 51);
            }
        }
        state.rows.emplace_back(0, y, 0, y + height);
        y += height;
    }
    for (auto& row : state.rows) row.right = width;
    y += margin;
    dc.m_hDC = nullptr;
    if (font) ::SelectObject(hdc, font);
    if (hdc) ::ReleaseDC(nullptr, hdc);
    return {width, y};
}

int PopupResizeGripHeight(const PopupMenuState& state) {
    if (state.minResize.cx > 0) return 12;
    return state.minResize.cy > 0 ? 9 : 0;
}

int MinimumPopupFrameHeight(const PopupMenuState& state, int borderHeight) {
    const int gripHeight = PopupResizeGripHeight(state) + (state.tearOffId ? kTearOffGripHeight : 0);
    return (std::max)(state.minResize.cy, gripHeight + borderHeight + 1);
}

RECT PopupWindowBounds(CMFCPopupMenu& popup, PopupMenuState& state) {
    const SIZE client = LayoutPopupRows(state);
    const int maxHeight = popup.m_nMaxHeight;
    const int clientHeight = maxHeight > 0 ? (std::min)(maxHeight, int(client.cy)) : int(client.cy);
    const int tearOffHeight = state.tearOffId ? kTearOffGripHeight : 0;
    const int resizeHeight = PopupResizeGripHeight(state);

    const int logo = (std::max)(popup.m_iLogoWidth, 0);
    const int border = openmfc::detail::Virtual<133>(impl__GetBorderSize_CMFCPopupMenu__MEBAHXZ)(&popup);
    const int outer = popup.m_iShadowSize + 2 * border;
    const int extraWidth = outer + (logo && popup.m_nLogoLocation < 2 ? logo + border : 0);
    const int extraHeight = outer + (logo && popup.m_nLogoLocation >= 2 ? logo + border : 0);
    const int initialHeight = clientHeight + tearOffHeight + resizeHeight + extraHeight;
    const int initialWidth = (std::max)({int(client.cx), int(state.minResize.cx),
                                         impl__m_nMinWidth_CMFCPopupMenu__1HA}) + extraWidth;
    RECT frame{0, 0, initialWidth, initialHeight};
    ::AdjustWindowRectEx(&frame, kPopupStyle, FALSE, kPopupExStyle);
    const int borderWidth = frame.right - frame.left - initialWidth;
    const int borderHeight = frame.bottom - frame.top - initialHeight;
    int width = frame.right - frame.left;
    int height = frame.bottom - frame.top;
    if (resizeHeight) height = (std::max)(height, MinimumPopupFrameHeight(state, borderHeight));

    const RECT& anchor = state.anchor;
    const auto& resized = state.resizedFrame;
    const bool hasUserSize = !resized.IsRectEmpty();
    MONITORINFO monitor{sizeof(monitor)};
    const bool gotMonitor = ::GetMonitorInfoW(::MonitorFromRect(&anchor, MONITOR_DEFAULTTONEAREST), &monitor);
    if (hasUserSize) {
        width = (std::max)(resized.Width(), int(state.minResize.cx) + borderWidth);
        height = (std::max)(resized.Height(), MinimumPopupFrameHeight(state, borderHeight));
    }
    if (gotMonitor) height = (std::min)(height, int(monitor.rcWork.bottom - monitor.rcWork.top));
    if (!hasUserSize && state.dropDownList && client.cy > height - borderHeight - tearOffHeight - resizeHeight - extraHeight)
        width += ::GetSystemMetrics(SM_CXVSCROLL);
    if (state.maxWidth > 0) width = (std::min)(width, (std::max)(state.maxWidth, int(state.minResize.cx)) + borderWidth);

    int x = state.opensToSide ? anchor.right : anchor.left;
    if (state.rightAlign) x -= width;
    int y = state.opensToSide ? anchor.top : anchor.bottom;
    if (hasUserSize) {
        x = state.resizeFromLeft ? resized.right - width : resized.left;
        y = state.resizeBarOnTop ? resized.bottom - height : resized.top;
    } else {
        state.resizeBarOnTop = gotMonitor && !state.opensToSide && y + height > monitor.rcWork.bottom;
        if (state.resizeBarOnTop) y = anchor.top - height;
    }
    if (gotMonitor) {
        const RECT work = monitor.rcWork;
        width = (std::min)(width, static_cast<int>(work.right - work.left));
        if (!hasUserSize && state.opensToSide && x + width > work.right) x = anchor.left - width;
        x = std::clamp(x, static_cast<int>(work.left), static_cast<int>(work.right) - width);
        y = std::clamp(y, static_cast<int>(work.top), static_cast<int>(work.bottom) - height);
    }
    return {x, y, x + width, y + height};
}

int ScrollArrowHeight(int clientHeight) {
    return (std::min)(clientHeight / 3, (std::max)(8, ::GetSystemMetrics(SM_CYMENU) / 2));
}

int ScrollDirectionAt(const PopupMenuState& state, POINT point) {
    if (state.scrollUp.PtInRect(point)) return -1;
    if (state.scrollDown.PtInRect(point)) return 1;
    return 0;
}

void SetScrollDirection(HWND window, PopupMenuState& state, int direction) {
    if (state.scrollDirection == direction) return;
    state.scrollDirection = direction;
    if (direction) {
        ::SetTimer(window, kPopupScrollTimer, 80, nullptr);
    } else {
        ::KillTimer(window, kPopupScrollTimer);
    }
    ::InvalidateRect(window, nullptr, FALSE);
}

void UpdatePopupScrollBar(HWND window, PopupMenuState& state, const RECT& client, int contentHeight) {
    if (!state.dropDownList) return;
    const int height = client.bottom - client.top;
    if (!state.maxScrollOffset) {
        if (state.scrollBar) ::ShowWindow(state.scrollBar, SW_HIDE);
        return;
    }
    const int width = (std::min)(::GetSystemMetrics(SM_CXVSCROLL), int(client.right - client.left) / 2);
    const int x = client.right - width;
    if (!state.scrollBar) {
        state.scrollBar = ::CreateWindowExW(0, L"SCROLLBAR", nullptr, WS_CHILD | SBS_VERT,
                                           x, client.top, width, height, window,
                                           reinterpret_cast<HMENU>(1), ::GetModuleHandleW(nullptr), nullptr);
    }
    if (!state.scrollBar) return;
    state.viewport.right = x;
    RECT current{};
    ::GetWindowRect(state.scrollBar, &current);
    ::MapWindowPoints(nullptr, window, reinterpret_cast<POINT*>(&current), 2);
    const RECT bounds{x, client.top, client.right, client.bottom};
    if (!::EqualRect(&current, &bounds) || !(::GetWindowLongPtrW(state.scrollBar, GWL_STYLE) & WS_VISIBLE)) {
        ::SetWindowPos(state.scrollBar, nullptr, x, client.top, width, height,
                       SWP_NOZORDER | SWP_NOACTIVATE | SWP_SHOWWINDOW);
    }
    SCROLLINFO info{sizeof(info)};
    info.fMask = SIF_RANGE | SIF_PAGE | SIF_POS;
    info.nMax = contentHeight - 1;
    info.nPage = height;
    info.nPos = state.scrollOffset;
    ::SetScrollInfo(state.scrollBar, SB_CTL, &info, TRUE);
}

bool UpdatePopupViewport(HWND window, PopupMenuState& state, bool force) {
    RECT client{};
    auto* popup = static_cast<CMFCPopupMenu*>(CWnd::FromHandlePermanent(window));
    if (!popup || !::GetClientRect(window, &client) || Bar(*popup).m_bInUpdateShadow) return false;
    client.right = (std::max)(0L, client.right - popup->m_iShadowSize);
    client.bottom = (std::max)(0L, client.bottom - popup->m_iShadowSize);
    popup->m_FinalSize = CSize(client.right, client.bottom);
    const int border = (std::min)({openmfc::detail::Virtual<133>(impl__GetBorderSize_CMFCPopupMenu__MEBAHXZ)(popup),
                                    int(client.right / 2), int(client.bottom / 2)});
    ::InflateRect(&client, -border, -border);
    TakeLogoArea(*popup, client, border);
    state.resizeGrip.SetRectEmpty();
    if (const int gripHeight = (std::min)(PopupResizeGripHeight(state), int(client.bottom - client.top))) {
        if (state.resizeBarOnTop) {
            state.resizeGrip.SetRect(client.left, client.top, client.right, client.top + gripHeight);
            client.top += gripHeight;
        } else {
            state.resizeGrip.SetRect(client.left, client.bottom - gripHeight, client.right, client.bottom);
            client.bottom -= gripHeight;
        }
    }
    state.tearOffGrip.SetRectEmpty();
    if (state.tearOffId) {
        const int bottom = (std::min)(int(client.bottom), int(client.top) + kTearOffGripHeight);
        state.tearOffGrip.SetRect(client.left, client.top, client.right, bottom);
        client.top = bottom;
    }
    const int height = client.bottom - client.top;
    const int contentHeight = state.rows.empty() ? 0 : state.rows.back().bottom;
    const int band = state.dropDownList ? 0 : ScrollArrowHeight(height);
    state.maxScrollOffset = contentHeight > height ? contentHeight - height + band : 0;
    if (state.dropDownList) state.dropDownList->m_bScrollable = state.maxScrollOffset != 0;
    state.scrollOffset = std::clamp(state.scrollOffset, 0, state.maxScrollOffset);
    const CRect oldUp = state.scrollUp;
    const CRect oldDown = state.scrollDown;
    const CRect oldViewport = state.viewport;
    state.viewport = client;
    state.scrollUp.SetRectEmpty();
    state.scrollDown.SetRectEmpty();
    if (band && state.scrollOffset > 0) {
        state.viewport.top += band;
        state.scrollUp.SetRect(client.left, client.top, client.right, state.viewport.top);
    }
    if (band && state.scrollOffset < state.maxScrollOffset) {
        state.viewport.bottom -= band;
        state.scrollDown.SetRect(client.left, state.viewport.bottom, client.right, client.bottom);
    }
    if ((state.scrollDirection < 0 && state.scrollUp.IsRectEmpty()) ||
        (state.scrollDirection > 0 && state.scrollDown.IsRectEmpty())) {
        SetScrollDirection(window, state, 0);
    }
    UpdatePopupScrollBar(window, state, client, contentHeight);
    const bool changed = oldUp != state.scrollUp || oldDown != state.scrollDown || oldViewport != state.viewport;
    popup->m_bScrollable = state.maxScrollOffset != 0;
    popup->m_bShowScrollBar = popup->m_bScrollable && state.scrollBar;
    popup->m_rectScrollUp = state.scrollUp;
    popup->m_rectScrollDn = state.scrollDown;
    popup->m_rectResize = state.resizeGrip;
    popup->m_rectTearOffCaption = state.tearOffGrip;
    popup->m_bIsResizeBarOnTop = state.resizeBarOnTop;
    popup->m_nMenuBarHeight = state.viewport.Height();
    auto& bar = Bar(*popup);
    bar.m_bInScrollMode = popup->m_bScrollable;
    bar.m_iOffset = static_cast<int>(std::partition_point(state.rows.begin(), state.rows.end(),
        [&state](const CRect& row) { return row.bottom <= state.scrollOffset; }) - state.rows.begin());
    if (auto child = bar.GetSafeHwnd(); child && (force || changed)) {
        const auto& view = state.viewport;
        ::SetWindowPos(child, nullptr, view.left, view.top, view.Width(), view.Height(),
                       SWP_NOZORDER | SWP_NOACTIVATE);
        ::InvalidateRect(child, nullptr, FALSE);
    }
    for (size_t i = 0; i < state.items.size() && i < state.rows.size(); ++i) {
        auto rect = state.rows[i];
        rect.right = state.viewport.Width();
        rect.OffsetRect(0, -state.scrollOffset);
        state.items[i]->m_rect = rect;
    }
    if (force || changed) ::InvalidateRect(window, nullptr, FALSE);
    return changed;
}

CRect PopupRowBounds(const PopupMenuState& state, int index) {
    CRect row = state.rows[index];
    row.right = state.viewport.Width();
    row.OffsetRect(state.viewport.left, state.viewport.top - state.scrollOffset);
    return row;
}

bool SetPopupScrollOffset(CMFCPopupMenu* popup, PopupMenuState& state, int offset) {
    offset = std::clamp(offset, 0, state.maxScrollOffset);
    if (offset == state.scrollOffset) return false;
    const HWND window = popup->GetSafeHwnd();
    ::KillTimer(window, kOpenSubmenuTimer);
    if (state.childPopup) state.childPopup->CloseMenu();
    state.scrollOffset = offset;
    UpdatePopupViewport(window, state, true);
    if (!state.dropDownList && state.selected >= 0) {
        const CRect row = PopupRowBounds(state, state.selected);
        if (row.bottom <= state.viewport.top || row.top >= state.viewport.bottom) state.selected = -1;
    }
    return true;
}

void ScrollPopup(CMFCPopupMenu* popup, PopupMenuState& state, UINT code, UINT position = 0) {
    if (!state.maxScrollOffset) return;
    int offset = state.scrollOffset;
    switch (code) {
    case SB_LINEUP: {
        const auto row = std::lower_bound(state.rows.begin(), state.rows.end(), offset,
            [](const CRect& row, int y) { return row.top < y; });
        offset = row == state.rows.begin() ? 0 : std::prev(row)->top;
        break;
    }
    case SB_LINEDOWN: {
        const auto row = std::upper_bound(state.rows.begin(), state.rows.end(), offset,
            [](int y, const CRect& row) { return y < row.top; });
        offset = row == state.rows.end() ? state.maxScrollOffset : row->top;
        break;
    }
    case SB_PAGEUP: offset -= state.viewport.Height(); break;
    case SB_PAGEDOWN: offset += state.viewport.Height(); break;
    case SB_THUMBTRACK:
    case SB_THUMBPOSITION:
        offset = static_cast<int>((std::min)(position, static_cast<UINT>(state.maxScrollOffset)));
        break;
    case SB_TOP: offset = 0; break;
    case SB_BOTTOM: offset = state.maxScrollOffset; break;
    default: return;
    }
    SetPopupScrollOffset(popup, state, offset);
}

void ScrollPopupWheel(CMFCPopupMenu* popup, PopupMenuState& state, short delta) {
    if (!state.maxScrollOffset) return;
    const int total = state.wheelRemainder + delta;
    state.wheelRemainder = total % WHEEL_DELTA;
    const UINT code = total > 0 ? SB_LINEUP : SB_LINEDOWN;
    for (int steps = std::abs(total / WHEEL_DELTA); steps > 0; --steps) ScrollPopup(popup, state, code);
}

void ScrollPopupOnHover(CMFCPopupMenu* popup, PopupMenuState& state) {
    const HWND window = popup->GetSafeHwnd();
    POINT cursor{};
    if (!::GetCursorPos(&cursor) || ::WindowFromPoint(cursor) != window ||
        !::ScreenToClient(window, &cursor) || ScrollDirectionAt(state, cursor) != state.scrollDirection) {
        SetScrollDirection(window, state, 0);
    }
    if (state.scrollDirection) ScrollPopup(popup, state, state.scrollDirection < 0 ? SB_LINEUP : SB_LINEDOWN);
}

void EnsurePopupRowVisible(CMFCPopupMenu* popup, PopupMenuState& state, int index) {
    const auto& row = state.rows[index];
    if (row.top < state.scrollOffset) {
        SetPopupScrollOffset(popup, state, row.top);
    } else if (row.bottom > state.scrollOffset + state.viewport.Height()) {
        const int height = state.viewport.Height() + state.scrollUp.Height() + state.scrollDown.Height();
        const int bands = state.dropDownList ? 0 : 2 * ScrollArrowHeight(height);
        SetPopupScrollOffset(popup, state, row.bottom - height + bands);
    }
}

void RelayoutPopup(CMFCPopupMenu* popup, PopupMenuState& state) {
    const HWND window = popup->GetSafeHwnd();
    if (!window) return;
    const RECT frame = PopupWindowBounds(*popup, state);
    if (state.childPopup) state.childPopup->CloseMenu();
    popup->m_ptLocation = CPoint(frame.left, frame.top);
    ::SetWindowPos(window, nullptr, frame.left, frame.top, frame.right - frame.left, frame.bottom - frame.top,
                   SWP_NOZORDER | SWP_NOACTIVATE);
    UpdatePopupViewport(window, state, true);
    if (state.selected >= 0) EnsurePopupRowVisible(popup, state, state.selected);
}

void SetPopupMinimumResize(CMFCPopupMenu& popup, CSize size) {
    auto& state = g_popupMenuStates[&popup];
    popup.m_sizeMinResize = size;
    popup.m_bIsResizable = size.cx > 0 || size.cy > 0;
    state.minResize = size;
    state.resizeHit = HTNOWHERE;
    if (!PopupResizeGripHeight(state)) state.resizedFrame.SetRectEmpty();
    RelayoutPopup(&popup, state);
}

void PaintScrollArrow(HDC hdc, const CRect& bounds, int direction, bool hot) {
    if (bounds.IsRectEmpty()) return;
    if (hot) ::FillRect(hdc, bounds, ::GetSysColorBrush(COLOR_HIGHLIGHT));
    const COLORREF color = ::GetSysColor(hot ? COLOR_HIGHLIGHTTEXT : COLOR_MENUTEXT);
    const CPoint center = bounds.CenterPoint();
    const int half = (std::min)(4, bounds.Height() / 2);
    for (int row = 0; row < half; ++row) {
        const int y = center.y + direction * (half / 2 - row);
        for (int x = center.x - row; x <= center.x + row; ++x) ::SetPixelV(hdc, x, y, color);
    }
}

void PaintPopupLogo(CMFCPopupMenu& popup, CDC& dc, const CRect& bounds) {
    if (popup.m_iLogoWidth <= 0) return;
    RECT client = *static_cast<const RECT*>(bounds);
    const int border = openmfc::detail::Virtual<133>(impl__GetBorderSize_CMFCPopupMenu__MEBAHXZ)(&popup);
    ::InflateRect(&client, -border, -border);
    CRect logo = TakeLogoArea(popup, client, border);
    if (logo.IsRectEmpty()) return;
    openmfc::detail::menu::Frame(popup).DrawLogo(&dc, popup, logo);
}

void PaintPopup(CMFCPopupMenu& popup, const PopupMenuState& state, HDC hdc, const RECT& bounds, bool frame) {
    const int saved = ::SaveDC(hdc);
    if (!saved) return;
    ::FillRect(hdc, &bounds, ::GetSysColorBrush(COLOR_MENU));
    CDC dc;
    dc.m_hDC = hdc;
    if (frame) {
        CRect client(bounds);
        if (auto* visual = CMFCVisualManager::GetInstance()) {
            if (popup.m_iShadowSize > 0) {
                client.right -= popup.m_iShadowSize;
                client.bottom -= popup.m_iShadowSize;
                visual->OnDrawMenuShadow(&dc, client, CRect(), popup.m_iShadowSize, 100, 65,
                                         &popup.m_bmpShadowBottom, &popup.m_bmpShadowRight);
            }
            visual->OnDrawMenuBorder(&dc, &popup, client);
        }
        PaintPopupLogo(popup, dc, client);
    }
    if (frame && !state.tearOffGrip.IsRectEmpty()) {
        const CRect& grip = state.tearOffGrip;
        if (auto* visual = CMFCVisualManager::GetInstance())
            visual->OnDrawTearOffCaption(&dc, grip, state.tearOffTracking);
        const CPoint center = grip.CenterPoint();
        const int color = state.tearOffTracking ? COLOR_HIGHLIGHTTEXT : COLOR_BTNSHADOW;
        for (int offset = -12; offset <= 12; offset += 4) {
            const RECT dot{center.x + offset, center.y - 1, center.x + offset + 2, center.y + 1};
            ::FillRect(hdc, &dot, ::GetSysColorBrush(color));
        }
    }
    if (frame && !state.resizeGrip.IsRectEmpty()) {
        if (auto* visual = CMFCVisualManager::GetInstance()) {
            const int flags = (state.resizeBarOnTop ? 2 : 0) + (state.minResize.cx > 0 ? 1 : 0);
            CRect grip = state.resizeGrip;
            if (state.resizeFromLeft && state.minResize.cx > 0) grip.right = grip.left + grip.Height();
            visual->OnDrawMenuResizeBar(&dc, grip, flags);
        }
    }
    PaintScrollArrow(hdc, state.scrollUp, -1, state.scrollDirection < 0);
    PaintScrollArrow(hdc, state.scrollDown, 1, state.scrollDirection > 0);
    ::IntersectClipRect(hdc, state.viewport.left, state.viewport.top, state.viewport.right, state.viewport.bottom);
    const auto font = GlobalMenuFont(TRUE).GetSafeHandle();
    ::SelectObject(hdc, font ? font : ::GetStockObject(DEFAULT_GUI_FONT));
    auto* images = state.dropDownList ? nullptr : PopupImages();
    tagAFXDrawState drawState{};
    if (images && !images->PrepareDrawImage(drawState)) images = nullptr;
    const auto first = std::partition_point(state.rows.begin(), state.rows.end(),
        [&state](const CRect& row) { return row.bottom <= state.scrollOffset; });
    for (int i = static_cast<int>(first - state.rows.begin()); i < static_cast<int>(state.rows.size()); ++i) {
        const CRect row = PopupRowBounds(state, i);
        if (row.top >= state.viewport.bottom) break;
        auto* item = state.items[i];
        if (state.dropDownList && !(item->m_nStyle & TBSTYLE_SEP)) {
            const BOOL hot = i == state.selected;
            if (hot) ::FillRect(hdc, row, ::GetSysColorBrush(COLOR_HIGHLIGHT));
            item->m_rect = row;
            state.dropDownList->OnDrawItem(&dc, item, hot);
        } else {
            item->DrawMenuItem(&dc, row, images, FALSE, i == state.selected, TRUE, FALSE);
        }
    }
    if (images) images->EndDrawImage(drawState);
    dc.m_hDC = nullptr;
    ::RestoreDC(hdc, saved);
}

bool CreatePopupWindow(CMFCPopupMenu* popup, const RECT& anchor, bool toSide);

constexpr UINT kIdleUpdateCmdUI = 0x363;   // WM_IDLEUPDATECMDUI of afxpriv.h
constexpr wchar_t kTearOffToolbarProperty[] = L"OpenMFC.TearOffToolbar";

using PopupMenuHandle = openmfc::detail::TearOffMenuHandle;

class TearOffToolbar final : public CMFCToolBar {
public:
    TearOffToolbar() { openmfc::detail::mfccore::UseCommonControl(*this); }
    ~TearOffToolbar() override {
        destroying = true;
        if (m_hWnd) DestroyWindow();
    }

    bool SetMenuItems(const CMFCPopupMenu& popup) {
        ::SendMessageW(m_hWnd, TB_SETEXTENDEDSTYLE, 0, TBSTYLE_EX_MIXEDBUTTONS);
        for (int i = 0; i < popup.GetMenuItemCount(); ++i) {
            const auto* item = popup.GetMenuItem(i);
            const bool separator = (item->m_nStyle & TBSTYLE_SEP) != 0;
            const auto label = TearOffLabel(item->m_strText, false);
            std::unique_ptr<CMFCToolBarButton> button;
            if (item->HasMenu()) {
                openmfc::detail::TearOffMenuHandle menu(item->CreateMenu());
                if (!menu) return false;
                auto submenu = std::make_unique<CMFCToolBarMenuButton>(
                    item->m_nID, menu.get(), TRUE, label.c_str(), FALSE);
                submenu->SetTearOff(item->GetTearOff());
                menus.push_back(std::move(menu));
                button = std::move(submenu);
            } else {
                button = std::make_unique<CMFCToolBarButton>(item->m_nID, -1, label.c_str());
            }
            button->m_nStyle = item->m_nStyle;
            button->m_bText = !separator;
            button->m_bImage = FALSE;
            TBBUTTON native{};
            native.iBitmap = separator ? 8 : I_IMAGENONE;
            native.idCommand = item->HasMenu() ? -(i + 1) : static_cast<int>(item->m_nID);
            native.fsState = (item->m_nStyle & (UINT(TBSTATE_ENABLED) << 16)) ? 0 : TBSTATE_ENABLED;
            if (item->m_nStyle & (UINT(TBSTATE_CHECKED) << 16)) native.fsState |= TBSTATE_CHECKED;
            native.fsStyle = separator ? BTNS_SEP : BTNS_AUTOSIZE | BTNS_SHOWTEXT;
            native.iString = -1;
            if (!separator && !label.empty()) {
                auto strings = label;
                strings.push_back(L'\0');
                native.iString = ::SendMessageW(m_hWnd, TB_ADDSTRINGW, 0,
                                                reinterpret_cast<LPARAM>(strings.c_str()));
                if (native.iString < 0) return false;
            }
            if (!::SendMessageW(m_hWnd, TB_ADDBUTTONSW, 1, reinterpret_cast<LPARAM>(&native))) return false;
            if (openmfc::detail::Virtual<210>(impl__InsertButton_CMFCToolBar__MEAAHPEAVCMFCToolBarButton__H_Z)(this, button.get(), -1) < 0)
                return false;
            button.release();
        }
        ::SendMessageW(m_hWnd, TB_AUTOSIZE, 0, 0);
        for (int i = 0; i < GetCount(); ++i) {
            RECT bounds{};
            if (!::SendMessageW(m_hWnd, TB_GETITEMRECT, i, reinterpret_cast<LPARAM>(&bounds))) return false;
            GetButton(i)->m_rect = bounds;
            size.cx = (std::max)(size.cx, bounds.right);
            size.cy = (std::max)(size.cy, bounds.bottom);
        }
        return size.cx > 0 && size.cy > 0 &&
            ::SetWindowPos(m_hWnd, nullptr, 0, 0, size.cx, size.cy,
                           SWP_NOMOVE | SWP_NOACTIVATE | SWP_NOZORDER);
    }

    SIZE size{};
    HWND registeredOwner = nullptr;
    UINT registeredId = 0;

protected:
    void PostNcDestroy() override {
        CPane::PostNcDestroy();
        if (!registeredId) return;
        openmfc::detail::RetainTearOffID(registeredId, false);
        auto* owner = static_cast<CFrameWnd*>(CWnd::FromHandlePermanent(registeredOwner));
        if (owner) {
            if (auto* manager = DockingManagerForFrame(owner))
                impl__RemovePaneFromDockManager_CDockingManager__QEAAXPEAVCBasePane__HHH0_Z(
                    manager, this, FALSE, FALSE, FALSE, nullptr);
            openmfc::detail::TrackTearOffToolbar(*owner, *this, false);
        }
        if (!destroying) delete this;
    }

private:
    bool destroying = false;
    std::vector<PopupMenuHandle> menus;
};

void RegisterTearOffToolbar(TearOffToolbar& bar, CFrameWnd& owner, UINT id) {
    bar.registeredOwner = owner.GetSafeHwnd();
    bar.registeredId = id;
    openmfc::detail::RetainTearOffID(id, true);
    openmfc::detail::TrackTearOffToolbar(owner, bar, true);
}

bool FloatTearOffToolbar(TearOffToolbar& bar, CDockingManager& manager, const RECT& bounds) {
    constexpr int standardDockMethod = 5;
    return bar.FloatPaneWindow(bounds, standardDockMethod, false, &manager);
}

void ShowTearOffToolbar(TearOffToolbar& bar, CDockingManager& manager) {
    ::SendMessageW(bar.GetSafeHwnd(), TB_SETPARENT, reinterpret_cast<WPARAM>(bar.m_hWndOwner), 0);
    manager.ShowPane(&bar);
}

CPane* CreateTearOffBar(CMFCPopupMenu& popup, CFrameWnd& frame, UINT id, const wchar_t* title) {
    if (!frame.GetSafeHwnd() || !id || popup.GetMenuItemCount() <= 0) return nullptr;
    auto bar = std::make_unique<TearOffToolbar>();
    constexpr DWORD style = WS_CHILD | TBSTYLE_FLAT | TBSTYLE_LIST | CCS_NORESIZE |
                            CCS_NOPARENTALIGN | CCS_NODIVIDER;
    if (!bar->Create(&frame, style, id) || !bar->SetMenuItems(popup)) return nullptr;
    ::SetWindowTextW(bar->GetSafeHwnd(), title ? title : L"");
    if (!::SetPropW(bar->GetSafeHwnd(), kTearOffToolbarProperty, bar.get())) return nullptr;
    return bar.release();
}

CFrameWnd* TearOffOwner(HWND window) {
    for (; window; window = ::GetParent(window)) {
        auto* owner = static_cast<CWnd*>(CWnd::FromHandlePermanent(window));
        if (owner && owner->IsKindOf(RUNTIME_CLASS(CFrameWnd)) && DockingManagerForFrame(owner))
            return static_cast<CFrameWnd*>(owner);
    }
    return nullptr;
}

CPaneFrameWnd* FloatingToolbarFrame(const CPane& pane) {
    auto* parent = static_cast<CWnd*>(CWnd::FromHandlePermanent(::GetParent(pane.GetSafeHwnd())));
    return parent && parent->IsKindOf(RUNTIME_CLASS(CPaneFrameWnd)) ? static_cast<CPaneFrameWnd*>(parent) : nullptr;
}

bool TearOffPopup(CMFCPopupMenu& popup, POINT screen, bool drag) {
    const auto& state = g_popupMenuStates.at(&popup);
    if (!state.tearOffId) return false;
    auto* owner = TearOffOwner(state.commandWindow ? state.commandWindow : state.parentWindow);
    if (!owner) return false;
    auto* manager = DockingManagerForFrame(owner);
    const UINT id = state.tearOffId;
    auto* existing = openmfc::detail::Virtual<11>(impl__FindPaneByID_CDockingManager__UEAAPEAVCBasePane__IH_Z)(manager, id, TRUE);
    TearOffToolbar* bar = nullptr;
    std::unique_ptr<TearOffToolbar> created;
    if (existing) {
        bar = static_cast<TearOffToolbar*>(::GetPropW(existing->GetSafeHwnd(), kTearOffToolbarProperty));
        if (!bar || bar != existing) return false;
    } else {
        created.reset(static_cast<TearOffToolbar*>(CreateTearOffBar(popup, *owner, id, state.tearOffTitle)));
        if (!created) return false;
        bar = created.get();
        bar->m_hWndOwner = state.commandWindow ? state.commandWindow : owner->GetSafeHwnd();
        if (!impl__AddPane_CDockingManager__QEAAHPEAVCBasePane__HHH_Z(manager, bar, FALSE, FALSE, FALSE))
            return false;
    }

    auto* mini = FloatingToolbarFrame(*bar);
    if (!mini && (created || drag)) {
        RECT bounds{screen.x, screen.y, screen.x + bar->size.cx, screen.y + bar->size.cy};
        ::AdjustWindowRectEx(&bounds, WS_POPUP | WS_CAPTION | WS_SYSMENU | WS_THICKFRAME, FALSE, 0);
        if (!FloatTearOffToolbar(*bar, *manager, bounds)) {
            if (created) impl__RemovePaneFromDockManager_CDockingManager__QEAAXPEAVCBasePane__HHH0_Z(
                manager, bar, FALSE, FALSE, FALSE, nullptr);
            return false;
        }
        mini = FloatingToolbarFrame(*bar);
    }
    if (created) {
        RegisterTearOffToolbar(*bar, *owner, id);
        created.release();
    }
    const HWND barWindow = bar->GetSafeHwnd();
    const HWND miniWindow = mini ? mini->GetSafeHwnd() : nullptr;
    RootPopup(&popup)->CloseMenu(TRUE);
    if (!::IsWindow(barWindow)) return false;
    ShowTearOffToolbar(*bar, *manager);
    if (drag && ::IsWindow(miniWindow)) impl__StartTearOff_CPaneFrameWnd__QEAAHPEAVCMFCPopupMenu___Z(mini, nullptr);
    return true;
}


void ShowPrompt(CMFCPopupMenuBar& bar, UINT command) {
    openmfc::detail::Virtual<264>(impl__ShowCommandMessageString_CMFCToolBar__MEAAXI_Z)(&bar, command);
}

void SelectPopupRow(CMFCPopupMenu* popup, int index) {
    auto& state = g_popupMenuStates.at(popup);
    if (index == state.selected) return;
    ::KillTimer(popup->GetSafeHwnd(), kOpenSubmenuTimer);
    if (state.childPopup) state.childPopup->CloseMenu();
    state.selected = index;
    Bar(*popup).m_iHighlighted = index;
    if (popup->GetSafeHwnd()) ::InvalidateRect(popup->GetSafeHwnd(), nullptr, FALSE);
    if (state.dropDownList) {
        int logical = index;
        for (int i = 0; i < index; ++i) {
            if (state.items[i]->m_nStyle & TBSTYLE_SEP) --logical;
        }
        state.dropDownList->selection = logical;
        state.dropDownList->OnChangeHot(index);
    } else if (popup->GetSafeHwnd() && !state.closing) {
        // The frame shows what the command does.
        const auto* item = index >= 0 ? popup->GetMenuItem(index) : nullptr;
        ShowPrompt(Bar(*popup), item ? item->m_nID : UINT_MAX);
    }
}

void StepPopupSelection(CMFCPopupMenu* popup, int start, int step) {
    const int count = popup->GetMenuItemCount();
    for (int i = 0; i < count; ++i) {
        start = (start + step + count) % count;
        if (CanReachMenuRow(popup->GetMenuItem(start))) {
            EnsurePopupRowVisible(popup, g_popupMenuStates.at(popup), start);
            SelectPopupRow(popup, start);
            return;
        }
    }
}

void ActivatePopupRow(CMFCPopupMenu* popup, bool submenuOnly, bool keyboard);

CMFCMenuBar* MenuBarOf(const PopupMenuState& state) {
    auto* window = state.parentButton ? state.parentButton->m_pWndParent : nullptr;
    return window && window->IsKindOf(RUNTIME_CLASS(CMFCMenuBar)) ? static_cast<CMFCMenuBar*>(window) : nullptr;
}

// Left and Right go from one menu of the menu bar to the next.
void OpenNeighborMenu(CMFCPopupMenu* popup, int step) {
    auto* root = RootPopup(popup);
    const auto& state = g_popupMenuStates.at(root);
    auto* bar = MenuBarOf(state);
    if (!bar) return;
    if (::GetWindowLongPtrW(bar->GetSafeHwnd(), GWL_EXSTYLE) & WS_EX_LAYOUTRTL) step = -step;
    const int count = bar->GetCount();
    int current = 0;
    while (current < count && bar->GetButton(current) != state.parentButton) ++current;
    for (int i = 1; current < count && i < count; ++i) {
        auto* button = bar->GetButton((current + step * i + count) % count);
        if (!button || !button->IsKindOf(RUNTIME_CLASS(CMFCToolBarMenuButton)) || !button->m_bVisible || button->m_bIsHidden ||
            (button->m_nStyle & (TBSTYLE_SEP | kDisabledMenuItem)) ||
            static_cast<CMFCToolBarMenuButton*>(button)->m_listCommands.IsEmpty()) continue;
        root->CloseMenu();
        impl__DropDownMenu_CMFCToolBar__IEAAHPEAVCMFCToolBarButton___Z(bar, button);
        if (g_pActivePopupMenu) StepPopupSelection(g_pActivePopupMenu, -1, 1);
        return;
    }
}

bool ActivateMnemonic(CMFCPopupMenu* popup, UINT key) {
    if (::GetKeyState(VK_CONTROL) < 0 || ::GetKeyState(VK_MENU) < 0) return false;
    const auto letter = std::towupper(static_cast<wint_t>(::MapVirtualKeyW(key, MAPVK_VK_TO_CHAR) & 0xffff));
    if (!letter) return false;
    // The last of several items with the same letter counts.
    for (int i = popup->GetMenuItemCount() - 1; i >= 0; --i) {
        auto* item = popup->GetMenuItem(i);
        if (!CanReachMenuRow(item)) continue;
        for (const wchar_t* text = item->m_strText; (text = std::wcschr(text, L'&')) != nullptr && text[1]; text += 2) {
            if (text[1] == L'&' || std::towupper(text[1]) != letter) continue;
            if (!CanSelectMenuRow(item)) {
                RootPopup(popup)->CloseMenu(TRUE);
                return true;
            }
            EnsurePopupRowVisible(popup, g_popupMenuStates.at(popup), i);
            SelectPopupRow(popup, i);
            ActivatePopupRow(popup, false, true);
            return true;
        }
    }
    return false;
}

void PagePopupSelection(CMFCPopupMenu* popup, PopupMenuState& state, int direction) {
    if (state.rows.empty()) return;
    const int start = state.selected < 0 ? state.scrollOffset : state.rows[state.selected].top;
    const int y = start + direction * state.viewport.Height();
    const auto row = std::partition_point(state.rows.begin(), state.rows.end(),
        [y](const CRect& bounds) { return bounds.bottom <= y; });
    const int count = popup->GetMenuItemCount();
    const int index = (std::min)(static_cast<int>(row - state.rows.begin()), count - 1);
    for (int step : {direction, -direction}) {
        for (int i = index; i >= 0 && i < count; i += step) {
            if (!CanReachMenuRow(popup->GetMenuItem(i))) continue;
            EnsurePopupRowVisible(popup, state, i);
            SelectPopupRow(popup, i);
            return;
        }
    }
}

// The popup owns its menu buttons. The embedded bar exposes the same
// objects to SDK inline accessors and exported toolbar operations.
void BindPopupItems(CMFCPopupMenu& popup, const PopupMenuState& state) {
    auto& bar = Bar(popup);
    auto& toolbar = g_toolBarStates[&bar];
    toolbar.parent = &popup;
    toolbar.buttons.assign(state.items.begin(), state.items.end());
    bar.m_Buttons.RemoveAll();
    for (auto* item : state.items) {
        item->m_pWndParent = &bar;
        bar.m_Buttons.AddTail(item);
    }
    bar.m_bTrackMode = popup.m_bTrackMode;
    bar.m_iHighlighted = state.selected;
}

// A frame can change the buttons of the bar instead of the items of the popup.
void TakeBarItems(CMFCPopupMenu& popup, PopupMenuState& state) {
    const auto& buttons = g_toolBarStates[&Bar(popup)].buttons;
    if (std::equal(buttons.begin(), buttons.end(), state.items.begin(), state.items.end())) return;
    std::vector<CMFCToolBarMenuButton*> items;
    for (auto* button : buttons) {
        if (button->IsKindOf(RUNTIME_CLASS(CMFCToolBarMenuButton))) {
            items.push_back(static_cast<CMFCToolBarMenuButton*>(button));
            continue;
        }
        auto item = std::make_unique<CMFCToolBarMenuButton>(button->m_nID, nullptr, button->GetImage(),
                                                            button->m_strText, button->m_bUserButton);
        item->m_nStyle = button->m_nStyle;
        state.ownedItems.insert(item.get());
        items.push_back(item.release());
    }
    for (auto* old : state.items)
        if (std::find(items.begin(), items.end(), old) == items.end() && state.ownedItems.erase(old)) delete old;
    state.items.swap(items);
    state.selected = -1;
    BindPopupItems(popup, state);
}

std::shared_ptr<std::remove_pointer_t<HMENU>> PopupMenuLifetime(const CMFCToolBarMenuButton* button, HMENU menu) {
    const auto it = g_menuButtonStates.find(button);
    return it != g_menuButtonStates.end() && it->second.ownedMenu.get() == menu ? it->second.ownedMenu : nullptr;
}

bool CanSavePopupItems(const PopupMenuState& state) {
    if (state.saving) return false;
    if (state.contextMenu) return state.menu != nullptr;
    return state.parentButton && !state.parentButton->IsMenuPaletteMode() &&
           !openmfc::detail::cmfccustomizebutton::AsCustomizeButton(state.parentButton);
}

bool StorePopupItems(CMFCPopupMenu* popup) {
    const auto it = g_popupMenuStates.find(popup);
    if (it == g_popupMenuStates.end() || !CanSavePopupItems(it->second)) return false;
    auto& state = it->second;
    struct SaveGuard {
        CMFCPopupMenu* popup;
        ~SaveGuard() {
            const auto it = g_popupMenuStates.find(popup);
            if (it != g_popupMenuStates.end()) it->second.saving = false;
        }
    } guard{popup};
    state.saving = true;
    if (state.contextMenu) {
        CMFCPopupMenuBar bar;
        for (auto* item : state.items) {
            if (!item) continue;
            auto copy = std::make_unique<CMFCToolBarMenuButton>(*item);
            if (openmfc::detail::Virtual<210>(impl__InsertButton_CMFCToolBar__MEAAHPEAVCMFCToolBarButton__H_Z)(
                    &bar, copy.get(), -1) < 0) return false;
            copy.release();
        }
        return impl__afxMenuHash__3VCMenuHash__A.SaveMenuBar(state.menu, &bar) != FALSE;
    }
    const auto menu = ExportPopupMenuItems(state.items);
    if (!menu) return false;
    state.parentButton->CreateFromMenu(menu.get());
    return true;
}

bool SavePopupBranch(CMFCPopupMenu* popup) {
    const auto it = g_popupMenuStates.find(popup);
    if (it == g_popupMenuStates.end() || !CanSavePopupItems(it->second)) return false;
    if (it->second.childPopup) SavePopupBranch(it->second.childPopup);
    return StorePopupItems(popup);
}

extern "C" int MS_ABI impl__IsCustomizePane_CFrameImpl__IEBAHPEBVCMFCPopupMenu___Z(const void*, const void*);
extern "C" void MS_ABI impl__ShowQuickCustomizePane_CFrameImpl__IEAAXPEAVCMFCPopupMenu___Z(void*, void*);

void ActivatePopupRow(CMFCPopupMenu* popup, bool submenuOnly, bool keyboard) {
    auto& state = g_popupMenuStates.at(popup);
    auto* item = popup->GetSelItem();
    if (!CanSelectMenuRow(item)) return;
    if (auto* customize = openmfc::detail::cmfccustomizemenubutton::AsCustomizeItem(item)) {
        if (!submenuOnly && !customize->OnClickMenuItem()) RootPopup(popup)->CloseMenu(TRUE);
        return;
    }
    if (state.dropDownList) {
        if (!submenuOnly) {
            const HWND window = popup->GetSafeHwnd();
            state.dropDownList->OnChooseItem(item->m_nID);
            if (::IsWindow(window)) ::SendMessageW(window, WM_CLOSE, 0, 0);
        }
        return;
    }
    if (!item->m_listCommands.IsEmpty()) {
        if (state.childPopup && state.childPopup->GetSafeHwnd()) return;
        CRect anchor;
        const CRect row = PopupRowBounds(state, state.selected);
        if (!anchor.IntersectRect(row, state.viewport)) return;
        ::MapWindowPoints(popup->GetSafeHwnd(), nullptr, reinterpret_cast<POINT*>(&anchor), 2);
        auto child = std::make_unique<CMFCPopupMenu>();
        auto& childState = g_popupMenuStates[child.get()];
        childState.parent = popup;
        childState.parentPopup = popup;
        childState.parentWindow = popup->GetSafeHwnd();
        childState.commandWindow = state.commandWindow;
        childState.menu = item->RefreshMenuHandle();
        if (!childState.menu) return;
        childState.parentButton = item;
        child->m_pParentBtn = item;
        child->m_bTrackMode = popup->m_bTrackMode;
        child->m_pMessageWnd = popup->m_pMessageWnd;
        child->m_bAutoDestroy = FALSE;
        child->m_hMenu = childState.menu;
        childState.menuLifetime = PopupMenuLifetime(item, childState.menu);
        if (!childState.menuLifetime) childState.menuLifetime = state.menuLifetime;
        SetPopupTearOff(childState, *item);
        ImportMenuIntoPopupItems(childState.menu, childState.items, childState.ownedItems);
        if (impl__IsCustomizePane_CFrameImpl__IEBAHPEBVCMFCPopupMenu___Z(nullptr, child.get()))
            impl__ShowQuickCustomizePane_CFrameImpl__IEAAXPEAVCMFCPopupMenu___Z(nullptr, child.get());
        BindPopupItems(*child, childState);
        if (CreatePopupWindow(child.get(), *static_cast<const RECT*>(anchor), true)) {
            childState.deleteOnClose = true;
            state.childPopup = child.release();
            item->m_pPopupMenu = state.childPopup;
            if (keyboard) StepPopupSelection(state.childPopup, -1, 1);
        }
    } else if (!submenuOnly && item->m_nID && item->m_nID != UINT(-1)) {
        const UINT command = item->m_nID;
        const HWND owner = state.commandWindow;
        auto* root = RootPopup(popup);
        root->m_nLastCommandID = command;
        auto* result = g_popupMenuStates.at(root).trackedCommand;
        if (result) *result = command;
        const bool systemMenu = root->m_pParentBtn &&
            root->m_pParentBtn->IsKindOf(RUNTIME_CLASS(CMFCToolBarSystemMenuButton));
        auto* bar = MenuBarOf(g_popupMenuStates.at(root));
        root->CloseMenu(TRUE);
        if (bar && ::IsWindow(bar->GetSafeHwnd()) && ::GetFocus() == bar->GetSafeHwnd()) {
            openmfc::detail::Virtual<218>(impl__Deactivate_CMFCToolBar__UEAAXXZ)(bar);
            openmfc::detail::Virtual<219>(impl__RestoreFocus_CMFCToolBar__UEAAXXZ)(bar);
        }
        if (!result) ::PostMessageW(owner, systemMenu ? WM_SYSCOMMAND : WM_COMMAND, MAKEWPARAM(command, 0), 0);
    }
}

UINT PopupResizeHit(const PopupMenuState& state, POINT client) {
    if (!state.resizeGrip.PtInRect(client)) return HTNOWHERE;
    if (state.minResize.cx <= 0) return state.resizeBarOnTop ? HTTOP : HTBOTTOM;
    const auto& grip = state.resizeGrip;
    const bool inCorner = state.resizeFromLeft ? client.x < grip.left + grip.Height()
                                               : client.x >= grip.right - grip.Height();
    if (!inCorner) return HTNOWHERE;
    if (state.resizeBarOnTop) return state.resizeFromLeft ? HTTOPLEFT : HTTOPRIGHT;
    return state.resizeFromLeft ? HTBOTTOMLEFT : HTBOTTOMRIGHT;
}

UINT PopupResizeHitAtScreen(const CMFCPopupMenu& popup, POINT screen) {
    if (!HasManagedPopupWindow(&popup) || !::ScreenToClient(popup.GetSafeHwnd(), &screen)) return HTNOWHERE;
    return PopupResizeHit(g_popupMenuStates.at(&popup), screen);
}

void SetPopupResizeCursor(UINT hit) {
    LPCWSTR cursor = IDC_ARROW;
    switch (hit) {
    case HTTOP:
    case HTBOTTOM: cursor = IDC_SIZENS; break;
    case HTTOPLEFT:
    case HTBOTTOMRIGHT: cursor = IDC_SIZENWSE; break;
    case HTTOPRIGHT:
    case HTBOTTOMLEFT: cursor = IDC_SIZENESW; break;
    }
    ::SetCursor(::LoadCursorW(nullptr, cursor));
}

bool BeginPopupResize(CMFCPopupMenu& popup, POINT screen, UINT hit) {
    if (!hit || !HasManagedPopupWindow(&popup)) return false;
    auto& state = g_popupMenuStates.at(&popup);
    if (state.resizeHit != HTNOWHERE) return true;
    const HWND window = popup.GetSafeHwnd();
    if (!::GetWindowRect(window, state.resizeStartFrame)) return false;
    state.resizeStartPoint = screen;
    state.resizeStartScroll = state.scrollOffset;
    state.resizeHit = hit;
    ::KillTimer(window, kOpenSubmenuTimer);
    SetScrollDirection(window, state, 0);
    if (state.childPopup) state.childPopup->CloseMenu();
    if (auto* root = RootPopup(&popup)) {
        auto& rootState = g_popupMenuStates.at(root);
        rootState.awaitingButtonRelease = false;
        rootState.pressedScrollArrow = false;
        if (::GetCapture() != root->GetSafeHwnd()) ::SetCapture(root->GetSafeHwnd());
    }
    SetPopupResizeCursor(hit);
    return true;
}

void UpdatePopupResize(CMFCPopupMenu& popup, PopupMenuState& state, POINT screen) {
    const HWND window = popup.GetSafeHwnd();
    RECT client{};
    if (!::GetClientRect(window, &client)) return;
    RECT current{};
    if (!::GetWindowRect(window, &current)) return;
    const auto& start = state.resizeStartFrame;
    const LONG frameWidth = current.right - current.left;
    const LONG frameHeight = current.bottom - current.top;
    const LONG borderWidth = frameWidth - (client.right - client.left);
    const LONG borderHeight = frameHeight - (client.bottom - client.top);
    MONITORINFO monitor{sizeof(monitor)};
    const bool hasMonitor = ::GetMonitorInfoW(::MonitorFromRect(start, MONITOR_DEFAULTTONEAREST), &monitor);
    const auto& work = monitor.rcWork;
    const LONG dy = screen.y - state.resizeStartPoint.y;
    const LONG maxHeight = hasMonitor
        ? (std::max)(1L, state.resizeBarOnTop ? start.bottom - work.top : work.bottom - start.top)
        : LONG(INT_MAX);
    const LONG minHeight = (std::min)(maxHeight, LONG(MinimumPopupFrameHeight(state, static_cast<int>(borderHeight))));
    const LONG height = std::clamp(start.Height() + (state.resizeBarOnTop ? -dy : dy), minHeight, maxHeight);
    LONG width = start.Width();
    const bool resizeWidth = state.resizeHit != HTTOP && state.resizeHit != HTBOTTOM;
    if (resizeWidth) {
        const LONG dx = screen.x - state.resizeStartPoint.x;
        LONG maxWidth = hasMonitor
            ? (std::max)(1L, state.resizeFromLeft ? start.right - work.left : work.right - start.left)
            : LONG(INT_MAX);
        if (state.maxWidth > 0) {
            maxWidth = (std::min)(maxWidth, (std::max)(state.maxWidth, state.minResize.cx) + borderWidth);
        }
        const LONG minWidth = (std::min)(maxWidth, (std::max)(state.minResize.cx, 1) + borderWidth);
        width = std::clamp(start.Width() + (state.resizeFromLeft ? -dx : dx), minWidth, maxWidth);
    }
    const LONG x = resizeWidth && state.resizeFromLeft ? start.right - width : start.left;
    const LONG y = state.resizeBarOnTop ? start.bottom - height : start.top;
    if (x != current.left || y != current.top || width != frameWidth || height != frameHeight)
        ::SetWindowPos(window, nullptr, x, y, width, height, SWP_NOACTIVATE | SWP_NOZORDER);
}

bool TrackPopupResize(CMFCPopupMenu* root, UINT message, POINT screen = {}) {
    if (!root || RootPopup(g_pActivePopupMenu) != root) return false;
    for (auto* popup = g_pActivePopupMenu; popup; popup = g_popupMenuStates.at(popup).parentPopup) {
        auto& state = g_popupMenuStates.at(popup);
        if (state.resizeHit == HTNOWHERE) continue;
        const HWND window = popup->GetSafeHwnd();
        if (message == WM_KEYDOWN) {
            const auto start = state.resizeStartFrame;
            state.resizeHit = HTNOWHERE;
            state.scrollOffset = state.resizeStartScroll;
            ::SetWindowPos(window, nullptr, start.left, start.top, start.Width(), start.Height(),
                           SWP_NOACTIVATE | SWP_NOZORDER);
            UpdatePopupViewport(window, state, true);
            SetPopupResizeCursor(HTNOWHERE);
        } else if (message == WM_MOUSEMOVE || message == WM_LBUTTONUP) {
            SetPopupResizeCursor(state.resizeHit);
            UpdatePopupResize(*popup, state, screen);
            if (message == WM_LBUTTONUP) {
                state.resizeHit = HTNOWHERE;
                CRect actual;
                if (::GetWindowRect(window, actual) && actual != state.resizeStartFrame) state.resizedFrame = actual;
                SetPopupResizeCursor(HTNOWHERE);
            }
        }
        return true;
    }
    return false;
}

void PopupMouseInput(CMFCPopupMenu* root, HWND window, UINT message, LPARAM position) {
    POINT screen{static_cast<short>(LOWORD(position)), static_cast<short>(HIWORD(position))};
    ::ClientToScreen(window, &screen);
    if (!root || RootPopup(g_pActivePopupMenu) != root) return;
    if (TrackPopupResize(root, message, screen)) return;
    if (message == WM_MOUSEMOVE) SetPopupResizeCursor(HTNOWHERE);
    auto& rootState = g_popupMenuStates.at(root);
    for (auto* popup = g_pActivePopupMenu; popup; popup = g_popupMenuStates.at(popup).parentPopup) {
        auto& state = g_popupMenuStates.at(popup);
        if (!state.tearOffTracking) continue;
        POINT client = screen;
        const HWND target = popup->GetSafeHwnd();
        ::ScreenToClient(target, &client);
        if (message == WM_MOUSEMOVE && !state.tearOffGrip.PtInRect(client)) {
            state.tearOffTracking = false;
            ::InvalidateRect(target, state.tearOffGrip, FALSE);
            TearOffPopup(*popup, screen, true);
        } else if (message == WM_LBUTTONUP) {
            state.tearOffTracking = false;
            ::InvalidateRect(target, state.tearOffGrip, FALSE);
        }
        return;
    }
    if (message == WM_LBUTTONDOWN) rootState.awaitingButtonRelease = false;
    if (message == WM_LBUTTONUP) {
        // A tall popup can overlap its opening button after fitting the monitor.
        const bool openingRelease = rootState.awaitingButtonRelease && ::PtInRect(&rootState.anchor, screen);
        rootState.awaitingButtonRelease = false;
        const bool arrowRelease = rootState.pressedScrollArrow;
        rootState.pressedScrollArrow = false;
        if (openingRelease || arrowRelease) return;
    }
    for (auto* popup = g_pActivePopupMenu; popup; popup = g_popupMenuStates.at(popup).parentPopup) {
        const HWND target = popup->GetSafeHwnd();
        RECT client{};
        POINT point = screen;
        if (!::GetClientRect(target, &client) || !::ScreenToClient(target, &point) || !::PtInRect(&client, point)) {
            continue;
        }
        auto& state = g_popupMenuStates.at(popup);
        if (state.resizeGrip.PtInRect(point)) {
            const UINT hit = PopupResizeHit(state, point);
            if (message == WM_LBUTTONDOWN && hit) BeginPopupResize(*popup, screen, hit);
            if (message == WM_MOUSEMOVE && hit) SetPopupResizeCursor(hit);
            return;
        }
        if (state.tearOffGrip.PtInRect(point)) {
            SelectPopupRow(popup, -1);
            if (message == WM_LBUTTONDOWN) {
                state.tearOffTracking = true;
                ::InvalidateRect(target, state.tearOffGrip, FALSE);
            }
            return;
        }
        if (state.scrollBar && state.maxScrollOffset && point.x >= state.viewport.right) {
            if (message == WM_LBUTTONDOWN) {
                ::ScreenToClient(state.scrollBar, &screen);
                const HWND scrollBar = state.scrollBar, focus = ::GetFocus();
                ::SendMessageW(scrollBar, WM_LBUTTONDOWN, MK_LBUTTON, MAKELPARAM(screen.x, screen.y));
                if (::IsWindow(target)) {
                    if (::GetFocus() == scrollBar) ::SetFocus(focus);
                    if (!::GetCapture()) ::SetCapture(target);
                }
            }
            return;
        }
        const int direction = ScrollDirectionAt(state, point);
        SetScrollDirection(target, state, direction);
        if (direction) {
            SelectPopupRow(popup, -1);
            if (message == WM_LBUTTONDOWN) {
                rootState.pressedScrollArrow = true;
                ScrollPopup(popup, state, direction < 0 ? SB_LINEUP : SB_LINEDOWN);
            }
            return;
        }
        if (!state.viewport.PtInRect(point)) return;
        const int y = point.y - state.viewport.top + state.scrollOffset;
        const auto row = std::partition_point(state.rows.begin(), state.rows.end(),
            [y](const CRect& bounds) { return bounds.bottom <= y; });
        if (row == state.rows.end()) return;
        const int index = static_cast<int>(row - state.rows.begin());
        auto* item = popup->GetMenuItem(index);
        const bool selectable = CanSelectMenuRow(item);
        const bool changed = state.selected != index;
        SelectPopupRow(popup, selectable ? index : -1);
        if (!::IsWindow(target)) return;
        if (message == WM_LBUTTONUP) {
            ActivatePopupRow(popup, false, false);
        } else if (message == WM_MOUSEMOVE && changed && selectable && item->HasMenu()) {
            UINT delay = 400;
            ::SystemParametersInfoW(SPI_GETMENUSHOWDELAY, 0, &delay, 0);
            ::SetTimer(target, kOpenSubmenuTimer, delay, nullptr);
        }
        return;
    }
    if (message == WM_LBUTTONDOWN || message == WM_RBUTTONDOWN) {
        root->CloseMenu(TRUE);
    } else if (message == WM_MOUSEMOVE && ::IsWindow(rootState.parentWindow)) {
        // The menu has the mouse capture. The bar opens the menu of another button below the mouse.
        auto* bar = static_cast<CWnd*>(CWnd::FromHandlePermanent(rootState.parentWindow));
        RECT client{};
        POINT point = screen;
        if (bar && bar->IsKindOf(RUNTIME_CLASS(CMFCToolBar)) && !bar->IsKindOf(RUNTIME_CLASS(CMFCPopupMenuBar)) &&
            ::ScreenToClient(bar->m_hWnd, &point) && ::GetClientRect(bar->m_hWnd, &client) && ::PtInRect(&client, point))
            ::SendMessageW(bar->m_hWnd, WM_MOUSEMOVE, 0, MAKELPARAM(point.x, point.y));
    }
}

enum class PopupAnimation : UINT { None, Unfold, Slide, Fade, System = 999 };

PopupAnimation PopupEffect(const CMFCPopupMenu& popup) {
    if (popup.m_bDisableAnimation || impl__m_bCustomizeMode_CMFCToolBar__1HA) return PopupAnimation::None;
    auto effect = static_cast<PopupAnimation>(impl__m_AnimationType_CMFCPopupMenu__1W4ANIMATION_TYPE_1_A);
    if (effect == PopupAnimation::System) {
        auto* data = impl__afxGlobalData__3UAFX_GLOBAL_DATA__A;
        if (!At<BOOL>(data, 0x26c)) return PopupAnimation::None;
        return At<BOOL>(data, 0x270) ? PopupAnimation::Fade : PopupAnimation::Slide;
    }
    return effect;
}

void ClearPopupAnimation(CMFCPopupMenu& popup) {
    popup.m_bmpScreenSrc.DeleteObject();
    popup.m_bmpScreenDst.DeleteObject();
    popup.m_bmpScreenTmp.DeleteObject();
    popup.m_cFadeSrcBits = popup.m_cFadeDstBits = popup.m_cFadeTmpBits = nullptr;
}

bool CreatePopupBitmap(CBitmap& bitmap, COLORREF*& pixels, HDC dc, LONG width, LONG height) {
    BITMAPINFO info{};
    info.bmiHeader.biSize = sizeof(info.bmiHeader);
    info.bmiHeader.biWidth = width;
    info.bmiHeader.biHeight = -height;
    info.bmiHeader.biPlanes = 1;
    info.bmiHeader.biBitCount = 32;
    void* bits = nullptr;
    auto dib = ::CreateDIBSection(dc, &info, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (!dib) return false;
    if (!bitmap.Attach(dib)) {
        ::DeleteObject(dib);
        return false;
    }
    pixels = static_cast<COLORREF*>(bits);
    return true;
}

bool PreparePopupAnimation(CMFCPopupMenu& popup) {
    ClearPopupAnimation(popup);
    const HWND window = popup.GetSafeHwnd();
    RECT client{};
    POINT origin{};
    if (!::GetClientRect(window, &client) || ::IsRectEmpty(&client) || !::ClientToScreen(window, &origin))
        return false;
    const LONG width = client.right, height = client.bottom;
    CWindowDC desktop(nullptr);
    CDC memory;
    if (!memory.Attach(::CreateCompatibleDC(desktop.GetSafeHdc())) ||
        !CreatePopupBitmap(popup.m_bmpScreenSrc, popup.m_cFadeSrcBits, desktop.GetSafeHdc(), width, height) ||
        !CreatePopupBitmap(popup.m_bmpScreenDst, popup.m_cFadeDstBits, desktop.GetSafeHdc(), width, height) ||
        !CreatePopupBitmap(popup.m_bmpScreenTmp, popup.m_cFadeTmpBits, desktop.GetSafeHdc(), width, height)) {
        ClearPopupAnimation(popup);
        return false;
    }
    HDC dc = memory.GetSafeHdc();
    auto old = ::SelectObject(dc, popup.m_bmpScreenSrc.GetSafeHandle());
    ::BitBlt(dc, 0, 0, width, height, desktop.GetSafeHdc(), origin.x, origin.y, SRCCOPY);
    ::SelectObject(dc, popup.m_bmpScreenDst.GetSafeHandle());
    if (const auto it = g_popupMenuStates.find(&popup); it != g_popupMenuStates.end())
        PaintPopup(popup, it->second, dc, client);
    ::SelectObject(dc, old);
    ::GdiFlush();
    return true;
}

bool PaintAnimatedPopup(CMFCPopupMenu& popup, CDC& dc) {
    const auto effect = PopupEffect(popup);
    if (effect == PopupAnimation::None || popup.m_bAnimationIsDone) return false;
    RECT client{};
    BITMAP source{};
    if (!::GetClientRect(popup.GetSafeHwnd(), &client)) return false;
    const int width = client.right, height = client.bottom;
    if (!popup.m_cFadeSrcBits || !popup.m_cFadeDstBits || !popup.m_cFadeTmpBits ||
        !::GetObjectW(popup.m_bmpScreenSrc.GetSafeHandle(), sizeof(source), &source) ||
        source.bmWidth != width || source.bmHeight != height) {
        if (!PreparePopupAnimation(popup)) return false;
    }
    const int percent = std::clamp(popup.m_iFadePercent, 0, 100);
    auto* src = popup.m_cFadeSrcBits;
    auto* dst = popup.m_cFadeDstBits;
    auto* tmp = popup.m_cFadeTmpBits;
    const size_t count = size_t(width) * height;
    if (effect == PopupAnimation::Fade) {
        for (size_t i = 0; i < count; ++i) {
            const COLORREF a = src[i], b = dst[i];
            const auto mix = [percent](unsigned x, unsigned y) { return (x * (100 - percent) + y * percent) / 100; };
            tmp[i] = RGB(mix(GetRValue(a), GetRValue(b)), mix(GetGValue(a), GetGValue(b)),
                         mix(GetBValue(a), GetBValue(b)));
        }
    } else {
        const int shownWidth = effect == PopupAnimation::Unfold ? ::MulDiv(width, percent, 100) : width;
        const int shownHeight = ::MulDiv(height, percent, 100);
        popup.m_AnimSize = CSize(shownWidth, shownHeight);
        const int x = popup.m_bIsAnimRight ? 0 : width - shownWidth;
        const int y = popup.m_bIsAnimDown ? 0 : height - shownHeight;
        std::copy_n(src, count, tmp);
        for (int row = 0; row < shownHeight; ++row)
            std::copy_n(dst + (row + height - shownHeight - y) * width + width - shownWidth - x,
                        shownWidth, tmp + (row + y) * width + x);
    }
    CDC memory;
    if (!memory.Attach(::CreateCompatibleDC(dc.GetSafeHdc()))) return false;
    HDC surface = memory.GetSafeHdc();
    auto old = ::SelectObject(surface, popup.m_bmpScreenTmp.GetSafeHandle());
    const BOOL copied = ::BitBlt(dc.GetSafeHdc(), 0, 0, width, height, surface, 0, 0, SRCCOPY);
    ::SelectObject(surface, old);
    ::GdiFlush();
    return copied != FALSE;
}

void StepPopupAnimation(CMFCPopupMenu& popup) {
    const HWND window = popup.GetSafeHwnd();
    popup.m_iFadePercent = (std::min)(100, popup.m_iFadePercent + 10);
    if (popup.m_iFadePercent == 100 || PopupEffect(popup) == PopupAnimation::None) {
        ::KillTimer(window, kPopupAnimationTimer);
        popup.m_bAnimationIsDone = TRUE;
        popup.m_AnimSize = popup.m_FinalSize;
        ClearPopupAnimation(popup);
        ::ShowWindow(Bar(popup).GetSafeHwnd(), SW_SHOWNOACTIVATE);
    }
    ::RedrawWindow(window, nullptr, nullptr, RDW_INVALIDATE | RDW_ALLCHILDREN);
}

LRESULT CALLBACK PopupBarWindowProc(HWND window, UINT message, WPARAM wp, LPARAM lp,
                                   UINT_PTR id, DWORD_PTR data) {
    auto* popup = reinterpret_cast<CMFCPopupMenu*>(data);
    if (message == WM_NCDESTROY) {
        ::RemoveWindowSubclass(window, PopupBarWindowProc, id);
    } else if (message == WM_NCHITTEST) {
        return HTTRANSPARENT; // The frame owns tracking and capture.
    } else if (message == WM_ERASEBKGND) {
        return TRUE;
    } else if (message == WM_PAINT || message == WM_PRINTCLIENT) {
        auto state = g_popupMenuStates.find(popup);
        if (state != g_popupMenuStates.end()) {
            PAINTSTRUCT paint{};
            const HDC dc = message == WM_PAINT ? ::BeginPaint(window, &paint) : reinterpret_cast<HDC>(wp);
            RECT client{};
            if (dc && ::GetClientRect(popup->GetSafeHwnd(), &client)) {
                const auto& view = state->second.viewport;
                const int saved = ::SaveDC(dc);
                if (saved) {
                    ::OffsetViewportOrgEx(dc, -view.left, -view.top, nullptr);
                    PaintPopup(*popup, state->second, dc, client, false);
                    ::RestoreDC(dc, saved);
                }
            }
            if (message == WM_PAINT) ::EndPaint(window, &paint);
            return 0;
        }
    }
    return ::DefSubclassProc(window, message, wp, lp);
}

bool CreatePopupBar(CMFCPopupMenu& popup) {
    auto& state = g_popupMenuStates[&popup];
    auto& bar = Bar(popup);
    if (bar.GetSafeHwnd()) return ::IsWindow(bar.GetSafeHwnd()) != FALSE;
    if (state.parentPopup) popup.m_iMaxWidth = state.parentPopup->m_iMaxWidth;
    state.maxWidth = popup.m_iMaxWidth;
    bar.m_iMaxWidth = popup.m_iMaxWidth;
    bar.m_iMinWidth = impl__m_nMinWidth_CMFCPopupMenu__1HA;
    bar.m_bTrackMode = popup.m_bTrackMode;
    if (popup.m_pParentBtn && popup.m_pParentBtn->IsMenuPaletteMode()) {
        bar.m_bPaletteMode = bar.m_bDisableSideBarInXPMode = TRUE;
        bar.m_bPaletteRows = popup.m_pParentBtn->GetPaletteRows();
    }
    popup.m_bAnimationIsDone = PopupEffect(popup) == PopupAnimation::None;
    const DWORD style = WS_CHILD | WS_CLIPSIBLINGS | CBRS_TOP | CBRS_TOOLTIPS |
                        (popup.m_bAnimationIsDone ? WS_VISIBLE : 0);
    if (!bar.CMFCToolBar::Create(&popup, style, 1)) return false;
    bar.m_hWndOwner = ::GetParent(popup.GetSafeHwnd());
    if (!::SetWindowSubclass(bar.GetSafeHwnd(), PopupBarWindowProc, reinterpret_cast<UINT_PTR>(&bar),
                             reinterpret_cast<DWORD_PTR>(&popup))) {
        bar.DestroyWindow();
        return false;
    }
    if (popup.m_hMenu) {
        state.creating = true;
        const BOOL filled = openmfc::detail::Virtual<127>(impl__InitMenuBar_CMFCPopupMenu__MEAAHXZ)(&popup);
        state.creating = false;
        if (!filled) return false;
        TakeBarItems(popup, state);
    } else {
        BindPopupItems(popup, state);
    }
    UpdatePopupViewport(popup.GetSafeHwnd(), state, true);
    return true;
}

LRESULT HandlePopupMessage(CMFCPopupMenu* popup, HWND window, UINT message, WPARAM wp, LPARAM lp) {
    const auto entry = g_popupMenuStates.find(popup);
    if (entry == g_popupMenuStates.end()) return ::DefWindowProcW(window, message, wp, lp);
    auto& state = entry->second;
    switch (message) {
    case WM_CREATE:
        return impl__OnCreate_CMFCPopupMenu__IEAAHPEAUtagCREATESTRUCTW___Z(popup, reinterpret_cast<CREATESTRUCTW*>(lp));
    case WM_PAINT:
        impl__OnPaint_CMFCPopupMenu__IEAAXXZ(popup);
        return 0;
    case WM_PRINTCLIENT: {
        RECT bounds{};
        if (wp && ::GetClientRect(window, &bounds)) PaintPopup(*popup, state, reinterpret_cast<HDC>(wp), bounds);
        return 0;
    }
    case WM_SIZE:
        UpdatePopupViewport(window, state, true);
        return 0;
    case WM_MOUSEACTIVATE:
        return MA_NOACTIVATE;
    case WM_NCHITTEST: {
        const POINT screen{GET_X_LPARAM(lp), GET_Y_LPARAM(lp)};
        if (const UINT hit = PopupResizeHitAtScreen(*popup, screen)) return hit;
        break;
    }
    case WM_SETCURSOR:
        if (const UINT hit = LOWORD(lp); hit >= HTTOP && hit <= HTBOTTOMRIGHT) {
            SetPopupResizeCursor(hit);
            return TRUE;
        }
        break;
    case WM_NCLBUTTONDOWN: {
        const POINT screen{GET_X_LPARAM(lp), GET_Y_LPARAM(lp)};
        const UINT hit = PopupResizeHitAtScreen(*popup, screen);
        if (hit && !state.closing && BeginPopupResize(*popup, screen, hit)) return 0;
        break;
    }
    case WM_NCMOUSEMOVE:
    case WM_NCLBUTTONUP: {
        const POINT screen{GET_X_LPARAM(lp), GET_Y_LPARAM(lp)};
        if (TrackPopupResize(RootPopup(popup), message == WM_NCMOUSEMOVE ? WM_MOUSEMOVE : WM_LBUTTONUP, screen))
            return 0;
        break;
    }
    case WM_MOUSEMOVE:
    case WM_LBUTTONDOWN:
    case WM_LBUTTONUP:
    case WM_RBUTTONDOWN:
        if (!state.closing) PopupMouseInput(RootPopup(popup), window, message, lp);
        return 0;
    case WM_MOUSEWHEEL: {
        auto* active = g_pActivePopupMenu;
        if (active && RootPopup(active) == RootPopup(popup)) {
            ScrollPopupWheel(active, g_popupMenuStates.at(active), GET_WHEEL_DELTA_WPARAM(wp));
        }
        return 0;
    }
    case WM_VSCROLL:
        if (!lp || reinterpret_cast<HWND>(lp) == state.scrollBar) {
            const UINT code = LOWORD(wp);
            UINT position = HIWORD(wp);
            if (lp && (code == SB_THUMBTRACK || code == SB_THUMBPOSITION)) {
                SCROLLINFO info{sizeof(info), SIF_TRACKPOS};
                if (::GetScrollInfo(state.scrollBar, SB_CTL, &info)) position = info.nTrackPos;
            }
            ScrollPopup(popup, state, code, position);
        }
        return 0;
    case WM_TIMER:
        if (wp == kPopupAnimationTimer) {
            StepPopupAnimation(*popup);
            return 0;
        }
        if (wp == kPopupScrollTimer) {
            ScrollPopupOnHover(popup, state);
            return 0;
        }
        if (wp == kOpenSubmenuTimer) {
            ::KillTimer(window, kOpenSubmenuTimer);
            POINT cursor{};
            if (::GetCursorPos(&cursor) && ::ScreenToClient(window, &cursor) &&
                state.selected >= 0 && state.viewport.PtInRect(cursor) &&
                PopupRowBounds(state, state.selected).PtInRect(cursor)) {
                ActivatePopupRow(popup, true, false);
            }
            return 0;
        }
        break;
    case WM_KEYDOWN: {
        auto* active = g_pActivePopupMenu;
        if (!active || RootPopup(active) != RootPopup(popup)) break;
        auto& itemState = g_popupMenuStates.at(active);
        if (TrackPopupResize(RootPopup(popup), wp == VK_ESCAPE ? WM_KEYDOWN : WM_NULL)) return 0;
        switch (wp) {
        case VK_HOME: StepPopupSelection(active, -1, 1); return 0;
        case VK_END: StepPopupSelection(active, 0, -1); return 0;
        case VK_DOWN: StepPopupSelection(active, itemState.selected, 1); return 0;
        case VK_UP: StepPopupSelection(active, itemState.selected < 0 ? 0 : itemState.selected, -1); return 0;
        case VK_PRIOR: PagePopupSelection(active, itemState, -1); return 0;
        case VK_NEXT: PagePopupSelection(active, itemState, 1); return 0;
        case VK_RETURN: ActivatePopupRow(active, false, true); return 0;
        case VK_TAB:
            if (itemState.dropDownList) break;
            if (::GetKeyState(VK_SHIFT) < 0) StepPopupSelection(active, itemState.selected < 0 ? 0 : itemState.selected, -1);
            else StepPopupSelection(active, itemState.selected, 1);
            return 0;
        case VK_RIGHT:
            if (!itemState.dropDownList) {
                auto* item = active->GetSelItem();
                if (CanSelectMenuRow(item) && !item->m_listCommands.IsEmpty()) ActivatePopupRow(active, true, true);
                else OpenNeighborMenu(active, 1);
                return 0;
            }
            break;
        case VK_LEFT:
            if (!itemState.dropDownList) {
                if (itemState.parentPopup) active->CloseMenu();
                else OpenNeighborMenu(active, -1);
                return 0;
            }
            break;
        case VK_ESCAPE: {
            // The keyboard then moves along the menu bar.
            auto* bar = itemState.parentPopup ? nullptr : MenuBarOf(itemState);
            active->CloseMenu(TRUE);
            if (bar && ::IsWindow(bar->GetSafeHwnd())) ::SetFocus(bar->GetSafeHwnd());
            return 0;
        }
        }
        if (!itemState.dropDownList && ActivateMnemonic(active, static_cast<UINT>(wp))) return 0;
        if (itemState.dropDownList) {
            if (const HWND edit = itemState.dropDownList->EditWindow()) ::SendMessageW(edit, message, wp, lp);
            return 0;
        }
        break;
    }
    case WM_CHAR:
        if (state.dropDownList) {
            if (const HWND edit = state.dropDownList->EditWindow()) ::SendMessageW(edit, message, wp, lp);
            return 0;
        }
        break;
    case WM_CAPTURECHANGED:
        if (reinterpret_cast<HWND>(lp) == window) break;
        if (g_pActivePopupMenu && g_pActivePopupMenu != popup &&
            g_popupMenuStates.at(g_pActivePopupMenu).preserveActive) break;
        if (state.scrollBar && reinterpret_cast<HWND>(lp) == state.scrollBar) break;
        if (state.closing || state.parentPopup || popup->m_pMenuCustomizationPage) break;
        popup->CloseMenu();
        return 0;
    case WM_KILLFOCUS:
        // Windows also reports a change of the focus from the popup to itself.
        if (reinterpret_cast<HWND>(wp) == window) break;
        if (g_pActivePopupMenu && g_pActivePopupMenu != popup &&
            g_popupMenuStates.at(g_pActivePopupMenu).preserveActive) break;
        if (state.scrollBar && reinterpret_cast<HWND>(wp) == state.scrollBar) break;
        if (state.closing || state.parentPopup || popup->m_pMenuCustomizationPage) break;
        popup->CloseMenu();
        return 0;
    case WM_ACTIVATEAPP:
        if (!wp && !state.closing && !state.parentPopup && !popup->m_pMenuCustomizationPage) {
            popup->CloseMenu();
            return 0;
        }
        break;
    case WM_CANCELMODE:
    case WM_CLOSE:
        popup->CloseMenu(TRUE);
        return 0;
    case WM_DESTROY:
        ::KillTimer(window, kPopupAnimationTimer);
        ClearPopupAnimation(*popup);
        impl__OnDestroy_CMFCPopupMenu__IEAAXXZ(popup);
        break;
    case WM_NCDESTROY: {
        const bool save = !state.closing && (!state.parentPopup || !g_popupMenuStates.at(state.parentPopup).closing);
        state.closing = true;
        if (save) popup->SaveState();
        state.scrollBar = nullptr;
        if (state.dropDownList) state.dropDownList->m_bScrollable = FALSE;
        if (state.childPopup) state.childPopup->CloseMenu();
        if (state.parentPopup) {
            auto& parent = g_popupMenuStates.at(state.parentPopup);
            if (parent.childPopup == popup) parent.childPopup = nullptr;
        }
        popup->m_bShown = FALSE;
        if (g_pActivePopupMenu == popup) {
            SetActivePopup(state.parentPopup);
            if (state.preserveActive && state.previousMenu) {
                for (auto& previous : g_popupMenuStates) {
                    if (previous.first->GetSafeHwnd() == state.previousMenu && !previous.second.closing) {
                        SetActivePopup(const_cast<CMFCPopupMenu*>(previous.first));
                        ::SetCapture(state.previousMenu);
                        break;
                    }
                }
            }
        }
        if (state.parentButton) state.parentButton->OnPopupClosed(popup, state.parentWindow);
        const bool deleteOnClose = state.deleteOnClose;
        ::SetWindowLongPtrW(window, GWLP_USERDATA, 0);
        popup->Detach();
        const LRESULT result = ::DefWindowProcW(window, message, wp, lp);
        if (deleteOnClose) openmfc::detail::Virtual<74>(impl__PostNcDestroy_CMFCPopupMenu__MEAAXXZ)(popup);
        return result;
    }
    }
    return ::DefWindowProcW(window, message, wp, lp);
}

LRESULT CALLBACK PopupWindowProc(HWND window, UINT message, WPARAM wp, LPARAM lp) {
    if (message == WM_NCCREATE) {
        auto* create = reinterpret_cast<const CREATESTRUCTW*>(lp);
        auto* popup = static_cast<CMFCPopupMenu*>(create->lpCreateParams);
        if (!popup->Attach(window)) return FALSE;
        ::SetWindowLongPtrW(window, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(popup));
        popup->PreSubclassWindow();
    }
    auto* popup = reinterpret_cast<CMFCPopupMenu*>(::GetWindowLongPtrW(window, GWLP_USERDATA));
    // The object gets the message first: a derived class can have handlers of its own.
    return popup ? impl__AfxCallWndProc__YA_JPEAVCWnd__PEAUHWND____I_K_J_Z(popup, window, message, wp, lp)
                 : ::DefWindowProcW(window, message, wp, lp);
}

bool CreatePopupWindow(CMFCPopupMenu* popup, const RECT& anchor, bool toSide) {
    auto& state = g_popupMenuStates.at(popup);
    if (state.items.empty()) return false;
    if (state.preserveActive && g_pActivePopupMenu && g_pActivePopupMenu != popup)
        state.previousMenu = RootPopup(g_pActivePopupMenu)->GetSafeHwnd();
    UpdateCommandLooks(state);
    const HINSTANCE instance = ::GetModuleHandleW(nullptr);
    WNDCLASSW cls{};
    cls.lpfnWndProc = PopupWindowProc;
    cls.hInstance = instance;
    cls.hCursor = ::LoadCursorW(nullptr, IDC_ARROW);
    cls.lpszClassName = kPopupWindowClass;
    if (!::RegisterClassW(&cls) && ::GetLastError() != ERROR_CLASS_ALREADY_EXISTS) return false;

    state.anchor = anchor;
    state.opensToSide = toSide;
    state.resizeFromLeft = state.parentWindow &&
        (::GetWindowLongPtrW(state.parentWindow, GWL_EXSTYLE) & WS_EX_LAYOUTRTL) != 0;
    const RECT frame = PopupWindowBounds(*popup, state);
    popup->m_ptLocation = popup->m_ptLocationInitial = CPoint(frame.left, frame.top);
    popup->m_FinalSize = CSize(frame.right - frame.left, frame.bottom - frame.top);
    const HWND owner = state.parentWindow ? ::GetAncestor(state.parentWindow, GA_ROOTOWNER) : nullptr;
    const HWND window = ::CreateWindowExW(kPopupExStyle, kPopupWindowClass, L"", kPopupStyle,
                                          frame.left, frame.top, frame.right - frame.left, frame.bottom - frame.top,
                                          owner, nullptr, instance, popup);
    if (!window) return false;
    UpdatePopupViewport(window, state, true);
    SetActivePopup(popup);
    if (const openmfc::detail::menu::Frame frame(*popup); frame) {
        const bool show = frame.Show(popup);
        if (!::IsWindow(window)) return false;
        if (!show) {
            ::DestroyWindow(window);
            return false;
        }
        TakeBarItems(*popup, state);
        UpdateCommandLooks(state);
        RelayoutPopup(popup, state);
        popup->m_ptLocationInitial = popup->m_ptLocation;
        RECT size{};
        ::GetWindowRect(window, &size);
        popup->m_FinalSize = CSize(size.right - size.left, size.bottom - size.top);
    }
    impl__NotifyParentDlg_CMFCPopupMenu__IEAAHH_Z(popup, TRUE);
    popup->m_bShown = TRUE;
    if (!popup->m_bAnimationIsDone) {
        popup->m_iFadePercent = 0;
        popup->m_bIsAnimRight = !state.rightAlign;
        popup->m_bIsAnimDown = !state.resizeBarOnTop;
        if (!PreparePopupAnimation(*popup) ||
            !::SetTimer(window, kPopupAnimationTimer, impl__m_AnimationSpeed_CMFCPopupMenu__1IA, nullptr)) {
            popup->m_bAnimationIsDone = TRUE;
            ClearPopupAnimation(*popup);
            ::ShowWindow(Bar(*popup).GetSafeHwnd(), SW_SHOWNOACTIVATE);
        }
    }
    ::ShowWindow(window, SW_SHOWNOACTIVATE);
    // Commands without a handler are disabled from the start, not from the next idle time.
    if (Bar(*popup).GetSafeHwnd() && !popup->m_pMenuCustomizationPage)
        ::SendMessageW(Bar(*popup).GetSafeHwnd(), kIdleUpdateCmdUI, TRUE, 0);
    if (!::IsWindow(window)) return false;
    // The focus stays where it is, and the frame stays active. Frames, dialogs
    // and TrackPopupMenu send the keys here.
    if (!state.parentPopup && !popup->m_pMenuCustomizationPage) ::SetCapture(window);
    return ::IsWindow(window) != FALSE;
}

bool LoadContextItems(PopupMenuState& state) {
    CMFCPopupMenuBar bar;
    if (!impl__afxMenuHash__3VCMenuHash__A.LoadMenuBar(state.menu, &bar)) return false;
    ImportMenuIntoPopupItems(nullptr, state.items, state.ownedItems);
    for (int i = 0; i < bar.GetCount(); ++i) {
        auto* item = bar.GetButton(i);
        if (!item) continue;
        auto button = std::make_unique<CMFCToolBarMenuButton>();
        button->CopyFrom(*item);
        state.ownedItems.insert(button.get());
        state.items.push_back(button.release());
    }
    return !state.items.empty();
}

void SetPopupItems(PopupMenuState& state, CWnd* parent, HMENU menu, BOOL locked, BOOL mainMenu,
                   bool keepItems = false) {
    state.parent = parent;
    state.parentWindow = parent ? parent->GetSafeHwnd() : nullptr;
    state.menu = menu;
    state.menuLifetime.reset();
    state.parentButton = nullptr;
    state.locked = locked != FALSE;
    state.mainMenu = mainMenu != FALSE;
    state.selected = -1;
    state.resizedFrame.SetRectEmpty();
    state.resizeHit = HTNOWHERE;
    state.scrollOffset = 0;
    state.scrollDirection = 0;
    state.wheelRemainder = 0;
    state.pressedScrollArrow = false;
    state.awaitingButtonRelease = false;
    state.tearOffId = 0;
    state.tearOffTitle.Empty();
    state.tearOffGrip.SetRectEmpty();
    state.tearOffTracking = false;
    state.closing = false;
    state.previousFocus = ::GetFocus();
    if (!keepItems) {
        openmfc::detail::SetupActiveTearOffMenus(menu);
        if (!state.contextMenu || !LoadContextItems(state))
            ImportMenuIntoPopupItems(menu, state.items, state.ownedItems);
    }
}
} // namespace

bool openmfc::detail::mfccore::ReloadPopupItems(CMFCPopupMenu& popup, HMENU menu, bool useCache) {
    if (menu && !::IsMenu(menu)) return false;
    auto& state = g_popupMenuStates[&popup];
    if (state.childPopup) state.childPopup->CloseMenu();
    state.menu = menu;
    popup.m_hMenu = menu;
    if (menu) {
        openmfc::detail::SetupActiveTearOffMenus(menu);
        if (!useCache || !state.contextMenu || !LoadContextItems(state))
            ImportMenuIntoPopupItems(menu, state.items, state.ownedItems);
    }
    state.selected = -1;
    state.scrollOffset = 0;
    BindPopupItems(popup, state);
    RelayoutPopup(&popup, state);
    return true;
}

void openmfc::detail::mfccore::SelectDropDownPopupRow(DropDownListBox& list, int index) {
    auto& state = g_popupMenuStates.at(&list);
    if (!CanSelectMenuRow(list.GetMenuItem(index))) return;
    SetPopupScrollOffset(&list, state, state.rows[index].top);
    SelectPopupRow(&list, index);
}

bool openmfc::detail::IsManagedTearOffToolbar(const CBasePane& pane) {
    return ::GetPropW(pane.GetSafeHwnd(), kTearOffToolbarProperty) == &pane;
}

bool openmfc::detail::CaptureTearOffToolbar(
    CFrameWnd& frame, CBasePane& pane, TearOffToolbarProfile& profile) {
    if (!pane.IsKindOf(RUNTIME_CLASS(CMFCToolBar))) return false;
    auto& bar = static_cast<CMFCToolBar&>(pane);
    const HWND window = bar.GetSafeHwnd();
    profile.id = static_cast<UINT>(::GetDlgCtrlID(window));
    if (!profile.id || profile.id == UINT(-1) || bar.GetCount() <= 0) return false;
    auto* mini = FloatingToolbarFrame(bar);
    if (!::GetWindowRect(mini ? mini->GetSafeHwnd() : window, profile.bounds)) return false;
    profile.floating = mini != nullptr;
    if (!profile.floating) {
        ::MapWindowPoints(nullptr, frame.GetSafeHwnd(),
                          reinterpret_cast<POINT*>(static_cast<RECT*>(profile.bounds)), 2);
    }

    const int titleCapacity = ::GetWindowTextLengthW(window) + 1;
    const int titleLength = ::GetWindowTextW(window, profile.title.GetBuffer(titleCapacity), titleCapacity);
    profile.title.ReleaseBuffer(titleLength);
    profile.menu.reset(::CreatePopupMenu());
    if (!profile.menu) return false;
    for (int i = 0; i < bar.GetCount(); ++i) {
        auto* button = bar.GetButton(i);
        if (!button) return false;
        MENUITEMINFOW row{sizeof(row)};
        row.fMask = MIIM_FTYPE | MIIM_STATE | MIIM_ID | MIIM_STRING;
        row.wID = button->m_nID;
        if (button->m_nStyle & TBSTYLE_SEP) row.fType = MFT_SEPARATOR;
        if (button->m_nStyle & (UINT(TBSTATE_CHECKED) << 16)) row.fState |= MFS_CHECKED;
        if (button->m_nStyle & (UINT(TBSTATE_ENABLED) << 16)) row.fState |= MFS_DISABLED;
        TBBUTTON state{};
        if (::SendMessageW(window, TB_GETBUTTON, i, reinterpret_cast<LPARAM>(&state)) && row.fType != MFT_SEPARATOR) {
            row.fState = 0;
            if (state.fsState & TBSTATE_CHECKED) row.fState |= MFS_CHECKED;
            if (!(state.fsState & TBSTATE_ENABLED)) row.fState |= MFS_DISABLED;
        }
        CString text = button->m_strText;
        PopupMenuHandle submenu;
        if (button->IsKindOf(RUNTIME_CLASS(CMFCToolBarMenuButton))) {
            auto& menuButton = static_cast<CMFCToolBarMenuButton&>(*button);
            if (menuButton.HasMenu()) {
                submenu.reset(menuButton.CreateMenu());
                if (!submenu) return false;
                row.fMask |= MIIM_SUBMENU;
                row.hSubMenu = submenu.get();
                if (menuButton.GetTearOff())
                    text = EncodeTearOffTitle(menuButton.GetTearOff(), text);
            }
        }
        row.dwTypeData = text.GetBuffer();
        const BOOL inserted = ::InsertMenuItemW(profile.menu.get(), i, TRUE, &row);
        text.ReleaseBuffer();
        if (!inserted) return false;
        submenu.release();
    }
    return true;
}

bool openmfc::detail::RestoreTearOffToolbar(
    CFrameWnd& frame, CDockingManager& manager, const TearOffToolbarProfile& profile) {
    if (openmfc::detail::Virtual<11>(impl__FindPaneByID_CDockingManager__UEAAPEAVCBasePane__IH_Z)(&manager, profile.id, TRUE)) return false;
    CMFCPopupMenu popup;
    auto& state = g_popupMenuStates[&popup];
    ImportMenuIntoPopupItems(profile.menu.get(), state.items, state.ownedItems);
    std::unique_ptr<TearOffToolbar> bar(
        static_cast<TearOffToolbar*>(CreateTearOffBar(popup, frame, profile.id, profile.title)));
    if (!bar) return false;
    bar->m_hWndOwner = frame.GetSafeHwnd();
    AddDockingPane(&manager, bar.get());
    const auto& bounds = profile.bounds;
    const bool placed = profile.floating
        ? FloatTearOffToolbar(*bar, manager, *static_cast<const RECT*>(bounds))
        : ::SetWindowPos(bar->GetSafeHwnd(), nullptr, bounds.left, bounds.top, bounds.Width(), bounds.Height(),
                         SWP_NOZORDER | SWP_NOACTIVATE) != FALSE;
    if (!placed) {
        RemoveDockingPane(&manager, bar.get());
        return false;
    }
    RegisterTearOffToolbar(*bar, frame, profile.id);
    ShowTearOffToolbar(*bar.release(), manager);
    return true;
}

CMFCPopupMenu::CMFCPopupMenu() : CMFCPopupMenu(nullptr, nullptr) {}

CMFCPopupMenu::CMFCPopupMenu(CMFCToolBarsMenuPropertyPage* page, const wchar_t* name)
    : m_strCaption(name ? name : L""), m_pMenuCustomizationPage(page) {
    impl__Initialize_CMFCPopupMenu__IEAAXXZ(this);
}

CMFCPopupMenu::~CMFCPopupMenu() {
    const auto it = g_popupMenuStates.find(this);
    if (it != g_popupMenuStates.end()) {
        it->second.deleteOnClose = false;
        if (it->second.menuLifetime && it->second.menuLifetime.get() == m_hMenu) m_bAutoDestroy = FALSE;
    }
    CloseMenu();
    if (m_pParentRibbonElement) {
        impl__SetDroppedDown_CMFCRibbonBaseElement__IEAAXPEAVCMFCPopupMenu___Z(m_pParentRibbonElement, nullptr);
        if (!openmfc::ribbon_side::IsOwnObject(m_pParentRibbonElement))
            At<CMFCPopupMenu*>(m_pParentRibbonElement, 0x108) = nullptr;
    }
    if (m_bAutoDestroy && m_hMenu) ::DestroyMenu(m_hMenu);
    ClearPopupMenuState(this);
}
CMFCPopupMenu* CMFCPopupMenu::GetActiveMenu() { return g_pActivePopupMenu; }
CMFCPopupMenu* CMFCPopupMenu::GetSafeActivePopupMenu() { return g_pActivePopupMenu; }
void CMFCPopupMenu::SetForceMenuFocus(BOOL bForceFocus) { g_forceMenuFocus = bForceFocus; }
BOOL CMFCPopupMenu::ActivatePopupMenu(CFrameWnd* frame, CMFCPopupMenu* popup) {
    SetActivePopup(popup);
    return openmfc::detail::menu::Frame(frame).Show(popup);
}
BOOL CMFCPopupMenu::Create(CWnd* parent, int x, int y, HMENU menu, BOOL locked, BOOL mainMenu) {
    CloseMenu();
    auto& state = g_popupMenuStates[this];
    if (!state.preserveActive) {
        if (auto* active = RootPopup(GetActiveMenu())) active->CloseMenu();
    }
    if (x == -1 && y == -1 && parent) {
        POINT origin{};
        ::ClientToScreen(parent->GetSafeHwnd(), &origin);
        x = origin.x + 5;
        y = origin.y + 5;
    }
    m_hMenu = menu;
    m_ptLocation = m_ptLocationInitial = CPoint(x, y);
    m_pMessageWnd = mainMenu ? parent : nullptr;
    state.rightAlign = m_bRightAlign != FALSE;
    SetPopupItems(state, parent, menu, locked, mainMenu);
    BindPopupItems(*this, state);
    state.x = x;
    state.y = y;
    state.commandWindow = state.parentWindow;
    if (state.commandWindow || state.dropDownList || state.contextMenu) {
        return CreatePopupWindow(this, RECT{x, y, x, y}, false);
    }
    g_pActivePopupMenu = this;
    return TRUE;
}
BOOL CMFCPopupMenu::CreateForButton(CWnd* parent, const CRect& anchor, HMENU menu,
                                    CMFCToolBarMenuButton* button, BOOL horizontal) {
    if (auto* active = RootPopup(GetActiveMenu())) active->CloseMenu();
    auto& state = g_popupMenuStates[this];
    // A customize button supplies owned overflow items before opening its window.
    const bool customize = openmfc::detail::cmfccustomizebutton::AsCustomizeButton(button) != nullptr;
    m_hMenu = menu;
    m_bAutoDestroy = FALSE;
    m_pParentBtn = button;
    SetPopupItems(state, parent, menu, button->m_bLocked, FALSE, customize);
    state.menuLifetime = PopupMenuLifetime(button, menu);
    BindPopupItems(*this, state);
    SetPopupTearOff(state, *button);
    const HWND window = parent->GetSafeHwnd();
    m_pMessageWnd = button->m_pWndMessage;
    state.commandWindow = m_pMessageWnd ? m_pMessageWnd->GetSafeHwnd() : parent->m_hWndOwner;
    if (!state.commandWindow) state.commandWindow = ::GetParent(window);
    if (!state.commandWindow) state.commandWindow = window;
    state.x = anchor.left;
    state.y = anchor.bottom;
    if (!CreatePopupWindow(this, *static_cast<const RECT*>(anchor), !horizontal)) return FALSE;
    state.parentButton = button;
    state.awaitingButtonRelease = true;
    state.deleteOnClose = true;
    return TRUE;
}
void CMFCPopupMenu::CloseMenu(BOOL setFocusToBar) {
    auto it = g_popupMenuStates.find(this);
    if (it == g_popupMenuStates.end() || it->second.closing) return;
    it->second.closing = true;
    const auto* parent = it->second.parentPopup;
    if (!parent || !g_popupMenuStates.at(parent).closing) SaveState();
    it = g_popupMenuStates.find(this);
    if (it == g_popupMenuStates.end()) return;
    auto& state = it->second;
    if (state.childPopup) state.childPopup->CloseMenu();
    const HWND window = GetSafeHwnd();
    if (!window) {
        if (g_pActivePopupMenu == this) SetActivePopup(state.parentPopup);
        return;
    }
    HWND focus = state.previousFocus;
    if (!focus) focus = state.parentWindow;
    if (::GetFocus() != window || !setFocusToBar) focus = nullptr;
    ::DestroyWindow(window);
    if (focus && ::IsWindow(focus)) ::SetFocus(focus);
}
void CMFCPopupMenu::SaveState() {
    if (!impl__m_bCustomizeMode_CMFCToolBar__1HA) return;
    const auto current = g_popupMenuStates.find(this);
    if (current == g_popupMenuStates.end()) return;
    auto* parent = current->second.parentPopup;
    if (!SavePopupBranch(this)) return;
    while (parent) {
        const auto it = g_popupMenuStates.find(parent);
        if (it == g_popupMenuStates.end()) break;
        auto* next = it->second.parentPopup;
        if (!StorePopupItems(parent)) break;
        parent = next;
    }
}
int CMFCPopupMenu::GetMenuItemCount() const {
    auto it = g_popupMenuStates.find(this);
    return it == g_popupMenuStates.end() ? 0 : static_cast<int>(it->second.items.size());
}
CMFCToolBarMenuButton* CMFCPopupMenu::GetMenuItem(int nIndex) const {
    auto it = g_popupMenuStates.find(this);
    if (it == g_popupMenuStates.end()) return nullptr;
    if (nIndex < 0 || nIndex >= static_cast<int>(it->second.items.size())) return nullptr;
    return it->second.items[nIndex];
}
CMFCToolBarMenuButton* CMFCPopupMenu::GetSelItem() {
    auto it = g_popupMenuStates.find(this);
    if (it == g_popupMenuStates.end()) return nullptr;
    return GetMenuItem(it->second.selected);
}
CMFCToolBarMenuButton* CMFCPopupMenu::FindSubItemByCommand(UINT uiCmd) const {
    auto it = g_popupMenuStates.find(this);
    if (it == g_popupMenuStates.end()) return nullptr;
    for (CMFCToolBarMenuButton* item : it->second.items) {
        if (item && item->m_nID == uiCmd) return item;
    }
    return nullptr;
}
int CMFCPopupMenu::InsertItem(const CMFCToolBarMenuButton& button, int index) {
    auto& state = g_popupMenuStates[this];
    const int count = static_cast<int>(state.items.size());
    if (index < -1 || index > count) return -1;
    if (index == -1) index = count;
    using openmfc::detail::cmfccustomizemenubutton::CZMenuButton;
    std::unique_ptr<CMFCToolBarMenuButton> item;
    if (button.IsKindOf(impl__GetThisClass_CMFCCustomizeMenuButton__SAPEAUCRuntimeClass__XZ()))
        item = std::make_unique<CZMenuButton>(static_cast<const CZMenuButton&>(button));
    else item = std::make_unique<CMFCToolBarMenuButton>(button);
    state.items.reserve(count + 1);
    state.ownedItems.insert(item.get());
    state.items.insert(state.items.begin() + index, item.release());
    if (state.selected >= index) ++state.selected;
    BindPopupItems(*this, state);
    RelayoutPopup(this, state);
    return index;
}

int CMFCPopupMenu::InsertSeparator(int index) {
    if (!GetMenuItemCount() || index == 0) return -1;
    CMFCToolBarMenuButton separator(0, nullptr, -1, nullptr, FALSE);
    separator.m_nStyle |= TBSTYLE_SEP;
    return InsertItem(separator, index);
}

void CMFCPopupMenu::EnableResize(CSize sizeMinResize) {
    CSize size(std::clamp(sizeMinResize.cx, 0, INT_MAX - 64),
               std::clamp(sizeMinResize.cy, 0, INT_MAX - 64));
    if (size.cx > 0) size.cy += 12;
    else if (size.cy > 0) size.cy += 9;
    SetPopupMinimumResize(*this, size);
}
void CMFCPopupMenu::EnableVertResize(int nMinResize) {
    SetPopupMinimumResize(*this, CSize(0, std::clamp(nMinResize, 0, INT_MAX - 64)));
}
void CMFCPopupMenu::SetMaxWidth(int width) {
    auto& state = g_popupMenuStates[this];
    m_iMaxWidth = width;
    width = std::clamp(width, 0, INT_MAX - 64);
    if (state.maxWidth == width) return;
    state.maxWidth = width;
    RelayoutPopup(this, state);
}
BOOL CMFCPopupMenu::HideRarelyUsedCommands() const {
    return m_pParentBtn != nullptr;
}
// Symbol: ??0CMFCPopupMenu@@IEAA@PEAVCMFCToolBarsMenuPropertyPage@@PEB_W@Z
// CMFCPopupMenu::CMFCPopupMenu(CMFCToolBarsMenuPropertyPage*, const wchar_t*)
extern "C" void* MS_ABI impl___0CMFCPopupMenu__IEAA_PEAVCMFCToolBarsMenuPropertyPage__PEB_W_Z(
    void* memory, CMFCToolBarsMenuPropertyPage* page, const wchar_t* name) {
    return new (memory) CMFCPopupMenu(page, name);
}
// Popup items use the accessible child IDs of the bar returned by GetMenuBar.
extern "C" long MS_ABI impl__get_accChild_CMFCToolBar__MEAAJUtagVARIANT__PEAPEAUIDispatch___Z(
    CMFCToolBar*, VARIANT, IDispatch**);
extern "C" long MS_ABI impl__get_accChildCount_CMFCToolBar__MEAAJPEAJ_Z(CMFCToolBar*, long*);
extern "C" long MS_ABI impl__get_accName_CBasePane__UEAAJUtagVARIANT__PEAPEA_W_Z(
    CBasePane*, const VARIANT*, BSTR*);
extern "C" long MS_ABI impl__get_accRole_CMFCPopupMenuBar__UEAAJUtagVARIANT__PEAU2__Z(
    CMFCPopupMenuBar*, const VARIANT*, VARIANT*);
extern "C" long MS_ABI impl__get_accState_CMFCPopupMenuBar__UEAAJUtagVARIANT__PEAU2__Z(
    CMFCPopupMenuBar*, const VARIANT*, VARIANT*);

namespace {
CMFCPopupMenuBar* PopupBarFor(void* self) {
    if (!self) return nullptr;
    auto* popup = static_cast<CMFCPopupMenu*>(self);
    auto embedded = +[](CMFCPopupMenu* menu) { return &menu->m_wndMenuBar; };
    return openmfc::detail::sdk::Callback(popup, 0x3a0, embedded)(popup);
}
}

// Symbol: ?get_accChild@CMFCPopupMenu@@MEAAJUtagVARIANT@@PEAPEAUIDispatch@@@Z
extern "C" long MS_ABI impl__get_accChild_CMFCPopupMenu__MEAAJUtagVARIANT__PEAPEAUIDispatch___Z(
    void* pThis, VARIANT varChild, IDispatch** ppdispChild)
{
    if (!ppdispChild) return E_INVALIDARG;
    *ppdispChild = nullptr;
    auto* bar = PopupBarFor(pThis);
    if (!bar || varChild.vt != VT_I4 || !varChild.lVal) return S_FALSE;
    return openmfc::detail::sdk::Callback(bar, 0x150, impl__get_accChild_CMFCToolBar__MEAAJUtagVARIANT__PEAPEAUIDispatch___Z)(
        bar, varChild, ppdispChild);
}

// Symbol: ?get_accChildCount@CMFCPopupMenu@@MEAAJPEAJ@Z
extern "C" long MS_ABI impl__get_accChildCount_CMFCPopupMenu__MEAAJPEAJ_Z(void* pThis, long* pcountChildren)
{
    if (!pcountChildren) return E_INVALIDARG;
    auto* bar = PopupBarFor(pThis);
    if (!bar) {
        *pcountChildren = 0;
        return S_FALSE;
    }
    return openmfc::detail::sdk::Callback(bar, 0x148, impl__get_accChildCount_CMFCToolBar__MEAAJPEAJ_Z)(
        bar, pcountChildren);
}

// Symbol: ?get_accName@CMFCPopupMenu@@MEAAJUtagVARIANT@@PEAPEA_W@Z
extern "C" long MS_ABI impl__get_accName_CMFCPopupMenu__MEAAJUtagVARIANT__PEAPEA_W_Z(
    void* pThis, VARIANT varChild, wchar_t** pszName)
{
    if (!pszName) return E_INVALIDARG;
    auto* popup = static_cast<CMFCPopupMenu*>(pThis);
    if (!popup) return S_FALSE;
    if (varChild.vt == VT_I4 && varChild.lVal == CHILDID_SELF && popup->m_pParentBtn) {
        CString label = popup->m_pParentBtn->m_strText;
        label.Remove(L'&');
        if (label.IsEmpty()) return S_FALSE;
        *pszName = ::SysAllocStringLen(label.GetString(), label.GetLength());
        return *pszName ? S_OK : E_OUTOFMEMORY;
    }
    auto* bar = PopupBarFor(popup);
    if (!bar) return S_FALSE;
    return openmfc::detail::sdk::Callback(bar, 0x158, impl__get_accName_CBasePane__UEAAJUtagVARIANT__PEAPEA_W_Z)(
        bar, &varChild, pszName);
}

// Symbol: ?get_accParent@CMFCPopupMenu@@MEAAJPEAPEAUIDispatch@@@Z
extern "C" long MS_ABI impl__get_accParent_CMFCPopupMenu__MEAAJPEAPEAUIDispatch___Z(void* pThis, IDispatch** ppdispParent)
{
    if (!ppdispParent) return E_INVALIDARG;
    auto* bar = impl__GetParentToolBar_CMFCPopupMenu__QEBAPEAVCMFCToolBar__XZ(pThis);
    if (!bar || !bar->GetSafeHwnd()) return S_FALSE;
    return ::AccessibleObjectFromWindow(bar->GetSafeHwnd(), OBJID_CLIENT, IID_IAccessible,
                                          reinterpret_cast<void**>(ppdispParent));
}

// Symbol: ?get_accRole@CMFCPopupMenu@@MEAAJUtagVARIANT@@PEAU2@@Z
extern "C" long MS_ABI impl__get_accRole_CMFCPopupMenu__MEAAJUtagVARIANT__PEAU2__Z(
    void* pThis, VARIANT varChild, VARIANT* pvarRole)
{
    if (!pvarRole) return E_INVALIDARG;
    if (varChild.vt == VT_I4 && varChild.lVal == CHILDID_SELF) {
        pvarRole->vt = VT_I4;
        pvarRole->lVal = ROLE_SYSTEM_MENUPOPUP;
        return S_OK;
    }
    auto* bar = PopupBarFor(pThis);
    if (!bar) return S_FALSE;
    return openmfc::detail::sdk::Callback(bar, 0x170, impl__get_accRole_CMFCPopupMenuBar__UEAAJUtagVARIANT__PEAU2__Z)(
        bar, &varChild, pvarRole);
}

// Symbol: ?get_accState@CMFCPopupMenu@@MEAAJUtagVARIANT@@PEAU2@@Z
extern "C" long MS_ABI impl__get_accState_CMFCPopupMenu__MEAAJUtagVARIANT__PEAU2__Z(
    void* pThis, VARIANT varChild, VARIANT* pvarState)
{
    if (!pvarState) return E_INVALIDARG;
    if (varChild.vt == VT_I4 && varChild.lVal == CHILDID_SELF) {
        pvarState->vt = VT_I4;
        pvarState->lVal = STATE_SYSTEM_FOCUSED | STATE_SYSTEM_FOCUSABLE;
        return S_OK;
    }
    auto* bar = PopupBarFor(pThis);
    if (!bar) return S_FALSE;
    return openmfc::detail::sdk::Callback(bar, 0x178, impl__get_accState_CMFCPopupMenuBar__UEAAJUtagVARIANT__PEAU2__Z)(
        bar, &varChild, pvarState);
}

// Retail: the WM_ERASEBKGND entry of the CMFCPopupMenu message map
// (0x1802f8028, entry msg=0x14 sig=1) is RVA 0x3a60 (mfc140u), a two-instruction
// body `mov $1,%eax; ret` shared by identical-code folding with several other
// `return 1` exports.  That is the whole handler: erase nothing, report TRUE.
// Symbol: ?OnEraseBkgnd@CMFCPopupMenu@@IEAAHPEAVCDC@@@Z
extern "C" int MS_ABI impl__OnEraseBkgnd_CMFCPopupMenu__IEAAHPEAVCDC___Z(void* pThis, CDC* pDC)
{
    (void)pThis; (void)pDC;
    return TRUE;
}

// Symbol: ?OnKeyDown@CMFCPopupMenu@@IEAAXIII@Z
extern "C" void MS_ABI impl__OnKeyDown_CMFCPopupMenu__IEAAXIII_Z(
    void* pThis, unsigned int nChar, unsigned int nRepCnt, unsigned int nFlags)
{
    auto* popup = static_cast<CMFCPopupMenu*>(pThis);
    if (HasManagedPopupWindow(popup))
        HandlePopupMessage(popup, popup->GetSafeHwnd(), WM_KEYDOWN, nChar, MAKELPARAM(nRepCnt, nFlags));
}

// Retail (RVA 0xb9d00, mfc140u), fully transcribed:
//     if (CMFCToolBar::m_bCustomizeMode == 0                       // 0x3be35c
//         && ::PtInRect(&m_rectTearOffCaption, point)) {           // +0x1848
//         m_bIsTearOffCaptionActive = TRUE;                        // +0x1844
//         ::InvalidateRect(m_hWnd, &m_rectTearOffCaption, TRUE);
//         m_bTearOffTracking = TRUE;                               // +0x1840
//         CWnd::FromHandle(::SetCapture(m_hWnd));                  // CWnd::SetCapture(), result dropped
//         return;
//     }
//     CWnd::Default();                                             // 0x28ac80
// Symbol: ?OnLButtonDown@CMFCPopupMenu@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonDown_CMFCPopupMenu__IEAAXIVCPoint___Z(
    void* pThis, unsigned int nFlags, long long point)
{
    (void)nFlags;
    if (!pThis) return;
    const POINT pt = UnpackPoint(point);
    if (auto* popup = static_cast<CMFCPopupMenu*>(pThis); HasManagedPopupWindow(popup)) {
        PopupMouseInput(RootPopup(popup), popup->GetSafeHwnd(), WM_LBUTTONDOWN, MAKELPARAM(pt.x, pt.y));
        return;
    }
    if (impl__m_bCustomizeMode_CMFCToolBar__1HA == 0 &&
        ::PtInRect(&At<RECT>(pThis, kOffRectTearOffCaption), pt)) {
        At<int>(pThis, kOffTearOffCaptionActive) = TRUE;
        ::InvalidateRect(HWndOf(pThis), &At<RECT>(pThis, kOffRectTearOffCaption), TRUE);
        At<int>(pThis, kOffTearOffTracking) = TRUE;
        impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(::SetCapture(HWndOf(pThis)));
        return;
    }
    impl__Default_CWnd__IEAA_JXZ(AsWnd(pThis));
}

// Retail (RVA 0xb9d80, mfc140u), fully transcribed:
//     if (m_bTearOffTracking) {                                    // +0x1840
//         m_bTearOffTracking = FALSE;
//         ::ReleaseCapture();
//         m_bIsTearOffCaptionActive = FALSE;                       // +0x1844
//         ::InvalidateRect(m_hWnd, &m_rectTearOffCaption, TRUE);   // +0x1848
//     }
//     CWnd::Default();                                             // tail-jump 0x28ac80
// Symbol: ?OnLButtonUp@CMFCPopupMenu@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonUp_CMFCPopupMenu__IEAAXIVCPoint___Z(
    void* pThis, unsigned int nFlags, long long point)
{
    (void)nFlags;
    if (!pThis) return;
    if (auto* popup = static_cast<CMFCPopupMenu*>(pThis); HasManagedPopupWindow(popup)) {
        const POINT pt = UnpackPoint(point);
        PopupMouseInput(RootPopup(popup), popup->GetSafeHwnd(), WM_LBUTTONUP, MAKELPARAM(pt.x, pt.y));
        return;
    }
    if (At<int>(pThis, kOffTearOffTracking) != 0) {
        At<int>(pThis, kOffTearOffTracking) = FALSE;
        ::ReleaseCapture();
        At<int>(pThis, kOffTearOffCaptionActive) = FALSE;
        ::InvalidateRect(HWndOf(pThis), &At<RECT>(pThis, kOffRectTearOffCaption), TRUE);
    }
    impl__Default_CWnd__IEAA_JXZ(AsWnd(pThis));
}

// Retail: the WM_MOUSEACTIVATE entry of the message map (msg=0x21 sig=12) is
// RVA 0x5da20 (mfc140u), `mov $3,%eax; ret` (folded with other `return 3`
// exports): the popup never activates -- MA_NOACTIVATE.
// Symbol: ?OnMouseActivate@CMFCPopupMenu@@IEAAHPEAVCWnd@@II@Z
extern "C" int MS_ABI impl__OnMouseActivate_CMFCPopupMenu__IEAAHPEAVCWnd__II_Z(
    void* pThis, CWnd* pDesktopWnd, unsigned int nHitTest, unsigned int message)
{
    (void)pThis; (void)pDesktopWnd; (void)nHitTest; (void)message;
    return MA_NOACTIVATE;
}

// Retail (RVA 0xb7ec0, mfc140u), fully transcribed:
//     if (m_bTearOffTracking) {                                    // +0x1840
//         if (!::PtInRect(&m_rectTearOffCaption, point)) {         // +0x1848
//             ::ReleaseCapture();
//             m_bTearOffTracking = FALSE;
//             TearOff(point);                                      // vslot 0x400
//         }
//         return;
//     }
//     CWnd::Default();                                             // 0x28ac80
//     if (!m_bScrollable) return;                                  // +0x16a4
//     if (m_iScrollMode != 0) return;                              // +0x16cc
//     if (::PtInRect(&m_rectScrollUp, point) && IsScrollUpAvailable()) {      // +0x16ac, vslot 0x3d8
//         m_iScrollMode = -1; ::InvalidateRect(m_hWnd, &m_rectScrollUp, TRUE);
//     } else if (::PtInRect(&m_rectScrollDn, point) && IsScrollDnAvailable()) { // +0x16bc, vslot 0x3e0
//         m_iScrollMode = 1;  ::InvalidateRect(m_hWnd, &m_rectScrollDn, TRUE);
//     } else {
//         m_iScrollMode = 0;
//     }
//     if (m_iScrollMode != 0) ::SetTimer(m_hWnd, 0xec16, 80, NULL);
// The three virtuals are reached through this file's own thunks (non-virtual);
// a derived class override would not be honoured -- DEVIATION.
// Symbol: ?OnMouseMove@CMFCPopupMenu@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnMouseMove_CMFCPopupMenu__IEAAXIVCPoint___Z(
    void* pThis, unsigned int nFlags, long long point)
{
    (void)nFlags;
    if (!pThis) return;
    const POINT pt = UnpackPoint(point);
    if (auto* popup = static_cast<CMFCPopupMenu*>(pThis); HasManagedPopupWindow(popup)) {
        PopupMouseInput(RootPopup(popup), popup->GetSafeHwnd(), WM_MOUSEMOVE, MAKELPARAM(pt.x, pt.y));
        return;
    }
    if (At<int>(pThis, kOffTearOffTracking) != 0) {
        if (!::PtInRect(&At<RECT>(pThis, kOffRectTearOffCaption), pt)) {
            ::ReleaseCapture();
            At<int>(pThis, kOffTearOffTracking) = FALSE;
            openmfc::detail::Virtual<128>(impl__TearOff_CMFCPopupMenu__MEAAHVCPoint___Z)(pThis, point);
        }
        return;
    }
    impl__Default_CWnd__IEAA_JXZ(AsWnd(pThis));
    if (At<int>(pThis, kOffScrollable) == 0) return;
    if (At<int>(pThis, kOffScrollMode) != 0) return;

    if (::PtInRect(&At<RECT>(pThis, kOffRectScrollUp), pt) &&
        openmfc::detail::Virtual<123>(impl__IsScrollUpAvailable_CMFCPopupMenu__MEAAHXZ)(pThis)) {
        At<int>(pThis, kOffScrollMode) = -1;
        ::InvalidateRect(HWndOf(pThis), &At<RECT>(pThis, kOffRectScrollUp), TRUE);
    } else if (::PtInRect(&At<RECT>(pThis, kOffRectScrollDn), pt) &&
               openmfc::detail::Virtual<124>(impl__IsScrollDnAvailable_CMFCPopupMenu__MEAAHXZ)(pThis)) {
        At<int>(pThis, kOffScrollMode) = 1;
        ::InvalidateRect(HWndOf(pThis), &At<RECT>(pThis, kOffRectScrollDn), TRUE);
    } else {
        At<int>(pThis, kOffScrollMode) = 0;
    }
    if (At<int>(pThis, kOffScrollMode) != 0) {
        ::SetTimer(HWndOf(pThis), 0xec16, 80, nullptr);
    }
}

// Retail (RVA 0xbb320, mfc140u), fully transcribed:
//     if (m_pActivePopupMenu == this && m_bScrollable) {           // 0x3be288, +0x16a4
//         int nSteps = abs(zDelta) / 120;                          // WHEEL_DELTA (magic 0x88888889 >> 6)
//         for (int i = 0; i < nSteps; i++)
//             OnVScroll(zDelta < 0 ? SB_LINEDOWN : SB_LINEUP, 0, &m_wndScrollBarVert);   // 0xbb160, +0x16e0
//     }
//     return TRUE;
// The managed popup shares the wheel accumulator used by its window procedure.
// Symbol: ?OnMouseWheel@CMFCPopupMenu@@IEAAHIFVCPoint@@@Z
extern "C" int MS_ABI impl__OnMouseWheel_CMFCPopupMenu__IEAAHIFVCPoint___Z(
    void* pThis, unsigned int nFlags, short zDelta, long long pt)
{
    (void)nFlags; (void)pt;
    if (!pThis) return TRUE;
    if (auto* popup = static_cast<CMFCPopupMenu*>(pThis); HasManagedPopupWindow(popup)) {
        if (g_pActivePopupMenu == popup) ScrollPopupWheel(popup, g_popupMenuStates.at(popup), zDelta);
        return TRUE;
    }
    if (impl__m_pActivePopupMenu_CMFCPopupMenu__1PEAV1_EA == pThis &&
        At<int>(pThis, kOffScrollable) != 0) {
        const int nSteps = (zDelta < 0 ? -static_cast<int>(zDelta) : static_cast<int>(zDelta)) / 120;
        CScrollBar* pBar = reinterpret_cast<CScrollBar*>(static_cast<char*>(pThis) + kOffScrollBarVert);
        for (int i = 0; i < nSteps; ++i) {
            impl__OnVScroll_CMFCPopupMenu__IEAAXIIPEAVCScrollBar___Z(
                pThis, zDelta < 0 ? SB_LINEDOWN : SB_LINEUP, 0, pBar);
        }
    }
    return TRUE;
}

// Retail (RVA 0xbb450, mfc140u), fully transcribed:
//     DWORD dwExStyle = GetExStyle();                              // 0x2a96c0
//     if (!::IsRectEmpty(&m_rectResize)) {                         // +0x1998
//         CRect rect = m_rectResize;
//         if (m_sizeMinResize.cx > 0) {                            // +0x1988
//             rect.left = rect.right - rect.Height();              // the square grip at the right end
//             ClientToScreen(&rect);                               // 0x2a3310
//             if (::PtInRect(&rect, point)) {
//                 BOOL bRTL = dwExStyle & WS_EX_LAYOUTRTL;
//                 if (m_bIsResizeBarOnTop) return bRTL ? HTTOPLEFT : HTTOPRIGHT;        // +0x1980
//                 return bRTL ? HTBOTTOMLEFT : HTBOTTOMRIGHT;
//             }
//         } else {
//             ClientToScreen(&rect);
//             if (::PtInRect(&rect, point)) return m_bIsResizeBarOnTop ? HTTOP : HTBOTTOM;
//         }
//     }
//     return CMiniFrameWnd::OnNcHitTest(point);                    // 0x2a9030
// The CMiniFrameWnd::OnNcHitTest thunk (core/frame/CMiniFrameWnd.cpp) is still
// a generated stub returning 0 (HTNOWHERE), so the fallback edge is degraded.
// Symbol: ?OnNcHitTest@CMFCPopupMenu@@IEAA_JVCPoint@@@Z
extern "C" __int64 MS_ABI impl__OnNcHitTest_CMFCPopupMenu__IEAA_JVCPoint___Z(void* pThis, long long point)
{
    if (!pThis) return HTNOWHERE;
    const POINT pt = UnpackPoint(point);
    auto* popup = static_cast<CMFCPopupMenu*>(pThis);
    if (HasManagedPopupWindow(popup)) {
        return HandlePopupMessage(popup, popup->GetSafeHwnd(), WM_NCHITTEST, 0, MAKELPARAM(pt.x, pt.y));
    }
    const unsigned long dwExStyle = impl__GetExStyle_CWnd__QEBAKXZ(AsWnd(pThis));
    if (!::IsRectEmpty(&At<RECT>(pThis, kOffRectResize))) {
        RECT rect = At<RECT>(pThis, kOffRectResize);
        if (At<SIZE>(pThis, kOffSizeMinResize).cx > 0) {
            rect.left = rect.right - (rect.bottom - rect.top);
            impl__ClientToScreen_CWnd__QEBAXPEAUtagRECT___Z(AsWnd(pThis), &rect);
            if (::PtInRect(&rect, pt)) {
                const bool bRTL = (dwExStyle & WS_EX_LAYOUTRTL) != 0;
                if (At<int>(pThis, kOffResizeBarOnTop) != 0) return bRTL ? HTTOPLEFT : HTTOPRIGHT;
                return bRTL ? HTBOTTOMLEFT : HTBOTTOMRIGHT;
            }
        } else {
            impl__ClientToScreen_CWnd__QEBAXPEAUtagRECT___Z(AsWnd(pThis), &rect);
            if (::PtInRect(&rect, pt)) {
                return At<int>(pThis, kOffResizeBarOnTop) != 0 ? HTTOP : HTBOTTOM;
            }
        }
    }
    return impl__OnNcHitTest_CMiniFrameWnd__QEAA_JVCPoint___Z(pThis, point);
}

// Retail (RVA 0xbb540, mfc140u), fully transcribed:
//     UINT base = m_bIsResizeBarOnTop ? HTTOP /*12*/ : HTBOTTOM /*15*/;   // +0x1980
//     if ((UINT)(nHitTest - base) <= 2)      // HTTOP..HTTOPRIGHT or HTBOTTOM..HTBOTTOMRIGHT
//         StartResize();                     // tail-jump 0xbb5d0 (BOOL result dropped)
//     else
//         CWnd::Default();                   // tail-jump 0x28ac80
// (point is never read.)
// Symbol: ?OnNcLButtonDown@CMFCPopupMenu@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnNcLButtonDown_CMFCPopupMenu__IEAAXIVCPoint___Z(
    void* pThis, unsigned int nHitTest, long long point)
{
    if (!pThis) return;
    auto* popup = static_cast<CMFCPopupMenu*>(pThis);
    if (HasManagedPopupWindow(popup)) {
        const POINT screen = UnpackPoint(point);
        const UINT hit = PopupResizeHitAtScreen(*popup, screen);
        if (hit) BeginPopupResize(*popup, screen, hit);
        return;
    }
    const unsigned int base = At<int>(pThis, kOffResizeBarOnTop) != 0 ? HTTOP : HTBOTTOM;
    if (nHitTest - base <= 2u) {
        impl__StartResize_CMFCPopupMenu__IEAAHXZ(pThis);
        return;
    }
    impl__Default_CWnd__IEAA_JXZ(AsWnd(pThis));
}

// Retail (RVA 0xba740, mfc140u), fully transcribed:
//     if (lParam == 0) AfxThrowInvalidArgException();              // 0x227720 (ENSURE)
//     switch (((NMHDR*)lParam)->code) {                            // +0x10
//     case TTN_SHOW /*-521*/: m_bIsTearOffCaptionActive = TRUE;  goto redraw;   // +0x1844
//     case TTN_POP  /*-522*/: m_bIsTearOffCaptionActive = FALSE;
//     redraw: ::InvalidateRect(m_hWnd, &m_rectTearOffCaption, TRUE); ::UpdateWindow(m_hWnd);   // +0x1848
//     }
//     return CWnd::OnNotify(wParam, lParam, pResult);              // tail-jump 0x28e150
// Symbol: ?OnNotify@CMFCPopupMenu@@MEAAH_K_JPEA_J@Z
extern "C" int MS_ABI impl__OnNotify_CMFCPopupMenu__MEAAH_K_JPEA_J_Z(
    void* pThis, unsigned __int64 wParam, __int64 lParam, __int64* pResult)
{
    if (!pThis) return FALSE;
    if (lParam == 0) {
        impl__AfxThrowInvalidArgException__YAXXZ();
        return FALSE;   // not reached: the thunk throws (detail/MfcExceptionsSupport.cpp)
    }
    const NMHDR* pNMHDR = reinterpret_cast<const NMHDR*>(lParam);
    const unsigned int code = pNMHDR->code;
    if (code == static_cast<unsigned int>(TTN_SHOW) || code == static_cast<unsigned int>(TTN_POP)) {
        At<int>(pThis, kOffTearOffCaptionActive) = (code == static_cast<unsigned int>(TTN_SHOW)) ? TRUE : FALSE;
        ::InvalidateRect(HWndOf(pThis), &At<RECT>(pThis, kOffRectTearOffCaption), TRUE);
        ::UpdateWindow(HWndOf(pThis));
    }
    return impl__OnNotify_CWnd__MEAAH_K_JPEA_J_Z(AsWnd(pThis), static_cast<WPARAM>(wParam),
                                                static_cast<LPARAM>(lParam),
                                                reinterpret_cast<LRESULT*>(pResult));
}

// Symbol: ?OnPaint@CMFCPopupMenu@@IEAAXXZ
extern "C" void MS_ABI impl__OnPaint_CMFCPopupMenu__IEAAXXZ(void* pThis)
{
    auto* popup = static_cast<CMFCPopupMenu*>(pThis);
    if (!popup || !popup->GetSafeHwnd()) return;
    CPaintDC dc(popup);
    if (!popup->m_bAnimationIsDone && !impl__m_bCustomizeMode_CMFCToolBar__1HA)
        openmfc::detail::sdk::Callback(popup, 0x3f0, impl__DrawFade_CMFCPopupMenu__MEAAXPEAVCDC___Z)(popup, &dc);
    else
        openmfc::detail::sdk::Callback(popup, 0x3e8, impl__DoPaint_CMFCPopupMenu__MEAAXPEAVCDC___Z)(popup, &dc);
}

// Retail (RVA 0xbad80, mfc140u), fully transcribed:
//     CPoint pt; ::GetCursorPos(&pt); ::ScreenToClient(m_hWnd, &pt);
//     if (::PtInRect(&m_rectTearOffCaption, pt)) {                 // +0x1848
//         <afxGlobalData init gate>                                // 0x3c1620
//         if (afxGlobalData.m_hcurSizeAll == NULL) {               // +0x170
//             AfxGetModuleState();                                 // inlined AfxGetApp(), result unused
//             afxGlobalData.m_hcurSizeAll = ::LoadCursorW(NULL, IDC_SIZEALL /*0x7f86*/);   // CWinApp::LoadStandardCursor
//         }
//         ::SetCursor(afxGlobalData.m_hcurSizeAll);
//         return TRUE;
//     }
//     return CFrameWnd::OnSetCursor(pWnd, nHitTest, message);      // 0x29d1f0
// Symbol: ?OnSetCursor@CMFCPopupMenu@@IEAAHPEAVCWnd@@II@Z
extern "C" int MS_ABI impl__OnSetCursor_CMFCPopupMenu__IEAAHPEAVCWnd__II_Z(
    void* pThis, CWnd* pWnd, unsigned int nHitTest, unsigned int message)
{
    if (!pThis) return FALSE;
    POINT pt = { 0, 0 };
    ::GetCursorPos(&pt);
    ::ScreenToClient(HWndOf(pThis), &pt);
    if (::PtInRect(&At<RECT>(pThis, kOffRectTearOffCaption), pt)) {
        EnsureGlobalDataInitialized();
        if (GlobalDataCursor(kGlobalDataCurSizeAll) == nullptr) {
            HCURSOR h = ::LoadCursorW(nullptr, IDC_SIZEALL);
            EnsureGlobalDataInitialized();
            SetGlobalDataCursor(kGlobalDataCurSizeAll, h);
        }
        EnsureGlobalDataInitialized();
        ::SetCursor(GlobalDataCursor(kGlobalDataCurSizeAll));
        return TRUE;
    }
    return impl__OnSetCursor_CFrameWnd__IEAAHPEAVCWnd__II_Z(AsFrame(pThis), pWnd, nHitTest, message);
}

// Retail (RVA 0xbad50, mfc140u), fully transcribed:
//     CWnd::Default();                                             // 0x28ac80
//     if (!bShow) m_bShown = FALSE;                                // +0x1670
// (nStatus is never read.)
// Symbol: ?OnShowWindow@CMFCPopupMenu@@IEAAXHI@Z
extern "C" void MS_ABI impl__OnShowWindow_CMFCPopupMenu__IEAAXHI_Z(void* pThis, int bShow, unsigned int nStatus)
{
    (void)nStatus;
    if (!pThis) return;
    impl__Default_CWnd__IEAA_JXZ(AsWnd(pThis));
    if (bShow == 0) At<int>(pThis, kOffShown) = FALSE;
}

// Symbol: ?OnSize@CMFCPopupMenu@@IEAAXIHH@Z
extern "C" void MS_ABI impl__OnSize_CMFCPopupMenu__IEAAXIHH_Z(void* pThis, unsigned int nType, int cx, int cy)
{
    auto* popup = static_cast<CMFCPopupMenu*>(pThis);
    if (!popup) return;
    impl__OnSize_CFrameWnd__IEAAXIHH_Z(popup, nType, cx, cy);
    if (Bar(*popup).m_bInUpdateShadow || !HasManagedPopupWindow(popup)) return;
    HWND window = popup->GetSafeHwnd();
    if (Bar(*popup).GetSafeHwnd()) UpdatePopupViewport(window, g_popupMenuStates.at(popup), true);
    if (popup->m_iLogoWidth > 0) {
        RECT client{};
        if (::GetClientRect(window, &client)) {
            CRect logo = TakeLogoArea(*popup, client);
            logo.InflateRect(openmfc::detail::Virtual<133>(impl__GetBorderSize_CMFCPopupMenu__MEBAHXZ)(popup),
                             openmfc::detail::Virtual<133>(impl__GetBorderSize_CMFCPopupMenu__MEBAHXZ)(popup));
            ::InvalidateRect(window, logo, TRUE);
            ::UpdateWindow(window);
        }
    }
}

// Symbol: ?OnTimer@CMFCPopupMenu@@IEAAX_K@Z
extern "C" void MS_ABI impl__OnTimer_CMFCPopupMenu__IEAAX_K_Z(void* pThis, unsigned __int64 nIDEvent)
{
    auto* popup = static_cast<CMFCPopupMenu*>(pThis);
    if (!HasManagedPopupWindow(popup)) return;
    if (nIDEvent == kPopupAnimationTimer) StepPopupAnimation(*popup);
    else if (nIDEvent == kPopupScrollTimer) ScrollPopupOnHover(popup, g_popupMenuStates.at(popup));
    else popup->Default();
}

// Retail (RVA 0xbb160, mfc140u):
//     if (pScrollBar->GetSafeHwnd() != m_wndScrollBarVert.GetSafeHwnd()) {      // +0x16e0
//         CFrameWnd::OnVScroll(nSBCode, nPos, pScrollBar); return;             // 0x29e4b0
//     }
//     CMFCPopupMenuBar* pBar = GetMenuBar();                                    // vslot 0x3a0
//     SCROLLINFO si = {sizeof si, SIF_ALL/*0x17*/}; ::GetScrollInfo(m_wndScrollBarVert.m_hWnd, SB_CTL, &si);
//     int nMaxOffset = si.nMax;
//     if (nMaxOffset <= 0) {   // derive from the bar: rows = (buttons * rowHeight - m_nMenuBarHeight) / rowHeight + 1
//         int nRowHeight = pBar->GetRowHeight();                                // vslot 0x6b8
//         if (pBar->m_Buttons.GetCount() > 0 && nRowHeight > 0)                 // bar +0x11a0
//             nMaxOffset = max(0, (count * nRowHeight - m_nMenuBarHeight) / nRowHeight + 1);   // +0x1678
//     }
//     int nOffset = pBar->m_iOffset;                                            // bar +0x1364
//     switch (nSBCode) { SB_LINEUP: --; SB_LINEDOWN: ++; SB_PAGEUP: -= si.nPage; SB_PAGEDOWN: += si.nPage;
//                        SB_THUMBPOSITION/SB_THUMBTRACK: = nPos; SB_TOP: = 0; SB_BOTTOM: = nMaxOffset; default: return; }
//     nOffset = min(max(nOffset, 0), nMaxOffset);
//     if (nOffset == pBar->m_iOffset) return;
//     pBar->m_iOffset = nOffset; pBar->AdjustLocations();                      // vslot 0x7d8
//     if (m_wndScrollBarVert.m_hWnd) ::SetScrollPos(m_wndScrollBarVert.m_hWnd, SB_CTL, nOffset, TRUE);
//     AdjustScroll(FALSE);                                                      // 0xb9820
// Symbol: ?OnVScroll@CMFCPopupMenu@@IEAAXIIPEAVCScrollBar@@@Z
extern "C" void MS_ABI impl__OnVScroll_CMFCPopupMenu__IEAAXIIPEAVCScrollBar___Z(
    void* pThis, unsigned int nSBCode, unsigned int nPos, CScrollBar* pScrollBar)
{
    (void)pScrollBar;
    auto* popup = static_cast<CMFCPopupMenu*>(pThis);
    if (HasManagedPopupWindow(popup)) ScrollPopup(popup, g_popupMenuStates.at(popup), nSBCode, nPos);
}

// Retail (RVA 0xbbaa0, mfc140u), fully transcribed:
//     CWnd::Default();                                             // 0x28ac80
//     if (m_pWndShadow != NULL && m_pWndShadow->m_hWnd != NULL     // +0x1838
//         && !m_bResizeTracking) {                                 // +0x1978 (a NULL-lpwndpos guard is added below; retail has none)
//         if (lpwndpos->flags & SWP_HIDEWINDOW)                    // +0x20
//             m_pWndShadow->ShowWindow(SW_HIDE);                   // 0x2a9ad0
//         else if ((lpwndpos->flags & (SWP_NOSIZE|SWP_NOMOVE)) == 0 || (lpwndpos->flags & SWP_SHOWWINDOW))
//             m_pWndShadow->Repos();                               // 0xb4af0
//     }
// Symbol: ?OnWindowPosChanged@CMFCPopupMenu@@IEAAXPEAUtagWINDOWPOS@@@Z
extern "C" void MS_ABI impl__OnWindowPosChanged_CMFCPopupMenu__IEAAXPEAUtagWINDOWPOS___Z(void* pThis, WINDOWPOS* lpwndpos)
{
    if (!pThis) return;
    impl__Default_CWnd__IEAA_JXZ(AsWnd(pThis));
    void* pShadow = At<void*>(pThis, kOffWndShadow);
    if (pShadow != nullptr && At<HWND>(pShadow, kOffHWnd) != nullptr &&
        At<int>(pThis, kOffResizeTracking) == 0 && lpwndpos != nullptr) {
        if (lpwndpos->flags & SWP_HIDEWINDOW) {
            impl__ShowWindow_CWnd__QEAAHH_Z(static_cast<CWnd*>(pShadow), SW_HIDE);
        } else if ((lpwndpos->flags & (SWP_NOSIZE | SWP_NOMOVE)) == 0 || (lpwndpos->flags & SWP_SHOWWINDOW)) {
            impl__Repos_CMFCShadowWnd__AEAAXXZ(pShadow);
        }
    }
}

// Retail (RVA 0xb97b0, mfc140u), fully transcribed:
//     if (m_pMessageWnd == NULL) return FALSE;                     // +0x1f8
//     UINT uiMsg = (uiCommandID - 0xf000 <= 0x1ef) ? WM_SYSCOMMAND : WM_COMMAND;   // SC_* range
//     return ::PostMessageW(m_pMessageWnd->m_hWnd, uiMsg, uiCommandID, 0);        // tail-jump
// Symbol: ?PostCommand@CMFCPopupMenu@@QEAAHI@Z
extern "C" int MS_ABI impl__PostCommand_CMFCPopupMenu__QEAAHI_Z(void* pThis, unsigned int uiCommandID)
{
    if (!pThis) return FALSE;
    CWnd* pMsgWnd = At<CWnd*>(pThis, kOffMessageWnd);
    if (!pMsgWnd) return FALSE;
    const unsigned int uiMsg = (uiCommandID - 0xf000u <= 0x1efu) ? WM_SYSCOMMAND : WM_COMMAND;
    return ::PostMessageW(pMsgWnd->m_hWnd, uiMsg, uiCommandID, 0) ? TRUE : FALSE;
}

// Symbol: ?PostNcDestroy@CMFCPopupMenu@@MEAAXXZ
extern "C" void MS_ABI impl__PostNcDestroy_CMFCPopupMenu__MEAAXXZ(void* pThis)
{
    auto* popup = static_cast<CMFCPopupMenu*>(pThis);
    if (!popup) return;
    if (popup->m_pParentBtn) popup->m_pParentBtn->OnCancelMode();
    if (auto* element = popup->m_pParentRibbonElement) {
        openmfc::detail::sdk::Callback(
            element, 0x340, impl__ClosePopupMenu_CMFCRibbonBaseElement__UEAAXXZ)(element);
    }
    delete popup;
}

// Retail (RVA 0xba650, mfc140u):
//     if (m_wndToolTip.m_hWnd != NULL)                             // +0x1858 embedded CToolTipCtrl, hwnd at +0x1898
//         ::SendMessageW(m_wndToolTip.m_hWnd, TTM_RELAYEVENT /*0x407*/, 0, (LPARAM)pMsg);
//     if (pMsg->message == WM_MOUSEMOVE
//         && (!::IsRectEmpty(&m_rectScrollUp) || !::IsRectEmpty(&m_rectScrollDn))) {   // +0x16ac, +0x16bc
//         CPoint pt; ::GetCursorPos(&pt); ::ScreenToClient(m_hWnd, &pt);
//         if (::PtInRect(&m_rectScrollUp, pt) || ::PtInRect(&m_rectScrollDn, pt)) {
//             OnMouseMove((UINT)pMsg->wParam, pt);                 // 0xb7ec0
//             return TRUE;
//         }
//     }
//     return CFrameWnd::PreTranslateMessage(pMsg);                 // 0x29ceb0
// Symbol: ?PreTranslateMessage@CMFCPopupMenu@@UEAAHPEAUtagMSG@@@Z
extern "C" int MS_ABI impl__PreTranslateMessage_CMFCPopupMenu__UEAAHPEAUtagMSG___Z(void* pThis, MSG* pMsg)
{
    auto* popup = static_cast<CMFCPopupMenu*>(pThis);
    if (!popup || !pMsg) return FALSE;
    if (auto tooltip = popup->m_wndToolTip.GetSafeHwnd())
        ::SendMessageW(tooltip, TTM_RELAYEVENT, 0, reinterpret_cast<LPARAM>(pMsg));
    if (HasManagedPopupWindow(popup)) return FALSE;
    if (pMsg->message == WM_MOUSEMOVE &&
        (!::IsRectEmpty(&At<RECT>(pThis, kOffRectScrollUp)) || !::IsRectEmpty(&At<RECT>(pThis, kOffRectScrollDn)))) {
        POINT pt = { 0, 0 };
        ::GetCursorPos(&pt);
        ::ScreenToClient(HWndOf(pThis), &pt);
        if (::PtInRect(&At<RECT>(pThis, kOffRectScrollUp), pt) || ::PtInRect(&At<RECT>(pThis, kOffRectScrollDn), pt)) {
            impl__OnMouseMove_CMFCPopupMenu__IEAAXIVCPoint___Z(pThis, static_cast<unsigned int>(pMsg->wParam), PackPoint(pt));
            return TRUE;
        }
    }
    return impl__PreTranslateMessage_CFrameWnd__UEAAHPEAUtagMSG___Z(AsFrame(pThis), pMsg);
}

// The managed popup sizes its window from the same row rectangles it paints and hit-tests.
// Symbol: ?RecalcLayout@CMFCPopupMenu@@UEAAXH@Z
extern "C" void MS_ABI impl__RecalcLayout_CMFCPopupMenu__UEAAXH_Z(void* pThis, int bNotify)
{
    (void)bNotify;
    auto* popup = static_cast<CMFCPopupMenu*>(pThis);
    const auto it = g_popupMenuStates.find(popup);
    if (it != g_popupMenuStates.end()) RelayoutPopup(popup, it->second);
}

// Retail (RVA 0xb78f0, mfc140u): `GetMenuBar()->RemoveAllButtons();` -- vslot
// 0x3a0 then vslot 0x6b0 (CMFCToolBar::RemoveAllButtons, 0x14ec50) on the
// embedded bar.  OpenMFC keeps this popup's item list in the mfccore side table
// that InsertItem/GetMenuItem in this file maintain, so the removal is applied
// there (DEVIATION from the retail dispatch, same visible result through this
// class' item API).
// Symbol: ?RemoveAllItems@CMFCPopupMenu@@QEAAXXZ
extern "C" void MS_ABI impl__RemoveAllItems_CMFCPopupMenu__QEAAXXZ(void* pThis)
{
    if (!pThis) return;
    auto it = g_popupMenuStates.find(static_cast<const CMFCPopupMenu*>(pThis));
    if (it == g_popupMenuStates.end()) return;
    if (it->second.childPopup) {
        it->second.childPopup->CloseMenu();
        it = g_popupMenuStates.find(static_cast<const CMFCPopupMenu*>(pThis));
        if (it == g_popupMenuStates.end()) return;
    }
    for (CMFCToolBarMenuButton* item : it->second.items) {
        if (it->second.ownedItems.erase(item) != 0) delete item;
    }
    it->second.items.clear();
    SelectPopupRow(static_cast<CMFCPopupMenu*>(pThis), -1);
    BindPopupItems(*static_cast<CMFCPopupMenu*>(pThis), it->second);
    RelayoutPopup(static_cast<CMFCPopupMenu*>(pThis), it->second);
}

// Retail (RVA 0xb78b0, mfc140u): `return GetMenuBar()->RemoveButton(iIndex);`
// -- vslot 0x3a0 then vslot 0x6a8 (CMFCToolBar::RemoveButton, 0x14ecf0) on the
// embedded bar.  Applied to the side-table item list as RemoveAllItems above
// (DEVIATION from the retail dispatch); out-of-range indices return FALSE as
// CMFCToolBar::RemoveButton does.
// Symbol: ?RemoveItem@CMFCPopupMenu@@QEAAHH@Z
extern "C" int MS_ABI impl__RemoveItem_CMFCPopupMenu__QEAAHH_Z(void* pThis, int iIndex)
{
    if (!pThis) return FALSE;
    auto it = g_popupMenuStates.find(static_cast<const CMFCPopupMenu*>(pThis));
    if (it == g_popupMenuStates.end()) return FALSE;
    if (iIndex < 0 || iIndex >= static_cast<int>(it->second.items.size())) return FALSE;
    if (it->second.childPopup) {
        it->second.childPopup->CloseMenu();
        it = g_popupMenuStates.find(static_cast<const CMFCPopupMenu*>(pThis));
        if (it == g_popupMenuStates.end() || iIndex >= static_cast<int>(it->second.items.size())) return FALSE;
    }
    CMFCToolBarMenuButton* item = it->second.items[static_cast<size_t>(iIndex)];
    it->second.items.erase(it->second.items.begin() + iIndex);
    if (it->second.ownedItems.erase(item) != 0) delete item;
    if (it->second.selected == iIndex) SelectPopupRow(static_cast<CMFCPopupMenu*>(pThis), -1);
    else if (it->second.selected > iIndex) --it->second.selected;
    BindPopupItems(*static_cast<CMFCPopupMenu*>(pThis), it->second);
    RelayoutPopup(static_cast<CMFCPopupMenu*>(pThis), it->second);
    return TRUE;
}

// Symbol: ?SaveState@CMFCPopupMenu@@UEAAXXZ
extern "C" void MS_ABI impl__SaveState_CMFCPopupMenu__UEAAXXZ(void* pThis)
{
    if (pThis) static_cast<CMFCPopupMenu*>(pThis)->CMFCPopupMenu::SaveState();
}

// Retail (RVA 0xba7d0, mfc140u), fully transcribed:
//     if (nElapse - 1 <= 0xc7)               // 1..200 ms
//         m_AnimationSpeed = nElapse;        // 0x3b1b30
// Symbol: ?SetAnimationSpeed@CMFCPopupMenu@@SAXI@Z
extern "C" void MS_ABI impl__SetAnimationSpeed_CMFCPopupMenu__SAXI_Z(unsigned int nElapse)
{
    if (nElapse - 1u <= 0xc7u) impl__m_AnimationSpeed_CMFCPopupMenu__1IA = nElapse;
}

// Symbol: ?SetMaxWidth@CMFCPopupMenu@@QEAAXH@Z
extern "C" void MS_ABI impl__SetMaxWidth_CMFCPopupMenu__QEAAXH_Z(void* pThis, int width)
{
    if (pThis) static_cast<CMFCPopupMenu*>(pThis)->SetMaxWidth(width);
}

// Symbol: ?SetParentRibbonElement@CMFCPopupMenu@@QEAAXPEAVCMFCRibbonBaseElement@@@Z
extern "C" void MS_ABI impl__SetParentRibbonElement_CMFCPopupMenu__QEAAXPEAVCMFCRibbonBaseElement___Z(
    void* pThis, CMFCRibbonBaseElement* pElem)
{
    auto* popup = static_cast<CMFCPopupMenu*>(pThis);
    if (!popup) return;
    popup->m_pParentRibbonElement = pElem;
    if (pElem) {
        openmfc::ribbon_side::State(pElem).pPopupMenu = popup;
        if (!openmfc::ribbon_side::IsOwnObject(pElem)) At<CMFCPopupMenu*>(pElem, 0x108) = popup;
    }
}

// Retail (RVA 0xbad20, mfc140u), fully transcribed:
//     CMFCCustomizeMenuButton::m_bRecentlyUsedOld = CMFCMenuBar::m_bRecentlyUsedMenus;   // 0x3be1d0 <- 0x3b1b08
//     CMFCMenuBar::m_bRecentlyUsedMenus = FALSE;
//     m_bQuickCusomize = TRUE;                                     // +0x19a8
// Symbol: ?SetQuickMode@CMFCPopupMenu@@QEAAXXZ
extern "C" void MS_ABI impl__SetQuickMode_CMFCPopupMenu__QEAAXXZ(void* pThis)
{
    if (!pThis) return;
    impl__m_bRecentlyUsedOld_CMFCCustomizeMenuButton__2HA = impl__m_bRecentlyUsedMenus_CMFCMenuBar__1HA;
    impl__m_bRecentlyUsedMenus_CMFCMenuBar__1HA = FALSE;
    At<int>(pThis, kOffQuickCustomize) = TRUE;
}

// Symbol: ?SetScrollBar@CMFCPopupMenu@@IEAAXXZ
extern "C" void MS_ABI impl__SetScrollBar_CMFCPopupMenu__IEAAXXZ(void* pThis)
{
    auto* popup = static_cast<CMFCPopupMenu*>(pThis);
    if (HasManagedPopupWindow(popup)) UpdatePopupViewport(popup->GetSafeHwnd(), g_popupMenuStates.at(popup), true);
}

// Retail (RVA 0xb8150..0xb829c, mfc140u), fully decoded.  The entry is
// resolved from the mfc140u export table by ordinal (urva.py; the
// mfc140u_rva_symbols.json map does not list it) and the body matches the
// ANSI export instruction for instruction (mfc140.dll RVA 0xb8710 -- an
// mfc140.dll address, NOT an mfc140u one):
//     if (m_pParentBtn == NULL || !m_pParentBtn->IsKindOf(RUNTIME_CLASS(CMFCToolBarMenuButton))) return;  // +0x228, 0x234cf0, RTC 0x1803b1748
//     GetMenuBar()->SetHot(NULL);                                  // vslot 0x3a0, 0x157d80 = ?SetHot@CMFCToolBar@@QEAAHPEAVCMFCToolBarButton@@@Z (mfc140u export table)
//     CMFCMenuBar::m_bShowAllCommands = TRUE;                      // 0x3be254
//     AFXPlaySystemSound(2);                                       // 0x132460
//     ShowWindow(SW_HIDE); m_bShown = FALSE;                       // 0x2a9ad0, +0x1670
//     if (m_bmpShadowRight.m_hObject)  m_bmpShadowRight.DeleteObject();    // +0x1818 (handle at +0x1820), 0x2a3f60
//     if (m_bmpShadowBottom.m_hObject) m_bmpShadowBottom.DeleteObject();   // +0x1828 (handle at +0x1830)
//     m_ptLocation = m_ptLocationInitial;                          // +0x200 <- +0x208 (one 8-byte move)
//     InitMenuBar();                                               // vslot 0x3f8 (vftable 0x1802f85b0 slot 127 -> 0xb8320), result dropped
//     if (m_bScrollable) { AdjustScroll(FALSE); SetScrollBar(); }  // +0x16a4, 0xb9820, 0xbae90
//     UpdateBottomWindows(FALSE);                                  // 0xb89d0
//     ShowWindow(SW_SHOWNOACTIVATE /*4*/);
//     CWnd* pParent = m_pParentBtn->m_pWndParent;                  // +0x80
//     if (pParent != NULL && ::IsWindow(pParent->m_hWnd)) {        // import 0x1802c7138
//         ::InvalidateRect(pParent->m_hWnd, &m_pParentBtn->m_rect /*+0x68*/, TRUE);   // 0x1802c7128
//         ::UpdateWindow(pParent->m_hWnd);                         // 0x1802c7300
//     }
// Symbol: ?ShowAllCommands@CMFCPopupMenu@@QEAAXXZ
extern "C" void MS_ABI impl__ShowAllCommands_CMFCPopupMenu__QEAAXXZ(void* pThis)
{
    if (!pThis) return;
    CMFCToolBarButton* pBtn = At<CMFCToolBarButton*>(pThis, kOffParentBtn);
    if (!pBtn) return;
    if (!impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(pBtn, impl__GetThisClass_CMFCToolBarMenuButton__SAPEAUCRuntimeClass__XZ()))
        return;
    auto* popup = static_cast<CMFCPopupMenu*>(pThis);
    impl__SetHot_CMFCToolBar__QEAAHPEAVCMFCToolBarButton___Z(&Bar(*popup), nullptr);
    impl__m_bShowAllCommands_CMFCMenuBar__1HA = TRUE;
    impl__AFXPlaySystemSound__YAXH_Z(2);
    impl__ShowWindow_CWnd__QEAAHH_Z(AsWnd(pThis), SW_HIDE);
    At<int>(pThis, kOffShown) = FALSE;
    popup->m_bmpShadowRight.DeleteObject();
    popup->m_bmpShadowBottom.DeleteObject();
    At<POINT>(pThis, kOffPtLocation) = At<POINT>(pThis, kOffPtLocationInitial);
    openmfc::detail::Virtual<127>(impl__InitMenuBar_CMFCPopupMenu__MEAAHXZ)(pThis);
    if (At<int>(pThis, kOffScrollable) != 0) {
        impl__AdjustScroll_CMFCPopupMenu__IEAAHH_Z(pThis, FALSE);
        impl__SetScrollBar_CMFCPopupMenu__IEAAXXZ(pThis);
    }
    impl__UpdateBottomWindows_CMFCPopupMenu__IEAAXH_Z(pThis, FALSE);
    impl__ShowWindow_CWnd__QEAAHH_Z(AsWnd(pThis), SW_SHOWNOACTIVATE);
    static_assert(offsetof(CMFCToolBarButton, m_rect) == 0x68, "m_rect @0x68");
    static_assert(offsetof(CMFCToolBarButton, m_pWndParent) == 0x80, "m_pWndParent @0x80");
    CWnd* pParent = pBtn->m_pWndParent;
    if (pParent != nullptr && ::IsWindow(pParent->m_hWnd)) {
        ::InvalidateRect(pParent->m_hWnd, &At<RECT>(pBtn, 0x68), TRUE);   // &m_pParentBtn->m_rect
        ::UpdateWindow(pParent->m_hWnd);
    }
}

// Symbol: ?StartResize@CMFCPopupMenu@@IEAAHXZ
extern "C" int MS_ABI impl__StartResize_CMFCPopupMenu__IEAAHXZ(void* pThis)
{
    auto* popup = static_cast<CMFCPopupMenu*>(pThis);
    POINT screen{};
    if (!HasManagedPopupWindow(popup) || !::GetCursorPos(&screen)) return FALSE;
    return BeginPopupResize(*popup, screen, PopupResizeHitAtScreen(*popup, screen));
}

// Symbol: ?TearOff@CMFCPopupMenu@@MEAAHVCPoint@@@Z
extern "C" int MS_ABI impl__TearOff_CMFCPopupMenu__MEAAHVCPoint___Z(void* pThis, long long point)
{
    auto* popup = static_cast<CMFCPopupMenu*>(pThis);
    if (!HasManagedPopupWindow(popup)) return FALSE;
    POINT screen = UnpackPoint(point);
    return ::ClientToScreen(popup->GetSafeHwnd(), &screen) && TearOffPopup(*popup, screen, false);
}

// Symbol: ?TriggerResize@CMFCPopupMenu@@QEAAXXZ
extern "C" void MS_ABI impl__TriggerResize_CMFCPopupMenu__QEAAXXZ(void* pThis)
{
    auto* popup = static_cast<CMFCPopupMenu*>(pThis);
    if (!HasManagedPopupWindow(popup)) return;
    auto& state = g_popupMenuStates.at(popup);
    LayoutPopupRows(state);
    const HWND window = popup->GetSafeHwnd();
    UpdatePopupViewport(window, state, true);
    if (state.selected >= 0) EnsurePopupRowVisible(popup, state, state.selected);
    ::RedrawWindow(window, nullptr, nullptr, RDW_INVALIDATE | RDW_ALLCHILDREN | RDW_UPDATENOW | RDW_FRAME);
    if (const HWND owner = ::GetWindow(window, GW_OWNER)) ::UpdateWindow(owner);
}

// Retail (RVA 0xbacd0, mfc140u), fully transcribed:
//     for (CMFCPopupMenu* p = m_pActivePopupMenu; p != NULL; p = p->GetParentPopupMenu()) {   // 0x3be288, 0xb7550
//         if (CWnd::FromHandlePermanent(p->m_hWnd) != NULL)        // 0x28adc0
//             p->UpdateShadow(lprectScreen);                       // 0xba8a0
//     }
// Symbol: ?UpdateAllShadows@CMFCPopupMenu@@SAXPEAUtagRECT@@@Z
extern "C" void MS_ABI impl__UpdateAllShadows_CMFCPopupMenu__SAXPEAUtagRECT___Z(RECT* lprectScreen)
{
    for (void* p = impl__m_pActivePopupMenu_CMFCPopupMenu__1PEAV1_EA; p != nullptr;
         p = impl__GetParentPopupMenu_CMFCPopupMenu__QEBAPEAV1_XZ(p)) {
        if (impl__FromHandlePermanent_CWnd__SAPEAV1_PEAUHWND_____Z(HWndOf(p)) != nullptr) {
            impl__UpdateShadow_CMFCPopupMenu__QEAAXPEAUtagRECT___Z(p, lprectScreen);
        }
    }
}

// Retail (RVA 0xb89d0, mfc140u), fully transcribed:
//     CWnd* pWndTop = GetTopLevelParent();                         // 0x28e2e0
//     if (pWndTop == NULL) return;
//     if (m_iShadowSize != 0 && !m_bForceShadow) {                 // +0x1810, 0x3b1b34
//         RECT rcTop = {}; ::GetWindowRect(pWndTop->m_hWnd, &rcTop);
//         RECT rcMenu = { m_ptLocation.x, m_ptLocation.y,                          // +0x200
//                         m_ptLocation.x + m_iShadowSize + m_FinalSize.cx,         // +0x210
//                         m_ptLocation.y + m_iShadowSize + m_FinalSize.cy };
//         if (GetExStyle() & WS_EX_LAYOUTRTL)                                      // 0x2a96c0, bit 22
//             ::OffsetRect(&rcMenu, -(m_iShadowSize + m_FinalSize.cx), 0);
//         RECT rcUnion = {}; ::UnionRect(&rcUnion, &rcMenu, &rcTop);
//         if (!::EqualRect(&rcUnion, &rcMenu)) {
//             m_iShadowSize = 0;
//             if (!bCheckOnly)
//                 SetWindowPos(NULL, -1, -1, m_FinalSize.cx, m_FinalSize.cy,
//                              SWP_NOMOVE|SWP_NOZORDER|SWP_NOACTIVATE /*0x16*/);   // 0x2a9a60; x/y are -1 in the bytes
//             return;
//         }
//     }
//     ::UpdateWindow(pWndTop->m_hWnd);
// (Yes: the rect test is UnionRect/EqualRect against rcMenu, i.e. the shadow
// is dropped unless the top-level window lies inside the menu rect; that is
// what the retail bytes do.)
// Symbol: ?UpdateBottomWindows@CMFCPopupMenu@@IEAAXH@Z
extern "C" void MS_ABI impl__UpdateBottomWindows_CMFCPopupMenu__IEAAXH_Z(void* pThis, int bCheckOnly)
{
    if (!pThis) return;
    CWnd* pWndTop = static_cast<CWnd*>(impl__GetTopLevelParent_CWnd__QEBAPEAV1_XZ(AsWnd(pThis)));
    if (!pWndTop) return;
    if (At<int>(pThis, kOffShadowSize) != 0 && impl__m_bForceShadow_CMFCPopupMenu__1HA == 0) {
        RECT rcTop = { 0, 0, 0, 0 };
        ::GetWindowRect(pWndTop->m_hWnd, &rcTop);
        const POINT ptLocation = At<POINT>(pThis, kOffPtLocation);
        const SIZE  sizeFinal  = At<SIZE>(pThis, kOffFinalSize);
        const int   nShadow    = At<int>(pThis, kOffShadowSize);
        RECT rcMenu = { ptLocation.x, ptLocation.y,
                        ptLocation.x + nShadow + sizeFinal.cx,
                        ptLocation.y + nShadow + sizeFinal.cy };
        if (impl__GetExStyle_CWnd__QEBAKXZ(AsWnd(pThis)) & WS_EX_LAYOUTRTL) {
            ::OffsetRect(&rcMenu, -(nShadow + sizeFinal.cx), 0);
        }
        RECT rcUnion = { 0, 0, 0, 0 };
        ::UnionRect(&rcUnion, &rcMenu, &rcTop);
        if (!::EqualRect(&rcUnion, &rcMenu)) {
            At<int>(pThis, kOffShadowSize) = 0;
            if (bCheckOnly == 0) {
                impl__SetWindowPos_CWnd__QEAAHPEBV1_HHHHI_Z(AsWnd(pThis), nullptr, -1, -1, sizeFinal.cx, sizeFinal.cy,
                                                            SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE);
            }
            return;
        }
    }
    ::UpdateWindow(pWndTop->m_hWnd);
}

// Retail (RVA 0xba8a0, mfc140u), transcribed:
//     if (m_iShadowSize <= 0) return;                              // +0x1810
//     CWnd* pWndTop = GetTopLevelParent();                         // 0x28e2e0
//     if (pWndTop == NULL || pWndTop->m_hWnd == NULL) return;
//     BOOL bRTL = GetExStyle() & WS_EX_LAYOUTRTL;                  // 0x2a96c0
//     CRect rectClient; ::GetClientRect(m_hWnd, &rectClient);
//     CRect rectShadowRight = rectClient, rectShadowBottom = rectClient;
//     if (lprectScreen) {
//         CRect rectScreen(lprectScreen); ScreenToClient(&rectScreen);   // 0x2a32b0
//         CRect r = rectClient;
//         if (bRTL) r.right = rectClient.left + m_iShadowSize + 1; else r.left = rectClient.right - m_iShadowSize - 1;
//         if (!IntersectRect(&rectShadowRight, &rectScreen, &r)) SetRectEmpty(&rectShadowRight);
//         r = rectClient; r.top = rectClient.bottom - m_iShadowSize - 1;
//         if (!IntersectRect(&rectShadowBottom, &rectScreen, &r)) SetRectEmpty(&rectShadowBottom);
//         if (IsRectEmpty(&rectShadowRight) && IsRectEmpty(&rectShadowBottom)) return;
//     }
//     CRect rectWindow; ::GetWindowRect(m_hWnd, &rectWindow);
//     if (!m_bForceShadow) {                                       // 0x3b1b34
//         CRect rectTop; ::GetWindowRect(pWndTop->m_hWnd, &rectTop);
//         CRect rectUnion; UnionRect(&rectUnion, &rectWindow, &rectTop);
//         if (!EqualRect(&rectUnion, &rectTop)) return;
//     }
//     int iShadowSize = m_iShadowSize; m_iShadowSize = 0;
//     m_bmpShadowRight.DeleteObject(); m_bmpShadowBottom.DeleteObject();   // +0x1818/+0x1828, only when m_hObject
//     GetMenuBar()->m_bInUpdateShadow = TRUE;                      // vslot 0x3a0, bar +0x111c
//     SetWindowPos(NULL, x, y, cx - iShadow, cy - iShadow, flags);  // RTL: window pos shifted by iShadow, 0x41c; else -1,-1, 0x41e
//     redraw each non-empty shadow strip on pWndTop (MapWindowPoints + RedrawWindow 0x185),
//     the bottom one only if it differs from the right one; ::UpdateWindow(pWndTop->m_hWnd);
//     m_iShadowSize = iShadowSize; SetWindowPos back to the full client size;
//     InvalidateRect the same strips on this window; ::UpdateWindow(m_hWnd);
//     GetMenuBar()->m_bInUpdateShadow = FALSE;
// Symbol: ?UpdateShadow@CMFCPopupMenu@@QEAAXPEAUtagRECT@@@Z
extern "C" void MS_ABI impl__UpdateShadow_CMFCPopupMenu__QEAAXPEAUtagRECT___Z(void* pThis, RECT* lprectScreen)
{
    if (!pThis) return;
    if (At<int>(pThis, kOffShadowSize) <= 0) return;
    CWnd* pWndTop = static_cast<CWnd*>(impl__GetTopLevelParent_CWnd__QEBAPEAV1_XZ(AsWnd(pThis)));
    if (pWndTop == nullptr || pWndTop->m_hWnd == nullptr) return;
    const HWND hWnd = HWndOf(pThis);
    const bool bRTL = (impl__GetExStyle_CWnd__QEBAKXZ(AsWnd(pThis)) & WS_EX_LAYOUTRTL) != 0;

    RECT rectClient = { 0, 0, 0, 0 };
    ::GetClientRect(hWnd, &rectClient);
    RECT rectShadowRight = rectClient;
    RECT rectShadowBottom = rectClient;

    if (lprectScreen != nullptr) {
        RECT rectScreen;
        ::CopyRect(&rectScreen, lprectScreen);
        impl__ScreenToClient_CWnd__QEBAXPEAUtagRECT___Z(AsWnd(pThis), &rectScreen);
        const int nShadow = At<int>(pThis, kOffShadowSize);
        RECT r = rectClient;
        if (bRTL) r.right = rectClient.left + 1 + nShadow;
        else      r.left = rectClient.right - nShadow - 1;
        if (!::IntersectRect(&rectShadowRight, &rectScreen, &r)) ::SetRectEmpty(&rectShadowRight);
        r = rectClient;
        r.top = rectClient.bottom - At<int>(pThis, kOffShadowSize) - 1;
        if (!::IntersectRect(&rectShadowBottom, &rectScreen, &r)) ::SetRectEmpty(&rectShadowBottom);
        if (::IsRectEmpty(&rectShadowRight) && ::IsRectEmpty(&rectShadowBottom)) return;
    }

    RECT rectWindow = { 0, 0, 0, 0 };
    ::GetWindowRect(hWnd, &rectWindow);
    if (impl__m_bForceShadow_CMFCPopupMenu__1HA == 0) {
        RECT rectTop = { 0, 0, 0, 0 };
        ::GetWindowRect(pWndTop->m_hWnd, &rectTop);
        RECT rectUnion = { 0, 0, 0, 0 };
        ::UnionRect(&rectUnion, &rectWindow, &rectTop);
        if (!::EqualRect(&rectUnion, &rectTop)) return;
    }

    auto* bar = PopupBarFor(pThis);
    if (!bar) return;
    const int iShadowSize = At<int>(pThis, kOffShadowSize);
    At<int>(pThis, kOffShadowSize) = 0;
    for (int off : { kOffBmpShadowRight, kOffBmpShadowBottom }) {
        CGdiObject* pBmp = reinterpret_cast<CGdiObject*>(static_cast<char*>(pThis) + off);
        if (At<HGDIOBJ>(pBmp, 8) != nullptr) impl__DeleteObject_CGdiObject__QEAAHXZ(pBmp);
    }

    bar->m_bInUpdateShadow = TRUE;

    RECT rectWnd = { 0, 0, 0, 0 };
    UINT uiFlags;
    if (bRTL) {
        uiFlags = SWP_NOZORDER | SWP_NOREDRAW | SWP_NOACTIVATE | SWP_NOOWNERZORDER;   // 0x41c
        ::GetWindowRect(hWnd, &rectWnd);
        impl__SetWindowPos_CWnd__QEAAHPEBV1_HHHHI_Z(AsWnd(pThis), nullptr,
            rectWnd.left + iShadowSize, rectWnd.top,
            rectClient.right - iShadowSize - rectClient.left,
            rectClient.bottom - iShadowSize - rectClient.top, uiFlags);
    } else {
        uiFlags = SWP_NOMOVE | SWP_NOZORDER | SWP_NOREDRAW | SWP_NOACTIVATE | SWP_NOOWNERZORDER;   // 0x41e
        impl__SetWindowPos_CWnd__QEAAHPEBV1_HHHHI_Z(AsWnd(pThis), nullptr, -1, -1,
            rectClient.right - iShadowSize - rectClient.left,
            rectClient.bottom - iShadowSize - rectClient.top, uiFlags);
    }

    const UINT uiRedraw = RDW_INVALIDATE | RDW_ERASE | RDW_ALLCHILDREN | RDW_UPDATENOW;   // 0x185
    RECT rect = rectShadowRight;
    if (!::IsRectEmpty(&rectShadowRight)) {
        ::MapWindowPoints(hWnd, pWndTop->m_hWnd, reinterpret_cast<POINT*>(&rect), 2);
        ::RedrawWindow(pWndTop->m_hWnd, &rect, nullptr, uiRedraw);
    }
    rect = rectShadowBottom;
    if (!::IsRectEmpty(&rectShadowBottom) && !::EqualRect(&rectShadowRight, &rectShadowBottom)) {
        ::MapWindowPoints(hWnd, pWndTop->m_hWnd, reinterpret_cast<POINT*>(&rect), 2);
        ::RedrawWindow(pWndTop->m_hWnd, &rect, nullptr, uiRedraw);
    }
    ::UpdateWindow(pWndTop->m_hWnd);

    At<int>(pThis, kOffShadowSize) = iShadowSize;
    impl__SetWindowPos_CWnd__QEAAHPEBV1_HHHHI_Z(AsWnd(pThis), nullptr,
        bRTL ? rectWnd.left : -1, bRTL ? rectWnd.top : -1,
        rectClient.right - rectClient.left, rectClient.bottom - rectClient.top, uiFlags);

    if (!::IsRectEmpty(&rectShadowRight)) ::InvalidateRect(hWnd, &rectShadowRight, TRUE);
    if (!::IsRectEmpty(&rectShadowBottom) && !::EqualRect(&rectShadowRight, &rectShadowBottom))
        ::InvalidateRect(hWnd, &rectShadowBottom, TRUE);
    ::UpdateWindow(hWnd);
    bar->m_bInUpdateShadow = FALSE;
}

namespace {
LRESULT OnPopupMessage(CMFCPopupMenu* popup, WPARAM wp, LPARAM lp) {
    const MSG* message = CWnd::GetCurrentMessage();
    return HandlePopupMessage(popup, message->hwnd, message->message, wp, lp);
}
const AFX_MSGMAP_ENTRY popupMenuEntries[] = {
    {WM_CREATE, 0, 0, 0, AfxSig_l_w_l, openmfc::message_maps::Handler(OnPopupMessage)},
    {WM_PAINT, 0, 0, 0, AfxSig_l_w_l, openmfc::message_maps::Handler(OnPopupMessage)},
    {WM_PRINTCLIENT, 0, 0, 0, AfxSig_l_w_l, openmfc::message_maps::Handler(OnPopupMessage)},
    {WM_SIZE, 0, 0, 0, AfxSig_l_w_l, openmfc::message_maps::Handler(OnPopupMessage)},
    {WM_MOUSEACTIVATE, 0, 0, 0, AfxSig_l_w_l, openmfc::message_maps::Handler(OnPopupMessage)},
    {WM_NCHITTEST, 0, 0, 0, AfxSig_l_w_l, openmfc::message_maps::Handler(OnPopupMessage)},
    {WM_SETCURSOR, 0, 0, 0, AfxSig_l_w_l, openmfc::message_maps::Handler(OnPopupMessage)},
    {WM_NCLBUTTONDOWN, 0, 0, 0, AfxSig_l_w_l, openmfc::message_maps::Handler(OnPopupMessage)},
    {WM_NCMOUSEMOVE, 0, 0, 0, AfxSig_l_w_l, openmfc::message_maps::Handler(OnPopupMessage)},
    {WM_NCLBUTTONUP, 0, 0, 0, AfxSig_l_w_l, openmfc::message_maps::Handler(OnPopupMessage)},
    {WM_MOUSEMOVE, 0, 0, 0, AfxSig_l_w_l, openmfc::message_maps::Handler(OnPopupMessage)},
    {WM_LBUTTONDOWN, 0, 0, 0, AfxSig_l_w_l, openmfc::message_maps::Handler(OnPopupMessage)},
    {WM_LBUTTONUP, 0, 0, 0, AfxSig_l_w_l, openmfc::message_maps::Handler(OnPopupMessage)},
    {WM_RBUTTONDOWN, 0, 0, 0, AfxSig_l_w_l, openmfc::message_maps::Handler(OnPopupMessage)},
    {WM_MOUSEWHEEL, 0, 0, 0, AfxSig_l_w_l, openmfc::message_maps::Handler(OnPopupMessage)},
    {WM_VSCROLL, 0, 0, 0, AfxSig_l_w_l, openmfc::message_maps::Handler(OnPopupMessage)},
    {WM_TIMER, 0, 0, 0, AfxSig_l_w_l, openmfc::message_maps::Handler(OnPopupMessage)},
    {WM_KEYDOWN, 0, 0, 0, AfxSig_l_w_l, openmfc::message_maps::Handler(OnPopupMessage)},
    {WM_CHAR, 0, 0, 0, AfxSig_l_w_l, openmfc::message_maps::Handler(OnPopupMessage)},
    {WM_CAPTURECHANGED, 0, 0, 0, AfxSig_l_w_l, openmfc::message_maps::Handler(OnPopupMessage)},
    {WM_KILLFOCUS, 0, 0, 0, AfxSig_l_w_l, openmfc::message_maps::Handler(OnPopupMessage)},
    {WM_ACTIVATEAPP, 0, 0, 0, AfxSig_l_w_l, openmfc::message_maps::Handler(OnPopupMessage)},
    {WM_CANCELMODE, 0, 0, 0, AfxSig_l_w_l, openmfc::message_maps::Handler(OnPopupMessage)},
    {WM_CLOSE, 0, 0, 0, AfxSig_l_w_l, openmfc::message_maps::Handler(OnPopupMessage)},
    {WM_DESTROY, 0, 0, 0, AfxSig_l_w_l, openmfc::message_maps::Handler(OnPopupMessage)},
    {WM_NCDESTROY, 0, 0, 0, AfxSig_l_w_l, openmfc::message_maps::Handler(OnPopupMessage)},
    {0, 0, 0, 0, AfxSig_end, nullptr}
};
}
namespace openmfc::detail::mfc06msgmap {
const AFX_MSGMAP* AFXAPI gbm_CMFCPopupMenu();
extern const AFX_MSGMAP classCMFCPopupMenu_msgmap{gbm_CMFCPopupMenu, popupMenuEntries};
}
