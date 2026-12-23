// CMFCMenuBar — OpenMFC implementation.
// Sources: mfccore.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/FrameImplSupport.h"
#include "detail/SdkVirtual.h"
#include "detail/CMFCCustomizeButtonSupport.h"
#include "detail/MfccoreSupport.h"
#include "detail/MenuTearOffSupport.h"

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <cstdlib>
#include <cwchar>
#include <new>
#include "detail/VirtualCall.h"

namespace {
constexpr int kOffHWnd = 0x40;
static_assert(sizeof(CMFCToolBar) == 0x1350);
static_assert(sizeof(CString) == 8, "m_strHelpComboPrompt is one CStringT pointer");
static_assert(offsetof(CPane, m_bExclusiveRow) == 0x218, "CPane::m_bExclusiveRow @0x218");
static_assert(offsetof(CBasePane, m_dwStyle) == 0x104, "CBasePane::m_dwStyle @0x104");
static_assert(offsetof(CMFCToolBar, m_iHighlighted) == 0x1138, "CMFCToolBar::m_iHighlighted @0x1138");
static_assert(offsetof(CMFCToolBar, m_bMenuMode) == 0x10ec, "CMFCToolBar::m_bMenuMode @0x10ec");
static_assert(offsetof(CMFCToolBar, m_bFloating) == 0x10d8, "CMFCToolBar::m_bFloating @0x10d8");
static_assert(offsetof(CMFCToolBar, m_bLocked) == 0x10b8, "CMFCToolBar::m_bLocked @0x10b8");
static_assert(offsetof(CMFCToolBar, m_bLargeIconsAreEnbaled) == 0x10bc, "CMFCToolBar::m_bLargeIconsAreEnbaled @0x10bc");
static_assert(offsetof(CMFCToolBar, m_sizeButtonLocked) == 0x1158, "CMFCToolBar::m_sizeButtonLocked @0x1158");
static_assert(offsetof(CMFCToolBar, m_sizeCurButtonLocked) == 0x1168, "CMFCToolBar::m_sizeCurButtonLocked @0x1168");
static_assert(offsetof(CMFCToolBar, m_Buttons) == 0x1188, "CMFCToolBar::m_Buttons @0x1188");
static_assert(offsetof(CMFCToolBar, m_OrigButtons) == 0x11c0, "CMFCToolBar::m_OrigButtons @0x11c0");
static_assert(offsetof(CMFCToolBarButton, m_bUserButton) == 0x08, "CMFCToolBarButton::m_bUserButton @0x08");
static_assert(offsetof(CMFCToolBarButton, m_bImage) == 0x10, "CMFCToolBarButton::m_bImage @0x10");
static_assert(offsetof(CMFCToolBarButton, m_bWrap) == 0x14, "CMFCToolBarButton::m_bWrap @0x14");
static_assert(offsetof(CMFCToolBarButton, m_nID) == 0x24, "CMFCToolBarButton::m_nID @0x24");
static_assert(offsetof(CMFCToolBarButton, m_nStyle) == 0x28, "CMFCToolBarButton::m_nStyle @0x28");
static_assert(offsetof(CMFCToolBarButton, m_strText) == 0x38, "CMFCToolBarButton::m_strText @0x38");
static_assert(offsetof(CMFCToolBarButton, m_iImage) == 0x48, "CMFCToolBarButton::m_iImage @0x48");
static_assert(offsetof(CMFCToolBarButton, m_iUserImage) == 0x4c, "CMFCToolBarButton::m_iUserImage @0x4c");
static_assert(offsetof(CMFCToolBarButton, m_rect) == 0x68, "CMFCToolBarButton::m_rect @0x68");
static_assert(offsetof(CWnd, m_hWnd) == kOffHWnd, "CWnd::m_hWnd @0x40");

static_assert(offsetof(CMultiDocTemplate, m_hMenuShared) == 0xf0);
static_assert(offsetof(CMultiDocTemplate, m_hAccelTable) == 0xf8);

// Shared afxGlobalData layout, initialized by AFX_GLOBAL_DATA::Initialize.
//   +0x000 the one-time init gate every retail reader tests;
//   +0x278 the flag CMFCToolBar::AccNotifyObjectFocusEvent (RVA 0x15a560) and
//          CMFCMenuBar::OnChangeHot (RVA 0x8d580) gate accessibility events on;
//   +0x2a8 / +0x2ac the horizontal / vertical text heights (GetTextHeight).
constexpr int kGlobalDataInitGate       = 0x000;
constexpr int kGlobalDataAccessibility  = 0x278;
constexpr int kGlobalDataTextHeightHorz = 0x2a8;
constexpr int kGlobalDataTextHeightVert = 0x2ac;

// Timer id / private message / style bits the bodies use (afxres.h,
// afxtoolbarbutton.h, afxmenubar.cpp; none is spelled in OpenMFC's headers).
constexpr UINT_PTR kTimerShowAllCommands  = 0xec12;   // the 5000 ms "show all commands" timer
constexpr UINT     kWmSetMessageString    = 0x362;    // WM_SETMESSAGESTRING
constexpr UINT     kAfxIdsIdleMessage     = 0xe001;   // AFX_IDS_IDLEMESSAGE
constexpr UINT     kIdsMenuBarTitle       = 0x3e86;   // IDS_AFXBARRES_MENU_BAR_TITLE (afxribbonres.h: 16006)
constexpr unsigned kCbrsToolTips          = 0x8;      // CBRS_TOOLTIPS
constexpr unsigned kCbrsOrientHorz        = 0xa000;   // CBRS_ORIENT_HORZ = CBRS_ALIGN_TOP|CBRS_ALIGN_BOTTOM
constexpr unsigned kTbbsSeparator         = 0x1;      // TBBS_SEPARATOR
constexpr unsigned kTbbsDisabled          = 0x40000;  // TBBS_DISABLED

template <class T> inline T& At(void* p, int off) {
    return *reinterpret_cast<T*>(static_cast<char*>(p) + off);
}
template <class T> inline const T& At(const void* p, int off) {
    return *reinterpret_cast<const T*>(static_cast<const char*>(p) + off);
}
inline HWND HWndOf(const void* p) { return At<HWND>(p, kOffHWnd); }
inline CMFCToolBar* AsToolBar(CMFCMenuBar* p) { return static_cast<CMFCToolBar*>(p); }
inline const CMFCToolBar* AsToolBar(const CMFCMenuBar* p) { return static_cast<const CMFCToolBar*>(p); }
inline CWnd* AsWnd(CMFCMenuBar* p) { return static_cast<CWnd*>(p); }

// CPoint passed BY VALUE is an 8-byte aggregate in a register under the MS x64
// ABI: x in the low dword, y in the high dword.
inline CPoint UnpackPoint(long long v) {
    return CPoint(static_cast<int>(static_cast<std::uint32_t>(v & 0xffffffffu)),
                  static_cast<int>(static_cast<std::uint32_t>(static_cast<std::uint64_t>(v) >> 32)));
}
} // namespace

// Class statics with storage in featurepack/menu/StaticData.cpp,
// featurepack/toolbar/StaticData.cpp, featurepack/toolbar/CMFCToolBar.cpp and
// featurepack/CMFC_misc_stubs.cpp.  The addresses are the mfc140u ones the
// retail bodies read.
class CPane;
extern "C" void MS_ABI impl__CalcInsideRect_CPane__QEBAXAEAVCRect__H_Z(const CPane*, RECT*, BOOL);
extern "C" std::int32_t  impl__m_bRecentlyUsedMenus_CMFCMenuBar__1HA;               // 0x1803b1b08
extern "C" std::int32_t  impl__m_bShowAllCommands_CMFCMenuBar__1HA;                 // 0x1803be254
extern "C" std::int32_t  impl__m_bCustomizeMode_CMFCToolBar__1HA;                   // 0x1803be35c
extern "C" unsigned char impl__m_UsageCount_CMFCToolBar__1VCMFCCmdUsageCount__A[80];   // 0x1803b1fd0
extern "C" unsigned char impl__afxGlobalData__3UAFX_GLOBAL_DATA__A[720];             // 0x1803c1620
struct MenuBarStaticCSize { long cx; long cy; };   // the shape CMFCToolBar.cpp defines these with
extern "C" MenuBarStaticCSize impl__m_sizeButton_CMFCToolBar__1VCSize__A;            // 0x1803b1e38
extern "C" MenuBarStaticCSize impl__m_sizeCurButton_CMFCToolBar__1VCSize__A;         // 0x1803b1ee8
extern "C" MenuBarStaticCSize impl__m_sizeMenuButton_CMFCToolBar__1VCSize__A;        // 0x1803b1d08
extern "C" CMenuHash impl__afxMenuHash__3VCMenuHash__A;

// Cross-file calls to the existing SDK adapters.
extern "C" int MS_ABI impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(const CObject* pThis, const CRuntimeClass* pClass);
extern "C" void MS_ABI impl__Initialize_AFX_GLOBAL_DATA__QEAAXXZ(void* pThis);
extern "C" int MS_ABI impl__SetMenuFont_AFX_GLOBAL_DATA__QEAAHPEAUtagLOGFONTW__H_Z(void* pThis, LOGFONTW* lpLogFont, int bHorz);
extern "C" void MS_ABI impl__AfxThrowInvalidArgException__YAXXZ();
extern "C" void* MS_ABI impl__AfxFindStringResourceHandle__YAPEAUHINSTANCE____I_Z(unsigned int nID);
extern "C" CWnd* MS_ABI impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(HWND hWnd);
extern "C" CWnd* MS_ABI impl__FromHandlePermanent_CWnd__SAPEAV1_PEAUHWND_____Z(HWND hWnd);
extern "C" void MS_ABI impl__SetWindowTextW_CWnd__QEAAXPEB_W_Z(CWnd* pThis, const wchar_t* lpszString);
extern "C" __int64 MS_ABI impl__Default_CWnd__IEAA_JXZ(CWnd* pThis);
extern "C" unsigned long MS_ABI impl__GetExStyle_CWnd__QEBAKXZ(const CWnd* pThis);
extern "C" CMenu* MS_ABI impl__FromHandle_CMenu__SAPEAV1_PEAUHMENU_____Z(HMENU hMenu);
extern "C" int MS_ABI impl__GetMenuStringW_CMenu__QEBAHIAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__I_Z(
    const CMenu* pThis, unsigned int nIDItem, CString& rString, unsigned int nFlags);
extern "C" const CObList* MS_ABI impl__GetAllToolbars_CMFCToolBar__SAAEBVCObList__XZ();
extern "C" int MS_ABI impl__LoadStringW___CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__QEAAHPEAUHINSTANCE____I_Z(
    CString* pThis, HINSTANCE hInst, unsigned int nID);
extern "C" CMDIChildWnd* MS_ABI impl__MDIGetActive_CMDIFrameWnd__QEBAPEAVCMDIChildWnd__PEAH_Z(const CMDIFrameWnd* pThis, int* pbMaximized);
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMDIFrameWnd__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCToolBarMenuButton__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCToolBarComboBoxButton__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCToolBarSystemMenuButton__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCToolBarMenuButtonsButton__SAPEAUCRuntimeClass__XZ();
extern "C" unsigned long MS_ABI impl__GetCurrentAlignment_CBasePane__UEBAKXZ(const CBasePane* pThis);
extern "C" int MS_ABI impl__PreTranslateMessage_CBasePane__UEAAHPEAUtagMSG___Z(CBasePane* pThis, MSG* pMsg);
extern "C" CMFCToolBarButton* MS_ABI impl__GetButton_CMFCToolBar__QEBAPEAVCMFCToolBarButton__H_Z(const CMFCToolBar* pThis, int iIndex);
extern "C" int MS_ABI impl__GetCount_CMFCToolBar__QEBAHXZ(const CMFCToolBar* pThis);
extern "C" int MS_ABI impl__CommandToIndex_CMFCToolBar__QEBAHIH_Z(const CMFCToolBar* pThis, unsigned int nIDFind, int iIndexFirst);
extern "C" CMFCToolBarButton* MS_ABI impl__InvalidateButton_CMFCToolBar__QEAAPEAVCMFCToolBarButton__H_Z(CMFCToolBar* pThis, int iButton);
extern "C" int MS_ABI impl__HitTest_CMFCToolBar__UEAAHVCPoint___Z(CMFCToolBar* pThis, CPoint point);
extern "C" CMFCToolBarMenuButton* MS_ABI impl__GetDroppedDownMenu_CMFCToolBar__QEBAPEAVCMFCToolBarMenuButton__PEAH_Z(const CMFCToolBar* pThis, int* pIndex);
extern "C" int MS_ABI impl__DropDownMenu_CMFCToolBar__IEAAHPEAVCMFCToolBarButton___Z(CMFCToolBar* pThis, CMFCToolBarButton* pButton);
extern "C" void MS_ABI impl__Deactivate_CMFCToolBar__UEAAXXZ(CMFCToolBar* pThis);
extern "C" void MS_ABI impl__RestoreFocus_CMFCToolBar__UEAAXXZ(CMFCToolBar* pThis);
extern "C" int MS_ABI impl__TranslateChar_CMFCToolBar__UEAAHI_Z(CMFCToolBar* pThis, unsigned int nChar);
extern "C" void MS_ABI impl__AccNotifyObjectFocusEvent_CMFCToolBar__MEAAXH_Z(CMFCToolBar* pThis, int iButton);
extern "C" void MS_ABI impl__OnChangeHot_CMFCToolBar__UEAAXH_Z(CMFCToolBar* pThis, int iHot);
extern "C" void MS_ABI impl__OnSetFocus_CMFCToolBar__IEAAXPEAVCWnd___Z(CMFCToolBar* pThis, CWnd* pOldWnd);
extern "C" __int64 MS_ABI impl__OnToolHitTest_CMFCToolBar__MEBA_JVCPoint__PEAUtagTOOLINFOW___Z(const CMFCToolBar* pThis, CPoint point, TOOLINFOW* pTI);
extern "C" int MS_ABI impl__OnSetDefaultButtonText_CMFCToolBar__UEAAHPEAVCMFCToolBarButton___Z(CMFCToolBar* pThis, CMFCToolBarButton* pButton);
extern "C" int MS_ABI impl__FindDropIndex_CMFCToolBar__MEBAHVCPoint__AEAVCRect___Z(const CMFCToolBar* pThis, CPoint point, CRect* pRect);
extern "C" void MS_ABI impl__OnLButtonDblClk_CMFCToolBar__IEAAXIVCPoint___Z(CMFCToolBar* pThis, unsigned int nFlags, CPoint point);
extern "C" void MS_ABI impl__OnLButtonDown_CMFCToolBar__IEAAXIVCPoint___Z(CMFCToolBar* pThis, unsigned int nFlags, CPoint point);
extern "C" int MS_ABI impl__PreTranslateMessage_CMFCToolBar__MEAAHPEAUtagMSG___Z(CMFCToolBar* pThis, MSG* pMsg);
extern "C" int MS_ABI impl__OnCreate_CMFCToolBar__IEAAHPEAUtagCREATESTRUCTW___Z(CMFCToolBar* pThis, LPCREATESTRUCTW lpCreateStruct);
extern "C" void MS_ABI impl__OnSettingChange_CMFCToolBar__IEAAXIPEB_W_Z(CMFCToolBar* pThis, unsigned int uFlags, const wchar_t* lpszSection);
extern "C" void MS_ABI impl__AdjustLayout_CMFCToolBar__UEAAXXZ(CMFCToolBar* pThis);
extern "C" int MS_ABI impl__OnClick_CMFCToolBarMenuButton__UEAAHPEAVCWnd__H_Z(CMFCToolBarMenuButton* pThis, CWnd* pWnd, int bDelay);
extern "C" void MS_ABI impl__OnCancelMode_CMFCToolBarMenuButton__UEAAXXZ(void* pButton);
extern "C" int MS_ABI impl__HasEnoughInformation_CMFCCmdUsageCount__QEBAHXZ(const void* pThis);
extern "C" int MS_ABI impl__LoadMenuBar_CMenuHash__QEAAHPEAUHMENU____PEAVCMFCToolBar___Z(CMenuHash* pThis, HMENU hMenu, CMFCToolBar* pBar);
extern "C" int MS_ABI impl__SaveMenuBar_CMenuHash__QEAAHPEAUHMENU____PEAVCMFCToolBar___Z(CMenuHash* pThis, HMENU hMenu, CMFCToolBar* pBar);
extern "C" CWinApp* MS_ABI impl__AfxGetApp__YAPEAVCWinApp__XZ();
extern "C" void* MS_ABI impl__GetFirstDocTemplatePosition_CWinApp__QEBAPEAU__POSITION__XZ(const CWinApp* pThis);
extern "C" CDocTemplate* MS_ABI impl__GetNextDocTemplate_CWinApp__QEBAPEAVCDocTemplate__AEAPEAU__POSITION___Z(const CWinApp* pThis, void** pos);
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMultiDocTemplate__SAPEAUCRuntimeClass__XZ();
extern "C" void MS_ABI impl__ResetImages_CMFCToolBar__UEAAXXZ(CMFCToolBar* pThis);
extern "C" CFrameWnd* MS_ABI impl__GetParentFrame_CWnd__QEBAPEAVCFrameWnd__XZ(const CWnd* pThis);
extern "C" void MS_ABI impl__RecalcLayout_CFrameWnd__UEAAXH_Z(CFrameWnd* pThis, int bNotify);

