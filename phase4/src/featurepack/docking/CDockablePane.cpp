// CDockablePane: a pane with a caption that can be docked, grouped in tabs and hidden automatically.

#define OPENMFC_APPCORE_IMPL

#include "detail/CMFCAutoHideButtonSupport.h"
#include "detail/CMFCOutlookBarPaneSupport.h"
#include "detail/FeaturePackDockSite.h"
#include "detail/MfccoreSupport.h"
#include "detail/MultiPaneFrameSupport.h"
#include "detail/Pane15MsgmapSupport.h"
#include "detail/PaneContainerLayout.h"
#include "detail/VirtualCall.h"
#include "featurepack/outlookbar/OutlookBar.h"
#include "openmfc/afxole.h"

#include <algorithm>
#include <cstdlib>
#include <cstring>
#include <memory>
#include <mutex>
#include <optional>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

extern "C" {
extern int impl__m_bDockBarMenu_CDockingManager__1HA;
extern UINT impl__m_ahSlideModeGlobal_CDockingManager__2IA;
extern int impl__m_nDockSensitivity_CDockingManager__2HA;
extern int impl__m_bDisableAnimation_CDockablePane__2HA;
extern int impl__m_nSlideDefaultTimeOut_CDockablePane__1HA;
extern int impl__m_nSlideSteps_CDockablePane__2HA;
extern int impl__m_nTimeOutBeforeAutoHide_CDockablePane__2HA;
extern int impl__m_nDefaultWidth_CPaneDivider__2HA;
extern void* impl__m_pSliderRTC_CPaneDivider__2PEAUCRuntimeClass__EA;
extern void* impl__m_pActivePopupMenu_CMFCPopupMenu__1PEAV1_EA;
extern UINT impl__AFX_WM_ON_PRESS_CLOSE_BUTTON__3IA;
extern UINT impl__AFX_WM_CHECKEMPTYMINIFRAME__3IA;

void MS_ABI impl__AfxThrowInvalidArgException__YAXXZ();
CRuntimeClass* MS_ABI impl__GetThisClass_CMFCOutlookBar__SAPEAUCRuntimeClass__XZ();
int MS_ABI impl__CreateDlg_CWnd__IEAAHPEB_WPEAV1__Z(CWnd* window, const wchar_t* dialog, void* parent);

int MS_ABI impl__CreateToolTip_CTooltipManager__SAHAEAPEAVCToolTipCtrl__PEAVCWnd__I_Z(
    CToolTipCtrl** toolTip, CWnd* parent, unsigned int type);
void MS_ABI impl__DeleteToolTip_CTooltipManager__SAXAEAPEAVCToolTipCtrl___Z(CToolTipCtrl** toolTip);

void* MS_ABI impl__GetParentTabbedPane_CBasePane__QEBAPEAVCBaseTabbedPane__XZ(const CBasePane* pane);
void MS_ABI impl__RemovePaneFromDockManager_CBasePane__QEAAXPEAV1_HHH0_Z(
    CBasePane* pThis, CBasePane* pane, int destroy, int adjustLayout, int autoHide, CBasePane* replacement);
void MS_ABI impl__OnSettingChange_CBasePane__IEAAXIPEB_W_Z(CBasePane* pane, unsigned int flags, const wchar_t* section);
int MS_ABI impl__PreTranslateMessage_CBasePane__UEAAHPEAUtagMSG___Z(CBasePane* pane, MSG* message);
void MS_ABI impl__Serialize_CBasePane__UEAAXAEAVCArchive___Z(CBasePane* pane, CArchive& archive);
int MS_ABI impl__IsVisible_CBasePane__UEBAHXZ(const CBasePane* pane);
void MS_ABI impl__ShowPane_CBasePane__UEAAXHHH_Z(CBasePane* pane, int show, int delay, int activate);

int MS_ABI impl__CreateEx_CPane__UEAAHKPEB_WKAEBUtagRECT__PEAVCWnd__IKPEAUCCreateContext___Z(
    CPane* pane, unsigned long extendedStyle, const wchar_t* windowClass, unsigned long style, const RECT& rect,
    CWnd* parent, unsigned int id, unsigned long controlBarStyle, CCreateContext* context);
int MS_ABI impl__Dock_CPane__MEAAHPEAVCBasePane__PEBUtagRECT__W4AFX_DOCK_METHOD___Z(
    CPane* pane, CBasePane* target, const RECT* rect, int method);
int MS_ABI impl__OnBeforeFloat_CPane__UEAAHAEAVCRect__W4AFX_DOCK_METHOD___Z(CPane* pane, CRect& rect, int method);
void MS_ABI impl__CalcRecentDockedRect_CPane__QEAAXXZ(CPane* pane);
void MS_ABI impl__CopyState_CPane__UEAAXPEAV1__Z(CPane* pane, CPane* source);
void MS_ABI impl__EnterDragMode_CPane__MEAAXH_Z(CPane* pane, int changeHotPoint);
int MS_ABI impl__IsTabbed_CPane__UEBAHXZ(const CPane* pane);
int MS_ABI impl__LoadState_CPane__UEAAHPEB_WHI_Z(CPane* pane, const wchar_t* profile, int index, unsigned int id);
int MS_ABI impl__SaveState_CPane__UEAAHPEB_WHI_Z(CPane* pane, const wchar_t* profile, int index, unsigned int id);
void MS_ABI impl__OnAfterChangeParent_CPane__UEAAXPEAVCWnd___Z(CPane* pane, CWnd* oldParent);
void MS_ABI impl__OnBeforeChangeParent_CPane__UEAAXPEAVCWnd__H_Z(CPane* pane, CWnd* newParent, int delay);
void MS_ABI impl__OnCancelMode_CPane__IEAAXXZ(CPane* pane);
void MS_ABI impl__OnContextMenu_CPane__IEAAXPEAVCWnd__VCPoint___Z(CPane* pane, CWnd* window, void* point);
void MS_ABI impl__OnDestroy_CPane__IEAAXXZ(CPane* pane);
void MS_ABI impl__OnLButtonDblClk_CPane__IEAAXIVCPoint___Z(CPane* pane, UINT flags, void* point);
void MS_ABI impl__OnLButtonDown_CPane__IEAAXIVCPoint___Z(CPane* pane, unsigned int flags, CPoint point);
void MS_ABI impl__UpdateVirtualRect_CPane__QEAAXXZ(CPane* pane);

int MS_ABI impl__AddPaneContainer_CPaneDivider__UEAAHPEAVCDockablePane__AEAVCPaneContainerManager__K_Z(
    void*, void*, void*, unsigned long);
int MS_ABI impl__InsertPane_CPaneContainerManager__UEAAHPEAVCDockablePane__0KPEBUtagRECT__W4AFX_DOCK_METHOD___Z(
    void*, void*, void*, unsigned long, const RECT*, int);
void MS_ABI impl__StoreRecentDockSiteInfo_CPaneDivider__QEAAXPEAVCDockablePane___Z(void* divider, void* pane);
void MS_ABI impl__StoreRecentTabRelatedInfo_CPaneDivider__QEAAXPEAVCDockablePane__0_Z(
    void* divider, void* pane, void* tabbedPane);
void MS_ABI impl__AlignAutoHidePane_CDockingManager__QEAAXPEAVCPaneDivider__H_Z(CDockingManager*, CPaneDivider*, BOOL atEdge);
int MS_ABI impl__ReplacePane_CDockingManager__QEAAHPEAVCDockablePane__0_Z(CDockingManager*, CDockablePane*, CDockablePane*);
void MS_ABI impl__UnSetAutoHideMode_CAutoHideDockSite__QEAAXPEAVCMFCAutoHideBar___Z(void* site, CMFCAutoHideBar* bar);

// Functions of this file that are used before their definition.
void MS_ABI impl__RemoveFromDefaultPaneDivider_CDockablePane__QEAAXXZ(CDockablePane* pThis);
extern SIZE impl__m_sizeDragSensitivity_CDockablePane__1VCSize__A;
CPaneDivider* MS_ABI impl__CreateDefaultPaneDivider_CDockablePane__SAPEAVCPaneDivider__KPEAVCWnd__PEAUCRuntimeClass___Z(
    DWORD alignment, CWnd* parent, CRuntimeClass* type);
void* MS_ABI impl__GetDefaultPaneDivider_CDockablePane__QEBAPEAVCPaneDivider__XZ(const CDockablePane* pThis);
void MS_ABI impl__SetDefaultPaneDivider_CDockablePane__QEAAXPEAUHWND_____Z(CDockablePane* pThis, HWND hDivider);
void MS_ABI impl__RemoveCaptionButtons_CDockablePane__IEAAXXZ(CDockablePane* pThis);
void MS_ABI impl__RedrawButton_CDockablePane__IEAAXPEBVCMFCCaptionButton___Z(CDockablePane*, const CMFCCaptionButton*);
void MS_ABI impl__UpdateTooltips_CDockablePane__IEAAXXZ(CDockablePane* pThis);
void MS_ABI impl__CalcRectForSliding_CDockablePane__IEAAXAEAVCRect__0H_Z(CDockablePane*, CRect&, CRect&, int);
void MS_ABI impl__OffsetRectForSliding_CDockablePane__IEAAXAEAVCRect__HH_Z(CDockablePane*, CRect&, int, int);
POINT* MS_ABI impl__CalcCorrectOffset_CDockablePane__IEAA_AVCPoint__VCRect__H_Z(CDockablePane*, POINT*, const RECT*, int);
int MS_ABI impl__OnCreate_CDockablePane__IEAAHPEAUtagCREATESTRUCTW___Z(CDockablePane* pThis, CREATESTRUCTW* lpCreateStruct);
void MS_ABI impl__OnTimer_CDockablePane__IEAAX_K_Z(CDockablePane*, UINT_PTR);
void MS_ABI impl__OnLButtonDown_CDockablePane__IEAAXIVCPoint___Z(CDockablePane* pThis, unsigned int nFlags, CPoint point);
}

namespace {
using openmfc::detail::Virtual;
using openmfc::docking_state::CaptionButtons;

// AFX_DOCK_METHOD and AFX_DOCK_TYPE of afxbasepane.h and afxglobals.h
constexpr auto DM_UNKNOWN = static_cast<AFX_DOCK_METHOD>(0);
constexpr auto DM_MOUSE = static_cast<AFX_DOCK_METHOD>(1);
constexpr auto DM_DBL_CLICK = static_cast<AFX_DOCK_METHOD>(2);
constexpr auto DM_SHOW = static_cast<AFX_DOCK_METHOD>(3);
constexpr auto DM_STANDARD = static_cast<AFX_DOCK_METHOD>(5);
constexpr int DT_IMMEDIATE = 1, DT_STANDARD = 2;
// AFX_CS_STATUS of afxpane.h
constexpr auto CS_NOTHING = static_cast<AFX_CS_STATUS>(0);
constexpr auto CS_DELAY_DOCK = static_cast<AFX_CS_STATUS>(2);
constexpr auto CS_DELAY_DOCK_TO_TAB = static_cast<AFX_CS_STATUS>(3);
// Slide modes and timers of afxdockingmanager.h and afxres.h
constexpr UINT AFX_AHSM_STRETCH = 2;
constexpr UINT_PTR slideInTimer = 0xEC01, slideOutTimer = 0xEC02, autoHideConditionTimer = 0xEC03;
constexpr DWORD AFX_CBRS_OUTLOOK_TABS = 0x0040;   // afxbasepane.h
constexpr UINT AFX_TOOLTIP_TYPE_DOCKBAR = 0x0010; // afxtooltipmanager.h
constexpr UINT closeText = 16032, pinText = 16033, menuText = 17038;   // afxribbonres.h

// The close button has a code of its own, so Windows shows no tooltip for it.
constexpr UINT closeButton = HTOBJECT, pinButton = HTMAXBUTTON, menuButton = HTMINBUTTON;

constexpr UINT frameChanged = SWP_FRAMECHANGED | SWP_NOSIZE | SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE;

// Gives the functions of this file the protected members of the pane.
struct Members : CDockablePane {
    using CDockablePane::m_rectCloseButton;
    using CDockablePane::m_bPrepareToFloat;
    using CDockablePane::m_bReadyToFloat;
    using CDockablePane::m_cyGripper;
    using CDockablePane::m_nLastPercent;
    using CDockablePane::m_nBorderSize;
    using CDockablePane::m_bHasGripper;
    using CDockablePane::m_bActive;
    using CDockablePane::m_bEnableAutoHideAll;
    using CDockablePane::m_rectRedraw;
    using CDockablePane::m_bPinState;
    using CDockablePane::m_nAutoHideConditionTimerID;
    using CDockablePane::m_nSlideTimer;
    using CDockablePane::m_nSlideStep;
    using CDockablePane::m_nSlideDelta;
    using CDockablePane::m_rectRestored;
    using CDockablePane::m_bIsSliding;
    using CDockablePane::m_bIsResizing;
    using CDockablePane::m_bIsHiding;
    using CDockablePane::m_ahSlideMode;
};
Members& Of(CDockablePane& pane) { return static_cast<Members&>(pane); }
const Members& Of(const CDockablePane& pane) { return static_cast<const Members&>(pane); }

// The last members of the public class are kept here: our class ends before them.
// Never send a message under the lock.
template<class Action> auto WithState(const CDockablePane& pane, Action action) {
    std::lock_guard<std::mutex> lock(g_paneCoreStateMutex_Mfccore);
    return action(g_paneCoreState_Mfccore[&pane]);
}

template<class Class> Class* As(CWnd* window) {
    return window && window->IsKindOf(RUNTIME_CLASS(Class)) ? static_cast<Class*>(window) : nullptr;
}

CWnd* PermanentWindow(HWND window) { return static_cast<CWnd*>(CWnd::FromHandlePermanent(window)); }
POINT* Points(RECT& rect) { return reinterpret_cast<POINT*>(&rect); }

// Exported functions receive points by value, packed into a pointer.
void* Pack(CPoint point) {
    void* packed;
    static_assert(sizeof point == sizeof packed);
    std::memcpy(&packed, &point, sizeof packed);
    return packed;
}
CPoint Unpack(void* packed) {
    CPoint point;
    std::memcpy(&point, &packed, sizeof point);
    return point;
}

CRect BoundsIn(HWND parent, HWND window) {
    RECT bounds{};
    ::GetWindowRect(window, &bounds);
    ::MapWindowPoints(nullptr, parent, Points(bounds), 2);
    return CRect(bounds);
}
CRect BoundsInParent(const CWnd& window) { return BoundsIn(::GetParent(window.m_hWnd), window.m_hWnd); }

CPaneDivider* DividerOf(const CDockablePane& pane) {
    return static_cast<CPaneDivider*>(impl__GetDefaultPaneDivider_CDockablePane__QEBAPEAVCPaneDivider__XZ(&pane));
}
void SetDivider(CDockablePane& pane, HWND divider) {
    impl__SetDefaultPaneDivider_CDockablePane__QEAAXPEAUHWND_____Z(&pane, divider);
}
CBaseTabbedPane* TabbedParent(const CDockablePane& pane) {
    return static_cast<CBaseTabbedPane*>(impl__GetParentTabbedPane_CBasePane__QEBAPEAVCBaseTabbedPane__XZ(&pane));
}
CMFCAutoHideBar* AutoHideBarOf(const CDockablePane& pane) {
    return WithState(pane, [](auto& state) { return static_cast<CMFCAutoHideBar*>(state.autoHideBar); });
}
CToolTipCtrl* ToolTipOf(const CDockablePane& pane) {
    return WithState(pane, [](auto& state) { return state.toolTip; });
}

void SetToolTip(CDockablePane& pane, bool create) {
    CToolTipCtrl* toolTip = WithState(pane, [](auto& state) { return std::exchange(state.toolTip, nullptr); });
    if (toolTip) impl__DeleteToolTip_CTooltipManager__SAXAEAPEAVCToolTipCtrl___Z(&toolTip);
    if (!create) return;
    toolTip = nullptr;
    impl__CreateToolTip_CTooltipManager__SAHAEAPEAVCToolTipCtrl__PEAVCWnd__I_Z(&toolTip, &pane, AFX_TOOLTIP_TYPE_DOCKBAR);
    WithState(pane, [&](auto& state) { state.toolTip = toolTip; });
}

CDockingManager* FindPaneDockingManager(const CDockablePane* pane) {
    CGlobalUtils utils;
    if (auto* manager = utils.GetDockingManager(pane->GetDockSiteFrameWnd())) return manager;
    for (HWND parent = ::GetParent(pane->m_hWnd); parent; parent = ::GetParent(parent)) {
        if (auto* manager = utils.GetDockingManager(PermanentWindow(parent))) return manager;
    }
    return nullptr;
}

CMFCTabCtrl* TabControlForWindow(HWND window) { return As<CMFCTabCtrl>(PermanentWindow(window)); }

int FindPaneTab(const CMFCTabCtrl* tabs, const CDockablePane* pane) {
    if (tabs) {
        for (int i = 0; i < tabs->GetTabsCount(); ++i)
            if (tabs->GetTabWnd(i) == pane) return i;
    }
    return -1;
}

void RemovePaneTab(CDockablePane* pane, HWND tabWindow) {
    if (auto* tabs = TabControlForWindow(tabWindow)) tabs->RemoveTab(FindPaneTab(tabs, pane), TRUE);
}

// Hold the buttons alive across virtual calls and window messages.
CaptionButtons CaptionButtonsOf(const CDockablePane& pane) {
    return WithState(pane, [](auto& state) { return state.captionButtons; });
}

std::shared_ptr<CMFCCaptionButton> ButtonByHit(const CDockablePane& pane, UINT hit) {
    for (auto& button : CaptionButtonsOf(pane))
        if (button->m_nHit == hit) return button;
    return {};
}

std::shared_ptr<CMFCCaptionButton> ButtonAt(const CDockablePane& pane, CPoint screen) {
    RECT window{};
    if (!::GetWindowRect(pane.m_hWnd, &window)) return {};
    const bool rtl = (pane.GetExStyle() & WS_EX_LAYOUTRTL) != 0;
    const CPoint local(rtl ? window.right - screen.x - 1 : screen.x - window.left, screen.y - window.top);
    for (auto& button : CaptionButtonsOf(pane))
        if (!button->m_bHidden && button->GetRect().PtInRect(local)) return button;
    return {};
}

void KillPaneTimer(CDockablePane& pane, UINT_PTR& timer) {
    if (timer) ::KillTimer(pane.m_hWnd, timer);
    timer = 0;
}
}

