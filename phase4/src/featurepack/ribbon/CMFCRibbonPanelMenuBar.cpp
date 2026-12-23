// CMFCRibbonPanelMenuBar — OpenMFC implementation.
// Sources: manual_small_stub_implementations.cpp
//
// ---------------------------------------------------------------------------
// Object model (read before touching any body)
// ---------------------------------------------------------------------------
// OpenMFC has no C++ declaration of CMFCRibbonPanelMenuBar; the only trace of
// the class in include/openmfc/ is the CRuntimeClass descriptor
// (featurepack/menu/RuntimeClasses.cpp: MFC_TOOLBARS_DESC(CMFCRibbonPanelMenuBar,
// 5520, ...)), whose object size 5520 == 0x1590 is the retail size.  The bodies
// below therefore follow the standing convention of featurepack/menu/
// CMFCPopupMenu.cpp and CMFCPopupMenuBar.cpp: they address the RETAIL layout on
// the assumption that the caller's object is retail-sized (an MSVC client
// allocates sizeof(CMFCRibbonPanelMenuBar) == 0x1590 from the real headers and
// runs one of the five exported constructors below, which construct the
// CMFCPopupMenuBar subobject through its OpenMFC thunk and then initialise the
// own members through CommonInit).
//
// Own-member layout, in the declaration order of the on-host MSVC 14.51
// afxribbonpanelmenu.h, starting where the 0x1420-byte retail CMFCPopupMenuBar
// ends (featurepack/menu/CMFCPopupMenuBar.cpp pins that size).  Every offset
// was read out of the disassembled retail bodies (mfc140u.dll; the RVA is
// cited at each function):
//
//   +0x1420  BOOL   m_bTracked              (TrackMouseEvent armed)
//   +0x1424  BOOL   m_bSimpleMode           (AddButtons stores 1)
//   +0x1428  BOOL   m_bIsMenuMode
//   +0x142c  BOOL   m_bIsDefaultMenuLook
//   +0x1430  BOOL   m_bIsQATPopup
//   +0x1434  BOOL   m_bCustomizeMenu        (CommonInit stores 1)
//   +0x1438  BOOL   m_bIsFloaty
//   +0x143c  BOOL   m_bHasKeyTips
//   +0x1440  BOOL   m_bSetKeyTips
//   +0x1444  BOOL   m_bAutoCommandTimer
//   +0x1448  CSize  m_sizePrefered
//   +0x1450  CSize  m_sizeCategory
//   +0x1458  CRect  m_rectAutoCommand
//   +0x1468  CPoint m_ptStartMenu           (CommonInit stores (-1,-1))
//   +0x1470  CScrollBar m_wndScrollBarVert  (embedded, 0xe8 bytes; m_hWnd at +0x14b0)
//   +0x1558  CMFCRibbonBar*         m_pRibbonBar
//   +0x1560  CMFCRibbonPanel*       m_pPanel            (owned)
//   +0x1568  CMFCRibbonPanel*       m_pPanelOrigin      (the ctor argument)
//   +0x1570  CMFCRibbonButton*      m_pDelayedCloseButton
//   +0x1578  CMFCRibbonButton*      m_pDelayedButton
//   +0x1580  CMFCRibbonCategory*    m_pCategory         (owned)
//   +0x1588  CMFCRibbonBaseElement* m_pPressed
//   sizeof   0x1590 (5520)
//
// Inherited members the bodies use (all declared by OpenMFC at the retail
// offsets, pinned by the static_asserts below): CWnd::m_hWnd (+0x40),
// CBasePane::m_AccData (+0x150), CMFCToolBar::m_bInUpdateShadow (+0x111c),
// CMFCToolBar::m_iAccHotItem (+0x1154), CMFCToolBar::m_pToolTip (+0x12e8);
// and, past CMFCPopupMenuBar, the retail
// CMFCPopupMenuBar members m_bDisableSideBarInXPMode (+0x1350), m_iOffset
// (+0x1364) and m_bResizeTracking (+0x13a4) (offsets from CMFCPopupMenuBar.cpp).
//
// Timer ids: 0xec1b (delayed open of m_pDelayedButton), 0xec1c (delayed close
// of m_pDelayedCloseButton), 0xec1d (auto-repeat / auto-command), 0xec07
// (CMFCToolBar accessibility hot-item timer).
//
// Vtable slots named below were resolved against the mfc140u vftables: this
// class 0x30a748 (dumped in full), CMFCRibbonPanel 0x309390, CMFCRibbonCategory
// 0x3014c8, CMFCRibbonBaseElement 0x2dc5c0, CMFCRibbonBar 0x2fee78,
// CMFCVisualManager 0x31c128 (read out of ??0CMFCVisualManager@@QEAA@H@Z), and
// cross-checked against the declaration order of the on-host MSVC 14.51
// afxribbonpanel.h / afxribboncategory.h / afxbaseribbonelement.h /
// afxribbonbutton.h / afxribbonpalettegallery.h.  Own-class slots: +0x228
// PreTranslateMessage, +0x498 OnUpdateCmdUI, +0x4b8 OnSetAccData, +0x810 OnKey,
// +0x890 CloseDelayedSubMenu, +0x898 RestoreDelayedSubMenu, +0x8a0
// IsRibbonPanel, +0x8a8 IsRibbonPanelInRegularMode, +0x8b0 OnClickButton,
// +0x8b8 OnChangeHighlighted, +0x8c0 OnDrawMenuBorder.  The message-map
// handlers were located through the AFX_MSGMAP at 0x30a568 (mfc140u).
//
#include "detail/ManualSmallStubImplementationsSupport.h"
#include "detail/CMemDCSupport.h"
#include "detail/RibbonCategoryLayout.h"
#include "detail/RibbonInput.h"
#include "detail/RibbonBarElements.h"
#include "detail/RibbonGallery.h"
#include "detail/RibbonMainPanel.h"
#include "detail/ClassTables.h"
#include "detail/VirtualCall.h"

namespace rb = openmfc::ribbon_bar;
namespace rs = openmfc::ribbon_side;

extern "C" {
void MS_ABI impl__CopyFrom_CMFCRibbonMainPanel__MEAAXAEAVCMFCRibbonPanel___Z(
    rb::MainPanel*, CMFCRibbonPanel&);
void MS_ABI impl__RepositionMenu_CMFCRibbonPanel__MEAAXPEAVCDC__AEBVCRect___Z(
    CMFCRibbonPanel*, CDC*, const CRect&);
int MS_ABI impl__GetHeight_CMFCRibbonPanel__MEBAHPEAVCDC___Z(const CMFCRibbonPanel*, CDC*);
CSize* MS_ABI impl__GetPaltteMinSize_CMFCRibbonPanel__IEBA_AVCSize__XZ(const CMFCRibbonPanel*, CSize*);
void MS_ABI impl__ScrollPalette_CMFCRibbonPanel__IEAAXHH_Z(CMFCRibbonPanel*, int, int);
int MS_ABI impl__GetMenuRowHeight_CMFCRibbonGallery__IEBAHXZ(const CMFCRibbonGallery*);
CMFCRibbonBaseElement* MS_ABI impl__GetHighlighted_CMFCRibbonPanel__QEBAPEAVCMFCRibbonBaseElement__XZ(
    const CMFCRibbonPanel*);
extern std::uint32_t impl__m_uiPopupTimerDelay_CMFCPopupMenuBar__1IA;
extern std::int32_t impl__m_bCustomizeMode_CMFCToolBar__1HA;
const MSG* MS_ABI impl__GetCurrentMessage_CWnd__KAPEBUtagMSG__XZ();
}

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <mutex>

class CMFCRibbonPanelMenuBar;
class CMFCRibbonCmdUI;
class CMFCRibbonGallery;

namespace {
// Inherited members (OpenMFC declares them at the retail offsets).
constexpr int kOffHWnd                 = 0x40;    // CWnd::m_hWnd
constexpr int kOffAccData              = 0x150;   // CBasePane::m_AccData (CAccessibilityData, 88 bytes)
constexpr int kOffInUpdateShadow       = 0x111c;  // CMFCToolBar::m_bInUpdateShadow
constexpr int kOffAccHotItem           = 0x1154;  // CMFCToolBar::m_iAccHotItem
constexpr int kOffToolTip              = 0x12e8;  // CMFCToolBar::m_pToolTip (CMFCToolTipCtrl*)
constexpr int kOffDisableSideBarInXP   = 0x1350;  // CMFCPopupMenuBar::m_bDisableSideBarInXPMode
constexpr int kOffOffset               = 0x1364;  // CMFCPopupMenuBar::m_iOffset
constexpr int kOffResizeTracking       = 0x13a4;  // CMFCPopupMenuBar::m_bResizeTracking
constexpr int kOffPopupMenuBarOwnEnd   = 0x1420;
constexpr int kOffPopupMenuBarEnd      = 0x1420;  // end of the retail CMFCPopupMenuBar
// Own members (afxribbonpanelmenu.h order).
constexpr int kOffTracked              = 0x1420;
constexpr int kOffSimpleMode           = 0x1424;
constexpr int kOffIsMenuMode           = 0x1428;
constexpr int kOffIsDefaultMenuLook    = 0x142c;
constexpr int kOffIsQATPopup           = 0x1430;
constexpr int kOffCustomizeMenu        = 0x1434;
constexpr int kOffIsFloaty             = 0x1438;
constexpr int kOffHasKeyTips           = 0x143c;
constexpr int kOffSetKeyTips           = 0x1440;
constexpr int kOffAutoCommandTimer     = 0x1444;
constexpr int kOffSizePrefered         = 0x1448;
constexpr int kOffSizeCategory         = 0x1450;
constexpr int kOffRectAutoCommand      = 0x1458;
constexpr int kOffPtStartMenu          = 0x1468;
constexpr int kOffScrollBarVert        = 0x1470;
constexpr int kOffRibbonBar            = 0x1558;
constexpr int kOffPanel                = 0x1560;
constexpr int kOffPanelOrigin          = 0x1568;
constexpr int kOffDelayedCloseButton   = 0x1570;
constexpr int kOffDelayedButton        = 0x1578;
constexpr int kOffCategory             = 0x1580;
constexpr int kOffPressed              = 0x1588;
constexpr int kRetailSize              = 0x1590;

static_assert(offsetof(CWnd, m_hWnd) == kOffHWnd, "CWnd::m_hWnd");
static_assert(offsetof(CBasePane, m_AccData) == kOffAccData, "CBasePane::m_AccData");
static_assert(offsetof(CMFCToolBar, m_bInUpdateShadow) == kOffInUpdateShadow, "CMFCToolBar::m_bInUpdateShadow");
static_assert(offsetof(CMFCToolBar, m_iAccHotItem) == kOffAccHotItem, "CMFCToolBar::m_iAccHotItem");
static_assert(offsetof(CMFCToolBar, m_pToolTip) == kOffToolTip, "CMFCToolBar::m_pToolTip");
static_assert(sizeof(CMFCToolBar) == kOffDisableSideBarInXP, "CMFCPopupMenuBar's own members start at 0x1350");
static_assert(sizeof(CMFCPopupMenuBar) == kOffPopupMenuBarOwnEnd, "CMFCPopupMenuBar SDK layout");
static_assert(sizeof(CWnd) == 0xe8 && kOffScrollBarVert + 0xe8 == kOffRibbonBar, "m_wndScrollBarVert is a 0xe8-byte CWnd");
static_assert(sizeof(CScrollBar) == sizeof(CWnd), "OpenMFC's CScrollBar adds no members to CWnd");
static_assert(kOffPressed + 8 == kRetailSize, "retail CMFCRibbonPanelMenuBar is 0x1590 bytes");
static_assert(sizeof(CAccessibilityData) == 88, "CAccessibilityData");
static_assert(offsetof(CDC, m_hDC) == 8, "CDC::m_hDC");
// CMFCRibbonBar is declared at retail size (afxmfc.h); the members read here:
static_assert(offsetof(CMFCRibbonBar, m_nKeyboardNavLevel) == 0x414, "CMFCRibbonBar::m_nKeyboardNavLevel");
static_assert(offsetof(CMFCRibbonBar, m_nTooltipWidthRegular) == 0x41c, "CMFCRibbonBar::m_nTooltipWidthRegular");
static_assert(offsetof(CMFCRibbonBar, m_nTooltipWidthLargeImage) == 0x420, "CMFCRibbonBar::m_nTooltipWidthLargeImage");
static_assert(offsetof(CMFCRibbonBar, m_bQuickAccessToolbarOnTop) == 0x434, "CMFCRibbonBar::m_bQuickAccessToolbarOnTop");
static_assert(offsetof(CMFCRibbonBar, m_bToolTip) == 0x450, "CMFCRibbonBar::m_bToolTip");
static_assert(offsetof(CMFCRibbonBar, m_bToolTipDescr) == 0x454, "CMFCRibbonBar::m_bToolTipDescr");
static_assert(offsetof(CMFCRibbonBar, m_bReplaceFrameCaption) == 0x468, "CMFCRibbonBar::m_bReplaceFrameCaption");
static_assert(offsetof(CMFCRibbonBar, m_pActiveCategory) == 0xb08, "CMFCRibbonBar::m_pActiveCategory");
static_assert(offsetof(CMFCRibbonBar, m_pKeyboardNavLevelCurrent) == 0xc10, "CMFCRibbonBar::m_pKeyboardNavLevelCurrent");

// Retail CMFCPopupMenu members (the offsets CMFCPopupMenu.cpp pins).
constexpr int kOffPopupParentRibbonElement = 0x19b8;  // CMFCRibbonBaseElement* m_pParentRibbonElement
constexpr int kOffPopupScrollable          = 0x16a4;  // BOOL written by CalcSize when the menu overflows
// Retail CMFCRibbonPanelMenu: CMFCPopupMenu (0x19c8) + m_wndRibbonBar (0x1590) then
constexpr int kOffPanelMenuForceClose      = 0x2f58;  // BOOL m_bForceClose (object size 0x2f60 == 12128, RuntimeClasses.cpp)
// Retail CArray<T*,T*> (a CObject): vfptr, m_pData +8, m_nSize +0x10.  OpenMFC's
// CArray (afx.h) has no vfptr, so a client-supplied array is read by offset.
constexpr int kOffMsArrayData = 0x08;
constexpr int kOffMsArraySize = 0x10;
// Retail CMFCRibbonCmdUI (a CCmdUI + m_pUpdated): 0x48 bytes, m_pOther at +0x20.
constexpr int kRibbonCmdUISize     = 0x48;
constexpr int kOffCmdUIOther       = 0x20;
// Retail CMFCToolTipCtrl members retail's OnNeedTipText writes (afxtooltipctrl.h
// order; documented at that function, not written here): m_pRibbonButton
// +0x138, m_ptLocation +0x198, m_nFixedWidthRegular +0x1a0, m_nFixedWidthWithImage +0x1a4.

constexpr UINT_PTR kTimerDelayedOpen  = 0xec1b;
constexpr UINT_PTR kTimerDelayedClose = 0xec1c;
constexpr UINT_PTR kTimerAutoCommand  = 0xec1d;
constexpr UINT_PTR kTimerAccHot       = 0xec07;
constexpr UINT     kAfxTooltipTypeRibbon = 0x200;   // AFX_TOOLTIP_TYPE_RIBBON
constexpr int      kTooltipMaxWidth      = 0x280;   // 640
constexpr UINT     kRdwInvalidateEraseUpdate = 0x105;   // RDW_INVALIDATE|RDW_ERASE|RDW_UPDATENOW
constexpr UINT     kRdwInvalidateEraseUpdateAll = 0x185; // ... |RDW_ALLCHILDREN
constexpr int      kGlobalDataInitGate        = 0x000;
constexpr int      kGlobalDataEnableAccessibility = 0x278;  // written by ?EnableAccessibilitySupport@AFX_GLOBAL_DATA@@ (RVA 0x6bec0, mfc140u: `mov %edx,0x278(%rcx)`)
constexpr int      kGlobalDataMenuAnimation   = 0x26c;  // bMenuAnimation:  SPI_GETMENUANIMATION (0x1002) in ?OnSettingChange@AFX_GLOBAL_DATA@@ (RVA 0x6b0a0, mfc140u)
constexpr int      kGlobalDataMenuFadeEffect  = 0x270;  // bMenuFadeEffect: SPI_GETMENUFADE (0x1012), same function
constexpr std::uint32_t kSystemDefaultAnimation = 999;  // CMFCPopupMenu::SYSTEM_DEFAULT_ANIMATION
constexpr std::uint32_t kAnimationSlide = 2, kAnimationFade = 3;   // CMFCPopupMenu::SLIDE / FADE
constexpr UINT     kScrollBarStyle = 0x50000001;   // WS_CHILD|WS_VISIBLE|SBS_VERT
constexpr int      kAfxWmUpdateToolTipsMask = 0x200;  // AFX_TOOLTIP_TYPE_RIBBON bit tested by OnUpdateToolTips
constexpr int      kDefaultAutoRepeatDelay = 0x64;   // 100 ms, OnLButtonDown's default

template <class T> inline T& At(void* p, int off) {
    return *reinterpret_cast<T*>(static_cast<char*>(p) + off);
}
template <class T> inline const T& At(const void* p, int off) {
    return *reinterpret_cast<const T*>(static_cast<const char*>(p) + off);
}
inline HWND HWndOf(const void* p) { return At<HWND>(p, kOffHWnd); }
inline CWnd* AsWnd(void* p) { return static_cast<CWnd*>(static_cast<CMFCPopupMenuBar*>(p)); }
inline CMFCPopupMenuBar* AsPopupMenuBar(void* p) { return static_cast<CMFCPopupMenuBar*>(p); }
inline CMFCToolBar* AsToolBar(void* p) { return static_cast<CMFCToolBar*>(static_cast<CMFCPopupMenuBar*>(p)); }
inline CMFCRibbonBar*& RibbonBarOf(void* p) { return At<CMFCRibbonBar*>(p, kOffRibbonBar); }
inline CMFCRibbonBar* RibbonBarOf(const void* p) { return At<CMFCRibbonBar*>(p, kOffRibbonBar); }
inline CMFCRibbonPanel*& PanelOf(void* p) { return At<CMFCRibbonPanel*>(p, kOffPanel); }
inline CMFCRibbonCategory*& CategoryOf(void* p) { return At<CMFCRibbonCategory*>(p, kOffCategory); }
inline CMFCRibbonPanel* PanelOf(const void* p) { return At<CMFCRibbonPanel*>(p, kOffPanel); }
inline CMFCRibbonCategory* CategoryOf(const void* p) { return At<CMFCRibbonCategory*>(p, kOffCategory); }
inline CMFCToolTipCtrl*& ToolTipOf(void* p) { return At<CMFCToolTipCtrl*>(p, kOffToolTip); }
inline CScrollBar* ScrollBarOf(void* p) { return reinterpret_cast<CScrollBar*>(static_cast<char*>(p) + kOffScrollBarVert); }
inline CMFCRibbonBaseElement*& DelayedCloseButtonOf(void* p) { return At<CMFCRibbonBaseElement*>(p, kOffDelayedCloseButton); }
inline CMFCRibbonBaseElement*& DelayedButtonOf(void* p) { return At<CMFCRibbonBaseElement*>(p, kOffDelayedButton); }
inline CMFCRibbonBaseElement*& PressedOf(void* p) { return At<CMFCRibbonBaseElement*>(p, kOffPressed); }
inline RECT& RectAutoCommandOf(void* p) { return At<RECT>(p, kOffRectAutoCommand); }
inline POINT& PtStartMenuOf(void* p) { return At<POINT>(p, kOffPtStartMenu); }
inline SIZE& SizePreferedOf(void* p) { return At<SIZE>(p, kOffSizePrefered); }

// CPoint / CSize passed BY VALUE are 8-byte aggregates in a register under the
// MS x64 ABI: x/cx in the low dword, y/cy in the high dword.
inline POINT UnpackPoint(long long v) {
    POINT pt;
    pt.x = static_cast<int>(static_cast<std::uint32_t>(v & 0xffffffffu));
    pt.y = static_cast<int>(static_cast<std::uint32_t>(static_cast<std::uint64_t>(v) >> 32));
    return pt;
}
inline long long PackPoint(POINT pt) {
    return static_cast<long long>((static_cast<std::uint64_t>(static_cast<std::uint32_t>(pt.y)) << 32) |
                                  static_cast<std::uint32_t>(pt.x));
}
inline CPoint ToCPoint(POINT pt) { return CPoint(pt.x, pt.y); }
} // namespace

