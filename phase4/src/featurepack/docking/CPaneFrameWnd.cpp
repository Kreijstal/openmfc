// CPaneFrameWnd — OpenMFC implementation.
// Sources: cbarcore.cpp, global_other-6_impl.cpp, mfccore.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/CMFCCustomizeButtonSupport.h"
#include "detail/MultiPaneFrameSupport.h"
#include "detail/PaneContainerLayout.h"
#include "detail/CbarcoreSupport.h"
#include "detail/CPaneFrameWndSupport.h"
#include "detail/DragFrameSupport.h"
#include "detail/MfccoreSupport.h"
#include "detail/Pane16MsgmapSupport.h"
#include "detail/SdkVirtualCall.h"

#include <cstdlib>
#include <cstring>
#include <new>
#include <string>
#include <windowsx.h>
#include "detail/VirtualCall.h"

static_assert(sizeof(CPaneFrameWnd) == 0x258);

extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CBasePane__SAPEAUCRuntimeClass__XZ();
extern "C" int MS_ABI impl__AddMiniFrame_CDockingManager__UEAAHPEAVCPaneFrameWnd___Z(
    CDockingManager*, void*);
extern "C" int MS_ABI impl__RemoveMiniFrame_CDockingManager__UEAAHPEAVCPaneFrameWnd___Z(
    CDockingManager*, void*);
extern "C" unsigned int impl__AFX_WM_CHECKEMPTYMINIFRAME__3IA;
extern "C" int MS_ABI impl__GetTotalRefCount_CPaneContainerManager__QEBAHXZ(const void*);
extern "C" void* MS_ABI impl__GetParentMiniFrame_CBasePane__UEBAPEAVCPaneFrameWnd__H_Z(const CBasePane*, int);
extern "C" void MS_ABI impl__CalcExpectedDockedRect_CDockingManager__QEAAXPEAVCWnd__VCPoint__AEAVCRect__AEAHPEAPEAVCDockablePane___Z(
    CDockingManager*, CWnd*, CPoint, CRect*, BOOL*, CDockablePane**);
extern "C" void MS_ABI impl__EnterDragMode_CPane__MEAAXH_Z(CPane*, int);
extern "C" void MS_ABI impl__SetDragMode_CPane__MEAAXH_Z(CPane*, int);
extern "C" int MS_ABI impl__OnMoveMiniFrame_CDockingManager__UEAAHPEAVCWnd___Z(CDockingManager*, CWnd*);
extern "C" int MS_ABI impl__GetDockingMode_CBasePane__UEBA_AW4AFX_DOCK_TYPE__XZ(const CBasePane*);
extern "C" void* MS_ABI impl__DockPaneStandard_CMultiPaneFrameWnd__MEAAPEAVCDockablePane__AEAH_Z(void*, int*);
extern "C" void MS_ABI impl__OnDockToRecentPos_CPaneFrameWnd__UEAAXXZ(void*);
extern "C" int MS_ABI impl__AddRemovePaneFromGlobalList_CPaneFrameWnd__SAHPEAVCBasePane__H_Z(void*, int);
extern "C" void* MS_ABI impl__AfxFindStringResourceHandle__YAPEAUHINSTANCE____I_Z(UINT);
extern "C" void MS_ABI impl__AfxThrowInvalidArgException__YAXXZ();
extern "C" void* impl__m_pActivePopupMenu_CMFCPopupMenu__1PEAV1_EA;
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_COleIPFrameWndEx__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_COleDocIPFrameWndEx__SAPEAUCRuntimeClass__XZ();
extern "C" int MS_ABI impl__LoadState_CMFCToolBar__UEAAHPEB_WHI_Z(CMFCToolBar*, const wchar_t*, int, UINT);
extern "C" int MS_ABI impl__LoadState_CDockablePaneAdapter__UEAAHPEB_WHI_Z(void*, const wchar_t*, int, UINT);
extern "C" int MS_ABI impl__LoadState_CDockablePane__UEAAHPEB_WHI_Z(CDockablePane*, const wchar_t*, int, UINT);
extern "C" int MS_ABI impl__LoadState_CPane__UEAAHPEB_WHI_Z(CPane*, const wchar_t*, int, UINT);
extern "C" int MS_ABI impl__LoadState_CBasePane__UEAAHPEB_WHI_Z(CBasePane*, const wchar_t*, int, UINT);
extern "C" int MS_ABI impl__OnShowControlBarMenu_CPane__UEAAHVCPoint___Z(CPane*, long long);
extern "C" void MS_ABI impl__OnPaneContextMenu_CBasePane__UEAAXPEAVCWnd__VCPoint___Z(CBasePane*, CWnd*, long long);
extern "C" void MS_ABI impl__GetPaneList_CBaseTabbedPane__UEAAXAEAVCObList__PEAUCRuntimeClass___Z(
    CBaseTabbedPane*, CObList*, CRuntimeClass*);
extern "C" void MS_ABI impl__SaveRecentFloatingState_CPaneFrameWnd__MEAAXXZ(void*);
extern "C" void MS_ABI impl__OnCapture_CPaneFrameWnd__MEAAXH_Z(void*, int);

// ---------------------------------------------------------------------------
// Retail decode notes for the handlers added in this file.
//
// Older unqualified retail addresses in this file refer to mfc140.dll (ANSI
// twin). Image-qualified citations updated here distinguish mfc140.dll from
// mfc140u.dll; Unicode RVAs are used only where disas.py --u resolved them.
// Function bodies are byte-identical across the images, but export RVAs differ.
// Function-entry and instruction-level addresses are identified in context.
// A USER32 import resolving to SendMessageA in mfc140.dll corresponds to
// SendMessageW in mfc140u; code writes ::SendMessage and lets UNICODE pick. An
// indirect `call *0x1802c5bd0` in an ANSI retail listing is the CFG guard
// dispatch (__guard_dispatch_icall_fptr), i.e. an ordinary indirect call
// through RAX -- it is not a USER32 import.
//
// CPaneFrameWnd reserves the retail member region. Its handlers use the
// state owned by CPaneFrameWndSupport for fields in that region.

// Sibling exports defined later in this translation unit or in other phase4
// translation units.  Declared here so the handlers below can call the thunk
// instead of the C++ method (which has no internal definition to link to).
extern "C" void* MS_ABI impl__SetWindowPos_CBasePane__UEAAPEAXPEBVCWnd__HHHHIPEAX_Z(
    CBasePane* pThis, const CWnd* pWndInsertAfter, int x, int y, int cx, int cy,
    unsigned int flags, void* pParams);
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CPane__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CDockablePane__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CDockablePaneAdapter__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCOutlookBar__SAPEAUCRuntimeClass__XZ();
extern "C" int MS_ABI impl__SaveState_CDockablePaneAdapter__UEAAHPEB_WHI_Z(
    void* pThis, const wchar_t* lpszProfileName, int nIndex, unsigned int uiID);
extern "C" int MS_ABI impl__IsDocked_CBasePane__UEBAHXZ(const CBasePane* pThis);
extern "C" int MS_ABI impl__IsInFloatingMultiPaneFrameWnd_CDockablePane__UEBAHXZ(
    const CDockablePane* pThis);
extern "C" int MS_ABI impl__CanAcceptPane_CMFCOutlookBar__UEBAHPEBVCBasePane___Z(
    const void* pThis, const void* pPane);
extern "C" int MS_ABI impl__SaveState_CBasePane__UEAAHPEB_WHI_Z(
    CBasePane* pThis, const wchar_t* lpszProfileName, int nIndex, unsigned int uiID);
extern "C" int MS_ABI impl__SaveState_CPane__UEAAHPEB_WHI_Z(
    CPane* pThis, const wchar_t* lpszProfileName, int nIndex, unsigned int uiID);
extern "C" int MS_ABI impl__SaveState_CMFCToolBar__UEAAHPEB_WHI_Z(
    CMFCToolBar* pThis, const wchar_t* lpszProfileName, int nIndex, unsigned int uiID);
extern "C" std::int32_t impl__m_bHandleMinSize_CPane__2HA;
extern "C" void  MS_ABI impl__ArrangeCaptionButtons_CPaneFrameWnd__IEAAXXZ(void* pThis);
extern "C" void  MS_ABI impl__OnTrackCaptionButtons_CPaneFrameWnd__MEAAXVCPoint___Z(void* pThis, CPoint point);
extern "C" void  MS_ABI impl__SetCaptionButtonsToolTips_CPaneFrameWnd__IEAAXXZ(void* pThis);
extern "C" int   MS_ABI impl__GetDockingMode_CPaneFrameWnd__UEBA_AW4AFX_DOCK_TYPE__XZ(const void* pThis);
extern "C" void  MS_ABI impl__SetRollUpTimer_CPaneFrameWnd__IEAAXXZ(void* pThis);
extern "C" void  MS_ABI impl__SetCaptionButtons_CPaneFrameWnd__UEAAXK_Z(void* pThis, unsigned long dwButtons);
extern "C" void  MS_ABI impl__RemoveAllCaptionButtons_CPaneFrameWnd__IEAAXXZ(void* pThis);
extern "C" void  MS_ABI impl__OnSetRollUpTimer_CPaneFrameWnd__UEAAXXZ(void* pThis);
extern "C" void  MS_ABI impl__CloseMiniFrame_CPaneFrameWnd__MEAAXXZ(void* pThis);
extern "C" int MS_ABI impl__RestoreOriginalState_CMFCToolBar__UEAAHXZ(CMFCToolBar*);
extern "C" int MS_ABI impl__IsUserDefined_CMFCToolBar__QEBAHXZ(const CMFCToolBar*);
extern "C" std::int32_t impl__m_bCustomizeMode_CMFCToolBar__1HA;
extern "C" void MS_ABI impl__RemoveButton_CPaneFrameWnd__IEAAXI_Z(void*, UINT);
extern "C" void MS_ABI impl__AddButton_CPaneFrameWnd__MEAAXI_Z(void*, UINT);
extern "C" void  MS_ABI impl__OnNcPaint_CPaneFrameWnd__IEAAXXZ(void*);
extern "C" void  MS_ABI impl__RedrawCaptionButton_CPaneFrameWnd__IEAAXPEAVCMFCCaptionButton___Z(
    void* pThis, void* pButton);

extern "C" int   MS_ABI impl__PreCreateWindow_CWnd__UEAAHAEAUtagCREATESTRUCTW___Z(CWnd* pThis, CREATESTRUCTW& cs);
// Retail static (?m_nRollTimeOut@CPaneFrameWnd@@2IA, .data 0x3aab24) -- the
// WM_TIMER interval SetRollUpTimer passes to ::SetTimer.  Defined in
// phase4/src/featurepack/docking/StaticData.cpp.
extern "C" unsigned int impl__m_nRollTimeOut_CPaneFrameWnd__2IA;
extern "C" int MS_ABI impl__GetCaptionButtonTotalWidth_CPaneFrameWnd__IEBAHXZ(const void*);

extern "C" void  MS_ABI impl__OnSetFocus_CWnd__IEAAXPEAV1__Z(CWnd* pThis, CWnd* pOldWnd);
extern "C" void  MS_ABI impl__OnNcDestroy_CWnd__IEAAXXZ(CWnd* pThis);
extern "C" void* MS_ABI impl__GetTopLevelParent_CWnd__QEBAPEAV1_XZ(const CWnd* pThis);
extern "C" CFrameWnd* MS_ABI impl__GetParentFrame_CWnd__QEBAPEAVCFrameWnd__XZ(const CWnd* pThis);
extern "C" int   MS_ABI impl__GetDlgCtrlID_CWnd__QEBAHXZ(const CWnd* pThis);
extern "C" CRuntimeClass* MS_ABI impl__GetRuntimeClass_CObject__UEBAPEAUCRuntimeClass__XZ(const void* pThis);
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CBaseTabbedPane__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CFrameWnd__SAPEAUCRuntimeClass__XZ();
extern "C" void  MS_ABI impl__AdjustRectToWorkArea_CGlobalUtils__QEAAXAEAVCRect__PEAV2__Z(
                     void* pThis, CRect* rect, CRect* pRectDelta);
// The global CGlobalUtils instance (retail mfc140.dll: object at .data VA 0x1803aacf8).
// CGlobalUtils::AdjustRectToWorkArea reads no members, so passing the exported
// storage is safe even though OpenMFC never runs a constructor over it.
extern "C" unsigned char impl__afxGlobalUtils__3VCGlobalUtils__A[];

namespace {
constexpr UINT_PTR dockingTimer = 0xec04;
constexpr UINT_PTR rollupTimer = 0xec05;
constexpr DWORD autoRollupStyle = 0x10; // AFX_CBRS_AUTO_ROLLUP
constexpr UINT kToolbarOptionsHit = 0x19;

bool IsExposedPaneFrameAt(HWND window, POINT point) {
    RECT bounds{};
    if (!::IsWindowVisible(window) || !::IsWindowEnabled(window) ||
        !::GetWindowRect(window, &bounds) || !::PtInRect(&bounds, point))
        return false;

    // An owned popup can be omitted by the desktop's point lookup.
    for (HWND above = ::GetWindow(window, GW_HWNDPREV); above; above = ::GetWindow(above, GW_HWNDPREV)) {
        if (::IsWindowVisible(above) && ::GetWindowRect(above, &bounds) && ::PtInRect(&bounds, point))
            return false;
    }
    return true;
}

CPane* EmbeddedPane(const void* frame) {
    HWND pane = nullptr;
    {
        std::lock_guard<std::mutex> lock(g_other6Mutex);
        if (const auto* state = FindStatePtr(frame)) pane = state->paneHwnd;
    }
    auto* window = static_cast<CWnd*>(CWnd::FromHandlePermanent(pane));
    return window && window->IsKindOf(RUNTIME_CLASS(CPane)) ? static_cast<CPane*>(window) : nullptr;
}

// Registry behind CPaneFrameWnd::m_mapFloatingBars. Retail mfc140.dll keeps a
// CMap<UINT,UINT,HWND__*,HWND__*> in static storage at .data VA 0x1803aad90 and
// AddRemovePaneFromGlobalList / FindFloatingPaneByID / GetPaneList are its only
// readers and writers.  The exported data symbol below is only storage (no
// constructed CMap), so the three functions share this private table instead.
// NOTE on who fills it: ReplacePane below calls AddRemovePaneFromGlobalList
// (remove-then-add, as retail does), and CDockablePane.cpp calls it too.  What
// is still missing is retail's registration from the frame's own AddPane
// (0xaf330 -- the call at 0xaf41a, with bAdd=TRUE) and RemovePane (0xaf680 --
// the call at 0xaf6a4, with bAdd=FALSE); this file's AddPane/RemovePane do not
// touch the registry, so a pane that is only ever added never appears here.
std::mutex& FloatingPaneMutex() { static std::mutex m; return m; }
std::unordered_map<int, HWND>& FloatingPaneMap() {
    static std::unordered_map<int, HWND> m;
    return m;
}

CMFCCaptionButton* FindCaptionButton(const PaneFrameState& state, UINT id) {
    for (const auto& button : state.captionButtons)
        if (button->m_nHit == id) return button.get();
    return nullptr;
}

CMFCCaptionButton* HitCaptionButton(const void* frame, CPoint screen) {
    const HWND window = HwndOf(const_cast<void*>(frame));
    RECT bounds{};
    if ((::GetWindowLongPtrW(window, GWL_STYLE) & WS_CAPTION) != WS_CAPTION ||
        !::GetWindowRect(window, &bounds)) return nullptr;
    CPoint point(screen.x - bounds.left, screen.y - bounds.top);
    if (::GetWindowLongPtrW(window, GWL_EXSTYLE) & WS_EX_LAYOUTRTL)
        point.x = bounds.right - bounds.left - 1 - point.x;
    std::lock_guard<std::mutex> lock(g_other6Mutex);
    if (const auto* state = FindStatePtr(frame)) {
        for (const auto& button : state->captionButtons)
            if (button->GetRect().PtInRect(point)) return button.get();
    }
    return nullptr;
}

// Members that the public header reads and writes inline.
struct FrameMembers : CPaneFrameWnd {
    static bool BlocksMove(CPaneFrameWnd& frame) {
        return (frame.*(&FrameMembers::_paneFrameBeforeCaptionHeight))[0] != 0;
    }
    static BOOL& Active(CPaneFrameWnd& frame) {
        return *reinterpret_cast<BOOL*>(frame.*(&FrameMembers::_paneFrameBeforeCaptionHeight) + 4); // 0xec
    }
    static bool& Captured(CPaneFrameWnd& frame) {
        static_assert(offsetof(FrameMembers, m_nCaptionHeight) == 0x114);
        return *reinterpret_cast<bool*>(frame.*(&FrameMembers::_paneFrameBeforeCaptionHeight) + 0x25); // 0x10d
    }
    static RECT& RecentFloatingRect(CPaneFrameWnd& frame) {
        static_assert(offsetof(FrameMembers, m_nCaptionHeight) + sizeof(UINT) + 0x38 == 0x150);
        return *reinterpret_cast<RECT*>(frame.*(&FrameMembers::_paneFrameBeforeMinSize) + 0x38);
    }
};

CPoint CaptionMessagePoint(LPARAM position) {
    return CPoint(GET_X_LPARAM(position), GET_Y_LPARAM(position));
}

constexpr UINT kMiniFrameTooltipType = 8;

HWND CaptionTooltipWindow(const void* frame) {
    std::lock_guard<std::mutex> lock(g_other6Mutex);
    const auto* state = FindStatePtr(frame);
    return state && state->toolTip ? state->toolTip->m_hWnd : nullptr;
}

void DeleteCaptionTooltip(const void* frame) {
    CToolTipCtrl* tooltip = nullptr;
    {
        std::lock_guard<std::mutex> lock(g_other6Mutex);
        if (auto* state = FindStatePtr(frame)) tooltip = std::exchange(state->toolTip, nullptr);
    }
    CTooltipManager::DeleteToolTip(tooltip);
}

LRESULT CALLBACK CaptionTooltipSubclass(HWND tooltip, UINT message, WPARAM wParam, LPARAM lParam,
                                        UINT_PTR, DWORD_PTR owner) {
    const LRESULT result = ::DefSubclassProc(tooltip, message, wParam, lParam);
    if (message == TTM_WINDOWFROMPOINT && lParam &&
        (!result || reinterpret_cast<HWND>(result) == ::GetDesktopWindow()) &&
        IsExposedPaneFrameAt(reinterpret_cast<HWND>(owner), *reinterpret_cast<const POINT*>(lParam)))
        return static_cast<LRESULT>(owner);
    return result;
}

void CreateCaptionTooltip(CPaneFrameWnd& frame) {
    if (!frame.m_hWnd) return;
    INITCOMMONCONTROLSEX controls{sizeof(controls), ICC_WIN95_CLASSES};
    ::InitCommonControlsEx(&controls);
    CToolTipCtrl* tooltip = nullptr;
    if (CTooltipManager::CreateToolTip(tooltip, &frame, kMiniFrameTooltipType)) {
        ::SetWindowSubclass(tooltip->m_hWnd, CaptionTooltipSubclass, 0, reinterpret_cast<DWORD_PTR>(frame.m_hWnd));
        std::lock_guard<std::mutex> lock(g_other6Mutex);
        GetState(&frame).toolTip = tooltip;
    }
}

void RelayCaptionTooltip(const void* frame, const MSG& message) {
    if (const HWND tooltip = CaptionTooltipWindow(frame))
        ::SendMessageW(tooltip, TTM_RELAYEVENT, 0, reinterpret_cast<LPARAM>(&message));
}

void PopCaptionTooltip(const void* frame) {
    if (const HWND tooltip = CaptionTooltipWindow(frame))
        ::SendMessageW(tooltip, TTM_POP, 0, 0);
}

void TrackCaptionButton(void* frame, UINT id) {
    {
        std::lock_guard<std::mutex> lock(g_other6Mutex);
        auto* state = FindStatePtr(frame);
        if (!state || state->dragging || state->hotButtonID == id) return;
        if (auto* previous = FindCaptionButton(*state, state->hotButtonID))
            previous->m_bFocused = FALSE;
        state->hotButtonID = id;
        if (auto* current = FindCaptionButton(*state, id)) current->m_bFocused = TRUE;
        if (auto* pressed = FindCaptionButton(*state, state->hitButtonID))
            pressed->m_bPushed = pressed->m_nHit == id;
    }
    ::SendMessageW(HwndOf(frame), WM_NCPAINT, 0, 0);
}
}  // namespace

namespace {
namespace sdk = openmfc::detail::sdk;

// The native classes declare these virtuals in another order than the public
// headers, so an application's frame or pane has to be called by position.
int CaptionHeight(const CPaneFrameWnd& frame) {
    return sdk::HasClientVtable(&frame) ? sdk::CallVirtual<int>(&frame, sdk::paneFrame::GetCaptionHeight)
                                        : frame.GetCaptionHeight();
}
CWnd* HostedPane(const CPaneFrameWnd& frame) {
    return sdk::HasClientVtable(&frame) ? sdk::CallVirtual<CWnd*>(&frame, sdk::paneFrame::GetPane) : frame.GetPane();
}
CWnd* FirstVisiblePane(const CPaneFrameWnd& frame) {
    return sdk::HasClientVtable(&frame) ? sdk::CallVirtual<CWnd*>(&frame, sdk::paneFrame::GetFirstVisiblePane)
                                        : frame.GetFirstVisiblePane();
}
BOOL CursorOpensFrame(const CPaneFrameWnd& frame) {
    return sdk::HasClientVtable(&frame) ? sdk::CallVirtual<BOOL>(&frame, sdk::paneFrame::IsRollDown) : frame.IsRollDown();
}
BOOL CursorClosesFrame(const CPaneFrameWnd& frame) {
    return sdk::HasClientVtable(&frame) ? sdk::CallVirtual<BOOL>(&frame, sdk::paneFrame::IsRollUp) : frame.IsRollUp();
}
void CaptionBounds(const CPaneFrameWnd& frame, CRect& rect) {
    if (sdk::HasClientVtable(&frame)) sdk::CallVirtual<void>(&frame, sdk::paneFrame::GetCaptionRect, &rect);
    else frame.GetCaptionRect(rect);
}
void BorderSize(const CPaneFrameWnd& frame, CRect& rect) {
    if (sdk::HasClientVtable(&frame)) sdk::CallVirtual<void>(&frame, sdk::paneFrame::CalcBorderSize, &rect);
    else frame.CalcBorderSize(rect);
}
void MinTrackSize(CPaneFrameWnd& frame, CSize& size, MINMAXINFO* limits) {
    if (sdk::HasClientVtable(&frame)) sdk::CallVirtual<void>(&frame, sdk::paneFrame::CalcMinSize, &size, limits);
    else frame.CalcMinSize(size, limits);
}
CFrameWnd* OwnerFrameOf(const CPaneFrameWnd& frame) {
    HWND owner = nullptr;
    {
        std::lock_guard<std::mutex> lock(g_other6Mutex);
        if (const auto* state = FindStatePtr(&frame)) owner = state->ownerHwnd;
    }
    auto* window = static_cast<CWnd*>(CWnd::FromHandlePermanent(owner));
    return window && window->IsKindOf(RUNTIME_CLASS(CFrameWnd)) ? static_cast<CFrameWnd*>(window) : nullptr;
}
const sdk::FrameSlots* FeatureFrameSlots(const CFrameWnd& frame) {
    if (frame.IsKindOf(RUNTIME_CLASS(CFrameWndEx))) return &sdk::frameEx;
    if (frame.IsKindOf(RUNTIME_CLASS(CMDIFrameWndEx))) return &sdk::mdiFrameEx;
    if (frame.IsKindOf(RUNTIME_CLASS(CMDIChildWndEx))) return &sdk::mdiChildEx;
    if (frame.IsKindOf(impl__GetThisClass_COleIPFrameWndEx__SAPEAUCRuntimeClass__XZ()) ||
        frame.IsKindOf(impl__GetThisClass_COleDocIPFrameWndEx__SAPEAUCRuntimeClass__XZ())) return &sdk::oleFrameEx;
    return nullptr;
}
void AdjustFrameLayout(CPaneFrameWnd& frame) {
    if (sdk::HasClientVtable(&frame)) sdk::CallVirtual<void>(&frame, sdk::paneFrame::AdjustLayout);
    else frame.AdjustLayout();
}
void FitContent(CPaneFrameWnd& frame) {
    if (sdk::HasClientVtable(&frame)) sdk::CallVirtual<void>(&frame, sdk::paneFrame::SizeToContent);
    else frame.SizeToContent();
}
void NotifyCapture(CPaneFrameWnd& frame, BOOL captured) {
    if (sdk::HasClientVtable(&frame)) sdk::CallVirtual<void>(&frame, sdk::paneFrame::OnCapture, captured);
    else openmfc::detail::Virtual<133>(impl__OnCapture_CPaneFrameWnd__MEAAXH_Z)(&frame, captured);
}
void PressButton(CPaneFrameWnd& frame, UINT hit) {
    if (sdk::HasClientVtable(&frame)) sdk::CallVirtual<void>(&frame, sdk::paneFrame::OnPressButtons, hit);
    else frame.OnPressButtons(hit);
}
void RefreshCaptionHeight(CPaneFrameWnd& frame) {
    if (sdk::HasClientVtable(&frame)) sdk::CallVirtual<void>(&frame, sdk::paneFrame::RecalcCaptionHeight);
    else frame.RecalcCaptionHeight();
}
BOOL CanClosePane(const CBasePane& pane) {
    return sdk::HasClientVtable(&pane) ? sdk::CallVirtual<BOOL>(&pane, sdk::pane::CanBeClosed) : pane.CanBeClosed();
}
void PaneMinSize(const CPane& pane, CSize& size) {
    if (sdk::HasClientVtable(&pane)) sdk::CallVirtual<void>(&pane, sdk::pane::GetMinSize, &size);
    else pane.GetMinSize(size);
}
template<class Pane>
void AdjustPaneLayout(Pane& pane) {
    if (sdk::HasClientVtable(&pane)) sdk::CallVirtual<void>(&pane, sdk::pane::AdjustLayout);
    else pane.AdjustLayout();
}
CSize PaneFixedSize(CPane& pane) {
    if (!sdk::HasClientVtable(&pane)) return pane.CalcFixedLayout(FALSE, TRUE);
    CSize size;
    sdk::CallVirtual<CSize*>(&pane, sdk::pane::CalcFixedLayout, &size, FALSE, TRUE);
    return size;
}
}