// Symbol: ?CreateObject@CDockablePane@@SAPEAVCObject@@XZ
extern "C" CObject* MS_ABI impl__CreateObject_CDockablePane__SAPEAVCObject__XZ() {
    return CDockablePane::CreateObject();
}

// Symbol: ?GetRuntimeClass@CDockablePane@@UEBAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetRuntimeClass_CDockablePane__UEBAPEAUCRuntimeClass__XZ(const CDockablePane*) {
    return CDockablePane::GetThisClass();
}

// Symbol: ?GetThisClass@CDockablePane@@SAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CDockablePane__SAPEAUCRuntimeClass__XZ() {
    return CDockablePane::GetThisClass();
}

namespace {
// CPaneDialog has its size and its controls from the dialog.
bool CreateFromTemplate(CDockablePane& pane, CWnd& parent, DWORD style, UINT id, DWORD controlBarStyle) {
    pane.m_dwControlBarStyle = controlBarStyle;
    pane.SetPaneStyle(style);
    if (!impl__CreateDlg_CWnd__IEAAHPEB_WPEAV1__Z(&pane, pane.m_lpszBarTemplateName, &parent)) return false;
    ::SetWindowLongPtrW(pane.m_hWnd, GWLP_ID, id);
    pane.m_nID = id;
    if (!pane.m_pDockSite) pane.m_pDockSite = reinterpret_cast<CDockSite*>(pane.GetParentFrame());
    RECT dialog{};
    ::GetWindowRect(pane.m_hWnd, &dialog);
    pane.m_sizeDialog = CRect(dialog).Size();
    pane.m_recentDockInfo.m_layout.m_rectRecentFloatingRect = dialog;
    WithState(pane, [&](auto& state) { state.recentRect = CRect(CPoint(0, 0), pane.m_sizeDialog); });
    const LONG_PTR dialogStyle = ::GetWindowLongPtrW(pane.m_hWnd, GWL_STYLE) & ~LONG_PTR(WS_CAPTION | WS_SYSMENU);
    ::SetWindowLongPtrW(pane.m_hWnd, GWL_STYLE, dialogStyle | WS_CHILD | WS_VISIBLE | WS_CLIPSIBLINGS | WS_CLIPCHILDREN);
    return true;
}
}

// Symbol: ?Create@CDockablePane@@UEAAHPEB_WPEAVCWnd@@AEBUtagRECT@@HIKKKPEAUCCreateContext@@@Z
extern "C" int MS_ABI impl__Create_CDockablePane__UEAAHPEB_WPEAVCWnd__AEBUtagRECT__HIKKKPEAUCCreateContext___Z(
    CDockablePane* pThis, const wchar_t* lpszCaption, CWnd* pParentWnd, const RECT& rect,
    int bHasGripper, unsigned int nID, unsigned long dwStyle, unsigned long dwTabbedStyle,
    unsigned long dwControlBarStyle, CCreateContext* pContext) {
    if (!pParentWnd) impl__AfxThrowInvalidArgException__YAXXZ();
    if (pThis->m_hWnd) return TRUE;
    auto& pane = Of(*pThis);
    dwStyle |= WS_CLIPSIBLINGS | WS_CLIPCHILDREN;
    pane.m_bHasGripper = bHasGripper;
    pane.m_rectRestored = rect;
    if (dwStyle & CBRS_FLOAT_MULTI) pane.m_pMiniFrameRTC = CMultiPaneFrameWnd::GetThisClass();
    WithState(pane, [&](auto& state) {
        state.tabbedControlBarRTC = dwTabbedStyle & AFX_CBRS_OUTLOOK_TABS
            ? impl__GetThisClass_CMFCOutlookBar__SAPEAUCRuntimeClass__XZ() : CTabbedPane::GetThisClass();
    });

    if (pane.m_lpszBarTemplateName) {
        if (!CreateFromTemplate(pane, *pParentWnd, dwStyle, nID, dwControlBarStyle)) return FALSE;
    } else if (!impl__CreateEx_CPane__UEAAHKPEB_WKAEBUtagRECT__PEAVCWnd__IKPEAUCCreateContext___Z(
                   pThis, 0, nullptr, dwStyle, rect, pParentWnd, nID, dwControlBarStyle, pContext)) {
        return FALSE;
    }
    WithState(pane, [&](auto& state) {
        state.parent = pParentWnd;
        state.visible = (dwStyle & WS_VISIBLE) != 0;
    });
    pane.SetPaneAlignment(dwStyle & CBRS_ALIGN_ANY);
    pane.EnableGripper(bHasGripper);
    pane.SetWindowText(lpszCaption ? lpszCaption : L"");
    return TRUE;
}

// Symbol: ?Create@CDockablePane@@UEAAHPEB_WPEAVCWnd@@VCSize@@HIKKK@Z
extern "C" int MS_ABI impl__Create_CDockablePane__UEAAHPEB_WPEAVCWnd__VCSize__HIKKK_Z(
    CDockablePane* pThis, const wchar_t* lpszCaption, CWnd* pParentWnd, CSize sizeDefault,
    int bHasGripper, unsigned int nID, unsigned long dwStyle, unsigned long dwTabbedStyle, unsigned long dwControlBarStyle) {
    return pThis->Create(lpszCaption, pParentWnd, static_cast<const RECT&>(RECT{0, 0, sizeDefault.cx, sizeDefault.cy}), bHasGripper, nID, dwStyle,
                         dwTabbedStyle, dwControlBarStyle, nullptr);
}

// Symbol: ?CreateEx@CDockablePane@@UEAAHKPEB_WPEAVCWnd@@AEBUtagRECT@@HIKKKPEAUCCreateContext@@@Z
extern "C" int MS_ABI impl__CreateEx_CDockablePane__UEAAHKPEB_WPEAVCWnd__AEBUtagRECT__HIKKKPEAUCCreateContext___Z(
    CDockablePane* pThis, unsigned long, const wchar_t* lpszCaption, CWnd* pParentWnd, const RECT& rect,
    int bHasGripper, unsigned int nID, unsigned long dwStyle, unsigned long dwTabbedStyle,
    unsigned long dwControlBarStyle, CCreateContext* pContext) {
    return pThis->Create(lpszCaption, pParentWnd, rect, bHasGripper, nID, dwStyle, dwTabbedStyle, dwControlBarStyle, pContext);
}

namespace {
// Back to the place before the pane floated.
bool DockToRecentPlace(CDockablePane& pane) {
    const HWND window = pane.m_hWnd, previous = ::GetParent(window);
    if (!pane.GetParentMiniFrame(FALSE) || !pane.DockToRecentPosition()) return false;
    if (PermanentWindow(window) != &pane) return true;
    pane.OnAfterChangeParent(PermanentWindow(previous));
    if (!pane.IsTabbed()) pane.EnableGripper(TRUE);
    if (auto* divider = DividerOf(pane)) pane.AdjustPaneToPaneContainer(divider);
    pane.AdjustDockingLayout(nullptr);
    return true;
}
}

// Symbol: ?Dock@CDockablePane@@MEAAHPEAVCBasePane@@PEBUtagRECT@@W4AFX_DOCK_METHOD@@@Z
extern "C" int MS_ABI impl__Dock_CDockablePane__MEAAHPEAVCBasePane__PEBUtagRECT__W4AFX_DOCK_METHOD___Z(
    CDockablePane* pThis, CBasePane* pTargetBar, const RECT* lpRect, int dockMethod) {
    if (!pThis->m_hWnd) return FALSE;
    if (dockMethod == DM_DBL_CLICK || dockMethod == DM_SHOW) {
        // Back to the recent place, whatever the target is.
        const auto& recent = pThis->m_recentDockInfo.m_layout;
        if (DockToRecentPlace(*pThis)) return TRUE;
        if (DividerOf(*pThis) && recent.m_recentSliderInfo.m_pRecentBarContainer) return TRUE;   // it is there
        return pThis->DockToFrameWindow(recent.m_dwRecentAlignmentToFrame,
            &recent.m_recentSliderInfo.m_rectDockedRect, 0, nullptr, -1, FALSE);
    }
    if (!pTargetBar && dockMethod == DM_MOUSE) {
        BOOL docked = FALSE;
        POINT point{};
        return ::GetCursorPos(&point) && DockPaneAtPoint(*pThis, point, docked, dockMethod) && docked;
    }
    if (!pTargetBar) return FALSE;
    return impl__Dock_CPane__MEAAHPEAVCBasePane__PEBUtagRECT__W4AFX_DOCK_METHOD___Z(pThis, pTargetBar, lpRect, dockMethod);
}

// Symbol: ?OnBeforeFloat@CDockablePane@@UEAAHAEAVCRect@@W4AFX_DOCK_METHOD@@@Z
extern "C" int MS_ABI impl__OnBeforeFloat_CDockablePane__UEAAHAEAVCRect__W4AFX_DOCK_METHOD___Z(
    CDockablePane* pThis, CRect& rect, int dockMethod) {
    return impl__OnBeforeFloat_CPane__UEAAHAEAVCRect__W4AFX_DOCK_METHOD___Z(
        pThis, rect, dockMethod);
}

namespace {
void RememberParent(CDockablePane& pane, CWnd& parent) {
    WithState(pane, [&](auto& state) {
        state.parent = &parent;
        state.visible = TRUE;
        state.tabbed = FALSE;
        state.tabWindow = nullptr;
    });
}
}

// Symbol: ?DockToFrameWindow@CDockablePane@@UEAAHKPEBUtagRECT@@KPEAVCBasePane@@HH@Z
extern "C" int MS_ABI impl__DockToFrameWindow_CDockablePane__UEAAHKPEBUtagRECT__KPEAVCBasePane__HH_Z(
    CDockablePane* pane, DWORD alignment, const RECT* requested, DWORD, CBasePane* relative, int, int outer) {
    if (!pane || !pane->m_hWnd || pane->IsAutoHideMode() || !pane->CanBeDocked() ||
        (alignment != CBRS_ALIGN_LEFT && alignment != CBRS_ALIGN_RIGHT &&
         alignment != CBRS_ALIGN_TOP && alignment != CBRS_ALIGN_BOTTOM)) return FALSE;
    auto* manager = FindPaneDockingManager(pane);
    if (!manager) return FALSE;
    auto& state = EnsureDockingState(manager);
    auto* owner = state.parentFrame;
    if (!owner || !owner->m_hWnd) return FALSE;

    RECT bounds{};
    if (requested && !::IsRectEmpty(requested)) bounds = *requested;
    else if (!::GetWindowRect(pane->m_hWnd, &bounds)) return FALSE;
    if (auto* group = TabbedParent(*pane)) group->RemovePane(pane);
    pane->RemoveFromMiniframe(owner, DM_UNKNOWN);
    if (::GetParent(pane->m_hWnd) != owner->m_hWnd) return FALSE;
    pane->m_pParentDockBar = nullptr;
    pane->m_pDockBarRow = nullptr;
    pane->ReleaseFloatingFrame();
    if (DividerOf(*pane)) {
        // The space of its old place counts for the new one.
        impl__RemoveFromDefaultPaneDivider_CDockablePane__QEAAXXZ(pane);
        manager->RecalcLayout();
    }

    CRect limited(bounds);
    manager->AdjustRectToClientArea(limited, alignment);
    const bool vertical = alignment == CBRS_ALIGN_LEFT || alignment == CBRS_ALIGN_RIGHT;
    const LONG thickness = vertical ? limited.Width() : limited.Height();
    auto* divider = impl__CreateDefaultPaneDivider_CDockablePane__SAPEAVCPaneDivider__KPEAVCWnd__PEAUCRuntimeClass___Z(
        alignment, owner, nullptr);
    if (!divider) return FALSE;
    divider->AddPane(pane);
    pane->m_pDockSite = reinterpret_cast<CDockSite*>(owner);
    pane->m_dwStyle &= ~CBRS_FLOATING;
    pane->m_bRecentFloatingState = FALSE;
    pane->m_recentDockInfo.m_layout.m_dwRecentAlignmentToFrame = alignment;
    pane->SetPaneAlignment(alignment);
    pane->EnableGripper(TRUE);
    RememberParent(*pane, *owner);
    RegisterDockedPane(*manager, *pane);
    if (relative && relative != pane) {
        const auto before = std::find(state.panes.begin(), state.panes.end(), relative);
        if (before != state.panes.end()) {
            const auto index = before - state.panes.begin();
            auto existing = std::find(state.panes.begin(), state.panes.end(), pane);
            state.panes.erase(existing);
            state.panes.insert(state.panes.begin() + (std::min)(index, static_cast<decltype(index)>(state.panes.size())), pane);
        }
    }
    RegisterFrameEdgeDivider(*manager, *divider, (std::max)(1L, thickness), outer != 0, relative);
    if (!(::GetWindowLongPtrW(pane->m_hWnd, GWL_STYLE) & WS_VISIBLE)) {
        // It stays hidden until the program shows it.
        ::SetWindowPos(pane->m_hWnd, nullptr, 0, 0, limited.Width(), limited.Height(), SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE);
        manager->HidePane(pane);
    }
    const HWND window = pane->m_hWnd;
    pane->AdjustDockingLayout(nullptr);
    if (PermanentWindow(window) == pane) ::SetFocus(window);
    if (PermanentWindow(window) == pane) pane->OnAfterDock(pane, nullptr, DM_UNKNOWN);
    return TRUE;
}

namespace {
void ShowFloatingPane(CDockablePane& pane, CPaneFrameWnd& mini, BOOL show) {
    ::ShowWindow(pane.m_hWnd, show ? SW_SHOWNA : SW_HIDE);
    WithState(pane, [&](auto& state) { state.visible = show; });
    if (auto* manager = FindPaneDockingManager(&pane)) {
        auto& hidden = EnsureDockingState(manager).hiddenPanes;
        if (show) hidden.erase(&pane);
        else hidden.insert(&pane);
    }
    const HWND frame = mini.m_hWnd;
    mini.OnShowPane(&pane, show);
    // The frame is visible as long as one of its panes is, even when the user has closed it before.
    if (PermanentWindow(frame) != &mini) return;
    const bool visible = show || mini.GetVisiblePaneCount() > 0;
    if (visible != (::IsWindowVisible(frame) != FALSE)) ::ShowWindow(frame, visible ? SW_SHOWNA : SW_HIDE);
}
}

// Symbol: ?ShowPane@CDockablePane@@UEAAXHHH@Z
extern "C" void MS_ABI impl__ShowPane_CDockablePane__UEAAXHHH_Z(CDockablePane* pThis, int bShow, int bDelay, int bActivate) {
    if (auto* mini = pThis->IsTabbed() ? nullptr : pThis->GetParentMiniFrame(FALSE)) {
        ShowFloatingPane(*pThis, *mini, bShow);
        return;
    }
    auto* divider = pThis->m_hWnd && !pThis->IsAutoHideMode() ? DividerOf(*pThis) : nullptr;
    auto* manager = divider ? FindPaneDockingManager(pThis) : nullptr;
    if (!manager) {
        if (pThis->m_hWnd && pThis->IsAutoHideMode()) pThis->Slide(bShow, TRUE);
        else impl__ShowPane_CBasePane__UEAAXHHH_Z(pThis, bShow, bDelay, bActivate);
        return;
    }
    if (bShow) {
        // The pane gets back its share, at most half of the container.
        auto& percent = Of(*pThis).m_nLastPercent;
        percent = (std::min)(percent + 1, 50);
        ::ShowWindow(pThis->m_hWnd, SW_SHOWNOACTIVATE);
        pThis->AdjustPaneToPaneContainer(divider);
        manager->ShowPane(pThis, bDelay);
    } else {
        manager->HidePane(pThis);
    }
    if (!bDelay) pThis->AdjustDockingLayout(nullptr);
}

CDockablePane::CDockablePane()
    : m_rectCloseButton{}, m_bPrepareToFloat(false), m_bReadyToFloat(false), m_cyGripper(0), m_nLastPercent(100),
      m_nBorderSize(0), m_bHasGripper(FALSE), m_bActive(FALSE), m_bEnableAutoHideAll(TRUE), m_dwSCBStyle(0),
      m_rectRedraw{}, m_bPinState(FALSE), m_nAutoHideConditionTimerID(0), m_nSlideTimer(0), m_nSlideStep(0),
      m_nSlideDelta(0), m_rectRestored{}, m_bIsSliding(FALSE), m_bIsResizing(FALSE), m_bIsHiding(FALSE),
      m_ahSlideMode(impl__m_ahSlideModeGlobal_CDockingManager__2IA) {
    WithState(*this, [](auto& state) { state.canFloat = TRUE; });
}

CDockablePane::~CDockablePane() {
    if (m_hWnd) RemovePaneTab(this, ::GetParent(m_hWnd));
    EndAutoHide(FALSE);
    SetToolTip(*this, false);
    if (auto* button = WithState(*this, [](auto& state) { return state.autoHideButton; })) {
        auto* bar = button->m_pParentBar;
        if (!bar || !bar->RemoveAutoHideWindow(this)) button->ReplacePane(nullptr);
    }
    SetDivider(*this, nullptr);
}

BOOL CDockablePane::CanBeAttached() const { return TRUE; }

// Only a pane that is docked at a side of the frame can be hidden there.
BOOL CDockablePane::CanAutoHide() const {
    if (!CBasePane::CanAutoHide() || !DividerOf(*this)) return FALSE;
    const auto* manager = FindDockingState(FindPaneDockingManager(this));
    return manager && manager->enabledAutoHideAlignment != 0;
}

void CDockablePane::EnableAutohideAll() { m_bEnableAutoHideAll = TRUE; }

const AFX_MSGMAP* AFXAPI CDockablePane::GetThisMessageMap() {
    return &openmfc::detail::pane15msgmap::classCDockablePane_msgmap;
}

const AFX_MSGMAP* CDockablePane::GetMessageMap() const {
    return GetThisMessageMap();
}

void CDockablePane::OnTimer(UINT_PTR timer) {
    impl__OnTimer_CDockablePane__IEAAX_K_Z(this, timer);
}

void CDockablePane::PostNcDestroy() {
    EndAutoHide(FALSE);
    const HWND tabWindow = WithState(*this, [](auto& state) {
        state.tabbed = FALSE;
        state.parent = nullptr;
        return std::exchange(state.tabWindow, nullptr);
    });
    RemovePaneTab(this, tabWindow);
    SetDivider(*this, nullptr);
    if (auto* manager = FindPaneDockingManager(this)) RemoveDockingPane(manager, this);
    CPane::PostNcDestroy();
}