// ---------------------------------------------------------------------------
// Cross-file thunks.  Each was grepped to its definition; parameter lists are
// derived from the mangled names.
//   core/runtime/CObject.cpp / CRuntimeClass.cpp : IsKindOf, CRuntimeClass::CreateObject
//   core/window/CWnd.cpp / Thunks.cpp / CtorDtorPlacement.cpp :
//       FromHandle, ShowWindow, DestroyWindow, GetDlgCtrlID, UpdateDialogControls,
//       SendChildNotifyLastMsg, Default, GetTopLevelFrame, ClientToScreen(RECT*),
//       ??0CWnd (placement)
//   core/gdi/CClientDC.cpp / CGdiObject.cpp / CDC.cpp :
//       ??0CClientDC / ??1CClientDC, CGdiObject::FromHandle, CDC::SelectObject(CFont*),
//       CDC::SetBkMode, CDC::GetClipBox
//   core/controls/RuntimeClasses.cpp     : ??1CScrollBar
//   detail/MfcExceptionsSupport.cpp      : AfxThrowInvalidArgException
//   detail/CMemDCSupport.cpp             : ??0CMemDC(CDC&,CWnd*) / ??1CMemDC (declared by the header)
//   core/runtime/Globals.cpp / AFX_GLOBAL_DATA.cpp : AfxGetApp, afxGlobalData, AFX_GLOBAL_DATA::Initialize
//   featurepack/propertygrid/CMFCPropertyGridCtrl.cpp / core/runtime/CCmdTarget.cpp : CCmdTarget::BeginWaitCursor / EndWaitCursor
//   featurepack/CMFC_misc_stubs.cpp      : AFXGetParentFrame, g_pTopLevelFrame
//   featurepack/menu/RuntimeClasses.cpp / ribbon/RuntimeClasses.cpp : GetThisClass getters
//   featurepack/menu/CMFCPopupMenu.cpp   : GetParentPopupMenu, ActivatePopupMenu, UpdateAllShadows,
//       FromHandlePermanent, m_pActivePopupMenu, CMFCRibbonBaseElement::ClosePopupMenu
//   featurepack/menu/CMFCPopupMenuBar.cpp: the CMFCPopupMenuBar base handlers
//   featurepack/menu/StaticData.cpp      : m_AnimationType
//   featurepack/toolbar/CMFCToolBar.cpp  : OnSize, PreTranslateMessage
//   featurepack/customize/CTooltipManager.cpp : CreateToolTip, DeleteToolTip
//   featurepack/ribbon/CMFCRibbonBar.cpp : CToolTipCtrl::AddTool / SetToolRect (defined there),
//       DeactivateKeyboardFocus, ShowKeyTips, ProcessKey, SetKeyboardNavigationLevel,
//       OnShowRibbonContextMenu
//   featurepack/ribbon/CMFCRibbonPanel.cpp : the panel exports named below
//   featurepack/ribbon/CMFCRibbonCategory.cpp : the category exports named below
//   featurepack/ribbon/CMFCRibbonBaseElement.cpp : CopyFrom, SetOriginal, SetParentMenu, FindByOriginal
//   featurepack/ribbon/CMFCRibbonCmdUI.cpp : ??0CMFCRibbonCmdUI
//   featurepack/visualmanager/CMFCVisualManager.cpp / Thunks.cpp : m_pVisManager,
//       OnFillRibbonQuickAccessToolBarPopup
// ---------------------------------------------------------------------------
extern "C" int MS_ABI impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(const CObject* pThis, const CRuntimeClass* pClass);
extern "C" CObject* MS_ABI impl__CreateObject_CRuntimeClass__QEAAPEAVCObject__XZ(CRuntimeClass* pThis);
extern "C" CWnd* MS_ABI impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(HWND hWnd);
extern "C" CWnd* MS_ABI impl__FromHandlePermanent_CWnd__SAPEAV1_PEAUHWND_____Z(HWND hWnd);
extern "C" int MS_ABI impl__ShowWindow_CWnd__QEAAHH_Z(CWnd* pThis, int nCmdShow);
extern "C" int MS_ABI impl__DestroyWindow_CWnd__UEAAHXZ(CWnd* pThis);
extern "C" int MS_ABI impl__GetDlgCtrlID_CWnd__QEBAHXZ(const CWnd* pThis);
extern "C" void MS_ABI impl__UpdateDialogControls_CWnd__QEAAXPEAVCCmdTarget__H_Z(CWnd* pThis, CCmdTarget* pTarget, int bDisableIfNoHndler);
extern "C" int MS_ABI impl__SendChildNotifyLastMsg_CWnd__QEAAHPEA_J_Z(CWnd* pThis, LONGLONG* pResult);
extern "C" __int64 MS_ABI impl__Default_CWnd__IEAA_JXZ(CWnd* pThis);
extern "C" CFrameWnd* MS_ABI impl__GetTopLevelFrame_CWnd__QEBAPEAVCFrameWnd__XZ(const CWnd* pThis);
extern "C" void MS_ABI impl__ClientToScreen_CWnd__QEBAXPEAUtagRECT___Z(const CWnd* pThis, RECT* pRect);
extern "C" void* MS_ABI impl___0CWnd__QEAA_XZ(void* pThis);
extern "C" void MS_ABI impl___1CScrollBar__UEAA_XZ(CScrollBar* pThis);
extern "C" CClientDC* MS_ABI impl___0CClientDC__QEAA_PEAVCWnd___Z(CClientDC* pThis, CWnd* pWnd);
extern "C" void MS_ABI impl___1CClientDC__UEAA_XZ(CClientDC* pThis);
extern "C" CGdiObject* MS_ABI impl__FromHandle_CGdiObject__SAPEAV1_PEAX_Z(HGDIOBJ hObject);
extern "C" CFont* MS_ABI impl__SelectObject_CDC__UEAAPEAVCFont__PEAV2__Z(CDC* pThis, CFont* pFont);
extern "C" int MS_ABI impl__SetBkMode_CDC__QEAAHH_Z(CDC* pThis, int nBkMode);
extern "C" int MS_ABI impl__GetClipBox_CDC__UEBAHPEAUtagRECT___Z(const CDC* pThis, RECT* lpRect);
extern "C" void MS_ABI impl__AfxThrowInvalidArgException__YAXXZ();
extern "C" CWinApp* MS_ABI impl__AfxGetApp__YAPEAVCWinApp__XZ();
extern "C" unsigned char impl__afxGlobalData__3UAFX_GLOBAL_DATA__A[720];      // 0x1803c1620 (mfc140u)
extern "C" void MS_ABI impl__Initialize_AFX_GLOBAL_DATA__QEAAXXZ(void* pThis);
extern "C" void MS_ABI impl__BeginWaitCursor_CCmdTarget__QEAAXXZ(CCmdTarget* pThis);
extern "C" void MS_ABI impl__EndWaitCursor_CCmdTarget__QEAAXXZ(CCmdTarget* pThis);
extern "C" CFrameWnd* MS_ABI impl__AFXGetParentFrame__YAPEAVCFrameWnd__PEBVCWnd___Z(const CWnd* pWnd);
extern "C" void* impl__g_pTopLevelFrame__3PEAVCFrameWnd__EA;                   // 0x1803be1b8 (mfc140u)
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCPopupMenu__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCRibbonPanelMenu__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCRibbonMiniToolBar__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCRibbonButton__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCRibbonPanel__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCRibbonMainPanel__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCRibbonRichEditCtrl__SAPEAUCRuntimeClass__XZ();
extern "C" void* MS_ABI impl__GetParentPopupMenu_CMFCPopupMenu__QEBAPEAV1_XZ(const void* pThis);
extern "C" int MS_ABI impl__ActivatePopupMenu_CMFCPopupMenu__SAHPEAVCFrameWnd__PEAV1__Z(CFrameWnd* pTopFrame, CMFCPopupMenu* pPopupMenu);
extern "C" void MS_ABI impl__UpdateAllShadows_CMFCPopupMenu__SAXPEAUtagRECT___Z(RECT* lprectScreen);
extern "C" void* impl__m_pActivePopupMenu_CMFCPopupMenu__1PEAV1_EA;             // 0x1803be288 (mfc140u)
extern "C" std::uint32_t impl__m_AnimationType_CMFCPopupMenu__1W4ANIMATION_TYPE_1_A; // 0x1803be290 (mfc140u)
extern "C" void MS_ABI impl__ClosePopupMenu_CMFCRibbonBaseElement__UEAAXXZ(CMFCRibbonBaseElement* pElem);
extern "C" int MS_ABI impl__OnCreate_CMFCPopupMenuBar__IEAAHPEAUtagCREATESTRUCTW___Z(CMFCPopupMenuBar* pThis, LPCREATESTRUCTW lpCreateStruct);
extern "C" void MS_ABI impl__OnDestroy_CMFCPopupMenuBar__IEAAXXZ(CMFCPopupMenuBar* pThis);
extern "C" void MS_ABI impl__OnMouseMove_CMFCPopupMenuBar__IEAAXIVCPoint___Z(CMFCPopupMenuBar* pThis, unsigned int nFlags, long long point);
extern "C" void MS_ABI impl__OnLButtonUp_CMFCPopupMenuBar__IEAAXIVCPoint___Z(CMFCPopupMenuBar* pThis, unsigned int nFlags, long long point);
extern "C" void MS_ABI impl__OnLButtonDown_CMFCPopupMenuBar__IEAAXIVCPoint___Z(CMFCPopupMenuBar* pThis, unsigned int nFlags, long long point);
extern "C" void MS_ABI impl__OnLButtonDblClk_CMFCPopupMenuBar__IEAAXIVCPoint___Z(CMFCPopupMenuBar* pThis, unsigned int nFlags, long long point);
extern "C" void* MS_ABI impl___0CMFCPopupMenuBar__QEAA_XZ(void* pThis);
extern "C" void MS_ABI impl___1CMFCPopupMenuBar__UEAA_XZ(void* pThis);
extern "C" void MS_ABI impl__OnSize_CMFCToolBar__IEAAXIHH_Z(CMFCToolBar* pThis, unsigned int nType, int cx, int cy);
extern "C" int MS_ABI impl__PreTranslateMessage_CMFCToolBar__MEAAHPEAUtagMSG___Z(CMFCToolBar* pThis, MSG* pMsg);
extern "C" int MS_ABI impl__CreateToolTip_CTooltipManager__SAHAEAPEAVCToolTipCtrl__PEAVCWnd__I_Z(CToolTipCtrl** ppToolTip, CWnd* pWndParent, unsigned int nType);
extern "C" void MS_ABI impl__DeleteToolTip_CTooltipManager__SAXAEAPEAVCToolTipCtrl___Z(CToolTipCtrl** ppToolTip);
extern "C" int MS_ABI impl__AddTool_CToolTipCtrl__QEAAHPEAVCWnd__PEB_WPEBUtagRECT___K_Z(
    CToolTipCtrl* pThis, CWnd* pWnd, const wchar_t* lpszText, const RECT* lpRectTool, unsigned __int64 nIDTool);
extern "C" void MS_ABI impl__SetToolRect_CToolTipCtrl__QEAAXPEAVCWnd___KPEBUtagRECT___Z(
    CToolTipCtrl* pThis, CWnd* pWnd, unsigned __int64 nIDTool, const RECT* lpRect);
extern "C" void MS_ABI impl__DeactivateKeyboardFocus_CMFCRibbonBar__QEAAXH_Z(CMFCRibbonBar* pThis, int bSetFocus);
extern "C" void MS_ABI impl__ShowKeyTips_CMFCRibbonBar__QEAAXH_Z(CMFCRibbonBar* pThis, int bRepos);
extern "C" int MS_ABI impl__ProcessKey_CMFCRibbonBar__IEAAHH_Z(CMFCRibbonBar* pThis, int nKey);
extern "C" void MS_ABI impl__SetKeyboardNavigationLevel_CMFCRibbonBar__QEAAXPEAVCObject__H_Z(CMFCRibbonBar* pThis, CObject* pLevel, int bSetFocus);
extern "C" int MS_ABI impl__OnShowRibbonContextMenu_CMFCRibbonBar__UEAAHPEAVCWnd__HHPEAVCMFCRibbonBaseElement___Z(
    CMFCRibbonBar* pThis, CWnd* pWnd, int x, int y, CMFCRibbonBaseElement* pHit);
extern "C" CMFCRibbonBaseElement* MS_ABI impl__GetDroppedDown_CMFCRibbonPanel__QEBAPEAVCMFCRibbonBaseElement__XZ(const CMFCRibbonPanel* pThis);
extern "C" CMFCRibbonBaseElement* MS_ABI impl__GetFocused_CMFCRibbonPanel__QEBAPEAVCMFCRibbonBaseElement__XZ(const CMFCRibbonPanel* pThis);
extern "C" CMFCRibbonBaseElement* MS_ABI impl__GetPressed_CMFCRibbonPanel__QEBAPEAVCMFCRibbonBaseElement__XZ(const CMFCRibbonPanel* pThis);
extern "C" CMFCRibbonBaseElement* MS_ABI impl__HitTest_CMFCRibbonPanel__UEAAPEAVCMFCRibbonBaseElement__VCPoint__H_Z(
    CMFCRibbonPanel* pThis, long long point, int bCheckPanelCaption);
extern "C" int MS_ABI impl__HitTestEx_CMFCRibbonPanel__UEBAHVCPoint___Z(const CMFCRibbonPanel* pThis, long long point);
extern "C" void MS_ABI impl__Highlight_CMFCRibbonPanel__MEAAXHVCPoint___Z(CMFCRibbonPanel* pThis, int bHighlight, long long point);
extern "C" CMFCRibbonBaseElement* MS_ABI impl__MouseButtonDown_CMFCRibbonPanel__MEAAPEAVCMFCRibbonBaseElement__VCPoint___Z(
    CMFCRibbonPanel* pThis, long long point);
extern "C" void MS_ABI impl__MouseButtonUp_CMFCRibbonPanel__MEAAXVCPoint___Z(CMFCRibbonPanel* pThis, long long point);
extern "C" int MS_ABI impl__OnKey_CMFCRibbonPanel__UEAAHI_Z(CMFCRibbonPanel* pThis, unsigned int nChar);
extern "C" void MS_ABI impl__OnUpdateCmdUI_CMFCRibbonPanel__MEAAXPEAVCMFCRibbonCmdUI__PEAVCFrameWnd__H_Z(
    CMFCRibbonPanel* pThis, CMFCRibbonCmdUI* pCmdUI, CFrameWnd* pTarget, int bDisableIfNoHndler);