// Symbol: ?Create@CPaneFrameWnd@@UEAAHPEB_WKAEBUtagRECT@@PEAVCWnd@@PEAUCCreateContext@@@Z
extern "C" int MS_ABI impl__Create_CPaneFrameWnd__UEAAHPEB_WKAEBUtagRECT__PEAVCWnd__PEAUCCreateContext___Z(
    void* pThis, const wchar_t* lpszClassName, unsigned long dwStyle, const RECT& rect, CWnd* pParentWnd, CCreateContext* pContext) {
    return pThis && static_cast<CPaneFrameWnd*>(pThis)->CreatePopup(
        0, lpszClassName, dwStyle, rect, pParentWnd, pContext);
}
// Symbol: ?AddPane@CPaneFrameWnd@@UEAAXPEAVCBasePane@@@Z
// Retail mfc140.dll (ANSI twin) entry RVA 0xaf330 stores pPane->m_hWnd at
// CPaneFrameWnd +0x148 before adding the pane to its list. Keep the equivalent
// side-table handle in sync with the pane-pointer list used by GetPane().
extern "C" void MS_ABI impl__AddPane_CPaneFrameWnd__UEAAXPEAVCBasePane___Z(void* pThis, void* pPane) {
    if (!pThis || !pPane) return;
    auto* pane = static_cast<CBasePane*>(pPane);
    const HWND paneHwnd = pane->GetSafeHwnd();
    bool first = false;
    {
        std::lock_guard<std::mutex> lock(g_other6Mutex);
        auto& state = GetState(pThis);
        first = !state.paneHwnd && !state.captionButtonsConfigured;
        state.paneHwnd = paneHwnd;
    }
    {
        std::lock_guard<std::mutex> lock(g_wave2Mutex);
        PaneState& state = g_framePanes[pThis];
        AddUniquePane(state, pPane);
        state.rollUp = FALSE;
    }
    impl__AddRemovePaneFromGlobalList_CPaneFrameWnd__SAHPEAVCBasePane__H_Z(pPane, TRUE);
    if (first && paneHwnd && CanClosePane(*pane) &&
        (::GetWindowLongPtrW(HwndOf(pThis), GWL_STYLE) & WS_SYSMENU))
        openmfc::detail::Virtual<101>(impl__SetCaptionButtons_CPaneFrameWnd__UEAAXK_Z)(pThis, 2);
    static_cast<CPaneFrameWnd*>(pThis)->UpdateToolbarOptionsButton();
    if (first) openmfc::detail::Virtual<127>(impl__OnSetRollUpTimer_CPaneFrameWnd__UEAAXXZ)(pThis);
}
// Symbol: ?RemovePane@CPaneFrameWnd@@UEAAXPEAVCBasePane@@HH@Z
// Retail mfc140.dll (ANSI twin) entry RVA 0xaf680 clears +0x148 only when it
// still matches the pane being removed.
extern "C" void MS_ABI impl__RemovePane_CPaneFrameWnd__UEAAXPEAVCBasePane__HH_Z(
    void* pThis, void* pPane, int destroy, int delay) {
    if (!pThis || !pPane) return;
    bool empty = false;
    {
        std::lock_guard<std::mutex> lock(g_wave2Mutex);
        auto it = g_framePanes.find(pThis);
        if (it == g_framePanes.end() ||
            std::find(it->second.panes.begin(), it->second.panes.end(), pPane) == it->second.panes.end()) return;
        RemovePane(it->second, pPane);
        empty = it->second.panes.empty();
        if (empty) it->second.rollUp = FALSE;
    }
    impl__AddRemovePaneFromGlobalList_CPaneFrameWnd__SAHPEAVCBasePane__H_Z(pPane, FALSE);
    HWND paneHwnd = nullptr;
    {
        std::lock_guard<std::mutex> lock(g_other6Mutex);
        if (auto* state = FindStatePtr(pThis)) {
            state->noDelayedDestroy = delay != 0;
            if (empty) paneHwnd = std::exchange(state->paneHwnd, nullptr);
        }
    }
    if (paneHwnd) {
        std::lock_guard<std::mutex> lock(FloatingPaneMutex());
        auto& panes = FloatingPaneMap();
        for (auto it = panes.begin(); it != panes.end();) {
            if (it->second == paneHwnd) it = panes.erase(it);
            else ++it;
        }
    }
    const HWND hwnd = HwndOf(pThis);
    if (empty && hwnd) {
        if (destroy) ::DestroyWindow(hwnd);
        else ::PostMessageW(hwnd, impl__AFX_WM_CHECKEMPTYMINIFRAME__3IA, 0, 0);
    }
}
// Symbol: ?AdjustLayout@CPaneFrameWnd@@UEAAXXZ
extern "C" void MS_ABI impl__AdjustLayout_CPaneFrameWnd__UEAAXXZ(void* pThis) {
    if (pThis == nullptr) return;
    const int captionHeight = CaptionHeight(*static_cast<CPaneFrameWnd*>(pThis));
    std::lock_guard<std::mutex> lock(g_wave2Mutex);
    PaneState& state = g_framePanes[pThis];
    if (state.recentRect.Width() <= 0 || state.recentRect.Height() <= 0) {
        state.recentRect = CRect(0, 0, kPaneFrameDefaultWidth, kPaneFrameDefaultHeight);
    }
    if (state.minSize.cx <= 0) state.minSize.cx = kPaneFrameDefaultMinWidth;
    if (state.minSize.cy <= 0) state.minSize.cy = kPaneFrameDefaultMinHeight;
    if (state.rollUp) {
        state.recentRect.bottom = state.recentRect.top + captionHeight + kPaneFrameBorder;
    } else {
        if (state.recentRect.Width() < state.minSize.cx) {
            state.recentRect.right = state.recentRect.left + state.minSize.cx;
        }
        if (state.recentRect.Height() < state.minSize.cy + captionHeight) {
            state.recentRect.bottom = state.recentRect.top + state.minSize.cy + captionHeight;
        }
    }
    state.rollUp = state.recentRect.Height() <= (captionHeight + kPaneFrameBorder);
}
// Symbol: ?CalcBorderSize@CPaneFrameWnd@@UEBAXAEAVCRect@@@Z
extern "C" void MS_ABI impl__CalcBorderSize_CPaneFrameWnd__UEBAXAEAVCRect___Z(void* pThis, CRect* pRect) {
    if (!pRect) return;
    std::lock_guard<std::mutex> lock(g_wave2Mutex);
    const PaneState& state = g_framePanes[pThis];
    const int border = state.panes.empty() ? kPaneFrameThinBorder : kPaneFrameBorder;
    pRect->SetRect(border, border, border, border);
}
// Symbol: ?CalcMinSize@CPaneFrameWnd@@MEAAXAEAVCSize@@PEAUtagMINMAXINFO@@@Z
extern "C" void MS_ABI impl__CalcMinSize_CPaneFrameWnd__MEAAXAEAVCSize__PEAUtagMINMAXINFO___Z(
    void* pThis, CSize* size, MINMAXINFO* limits) {
    if (pThis && size) static_cast<CPaneFrameWnd*>(pThis)->CPaneFrameWnd::CalcMinSize(*size, limits);
}
// Symbol: ?GetCaptionRect@CPaneFrameWnd@@UEBAXAEAVCRect@@@Z
extern "C" void MS_ABI impl__GetCaptionRect_CPaneFrameWnd__UEBAXAEAVCRect___Z(void* pThis, CRect* rect) {
    if (!rect) return;
    WINDOWINFO info{sizeof(info)};
    const auto* frame = static_cast<const CPaneFrameWnd*>(pThis);
    const HWND window = frame ? frame->m_hWnd : nullptr;
    if (!::GetWindowInfo(window, &info) || (info.dwStyle & WS_CAPTION) != WS_CAPTION) {
        rect->SetRectEmpty();
        return;
    }
    const int bottom = info.rcClient.top - info.rcWindow.top;
    rect->SetRect(info.rcClient.left - info.rcWindow.left, bottom - CaptionHeight(*frame),
                  info.rcClient.right - info.rcWindow.left, bottom);
}

static void ReadWindowText(HWND window, CString& text) {
    const int length = window ? ::GetWindowTextLengthW(window) : 0;
    if (!length) return;
    ::GetWindowTextW(window, text.GetBuffer(length + 1), length + 1);
    text.ReleaseBuffer();
}

// Symbol: ?GetCaptionText@CPaneFrameWnd@@UEAA?AV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@XZ
extern "C" CString* MS_ABI impl__GetCaptionText_CPaneFrameWnd__UEAA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ(
    void* pThis, CString* pRet) {
    if (!pRet) return pRet;
    new (pRet) CString;
    auto* frame = static_cast<CPaneFrameWnd*>(pThis);
    if (!frame) return pRet;
    ReadWindowText(frame->m_hWnd, *pRet);
    if (!pRet->IsEmpty()) return pRet;
    if (auto* pane = frame->GetFirstVisiblePane()) ReadWindowText(pane->m_hWnd, *pRet);
    return pRet;
}
// Symbol: ?GetFirstVisiblePane@CPaneFrameWnd@@UEBAPEAVCWnd@@XZ
extern "C" void* MS_ABI impl__GetFirstVisiblePane_CPaneFrameWnd__UEBAPEAVCWnd__XZ(void* pThis) {
    std::lock_guard<std::mutex> lock(g_wave2Mutex);
    const auto entry = g_framePanes.find(pThis);
    if (entry != g_framePanes.end()) {
        for (auto* pane : entry->second.panes) {
            auto* window = static_cast<CWnd*>(pane);
            if (window && ::IsWindowVisible(window->m_hWnd)) return window;
        }
    }
    return nullptr;
}
// Symbol: ?GetPane@CPaneFrameWnd@@UEBAPEAVCWnd@@XZ
extern "C" void* MS_ABI impl__GetPane_CPaneFrameWnd__UEBAPEAVCWnd__XZ(void* pThis) {
    std::lock_guard<std::mutex> lock(g_wave2Mutex);
    const auto it = g_framePanes.find(pThis);
    return it != g_framePanes.end() ? FirstPane(it->second) : nullptr;
}
// Symbol: ?IsRollDown@CPaneFrameWnd@@UEBAHXZ
extern "C" int MS_ABI impl__IsRollDown_CPaneFrameWnd__UEBAHXZ(void* pThis) {
    const HWND window = HwndOf(pThis);
    POINT cursor{};
    if (!window || !::GetCursorPos(&cursor)) return FALSE;
    const HWND hit = ::WindowFromPoint(cursor);
    return hit == window || (hit == ::GetDesktopWindow() && IsExposedPaneFrameAt(window, cursor));
}
// Symbol: ?IsRollUp@CPaneFrameWnd@@UEBAHXZ
extern "C" int MS_ABI impl__IsRollUp_CPaneFrameWnd__UEBAHXZ(void* pThis) {
    {
        std::lock_guard<std::mutex> lock(g_other6Mutex);
        const auto* state = FindStatePtr(pThis);
        if (!state || state->pinned) return FALSE;
    }
    POINT cursor{};
    const HWND window = HwndOf(pThis);
    RECT bounds{};
    return window && ::GetCursorPos(&cursor) && ::GetWindowRect(window, &bounds) &&
        !::PtInRect(&bounds, cursor);
}
// Symbol: ?StartTearOff@CPaneFrameWnd@@QEAAHPEAVCMFCPopupMenu@@@Z
extern "C" int MS_ABI impl__StartTearOff_CPaneFrameWnd__QEAAHPEAVCMFCPopupMenu___Z(void* pThis, void*) {
    auto* frame = static_cast<CPaneFrameWnd*>(pThis);
    if (!frame || !HostedPane(*frame) || !::IsWindow(frame->GetSafeHwnd())) return FALSE;
    frame->BeginPaneDrag();
    return ::GetCapture() == frame->GetSafeHwnd();
}
// Symbol: ?StopCaptionButtonsTracking@CPaneFrameWnd@@MEAAXXZ
extern "C" void MS_ABI impl__StopCaptionButtonsTracking_CPaneFrameWnd__MEAAXXZ(void* pThis) {
    if (!pThis) return;
    const HWND window = HwndOf(pThis);
    {
        std::lock_guard<std::mutex> lock(g_other6Mutex);
        auto* state = FindStatePtr(pThis);
        if (!state || (!state->hitButtonID && !state->hotButtonID)) return;
        if (auto* button = FindCaptionButton(*state, std::exchange(state->hitButtonID, 0u)))
            button->m_bPushed = FALSE;
        if (auto* button = FindCaptionButton(*state, std::exchange(state->hotButtonID, 0u)))
            button->m_bFocused = FALSE;
    }
    if (::GetCapture() == window) ::ReleaseCapture();
    ::SendMessageW(window, WM_NCPAINT, 0, 0);
}

// Symbol: ?StoreRecentDockSiteInfo@CPaneFrameWnd@@UEAAXPEAVCPane@@@Z
extern "C" void MS_ABI impl__StoreRecentDockSiteInfo_CPaneFrameWnd__UEAAXPEAVCPane___Z(void* pThis, void* pPane) {
    std::lock_guard<std::mutex> lock(g_wave2Mutex);
    PaneState& state = g_framePanes[pThis];
    AddUniquePane(state, pPane);
    if (state.recentRect.Width() <= 0 || state.recentRect.Height() <= 0) {
        state.recentRect = CRect(0, 0, kPaneFrameDefaultWidth, kPaneFrameDefaultHeight);
    }
}
// Symbol: ?StoreRecentTabRelatedInfo@CPaneFrameWnd@@UEAAXPEAVCDockablePane@@0@Z
extern "C" void MS_ABI impl__StoreRecentTabRelatedInfo_CPaneFrameWnd__UEAAXPEAVCDockablePane__0_Z(
    void* pThis, void* pPane, void* pTabSibling) {
    std::lock_guard<std::mutex> lock(g_wave2Mutex);
    PaneState& state = g_framePanes[pThis];
    AddUniquePane(state, pPane);
    AddUniquePane(state, pTabSibling);
}
// Symbol: ?UpdateTooltips@CPaneFrameWnd@@IEAAXXZ
// Caption buttons are positioned relative to the window. The control expects client coordinates.
extern "C" void MS_ABI impl__UpdateTooltips_CPaneFrameWnd__IEAAXXZ(void* pThis) {
    const HWND tooltip = CaptionTooltipWindow(pThis);
    if (!tooltip) return;
    const HWND frame = HwndOf(pThis);
    RECT bounds{};
    if (!::GetWindowRect(frame, &bounds)) return;
    ::MapWindowPoints(HWND_DESKTOP, frame, reinterpret_cast<POINT*>(&bounds), 2);

    std::vector<RECT> regions;
    {
        std::lock_guard<std::mutex> lock(g_other6Mutex);
        const auto* state = FindStatePtr(pThis);
        if (!state) return;
        regions.reserve(state->captionButtons.size());
        for (const auto& button : state->captionButtons) {
            RECT rect{};
            if (!button->m_bHidden) {
                const CRect buttonRect = button->GetRect();
                rect = *static_cast<const RECT*>(buttonRect);
                ::OffsetRect(&rect, bounds.left, bounds.top);
            }
            regions.push_back(rect);
        }
    }

    impl__SetCaptionButtonsToolTips_CPaneFrameWnd__IEAAXXZ(pThis);
    TOOLINFOW tool{UINT(TTTOOLINFOW_V2_SIZE)};
    tool.hwnd = frame;
    for (const auto& rect : regions) {
        ++tool.uId;
        tool.rect = rect;
        ::SendMessageW(tooltip, TTM_NEWTOOLRECTW, 0, reinterpret_cast<LPARAM>(&tool));
    }
}
BOOL CPaneFrameWnd::Create(const wchar_t* lpszClassName, DWORD dwStyle, const RECT& rect,
                           CWnd* pParentWnd, CCreateContext* pContext) {
    return impl__Create_CPaneFrameWnd__UEAAHPEB_WKAEBUtagRECT__PEAVCWnd__PEAUCCreateContext___Z(
        this, lpszClassName, dwStyle, rect, pParentWnd, pContext);
}
void CPaneFrameWnd::AdjustLayout() {
    impl__AdjustLayout_CPaneFrameWnd__UEAAXXZ(this);
}
void CPaneFrameWnd::CalcBorderSize(CRect& rect) const {
    impl__CalcBorderSize_CPaneFrameWnd__UEBAXAEAVCRect___Z(const_cast<CPaneFrameWnd*>(this), &rect);
}
void CPaneFrameWnd::CalcMinSize(CSize& size, MINMAXINFO* pMMI) {
    if (!pMMI) return;
    CRect borders(0, 0, 0, 0);
    BorderSize(*this, borders);
    const int buttonWidth = impl__GetCaptionButtonTotalWidth_CPaneFrameWnd__IEBAHXZ(this);
    pMMI->ptMinTrackSize.x = (std::max)(m_sizeMinSize.cx, (std::max)(size.cx, buttonWidth) + borders.left + borders.right);
    pMMI->ptMinTrackSize.y = (std::max)(m_sizeMinSize.cy, size.cy + CaptionHeight(*this) + borders.top + borders.bottom);
}
void CPaneFrameWnd::GetCaptionRect(CRect& rect) const {
    impl__GetCaptionRect_CPaneFrameWnd__UEBAXAEAVCRect___Z(const_cast<CPaneFrameWnd*>(this), &rect);
}
CString CPaneFrameWnd::GetCaptionText() {
    alignas(CString) unsigned char storage[sizeof(CString)];
    auto* text = impl__GetCaptionText_CPaneFrameWnd__UEAA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ(this, reinterpret_cast<CString*>(storage));
    CString result(std::move(*text));
    text->~CString();
    return result;
}
CWnd* CPaneFrameWnd::GetFirstVisiblePane() const {
    return reinterpret_cast<CWnd*>(
        impl__GetFirstVisiblePane_CPaneFrameWnd__UEBAPEAVCWnd__XZ(const_cast<CPaneFrameWnd*>(this)));
}
CWnd* CPaneFrameWnd::GetPane() const {
    return reinterpret_cast<CWnd*>(
        impl__GetPane_CPaneFrameWnd__UEBAPEAVCWnd__XZ(const_cast<CPaneFrameWnd*>(this)));
}
BOOL CPaneFrameWnd::IsRollDown() const {
    return impl__IsRollDown_CPaneFrameWnd__UEBAHXZ(const_cast<CPaneFrameWnd*>(this));
}
BOOL CPaneFrameWnd::IsRollUp() const {
    return impl__IsRollUp_CPaneFrameWnd__UEBAHXZ(const_cast<CPaneFrameWnd*>(this));
}
// The caption strip has priority over the resize border, and the border over
// the interior. Dockable panes can also be resized from the corners. The
// caption counts as client area unless the caller asks for it. Caption buttons
// are looked up separately.
// Symbol: ?HitTest@CPaneFrameWnd@@UEAA_JVCPoint@@H@Z
extern "C" __int64 MS_ABI impl__HitTest_CPaneFrameWnd__UEAA_JVCPoint__H_Z(
    void* pThis, CPoint point, int detectCaption) {
    auto* frame = static_cast<CPaneFrameWnd*>(pThis);
    RECT window{}, client{};
    if (!frame || !::GetWindowRect(frame->m_hWnd, &window) || !::PtInRect(&window, point)) return HTNOWHERE;

    CRect caption;
    CaptionBounds(*frame, caption);
    if (!caption.IsRectEmpty()) {
        caption.OffsetRect(window.left, window.top);
        if (caption.PtInRect(point)) return detectCaption ? HTCAPTION : HTCLIENT;
    }

    auto* pane = HostedPane(*frame);
    if (!pane || !pane->IsKindOf(RUNTIME_CLASS(CMFCToolBar))) {
        constexpr int corner = 16;
        const bool left = point.x < window.left + corner;
        const bool right = point.x >= window.right - corner;
        if (point.y < window.top + corner) {
            if (left) return HTTOPLEFT;
            if (right) return HTTOPRIGHT;
        } else if (point.y >= window.bottom - corner) {
            if (right) return HTBOTTOMRIGHT;
            if (left) return HTBOTTOMLEFT;
        }
    }

    // The system frame may be wider than the border that the class reports.
    ::GetClientRect(frame->m_hWnd, &client);
    ::MapWindowPoints(frame->m_hWnd, HWND_DESKTOP, reinterpret_cast<POINT*>(&client), 2);
    CRect border;
    BorderSize(*frame, border);
    RECT inner{window.left + border.left, window.top + border.top,
               window.right - border.right, window.bottom - border.bottom};
    if (!caption.IsRectEmpty()) {
        inner.left = (std::max<LONG>)(inner.left, caption.left);
        inner.top = (std::max<LONG>)(inner.top, caption.top);
        inner.right = (std::min<LONG>)(inner.right, caption.right);
    }
    inner.bottom = (std::min<LONG>)(inner.bottom, (std::max)(client.bottom, inner.top));
    if (point.y < inner.top) return HTTOP;
    if (point.x < inner.left) return HTLEFT;
    if (point.x >= inner.right) return HTRIGHT;
    if (point.y >= inner.bottom) return HTBOTTOM;
    return ::PtInRect(&client, point) ? HTCLIENT : HTNOWHERE;
}
// Symbol: ?IsCustModeAndNotFloatingToolbar@CPaneFrameWnd@@IEBAHXZ
// Retail: (CMFCToolBar::IsCustomizeMode() && pane != NULL &&
//          !pane->IsKindOf(RUNTIME_CLASS(CMFCToolBar))). The pane HWND at
// retail +0x148 is represented by PaneFrameState::paneHwnd; it is absent until
// a frame's AddPane path populates that side-table slot.
extern "C" int MS_ABI impl__IsCustModeAndNotFloatingToolbar_CPaneFrameWnd__IEBAHXZ(
    const void* pThis) {
    if (pThis == nullptr) return FALSE;
    if (impl__m_bCustomizeMode_CMFCToolBar__1HA == 0) return FALSE;
    CWnd* pPane = nullptr;
    {
        std::lock_guard<std::mutex> lock(g_other6Mutex);
        const PaneFrameState* st = FindStatePtr(pThis);
        if (st && st->paneHwnd) {
            pPane = impl__FromHandlePermanent_CWnd__SAPEAV1_PEAUHWND_____Z(st->paneHwnd);
        }
    }
    if (pPane == nullptr) return FALSE;
    return impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(
               pPane, impl__GetThisClass_CMFCToolBar__SAPEAUCRuntimeClass__XZ())
               ? FALSE : TRUE;
}
// Symbol: ?KillDockingTimer@CPaneFrameWnd@@QEAAXXZ
extern "C" void MS_ABI impl__KillDockingTimer_CPaneFrameWnd__QEAAXXZ(void* pThis) {
    if (pThis == nullptr) return;
    int id = 0;
    {
        std::lock_guard<std::mutex> lock(g_other6Mutex);
        PaneFrameState& st = GetState(pThis);
        id = st.dockTimerID;
    }
    if (id == 0) return;
    HWND hwnd = HwndOf(pThis);
    if (hwnd) ::KillTimer(hwnd, static_cast<UINT_PTR>(id));
    {
        std::lock_guard<std::mutex> lock(g_other6Mutex);
        GetState(pThis).dockTimerID = 0;
    }
}
// Symbol: ?KillRollupTimer@CPaneFrameWnd@@IEAAXXZ
// Retail (0xaf630), transcribed in full:
//     if (m_nRollUpTimerID /*0x124*/ == 0) return;
//     ::KillTimer(m_hWnd, m_nRollUpTimerID);
//     m_nRollUpTimerID = 0;
//     SetCaptionButtons(m_dwCaptionButtons /*0x12c*/ & ~1);   // vtable 0x328
// (an earlier note here called slot 0x328 "an internal virtual ... to refresh
// roll-up visuals" and left the call out.  Dumping the CPaneFrameWnd vtable at
// .rdata VA 0x1802f5ad8 (mfc140.dll) shows 0x328 is ?SetCaptionButtons@CPaneFrameWnd@@UEAAXK@Z
// (0xb13f0), which IS implemented below, so the call is made.  Note retail does
// not store the masked value itself -- SetCaptionButtons stores it at its end.)
// Deviation: SetCaptionButtons is called directly rather than through the
// vtable, so a further-derived override is not reached.
extern "C" void MS_ABI impl__KillRollupTimer_CPaneFrameWnd__IEAAXXZ(void* pThis) {
    if (pThis == nullptr) return;
    int id = 0;
    unsigned long dwButtons = 0;
    {
        std::lock_guard<std::mutex> lock(g_other6Mutex);
        PaneFrameState& st = GetState(pThis);
        id = st.rollupTimerID;
        if (id == 0) return;
        st.rollupTimerID = 0;
        dwButtons = static_cast<unsigned long>(st.rollupFlags);
    }
    HWND hwnd = HwndOf(pThis);
    if (hwnd) ::KillTimer(hwnd, static_cast<UINT_PTR>(id));
    openmfc::detail::Virtual<101>(impl__SetCaptionButtons_CPaneFrameWnd__UEAAXK_Z)(pThis, dwButtons & ~1UL);
}
// The hosted pane keeps the state. The frame has none of its own.
// Symbol: ?LoadState@CPaneFrameWnd@@UEAAHPEB_WI@Z
extern "C" int MS_ABI impl__LoadState_CPaneFrameWnd__UEAAHPEB_WI_Z(
    void* pThis, const wchar_t* profile, unsigned int id) {
    if (!pThis) return FALSE;
    auto* window = HostedPane(*static_cast<CPaneFrameWnd*>(pThis));
    if (!window || !window->IsKindOf(RUNTIME_CLASS(CBasePane))) return TRUE;
    auto* pane = static_cast<CBasePane*>(window);
    const int index = static_cast<int>(id);
    constexpr UINT ownId = UINT(-1);
    if (sdk::HasClientVtable(pane)) return sdk::CallVirtual<BOOL>(pane, sdk::pane::LoadState, profile, index, ownId);
    if (pane->IsKindOf(RUNTIME_CLASS(CMFCToolBar)))
        return openmfc::detail::Virtual<141>(impl__LoadState_CMFCToolBar__UEAAHPEB_WHI_Z)(static_cast<CMFCToolBar*>(pane), profile, index, ownId);
    if (pane->IsKindOf(impl__GetThisClass_CDockablePaneAdapter__SAPEAUCRuntimeClass__XZ()))
        return openmfc::detail::Virtual<141>(impl__LoadState_CDockablePaneAdapter__UEAAHPEB_WHI_Z)(pane, profile, index, ownId);
    if (pane->IsKindOf(RUNTIME_CLASS(CDockablePane)))
        return openmfc::detail::Virtual<141>(impl__LoadState_CDockablePane__UEAAHPEB_WHI_Z)(static_cast<CDockablePane*>(pane), profile, index, ownId);
    if (pane->IsKindOf(RUNTIME_CLASS(CPane)))
        return openmfc::detail::Virtual<141>(impl__LoadState_CPane__UEAAHPEB_WHI_Z)(static_cast<CPane*>(pane), profile, index, ownId);
    return openmfc::detail::Virtual<141>(impl__LoadState_CBasePane__UEAAHPEB_WHI_Z)(pane, profile, index, ownId);
}
namespace {
CMFCDragFrameImpl* FrameDrag(CPaneFrameWnd& frame) {
    std::lock_guard<std::mutex> lock(g_other6Mutex);
    auto* state = FindStatePtr(&frame);
    return state ? &state->dragFrame : nullptr;
}
}