extern "C" int MS_ABI impl__InsertButton_CMFCToolBar__MEAAHPEAVCMFCToolBarButton__H_Z(
    CMFCToolBar*, CMFCToolBarButton*, int);
extern "C" void MS_ABI impl__RemoveAllButtons_CMFCToolBar__UEAAXXZ(CMFCToolBar*);
extern "C" int MS_ABI impl__RemoveButton_CMFCToolBar__UEAAHH_Z(CMFCToolBar*, int);
extern "C" void MS_ABI impl__AdjustSizeImmediate_CPane__UEAAXH_Z(CPane*, int);
extern "C" void MS_ABI impl__RebuildAccelerationKeys_CMFCToolBar__IEAAXXZ(CMFCToolBar*);
extern "C" int MS_ABI impl__ProcessCommand_CMFCToolBar__QEAAHPEAVCMFCToolBarButton___Z(CMFCToolBar*, CMFCToolBarButton*);
extern "C" void MS_ABI impl__ShowAllCommands_CMFCPopupMenu__QEAAXXZ(void*);
extern "C" int MS_ABI impl__SaveState_CMFCToolBar__UEAAHPEB_WHI_Z(CMFCToolBar*, const wchar_t*, int, UINT);
extern "C" int MS_ABI impl__LoadState_CMFCToolBar__UEAAHPEB_WHI_Z(CMFCToolBar*, const wchar_t*, int, UINT);
extern "C" void MS_ABI impl__SetHandles_CMDIChildWnd__QEAAXPEAUHMENU____PEAUHACCEL_____Z(
    CMDIChildWnd*, HMENU, HACCEL);
extern "C" HINSTANCE MS_ABI impl__AfxFindResourceHandle__YAPEAUHINSTANCE____PEB_W0_Z(
    const wchar_t*, const wchar_t*);
extern "C" unsigned int impl__AFX_WM_RESETMENU__3IA;
extern "C" int MS_ABI impl__SelectMenu_CMFCToolBarsMenuPropertyPage__QEAAHPEAVCDocTemplate__H_Z(
    void*, CDocTemplate*, int);
extern "C" void MS_ABI impl__UpdateMDIChildrenMenus_CMFCMenuBar__KAXPEAVCMultiDocTemplate___Z(CMultiDocTemplate*);
extern "C" void MS_ABI impl__SetMaximizeMode_CMFCMenuBar__QEAAXHPEAVCWnd__H_Z(CMFCMenuBar*, int, CWnd*, int);
extern "C" void MS_ABI impl__RestoreMaximizeMode_CMFCMenuBar__IEAAXH_Z(CMFCMenuBar*, int);

// Exports of this class defined later in this file and reached by earlier
// bodies (retail reaches GetRowHeight through vtable slot 0x6b8; see the call sites).
extern "C" int MS_ABI impl__GetRowHeight_CMFCMenuBar__UEBAHXZ(const CMFCMenuBar* pThis);
extern "C" void* MS_ABI impl__GetSystemMenu_CMFCMenuBar__QEBAPEAVCMFCToolBarSystemMenuButton__XZ(const CMFCMenuBar* pThis);
extern "C" int MS_ABI impl__FindMenuItemText_CMFCMenuBar__KAHPEAUHMENU____IAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
    HMENU hMenu, unsigned int nItemID, CString* pStrText);
extern "C" void MS_ABI impl__CalcSysButtonSize_CMFCMenuBar__IEAAXXZ(CMFCMenuBar* pThis);

namespace {
inline int IsKindOfRT(const CObject* p, CRuntimeClass* pClass) {
    return p != nullptr && impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(p, pClass);
}
inline int GlobalDataInt(int off) {
    int v; std::memcpy(&v, impl__afxGlobalData__3UAFX_GLOBAL_DATA__A + off, sizeof v); return v;
}
// The retail one-time gate: `if (afxGlobalData.<+0> == 0) { Initialize(); <+0> = 1; }`.
inline void EnsureGlobalDataInitialized() {
    if (GlobalDataInt(kGlobalDataInitGate) == 0) {
        impl__Initialize_AFX_GLOBAL_DATA__QEAAXXZ(impl__afxGlobalData__3UAFX_GLOBAL_DATA__A);
        const int one = 1;
        std::memcpy(impl__afxGlobalData__3UAFX_GLOBAL_DATA__A + kGlobalDataInitGate, &one, sizeof one);
    }
}
inline HWND OwnerHwnd(const void* pThis) {
    auto* bar = static_cast<const CMFCMenuBar*>(pThis);
    return bar->m_hWndOwner ? bar->m_hWndOwner : ::GetParent(bar->GetSafeHwnd());
}

} // namespace

// Symbol: ?Create@CMFCMenuBar@@UEAAHPEAVCWnd@@KI@Z
extern "C" int MS_ABI impl__Create_CMFCMenuBar__UEAAHPEAVCWnd__KI_Z(CMFCMenuBar* pThis, CWnd* pParentWnd, unsigned long dwStyle, unsigned int nID) {
    return pThis ? pThis->CMFCMenuBar::Create(pParentWnd, dwStyle, nID) : FALSE;
}
// Symbol: ?CreateEx@CMFCMenuBar@@UEAAHPEAVCWnd@@KKVCRect@@I@Z
extern "C" int MS_ABI impl__CreateEx_CMFCMenuBar__UEAAHPEAVCWnd__KKVCRect__I_Z(
    CMFCMenuBar* pThis, CWnd* pParentWnd, unsigned long dwCtrlStyle, unsigned long dwStyle, CRect rcBorders, unsigned int nID) {
    return pThis ? pThis->CMFCMenuBar::CreateEx(pParentWnd, dwCtrlStyle, dwStyle, rcBorders, nID) : FALSE;
}
// Symbol: ?CreateFromMenu@CMFCMenuBar@@UEAAXPEAUHMENU__@@HH@Z
extern "C" void MS_ABI impl__CreateFromMenu_CMFCMenuBar__UEAAXPEAUHMENU____HH_Z(CMFCMenuBar* pThis, HMENU hMenu, int bDefaultMenu, int bForceUpdate) {
    if (pThis) pThis->CMFCMenuBar::CreateFromMenu(hMenu, bDefaultMenu, bForceUpdate);
}
// Symbol: ?GetMenuItem@CMFCMenuBar@@QEBAPEAVCMFCToolBarButton@@H@Z
extern "C" CMFCToolBarButton* MS_ABI impl__GetMenuItem_CMFCMenuBar__QEBAPEAVCMFCToolBarButton__H_Z(const CMFCMenuBar* pThis, int nIndex) {
    return pThis ? pThis->GetMenuItem(nIndex) : nullptr;
}
namespace {
CSize FixedMenuBarSize(CMFCMenuBar* bar, bool horizontal) {
    if (!bar) return CSize(0, 0);
    if (!bar->GetCount()) return bar->GetButtonSize();
    CSize size = bar->CalcSize(!horizontal);
    CRect inside(0, 0, 0, 0);
    impl__CalcInsideRect_CPane__QEBAXAEAVCRect__H_Z(bar, inside, horizontal);
    size.cx -= inside.Width();
    size.cy -= inside.Height();
    CRect frame(0, 0, 0, 0);
    if (auto* parent = bar->GetParentFrame()) parent->GetClientRect(frame);
    if (horizontal && frame.Width() > 0) size.cx = frame.Width();
    if (!horizontal && frame.Height() > 0) size.cy = frame.Height();
    return size;
}
}

// Symbol: ?CalcFixedLayout@CMFCMenuBar@@UEAA?AVCSize@@HH@Z
extern "C" CSize* MS_ABI impl__CalcFixedLayout_CMFCMenuBar__UEAA_AVCSize__HH_Z(CMFCMenuBar* pThis, CSize* pRet, int bStretch, int bHorz) {
    (void)bStretch;   // a menu bar always has the length of its frame
    new (pRet) CSize(FixedMenuBarSize(pThis, bHorz));
    return pRet;
}
// Symbol: ?CalcLayout@CMFCMenuBar@@UEAA?AVCSize@@KH@Z
extern "C" CSize* MS_ABI impl__CalcLayout_CMFCMenuBar__UEAA_AVCSize__KH_Z(CMFCMenuBar* pThis, CSize* pRet, unsigned long dwMode, int nLength) {
    new (pRet) CSize(pThis ? pThis->CMFCMenuBar::CalcLayout(dwMode, nLength) : CSize());
    return pRet;
}
// Symbol: ?AdjustLocations@CMFCMenuBar@@UEAAXXZ
extern "C" void MS_ABI impl__AdjustLocations_CMFCMenuBar__UEAAXXZ(CMFCMenuBar* pThis) {
    if (pThis) pThis->CMFCMenuBar::AdjustLocations();
}
// Symbol: ?GetMenuFont@CMFCMenuBar@@SAAEBVCFont@@H@Z
extern "C" CFont* MS_ABI impl__GetMenuFont_CMFCMenuBar__SAAEBVCFont__H_Z(int bHorz) {
    return &CMFCMenuBar::GetMenuFont(bHorz);
}
CMFCMenuBar::CMFCMenuBar() : m_pMenuButtonRTC(CMFCToolBarMenuButton::GetThisClass()) {
    m_bExclusiveRow = TRUE;
}
CMFCMenuBar::~CMFCMenuBar() {
    openmfc::detail::frame::DetachMenuBar(this);
    if (m_bClearHashOnClose) impl__afxMenuHash__3VCMenuHash__A.CleanUp();
}
BOOL CMFCMenuBar::Create(CWnd* parent, DWORD style, UINT id) {
    m_pParentWnd = parent;
    if (!CMFCToolBar::Create(parent, style, id)) return FALSE;
    openmfc::detail::frame::AttachMenuBar(parent, this);
    return TRUE;
}
BOOL CMFCMenuBar::CreateEx(CWnd* parent, DWORD controlStyle, DWORD style, CRect borders, UINT id) {
    m_pParentWnd = parent;
    if (!CMFCToolBar::CreateEx(parent, controlStyle, style, borders, id)) return FALSE;
    openmfc::detail::frame::AttachMenuBar(parent, this);
    return TRUE;
}

void openmfc::detail::frame::SetMenuBarContents(CMFCMenuBar* bar, HMENU menu, BOOL isDefault, BOOL forceUpdate) {
    if (bar) sdk::Callback(bar, 0x878, impl__CreateFromMenu_CMFCMenuBar__UEAAXPEAUHMENU____HH_Z)(
        bar, menu, isDefault, forceUpdate);
}

HMENU openmfc::detail::frame::DefaultMenu(const CMFCMenuBar* bar) {
    return bar ? bar->m_hDefaultMenu : nullptr;
}