extern "C" void MS_ABI impl__Reposition_CMFCRibbonPanel__MEAAXPEAVCDC__AEBVCRect___Z(CMFCRibbonPanel* pThis, CDC* pDC, const CRect& rect);
extern "C" void MS_ABI impl__OnAfterChangeRect_CMFCRibbonPanel__MEAAXPEAVCDC___Z(CMFCRibbonPanel* pThis, CDC* pDC);
extern "C" void MS_ABI impl__RecalcWidths_CMFCRibbonPanel__UEAAXPEAVCDC__H_Z(CMFCRibbonPanel* pThis, CDC* pDC, int nHeight);
extern "C" void MS_ABI impl__DoPaint_CMFCRibbonPanel__MEAAXPEAVCDC___Z(CMFCRibbonPanel* pThis, CDC* pDC);
extern "C" void MS_ABI impl__RemoveAll_CMFCRibbonPanel__QEAAXXZ(CMFCRibbonPanel* pThis);
extern "C" void MS_ABI impl__CopyFrom_CMFCRibbonPanel__MEAAXAEAV1__Z(CMFCRibbonPanel* pThis, CMFCRibbonPanel& src);
extern "C" void MS_ABI impl__Add_CMFCRibbonPanel__UEAAXPEAVCMFCRibbonBaseElement___Z(CMFCRibbonPanel* pThis, CMFCRibbonBaseElement* pElem);
extern "C" void MS_ABI impl__GetElements_CMFCRibbonPanel__QEAAXAEAV__CArray_PEAVCMFCRibbonBaseElement__PEAV1____Z(
    CMFCRibbonPanel* pThis, CArray<CMFCRibbonBaseElement*, CMFCRibbonBaseElement*>& arElements);
extern "C" CMFCRibbonBaseElement* MS_ABI impl__GetDroppedDown_CMFCRibbonCategory__QEAAPEAVCMFCRibbonBaseElement__XZ(CMFCRibbonCategory* pThis);
extern "C" CMFCRibbonBaseElement* MS_ABI impl__GetFocused_CMFCRibbonCategory__QEAAPEAVCMFCRibbonBaseElement__XZ(CMFCRibbonCategory* pThis);
extern "C" CMFCRibbonBaseElement* MS_ABI impl__HitTest_CMFCRibbonCategory__QEBAPEAVCMFCRibbonBaseElement__VCPoint__H_Z(
    const CMFCRibbonCategory* pThis, CPoint point, int bCheckPanelCaption);
extern "C" int MS_ABI impl__HitTestEx_CMFCRibbonCategory__QEBAHVCPoint___Z(const CMFCRibbonCategory* pThis, CPoint point);
extern "C" CMFCRibbonBaseElement* MS_ABI impl__OnLButtonDown_CMFCRibbonCategory__UEAAPEAVCMFCRibbonBaseElement__VCPoint___Z(
    CMFCRibbonCategory* pThis, CPoint point);
extern "C" void MS_ABI impl__OnLButtonUp_CMFCRibbonCategory__UEAAXVCPoint___Z(CMFCRibbonCategory* pThis, CPoint point);
extern "C" void MS_ABI impl__OnMouseMove_CMFCRibbonCategory__UEAAXVCPoint___Z(CMFCRibbonCategory* pThis, CPoint point);
extern "C" int MS_ABI impl__OnKey_CMFCRibbonCategory__UEAAHI_Z(CMFCRibbonCategory* pThis, unsigned int nChar);
extern "C" void MS_ABI impl__OnUpdateCmdUI_CMFCRibbonCategory__UEAAXPEAVCMFCRibbonCmdUI__PEAVCFrameWnd__H_Z(
    CMFCRibbonCategory* pThis, void* pCmdUI, CFrameWnd* pTarget, int bDisableIfNoHndler);
extern "C" void MS_ABI impl__RecalcLayout_CMFCRibbonCategory__UEAAXPEAVCDC___Z(CMFCRibbonCategory* pThis, CDC* pDC);
extern "C" void MS_ABI impl__OnDraw_CMFCRibbonCategory__UEAAXPEAVCDC___Z(CMFCRibbonCategory* pThis, CDC* pDC);
extern "C" void MS_ABI impl__CopyFrom_CMFCRibbonCategory__UEAAXAEAV1__Z(CMFCRibbonCategory* pThis, CMFCRibbonCategory& src);
extern "C" CMFCRibbonPanel* MS_ABI impl__GetPanel_CMFCRibbonCategory__QEAAPEAVCMFCRibbonPanel__H_Z(CMFCRibbonCategory* pThis, int nIndex);
extern "C" int MS_ABI impl__GetPanelCount_CMFCRibbonCategory__QEBAHXZ(const CMFCRibbonCategory* pThis);
extern "C" void MS_ABI impl__CopyFrom_CMFCRibbonBaseElement__UEAAXAEBV1__Z(CMFCRibbonBaseElement* pThis, const CMFCRibbonBaseElement& src);
extern "C" void MS_ABI impl__SetOriginal_CMFCRibbonBaseElement__UEAAXPEAV1__Z(CMFCRibbonBaseElement* pThis, CMFCRibbonBaseElement* pOriginal);
extern "C" void MS_ABI impl__SetParentMenu_CMFCRibbonBaseElement__UEAAXPEAVCMFCRibbonPanelMenuBar___Z(
    CMFCRibbonBaseElement* pThis, CMFCRibbonPanelMenuBar* pMenuBar);
extern "C" CMFCRibbonBaseElement* MS_ABI impl__FindByOriginal_CMFCRibbonBaseElement__UEAAPEAV1_PEAV1__Z(
    CMFCRibbonBaseElement* pThis, CMFCRibbonBaseElement* pOriginal);
extern "C" void MS_ABI impl__OnDrawMenuBorder_CMFCRibbonMainPanel__MEAAXPEAVCDC__PEAVCMFCRibbonPanelMenuBar___Z(
    CMFCRibbonPanel* pThis, CDC* pDC, CMFCRibbonPanelMenuBar* pMenuBar);
extern "C" int MS_ABI impl__OnClickPaletteSubItem_CMFCRibbonColorButton__MEAAHPEAVCMFCRibbonButton__PEAVCMFCRibbonPanelMenuBar___Z(
    CMFCRibbonColorButton*, CMFCRibbonButton*, CMFCRibbonPanelMenuBar*);
extern "C" int MS_ABI impl__OnClickPaletteSubItem_CMFCRibbonUndoButton__MEAAHPEAVCMFCRibbonButton__PEAVCMFCRibbonPanelMenuBar___Z(
    void*, CMFCRibbonButton*, CMFCRibbonPanelMenuBar*);
extern "C" void* MS_ABI impl__GetParentRibbonMenuBar_CMFCRibbonPanelMenu__QEBAPEAVCMFCRibbonPanelMenuBar__XZ(const void*);
extern "C" int MS_ABI impl__NotifyCommand_CMFCRibbonBaseElement__QEAAHH_Z(CMFCRibbonBaseElement* pThis, int bWithDelay);
extern "C" int MS_ABI impl__SetACCData_CMFCRibbonBaseElement__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z(
    CMFCRibbonBaseElement* pThis, CWnd* pParent, CAccessibilityData& data);
extern "C" CMFCRibbonBar* MS_ABI impl__GetTopLevelRibbonBar_CMFCRibbonBaseElement__QEBAPEAVCMFCRibbonBar__XZ(const CMFCRibbonBaseElement* pThis);
extern "C" void MS_ABI impl__GetMenuItems_CMFCRibbonGallery__IEAAXAEAV__CArray_PEAVCMFCRibbonBaseElement__PEAV1____Z(
    CMFCRibbonGallery* pThis, CArray<CMFCRibbonBaseElement*, CMFCRibbonBaseElement*>& arButtons);
extern "C" void* MS_ABI impl___0CMFCRibbonCmdUI__QEAA_XZ(void* pThis);
extern "C" void MS_ABI impl__OnFillRibbonQuickAccessToolBarPopup_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonPanelMenuBar__VCRect___Z(
    CMFCVisualManager* pThis, CDC* pDC, void* pMenuBar, CRect rect);

// Exports of this class reached by other bodies below (retail reaches most of
// them through vtable slots of this class; see each call site).
extern "C" void MS_ABI impl__CommonInit_CMFCRibbonPanelMenuBar__IEAAXXZ(void* pThis);
extern "C" void MS_ABI impl__AddButtons_CMFCRibbonPanelMenuBar__IEAAXPEAVCMFCRibbonBar__AEBV__CArray_PEAVCMFCRibbonBaseElement__PEAV1___H_Z(
    void* pThis, CMFCRibbonBar* pRibbonBar, const void* pArButtons, int bFloatyMode);
extern "C" CMFCRibbonBaseElement* MS_ABI impl__HitTest_CMFCRibbonPanelMenuBar__QEBAPEAVCMFCRibbonBaseElement__VCPoint___Z(const void* pThis, long long point);
extern "C" int MS_ABI impl__HitTestEx_CMFCRibbonPanelMenuBar__QEBAHVCPoint___Z(const void* pThis, long long point);
extern "C" CMFCRibbonBaseElement* MS_ABI impl__GetFocused_CMFCRibbonPanelMenuBar__QEBAPEAVCMFCRibbonBaseElement__XZ(const void* pThis);
extern "C" CMFCRibbonButton* MS_ABI impl__GetDroppedDown_CMFCRibbonPanelMenuBar__QEBAPEAVCMFCRibbonButton__XZ(const void* pThis);
extern "C" CMFCRibbonBar* MS_ABI impl__GetTopLevelRibbonBar_CMFCRibbonPanelMenuBar__QEBAPEAVCMFCRibbonBar__XZ(const void* pThis);
extern "C" void MS_ABI impl__OnMouseMove_CMFCRibbonPanelMenuBar__IEAAXIVCPoint___Z(void* pThis, unsigned int nFlags, long long point);
extern "C" void MS_ABI impl__OnContextMenu_CMFCRibbonPanelMenuBar__IEAAXPEAVCWnd__VCPoint___Z(void* pThis, CWnd* pWnd, long long point);
extern "C" void MS_ABI impl__CloseDelayedSubMenu_CMFCRibbonPanelMenuBar__UEAAXXZ(void* pThis);
extern "C" void MS_ABI impl__RestoreDelayedSubMenu_CMFCRibbonPanelMenuBar__UEAAXXZ(void* pThis);
extern "C" int MS_ABI impl__OnKey_CMFCRibbonPanelMenuBar__UEAAHI_Z(void* pThis, unsigned int nChar);
extern "C" int MS_ABI impl__OnSetAccData_CMFCRibbonPanelMenuBar__UEAAHJ_Z(void* pThis, long lVal);
extern "C" void MS_ABI impl__PopTooltip_CMFCRibbonPanelMenuBar__QEAAXXZ(void* pThis);

namespace {
// pObj->GetRuntimeClass() through vtable slot 0 (the first virtual of CObject
// in both the MSVC and the Itanium layout, as afx.h notes).  Written as a raw
// slot call so that the compiler cannot speculatively devirtualise it to the
// inline DECLARE_DYNAMIC body, which would pull the class descriptors in as
// undefined C++ symbols.
inline CRuntimeClass* RuntimeClassOf(const CObject* pObj) {
    using GetRtcFn = CRuntimeClass* (MS_ABI*)(const CObject*);
    void** vtbl = *reinterpret_cast<void** const*>(pObj);
    return reinterpret_cast<GetRtcFn>(vtbl[0])(pObj);
}
// `delete pObj` as retail's destructor performs it: vtable slot 1 -- the MSVC
// scalar deleting destructor, `(this, flags)` with bit 0 = free -- with flag 1.
// Every object stored in m_pPanel / m_pCategory by this file came out of
// CRuntimeClass::CreateObject, i.e. from a client DYNCREATE factory whose
// object carries the MSVC layout, for which this is exactly right.  (An object
// built by this DLL's own C++ classes would carry the Itanium layout, where
// slot 1 is the non-deleting destructor: it would be destroyed but its memory
// not freed.  Nothing in OpenMFC produces such an object for these members.)
// The exported ~CMFCRibbonPanel / ~CMFCRibbonCategory thunks are NOT used:
// they run the C++ virtual destructor, which on an MSVC-layout object would
// itself land in the deleting destructor and free the object once already.
inline void DeleteThroughVtable(CObject* pObj) {
    using DeletingDtorFn = void* (MS_ABI*)(void*, unsigned int);
    void** vtbl = *reinterpret_cast<void***>(pObj);
    reinterpret_cast<DeletingDtorFn>(vtbl[1])(pObj, 1u);
}
// RibbonMutex() through try_lock (noexcept) instead of lock(): the throwing
// path of std::mutex::lock is a C++ runtime symbol this file's audit forbids.
struct SideTableLock {
    SideTableLock() { while (!openmfc::ribbon_state::RibbonMutex().try_lock()) { ::Sleep(0); } }
    ~SideTableLock() { openmfc::ribbon_state::RibbonMutex().unlock(); }
    SideTableLock(const SideTableLock&) = delete;
    SideTableLock& operator=(const SideTableLock&) = delete;
};
inline bool IsKindOfRt(const CObject* p, CRuntimeClass* pRtc) {
    return p != nullptr && impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(p, pRtc) != 0;
}
// `CWnd::FromHandle(::GetParent(m_hWnd))`, as every retail body inlines it.
inline CWnd* ParentWndOf(const void* pThis) {
    return impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(::GetParent(HWndOf(pThis)));
}
// The parent kept only if it IsKindOf the given class, else NULL.
inline CWnd* ParentWndOfKind(const void* pThis, CRuntimeClass* pRtc) {
    CWnd* p = ParentWndOf(pThis);
    return IsKindOfRt(p, pRtc) ? p : nullptr;
}
inline CWnd* ParentRibbonPanelMenu(const void* pThis) {
    return ParentWndOfKind(pThis, impl__GetThisClass_CMFCRibbonPanelMenu__SAPEAUCRuntimeClass__XZ());
}
inline CWnd* ParentPopupMenu(const void* pThis) {
    return ParentWndOfKind(pThis, impl__GetThisClass_CMFCPopupMenu__SAPEAUCRuntimeClass__XZ());
}
inline bool IsRibbonButton(const CMFCRibbonBaseElement* p) {
    return IsKindOfRt(p, impl__GetThisClass_CMFCRibbonButton__SAPEAUCRuntimeClass__XZ());
}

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
inline int GlobalDataInt(int off) {
    int v = 0;
    std::memcpy(&v, impl__afxGlobalData__3UAFX_GLOBAL_DATA__A + off, sizeof v);
    return v;
}

// CMFCPopupMenu::GetAnimationType(FALSE), the unexported helper at RVA 0x2e600
// (mfc140u) that the CMFCDisableMenuAnimation guard in OnKey saves:
//     if (m_AnimationType != SYSTEM_DEFAULT_ANIMATION) return m_AnimationType;
//     <afxGlobalData init gate>
//     if (!afxGlobalData.bMenuAnimation) return NO_ANIMATION;         // +0x26c
//     return afxGlobalData.bMenuFadeEffect ? FADE : SLIDE;            // +0x270 -> 3 : 2
inline std::uint32_t ResolvedAnimationType() {
    const std::uint32_t raw = impl__m_AnimationType_CMFCPopupMenu__1W4ANIMATION_TYPE_1_A;
    if (raw != kSystemDefaultAnimation) return raw;
    EnsureGlobalDataInitialized();
    if (GlobalDataInt(kGlobalDataMenuAnimation) == 0) return 0;
    return GlobalDataInt(kGlobalDataMenuFadeEffect) != 0 ? kAnimationFade : kAnimationSlide;
}

// The ribbon_state side-table reverse lookups CMFCRibbonPanel.cpp uses for the
// panel->category (retail panel+0x158) and category->bar (retail category+0x760)
// links.  Both take RibbonMutex().
inline CMFCRibbonCategory* SideTableParentCategory(const CMFCRibbonPanel* pPanel) {
    if (pPanel == nullptr) return nullptr;
    SideTableLock lock;
    for (const auto& entry : openmfc::ribbon_state::RibbonCategoryStates()) {
        const auto& panels = entry.second.panels;
        if (std::find(panels.begin(), panels.end(), pPanel) != panels.end()) {
            return const_cast<CMFCRibbonCategory*>(entry.first);
        }
    }
    return nullptr;
}
inline CMFCRibbonBar* SideTableParentBar(const CMFCRibbonCategory* pCategory) {
    if (pCategory == nullptr) return nullptr;
    SideTableLock lock;
    for (const auto& entry : openmfc::ribbon_state::RibbonBarStates()) {
        const auto& categories = entry.second.categories;
        if (std::find(categories.begin(), categories.end(), pCategory) != categories.end()) {
            return const_cast<CMFCRibbonBar*>(entry.first);
        }
    }
    return nullptr;
}

// A CClientDC built through the exported placement ctor / dtor thunks (retail:
// ??0CClientDC@@QEAA@PEAVCWnd@@@Z at 0x2a3b20 / ??1CClientDC@@UEAA@XZ at
// 0x2a3be0, mfc140u).  Only m_hDC is ever read through it, so the missing vptr
// is harmless.
inline CFont* SelectRibbonFont(const void* pThis, CDC* pDC) {
    const CMFCRibbonBar* pBar = RibbonBarOf(pThis);
    HWND hWndBar = pBar != nullptr ? HWndOf(pBar) : nullptr;
    HGDIOBJ hFont = reinterpret_cast<HGDIOBJ>(::SendMessage(hWndBar, WM_GETFONT, 0, 0));
    if (!hFont) hFont = ::GetStockObject(DEFAULT_GUI_FONT);
    CGdiObject* pFont = impl__FromHandle_CGdiObject__SAPEAV1_PEAX_Z(hFont);
    return openmfc::detail::Virtual<12>(impl__SelectObject_CDC__UEAAPEAVCFont__PEAV2__Z)(pDC, static_cast<CFont*>(pFont));
}

inline CMFCVisualManager* VisualManager() {
    return CMFCVisualManager::GetInstance();
}

// IsRibbonPanelInRegularMode() (own vtable slot +0x8a8, RVA 0x11dba0 mfc140u):
//     if (m_bIsMenuMode != 0) return FALSE;
//     if (m_pPanel != NULL && m_pPanel->IsMainPanel()) return FALSE;   // panel slot +0x178
//     return TRUE;
// IsMainPanel is an unexported per-class constant (CMFCRibbonPanel's slot is the
// `xor eax,eax; ret` stub at 0x71e0; CMFCRibbonMainPanel's, vftable 0x3079a8
// +0x178, is the `mov eax,1; ret` stub at 0x3a60), so it is folded to
// IsKindOf(CMFCRibbonMainPanel).
inline bool IsRibbonPanelInRegularMode(const void* pThis) {
    if (At<int>(pThis, kOffIsMenuMode) != 0) return false;
    const CMFCRibbonPanel* pPanel = PanelOf(pThis);
    if (pPanel != nullptr &&
        IsKindOfRt(pPanel, impl__GetThisClass_CMFCRibbonMainPanel__SAPEAUCRuntimeClass__XZ())) {
        return false;
    }
    return true;
}

inline void ConstructPrologue(void* pThis) {
    impl___0CMFCPopupMenuBar__QEAA_XZ(pThis);
    static_assert(sizeof(CMFCPopupMenuBar) <= 0x1420);
    std::memset(static_cast<char*>(pThis) + sizeof(CMFCPopupMenuBar), 0, 0x1590 - sizeof(CMFCPopupMenuBar));
    new (ScrollBarOf(pThis)) CScrollBar();
}
} // namespace