// Symbol: ?MoveDragFrame@CPaneFrameWnd@@IEAAXXZ
extern "C" void MS_ABI impl__MoveDragFrame_CPaneFrameWnd__IEAAXXZ(void* pThis) {
    if (pThis) {
        if (auto* drag = FrameDrag(*static_cast<CPaneFrameWnd*>(pThis)))
            openmfc::detail::UpdateDockDragPreview(*drag, true, true);
    }
}
// The owning frame decides whether the moved mini-frame can dock.
// Symbol: ?MoveMiniFrame@CPaneFrameWnd@@IEAAHXZ
extern "C" int MS_ABI impl__MoveMiniFrame_CPaneFrameWnd__IEAAHXZ(void* pThis) {
    auto* frame = static_cast<CPaneFrameWnd*>(pThis);
    CFrameWnd* owner = frame ? OwnerFrameOf(*frame) : nullptr;
    const auto* slots = owner ? FeatureFrameSlots(*owner) : nullptr;
    if (!slots) return FALSE;
    if (sdk::HasClientVtable(owner))
        return sdk::CallVirtual<BOOL>(owner, slots->onMoveMiniFrame, static_cast<CWnd*>(frame));
    CGlobalUtils utils;
    auto* manager = utils.GetDockingManager(owner);
    return manager && openmfc::detail::Virtual<17>(impl__OnMoveMiniFrame_CDockingManager__UEAAHPEAVCWnd___Z)(manager, frame);
}
// Symbol: ?OnBeforeDock@CPaneFrameWnd@@UEAAHXZ
extern "C" int MS_ABI impl__OnBeforeDock_CPaneFrameWnd__UEAAHXZ(void* pThis) {
    if (!pThis || ::GetKeyState(VK_CONTROL) < 0) return FALSE;
    auto* frame = static_cast<CPaneFrameWnd*>(pThis);
    CGlobalUtils utils;
    auto* manager = utils.GetDockingManager(frame);
    if (!manager) return TRUE;
    POINT point{};
    if (!::GetCursorPos(&point)) return FALSE;
    CRect preview;
    BOOL drawTab = FALSE;
    impl__CalcExpectedDockedRect_CDockingManager__QEAAXPEAVCWnd__VCPoint__AEAVCRect__AEAHPEAPEAVCDockablePane___Z(
        manager, frame, CPoint(point), &preview, &drawTab, nullptr);
    return drawTab || !preview.IsRectEmpty();
}
// Symbol: ?OnCancelMode@CPaneFrameWnd@@IEAAXXZ
extern "C" void MS_ABI impl__OnCancelMode_CPaneFrameWnd__IEAAXXZ(void* pThis) {
    if (pThis) static_cast<CPaneFrameWnd*>(pThis)->OnCancelPaneDrag(0, 0);
}
// Symbol: ?OnCapture@CPaneFrameWnd@@MEAAXH@Z
// mfc140u 0xb20e0 forwards capture to CPane::SetDragMode and closes deferred windows on release.
extern "C" void MS_ABI impl__OnCapture_CPaneFrameWnd__MEAAXH_Z(
    void* pThis, int capture) {
    if (!pThis) return;
    FrameMembers::Captured(*static_cast<CPaneFrameWnd*>(pThis)) = capture != FALSE;
    HWND paneWindow = nullptr;
    HWND frameHelper = nullptr;
    const HWND frameWindow = HwndOf(pThis);
    {
        std::lock_guard<std::mutex> lock(g_other6Mutex);
        auto* state = FindStatePtr(pThis);
        if (!state) return;
        state->paneCaptureActive = capture != FALSE;
        paneWindow = state->paneHwnd;
        if (!capture) frameHelper = std::exchange(state->destroyOnReleaseHwnd, nullptr);
    }
    HWND paneHelper = nullptr;
    auto* window = static_cast<CWnd*>(CWnd::FromHandlePermanent(paneWindow));
    if (window && window->IsKindOf(RUNTIME_CLASS(CPane))) {
        auto* pane = static_cast<CPane*>(window);
        openmfc::detail::Virtual<197>(impl__SetDragMode_CPane__MEAAXH_Z)(pane, capture);
        if (!capture) paneHelper = std::exchange(pane->m_hwndMiniFrameToBeClosed, nullptr);
    }
    if (::IsWindow(frameHelper)) ::DestroyWindow(frameHelper);
    if (paneHelper != frameWindow && paneHelper != frameHelper && ::IsWindow(paneHelper))
        ::DestroyWindow(paneHelper);
}
// Escape abandons a drag.
// Symbol: ?OnChar@CPaneFrameWnd@@IEAAXIII@Z
extern "C" void MS_ABI impl__OnChar_CPaneFrameWnd__IEAAXIII_Z(
    void* pThis, unsigned int nChar, unsigned int, unsigned int) {
    if (!pThis) return;
    bool dragging = false;
    if (nChar == VK_ESCAPE) {
        std::lock_guard<std::mutex> lock(g_other6Mutex);
        const auto* state = FindStatePtr(pThis);
        dragging = state && state->dragging;
    }
    auto& frame = *static_cast<CPaneFrameWnd*>(pThis);
    if (dragging) {
        frame.OnCancelPaneDrag(0, 0); // ends in Default
        return;
    }
    if (nChar == VK_ESCAPE && FrameMembers::Captured(frame)) {
        ::ReleaseCapture();
        NotifyCapture(frame, FALSE);
    }
    impl__Default_CWnd__IEAA_JXZ(&frame);
}
// Symbol: ?OnCheckEmptyState@CPaneFrameWnd@@IEAA_J_K_J@Z
extern "C" __int64 MS_ABI impl__OnCheckEmptyState_CPaneFrameWnd__IEAA_J_K_J_Z(
    void* pThis, unsigned __int64 wParam, __int64 lParam) {
    return pThis ? static_cast<CPaneFrameWnd*>(pThis)->OnCheckEmptyState(wParam, lParam) : 0;
}
// Symbol: ?OnCheckRollState@CPaneFrameWnd@@MEAAXXZ
// mfc140u 0xaeae0 saves the expanded height and removes only the client height.
extern "C" void MS_ABI impl__OnCheckRollState_CPaneFrameWnd__MEAAXXZ(void* pThis) {
    auto* frame = static_cast<CPaneFrameWnd*>(pThis);
    if (!frame || !frame->m_hWnd) return;
    CGlobalUtils utils;
    const auto* docking = FindDockingState(utils.GetDockingManager(frame));
    if (docking && docking->lockUpdate) return;
    bool rolledUp = false;
    UINT expandedHeight = 0;
    {
        std::lock_guard<std::mutex> lock(g_other6Mutex);
        const auto* state = FindStatePtr(frame);
        if (!state) return;
        rolledUp = state->rolledUp;
        expandedHeight = state->heightBeforeRollUp;
    }
    RECT bounds{}, client{};
    if (!::GetWindowRect(frame->m_hWnd, &bounds) || !::GetClientRect(frame->m_hWnd, &client)) return;
    const bool expand = rolledUp && CursorOpensFrame(*frame);
    if (!expand && (rolledUp || !CursorClosesFrame(*frame))) return;
    const LONG height = bounds.bottom - bounds.top;
    const LONG target = expand ? static_cast<LONG>(expandedHeight) : height - (client.bottom - client.top);
    if (target <= 0) return;
    const HWND window = frame->m_hWnd;
    if (::SetWindowPos(window, nullptr, 0, 0, bounds.right - bounds.left, target,
            SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE)) {
        std::lock_guard<std::mutex> lock(g_other6Mutex);
        if (auto* state = FindStatePtr(frame); state && state->frameWindow == window) {
            if (!expand) state->heightBeforeRollUp = height;
            state->rolledUp = !expand;
        }
    }
}
// Symbol: ?OnClose@CPaneFrameWnd@@IEAAXXZ
// Retail (0xb3d30) is three instructions: a tail jump through this object's
// vtable slot 0x458.  An earlier note here said that slot's target was not
// modelled; the mfc140.dll vtable at .rdata VA 0x1802f5ad8 gives 0x458 == entry RVA 0xb1b10 ==
// ?CloseMiniFrame@CPaneFrameWnd@@MEAAXXZ, which is implemented below, so the
// whole retail body is `CloseMiniFrame();`.  Note WM_CLOSE therefore hides a
// mini frame (and its pane) rather than destroying it.
// Deviation: called directly rather than through the vtable, so a
// further-derived override is not reached.
extern "C" void MS_ABI impl__OnClose_CPaneFrameWnd__IEAAXXZ(void* pThis) {
    if (pThis == nullptr) return;
    openmfc::detail::Virtual<139>(impl__CloseMiniFrame_CPaneFrameWnd__MEAAXXZ)(pThis);
}
// The top-level frame may refuse to close the mini-frame. The feature pack
// frames allow it unless an application overrides OnCloseMiniFrame.
// Symbol: ?OnCloseMiniFrame@CPaneFrameWnd@@MEAAHXZ
extern "C" int MS_ABI impl__OnCloseMiniFrame_CPaneFrameWnd__MEAAHXZ(void* pThis) {
    auto* frame = static_cast<CPaneFrameWnd*>(pThis);
    if (!frame) return FALSE;
    auto* owner = OwnerFrameOf(*frame);
    auto* top = owner ? owner->GetTopLevelFrame() : nullptr;
    const auto* slots = top ? FeatureFrameSlots(*top) : nullptr;
    if (!slots || !slots->onCloseMiniFrame || !sdk::HasClientVtable(top)) return TRUE;
    return sdk::CallVirtual<BOOL>(top, slots->onCloseMiniFrame, frame);
}
// A dockable pane shows its own menu for the whole frame. Other panes show the
// list of panes, and only for the caption.
// Symbol: ?OnContextMenu@CPaneFrameWnd@@IEAAXPEAVCWnd@@VCPoint@@@Z
extern "C" void MS_ABI impl__OnContextMenu_CPaneFrameWnd__IEAAXPEAVCWnd__VCPoint___Z(
    void* pThis, CWnd*, CPoint point) {
    auto* frame = static_cast<CPaneFrameWnd*>(pThis);
    auto* window = frame ? HostedPane(*frame) : nullptr;
    if (!window || !window->IsKindOf(RUNTIME_CLASS(CBasePane))) return;
    const POINT screen{point.x, point.y};
    long long packed = 0;
    std::memcpy(&packed, &screen, sizeof(packed));
    const bool client = sdk::HasClientVtable(window);
    if (window->IsKindOf(RUNTIME_CLASS(CDockablePane))) {
        if (client) sdk::CallVirtual<BOOL>(window, sdk::pane::OnShowControlBarMenu, packed);
        else openmfc::detail::Virtual<187>(impl__OnShowControlBarMenu_CPane__UEAAHVCPoint___Z)(static_cast<CPane*>(window), packed);
        return;
    }
    if (openmfc::detail::Virtual<125>(impl__HitTest_CPaneFrameWnd__UEAA_JVCPoint__H_Z)(pThis, point, TRUE) != HTCAPTION) return;
    CWnd* owner = OwnerFrameOf(*frame);
    if (client) sdk::CallVirtual<void>(window, sdk::pane::OnPaneContextMenu, owner, packed);
    else openmfc::detail::Virtual<148>(impl__OnPaneContextMenu_CBasePane__UEAAXPEAVCWnd__VCPoint___Z)(static_cast<CBasePane*>(window), owner, packed);
}
// Symbol: ?OnCreate@CPaneFrameWnd@@IEAAHPEAUtagCREATESTRUCTW@@@Z
extern "C" int MS_ABI impl__OnCreate_CPaneFrameWnd__IEAAHPEAUtagCREATESTRUCTW___Z(
    void* pThis, CREATESTRUCTW* create) {
    return pThis ? static_cast<CPaneFrameWnd*>(pThis)->OnCreate(create) : -1;
}
// Symbol: ?OnDestroy@CPaneFrameWnd@@IEAAXXZ
extern "C" void MS_ABI impl__OnDestroy_CPaneFrameWnd__IEAAXXZ(void* pThis) {
    if (pThis) static_cast<CPaneFrameWnd*>(pThis)->OnDestroy();
}
// Symbol: ?OnDockToRecentPos@CPaneFrameWnd@@UEAAXXZ
extern "C" void MS_ABI impl__OnDockToRecentPos_CPaneFrameWnd__UEAAXXZ(void* pThis) {
    auto* frame = static_cast<CPaneFrameWnd*>(pThis);
    auto* pane = frame ? HostedPane(*frame) : nullptr;
    if (pane && pane->IsKindOf(RUNTIME_CLASS(CPane)))
        static_cast<CPane*>(pane)->DockToRecentPosition();
}
// The visual manager paints the border. Toolbars have a style of their own.
// Symbol: ?OnDrawBorder@CPaneFrameWnd@@MEAAXPEAVCDC@@@Z
extern "C" void MS_ABI impl__OnDrawBorder_CPaneFrameWnd__MEAAXPEAVCDC___Z(void* pThis, void* pDC) {
    auto* frame = static_cast<CPaneFrameWnd*>(pThis);
    auto* dc = static_cast<CDC*>(pDC);
    auto* manager = CMFCVisualManager::GetInstance();
    RECT window{};
    if (!frame || !dc || !manager || !::GetWindowRect(frame->m_hWnd, &window)) return;
    CRect bounds(0, 0, window.right - window.left, window.bottom - window.top);
    CRect border;
    BorderSize(*frame, border);
    auto* pane = HostedPane(*frame);
    auto* toolbar = pane && pane->IsKindOf(RUNTIME_CLASS(CMFCToolBar)) ? static_cast<CMFCToolBar*>(pane) : nullptr;
    if (!sdk::HasClientVtable(manager)) {
        if (toolbar) manager->OnDrawFloatingToolbarBorder(dc, toolbar, bounds, border);
        else manager->OnDrawMiniFrameBorder(dc, frame, bounds, border);
    } else if (toolbar) {
        sdk::CallVirtual<void>(manager, sdk::visualManager::OnDrawFloatingToolbarBorder, dc, toolbar, &bounds, &border);
    } else {
        sdk::CallVirtual<void>(manager, sdk::visualManager::OnDrawMiniFrameBorder, dc, frame, &bounds, &border);
    }
}
// Symbol: ?OnDrawCaptionButtons@CPaneFrameWnd@@MEAAXPEAVCDC@@@Z
// Draw the caption list in native order. The pin glyph follows the pin state.
extern "C" void MS_ABI impl__OnDrawCaptionButtons_CPaneFrameWnd__MEAAXPEAVCDC___Z(
    void* pThis, CDC* dc) {
    if (!pThis || !dc) return;
    std::vector<CMFCCaptionButton*> buttons;
    const BOOL active = ::GetActiveWindow() == HwndOf(pThis);
    BOOL pinned = FALSE;
    {
        std::lock_guard<std::mutex> lock(g_other6Mutex);
        if (const auto* state = FindStatePtr(pThis)) {
            for (const auto& button : state->captionButtons) buttons.push_back(button.get());
            pinned = state->pinned;
        }
    }
    for (auto* button : buttons) button->OnDraw(dc, active, TRUE, pinned, FALSE);
}
// Symbol: ?OnEraseBkgnd@CPaneFrameWnd@@IEAAHPEAVCDC@@@Z
// Retail body is literally `mov $1,%eax; ret` - always TRUE.
extern "C" int MS_ABI impl__OnEraseBkgnd_CPaneFrameWnd__IEAAHPEAVCDC___Z(
    void* pThis, void* /*pDC*/) {
    if (pThis == nullptr) return TRUE;
    return TRUE;
}
// Symbol: ?OnExitSizeMove@CPaneFrameWnd@@IEAAXXZ
// Retail: if a saved focus hwnd (0x140) exists and is a window, SetFocus() it
// and clear the slot.
extern "C" void MS_ABI impl__OnExitSizeMove_CPaneFrameWnd__IEAAXXZ(void* pThis) {
    if (pThis == nullptr) return;
    HWND focusHwnd = nullptr;
    {
        std::lock_guard<std::mutex> lock(g_other6Mutex);
        PaneFrameState& st = GetState(pThis);
        focusHwnd = st.exitSizeMoveHwnd;
    }
    if (focusHwnd == nullptr) return;
    if (::IsWindow(focusHwnd)) {
        ::SetFocus(focusHwnd);
        std::lock_guard<std::mutex> lock(g_other6Mutex);
        GetState(pThis).exitSizeMoveHwnd = nullptr;
    }
}
// Symbol: ?OnFloatStatus@CPaneFrameWnd@@IEAA_J_K_J@Z
// Transcribed from retail:
//   wParam bits 0-1: SetWindowPos with SWP_SHOWWINDOW/SWP_HIDEWINDOW
//   wParam bits 4-5: EnableWindow((wParam>>4)&1)
//   wParam bits 2-3: if style has 0x100: ModifyStyle(0x100,0),
//                    SendMessage(WM_NCACTIVATE, (wParam>>2)&1), ModifyStyle(0,0x100)
//   return (wParam>>6)&1 when style has 0x100, else 0.
extern "C" __int64 MS_ABI impl__OnFloatStatus_CPaneFrameWnd__IEAA_J_K_J_Z(
    void* pThis, unsigned __int64 wParam, __int64 /*lParam*/) {
    if (pThis == nullptr) return 0;
    CWnd* w = AsCwnd(pThis);

    __int64 result = 0;
    if (w->GetStyle() & 0x100) {
        result = static_cast<__int64>((wParam >> 6) & 1ULL);
    }

    if (wParam & 0x3) {
        // bit0 set -> SWP_SHOWWINDOW, cleared -> SWP_HIDEWINDOW
        unsigned int nFlags = (wParam & 1) ? 0x57u : 0x97u;
        w->SetWindowPos(nullptr, 0, 0, 0, 0, nFlags);
    }

    if (wParam & 0x30) {
        w->EnableWindow(static_cast<int>((wParam >> 4) & 1ULL));
    }

    if ((wParam & 0xc) && (w->GetStyle() & 0x100)) {
        impl__ModifyStyle_CWnd__QEAAHKKI_Z(w, 0x100, 0, 0);
        ::SendMessageW(w->GetSafeHwnd(), WM_NCACTIVATE,
                       (wParam >> 2) & 1ULL, 0);
        impl__ModifyStyle_CWnd__QEAAHKKI_Z(w, 0, 0x100, 0);
    }

    return result;
}
// Symbol: ?OnGetMinMaxInfo@CPaneFrameWnd@@IEAAXPEAUtagMINMAXINFO@@@Z
extern "C" void MS_ABI impl__OnGetMinMaxInfo_CPaneFrameWnd__IEAAXPEAUtagMINMAXINFO___Z(
    void* pThis, MINMAXINFO* limits) {
    if (pThis) static_cast<CPaneFrameWnd*>(pThis)->OnGetMinMaxInfo(limits);
}

void CPaneFrameWnd::OnGetMinMaxInfo(MINMAXINFO* limits) {
    if (auto* pane = EmbeddedPane(this); pane && limits) {
        CSize size;
        PaneMinSize(*pane, size);
        MinTrackSize(*this, size, limits);
    }
    Default();
}
// Symbol: ?OnIdleUpdateCmdUI@CPaneFrameWnd@@IEAA_J_K_J@Z
// Retail (0xb37d0), transcribed: recompute whether the frame (or a child) owns
// the focus, store it at 0xec, and when it CHANGED repaint the non-client area
// with ::SendMessage(m_hWnd, WM_NCPAINT, 0, 0) -- the immediate at 0xb383c is
// 0x85, not WM_NCACTIVATE, which is what an earlier version of this body sent.
// Then always fan out WM_IDLEUPDATECMDUI (0x363) to the descendants.
extern "C" __int64 MS_ABI impl__OnIdleUpdateCmdUI_CPaneFrameWnd__IEAA_J_K_J_Z(
    void* pThis, unsigned __int64 /*wParam*/, __int64 /*lParam*/) {
    if (pThis == nullptr) return 0;
    HWND hwnd = HwndOf(pThis);

    CWnd* pFocus = impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(::GetFocus());
    int active = 0;
    if (pFocus != nullptr) {
        HWND focusHwnd = pFocus->GetSafeHwnd();
        if (focusHwnd != nullptr &&
            (::IsChild(hwnd, focusHwnd) || hwnd == focusHwnd)) {
            active = 1;
        }
    }

    int prev = 0;
    {
        std::lock_guard<std::mutex> lock(g_other6Mutex);
        PaneFrameState* st = FindStatePtr(pThis);
        if (st != nullptr) {
            prev = st->idleActive;
            st->idleActive = active;
        } else {
            g_other6State[pThis].idleActive = active;
        }
    }

    if (active != prev && hwnd) {
        ::SendMessageW(hwnd, WM_NCPAINT, 0, 0);
    }
    if (hwnd) {
        CWnd::SendMessageToDescendants(hwnd, WM_IDLEUPDATECMDUI, 1, 0, 1, 1);
    }
    return 0;
}
// Symbol: ?OnKillRollUpTimer@CPaneFrameWnd@@UEAAXXZ
// Retail only kills the roll-up timer when the hosted pane is not a
// CMFCToolBar with the "keep rolled-up" state bit set (vtable 0x398). Because
// KillRollupTimer is a no-op unless the timer is actually running, calling it
// unconditionally is safe and conservative.
extern "C" void MS_ABI impl__OnKillRollUpTimer_CPaneFrameWnd__UEAAXXZ(void* pThis) {
    if (pThis == nullptr) return;
    impl__KillRollupTimer_CPaneFrameWnd__IEAAXXZ(pThis);
}
// A double click docks the pane where it was docked last, except on a button.
// Symbol: ?OnLButtonDblClk@CPaneFrameWnd@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonDblClk_CPaneFrameWnd__IEAAXIVCPoint___Z(
    void* pThis, unsigned int, CPoint point) {
    auto* frame = static_cast<CPaneFrameWnd*>(pThis);
    if (!frame) return;
    const HWND window = frame->m_hWnd;
    POINT screen{point.x, point.y};
    ::ClientToScreen(window, &screen);
    if (!HitCaptionButton(frame, CPoint(screen))) {
        if (sdk::HasClientVtable(frame)) sdk::CallVirtual<void>(frame, sdk::paneFrame::OnDockToRecentPos);
        else openmfc::detail::Virtual<104>(impl__OnDockToRecentPos_CPaneFrameWnd__UEAAXXZ)(frame);
    }
    if (CWnd::FromHandlePermanent(window) == frame) impl__Default_CWnd__IEAA_JXZ(frame);
}
// A click presses the button under tracking, or else starts a drag. It also
// dismisses an open popup menu.
// Symbol: ?OnLButtonDown@CPaneFrameWnd@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonDown_CPaneFrameWnd__IEAAXIVCPoint___Z(
    void* pThis, unsigned int, CPoint) {
    auto* frame = static_cast<CPaneFrameWnd*>(pThis);
    if (!frame) return;
    const HWND window = frame->m_hWnd;
    if (auto* popup = static_cast<CWnd*>(impl__m_pActivePopupMenu_CMFCPopupMenu__1PEAV1_EA))
        ::SendMessageW(popup->m_hWnd, WM_CLOSE, 0, 0);

    bool pressed = false;
    {
        std::lock_guard<std::mutex> lock(g_other6Mutex);
        if (auto* state = FindStatePtr(frame)) {
            if (auto* button = FindCaptionButton(*state, state->hotButtonID)) {
                state->hitButtonID = button->m_nHit;
                button->m_bPushed = TRUE;
                pressed = true;
            }
        }
    }
    if (pressed) {
        ::SetCapture(window);
        ::SendMessageW(window, WM_NCPAINT, 0, 0);
    } else if (sdk::HasClientVtable(frame)) {
        sdk::CallVirtual<void>(frame, sdk::paneFrame::EnterDragMode, static_cast<HWND>(nullptr));
        sdk::CallVirtual<void>(frame, sdk::paneFrame::SaveRecentFloatingState);
    } else {
        frame->BeginPaneDrag();
        openmfc::detail::Virtual<137>(impl__SaveRecentFloatingState_CPaneFrameWnd__MEAAXXZ)(frame);
    }
    if (CWnd::FromHandlePermanent(window) == frame) impl__Default_CWnd__IEAA_JXZ(frame);
}
// Symbol: ?OnLButtonUp@CPaneFrameWnd@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonUp_CPaneFrameWnd__IEAAXIVCPoint___Z(
    void* pThis, unsigned int flags, CPoint point) {
    if (pThis) static_cast<CPaneFrameWnd*>(pThis)->OnLButtonUp(flags, point);
}
CPaneFrameWnd::CPaneFrameWnd() {
    static_assert(offsetof(FrameMembers, m_nCaptionHeight) == 0x114);
    static_assert(offsetof(CPaneFrameWnd, m_sizeMinSize) == 0x160);
    RecalcCaptionHeight();
}

void CPaneFrameWnd::DestroyPaneFrameWindow() {
    {
        std::lock_guard<std::mutex> lock(g_other6Mutex);
        if (auto* state = FindStatePtr(this)) state->destroyWithWindow = false;
    }
    if (m_hWnd) DestroyWindow();
}