CMFCAutoHideBar* CDockablePane::BeginAutoHide(
    CDockingManager& manager, DWORD alignment, CMFCAutoHideBar* bar, BOOL useTimer) {
    if (IsAutoHideMode()) return AutoHideBarOf(*this);
    if (!m_hWnd || !CBasePane::CanAutoHide()) return nullptr;
    auto& managerState = EnsureDockingState(&manager);
    auto* frame = managerState.parentFrame;
    if (!frame || !frame->m_hWnd) return nullptr;
    alignment &= CBRS_ALIGN_ANY;
    auto* site = FindAutoHideDockSite(manager, alignment);
    if (!site) return nullptr;

    StoreRecentDockSiteInfo();
    openmfc::docking_state::PaneAutoHideRestore restore;
    restore.manager = &manager;
    restore.parent = ::GetParent(m_hWnd);
    restore.frame = frame->m_hWnd;
    auto* previous = DividerOf(*this);
    restore.previousDivider = previous ? previous->m_hWnd : nullptr;
    restore.dividerVisible = ::IsWindowVisible(restore.previousDivider);
    restore.alignment = m_dwStyle & CBRS_ALIGN_ANY;
    restore.visible = (::GetWindowLongPtrW(m_hWnd, GWL_STYLE) & WS_VISIBLE) != 0;
    restore.registered = ContainsPtr(managerState.panes, static_cast<CBasePane*>(this));
    restore.hidden = managerState.hiddenPanes.count(this) != 0;
    restore.floating = managerState.floatingPanes.count(this) != 0;
    auto* tabs = TabControlForWindow(restore.parent);
    const int tab = FindPaneTab(tabs, this);
    if (tab >= 0) {
        restore.tabVisible = tabs->IsTabVisible(tab) != FALSE;
        restore.tabActive = tabs->GetActiveTab() == tab;
    }
    if (!::GetWindowRect(m_hWnd, &restore.bounds)) return nullptr;
    ::MapWindowPoints(nullptr, restore.parent, reinterpret_cast<POINT*>(&restore.bounds), 2);

    auto* divider = impl__CreateDefaultPaneDivider_CDockablePane__SAPEAVCPaneDivider__KPEAVCWnd__PEAUCRuntimeClass___Z(
        alignment, frame, nullptr);
    if (!divider) return nullptr;
    const HWND slider = divider->m_hWnd;
    ::ShowWindow(slider, SW_HIDE);
    bar = AttachAutoHideBar(manager, *site, *this, bar, alignment);
    if (!bar || (restore.parent != restore.frame && !::SetParent(m_hWnd, restore.frame))) {
        if (bar) bar->RemoveAutoHideWindow(this);
        ::DestroyWindow(slider);
        PruneAutoHideBars(manager);
        return nullptr;
    }

    restore.reservedDivider = previous && tab < 0 &&
        openmfc::detail::ReserveDividerPane(*previous, *this, restore.bounds);
    restore.divider = slider;
    {
        std::lock_guard<std::mutex> lock(g_paneCoreStateMutex_Mfccore);
        auto& state = g_paneCoreState_Mfccore[this];
        state.autoHideRestore = restore;
        state.parent = frame;
        state.tabbed = FALSE;
    }
    if (tab >= 0) tabs->ShowTab(tab, FALSE, FALSE, FALSE);
    m_pDockSite = reinterpret_cast<CDockSite*>(frame);
    m_dwStyle = (m_dwStyle & ~CBRS_ALIGN_ANY) | alignment;
    SetPaneAlignment(alignment);
    m_bPinState = TRUE;
    m_ahSlideMode = impl__m_ahSlideModeGlobal_CDockingManager__2IA;

    divider->m_dividerData.bAutoHideMode = TRUE;
    divider->AddPane(this);
    previous = As<CPaneDivider>(PermanentWindow(restore.previousDivider));
    if (previous && !previous->GetFirstPane()) ::ShowWindow(previous->m_hWnd, SW_HIDE);
    manager.HidePane(this);
    managerState.floatingPanes.erase(this);
    if (restore.reservedDivider) manager.RecalcLayout();
    impl__AlignAutoHidePane_CDockingManager__QEAAXPEAVCPaneDivider__H_Z(&manager, divider, TRUE);
    if (useTimer) {
        ::ShowWindow(slider, SW_SHOWNOACTIVATE);
        ::ShowWindow(m_hWnd, SW_SHOWNOACTIVATE);
        Slide(FALSE, TRUE);
        ::SetFocus(frame->m_hWnd);
    } else {
        Slide(FALSE, FALSE);
    }
    // The buttons of the caption change.
    if (tab >= 0) EnableGripper(TRUE);
    SetWindowPos(nullptr, -1, -1, -1, -1, frameChanged & ~SWP_NOACTIVATE | SWP_NOREDRAW, nullptr);
    return bar;
}

namespace {
void ForgetHiddenTab(const CDockablePane& pane);
}

void CDockablePane::EndAutoHide(BOOL restoreWindow) {
    ForgetHiddenTab(*this);
    std::optional<openmfc::docking_state::PaneAutoHideRestore> restore;
    CMFCAutoHideBar* bar = nullptr;
    {
        std::lock_guard<std::mutex> lock(g_paneCoreStateMutex_Mfccore);
        auto& states = g_paneCoreState_Mfccore;
        const auto found = states.find(this);
        if (found == states.end() || !found->second.autoHideRestore) return;
        auto& state = found->second;
        restore = std::exchange(state.autoHideRestore, std::nullopt);
        bar = static_cast<CMFCAutoHideBar*>(state.autoHideBar);
    }
    m_bPinState = FALSE;
    KillPaneTimer(*this, m_nSlideTimer);
    KillPaneTimer(*this, m_nAutoHideConditionTimerID);
    m_bIsSliding = m_bIsHiding = FALSE;
    if (bar) bar->RemoveAutoHideWindow(this);

    SetDivider(*this, nullptr);
    if (::IsWindow(restore->divider)) ::DestroyWindow(restore->divider);
    if (!restoreWindow || !m_hWnd) {
        if (restore->reservedDivider) openmfc::detail::ForgetDividerPane(*this);
        RemovePaneTab(this, restore->parent);
        RemoveDockingPane(restore->manager, this);
        return;
    }

    auto* tabs = TabControlForWindow(restore->parent);
    const int tab = FindPaneTab(tabs, this);
    const HWND parent = ::IsWindow(restore->parent) ? restore->parent : restore->frame;
    if (parent && parent != ::GetParent(m_hWnd)) ::SetParent(m_hWnd, parent);
    m_dwStyle = (m_dwStyle & ~CBRS_ALIGN_ANY) | restore->alignment;
    SetPaneAlignment(restore->alignment);
    const RECT& bounds = restore->bounds;
    SetWindowPos(nullptr, bounds.left, bounds.top, bounds.right - bounds.left, bounds.bottom - bounds.top,
        SWP_NOACTIVATE | SWP_NOZORDER, nullptr);
    auto* oldWindow = PermanentWindow(restore->previousDivider);
    auto* restoredDivider = restore->reservedDivider ? openmfc::detail::ReservedPaneDivider(*this) :
        oldWindow && oldWindow->IsKindOf(RUNTIME_CLASS(CPaneDivider)) ? static_cast<CPaneDivider*>(oldWindow) : nullptr;
    if (restoredDivider) {
        restoredDivider->AddPane(this);
        ::ShowWindow(restoredDivider->m_hWnd, restore->dividerVisible ? SW_SHOWNOACTIVATE : SW_HIDE);
    }
    auto* parentWindow = PermanentWindow(parent);
    {
        std::lock_guard<std::mutex> lock(g_paneCoreStateMutex_Mfccore);
        auto& state = g_paneCoreState_Mfccore[this];
        state.parent = parentWindow;
        state.visible = restore->visible;
        state.tabbed = tab >= 0;
        state.tabWindow = tab >= 0 ? parent : nullptr;
    }
    EnableGripper(tab < 0);
    if (restore->registered) {
        auto& state = EnsureDockingState(restore->manager);
        if (restore->hidden) state.hiddenPanes.insert(this);
        else state.hiddenPanes.erase(this);
        if (restore->floating) state.floatingPanes.insert(this);
    } else {
        RemoveDockingPane(restore->manager, this);
    }
    if (tab >= 0) {
        tabs->ShowTab(tab, restore->tabVisible, TRUE, FALSE);
        if (restore->tabActive) tabs->ActivateTab(tab);
    } else {
        ::ShowWindow(m_hWnd, restore->visible ? SW_SHOWNOACTIVATE : SW_HIDE);
    }
    if (restore->reservedDivider) {
        openmfc::detail::ForgetDividerPane(*this);
        if (restoredDivider) openmfc::detail::RefreshDividerPanes(restoredDivider);
        if (restore->manager) restore->manager->RecalcLayout();
    }
}

namespace {
struct HiddenTab {
    HWND window;
    HWND group;
    int order;
    bool active;
};

std::unordered_map<const CDockablePane*, HiddenTab>& HiddenTabs() {
    static thread_local std::unordered_map<const CDockablePane*, HiddenTab> tabs;
    return tabs;
}

void ForgetHiddenTab(const CDockablePane& pane) { HiddenTabs().erase(&pane); }

// The tabs of the group that was hidden together with this pane, in their old order.
std::vector<HiddenTab> TabsHiddenWith(const CDockablePane& pane) {
    std::vector<HiddenTab> tabs;
    const auto own = HiddenTabs().find(&pane);
    if (own == HiddenTabs().end()) return tabs;
    for (const auto& [other, tab] : HiddenTabs())
        if (tab.group == own->second.group) tabs.push_back(tab);
    std::sort(tabs.begin(), tabs.end(), [](const auto& left, const auto& right) { return left.order < right.order; });
    return tabs;
}

// The site brings back all tabs of a group, whatever tab was asked.
void LeaveAutoHideMode(CDockablePane& pane) {
    auto* bar = AutoHideBarOf(pane);
    if (bar && bar->m_pParentDockBar) {
        impl__UnSetAutoHideMode_CAutoHideDockSite__QEAAXPEAVCMFCAutoHideBar___Z(bar->m_pParentDockBar, bar);
        return;
    }
    const auto tabs = TabsHiddenWith(pane);
    if (tabs.empty()) return pane.UnSetAutoHideMode(nullptr);
    CDockablePane* first = nullptr;
    for (const auto& tab : tabs) {
        auto* member = As<CDockablePane>(PermanentWindow(tab.window));
        if (!member || !member->IsAutoHideMode()) continue;
        member->UnSetAutoHideMode(first);
        if (!first) first = member;
    }
}

// A pane that was hidden as a tab returns to its group or, if that is gone, to a new one.
void RejoinTabGroup(CDockablePane& pane, const HiddenTab& tab, CDockablePane* first, DWORD alignment, const CRect& bounds) {
    if (first) pane.SetPaneAlignment(first->GetCurrentAlignment());       // only the first one returns to its own side
    if (auto* group = As<CBaseTabbedPane>(PermanentWindow(tab.group))) {
        group->AddTab(&pane, TRUE, tab.active || !first, TRUE);
        if (!first) group->ShowPane(TRUE, FALSE, FALSE);
    } else if (first) {
        pane.AttachToTabWnd(first, DM_SHOW, tab.active, nullptr);
    } else {
        pane.DockToFrameWindow(alignment, bounds, 0, nullptr, -1, FALSE);
    }
    if (PermanentWindow(tab.window) == &pane) pane.ShowPane(TRUE, FALSE, tab.active);
}
}

void openmfc::detail::mfccore::RememberHiddenTab(const CDockablePane& pane, HWND group, int order, bool active) {
    if (pane.IsAutoHideMode()) HiddenTabs()[&pane] = {pane.m_hWnd, group, order, active};
}

CMFCAutoHideBar* CDockablePane::SetAutoHideMode(BOOL mode, DWORD alignment, CMFCAutoHideBar* requestedBar, BOOL useTimer) {
    if (!!mode == !!IsAutoHideMode()) return requestedBar;
    if (mode) {
        auto* manager = FindPaneDockingManager(this);
        return manager ? BeginAutoHide(*manager, alignment, requestedBar, useTimer) : nullptr;
    }

    auto* manager = WithState(*this, [](auto& state) {
        return state.autoHideRestore ? state.autoHideRestore->manager : nullptr;
    });
    LeaveAutoHideMode(*this);
    if (manager) PruneAutoHideBars(*manager);
    return requestedBar;
}

BOOL CDockablePane::IsAutoHideMode() const { return m_bPinState; }
BOOL CDockablePane::IsTabbed() const { return impl__IsTabbed_CPane__UEBAHXZ(this); }

// Symbol: ?m_sizeDragSensitivity@CDockablePane@@1VCSize@@A
extern "C" SIZE impl__m_sizeDragSensitivity_CDockablePane__1VCSize__A = {
    ::GetSystemMetrics(SM_CXDRAG), ::GetSystemMetrics(SM_CYDRAG)
};

// Symbol: ?AdjustPaneToPaneContainer@CDockablePane@@MEAAXPEAVCPaneDivider@@@Z
extern "C" void MS_ABI impl__AdjustPaneToPaneContainer_CDockablePane__MEAAXPEAVCPaneDivider___Z(
    CDockablePane*, void*) {}   // The layout of the frame arranges the panes.

namespace {
CBaseTabbedPane* TabGroupFor(CDockablePane& pane) {
    auto* group = As<CBaseTabbedPane>(&pane);
    return group ? group : TabbedParent(pane);
}

void CommitNewTabGroup(CDockablePane& target, CBaseTabbedPane& group, CWnd* oldParent) {
    // The group of a hidden pane is hidden too.
    const bool shown = (::GetWindowLongPtrW(target.m_hWnd, GWL_STYLE) & WS_VISIBLE) != 0 || target.IsTabbed();
    if (shown) ::ShowWindow(group.m_hWnd, SW_SHOWNOACTIVATE);
    if (auto* divider = DividerOf(target)) {
        if (divider->ReplacePane(&target, &group)) SetDivider(target, nullptr);
    }
    auto* manager = FindPaneDockingManager(&group);
    if (manager) impl__ReplacePane_CDockingManager__QEAAHPEAVCDockablePane__0_Z(manager, &target, &group);
    if (oldParent && oldParent->IsKindOf(RUNTIME_CLASS(CPaneFrameWnd))) {
        auto* frame = static_cast<CPaneFrameWnd*>(oldParent);
        frame->ReplacePane(&target, &group);
        target.m_dwStyle &= ~CBRS_FLOATING;
        group.m_dwStyle |= CBRS_FLOATING;
        group.m_recentDockInfo.m_layout = target.m_recentDockInfo.m_layout;
        group.m_recentDockInfo.m_layout.m_pBar = &group;
        group.m_recentDockInfo.m_layout.m_nRecentTabNumber = -1;
        {
            std::lock_guard<std::mutex> lock(g_paneCoreStateMutex_Mfccore);
            const auto record = g_paneCoreState_Mfccore.find(&target);
            if (record != g_paneCoreState_Mfccore.end()) {
                auto restore = std::exchange(record->second.floatRestore, std::nullopt);
                record->second.floatingFrame = nullptr;
                if (restore) {
                    if (restore->tabGroup) restore->parent = restore->owner;
                    restore->tabGroup = nullptr;
                    restore->tabIndex = -1;
                    g_paneCoreState_Mfccore[&group].floatRestore = restore;
                }
            }
            auto& state = g_paneCoreState_Mfccore[&group];
            state.parent = oldParent;
            state.floatingFrame = frame->m_hWnd;
        }
        openmfc::detail::TransferDividerPane(target, group);
        if (manager) {
            AddDockingPane(manager, &group);
            EnsureDockingState(manager).floatingPanes.insert(&group);
        }
        frame->OnPaneRecalcLayout();
    }
}

struct IncomingTab {
    CDockablePane* pane;
    CBaseTabbedPane* oldGroup = nullptr;
    std::wstring label;
    UINT image = static_cast<UINT>(-1);
    BOOL visible = TRUE;
    BOOL detachable = TRUE;
};

struct AbsorbedTabGroup {
    CBaseTabbedPane* group;
    CBaseTabbedPane* parent;
};

bool CollectIncomingTabs(CDockablePane& target, IncomingTab tab,
    std::vector<IncomingTab>& incoming, std::vector<AbsorbedTabGroup>& absorbed) {
    auto* pane = tab.pane;
    if (pane == &target || !::IsWindow(pane->m_hWnd) || pane->IsAutoHideMode() ||
        !pane->CanBeDocked() || !pane->CanBeAttached() || !target.CanAcceptPane(pane)) return false;
    if (!pane->IsKindOf(RUNTIME_CLASS(CBaseTabbedPane))) {
        incoming.push_back(std::move(tab));
        return true;
    }
    auto* group = static_cast<CBaseTabbedPane*>(pane);
    auto* tabs = group->GetTabs();
    const auto* state = tabs ? FindTabCtrlState(tabs) : nullptr;
    if (!state || state->tabs.empty()) return false;
    for (const auto& child : state->tabs) {
        if (!child.window || ::GetParent(child.window->m_hWnd) != tabs->m_hWnd ||
            !child.window->IsKindOf(RUNTIME_CLASS(CDockablePane))) return false;
        if (!CollectIncomingTabs(target, {static_cast<CDockablePane*>(child.window), group,
                child.label, child.image, tab.visible && child.visible, child.detachable}, incoming, absorbed))
            return false;
    }
    absorbed.push_back({group, tab.oldGroup});
    return true;
}

struct StagedTab {
    HWND window;
    HWND parent;
    RECT bounds;
    bool visible;
    int index = -1;
};
}