namespace {
HMENU LoadBarMenu(UINT id) {
    if (!id) return nullptr;
    auto* name = MAKEINTRESOURCEW(LOWORD(id));
    auto module = impl__AfxFindResourceHandle__YAPEAUHINSTANCE____PEB_W0_Z(name, RT_MENU);
    return ::LoadMenuW(module, name);
}

// The resource-update list stores command IDs and submenu structure. Display
// buttons additionally carry the translated label and the tear-off ID.
std::unique_ptr<CMFCToolBarButton> MenuItemButton(CMFCMenuBar& bar, HMENU menu, int index, bool original) {
    const UINT command = ::GetMenuItemID(menu, index);
    if (!command) {
        auto item = std::make_unique<CMFCToolBarButton>();
        item->m_nStyle = kTbbsSeparator;
        return item;
    }
    CString label;
    if (!original) {
        const int length = ::GetMenuStringW(menu, index, nullptr, 0, MF_BYPOSITION);
        if (length > 0) {
            std::wstring text(static_cast<size_t>(length) + 1, L'\0');
            ::GetMenuStringW(menu, index, text.data(), length + 1, MF_BYPOSITION);
            label = text.c_str();
        }
    }
    std::unique_ptr<CMFCToolBarButton> result;
    if (command == UINT(-1)) {
        const HMENU child = ::GetSubMenu(menu, index);
        if (!child || !bar.m_pMenuButtonRTC) {
            impl__AfxThrowInvalidArgException__YAXXZ();
            return nullptr;
        }
        std::unique_ptr<CObject> object(bar.m_pMenuButtonRTC->CreateObject());
        if (!object || !object->IsKindOf(CMFCToolBarMenuButton::GetThisClass())) {
            impl__AfxThrowInvalidArgException__YAXXZ();
            return nullptr;
        }
        auto* button = static_cast<CMFCToolBarMenuButton*>(object.get());
        const UINT tearOff = openmfc::detail::DecodeTearOffTitle(label);
        button->Initialize(0, child, -1, label.GetString(), FALSE);
        if (!original) button->SetTearOff(tearOff);
        object.release();
        result.reset(button);
    } else {
        result = std::make_unique<CMFCToolBarButton>(command, -1, label.GetString(), FALSE, FALSE);
    }
    if (!original) {
        result->m_bText = TRUE;
        result->m_bImage = FALSE;
    }
    return result;
}

bool AddMenuItem(CMFCMenuBar& bar, std::unique_ptr<CMFCToolBarButton> button, int index = -1) {
    if (!button || openmfc::detail::Virtual<210>(impl__InsertButton_CMFCToolBar__MEAAHPEAVCMFCToolBarButton__H_Z)(&bar, button.get(), index) < 0)
        return false;
    button.release();
    return true;
}

void RefreshMenuBar(CMFCMenuBar& bar, bool recalc) {
    RefreshToolbarButtons(bar);
    impl__RebuildAccelerationKeys_CMFCToolBar__IEAAXXZ(&bar);
    if (recalc && bar.GetSafeHwnd()) {
        if (auto* frame = bar.GetParentFrame()) openmfc::detail::Virtual<96>(impl__RecalcLayout_CFrameWnd__UEAAXH_Z)(frame, TRUE);
        ::RedrawWindow(bar.GetSafeHwnd(), nullptr, nullptr, RDW_INVALIDATE | RDW_UPDATENOW);
    }
}
} // namespace

void CMFCMenuBar::CreateFromMenu(HMENU menu, BOOL isDefault, BOOL forceUpdate) {
    if (!m_pMenuButtonRTC) return impl__AfxThrowInvalidArgException__YAXXZ();
    if (GetSafeHwnd() && ::GetFocus() == GetSafeHwnd()) {
        if (auto* frame = GetParentFrame()) ::SetFocus(frame->GetSafeHwnd());
    }

    const BOOL wasMaximized = m_bMaximizeMode;
    if (wasMaximized) impl__SetMaximizeMode_CMFCMenuBar__QEAAXHPEAVCWnd__H_Z(this, FALSE, nullptr, FALSE);
    if (m_hMenu != menu || impl__m_bCustomizeMode_CMFCToolBar__1HA || forceUpdate) {
        auto& hash = impl__afxMenuHash__3VCMenuHash__A;
        if (m_hMenu && ::IsMenu(m_hMenu)) hash.SaveMenuBar(m_hMenu, this);
        m_hMenu = menu;
        if (isDefault) m_hDefaultMenu = menu;
        if (forceUpdate || !menu || !hash.LoadMenuBar(menu, this)) {
            openmfc::detail::Virtual<214>(impl__RemoveAllButtons_CMFCToolBar__UEAAXXZ)(this);
            if (menu) {
                openmfc::detail::SetupActiveTearOffMenus(menu);
                const int count = ::GetMenuItemCount(menu);
                for (int i = 0; i < count; ++i) AddMenuItem(*this, MenuItemButton(*this, menu, i, false));
            }
        }
        if (m_nHelpComboID) {
            int i = 0;
            while (i < GetCount() && GetButton(i)->m_nID != m_nHelpComboID) ++i;
            if (i == GetCount()) {
                auto combo = std::make_unique<CMFCToolBarComboBoxButton>(
                    m_nHelpComboID, -1, CBS_DROPDOWN, m_nHelpComboWidth);
                combo->m_strText = m_strHelpComboPrompt;
                AddMenuItem(*this, std::move(combo));
            }
        }
    }
    if (wasMaximized) impl__RestoreMaximizeMode_CMFCMenuBar__IEAAXH_Z(this, FALSE);
    RefreshMenuBar(*this, false);
}

CMFCToolBarButton* CMFCMenuBar::GetMenuItem(int index) const {
    return index < 0 ? nullptr : GetButton(index - (m_bMaximizeMode ? 1 : 0));
}

CSize CMFCMenuBar::CalcLayout(DWORD, int nLength) {
    const bool horizontal = (GetCurrentAlignment() & CBRS_ORIENT_HORZ) != 0;
    CSize size = FixedMenuBarSize(this, horizontal);
    if (nLength > 0) (horizontal ? size.cx : size.cy) = nLength;
    return size;
}
void CMFCMenuBar::AdjustLocations() {
    CMFCToolBar::AdjustLocations();
    if (GetSafeHwnd()) ::InvalidateRect(GetSafeHwnd(), nullptr, TRUE);
    CRect bounds(0, 0, 0, 0);
    if (GetSafeHwnd()) GetClientRect(bounds);
    std::lock_guard<std::mutex> lock(g_paneCoreStateMutex_Mfccore);
    g_paneCoreState_Mfccore[this].recentRect = bounds;
}
CFont& CMFCMenuBar::GetMenuFont(BOOL horizontal) {
    EnsureGlobalDataInitialized();
    return GlobalMenuFont(horizontal);
}

// ===========================================================================
// The bodies below are transcribed from the retail mfc140u.dll exports (entry
// RVA cited at each function; every address is an mfc140u address resolved
// through the export table).  Retail walks the CMFCToolBar::m_Buttons CObList
// through its nodes (head +0x1190, tail +0x1198, count +0x11a0); OpenMFC keeps
// a toolbar's buttons in the mfccore side table, so every such walk runs over
// the exported GetCount()/GetButton() -- the same substitution
// featurepack/toolbar/CMFCToolBar.cpp makes.  "vslot 0xNNN" names a virtual
// call through the CMFCMenuBar vftable at 0x1802eef18 (mfc140u); where the
// slot's retail body is this class's own export, that export is called
// directly (DEVIATION for a client-derived override, which is not reached).
// ===========================================================================

// Symbol: ?BuildOrigItems@CMFCMenuBar@@MEAAHI@Z
extern "C" int MS_ABI impl__BuildOrigItems_CMFCMenuBar__MEAAHI_Z(CMFCMenuBar* pThis, unsigned int uiMenuResID) {
    if (!pThis) return FALSE;
    auto& originals = pThis->m_OrigButtons;
    while (!originals.IsEmpty()) delete originals.RemoveHead();
    auto* app = AfxGetApp();
    if (!app || !app->IsKindOf(RUNTIME_CLASS(CWinAppEx)) ||
        !static_cast<CWinAppEx*>(app)->IsResourceSmartUpdate()) return FALSE;
    std::unique_ptr<std::remove_pointer_t<HMENU>, decltype(&::DestroyMenu)> menu(
        LoadBarMenu(uiMenuResID), ::DestroyMenu);
    if (!menu) return FALSE;
    const int count = ::GetMenuItemCount(menu.get());
    for (int i = 0; i < count; ++i) {
        auto item = MenuItemButton(*pThis, menu.get(), i, true);
        if (!item) return FALSE;
        originals.AddTail(item.get());
        item.release();
    }
    return TRUE;
}

// Retail (RVA 0x8dc70, mfc140u), fully transcribed:
//     m_bHaveButtons = FALSE;                                          // +0x1398
//     for (node = m_Buttons.head; node; node = node->next) {
//         CMFCToolBarButton* p = node->data;
//         if (p->IsKindOf(RUNTIME_CLASS(CMFCToolBarMenuButtonsButton))) continue;   // 0x3188a0
//         if (p->IsKindOf(RUNTIME_CLASS(CMFCToolBarSystemMenuButton))) continue;    // 0x3b17a8
//         if (!p->m_bImage) continue;                                  // +0x10
//         if (p->GetImage() >= 0) { m_bHaveButtons = TRUE; break; }    // m_bUserButton ? m_iUserImage : m_iImage
//     }
//     return GetRowHeight();                                           // vslot 0x6b8 (tail jump)
// Symbol: ?CalcMaxButtonHeight@CMFCMenuBar@@UEAAHXZ
extern "C" int MS_ABI impl__CalcMaxButtonHeight_CMFCMenuBar__UEAAHXZ(CMFCMenuBar* pThis) {
    if (!pThis) return 0;
    pThis->m_bHaveButtons = FALSE;
    const CMFCToolBar* pBar = AsToolBar(pThis);
    const int nCount = impl__GetCount_CMFCToolBar__QEBAHXZ(pBar);
    for (int i = 0; i < nCount; ++i) {
        CMFCToolBarButton* p = impl__GetButton_CMFCToolBar__QEBAPEAVCMFCToolBarButton__H_Z(pBar, i);
        if (p == nullptr) continue;   // retail dereferences the node data unconditionally
        if (IsKindOfRT(p, impl__GetThisClass_CMFCToolBarMenuButtonsButton__SAPEAUCRuntimeClass__XZ())) continue;
        if (IsKindOfRT(p, impl__GetThisClass_CMFCToolBarSystemMenuButton__SAPEAUCRuntimeClass__XZ())) continue;
        if (!p->m_bImage) continue;
        if (p->GetImage() >= 0) {
            pThis->m_bHaveButtons = TRUE;
            break;
        }
    }
    return openmfc::detail::Virtual<215>(impl__GetRowHeight_CMFCMenuBar__UEBAHXZ)(pThis);   // vslot 0x6b8 = this class's GetRowHeight
}

// Retail (RVA 0x8daa0, mfc140u), fully transcribed:
//     CWindowDC dc(NULL);                                              // 0x2a3c20: ::GetWindowDC(NULL)
//     CDC dcMem;  dcMem.Attach(::CreateCompatibleDC(NULL));            // note: NULL, not dc
//     int cx = ::GetSystemMetrics(SM_CXMENUSIZE);                      // 0x36
//     int cy = ::GetSystemMetrics(SM_CXMENUSIZE);                      // 0x36 again (not SM_CYMENUSIZE)
//     CBitmap bmp;  bmp.Attach(::CreateCompatibleBitmap(dc.m_hDC, cx, cy));
//     CBitmap* pOld = dcMem.SelectObject(&bmp);                        // ::SelectObject + CGdiObject::FromHandle
//     CRect rect(0, 0, cx, cy);
//     ::DrawFrameControl(dcMem.m_hDC, &rect, DFC_CAPTION /*1*/, DFCS_ADJUSTRECT /*0x2000*/);
//     m_szSystemButton.cx = rect.right - rect.left;                    // +0x13a0
//     m_szSystemButton.cy = rect.bottom - rect.top;                    // +0x13a4
//     dcMem.SelectObject(pOld);
//     (bmp, dcMem and dc are destroyed: DeleteObject / DeleteDC / ReleaseDC)
// The MFC wrappers only carry the handles used here, so the body is written
// against the handles directly; the sequence of USER32/GDI32 calls and their
// arguments are the retail ones.  (The import slots resolve to
// CreateCompatibleDC, GetSystemMetrics, CreateCompatibleBitmap, SelectObject,
// DrawFrameControl and DeleteDC; ??0CWindowDC (0x2a3c20) is ::GetWindowDC on
// the NULL HWND plus CDC::Attach, and the CBitmap teardown at 0x1c6f0 is
// CGdiObject::DeleteObject.)  DEVIATION: the CWindowDC ctor raises
// AfxThrowResourceException when ::GetWindowDC fails; here the NULL DC simply
// flows into the GDI calls, which fail and leave m_szSystemButton at cx x cy.
// Symbol: ?CalcSysButtonSize@CMFCMenuBar@@IEAAXXZ
extern "C" void MS_ABI impl__CalcSysButtonSize_CMFCMenuBar__IEAAXXZ(CMFCMenuBar* pThis) {
    if (!pThis) return;
    HDC hScreenDC = ::GetWindowDC(nullptr);
    HDC hMemDC = ::CreateCompatibleDC(nullptr);
    const int cx = ::GetSystemMetrics(SM_CXMENUSIZE);
    const int cy = ::GetSystemMetrics(SM_CXMENUSIZE);
    HBITMAP hBmp = ::CreateCompatibleBitmap(hScreenDC, cx, cy);
    HGDIOBJ hOld = ::SelectObject(hMemDC, hBmp);

    RECT rect = { 0, 0, cx, cy };
    ::DrawFrameControl(hMemDC, &rect, DFC_CAPTION, DFCS_ADJUSTRECT);
    pThis->m_szSystemButton.cx = rect.right - rect.left;
    pThis->m_szSystemButton.cy = rect.bottom - rect.top;

    ::SelectObject(hMemDC, hOld);
    if (hBmp) ::DeleteObject(hBmp);
    if (hMemDC) ::DeleteDC(hMemDC);
    if (hScreenDC) ::ReleaseDC(nullptr, hScreenDC);
}