CPaneFrameWnd::~CPaneFrameWnd() {
    DestroyPaneFrameWindow();
    DeleteCaptionTooltip(this);
    {
        std::lock_guard<std::mutex> lock(g_other6Mutex);
        const auto it = g_other6State.find(this);
        if (it != g_other6State.end()) {
            g_other6State.erase(it);
        }
    }
    std::lock_guard<std::mutex> lock(g_wave2Mutex);
    g_framePanes.erase(this);
}

const AFX_MSGMAP* AFXAPI CPaneFrameWnd::GetThisMessageMap() {
    return &openmfc::detail::pane16msgmap::classCPaneFrameWnd_msgmap;
}

const AFX_MSGMAP* CPaneFrameWnd::GetMessageMap() const {
    return GetThisMessageMap();
}

BOOL CPaneFrameWnd::CreatePopup(DWORD extendedStyle, const wchar_t* title, DWORD style,
                               const RECT& rect, CWnd* owner, CCreateContext* context) {
    if (m_hWnd || (owner && (!owner->m_hWnd || !owner->IsKindOf(RUNTIME_CLASS(CFrameWnd))))) return FALSE;
    CDockingManager* manager = nullptr;
    {
        std::lock_guard<std::mutex> lock(g_other6Mutex);
        manager = GetState(this).dockManager;
    }
    if (owner && !manager) {
        CGlobalUtils utils;
        manager = utils.GetDockingManager(owner);
        if (!manager) return FALSE;
    }
    if (owner) extendedStyle |= ::GetWindowLongPtrW(owner->m_hWnd, GWL_EXSTYLE) & WS_EX_LAYOUTRTL;

    const CString windowClass = openmfc::detail::mfccore::RegisterWindowClass(L"Afx:PaneFrame");
    const CRect bounds = NormalizeRect(&rect, kPaneFrameDefaultWidth, kPaneFrameDefaultHeight);
    style = (style & ~WS_CHILD) | WS_POPUP | WS_CLIPCHILDREN;
    const BOOL created = CWnd::CreateEx(extendedStyle, windowClass.GetString(), title, style, *static_cast<const RECT*>(bounds), owner, 0, context);
    if (!created) return FALSE;
    {
        std::lock_guard<std::mutex> lock(g_other6Mutex);
        auto& state = GetState(this);
        state.frameWindow = m_hWnd;
        state.ownerHwnd = owner ? owner->m_hWnd : nullptr;
        state.dockManager = manager;
        state.recentFloatingRect = *static_cast<const RECT*>(bounds);
    }
    POINT anchor{-1, -1};
    ::GetCursorPos(&anchor);
    openmfc::detail::BeginDockDrag(*FrameDrag(*this), *this, manager, anchor);
    {
        std::lock_guard<std::mutex> lock(g_wave2Mutex);
        auto& state = g_framePanes[this];
        state.parent = owner;
        state.recentRect = bounds;
    }
    if (manager) openmfc::detail::Virtual<9>(impl__AddMiniFrame_CDockingManager__UEAAHPEAVCPaneFrameWnd___Z)(manager, this);
    return TRUE;
}

void CPaneFrameWnd::SetDockingManager(CDockingManager* manager) {
    std::lock_guard<std::mutex> lock(g_other6Mutex);
    GetState(this).dockManager = manager;
}

void CPaneFrameWnd::AutoDestroyWithWindow() {
    std::lock_guard<std::mutex> lock(g_other6Mutex);
    GetState(this).destroyWithWindow = true;
}

void CPaneFrameWnd::PostNcDestroy() {
    bool destroy = false;
    {
        std::lock_guard<std::mutex> lock(g_other6Mutex);
        const auto it = g_other6State.find(this);
        if (it != g_other6State.end()) {
            destroy = it->second.destroyWithWindow;
            g_other6State.erase(it);
        }
    }
    {
        std::lock_guard<std::mutex> lock(g_wave2Mutex);
        g_framePanes.erase(this);
    }
    CWnd::PostNcDestroy();
    if (destroy) delete this;
}

void CPaneFrameWnd::OnClose() {
    if (sdk::HasClientVtable(this)) sdk::CallVirtual<void>(this, sdk::paneFrame::CloseMiniFrame);
    else openmfc::detail::Virtual<139>(impl__CloseMiniFrame_CPaneFrameWnd__MEAAXXZ)(this);
}

int CPaneFrameWnd::OnCreate(CREATESTRUCTW*) {
    if (Default() == -1) return -1;
    CreateCaptionTooltip(*this);
    return 0;
}

void CPaneFrameWnd::OnDestroy() {
    DeleteCaptionTooltip(this);
    openmfc::detail::ClearPaneFrameDockPreview(*this);
    CDockingManager* manager = nullptr;
    bool dragging = false;
    HWND pane = nullptr;
    {
        std::lock_guard<std::mutex> lock(g_other6Mutex);
        if (auto* state = FindStatePtr(this)) {
            state->frameWindow = nullptr;
            manager = state->dockManager;
            state->dockManager = nullptr;
            dragging = state->dragging;
            state->dragging = false;
            pane = state->paneHwnd;
            if (state->rollupTimerID) ::KillTimer(m_hWnd, state->rollupTimerID);
        }
    }
    if (dragging && ::GetCapture() == m_hWnd) ::ReleaseCapture();
    impl__KillDockingTimer_CPaneFrameWnd__QEAAXXZ(this);
    if (manager && FindDockingState(manager))
        openmfc::detail::Virtual<10>(impl__RemoveMiniFrame_CDockingManager__UEAAHPEAVCPaneFrameWnd___Z)(manager, this);
    if (auto* window = static_cast<CWnd*>(FromHandlePermanent(pane)); window && window->IsKindOf(RUNTIME_CLASS(CBasePane)))
        impl__AddRemovePaneFromGlobalList_CPaneFrameWnd__SAHPEAVCBasePane__H_Z(window, FALSE);
    CWnd::OnDestroy();
}

LRESULT CPaneFrameWnd::OnCheckEmptyState(WPARAM, LPARAM) {
    if (HostedPane(*this)) return 0;
    if (IsKindOf(CMultiPaneFrameWnd::GetThisClass()) &&
        impl__GetTotalRefCount_CPaneContainerManager__QEBAHXZ(
            static_cast<CMultiPaneFrameWnd*>(this)->GetContainerManager())) {
        ::ShowWindow(m_hWnd, SW_HIDE);
        return 0;
    }
    bool hide = false;
    {
        std::lock_guard<std::mutex> lock(g_other6Mutex);
        if (const auto* state = FindStatePtr(this)) hide = state->noDelayedDestroy;
    }
    if (hide) ::ShowWindow(m_hWnd, SW_HIDE);
    else DestroyWindow();
    return 0;
}

LRESULT CPaneFrameWnd::OnCaptionDoubleClick(WPARAM hit, LPARAM) {
    if (hit != HTCAPTION) return Default();
    openmfc::detail::Virtual<104>(impl__OnDockToRecentPos_CPaneFrameWnd__UEAAXXZ)(this);
    return 0;
}
BOOL CPaneFrameWnd::Create(CWnd* pParentWnd, DWORD dwStyle, UINT) {
    CRect rect(0, 0, 320, 220);
    if (pParentWnd && pParentWnd->GetSafeHwnd()) {
        RECT parentRect{};
        pParentWnd->GetClientRect(&parentRect);
        rect = CRect(parentRect);
        if (rect.Width() <= 0 || rect.Height() <= 0) {
            rect = CRect(0, 0, 320, 220);
        }
    }
    RECT createRect{rect.left, rect.top, rect.right, rect.bottom};
    return Create(nullptr, dwStyle, createRect, pParentWnd, nullptr);
}
void CPaneFrameWnd::AddPane(CBasePane* pBar) {
    impl__AddPane_CPaneFrameWnd__UEAAXPEAVCBasePane___Z(this, pBar);
}
void CPaneFrameWnd::RemovePane(CBasePane* pBar, BOOL bDestroy) {
    impl__RemovePane_CPaneFrameWnd__UEAAXPEAVCBasePane__HH_Z(this, pBar, bDestroy, FALSE);
}
// Symbol: ?m_mapFloatingBars@CPaneFrameWnd@@1V?$CMap@IIPEAUHWND__@@PEAU1@@@A
// Static data member. Retail places a constructed CMap<UINT,UINT,HWND__*,HWND__*>
// at data RVA 0x3aad90 (mfc140.dll) / 0x3b1d90 (mfc140u.dll): the qword at +0
// is a vtable pointer, and GetPaneList / FrameFromPoint read the element count
// at +0x18. That matches MFC's CMap layout -- CObject vptr, m_pHashTable,
// m_nHashTableSize, m_nCount, m_pFreeList, m_pBlocks, m_nBlockSize (0x38 bytes).
// OpenMFC does not
// construct a CMap here, so this stays zeroed storage; it is sized to 0x38 so
// that a client writing through the export cannot run off the end (the previous
// 8-byte definition could).  The live registry is the private table above.
extern "C" alignas(8) unsigned char impl__m_mapFloatingBars_CPaneFrameWnd__1V__CMap_IIPEAUHWND____PEAU1___A[0x38] = {};

// Symbol: ?AddButton@CPaneFrameWnd@@MEAAXI@Z
// mfc140u 0xb0f50 adds each new hit code at the head of the caption list.
extern "C" void MS_ABI impl__AddButton_CPaneFrameWnd__MEAAXI_Z(void* pThis, UINT id) {
    if (!pThis) return;
    std::lock_guard<std::mutex> lock(g_other6Mutex);
    auto& state = GetState(pThis);
    if (FindCaptionButton(state, id)) return;
    state.captionButtonsConfigured = true;
    auto button = std::make_unique<CMFCCaptionButton>(id);
    button->SetMiniFrameButton();
    state.captionButtons.insert(state.captionButtons.begin(), std::move(button));
}

// Symbol: ?AddRemovePaneFromGlobalList@CPaneFrameWnd@@SAHPEAVCBasePane@@H@Z
extern "C" int MS_ABI impl__AddRemovePaneFromGlobalList_CPaneFrameWnd__SAHPEAVCBasePane__H_Z(
    void* pPane, int bAdd) {
    if (pPane == nullptr) return FALSE;
    auto* window = static_cast<CWnd*>(pPane);
    const int id = window->m_hWnd ? ::GetDlgCtrlID(window->m_hWnd) : -1;
    if (id != -1) {
        std::lock_guard<std::mutex> lock(FloatingPaneMutex());
        if (bAdd) FloatingPaneMap()[id] = window->m_hWnd;
        else if (const auto found = FloatingPaneMap().find(id);
                 found != FloatingPaneMap().end() && found->second == window->m_hWnd)
            FloatingPaneMap().erase(found);
        return TRUE;
    }
    if (!window->IsKindOf(RUNTIME_CLASS(CBaseTabbedPane))) return FALSE;
    auto* tabs = static_cast<CBaseTabbedPane*>(window)->GetTabs();
    if (tabs) {
        for (int i = 0; i < tabs->GetTabsCount(); ++i) {
            auto* page = tabs->GetTabWnd(i);
            if (page && page->IsKindOf(RUNTIME_CLASS(CBasePane)))
                impl__AddRemovePaneFromGlobalList_CPaneFrameWnd__SAHPEAVCBasePane__H_Z(page, bAdd);
        }
    }
    return TRUE;
}

// Symbol: ?ArrangeCaptionButtons@CPaneFrameWnd@@IEAAXXZ
// mfc140u 0xb13d0 lays out the list from tail to head with four pixels between buttons.
extern "C" void MS_ABI impl__ArrangeCaptionButtons_CPaneFrameWnd__IEAAXXZ(void* pThis) {
    if (!pThis) return;
    bool haveButtons = false;
    {
        std::lock_guard<std::mutex> lock(g_other6Mutex);
        const auto* state = FindStatePtr(pThis);
        haveButtons = state && !state->captionButtons.empty();
    }
    if (!haveButtons) {
        impl__SetCaptionButtonsToolTips_CPaneFrameWnd__IEAAXXZ(pThis);
        return;
    }
    CRect caption;
    CaptionBounds(*static_cast<CPaneFrameWnd*>(pThis), caption);
    const CSize size = CMFCCaptionButton::GetSize();
    {
        std::lock_guard<std::mutex> lock(g_other6Mutex);
        if (auto* state = FindStatePtr(pThis)) {
            const LONG y = caption.top + (caption.Height() - size.cy) / 2;
            LONG left = caption.left;
            LONG right = caption.right;
            for (auto it = state->captionButtons.rbegin(); it != state->captionButtons.rend(); ++it) {
                auto& button = **it;
                if (button.m_bHidden) continue;
                if (button.m_bLeftAlign) {
                    button.Move(CPoint(left, y));
                    left += size.cx + 4;
                } else {
                    right = (std::max<LONG>)(caption.left, right - size.cx);
                    button.Move(CPoint(right, y));
                    right -= 4;
                }
            }
        }
    }
    impl__UpdateTooltips_CPaneFrameWnd__IEAAXXZ(pThis);
}

// Symbol: ?CanBeDockedToPane@CPaneFrameWnd@@UEBAHPEBVCDockablePane@@@Z
// Retail mfc140.dll entry RVA 0xb3770 resolves the pane HWND at +0x148, keeps it
// only when it is a CPane, then tail-dispatches the passed CDockablePane's
// vtable +0x318 CanAcceptPane. The base CDockablePane body is RVA 0x12d90
// (mfc140.dll): accept only a non-null CDockablePane when the target is docked
// or in a floating multi-pane frame. Those checks have existing typed thunks.
// Deviation: the known CMFCOutlookBar override is dispatched through its thunk,
// which remains a stub; for the base body, IsDocked uses the CBasePane thunk and
// therefore does not reach further-derived overrides.
extern "C" int MS_ABI impl__CanBeDockedToPane_CPaneFrameWnd__UEBAHPEBVCDockablePane___Z(
    const void* pThis, const void* pDockablePane) {
    if (pThis == nullptr || pDockablePane == nullptr) return FALSE;
    HWND paneHwnd = nullptr;
    {
        std::lock_guard<std::mutex> lock(g_other6Mutex);
        const PaneFrameState* state = FindStatePtr(pThis);
        if (state != nullptr) paneHwnd = state->paneHwnd;
    }
    CWnd* pWnd = impl__FromHandlePermanent_CWnd__SAPEAV1_PEAUHWND_____Z(paneHwnd);
    CPane* pPane = nullptr;
    CRuntimeClass* pPaneClass = impl__GetThisClass_CPane__SAPEAUCRuntimeClass__XZ();
    if (pWnd != nullptr && pPaneClass != nullptr &&
        impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(pWnd, pPaneClass)) {
        pPane = static_cast<CPane*>(pWnd);
    }
    CRuntimeClass* pOutlookClass = impl__GetThisClass_CMFCOutlookBar__SAPEAUCRuntimeClass__XZ();
    if (pOutlookClass != nullptr &&
        impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(
            static_cast<const CObject*>(static_cast<const CWnd*>(pDockablePane)), pOutlookClass)) {
        return openmfc::detail::Virtual<99>(impl__CanAcceptPane_CMFCOutlookBar__UEBAHPEBVCBasePane___Z)(pDockablePane, pPane);
    }
    CRuntimeClass* pDockableClass = impl__GetThisClass_CDockablePane__SAPEAUCRuntimeClass__XZ();
    if (pPane == nullptr || pDockableClass == nullptr ||
        !impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(pPane, pDockableClass)) {
        return FALSE;
    }
    const CDockablePane* pTarget = static_cast<const CDockablePane*>(pDockablePane);
    if (openmfc::detail::Virtual<92>(impl__IsDocked_CBasePane__UEBAHXZ)(static_cast<const CBasePane*>(pTarget))) return TRUE;
    return openmfc::detail::Virtual<108>(impl__IsInFloatingMultiPaneFrameWnd_CDockablePane__UEBAHXZ)(pTarget) ? TRUE : FALSE;
}

// Symbol: ?CloseMiniFrame@CPaneFrameWnd@@MEAAXXZ
// Retail entry RVA 0xb1550 (mfc140u): call vtable slot +0x450 and return if it
// is false; otherwise hide this window, read m_hwndPane at +0x148, resolve it
// with CWnd::FromHandlePermanent, and hide that window if it is mapped.
// Deviation: OpenMFC calls the OnCloseMiniFrame thunk and GetPane thunk
// directly, rather than the retail virtual dispatch and permanent lookup. The
// latter uses this file's pane side table, not a retail-layout field. A null
// pThis guard is also added; retail dereferences this unconditionally.
extern "C" void MS_ABI impl__CloseMiniFrame_CPaneFrameWnd__MEAAXXZ(void* pThis) {
    if (pThis == nullptr) return;
    const BOOL allowed = sdk::HasClientVtable(pThis) ? sdk::CallVirtual<BOOL>(pThis, sdk::paneFrame::OnCloseMiniFrame)
                                                     : openmfc::detail::Virtual<138>(impl__OnCloseMiniFrame_CPaneFrameWnd__MEAAHXZ)(pThis);
    if (!allowed) return;
    auto* frame = static_cast<CPaneFrameWnd*>(pThis);
    auto* pane = HostedPane(*frame);
    CDockingManager* manager = nullptr;
    {
        std::lock_guard<std::mutex> lock(g_other6Mutex);
        if (const auto* state = FindStatePtr(pThis)) manager = state->dockManager;
    }
    if (manager && pane && pane->IsKindOf(RUNTIME_CLASS(CBasePane)))
        manager->HidePane(static_cast<CBasePane*>(pane));
    if (pane && pane->m_hWnd) ::ShowWindow(pane->m_hWnd, SW_HIDE);
    if (frame->m_hWnd) ::ShowWindow(frame->m_hWnd, SW_HIDE);
}

extern "C" void MS_ABI impl__ConvertToTabbedDocument_CDockablePane__UEAAXH_Z(CDockablePane*, int);

// Symbol: ?ConvertToTabbedDocument@CPaneFrameWnd@@UEAAXXZ
extern "C" void MS_ABI impl__ConvertToTabbedDocument_CPaneFrameWnd__UEAAXXZ(void* pThis) {
    auto* frame = static_cast<CPaneFrameWnd*>(pThis);
    auto* pane = frame ? FirstVisiblePane(*frame) : nullptr;
    if (!pane || !pane->IsKindOf(RUNTIME_CLASS(CDockablePane))) return;
    const HWND window = frame->m_hWnd;
    openmfc::detail::Virtual<186>(impl__ConvertToTabbedDocument_CDockablePane__UEAAXH_Z)(static_cast<CDockablePane*>(pane), FALSE);
    if (CWnd::FromHandlePermanent(window) == frame)
        ::PostMessageW(window, impl__AFX_WM_CHECKEMPTYMINIFRAME__3IA, 0, 0);
}

// Symbol: ?CreateEx@CPaneFrameWnd@@UEAAHKPEB_WKAEBUtagRECT@@PEAVCWnd@@PEAUCCreateContext@@@Z
extern "C" int MS_ABI impl__CreateEx_CPaneFrameWnd__UEAAHKPEB_WKAEBUtagRECT__PEAVCWnd__PEAUCCreateContext___Z(
    void* pThis, unsigned long extendedStyle, const wchar_t* title, unsigned long style,
    const RECT& rect, CWnd* owner, CCreateContext* context) {
    return pThis && static_cast<CPaneFrameWnd*>(pThis)->CreatePopup(extendedStyle, title, style, rect, owner, context);
}

namespace {
CDockablePane* DropFramePane(CPaneFrameWnd* frame, BOOL& docked, int method = 1) {
    docked = FALSE;
    auto* pane = frame ? HostedPane(*frame) : nullptr;
    if (!pane || !pane->IsKindOf(RUNTIME_CLASS(CDockablePane)) || ::GetKeyState(VK_CONTROL) < 0)
        return nullptr;
    POINT point{};
    if (!::GetCursorPos(&point)) return nullptr;
    openmfc::detail::ClearPaneFrameDockPreview(*frame);
    if (frame->IsKindOf(CMultiPaneFrameWnd::GetThisClass())) {
        auto* multi = static_cast<CMultiPaneFrameWnd*>(frame);
        if (openmfc::detail::ContainerPanes(multi->GetContainerManager()).size() > 1)
            return openmfc::detail::DockMultiPaneFrameAtPoint(*multi, CPoint(point), docked, method);
    }
    return DockPaneAtPoint(*static_cast<CDockablePane*>(pane), point, docked, method);
}
}

// Symbol: ?DockPane@CPaneFrameWnd@@UEAAPEAVCDockablePane@@AEAH@Z
extern "C" void* MS_ABI impl__DockPane_CPaneFrameWnd__UEAAPEAVCDockablePane__AEAH_Z(void* frame, int* docked) {
    return docked ? DropFramePane(static_cast<CPaneFrameWnd*>(frame), *docked) : nullptr;
}

// Symbol: ?DockPaneStandard@CPaneFrameWnd@@MEAAPEAVCDockablePane@@AEAH@Z
extern "C" void* MS_ABI impl__DockPaneStandard_CPaneFrameWnd__MEAAPEAVCDockablePane__AEAH_Z(void* frame, int* docked) {
    if (!docked) return nullptr;
    *docked = FALSE;
    return openmfc::detail::Virtual<105>(impl__OnBeforeDock_CPaneFrameWnd__UEAAHXZ)(frame)
        ? DropFramePane(static_cast<CPaneFrameWnd*>(frame), *docked, 5 /* DM_STANDARD */) : nullptr;
}

bool openmfc::detail::EndPaneFrameDockDrag(CPaneFrameWnd& frame) {
    bool dragging = false;
    {
        std::lock_guard<std::mutex> lock(g_other6Mutex);
        if (auto* state = FindStatePtr(&frame)) {
            dragging = std::exchange(state->dragging, false);
            state->systemMoveStarted = state->movedBySystem = false;
        }
    }
    ClearPaneFrameDockPreview(frame);
    if (dragging && ::GetCapture() == frame.m_hWnd) ::ReleaseCapture();
    return dragging;
}

void openmfc::detail::ClearPaneFrameDockPreview(CPaneFrameWnd& frame) {
    if (auto* drag = FrameDrag(frame)) impl__EndDrawDragFrame_CMFCDragFrameImpl__QEAAXH_Z(drag, TRUE);
}

namespace {
bool UsesStandardDocking(CPaneFrameWnd& frame) {
    auto* window = FirstVisiblePane(frame);
    return window && window->IsKindOf(RUNTIME_CLASS(CBasePane)) &&
        (openmfc::detail::Virtual<112>(impl__GetDockingMode_CBasePane__UEBA_AW4AFX_DOCK_TYPE__XZ)(static_cast<CBasePane*>(window)) & 2 /* DT_STANDARD */);
}

bool FinishPaneFrameMove(CPaneFrameWnd& frame) {
    BOOL docked = FALSE;
    if (UsesStandardDocking(frame)) {
        const HWND popup = frame.m_hWnd;
        const auto* first = FirstVisiblePane(frame);
        if (frame.IsKindOf(CMultiPaneFrameWnd::GetThisClass()))
            openmfc::detail::Virtual<141>(impl__DockPaneStandard_CMultiPaneFrameWnd__MEAAPEAVCDockablePane__AEAH_Z)(&frame, &docked);
        else
            openmfc::detail::Virtual<141>(impl__DockPaneStandard_CPaneFrameWnd__MEAAPEAVCDockablePane__AEAH_Z)(&frame, &docked);
        return docked || CWnd::FromHandlePermanent(popup) != &frame || FirstVisiblePane(frame) != first;
    } else {
        DropFramePane(&frame, docked);
        return docked != FALSE;
    }
}
}

// Symbol: ?EnterDragMode@CPaneFrameWnd@@MEAAXPEAUHWND__@@@Z
extern "C" void MS_ABI impl__EnterDragMode_CPaneFrameWnd__MEAAXPEAUHWND_____Z(void* frame, HWND) {
    if (frame) static_cast<CPaneFrameWnd*>(frame)->BeginPaneDrag();
}

void CPaneFrameWnd::BeginPaneDrag() {
    RECT bounds{};
    POINT point{};
    if (!::GetWindowRect(m_hWnd, &bounds) || !::GetCursorPos(&point)) return;
    const bool outlineOnly = UsesStandardDocking(*this);
    CGlobalUtils utils;
    auto* manager = utils.GetDockingManager(this);
    {
        std::lock_guard<std::mutex> lock(g_other6Mutex);
        auto& state = GetState(this);
        if (state.dragging) return;
        state.dragging = true;
        state.dragOutlineOnly = outlineOnly;
        state.dragStartBounds = bounds;
        state.dragStartPoint = point;
    }
    openmfc::detail::BeginDockDrag(*FrameDrag(*this), *this, manager, point);
    const HWND window = m_hWnd;
    ::SetCapture(window);
    if (CWnd::FromHandlePermanent(window) != this) return;
    if (::GetCapture() != window) {
        openmfc::detail::EndPaneFrameDockDrag(*this);
        return;
    }
    NotifyCapture(*this, TRUE);
    ::SetCursor(::LoadCursorW(nullptr, IDC_SIZEALL));
}