CDockablePane* openmfc::detail::AttachContainerTabs(CDockablePane& target, CWnd& sourceHost,
    const std::vector<CDockablePane*>& panes, void* sourceManager) {
    if (!::IsWindow(target.m_hWnd) || target.IsAutoHideMode()) return nullptr;
    auto* group = TabGroupFor(target);
    const HWND targetWindow = group ? group->m_hWnd : target.m_hWnd;

    std::vector<IncomingTab> incoming;
    std::vector<AbsorbedTabGroup> absorbed;
    for (auto* pane : panes) {
        if (!pane || ::GetParent(pane->m_hWnd) != sourceHost.m_hWnd) return nullptr;
        if (pane->m_hWnd == targetWindow || ::IsChild(pane->m_hWnd, targetWindow)) return nullptr;
        if (!(::GetWindowLongPtrW(pane->m_hWnd, GWL_STYLE) & WS_VISIBLE)) continue;
        if (!CollectIncomingTabs(target, IncomingTab{pane}, incoming, absorbed)) return nullptr;
    }
    if (incoming.empty()) return nullptr;

    const bool createGroup = group == nullptr;
    const HWND targetParent = ::GetParent(target.m_hWnd);
    auto* oldParent = PermanentWindow(targetParent);
    CGlobalUtils utils;
    auto* oldManager = utils.GetDockingManager(&sourceHost);
    std::vector<StagedTab> staged;
    staged.reserve(incoming.size() + (createGroup ? 1 : 0));
    if (createGroup) {
        group = target.CreateTabbedPane();
        if (!group) return nullptr;
    }
    auto* tabs = group->GetTabs();
    if (!tabs || !::IsWindow(tabs->m_hWnd)) {
        if (createGroup) group->DestroyWindow();
        return nullptr;
    }
    const int previousActive = tabs->GetActiveTab();
    int lastVisible = -1;
    // Keep the source tree and membership intact until every page has been inserted.
    auto stage = [&](const IncomingTab& tab) {
        auto* pane = tab.pane;
        StagedTab window{pane->m_hWnd, ::GetParent(pane->m_hWnd), {},
            (::GetWindowLongPtrW(pane->m_hWnd, GWL_STYLE) & WS_VISIBLE) != 0};
        if (!::GetWindowRect(window.window, &window.bounds)) return false;
        ::MapWindowPoints(nullptr, window.parent, reinterpret_cast<POINT*>(&window.bounds), 2);
        ::SetLastError(ERROR_SUCCESS);
        if (!::SetParent(window.window, tabs->m_hWnd) && ::GetLastError() != ERROR_SUCCESS) return false;
        staged.push_back(window);
        const int index = tabs->GetTabsCount();
        if (!tabs->InsertTab(pane, tab.oldGroup ? tab.label.c_str() : nullptr, index, tab.image, tab.detachable))
            return false;
        staged.back().index = index;
        tabs->ShowTab(index, tab.visible, TRUE, FALSE);
        if (tab.visible) lastVisible = index;
        return true;
    };
    auto rollback = [&] {
        for (auto it = staged.rbegin(); it != staged.rend(); ++it) {
            if (it->index >= 0) tabs->RemoveTab(it->index);
            ::SetParent(it->window, it->parent);
            const RECT& rect = it->bounds;
            ::SetWindowPos(it->window, nullptr, rect.left, rect.top, rect.right - rect.left, rect.bottom - rect.top,
                SWP_NOZORDER | SWP_NOACTIVATE | (it->visible ? SWP_SHOWWINDOW : SWP_HIDEWINDOW));
        }
        tabs->SetActiveTab(previousActive);
        if (createGroup) group->DestroyWindow();
    };
    if (createGroup && !stage({&target, nullptr, {}, static_cast<UINT>(-1),
            (::GetWindowLongPtrW(target.m_hWnd, GWL_STYLE) & WS_VISIBLE) != 0})) {
        rollback();
        return nullptr;
    }
    for (const auto& tab : incoming) {
        if (!stage(tab)) {
            rollback();
            return nullptr;
        }
    }

    auto* sourceFrame = sourceHost.IsKindOf(CMultiPaneFrameWnd::GetThisClass())
        ? static_cast<CMultiPaneFrameWnd*>(&sourceHost) : nullptr;
    auto removeSourcePane = [&](CDockablePane& pane, CBaseTabbedPane* originalGroup) {
        if (originalGroup) {
            originalGroup->RemovePane(&pane);
        } else if (sourceFrame && sourceFrame->GetContainerManager() == sourceManager) {
            sourceFrame->RemovePane(&pane);
        } else {
            DetachContainerPane(sourceManager, pane);
        }
        SetDivider(pane, nullptr);
        if (oldManager) RemoveDockingPane(oldManager, &pane);
    };
    if (createGroup) {
        FinishTabInsertion(*group, target, targetParent);
        CommitNewTabGroup(target, *group, oldParent);
    }
    size_t stageIndex = createGroup ? 1 : 0;
    for (const auto& tab : incoming) {
        FinishTabInsertion(*group, *tab.pane, staged[stageIndex++].parent);
        removeSourcePane(*tab.pane, tab.oldGroup);
    }
    for (const auto& old : absorbed) {
        old.group->ReleaseFloatingFrame();
        removeSourcePane(*old.group, old.parent);
        old.group->DestroyWindow();
    }
    if (sourceFrame) {
        if (!sourceFrame->GetPane())
            ::PostMessageW(sourceHost.m_hWnd, impl__AFX_WM_CHECKEMPTYMINIFRAME__3IA, 0, 0);
        else if (!sourceFrame->GetFirstVisiblePane())
            ::ShowWindow(sourceHost.m_hWnd, SW_HIDE);
    } else if (oldManager) {
        oldManager->RecalcLayout();
    }
    if (auto* divider = DividerOf(*group)) RefreshDividerPanes(divider);
    tabs->RefreshTabs();
    if (lastVisible >= 0) tabs->ActivateTab(lastVisible);
    return group;
}

// Symbol: ?AttachToTabWnd@CDockablePane@@UEAAPEAV1@PEAV1@W4AFX_DOCK_METHOD@@HPEAPEAV1@@Z
extern "C" void* MS_ABI impl__AttachToTabWnd_CDockablePane__UEAAPEAV1_PEAV1_W4AFX_DOCK_METHOD__HPEAPEAV1__Z(
    CDockablePane* pane, CDockablePane* target, int, int activate, CDockablePane** result) {
    if (result) *result = nullptr;
    if (!pane || !target || pane == target || !pane->m_hWnd || !target->m_hWnd ||
        pane->IsAutoHideMode() || target->IsAutoHideMode()) return nullptr;

    if (auto* own = TabbedParent(*pane); own && own == TabGroupFor(*target)) {
        // It is a tab there.
        if (activate) own->GetTabs()->SetActiveTab(FindPaneTab(own->GetTabs(), pane));
        if (result) *result = own;
        return pane;
    }
    if (!TabGroupFor(*target)) {
        target->StoreRecentDockSiteInfo();
        // A group needs the place of a docked or floating pane.
        if (!DividerOf(*target) && !target->GetParentMiniFrame(FALSE)) return nullptr;
    }
    auto* mini = pane->GetParentMiniFrame(FALSE);
    const HWND sourceFrame = mini && mini != target->GetParentMiniFrame(FALSE) ? mini->m_hWnd : nullptr;
    auto* sourceManager = FindPaneDockingManager(pane);
    auto* sourceGroup = TabbedParent(*pane);
    auto* group = TabGroupFor(*target);
    if (group == pane || (group && ::IsChild(pane->m_hWnd, group->m_hWnd))) return nullptr;

    const bool createGroup = group == nullptr;
    const HWND targetParent = ::GetParent(target->m_hWnd);
    auto* oldParent = PermanentWindow(targetParent);
    const auto targetStyle = ::GetWindowLongPtrW(target->m_hWnd, GWL_STYLE);
    RECT targetBounds{};
    if (createGroup) {
        ::GetWindowRect(target->m_hWnd, &targetBounds);
        ::MapWindowPoints(nullptr, targetParent, reinterpret_cast<POINT*>(&targetBounds), 2);
        group = target->CreateTabbedPane();
        if (!group) return nullptr;
        CommitNewTabGroup(*target, *group, oldParent);
        if (!group->AddTab(target, TRUE, TRUE, TRUE)) {
            group->DestroyWindow();
            return nullptr;
        }
    }

    if (!group->AddTab(pane, TRUE, activate, TRUE)) {
        if (createGroup) {
            group->RemovePane(target);
            ::SetWindowPos(target->m_hWnd, nullptr, targetBounds.left, targetBounds.top,
                targetBounds.right - targetBounds.left, targetBounds.bottom - targetBounds.top,
                SWP_NOACTIVATE | SWP_NOZORDER | (targetStyle & WS_VISIBLE ? SWP_SHOWWINDOW : SWP_HIDEWINDOW));
            group->DestroyWindow();
        }
        return nullptr;
    }

    if (sourceGroup && sourceGroup != group) {
        sourceGroup->RemovePane(pane);
    } else if (auto* source = As<CPaneFrameWnd>(PermanentWindow(sourceFrame))) {
        source->RemovePane(pane, FALSE, FALSE);
    }
    if (::IsWindow(sourceFrame)) ::PostMessageW(sourceFrame, impl__AFX_WM_CHECKEMPTYMINIFRAME__3IA, 0, 0);
    SetDivider(*pane, nullptr);
    if (sourceManager) RemoveDockingPane(sourceManager, pane);
    // The group has the caption.
    if (createGroup) target->EnableGripper(FALSE);
    pane->EnableGripper(FALSE);
    const HWND window = pane->m_hWnd;
    pane->OnAfterDock(group, nullptr, DM_SHOW);
    if (PermanentWindow(window) != pane) return nullptr;
    pane->AdjustDockingLayout(nullptr);
    if (result) *result = group;
    return pane;
}