// Retail (RVA 0x8e0e0, mfc140u), fully transcribed:
//     m_nHelpComboID = uiID;  m_nHelpComboWidth = nComboBoxWidth;      // +0x1384, +0x1390
//     m_strHelpComboPrompt.SetString(lpszPrompt ? lpszPrompt : L"", wcslen(...));   // +0x13a8, 0x2e30
//     if (m_hWnd) { AdjustLayout();                                   // vslot 0x428
//                   ::RedrawWindow(m_hWnd, NULL, NULL, RDW_INVALIDATE|RDW_ERASE|RDW_UPDATENOW /*0x105*/); }
// (0x33d19c is the empty wide string.)  AdjustLayout goes to the exported
// CMFCToolBar body (DEVIATION for a derived override).
// Symbol: ?EnableHelpCombobox@CMFCMenuBar@@QEAAXIPEB_WH@Z
extern "C" void MS_ABI impl__EnableHelpCombobox_CMFCMenuBar__QEAAXIPEB_WH_Z(
    CMFCMenuBar* pThis, unsigned int uiID, const wchar_t* lpszPrompt, int nComboBoxWidth) {
    if (!pThis) return;
    pThis->m_nHelpComboID = uiID;
    pThis->m_nHelpComboWidth = nComboBoxWidth;
    pThis->m_strHelpComboPrompt = (lpszPrompt != nullptr ? lpszPrompt : L"");
    if (HWndOf(pThis) != nullptr) {
        openmfc::detail::Virtual<133>(impl__AdjustLayout_CMFCToolBar__UEAAXXZ)(AsToolBar(pThis));
        ::RedrawWindow(HWndOf(pThis), nullptr, nullptr, RDW_INVALIDATE | RDW_ERASE | RDW_UPDATENOW);
    }
}

// Retail (RVA 0x8d4c0, mfc140u), fully transcribed:
//     int iIndex = CMFCToolBar::FindDropIndex(point, rectDrag);       // 0x152a10
//     if (m_bMaximizeMode && iIndex >= 0) {                            // +0x1394
//         if (iIndex == 0 && m_hSysMenu != NULL) return -1;            // +0x1370
//         int nCount = m_Buttons.GetCount() - m_nSystemButtonsNum;     // +0x11a0, +0x1388
//         if (iIndex > nCount) {
//             iIndex = nCount;
//             if (m_nSystemButtonsNum > 0) {
//                 CMFCToolBarButton* p = GetButton(nCount - 1);        // 0x14fe00
//                 CPoint pt(p->m_rect.right, p->m_rect.top + (p->m_rect.bottom - p->m_rect.top) / 2);   // +0x68
//                 CMFCToolBar::FindDropIndex(pt, rectDrag);            // result discarded (only rectDrag is rewritten)
//             }
//         }
//     }
//     if (m_nHelpComboID != 0) {                                       // +0x1384
//         int iHelp = CommandToIndex(m_nHelpComboID, 0);               // 0x14eed0
//         if (iHelp >= 0 && iIndex > iHelp) iIndex = iHelp;
//     }
//     return iIndex;
// Symbol: ?FindDropIndex@CMFCMenuBar@@MEBAHVCPoint@@AEAVCRect@@@Z
extern "C" int MS_ABI impl__FindDropIndex_CMFCMenuBar__MEBAHVCPoint__AEAVCRect___Z(const CMFCMenuBar* pThis, long long point, CRect* pRectDrag) {
    if (!pThis) return -1;
    const CMFCToolBar* pBar = AsToolBar(pThis);
    int iIndex = impl__FindDropIndex_CMFCToolBar__MEBAHVCPoint__AEAVCRect___Z(pBar, UnpackPoint(point), pRectDrag);
    if (pThis->m_bMaximizeMode != 0 && iIndex >= 0) {
        if (iIndex == 0 && pThis->m_hSysMenu != nullptr) return -1;
        const int nSys = pThis->m_nSystemButtonsNum;
        const int nCount = impl__GetCount_CMFCToolBar__QEBAHXZ(pBar) - nSys;
        if (iIndex > nCount) {
            iIndex = nCount;
            if (nSys > 0) {
                CMFCToolBarButton* p = impl__GetButton_CMFCToolBar__QEBAPEAVCMFCToolBarButton__H_Z(pBar, nCount - 1);
                if (p != nullptr) {   // retail reads p->m_rect unconditionally
                    const CRect& r = p->m_rect;
                    const CPoint pt(r.right, r.top + (r.bottom - r.top) / 2);
                    (void)impl__FindDropIndex_CMFCToolBar__MEBAHVCPoint__AEAVCRect___Z(pBar, pt, pRectDrag);
                }
            }
        }
    }
    const unsigned int nHelpID = pThis->m_nHelpComboID;
    if (nHelpID != 0) {
        const int iHelp = impl__CommandToIndex_CMFCToolBar__QEBAHIH_Z(pBar, nHelpID, 0);
        if (iHelp >= 0 && iIndex > iHelp) iIndex = iHelp;
    }
    return iIndex;
}

// Retail (RVA 0x8d410, mfc140u), fully transcribed (static):
//     if (hMenu == NULL || nItemID == 0 || nItemID == (UINT)-1) return FALSE;   // `nItemID - 1 > 0xfffffffd`
//     CMenu* pMenu = CMenu::FromHandle(hMenu);  if (!pMenu) return FALSE;      // 0x2a80a0
//     int nCount = ::GetMenuItemCount(pMenu->m_hMenu);
//     for (int i = 0; i < nCount; i++) {
//         UINT uiID = ::GetMenuItemID(pMenu->m_hMenu, i);
//         if (uiID == nItemID) { pMenu->GetMenuString(i, strText, MF_BYPOSITION); return TRUE; }   // 0x2a81c0
//         if (uiID == (UINT)-1) {
//             CMenu* pSub = CMenu::FromHandle(::GetSubMenu(pMenu->m_hMenu, i));
//             if (!pSub) AfxThrowInvalidArgException();
//             if (FindMenuItemText(pSub->m_hMenu, nItemID, strText)) return TRUE;
//         }
//     }
//     return FALSE;
// The throw is kept as the exported AfxThrowInvalidArgException followed by an
// early return (the OpenMFC thunk does not unwind).
// Symbol: ?FindMenuItemText@CMFCMenuBar@@KAHPEAUHMENU__@@IAEAV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@@Z
extern "C" int MS_ABI impl__FindMenuItemText_CMFCMenuBar__KAHPEAUHMENU____IAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
    HMENU hMenu, unsigned int nItemID, CString* pStrText) {
    if (hMenu == nullptr || pStrText == nullptr) return FALSE;
    if (nItemID - 1u > 0xfffffffdu) return FALSE;   // nItemID == 0 || nItemID == (UINT)-1
    CMenu* pMenu = impl__FromHandle_CMenu__SAPEAV1_PEAUHMENU_____Z(hMenu);
    if (pMenu == nullptr) return FALSE;
    const int nCount = ::GetMenuItemCount(pMenu->m_hMenu);
    for (int i = 0; i < nCount; ++i) {
        const unsigned int uiID = ::GetMenuItemID(pMenu->m_hMenu, i);
        if (uiID == nItemID) {
            impl__GetMenuStringW_CMenu__QEBAHIAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__I_Z(
                pMenu, static_cast<unsigned int>(i), *pStrText, MF_BYPOSITION);
            return TRUE;
        }
        if (uiID == 0xffffffffu) {
            CMenu* pSub = impl__FromHandle_CMenu__SAPEAV1_PEAUHMENU_____Z(::GetSubMenu(pMenu->m_hMenu, i));
            if (pSub == nullptr) {
                impl__AfxThrowInvalidArgException__YAXXZ();
                return FALSE;
            }
            if (impl__FindMenuItemText_CMFCMenuBar__KAHPEAUHMENU____IAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
                    pSub->m_hMenu, nItemID, pStrText)) {
                return TRUE;
            }
        }
    }
    return FALSE;
}

// Retail (RVA 0x8e1e0, mfc140u), fully transcribed:
//     if (m_Buttons.Find(pButton) == NULL) return -1;                 // node walk from +0x1190
//     if (!IsFloating()) return -1;                                    // vslot 0x2f0 = `return m_bFloating` (+0x10d8, RVA 0x23a50)
//     // any wrapped button at all?  (walk; first p->m_bWrap != 0 wins) // +0x14
//     if (none) return -1;
//     int nRow = 0, nColumn = 0;
//     for (node = m_Buttons.head; node; node = node->next) {
//         CMFCToolBarButton* p = node->data;
//         if (p == pButton) {
//             if (p->m_bWrap) return 3;
//             if (nColumn == 0) return 4;
//             return nRow != 0 ? 1 : 2;                                // `neg; sbb; add 2`
//         }
//         if (p->m_bWrap) { nRow++; nColumn = 0; } else nColumn++;
//     }
//     return -1;
// IsFloating is read as the member the CMFCToolBar override returns.
// Symbol: ?GetFloatPopupDirection@CMFCMenuBar@@QEAAHPEAVCMFCToolBarMenuButton@@@Z
extern "C" int MS_ABI impl__GetFloatPopupDirection_CMFCMenuBar__QEAAHPEAVCMFCToolBarMenuButton___Z(CMFCMenuBar* pThis, CMFCToolBarMenuButton* pButton) {
    if (!pThis) return -1;
    const CMFCToolBar* pBar = AsToolBar(pThis);
    const int nCount = impl__GetCount_CMFCToolBar__QEBAHXZ(pBar);

    bool bFound = false;
    for (int i = 0; i < nCount; ++i) {
        if (impl__GetButton_CMFCToolBar__QEBAPEAVCMFCToolBarButton__H_Z(pBar, i) == pButton) { bFound = true; break; }
    }
    if (!bFound) return -1;
    if (pBar->m_bFloating == 0) return -1;

    bool bAnyWrap = false;
    for (int i = 0; i < nCount; ++i) {
        CMFCToolBarButton* p = impl__GetButton_CMFCToolBar__QEBAPEAVCMFCToolBarButton__H_Z(pBar, i);
        if (p != nullptr && p->m_bWrap != 0) { bAnyWrap = true; break; }
    }
    if (!bAnyWrap) return -1;

    int nRow = 0;
    int nColumn = 0;
    for (int i = 0; i < nCount; ++i) {
        CMFCToolBarButton* p = impl__GetButton_CMFCToolBar__QEBAPEAVCMFCToolBarButton__H_Z(pBar, i);
        if (p == pButton) {
            if (p->m_bWrap != 0) return 3;
            if (nColumn == 0) return 4;
            return nRow != 0 ? 1 : 2;
        }
        if (p != nullptr && p->m_bWrap != 0) {
            ++nRow;
            nColumn = 0;
        } else {
            ++nColumn;
        }
    }
    return -1;
}

// Retail (RVA 0x8e160, mfc140u), fully transcribed:
//     if (m_nHelpComboID == 0) return NULL;                            // +0x1384
//     int iIndex = CommandToIndex(m_nHelpComboID, 0);                  // 0x14eed0
//     if (iIndex <= 0) return NULL;                                    // `jle` -- index 0 is rejected too
//     CMFCToolBarButton* p = GetButton(iIndex);                        // 0x14fe00
//     return (p && p->IsKindOf(RUNTIME_CLASS(CMFCToolBarComboBoxButton))) ? p : NULL;   // 0x3b1658
// Symbol: ?GetHelpCombobox@CMFCMenuBar@@QEAAPEAVCMFCToolBarComboBoxButton@@XZ
extern "C" void* MS_ABI impl__GetHelpCombobox_CMFCMenuBar__QEAAPEAVCMFCToolBarComboBoxButton__XZ(CMFCMenuBar* pThis) {
    if (!pThis) return nullptr;
    const unsigned int nHelpID = pThis->m_nHelpComboID;
    if (nHelpID == 0) return nullptr;
    const CMFCToolBar* pBar = AsToolBar(pThis);
    const int iIndex = impl__CommandToIndex_CMFCToolBar__QEBAHIH_Z(pBar, nHelpID, 0);
    if (iIndex <= 0) return nullptr;
    CMFCToolBarButton* p = impl__GetButton_CMFCToolBar__QEBAPEAVCMFCToolBarButton__H_Z(pBar, iIndex);
    if (!IsKindOfRT(p, impl__GetThisClass_CMFCToolBarComboBoxButton__SAPEAUCRuntimeClass__XZ())) return nullptr;
    return p;
}