void CPaneFrameWnd::OnMouseMove(UINT, CPoint clientPoint) {
    const HWND frame = m_hWnd;
    if (::GetCapture() != frame) {
        Default();
        return;
    }
    RECT original{};
    POINT start{};
    bool outlineOnly = false;
    bool dragging = false;
    {
        std::lock_guard<std::mutex> lock(g_other6Mutex);
        const auto* state = FindStatePtr(this);
        if (!state) return;
        dragging = state->dragging;
        original = state->dragStartBounds;
        start = state->dragStartPoint;
        outlineOnly = state->dragOutlineOnly;
    }
    if (!dragging) {
        POINT screen{clientPoint.x, clientPoint.y};
        ::ClientToScreen(frame, &screen);
        openmfc::detail::Virtual<143>(impl__OnTrackCaptionButtons_CPaneFrameWnd__MEAAXVCPoint___Z)(this, CPoint(screen));
        return;
    }
    POINT point{};
    if (!::GetCursorPos(&point)) return;
    if (!outlineOnly)
        ::SetWindowPos(frame, nullptr, original.left + point.x - start.x, original.top + point.y - start.y,
            0, 0, SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
    if (auto* drag = FrameDrag(*this)) openmfc::detail::UpdateDockDragPreview(*drag, outlineOnly, false);
}

void CPaneFrameWnd::OnLButtonUp(UINT, CPoint clientPoint) {
    bool dragging = false;
    bool outlineOnly = false;
    UINT pressed = 0;
    RECT startingBounds{};
    {
        std::lock_guard<std::mutex> lock(g_other6Mutex);
        if (auto* state = FindStatePtr(this)) {
            dragging = std::exchange(state->dragging, false);
            pressed = state->hitButtonID;
            startingBounds = state->dragStartBounds;
            outlineOnly = state->dragOutlineOnly;
        }
    }
    if (!dragging) {
        if (pressed) {
            const HWND window = m_hWnd;
            POINT point{clientPoint.x, clientPoint.y};
            ::ClientToScreen(window, &point);
            const auto* button = HitCaptionButton(this, CPoint(point));
            const bool activate = button && button->m_bEnabled && button->m_nHit == pressed;
            openmfc::detail::Virtual<144>(impl__StopCaptionButtonsTracking_CPaneFrameWnd__MEAAXXZ)(this);
            if (!activate || CWnd::FromHandlePermanent(window) != this) return;
            if (pressed == HTOBJECT || pressed == HTCLOSE) {
                ::SendMessageW(window, WM_CLOSE, 0, 0);
            } else if (pressed == 9) {
                {
                    std::lock_guard<std::mutex> lock(g_other6Mutex);
                    auto& state = GetState(this);
                    state.pinned = !state.pinned;
                }
                ::SendMessageW(window, WM_NCPAINT, 0, 0);
            } else {
                PressButton(*this, pressed);
            }
            return;
        }
        Default();
        return;
    }
    const HWND popup = m_hWnd;
    RECT outline{};
    auto* drag = FrameDrag(*this);
    const bool hasOutline = outlineOnly && drag && openmfc::detail::DockDragBounds(*drag, outline);
    openmfc::detail::ClearPaneFrameDockPreview(*this);
    if (::GetCapture() == popup) ::ReleaseCapture();
    if (CWnd::FromHandlePermanent(popup) != this) return;
    if (outlineOnly) {
        if (hasOutline && !FinishPaneFrameMove(*this) && CWnd::FromHandlePermanent(popup) == this)
            ::SetWindowPos(popup, nullptr, outline.left, outline.top, 0, 0, SWP_NOSIZE | SWP_NOACTIVATE | SWP_NOZORDER);
        return;
    }
    RECT current{};
    if (::GetWindowRect(m_hWnd, &current) && !::EqualRect(&current, &startingBounds))
        FinishPaneFrameMove(*this);
}

LRESULT CPaneFrameWnd::OnCaptionButtonDown(WPARAM hit, LPARAM position) {
    PopCaptionTooltip(this);
    if (auto* button = HitCaptionButton(this, CaptionMessagePoint(position))) {
        if (button->m_nHit == hit) {
            if (!button->m_bEnabled) return 0;
            const UINT id = button->m_nHit;
            {
                std::lock_guard<std::mutex> lock(g_other6Mutex);
                auto& state = GetState(this);
                state.hitButtonID = id;
                button->m_bPushed = TRUE;
            }
            ::SetCapture(m_hWnd);
            TrackCaptionButton(this, id);
            ::SendMessageW(m_hWnd, WM_NCPAINT, 0, 0);
            return 0;
        }
    }
    if (hit != HTCAPTION || !HostedPane(*this)) return Default();
    ::SetActiveWindow(m_hWnd);
    BeginPaneDrag();
    return 0;
}

LRESULT CPaneFrameWnd::OnCaptionHitTest(WPARAM, LPARAM position) {
    const CPoint screen = CaptionMessagePoint(position);
    if (const auto* button = HitCaptionButton(this, screen)) return button->m_nHit;
    const LRESULT result = Default();
    if (result == HTCLIENT || result == HTNOWHERE) {
        CRect caption;
        CaptionBounds(*this, caption);
        RECT bounds{};
        if (!caption.IsRectEmpty() && ::GetWindowRect(m_hWnd, &bounds)) {
            caption.OffsetRect(bounds.left, bounds.top);
            if (caption.PtInRect(screen)) return HTCAPTION;
        }
    }
    if (result == HTCAPTION || result == HTCLOSE) {
        POINT point = screen;
        ::MapWindowPoints(HWND_DESKTOP, m_hWnd, &point, 1);
        RECT client{};
        if (::GetClientRect(m_hWnd, &client) && ::PtInRect(&client, point)) return HTCLIENT;
    }
    if (result == HTCLOSE) {
        std::lock_guard<std::mutex> lock(g_other6Mutex);
        if (const auto* state = FindStatePtr(this); state && state->captionButtonsConfigured) return HTCAPTION;
    }
    return result;
}

LRESULT CPaneFrameWnd::OnCaptionMouseMove(WPARAM, LPARAM position) {
    const CPoint screen = CaptionMessagePoint(position);
    const auto* button = HitCaptionButton(this, screen);
    TrackCaptionButton(this, button && button->m_bEnabled ? button->m_nHit : 0);
    POINT client = screen;
    ::MapWindowPoints(HWND_DESKTOP, m_hWnd, &client, 1);
    MSG motion{m_hWnd, WM_MOUSEMOVE, 0, MAKELPARAM(client.x, client.y),
               static_cast<DWORD>(::GetMessageTime()), screen};
    RelayCaptionTooltip(this, motion);
    TRACKMOUSEEVENT tracking{sizeof(tracking), TME_NONCLIENT | TME_LEAVE, m_hWnd, 0};
    ::TrackMouseEvent(&tracking);
    return button ? 0 : Default();
}

LRESULT CPaneFrameWnd::OnCaptionMouseLeave(WPARAM, LPARAM) {
    TrackCaptionButton(this, 0);
    PopCaptionTooltip(this);
    return Default();
}

LRESULT CPaneFrameWnd::OnCaptionPaint(WPARAM, LPARAM paint) {
    bool partial = false;
    {
        std::lock_guard<std::mutex> lock(g_other6Mutex);
        if (const auto* state = FindStatePtr(this)) partial = !::IsRectEmpty(&state->redrawRect);
    }
    const LRESULT result = partial ? 0 : Default();
    if (paint != -1) impl__OnNcPaint_CPaneFrameWnd__IEAAXXZ(this);
    return result;
}

LRESULT CPaneFrameWnd::OnPaneDragKey(WPARAM key, LPARAM) {
    if (key == VK_ESCAPE && ::GetCapture() == m_hWnd) return OnCancelPaneDrag(0, 0);
    if (key == VK_CONTROL && ::GetCapture() == m_hWnd) {
        bool outlineOnly = false;
        {
            std::lock_guard<std::mutex> lock(g_other6Mutex);
            if (const auto* state = FindStatePtr(this)) outlineOnly = state->dragOutlineOnly;
        }
        if (auto* drag = FrameDrag(*this)) openmfc::detail::UpdateDockDragPreview(*drag, outlineOnly, true);
    }
    return Default();
}

LRESULT CPaneFrameWnd::OnEnterSizeMove(WPARAM, LPARAM) {
    RECT bounds{};
    ::GetWindowRect(m_hWnd, &bounds);
    POINT anchor{-1, -1};
    ::GetCursorPos(&anchor);
    CGlobalUtils utils;
    auto* manager = utils.GetDockingManager(this);
    {
        std::lock_guard<std::mutex> lock(g_other6Mutex);
        auto& state = GetState(this);
        state.systemMoveStarted = true;
        state.movedBySystem = false;
        state.dragStartBounds = bounds;
    }
    openmfc::detail::BeginDockDrag(*FrameDrag(*this), *this, manager, anchor);
    return Default();
}

void CPaneFrameWnd::OnMoving(UINT, RECT*) {
    {
        std::lock_guard<std::mutex> lock(g_other6Mutex);
        auto* state = FindStatePtr(this);
        if (!state || !state->systemMoveStarted) return;
        state->movedBySystem = true;
    }
    if (auto* drag = FrameDrag(*this)) openmfc::detail::UpdateDockDragPreview(*drag, false, true);
}

LRESULT CPaneFrameWnd::OnExitSizeMove(WPARAM, LPARAM) {
    const LRESULT result = Default();
    RECT original{};
    bool moved = false;
    {
        std::lock_guard<std::mutex> lock(g_other6Mutex);
        if (auto* state = FindStatePtr(this)) {
            original = state->dragStartBounds;
            state->systemMoveStarted = false;
            moved = std::exchange(state->movedBySystem, false);
        }
    }
    openmfc::detail::ClearPaneFrameDockPreview(*this);
    RECT bounds{};
    // Windows restores the starting rectangle when Escape cancels a move.
    if (moved && ::GetWindowRect(m_hWnd, &bounds) && !::EqualRect(&bounds, &original))
        FinishPaneFrameMove(*this);
    return result;
}

LRESULT CPaneFrameWnd::OnCaptureChanged(WPARAM, LPARAM) {
    bool lostDrag = false;
    bool paneCapture = false;
    {
        std::lock_guard<std::mutex> lock(g_other6Mutex);
        if (auto* state = FindStatePtr(this)) {
            lostDrag = std::exchange(state->dragging, false);
            paneCapture = state->paneCaptureActive;
        }
    }
    if (lostDrag) openmfc::detail::ClearPaneFrameDockPreview(*this);
    openmfc::detail::Virtual<144>(impl__StopCaptionButtonsTracking_CPaneFrameWnd__MEAAXXZ)(this);
    const LRESULT result = Default();
    if (paneCapture) NotifyCapture(*this, FALSE);
    return result;
}

LRESULT CPaneFrameWnd::OnCancelPaneDrag(WPARAM, LPARAM) {
    const HWND window = m_hWnd;
    openmfc::detail::Virtual<144>(impl__StopCaptionButtonsTracking_CPaneFrameWnd__MEAAXXZ)(this);
    bool dragging = false;
    RECT bounds{};
    {
        std::lock_guard<std::mutex> lock(g_other6Mutex);
        if (auto* state = FindStatePtr(this)) {
            dragging = std::exchange(state->dragging, false);
            bounds = state->dragStartBounds;
            state->systemMoveStarted = state->movedBySystem = false;
        }
    }
    openmfc::detail::ClearPaneFrameDockPreview(*this);
    if (dragging) {
        if (::GetCapture() == window) ::ReleaseCapture();
        if (CWnd::FromHandlePermanent(window) != this) return 0;
        ::SetWindowPos(window, nullptr, bounds.left, bounds.top, 0, 0,
            SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
    }
    return Default();
}

// Symbol: ?FindButton@CPaneFrameWnd@@IEBAPEAVCMFCCaptionButton@@I@Z
extern "C" CMFCCaptionButton* MS_ABI impl__FindButton_CPaneFrameWnd__IEBAPEAVCMFCCaptionButton__I_Z(
    const void* pThis, UINT id) {
    std::lock_guard<std::mutex> lock(g_other6Mutex);
    const auto* state = FindStatePtr(pThis);
    return state ? FindCaptionButton(*state, id) : nullptr;
}

// Symbol: ?FindButton@CPaneFrameWnd@@IEBAPEAVCMFCCaptionButton@@VCPoint@@@Z
extern "C" CMFCCaptionButton* MS_ABI impl__FindButton_CPaneFrameWnd__IEBAPEAVCMFCCaptionButton__VCPoint___Z(
    const void* pThis, CPoint point) {
    return HitCaptionButton(pThis, point);
}

// Symbol: ?FindFloatingPaneByID@CPaneFrameWnd@@SAPEAVCBasePane@@I@Z
// Retail (0xb28e0):
//     HWND h;
//     if (!m_mapFloatingBars.Lookup(nID, h)) return NULL;
//     CWnd* p = CWnd::FromHandlePermanent(h);
//     return (p && p->IsKindOf(RUNTIME_CLASS(CBasePane))) ? (CBasePane*)p : NULL;
// Transcribed against the private registry described above.
extern "C" void* MS_ABI impl__FindFloatingPaneByID_CPaneFrameWnd__SAPEAVCBasePane__I_Z(
    unsigned int nID) {
    HWND hwnd = nullptr;
    {
        std::lock_guard<std::mutex> lock(FloatingPaneMutex());
        std::unordered_map<int, HWND>& map = FloatingPaneMap();
        std::unordered_map<int, HWND>::const_iterator it = map.find(static_cast<int>(nID));
        if (it == map.end()) return nullptr;
        hwnd = it->second;
    }
    CWnd* pWnd = impl__FromHandlePermanent_CWnd__SAPEAV1_PEAUHWND_____Z(hwnd);
    if (pWnd == nullptr) return nullptr;
    CRuntimeClass* pBasePane = impl__GetThisClass_CBasePane__SAPEAUCRuntimeClass__XZ();
    if (pBasePane == nullptr) return nullptr;
    return impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(pWnd, pBasePane) ? pWnd : nullptr;
}

// Symbol: ?FrameFromPoint@CPaneFrameWnd@@SAPEAV1@VCPoint@@HPEAV1@H@Z
// mfc140u 0xb2380 tests visible panes. A positive sensitivity limits the hit to their edge band.
extern "C" void* MS_ABI impl__FrameFromPoint_CPaneFrameWnd__SAPEAV1_VCPoint__HPEAV1_H_Z(
    CPoint point, int sensitivity, const CPaneFrameWnd* excluded, int multiOnly) {
    if (sensitivity < 0) return nullptr;
    std::vector<HWND> windows;
    {
        std::lock_guard<std::mutex> lock(FloatingPaneMutex());
        for (const auto& entry : FloatingPaneMap()) windows.push_back(entry.second);
    }
    for (HWND window : windows) {
        if (!::IsWindowVisible(window)) continue;
        auto* object = static_cast<CWnd*>(CWnd::FromHandlePermanent(window));
        if (!object || !object->IsKindOf(RUNTIME_CLASS(CBasePane))) continue;
        auto* pane = static_cast<CBasePane*>(object);
        auto* frame = static_cast<CPaneFrameWnd*>(openmfc::detail::Virtual<140>(impl__GetParentMiniFrame_CBasePane__UEBAPEAVCPaneFrameWnd__H_Z)(pane, FALSE));
        if (!frame || frame == excluded || !::IsWindowVisible(frame->m_hWnd)) continue;
        if (multiOnly && !(pane->m_dwStyle & CBRS_FLOAT_MULTI) &&
            !(pane->IsKindOf(RUNTIME_CLASS(CDockablePane)) && frame->IsKindOf(CMultiPaneFrameWnd::GetThisClass()))) continue;
        RECT bounds{};
        if (!::GetWindowRect(window, &bounds) || !::PtInRect(&bounds, point)) continue;
        if (!sensitivity) return frame;
        ::InflateRect(&bounds, -sensitivity, -sensitivity);
        if (!::PtInRect(&bounds, point)) return frame;
    }
    return nullptr;
}

// Symbol: ?GetCaptionButtonTotalWidth@CPaneFrameWnd@@IEBAHXZ
extern "C" int MS_ABI impl__GetCaptionButtonTotalWidth_CPaneFrameWnd__IEBAHXZ(const void* pThis) {
    int width = 0;
    std::lock_guard<std::mutex> lock(g_other6Mutex);
    if (const auto* state = FindStatePtr(pThis)) {
        for (const auto& button : state->captionButtons) width += button->GetRect().Width();
    }
    return width;
}

// Symbol: ?GetDockingMode@CPaneFrameWnd@@UEBA?AW4AFX_DOCK_TYPE@@XZ
// The pane supplies the mode. CBasePane's implementation supplies the global default.
extern "C" int MS_ABI impl__GetDockingMode_CPaneFrameWnd__UEBA_AW4AFX_DOCK_TYPE__XZ(
    const void* pThis) {
    const auto* frame = static_cast<const CPaneFrameWnd*>(pThis);
    const auto* pane = frame ? HostedPane(*frame) : nullptr;
    return openmfc::detail::Virtual<112>(impl__GetDockingMode_CBasePane__UEBA_AW4AFX_DOCK_TYPE__XZ)(
        pane && pane->IsKindOf(RUNTIME_CLASS(CBasePane)) ? static_cast<const CBasePane*>(pane) : nullptr);
}

// The filter selects one exact class. A tabbed pane stands for its pages when
// the caller asks for them.
// Symbol: ?GetPaneList@CPaneFrameWnd@@KAXAEAVCObList@@PEAUCRuntimeClass@@H@Z
extern "C" void MS_ABI impl__GetPaneList_CPaneFrameWnd__KAXAEAVCObList__PEAUCRuntimeClass__H_Z(
    CObList* list, void* filter, int includeTabs) {
    if (!list) return;
    std::vector<HWND> windows;
    {
        std::lock_guard<std::mutex> lock(FloatingPaneMutex());
        for (const auto& entry : FloatingPaneMap()) windows.push_back(entry.second);
    }
    auto* type = static_cast<CRuntimeClass*>(filter);
    for (HWND window : windows) {
        auto* pane = static_cast<CWnd*>(CWnd::FromHandlePermanent(window));
        if (!pane || !pane->IsKindOf(RUNTIME_CLASS(CBasePane))) continue;
        if (includeTabs && pane->IsKindOf(RUNTIME_CLASS(CBaseTabbedPane))) {
            if (sdk::HasClientVtable(pane)) sdk::CallVirtual<void>(pane, sdk::pane::GetPaneList, list, type);
            else openmfc::detail::Virtual<252>(impl__GetPaneList_CBaseTabbedPane__UEAAXAEAVCObList__PEAUCRuntimeClass___Z)(
                static_cast<CBaseTabbedPane*>(pane), list, type);
        } else if (!type || pane->GetRuntimeClass() == type) {
            list->AddTail(pane);
        }
    }
}

// Symbol: ?OnMouseActivate@CPaneFrameWnd@@IEAAHPEAVCWnd@@II@Z
// Retail (0xadc80):
//     HWND h = m_hwndPane /*0x148*/;
//     if (h && ::IsWindow(h)) {
//         CWnd* pPane = CWnd::FromHandle(h);
//         CPoint pt; ::GetCursorPos(&pt); ::ScreenToClient(m_hWnd, &pt);
//         LRESULT ht = HitTest(pt, TRUE);                  // vtable 0x3e8
//         if (pPane->IsKindOf(RUNTIME_CLASS(CMFCToolBar)) && ht != 1) {
//             SetWindowPos(&CWnd::wndTop, 0, 0, 0, 0,
//                          SWP_NOSIZE | SWP_NOMOVE | SWP_NOACTIVATE);
//             return MA_NOACTIVATE;                        // retail: mov $0x3,%eax
//         }
//     }
//     return CWnd::Default();
// GetPane() is retail's own FromHandlePermanent(m_hwndPane) (0xaf900) and
// stands in for the 0x148 lookup; retail uses FromHandle there, so a pane
// window owned by another MFC module resolves to a temporary CWnd in retail and
// to NULL here.
extern "C" int MS_ABI impl__OnMouseActivate_CPaneFrameWnd__IEAAHPEAVCWnd__II_Z(
    void* pThis, CWnd* /*pDesktopWnd*/, unsigned int /*nHitTest*/, unsigned int /*message*/) {
    if (pThis == nullptr) return 0;
    HWND hwnd = HwndOf(pThis);
    CWnd* pPane = reinterpret_cast<CWnd*>(
        openmfc::detail::Virtual<108>(impl__GetPane_CPaneFrameWnd__UEBAPEAVCWnd__XZ)(pThis));
    if (hwnd && pPane && pPane->GetSafeHwnd() && ::IsWindow(pPane->GetSafeHwnd())) {
        POINT pt = {};
        ::GetCursorPos(&pt);
        ::ScreenToClient(hwnd, &pt);
        const __int64 ht =
            openmfc::detail::Virtual<125>(impl__HitTest_CPaneFrameWnd__UEAA_JVCPoint__H_Z)(pThis, CPoint(pt), TRUE);
        CRuntimeClass* pToolBarClass = impl__GetThisClass_CMFCToolBar__SAPEAUCRuntimeClass__XZ();
        if (pToolBarClass != nullptr &&
            impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(pPane, pToolBarClass) && ht != 1) {
            ::SetWindowPos(hwnd, HWND_TOP, 0, 0, 0, 0,
                           SWP_NOSIZE | SWP_NOMOVE | SWP_NOACTIVATE);
            return MA_NOACTIVATE;
        }
    }
    return static_cast<int>(impl__Default_CWnd__IEAA_JXZ(AsCwnd(pThis)));
}

// Symbol: ?OnMouseMove@CPaneFrameWnd@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnMouseMove_CPaneFrameWnd__IEAAXIVCPoint___Z(
    void* frame, unsigned int flags, CPoint point) {
    if (frame) static_cast<CPaneFrameWnd*>(frame)->OnMouseMove(flags, point);
}

// Symbol: ?OnMovePane@CPaneFrameWnd@@UEAAXPEAVCPane@@VCPoint@@@Z
// Retail (0xb0ee0), transcribed in full.  The CPane* argument is never read:
//     CRect rect; ::GetWindowRect(m_hWnd, &rect);
//     ::OffsetRect(&rect, ptOffset.x, ptOffset.y);
//     MoveWindow(rect.left, rect.top, rect.Width(), rect.Height(), TRUE);
extern "C" void MS_ABI impl__OnMovePane_CPaneFrameWnd__UEAAXPEAVCPane__VCPoint___Z(
    void* pThis, void* /*pBar*/, CPoint ptOffset) {
    if (pThis == nullptr) return;
    HWND hwnd = HwndOf(pThis);
    if (hwnd == nullptr) return;
    RECT rect = {};
    ::GetWindowRect(hwnd, &rect);
    ::OffsetRect(&rect, ptOffset.x, ptOffset.y);
    ::MoveWindow(hwnd, rect.left, rect.top, rect.right - rect.left, rect.bottom - rect.top, TRUE);
}

// Symbol: ?OnMoving@CPaneFrameWnd@@IEAAXIPEAUtagRECT@@@Z
extern "C" void MS_ABI impl__OnMoving_CPaneFrameWnd__IEAAXIPEAUtagRECT___Z(
    void* frame, unsigned int side, RECT* bounds) {
    if (frame) static_cast<CPaneFrameWnd*>(frame)->OnMoving(side, bounds);
}

// The parent keeps a synchronized frame active, and WF_KEEPMINIACTIVE (0x200)
// vetoes the change. Any other frame is active while it has the focus itself.
// Symbol: ?OnNcActivate@CPaneFrameWnd@@IEAAHH@Z
extern "C" int MS_ABI impl__OnNcActivate_CPaneFrameWnd__IEAAHH_Z(void* pThis, int) {
    auto* frame = static_cast<CPaneFrameWnd*>(pThis);
    if (!frame) return TRUE;
    if (::GetWindowLongPtrW(frame->m_hWnd, GWL_STYLE) & 0x100 /* MFS_SYNCACTIVE */)
        return !(frame->m_nFlags & 0x200);
    const int active = ::GetFocus() == frame->m_hWnd;
    int previous = 0;
    {
        std::lock_guard<std::mutex> lock(g_other6Mutex);
        previous = std::exchange(GetState(frame).idleActive, active);
    }
    FrameMembers::Active(*frame) = active;
    CGlobalUtils utils;
    if (previous != active && utils.GetDockingManager(frame)) ::SendMessageW(frame->m_hWnd, WM_NCPAINT, 0, 0);
    return TRUE;
}

// Symbol: ?OnNcCalcSize@CPaneFrameWnd@@IEAAXHPEAUtagNCCALCSIZE_PARAMS@@@Z
extern "C" void MS_ABI impl__OnNcCalcSize_CPaneFrameWnd__IEAAXHPEAUtagNCCALCSIZE_PARAMS___Z(
    void* pThis, BOOL calcValidRects, NCCALCSIZE_PARAMS* params) {
    if (pThis) static_cast<CPaneFrameWnd*>(pThis)->OnCaptionNcCalcSize(calcValidRects, reinterpret_cast<LPARAM>(params));
}

LRESULT CPaneFrameWnd::OnCaptionNcCalcSize(WPARAM calcValidRects, LPARAM params) {
    const LRESULT result = Default();
    if (!params || (::GetWindowLongPtrW(m_hWnd, GWL_STYLE) & WS_CAPTION) != WS_CAPTION) return result;

    // DefWindowProc has already accounted for the system frame and caption.
    const bool toolWindow = (::GetWindowLongPtrW(m_hWnd, GWL_EXSTYLE) & WS_EX_TOOLWINDOW) != 0;
    const int systemHeight = ::GetSystemMetrics(toolWindow ? SM_CYSMCAPTION : SM_CYCAPTION);
    RECT& client = calcValidRects ? reinterpret_cast<NCCALCSIZE_PARAMS*>(params)->rgrc[0]
                                 : *reinterpret_cast<RECT*>(params);
    client.top = (std::min)(client.bottom, client.top + CaptionHeight(*this) - systemHeight);
    return result;
}

// Symbol: ?OnNcCreate@CPaneFrameWnd@@IEAAHPEAUtagCREATESTRUCTW@@@Z
// Retail (0xb1c90 -- the ANSI twin's ?OnNcCreate@CPaneFrameWnd@@IEAAHPEAUtag
// CREATESTRUCTA@@@Z), transcribed in full:
//     if (!CWnd::Default()) return FALSE;
//     if (GetStyle() & MFS_SYNCACTIVE /*0x100, afxwin.h*/) {
//         CWnd* pTop = GetTopLevelParent();       // AfxThrowInvalidArgException if NULL
//         CWnd* pFore = CWnd::FromHandle(::GetForegroundWindow());
//         BOOL bActive = (pTop == pFore) ||
//             (CWnd::FromHandle(::GetLastActivePopup(pTop->m_hWnd)) == pFore &&
//              ::SendMessage(pFore->m_hWnd, WM_FLOATSTATUS, FS_SYNCACTIVE, 0) != 0);
//         ::SendMessage(m_hWnd, WM_FLOATSTATUS, bActive ? FS_ACTIVATE : FS_DEACTIVATE, 0);
//     }
//     return TRUE;
// WM_FLOATSTATUS is 0x036D and FS_ACTIVATE/FS_DEACTIVATE/FS_SYNCACTIVE are
// 4/8/0x40 (afxpriv.h); they are spelled as literals below because OpenMFC's
// headers do not define them.
// Deviation: retail throws CInvalidArgException when GetTopLevelParent()
// returns NULL; this returns TRUE (leaving the window created) instead.
extern "C" int MS_ABI impl__OnNcCreate_CPaneFrameWnd__IEAAHPEAUtagCREATESTRUCTW___Z(
    void* pThis, CREATESTRUCTW* /*lpcs*/) {
    if (pThis == nullptr) return FALSE;
    CWnd* pWnd = AsCwnd(pThis);
    if (impl__Default_CWnd__IEAA_JXZ(pWnd) == 0) return FALSE;
    HWND hwnd = HwndOf(pThis);
    if (hwnd == nullptr) return TRUE;
    if ((::GetWindowLong(hwnd, GWL_STYLE) & 0x100 /*MFS_SYNCACTIVE*/) == 0) return TRUE;
    CWnd* pTop = reinterpret_cast<CWnd*>(
        impl__GetTopLevelParent_CWnd__QEBAPEAV1_XZ(pWnd));
    if (pTop == nullptr) return TRUE;
    CWnd* pFore = impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(::GetForegroundWindow());
    BOOL bActive = (pTop == pFore);
    if (!bActive && pFore != nullptr && pTop->GetSafeHwnd() != nullptr) {
        CWnd* pPopup = impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(
            ::GetLastActivePopup(pTop->GetSafeHwnd()));
        bActive = (pPopup == pFore) &&
                  ::SendMessage(pFore->GetSafeHwnd(), 0x36d /*WM_FLOATSTATUS*/,
                                0x40 /*FS_SYNCACTIVE*/, 0) != 0;
    }
    ::SendMessage(hwnd, 0x36d /*WM_FLOATSTATUS*/,
                  bActive ? 4 /*FS_ACTIVATE*/ : 8 /*FS_DEACTIVATE*/, 0);
    return TRUE;
}

// Symbol: ?OnNcDestroy@CPaneFrameWnd@@IEAAXXZ
extern "C" void MS_ABI impl__OnNcDestroy_CPaneFrameWnd__IEAAXXZ(void* pThis) {
    if (pThis) impl__OnNcDestroy_CWnd__IEAAXXZ(AsCwnd(pThis));
}

// Symbol: ?OnNcHitTest@CPaneFrameWnd@@IEAA_JVCPoint@@@Z
// Retail (0xb01c0), transcribed in full -- four instructions that tail-jump to
// vtable +0x3e8 with the third argument zeroed, i.e. `return HitTest(point, 0)`
// (slot 0x3e8 is CPaneFrameWnd::HitTest, entry RVA 0xb01e0, in the mfc140.dll vtable at VA 0x1802f5ad8).
// Deviation: the call is made directly to this class's HitTest instead of
// through the vtable, so a further-derived override is not reached.
extern "C" __int64 MS_ABI impl__OnNcHitTest_CPaneFrameWnd__IEAA_JVCPoint___Z(
    void* pThis, CPoint point) {
    if (pThis == nullptr) return 0;
    return openmfc::detail::Virtual<125>(impl__HitTest_CPaneFrameWnd__UEAA_JVCPoint__H_Z)(pThis, point, 0);
}

// Symbol: ?OnNcLButtonDblClk@CPaneFrameWnd@@IEAAXIVCPoint@@@Z
// This export has no RVA of its own in mfc140_rva_symbols.json, but the retail
// body is still identifiable: CPaneFrameWnd's message map (the AFX_MSGMAP at
// .rdata VA 0x1802f5620, entries at VA 0x1802f5630 (mfc140.dll) maps message 0xa3
// (WM_NCLBUTTONDBLCLK) with signature 0x36 -- void(UINT, CPoint), the same
// signature its OnLButtonDown/OnMouseMove entries use -- to RVA 0xdab0.  That
// address is a single `jmp` to VA 0x180289090 (?Default@CWnd@@IEAA_JXZ, mfc140.dll); the RVA map
// labels it ?VKeyToItem@CListBox@@UEAAHII@Z because the linker folded the two
// identical one-instruction bodies onto the same address.
// So the whole retail body is:  CWnd::Default();   -- neither argument is read.
extern "C" void MS_ABI impl__OnNcLButtonDblClk_CPaneFrameWnd__IEAAXIVCPoint___Z(
    void* pThis, unsigned int /*nHitTest*/, CPoint /*point*/) {
    if (pThis == nullptr) return;
    impl__Default_CWnd__IEAA_JXZ(AsCwnd(pThis));
}

// Symbol: ?OnNcMouseMove@CPaneFrameWnd@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnNcMouseMove_CPaneFrameWnd__IEAAXIVCPoint___Z(
    void* pThis, unsigned int, CPoint point) {
    auto* frame = static_cast<CPaneFrameWnd*>(pThis);
    if (!frame) return;
    bool dragging = false;
    {
        std::lock_guard<std::mutex> lock(g_other6Mutex);
        const auto* state = FindStatePtr(frame);
        dragging = state && state->dragging;
    }
    if (!dragging && !FrameMembers::Captured(*frame) && !FrameMembers::BlocksMove(*frame)) {
        const POINT screen{point.x, point.y};
        long long packed = 0;
        std::memcpy(&packed, &screen, sizeof(packed));
        if (sdk::HasClientVtable(frame))
            sdk::CallVirtual<void>(frame, sdk::paneFrame::OnTrackCaptionButtons, packed);
        else openmfc::detail::Virtual<143>(impl__OnTrackCaptionButtons_CPaneFrameWnd__MEAAXVCPoint___Z)(frame, point);
    }
    impl__Default_CWnd__IEAA_JXZ(frame);
}