// Symbol: ?CommonInit@CMFCRibbonPanelMenuBar@@IEAAXXZ
extern "C" void MS_ABI impl__CommonInit_CMFCRibbonPanelMenuBar__IEAAXXZ(void* pThis) {
    if (pThis == nullptr) return;
    OpenMfcAttachPanelMenu(PanelOf(pThis), static_cast<CMFCRibbonPanelMenuBar*>(pThis));
    CategoryOf(pThis) = nullptr;
    At<SIZE>(pThis, kOffSizeCategory) = SIZE{0, 0};
    DelayedCloseButtonOf(pThis) = nullptr;
    DelayedButtonOf(pThis) = nullptr;
    PressedOf(pThis) = nullptr;
    ::SetRectEmpty(&RectAutoCommandOf(pThis));
    At<int>(pThis, kOffSimpleMode) = 0;
    At<int>(pThis, kOffIsMenuMode) = 0;
    At<int>(pThis, kOffDisableSideBarInXP) = 1;
    At<int>(pThis, kOffCustomizeMenu) = 1;
    At<int>(pThis, kOffIsFloaty) = 0;
    PtStartMenuOf(pThis) = POINT{-1, -1};
    At<int>(pThis, kOffIsDefaultMenuLook) = 0;
    At<int>(pThis, kOffIsQATPopup) = 0;
    At<CMFCRibbonPanel*>(pThis, kOffPanelOrigin) = nullptr;
    RibbonBarOf(pThis) = nullptr;
    At<int>(pThis, kOffTracked) = 0;
    ToolTipOf(pThis) = nullptr;
    SizePreferedOf(pThis) = SIZE{0, 0};
    At<int>(pThis, kOffHasKeyTips) = 0;
    At<int>(pThis, kOffSetKeyTips) = 0;
    At<int>(pThis, kOffAutoCommandTimer) = 0;
}

// Symbol: ??0CMFCRibbonPanelMenuBar@@IEAA@XZ
extern "C" void* MS_ABI impl___0CMFCRibbonPanelMenuBar__IEAA_XZ(void* pThis) {
    const openmfc::detail::tables::InstallOnReturn installTable(pThis, openmfc::detail::tables::of::CMFCRibbonPanelMenuBar);
    if (!pThis) return nullptr;
    ConstructPrologue(pThis);
    PanelOf(pThis) = new CMFCRibbonPanel();
    impl__CommonInit_CMFCRibbonPanelMenuBar__IEAAXXZ(pThis);
    return pThis;
}

// Symbol: ??0CMFCRibbonPanelMenuBar@@QEAA@PEAVCMFCRibbonBar@@AEBV?$CArray@PEAVCMFCRibbonBaseElement@@PEAV1@@@H@Z
extern "C" void* MS_ABI impl___0CMFCRibbonPanelMenuBar__QEAA_PEAVCMFCRibbonBar__AEBV__CArray_PEAVCMFCRibbonBaseElement__PEAV1___H_Z(
    void* pThis, CMFCRibbonBar* pRibbonBar, const void* pArButtons, int bIsFloatyMode) {
    const openmfc::detail::tables::InstallOnReturn installTable(pThis, openmfc::detail::tables::of::CMFCRibbonPanelMenuBar);
    if (!pThis) return nullptr;
    ConstructPrologue(pThis);
    PanelOf(pThis) = new CMFCRibbonPanel();
    impl__CommonInit_CMFCRibbonPanelMenuBar__IEAAXXZ(pThis);
    impl__AddButtons_CMFCRibbonPanelMenuBar__IEAAXPEAVCMFCRibbonBar__AEBV__CArray_PEAVCMFCRibbonBaseElement__PEAV1___H_Z(
        pThis, pRibbonBar, pArButtons, bIsFloatyMode);
    return pThis;
}

// Symbol: ??0CMFCRibbonPanelMenuBar@@QEAA@PEAVCMFCRibbonGallery@@@Z
extern "C" void* MS_ABI impl___0CMFCRibbonPanelMenuBar__QEAA_PEAVCMFCRibbonGallery___Z(
    void* pThis, CMFCRibbonGallery* pPaletteButton) {
    const openmfc::detail::tables::InstallOnReturn installTable(pThis, openmfc::detail::tables::of::CMFCRibbonPanelMenuBar);
    if (!pThis) return nullptr;
    ConstructPrologue(pThis);
    PanelOf(pThis) = new CMFCRibbonPanel();
    impl__CommonInit_CMFCRibbonPanelMenuBar__IEAAXXZ(pThis);
    OpenMfcAttachPanelMenu(PanelOf(pThis), static_cast<CMFCRibbonPanelMenuBar*>(pThis), nullptr, pPaletteButton);
    if (pPaletteButton) {
        RibbonElementArray buttons;
        impl__GetMenuItems_CMFCRibbonGallery__IEAAXAEAV__CArray_PEAVCMFCRibbonBaseElement__PEAV1____Z(pPaletteButton, buttons);
        impl__AddButtons_CMFCRibbonPanelMenuBar__IEAAXPEAVCMFCRibbonBar__AEBV__CArray_PEAVCMFCRibbonBaseElement__PEAV1___H_Z(
            pThis, pPaletteButton->GetTopLevelRibbonBar(), &buttons, FALSE);
    }
    return pThis;
}

// Symbol: ??0CMFCRibbonPanelMenuBar@@QEAA@PEAVCMFCRibbonPanel@@@Z
extern "C" void* MS_ABI impl___0CMFCRibbonPanelMenuBar__QEAA_PEAVCMFCRibbonPanel___Z(
    void* pThis, CMFCRibbonPanel* pPanel) {
    const openmfc::detail::tables::InstallOnReturn installTable(pThis, openmfc::detail::tables::of::CMFCRibbonPanelMenuBar);
    if (!pThis) return nullptr;
    ConstructPrologue(pThis);
    CMFCRibbonPanel* clone;
    if (dynamic_cast<rb::MainPanel*>(pPanel)) {
        auto* main = new rb::MainPanel;
        impl__CopyFrom_CMFCRibbonMainPanel__MEAAXAEAVCMFCRibbonPanel___Z(main, *pPanel);
        clone = main;
    } else {
        clone = new CMFCRibbonPanel();
        if (pPanel) impl__CopyFrom_CMFCRibbonPanel__MEAAXAEAV1__Z(clone, *pPanel);
    }
    PanelOf(pThis) = clone;
    impl__CommonInit_CMFCRibbonPanelMenuBar__IEAAXXZ(pThis);
    At<CMFCRibbonPanel*>(pThis, kOffPanelOrigin) = pPanel;
    RibbonBarOf(pThis) = SideTableParentBar(SideTableParentCategory(pPanel));
    return pThis;
}

// Symbol: ??0CMFCRibbonPanelMenuBar@@QEAA@PEAVCMFCRibbonCategory@@VCSize@@@Z
extern "C" void* MS_ABI impl___0CMFCRibbonPanelMenuBar__QEAA_PEAVCMFCRibbonCategory__VCSize___Z(
    void* pThis, CMFCRibbonCategory* pCategory, long long size) {
    const openmfc::detail::tables::InstallOnReturn installTable(pThis, openmfc::detail::tables::of::CMFCRibbonPanelMenuBar);
    if (!pThis) return nullptr;
    ConstructPrologue(pThis);
    PanelOf(pThis) = nullptr;
    impl__CommonInit_CMFCRibbonPanelMenuBar__IEAAXXZ(pThis);
    if (pCategory) {
        auto* clone = new CMFCRibbonCategory();
        CategoryOf(pThis) = clone;
        impl__CopyFrom_CMFCRibbonCategory__UEAAXAEAV1__Z(clone, *pCategory);
        OpenMfcAttachCategoryMenu(clone, static_cast<CMFCRibbonPanelMenuBar*>(pThis),
                                  openmfc::ribbon_state::RibbonCategoryStates()[pCategory].tab.get());
        RibbonBarOf(pThis) = pCategory->GetParentRibbonBar();
    }
    const auto dimensions = UnpackPoint(size);
    At<SIZE>(pThis, kOffSizeCategory) = SIZE{dimensions.x, dimensions.y};
    return pThis;
}

// Symbol: ??1CMFCRibbonPanelMenuBar@@UEAA@XZ
extern "C" void MS_ABI impl___1CMFCRibbonPanelMenuBar__UEAA_XZ(void* pThis) {
    if (pThis == nullptr) return;
    CMFCRibbonBar* pBar = RibbonBarOf(pThis);

    CMFCRibbonPanel* pPanel = PanelOf(pThis);
    if (pPanel != nullptr) {
        if (pBar != nullptr && pBar->m_pKeyboardNavLevelCurrent == static_cast<void*>(pPanel)) {
            impl__DeactivateKeyboardFocus_CMFCRibbonBar__QEAAXH_Z(pBar, FALSE);
        }
        pPanel = PanelOf(pThis);
        if (pPanel != nullptr) {
            delete pPanel;
            PanelOf(pThis) = nullptr;
        }
    }

    CMFCRibbonCategory* pCategory = CategoryOf(pThis);
    if (pCategory != nullptr) {
        if (pBar != nullptr && pBar->m_pKeyboardNavLevelCurrent == static_cast<void*>(pCategory)) {
            impl__DeactivateKeyboardFocus_CMFCRibbonBar__QEAAXH_Z(pBar, FALSE);
        }
        pCategory = CategoryOf(pThis);
        if (pCategory != nullptr) {
            delete pCategory;
            CategoryOf(pThis) = nullptr;
        }
        pBar = RibbonBarOf(pThis);
        if (pBar != nullptr && pBar->m_pActiveCategory != nullptr &&
            (!pBar->m_bQuickAccessToolbarOnTop || !pBar->m_bReplaceFrameCaption)) {
            if (auto* tab = rb::Tab(pBar->m_pActiveCategory)) {
                auto& state = rs::State(tab);
                state.bIsDroppedDown = state.bIsHighlighted = FALSE;
                RECT rect = state.rect;
                auto qat = rs::Rect(rs::Element(pBar->m_QAToolbar));
                rect.bottom = (std::max)(rect.bottom, qat.bottom);
                if (pBar->m_hWnd) ::RedrawWindow(pBar->m_hWnd, &rect, nullptr, kRdwInvalidateEraseUpdate);
            }
        }
    }

    if (At<int>(pThis, kOffHasKeyTips) != 0) {
        void* pActive = impl__m_pActivePopupMenu_CMFCPopupMenu__1PEAV1_EA;
        if (pActive != nullptr) {
            HWND hWndActive = HWndOf(pActive);
            if (impl__FromHandlePermanent_CWnd__SAPEAV1_PEAUHWND_____Z(hWndActive) != nullptr &&
                ::IsWindowVisible(hWndActive)) {
                impl__UpdateAllShadows_CMFCPopupMenu__SAXPEAUtagRECT___Z(nullptr);
            }
        }
    }

    impl___1CScrollBar__UEAA_XZ(ScrollBarOf(pThis));
    impl___1CMFCPopupMenuBar__UEAA_XZ(pThis);
}

// Symbol: ?AddButtons@CMFCRibbonPanelMenuBar@@IEAAXPEAVCMFCRibbonBar@@AEBV?$CArray@PEAVCMFCRibbonBaseElement@@PEAV1@@@H@Z
extern "C" void MS_ABI impl__AddButtons_CMFCRibbonPanelMenuBar__IEAAXPEAVCMFCRibbonBar__AEBV__CArray_PEAVCMFCRibbonBaseElement__PEAV1___H_Z(
    void* pThis, CMFCRibbonBar* pRibbonBar, const void* pArButtons, int bFloatyMode) {
    if (!pThis) return;
    At<int>(pThis, kOffSimpleMode) = TRUE;
    At<int>(pThis, kOffIsFloaty) = bFloatyMode;
    RibbonBarOf(pThis) = pRibbonBar;
    auto* panel = PanelOf(pThis);
    if (!panel || !pArButtons) return;
    impl__RemoveAll_CMFCRibbonPanel__QEAAXXZ(panel);
    const auto& buttons = *static_cast<const RibbonElementArray*>(pArButtons);
    for (INT_PTR i = 0; i < buttons.GetSize(); ++i) {
        auto* source = buttons[i];
        if (!source) {
            panel->AddSeparator();
            continue;
        }
        auto item = rs::CloneElement(source);
        if (!item) continue;
        item->SetOriginal(source);
        item->SetParentRibbonBar(pRibbonBar);
        rs::CallSetParentMenu(item.get(), static_cast<CMFCRibbonPanelMenuBar*>(pThis));
        auto& flags = rs::State(item.get());
        flags.bFloatyMode = bFloatyMode;
        flags.bCompactMode = bFloatyMode;
        panel->Add(item.release());
    }
}

namespace {
struct RibbonMenuDC {
    CDC dc;
    HWND window;
    HGDIOBJ oldFont = nullptr;

    explicit RibbonMenuDC(void* menu) : window(HWndOf(menu)) {
        if (!::IsWindow(window)) window = nullptr;
        dc.m_hDC = ::GetDC(window);
        auto* bar = RibbonBarOf(menu);
        HWND owner = bar && bar->m_hWnd ? bar->m_hWnd : window;
        auto font = owner ? reinterpret_cast<HFONT>(::SendMessageW(owner, WM_GETFONT, 0, 0)) : nullptr;
        if (dc.m_hDC) oldFont = ::SelectObject(dc.m_hDC, font ? font : ::GetStockObject(DEFAULT_GUI_FONT));
    }
    ~RibbonMenuDC() {
        if (oldFont) ::SelectObject(dc.m_hDC, oldFont);
        if (dc.m_hDC) ::ReleaseDC(window, dc.m_hDC);
        dc.m_hDC = nullptr;
    }
};

CSize MeasureMenuPanel(void* menu, CDC* dc, int width) {
    auto* panel = PanelOf(menu);
    if (!panel) return CSize(0, 0);
    const auto palette = OpenMfcPanelPalette(panel);
    if (!palette && !At<int>(menu, kOffIsMenuMode)) {
        int height = openmfc::detail::Virtual<58>(impl__GetHeight_CMFCRibbonPanel__MEBAHPEAVCDC___Z)(panel, dc);
        if (auto* main = dynamic_cast<rb::MainPanel*>(panel)) {
            height = 0;
            for (int i = 0; i < main->GetCount(); ++i)
                height += rs::MeasureElement(main->GetElement(i), dc).cy;
            main->Layout(dc, CRect(0, 0, 0, height));
        } else {
            openmfc::detail::Virtual<52>(impl__RecalcWidths_CMFCRibbonPanel__UEAAXPEAVCDC__H_Z)(panel, dc, height);
        }
        return CSize(OpenMfcPanelPreferredWidth(panel), height);
    }
    const int columns = palette ? (std::max)(1, palette->iconsPerRow > 0 ?
        palette->iconsPerRow : palette->panelColumns) : 1;
    int x = 0, y = 0, maxWidth = 0, rowHeight = 0, index = 0;
    for (int i = 0; i < panel->GetCount(); ++i) {
        auto* item = panel->GetElement(i);
        const CSize size = item ? rs::MeasureElement(item, dc) : CSize(4, 4);
        const bool tile = palette && item && rs::IsKindOf(item, "CMFCRibbonGalleryIcon");
        if (index && (!tile || index >= columns || (width && x + size.cx > width))) {
            y += rowHeight;
            x = rowHeight = index = 0;
        }
        x += size.cx;
        maxWidth = (std::max)(maxWidth, x);
        rowHeight = (std::max)(rowHeight, size.cy);
        index += tile ? 1 : columns;
    }
    return CSize(maxWidth + (palette ? 0 : 6), y + rowHeight);
}

void LayoutMenuPanel(void* menu, CDC* dc, CRect rect) {
    auto* panel = PanelOf(menu);
    if (!panel) return;
    if (auto* main = dynamic_cast<rb::MainPanel*>(panel)) main->Layout(dc, rect);
    else if (auto* gallery = OpenMfcPanelPalette(panel)) {
        auto* scroll = ScrollBarOf(menu);
        HWND hwnd = HWndOf(menu);
        const int offset = OpenMfcPanelScrollOffset(panel);
        int height = MeasureMenuPanel(menu, dc, rect.Width()).cy;
        const bool needed = height > rect.Height();
        const int width = ::GetSystemMetrics(SM_CXVSCROLL);
        if (needed && hwnd && !scroll->m_hWnd)
            scroll->m_hWnd = ::CreateWindowExW(0, L"SCROLLBAR", nullptr, WS_CHILD | SBS_VERT,
                0, 0, width, rect.Height(), hwnd, nullptr, AfxGetInstanceHandle(), nullptr);
        if (needed && scroll->m_hWnd) {
            rect.right -= width;
            height = MeasureMenuPanel(menu, dc, rect.Width()).cy;
            ::SetWindowPos(scroll->m_hWnd, nullptr, rect.right, rect.top, width, rect.Height(),
                           SWP_NOZORDER | SWP_NOACTIVATE | SWP_SHOWWINDOW);
            SCROLLINFO info{sizeof info, SIF_PAGE | SIF_RANGE | SIF_POS};
            info.nMax = height - 1;
            info.nPage = static_cast<UINT>(rect.Height());
            info.nPos = offset;
            ::SetScrollInfo(scroll->m_hWnd, SB_CTL, &info, TRUE);
        } else if (scroll->m_hWnd) ::ShowWindow(scroll->m_hWnd, SW_HIDE);
        openmfc::detail::Virtual<61>(impl__Reposition_CMFCRibbonPanel__MEAAXPEAVCDC__AEBVCRect___Z)(panel, dc, rect);
        if (offset && needed)
            impl__ScrollPalette_CMFCRibbonPanel__IEAAXHH_Z(panel, (std::min)(offset, height - rect.Height()), FALSE);
    } else if (At<int>(menu, kOffIsMenuMode)) {
        openmfc::detail::Virtual<62>(impl__RepositionMenu_CMFCRibbonPanel__MEAAXPEAVCDC__AEBVCRect___Z)(panel, dc, rect);
    } else openmfc::detail::Virtual<61>(impl__Reposition_CMFCRibbonPanel__MEAAXPEAVCDC__AEBVCRect___Z)(panel, dc, rect);
}
} // namespace