namespace {
// Panes that are hidden automatically slide over the edge of the dock site
// with their button. Returns that dock site in coordinates of the pane's parent.
std::optional<CRect> SlideEdge(const CDockablePane& pane) {
    auto* bar = AutoHideBarOf(pane);
    if (!bar || !bar->m_hWnd || !pane.m_hWnd) return std::nullopt;
    return BoundsIn(::GetParent(pane.m_hWnd), ::GetParent(bar->m_hWnd));
}

DWORD SlideSide(const CDockablePane& pane, BOOL rtl) {
    const DWORD side = pane.GetCurrentAlignment();
    if (rtl && side == CBRS_ALIGN_LEFT) return CBRS_ALIGN_RIGHT;
    if (rtl && side == CBRS_ALIGN_RIGHT) return CBRS_ALIGN_LEFT;
    return side;
}

bool SlidesVertically(const CDockablePane& pane) {
    const DWORD side = pane.GetCurrentAlignment();
    return side == CBRS_ALIGN_TOP || side == CBRS_ALIGN_BOTTOM;
}

int SlideExtent(const CDockablePane& pane, const CRect& rect) { return SlidesVertically(pane) ? rect.Height() : rect.Width(); }

BOOL IsRightToLeft(HWND window) { return (::GetWindowLongPtrW(window, GWL_EXSTYLE) & WS_EX_LAYOUTRTL) != 0; }

void ShowSlidingPane(CDockablePane& pane, bool show) {
    const int command = show ? SW_SHOWNOACTIVATE : SW_HIDE;
    ::ShowWindow(pane.m_hWnd, command);
    if (auto* divider = DividerOf(pane)) ::ShowWindow(divider->m_hWnd, command);
}

// The divider is at the inner side of the pane.
void MoveDividerToPane(CDockablePane& pane, CPaneDivider& divider, const CRect& bounds) {
    CPoint origin = BoundsInParent(divider).TopLeft();
    const CSize size = BoundsInParent(divider).Size();
    switch (pane.GetCurrentAlignment()) {
    case CBRS_ALIGN_LEFT: origin.x = bounds.right; break;
    case CBRS_ALIGN_TOP: origin.y = bounds.bottom; break;
    case CBRS_ALIGN_RIGHT: origin.x = bounds.left - size.cx; break;
    case CBRS_ALIGN_BOTTOM: origin.y = bounds.top - size.cy; break;
    }
    ::SetWindowPos(divider.m_hWnd, nullptr, origin.x, origin.y, 0, 0, SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
}

// Puts the pane where it starts to slide into the frame: under its dock site.
void PrepareToSlideOut(CDockablePane& pane, CPaneDivider& divider) {
    if (!pane.IsWindowVisible()) {
        // The frame may have another size since the pane was hidden.
        impl__AlignAutoHidePane_CDockingManager__QEAAXPEAVCPaneDivider__H_Z(FindPaneDockingManager(&pane), &divider, TRUE);
    }
    CRect bounds = BoundsInParent(pane);
    if (const auto edge = SlideEdge(pane)) {
        const CSize size = bounds.Size();
        CPoint start = bounds.TopLeft();
        switch (pane.GetCurrentAlignment()) {
        case CBRS_ALIGN_LEFT: start.x = edge->right - size.cx; break;
        case CBRS_ALIGN_TOP: start.y = edge->bottom - size.cy; break;
        case CBRS_ALIGN_RIGHT: start.x = edge->left; break;
        case CBRS_ALIGN_BOTTOM: start.y = edge->top; break;
        }
        bounds = CRect(start, size);
    }
    // The dock sites cover the part that is still outside.
    constexpr UINT raise = SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE;
    ::SetWindowPos(pane.m_hWnd, HWND_TOP, 0, 0, 0, 0, raise);
    ::SetWindowPos(divider.m_hWnd, HWND_TOP, 0, 0, 0, 0, raise);
    if (const auto* state = FindDockingState(FindPaneDockingManager(&pane))) {
        for (const auto& entry : state->dockSites)
            if (entry.autoHide) ::SetWindowPos(entry.site->m_hWnd, HWND_TOP, 0, 0, 0, 0, raise);
    }
    pane.SetWindowPos(nullptr, bounds.left, bounds.top, bounds.Width(), bounds.Height(), SWP_NOZORDER | SWP_NOACTIVATE, nullptr);
    MoveDividerToPane(pane, divider, bounds);
}
}

// Symbol: ?CalcCorrectOffset@CDockablePane@@IEAA?AVCPoint@@VCRect@@H@Z
extern "C" POINT* MS_ABI impl__CalcCorrectOffset_CDockablePane__IEAA_AVCPoint__VCRect__H_Z(
    CDockablePane* pThis, POINT* pRet, const RECT* pRect, int bIsRTL) {
    // Keeps the pane from sliding past its place at the edge.
    *pRet = POINT{};
    const auto edge = SlideEdge(*pThis);
    if (!edge) return pRet;
    switch (SlideSide(*pThis, bIsRTL)) {
    case CBRS_ALIGN_LEFT: pRet->x = (std::min)(edge->right - pRect->left, 0L); break;
    case CBRS_ALIGN_TOP: pRet->y = (std::min)(edge->bottom - pRect->top, 0L); break;
    case CBRS_ALIGN_RIGHT: pRet->x = (std::max)(edge->left - pRect->right, 0L); break;
    case CBRS_ALIGN_BOTTOM: pRet->y = (std::max)(edge->top - pRect->bottom, 0L); break;
    }
    return pRet;
}

CSize CDockablePane::CalcFixedLayout(BOOL, BOOL) {
    RECT bounds{};
    ::GetWindowRect(m_hWnd, &bounds);
    return CSize(bounds.right - bounds.left, bounds.bottom - bounds.top);
}

// Symbol: ?CalcFixedLayout@CDockablePane@@UEAA?AVCSize@@HH@Z
extern "C" SIZE* MS_ABI impl__CalcFixedLayout_CDockablePane__UEAA_AVCSize__HH_Z(
    CDockablePane* pane, SIZE* result, BOOL stretch, BOOL horizontal) {
    if (result) *result = pane ? static_cast<SIZE>(pane->CDockablePane::CalcFixedLayout(stretch, horizontal)) : SIZE{};
    return result;
}

// Symbol: ?CalcRectForSliding@CDockablePane@@IEAAXAEAVCRect@@0H@Z
extern "C" void MS_ABI impl__CalcRectForSliding_CDockablePane__IEAAXAEAVCRect__0H_Z(
    CDockablePane* pThis, CRect& rect, CRect& rectResult, int bGrow) {
    // The pane changes its size, the divider follows the side that moves.
    const auto& pane = Of(*pThis);
    if (!pane.m_bPinState) return;
    const LONG full = SlideExtent(pane, CRect(pane.m_rectRestored));
    const LONG extent = SlideExtent(pane, rect);
    const LONG next = bGrow ? (std::min)(extent + pane.m_nSlideDelta, full) : (std::max)(extent - pane.m_nSlideDelta, 0L);
    const CSize divider = rectResult.Size();
    CPoint origin = rectResult.TopLeft();
    switch (pane.GetCurrentAlignment()) {
    case CBRS_ALIGN_LEFT: origin.x = rect.right = rect.left + next; break;
    case CBRS_ALIGN_TOP: origin.y = rect.bottom = rect.top + next; break;
    case CBRS_ALIGN_RIGHT: rect.left = rect.right - next; origin.x = rect.left - divider.cx; break;
    case CBRS_ALIGN_BOTTOM: rect.top = rect.bottom - next; origin.y = rect.top - divider.cy; break;
    }
    rectResult = CRect(origin, divider);
}

// Symbol: ?CanAcceptMiniFrame@CDockablePane@@UEBAHPEAVCPaneFrameWnd@@@Z
extern "C" int MS_ABI impl__CanAcceptMiniFrame_CDockablePane__UEBAHPEAVCPaneFrameWnd___Z(
    const CDockablePane* pThis, void* pMiniFrame) {
    auto* mini = static_cast<const CPaneFrameWnd*>(pMiniFrame);
    return mini && (pThis->IsDocked() || pThis->IsInFloatingMultiPaneFrameWnd()) && mini->CanBeDockedToPane(pThis);
}

// Symbol: ?CheckAutoHideCondition@CDockablePane@@MEAAHXZ
extern "C" int MS_ABI impl__CheckAutoHideCondition_CDockablePane__MEAAHXZ(CDockablePane* pThis) {
    // The pane stays as long as it is used, or the mouse is at the pane, its divider or its button.
    const auto& pane = Of(*pThis);
    if (!pane.m_bPinState || !pane.m_hWnd || pane.m_bIsResizing || pane.m_bActive) return FALSE;
    POINT cursor{};
    ::GetCursorPos(&cursor);
    const auto below = [&](HWND window) {
        RECT bounds{};
        return ::GetWindowRect(window, &bounds) && ::PtInRect(&bounds, cursor);
    };
    if (below(pane.m_hWnd)) return FALSE;
    if (auto* divider = DividerOf(pane); divider && below(divider->m_hWnd)) return FALSE;
    const auto* button = WithState(pane, [](auto& state) { return state.autoHideButton; });
    if (button && button->m_pParentBar && button->m_pParentBar->m_hWnd) {
        POINT point = cursor;
        ::ScreenToClient(button->m_pParentBar->m_hWnd, &point);
        if (::PtInRect(button->m_rect, point)) return FALSE;
    }
    pThis->Slide(FALSE, TRUE);
    return TRUE;
}

// Symbol: ?CheckStopSlideCondition@CDockablePane@@MEAAHH@Z
extern "C" int MS_ABI impl__CheckStopSlideCondition_CDockablePane__MEAAHH_Z(CDockablePane* pThis, int bDirection) {
    const auto edge = SlideEdge(*pThis);
    if (!edge) return TRUE;
    const auto& pane = Of(*pThis);
    const CRect bounds = BoundsInParent(pane);
    if (pane.m_ahSlideMode & AFX_AHSM_STRETCH) {
        const int extent = SlideExtent(pane, bounds);
        return bDirection ? extent >= SlideExtent(pane, CRect(pane.m_rectRestored)) : extent <= 0;
    }
    switch (pane.GetCurrentAlignment()) {
    case CBRS_ALIGN_LEFT: return bDirection ? bounds.left >= edge->right : bounds.right <= edge->right;
    case CBRS_ALIGN_TOP: return bDirection ? bounds.top >= edge->bottom : bounds.bottom <= edge->bottom;
    case CBRS_ALIGN_RIGHT: return bDirection ? bounds.right <= edge->left : bounds.left >= edge->left;
    case CBRS_ALIGN_BOTTOM: return bDirection ? bounds.bottom <= edge->top : bounds.top >= edge->top;
    }
    return TRUE;
}

extern "C" void MS_ABI impl__ConvertToTabbedDocument_CBaseTabbedPane__UEAAXH_Z(CBaseTabbedPane*, int);

// Symbol: ?ConvertToTabbedDocument@CDockablePane@@UEAAXH@Z
extern "C" void MS_ABI impl__ConvertToTabbedDocument_CDockablePane__UEAAXH_Z(CDockablePane* pane, int activeOnly) {
    if (!pane || pane->IsAutoHideMode()) return;
    if (pane->IsKindOf(RUNTIME_CLASS(CBaseTabbedPane))) {
        Virtual<186>(impl__ConvertToTabbedDocument_CBaseTabbedPane__UEAAXH_Z)(static_cast<CBaseTabbedPane*>(pane), activeOnly);
        return;
    }
    auto* site = pane->GetDockSiteFrameWnd();
    if (!site || !site->IsKindOf(RUNTIME_CLASS(CMDIFrameWndEx))) return;
    if (pane->IsTabbed()) {
        auto* group = TabbedParent(*pane);
        if (group && group->IsKindOf(RUNTIME_CLASS(CTabbedPane)))
            Virtual<186>(impl__ConvertToTabbedDocument_CBaseTabbedPane__UEAAXH_Z)(group, activeOnly);
    } else {
        static_cast<CMDIFrameWndEx*>(site)->ControlBarToTabbedDocument(pane);
    }
}

// Symbol: ?CopyState@CDockablePane@@UEAAXPEAV1@@Z
extern "C" void MS_ABI impl__CopyState_CDockablePane__UEAAXPEAV1__Z(
    CDockablePane* pThis, CDockablePane* pOrgBar) {
    if (!pOrgBar) return;
    impl__CopyState_CPane__UEAAXPEAV1__Z(pThis, pOrgBar);
    auto& pane = Of(*pThis);
    const auto& source = Of(*pOrgBar);
    pane.m_bEnableAutoHideAll = source.m_bEnableAutoHideAll;
    pane.m_nLastPercent = source.m_nLastPercent;
    pane.m_rectRestored = source.m_rectRestored;
    pane.m_ahSlideMode = pOrgBar->GetAHSlideMode();
}

// Symbol: ?CreateDefaultPaneDivider@CDockablePane@@SAPEAVCPaneDivider@@KPEAVCWnd@@PEAUCRuntimeClass@@@Z
extern "C" CPaneDivider* MS_ABI impl__CreateDefaultPaneDivider_CDockablePane__SAPEAVCPaneDivider__KPEAVCWnd__PEAUCRuntimeClass___Z(
    DWORD alignment, CWnd* parent, CRuntimeClass* type) {
    if (!parent || !parent->GetSafeHwnd()) return nullptr;
    if (!type) type = static_cast<CRuntimeClass*>(impl__m_pSliderRTC_CPaneDivider__2PEAUCRuntimeClass__EA);
    if (!type) type = CPaneDivider::GetThisClass();
    if (!type->IsDerivedFrom(RUNTIME_CLASS(CPaneDivider))) return nullptr;
    std::unique_ptr<CPaneDivider> divider(static_cast<CPaneDivider*>(type->CreateObject()));
    if (!divider) return nullptr;
    divider->m_dividerData.bDefaultDivider = TRUE;

    const int width = impl__m_nDefaultWidth_CPaneDivider__2HA;
    constexpr DWORD horizontalDivider = 1;
    constexpr DWORD verticalDivider = 2;
    const DWORD orientation = alignment & (CBRS_ALIGN_LEFT | CBRS_ALIGN_RIGHT) ? verticalDivider : horizontalDivider;
    const RECT rect{0, 0, width, width};
    if (!divider->CreateEx(0, WS_VISIBLE | orientation, rect, parent, static_cast<UINT>(-1), nullptr)) return nullptr;
    divider->m_dwStyle = (divider->m_dwStyle & ~CBRS_ALIGN_ANY) | (alignment & CBRS_ALIGN_ANY);
    divider->SetPaneAlignment(alignment);
    return divider.release();
}

// Symbol: ?CreateTabbedPane@CDockablePane@@UEAAPEAVCTabbedPane@@XZ
extern "C" void* MS_ABI impl__CreateTabbedPane_CDockablePane__UEAAPEAVCTabbedPane__XZ(CDockablePane* pane) {
    if (!pane || !pane->m_hWnd) return nullptr;
    const HWND parentHwnd = ::GetParent(pane->m_hWnd);
    auto* parent = CWnd::FromHandle(parentHwnd);
    if (!parent) return nullptr;
    CRuntimeClass* type = WithState(*pane, [](auto& state) { return state.tabbedControlBarRTC; });
    if (!type) type = CTabbedPane::GetThisClass();
    if (!type->IsDerivedFrom(RUNTIME_CLASS(CTabbedPane))) return nullptr;
    std::unique_ptr<CTabbedPane> group(static_cast<CTabbedPane*>(type->CreateObject()));
    RECT bounds{};
    if (!group || !::GetWindowRect(pane->m_hWnd, &bounds)) return nullptr;
    ::MapWindowPoints(nullptr, parentHwnd, reinterpret_cast<POINT*>(&bounds), 2);
    DWORD alignment = pane->GetPaneAlignment() & CBRS_ALIGN_ANY;
    if (!alignment) alignment = pane->m_dwStyle & CBRS_ALIGN_ANY;
    CString caption;
    pane->GetPaneName(caption);
    const DWORD style = WS_CHILD | alignment | CBRS_FLOAT_MULTI;
    if (!group->CDockablePane::Create(caption, parent, bounds, TRUE, static_cast<UINT>(-1), style,
            0, pane->GetControlBarStyle(), nullptr)) return nullptr;
    if (auto* manager = FindPaneDockingManager(pane))
        group->m_pDockSite = reinterpret_cast<CDockSite*>(EnsureDockingState(manager).parentFrame);
    group->m_dwEnabledAlignment = pane->m_dwEnabledAlignment;
    group->m_recentDockInfo.m_layout.m_rectRecentFloatingRect = pane->m_recentDockInfo.m_layout.m_rectRecentFloatingRect;
    // A pane that leaves the group stays alive.
    if (auto* tabs = group->GetTabs()) tabs->AutoDestroyWindow(FALSE);
    group->AutoDestroyWithWindow();
    return group.release();
}

void openmfc::detail::AdoptTransferredPane(
    CDockablePane& pane, CWnd& host, CWnd* previous, CPaneDivider* divider) {
    CGlobalUtils utils;
    auto* manager = utils.GetDockingManager(&host);
    const bool floating = host.IsKindOf(RUNTIME_CLASS(CPaneFrameWnd));
    const bool visible = (::GetWindowLongPtrW(pane.m_hWnd, GWL_STYLE) & WS_VISIBLE) != 0;
    SetDivider(pane, divider ? divider->m_hWnd : nullptr);
    if (floating) {
        if (previous && previous != &host && previous->IsKindOf(RUNTIME_CLASS(CPaneFrameWnd)))
            static_cast<CPaneFrameWnd*>(previous)->RemovePane(&pane);
        static_cast<CPaneFrameWnd&>(host).CPaneFrameWnd::AddPane(&pane);
        pane.m_dwStyle |= CBRS_FLOATING;
        pane.m_bRecentFloatingState = TRUE;
        pane.m_recentDockInfo.m_layout.m_hRecentMiniFrame = host.m_hWnd;
    } else {
        pane.ReleaseFloatingFrame();
        pane.m_pDockSite = reinterpret_cast<CDockSite*>(&host);
        const DWORD alignment = divider ? divider->GetPaneAlignment() : pane.GetPaneAlignment();
        pane.m_dwStyle = (pane.m_dwStyle & ~(CBRS_FLOATING | CBRS_ALIGN_ANY)) | alignment;
        pane.SetPaneAlignment(alignment);
    }
    pane.EnableGripper(TRUE);
    {
        std::lock_guard<std::mutex> lock(g_paneCoreStateMutex_Mfccore);
        auto& state = g_paneCoreState_Mfccore[&pane];
        state.parent = &host;
        state.visible = visible;
        state.tabbed = FALSE;
        state.tabWindow = nullptr;
        state.floatingFrame = floating ? host.m_hWnd : nullptr;
    }
    if (manager) {
        RegisterDockedPane(*manager, pane);
        auto& state = EnsureDockingState(manager);
        if (floating) state.floatingPanes.insert(&pane);
        if (!visible) state.hiddenPanes.insert(&pane);
    }
}

// Symbol: ?DockPaneContainer@CDockablePane@@UEAAHAEAVCPaneContainerManager@@KW4AFX_DOCK_METHOD@@@Z
extern "C" int MS_ABI impl__DockPaneContainer_CDockablePane__UEAAHAEAVCPaneContainerManager__KW4AFX_DOCK_METHOD___Z(
    CDockablePane* pane, void* manager, unsigned long alignment, int) {
    auto* divider = pane ? DividerOf(*pane) : nullptr;
    return divider && manager && !pane->IsAutoHideMode() &&
        Virtual<164>(impl__AddPaneContainer_CPaneDivider__UEAAHPEAVCDockablePane__AEAVCPaneContainerManager__K_Z)(
            divider, pane, manager, alignment);
}

CDockablePane* openmfc::detail::mfccore::DockPaneToDrop(CDockablePane& pane, const DockingDrop& drop, int method) {
    if (drop.pane && (drop.pane == &pane || !pane.CanAcceptPane(drop.pane) || !drop.pane->CanAcceptPane(&pane)))
        return nullptr;
    if (drop.change == DelayDockToTab && drop.pane) {
        if (!pane.CanBeAttached() || !drop.pane->CanBeAttached()) return nullptr;
        return pane.AttachToTabWnd(drop.pane, static_cast<AFX_DOCK_METHOD>(method), TRUE, nullptr);
    }
    if (drop.change != DelayDock || !drop.alignment) return nullptr;
    const BOOL docked = drop.pane
        ? pane.DockToWindow(drop.pane, drop.alignment, nullptr)
        : pane.DockToFrameWindow(drop.alignment, nullptr, 0, nullptr, -1, drop.outerEdge);
    return docked ? &pane : nullptr;
}

CDockablePane* openmfc::detail::mfccore::DockPaneAtPoint(CDockablePane& pane, CPoint point, BOOL& docked, int method) {
    const auto drop = DockingTarget(FindPaneDockingManager(&pane), point,
        impl__m_nDockSensitivity_CDockingManager__2HA, pane.m_dwEnabledAlignment, &pane, &pane);
    auto* result = DockPaneToDrop(pane, drop, method);
    docked = result != nullptr;
    return result;
}

// Symbol: ?DockPaneStandard@CDockablePane@@UEAAPEAVCPane@@AEAH@Z
extern "C" void* MS_ABI impl__DockPaneStandard_CDockablePane__UEAAPEAVCPane__AEAH_Z(
    CDockablePane* pane, int* docked) {
    if (!docked) return nullptr;
    *docked = FALSE;
    POINT point{};
    return pane && ::GetCursorPos(&point) ? DockPaneAtPoint(*pane, point, *docked, DM_STANDARD) : nullptr;
}

// Symbol: ?DockToWindow@CDockablePane@@UEAAHPEAV1@KPEBUtagRECT@@@Z
extern "C" int MS_ABI impl__DockToWindow_CDockablePane__UEAAHPEAV1_KPEBUtagRECT___Z(
    CDockablePane* pane, CDockablePane* target, DWORD alignment, const RECT* bounds) {
    if (!pane || !target || !pane->m_hWnd || pane->IsAutoHideMode() || !pane->CanBeDocked()) return FALSE;
    auto* divider = DividerOf(*target);
    if (!divider) {
        auto* parent = PermanentWindow(::GetParent(target->m_hWnd));
        auto* previous = PermanentWindow(::GetParent(pane->m_hWnd));
        if (!parent || !parent->IsKindOf(CMultiPaneFrameWnd::GetThisClass()) || !previous ||
            previous == parent || !previous->IsKindOf(RUNTIME_CLASS(CPaneFrameWnd))) return FALSE;
        auto* mini = static_cast<CMultiPaneFrameWnd*>(parent);
        if (!Virtual<11>(impl__InsertPane_CPaneContainerManager__UEAAHPEAVCDockablePane__0KPEBUtagRECT__W4AFX_DOCK_METHOD___Z)(
                mini->GetContainerManager(), pane, target, alignment, bounds, 0)) return FALSE;
        openmfc::detail::AdoptTransferredPane(*pane, *mini, previous, nullptr);
        mini->OnPaneRecalcLayout();
        return TRUE;
    }
    if (divider->m_dividerData.bAutoHideMode) return FALSE;
    auto* owner = PermanentWindow(::GetParent(divider->m_hWnd));
    if (!owner || !owner->m_hWnd) return FALSE;
    auto* oldGroup = TabbedParent(*pane);
    auto* source = FindPaneDockingManager(pane);
    auto* manager = FindPaneDockingManager(target);
    RECT own{};
    if (!bounds || ::IsRectEmpty(bounds)) {
        // The pane keeps its size.
        ::GetWindowRect(pane->m_hWnd, &own);
        bounds = &own;
    }
    if (oldGroup) oldGroup->RemovePane(pane);
    pane->RemoveFromMiniframe(owner, DM_UNKNOWN);
    if (!oldGroup && DividerOf(*pane)) {
        // The space of its old place counts for the new one.
        impl__RemoveFromDefaultPaneDivider_CDockablePane__QEAAXXZ(pane);
        if (manager) manager->RecalcLayout();
    }
    if (!divider->InsertPane(pane, target, alignment, bounds)) return FALSE;
    pane->m_pParentDockBar = nullptr;
    pane->m_pDockBarRow = nullptr;
    pane->ReleaseFloatingFrame();
    if (source && source != manager) RemoveDockingPane(source, pane);
    pane->m_pDockSite = reinterpret_cast<CDockSite*>(owner);
    // The pane keeps the side of the frame where it was before.
    pane->m_dwStyle &= ~CBRS_FLOATING;
    RememberParent(*pane, *owner);
    if (manager) RegisterDockedPane(*manager, *pane);
    pane->EnableGripper(TRUE);
    ::SetWindowPos(pane->m_hWnd, nullptr, 0, 0, 0, 0,
        SWP_NOSIZE | SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_FRAMECHANGED | SWP_SHOWWINDOW);
    const HWND window = pane->m_hWnd;
    if (manager) manager->RecalcLayout();
    if (PermanentWindow(window) == pane) ::SetFocus(window);
    if (PermanentWindow(window) == pane) pane->OnAfterDock(pane, nullptr, DM_UNKNOWN);
    return TRUE;
}

namespace {
constexpr LONG captionMargin = 4;

HFONT CaptionFont() {
    auto* font = openmfc::detail::outlook::GetRegularFont();
    return font && font->m_hObject ? static_cast<HFONT>(font->m_hObject) : static_cast<HFONT>(::GetStockObject(DEFAULT_GUI_FONT));
}
}

// Symbol: ?DrawCaption@CDockablePane@@MEAAXPEAVCDC@@VCRect@@@Z
extern "C" void MS_ABI impl__DrawCaption_CDockablePane__MEAAXPEAVCDC__VCRect___Z(
    CDockablePane* pThis, CDC* pDC, const RECT* pRectCaption) {
    auto* pane = static_cast<CDockablePane*>(pThis);
    const BOOL active = Of(*pane).m_bActive, pinned = pane->IsAutoHideMode();
    const auto buttons = CaptionButtonsOf(*pane);
    const CRect caption(*pRectCaption);
    CRect lastButton(caption.BottomRight(), CSize(0, 0));   // the visual manager gets only one of them
    CRect title = caption;
    title.SetRect(caption.left + captionMargin, caption.top + 1, caption.right - captionMargin, caption.bottom);
    for (const auto& button : buttons) {
        if (button->m_bHidden) continue;
        const CRect bounds = button->GetRect();
        if (button->m_bLeftAlign) {
            title.left = (std::max<LONG>)(title.left, bounds.right + captionMargin);
        } else {
            title.right = (std::min<LONG>)(title.right, bounds.left - captionMargin);
            lastButton = bounds;
        }
    }

    const COLORREF textColor = CMFCVisualManager::GetInstance()->OnDrawPaneCaption(pDC, pane, active, caption, lastButton);
    const HDC dc = pDC->m_hDC;
    if (const int saved = ::SaveDC(dc)) {
        ::SetBkMode(dc, TRANSPARENT);
        ::SetTextColor(dc, textColor);
        ::SelectObject(dc, CaptionFont());
        CString text;
        pane->GetPaneName(text);
        if (!title.IsRectEmpty())
            ::DrawTextW(dc, text, text.GetLength(), title, DT_LEFT | DT_SINGLELINE | DT_VCENTER | DT_END_ELLIPSIS);
        ::RestoreDC(dc, saved);
    }
    for (const auto& button : buttons)
        if (!button->m_bHidden) button->OnDraw(pDC, active, FALSE, pinned, !button->m_bEnabled);
}

// Symbol: ?EnableButton@CDockablePane@@IEAAXIH@Z
extern "C" void MS_ABI impl__EnableButton_CDockablePane__IEAAXIH_Z(CDockablePane* pThis, unsigned int nHit, int bEnable) {
    if (auto button = ButtonByHit(*pThis, nHit)) button->m_bEnabled = bEnable;
}

// Symbol: ?EnableGripper@CDockablePane@@UEAAXH@Z
extern "C" void MS_ABI impl__EnableGripper_CDockablePane__UEAAXH_Z(CDockablePane* pThis, int bEnable) {
    // Space for a line of text and the lines around it. A pane without caption never gets one.
    auto& pane = Of(*pThis);
    pane.m_cyGripper = bEnable && pane.m_bHasGripper ? openmfc::detail::outlook::TextHeight() + 5 : 0;
    if (pane.m_hWnd) pThis->SetWindowPos(nullptr, 0, 0, 0, 0, frameChanged, nullptr);
}

// Symbol: ?EnterDragMode@CDockablePane@@MEAAXH@Z
extern "C" void MS_ABI impl__EnterDragMode_CDockablePane__MEAAXH_Z(
    CDockablePane* pThis, int bChangeHotPoint) {
    impl__UpdateVirtualRect_CPane__QEAAXXZ(pThis);
    Of(*pThis).m_bPrepareToFloat = true;
    impl__EnterDragMode_CPane__MEAAXH_Z(pThis, bChangeHotPoint);
}

// Symbol: ?FindButton@CDockablePane@@IEBAPEAVCMFCCaptionButton@@VCPoint@@@Z
extern "C" void* MS_ABI impl__FindButton_CDockablePane__IEBAPEAVCMFCCaptionButton__VCPoint___Z(
    const CDockablePane* pThis, CPoint point) {
    return ButtonAt(*pThis, point).get();
}

// Symbol: ?FindButtonByHit@CDockablePane@@IEBAPEAVCMFCCaptionButton@@I@Z
extern "C" void* MS_ABI impl__FindButtonByHit_CDockablePane__IEBAPEAVCMFCCaptionButton__I_Z(
    const CDockablePane* pThis, unsigned int nHit) {
    return ButtonByHit(*pThis, nHit).get();
}

// Symbol: ?GetCaptionHeight@CDockablePane@@UEBAHXZ
extern "C" int MS_ABI impl__GetCaptionHeight_CDockablePane__UEBAHXZ(const CDockablePane* pThis) {
    // Mini frames and tab groups have captions of their own.
    return pThis->IsDocked() && !pThis->IsTabbed() ? Of(*pThis).m_cyGripper : 0;
}

// Symbol: ?GetDefaultPaneDivider@CDockablePane@@QEBAPEAVCPaneDivider@@XZ
extern "C" void* MS_ABI impl__GetDefaultPaneDivider_CDockablePane__QEBAPEAVCPaneDivider__XZ(const CDockablePane* pThis) {
    return As<CPaneDivider>(PermanentWindow(WithState(*pThis, [](auto& state) { return state.defaultSliderHwnd; })));
}

// Symbol: ?GetDockingStatus@CDockablePane@@UEAA?AW4AFX_CS_STATUS@@VCPoint@@H@Z
extern "C" int MS_ABI impl__GetDockingStatus_CDockablePane__UEAA_AW4AFX_CS_STATUS__VCPoint__H_Z(
    CDockablePane* pThis, void* point, int nSensitivity) {
    // At the caption a pane joins as a tab, near a side it is docked there. Nothing happens in the middle.
    const CPoint cursor = Unpack(point);
    if (pThis->HitTest(cursor, TRUE) == HTCAPTION) return CS_DELAY_DOCK_TO_TAB;
    RECT inside{};
    ::GetWindowRect(pThis->m_hWnd, &inside);
    inside.top += pThis->GetCaptionHeight();
    ::InflateRect(&inside, -nSensitivity, -nSensitivity);
    return ::PtInRect(&inside, cursor) ? CS_NOTHING : CS_DELAY_DOCK;
}

// Symbol: ?HitTest@CDockablePane@@UEAAHVCPoint@@H@Z
extern "C" int MS_ABI impl__HitTest_CDockablePane__UEAAHVCPoint__H_Z(
    CDockablePane* pThis, void* point, int bDetectCaption) {
    const CPoint screen = Unpack(point);
    RECT bounds{};
    if (!::GetWindowRect(pThis->m_hWnd, &bounds) || !::PtInRect(&bounds, screen)) return HTNOWHERE;
    if (auto button = ButtonAt(*pThis, screen)) return button->m_nHit;
    const int height = pThis->GetCaptionHeight();
    if (!height || screen.y >= bounds.top + height) return HTCLIENT;
    if (screen.y == bounds.top) return HTERROR;   // the line above the caption
    return bDetectCaption ? HTCAPTION : HTCLIENT;
}

// Symbol: ?IsButtonEnabled@CDockablePane@@IEBAHI@Z
extern "C" int MS_ABI impl__IsButtonEnabled_CDockablePane__IEBAHI_Z(const CDockablePane* pThis, unsigned int nHit) {
    auto button = ButtonByHit(*pThis, nHit);
    return button ? button->m_bEnabled : FALSE;
}

// Symbol: ?IsChangeState@CDockablePane@@UEBA?AW4AFX_CS_STATUS@@HPEAPEAVCBasePane@@@Z
extern "C" int MS_ABI impl__IsChangeState_CDockablePane__UEBA_AW4AFX_CS_STATUS__HPEAPEAVCBasePane___Z(
    const CDockablePane* pane, int sensitivity, CBasePane** target) {
    if (!target) return NoDockingChange;
    *target = nullptr;
    if (!pane || !pane->m_hWnd) return NoDockingChange;
    POINT cursor{};
    if (!::GetCursorPos(&cursor)) return NoDockingChange;
    const auto result = DockingTarget(FindPaneDockingManager(pane), cursor, sensitivity,
        pane->m_dwEnabledAlignment, pane, pane);
    *target = result.pane;
    return result.change;
}

// Symbol: ?IsDocked@CDockablePane@@UEBAHXZ
extern "C" int MS_ABI impl__IsDocked_CDockablePane__UEBAHXZ(const CDockablePane* pThis) {
    // Panes that share a mini frame are docked to each other.
    auto* mini = pThis->GetParentMiniFrame(FALSE);
    return !mini || mini->GetPaneCount() > 1;
}

// Symbol: ?IsInFloatingMultiPaneFrameWnd@CDockablePane@@UEBAHXZ
extern "C" int MS_ABI impl__IsInFloatingMultiPaneFrameWnd_CDockablePane__UEBAHXZ(const CDockablePane* pThis) {
    auto* mini = pThis->GetParentMiniFrame(FALSE);
    return mini && mini->IsKindOf(CMultiPaneFrameWnd::GetThisClass());
}

// Symbol: ?IsVisible@CDockablePane@@UEBAHXZ
extern "C" int MS_ABI impl__IsVisible_CDockablePane__UEBAHXZ(const CDockablePane* pThis) {
    // Its button takes the place of a pane that is hidden automatically, even while the pane is shown.
    return !pThis->IsAutoHideMode() && impl__IsVisible_CBasePane__UEBAHXZ(pThis);
}

// Symbol: ?LoadState@CDockablePane@@UEAAHPEB_WHI@Z
extern "C" int MS_ABI impl__LoadState_CDockablePane__UEAAHPEB_WHI_Z(
    CDockablePane* pThis, const wchar_t* lpszProfileName, int nIndex, unsigned int uiID) {
    return impl__LoadState_CPane__UEAAHPEB_WHI_Z(pThis, lpszProfileName, nIndex, uiID);
}

// Symbol: ?OffsetRectForSliding@CDockablePane@@IEAAXAEAVCRect@@HH@Z
extern "C" void MS_ABI impl__OffsetRectForSliding_CDockablePane__IEAAXAEAVCRect__HH_Z(
    CDockablePane* pThis, CRect& rect, int bSlideOut, int bIsRTL) {
    const auto& pane = Of(*pThis);
    if (!pane.m_bPinState) return;
    const int step = bSlideOut ? pane.m_nSlideDelta : -pane.m_nSlideDelta;
    switch (SlideSide(pane, bIsRTL)) {
    case CBRS_ALIGN_LEFT: rect.OffsetRect(step, 0); break;
    case CBRS_ALIGN_TOP: rect.OffsetRect(0, step); break;
    case CBRS_ALIGN_RIGHT: rect.OffsetRect(-step, 0); break;
    case CBRS_ALIGN_BOTTOM: rect.OffsetRect(0, -step); break;
    }
}

// Symbol: ?OnAfterChangeParent@CDockablePane@@UEAAXPEAVCWnd@@@Z
extern "C" void MS_ABI impl__OnAfterChangeParent_CDockablePane__UEAAXPEAVCWnd___Z(
    CDockablePane* pThis, CWnd* pWndOldParent) {
    if (!pThis->m_hWnd) return;
    impl__OnAfterChangeParent_CPane__UEAAXPEAVCWnd___Z(pThis, pWndOldParent);
    impl__UpdateVirtualRect_CPane__QEAAXXZ(pThis);
}

// Symbol: ?OnAfterDock@CDockablePane@@MEAAXPEAVCBasePane@@PEBUtagRECT@@W4AFX_DOCK_METHOD@@@Z
extern "C" void MS_ABI impl__OnAfterDock_CDockablePane__MEAAXPEAVCBasePane__PEBUtagRECT__W4AFX_DOCK_METHOD___Z(
    CDockablePane* pThis, CBasePane* pBar, const RECT* lpRect, int dockMethod) { /* for the program */ }

// Symbol: ?OnBeforeChangeParent@CDockablePane@@UEAAXPEAVCWnd@@H@Z
extern "C" void MS_ABI impl__OnBeforeChangeParent_CDockablePane__UEAAXPEAVCWnd__H_Z(
    CDockablePane* pThis, CWnd* pWndNewParent, int bDelay) {
    // Mini frames and tab groups arrange their panes without the divider.
    if (As<CPaneFrameWnd>(pWndNewParent) || As<CMFCBaseTabCtrl>(pWndNewParent)) {
        // A floating pane can return to its place at the divider.
        if (auto* divider = As<CPaneFrameWnd>(pWndNewParent) ? DividerOf(*pThis) : nullptr)
            openmfc::detail::ReserveDividerPane(*divider, *pThis, *static_cast<const RECT*>(BoundsInParent(*pThis)));
        pThis->UndockPane(bDelay);
    }
    impl__OnBeforeChangeParent_CPane__UEAAXPEAVCWnd__H_Z(pThis, pWndNewParent, bDelay);
}

// Symbol: ?OnCancelMode@CDockablePane@@IEAAXXZ
extern "C" void MS_ABI impl__OnCancelMode_CDockablePane__IEAAXXZ(CDockablePane* pThis) {
    pThis->StopCaptionButtonsTracking();
    Of(*pThis).m_bPrepareToFloat = Of(*pThis).m_bReadyToFloat = false;
    impl__OnCancelMode_CPane__IEAAXXZ(pThis);
}

// Symbol: ?OnClose@CDockablePane@@IEAAXXZ
extern "C" void MS_ABI impl__OnClose_CDockablePane__IEAAXXZ(CDockablePane* pThis) { pThis->Default(); }

// Symbol: ?OnContextMenu@CDockablePane@@IEAAXPEAVCWnd@@VCPoint@@@Z
extern "C" void MS_ABI impl__OnContextMenu_CDockablePane__IEAAXPEAVCWnd__VCPoint___Z(
    CDockablePane* pThis, CWnd* pWnd, void* point) {
    impl__OnContextMenu_CPane__IEAAXPEAVCWnd__VCPoint___Z(pThis, pWnd, point);
}

// Symbol: ?OnCreate@CDockablePane@@IEAAHPEAUtagCREATESTRUCTW@@@Z
extern "C" int MS_ABI impl__OnCreate_CDockablePane__IEAAHPEAUtagCREATESTRUCTW___Z(
    CDockablePane* pThis, CREATESTRUCTW* lpCreateStruct) {
    if (pThis->Default() == -1) return -1;
    SetToolTip(*pThis, true);
    pThis->SetCaptionButtons();
    return 0;
}

// Symbol: ?OnDestroy@CDockablePane@@IEAAXXZ
extern "C" void MS_ABI impl__OnDestroy_CDockablePane__IEAAXXZ(CDockablePane* pThis) {
    if (pThis->GetParentMiniFrame(FALSE) && !pThis->IsTabbed()) pThis->RemoveFromMiniframe(nullptr, DM_UNKNOWN);
    else pThis->UndockPane(TRUE);
    if (auto* group = TabbedParent(*pThis)) {
        group->RemovePane(pThis);
        if (group->GetTabsNum() == 0 && group->AllowDestroyEmptyTabbedPane() && (::GetWindowLongPtrW(group->m_hWnd, GWL_STYLE) & WS_VISIBLE)) {
            // The empty group must not keep its space.
            ::ShowWindow(group->m_hWnd, SW_HIDE);
            if (auto* mini = group->GetParentMiniFrame(FALSE)) mini->RemovePane(group, FALSE);
            else group->UndockPane(TRUE);
        }
    }
    SetToolTip(*pThis, false);
    impl__RemoveCaptionButtons_CDockablePane__IEAAXXZ(pThis);
    impl__OnDestroy_CPane__IEAAXXZ(pThis);
}

// Symbol: ?OnDrawDragRect@CDockablePane@@MEAAXPEBUtagRECT@@0@Z
extern "C" void MS_ABI impl__OnDrawDragRect_CDockablePane__MEAAXPEBUtagRECT__0_Z(
    CDockablePane* pThis, const RECT* lprectNew, const RECT* lprectOld) { /* the drag frame of CPane draws the outline */ }

// Symbol: ?OnLButtonDblClk@CDockablePane@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonDblClk_CDockablePane__IEAAXIVCPoint___Z(
    CDockablePane* pThis, unsigned int nFlags, CPoint point) {
    if (!pThis) return;
    POINT screen = point;
    ::ClientToScreen(pThis->m_hWnd, &screen);
    if (ButtonAt(*pThis, screen) || pThis->IsAutoHideMode()) {
        pThis->Default();
        return;
    }
    auto* group = TabbedParent(*pThis);
    CDockablePane* pane = group ? group : pThis;
    if (pane->IsInFloatingMultiPaneFrameWnd()) {
        pane->OnProcessDblClk();
        DockToRecentPlace(*pane);
    } else if (!DividerOf(*pane)) {
        pane->OnProcessDblClk();
    } else {
        impl__OnLButtonDblClk_CPane__IEAAXIVCPoint___Z(pane, nFlags, Pack(point));
    }
}