// Symbol: ?OnNcPaint@CPaneFrameWnd@@IEAAXXZ
// The system paints the resize border. Paint the managed strip in the same coordinates as hit testing.
extern "C" void MS_ABI impl__OnNcPaint_CPaneFrameWnd__IEAAXXZ(void* pThis) {
    auto* frame = static_cast<CPaneFrameWnd*>(pThis);
    if (!frame || !frame->m_hWnd) return;
    CRect caption;
    CaptionBounds(*frame, caption);
    if (caption.IsRectEmpty()) return;
    CRect title = caption;
    title.DeflateRect(3, 0);
    RECT redraw{};
    {
        std::lock_guard<std::mutex> lock(g_other6Mutex);
        const auto* state = FindStatePtr(pThis);
        if (!state || !state->captionButtonsConfigured) return;
        redraw = state->redrawRect;
        for (const auto& button : state->captionButtons) {
            if (button->m_bHidden) continue;
            const CRect bounds = button->GetRect();
            if (button->m_bLeftAlign) title.left = (std::max)(title.left, bounds.right + 3);
            else title.right = (std::min)(title.right, bounds.left - 3);
        }
    }
    const HWND window = frame->m_hWnd;
    const HDC hdc = ::GetWindowDC(window);
    if (!hdc) return;
    const int saved = ::SaveDC(hdc);
    if (!saved) {
        ::ReleaseDC(window, hdc);
        return;
    }
    CDC surface;
    surface.SetOutputDC(hdc);
    if (sdk::HasClientVtable(frame)) sdk::CallVirtual<void>(frame, sdk::paneFrame::OnDrawBorder, &surface);
    else openmfc::detail::Virtual<135>(impl__OnDrawBorder_CPaneFrameWnd__MEAAXPEAVCDC___Z)(frame, &surface);
    surface.ReleaseOutputDC();
    ::IntersectClipRect(hdc, caption.left, caption.top, caption.right, caption.bottom);
    if (!::IsRectEmpty(&redraw))
        ::IntersectClipRect(hdc, redraw.left, redraw.top, redraw.right, redraw.bottom);
    const bool active = ::GetActiveWindow() == window;
    CDC dc;
    dc.SetOutputDC(hdc);
    const COLORREF textColor = CMFCVisualManager::GetInstance()->OnFillMiniFrameCaption(&dc, caption, frame, active);
    ::SetBkMode(hdc, TRANSPARENT);
    ::SetTextColor(hdc, textColor);
    NONCLIENTMETRICSW metrics{sizeof(metrics)};
    HFONT font = nullptr;
    if (::SystemParametersInfoW(SPI_GETNONCLIENTMETRICS, sizeof(metrics), &metrics, 0)) {
        const bool toolWindow = (::GetWindowLongPtrW(window, GWL_EXSTYLE) & WS_EX_TOOLWINDOW) != 0;
        font = ::CreateFontIndirectW(toolWindow ? &metrics.lfSmCaptionFont : &metrics.lfCaptionFont);
    }
    if (font) ::SelectObject(hdc, font);
    const CString text = frame->GetCaptionText();
    if (!title.IsRectEmpty())
        ::DrawTextW(hdc, text.GetString(), text.GetLength(), title, DT_SINGLELINE | DT_VCENTER | DT_END_ELLIPSIS | DT_NOPREFIX);

    openmfc::detail::Virtual<136>(impl__OnDrawCaptionButtons_CPaneFrameWnd__MEAAXPEAVCDC___Z)(frame, &dc);
    dc.ReleaseOutputDC();
    ::RestoreDC(hdc, saved);
    if (font) ::DeleteObject(font);
    ::ReleaseDC(window, hdc);
}

// Symbol: ?OnNeedTipText@CPaneFrameWnd@@IEAAHIPEAUtagNMHDR@@PEA_J@Z
extern "C" int MS_ABI impl__OnNeedTipText_CPaneFrameWnd__IEAAHIPEAUtagNMHDR__PEA_J_Z(
    void* pThis, unsigned int, NMHDR* header, LRESULT* result) {
    if (!header) {
        impl__AfxThrowInvalidArgException__YAXXZ();
        return FALSE;
    }
    if (impl__m_pActivePopupMenu_CMFCPopupMenu__1PEAV1_EA || !header->idFrom) return FALSE;
    UINT hit = 0;
    {
        std::lock_guard<std::mutex> lock(g_other6Mutex);
        const auto* state = FindStatePtr(pThis);
        if (!state || !state->toolTip || !state->toolTip->m_hWnd ||
            state->toolTip->m_hWnd != header->hwndFrom || header->idFrom > state->captionButtons.size())
            return FALSE;
        const auto& button = state->captionButtons[header->idFrom - 1];
        if (button->m_bDroppedDown) return FALSE;
        hit = button->m_nHit;
    }

    UINT resource = 0;
    const wchar_t* fallback = nullptr;
    switch (hit) {
    case HTMINBUTTON:
    case HTMAXBUTTON:
        resource = 0x3ea1;
        fallback = L"Auto Hide";
        break;
    case HTCLOSE:
        resource = 0x3ee9;
        fallback = L"Close";
        break;
    case kToolbarOptionsHit:
        resource = 0x4279;
        fallback = L"Toolbar Options";
        break;
    default:
        return FALSE;
    }
    const auto module = static_cast<HINSTANCE>(impl__AfxFindStringResourceHandle__YAPEAUHINSTANCE____I_Z(resource));
    const wchar_t* image = nullptr;
    const int length = module ? ::LoadStringW(module, resource, reinterpret_cast<LPWSTR>(&image), 0) : 0;
    // The control uses the supplied pointer after the notification returns.
    thread_local std::wstring text;
    if (length > 0) text.assign(image, length);
    else text.assign(fallback);
    if (header->code == static_cast<UINT>(TTN_GETDISPINFOA)) {
        thread_local std::string ansiText;
        const int bytes = ::WideCharToMultiByte(CP_ACP, 0, text.c_str(), -1, nullptr, 0, nullptr, nullptr);
        if (!bytes) return FALSE;
        ansiText.resize(bytes);
        ::WideCharToMultiByte(CP_ACP, 0, text.c_str(), -1, ansiText.data(), bytes, nullptr, nullptr);
        reinterpret_cast<NMTTDISPINFOA*>(header)->lpszText = ansiText.data();
    } else {
        reinterpret_cast<NMTTDISPINFOW*>(header)->lpszText = text.data();
    }
    if (result) *result = 0;
    return TRUE;
}

BOOL CPaneFrameWnd::OnNotify(WPARAM id, LPARAM notification, LRESULT* result) {
    auto* header = reinterpret_cast<NMHDR*>(notification);
    if (header && (header->code == static_cast<UINT>(TTN_GETDISPINFOW) ||
                   header->code == static_cast<UINT>(TTN_GETDISPINFOA)) &&
        impl__OnNeedTipText_CPaneFrameWnd__IEAAHIPEAUtagNMHDR__PEA_J_Z(this, static_cast<UINT>(id), header, result))
        return TRUE;
    return CWnd::OnNotify(id, notification, result);
}

// Symbol: ?OnPaneRecalcLayout@CPaneFrameWnd@@UEAAXXZ
// Retail mfc140.dll (ANSI twin) entry RVA 0xb0c30 gets the frame client rect,
// resolves the hosted pane HWND (+0x148) permanently, and requires a CPane.
// When CPane::m_bHandleMinSize is nonzero it gets the pane minimum size via the
// unexported vtable slot +0x4f0, expands the client rect as needed, and records
// whether it changed. It then calls the pane's SetWindowPos virtual (+0x480)
// with flags 0x34, redraws the pane (RedrawWindow flags 0x105), and calls the
// frame's SizeToContent virtual (+0x378) only if the minimum-size expansion
// occurred. The mfc140u symbol map does not resolve this export, but the ANSI
// twin body is disassembled and the function bodies are byte-identical.
// The embedded pane handle is synchronized by AddPane and RemovePane.
extern "C" void MS_ABI impl__OnPaneRecalcLayout_CPaneFrameWnd__UEAAXXZ(void* pThis) {
    auto* frame = static_cast<CPaneFrameWnd*>(pThis);
    RECT clientRect{};
    if (!frame || !::GetClientRect(frame->m_hWnd, &clientRect)) return;
    auto* pane = EmbeddedPane(frame);
    if (!pane) return;

    bool expanded = false;
    if (impl__m_bHandleMinSize_CPane__2HA != 0) {
        CSize minimum;
        PaneMinSize(*pane, minimum);
        if (clientRect.right - clientRect.left < minimum.cx) {
            clientRect.right = clientRect.left + minimum.cx;
            expanded = true;
        }
        if (clientRect.bottom - clientRect.top < minimum.cy) {
            clientRect.bottom = clientRect.top + minimum.cy;
            expanded = true;
        }
    }

    openmfc::detail::Virtual<144>(impl__SetWindowPos_CBasePane__UEAAPEAXPEBVCWnd__HHHHIPEAX_Z)(
        static_cast<CBasePane*>(pane), nullptr, clientRect.left, clientRect.top,
        clientRect.right - clientRect.left, clientRect.bottom - clientRect.top,
        0x34, nullptr);
    ::RedrawWindow(pane->m_hWnd, nullptr, nullptr, 0x105);
    if (expanded) FitContent(*frame);
}

namespace {
CMFCToolBar* FloatingToolbar(CPaneFrameWnd& frame) {
    auto* pane = HostedPane(frame);
    if (!pane || !pane->m_hWnd || !pane->IsKindOf(RUNTIME_CLASS(CMFCToolBar))) return nullptr;
    return static_cast<CMFCToolBar*>(pane);
}

std::wstring MenuText(UINT resource, const wchar_t* fallback) {
    CString text;
    return text.LoadString(resource) ? std::wstring(text.GetString()) : std::wstring(fallback);
}

std::wstring EscapeMenuText(std::wstring text) {
    for (std::size_t index = 0; (index = text.find(L'&', index)) != std::wstring::npos; index += 2)
        text.insert(index, 1, L'&');
    return text;
}

std::wstring ToolbarMenuButtonText(const CMFCToolBarButton& button) {
    if (!button.m_strText.IsEmpty()) return button.m_strText.GetString();
    auto text = MenuText(button.m_nID, L"");
    if (const auto newline = text.find(L'\n'); newline != std::wstring::npos)
        text.erase(0, newline + 1);
    return text.empty() ? std::to_wstring(button.m_nID) : EscapeMenuText(std::move(text));
}

using PopupMenuHandle = std::unique_ptr<std::remove_pointer_t<HMENU>, decltype(&::DestroyMenu)>;

bool AppendSubmenu(HMENU menu, PopupMenuHandle& submenu, const wchar_t* title) {
    if (!::AppendMenuW(menu, MF_POPUP, reinterpret_cast<UINT_PTR>(submenu.get()), title)) return false;
    submenu.release();
    return true;
}

bool IsToolbarCommand(const CMFCToolBarButton* button, const CMFCToolBar& toolbar) {
    return button && button != toolbar.m_pCustomizeBtn && !(button->m_nStyle & TBSTYLE_SEP) &&
        button->m_nID && button->m_nID != static_cast<UINT>(-1);
}

bool ReadToolbarButton(const CMFCToolBar& toolbar, int index, UINT command, TBBUTTON& item) {
    return ::SendMessageW(toolbar.m_hWnd, TB_GETBUTTON, index, reinterpret_cast<LPARAM>(&item)) &&
        static_cast<UINT>(item.idCommand) == command;
}

void ToggleToolbarButton(CMFCToolBar& toolbar, int index, bool reset) {
    auto* button = toolbar.GetButton(index);
    if (!IsToolbarCommand(button, toolbar)) return;
    TBBUTTON item{};
    const bool hasControlButton = ReadToolbarButton(toolbar, index, button->m_nID, item);
    const bool visible = hasControlButton ? !(item.fsState & TBSTATE_HIDDEN) : button->m_bVisible;
    button->m_bVisible = reset || !visible;
    if (!hasControlButton) return;
    TBBUTTONINFOW info{sizeof(info)};
    info.dwMask = TBIF_BYINDEX | TBIF_STATE;
    info.fsState = button->m_bVisible ? item.fsState & ~TBSTATE_HIDDEN : item.fsState | TBSTATE_HIDDEN;
    ::SendMessageW(toolbar.m_hWnd, TB_SETBUTTONINFOW, index, reinterpret_cast<LPARAM>(&info));
}
}

void CPaneFrameWnd::UpdateToolbarOptionsButton() {
    auto* toolbar = FloatingToolbar(*this);
    if (!toolbar) return;
    const bool enabled = toolbar->m_pCustomizeBtn && toolbar->m_bQuickCustomize;
    {
        std::lock_guard<std::mutex> lock(g_other6Mutex);
        auto& state = GetState(this);
        constexpr DWORD optionFlag = 0x10;
        if (enabled) state.rollupFlags |= optionFlag;
        else state.rollupFlags &= ~optionFlag;
        if (enabled == bool(FindCaptionButton(state, kToolbarOptionsHit))) return;
    }
    if (enabled) {
        openmfc::detail::Virtual<142>(impl__AddButton_CPaneFrameWnd__MEAAXI_Z)(this, kToolbarOptionsHit);
        impl__ArrangeCaptionButtons_CPaneFrameWnd__IEAAXXZ(this);
    } else {
        impl__RemoveButton_CPaneFrameWnd__IEAAXI_Z(this, kToolbarOptionsHit);
    }
    ::SendMessageW(m_hWnd, WM_NCPAINT, 0, 0);
}

// Symbol: ?OnPressButtons@CPaneFrameWnd@@MEAAXI@Z
extern "C" void MS_ABI impl__OnPressButtons_CPaneFrameWnd__MEAAXI_Z(void* pThis, UINT hit) {
    if (pThis) static_cast<CPaneFrameWnd*>(pThis)->CPaneFrameWnd::OnPressButtons(hit);
}

void CPaneFrameWnd::OnPressButtons(UINT hit) {
    auto* frame = this;
    if (!m_hWnd || hit != kToolbarOptionsHit || impl__m_bCustomizeMode_CMFCToolBar__1HA) return;
    auto* toolbar = FloatingToolbar(*frame);
    if (!toolbar || !toolbar->m_pCustomizeBtn || !toolbar->m_bQuickCustomize) return;
    const auto options = g_toolBarStates.find(toolbar);
    if (options == g_toolBarStates.end() || options->second.customizeButton.get() != toolbar->m_pCustomizeBtn) return;
    const auto* customize = static_cast<const openmfc::detail::cmfccustomizebutton::CZButton*>(
        options->second.customizeButton.get());
    const UINT customizeCommand = customize->m_nCommandID;
    const std::wstring customizeText = customize->m_str138.GetString();

    const HWND window = frame->m_hWnd;
    const HWND toolbarWindow = toolbar->m_hWnd;
    const HWND owner = ::GetAncestor(window, GA_ROOTOWNER);
    CRect buttonRect;
    {
        std::lock_guard<std::mutex> lock(g_other6Mutex);
        const auto* state = FindStatePtr(frame);
        const auto* button = state ? FindCaptionButton(*state, hit) : nullptr;
        if (!button || button->m_bHidden || !button->m_bEnabled || button->m_bDroppedDown) return;
        buttonRect = button->GetRect();
    }
    RECT bounds{};
    if (buttonRect.IsRectEmpty() || !::GetWindowRect(window, &bounds)) return;

    PopupMenuHandle menu(::CreatePopupMenu(), &::DestroyMenu);
    PopupMenuHandle addRemove(::CreatePopupMenu(), &::DestroyMenu);
    PopupMenuHandle commands(::CreatePopupMenu(), &::DestroyMenu);
    if (!menu || !addRemove || !commands) return;
    const int buttonCount = toolbar->GetCount();
    std::vector<UINT> commandIDs(buttonCount);
    for (int i = 0; i < buttonCount; ++i) {
        const auto* button = toolbar->GetButton(i);
        if (!IsToolbarCommand(button, *toolbar)) continue;
        commandIDs[i] = button->m_nID;
        TBBUTTON item{};
        const bool visible = ReadToolbarButton(*toolbar, i, button->m_nID, item)
            ? !(item.fsState & TBSTATE_HIDDEN) : button->m_bVisible;
        if (!::AppendMenuW(commands.get(), visible ? MF_CHECKED : MF_UNCHECKED, i + 1,
                            ToolbarMenuButtonText(*button).c_str())) return;
    }
    const UINT resetItem = static_cast<UINT>(buttonCount) + 1;
    const UINT customizeItem = resetItem + 1;
    if (::GetMenuItemCount(commands.get()) > 0) ::AppendMenuW(commands.get(), MF_SEPARATOR, 0, nullptr);
    const UINT resetFlags = impl__IsUserDefined_CMFCToolBar__QEBAHXZ(toolbar) ? MF_GRAYED : MF_STRING;
    if (!::AppendMenuW(commands.get(), resetFlags, resetItem, MenuText(0x3fac, L"&Reset Toolbar").c_str())) return;
    std::wstring title(::GetWindowTextLengthW(toolbarWindow) + 1, L'\0');
    title.resize(::GetWindowTextW(toolbarWindow, title.data(), static_cast<int>(title.size())));
    if (const auto first = title.find_first_not_of(L" \t\r\n"); first != std::wstring::npos)
        title = title.substr(first, title.find_last_not_of(L" \t\r\n") - first + 1);
    else
        title = MenuText(0x3ee8, L"<Untitled>");
    if (!AppendSubmenu(addRemove.get(), commands, EscapeMenuText(title).c_str())) return;
    if (customizeCommand && customizeCommand <= 0xffff && !customizeText.empty() &&
        !::AppendMenuW(addRemove.get(), MF_STRING, customizeItem, customizeText.c_str())) return;
    if (!AppendSubmenu(menu.get(), addRemove, MenuText(0x427a, L"&Add or Remove Buttons").c_str())) return;

    {
        std::lock_guard<std::mutex> lock(g_other6Mutex);
        const auto* state = FindStatePtr(frame);
        auto* button = state ? FindCaptionButton(*state, hit) : nullptr;
        if (!button) return;
        button->m_bDroppedDown = button->m_bPushed = TRUE;
    }
    PopCaptionTooltip(frame);
    ::SendMessageW(window, WM_NCPAINT, 0, 0);
    const bool rtl = (::GetWindowLongPtrW(window, GWL_EXSTYLE) & WS_EX_LAYOUTRTL) != 0;
    const UINT selection = ::TrackPopupMenu(menu.get(),
        TPM_RETURNCMD | TPM_RIGHTBUTTON | (rtl ? TPM_LAYOUTRTL | TPM_RIGHTALIGN : 0),
        rtl ? bounds.right - buttonRect.left : bounds.left + buttonRect.left,
        bounds.top + buttonRect.bottom, 0, window, nullptr);
    if (CWnd::FromHandlePermanent(window) != frame) return;
    {
        std::lock_guard<std::mutex> lock(g_other6Mutex);
        if (const auto* state = FindStatePtr(frame)) {
            if (auto* button = FindCaptionButton(*state, hit)) button->m_bDroppedDown = button->m_bPushed = FALSE;
        }
    }
    ::SendMessageW(window, WM_NCPAINT, 0, 0);
    if (!selection || CWnd::FromHandlePermanent(toolbarWindow) != toolbar || ::GetParent(toolbarWindow) != window) return;
    if (selection == customizeItem) {
        if (::IsWindow(owner)) ::PostMessageW(owner, WM_COMMAND, MAKEWPARAM(customizeCommand, 0), 0);
        return;
    }
    if (selection == resetItem) {
        const auto format = MenuText(0x3eef, L"All your changes will be lost! Do you really want to reset the toolbar '%s'?");
        CString prompt;
        prompt.Format(format.c_str(), title.c_str());
        if (::MessageBoxW(window, prompt.GetString(), title.c_str(), MB_OKCANCEL | MB_ICONWARNING) != IDOK ||
            CWnd::FromHandlePermanent(toolbarWindow) != toolbar || ::GetParent(toolbarWindow) != window)
            return;
        if (!openmfc::detail::Virtual<228>(impl__RestoreOriginalState_CMFCToolBar__UEAAHXZ)(toolbar)) {
            for (int i = 0; i < toolbar->GetCount(); ++i) ToggleToolbarButton(*toolbar, i, true);
        }
    } else if (selection <= static_cast<UINT>(buttonCount)) {
        const int index = static_cast<int>(selection - 1);
        const auto* button = toolbar->GetButton(index);
        if (!commandIDs[index] || !button || commandIDs[index] != button->m_nID) return;
        ToggleToolbarButton(*toolbar, index, false);
    } else {
        return;
    }
    if (CWnd::FromHandlePermanent(toolbarWindow) == toolbar) AdjustPaneLayout(*toolbar);
    if (CWnd::FromHandlePermanent(window) == frame) FitContent(*frame);
}