// Symbol: ?AdjustLocations@CMFCRibbonPanelMenuBar@@UEAAXXZ
extern "C" void MS_ABI impl__AdjustLocations_CMFCRibbonPanelMenuBar__UEAAXXZ(void* pThis) {
    if (!pThis || At<int>(pThis, kOffInUpdateShadow)) return;
    RECT bounds{};
    if (!::GetClientRect(HWndOf(pThis), &bounds)) return;
    RibbonMenuDC dc(pThis);
    if (auto* category = CategoryOf(pThis)) {
        OpenMfcLayoutRibbonCategory(category, &dc.dc, CRect(bounds));
    } else if (auto* panel = PanelOf(pThis)) {
        LayoutMenuPanel(pThis, &dc.dc, CRect(bounds));
        auto* bar = impl__GetTopLevelRibbonBar_CMFCRibbonPanelMenuBar__QEBAPEAVCMFCRibbonBar__XZ(pThis);
        if (bar && bar->m_pKeyboardNavLevelCurrent == panel)
            impl__ShowKeyTips_CMFCRibbonBar__QEAAXH_Z(bar, TRUE);
    }
}

// Symbol: ?SetPreferedSize@CMFCRibbonPanelMenuBar@@IEAAXVCSize@@@Z
extern "C" void MS_ABI impl__SetPreferedSize_CMFCRibbonPanelMenuBar__IEAAXVCSize___Z(void* pThis, long long size) {
    if (!pThis) return;
    auto requested = UnpackPoint(size);
    int minimum = 0;
    if (OpenMfcPanelPalette(PanelOf(pThis))) {
        CSize cell;
        impl__GetPaltteMinSize_CMFCRibbonPanel__IEBA_AVCSize__XZ(PanelOf(pThis), &cell);
        minimum = (std::max)(0, cell.cx - ::GetSystemMetrics(SM_CXVSCROLL) - 2);
    }
    SizePreferedOf(pThis) = SIZE{(std::max)(static_cast<int>(requested.x), minimum), requested.y};
}

// Symbol: ?CalcSize@CMFCRibbonPanelMenuBar@@UEAA?AVCSize@@H@Z
extern "C" CSize* MS_ABI impl__CalcSize_CMFCRibbonPanelMenuBar__UEAA_AVCSize__H_Z(
    void* pThis, CSize* pRet, int bVertDock) {
    (void)bVertDock;
    if (!pRet) return nullptr;
    *pRet = CSize(0, 0);
    if (!pThis) return pRet;
    if (CategoryOf(pThis)) {
        const auto size = At<SIZE>(pThis, kOffSizeCategory);
        *pRet = CSize(size.cx, size.cy);
        return pRet;
    }
    RibbonMenuDC dc(pThis);
    const auto requested = SizePreferedOf(pThis);
    auto size = MeasureMenuPanel(pThis, &dc.dc, requested.cx);
    const bool scrollable = requested.cy > 0 && size.cy > requested.cy;
    if (auto* popup = ParentPopupMenu(pThis)) At<int>(popup, kOffPopupScrollable) = scrollable;
    if (scrollable && OpenMfcPanelPalette(PanelOf(pThis))) size.cx += ::GetSystemMetrics(SM_CXVSCROLL);
    size.cx = (std::max)(size.cx, static_cast<int>(requested.cx));
    if (requested.cy > 0) size.cy = requested.cy;
    LayoutMenuPanel(pThis, &dc.dc, CRect(0, 0, size.cx, size.cy));
    *pRet = size;
    return pRet;
}

// Symbol: ?DoPaint@CMFCRibbonPanelMenuBar@@UEAAXPEAVCDC@@@Z
extern "C" void MS_ABI impl__DoPaint_CMFCRibbonPanelMenuBar__UEAAXPEAVCDC___Z(void* pThis, CDC* pDC) {
    if (pThis == nullptr || pDC == nullptr) return;

    alignas(8) unsigned char memDCStorage[sizeof(S_Cmemdc)];
    impl___0CMemDC__QEAA_AEAVCDC__PEAVCWnd___Z(memDCStorage, pDC, AsWnd(pThis));
    S_Cmemdc* pMemDC = reinterpret_cast<S_Cmemdc*>(memDCStorage);
    CDC* pPaint = pMemDC->m_bMemDC ? reinterpret_cast<CDC*>(&pMemDC->m_dcMem) : static_cast<CDC*>(pMemDC->m_dc);

    RECT rectClip = {0, 0, 0, 0};
    openmfc::detail::Virtual<22>(impl__GetClipBox_CDC__UEBAHPEAUtagRECT___Z)(pDC, &rectClip);
    HRGN hRgnClip = nullptr;
    if (!::IsRectEmpty(&rectClip)) {
        hRgnClip = ::CreateRectRgnIndirect(&rectClip);
        ::SelectClipRgn(pPaint->m_hDC, hRgnClip);
    }

    CFont* pOldFont = SelectRibbonFont(pThis, pPaint);
    if (pOldFont == nullptr) {
        if (hRgnClip != nullptr) { ::SelectClipRgn(pPaint->m_hDC, nullptr); ::DeleteObject(hRgnClip); }
        impl___1CMemDC__UEAA_XZ(memDCStorage);
        impl__AfxThrowInvalidArgException__YAXXZ();
        return;
    }
    impl__SetBkMode_CDC__QEAAHH_Z(pPaint, TRANSPARENT);

    RECT rectClient = {0, 0, 0, 0};
    ::GetClientRect(HWndOf(pThis), &rectClient);
    RECT rect = rectClient;
    ::InflateRect(&rect, 3, 3);

    CMFCVisualManager* pVM = VisualManager();
    if (CMFCRibbonCategory* pCategory = CategoryOf(pThis)) {
        if (pVM != nullptr) pVM->OnDrawRibbonCategory(pPaint, pCategory, CRect(rect));
        openmfc::detail::Virtual<47>(impl__OnDraw_CMFCRibbonCategory__UEAAXPEAVCDC___Z)(pCategory, pPaint);
    } else {
        CMFCRibbonPanel* pPanel = PanelOf(pThis);   // retail dereferences it unconditionally
        CMFCRibbonCategory* pParentCategory = SideTableParentCategory(pPanel);
        if (pParentCategory != nullptr) {

            if (pVM != nullptr) pVM->OnDrawRibbonCategory(pPaint, pParentCategory, CRect(rect));
        } else if (At<int>(pThis, kOffIsQATPopup) != 0) {
            if (pVM != nullptr) {
                openmfc::detail::Virtual<171>(impl__OnFillRibbonQuickAccessToolBarPopup_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonPanelMenuBar__VCRect___Z)(
                    pVM, pPaint, pThis, CRect(rectClient));
            }
        } else {
            if (pVM != nullptr) {
                pVM->OnFillBarBackground(pPaint, static_cast<CBasePane*>(AsToolBar(pThis)), CRect(rectClient), CRect(rectClient), FALSE);
            }
        }
        if (pPanel != nullptr) openmfc::detail::Virtual<60>(impl__DoPaint_CMFCRibbonPanel__MEAAXPEAVCDC___Z)(pPanel, pPaint);
    }

    openmfc::detail::Virtual<12>(impl__SelectObject_CDC__UEAAPEAVCFont__PEAV2__Z)(pPaint, pOldFont);
    ::SelectClipRgn(pPaint->m_hDC, nullptr);
    if (hRgnClip != nullptr) ::DeleteObject(hRgnClip);
    impl___1CMemDC__UEAA_XZ(memDCStorage);
}

// Symbol: ?OnDrawMenuBorder@CMFCRibbonPanelMenuBar@@MEAAXPEAVCDC@@@Z
extern "C" void MS_ABI impl__OnDrawMenuBorder_CMFCRibbonPanelMenuBar__MEAAXPEAVCDC___Z(void* pThis, CDC* pDC) {
    if (!pThis) return;
    using DrawBorder = void (*)(void*, CDC*, void*);
    if (auto* category = CategoryOf(pThis)) {
        if (!rs::IsOwnObject(category))
            rs::VSlot<DrawBorder>(category, 0x1c0)(category, pDC, pThis);
        return;
    }
    auto* panel = PanelOf(pThis);
    if (!panel) return;
    if (!rs::IsOwnObject(panel)) {
        rs::VSlot<DrawBorder>(panel, 0x228)(panel, pDC, pThis);
    } else if (IsKindOfRt(panel, impl__GetThisClass_CMFCRibbonMainPanel__SAPEAUCRuntimeClass__XZ())) {
        openmfc::detail::Virtual<69>(impl__OnDrawMenuBorder_CMFCRibbonMainPanel__MEAAXPEAVCDC__PEAVCMFCRibbonPanelMenuBar___Z)(
            panel, pDC, static_cast<CMFCRibbonPanelMenuBar*>(pThis));
    }
    // The base panel and category hooks are empty in mfc140u.
}

// Symbol: ?GetTopLevelRibbonBar@CMFCRibbonPanelMenuBar@@QEBAPEAVCMFCRibbonBar@@XZ
extern "C" CMFCRibbonBar* MS_ABI impl__GetTopLevelRibbonBar_CMFCRibbonPanelMenuBar__QEBAPEAVCMFCRibbonBar__XZ(const void* pThis) {
    if (pThis == nullptr) return nullptr;
    if (CMFCRibbonBar* pBar = RibbonBarOf(pThis)) return pBar;
    return SideTableParentBar(SideTableParentCategory(At<CMFCRibbonPanel*>(pThis, kOffPanelOrigin)));
}

// HitTest(CPoint point) const: retail RVA 0x120df0 (mfc140u).  CPoint by value
// in RDX.  Transcribed:
//     if (m_pCategory != NULL) return m_pCategory->HitTest(point, TRUE);   // 0xee510
//     return m_pPanel->HitTest(point, FALSE);                              // panel slot +0x180, no NULL check
// A NULL m_pPanel yields NULL instead of a fault.
// Symbol: ?HitTest@CMFCRibbonPanelMenuBar@@QEBAPEAVCMFCRibbonBaseElement@@VCPoint@@@Z
extern "C" CMFCRibbonBaseElement* MS_ABI impl__HitTest_CMFCRibbonPanelMenuBar__QEBAPEAVCMFCRibbonBaseElement__VCPoint___Z(
    const void* pThis, long long point) {
    if (pThis == nullptr) return nullptr;
    if (CMFCRibbonCategory* pCategory = CategoryOf(pThis)) {
        return impl__HitTest_CMFCRibbonCategory__QEBAPEAVCMFCRibbonBaseElement__VCPoint__H_Z(pCategory, ToCPoint(UnpackPoint(point)), TRUE);
    }
    CMFCRibbonPanel* pPanel = PanelOf(pThis);
    if (pPanel == nullptr) return nullptr;
    return openmfc::detail::Virtual<48>(impl__HitTest_CMFCRibbonPanel__UEAAPEAVCMFCRibbonBaseElement__VCPoint__H_Z)(pPanel, point, FALSE);
}

// HitTestEx(CPoint point) const: retail RVA 0x120e30 (mfc140u), transcribed:
//     if (m_pCategory != NULL) return m_pCategory->HitTestEx(point);   // 0xee600
//     return m_pPanel->HitTestEx(point);                               // panel slot +0x188, no NULL check
// A NULL m_pPanel yields -1 (the miss value both callees return) instead of a fault.
// Symbol: ?HitTestEx@CMFCRibbonPanelMenuBar@@QEBAHVCPoint@@@Z
extern "C" int MS_ABI impl__HitTestEx_CMFCRibbonPanelMenuBar__QEBAHVCPoint___Z(const void* pThis, long long point) {
    if (pThis == nullptr) return -1;
    if (CMFCRibbonCategory* pCategory = CategoryOf(pThis)) {
        return impl__HitTestEx_CMFCRibbonCategory__QEBAHVCPoint___Z(pCategory, ToCPoint(UnpackPoint(point)));
    }
    CMFCRibbonPanel* pPanel = PanelOf(pThis);
    if (pPanel == nullptr) return -1;
    return openmfc::detail::Virtual<49>(impl__HitTestEx_CMFCRibbonPanel__UEBAHVCPoint___Z)(pPanel, point);
}

// GetFocused() const: retail RVA 0x120e60 (mfc140u), transcribed:
//     if (m_pCategory != NULL) return m_pCategory->GetFocused();   // tail call 0xeff30
//     return m_pPanel->GetFocused();                               // tail call 0x11cee0, no NULL check
// Symbol: ?GetFocused@CMFCRibbonPanelMenuBar@@QEBAPEAVCMFCRibbonBaseElement@@XZ
extern "C" CMFCRibbonBaseElement* MS_ABI impl__GetFocused_CMFCRibbonPanelMenuBar__QEBAPEAVCMFCRibbonBaseElement__XZ(const void* pThis) {
    if (pThis == nullptr) return nullptr;
    if (CMFCRibbonCategory* pCategory = CategoryOf(pThis)) {
        return impl__GetFocused_CMFCRibbonCategory__QEAAPEAVCMFCRibbonBaseElement__XZ(pCategory);
    }
    CMFCRibbonPanel* pPanel = PanelOf(pThis);
    if (pPanel == nullptr) return nullptr;
    return impl__GetFocused_CMFCRibbonPanel__QEBAPEAVCMFCRibbonBaseElement__XZ(pPanel);
}

// GetDroppedDown() const: retail RVA 0x120da0 (mfc140u), transcribed:
//     CMFCRibbonBaseElement* p = m_pCategory != NULL ? m_pCategory->GetDroppedDown()   // 0xef200
//                                                    : m_pPanel->GetDroppedDown();      // 0x11b960, no NULL check
//     if (p != NULL && !p->IsKindOf(RUNTIME_CLASS(CMFCRibbonButton))) p = NULL;         // 0x300a80
//     return (CMFCRibbonButton*)p;
// Symbol: ?GetDroppedDown@CMFCRibbonPanelMenuBar@@QEBAPEAVCMFCRibbonButton@@XZ
extern "C" CMFCRibbonButton* MS_ABI impl__GetDroppedDown_CMFCRibbonPanelMenuBar__QEBAPEAVCMFCRibbonButton__XZ(const void* pThis) {
    if (pThis == nullptr) return nullptr;
    CMFCRibbonBaseElement* p = nullptr;
    if (CMFCRibbonCategory* pCategory = CategoryOf(pThis)) {
        p = impl__GetDroppedDown_CMFCRibbonCategory__QEAAPEAVCMFCRibbonBaseElement__XZ(pCategory);
    } else if (CMFCRibbonPanel* pPanel = PanelOf(pThis)) {
        p = impl__GetDroppedDown_CMFCRibbonPanel__QEBAPEAVCMFCRibbonBaseElement__XZ(pPanel);
    }
    if (p != nullptr && !IsRibbonButton(p)) p = nullptr;
    return static_cast<CMFCRibbonButton*>(p);
}

// FindByOrigin(CMFCRibbonBaseElement* pOrigin) const: retail RVA 0x120220
// (mfc140u), transcribed:
//     if (m_pPanel == NULL) return NULL;
//     CArray<CMFCRibbonBaseElement*, CMFCRibbonBaseElement*> ar;
//     m_pPanel->GetElements(ar);                                    // 0x11b6d0
//     for (i = 0; i < ar.GetSize(); i++)                            // out-of-range -> AfxThrowInvalidArgException (unreachable)
//         if (CMFCRibbonBaseElement* p = ar[i]->FindByOriginal(pOrigin)) return p;   // element slot +0x360
//     return NULL;
// The element call goes to the exported base FindByOriginal statically.
// Symbol: ?FindByOrigin@CMFCRibbonPanelMenuBar@@QEBAPEAVCMFCRibbonBaseElement@@PEAV2@@Z
extern "C" CMFCRibbonBaseElement* MS_ABI impl__FindByOrigin_CMFCRibbonPanelMenuBar__QEBAPEAVCMFCRibbonBaseElement__PEAV2__Z(
    const void* pThis, CMFCRibbonBaseElement* pOrigin) {
    if (pThis == nullptr) return nullptr;
    CMFCRibbonPanel* pPanel = PanelOf(pThis);
    if (pPanel == nullptr) return nullptr;
    CArray<CMFCRibbonBaseElement*, CMFCRibbonBaseElement*> ar;
    impl__GetElements_CMFCRibbonPanel__QEAAXAEAV__CArray_PEAVCMFCRibbonBaseElement__PEAV1____Z(pPanel, ar);
    for (int i = 0; i < ar.GetSize(); i++) {
        if (ar[i] == nullptr) continue;
        if (CMFCRibbonBaseElement* p = openmfc::detail::Virtual<108>(impl__FindByOriginal_CMFCRibbonBaseElement__UEAAPEAV1_PEAV1__Z)(ar[i], pOrigin)) {
            return p;
        }
    }
    return nullptr;
}