// Retail (RVA 0x8d260, mfc140u), fully transcribed:
//     int cy;
//     if (m_bHaveButtons)                                              // +0x1398
//         cy = GetButtonSize().cy;                                     // inline 0x239b4, see below
//     else
//         cy = (m_sizeMenuButton.cy > 0 ? m_sizeMenuButton.cy : m_sizeButton.cy) - 2;   // 0x3b1d0c / 0x3b1e3c
//     if (!afxGlobalData.<+0>) { Initialize(); <+0> = 1; }
//     int cyText = (GetCurrentAlignment() & CBRS_ORIENT_HORZ /*0xa000*/)   // vslot 0x338, 0xcdb0
//                      ? afxGlobalData.<+0x2a8> : afxGlobalData.<+0x2ac>;
//     if (cyText > cy) return cyText;    // retail recomputes both operands after the compare, same values
//     return cy;
// The afxtoolbar.h GetButtonSize inline (0x239b4) selects
//     m_bLocked ? (m_bLargeIconsAreEnbaled ? m_sizeCurButtonLocked : m_sizeButtonLocked)   // +0x10b8, +0x10bc, +0x1168, +0x1158
//               : (m_bLargeIconsAreEnbaled ? m_sizeCurButton : m_sizeButton)               // 0x3b1ee8, 0x3b1e38
// and adds CMFCVisualManager::GetButtonExtraBorder() only when
// IsButtonExtraSizeAvailable() (vslot 0x6c8) -- which in the CMFCMenuBar
// vftable is 0x71e0, `return 0` (afxmenubar.h: `return FALSE`), so for this
// class the inline reduces to the selection above and is reproduced exactly.
// Symbol: ?GetRowHeight@CMFCMenuBar@@UEBAHXZ
extern "C" int MS_ABI impl__GetRowHeight_CMFCMenuBar__UEBAHXZ(const CMFCMenuBar* pThis) {
    if (!pThis) return 0;
    const CMFCToolBar* pBar = AsToolBar(pThis);
    int cy;
    if (pThis->m_bHaveButtons != 0) {
        if (pBar->m_bLocked) {
            cy = static_cast<int>(pBar->m_bLargeIconsAreEnbaled ? pBar->m_sizeCurButtonLocked.cy : pBar->m_sizeButtonLocked.cy);
        } else {
            cy = static_cast<int>(pBar->m_bLargeIconsAreEnbaled ? impl__m_sizeCurButton_CMFCToolBar__1VCSize__A.cy
                                                                : impl__m_sizeButton_CMFCToolBar__1VCSize__A.cy);
        }
    } else {
        const long cyMenu = impl__m_sizeMenuButton_CMFCToolBar__1VCSize__A.cy;
        cy = static_cast<int>(cyMenu > 0 ? cyMenu : impl__m_sizeButton_CMFCToolBar__1VCSize__A.cy) - 2;
    }
    EnsureGlobalDataInitialized();
    const bool bHorz = (openmfc::detail::Virtual<103>(impl__GetCurrentAlignment_CBasePane__UEBAKXZ)(pBar) & kCbrsOrientHorz) != 0;
    const int cyText = GlobalDataInt(bHorz ? kGlobalDataTextHeightHorz : kGlobalDataTextHeightVert);
    return cyText > cy ? cyText : cy;
}

// Retail (RVA 0x8d6b0, mfc140u), fully transcribed:
//     if (!m_bMaximizeMode) return NULL;                               // +0x1394
//     if (bByCommand) {
//         for (node = m_Buttons.tail; node; node = node->prev) {       // +0x1198
//             CMFCToolBarButton* p = node->data;
//             if (!p || !p->IsKindOf(RUNTIME_CLASS(CMFCToolBarMenuButtonsButton))) return NULL;   // 0x3188a0
//             if (p->m_nID == uiBtn) return p;                         // +0x24
//         }
//         return NULL;
//     }
//     if ((int)uiBtn < 0 || (int)uiBtn >= m_nSystemButtonsNum) return NULL;   // +0x1388
//     CMFCToolBarButton* p = GetButton(m_Buttons.GetCount() - m_nSystemButtonsNum + uiBtn);   // +0x11a0, 0x14fe00
//     return (p && p->IsKindOf(RUNTIME_CLASS(CMFCToolBarMenuButtonsButton))) ? p : NULL;
// Symbol: ?GetSystemButton@CMFCMenuBar@@QEBAPEAVCMFCToolBarMenuButtonsButton@@IH@Z
extern "C" void* MS_ABI impl__GetSystemButton_CMFCMenuBar__QEBAPEAVCMFCToolBarMenuButtonsButton__IH_Z(const CMFCMenuBar* pThis, unsigned int uiBtn, int bByCommand) {
    if (!pThis) return nullptr;
    if (pThis->m_bMaximizeMode == 0) return nullptr;
    const CMFCToolBar* pBar = AsToolBar(pThis);
    const int nCount = impl__GetCount_CMFCToolBar__QEBAHXZ(pBar);
    CRuntimeClass* pMbbClass = impl__GetThisClass_CMFCToolBarMenuButtonsButton__SAPEAUCRuntimeClass__XZ();
    if (bByCommand != 0) {
        for (int i = nCount - 1; i >= 0; --i) {
            CMFCToolBarButton* p = impl__GetButton_CMFCToolBar__QEBAPEAVCMFCToolBarButton__H_Z(pBar, i);
            if (!IsKindOfRT(p, pMbbClass)) return nullptr;
            if (p->m_nID == uiBtn) return p;
        }
        return nullptr;
    }
    const int nSys = pThis->m_nSystemButtonsNum;
    if (static_cast<int>(uiBtn) < 0 || static_cast<int>(uiBtn) >= nSys) return nullptr;
    CMFCToolBarButton* p = impl__GetButton_CMFCToolBar__QEBAPEAVCMFCToolBarButton__H_Z(pBar, nCount - nSys + static_cast<int>(uiBtn));
    if (!IsKindOfRT(p, pMbbClass)) return nullptr;
    return p;
}

// Retail (RVA 0x8d660, mfc140u), fully transcribed:
//     if (!m_bMaximizeMode || m_Buttons.GetCount() == 0) return NULL;   // +0x1394, +0x11a0
//     CMFCToolBarButton* p = m_Buttons.GetHead();                      // +0x1190 -> node->data
//     return (p && p->IsKindOf(RUNTIME_CLASS(CMFCToolBarSystemMenuButton))) ? p : NULL;   // 0x3b17a8
// Symbol: ?GetSystemMenu@CMFCMenuBar@@QEBAPEAVCMFCToolBarSystemMenuButton@@XZ
extern "C" void* MS_ABI impl__GetSystemMenu_CMFCMenuBar__QEBAPEAVCMFCToolBarSystemMenuButton__XZ(const CMFCMenuBar* pThis) {
    if (!pThis) return nullptr;
    if (pThis->m_bMaximizeMode == 0) return nullptr;
    const CMFCToolBar* pBar = AsToolBar(pThis);
    if (impl__GetCount_CMFCToolBar__QEBAHXZ(pBar) == 0) return nullptr;
    CMFCToolBarButton* p = impl__GetButton_CMFCToolBar__QEBAPEAVCMFCToolBarButton__H_Z(pBar, 0);
    if (!IsKindOfRT(p, impl__GetThisClass_CMFCToolBarSystemMenuButton__SAPEAUCRuntimeClass__XZ())) return nullptr;
    return p;
}

// Retail (RVA 0x8e0b0, mfc140u), fully transcribed:
//     if (m_bMenuMode) return TRUE;                                    // +0x10ec
//     return pButton->IsKindOf(RUNTIME_CLASS(CMFCToolBarMenuButton));  // 0x3b1748
// Symbol: ?IsPureMenuButton@CMFCMenuBar@@MEBAHPEAVCMFCToolBarButton@@@Z
extern "C" int MS_ABI impl__IsPureMenuButton_CMFCMenuBar__MEBAHPEAVCMFCToolBarButton___Z(const CMFCMenuBar* pThis, CMFCToolBarButton* pButton) {
    if (!pThis) return FALSE;
    if (AsToolBar(pThis)->m_bMenuMode != 0) return TRUE;
    return IsKindOfRT(pButton, impl__GetThisClass_CMFCToolBarMenuButton__SAPEAUCRuntimeClass__XZ()) ? TRUE : FALSE;
}

namespace {
template<typename Callback> void ForEachDocumentMenu(Callback callback) {
    auto* app = AfxGetApp();
    if (!app) return;
    void* pos = impl__GetFirstDocTemplatePosition_CWinApp__QEBAPEAU__POSITION__XZ(app);
    while (pos) {
        auto* doc = impl__GetNextDocTemplate_CWinApp__QEBAPEAVCDocTemplate__AEAPEAU__POSITION___Z(app, &pos);
        if (!IsKindOfRT(doc, impl__GetThisClass_CMultiDocTemplate__SAPEAUCRuntimeClass__XZ())) continue;
        auto& multi = *static_cast<CMultiDocTemplate*>(doc);
        if (multi.m_hMenuShared && ::IsMenu(multi.m_hMenuShared)) callback(multi);
    }
}

// Save and load both walk the document templates, using the template resource
// ID to distinguish their toolbar profiles. ID zero identifies the default bar.
BOOL TransferMenuState(CMFCMenuBar& bar, const wchar_t* name, int index, bool save) {
    const CString profile = SettingsPath(L"MenuBar", name);
    auto& hash = impl__afxMenuHash__3VCMenuHash__A;
    const BOOL wasMaximized = bar.m_bMaximizeMode;
    if (wasMaximized)
        impl__SetMaximizeMode_CMFCMenuBar__QEAAXHPEAVCWnd__H_Z(&bar, FALSE, nullptr, FALSE);
    HMENU active = bar.m_hMenu;
    if (save && active) hash.SaveMenuBar(active, &bar);
    auto transfer = [&](HMENU menu, UINT resource, bool isDefault) {
        if (!menu) return;
        const UINT id = isDefault ? 0 : resource;
        if (save && !hash.LoadMenuBar(menu, &bar)) return;
        openmfc::detail::sdk::Callback(&bar, 0x880, impl__BuildOrigItems_CMFCMenuBar__MEAAHI_Z)(&bar, resource);
        if (save) {
            impl__SaveState_CMFCToolBar__UEAAHPEB_WHI_Z(&bar, profile.GetString(), index, id);
            return;
        }

        bar.m_bResourceWasChanged = FALSE;
        if (!impl__LoadState_CMFCToolBar__UEAAHPEB_WHI_Z(&bar, profile.GetString(), index, id) ||
            bar.m_bResourceWasChanged) {
            // The currently displayed buttons belong to another template.
            // Avoid writing that list back to the old menu in CreateFromMenu.
            bar.m_hMenu = nullptr;
            openmfc::detail::frame::SetMenuBarContents(&bar, menu, isDefault, FALSE);
            if (HWND owner = OwnerHwnd(&bar)) {
                if (!resource) resource = static_cast<UINT>(::SendMessageW(owner, 0x366, 0, 0));
                ::SendMessageW(owner, impl__AFX_WM_RESETMENU__3IA, resource, 0);
            }
        }
        hash.SaveMenuBar(menu, &bar);
    };
    if (bar.m_bAutoDocMenus) {
        ForEachDocumentMenu([&](CMultiDocTemplate& doc) {
            transfer(doc.m_hMenuShared, doc.m_nIDResource, false);
        });
    }
    transfer(bar.m_hDefaultMenu, bar.m_uiDefMenuResId, true);
    bar.m_hMenu = active;
    const BOOL restored = active && hash.LoadMenuBar(active, &bar);
    if (wasMaximized)
        impl__RestoreMaximizeMode_CMFCMenuBar__IEAAXH_Z(&bar, restored);
    RefreshMenuBar(bar, restored && !wasMaximized);
    return TRUE;
}
} // namespace

// Symbol: ?LoadState@CMFCMenuBar@@UEAAHPEB_WHI@Z
extern "C" int MS_ABI impl__LoadState_CMFCMenuBar__UEAAHPEB_WHI_Z(CMFCMenuBar* pThis, const wchar_t* lpszProfileName, int nIndex, unsigned int uiID) {
    // The menu resource, rather than uiID, determines the profile key.
    return pThis && TransferMenuState(*pThis, lpszProfileName, nIndex, false);
}

// Retail (RVA 0x8d580, mfc140u), fully transcribed:
//     CMFCToolBar::OnChangeHot(iHot);                                  // 0x1576f0
//     ::KillTimer(m_hWnd, 0xec12);
//     if (GetDroppedDownMenu(NULL) == NULL)                            // 0x157f30
//         m_bShowAllCommands = FALSE;                                  // 0x3be254
//     else
//         ::SetTimer(m_hWnd, 0xec12, 5000, NULL);
//     if (!afxGlobalData.<+0>) { Initialize(); <+0> = 1; }
//     if (afxGlobalData.<+0x278>) AccNotifyObjectFocusEvent(m_iHighlighted);   // vslot 0x4c8, +0x1138
// (The import slots resolve to KillTimer and SetTimer.)  AccNotifyObjectFocusEvent
// goes to the exported CMFCToolBar body; OpenMFC's afxGlobalData is a zeroed
// block, so the +0x278 gate is closed today exactly as it would be in retail
// with no accessibility client.
// Symbol: ?OnChangeHot@CMFCMenuBar@@UEAAXH@Z
extern "C" void MS_ABI impl__OnChangeHot_CMFCMenuBar__UEAAXH_Z(CMFCMenuBar* pThis, int iHot) {
    if (!pThis) return;
    CMFCToolBar* pBar = AsToolBar(pThis);
    impl__OnChangeHot_CMFCToolBar__UEAAXH_Z(pBar, iHot);
    ::KillTimer(HWndOf(pThis), kTimerShowAllCommands);
    if (impl__GetDroppedDownMenu_CMFCToolBar__QEBAPEAVCMFCToolBarMenuButton__PEAH_Z(pBar, nullptr) == nullptr) {
        impl__m_bShowAllCommands_CMFCMenuBar__1HA = FALSE;
    } else {
        ::SetTimer(HWndOf(pThis), kTimerShowAllCommands, 5000, nullptr);
    }
    EnsureGlobalDataInitialized();
    if (GlobalDataInt(kGlobalDataAccessibility) != 0) {
        openmfc::detail::Virtual<153>(impl__AccNotifyObjectFocusEvent_CMFCToolBar__MEAAXH_Z)(pBar, pBar->m_iHighlighted);
    }
}