// Symbol: ?OnSetCursor@CPaneFrameWnd@@IEAAHPEAVCWnd@@II@Z
// Retail (0xb0700), transcribed in full.  It switches on nHitTest only:
//     HTLEFT(10)/HTRIGHT(11)            -> IDC_SIZEWE   (0x7f84)
//     HTTOP(12)/HTBOTTOM(15)            -> IDC_SIZENS   (0x7f85)
//     HTTOPLEFT(13)/HTBOTTOMRIGHT(17)   -> IDC_SIZENWSE (0x7f82)
//     HTTOPRIGHT(14)/HTBOTTOMLEFT(16)   -> IDC_SIZENESW (0x7f83)
//     anything else                     -> tail jump to CWnd::Default()
// Each sizing branch does ::SetCursor(::LoadCursor(NULL, <id>)) and returns
// TRUE.  (Retail also calls AfxGetModuleState() on each branch and discards the
// result -- it loads the cursor with a NULL hInstance -- so it is not modelled.)
extern "C" int MS_ABI impl__OnSetCursor_CPaneFrameWnd__IEAAHPEAVCWnd__II_Z(
    void* pThis, CWnd* /*pWnd*/, unsigned int nHitTest, unsigned int /*message*/) {
    if (pThis == nullptr) return FALSE;
    const wchar_t* pCursor = nullptr;
    switch (nHitTest) {
    case HTLEFT:
    case HTRIGHT:
        pCursor = IDC_SIZEWE;
        break;
    case HTTOP:
    case HTBOTTOM:
        pCursor = IDC_SIZENS;
        break;
    case HTTOPLEFT:
    case HTBOTTOMRIGHT:
        pCursor = IDC_SIZENWSE;
        break;
    case HTTOPRIGHT:
    case HTBOTTOMLEFT:
        pCursor = IDC_SIZENESW;
        break;
    default:
        return static_cast<int>(impl__Default_CWnd__IEAA_JXZ(AsCwnd(pThis)));
    }
    ::SetCursor(::LoadCursor(nullptr, pCursor));
    return TRUE;
}

// The first visible pane takes the focus if it can. A toolbar cannot, and the
// previous window gets the focus back when the frame stops moving.
// Symbol: ?OnSetFocus@CPaneFrameWnd@@IEAAXPEAVCWnd@@@Z
extern "C" void MS_ABI impl__OnSetFocus_CPaneFrameWnd__IEAAXPEAVCWnd___Z(void* pThis, CWnd* previous) {
    auto* frame = static_cast<CPaneFrameWnd*>(pThis);
    if (!frame) return;
    impl__OnSetFocus_CWnd__IEAAXPEAV1__Z(frame, previous);
    auto* pane = HostedPane(*frame);
    {
        std::lock_guard<std::mutex> lock(g_other6Mutex);
        GetState(frame).exitSizeMoveHwnd =
            pane && previous && pane->IsKindOf(RUNTIME_CLASS(CMFCToolBar)) ? previous->m_hWnd : nullptr;
    }
    auto* visible = FirstVisiblePane(*frame);
    if (visible && visible->IsKindOf(RUNTIME_CLASS(CBasePane))) {
        const bool accepts = sdk::HasClientVtable(visible) ? sdk::CallVirtual<BOOL>(visible, sdk::pane::CanFocus) != FALSE
                                                          : !visible->IsKindOf(RUNTIME_CLASS(CMFCToolBar));
        if (accepts) ::SetFocus(visible->m_hWnd);
    }
    auto* owner = impl__GetParentFrame_CWnd__QEBAPEAVCFrameWnd__XZ(frame);
    if (owner && owner->m_hWnd)
        ::SetWindowPos(owner->m_hWnd, HWND_TOP, 0, 0, 0, 0, SWP_NOSIZE | SWP_NOMOVE | SWP_NOACTIVATE);
}

// Symbol: ?OnSetRollUpTimer@CPaneFrameWnd@@UEAAXXZ
// Retail mfc140.dll entry RVA 0xaf4f0 gets the pane, verifies CBasePane RTTI,
// then calls its vtable slot +0x398 and tests bit 0x10 before starting the timer.
// That base virtual's body is RVA 0x8850 (mfc140.dll): `return m_dwControlBarStyle`
// from +0x108. Read the verified field directly; this matches CBasePane's base
// implementation but, unlike retail virtual dispatch, skips derived overrides.
static_assert(offsetof(CBasePane, m_dwControlBarStyle) == 0x108,
              "OnSetRollUpTimer reads CBasePane::m_dwControlBarStyle");
extern "C" void MS_ABI impl__OnSetRollUpTimer_CPaneFrameWnd__UEAAXXZ(void* pThis) {
    if (pThis == nullptr) return;
    CWnd* pPane = reinterpret_cast<CWnd*>(
        openmfc::detail::Virtual<108>(impl__GetPane_CPaneFrameWnd__UEBAPEAVCWnd__XZ)(pThis));
    if (pPane == nullptr) return;
    CRuntimeClass* pBasePane = impl__GetThisClass_CBasePane__SAPEAUCRuntimeClass__XZ();
    if (pBasePane == nullptr ||
        !impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(pPane, pBasePane)) {
        return;
    }
    const CBasePane* pBase = static_cast<const CBasePane*>(pPane);
    if ((pBase->m_dwControlBarStyle & autoRollupStyle) != 0) {
        impl__SetRollUpTimer_CPaneFrameWnd__IEAAXXZ(pThis);
    }
}

// Symbol: ?OnSettingChange@CPaneFrameWnd@@IEAAXIPEB_W@Z
extern "C" void MS_ABI impl__OnSettingChange_CPaneFrameWnd__IEAAXIPEB_W_Z(
    void* pThis, UINT flags, const wchar_t* section) {
    if (pThis) static_cast<CPaneFrameWnd*>(pThis)->OnSettingChange(flags, section);
}

void CPaneFrameWnd::OnSettingChange(UINT, const wchar_t*) {
    Default();
    const int previousHeight = CaptionHeight(*this);
    RefreshCaptionHeight(*this);
    if (m_hWnd && CaptionHeight(*this) != previousHeight) {
        ::SetWindowPos(m_hWnd, nullptr, 0, 0, 0, 0,
            SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_FRAMECHANGED);
        impl__ArrangeCaptionButtons_CPaneFrameWnd__IEAAXXZ(this);
    }
}

// Symbol: ?OnSize@CPaneFrameWnd@@IEAAXIHH@Z
extern "C" void MS_ABI impl__OnSize_CPaneFrameWnd__IEAAXIHH_Z(
    void* pThis, unsigned int type, int width, int height) {
    if (pThis) static_cast<CPaneFrameWnd*>(pThis)->OnSize(type, width, height);
}

void CPaneFrameWnd::OnSize(UINT type, int width, int height) {
    Default();
    if (type == SIZE_MINIMIZED) return;
    impl__ArrangeCaptionButtons_CPaneFrameWnd__IEAAXXZ(this);
    if (auto* pane = HostedPane(*this); pane && ::GetParent(pane->m_hWnd) == m_hWnd) {
        ::SetWindowPos(pane->m_hWnd, nullptr, 0, 0, width, height, SWP_NOZORDER | SWP_NOACTIVATE);
        if (pane->IsKindOf(RUNTIME_CLASS(CBasePane))) static_cast<CBasePane*>(pane)->RecalcLayout();
    }
}

// Symbol: ?OnSizing@CPaneFrameWnd@@IEAAXIPEAUtagRECT@@@Z
// Retail mfc140.dll (ANSI twin) entry RVA 0xb0790 first calls CWnd::Default(),
// then returns early when the rolled-up state flag (+0xf8) is nonzero. On the
// remaining resize paths it checks whether the proposed edge/size changed,
// resolves the hosted pane (+0x148), and returns unless it is a CMFCToolBar.
// For an applicable toolbar resize it subtracts the border (vtable +0x388) and
// caption height (+0x114), asks toolbar virtuals +0x558 and +0x420 to reflow,
// and adjusts lpRect to the reported size; later layout/window-position work
// also follows. The mfc140u symbol map did not resolve this export.
// Partial implementation: the Default() call is reproduced; the +0xf8 gate
// and resize constraint are omitted because the hosted-pane, caption-height,
// and toolbar virtual state are not modelled. OpenMFC also returns for null
// pThis instead of retail's unconditional dereference.
extern "C" void MS_ABI impl__OnSizing_CPaneFrameWnd__IEAAXIPEAUtagRECT___Z(
    void* pThis, unsigned int /*nSide*/, RECT* /*lpRect*/) {
    if (pThis == nullptr) return;
    impl__Default_CWnd__IEAA_JXZ(AsCwnd(pThis));
}

// Symbol: ?OnTimer@CPaneFrameWnd@@IEAAX_K@Z
// mfc140u 0xb0c80 sends docking ticks to the manager and checks roll-up on the other timer.
extern "C" void MS_ABI impl__OnTimer_CPaneFrameWnd__IEAAX_K_Z(
    void* pThis, UINT_PTR timer) {
    if (pThis) static_cast<CPaneFrameWnd*>(pThis)->OnTimer(timer);
}

void CPaneFrameWnd::OnTimer(UINT_PTR timer) {
    const HWND window = m_hWnd;
    if (timer == dockingTimer) {
        CGlobalUtils utils;
        if (auto* manager = utils.GetDockingManager(this))
            openmfc::detail::Virtual<17>(impl__OnMoveMiniFrame_CDockingManager__UEAAHPEAVCWnd___Z)(manager, this);
        return;
    }
    if (timer == rollupTimer) openmfc::detail::Virtual<146>(impl__OnCheckRollState_CPaneFrameWnd__MEAAXXZ)(this);
    if (CWnd::FromHandlePermanent(window) == this) Default();
}

// Symbol: ?OnTrackCaptionButtons@CPaneFrameWnd@@MEAAXVCPoint@@@Z
extern "C" void MS_ABI impl__OnTrackCaptionButtons_CPaneFrameWnd__MEAAXVCPoint___Z(
    void* pThis, CPoint point) {
    if (!pThis) return;
    const auto* button = HitCaptionButton(pThis, point);
    TrackCaptionButton(pThis, button && button->m_bEnabled ? button->m_nHit : 0);
}

// Symbol: ?OnUpdateToolTips@CPaneFrameWnd@@IEAA_J_K_J@Z
extern "C" LRESULT MS_ABI impl__OnUpdateToolTips_CPaneFrameWnd__IEAA_J_K_J_Z(
    void* pThis, WPARAM types, LPARAM param) {
    return pThis ? static_cast<CPaneFrameWnd*>(pThis)->OnUpdateToolTips(types, param) : 0;
}

LRESULT CPaneFrameWnd::OnUpdateToolTips(WPARAM types, LPARAM) {
    if (types & kMiniFrameTooltipType) {
        DeleteCaptionTooltip(this);
        CreateCaptionTooltip(*this);
        impl__UpdateTooltips_CPaneFrameWnd__IEAAXXZ(this);
    }
    return 0;
}

// Symbol: ?OnWindowPosChanging@CPaneFrameWnd@@IEAAXPEAUtagWINDOWPOS@@@Z
// Retail (0xb0f80), transcribed in full:
//     lpwndpos->flags |= SWP_NOACTIVATE;
//     if (!(lpwndpos->flags & SWP_NOMOVE)) {
//         CRect rectWindow; ::GetWindowRect(m_hWnd, &rectWindow);
//         CRect rect(0,0,0,0);
//         if (lpwndpos->flags & SWP_NOSIZE)
//             ::SetRect(&rect, lpwndpos->x, lpwndpos->y,
//                       lpwndpos->x + rectWindow.Width(),
//                       lpwndpos->y + rectWindow.Height());
//         else
//             ::SetRect(&rect, lpwndpos->x, lpwndpos->y,
//                       lpwndpos->x + lpwndpos->cx, lpwndpos->y + lpwndpos->cy);
//         int n = CaptionHeight(*this);      // vtable 0x2f0 -> 0x92350, `return m_nCaptionHeight;`
//         CRect rectDelta(n, n, n, n);
//         afxGlobalUtils.AdjustRectToWorkArea(rect, &rectDelta);
//         lpwndpos->x = rect.left; lpwndpos->y = rect.top;
//     }
//     CWnd::Default();
extern "C" void MS_ABI impl__OnWindowPosChanging_CPaneFrameWnd__IEAAXPEAUtagWINDOWPOS___Z(
    void* pThis, WINDOWPOS* lpwndpos) {
    if (pThis == nullptr) return;
    if (lpwndpos != nullptr) {
        lpwndpos->flags |= SWP_NOACTIVATE;
        if ((lpwndpos->flags & SWP_NOMOVE) == 0) {
            HWND hwnd = HwndOf(pThis);
            RECT wr = {};
            if (hwnd) ::GetWindowRect(hwnd, &wr);
            CRect rect(0, 0, 0, 0);
            if ((lpwndpos->flags & SWP_NOSIZE) != 0) {
                rect.SetRect(lpwndpos->x, lpwndpos->y,
                             lpwndpos->x + (wr.right - wr.left),
                             lpwndpos->y + (wr.bottom - wr.top));
            } else {
                rect.SetRect(lpwndpos->x, lpwndpos->y,
                             lpwndpos->x + lpwndpos->cx, lpwndpos->y + lpwndpos->cy);
            }
            const int captionHeight = CaptionHeight(*static_cast<CPaneFrameWnd*>(pThis));
            CRect rectDelta(captionHeight, captionHeight, captionHeight, captionHeight);
            impl__AdjustRectToWorkArea_CGlobalUtils__QEAAXAEAVCRect__PEAV2__Z(
                impl__afxGlobalUtils__3VCGlobalUtils__A, &rect, &rectDelta);
            lpwndpos->x = rect.left;
            lpwndpos->y = rect.top;
        }
    }
    impl__Default_CWnd__IEAA_JXZ(AsCwnd(pThis));
}

// Symbol: ?PaneFromPoint@CPaneFrameWnd@@UEAAPEAVCBasePane@@VCPoint@@HH@Z
// Retail (0xb36c0), transcribed in full.  nSensitivity is never read:
//     CWnd* p = CWnd::FromHandlePermanent(m_hwndPane /*0x148*/);
//     if (!p || !p->IsKindOf(RUNTIME_CLASS(CPane))) return NULL;
//     CRect rect; ::GetWindowRect(p->m_hWnd, &rect);
//     if (!::PtInRect(&rect, point)) return NULL;
//     if (::IsWindowVisible(p->m_hWnd)) return p;
//     return bCheckVisibility ? NULL : p;
// GetPane() is retail's own FromHandlePermanent(m_hwndPane) (0xaf900) and
// stands in for the 0x148 lookup.
// Deviation: the RUNTIME_CLASS(CPane) filter is relaxed to CBasePane, because
// OpenMFC has a CBasePane RTTI thunk but no CPane one.
extern "C" void* MS_ABI impl__PaneFromPoint_CPaneFrameWnd__UEAAPEAVCBasePane__VCPoint__HH_Z(
    void* pThis, CPoint point, int /*nSensitivity*/, int bCheckVisibility) {
    if (pThis == nullptr) return nullptr;
    CWnd* pPane = reinterpret_cast<CWnd*>(
        openmfc::detail::Virtual<108>(impl__GetPane_CPaneFrameWnd__UEBAPEAVCWnd__XZ)(pThis));
    if (pPane == nullptr) return nullptr;
    HWND hPane = pPane->GetSafeHwnd();
    if (hPane == nullptr) return nullptr;
    CRuntimeClass* pBasePane = impl__GetThisClass_CBasePane__SAPEAUCRuntimeClass__XZ();
    if (pBasePane == nullptr ||
        !impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(pPane, pBasePane)) {
        return nullptr;
    }
    RECT rect = {};
    ::GetWindowRect(hPane, &rect);
    POINT pt = {point.x, point.y};
    if (!::PtInRect(&rect, pt)) return nullptr;
    if (::IsWindowVisible(hPane)) return pPane;
    return bCheckVisibility ? nullptr : pPane;
}

// Symbol: ?PreCreateWindow@CPaneFrameWnd@@MEAAHAEAUtagCREATESTRUCTW@@@Z
// Retail 0xb1c80 -- the ANSI twin's
// ?PreCreateWindow@CPaneFrameWnd@@MEAAHAEAUtagCREATESTRUCTA@@@Z.  (The mangled
// name above has no entry of its own in mfc140_rva_symbols.json; slot 0xd8 of
// the CPaneFrameWnd vtable at .rdata VA 0x1802f5ad8 (mfc140.dll) points at entry RVA 0xb1c80.)
// Two instructions, transcribed in full:
//     btsl $8, cs.style      // cs.style |= MFS_SYNCACTIVE (0x100)
// (MFS_SYNCACTIVE is 0x100 in MFC's own afxwin.h but is not defined by any
// OpenMFC header, hence the literal below.  Retail's OnNcCreate, 0xb1c90, reads
// the same bit back out of the created window's style at 0xb1cb7.)
//     jmp  CWnd::PreCreateWindow(cs)          // 0x289ac0, tail jump
extern "C" int MS_ABI impl__PreCreateWindow_CPaneFrameWnd__MEAAHAEAUtagCREATESTRUCTW___Z(
    void* pThis, CREATESTRUCTW& cs) {
    if (pThis == nullptr) return FALSE;
    cs.style |= 0x100 /*MFS_SYNCACTIVE*/;
    return impl__PreCreateWindow_CWnd__UEAAHAEAUtagCREATESTRUCTW___Z(AsCwnd(pThis), cs);
}

// Symbol: ?PreTranslateMessage@CPaneFrameWnd@@UEAAHPEAUtagMSG@@@Z
extern "C" int MS_ABI impl__PreTranslateMessage_CPaneFrameWnd__UEAAHPEAUtagMSG___Z(
    void* pThis, MSG* message) {
    return pThis ? static_cast<CPaneFrameWnd*>(pThis)->CPaneFrameWnd::PreTranslateMessage(message) : FALSE;
}

BOOL CPaneFrameWnd::PreTranslateMessage(MSG* message) {
    if (!message) return FALSE;
    switch (message->message) {
    case WM_NCLBUTTONDOWN: case WM_NCLBUTTONUP:
    case WM_NCRBUTTONDOWN: case WM_NCRBUTTONUP:
    case WM_NCMBUTTONDOWN: case WM_NCMBUTTONUP:
    case WM_KEYDOWN: case WM_SYSKEYDOWN:
    case WM_MOUSEMOVE:
    case WM_LBUTTONDOWN: case WM_LBUTTONUP:
    case WM_RBUTTONDOWN: case WM_RBUTTONUP:
    case WM_MBUTTONDOWN: case WM_MBUTTONUP:
        RelayCaptionTooltip(this, *message);
        break;
    }
    return CWnd::PreTranslateMessage(message);
}

// Symbol: ?RecalcCaptionHeight@CPaneFrameWnd@@MEAAXXZ
extern "C" void MS_ABI impl__RecalcCaptionHeight_CPaneFrameWnd__MEAAXXZ(void* pThis) {
    if (pThis) static_cast<CPaneFrameWnd*>(pThis)->CPaneFrameWnd::RecalcCaptionHeight();
}

void CPaneFrameWnd::RecalcCaptionHeight() {
    const auto* manager = CMFCVisualManager::GetInstance();
    CSize extraBorder(0, 0);
    if (manager && openmfc::detail::sdk::HasClientVtable(manager))
        openmfc::detail::sdk::CallVirtual<CSize*>(manager,
            openmfc::detail::sdk::visualManager::GetCaptionButtonExtraBorder, &extraBorder);
    else if (manager)
        extraBorder = manager->GetCaptionButtonExtraBorder();
    const int extra = extraBorder.cy;
    m_nCaptionHeight = ::GetSystemMetrics(SM_CYSMCAPTION) + extra;
    m_sizeMinSize.SetSize(m_nCaptionHeight + 15, m_nCaptionHeight + 15);
}

// Symbol: ?RedrawAll@CPaneFrameWnd@@SAXXZ
// mfc140u 0xb3060 repaints every live mini-frame and its children.
extern "C" void MS_ABI impl__RedrawAll_CPaneFrameWnd__SAXXZ() {
    std::vector<HWND> frames;
    {
        std::lock_guard<std::mutex> lock(g_other6Mutex);
        for (const auto& item : g_other6State) {
            if (item.second.frameWindow) frames.push_back(item.second.frameWindow);
        }
    }
    constexpr UINT flags = RDW_INVALIDATE | RDW_ERASE | RDW_ALLCHILDREN | RDW_UPDATENOW | RDW_FRAME;
    for (HWND frame : frames) {
        if (CWnd::FromHandlePermanent(frame)) ::RedrawWindow(frame, nullptr, nullptr, flags);
    }
}

// Symbol: ?RedrawCaptionButton@CPaneFrameWnd@@IEAAXPEAVCMFCCaptionButton@@@Z
// Retail (0xb1a80), transcribed in full:
//     if (pButton == NULL) return;
//     m_rectRedraw /*0x168, 16 bytes*/ = pButton-><vtable +0x28>();  // its rect
//     ::SendMessage(m_hWnd, WM_NCPAINT, 0, 0);
//     ::SetRectEmpty(&m_rectRedraw);
//     ::UpdateWindow(m_hWnd);
// The redraw rectangle limits non-client painting to the requested button.
extern "C" void MS_ABI impl__RedrawCaptionButton_CPaneFrameWnd__IEAAXPEAVCMFCCaptionButton___Z(
    void* pThis, void* pButton) {
    if (pThis == nullptr || pButton == nullptr) return;
    HWND hwnd = HwndOf(pThis);
    if (hwnd == nullptr) return;
    const CRect bounds = static_cast<CMFCCaptionButton*>(pButton)->GetRect();
    if (bounds.IsRectEmpty()) return;
    {
        std::lock_guard<std::mutex> lock(g_other6Mutex);
        GetState(pThis).redrawRect = *static_cast<const RECT*>(bounds);
    }
    ::SendMessageW(hwnd, WM_NCPAINT, 0, 0);
    {
        std::lock_guard<std::mutex> lock(g_other6Mutex);
        if (auto* state = FindStatePtr(pThis)) ::SetRectEmpty(&state->redrawRect);
    }
    ::UpdateWindow(hwnd);
}

// Symbol: ?RemoveAllCaptionButtons@CPaneFrameWnd@@IEAAXXZ
extern "C" void MS_ABI impl__RemoveAllCaptionButtons_CPaneFrameWnd__IEAAXXZ(void* pThis) {
    if (!pThis) return;
    openmfc::detail::Virtual<144>(impl__StopCaptionButtonsTracking_CPaneFrameWnd__MEAAXXZ)(pThis);
    {
        std::lock_guard<std::mutex> lock(g_other6Mutex);
        auto& state = GetState(pThis);
        state.captionButtonsConfigured = true;
        state.rollupFlags = 0;
        state.captionButtons.clear();
    }
    impl__SetCaptionButtonsToolTips_CPaneFrameWnd__IEAAXXZ(pThis);
}

// Symbol: ?RemoveButton@CPaneFrameWnd@@IEAAXI@Z
extern "C" void MS_ABI impl__RemoveButton_CPaneFrameWnd__IEAAXI_Z(void* pThis, UINT id) {
    if (!pThis) return;
    openmfc::detail::Virtual<144>(impl__StopCaptionButtonsTracking_CPaneFrameWnd__MEAAXXZ)(pThis);
    {
        std::lock_guard<std::mutex> lock(g_other6Mutex);
        if (auto* state = FindStatePtr(pThis)) {
            auto& buttons = state->captionButtons;
            const auto item = std::find_if(buttons.begin(), buttons.end(),
                [id](const auto& button) { return button->m_nHit == id; });
            if (item != buttons.end()) buttons.erase(item);
        }
    }
    impl__ArrangeCaptionButtons_CPaneFrameWnd__IEAAXXZ(pThis);
}

// Symbol: ?RemoveNonValidPanes@CPaneFrameWnd@@UEAAXXZ
// Retail (0xb3c80), transcribed in full.  It decides whether the hosted pane is
// still usable and, if not, forgets it:
//     BOOL bValid = FALSE;
//     CWnd* p = HostedPane(*this);                              // vtable 0x360
//     if (p && p->IsKindOf(RUNTIME_CLASS(CWnd)) && ::IsWindow(p->m_hWnd)) {
//         if (p->GetDlgCtrlID() != -1) bValid = TRUE;   // 0x2a78b0
//         else {
//             CWnd* p2 = HostedPane(*this);
//             bValid = p2 && p2->IsKindOf(RUNTIME_CLASS(CBaseTabbedPane)) &&
//                      p2-><unexported CBaseTabbedPane virtual, +0x758>();
//         }
//     }
//     if (!bValid) m_hwndPane /*0x148*/ = NULL;
// Here "forget the pane" means both halves of this file's split model of retail
// 0x148: the side table's `paneHwnd` and the entry in g_framePanes that
// GetPane() actually reads.  Retail has a single pane handle, so its
// post-condition is GetPane() == NULL; this file's g_framePanes entry is a
// list, so only the pane that failed the test is dropped and GetPane() falls
// through to the next one when several were added.
// Deviations:
//   * the CBaseTabbedPane branch's unexported virtual (+0x758) cannot be
//     called, so a tabbed pane whose control id is -1 is KEPT rather than
//     dropped.  Retail drops it when that virtual returns 0; keeping it is the
//     conservative direction (dropping a still-live pane loses it).
//   * retail's IsKindOf(RUNTIME_CLASS(CWnd)) test on the pane is not emitted --
//     GetPane() already yields a CWnd* here -- so only the ::IsWindow test
//     guards the handle.
extern "C" void MS_ABI impl__RemoveNonValidPanes_CPaneFrameWnd__UEAAXXZ(void* pThis) {
    if (pThis == nullptr) return;
    CWnd* pPane = reinterpret_cast<CWnd*>(
        openmfc::detail::Virtual<108>(impl__GetPane_CPaneFrameWnd__UEBAPEAVCWnd__XZ)(pThis));
    BOOL bValid = FALSE;
    if (pPane != nullptr && pPane->GetSafeHwnd() != nullptr &&
        ::IsWindow(pPane->GetSafeHwnd())) {
        if (impl__GetDlgCtrlID_CWnd__QEBAHXZ(pPane) != -1) {
            bValid = TRUE;
        } else {
            CRuntimeClass* pTabbed = impl__GetThisClass_CBaseTabbedPane__SAPEAUCRuntimeClass__XZ();
            bValid = (pTabbed != nullptr &&
                      impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(pPane, pTabbed))
                         ? TRUE : FALSE;
        }
    }
    if (bValid) return;
    {
        std::lock_guard<std::mutex> lock(g_other6Mutex);
        GetState(pThis).paneHwnd = nullptr;
    }
    if (pPane != nullptr) {
        std::lock_guard<std::mutex> lock(g_wave2Mutex);
        RemovePane(g_framePanes[pThis], pPane);
    }
}