// PopTooltip(): retail RVA 0x120190 (mfc140u; absent from mfc140u_rva_symbols.json,
// resolved through the mfc140u export directory as ordinal 11750), transcribed:
//     if (m_pToolTip != NULL && m_pToolTip->m_hWnd != NULL)
//         ::SendMessage(m_pToolTip->m_hWnd, TTM_POP, 0, 0);          // 0x41c
// Symbol: ?PopTooltip@CMFCRibbonPanelMenuBar@@QEAAXXZ
extern "C" void MS_ABI impl__PopTooltip_CMFCRibbonPanelMenuBar__QEAAXXZ(void* pThis) {
    if (pThis == nullptr) return;
    CMFCToolTipCtrl* pTip = ToolTipOf(pThis);
    if (pTip == nullptr) return;
    HWND hWndTip = HWndOf(pTip);
    if (hWndTip == nullptr) return;
    ::SendMessage(hWndTip, TTM_POP, 0, 0);
}

// Symbol: ?SetActive@CMFCRibbonPanelMenuBar@@QEAAXH@Z
extern "C" void MS_ABI impl__SetActive_CMFCRibbonPanelMenuBar__QEAAXH_Z(void* pThis, int bIsActive) {
    if (!pThis) return;
    auto* parent = ParentRibbonPanelMenu(pThis);
    // The base panel menu has an empty inline SetActive. Client subclasses
    // can supply their own implementation at this virtual slot.
    if (parent && !rs::IsOwnObject(parent))
        rs::VSlot<void (*)(void*, BOOL)>(parent, 0x438)(parent, bIsActive);
}

// Symbol: ?CloseDelayedSubMenu@CMFCRibbonPanelMenuBar@@UEAAXXZ
extern "C" void MS_ABI impl__CloseDelayedSubMenu_CMFCRibbonPanelMenuBar__UEAAXXZ(void* pThis) {
    if (!pThis) return;
    auto* button = DelayedCloseButtonOf(pThis);
    DelayedCloseButtonOf(pThis) = nullptr;
    if (HWndOf(pThis)) ::KillTimer(HWndOf(pThis), kTimerDelayedClose);
    if (button) rs::CallClosePopupMenu(button);
}

// Symbol: ?RestoreDelayedSubMenu@CMFCRibbonPanelMenuBar@@UEAAXXZ
extern "C" void MS_ABI impl__RestoreDelayedSubMenu_CMFCRibbonPanelMenuBar__UEAAXXZ(void* pThis) {
    if (!pThis) return;
    auto* button = DelayedCloseButtonOf(pThis);
    auto* panel = PanelOf(pThis);
    if (!button || !panel) return;
    DelayedCloseButtonOf(pThis) = nullptr;
    auto hwnd = HWndOf(pThis);
    if (hwnd) ::KillTimer(hwnd, kTimerDelayedClose);
    auto* previous = impl__GetHighlighted_CMFCRibbonPanel__QEBAPEAVCMFCRibbonBaseElement__XZ(panel);
    RECT bounds = rs::Rect(button);
    const POINT center{(bounds.left + bounds.right) / 2, (bounds.top + bounds.bottom) / 2};
    openmfc::detail::Virtual<71>(impl__Highlight_CMFCRibbonPanel__MEAAXHVCPoint___Z)(panel, TRUE, PackPoint(center));
    if (hwnd && previous != button) {
        ::InvalidateRect(hwnd, &bounds, FALSE);
        if (previous) {
            bounds = rs::Rect(previous);
            ::InvalidateRect(hwnd, &bounds, FALSE);
        }
        ::UpdateWindow(hwnd);
    }
}

// Symbol: ?OnClickButton@CMFCRibbonPanelMenuBar@@UEAAXPEAVCMFCRibbonButton@@VCPoint@@@Z
extern "C" void MS_ABI impl__OnClickButton_CMFCRibbonPanelMenuBar__UEAAXPEAVCMFCRibbonButton__VCPoint___Z(
    void* pThis, CMFCRibbonButton* pButton, long long point) {
    (void)point;   // never read by retail
    if (pThis == nullptr || pButton == nullptr) return;   // retail dereferences pButton unconditionally
    auto& flags = rs::State(pButton);
    flags.bIsPressed = flags.bIsHighlighted = FALSE;
    RECT rect = rs::Rect(pButton);
    if (HWndOf(pThis)) ::RedrawWindow(HWndOf(pThis), &rect, nullptr, kRdwInvalidateEraseUpdate);
    if (auto* gallery = OpenMfcPanelPalette(PanelOf(pThis))) {
        auto* menu = static_cast<CMFCRibbonPanelMenuBar*>(pThis);
        if (rs::IsKindOf(gallery, "CMFCRibbonColorButton") &&
            openmfc::detail::Virtual<168>(impl__OnClickPaletteSubItem_CMFCRibbonColorButton__MEAAHPEAVCMFCRibbonButton__PEAVCMFCRibbonPanelMenuBar___Z)(
                static_cast<CMFCRibbonColorButton*>(gallery), pButton, menu)) return;
        if (rs::IsKindOf(gallery, "CMFCRibbonUndoButton") &&
            openmfc::detail::Virtual<168>(impl__OnClickPaletteSubItem_CMFCRibbonUndoButton__MEAAHPEAVCMFCRibbonButton__PEAVCMFCRibbonPanelMenuBar___Z)(
                gallery, pButton, menu)) return;
    }
    const int bNotified = impl__NotifyCommand_CMFCRibbonBaseElement__QEAAHH_Z(
        reinterpret_cast<CMFCRibbonBaseElement*>(pButton), TRUE);
    if (At<int>(pThis, kOffIsFloaty) != 0) {
        if (ParentWndOfKind(pThis, impl__GetThisClass_CMFCRibbonMiniToolBar__SAPEAUCRuntimeClass__XZ()) != nullptr) {
            return;
        }
    }
    if (bNotified) {
        if (CWnd* pParent = ParentRibbonPanelMenu(pThis)) {
            void* pGrand = impl__GetParentPopupMenu_CMFCPopupMenu__QEBAPEAV1_XZ(pParent);
            if (IsKindOfRt(static_cast<CObject*>(static_cast<CWnd*>(pGrand)),
                           impl__GetThisClass_CMFCRibbonPanelMenu__SAPEAUCRuntimeClass__XZ())) {
                At<int>(pGrand, kOffPanelMenuForceClose) = 1;
            }
        }
    }
    if (auto* popup = ParentPopupMenu(pThis)) openmfc::detail::Virtual<26>(impl__DestroyWindow_CWnd__UEAAHXZ)(popup);
}

// Symbol: ?OnChangeHighlighted@CMFCRibbonPanelMenuBar@@UEAAXPEAVCMFCRibbonBaseElement@@@Z
extern "C" void MS_ABI impl__OnChangeHighlighted_CMFCRibbonPanelMenuBar__UEAAXPEAVCMFCRibbonBaseElement___Z(
    void* pThis, CMFCRibbonBaseElement* pHot) {
    if (!pThis || !PanelOf(pThis) || IsRibbonPanelInRegularMode(pThis)) return;
    auto* dropped = impl__GetDroppedDown_CMFCRibbonPanelMenuBar__QEBAPEAVCMFCRibbonButton__XZ(pThis);
    if (dropped && !pHot) return;
    const auto hwnd = HWndOf(pThis);
    if (dropped == pHot && dropped) {
        if (DelayedCloseButtonOf(pThis) == dropped) {
            DelayedCloseButtonOf(pThis) = nullptr;
            if (hwnd) ::KillTimer(hwnd, kTimerDelayedClose);
        }
        return;
    }
    const auto* message = impl__GetCurrentMessage_CWnd__KAPEBUtagMSG__XZ();
    const bool delayed = hwnd && !impl__m_bCustomizeMode_CMFCToolBar__1HA &&
                         (!message || message->message != WM_KEYDOWN);
    UINT delay = impl__m_uiPopupTimerDelay_CMFCPopupMenuBar__1IA;
    if (delay == UINT(-1)) delay = 500;
    if (dropped) {
        DelayedCloseButtonOf(pThis) = dropped;
        if (!delayed) openmfc::detail::Virtual<274>(impl__CloseDelayedSubMenu_CMFCRibbonPanelMenuBar__UEAAXXZ)(pThis);
        else {
            ::SetTimer(hwnd, kTimerDelayedClose, delay > 1 ? delay - 1 : 1, nullptr);
            const auto rect = rs::Rect(dropped);
            ::InvalidateRect(hwnd, &rect, FALSE);
        }
    }
    if (hwnd && DelayedButtonOf(pThis)) ::KillTimer(hwnd, kTimerDelayedOpen);
    DelayedButtonOf(pThis) = nullptr;
    if (pHot && rs::HasMenu(pHot) && !rs::State(pHot).bIsDisabled) {
        if (pHot == DelayedCloseButtonOf(pThis))
            openmfc::detail::Virtual<275>(impl__RestoreDelayedSubMenu_CMFCRibbonPanelMenuBar__UEAAXXZ)(pThis);
        else if (hwnd) {
            DelayedButtonOf(pThis) = pHot;
            ::SetTimer(hwnd, kTimerDelayedOpen, delay, nullptr);
        }
    }
    if (auto* parent = ParentRibbonPanelMenu(pThis)) {
        auto* item = At<CMFCRibbonBaseElement*>(parent, kOffPopupParentRibbonElement);
        auto* outer = impl__GetParentRibbonMenuBar_CMFCRibbonPanelMenu__QEBAPEAVCMFCRibbonPanelMenuBar__XZ(parent);
        if (outer && item && DelayedCloseButtonOf(outer) == item)
            openmfc::detail::Virtual<275>(impl__RestoreDelayedSubMenu_CMFCRibbonPanelMenuBar__UEAAXXZ)(outer);
        if (item && !rs::IsOwnObject(item))
            rs::VSlot<void (*)(void*, void*, void*)>(item, 0x408)(item, pThis, pHot);
    }
}

// OnUpdateCmdUI(CFrameWnd* pTarget, BOOL bDisableIfNoHndler): retail RVA 0x11fa70
// (mfc140u; vslot +0x498), transcribed:
//     CMFCRibbonCmdUI state;                    // vftable 0x300020; zeroed, m_pOther (+0x20) = this, m_pUpdated (+0x40) = NULL
//     if (m_pCategory != NULL) m_pCategory->OnUpdateCmdUI(&state, pTarget, bDisableIfNoHndler);   // category slot +0x1a0
//     else                     m_pPanel->OnUpdateCmdUI(&state, pTarget, bDisableIfNoHndler);      // panel slot +0x200 -- no NULL check
//     CWnd::UpdateDialogControls(pTarget, bDisableIfNoHndler);              // 0x291460
//     if (bDisableIfNoHndler && m_bSetKeyTips) {
//         if (m_pPanel != NULL) {
//             if (m_pPanel->GetDroppedDown() == NULL)                       // 0x11b960
//                 m_pRibbonBar->SetKeyboardNavigationLevel(m_pPanel, FALSE);   // 0xe1db0 -- no NULL check on the bar
//         } else if (m_pCategory != NULL) {
//             m_pRibbonBar->SetKeyboardNavigationLevel(m_pCategory, FALSE);
//         }
//         m_bSetKeyTips = FALSE;
//         CMFCPopupMenu::UpdateAllShadows(NULL);                             // 0xbacd0
//     }
// The CMFCRibbonCmdUI is built with its exported constructor and m_pOther is
// stored at the retail offset; a NULL m_pPanel with no category skips the
// update call instead of faulting, and a NULL m_pRibbonBar skips the
// SetKeyboardNavigationLevel call.
// Symbol: ?OnUpdateCmdUI@CMFCRibbonPanelMenuBar@@UEAAXPEAVCFrameWnd@@H@Z
extern "C" void MS_ABI impl__OnUpdateCmdUI_CMFCRibbonPanelMenuBar__UEAAXPEAVCFrameWnd__H_Z(
    void* pThis, CFrameWnd* pTarget, int bDisableIfNoHndler) {
    if (pThis == nullptr) return;
    alignas(8) unsigned char cmdUI[kRibbonCmdUISize];
    std::memset(cmdUI, 0, sizeof cmdUI);
    impl___0CMFCRibbonCmdUI__QEAA_XZ(cmdUI);
    At<void*>(cmdUI, kOffCmdUIOther) = pThis;

    CMFCRibbonCategory* pCategory = CategoryOf(pThis);
    CMFCRibbonPanel* pPanel = PanelOf(pThis);
    if (pCategory != nullptr) {
        openmfc::detail::Virtual<52>(impl__OnUpdateCmdUI_CMFCRibbonCategory__UEAAXPEAVCMFCRibbonCmdUI__PEAVCFrameWnd__H_Z)(pCategory, cmdUI, pTarget, bDisableIfNoHndler);
    } else if (pPanel != nullptr) {
        openmfc::detail::Virtual<64>(impl__OnUpdateCmdUI_CMFCRibbonPanel__MEAAXPEAVCMFCRibbonCmdUI__PEAVCFrameWnd__H_Z)(
            pPanel, reinterpret_cast<CMFCRibbonCmdUI*>(cmdUI), pTarget, bDisableIfNoHndler);
    }
    impl__UpdateDialogControls_CWnd__QEAAXPEAVCCmdTarget__H_Z(AsWnd(pThis), pTarget, bDisableIfNoHndler);

    if (bDisableIfNoHndler != 0 && At<int>(pThis, kOffSetKeyTips) != 0) {
        CMFCRibbonBar* pBar = RibbonBarOf(pThis);
        pPanel = PanelOf(pThis);
        if (pPanel != nullptr) {
            if (impl__GetDroppedDown_CMFCRibbonPanel__QEBAPEAVCMFCRibbonBaseElement__XZ(pPanel) == nullptr && pBar != nullptr) {
                impl__SetKeyboardNavigationLevel_CMFCRibbonBar__QEAAXPEAVCObject__H_Z(pBar, PanelOf(pThis), FALSE);
            }
        } else if (CMFCRibbonCategory* pCat = CategoryOf(pThis)) {
            if (pBar != nullptr) impl__SetKeyboardNavigationLevel_CMFCRibbonBar__QEAAXPEAVCObject__H_Z(pBar, pCat, FALSE);
        }
        At<int>(pThis, kOffSetKeyTips) = 0;
        impl__UpdateAllShadows_CMFCPopupMenu__SAXPEAUtagRECT___Z(nullptr);
    }
}

// OnKey(UINT nChar): retail RVA 0x1207e0 (mfc140u; vslot +0x810), transcribed:
//     if ((nChar == VK_F10 && ::GetKeyState(VK_SHIFT) < 0) || nChar == VK_APPS) {
//         OnContextMenu(this, CPoint(-1, -1));                        // 0x1209b0
//         return TRUE;
//     }
//     if (m_pRibbonBar->ProcessKey(nChar)) return TRUE;               // 0xe2f30 -- no NULL check
//     if (m_pPanel != NULL) {
//         CMFCDisableMenuAnimation guard;   // stack object, vftable 0x300048:
//             // ctor: m_animType = CMFCPopupMenu::GetAnimationType(FALSE);   // the helper at 0x2e600
//             //       CMFCPopupMenu::m_AnimationType = NO_ANIMATION (0);     // 0x3be290
//         m_pPanel->OnKey(nChar);                                     // panel slot +0x1c8; result discarded
//             // dtor: CMFCPopupMenu::m_AnimationType = m_animType;
//         return TRUE;
//     }
//     if (m_pCategory != NULL) { <same guard>; m_pCategory->OnKey(nChar); return TRUE; }   // category slot +0x1e0
//     return FALSE;
// NOTE the saved value is GetAnimationType(FALSE), NOT the raw static: the
// helper at 0x2e600 returns m_AnimationType unless it is
// SYSTEM_DEFAULT_ANIMATION (999), which it resolves through afxGlobalData
// (init gate, then +0x26c bMenuAnimation == 0 -> NO_ANIMATION (0), else
// +0x270 bMenuFadeEffect ? FADE (3) : SLIDE (2)).  So after a key handled by
// the panel/category, retail leaves the static holding the RESOLVED value
// when it held 999 before; ResolvedAnimationType() above reproduces that.
// A NULL m_pRibbonBar skips ProcessKey.
// Symbol: ?OnKey@CMFCRibbonPanelMenuBar@@UEAAHI@Z
extern "C" int MS_ABI impl__OnKey_CMFCRibbonPanelMenuBar__UEAAHI_Z(void* pThis, unsigned int nChar) {
    if (pThis == nullptr) return FALSE;
    if ((nChar == VK_F10 && ::GetKeyState(VK_SHIFT) < 0) || nChar == VK_APPS) {
        impl__OnContextMenu_CMFCRibbonPanelMenuBar__IEAAXPEAVCWnd__VCPoint___Z(pThis, AsWnd(pThis), PackPoint(POINT{-1, -1}));
        return TRUE;
    }
    if (CMFCRibbonBar* pBar = RibbonBarOf(pThis)) {
        if (impl__ProcessKey_CMFCRibbonBar__IEAAHH_Z(pBar, static_cast<int>(nChar)) != 0) return TRUE;
    }
    if (CMFCRibbonPanel* pPanel = PanelOf(pThis)) {
        const std::uint32_t savedAnimation = ResolvedAnimationType();   // GetAnimationType(FALSE)
        impl__m_AnimationType_CMFCPopupMenu__1W4ANIMATION_TYPE_1_A = 0;
        openmfc::detail::Virtual<57>(impl__OnKey_CMFCRibbonPanel__UEAAHI_Z)(pPanel, nChar);
        impl__m_AnimationType_CMFCPopupMenu__1W4ANIMATION_TYPE_1_A = savedAnimation;
        return TRUE;
    }
    if (CMFCRibbonCategory* pCategory = CategoryOf(pThis)) {
        const std::uint32_t savedAnimation = ResolvedAnimationType();   // GetAnimationType(FALSE)
        impl__m_AnimationType_CMFCPopupMenu__1W4ANIMATION_TYPE_1_A = 0;
        openmfc::detail::Virtual<60>(impl__OnKey_CMFCRibbonCategory__UEAAHI_Z)(pCategory, nChar);
        impl__m_AnimationType_CMFCPopupMenu__1W4ANIMATION_TYPE_1_A = savedAnimation;
        return TRUE;
    }
    return FALSE;
}