// Retail (RVA 0x8c080, mfc140u), fully decoded:
//     if (CMFCToolBar::OnCreate(lpCreateStruct) == -1) return -1;      // 0x151ff0
//     CFrameImpl* pImpl = NULL;
//     if (m_pParentWnd && m_pParentWnd->IsKindOf(RUNTIME_CLASS(CMDIFrameWndEx)))       pImpl = m_pParentWnd + 0x590;   // 0x2ee478
//     else if (m_pParentWnd && m_pParentWnd->IsKindOf(RUNTIME_CLASS(CFrameWndEx)))     pImpl = m_pParentWnd + 0x1f0;   // 0x2e9210
//     else { CFrameWnd* p = GetParentFrame(); if (p && p->IsKindOf(RUNTIME_CLASS(COleIPFrameWndEx))) pImpl = p + 0x298; }   // 0x2f1780
//     if (pImpl) pImpl->SetMenuBar(this);                              // 0x63650 = ?SetMenuBar@CFrameImpl@@
//     CString str;
//     if (!str.LoadString(AfxFindStringResourceHandle(IDS_AFXBARRES_MENU_BAR_TITLE), IDS_AFXBARRES_MENU_BAR_TITLE))   // 0x3e86
//         AfxThrowInvalidArgException();
//     SetWindowText(str);                                              // 0x2a9790
//     SetPaneStyle(GetPaneStyle() | CBRS_TOOLTIPS);                    // vslots 0x390 / 0x3d8 = m_dwStyle (+0x104) get/set
//     CalcSysButtonSize();                                             // 0x8daa0
//     return 0;
// Symbol: ?OnCreate@CMFCMenuBar@@IEAAHPEAUtagCREATESTRUCTW@@@Z
extern "C" int MS_ABI impl__OnCreate_CMFCMenuBar__IEAAHPEAUtagCREATESTRUCTW___Z(CMFCMenuBar* pThis, LPCREATESTRUCTW lpCreateStruct) {
    if (!pThis) return -1;
    if (impl__OnCreate_CMFCToolBar__IEAAHPEAUtagCREATESTRUCTW___Z(AsToolBar(pThis), lpCreateStruct) == -1) return -1;

    openmfc::detail::frame::AttachMenuBar(pThis->m_pParentWnd, pThis);

    CString str;
    HINSTANCE hInst = static_cast<HINSTANCE>(impl__AfxFindStringResourceHandle__YAPEAUHINSTANCE____I_Z(kIdsMenuBarTitle));
    if (hInst == nullptr ||
        !impl__LoadStringW___CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__QEAAHPEAUHINSTANCE____I_Z(&str, hInst, kIdsMenuBarTitle)) {
        impl__AfxThrowInvalidArgException__YAXXZ();
        return -1;
    }
    impl__SetWindowTextW_CWnd__QEAAXPEB_W_Z(AsWnd(pThis), static_cast<const wchar_t*>(str));
    pThis->m_dwStyle |= kCbrsToolTips;
    impl__CalcSysButtonSize_CMFCMenuBar__IEAAXXZ(pThis);
    return 0;
}

// Retail (RVA 0x8d920, mfc140u), fully transcribed:
//     int iHit = HitTest(point);                                       // vslot 0x730, 0x150390
//     BOOL bSysMenu = FALSE;
//     if (iHit >= 0) { p = GetButton(iHit); bSysMenu = p && p->IsKindOf(RUNTIME_CLASS(CMFCToolBarSystemMenuButton)); }   // 0x3b17a8
//     CMFCToolBar::OnLButtonDblClk(nFlags, point);                     // 0x1560c0
//     if (bSysMenu) return;
//     if (m_bShowAllCommands || !m_bRecentlyUsedMenus ||               // 0x3be254, 0x3b1b08
//         !m_UsageCount.HasEnoughInformation() ||                      // inline: 0x3b2010 (m_nTotalCount) < m_nStartCount (0x3be1ac), unsigned
//         m_bCustomizeMode) return;                                    // 0x3be35c
//     iHit = HitTest(point);  if (iHit < 0) return;
//     CMFCToolBarButton* pBtn = GetButton(iHit);
//     if (!pBtn || !pBtn->IsKindOf(RUNTIME_CLASS(CMFCToolBarMenuButton))) return;   // 0x3b1748
//     if (pBtn->IsKindOf(RUNTIME_CLASS(CMFCToolBarSystemMenuButton))) return;
//     m_bShowAllCommands = TRUE;
//     pBtn->OnCancelMode();                                            // button vslot 0xc0
//     if (pBtn->m_nStyle & TBBS_DISABLED) return;                      // +0x28, 0x40000
//     if (!pBtn->OnClick(this, FALSE)) return;                         // button vslot 0x50
//     OnChangeHot(iHit);                                               // vslot 0x770
//     InvalidateButton(iHit);                                          // 0x14fe50
//     ::UpdateWindow(m_hWnd);
// Symbol: ?OnLButtonDblClk@CMFCMenuBar@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonDblClk_CMFCMenuBar__IEAAXIVCPoint___Z(CMFCMenuBar* pThis, unsigned int nFlags, long long point) {
    if (!pThis) return;
    CMFCToolBar* pBar = AsToolBar(pThis);
    const CPoint pt = UnpackPoint(point);

    int iHit = openmfc::detail::Virtual<230>(impl__HitTest_CMFCToolBar__UEAAHVCPoint___Z)(pBar, pt);
    bool bSysMenu = false;
    if (iHit >= 0) {
        CMFCToolBarButton* p = impl__GetButton_CMFCToolBar__QEBAPEAVCMFCToolBarButton__H_Z(pBar, iHit);
        bSysMenu = IsKindOfRT(p, impl__GetThisClass_CMFCToolBarSystemMenuButton__SAPEAUCRuntimeClass__XZ()) != 0;
    }
    impl__OnLButtonDblClk_CMFCToolBar__IEAAXIVCPoint___Z(pBar, nFlags, pt);
    if (bSysMenu) return;
    if (impl__m_bShowAllCommands_CMFCMenuBar__1HA != 0) return;
    if (impl__m_bRecentlyUsedMenus_CMFCMenuBar__1HA == 0) return;
    if (!impl__HasEnoughInformation_CMFCCmdUsageCount__QEBAHXZ(impl__m_UsageCount_CMFCToolBar__1VCMFCCmdUsageCount__A)) return;
    if (impl__m_bCustomizeMode_CMFCToolBar__1HA != 0) return;

    iHit = openmfc::detail::Virtual<230>(impl__HitTest_CMFCToolBar__UEAAHVCPoint___Z)(pBar, pt);
    if (iHit < 0) return;
    CMFCToolBarButton* pBtn = impl__GetButton_CMFCToolBar__QEBAPEAVCMFCToolBarButton__H_Z(pBar, iHit);
    if (!IsKindOfRT(pBtn, impl__GetThisClass_CMFCToolBarMenuButton__SAPEAUCRuntimeClass__XZ())) return;
    if (IsKindOfRT(pBtn, impl__GetThisClass_CMFCToolBarSystemMenuButton__SAPEAUCRuntimeClass__XZ())) return;

    impl__m_bShowAllCommands_CMFCMenuBar__1HA = TRUE;
    CMFCToolBarMenuButton* pMenuBtn = static_cast<CMFCToolBarMenuButton*>(pBtn);
    openmfc::detail::Virtual<24>(impl__OnCancelMode_CMFCToolBarMenuButton__UEAAXXZ)(pMenuBtn);                     // button vslot 0xc0
    if (pBtn->m_nStyle & kTbbsDisabled) return;
    if (!openmfc::detail::Virtual<10>(impl__OnClick_CMFCToolBarMenuButton__UEAAHPEAVCWnd__H_Z)(pMenuBtn, AsWnd(pThis), FALSE)) return;   // button vslot 0x50
    openmfc::detail::Virtual<238>(impl__OnChangeHot_CMFCMenuBar__UEAAXH_Z)(pThis, iHit);                            // vslot 0x770
    impl__InvalidateButton_CMFCToolBar__QEAAPEAVCMFCToolBarButton__H_Z(pBar, iHit);
    ::UpdateWindow(HWndOf(pThis));
}

// Retail (RVA 0x8c9d0, mfc140u), fully transcribed:
//     if (HitTest(point) < 0) GetDroppedDownMenu(NULL);               // vslot 0x730; the result is discarded
//     CMFCToolBar::OnLButtonDown(nFlags, point);                       // 0x150410 (tail jump)
// Symbol: ?OnLButtonDown@CMFCMenuBar@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonDown_CMFCMenuBar__IEAAXIVCPoint___Z(CMFCMenuBar* pThis, unsigned int nFlags, long long point) {
    if (!pThis) return;
    CMFCToolBar* pBar = AsToolBar(pThis);
    const CPoint pt = UnpackPoint(point);
    if (openmfc::detail::Virtual<230>(impl__HitTest_CMFCToolBar__UEAAHVCPoint___Z)(pBar, pt) < 0) {
        (void)impl__GetDroppedDownMenu_CMFCToolBar__QEBAPEAVCMFCToolBarMenuButton__PEAH_Z(pBar, nullptr);
    }
    impl__OnLButtonDown_CMFCToolBar__IEAAXIVCPoint___Z(pBar, nFlags, pt);
}

// Retail (RVA 0x8bf50, mfc140u), fully transcribed:
//     if (!pButton || !pButton->IsKindOf(RUNTIME_CLASS(CMFCToolBarMenuButtonsButton))) return FALSE;   // 0x3188a0
//     UINT uiCmd = pButton->m_uiSystemCommand;                         // +0x88
//     if (((uiCmd - SC_MINIMIZE) & ~0x140) == 0 && uiCmd != 0xf160)    // i.e. SC_MINIMIZE, SC_CLOSE or SC_RESTORE
//     {
//         if (m_pParentWnd && m_pParentWnd->IsKindOf(RUNTIME_CLASS(CMDIFrameWnd))) {   // +0x1358, 0x33c180
//             CMDIChildWnd* pChild = ((CMDIFrameWnd*)m_pParentWnd)->MDIGetActive(NULL);  // 0x2a6ad0
//             ::SendMessage(pChild->m_hWnd, WM_SYSCOMMAND, uiCmd, 0);   // no NULL test in retail
//         } else {
//             ::MessageBeep((UINT)-1);
//         }
//     }
//     return TRUE;
// (The import slots resolve to SendMessageW and MessageBeep.)  DEVIATION: a
// NULL active child is skipped.
// Symbol: ?OnSendCommand@CMFCMenuBar@@UEAAHPEBVCMFCToolBarButton@@@Z
extern "C" int MS_ABI impl__OnSendCommand_CMFCMenuBar__UEAAHPEBVCMFCToolBarButton___Z(CMFCMenuBar* pThis, const CMFCToolBarButton* pButton) {
    if (!pThis) return FALSE;
    if (!IsKindOfRT(pButton, impl__GetThisClass_CMFCToolBarMenuButtonsButton__SAPEAUCRuntimeClass__XZ())) return FALSE;
    const UINT uiCmd = static_cast<const CMFCToolBarMenuButtonsButton*>(pButton)->m_uiSystemCommand;
    if (((uiCmd - SC_MINIMIZE) & 0xfffffebfu) == 0 && uiCmd != 0xf160u) {
        CWnd* pParent = pThis->m_pParentWnd;
        if (IsKindOfRT(pParent, impl__GetThisClass_CMDIFrameWnd__SAPEAUCRuntimeClass__XZ())) {
            CMDIChildWnd* pChild = impl__MDIGetActive_CMDIFrameWnd__QEBAPEAVCMDIChildWnd__PEAH_Z(static_cast<CMDIFrameWnd*>(pParent), nullptr);
            if (pChild != nullptr) {
                ::SendMessage(HWndOf(pChild), WM_SYSCOMMAND, uiCmd, 0);
            }
        } else {
            ::MessageBeep(static_cast<UINT>(-1));
        }
    }
    return TRUE;
}

// Retail (RVA 0x8d370, mfc140u), fully transcribed:
//     CString strText;
//     if (FindMenuItemText(m_hMenu, pButton->m_nID, strText)) {        // +0x1360, +0x24, 0x8d410
//         pButton->m_strText = strText;                                // +0x38, CSimpleStringT::operator=
//         return TRUE;
//     }
//     return CMFCToolBar::OnSetDefaultButtonText(pButton);             // 0x1572f0
// Symbol: ?OnSetDefaultButtonText@CMFCMenuBar@@UEAAHPEAVCMFCToolBarButton@@@Z
extern "C" int MS_ABI impl__OnSetDefaultButtonText_CMFCMenuBar__UEAAHPEAVCMFCToolBarButton___Z(CMFCMenuBar* pThis, CMFCToolBarButton* pButton) {
    if (!pThis || !pButton) return FALSE;
    CString strText;
    if (impl__FindMenuItemText_CMFCMenuBar__KAHPEAUHMENU____IAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
            pThis->m_hMenu, pButton->m_nID, &strText)) {
        pButton->m_strText = strText;
        return TRUE;
    }
    return impl__OnSetDefaultButtonText_CMFCToolBar__UEAAHPEAVCMFCToolBarButton___Z(AsToolBar(pThis), pButton);
}

// Retail (RVA 0x8d130, mfc140u), fully transcribed:
//     CMFCToolBar::OnSetFocus(pOldWnd);                                // 0x158660
//     if (GetDroppedDownMenu(NULL) != NULL) return;                    // 0x157f30
//     CWnd* pOwner = CWnd::FromHandle(m_hWndOwner ? m_hWndOwner : ::GetParent(m_hWnd));   // +0xa0, 0x28ad70
//     ::SendMessage(pOwner->m_hWnd, WM_SETMESSAGESTRING /*0x362*/, AFX_IDS_IDLEMESSAGE /*0xe001*/, 0);
//     int iFirst = (GetSystemMenu() != NULL) ? 1 : 0;                  // 0x8d660
//     if (m_iHighlighted < 0 && iFirst < m_Buttons.GetCount()) {       // +0x1138, +0x11a0
//         m_iHighlighted = iFirst;
//         InvalidateButton(iFirst);                                    // 0x14fe50
//     }
// (The import slots resolve to GetParent and SendMessageW.)  A NULL FromHandle
// result is skipped rather than dereferenced (retail's FromHandle never
// returns NULL for a valid HWND); OwnerHwnd carries the m_hWndOwner deviation.
// Symbol: ?OnSetFocus@CMFCMenuBar@@IEAAXPEAVCWnd@@@Z
extern "C" void MS_ABI impl__OnSetFocus_CMFCMenuBar__IEAAXPEAVCWnd___Z(CMFCMenuBar* pThis, CWnd* pOldWnd) {
    if (!pThis) return;
    CMFCToolBar* pBar = AsToolBar(pThis);
    impl__OnSetFocus_CMFCToolBar__IEAAXPEAVCWnd___Z(pBar, pOldWnd);
    if (impl__GetDroppedDownMenu_CMFCToolBar__QEBAPEAVCMFCToolBarMenuButton__PEAH_Z(pBar, nullptr) != nullptr) return;

    CWnd* pOwner = impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(OwnerHwnd(pThis));
    if (pOwner != nullptr) {
        ::SendMessage(HWndOf(pOwner), kWmSetMessageString, kAfxIdsIdleMessage, 0);
    }
    const int iFirst = (impl__GetSystemMenu_CMFCMenuBar__QEBAPEAVCMFCToolBarSystemMenuButton__XZ(pThis) != nullptr) ? 1 : 0;
    if (pBar->m_iHighlighted < 0 && iFirst < impl__GetCount_CMFCToolBar__QEBAHXZ(pBar)) {
        pBar->m_iHighlighted = iFirst;
        impl__InvalidateButton_CMFCToolBar__QEAAPEAVCMFCToolBarButton__H_Z(pBar, iFirst);
    }
}