// Symbol: ?ReplaceButton@CPaneFrameWnd@@IEAAXII@Z
// Retail mfc140.dll (ANSI twin) entry RVA 0xb1690, transcribed in full:
//     for (POSITION p = m_lstCaptionButtons.GetHeadPosition() /*0x188*/; p;
//          p = <node pNext at +0>) {
//         CMFCCaptionButton* b = <node data at +0x10>;
//         if (b->m_nHit /*+0x20*/ == uiOldID) { b->m_nHit = uiNewID; return; }
//     }
extern "C" void MS_ABI impl__ReplaceButton_CPaneFrameWnd__IEAAXII_Z(
    void* pThis, unsigned int uiOldID, unsigned int uiNewID) {
    if (pThis == nullptr) return;
    std::lock_guard<std::mutex> lock(g_other6Mutex);
    PaneFrameState* state = FindStatePtr(pThis);
    if (state == nullptr) return;
    if (auto* button = FindCaptionButton(*state, uiOldID)) {
        button->m_nHit = uiNewID;
        if (state->hitButtonID == uiOldID) state->hitButtonID = uiNewID;
        if (state->hotButtonID == uiOldID) state->hotButtonID = uiNewID;
    }
}

// Symbol: ?ReplacePane@CPaneFrameWnd@@UEAAXPEAVCBasePane@@0@Z
// Retail (0xaf880), transcribed in full:
//     if (!pOldBar || !pNewBar || pOldBar == pNewBar) AfxThrowInvalidArgException();
//     AddRemovePaneFromGlobalList(pOldBar, FALSE);       // 0xaf740
//     if (m_hwndPane /*0x148*/ == pOldBar->m_hWnd) m_hwndPane = pNewBar->m_hWnd;
//     AddRemovePaneFromGlobalList(pNewBar, TRUE);
//     OnSetRollUpTimer();                                // vtable 0x3f8, tail jump
// Deviations, both documented:
//   * OpenMFC has no AfxThrowInvalidArgException thunk, so the bad-argument
//     case returns instead of throwing.
//   * this file models retail's single 0x148 pane handle two ways -- the side
//     table's `paneHwnd` and the g_framePanes list GetPane() reads -- so both
//     are updated: the handle is swapped when it matches, and pOldBar is
//     replaced by pNewBar in the list (which moves it to the list's tail).
//   * OnSetRollUpTimer is called directly rather than through the vtable, so a
//     further-derived override is not reached.
extern "C" void MS_ABI impl__ReplacePane_CPaneFrameWnd__UEAAXPEAVCBasePane__0_Z(
    void* pThis, void* pOldBar, void* pNewBar) {
    if (!pThis || !pOldBar || !pNewBar || pOldBar == pNewBar) return;
    openmfc::detail::ReplaceFloatingPaneRegistration(*static_cast<CPaneFrameWnd*>(pThis),
        *static_cast<CBasePane*>(pOldBar), *static_cast<CBasePane*>(pNewBar));
    openmfc::detail::Virtual<127>(impl__OnSetRollUpTimer_CPaneFrameWnd__UEAAXXZ)(pThis);
}

void openmfc::detail::ReplaceFloatingPaneRegistration(
    CPaneFrameWnd& frame, CBasePane& oldPane, CBasePane& newPane) {
    impl__AddRemovePaneFromGlobalList_CPaneFrameWnd__SAHPEAVCBasePane__H_Z(&oldPane, FALSE);
    const HWND hOld = oldPane.GetSafeHwnd();
    const HWND hNew = newPane.GetSafeHwnd();
    {
        std::lock_guard<std::mutex> lock(g_other6Mutex);
        PaneFrameState& st = GetState(&frame);
        if (st.paneHwnd == hOld) st.paneHwnd = hNew;
    }
    {
        std::lock_guard<std::mutex> lock(g_wave2Mutex);
        PaneState& state = g_framePanes[&frame];
        RemovePane(state, &oldPane);
        AddUniquePane(state, &newPane);
    }
    impl__AddRemovePaneFromGlobalList_CPaneFrameWnd__SAHPEAVCBasePane__H_Z(&newPane, TRUE);
}

// The pane remembers the frame's bounds and the cursor position within itself,
// so that it can float at the same place again.
// Symbol: ?SaveRecentFloatingState@CPaneFrameWnd@@MEAAXXZ
extern "C" void MS_ABI impl__SaveRecentFloatingState_CPaneFrameWnd__MEAAXXZ(void* pThis) {
    auto* frame = static_cast<CPaneFrameWnd*>(pThis);
    RECT bounds{};
    if (!frame || !::GetWindowRect(frame->m_hWnd, &bounds)) return;
    {
        std::lock_guard<std::mutex> lock(g_wave2Mutex);
        g_framePanes[pThis].recentRect = CRect(bounds);
    }
    {
        std::lock_guard<std::mutex> lock(g_other6Mutex);
        GetState(frame).recentFloatingRect = bounds;
    }
    FrameMembers::RecentFloatingRect(*frame) = bounds;
    if (auto* pane = EmbeddedPane(frame)) {
        pane->m_recentDockInfo.m_layout.m_rectRecentFloatingRect = bounds;
        POINT cursor{};
        ::GetCursorPos(&cursor);
        ::ScreenToClient(pane->m_hWnd, &cursor);
        pane->m_ptClientHotSpot = CPoint(cursor);
    }
}

// Symbol: ?SaveState@CPaneFrameWnd@@UEAAHPEB_WI@Z
// Retail mfc140.dll ANSI-twin entry RVA 0xb2c40; the Unicode spelling has no
// resolved RVA in the symbol map. It resolves the hosted pane at +0x148, returns
// TRUE when no CBasePane is found, and otherwise dispatches its vtable +0x470
// SaveState(profile, uiID, UINT(-1)). Use the real C ABI thunks for the modeled
// CMFCToolBar, CDockablePaneAdapter, and CPane paths (CPane covers
// CDockablePane's forwarding body); other CBasePane instances use their base
// thunk. Deviation: this explicit type routing does not cover every derived
// override. CBaseTabbedPane has a source thunk, but that thunk is itself a
// documented stub, so the CPane path is used as the available fallback for
// CPane-derived types.
extern "C" int MS_ABI impl__SaveState_CPaneFrameWnd__UEAAHPEB_WI_Z(
    void* pThis, const wchar_t* lpszProfileName, unsigned int uiID) {
    if (pThis == nullptr) return FALSE;
    HWND paneHwnd = nullptr;
    {
        std::lock_guard<std::mutex> lock(g_other6Mutex);
        const PaneFrameState* state = FindStatePtr(pThis);
        if (state != nullptr) paneHwnd = state->paneHwnd;
    }
    CWnd* pPane = impl__FromHandlePermanent_CWnd__SAPEAV1_PEAUHWND_____Z(paneHwnd);
    if (pPane == nullptr) return TRUE;
    CRuntimeClass* pBaseClass = impl__GetThisClass_CBasePane__SAPEAUCRuntimeClass__XZ();
    if (pBaseClass == nullptr ||
        !impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(pPane, pBaseClass)) {
        return TRUE;
    }

    const int nIndex = static_cast<int>(uiID);
    const unsigned int paneUIID = static_cast<unsigned int>(-1);
    if (sdk::HasClientVtable(pPane))
        return sdk::CallVirtual<BOOL>(pPane, sdk::pane::SaveState, lpszProfileName, nIndex, paneUIID);
    CRuntimeClass* pToolbarClass = impl__GetThisClass_CMFCToolBar__SAPEAUCRuntimeClass__XZ();
    if (pToolbarClass != nullptr &&
        impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(pPane, pToolbarClass)) {
        return openmfc::detail::Virtual<142>(impl__SaveState_CMFCToolBar__UEAAHPEB_WHI_Z)(
            static_cast<CMFCToolBar*>(pPane), lpszProfileName, nIndex, paneUIID);
    }
    CRuntimeClass* pAdapterClass = impl__GetThisClass_CDockablePaneAdapter__SAPEAUCRuntimeClass__XZ();
    if (pAdapterClass != nullptr &&
        impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(pPane, pAdapterClass)) {
        return openmfc::detail::Virtual<142>(impl__SaveState_CDockablePaneAdapter__UEAAHPEB_WHI_Z)(
            pPane, lpszProfileName, nIndex, paneUIID);
    }
    CRuntimeClass* pPaneClass = impl__GetThisClass_CPane__SAPEAUCRuntimeClass__XZ();
    if (pPaneClass != nullptr &&
        impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(pPane, pPaneClass)) {
        return openmfc::detail::Virtual<142>(impl__SaveState_CPane__UEAAHPEB_WHI_Z)(
            static_cast<CPane*>(pPane), lpszProfileName, nIndex, paneUIID);
    }
    return openmfc::detail::Virtual<142>(impl__SaveState_CBasePane__UEAAHPEB_WHI_Z)(
        static_cast<CBasePane*>(pPane), lpszProfileName, nIndex, paneUIID);
}

extern "C" void* impl__m_pParentWndForSerialize_CPaneFrameWnd__1PEAVCFrameWnd__EA;

// Symbol: ?Serialize@CPaneFrameWnd@@UEAAXAEAVCArchive@@@Z
extern "C" void MS_ABI impl__Serialize_CPaneFrameWnd__UEAAXAEAVCArchive___Z(
    CPaneFrameWnd* frame, CArchive& archive) {
    if (frame) frame->CPaneFrameWnd::Serialize(archive);
}

void CPaneFrameWnd::Serialize(CArchive& archive) {
    DWORD style = 0;
    RECT bounds{};
    BOOL visible = FALSE;
    UINT paneId = 0;
    DWORD buttons = 0;
    BOOL pinned = FALSE;
    if (archive.IsStoring()) {
        style = static_cast<DWORD>(::GetWindowLongPtrW(m_hWnd, GWL_STYLE));
        ::GetWindowRect(m_hWnd, &bounds);
        visible = ::IsWindowVisible(m_hWnd);
        if (auto* pane = HostedPane(*this)) paneId = static_cast<UINT>(impl__GetDlgCtrlID_CWnd__QEBAHXZ(pane));
        {
            std::lock_guard<std::mutex> lock(g_other6Mutex);
            if (const auto* state = FindStatePtr(this)) {
                if (state->rolledUp && state->heightBeforeRollUp)
                    bounds.bottom = bounds.top + static_cast<LONG>(state->heightBeforeRollUp);
                buttons = static_cast<DWORD>(state->rollupFlags);
                pinned = state->pinned;
            }
        }
        archive << style;
        archive.Write(&bounds, sizeof(bounds));
        archive << visible << paneId << buttons << pinned;
        return;
    }

    archive >> style;
    archive.EnsureRead(&bounds, sizeof(bounds));
    archive >> visible >> paneId >> buttons >> pinned;
    auto* owner = static_cast<CFrameWnd*>(impl__m_pParentWndForSerialize_CPaneFrameWnd__1PEAVCFrameWnd__EA);
    if (!owner || !owner->m_hWnd || !Create(L"", style & ~static_cast<DWORD>(WS_VISIBLE), bounds, owner, nullptr))
        AfxThrowArchiveException(CArchiveException::generic, archive.m_strFileName.GetString());
    std::lock_guard<std::mutex> lock(g_other6Mutex);
    auto& state = GetState(this);
    state.restoredEmbeddedBarID = paneId;
    state.captionButtonsConfigured = true;
    state.rollupFlags = static_cast<int>(buttons);
    state.pinned = pinned != FALSE;
    state.restoredFrameVisible = visible != FALSE;
}

// Symbol: ?SetCaptionButtons@CPaneFrameWnd@@UEAAXK@Z
// Retail mfc140.dll ANSI twin entry RVA 0xb13f0, transcribed in full:
//     RemoveAllCaptionButtons();                        // 0xb1810
//     if (dwButtons & 2) {
//         CWnd* p = HostedPane(*this);                          // vtable 0x360
//         if (p && p->IsKindOf(RUNTIME_CLASS(CBasePane) /*descriptor VA 0x1802da490, mfc140.dll*/) &&
//             p-><vtable +0x3a0>())
//             AddButton(0x14);                          // vtable 0x470
//     }
//     if (dwButtons & 1)    AddButton(9);
//     if (dwButtons & 4)    AddButton(8);
//     if (dwButtons & 0x10) AddButton(0x19);            // the menu button
//     m_dwCaptionButtons /*0x12c*/ = dwButtons;
//     SetCaptionButtonsToolTips();                      // entry RVA 0xb4300 (mfc140.dll)
//     ArrangeCaptionButtons();                          // entry RVA 0xb13d0 (mfc140u.dll)
//     ::SendMessage(m_hWnd, WM_NCPAINT, 0, 0);          // mfc140.dll USER32 import slot VA 0x1802c5378, tail jump
extern "C" void MS_ABI impl__SetCaptionButtons_CPaneFrameWnd__UEAAXK_Z(
    void* pThis, unsigned long dwButtons) {
    if (pThis == nullptr) return;
    impl__RemoveAllCaptionButtons_CPaneFrameWnd__IEAAXXZ(pThis);
    if ((dwButtons & 0x2) != 0) {
        auto* pane = HostedPane(*static_cast<CPaneFrameWnd*>(pThis));
        if (pane && pane->IsKindOf(RUNTIME_CLASS(CBasePane)) && CanClosePane(*static_cast<CBasePane*>(pane)))
            openmfc::detail::Virtual<142>(impl__AddButton_CPaneFrameWnd__MEAAXI_Z)(pThis, HTCLOSE);
    }
    if ((dwButtons & 0x1) != 0)  openmfc::detail::Virtual<142>(impl__AddButton_CPaneFrameWnd__MEAAXI_Z)(pThis, 9);
    if ((dwButtons & 0x4) != 0)  openmfc::detail::Virtual<142>(impl__AddButton_CPaneFrameWnd__MEAAXI_Z)(pThis, 8);
    if ((dwButtons & 0x10) != 0) openmfc::detail::Virtual<142>(impl__AddButton_CPaneFrameWnd__MEAAXI_Z)(pThis, kToolbarOptionsHit);
    {
        std::lock_guard<std::mutex> lock(g_other6Mutex);
        GetState(pThis).rollupFlags = static_cast<int>(dwButtons);
    }
    impl__ArrangeCaptionButtons_CPaneFrameWnd__IEAAXXZ(pThis);
    HWND hwnd = HwndOf(pThis);
    if (hwnd) ::SendMessage(hwnd, WM_NCPAINT, 0, 0);
}

// Symbol: ?SetCaptionButtonsToolTips@CPaneFrameWnd@@IEAAXXZ
extern "C" void MS_ABI impl__SetCaptionButtonsToolTips_CPaneFrameWnd__IEAAXXZ(void* pThis) {
    const HWND tooltip = CaptionTooltipWindow(pThis);
    if (!tooltip) return;
    std::size_t count = 0;
    {
        std::lock_guard<std::mutex> lock(g_other6Mutex);
        const auto* state = FindStatePtr(pThis);
        if (!state) return;
        count = state->captionButtons.size();
    }
    TOOLINFOW tool{UINT(TTTOOLINFOW_V2_SIZE)};
    tool.hwnd = HwndOf(pThis);
    tool.lpszText = LPSTR_TEXTCALLBACKW;
    auto registered = static_cast<UINT_PTR>(::SendMessageW(tooltip, TTM_GETTOOLCOUNT, 0, 0));
    while (registered > count) {
        tool.uId = registered--;
        ::SendMessageW(tooltip, TTM_DELTOOLW, 0, reinterpret_cast<LPARAM>(&tool));
    }
    while (registered < count) {
        tool.uId = ++registered;
        if (!::SendMessageW(tooltip, TTM_ADDTOOLW, 0, reinterpret_cast<LPARAM>(&tool))) break;
    }
}

// Symbol: ?SetDockingTimer@CPaneFrameWnd@@QEAAXI@Z
// Retail (0xb2860), transcribed in full:
//     if (m_nDockTimerID /*0x120*/ != 0) KillDockingTimer();   // 0xb28b0
//     m_nDockTimerID = ::SetTimer(m_hWnd, 0xec04, nTimeOut, NULL);
// (0xec04 is the docking tick OnTimer above already dispatches on.)
extern "C" void MS_ABI impl__SetDockingTimer_CPaneFrameWnd__QEAAXI_Z(
    void* pThis, unsigned int nTimeOut) {
    if (pThis == nullptr) return;
    int id = 0;
    {
        std::lock_guard<std::mutex> lock(g_other6Mutex);
        id = GetState(pThis).dockTimerID;
    }
    if (id != 0) impl__KillDockingTimer_CPaneFrameWnd__QEAAXXZ(pThis);
    HWND hwnd = HwndOf(pThis);
    const UINT_PTR nNew = hwnd ? ::SetTimer(hwnd, dockingTimer, nTimeOut, nullptr) : 0;
    {
        std::lock_guard<std::mutex> lock(g_other6Mutex);
        GetState(pThis).dockTimerID = static_cast<int>(nNew);
    }
}

extern "C" CBasePane* MS_ABI impl__FindPaneByID_CDockingManager__UEAAPEAVCBasePane__IH_Z(
    CDockingManager*, UINT, int);

void openmfc::detail::FinishFloatingFrameRestore(CPaneFrameWnd& frame, bool show) {
    DWORD buttons = 0;
    {
        std::lock_guard<std::mutex> lock(g_other6Mutex);
        auto& state = GetState(&frame);
        buttons = static_cast<DWORD>(state.rollupFlags);
        show = show && state.restoredFrameVisible;
        state.delayShow = show;
    }
    openmfc::detail::Virtual<101>(impl__SetCaptionButtons_CPaneFrameWnd__UEAAXK_Z)(&frame, buttons);
    if (buttons & 1) openmfc::detail::Virtual<127>(impl__OnSetRollUpTimer_CPaneFrameWnd__UEAAXXZ)(&frame);
    if (auto* pane = HostedPane(frame)) {
        std::wstring caption(::GetWindowTextLengthW(pane->m_hWnd) + 1, L'\0');
        ::GetWindowTextW(pane->m_hWnd, caption.data(), static_cast<int>(caption.size()));
        frame.SetWindowTextW(caption.c_str());
        for (int size : {ICON_SMALL, ICON_BIG}) {
            const auto icon = ::SendMessageW(pane->m_hWnd, WM_GETICON, size, 0);
            ::SendMessageW(frame.m_hWnd, WM_SETICON, size, icon);
        }
    }
    AdjustFrameLayout(frame);
    ::ShowWindow(frame.m_hWnd, show ? SW_SHOWNOACTIVATE : SW_HIDE);
}

void openmfc::detail::ApplyDelayedMiniFrameVisibility(CPaneFrameWnd& frame, BOOL show) {
    {
        std::lock_guard<std::mutex> lock(g_other6Mutex);
        auto* state = FindStatePtr(&frame);
        if (!state || !std::exchange(state->delayShow, false)) return;
    }
    if (::IsWindow(frame.m_hWnd))
        ::ShowWindow(frame.m_hWnd, show ? SW_SHOWNOACTIVATE : SW_HIDE);
}

// Symbol: ?SetDockState@CPaneFrameWnd@@UEAAXPEAVCDockingManager@@@Z
extern "C" void MS_ABI impl__SetDockState_CPaneFrameWnd__UEAAXPEAVCDockingManager___Z(
    void* self, void* dockManager) {
    auto* frame = static_cast<CPaneFrameWnd*>(self);
    auto* manager = static_cast<CDockingManager*>(dockManager);
    if (!frame || !frame->m_hWnd || !manager) return;
    UINT id = 0;
    BOOL visible = FALSE;
    {
        std::lock_guard<std::mutex> lock(g_other6Mutex);
        if (const auto* state = FindStatePtr(frame)) {
            id = state->restoredEmbeddedBarID;
            visible = state->restoredFrameVisible;
        }
    }
    auto* pane = id && id != UINT(-1)
        ? openmfc::detail::Virtual<11>(impl__FindPaneByID_CDockingManager__UEAAPEAVCBasePane__IH_Z)(manager, id, TRUE) : nullptr;
    if (!pane || !pane->IsKindOf(RUNTIME_CLASS(CPane)) ||
        !openmfc::detail::RestorePaneInFloatingFrame(*static_cast<CPane*>(pane), *frame, *manager, visible)) {
        if (!HostedPane(*frame)) frame->DestroyWindow();
        return;
    }
    RECT client{};
    if (::GetClientRect(frame->m_hWnd, &client))
        ::SetWindowPos(pane->m_hWnd, nullptr, 0, 0, client.right, client.bottom, SWP_NOZORDER | SWP_NOACTIVATE);
    openmfc::detail::FinishFloatingFrameRestore(*frame, visible != FALSE);
}

// Symbol: ?SetPreDockState@CPaneFrameWnd@@UEAAHW4AFX_PREDOCK_STATE@@PEAVCBasePane@@W4AFX_DOCK_METHOD@@@Z
// The single-pane frame returns FALSE once it dispatches an accepted request.
extern "C" int MS_ABI impl__SetPreDockState_CPaneFrameWnd__UEAAHW4AFX_PREDOCK_STATE__PEAVCBasePane__W4AFX_DOCK_METHOD___Z(
    void* pThis, int request, void* bar, int method) {
    auto* frame = static_cast<CPaneFrameWnd*>(pThis);
    if (!frame || !frame->m_hWnd || (request != PreDockRegular && request != PreDockToTab)) return TRUE;
    auto* window = HostedPane(*frame);
    if (!window || !window->IsKindOf(RUNTIME_CLASS(CDockablePane))) return TRUE;
    auto* pane = static_cast<CDockablePane*>(window);
    auto* candidate = static_cast<CBasePane*>(bar);
    if (candidate && (candidate == pane || !candidate->IsKindOf(RUNTIME_CLASS(CDockablePane)) ||
            !::IsWindow(candidate->m_hWnd) ||
            openmfc::detail::Virtual<140>(impl__GetParentMiniFrame_CBasePane__UEBAPEAVCPaneFrameWnd__H_Z)(candidate, FALSE) ||
            (request == PreDockToTab && !candidate->CanBeAttached()))) return TRUE;
    CGlobalUtils utils;
    auto* manager = utils.GetDockingManager(frame);
    POINT point{};
    if (!manager || !::GetCursorPos(&point)) return TRUE;
    const auto drop = PreDockTarget(manager, CPoint(point), pane->m_dwEnabledAlignment,
        static_cast<CDockablePane*>(candidate), request);

    const bool wasDragging = openmfc::detail::EndPaneFrameDockDrag(*frame);
    if (auto* docked = DockPaneToDrop(*pane, drop, method)) {
        if (wasDragging && ::GetKeyState(VK_LBUTTON) < 0)
            openmfc::detail::Virtual<199>(impl__EnterDragMode_CPane__MEAAXH_Z)(docked, FALSE);
    }
    return FALSE;
}

// Symbol: ?SetRollUpTimer@CPaneFrameWnd@@IEAAXXZ
// Retail (0xaf5d0), transcribed in full:
//     if (m_nRollUpTimerID /*0x124*/ != 0) return;
//     m_nRollUpTimerID = ::SetTimer(m_hWnd, 0xec05, m_nRollTimeOut, NULL);
//     SetCaptionButtons(m_dwCaptionButtons /*0x12c*/ | 1);   // vtable 0x328
// (0xec05 is the roll-state tick OnTimer above dispatches on; the OR with 1 is
// what puts the roll-up pin into the caption-button mask.  Note retail does NOT
// store the OR-ed value itself -- SetCaptionButtons does that at its end.)
// Deviation: SetCaptionButtons is called directly rather than through the
// vtable, so a further-derived override is not reached.
extern "C" void MS_ABI impl__SetRollUpTimer_CPaneFrameWnd__IEAAXXZ(void* pThis) {
    if (pThis == nullptr) return;
    unsigned long dwButtons = 0;
    {
        std::lock_guard<std::mutex> lock(g_other6Mutex);
        PaneFrameState& st = GetState(pThis);
        if (st.rollupTimerID != 0) return;
        dwButtons = static_cast<unsigned long>(st.rollupFlags);
    }
    HWND hwnd = HwndOf(pThis);
    const UINT_PTR nNew =
        hwnd ? ::SetTimer(hwnd, rollupTimer, impl__m_nRollTimeOut_CPaneFrameWnd__2IA, nullptr) : 0;
    {
        std::lock_guard<std::mutex> lock(g_other6Mutex);
        GetState(pThis).rollupTimerID = static_cast<int>(nNew);
    }
    openmfc::detail::Virtual<101>(impl__SetCaptionButtons_CPaneFrameWnd__UEAAXK_Z)(pThis, dwButtons | 1UL);
}

// Symbol: ?ShowButton@CPaneFrameWnd@@IEAAXIH@Z
// The Boolean is copied into the hidden field by retail.
extern "C" void MS_ABI impl__ShowButton_CPaneFrameWnd__IEAAXIH_Z(void* pThis, UINT id, BOOL hidden) {
    if (!pThis) return;
    {
        std::lock_guard<std::mutex> lock(g_other6Mutex);
        const auto* state = FindStatePtr(pThis);
        auto* button = state ? FindCaptionButton(*state, id) : nullptr;
        if (!button) return;
        button->m_bHidden = hidden;
    }
    impl__ArrangeCaptionButtons_CPaneFrameWnd__IEAAXXZ(pThis);
    if (HWND window = HwndOf(pThis)) ::SendMessageW(window, WM_NCPAINT, 0, 0);
}

// Symbol: ?SizeToContent@CPaneFrameWnd@@UEAAXXZ
extern "C" void MS_ABI impl__SizeToContent_CPaneFrameWnd__UEAAXXZ(void* pThis) {
    if (pThis) static_cast<CPaneFrameWnd*>(pThis)->CPaneFrameWnd::SizeToContent();
}

void CPaneFrameWnd::SizeToContent() {
    const HWND window = m_hWnd;
    if (!window) return;
    auto* pane = EmbeddedPane(this);
    if (!pane) return;

    const CSize content = PaneFixedSize(*pane);
    RECT frame{}, client{};
    if (!::GetWindowRect(window, &frame) || !::GetClientRect(window, &client)) return;

    ::SetWindowPos(window, nullptr, 0, 0,
        content.cx + (frame.right - frame.left) - (client.right - client.left),
        content.cy + (frame.bottom - frame.top) - (client.bottom - client.top),
        SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE);
}