// Symbol: ?OnSetAccData@CMFCRibbonPanelMenuBar@@UEAAHJ@Z
extern "C" int MS_ABI impl__OnSetAccData_CMFCRibbonPanelMenuBar__UEAAHJ_Z(void* pThis, long lVal) {
    if (!pThis) return FALSE;
    POINT pt{static_cast<short>(LOWORD(lVal)), static_cast<short>(HIWORD(lVal))};
    ::ScreenToClient(HWndOf(pThis), &pt);
    auto* hit = impl__HitTest_CMFCRibbonPanelMenuBar__QEBAPEAVCMFCRibbonBaseElement__VCPoint___Z(pThis, PackPoint(pt));
    if (!hit) return FALSE;
    auto& data = At<CAccessibilityData>(pThis, kOffAccData);
    return openmfc::detail::Virtual<45>(impl__SetACCData_CMFCRibbonBaseElement__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z)(hit, AsWnd(pThis), data);
}

// Symbol: ?PreTranslateMessage@CMFCRibbonPanelMenuBar@@MEAAHPEAUtagMSG@@@Z
extern "C" int MS_ABI impl__PreTranslateMessage_CMFCRibbonPanelMenuBar__MEAAHPEAUtagMSG___Z(void* pThis, MSG* pMsg) {
    if (!pThis || !pMsg) return FALSE;
    if (pMsg->message == WM_KEYDOWN && pMsg->wParam == VK_TAB &&
        openmfc::detail::Virtual<258>(impl__OnKey_CMFCRibbonPanelMenuBar__UEAAHI_Z)(pThis, VK_TAB)) return TRUE;
    if (pMsg->message == WM_LBUTTONDOWN) {
        auto* focus = impl__FromHandlePermanent_CWnd__SAPEAV1_PEAUHWND_____Z(::GetFocus());
        if (focus && focus->m_hWnd != pMsg->hwnd &&
            IsKindOfRt(focus, impl__GetThisClass_CMFCRibbonRichEditCtrl__SAPEAUCRuntimeClass__XZ())) {
            // Moving focus invokes the ribbon editor's commit-on-blur path.
            ::SetFocus(HWndOf(pThis));
        }
    }
    return impl__PreTranslateMessage_CMFCToolBar__MEAAHPEAUtagMSG___Z(AsToolBar(pThis), pMsg);
}

// Symbol: ?OnCreate@CMFCRibbonPanelMenuBar@@IEAAHPEAUtagCREATESTRUCTW@@@Z
extern "C" int MS_ABI impl__OnCreate_CMFCRibbonPanelMenuBar__IEAAHPEAUtagCREATESTRUCTW___Z(void* pThis, LPCREATESTRUCTW lpcs) {
    if (pThis == nullptr) return -1;
    if (impl__OnCreate_CMFCPopupMenuBar__IEAAHPEAUtagCREATESTRUCTW___Z(AsPopupMenuBar(pThis), lpcs) == -1) return -1;

    if (At<int>(pThis, kOffIsFloaty) == 0 || At<int>(pThis, kOffIsQATPopup) != 0) {
        CToolTipCtrl** ppTip = reinterpret_cast<CToolTipCtrl**>(&ToolTipOf(pThis));
        impl__CreateToolTip_CTooltipManager__SAHAEAPEAVCToolTipCtrl__PEAVCWnd__I_Z(ppTip, AsWnd(pThis), kAfxTooltipTypeRibbon);
        CToolTipCtrl* pTip = *ppTip;
        if (pTip != nullptr && HWndOf(pTip) != nullptr) {
            RECT rectClient = {0, 0, 0, 0};
            ::GetClientRect(HWndOf(pThis), &rectClient);
            ::SendMessage(HWndOf(pTip), TTM_SETMAXTIPWIDTH, 0, kTooltipMaxWidth);
            impl__AddTool_CToolTipCtrl__QEAAHPEAVCWnd__PEB_WPEBUtagRECT___K_Z(
                pTip, AsWnd(pThis), LPSTR_TEXTCALLBACKW, &rectClient,
                static_cast<unsigned __int64>(static_cast<long long>(impl__GetDlgCtrlID_CWnd__QEBAHXZ(AsWnd(pThis)))));
        }
    }

    CMFCRibbonBar* pBar = RibbonBarOf(pThis);
    if (pBar != nullptr && pBar->m_nKeyboardNavLevel >= 0) {
        At<int>(pThis, kOffSetKeyTips) = 1;
        At<int>(pThis, kOffHasKeyTips) = 1;
    }
    ::GetCursorPos(&PtStartMenuOf(pThis));
    return 0;
}

// OnDestroy(): retail RVA 0x11fd30 (mfc140u; message map WM_DESTROY), transcribed:
//     if (m_pToolTip != NULL) CTooltipManager::DeleteToolTip(m_pToolTip);   // 0x1824a0
//     CMFCPopupMenuBar::OnDestroy();                                        // tail jump 0xbdd80
// Symbol: ?OnDestroy@CMFCRibbonPanelMenuBar@@IEAAXXZ
extern "C" void MS_ABI impl__OnDestroy_CMFCRibbonPanelMenuBar__IEAAXXZ(void* pThis) {
    if (pThis == nullptr) return;
    CToolTipCtrl** ppTip = reinterpret_cast<CToolTipCtrl**>(&ToolTipOf(pThis));
    if (*ppTip != nullptr) {
        impl__DeleteToolTip_CTooltipManager__SAXAEAPEAVCToolTipCtrl___Z(ppTip);
    }
    impl__OnDestroy_CMFCPopupMenuBar__IEAAXXZ(AsPopupMenuBar(pThis));
}

// OnSize(UINT nType, int cx, int cy): retail RVA 0x11fd60 (mfc140u; message map
// WM_SIZE), transcribed:
//     CMFCToolBar::OnSize(nType, cx, cy);                                   // 0x155860 -- CMFCToolBar's, not CMFCPopupMenuBar's
//     if (m_pToolTip != NULL && m_pToolTip->m_hWnd != NULL)
//         m_pToolTip->SetToolRect(this, GetDlgCtrlID(), CRect(0, 0, cx, cy));   // 0x275480, 0x2a99a0
// Symbol: ?OnSize@CMFCRibbonPanelMenuBar@@IEAAXIHH@Z
extern "C" void MS_ABI impl__OnSize_CMFCRibbonPanelMenuBar__IEAAXIHH_Z(void* pThis, unsigned int nType, int cx, int cy) {
    if (pThis == nullptr) return;
    impl__OnSize_CMFCToolBar__IEAAXIHH_Z(AsToolBar(pThis), nType, cx, cy);
    CToolTipCtrl* pTip = reinterpret_cast<CToolTipCtrl*>(ToolTipOf(pThis));
    if (pTip != nullptr && HWndOf(pTip) != nullptr) {
        const RECT rect = {0, 0, cx, cy};
        impl__SetToolRect_CToolTipCtrl__QEAAXPEAVCWnd___KPEBUtagRECT___Z(
            pTip, AsWnd(pThis),
            static_cast<unsigned __int64>(static_cast<long long>(impl__GetDlgCtrlID_CWnd__QEBAHXZ(AsWnd(pThis)))), &rect);
    }
}

// OnUpdateToolTips(WPARAM wp, LPARAM lp): retail RVA 0x1200d0 (mfc140u; message
// map entry for the registered AFX_WM_UPDATETOOLTIPS message), transcribed:
//     if ((wp & AFX_TOOLTIP_TYPE_RIBBON) && (!m_bIsFloaty || m_bIsQATPopup)) {
//         CTooltipManager::CreateToolTip(m_pToolTip, this, AFX_TOOLTIP_TYPE_RIBBON);   // 0x1822c0
//         CRect rectClient; ::GetClientRect(m_hWnd, &rectClient);
//         ::SendMessage(m_pToolTip->m_hWnd, TTM_SETMAXTIPWIDTH, 0, 640);      // no NULL check on m_pToolTip
//         m_pToolTip->AddTool(this, LPSTR_TEXTCALLBACK, &rectClient, GetDlgCtrlID());
//     }
//     return 0;                                    // the single terminal at 0x120174
// A NULL tooltip after CreateToolTip is tolerated (retail would fault); lp is
// never read.
// Symbol: ?OnUpdateToolTips@CMFCRibbonPanelMenuBar@@IEAA_J_K_J@Z
extern "C" __int64 MS_ABI impl__OnUpdateToolTips_CMFCRibbonPanelMenuBar__IEAA_J_K_J_Z(void* pThis, unsigned __int64 wp, __int64 lp) {
    (void)lp;
    if (pThis == nullptr) return 0;
    if ((wp & kAfxWmUpdateToolTipsMask) != 0 &&
        (At<int>(pThis, kOffIsFloaty) == 0 || At<int>(pThis, kOffIsQATPopup) != 0)) {
        CToolTipCtrl** ppTip = reinterpret_cast<CToolTipCtrl**>(&ToolTipOf(pThis));
        impl__CreateToolTip_CTooltipManager__SAHAEAPEAVCToolTipCtrl__PEAVCWnd__I_Z(ppTip, AsWnd(pThis), kAfxTooltipTypeRibbon);
        RECT rectClient = {0, 0, 0, 0};
        ::GetClientRect(HWndOf(pThis), &rectClient);
        CToolTipCtrl* pTip = *ppTip;
        if (pTip != nullptr) {
            ::SendMessage(HWndOf(pTip), TTM_SETMAXTIPWIDTH, 0, kTooltipMaxWidth);
            impl__AddTool_CToolTipCtrl__QEAAHPEAVCWnd__PEB_WPEBUtagRECT___K_Z(
                pTip, AsWnd(pThis), LPSTR_TEXTCALLBACKW, &rectClient,
                static_cast<unsigned __int64>(static_cast<long long>(impl__GetDlgCtrlID_CWnd__QEBAHXZ(AsWnd(pThis)))));
        }
    }
    return 0;
}

// Symbol: ?OnNeedTipText@CMFCRibbonPanelMenuBar@@IEAAHIPEAUtagNMHDR@@PEA_J@Z
extern "C" int MS_ABI impl__OnNeedTipText_CMFCRibbonPanelMenuBar__IEAAHIPEAUtagNMHDR__PEA_J_Z(
    void* pThis, unsigned int id, NMHDR* pNMH, __int64* pResult) {
    (void)id;
    if (pThis == nullptr || pNMH == nullptr) return FALSE;
    CMFCToolTipCtrl* pTip = ToolTipOf(pThis);
    if (pTip == nullptr) return FALSE;
    HWND hWndTip = HWndOf(pTip);
    if (hWndTip == nullptr || pNMH->hwndFrom != hWndTip) return FALSE;
    void* pActive = impl__m_pActivePopupMenu_CMFCPopupMenu__1PEAV1_EA;
    if (pActive != nullptr && static_cast<void*>(ParentWndOf(pThis)) != pActive) return FALSE;

    CMFCRibbonBar* pBar = impl__GetTopLevelRibbonBar_CMFCRibbonPanelMenuBar__QEBAPEAVCMFCRibbonBar__XZ(pThis);
    if (pBar != nullptr && !pBar->m_bToolTip) return TRUE;

    POINT pt = {0, 0};
    ::GetCursorPos(&pt);
    ::ScreenToClient(HWndOf(pThis), &pt);
    CMFCRibbonBaseElement* pHit = impl__HitTest_CMFCRibbonPanelMenuBar__QEBAPEAVCMFCRibbonBaseElement__VCPoint___Z(pThis, PackPoint(pt));
    if (pHit == nullptr) return FALSE;
    if (rs::HasMenu(pHit) && dynamic_cast<rb::MainPanel*>(PanelOf(pThis))) return TRUE;
    if (At<int>(pThis, kOffHasKeyTips))
        ::SetWindowPos(hWndTip, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_NOOWNERZORDER);
    return rs::ToolTipText(pHit, pBar, pTip, HWndOf(pThis), pNMH, pResult, IsRibbonPanelInRegularMode(pThis));
}

// Symbol: ?OnMouseMove@CMFCRibbonPanelMenuBar@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnMouseMove_CMFCRibbonPanelMenuBar__IEAAXIVCPoint___Z(void* pThis, unsigned int nFlags, long long point) {
    if (pThis == nullptr) return;
    impl__OnMouseMove_CMFCPopupMenuBar__IEAAXIVCPoint___Z(AsPopupMenuBar(pThis), nFlags, point);
    const POINT pt = UnpackPoint(point);

    CMFCRibbonPanel* pPanel = PanelOf(pThis);
    if (pPanel != nullptr) {
        EnsureGlobalDataInitialized();
        if (GlobalDataInt(kGlobalDataEnableAccessibility) != 0) {
            const int nHit = openmfc::detail::Virtual<49>(impl__HitTestEx_CMFCRibbonPanel__UEBAHVCPoint___Z)(pPanel, point);
            if (nHit != -1 && nHit != At<int>(pThis, kOffAccHotItem)) {
                At<int>(pThis, kOffAccHotItem) = nHit;
                ::SetTimer(HWndOf(pThis), kTimerAccHot, 500, nullptr);
            }
        }
    }
    pPanel = PanelOf(pThis);
    if (pPanel && IsRibbonPanelInRegularMode(pThis)) {
        if (impl__GetDroppedDown_CMFCRibbonPanel__QEBAPEAVCMFCRibbonBaseElement__XZ(pPanel) != nullptr) return;
    }
    if (CMFCRibbonCategory* pCategory = CategoryOf(pThis)) {
        if (impl__GetDroppedDown_CMFCRibbonCategory__QEAAPEAVCMFCRibbonBaseElement__XZ(pCategory) != nullptr) return;
    }
    POINT& ptStart = PtStartMenuOf(pThis);
    if (ptStart.x != -1 || ptStart.y != -1) {
        POINT ptCursor = {0, 0};
        ::GetCursorPos(&ptCursor);
        if (std::labs(ptCursor.x - ptStart.x) < 10 && std::labs(ptCursor.y - ptStart.y) < 10) return;
        ptStart.x = -1;
        ptStart.y = -1;
    }
    if (pt.x == -1 && pt.y == -1) {
        At<int>(pThis, kOffTracked) = 0;
    } else if (At<int>(pThis, kOffTracked) == 0) {
        TRACKMOUSEEVENT tme;
        tme.cbSize = sizeof tme;
        tme.dwFlags = TME_LEAVE;
        tme.hwndTrack = HWndOf(pThis);
        tme.dwHoverTime = 0;
        At<int>(pThis, kOffTracked) = 1;
        ::TrackMouseEvent(&tme);
        if (CategoryOf(pThis) == nullptr) {
            if (CMFCRibbonPanel* p = PanelOf(pThis)) {
                CMFCRibbonBaseElement* pPressed = impl__GetPressed_CMFCRibbonPanel__QEBAPEAVCMFCRibbonBaseElement__XZ(p);
                if (pPressed != nullptr && (nFlags & MK_LBUTTON) == 0) {
                    rs::State(pPressed).bIsPressed = FALSE;
                }
            }
        }
    }
    if (CMFCRibbonCategory* pCategory = CategoryOf(pThis)) {
        openmfc::detail::Virtual<51>(impl__OnMouseMove_CMFCRibbonCategory__UEAAXVCPoint___Z)(pCategory, ToCPoint(pt));
    } else if (CMFCRibbonPanel* p = PanelOf(pThis)) {
        auto* previous = impl__GetHighlighted_CMFCRibbonPanel__QEBAPEAVCMFCRibbonBaseElement__XZ(p);
        openmfc::detail::Virtual<71>(impl__Highlight_CMFCRibbonPanel__MEAAXHVCPoint___Z)(p, TRUE, point);
        if (previous != impl__GetHighlighted_CMFCRibbonPanel__QEBAPEAVCMFCRibbonBaseElement__XZ(p))
            ::RedrawWindow(HWndOf(pThis), nullptr, nullptr, kRdwInvalidateEraseUpdateAll);
    }
}

// OnMouseLeave(): retail RVA 0x11f1e0 (mfc140u; message map WM_MOUSELEAVE), transcribed:
//     CPoint pt; ::GetCursorPos(&pt); ::ScreenToClient(m_hWnd, &pt);
//     CRect rectClient; ::GetClientRect(m_hWnd, &rectClient);
//     if (!rectClient.PtInRect(pt)) {
//         OnMouseMove(0, CPoint(-1, -1));                                    // 0x11efb0
//         m_bTracked = FALSE;
//         if (m_pPanel != NULL) m_pPanel->Highlight(FALSE, CPoint(-1, -1));  // panel slot +0x238
//         ::RedrawWindow(m_hWnd, NULL, NULL, RDW_INVALIDATE|RDW_ERASE|RDW_UPDATENOW|RDW_ALLCHILDREN);
//     }
//     m_bTracked = FALSE;
// Symbol: ?OnMouseLeave@CMFCRibbonPanelMenuBar@@IEAAXXZ
extern "C" void MS_ABI impl__OnMouseLeave_CMFCRibbonPanelMenuBar__IEAAXXZ(void* pThis) {
    if (pThis == nullptr) return;
    POINT pt = {0, 0};
    ::GetCursorPos(&pt);
    ::ScreenToClient(HWndOf(pThis), &pt);
    RECT rectClient = {0, 0, 0, 0};
    ::GetClientRect(HWndOf(pThis), &rectClient);
    if (!::PtInRect(&rectClient, pt)) {
        impl__OnMouseMove_CMFCRibbonPanelMenuBar__IEAAXIVCPoint___Z(pThis, 0, PackPoint(POINT{-1, -1}));
        At<int>(pThis, kOffTracked) = 0;
        if (CMFCRibbonPanel* pPanel = PanelOf(pThis)) {
            openmfc::detail::Virtual<71>(impl__Highlight_CMFCRibbonPanel__MEAAXHVCPoint___Z)(pPanel, FALSE, PackPoint(POINT{-1, -1}));
        }
        ::RedrawWindow(HWndOf(pThis), nullptr, nullptr, kRdwInvalidateEraseUpdateAll);
    }
    At<int>(pThis, kOffTracked) = 0;
}