// Retail (RVA 0x8dc30, mfc140u), fully transcribed:
//     CMFCToolBar::OnSettingChange(uFlags, lpszSection);               // 0x159620
//     CalcSysButtonSize();                                             // 0x8daa0
//     ::InvalidateRect(m_hWnd, NULL, TRUE);
//     ::UpdateWindow(m_hWnd);                                          // tail jump
// Symbol: ?OnSettingChange@CMFCMenuBar@@IEAAXIPEB_W@Z
extern "C" void MS_ABI impl__OnSettingChange_CMFCMenuBar__IEAAXIPEB_W_Z(CMFCMenuBar* pThis, unsigned int uFlags, const wchar_t* lpszSection) {
    if (!pThis) return;
    impl__OnSettingChange_CMFCToolBar__IEAAXIPEB_W_Z(AsToolBar(pThis), uFlags, lpszSection);
    impl__CalcSysButtonSize_CMFCMenuBar__IEAAXXZ(pThis);
    ::InvalidateRect(HWndOf(pThis), nullptr, TRUE);
    ::UpdateWindow(HWndOf(pThis));
}

// Symbol: ?OnTimer@CMFCMenuBar@@IEAAX_K@Z
extern "C" void MS_ABI impl__OnTimer_CMFCMenuBar__IEAAX_K_Z(CMFCMenuBar* pThis, unsigned __int64 nIDEvent) {
    if (!pThis) return;
    if (nIDEvent == kTimerShowAllCommands) {
        POINT cursor{};
        auto* button = impl__GetDroppedDownMenu_CMFCToolBar__QEBAPEAVCMFCToolBarMenuButton__PEAH_Z(pThis, nullptr);
        auto* popup = button ? button->GetOpenPopup() : nullptr;
        if (popup && !popup->m_wndMenuBar.m_bAreAllCommandsShown &&
            ::GetCursorPos(&cursor) && ::ScreenToClient(pThis->GetSafeHwnd(), &cursor) &&
            ::PtInRect(button->m_rect, cursor))
            impl__ShowAllCommands_CMFCPopupMenu__QEAAXXZ(popup);
        ::KillTimer(pThis->GetSafeHwnd(), kTimerShowAllCommands);
    }
    (void)impl__Default_CWnd__IEAA_JXZ(pThis);
}

// Retail (RVA 0x8c000, mfc140u), fully transcribed:
//     int iHit = HitTest(point);                                       // vslot 0x730
//     if (iHit != -1) {
//         CMFCToolBarButton* p = GetButton(iHit);                      // 0x14fe00
//         if (p == NULL || p->IsKindOf(RUNTIME_CLASS(CMFCToolBarMenuButton))) return -1;   // 0x3b1748
//     }
//     return CMFCToolBar::OnToolHitTest(point, pTI);                   // 0x14ff80
// (menu buttons never get a tooltip.)
// Symbol: ?OnToolHitTest@CMFCMenuBar@@UEBA_JVCPoint@@PEAUtagTOOLINFOW@@@Z
extern "C" __int64 MS_ABI impl__OnToolHitTest_CMFCMenuBar__UEBA_JVCPoint__PEAUtagTOOLINFOW___Z(const CMFCMenuBar* pThis, long long point, TOOLINFOW* pTI) {
    if (!pThis) return -1;
    const CMFCToolBar* pBar = AsToolBar(pThis);
    const CPoint pt = UnpackPoint(point);
    const int iHit = openmfc::detail::Virtual<230>(impl__HitTest_CMFCToolBar__UEAAHVCPoint___Z)(const_cast<CMFCToolBar*>(pBar), pt);
    if (iHit != -1) {
        CMFCToolBarButton* p = impl__GetButton_CMFCToolBar__QEBAPEAVCMFCToolBarButton__H_Z(pBar, iHit);
        if (p == nullptr || IsKindOfRT(p, impl__GetThisClass_CMFCToolBarMenuButton__SAPEAUCRuntimeClass__XZ())) return -1;
    }
    return impl__OnToolHitTest_CMFCToolBar__MEBA_JVCPoint__PEAUtagTOOLINFOW___Z(pBar, pt, pTI);
}

// Retail (RVA 0x8cf20, mfc140u), fully transcribed:
//     if (pMsg->message == WM_KEYDOWN) {
//         if (GetDroppedDownMenu(NULL)) return CBasePane::PreTranslateMessage(pMsg);   // 0x157f30, 0xcb30
//         int nCount = m_Buttons.GetCount();                           // +0x11a0
//         if (m_bMaximizeMode) nCount -= m_nSystemButtonsNum;          // +0x1394, +0x1388
//         int iHot = m_iHighlighted;                                   // +0x1138
//         if (iHot >= 0 && iHot < nCount) {
//             UINT nChar = (UINT)pMsg->wParam;
//             if (nChar == VK_TAB) nChar = (::GetKeyState(VK_SHIFT) & 0x80) ? VK_LEFT : VK_RIGHT;
//             BOOL bRTL = GetExStyle() & WS_EX_LAYOUTRTL;              // 0x2a96c0, bit 22
//             if (bRTL && nChar == VK_LEFT)  goto right;               // the two arrows swap under RTL
//             if (bRTL && nChar == VK_RIGHT) goto left;
//             switch (nChar) {
//             case VK_RETURN: if (!DropDownMenu(GetButton(iHot)))      // 0x157e10
//                                 ProcessCommand(GetButton(iHot));     // 0x157eb0 (not exported)
//                             return TRUE;
//             case VK_ESCAPE: Deactivate(); RestoreFocus();            // vslots 0x6d0 / 0x6d8
//                             m_bShowAllCommands = FALSE; break;       // 0x3be254
//             case VK_LEFT:  left:  if (--m_iHighlighted < 0) m_iHighlighted = nCount - 1;  goto redraw;
//             case VK_RIGHT: right: if (++m_iHighlighted >= nCount) m_iHighlighted = 0;
//                            redraw: InvalidateButton(iHot); InvalidateButton(m_iHighlighted);   // 0x14fe50
//                                    ::UpdateWindow(m_hWnd);
//                                    AccNotifyObjectFocusEvent(m_iHighlighted);   // vslot 0x4c8
//                                    break;
//             case VK_DOWN:  DropDownMenu(GetButton(iHot)); return TRUE;
//             default:       if (TranslateChar(nChar)) return TRUE;    // vslot 0x738
//             }
//         }
//     }
//     return CMFCToolBar::PreTranslateMessage(pMsg);                   // 0x154940
namespace {
// A menu that opens by a key starts with its first item.
void SelectFirstItem() {
    if (const auto* popup = CMFCPopupMenu::GetSafeActivePopupMenu()) ::SendMessageW(popup->GetSafeHwnd(), WM_KEYDOWN, VK_HOME, 0);
}
}

// Symbol: ?PreTranslateMessage@CMFCMenuBar@@UEAAHPEAUtagMSG@@@Z
extern "C" int MS_ABI impl__PreTranslateMessage_CMFCMenuBar__UEAAHPEAUtagMSG___Z(CMFCMenuBar* pThis, MSG* pMsg) {
    if (!pThis || !pMsg) return FALSE;
    CMFCToolBar* pBar = AsToolBar(pThis);
    if (pMsg->message == WM_KEYDOWN) {
        if (impl__GetDroppedDownMenu_CMFCToolBar__QEBAPEAVCMFCToolBarMenuButton__PEAH_Z(pBar, nullptr) != nullptr) {
            return impl__PreTranslateMessage_CBasePane__UEAAHPEAUtagMSG___Z(static_cast<CBasePane*>(pBar), pMsg);
        }
        int nCount = impl__GetCount_CMFCToolBar__QEBAHXZ(pBar);
        if (pThis->m_bMaximizeMode != 0) nCount -= pThis->m_nSystemButtonsNum;
        const int iHot = pBar->m_iHighlighted;
        if (iHot >= 0 && iHot < nCount) {
            unsigned int nChar = static_cast<unsigned int>(pMsg->wParam);
            if (nChar == VK_TAB) {
                nChar = (::GetKeyState(VK_SHIFT) & 0x80) ? VK_LEFT : VK_RIGHT;
            }
            const bool bRTL = (impl__GetExStyle_CWnd__QEBAKXZ(AsWnd(pThis)) & WS_EX_LAYOUTRTL) != 0;
            bool bMoveLeft = false;
            bool bMoveRight = false;
            if (bRTL && nChar == VK_LEFT)       bMoveRight = true;
            else if (bRTL && nChar == VK_RIGHT) bMoveLeft = true;
            else if (nChar == VK_LEFT)          bMoveLeft = true;
            else if (nChar == VK_RIGHT)         bMoveRight = true;

            if (bMoveLeft || bMoveRight) {
                if (bMoveLeft) {
                    if (--pBar->m_iHighlighted < 0) pBar->m_iHighlighted = nCount - 1;
                } else {
                    if (++pBar->m_iHighlighted >= nCount) pBar->m_iHighlighted = 0;
                }
                impl__InvalidateButton_CMFCToolBar__QEAAPEAVCMFCToolBarButton__H_Z(pBar, iHot);
                impl__InvalidateButton_CMFCToolBar__QEAAPEAVCMFCToolBarButton__H_Z(pBar, pBar->m_iHighlighted);
                ::UpdateWindow(HWndOf(pThis));
                openmfc::detail::Virtual<153>(impl__AccNotifyObjectFocusEvent_CMFCToolBar__MEAAXH_Z)(pBar, pBar->m_iHighlighted);   // vslot 0x4c8
            } else if (nChar == VK_RETURN) {
                if (!impl__DropDownMenu_CMFCToolBar__IEAAHPEAVCMFCToolBarButton___Z(
                        pBar, impl__GetButton_CMFCToolBar__QEBAPEAVCMFCToolBarButton__H_Z(pBar, iHot))) {
                    impl__ProcessCommand_CMFCToolBar__QEAAHPEAVCMFCToolBarButton___Z(pBar, pBar->GetButton(iHot));
                } else SelectFirstItem();
                return TRUE;
            } else if (nChar == VK_ESCAPE) {
                openmfc::detail::Virtual<218>(impl__Deactivate_CMFCToolBar__UEAAXXZ)(pBar);      // vslot 0x6d0
                openmfc::detail::Virtual<219>(impl__RestoreFocus_CMFCToolBar__UEAAXXZ)(pBar);    // vslot 0x6d8
                impl__m_bShowAllCommands_CMFCMenuBar__1HA = FALSE;
            } else if (nChar == VK_DOWN) {
                impl__DropDownMenu_CMFCToolBar__IEAAHPEAVCMFCToolBarButton___Z(
                    pBar, impl__GetButton_CMFCToolBar__QEBAPEAVCMFCToolBarButton__H_Z(pBar, iHot));
                SelectFirstItem();
                return TRUE;
            } else if (openmfc::detail::Virtual<231>(impl__TranslateChar_CMFCToolBar__UEAAHI_Z)(pBar, nChar)) {   // vslot 0x738
                return TRUE;
            }
        }
    }
    return impl__PreTranslateMessage_CMFCToolBar__MEAAHPEAUtagMSG___Z(pBar, pMsg);
}

// Symbol: ?ResetImages@CMFCMenuBar@@MEAAXXZ
extern "C" void MS_ABI impl__ResetImages_CMFCMenuBar__MEAAXXZ(CMFCMenuBar* pThis) {
    if (!pThis) return;
    if (!pThis->m_hDefaultMenu) return impl__AfxThrowInvalidArgException__YAXXZ();
    auto& hash = impl__afxMenuHash__3VCMenuHash__A;
    hash.SaveMenuBar(pThis->m_hMenu, pThis);
    auto reset = [&](HMENU menu) {
        if (hash.LoadMenuBar(menu, pThis)) {
            impl__ResetImages_CMFCToolBar__UEAAXXZ(pThis);
            hash.SaveMenuBar(menu, pThis);
        }
    };
    ForEachDocumentMenu([&](CMultiDocTemplate& doc) { reset(doc.m_hMenuShared); });
    reset(pThis->m_hDefaultMenu);
    if (pThis->m_hMenu && hash.LoadMenuBar(pThis->m_hMenu, pThis)) RefreshMenuBar(*pThis, true);
}

namespace {
void AddSystemButtons(CMFCMenuBar& bar, HWND window) {
    bar.m_nSystemButtonsNum = 0;
    if (!bar.m_hSysMenu) return;
    auto icon = std::make_unique<CMFCToolBarSystemMenuButton>(bar.m_hSysMenu, bar.m_hSysIcon);
    if (!AddMenuItem(bar, std::move(icon), 0)) return;
    const auto style = ::GetWindowLongW(window, GWL_STYLE);
    auto addCommand = [&](UINT command) {
        auto button = std::make_unique<CMFCToolBarMenuButtonsButton>(command);
        if (command == SC_CLOSE) {
            MENUITEMINFOW info{sizeof(info), MIIM_STATE};
            if (!::GetMenuItemInfoW(bar.m_hSysMenu, SC_CLOSE, FALSE, &info) || (info.fState & MFS_GRAYED))
                button->m_nStyle |= UINT(TBSTATE_ENABLED) << 16;
        }
        if (AddMenuItem(bar, std::move(button))) ++bar.m_nSystemButtonsNum;
    };
    if (style & WS_MINIMIZEBOX) addCommand(SC_MINIMIZE);
    if (style & WS_MAXIMIZEBOX) addCommand(SC_RESTORE);
    addCommand(SC_CLOSE);
}
} // namespace