// Symbol: ?OnLButtonDown@CDockablePane@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonDown_CDockablePane__IEAAXIVCPoint___Z(
    CDockablePane* pThis, unsigned int nFlags, CPoint point) {
    const HWND window = pThis->m_hWnd;
    pThis->SetFocus();
    if (PermanentWindow(window) != pThis) return;
    const UINT hot = WithState(*pThis, [](auto& state) { return state.hotCaptionButtonID; });
    if (auto button = hot ? ButtonByHit(*pThis, hot) : nullptr) {
        // The button acts when the mouse is released over it.
        if (!button->m_bEnabled) return;
        WithState(*pThis, [&](auto& state) {
            state.hitCaptionButtonID = hot;
            state.captionButtonsCaptured = TRUE;
        });
        button->m_bPushed = TRUE;
        if (::GetCapture() != window) ::SetCapture(window);
        impl__RedrawButton_CDockablePane__IEAAXPEBVCMFCCaptionButton___Z(pThis, button.get());
        return;
    }
    if (pThis->IsAutoHideMode() || pThis->IsTabbed() || !pThis->CanFloat()) return;
    Of(*pThis).m_bPrepareToFloat = true;
    if (pThis->IsFloating() || (pThis->GetDockingMode() & (DT_IMMEDIATE | DT_STANDARD)))
        impl__OnLButtonDown_CPane__IEAAXIVCPoint___Z(pThis, nFlags, point);
}

// Symbol: ?OnLButtonUp@CDockablePane@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonUp_CDockablePane__IEAAXIVCPoint___Z(
    CDockablePane* pThis, unsigned int nFlags, CPoint point) {
    auto& pane = Of(*pThis);
    pane.m_bPrepareToFloat = false;
    const UINT hit = WithState(pane, [](auto& state) { return state.hitCaptionButtonID; });
    if (!hit) {
        pThis->OnDragButtonUp(nFlags, point);
        return;
    }
    const HWND window = pThis->m_hWnd;
    POINT screen = point;
    ::ClientToScreen(window, &screen);
    auto button = ButtonAt(pane, screen);
    pThis->StopCaptionButtonsTracking();
    if (!button || hit != button->m_nHit || !button->m_bEnabled || !::IsWindow(window)) return;
    switch (hit) {
    case closeButton:
        pThis->OnPressCloseButton();
        break;
    case pinButton:
        pThis->ToggleAutoHide();
        break;
    case menuButton: {
        const CRect bounds = button->GetRect();
        RECT frame{};
        ::GetWindowRect(window, &frame);
        const CPoint below(IsRightToLeft(window) ? frame.right - bounds.left : frame.left + bounds.left,
                           frame.top + bounds.bottom + 1);
        button->m_bDroppedDown = TRUE;
        impl__RedrawButton_CDockablePane__IEAAXPEBVCMFCCaptionButton___Z(pThis, button.get());
        pThis->OnShowControlBarMenu(below);
        button->m_bDroppedDown = FALSE;
        if (PermanentWindow(window) == pThis)
            impl__RedrawButton_CDockablePane__IEAAXPEBVCMFCCaptionButton___Z(pThis, button.get());
        break;
    }
    default:
        pThis->OnPressButtons(hit);
    }
}