// Symbol: ?OnLButtonDown@CMFCRibbonPanelMenuBar@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonDown_CMFCRibbonPanelMenuBar__IEAAXIVCPoint___Z(void* pThis, unsigned int nFlags, long long point) {
    if (pThis == nullptr) return;
    impl__OnLButtonDown_CMFCPopupMenuBar__IEAAXIVCPoint___Z(AsPopupMenuBar(pThis), nFlags, point);
    if (CMFCRibbonButton* pDropped = impl__GetDroppedDown_CMFCRibbonPanelMenuBar__QEBAPEAVCMFCRibbonButton__XZ(pThis)) {
        openmfc::detail::Virtual<104>(impl__ClosePopupMenu_CMFCRibbonBaseElement__UEAAXXZ)(pDropped);
    }
    impl__OnMouseMove_CMFCRibbonPanelMenuBar__IEAAXIVCPoint___Z(pThis, nFlags, point);
    PressedOf(pThis) = nullptr;
    ::SetRectEmpty(&RectAutoCommandOf(pThis));

    const HWND hWnd = HWndOf(pThis);
    CMFCRibbonBaseElement* pPressed = nullptr;
    if (CMFCRibbonCategory* pCategory = CategoryOf(pThis)) {
        pPressed = openmfc::detail::Virtual<49>(impl__OnLButtonDown_CMFCRibbonCategory__UEAAPEAVCMFCRibbonBaseElement__VCPoint___Z)(pCategory, ToCPoint(UnpackPoint(point)));
    } else if (CMFCRibbonPanel* pPanel = PanelOf(pThis)) {
        pPressed = openmfc::detail::Virtual<72>(impl__MouseButtonDown_CMFCRibbonPanel__MEAAPEAVCMFCRibbonBaseElement__VCPoint___Z)(pPanel, point);
    }
    if (!::IsWindow(hWnd)) return;
    PressedOf(pThis) = pPressed;
    if (pPressed == nullptr) return;
    int delay = kDefaultAutoRepeatDelay;
    if (rs::RepeatDelay(pPressed, delay)) {
        RectAutoCommandOf(pThis) = rs::Rect(pPressed);
        At<int>(pThis, kOffAutoCommandTimer) = ::SetTimer(hWnd, kTimerAutoCommand, delay, nullptr) != 0;
    }
}

// OnLButtonUp(UINT nFlags, CPoint point): retail RVA 0x11f2d0 (mfc140u; message
// map WM_LBUTTONUP), transcribed:
//     if (m_bAutoCommandTimer) {
//         ::KillTimer(m_hWnd, 0xec1d); m_bAutoCommandTimer = FALSE; m_pPressed = NULL; m_rectAutoCommand.SetRectEmpty();
//     }
//     HWND hWnd = m_hWnd;
//     CMFCPopupMenuBar::OnLButtonUp(nFlags, point);                          // 0xbe860
//     if (!::IsWindow(hWnd)) return;
//     if (m_pCategory != NULL) m_pCategory->OnLButtonUp(point);              // category slot +0x190
//     else                     m_pPanel->MouseButtonUp(point);               // panel slot +0x248, no NULL check
//     if (!::IsWindow(hWnd)) return;
//     CPoint pt; ::GetCursorPos(&pt); ::ScreenToClient(hWnd, &pt);
//     OnMouseMove(nFlags, pt);                                               // 0x11efb0
// Symbol: ?OnLButtonUp@CMFCRibbonPanelMenuBar@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonUp_CMFCRibbonPanelMenuBar__IEAAXIVCPoint___Z(void* pThis, unsigned int nFlags, long long point) {
    if (pThis == nullptr) return;
    if (At<int>(pThis, kOffAutoCommandTimer) != 0) {
        ::KillTimer(HWndOf(pThis), kTimerAutoCommand);
        At<int>(pThis, kOffAutoCommandTimer) = 0;
        PressedOf(pThis) = nullptr;
        ::SetRectEmpty(&RectAutoCommandOf(pThis));
    }
    const HWND hWnd = HWndOf(pThis);
    impl__OnLButtonUp_CMFCPopupMenuBar__IEAAXIVCPoint___Z(AsPopupMenuBar(pThis), nFlags, point);
    if (!::IsWindow(hWnd)) return;
    if (CMFCRibbonCategory* pCategory = CategoryOf(pThis)) {
        openmfc::detail::Virtual<50>(impl__OnLButtonUp_CMFCRibbonCategory__UEAAXVCPoint___Z)(pCategory, ToCPoint(UnpackPoint(point)));
    } else if (CMFCRibbonPanel* pPanel = PanelOf(pThis)) {
        openmfc::detail::Virtual<73>(impl__MouseButtonUp_CMFCRibbonPanel__MEAAXVCPoint___Z)(pPanel, point);
    }
    if (!::IsWindow(hWnd)) return;
    POINT pt = {0, 0};
    ::GetCursorPos(&pt);
    ::ScreenToClient(hWnd, &pt);
    impl__OnMouseMove_CMFCRibbonPanelMenuBar__IEAAXIVCPoint___Z(pThis, nFlags, PackPoint(pt));
}

// Symbol: ?OnLButtonDblClk@CMFCRibbonPanelMenuBar@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonDblClk_CMFCRibbonPanelMenuBar__IEAAXIVCPoint___Z(void* pThis, unsigned int nFlags, long long point) {
    if (pThis == nullptr) return;
    impl__OnLButtonDblClk_CMFCPopupMenuBar__IEAAXIVCPoint___Z(AsPopupMenuBar(pThis), nFlags, point);
    if (IsRibbonPanelInRegularMode(pThis)) {
        if (CMFCRibbonButton* pDropped = impl__GetDroppedDown_CMFCRibbonPanelMenuBar__QEBAPEAVCMFCRibbonButton__XZ(pThis)) {
            openmfc::detail::Virtual<104>(impl__ClosePopupMenu_CMFCRibbonBaseElement__UEAAXXZ)(pDropped);
        }
    }
    CMFCRibbonBaseElement* pHit = impl__HitTest_CMFCRibbonPanelMenuBar__QEBAPEAVCMFCRibbonBaseElement__VCPoint___Z(pThis, point);
    rs::DoubleClick(pHit, ToCPoint(UnpackPoint(point)));
}

// Symbol: ?OnContextMenu@CMFCRibbonPanelMenuBar@@IEAAXPEAVCWnd@@VCPoint@@@Z
extern "C" void MS_ABI impl__OnContextMenu_CMFCRibbonPanelMenuBar__IEAAXPEAVCWnd__VCPoint___Z(void* pThis, CWnd* pWnd, long long point) {
    (void)pWnd;   // never read by retail
    if (pThis == nullptr) return;
    if (CWnd* pParent = ParentPopupMenu(pThis)) {
        void* pParentElement = At<void*>(pParent, kOffPopupParentRibbonElement);
        if (pParentElement && rs::State(rs::Element(pParentElement)).bFloatyMode) return;
    }
    if (At<int>(pThis, kOffAutoCommandTimer) != 0) {
        ::KillTimer(HWndOf(pThis), kTimerAutoCommand);
        At<int>(pThis, kOffAutoCommandTimer) = 0;
        PressedOf(pThis) = nullptr;
        ::SetRectEmpty(&RectAutoCommandOf(pThis));
    }
    // IsRibbonPanel() (own slot +0x8a0) is TRUE for this class.
    if (At<int>(pThis, kOffCustomizeMenu) == 0) return;
    if (At<int>(pThis, kOffIsFloaty) != 0 && At<int>(pThis, kOffIsQATPopup) == 0) return;
    const int vkButton = ::GetSystemMetrics(SM_SWAPBUTTON) != 0 ? VK_RBUTTON : VK_LBUTTON;
    if (::GetAsyncKeyState(vkButton) < 0) return;

    const POINT ptScreen = UnpackPoint(point);
    POINT ptClient = ptScreen;
    ::ScreenToClient(HWndOf(pThis), &ptClient);
    if (CMFCRibbonButton* pDropped = impl__GetDroppedDown_CMFCRibbonPanelMenuBar__QEBAPEAVCMFCRibbonButton__XZ(pThis)) {
        openmfc::detail::Virtual<104>(impl__ClosePopupMenu_CMFCRibbonBaseElement__UEAAXXZ)(pDropped);
    }
    if (DelayedButtonOf(pThis) != nullptr) ::KillTimer(HWndOf(pThis), kTimerDelayedOpen);

    CMFCRibbonBar* pBar = RibbonBarOf(pThis);
    if (ptScreen.x == -1 && ptScreen.y == -1) {
        CMFCRibbonBaseElement* pFocused = impl__GetFocused_CMFCRibbonPanelMenuBar__QEBAPEAVCMFCRibbonBaseElement__XZ(pThis);
        if (pFocused != nullptr) {
            RECT rect = rs::Rect(pFocused);
            impl__ClientToScreen_CWnd__QEBAXPEAUtagRECT___Z(AsWnd(pThis), &rect);
            if (pBar != nullptr) {
                openmfc::detail::Virtual<219>(impl__OnShowRibbonContextMenu_CMFCRibbonBar__UEAAHPEAVCWnd__HHPEAVCMFCRibbonBaseElement___Z)(
                    pBar, AsWnd(pThis), rect.left, rect.top, pFocused);
            }
        }
    } else {
        CMFCRibbonBaseElement* pHit = impl__HitTest_CMFCRibbonPanelMenuBar__QEBAPEAVCMFCRibbonBaseElement__VCPoint___Z(pThis, PackPoint(ptClient));
        if (pBar != nullptr) {
            openmfc::detail::Virtual<219>(impl__OnShowRibbonContextMenu_CMFCRibbonBar__UEAAHPEAVCWnd__HHPEAVCMFCRibbonBaseElement___Z)(
                pBar, AsWnd(pThis), ptScreen.x, ptScreen.y, pHit);
        }
    }
}

// Symbol: ?OnTimer@CMFCRibbonPanelMenuBar@@IEAAX_K@Z
extern "C" void MS_ABI impl__OnTimer_CMFCRibbonPanelMenuBar__IEAAX_K_Z(void* pThis, unsigned __int64 nIDEvent) {
    if (pThis == nullptr) return;
    const HWND hWnd = HWndOf(pThis);
    POINT pt = {0, 0};
    ::GetCursorPos(&pt);
    ::ScreenToClient(hWnd, &pt);

    if (nIDEvent == kTimerDelayedOpen) {
        ::KillTimer(hWnd, kTimerDelayedOpen);
        CMFCToolTipCtrl* pTip = ToolTipOf(pThis);
        if (pTip != nullptr && HWndOf(pTip) != nullptr) {
            impl__ShowWindow_CWnd__QEAAHH_Z(reinterpret_cast<CWnd*>(pTip), SW_HIDE);
        }
        if (auto* closing = DelayedCloseButtonOf(pThis)) {
            const auto rect = rs::Rect(closing);
            if (::PtInRect(&rect, pt)) return;
        }
        openmfc::detail::Virtual<274>(impl__CloseDelayedSubMenu_CMFCRibbonPanelMenuBar__UEAAXXZ)(pThis);
        CMFCRibbonBaseElement* pDelayed = DelayedButtonOf(pThis);
        DelayedButtonOf(pThis) = nullptr;
        if (pDelayed && rs::State(pDelayed).bIsHighlighted) rs::ShowMenu(pDelayed);
        return;
    }
    if (nIDEvent == kTimerDelayedClose) {
        ::KillTimer(hWnd, kTimerDelayedClose);
        if (DelayedCloseButtonOf(pThis) == nullptr) return;
        CWnd* pParent = ParentPopupMenu(pThis);
        if (auto* closing = DelayedCloseButtonOf(pThis)) {
            const auto rect = rs::Rect(closing);
            if (::PtInRect(&rect, pt)) return;
        }
        rs::CallClosePopupMenu(DelayedCloseButtonOf(pThis));
        DelayedCloseButtonOf(pThis) = nullptr;
        if (pParent != nullptr) {
            CFrameWnd* pFrame = static_cast<CFrameWnd*>(impl__g_pTopLevelFrame__3PEAVCFrameWnd__EA);
            if (pFrame == nullptr) pFrame = impl__GetTopLevelFrame_CWnd__QEBAPEAVCFrameWnd__XZ(AsWnd(pThis));
            impl__ActivatePopupMenu_CMFCPopupMenu__SAHPEAVCFrameWnd__PEAV1__Z(pFrame, static_cast<CMFCPopupMenu*>(pParent));
        }
        return;
    }
    if (nIDEvent == kTimerAccHot) {
        ::KillTimer(hWnd, kTimerAccHot);
        RECT rectClient = {0, 0, 0, 0};
        ::GetClientRect(hWnd, &rectClient);
        if (!::PtInRect(&rectClient, pt)) return;
        const int nHit = impl__HitTestEx_CMFCRibbonPanelMenuBar__QEBAHVCPoint___Z(pThis, PackPoint(pt));
        if (nHit == -1) return;
        const int nAccHot = At<int>(pThis, kOffAccHotItem);
        if (nAccHot != nHit || nAccHot == -1) return;
        ::GetCursorPos(&pt);
        const long lVal = static_cast<long>((static_cast<unsigned long>(pt.y & 0xffff) << 16) | static_cast<unsigned long>(pt.x & 0xffff));
        if (openmfc::detail::Virtual<151>(impl__OnSetAccData_CMFCRibbonPanelMenuBar__UEAAHJ_Z)(pThis, lVal) != 0) {
            ::NotifyWinEvent(EVENT_OBJECT_FOCUS, hWnd, OBJID_CLIENT, nHit + 1);
        }
        return;
    }
    if (nIDEvent == kTimerAutoCommand) {
        auto* pressed = PressedOf(pThis);
        RECT& rectAuto = RectAutoCommandOf(pThis);
        RECT rect = pressed ? rs::Rect(pressed) : RECT{};
        if (!pressed || !::PtInRect(&rectAuto, pt) || (::PtInRect(&rect, pt) && !rs::Repeat(pressed))) {
            if (!::IsWindow(hWnd)) return;
            PressedOf(pThis) = nullptr;
            ::KillTimer(hWnd, kTimerAutoCommand);
            At<int>(pThis, kOffAutoCommandTimer) = FALSE;
            ::SetRectEmpty(&rectAuto);
        }
    }
}

// Symbol: ?OnVScroll@CMFCRibbonPanelMenuBar@@IEAAXIIPEAVCScrollBar@@@Z
extern "C" void MS_ABI impl__OnVScroll_CMFCRibbonPanelMenuBar__IEAAXIIPEAVCScrollBar___Z(
    void* pThis, unsigned int nSBCode, unsigned int nPos, CScrollBar* pScrollBar) {
    if (!pThis) return;
    auto* panel = PanelOf(pThis);
    auto* gallery = OpenMfcPanelPalette(panel);
    auto hwnd = HWndOf(ScrollBarOf(pThis));
    if (gallery && hwnd && pScrollBar && pScrollBar->m_hWnd == hwnd) {
        SCROLLINFO info{sizeof info, SIF_ALL};
        if (!::GetScrollInfo(hwnd, SB_CTL, &info)) return;
        const int page = static_cast<int>(info.nPage);
        const int limit = (std::max)(info.nMin, info.nMax - page + 1);
        const int row = impl__GetMenuRowHeight_CMFCRibbonGallery__IEBAHXZ(gallery);
        const int offset = OpenMfcPanelScrollOffset(panel);
        int next = offset;
        switch (nSBCode) {
        case SB_LINEUP: next -= row; break;
        case SB_LINEDOWN: next += row; break;
        case SB_PAGEUP: next -= page; break;
        case SB_PAGEDOWN: next += page; break;
        case SB_THUMBTRACK:
        case SB_THUMBPOSITION: next = static_cast<int>(nPos); break;
        case SB_TOP: next = info.nMin; break;
        case SB_BOTTOM: next = limit; break;
        default: return;
        }
        next = std::clamp(next, info.nMin, limit);
        if (next != offset) {
            impl__ScrollPalette_CMFCRibbonPanel__IEAAXHH_Z(panel, next, FALSE);
            ::SetScrollPos(hwnd, SB_CTL, next, TRUE);
            ::RedrawWindow(HWndOf(pThis), nullptr, nullptr, kRdwInvalidateEraseUpdate);
        }
        return;
    }
    static thread_local bool reflecting = false;
    if (reflecting) return;
    reflecting = true;
    if (!pScrollBar || !impl__SendChildNotifyLastMsg_CWnd__QEAAHPEA_J_Z(pScrollBar, nullptr))
        impl__Default_CWnd__IEAA_JXZ(AsWnd(pThis));
    reflecting = false;
}

bool OpenMfcRibbonFloatyMode(CMFCRibbonPanelMenuBar* menu) {
    return menu && At<int>(menu, kOffIsFloaty) != 0;
}

bool OpenMfcRibbonMenuMode(CMFCRibbonPanelMenuBar* menu) {
    return menu && At<int>(menu, kOffIsMenuMode) != 0;
}

void OpenMfcSetRibbonMenuMode(CMFCRibbonPanelMenuBar* menu, bool enabled) {
    if (menu) At<int>(menu, kOffIsMenuMode) = enabled;
}