// Symbol: ?RestoreMaximizeMode@CMFCMenuBar@@IEAAXH@Z
extern "C" void MS_ABI impl__RestoreMaximizeMode_CMFCMenuBar__IEAAXH_Z(CMFCMenuBar* pThis, int bRecalcLayout) {
    if (!pThis || pThis->m_bMaximizeMode) return;
    if (pThis->m_hSysMenu && IsKindOfRT(pThis->m_pParentWnd, impl__GetThisClass_CMDIFrameWnd__SAPEAUCRuntimeClass__XZ())) {
        auto* frame = static_cast<CMDIFrameWnd*>(pThis->m_pParentWnd);
        if (auto* active = impl__MDIGetActive_CMDIFrameWnd__QEBAPEAVCMDIChildWnd__PEAH_Z(frame, nullptr))
            AddSystemButtons(*pThis, active->GetSafeHwnd());
    }
    pThis->m_bMaximizeMode = TRUE;
    pThis->m_nSystemButtonsNum = pThis->m_nSystemButtonsNumSaved;
    RefreshMenuBar(*pThis, bRecalcLayout != FALSE);
}

// Symbol: ?RestoreOriginalState@CMFCMenuBar@@UEAAHXZ
extern "C" int MS_ABI impl__RestoreOriginalState_CMFCMenuBar__UEAAHXZ(CMFCMenuBar* pThis) {
    if (!pThis) return FALSE;
    auto& bar = *pThis;
    auto& hash = impl__afxMenuHash__3VCMenuHash__A;
    const BOOL wasMaximized = bar.m_bMaximizeMode;
    if (wasMaximized)
        impl__SetMaximizeMode_CMFCMenuBar__QEAAXHPEAVCWnd__H_Z(&bar, FALSE, nullptr, FALSE);
    HMENU active = bar.m_hMenu;
    if (active) hash.SaveMenuBar(active, &bar);

    // Rebuilding a menu replaces the toolbar's button list. Keep the optional
    // customize button for the final menu only.
    int command = 0;
    CString caption;
    BOOL quick = bar.m_bQuickCustomize;
    const bool customize = bar.m_pCustomizeBtn &&
        IsKindOfRT(bar.m_pCustomizeBtn, impl__GetThisClass_CMFCCustomizeButton__SAPEAUCRuntimeClass__XZ());
    if (customize) {
        auto* button = static_cast<openmfc::detail::cmfccustomizebutton::CZButton*>(bar.m_pCustomizeBtn);
        command = button->m_nCommandID;
        caption = button->m_str138;
    }

    auto replace = [&](HMENU& current, UINT resource, CMultiDocTemplate* doc) {
        HMENU fresh = LoadBarMenu(resource);
        if (!fresh) return;
        const HMENU old = current;
        current = fresh;
        if (!doc) {
            using MenuLoaded = void (*)(CMFCMenuBar*, HMENU);
            if (auto callback = openmfc::detail::sdk::Callback(&bar, 0x888, MenuLoaded{})) callback(&bar, fresh);
        }
        openmfc::detail::frame::SetMenuBarContents(&bar, fresh, !doc, FALSE);
        hash.SaveMenuBar(fresh, &bar);
        if (active == old) active = fresh;
        if (doc) {
            impl__UpdateMDIChildrenMenus_CMFCMenuBar__KAXPEAVCMultiDocTemplate___Z(doc);
        } else {
            openmfc::detail::frame::ReplaceDefaultMenu(&bar, fresh);
            if (bar.m_pParentWnd && bar.m_pParentWnd->IsKindOf(RUNTIME_CLASS(CFrameWnd)))
                static_cast<CFrameWnd*>(bar.m_pParentWnd)->m_retailPrefix.m_hMenuDefault = fresh;
        }
        if (old && ::IsMenu(old)) {
            hash.RemoveMenu(old);
            ::DestroyMenu(old);
        }
    };
    CMultiDocTemplate* selected = nullptr;
    ForEachDocumentMenu([&](CMultiDocTemplate& doc) {
        if (active == doc.m_hMenuShared) selected = &doc;
        replace(doc.m_hMenuShared, doc.m_nIDResource, &doc);
    });
    if (bar.m_uiDefMenuResId) replace(bar.m_hDefaultMenu, bar.m_uiDefMenuResId, nullptr);
    if (active && hash.LoadMenuBar(active, &bar)) bar.m_hMenu = active;
    if (bar.m_pParentWnd && bar.m_pParentWnd->IsKindOf(RUNTIME_CLASS(CMDIFrameWndEx)))
        static_cast<CMDIFrameWndEx*>(bar.m_pParentWnd)->OnUpdateFrameMenu(bar.m_hMenu);
    if (wasMaximized) impl__RestoreMaximizeMode_CMFCMenuBar__IEAAXH_Z(&bar, TRUE);
    if (bar.m_pMenuPage)
        impl__SelectMenu_CMFCToolBarsMenuPropertyPage__QEAAHPEAVCDocTemplate__H_Z(bar.m_pMenuPage, selected, FALSE);
    if (customize) bar.EnableCustomizeButton(TRUE, command, caption, quick);
    RefreshMenuBar(bar, !wasMaximized);
    return TRUE;
}

// Symbol: ?SaveState@CMFCMenuBar@@UEAAHPEB_WHI@Z
extern "C" int MS_ABI impl__SaveState_CMFCMenuBar__UEAAHPEB_WHI_Z(CMFCMenuBar* pThis, const wchar_t* lpszProfileName, int nIndex, unsigned int uiID) {
    return pThis && TransferMenuState(*pThis, lpszProfileName, nIndex, true);
}

// Retail (RVA 0x8cf10, mfc140u), fully transcribed: `m_uiDefMenuResId = uiResId;` (+0x1380).
// Symbol: ?SetDefaultMenuResId@CMFCMenuBar@@QEAAXI@Z
extern "C" void MS_ABI impl__SetDefaultMenuResId_CMFCMenuBar__QEAAXI_Z(CMFCMenuBar* pThis, unsigned int uiResId) {
    if (!pThis) return;
    pThis->m_uiDefMenuResId = uiResId;
}

// Symbol: ?SetMaximizeMode@CMFCMenuBar@@QEAAXHPEAVCWnd@@H@Z
extern "C" void MS_ABI impl__SetMaximizeMode_CMFCMenuBar__QEAAXHPEAVCWnd__H_Z(CMFCMenuBar* pThis, int bMax, CWnd* pWnd, int bRecalcLayout) {
    if (!pThis || pThis->m_bMaximizeMode == bMax) return;
    auto& bar = *pThis;
    if (bMax) {
        const HWND window = pWnd ? pWnd->GetSafeHwnd() : nullptr;
        if (!window) return;
        // An OLE in-place frame can expose a system menu without WS_SYSMENU.
        void* notifyHook = nullptr;
        if (pWnd->IsKindOf(RUNTIME_CLASS(CFrameWnd))) {
            const auto& middle = static_cast<CFrameWnd*>(pWnd)->m_retailMiddle;
            std::memcpy(&notifyHook, middle.m_pNotifyHook, sizeof(notifyHook));
        }
        HMENU menu = ::GetSystemMenu(window, FALSE);
        if (!::IsMenu(menu) || (!notifyHook && !(::GetWindowLongW(window, GWL_STYLE) & WS_SYSMENU)))
            menu = nullptr;
        bar.m_hSysMenu = menu;
        bar.m_hSysIcon = nullptr;
        if (menu) {
            bar.m_hSysIcon = reinterpret_cast<HICON>(::SendMessageW(window, WM_GETICON, ICON_SMALL, 0));
            if (!bar.m_hSysIcon)
                bar.m_hSysIcon = reinterpret_cast<HICON>(::GetClassLongPtrW(window, GCLP_HICONSM));
        }
        AddSystemButtons(bar, window);
    } else {
        bar.m_nSystemButtonsNumSaved = bar.m_nSystemButtonsNum;
        if (bar.m_hSysMenu && bar.GetButton(0) &&
            bar.GetButton(0)->IsKindOf(RUNTIME_CLASS(CMFCToolBarSystemMenuButton)))
            openmfc::detail::Virtual<213>(impl__RemoveButton_CMFCToolBar__UEAAHH_Z)(&bar, 0);
        int last = bar.GetCount() - (bar.m_pCustomizeBtn ? 1 : 0);
        for (int i = 0; i < bar.m_nSystemButtonsNum && last > 0; ++i) {
            auto* button = bar.GetButton(--last);
            if (!button || !button->IsKindOf(RUNTIME_CLASS(CMFCToolBarMenuButtonsButton))) break;
            openmfc::detail::Virtual<213>(impl__RemoveButton_CMFCToolBar__UEAAHH_Z)(&bar, last);
        }
        bar.m_nSystemButtonsNum = 0;
    }
    bar.m_bMaximizeMode = bMax;
    RefreshMenuBar(bar, false);
    if (bRecalcLayout && !bar.m_bExclusiveRow) openmfc::detail::Virtual<183>(impl__AdjustSizeImmediate_CPane__UEAAXH_Z)(&bar, TRUE);
}

// Symbol: ?SetMenuButtonRTC@CMFCMenuBar@@QEAAXPEAUCRuntimeClass@@@Z
extern "C" void MS_ABI impl__SetMenuButtonRTC_CMFCMenuBar__QEAAXPEAUCRuntimeClass___Z(CMFCMenuBar* pThis, CRuntimeClass* pMenuButtonRTC) {
    if (pThis) pThis->m_pMenuButtonRTC = pMenuButtonRTC ? pMenuButtonRTC : CMFCToolBarMenuButton::GetThisClass();
}

// Retail (RVA 0x8d760, mfc140u), fully transcribed (static):
//     if (!afxGlobalData.<+0>) { Initialize(); <+0> = 1; }
//     if (!afxGlobalData.SetMenuFont(lpLogFont, bHorz)) return FALSE;  // 0x6b6b0
//     for (node = m_lstAllToolbars.head /*0x3b2098*/; node; node = node->next) {
//         CMFCToolBar* pBar = node->data;  if (!pBar) AfxThrowInvalidArgException();
//         if (CWnd::FromHandlePermanent(pBar->m_hWnd)) pBar->AdjustLayout();   // 0x28adc0, vslot 0x428
//     }
//     return TRUE;
// Symbol: ?SetMenuFont@CMFCMenuBar@@SAHPEAUtagLOGFONTW@@H@Z
extern "C" int MS_ABI impl__SetMenuFont_CMFCMenuBar__SAHPEAUtagLOGFONTW__H_Z(LOGFONTW* lpLogFont, int bHorz) {
    EnsureGlobalDataInitialized();
    if (!impl__SetMenuFont_AFX_GLOBAL_DATA__QEAAHPEAUtagLOGFONTW__H_Z(
            impl__afxGlobalData__3UAFX_GLOBAL_DATA__A, lpLogFont, bHorz)) return FALSE;
    const auto* bars = impl__GetAllToolbars_CMFCToolBar__SAAEBVCObList__XZ();
    if (!bars) return TRUE;
    // AdjustLayout can recreate toolbar windows and repopulate the list.
    std::vector<HWND> windows;
    for (auto pos = bars->GetHeadPosition(); pos != nullptr;) {
        auto* bar = static_cast<CMFCToolBar*>(bars->GetNext(pos));
        if (!bar) impl__AfxThrowInvalidArgException__YAXXZ();
        if (bar && bar->GetSafeHwnd()) windows.push_back(bar->GetSafeHwnd());
    }
    for (auto window : windows) {
        auto* bar = static_cast<CWnd*>(CWnd::FromHandlePermanent(window));
        if (bar && bar->IsKindOf(RUNTIME_CLASS(CMFCToolBar)))
            openmfc::detail::Virtual<133>(impl__AdjustLayout_CMFCToolBar__UEAAXXZ)(static_cast<CMFCToolBar*>(bar));
    }
    return TRUE;
}

// Retail (RVA 0x8d630, mfc140u), fully transcribed: `m_bRecentlyUsedMenus = bOn;` (0x3b1b08).
// Symbol: ?SetRecentlyUsedMenus@CMFCMenuBar@@SAXH@Z
extern "C" void MS_ABI impl__SetRecentlyUsedMenus_CMFCMenuBar__SAXH_Z(int bOn) {
    impl__m_bRecentlyUsedMenus_CMFCMenuBar__1HA = bOn;
}

// Retail (RVA 0x8d620, mfc140u), fully transcribed: `m_bShowAllCommands = bShowAllCommands;` (0x3be254).
// Symbol: ?SetShowAllCommands@CMFCMenuBar@@SAXH@Z
extern "C" void MS_ABI impl__SetShowAllCommands_CMFCMenuBar__SAXH_Z(int bShowAllCommands) {
    impl__m_bShowAllCommands_CMFCMenuBar__1HA = bShowAllCommands;
}

// Symbol: ?UpdateMDIChildrenMenus@CMFCMenuBar@@KAXPEAVCMultiDocTemplate@@@Z
extern "C" void MS_ABI impl__UpdateMDIChildrenMenus_CMFCMenuBar__KAXPEAVCMultiDocTemplate___Z(CMultiDocTemplate* pTemplate) {
    if (!pTemplate) return;
    for (void* pos = pTemplate->GetFirstDocPosition(); pos;) {
        auto* doc = pTemplate->GetNextDoc(pos);
        if (!doc) continue;
        for (void* viewPos = doc->GetFirstViewPosition(); viewPos;) {
            auto* view = doc->GetNextView(viewPos);
            CFrameWnd* frame = view ? view->GetParentFrame() : nullptr;
            if (frame && frame->IsKindOf(RUNTIME_CLASS(CMDIChildWnd)))
                impl__SetHandles_CMDIChildWnd__QEAAXPEAUHMENU____PEAUHACCEL_____Z(
                    static_cast<CMDIChildWnd*>(frame), pTemplate->m_hMenuShared, pTemplate->m_hAccelTable);
        }
    }
}