// Symbol: ?OnMouseMove@CDockablePane@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnMouseMove_CDockablePane__IEAAXIVCPoint___Z(
    CDockablePane* pThis, unsigned int nFlags, CPoint point) {
    auto& pane = Of(*pThis);
    if (!pane.m_bPrepareToFloat || !pane.m_bCaptured) {
        POINT screen = point;
        if (::ClientToScreen(pThis->m_hWnd, &screen))
            pThis->OnTrackCaptionButtons(CPoint(screen));
        return;
    }
    if (::GetCapture() != pThis->m_hWnd) return;
    pThis->OnDragMouseMove(nFlags, point);
    if (!(pThis->GetDockingMode() & DT_IMMEDIATE)) return;

    POINT cursor{};
    POINT start = pThis->m_ptClientHotSpot;
    RECT bounds{};
    if (!::GetCursorPos(&cursor) || !::GetWindowRect(pThis->m_hWnd, &bounds) ||
        !::ClientToScreen(pThis->m_hWnd, &start)) return;
    bool& ready = pane.m_bReadyToFloat;
    if (::PtInRect(&bounds, cursor)) ready = true;
    const SIZE threshold = impl__m_sizeDragSensitivity_CDockablePane__1VCSize__A;
    if (!ready || (std::abs(cursor.x - start.x) <= threshold.cx && std::abs(cursor.y - start.y) <= threshold.cy))
        return;

    RECT floating = pThis->m_recentDockInfo.m_layout.m_rectRecentFloatingRect;
    if (::IsRectEmpty(&floating)) floating = bounds;
    ::OffsetRect(&floating, cursor.x - start.x + bounds.left - floating.left,
                 cursor.y - start.y + bounds.top - floating.top);
    if (pThis->FloatPaneWindow(floating, DM_MOUSE, true, FindPaneDockingManager(pThis))) {
        pane.m_bPrepareToFloat = ready = false;
        if (auto* mini = pThis->GetParentMiniFrame(FALSE)) {
            // The same place of the client area stays under the mouse, or the caption if the frame is smaller.
            POINT hot = pThis->m_ptClientHotSpot;
            RECT frame{};
            ::GetWindowRect(mini->m_hWnd, &frame);
            ::ClientToScreen(pThis->m_hWnd, &hot);
            const LONG width = frame.right - frame.left;
            if (hot.x >= frame.right) hot.x = frame.left + width / 2;
            if (hot.y >= frame.bottom) hot.y = frame.top + mini->GetCaptionHeight() / 2;
            ::SetWindowPos(mini->m_hWnd, nullptr, frame.left + cursor.x - hot.x, frame.top + cursor.y - hot.y, 0, 0,
                SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
        }
        pThis->AdjustDockingLayout(nullptr);
    }
}

// Symbol: ?OnNcCalcSize@CDockablePane@@IEAAXHPEAUtagNCCALCSIZE_PARAMS@@@Z
extern "C" void MS_ABI impl__OnNcCalcSize_CDockablePane__IEAAXHPEAUtagNCCALCSIZE_PARAMS___Z(
    CDockablePane* pThis, int bCalcValidRects, NCCALCSIZE_PARAMS* lpncsp) {
    pThis->Default();
    // When wParam is FALSE, lParam points at a single RECT.
    RECT& client = bCalcValidRects ? lpncsp->rgrc[0] : *reinterpret_cast<RECT*>(lpncsp);
    const int height = pThis->GetCaptionHeight();
    const CSize size = CMFCCaptionButton::GetSize();
    const int top = (height - size.cy) / 2 - Of(*pThis).m_nBorderSize;
    constexpr int gap = 2;
    int left = gap, right = client.right - client.left - size.cx - gap;
    const auto buttons = CaptionButtonsOf(*pThis);
    for (const auto& button : buttons) {
        const UINT hit = button->m_nHit;
        const BOOL hidden = !height || (hit == pinButton && !pThis->CanAutoHide()) ||
            (hit == closeButton && !pThis->CanBeClosed()) || (hit == menuButton && !impl__m_bDockBarMenu_CDockingManager__1HA);
        button->m_bPushed = button->m_bFocused = FALSE;
        button->Move(CPoint(button->m_bLeftAlign ? left : right, top), hidden);
        if (hidden) continue;
        if (button->m_bLeftAlign) left += size.cx + gap;
        else right -= size.cx + gap;
    }
    // In a narrow caption the buttons at the right side win.
    for (const auto& button : buttons)
        if (button->m_bLeftAlign && !button->m_bHidden && button->GetRect().right > right + size.cx) button->m_bHidden = TRUE;
    client.top += height;
    client.right = (std::max)(client.left, client.right);
    client.bottom = (std::max)(client.top, client.bottom);
    impl__UpdateTooltips_CDockablePane__IEAAXXZ(pThis);
}

// Symbol: ?OnNcHitTest@CDockablePane@@IEAA_JVCPoint@@@Z
extern "C" __int64 MS_ABI impl__OnNcHitTest_CDockablePane__IEAA_JVCPoint___Z(
    CDockablePane* pThis, void* point) {
    const int hit = pThis->HitTest(Unpack(point), FALSE);
    return hit == HTERROR ? HTNOWHERE : hit;
}

// Symbol: ?OnNcLButtonDown@CDockablePane@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnNcLButtonDown_CDockablePane__IEAAXIVCPoint___Z(
    CDockablePane* pThis, unsigned int nHitTest, CPoint point) {
    if (!pThis->IsDocked()) {
        pThis->Default();
    } else if (auto button = ButtonAt(*pThis, point); button && button->m_nHit == nHitTest) {
        pThis->OnTrackCaptionButtons(point);
        POINT client = point;
        ::ScreenToClient(pThis->m_hWnd, &client);
        impl__OnLButtonDown_CDockablePane__IEAAXIVCPoint___Z(pThis, MK_LBUTTON, CPoint(client));
    }
}

// Symbol: ?OnNcMouseMove@CDockablePane@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnNcMouseMove_CDockablePane__IEAAXIVCPoint___Z(
    CDockablePane* pThis, unsigned int nHitTest, CPoint point) {
    if (!Of(*pThis).m_bPrepareToFloat) pThis->OnTrackCaptionButtons(point);
    pThis->Default();
}

namespace {
constexpr int captionLine = 2;   // the space below the caption
}

// Symbol: ?OnNcPaint@CDockablePane@@IEAAXXZ
extern "C" void MS_ABI impl__OnNcPaint_CDockablePane__IEAAXXZ(CDockablePane* pThis) {
    // The visual manager paints the whole window, the client area is left out here.
    const HWND window = pThis->m_hWnd;
    CRect bounds;
    ::GetWindowRect(window, bounds);
    RECT inside{};
    ::GetClientRect(window, &inside);
    ::MapWindowPoints(window, nullptr, Points(inside), 2);
    CRect client(inside);
    client.OffsetRect(-bounds.left, -bounds.top);
    bounds.OffsetRect(-bounds.left, -bounds.top);
    if (bounds.IsRectEmpty()) return;
    const HDC dc = ::GetWindowDC(window);
    if (!dc) return;
    CDC buffer;
    const HBITMAP bitmap = ::CreateCompatibleBitmap(dc, bounds.Width(), bounds.Height());
    if (bitmap && buffer.Attach(::CreateCompatibleDC(dc))) {
        const HGDIOBJ oldBitmap = ::SelectObject(buffer.m_hDC, bitmap);
        CMFCVisualManager::GetInstance()->OnFillBarBackground(&buffer, pThis, bounds, bounds, TRUE);
        if (const int height = pThis->GetCaptionHeight())
            pThis->DrawCaption(&buffer, CRect(0, 0, bounds.right, height - captionLine));
        ::ExcludeClipRect(dc, client.left, client.top, client.right, client.bottom);
        ::BitBlt(dc, 0, 0, bounds.Width(), bounds.Height(), buffer.m_hDC, 0, 0, SRCCOPY);
        ::SelectObject(buffer.m_hDC, oldBitmap);
    }
    if (bitmap) ::DeleteObject(bitmap);
    ::ReleaseDC(window, dc);
}

// Symbol: ?OnNeedTipText@CDockablePane@@IEAAHIPEAUtagNMHDR@@PEA_J@Z
extern "C" int MS_ABI impl__OnNeedTipText_CDockablePane__IEAAHIPEAUtagNMHDR__PEA_J_Z(
    CDockablePane* pThis, unsigned int id, NMHDR* pNMHDR, __int64* pResult) {
    // The tools have the numbers of the buttons, beginning with 1.
    auto* toolTip = ToolTipOf(*pThis);
    if (!toolTip || pNMHDR->hwndFrom != toolTip->m_hWnd) return FALSE;
    const auto buttons = CaptionButtonsOf(*pThis);
    if (pNMHDR->idFrom == 0 || pNMHDR->idFrom > buttons.size()) return FALSE;
    static CString text;   // the tooltip uses it after this message
    switch (buttons[pNMHDR->idFrom - 1]->m_nHit) {
    case closeButton: text.LoadString(closeText); break;
    case pinButton: text.LoadString(pinText); break;
    case menuButton: text.LoadString(menuText); break;
    default: return FALSE;
    }
    reinterpret_cast<NMTTDISPINFOW*>(pNMHDR)->lpszText = const_cast<LPWSTR>(text.GetString());
    *pResult = 0;
    return TRUE;
}

// Symbol: ?OnPaint@CDockablePane@@IEAAXXZ
extern "C" void MS_ABI impl__OnPaint_CDockablePane__IEAAXXZ(CDockablePane* pThis) {
    // The content belongs to the program.
    CPaintDC dc(pThis);
}

// Symbol: ?OnPressCloseButton@CDockablePane@@MEAAXXZ
extern "C" void MS_ABI impl__OnPressCloseButton_CDockablePane__MEAAXXZ(CDockablePane* pThis) {
    // The program can keep the pane.
    auto* site = pThis->GetDockSiteFrameWnd();
    const HWND window = pThis->m_hWnd;
    if (site && ::SendMessageW(site->m_hWnd, impl__AFX_WM_ON_PRESS_CLOSE_BUTTON__3IA, 0, reinterpret_cast<LPARAM>(
                                   static_cast<CBasePane*>(pThis)))) return;
    if (PermanentWindow(window) != pThis) return;
    if (pThis->IsAutoHideMode()) pThis->SetAutoHideMode(FALSE, pThis->GetCurrentAlignment(), nullptr, TRUE);
    pThis->ShowPane(FALSE, FALSE, FALSE);
    pThis->AdjustDockingLayout(nullptr);
}

// Symbol: ?OnRButtonDown@CDockablePane@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnRButtonDown_CDockablePane__IEAAXIVCPoint___Z(
    CDockablePane* pThis, unsigned int nFlags, void* point) { pThis->SetFocus(); }

// Symbol: ?OnSetFocus@CDockablePane@@IEAAXPEAVCWnd@@@Z
extern "C" void MS_ABI impl__OnSetFocus_CDockablePane__IEAAXPEAVCWnd___Z(CDockablePane* pThis, CWnd* pOldWnd) {
    // The frame gives the focus back to this pane when it is activated again.
    auto* mini = pThis->GetParentMiniFrame(FALSE);
    if (mini && mini->IsKindOf(CMultiPaneFrameWnd::GetThisClass()))
        static_cast<CMultiPaneFrameWnd*>(mini)->m_hWndLastFocused = pThis->m_hWnd;
    pThis->Default();
}

// Symbol: ?OnSetText@CDockablePane@@IEAAHPEB_W@Z
extern "C" int MS_ABI impl__OnSetText_CDockablePane__IEAAHPEB_W_Z(CDockablePane* pThis, const wchar_t* lpszText) {
    const int result = static_cast<int>(pThis->Default());
    if (auto* group = TabbedParent(*pThis)) {
        auto* tabs = group->GetTabs();
        const int index = tabs ? tabs->GetTabFromHwnd(pThis->m_hWnd) : -1;
        if (index >= 0) {
            // The label changes the text of the pane too.
            CString label;
            if (!tabs->GetTabLabel(index, label) || label != CString(lpszText)) tabs->SetTabLabel(index, CString(lpszText));
            if (index == tabs->GetActiveTab()) group->SetWindowText(lpszText ? lpszText : L"");
        }
        return result;
    }
    pThis->SetWindowPos(nullptr, 0, 0, 0, 0, frameChanged, nullptr);
    if (pThis->IsAutoHideMode()) {
        // The button shows the text.
        if (auto* bar = AutoHideBarOf(*pThis)) bar->UpdateVisibleState();
        pThis->AdjustDockingLayout(nullptr);
    }
    return result;
}

// Symbol: ?OnSettingChange@CDockablePane@@IEAAXIPEB_W@Z
extern "C" void MS_ABI impl__OnSettingChange_CDockablePane__IEAAXIPEB_W_Z(
    CDockablePane* pThis, unsigned int uFlags, const wchar_t* lpszSection) {
    impl__OnSettingChange_CBasePane__IEAAXIPEB_W_Z(pThis, uFlags, lpszSection);
    // The font can have another height.
    if (Of(*pThis).m_cyGripper) pThis->EnableGripper(TRUE);
}

// Symbol: ?OnSlide@CDockablePane@@MEAAXH@Z
extern "C" void MS_ABI impl__OnSlide_CDockablePane__MEAAXH_Z(CDockablePane* pThis, int bSlideOut) {
    auto* divider = DividerOf(*pThis);
    if (!divider) return;
    CRect bounds = BoundsInParent(*pThis);
    if (pThis->GetAHSlideMode() & AFX_AHSM_STRETCH) {
        CRect dividerBounds = BoundsInParent(*divider);
        impl__CalcRectForSliding_CDockablePane__IEAAXAEAVCRect__0H_Z(pThis, bounds, dividerBounds, bSlideOut);
    } else {
        const BOOL rtl = IsRightToLeft(::GetParent(pThis->m_hWnd));
        impl__OffsetRectForSliding_CDockablePane__IEAAXAEAVCRect__HH_Z(pThis, bounds, bSlideOut, rtl);
        if (bSlideOut) {
            POINT correction;
            impl__CalcCorrectOffset_CDockablePane__IEAA_AVCPoint__VCRect__H_Z(pThis, &correction, bounds, rtl);
            bounds.OffsetRect(correction.x, correction.y);
        }
    }
    pThis->SetWindowPos(nullptr, bounds.left, bounds.top, bounds.Width(), bounds.Height(), SWP_NOZORDER | SWP_NOACTIVATE, nullptr);
    MoveDividerToPane(*pThis, *divider, bounds);
    divider->UpdateWindow();
}

// Symbol: ?OnTimer@CDockablePane@@IEAAX_K@Z
extern "C" void MS_ABI impl__OnTimer_CDockablePane__IEAAX_K_Z(CDockablePane* pThis, unsigned __int64 nIDEvent) {
    auto& pane = Of(*pThis);
    if (nIDEvent == autoHideConditionTimer) {
        pThis->CheckAutoHideCondition();
        return;
    }
    if (nIDEvent != slideInTimer && nIDEvent != slideOutTimer) {
        pThis->Default();
        return;
    }
    const HWND window = pThis->m_hWnd;
    const BOOL slidesOut = nIDEvent == slideOutTimer;
    pane.m_bIsHiding = !slidesOut;
    ++pane.m_nSlideStep;
    pThis->OnSlide(slidesOut);
    if (PermanentWindow(window) != pThis || !pThis->CheckStopSlideCondition(slidesOut)) return;
    ::KillTimer(window, nIDEvent);
    KillPaneTimer(pane, pane.m_nSlideTimer);
    pane.m_nSlideStep = 0;
    pane.m_bIsSliding = FALSE;
    if (slidesOut) {
        pane.m_nAutoHideConditionTimerID = ::SetTimer(
            window, autoHideConditionTimer, impl__m_nTimeOutBeforeAutoHide_CDockablePane__2HA, nullptr);
    } else {
        ShowSlidingPane(pane, false);
    }
}

// Symbol: ?OnTrackCaptionButtons@CDockablePane@@MEAAXVCPoint@@@Z
extern "C" void MS_ABI impl__OnTrackCaptionButtons_CDockablePane__MEAAXVCPoint___Z(
    CDockablePane* pThis, CPoint point) {
    if (impl__m_pActivePopupMenu_CMFCPopupMenu__1PEAV1_EA) return;
    const HWND window = pThis->m_hWnd;
    auto hovered = ButtonAt(*pThis, point);
    const UINT hot = hovered ? hovered->m_nHit : 0;
    bool capture = false, release = false;
    CaptionButtons changed;
    {
        std::lock_guard<std::mutex> lock(g_paneCoreStateMutex_Mfccore);
        auto it = g_paneCoreState_Mfccore.find(pThis);
        if (it == g_paneCoreState_Mfccore.end()) return;
        auto& state = it->second;
        if (state.hotCaptionButtonID == hot) return;
        state.hotCaptionButtonID = hot;
        for (auto& button : state.captionButtons) {
            const BOOL focus = button == hovered && (!state.hitCaptionButtonID || state.hitCaptionButtonID == hot);
            if (button->m_bFocused == focus) continue;
            button->m_bFocused = focus;
            changed.push_back(button);
        }
        if (!state.hitCaptionButtonID) {
            capture = hot && !state.captionButtonsCaptured;
            release = !hot && state.captionButtonsCaptured;
            state.captionButtonsCaptured = hot != 0;
        }
    }
    if (capture) ::SetCapture(window);
    if (release && ::GetCapture() == window) ::ReleaseCapture();
    for (const auto& button : changed)
        if (::IsWindow(window)) impl__RedrawButton_CDockablePane__IEAAXPEBVCMFCCaptionButton___Z(pThis, button.get());
}

// Symbol: ?OnUpdateCmdUI@CDockablePane@@UEAAXPEAVCFrameWnd@@H@Z
extern "C" void MS_ABI impl__OnUpdateCmdUI_CDockablePane__UEAAXPEAVCFrameWnd__H_Z(
    CDockablePane* pThis, CFrameWnd* pTarget, int bDisableIfNoHndler) {
    pThis->UpdateDialogControls(pTarget, bDisableIfNoHndler);
}

// Symbol: ?OnUpdateToolTips@CDockablePane@@IEAA_J_K_J@Z
extern "C" __int64 MS_ABI impl__OnUpdateToolTips_CDockablePane__IEAA_J_K_J_Z(
    CDockablePane* pThis, unsigned __int64 wParam, __int64 lParam) {
    if (wParam & AFX_TOOLTIP_TYPE_DOCKBAR) {
        SetToolTip(*pThis, true);
        impl__UpdateTooltips_CDockablePane__IEAAXXZ(pThis);
    }
    return 0;
}

// Symbol: ?PreTranslateMessage@CDockablePane@@UEAAHPEAUtagMSG@@@Z
extern "C" int MS_ABI impl__PreTranslateMessage_CDockablePane__UEAAHPEAUtagMSG___Z(CDockablePane* pThis, MSG* pMsg) {
    switch (pMsg->message) {
    case WM_KEYDOWN:
    case WM_SYSKEYDOWN:
    case WM_LBUTTONDOWN:
    case WM_RBUTTONDOWN:
    case WM_MBUTTONDOWN:
    case WM_LBUTTONUP:
    case WM_RBUTTONUP:
    case WM_MBUTTONUP:
    case WM_NCLBUTTONDOWN:
    case WM_NCRBUTTONDOWN:
    case WM_NCMBUTTONDOWN:
    case WM_NCLBUTTONUP:
    case WM_NCRBUTTONUP:
    case WM_NCMBUTTONUP:
    case WM_MOUSEMOVE:
    case WM_NCMOUSEMOVE:
        // The messages of the program change under the tooltip.
        if (auto* toolTip = ToolTipOf(*pThis); toolTip && toolTip->m_hWnd) {
            MSG message = *pMsg;
            ::SendMessageW(toolTip->m_hWnd, TTM_RELAYEVENT, 0, reinterpret_cast<LPARAM>(&message));
            if (!pThis->m_hWnd) return FALSE;
        }
    }
    return impl__PreTranslateMessage_CBasePane__UEAAHPEAUtagMSG___Z(pThis, pMsg);
}

// Symbol: ?RedrawButton@CDockablePane@@IEAAXPEBVCMFCCaptionButton@@@Z
extern "C" void MS_ABI impl__RedrawButton_CDockablePane__IEAAXPEBVCMFCCaptionButton___Z(
    CDockablePane* pThis, const CMFCCaptionButton* button) {
    const HWND window = pThis->m_hWnd;
    if (!button || !window) return;
    auto& pane = Of(*pThis);
    pane.m_rectRedraw = *static_cast<const RECT*>(button->GetRect());
    ::SendMessageW(window, WM_NCPAINT, 1, 0);
    if (PermanentWindow(window) != pThis) return;
    ::SetRectEmpty(&pane.m_rectRedraw);
    ::UpdateWindow(window);
}

// Symbol: ?RemoveCaptionButtons@CDockablePane@@IEAAXXZ
extern "C" void MS_ABI impl__RemoveCaptionButtons_CDockablePane__IEAAXXZ(CDockablePane* pThis) {
    pThis->StopCaptionButtonsTracking();
    CaptionButtons removed;   // destroyed after the lock is gone
    WithState(*pThis, [&](auto& state) { removed.swap(state.captionButtons); });
}

// Symbol: ?RemoveFromDefaultPaneDivider@CDockablePane@@QEAAXXZ
extern "C" void MS_ABI impl__RemoveFromDefaultPaneDivider_CDockablePane__QEAAXXZ(CDockablePane* pThis) {
    // The divider goes away with its last pane unless a pane remembers its place there.
    SetDivider(*pThis, nullptr);
}

// Symbol: ?ReplacePane@CDockablePane@@QEAAHPEAV1@W4AFX_DOCK_METHOD@@H@Z
extern "C" int MS_ABI impl__ReplacePane_CDockablePane__QEAAHPEAV1_W4AFX_DOCK_METHOD__H_Z(
    CDockablePane* pThis, CDockablePane* pBarToReplaceWith, int dockMethod, int bRegisterWithFrame) {
    if (!pBarToReplaceWith) return FALSE;
    auto* manager = FindPaneDockingManager(pThis);
    if (auto* mini = pThis->IsTabbed() ? nullptr : pThis->GetParentMiniFrame(FALSE)) {
        mini->ReplacePane(pThis, pBarToReplaceWith);
    } else {
        auto* divider = DividerOf(*pThis);
        if (!divider || !divider->ReplacePane(pThis, pBarToReplaceWith)) return FALSE;
        SetDivider(*pBarToReplaceWith, divider->m_hWnd);
    }
    if (bRegisterWithFrame && manager) AddDockingPane(manager, pBarToReplaceWith);
    return TRUE;
}

// Symbol: ?SaveState@CDockablePane@@UEAAHPEB_WHI@Z
extern "C" int MS_ABI impl__SaveState_CDockablePane__UEAAHPEB_WHI_Z(
    CDockablePane* pThis, const wchar_t* lpszProfileName, int nIndex, unsigned int uiID) {
    return impl__SaveState_CPane__UEAAHPEB_WHI_Z(pThis, lpszProfileName, nIndex, uiID);
}

// Symbol: ?Serialize@CDockablePane@@UEAAXAEAVCArchive@@@Z
extern "C" void MS_ABI impl__Serialize_CDockablePane__UEAAXAEAVCArchive___Z(CDockablePane* pThis, CArchive& ar) {
    impl__Serialize_CBasePane__UEAAXAEAVCArchive___Z(pThis, ar);
    auto& recent = pThis->m_recentDockInfo.m_layout;
    if (ar.IsStoring()) {
        if (auto* mini = pThis->GetParentMiniFrame(FALSE)) ::GetWindowRect(mini->m_hWnd, &recent.m_rectRecentFloatingRect);
        else impl__CalcRecentDockedRect_CPane__QEAAXXZ(pThis);
        ar.Write(&recent.m_rectRecentFloatingRect, sizeof(RECT));
        ar.Write(&recent.m_recentSliderInfo.m_rectDockedRect, sizeof(RECT));
        ar << pThis->m_bRecentFloatingState;
    } else {
        RECT floating, docked;
        if (ar.Read(&floating, sizeof floating) != sizeof floating || ar.Read(&docked, sizeof docked) != sizeof docked)
            AfxThrowArchiveException(CArchiveException::endOfFile, nullptr);
        ar >> pThis->m_bRecentFloatingState;
        recent.m_rectRecentFloatingRect = floating;
        recent.m_recentSliderInfo.m_rectDockedRect = docked;
        pThis->m_rectSavedDockedRect = CRect(docked);
    }
}

void CDockablePane::Serialize(CArchive& archive) {
    impl__Serialize_CDockablePane__UEAAXAEAVCArchive___Z(this, archive);
}

// Symbol: ?SetAutoHideParents@CDockablePane@@QEAAXPEAVCMFCAutoHideBar@@PEAVCMFCAutoHideButton@@@Z
extern "C" void MS_ABI impl__SetAutoHideParents_CDockablePane__QEAAXPEAVCMFCAutoHideBar__PEAVCMFCAutoHideButton___Z(
    CDockablePane* pThis, void* pAutoHideBar, void* pAutoHideButton) {
    WithState(*pThis, [&](auto& state) {
        state.autoHideBar = pAutoHideBar;
        state.autoHideButton = static_cast<CMFCAutoHideButton*>(pAutoHideButton);
    });
}

// Symbol: ?SetCaptionButtons@CDockablePane@@MEAAXXZ
extern "C" void MS_ABI impl__SetCaptionButtons_CDockablePane__MEAAXXZ(CDockablePane* pThis) {
    CaptionButtons buttons;
    for (UINT hit : {closeButton, pinButton, menuButton}) buttons.push_back(std::make_shared<CMFCCaptionButton>(hit));
    impl__RemoveCaptionButtons_CDockablePane__IEAAXXZ(pThis);
    WithState(*pThis, [&](auto& state) { state.captionButtons.swap(buttons); });
}

// Symbol: ?SetDefaultPaneDivider@CDockablePane@@QEAAXPEAUHWND__@@@Z
extern "C" void MS_ABI impl__SetDefaultPaneDivider_CDockablePane__QEAAXPEAUHWND_____Z(CDockablePane* pThis, HWND hDivider) {
    auto* previous = DividerOf(*pThis);
    WithState(*pThis, [&](auto& state) { state.defaultSliderHwnd = hDivider; });
    if (!previous || previous->m_hWnd == hDivider) return;
    // The divider must not arrange a pane that has left it.
    previous->RemovePane(pThis);
    WithState(*pThis, [&](auto& state) { state.defaultSliderHwnd = hDivider; });
}

// Symbol: ?SetResizeMode@CDockablePane@@QEAAXH@Z
extern "C" void MS_ABI impl__SetResizeMode_CDockablePane__QEAAXH_Z(CDockablePane* pThis, int bResize) { Of(*pThis).m_bIsResizing = bResize; }

// Symbol: ?Slide@CDockablePane@@UEAAXHH@Z
extern "C" void MS_ABI impl__Slide_CDockablePane__UEAAXHH_Z(CDockablePane* pThis, int bSlideOut, int bUseTimer) {
    auto& pane = Of(*pThis);
    auto* divider = pane.m_hWnd && pane.m_bPinState ? DividerOf(pane) : nullptr;
    if (!divider) return;
    const bool stretches = (pane.m_ahSlideMode & AFX_AHSM_STRETCH) != 0;
    KillPaneTimer(pane, pane.m_nAutoHideConditionTimerID);
    KillPaneTimer(pane, pane.m_nSlideTimer);
    const CRect bounds = BoundsInParent(pane);

    if (!bUseTimer) {
        // Without a timer the pane can only disappear.
        pane.m_nSlideStep = 1;
        pane.m_nSlideDelta = SlideExtent(pane, bounds);
        if (pane.m_nSlideDelta > 0) ::GetWindowRect(pane.m_hWnd, &pane.m_rectRestored);
        pThis->OnSlide(FALSE);
        pane.m_bIsSliding = FALSE;
        ShowSlidingPane(pane, false);
        return;
    }

    if (bSlideOut) PrepareToSlideOut(pane, *divider);
    // A pane that is hidden already has no size to return to.
    else if (stretches && SlideExtent(pane, bounds) > 0) pane.m_rectRestored = *static_cast<const RECT*>(bounds);
    const int steps = impl__m_bDisableAnimation_CDockablePane__2HA ? 1 : (std::max)(impl__m_nSlideSteps_CDockablePane__2HA, 1);
    const int extent = SlideExtent(pane, stretches ? CRect(pane.m_rectRestored) : BoundsInParent(pane));
    pane.m_nSlideDelta = (std::max)(extent / steps, 1);
    pane.m_nSlideStep = 0;
    pane.m_bIsSliding = TRUE;
    if (bSlideOut) {
        ShowSlidingPane(pane, true);
        pThis->RecalcLayout();
    }
    pane.m_nSlideTimer = ::SetTimer(pane.m_hWnd, bSlideOut ? slideOutTimer : slideInTimer,
                                    impl__m_nSlideDefaultTimeOut_CDockablePane__1HA, nullptr);
}

// Symbol: ?StopCaptionButtonsTracking@CDockablePane@@MEAAXXZ
extern "C" void MS_ABI impl__StopCaptionButtonsTracking_CDockablePane__MEAAXXZ(CDockablePane* pThis) {
    const HWND window = pThis->m_hWnd;
    bool release = false;
    CaptionButtons changed;
    {
        std::lock_guard<std::mutex> lock(g_paneCoreStateMutex_Mfccore);
        auto it = g_paneCoreState_Mfccore.find(pThis);
        if (it == g_paneCoreState_Mfccore.end()) return;
        auto& state = it->second;
        release = state.captionButtonsCaptured;
        state.captionButtonsCaptured = FALSE;
        state.hitCaptionButtonID = state.hotCaptionButtonID = 0;
        for (auto& button : state.captionButtons) {
            if (!button->m_bPushed && !button->m_bFocused) continue;
            button->m_bPushed = button->m_bFocused = FALSE;
            changed.push_back(button);
        }
    }
    if (window && release && ::GetCapture() == window) ::ReleaseCapture();
    for (auto& button : changed)
        if (::IsWindow(window)) impl__RedrawButton_CDockablePane__IEAAXPEBVCMFCCaptionButton___Z(pThis, button.get());
}

// Symbol: ?StoreRecentDockSiteInfo@CDockablePane@@MEAAXXZ
extern "C" void MS_ABI impl__StoreRecentDockSiteInfo_CDockablePane__MEAAXXZ(CDockablePane* pThis) {
    // Tabs have StoreRecentTabRelatedInfo.
    if (!pThis->m_hWnd || pThis->IsTabbed()) return;
    auto& recent = pThis->m_recentDockInfo.m_layout;
    if (auto* mini = pThis->GetParentMiniFrame(FALSE)) {
        ::GetWindowRect(mini->m_hWnd, &recent.m_rectRecentFloatingRect);
        recent.m_hRecentMiniFrame = mini->m_hWnd;
        mini->StoreRecentDockSiteInfo(pThis);
    } else if (auto* divider = DividerOf(*pThis)) {
        impl__StoreRecentDockSiteInfo_CPaneDivider__QEAAXPEAVCDockablePane___Z(divider, pThis);
        impl__CalcRecentDockedRect_CPane__QEAAXXZ(pThis);
        recent.m_hRecentDefaultSlider = divider->m_hWnd;
    }
}

// Symbol: ?StoreRecentTabRelatedInfo@CDockablePane@@MEAAXXZ
extern "C" void MS_ABI impl__StoreRecentTabRelatedInfo_CDockablePane__MEAAXXZ(CDockablePane* pThis) {
    auto* group = TabbedParent(*pThis);
    if (!group) return;
    auto& recent = pThis->m_recentDockInfo.m_layout;
    if (auto* mini = group->GetParentMiniFrame(FALSE)) {
        recent.m_hRecentMiniFrame = mini->m_hWnd;
        mini->StoreRecentTabRelatedInfo(pThis, group);
    } else if (auto* divider = DividerOf(*group)) {
        impl__StoreRecentTabRelatedInfo_CPaneDivider__QEAAXPEAVCDockablePane__0_Z(divider, pThis, group);
        impl__CalcRecentDockedRect_CPane__QEAAXXZ(pThis);
        recent.m_hRecentDefaultSlider = divider->m_hWnd;
    }
}

// Symbol: ?ToggleAutoHide@CDockablePane@@UEAAXXZ
extern "C" void MS_ABI impl__ToggleAutoHide_CDockablePane__UEAAXXZ(CDockablePane* pane) {
    if (!pane || !pane->CanAutoHide()) return;
    if (const auto* divider = DividerOf(*pane))
        pane->SetAutoHideMode(!pane->IsAutoHideMode(), divider->GetCurrentAlignment(), nullptr, TRUE);
}

// Symbol: ?UndockPane@CDockablePane@@UEAAXH@Z
extern "C" void MS_ABI impl__UndockPane_CDockablePane__UEAAXH_Z(CDockablePane* pThis, int bDelay) {
    if (auto* mini = pThis->GetParentMiniFrame(FALSE)) {
        mini->RemovePane(pThis, FALSE);
        return;
    }
    SetDivider(*pThis, nullptr);
    impl__RemovePaneFromDockManager_CBasePane__QEAAXPEAV1_HHH0_Z(pThis, pThis, FALSE, !bDelay, FALSE, nullptr);
    if (!bDelay) pThis->AdjustDockingLayout(nullptr);
}

// Symbol: ?UnSetAutoHideMode@CDockablePane@@UEAAXPEAV1@@Z
extern "C" void MS_ABI impl__UnSetAutoHideMode_CDockablePane__UEAAXPEAV1__Z(
    CDockablePane* pane, CDockablePane* firstInGroup) {
    if (!pane) return;
    const auto found = HiddenTabs().find(pane);
    if (found == HiddenTabs().end()) return pane->EndAutoHide(TRUE);
    const HiddenTab tab = found->second;
    const DWORD alignment = pane->GetCurrentAlignment();
    const CRect bounds = BoundsIn(nullptr, tab.window);
    pane->EndAutoHide(TRUE);
    if (PermanentWindow(tab.window) == pane) RejoinTabGroup(*pane, tab, firstInGroup, alignment, bounds);
}

// Symbol: ?UpdateTooltips@CDockablePane@@IEAAXXZ
extern "C" void MS_ABI impl__UpdateTooltips_CDockablePane__IEAAXXZ(CDockablePane* pThis) {
    auto* toolTip = ToolTipOf(*pThis);
    if (!toolTip || !toolTip->m_hWnd) return;
    const HWND window = pThis->m_hWnd;
    CRect bounds;
    ::GetWindowRect(window, bounds);
    POINT origin{};
    ::ClientToScreen(window, &origin);

    const auto buttons = CaptionButtonsOf(*pThis);
    const UINT_PTR count = ::SendMessageW(toolTip->m_hWnd, TTM_GETTOOLCOUNT, 0, 0);
    TOOLINFOW tool{sizeof tool};
    tool.hwnd = window;
    tool.lpszText = LPSTR_TEXTCALLBACKW;
    for (UINT_PTR i = 0; i < buttons.size(); ++i) {
        // The caption is above the client area.
        CRect rect = buttons[i]->GetRect();
        rect.OffsetRect(0, bounds.top - origin.y);
        tool.rect = *static_cast<const RECT*>(rect);
        tool.uId = i + 1;
        ::SendMessageW(toolTip->m_hWnd, i < count ? TTM_NEWTOOLRECTW : TTM_ADDTOOLW, 0, reinterpret_cast<LPARAM>(&tool));
    }
    for (UINT_PTR i = buttons.size(); i < count; ++i) {
        tool.uId = i + 1;
        ::SendMessageW(toolTip->m_hWnd, TTM_DELTOOLW, 0, reinterpret_cast<LPARAM>(&tool));
    }
}

int CDockablePane::OnCreate(CREATESTRUCTW* create) {
    return impl__OnCreate_CDockablePane__IEAAHPEAUtagCREATESTRUCTW___Z(this, create);
}
void CDockablePane::OnDestroy() { impl__OnDestroy_CDockablePane__IEAAXXZ(this); }
void CDockablePane::OnNcCalcSize(BOOL valid, NCCALCSIZE_PARAMS* params) {
    impl__OnNcCalcSize_CDockablePane__IEAAXHPEAUtagNCCALCSIZE_PARAMS___Z(this, valid, params);
}
void CDockablePane::OnNcPaint() { impl__OnNcPaint_CDockablePane__IEAAXXZ(this); }
LRESULT CDockablePane::OnNcHitTest(CPoint point) {
    return impl__OnNcHitTest_CDockablePane__IEAA_JVCPoint___Z(this, Pack(point));
}
void CDockablePane::OnNcMouseMove(UINT hit, CPoint point) {
    impl__OnNcMouseMove_CDockablePane__IEAAXIVCPoint___Z(this, hit, point);
}
void CDockablePane::OnNcLButtonDown(UINT hit, CPoint point) {
    impl__OnNcLButtonDown_CDockablePane__IEAAXIVCPoint___Z(this, hit, point);
}
void CDockablePane::OnLButtonDown(UINT flags, CPoint point) {
    impl__OnLButtonDown_CDockablePane__IEAAXIVCPoint___Z(this, flags, point);
}
void CDockablePane::OnLButtonUp(UINT flags, CPoint point) {
    impl__OnLButtonUp_CDockablePane__IEAAXIVCPoint___Z(this, flags, point);
}
void CDockablePane::OnLButtonDblClk(UINT flags, CPoint point) {
    impl__OnLButtonDblClk_CDockablePane__IEAAXIVCPoint___Z(this, flags, point);
}
void CDockablePane::OnMouseMove(UINT flags, CPoint point) {
    impl__OnMouseMove_CDockablePane__IEAAXIVCPoint___Z(this, flags, point);
}
void CDockablePane::OnCancelMode() { impl__OnCancelMode_CDockablePane__IEAAXXZ(this); }
LRESULT CDockablePane::OnCaptureChanged(WPARAM wParam, LPARAM lParam) {
    if (::GetCapture() != m_hWnd) {
        m_bPrepareToFloat = false;
        StopCaptionButtonsTracking();
    }
    return OnDragCaptureChanged(wParam, lParam);
}
