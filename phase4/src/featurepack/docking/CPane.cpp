// CPane: the base class of all toolbars and docking panes.

#define OPENMFC_APPCORE_IMPL

#include "detail/CPaneFrameWndSupport.h"
#include "detail/DragFrameSupport.h"
#include "detail/FeaturePackDockSite.h"
#include "detail/MfccoreSupport.h"
#include "detail/MultiPaneFrameSupport.h"
#include "detail/PaneContainerLayout.h"
#include "detail/PaneContainers.h"
#include "detail/SettingsStore.h"
#include "detail/VirtualCall.h"

#include <algorithm>
#include <cstdlib>
#include <cstring>
#include <memory>
#include <mutex>
#include <optional>
#include <string>
#include <utility>

extern "C" {
extern unsigned int impl__AFX_WM_CHECKEMPTYMINIFRAME__3IA;
extern const unsigned char impl__wndTop_CWnd__2V1_B[];
extern std::int32_t impl__m_bCustomizeMode_CMFCToolBar__1HA;

void MS_ABI impl__AfxThrowInvalidArgException__YAXXZ();
void MS_ABI impl__OnDestroy_CWnd__IEAAXXZ(CWnd* window);
void MS_ABI impl__OnNcDestroy_CWnd__IEAAXXZ(CWnd* window);
void MS_ABI impl__GetWindowTextW_CWnd__QEBAXAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
    const CWnd* window, CString* text);

void* MS_ABI impl___0CRecentDockSiteInfo__QEAA_PEAVCPane___Z(void* info, void* pane);
void* MS_ABI impl___4CRecentDockSiteInfo__QEAAAEAV0_AEAV0__Z(void* info, void* source);
void MS_ABI impl___1CRecentDockSiteInfo__UEAA_XZ(void* info);

void MS_ABI impl__CopyState_CBasePane__UEAAXPEAV1__Z(CBasePane* pane, CBasePane* source);
int MS_ABI impl__LoadState_CBasePane__UEAAHPEB_WHI_Z(CBasePane* pane, const wchar_t* profile, int index, unsigned int id);
int MS_ABI impl__SaveState_CBasePane__UEAAHPEB_WHI_Z(CBasePane* pane, const wchar_t* profile, int index, unsigned int id);
void* MS_ABI impl__GetParentTabbedPane_CBasePane__QEBAPEAVCBaseTabbedPane__XZ(const CBasePane* pane);
void* MS_ABI impl__GetDefaultPaneDivider_CDockablePane__QEBAPEAVCPaneDivider__XZ(const CDockablePane* pane);
void MS_ABI impl__SetDefaultPaneDivider_CDockablePane__QEAAXPEAUHWND_____Z(CDockablePane* pane, HWND divider);
int MS_ABI impl__GetTabFromHwnd_CMFCBaseTabCtrl__UEBAHPEAUHWND_____Z(const CMFCBaseTabCtrl* tabs, HWND window);
int MS_ABI impl__FindRowIndex_CDockSite__QEAAHPEAVCDockingPanesRow___Z(void* site, void* row);

CString* MS_ABI impl__AFXGetRegPath__YA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__PEB_W0_Z(
    CString* result, const wchar_t* postfix, const wchar_t* profile);
CSettingsStore& MS_ABI impl__Create_CSettingsStoreSP__QEAAAEAVCSettingsStore__HH_Z(void* owner, int admin, int readOnly);

// Functions of this file that are used before their definition.
void MS_ABI impl__OnBeforeChangeParent_CPane__UEAAXPEAVCWnd__H_Z(CPane* pThis, CWnd* pWndNewParent, int bDelay);
void MS_ABI impl__OnAfterChangeParent_CPane__UEAAXPEAVCWnd___Z(CPane* pThis, CWnd* pWndOldParent);
void MS_ABI impl__UpdateVirtualRect_CPane__QEAAXXZ(CPane* pThis);
void MS_ABI impl__CalcRecentDockedRect_CPane__QEAAXXZ(CPane* pThis);
void MS_ABI impl__OnCancelMode_CPane__IEAAXXZ(CPane* pThis);
void MS_ABI impl__OnMouseMove_CPane__IEAAXIVCPoint___Z(CPane* pThis, unsigned int nFlags, void* point);
void MS_ABI impl__OnLButtonUp_CPane__IEAAXIVCPoint___Z(CPane* pThis, unsigned int nFlags, void* point);
}

namespace {
using openmfc::detail::Virtual;

// AFX_DOCK_METHOD, AFX_DOCK_TYPE and AFX_DOCK_TYPES of afxbasepane.h.
constexpr auto DM_UNKNOWN = static_cast<AFX_DOCK_METHOD>(0);
constexpr auto DM_MOUSE = static_cast<AFX_DOCK_METHOD>(1);
constexpr auto DM_DBL_CLICK = static_cast<AFX_DOCK_METHOD>(2);
constexpr auto DM_RECT = static_cast<AFX_DOCK_METHOD>(4);
constexpr auto DM_STANDARD = static_cast<AFX_DOCK_METHOD>(5);
constexpr int DT_IMMEDIATE = 1;
constexpr DWORD DT_DOCK_LAST = 1;

// The menu of a pane. Its commands are not commands of the program.
enum PaneCommand {
    commandFloat = -102,
    commandDock = -103,
    commandAutoHide = -104,
    commandHide = -105,
    commandTabbedDocument = -106
};

constexpr int gripperExtent = 7;

template<class Class> Class* As(CWnd* window) {
    return window && window->IsKindOf(RUNTIME_CLASS(Class)) ? static_cast<Class*>(window) : nullptr;
}

CWnd* PermanentWindow(HWND window) { return static_cast<CWnd*>(CWnd::FromHandlePermanent(window)); }

CDockSite* SiteOf(const CPane& pane) { return reinterpret_cast<CDockSite*>(pane.m_pParentDockBar); }
CDockingPanesRow* RowOf(const CPane& pane) { return reinterpret_cast<CDockingPanesRow*>(pane.m_pDockBarRow); }

// Exported functions receive points and sizes by value, packed into a pointer.
template<class Pair> Pair Unpack(void* packed) {
    Pair value;
    static_assert(sizeof value == sizeof packed);
    std::memcpy(&value, &packed, sizeof value);
    return value;
}

void* Pack(CPoint point) {
    void* packed;
    std::memcpy(&packed, &point, sizeof packed);
    return packed;
}

POINT* Points(RECT& rect) { return reinterpret_cast<POINT*>(&rect); }

CRect WindowBounds(HWND window) {
    RECT bounds{};
    ::GetWindowRect(window, &bounds);
    return CRect(bounds);
}

// The place of a pane in its parent.
CRect BoundsInParent(const CPane& pane) {
    RECT bounds{};
    ::GetWindowRect(pane.m_hWnd, &bounds);
    ::MapWindowPoints(nullptr, ::GetParent(pane.m_hWnd), Points(bounds), 2);
    return CRect(bounds);
}

bool DocksImmediately(const CPane& pane) { return (pane.GetDockingMode() & DT_IMMEDIATE) != 0; }

void EndDragging(CPane& pane) {
    const POINT hot = pane.m_dragFrameImpl.m_layout.m_ptHot;
    impl__ResetState_CMFCDragFrameImpl__QEAAXXZ(&pane.m_dragFrameImpl);
    pane.m_dragFrameImpl.m_layout.m_ptHot = hot;
    // The capture handler of the pane must find the drag finished.
    pane.m_bCaptured = FALSE;
    if (::GetCapture() == pane.m_hWnd) ::ReleaseCapture();
    pane.SetDragMode(FALSE);
}

// The pane at its present place with the size it would like to have.
void SetVirtualBounds(CPane& pane, CSize size) {
    const CRect bounds = BoundsInParent(pane);
    pane.m_rectVirtual.SetRect(bounds.left, bounds.top, bounds.left + size.cx, bounds.top + size.cy);
}

bool ReparentPane(HWND pane, HWND parent) {
    if (::GetParent(pane) == parent) return true;
    ::SetLastError(ERROR_SUCCESS);
    return ::SetParent(pane, parent) != nullptr || ::GetLastError() == ERROR_SUCCESS;
}

void ForgetFloatingFrame(CPane& pane) {
    std::lock_guard<std::mutex> lock(g_paneCoreStateMutex_Mfccore);
    const auto entry = g_paneCoreState_Mfccore.find(&pane);
    if (entry == g_paneCoreState_Mfccore.end()) return;
    entry->second.floatingFrame = nullptr;
    entry->second.floatRestore.reset();
}

constexpr LPCWSTR idValue = L"ID", floatingRectValue = L"RectRecentFloat", dockedRectValue = L"RectRecentDocked",
    alignmentValue = L"RecentFrameAlignment", rowValue = L"RecentRowIndex", floatingValue = L"IsFloating",
    widthValue = L"MRUWidth", pinValue = L"PinState";

// Strings of afxribbonres.h.
constexpr UINT textFloating = 17039, textDocking = 17040, textAutoHide = 17041, textHide = 17042,
    textTabbedDocument = 17088;

CDockingManager* PaneDockingManager(const CPane& pane, CFrameWnd*& owner) {
    CGlobalUtils utils;
    auto* site = pane.GetDockSiteFrameWnd();
    auto* manager = utils.GetDockingManager(site);
    owner = pane.GetParentFrame();
    if (!manager) manager = utils.GetDockingManager(owner);
    if (manager) {
        if (const auto* state = FindDockingState(manager); state && state->parentFrame)
            owner = state->parentFrame;
    }
    return manager;
}

// The section of the application's settings with the state of a pane.
CString StateSection(const CPane& pane, LPCWSTR profile, int index, UINT id) {
    CString path;
    path.~CString();
    impl__AFXGetRegPath__YA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__PEB_W0_Z(
        &path, L"Panes", profile);
    if (index == -1) index = pane.GetDlgCtrlID();
    CString section;
    if (id == UINT(-1)) section.Format(L"%sPane-%d", path.GetString(), index);
    else section.Format(L"%sPane-%d%x", path.GetString(), index, id);
    return section;
}

// Has the layout of CSettingsStoreSP.
struct StoreOwner {
    CSettingsStore* store = nullptr;
    DWORD_PTR userData = 0;

    ~StoreOwner() { delete store; }
    CSettingsStore& Create(BOOL readOnly) {
        return impl__Create_CSettingsStoreSP__QEAAAEAVCSettingsStore__HH_Z(this, FALSE, readOnly);
    }
};
}

// Symbol: ?CreateObject@CPane@@SAPEAVCObject@@XZ
extern "C" CObject* MS_ABI impl__CreateObject_CPane__SAPEAVCObject__XZ() {
    return new CPane();
}
// Symbol: ?GetRuntimeClass@CPane@@UEBAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetRuntimeClass_CPane__UEBAPEAUCRuntimeClass__XZ(const CPane*) {
    return CPane::GetThisClass();
}
// Symbol: ?GetThisClass@CPane@@SAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CPane__SAPEAUCRuntimeClass__XZ() {
    return CPane::GetThisClass();
}
// Symbol: ?Create@CPane@@UEAAHPEB_WKAEBUtagRECT@@PEAVCWnd@@IKPEAUCCreateContext@@@Z
extern "C" int MS_ABI impl__Create_CPane__UEAAHPEB_WKAEBUtagRECT__PEAVCWnd__IKPEAUCCreateContext___Z(
    CPane* pThis, const wchar_t* lpszClassName, unsigned long dwStyle, const RECT& rect,
    CWnd* pParentWnd, unsigned int nID, unsigned long dwControlBarStyle, CCreateContext* pContext) {
    return pThis->CPane::CreateEx(0, lpszClassName, dwStyle, rect, pParentWnd, nID, dwControlBarStyle, pContext);
}
// Symbol: ?CreateEx@CPane@@UEAAHKPEB_WKAEBUtagRECT@@PEAVCWnd@@IKPEAUCCreateContext@@@Z
extern "C" int MS_ABI impl__CreateEx_CPane__UEAAHKPEB_WKAEBUtagRECT__PEAVCWnd__IKPEAUCCreateContext___Z(
    CPane* pThis, unsigned long dwStyleEx, const wchar_t* lpszClassName, unsigned long dwStyle, const RECT& rect,
    CWnd* pParentWnd, unsigned int nID, unsigned long cbStyle, CCreateContext* pContext) {
    if (!pParentWnd) impl__AfxThrowInvalidArgException__YAXXZ();
    CString windowClass(lpszClassName);
    if (!lpszClassName) windowClass = openmfc::detail::mfccore::RegisterWindowClass(L"Afx:ControlBar");
    {
        // The docking manager restores this position.
        std::lock_guard<std::mutex> lock(g_paneCoreStateMutex_Mfccore);
        g_paneCoreState_Mfccore[pThis].recentRect = CRect(rect);
    }
    if (!pThis->CBasePane::CreateEx(dwStyleEx, windowClass, nullptr, dwStyle | WS_CLIPSIBLINGS | WS_CLIPCHILDREN, rect,
                                    pParentWnd, nID, cbStyle, pContext))
        return FALSE;
    pThis->m_nID = nID;
    const CRect bounds = WindowBounds(pThis->m_hWnd);
    if (!bounds.IsRectEmpty())
        pThis->m_recentDockInfo.m_layout.m_rectRecentFloatingRect = *static_cast<const RECT*>(bounds);
    impl__UpdateVirtualRect_CPane__QEAAXXZ(pThis);
    return TRUE;
}

namespace {
bool IsLiveSite(const CDockingManager* manager, const CDockSite* site) {
    const auto* state = FindDockingState(manager);
    return state && std::any_of(state->dockSites.begin(), state->dockSites.end(),
                                [site](const auto& entry) { return entry.site == site; });
}

// Resizable panes have dividers instead of rows in a dock site.
BOOL DockResizablePane(CDockablePane& pane, CBasePane* target, const RECT* bounds, int method) {
    if (target == &pane || method == DM_DBL_CLICK) return pane.DockToRecentPosition();
    if (!target || !pane.CanBeDocked(target)) return FALSE;
    auto* site = As<CDockSite>(target);
    return site && pane.DockToFrameWindow(site->GetCurrentAlignment(), bounds, DT_DOCK_LAST, nullptr, -1, FALSE);
}
}

namespace {
// With another method the pane only becomes a child of the site.
}

// Symbol: ?Dock@CPane@@MEAAHPEAVCBasePane@@PEBUtagRECT@@W4AFX_DOCK_METHOD@@@Z
extern "C" int MS_ABI impl__Dock_CPane__MEAAHPEAVCBasePane__PEBUtagRECT__W4AFX_DOCK_METHOD___Z(
    CPane* pThis, CBasePane* pTargetBar, const RECT* lpRect, int dockMethod) {
    if (!pThis->m_hWnd) return FALSE;
    if (auto* dockable = As<CDockablePane>(pThis)) return DockResizablePane(*dockable, pTargetBar, lpRect, dockMethod);
    if (!pTargetBar) return FALSE;
    if (pTargetBar != pThis && (!pThis->CanBeDocked(pTargetBar) || !pTargetBar->CanAcceptPane(pThis))) return FALSE;

    CFrameWnd* owner = nullptr;
    auto* manager = PaneDockingManager(*pThis, owner);
    CDockSite* site = As<CDockSite>(pTargetBar);
    if (dockMethod == DM_DBL_CLICK) {
        // Back to where the pane was docked before.
        site = pThis->m_recentDockInfo.m_layout.m_pRecentDockBar;
        if (!IsLiveSite(manager, site)) {
            if (manager) manager->DockPane(pThis);
            return manager != nullptr;
        }
    }
    if (!site) return FALSE;

    auto* mini = pThis->GetParentMiniFrame(FALSE);
    const bool keepsMoving = dockMethod == DM_MOUSE && (!mini || ::GetCapture() == mini->m_hWnd);
    // A dragged pane stays under the mouse.
    const CRect dragged = WindowBounds(pThis->m_hWnd);
    if (dockMethod == DM_MOUSE) lpRect = dragged;

    const auto method = static_cast<AFX_DOCK_METHOD>(dockMethod);
    pThis->PrepareToDock(site, method);
    site->DockPane(pThis, method, lpRect);
    if (manager) {
        AddDockingPane(manager, pThis);
        EnsureDockingState(manager).floatingPanes.erase(pThis);
    }
    if (keepsMoving) pThis->OnContinueMoving();
    return TRUE;
}
// Symbol: ?DockPane@CPane@@UEAAHPEAVCBasePane@@PEBUtagRECT@@W4AFX_DOCK_METHOD@@@Z
extern "C" int MS_ABI impl__DockPane_CPane__UEAAHPEAVCBasePane__PEBUtagRECT__W4AFX_DOCK_METHOD___Z(
    CPane* pThis, CBasePane* pTargetBar, const RECT* lpRect, int dockMethod) {
    const auto method = static_cast<AFX_DOCK_METHOD>(dockMethod);
    if (!pThis->OnBeforeDock(&pTargetBar, lpRect, method) || !pThis->Dock(pTargetBar, lpRect, method)) return FALSE;
    pThis->OnAfterDock(pTargetBar, lpRect, method);
    return TRUE;
}
// Symbol: ?OnBeforeFloat@CPane@@UEAAHAEAVCRect@@W4AFX_DOCK_METHOD@@@Z
extern "C" int MS_ABI impl__OnBeforeFloat_CPane__UEAAHAEAVCRect__W4AFX_DOCK_METHOD___Z(CPane* pThis, CRect& rect, int) {
    return TRUE;
}
// Symbol: ?OnAfterFloat@CPane@@UEAAXXZ
extern "C" void MS_ABI impl__OnAfterFloat_CPane__UEAAXXZ(CPane* pThis) {
    // Floating panes are horizontal.
    pThis->SetPaneAlignment(CBRS_ALIGN_TOP);
    if (!pThis->IsResizable()) pThis->RecalcLayout();
}
// Symbol: ?CalcRecentDockedRect@CPane@@QEAAXXZ
extern "C" void MS_ABI impl__CalcRecentDockedRect_CPane__QEAAXXZ(CPane* pThis) {
    if (!pThis->m_hWnd) impl__AfxThrowInvalidArgException__YAXXZ();
    CWnd* parent = SiteOf(*pThis);
    if (!parent) parent = pThis->GetDockSiteFrameWnd();
    RECT bounds{};
    ::GetWindowRect(pThis->m_hWnd, &bounds);
    ::MapWindowPoints(nullptr, parent ? parent->m_hWnd : nullptr, Points(bounds), 2);
    pThis->m_recentDockInfo.m_layout.m_recentSliderInfo.m_rectDockedRect = bounds;
}
// Symbol: ?AdjustSizeImmediate@CPane@@UEAAXH@Z
extern "C" void MS_ABI impl__AdjustSizeImmediate_CPane__UEAAXH_Z(CPane* pThis, int bRecalcLayout) {
    if (!pThis->m_hWnd) return;
    const CSize size = pThis->CalcFixedLayout(FALSE, pThis->IsHorizontal());
    pThis->SetWindowPos(nullptr, 0, 0, size.cx, size.cy, SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE, nullptr);
    if (!pThis->m_pParentDockBar) return;
    impl__UpdateVirtualRect_CPane__QEAAXXZ(pThis);
    if (bRecalcLayout) openmfc::detail::mfccore::RelayoutBarOwner(*pThis);
}
CPane::CPane() {
    std::memset(reinterpret_cast<char*>(this) + sizeof(CBasePane), 0,
                sizeof(CPane) - sizeof(CBasePane));
    m_bFirstInGroup = m_bLastInGroup = m_bActiveInGroup = TRUE;
    m_cxLeftBorder = m_cxRightBorder = 6;
    m_cyTopBorder = m_cyBottomBorder = 2;
    m_cxDefaultGap = 2;
    m_nMRUWidth = 32767;
    m_sizeMin = CSize(1, 1);
    m_pMiniFrameRTC = CPaneFrameWnd::GetThisClass();
    m_dragFrameImpl.m_layout.m_nInsertedTabID = -1;
    impl___0CRecentDockSiteInfo__QEAA_PEAVCPane___Z(&m_recentDockInfo, this);
    std::lock_guard<std::mutex> lock(g_paneCoreStateMutex_Mfccore);
    g_paneCoreState_Mfccore[this].canFloat = TRUE;
}
namespace {
CPaneFrameWnd* FloatingFrame(HWND hwnd) { return As<CPaneFrameWnd>(PermanentWindow(hwnd)); }
}

void CPane::ReleaseFloatingFrame() {
    HWND miniWindow = nullptr;
    HWND dockOwner = nullptr;
    {
        std::lock_guard<std::mutex> lock(g_paneCoreStateMutex_Mfccore);
        auto it = g_paneCoreState_Mfccore.find(this);
        if (it != g_paneCoreState_Mfccore.end()) {
            miniWindow = std::exchange(it->second.floatingFrame, nullptr);
            if (it->second.floatRestore) {
                dockOwner = it->second.floatRestore->owner;
                it->second.floatRestore.reset();
            }
        }
    }
    openmfc::detail::ForgetDividerPane(*this);
    if (auto* mini = FloatingFrame(miniWindow)) {
        mini->RemovePane(this);
    }
    if (miniWindow) {
        m_dwStyle &= ~CBRS_FLOATING;
        m_bRecentFloatingState = FALSE;
        m_recentDockInfo.m_layout.m_hRecentMiniFrame = nullptr;
    }
    if (auto* owner = static_cast<CWnd*>(CWnd::FromHandlePermanent(dockOwner))) {
        if (auto* manager = DockingManagerForFrame(owner)) RemoveDockingPane(manager, this);
    }
}

CPane::~CPane() {
    impl__ResetState_CMFCDragFrameImpl__QEAAXXZ(&m_dragFrameImpl);
    if (m_pParentDockBar) openmfc::detail::mfccore::RemoveBarFromSite(*this);
    ReleaseFloatingFrame();
    impl___1CRecentDockSiteInfo__UEAA_XZ(&m_recentDockInfo);
}

void CPane::PostNcDestroy() {
    if (m_pParentDockBar) openmfc::detail::mfccore::RemoveBarFromSite(*this);
    impl__ResetState_CMFCDragFrameImpl__QEAAXXZ(&m_dragFrameImpl);
    ReleaseFloatingFrame();
    CBasePane::PostNcDestroy();
}
BOOL CPane::CanBeDocked() const { return TRUE; }
BOOL CPane::CanFloat() const { return CBasePane::CanFloat(); }
void CPane::RecalcLayout() {
    if (m_pParentDockBar) impl__UpdateVirtualRect_CPane__QEAAXXZ(this);
    else if (auto* mini = GetParentMiniFrame(FALSE)) mini->OnPaneRecalcLayout();
}
// Symbol: ?AllocElements@CPane@@QEAAHHH@Z
extern "C" int MS_ABI impl__AllocElements_CPane__QEAAHHH_Z(CPane* pThis, int nElements, int cbElement) {
    if (nElements < 0 || cbElement < 0 || (nElements && !cbElement)) impl__AfxThrowInvalidArgException__YAXXZ();
    void* elements = nullptr;
    if (nElements) {
        elements = std::calloc(nElements, cbElement);
        if (!elements) return FALSE;
    }
    std::free(pThis->m_pData);
    pThis->m_pData = elements;
    pThis->m_nCount = nElements;
    return TRUE;
}

// Symbol: ?CalcAvailableSize@CPane@@UEAA?AVCSize@@VCRect@@@Z
extern "C" void* MS_ABI impl__CalcAvailableSize_CPane__UEAA_AVCSize__VCRect___Z(
    CPane* pThis, SIZE* pRet, const RECT* pRectRequired) {
    CSize smallest;
    pThis->GetMinSize(smallest);
    const CRect current = WindowBounds(pThis->m_hWnd);
    const LONG width = pRectRequired->right - pRectRequired->left;
    const LONG height = pRectRequired->bottom - pRectRequired->top;
    pRet->cx = (std::max<LONG>)(width, smallest.cx) - current.Width();
    pRet->cy = (std::max<LONG>)(height, smallest.cy) - current.Height();
    return pRet;
}

// Symbol: ?CalcInsideRect@CPane@@QEBAXAEAVCRect@@H@Z
extern "C" void MS_ABI impl__CalcInsideRect_CPane__QEBAXAEAVCRect__H_Z(
    const CPane* pThis, RECT* pRect, int bHorz) {
    const DWORD style = pThis->m_dwStyle;
    pRect->left += (style & CBRS_BORDER_LEFT) != 0;
    pRect->top += (style & CBRS_BORDER_TOP) != 0;
    pRect->right -= (style & CBRS_BORDER_RIGHT) != 0;
    pRect->bottom -= (style & CBRS_BORDER_BOTTOM) != 0;

    // The long borders are at the ends of the bar.
    if (bHorz) {
        pRect->left += pThis->m_cxLeftBorder;
        pRect->top += pThis->m_cyTopBorder;
        pRect->right -= pThis->m_cxRightBorder;
        pRect->bottom -= pThis->m_cyBottomBorder;
    } else {
        pRect->left += pThis->m_cyTopBorder;
        pRect->top += pThis->m_cxLeftBorder;
        pRect->right -= pThis->m_cyBottomBorder;
        pRect->bottom -= pThis->m_cxRightBorder;
    }

    if ((style & (CBRS_GRIPPER | CBRS_FLOATING)) != CBRS_GRIPPER) return;
    if (!bHorz) pRect->top += gripperExtent;
    else if (pThis->m_hWnd && (pThis->GetExStyle() & WS_EX_LAYOUTRTL)) pRect->right -= gripperExtent;
    else pRect->left += gripperExtent;
}

// Symbol: ?CanBeTabbedDocument@CPane@@UEBAHXZ
extern "C" int MS_ABI impl__CanBeTabbedDocument_CPane__UEBAHXZ(const CPane* pThis) {
    if (!pThis->m_hWnd) impl__AfxThrowInvalidArgException__YAXXZ();
    auto* frame = As<CMDIFrameWndEx>(pThis->GetDockSiteFrameWnd());
    return frame && frame->CanConvertControlBarToMDIChild();
}

// Symbol: ?ConvertToTabbedDocument@CPane@@UEAAXH@Z
extern "C" void MS_ABI impl__ConvertToTabbedDocument_CPane__UEAAXH_Z(CPane* pThis, int bActiveTabOnly) {}  // Only dockable panes can become documents.

// Symbol: ?CopyState@CPane@@UEAAXPEAV1@@Z
extern "C" void MS_ABI impl__CopyState_CPane__UEAAXPEAV1__Z(CPane* pThis, CPane* pOrgBar) {
    if (!pOrgBar) return;
    impl__CopyState_CBasePane__UEAAXPEAV1__Z(pThis, pOrgBar);
    pThis->m_bFirstInGroup = pOrgBar->m_bFirstInGroup;
    pThis->m_bLastInGroup = pOrgBar->m_bLastInGroup;
    pThis->m_bActiveInGroup = pOrgBar->m_bActiveInGroup;
    pOrgBar->GetMinSize(pThis->m_sizeMin);
    pThis->m_rectSavedDockedRect = pOrgBar->m_rectSavedDockedRect;
    pThis->m_bRecentFloatingState = pOrgBar->m_bRecentFloatingState;
    impl___4CRecentDockSiteInfo__QEAAAEAV0_AEAV0__Z(&pThis->m_recentDockInfo, &pOrgBar->m_recentDockInfo);
}

namespace {
CPaneFrameWnd* CreatePaneFrame(CPane& pane, CFrameWnd* owner, CDockingManager* manager, const RECT& rect) {
    auto* type = pane.m_pMiniFrameRTC;
    if (type == RUNTIME_CLASS(CPaneFrameWnd) && (pane.m_dwStyle & CBRS_FLOAT_MULTI) &&
        pane.IsKindOf(RUNTIME_CLASS(CDockablePane))) type = CMultiPaneFrameWnd::GetThisClass();
    if (!owner || !owner->m_hWnd || !manager || !type || !type->IsDerivedFrom(RUNTIME_CLASS(CPaneFrameWnd)))
        return nullptr;
    std::unique_ptr<CPaneFrameWnd> frame(static_cast<CPaneFrameWnd*>(type->CreateObject()));
    if (!frame) return nullptr;
    frame->SetDockingManager(manager);
    // The frame paints its caption and border itself.
    std::wstring title(::GetWindowTextLengthW(pane.m_hWnd) + 1, L'\0');
    ::GetWindowTextW(pane.m_hWnd, title.data(), static_cast<int>(title.size()));
    if (!frame->Create(title.c_str(), WS_POPUP, rect, owner, nullptr)) return nullptr;
    frame->AutoDestroyWithWindow();
    return frame.release();
}
}

// Symbol: ?CreateDefaultMiniframe@CPane@@UEAAPEAVCPaneFrameWnd@@VCRect@@@Z
extern "C" void* MS_ABI impl__CreateDefaultMiniframe_CPane__UEAAPEAVCPaneFrameWnd__VCRect___Z(
    CPane* pane, const RECT* rect) {
    if (!pane || !pane->m_hWnd || !rect) return nullptr;
    CFrameWnd* owner = nullptr;
    auto* manager = PaneDockingManager(*pane, owner);
    return CreatePaneFrame(*pane, owner, manager, *rect);
}

// Symbol: ?DockByMouse@CPane@@UEAAHPEAVCBasePane@@@Z
extern "C" int MS_ABI impl__DockByMouse_CPane__UEAAHPEAVCBasePane___Z(CPane* pThis, CBasePane* pDockBar) {
    if (!pThis->OnBeforeDock(&pDockBar, nullptr, DM_MOUSE) || !pThis->Dock(pDockBar, nullptr, DM_MOUSE)) return FALSE;
    pThis->OnAfterDock(pDockBar, nullptr, DM_MOUSE);
    return TRUE;
}

// Symbol: ?EnterDragMode@CPane@@MEAAXH@Z
extern "C" void MS_ABI impl__EnterDragMode_CPane__MEAAXH_Z(CPane* pThis, int bChangeHotPoint) {
    if (!pThis->m_hWnd) return;
    POINT cursor{};
    ::GetCursorPos(&cursor);
    if (!pThis->IsDragMode()) {
        CFrameWnd* owner = nullptr;
        openmfc::detail::BeginDockDrag(pThis->m_dragFrameImpl, *pThis, PaneDockingManager(*pThis, owner), cursor);
        pThis->m_rectDragImmediate = WindowBounds(pThis->m_hWnd);
        if (As<CDockablePane>(pThis)) {
            // The outline is as large as the floating frame and contains the mouse.
            constexpr LONG inside = 5;
            const CSize size = CRect(pThis->m_recentDockInfo.m_layout.m_rectRecentFloatingRect).Size();
            CPoint origin = pThis->m_rectDragImmediate.TopLeft();
            if (cursor.x >= origin.x + size.cx) origin.x = cursor.x - inside;
            if (cursor.y >= origin.y + size.cy) origin.y = cursor.y - inside;
            pThis->m_dragFrameImpl.m_layout.m_rectDrag = *static_cast<const RECT*>(CRect(origin, size));
        }
        pThis->SetDragMode(TRUE);
    }
    if (bChangeHotPoint) {
        ::ScreenToClient(pThis->m_hWnd, &cursor);
        pThis->m_ptClientHotSpot = CPoint(cursor);
    }
    ::SetCapture(pThis->m_hWnd);
    pThis->m_bCaptured = TRUE;
}

namespace {
CPaneDivider* DockDivider(HWND hwnd) { return As<CPaneDivider>(PermanentWindow(hwnd)); }

std::optional<openmfc::docking_state::PaneFloatRestore> CaptureFloatRestore(
    CPane& pane, CFrameWnd& owner, CDockablePane* dockable, CBaseTabbedPane* group) {
    openmfc::docking_state::PaneFloatRestore restore;
    restore.parent = ::GetParent(pane.m_hWnd);
    restore.owner = owner.m_hWnd;
    restore.style = pane.m_dwStyle;
    restore.row = reinterpret_cast<CDockingPanesRow*>(pane.m_pDockBarRow);
    if (auto* divider = dockable ? static_cast<CPaneDivider*>(
            impl__GetDefaultPaneDivider_CDockablePane__QEBAPEAVCPaneDivider__XZ(dockable)) : nullptr) {
        restore.divider = divider->m_hWnd;
        restore.dividerVisible = ::IsWindowVisible(restore.divider) != FALSE;
    }
    if (group && group->GetTabs()) {
        auto* tabs = group->GetTabs();
        restore.tabGroup = group->m_hWnd;
        restore.tabIndex = openmfc::detail::Virtual<137>(impl__GetTabFromHwnd_CMFCBaseTabCtrl__UEBAHPEAUHWND_____Z)(tabs, pane.m_hWnd);
        restore.detachable = restore.tabIndex < 0 || tabs->IsTabDetachable(restore.tabIndex);
    }
    if (!::GetWindowRect(pane.m_hWnd, &restore.bounds)) return std::nullopt;
    return restore;
}
}

namespace {
// The pane keeps the place under the mouse, or its middle when the mouse was outside.
CPoint OriginUnderMouse(const CPane& pane, const CRect& bounds) {
    POINT cursor{};
    ::GetCursorPos(&cursor);
    const CPoint hot = pane.m_ptClientHotSpot;
    const int x = hot.x >= 0 && hot.x <= bounds.Width() ? hot.x : bounds.Width() / 2;
    return CPoint(cursor.x - x, cursor.y - hot.y);
}

void MoveFrameToMouse(const CPane& pane, CPaneFrameWnd& mini) {
    const CRect bounds = WindowBounds(pane.m_hWnd), frame = WindowBounds(mini.m_hWnd);
    const CPoint origin = OriginUnderMouse(pane, bounds);
    ::SetWindowPos(mini.m_hWnd, nullptr, frame.left + origin.x - bounds.left, frame.top + origin.y - bounds.top, 0, 0,
                   SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
}

enum class FloatResult { floats, refused, failed };

FloatResult FloatInFrame(CPane& pane, const RECT& requested, int method, bool show, CDockingManager* manager) {
    const HWND window = pane.m_hWnd;
    if (!window) return FloatResult::failed;
    if (!pane.CanFloat() || pane.m_bIsMDITabbed) return FloatResult::refused;
    auto* dockable = As<CDockablePane>(&pane);
    if (dockable && dockable->IsAutoHideMode()) return FloatResult::refused;
    auto* group = static_cast<CBaseTabbedPane*>(
        impl__GetParentTabbedPane_CBasePane__QEBAPEAVCBaseTabbedPane__XZ(&pane));
    // In a frame with other panes it can get one of its own.
    if (auto* shared = group ? nullptr : FloatingFrame(::GetParent(window));
        shared && (!dockable || shared->GetPaneCount() < 2)) return FloatResult::refused;

    CFrameWnd* owner = nullptr;
    auto* ownManager = PaneDockingManager(pane, owner);
    const bool usesOwnManager = !manager || manager == ownManager;
    if (usesOwnManager) manager = ownManager;
    else owner = EnsureDockingState(manager).parentFrame;
    if (!owner || !owner->m_hWnd || !manager) return FloatResult::failed;

    auto saved = CaptureFloatRestore(pane, *owner, dockable, group);
    if (!saved) return FloatResult::failed;
    std::optional<openmfc::docking_state::PaneFloatRestore> docked;
    if (dockable && pane.GetParentMiniFrame(FALSE)) {
        // The pane left its docked place before it came to this floating frame.
        std::lock_guard<std::mutex> lock(g_paneCoreStateMutex_Mfccore);
        const auto found = g_paneCoreState_Mfccore.find(&pane);
        if (found != g_paneCoreState_Mfccore.end()) docked = found->second.floatRestore;
    }
    auto& restore = *saved;
    auto* divider = DockDivider(restore.divider);
    CRect bounds(dockable && ::IsRectEmpty(&requested) ? restore.bounds : requested);
    ::MapWindowPoints(nullptr, restore.tabGroup ? restore.owner : restore.parent, Points(restore.bounds), 2);
    if (!pane.OnBeforeFloat(bounds, static_cast<AFX_DOCK_METHOD>(method))) return FloatResult::refused;
    CGlobalUtils utils;
    utils.AdjustRectToWorkArea(bounds, nullptr);
    auto* mini = usesOwnManager ? pane.CreateDefaultMiniframe(bounds)
                                : CreatePaneFrame(pane, owner, manager, *static_cast<const RECT*>(bounds));
    if (!mini) return FloatResult::failed;

    // Only the active tab has a visible window.
    const bool visibleTab = group && (restore.tabIndex < 0 || group->GetTabs()->IsTabVisible(restore.tabIndex));
    const bool visible = !dockable || visibleTab || (::GetWindowLongPtrW(window, GWL_STYLE) & WS_VISIBLE) != 0;
    const DWORD dockedAlignment = group ? group->GetCurrentAlignment() : pane.GetCurrentAlignment();
    if (method != DM_MOUSE) pane.StoreRecentDockSiteInfo();
    auto* previous = PermanentWindow(restore.parent);
    const bool continueDrag = method == DM_MOUSE && ::GetCapture() == window;
    if (group) {
        if (!ReparentPane(window, mini->m_hWnd)) {
            mini->DestroyWindow();
            return FloatResult::failed;
        }
        if (continueDrag) EndDragging(pane);
        if (restore.tabIndex >= 0) group->RemovePane(&pane);
    } else {
        pane.OnBeforeChangeParent(mini, FALSE);
        pane.m_pParentDockBar = nullptr;
        pane.m_pDockBarRow = nullptr;
        if (continueDrag) EndDragging(pane);
        if (!ReparentPane(window, mini->m_hWnd)) {
            mini->DestroyWindow();
            return FloatResult::failed;
        }
        if (divider)
            restore.reservedDivider = openmfc::detail::ReserveDividerPane(*divider, *dockable, restore.bounds);
    }
    if (dockable) impl__SetDefaultPaneDivider_CDockablePane__QEAAXPEAUHWND_____Z(dockable, nullptr);
    divider = DockDivider(restore.divider);
    if (divider && !divider->GetFirstPane()) ::ShowWindow(divider->m_hWnd, SW_HIDE);

    if (dockable) {
        // DockToRecentPosition uses this information instead of a dock site with rows.
        pane.m_pDockSite = reinterpret_cast<CDockSite*>(owner);
        pane.m_bRecentFloatingState = TRUE;
        pane.m_bWasFloatingBeforeTabbed = FALSE;
        if (!docked) {
            pane.m_rectSavedDockedRect = CRect(restore.bounds);
            auto& recent = pane.m_recentDockInfo.m_layout;
            recent.m_dwRecentAlignmentToFrame = dockedAlignment;
            recent.m_hRecentDefaultSlider = restore.divider;
        }
    }
    {
        std::lock_guard<std::mutex> lock(g_paneCoreStateMutex_Mfccore);
        auto& state = g_paneCoreState_Mfccore[&pane];
        state.parent = mini;
        state.tabbed = FALSE;
        state.tabWindow = nullptr;
        state.floatingFrame = mini->m_hWnd;
        state.floatRestore = docked ? docked : saved;
    }
    mini->AddPane(&pane);
    // The border depends on the pane.
    ::SetWindowPos(mini->m_hWnd, nullptr, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_FRAMECHANGED);
    RECT client{};
    ::GetClientRect(mini->m_hWnd, &client);
    ::SetWindowPos(window, nullptr, 0, 0, client.right, client.bottom,
        SWP_NOZORDER | SWP_NOACTIVATE | (visible ? 0 : SWP_NOSIZE));
    pane.OnAfterChangeParent(previous);
    pane.OnAfterFloat();
    pane.SetPaneStyle(pane.GetPaneStyle() | CBRS_FLOATING);
    pane.RecalcLayout();

    AddDockingPane(manager, &pane);
    EnsureDockingState(manager).floatingPanes.insert(&pane);
    if (show && !dockable) mini->SizeToContent();
    if (method == DM_MOUSE && (!dockable || !continueDrag)) MoveFrameToMouse(pane, *mini);
    if (show && visible) manager->ShowPane(&pane);
    else manager->HidePane(&pane);
    // A hidden pane gets its frame, but stays hidden.
    if (show && !visible) ::ShowWindow(mini->m_hWnd, SW_SHOWNOACTIVATE);
    if (restore.reservedDivider) manager->RecalcLayout();
    if (show && visible && dockable && PermanentWindow(window) == &pane) {
        // The new frame is active and in front of the others.
        const HWND frame = mini->m_hWnd;
        ::SetActiveWindow(frame);
        ::SetFocus(window);
        if (::IsWindow(frame)) ::BringWindowToTop(frame);
    }
    if (show && continueDrag) mini->BeginPaneDrag();
    return FloatResult::floats;
}
}

BOOL CPane::FloatPaneWindow(const RECT& requested, int method, bool show, CDockingManager* manager) {
    return FloatInFrame(*this, requested, method, show, manager) == FloatResult::floats;
}

extern "C" CMFCAutoHideBar* MS_ABI impl__SetAutoHideMode_CDockablePane__UEAAPEAVCMFCAutoHideBar__HKPEAV2_H_Z(
    CDockablePane*, int, DWORD, void*, int);

bool openmfc::detail::RestorePaneInFloatingFrame(
    CPane& pane, CPaneFrameWnd& frame, CDockingManager& manager, BOOL visible) {
    auto* owner = EnsureDockingState(&manager).parentFrame;
    if (!owner || !owner->m_hWnd || !pane.m_hWnd || !frame.m_hWnd) return false;
    auto* dockable = pane.IsKindOf(RUNTIME_CLASS(CDockablePane)) ? static_cast<CDockablePane*>(&pane) : nullptr;
    if (dockable && dockable->IsAutoHideMode()) {
        openmfc::detail::Virtual<220>(impl__SetAutoHideMode_CDockablePane__UEAAPEAVCMFCAutoHideBar__HKPEAV2_H_Z)(
            dockable, FALSE, CBRS_ALIGN_ANY, nullptr, FALSE);
        if (dockable->IsAutoHideMode()) return false;
    }

    const HWND previous = ::GetParent(pane.m_hWnd);
    auto* oldFrame = FloatingFrame(previous);
    auto* oldGroup = static_cast<CBaseTabbedPane*>(impl__GetParentTabbedPane_CBasePane__QEBAPEAVCBaseTabbedPane__XZ(&pane));
    std::optional<openmfc::docking_state::PaneFloatRestore> restore;
    if (!oldFrame) {
        restore = CaptureFloatRestore(pane, *owner, dockable, oldGroup);
        if (restore) ::MapWindowPoints(nullptr, restore->tabGroup ? restore->owner : restore->parent,
            reinterpret_cast<POINT*>(&restore->bounds), 2);
    }
    if (!ReparentPane(pane.m_hWnd, frame.m_hWnd)) return false;
    if (oldGroup) oldGroup->RemovePane(&pane);
    else if (oldFrame && oldFrame != &frame) oldFrame->RemovePane(&pane);
    else if (!oldFrame) openmfc::detail::Virtual<137>(impl__OnBeforeChangeParent_CPane__UEAAXPEAVCWnd__H_Z)(&pane, &frame, FALSE);
    if (dockable && restore && !oldGroup) {
        if (auto* divider = DockDivider(restore->divider)) {
            restore->reservedDivider = ReserveDividerPane(*divider, *dockable, restore->bounds);
            if (!divider->GetFirstPane()) ::ShowWindow(divider->m_hWnd, SW_HIDE);
        }
    }
    if (dockable) impl__SetDefaultPaneDivider_CDockablePane__QEAAXPEAUHWND_____Z(dockable, nullptr);
    pane.m_pDockSite = reinterpret_cast<CDockSite*>(owner);
    pane.m_dwStyle |= CBRS_FLOATING;
    pane.m_bRecentFloatingState = TRUE;
    auto& recent = pane.m_recentDockInfo.m_layout;
    recent.m_hRecentMiniFrame = frame.m_hWnd;
    ::GetWindowRect(frame.m_hWnd, &recent.m_rectRecentFloatingRect);
    if (restore) {
        pane.m_rectSavedDockedRect = restore->bounds;
        recent.m_dwRecentAlignmentToFrame = (oldGroup ? oldGroup->GetCurrentAlignment() : restore->style) & CBRS_ALIGN_ANY;
        recent.m_hRecentDefaultSlider = restore->divider;
        recent.m_nRecentTabNumber = restore->tabIndex;
    }
    {
        std::lock_guard<std::mutex> lock(g_paneCoreStateMutex_Mfccore);
        auto& state = g_paneCoreState_Mfccore[&pane];
        state.parent = &frame;
        state.tabbed = FALSE;
        state.tabWindow = nullptr;
        state.floatingFrame = frame.m_hWnd;
        state.visible = visible;
        if (restore) state.floatRestore = *restore;
    }
    AddDockingPane(&manager, &pane);
    auto& docking = EnsureDockingState(&manager);
    docking.floatingPanes.insert(&pane);
    if (!visible) docking.hiddenPanes.insert(&pane);
    if (frame.IsKindOf(CMultiPaneFrameWnd::GetThisClass())) frame.CPaneFrameWnd::AddPane(&pane);
    else frame.AddPane(&pane);
    if (previous != frame.m_hWnd)
        openmfc::detail::Virtual<138>(impl__OnAfterChangeParent_CPane__UEAAXPEAVCWnd___Z)(&pane,
            static_cast<CWnd*>(CWnd::FromHandlePermanent(previous)));
    ::ShowWindow(pane.m_hWnd, visible ? SW_SHOWNOACTIVATE : SW_HIDE);
    if (restore && restore->reservedDivider) manager.RecalcLayout();
    return true;
}

namespace {
// The place of a tabbed group is one half of the container that had it.
struct TabPlace {
    CPaneContainer* container;
    CDockablePane* pane;   // the one that is there now
};

TabPlace RecentTabPlace(CPane& pane) {
    const auto& recent = pane.m_recentDockInfo.m_layout.m_recentSliderInfo;
    auto* container = static_cast<CPaneContainer*>(static_cast<void*>(recent.m_pRecentContainerOfTabWnd));
    if (!container) return {};
    return {container, recent.m_bIsRecentLeftBar ? container->m_pBarLeftTop : container->m_pBarRightBottom};
}

// A pane that comes back opens its group when that was closed.
void ShowGroupOf(CPane& pane) {
    auto* group = static_cast<CBaseTabbedPane*>(impl__GetParentTabbedPane_CBasePane__QEBAPEAVCBaseTabbedPane__XZ(&pane));
    if (group && !(group->GetStyle() & WS_VISIBLE)) group->ShowPane(TRUE, FALSE, FALSE);
}
}

BOOL CPane::DockToRecentPosition() {
    if (!m_hWnd) return FALSE;
    auto* mini = FloatingFrame(::GetParent(m_hWnd));
    if (!mini) return FALSE;
    if (!IsKindOf(RUNTIME_CLASS(CDockablePane))) {
        mini->SaveRecentFloatingState();
        // The recent dock site takes the place of the pane as the target.
        return DockPane(this, nullptr, DM_DBL_CLICK);
    }
    if (mini->IsKindOf(CMultiPaneFrameWnd::GetThisClass())) {
        if (!openmfc::detail::ContainerHasPane(static_cast<CMultiPaneFrameWnd*>(mini)->GetContainerManager(),
                static_cast<CDockablePane*>(this))) return FALSE;
    } else if (mini->GetPane() != this) return FALSE;
    std::optional<openmfc::docking_state::PaneFloatRestore> restore;
    {
        std::lock_guard<std::mutex> lock(g_paneCoreStateMutex_Mfccore);
        const auto it = g_paneCoreState_Mfccore.find(this);
        if (it != g_paneCoreState_Mfccore.end()) restore = it->second.floatRestore;
    }
    if (!restore) return FALSE;
    auto* owner = static_cast<CWnd*>(FromHandlePermanent(restore->owner));
    if (!owner) return FALSE;
    auto* manager = DockingManagerForFrame(owner);
    if (!manager) {
        CGlobalUtils utils;
        manager = utils.GetDockingManager(owner);
    }
    if (!manager) return FALSE;
    auto* tabbedWindow = static_cast<CWnd*>(FromHandlePermanent(restore->tabGroup));
    auto* group = tabbedWindow && tabbedWindow->IsKindOf(RUNTIME_CLASS(CBaseTabbedPane))
        ? static_cast<CBaseTabbedPane*>(tabbedWindow) : nullptr;
    auto* neighbor = !group ? As<CDockablePane>(tabbedWindow) : nullptr;   // the last pane when the group is gone
    const auto place = tabbedWindow ? RecentTabPlace(*this) : TabPlace{};
    if (place.pane && place.pane != this && place.pane != group && place.pane != neighbor) {
        // The pane joins whatever has the place of its group now.
        group = nullptr;
        neighbor = place.pane;
    } else if (place.container && !place.pane) {
        // Nobody is there, the pane gets the place for itself.
        openmfc::detail::ReservePlace(*this, *place.container);
        if (!openmfc::detail::ReservedPaneDivider(*this))
            return static_cast<CDockablePane*>(this)->DockToFrameWindow(
                restore->style & CBRS_ALIGN_ANY, &restore->bounds, 0, nullptr, -1, FALSE);
        group = nullptr;
        neighbor = nullptr;
        restore->tabGroup = nullptr;
        restore->parent = restore->owner;
        restore->style = (restore->style & ~CBRS_ALIGN_ANY) | m_recentDockInfo.m_layout.m_dwRecentAlignmentToFrame;
        restore->reservedDivider = restore->dividerVisible = true;
    }
    if (neighbor && neighbor != this) {
        const DWORD side = place.container ? m_recentDockInfo.m_layout.m_dwRecentAlignmentToFrame : neighbor->GetCurrentAlignment();
        if (!static_cast<CDockablePane*>(this)->AttachToTabWnd(neighbor, DM_DBL_CLICK, TRUE, nullptr)) return FALSE;
        SetPaneAlignment(side);
        ShowGroupOf(*this);
        return TRUE;
    }
    const HWND miniWindow = mini->m_hWnd;
    if (group && !group->InsertTab(this, restore->tabIndex, TRUE, TRUE, restore->detachable)) return FALSE;
    const HWND parent = ::IsWindow(restore->parent) && !restore->tabGroup ? restore->parent : restore->owner;
    if (!group && !ReparentPane(m_hWnd, parent)) return FALSE;

    m_dwStyle = restore->style;
    m_bRecentFloatingState = FALSE;
    if (!group) mini->RemovePane(this);
    CPaneDivider* restoredDivider = nullptr;
    if (group) {
        RemoveDockingPane(manager, this);
        ShowGroupOf(*this);
    } else {
        auto* parentWindow = static_cast<CWnd*>(FromHandlePermanent(parent));
        const auto& bounds = restore->bounds;
        ::SetWindowPos(m_hWnd, nullptr, bounds.left, bounds.top, bounds.right - bounds.left,
            bounds.bottom - bounds.top, SWP_NOZORDER | SWP_NOACTIVATE | SWP_SHOWWINDOW);
        restoredDivider = restore->reservedDivider
            ? openmfc::detail::ReservedPaneDivider(*this) : DockDivider(restore->divider);
        if (restoredDivider) {
            restoredDivider->AddPane(static_cast<CDockablePane*>(this));
            if (restore->dividerVisible) ::ShowWindow(restoredDivider->m_hWnd, SW_SHOWNOACTIVATE);
        }
        openmfc::detail::mfccore::RegisterDockedPane(*manager, *this);
        std::lock_guard<std::mutex> lock(g_paneCoreStateMutex_Mfccore);
        g_paneCoreState_Mfccore[this].parent = parentWindow;
    }
    {
        std::lock_guard<std::mutex> lock(g_paneCoreStateMutex_Mfccore);
        auto& state = g_paneCoreState_Mfccore[this];
        state.floatingFrame = nullptr;
        state.floatRestore.reset();
        state.visible = TRUE;
    }
    openmfc::detail::ForgetDividerPane(*this);
    if (restoredDivider && restore->reservedDivider) manager->RecalcLayout();
    ::SendMessageW(miniWindow, impl__AFX_WM_CHECKEMPTYMINIFRAME__3IA, 0, 0);
    return TRUE;
}

// Symbol: ?FloatPane@CPane@@UEAAHVCRect@@W4AFX_DOCK_METHOD@@_N@Z
extern "C" int MS_ABI impl__FloatPane_CPane__UEAAHVCRect__W4AFX_DOCK_METHOD___N_Z(
    CPane* pane, const RECT* rect, int method, bool show) {
    // A pane that is not allowed to float, or floats already, is no failure.
    return FloatInFrame(*pane, *rect, method, show, nullptr) != FloatResult::failed;
}

// Symbol: ?GetAvailableExpandSize@CPane@@UEBAHXZ
extern "C" int MS_ABI impl__GetAvailableExpandSize_CPane__UEBAHXZ(const CPane* pThis) {
    const CRect actual = WindowBounds(pThis->m_hWnd);
    const int missing = pThis->IsHorizontal() ? pThis->m_rectVirtual.Width() - actual.Width()
                                              : pThis->m_rectVirtual.Height() - actual.Height();
    return (std::max)(missing, 0);
}

// Symbol: ?GetAvailableStretchSize@CPane@@UEBAHXZ
extern "C" int MS_ABI impl__GetAvailableStretchSize_CPane__UEBAHXZ(const CPane* pThis) {
    CSize smallest;
    pThis->GetMinSize(smallest);
    const CRect actual = WindowBounds(pThis->m_hWnd);
    return pThis->IsHorizontal() ? actual.Width() - smallest.cx : actual.Height() - smallest.cy;
}

// Symbol: ?GetBorders@CPane@@QEBA?AVCRect@@XZ
extern "C" void* MS_ABI impl__GetBorders_CPane__QEBA_AVCRect__XZ(const CPane* pThis, RECT* pRet) {
    *pRet = {pThis->m_cxLeftBorder, pThis->m_cyTopBorder, pThis->m_cxRightBorder, pThis->m_cyBottomBorder};
    return pRet;
}

// Symbol: ?GetPaneName@CPane@@UEBAXAEAV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@@Z
extern "C" void MS_ABI
impl__GetPaneName_CPane__UEBAXAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
    const CPane* pThis, CString* strName) {
    if (pThis->m_hWnd)
        impl__GetWindowTextW_CWnd__QEBAXAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(pThis, strName);
    else strName->Empty();
}

// Symbol: ?GetVirtualRect@CPane@@QEBAXAEAVCRect@@@Z
extern "C" void MS_ABI impl__GetVirtualRect_CPane__QEBAXAEAVCRect___Z(
    const CPane* pThis, RECT* pRectVirtual) {
    *pRectVirtual = *static_cast<const RECT*>(pThis->m_rectVirtual);
    if (pThis->m_hWnd) ::MapWindowPoints(::GetParent(pThis->m_hWnd), nullptr, Points(*pRectVirtual), 2);
}

// Symbol: ?IsChangeState@CPane@@UEBA?AW4AFX_CS_STATUS@@HPEAPEAVCBasePane@@@Z
extern "C" int MS_ABI impl__IsChangeState_CPane__UEBA_AW4AFX_CS_STATUS__HPEAPEAVCBasePane___Z(
    const CPane* pane, int tolerance, CBasePane** target) {
    if (!target) return NoDockingChange;
    *target = nullptr;
    if (!pane || !pane->m_hWnd) return NoDockingChange;
    tolerance = (std::clamp)(tolerance, 0, 32767);
    POINT point{};
    RECT actual{};
    if (!::GetCursorPos(&point) || !::GetWindowRect(pane->m_hWnd, &actual)) return NoDockingChange;
    RECT intended = *static_cast<const RECT*>(pane->m_rectVirtual);
    ::MapWindowPoints(::GetParent(pane->m_hWnd), nullptr, reinterpret_cast<POINT*>(&intended), 2);
    if (::IsRectEmpty(&intended)) intended = actual;
    CFrameWnd* owner = nullptr;
    auto* manager = PaneDockingManager(*pane, owner);
    *target = openmfc::detail::Virtual<6>(impl__PaneFromPoint_CDockingManager__UEBAPEAVCBasePane__VCPoint__H_NPEAUCRuntimeClass__HPEBV2__Z)(
        manager, point, tolerance, false, RUNTIME_CLASS(CDockSite), TRUE, pane);

    if (pane->m_pParentDockBar) {
        RECT site{};
        auto* bar = reinterpret_cast<const CWnd*>(pane->m_pParentDockBar);
        if (!::GetWindowRect(bar->m_hWnd, &site)) return NoDockingChange;
        RECT intersect{};
        if (!::IntersectRect(&intersect, &site, &intended)) return DockImmediately;
        const bool horizontal = pane->IsHorizontal();
        const LONG outside = horizontal ? (std::max)(site.left - intended.left, intended.right - site.right)
                                        : (std::max)(site.top - intended.top, intended.bottom - site.bottom);
        return outside > 2 * tolerance && !::PtInRect(&site, point) ? DockImmediately : NoDockingChange;
    }

    if (!*target || !pane->CanAcceptPane(*target)) return NoDockingChange;
    RECT site{};
    if (!::GetWindowRect((*target)->m_hWnd, &site)) return NoDockingChange;
    if (::PtInRect(&site, point)) return DockImmediately;
    const auto withinScaledTolerance = [tolerance](LONG cursor, LONG low, LONG high, LONG start, LONG end) {
        if (cursor >= low && cursor <= high) return false;
        const double extent = (std::max)(1L, end - start);
        const double distanceFromOppositeEdge = cursor < low ? end - cursor : cursor - start;
        const LONG gap = cursor < low ? low - cursor : cursor - high;
        return gap <= tolerance * distanceFromOppositeEdge / extent;
    };
    if (point.x < site.left || point.x > site.right)
        return withinScaledTolerance(point.x, site.left, site.right, actual.left, actual.right)
            ? DockImmediately : NoDockingChange;
    return withinScaledTolerance(point.y, site.top, site.bottom, actual.top, actual.bottom)
        ? DockImmediately : NoDockingChange;
}

// Symbol: ?IsLeftOf@CPane@@QEBA_NVCRect@@_N@Z
extern "C" int MS_ABI impl__IsLeftOf_CPane__QEBA_NVCRect___N_Z(
    const CPane* pThis, const RECT* pRect, bool bWindowRect) {
    // In spite of its name, the function tells whether the pane starts after the rectangle.
    auto* site = SiteOf(*pThis);
    if (!site || !pThis->m_hWnd) return true;
    RECT bounds{};
    ::GetWindowRect(pThis->m_hWnd, &bounds);
    if (!bWindowRect) ::MapWindowPoints(nullptr, site->m_hWnd, Points(bounds), 2);
    return pThis->IsHorizontal() ? bounds.left > pRect->left : bounds.top > pRect->top;
}

// Symbol: ?IsTabbed@CPane@@UEBAHXZ
extern "C" int MS_ABI impl__IsTabbed_CPane__UEBAHXZ(const CPane* pThis) {
    return pThis->m_hWnd && As<CMFCBaseTabCtrl>(PermanentWindow(::GetParent(pThis->m_hWnd))) != nullptr;
}

// Symbol: ?LoadState@CPane@@UEAAHPEB_WHI@Z
extern "C" int MS_ABI impl__LoadState_CPane__UEAAHPEB_WHI_Z(
    CPane* pThis, const wchar_t* lpszProfileName, int nIndex, unsigned int uiID) {
    impl__LoadState_CBasePane__UEAAHPEB_WHI_Z(pThis, lpszProfileName, nIndex, uiID);

    StoreOwner owner;
    CSettingsStore& store = owner.Create(TRUE);
    if (!store.Open(StateSection(*pThis, lpszProfileName, nIndex, uiID))) return FALSE;
    auto& recent = pThis->m_recentDockInfo.m_layout;
    CRect floating(recent.m_rectRecentFloatingRect);
    CRect docked(recent.m_recentSliderInfo.m_rectDockedRect);
    int id = static_cast<int>(pThis->m_nID);
    store.Read(idValue, id);
    store.Read(floatingRectValue, floating);
    store.Read(dockedRectValue, docked);
    store.Read(alignmentValue, recent.m_dwRecentAlignmentToFrame);
    store.Read(rowValue, recent.m_nRecentRowIndex);
    store.Read(floatingValue, pThis->m_bRecentFloatingState);
    store.Read(widthValue, pThis->m_nMRUWidth);
    store.Read(pinValue, pThis->m_bPinState);
    pThis->m_nID = static_cast<UINT>(id);
    recent.m_rectRecentFloatingRect = *static_cast<const RECT*>(floating);
    recent.m_recentSliderInfo.m_rectDockedRect = *static_cast<const RECT*>(docked);
    pThis->m_rectSavedDockedRect = docked;
    return TRUE;
}

// Symbol: ?MoveByAlignment@CPane@@QEAAHKH@Z
extern "C" int MS_ABI impl__MoveByAlignment_CPane__QEAAHKH_Z(
    CPane* pThis, unsigned long dwAlignment, int nOffset) {
    CPoint offset(0, 0);
    if (dwAlignment == CBRS_ALIGN_LEFT || dwAlignment == CBRS_ALIGN_RIGHT) offset.x = nOffset;
    else if (dwAlignment == CBRS_ALIGN_TOP || dwAlignment == CBRS_ALIGN_BOTTOM) offset.y = nOffset;
    const CRect bounds = BoundsInParent(*pThis);
    pThis->SetWindowPos(reinterpret_cast<const CWnd*>(impl__wndTop_CWnd__2V1_B), bounds.left + offset.x, bounds.top + offset.y, bounds.Width(), bounds.Height(),
                        SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE, nullptr);
    pThis->m_rectVirtual.OffsetRect(offset.x, offset.y);
    return FALSE;
}

namespace {
// A pane that would be too small gets its smallest length, counted from the edge
// that stays. The result is the change of the length then, with the opposite sign.
LONG MoveEdges(LONG& start, LONG& end, LONG oldStart, LONG oldEnd, LONG smallest) {
    const LONG length = end - start, oldLength = oldEnd - oldStart;
    if (std::abs(length) >= smallest) return length - oldLength;
    if (end == oldEnd && start != oldStart) start = oldEnd - smallest;
    else end = oldStart + smallest;
    return oldLength - (end - start);
}
}

// Symbol: ?MovePane@CPane@@UEAA?AVCSize@@VCRect@@HAEAPEAX@Z
extern "C" void* MS_ABI impl__MovePane_CPane__UEAA_AVCSize__VCRect__HAEAPEAX_Z(
    CPane* pThis, SIZE* pRet, const RECT* pRectNew, int bForceMove, void** /*phdwp*/) {
    CSize smallest;
    pThis->GetMinSize(smallest);
    const CRect current = WindowBounds(pThis->m_hWnd);
    RECT moved = *pRectNew;
    CSize change;
    change.cx = MoveEdges(moved.left, moved.right, current.left, current.right, bForceMove ? 0 : smallest.cx);
    change.cy = MoveEdges(moved.top, moved.bottom, current.top, current.bottom, bForceMove ? 0 : smallest.cy);
    ::MapWindowPoints(nullptr, ::GetParent(pThis->m_hWnd), Points(moved), 2);
    pThis->MoveWindow(CRect(moved), TRUE, nullptr);
    *pRet = change;
    return pRet;
}

// Symbol: ?OnAfterChangeParent@CPane@@UEAAXPEAVCWnd@@@Z
extern "C" void MS_ABI impl__OnAfterChangeParent_CPane__UEAAXPEAVCWnd___Z(
    CPane* pThis, CWnd* pWndOldParent) { if (pThis->m_pParentDockBar) impl__UpdateVirtualRect_CPane__QEAAXXZ(pThis); }

// Symbol: ?OnBeforeChangeParent@CPane@@UEAAXPEAVCWnd@@H@Z
extern "C" void MS_ABI impl__OnBeforeChangeParent_CPane__UEAAXPEAVCWnd__H_Z(
    CPane* pThis, CWnd* pWndNewParent, int bDelay) {
    if (auto* site = SiteOf(*pThis)) site->RemovePane(pThis, DM_UNKNOWN);
}

// Symbol: ?OnBeforeDock@CPane@@MEAAHPEAPEAVCBasePane@@PEBUtagRECT@@W4AFX_DOCK_METHOD@@@Z
extern "C" int MS_ABI impl__OnBeforeDock_CPane__MEAAHPEAPEAVCBasePane__PEBUtagRECT__W4AFX_DOCK_METHOD___Z(
    CPane* pThis, CBasePane**, const RECT*, int) { return TRUE; }

// Symbol: ?OnCancelMode@CPane@@IEAAXXZ
extern "C" void MS_ABI impl__OnCancelMode_CPane__IEAAXXZ(CPane* pThis) {
    if (pThis->m_bCaptured) {
        EndDragging(*pThis);
    }
    pThis->Default();
}

// Symbol: ?OnChar@CPane@@IEAAXIII@Z
extern "C" void MS_ABI impl__OnChar_CPane__IEAAXIII_Z(
    CPane* pThis, unsigned int nChar, unsigned int nRepCnt, unsigned int nFlags) {
    if (nChar == VK_ESCAPE && pThis->m_bCaptured) {
        EndDragging(*pThis);
    }
    pThis->Default();
}

// Symbol: ?OnContextMenu@CPane@@IEAAXPEAVCWnd@@VCPoint@@@Z
extern "C" void MS_ABI impl__OnContextMenu_CPane__IEAAXPEAVCWnd__VCPoint___Z(
    CPane* pThis, CWnd* pWnd, void* point) {
    if (impl__m_bCustomizeMode_CMFCToolBar__1HA) return;
    const CPoint screen = Unpack<CPoint>(point);
    if (!pThis->OnShowControlBarMenu(screen)) pThis->OnPaneContextMenu(pThis->GetParentFrame(), screen);
}

// Symbol: ?OnContinueMoving@CPane@@MEAAXXZ
extern "C" void MS_ABI impl__OnContinueMoving_CPane__MEAAXXZ(CPane* pThis) { pThis->EnterDragMode(FALSE); }

// Symbol: ?OnDestroy@CPane@@IEAAXXZ
extern "C" void MS_ABI impl__OnDestroy_CPane__IEAAXXZ(CPane* pThis) {
    if (auto* mini = pThis->GetParentMiniFrame(FALSE)) mini->RemovePane(pThis, FALSE, FALSE);
    CFrameWnd* owner = nullptr;
    if (auto* manager = PaneDockingManager(*pThis, owner)) RemoveDockingPane(manager, pThis);
    impl__OnDestroy_CWnd__IEAAXXZ(pThis);
}

// Symbol: ?OnLButtonDblClk@CPane@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonDblClk_CPane__IEAAXIVCPoint___Z(
    CPane* pThis, unsigned int nFlags, void* point) {
    pThis->OnProcessDblClk();
    // The second release of the button must not end a drag.
    pThis->m_bDblClick = TRUE;
    if (pThis->CanFloat())
        pThis->FloatPane(CRect(pThis->m_recentDockInfo.m_layout.m_rectRecentFloatingRect), DM_DBL_CLICK, true);
}

namespace openmfc::detail {
int MiniFramePaneCount(void* frame) { return frame ? static_cast<CPaneFrameWnd*>(frame)->GetPaneCount() : 0; }
}  // namespace

// Symbol: ?OnLButtonDown@CPane@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonDown_CPane__IEAAXIVCPoint___Z(
    CPane* pThis, unsigned int nFlags, CPoint point) {
    if (pThis->CanFloat()) {
        pThis->m_ptClientHotSpot = point;
        auto* mini = pThis->IsFloating() ? pThis->GetParentMiniFrame(FALSE) : nullptr;
        pThis->m_bWasFloatingBeforeMove = mini != nullptr;
        if (mini || DocksImmediately(*pThis)) pThis->StoreRecentDockSiteInfo();
        if (mini) {
            // The frame moves with its pane.
            mini->EnterDragMode(nullptr);
            mini->SaveRecentFloatingState();
        } else {
            pThis->EnterDragMode(TRUE);
        }
    }
    pThis->Default();
}

// Symbol: ?OnLButtonUp@CPane@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonUp_CPane__IEAAXIVCPoint___Z(
    CPane* pThis, unsigned int nFlags, void* point) {
    if (pThis->m_bCaptured) {
        RECT outline{};
        const bool moved = openmfc::detail::DockDragBounds(pThis->m_dragFrameImpl, outline);
        EndDragging(*pThis);
        if (moved && !DocksImmediately(*pThis)) {
            pThis->StoreRecentDockSiteInfo();
            BOOL docked = FALSE;
            // Without a place to dock, a resizable pane floats where the outline was.
            if (!pThis->DockPaneStandard(docked) && !docked) pThis->FloatPane(CRect(outline), DM_STANDARD, true);
        }
    }
    pThis->m_bDblClick = FALSE;
    auto* empty = FloatingFrame(std::exchange(pThis->m_hwndMiniFrameToBeClosed, nullptr));
    if (empty && !empty->GetPaneCount()) empty->DestroyWindow();
    pThis->Default();
}

// Symbol: ?OnMouseMove@CPane@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnMouseMove_CPane__IEAAXIVCPoint___Z(
    CPane* pThis, unsigned int nFlags, void* point) {
    if (!pThis->m_bCaptured) {
        pThis->Default();
        return;
    }
    if (!DocksImmediately(*pThis)) {
        openmfc::detail::UpdateDockDragPreview(pThis->m_dragFrameImpl, true, false);
        return;
    }
    POINT cursor{};
    ::GetCursorPos(&cursor);
    POINT& last = pThis->m_dragFrameImpl.m_layout.m_ptHot;
    const CPoint offset(cursor.x - last.x, cursor.y - last.y);
    last = cursor;
    pThis->m_rectDragImmediate.OffsetRect(offset.x, offset.y);
    if (auto* site = SiteOf(*pThis)) site->MovePane(pThis, nFlags, offset);
}

void CPane::OnDragMouseMove(UINT flags, CPoint point) {
    impl__OnMouseMove_CPane__IEAAXIVCPoint___Z(this, flags, Pack(point));
}

void CPane::OnDragButtonUp(UINT flags, CPoint point) {
    if (m_bCaptured) impl__OnLButtonUp_CPane__IEAAXIVCPoint___Z(this, flags, Pack(point));
    else Default();
}

void CPane::OnCancelDrag() {
    impl__OnCancelMode_CPane__IEAAXXZ(this);
}

LRESULT CPane::OnDragCaptureChanged(WPARAM, LPARAM) {
    if (m_bCaptured && ::GetCapture() != m_hWnd) {
        m_bCaptured = FALSE;
        impl__ResetState_CMFCDragFrameImpl__QEAAXXZ(&m_dragFrameImpl);
        SetDragMode(FALSE);
    }
    return Default();
}

// Symbol: ?OnNcDestroy@CPane@@IEAAXXZ
extern "C" void MS_ABI impl__OnNcDestroy_CPane__IEAAXXZ(CPane* pThis) { impl__OnNcDestroy_CWnd__IEAAXXZ(pThis); }

// Symbol: ?OnPressCloseButton@CPane@@UEAAXXZ
extern "C" void MS_ABI impl__OnPressCloseButton_CPane__UEAAXXZ(CPane* pThis) {
    // A docked pane has no close button.
    if (auto* mini = pThis->GetParentMiniFrame(FALSE)) mini->CloseMiniFrame();
}

// Symbol: ?OnProcessDblClk@CPane@@UEAAXXZ
extern "C" void MS_ABI impl__OnProcessDblClk_CPane__UEAAXXZ(CPane* pThis) { pThis->StoreRecentDockSiteInfo(); }

// Symbol: ?OnRTLChanged@CPane@@MEAAXH@Z
extern "C" void MS_ABI impl__OnRTLChanged_CPane__MEAAXH_Z(CPane* pThis, int bIsRTL) {}  // CalcInsideRect moves the gripper to the other side.

namespace {
// Returns 0 when the user leaves the menu, and nothing when it cannot be shown.
std::optional<int> TrackPaneMenu(CPane& pane, CPoint point) {
    auto* app = AfxGetApp();
    auto* manager = app && app->IsKindOf(RUNTIME_CLASS(CWinAppEx))
        ? static_cast<CWinAppEx*>(app)->GetContextMenuManager() : nullptr;
    if (!manager) return std::nullopt;

    CMenu menu;
    if (!menu.CreatePopupMenu()) return std::nullopt;
    const auto add = [&menu](int command, UINT text, bool enabled, bool checked) {
        CString label;
        label.LoadString(text);
        menu.AppendMenu(MF_STRING | (enabled ? MF_ENABLED : MF_GRAYED) | (checked ? MF_CHECKED : MF_UNCHECKED),
                        static_cast<UINT>(command), label);
    };
    const bool hidden = pane.IsAutoHideMode(), document = pane.IsMDITabbed(), floating = pane.IsFloating();
    const bool placed = !hidden && !document;
    add(commandFloat, textFloating, placed && pane.CanFloat(), placed && floating);
    add(commandDock, textDocking, placed && pane.GetEnabledAlignment() != 0, placed && !floating);
    add(commandTabbedDocument, textTabbedDocument, !hidden && pane.CanBeTabbedDocument(), document);
    add(commandAutoHide, textAutoHide, pane.CanAutoHide() && !floating && !pane.IsTabbed(), hidden);
    add(commandHide, textHide, !hidden && pane.CanBeClosed(), false);

    if (!pane.OnBeforeShowPaneMenu(menu)) return std::nullopt;
    return static_cast<int>(manager->TrackPopupMenu(menu.m_hMenu, point.x, point.y, &pane));
}
}

// Symbol: ?OnShowControlBarMenu@CPane@@UEAAHVCPoint@@@Z
extern "C" int MS_ABI impl__OnShowControlBarMenu_CPane__UEAAHVCPoint___Z(CPane* pThis, void* point) {
    const HWND window = pThis->m_hWnd;
    const auto command = TrackPaneMenu(*pThis, Unpack<CPoint>(point));
    if (!command) return FALSE;
    // The program can close the pane while the menu is open.
    if (PermanentWindow(window) != pThis || !pThis->OnAfterShowPaneMenu(*command)) return TRUE;

    switch (*command) {
    case commandFloat:
        if (!pThis->IsFloating())
            pThis->FloatPane(CRect(pThis->m_recentDockInfo.m_layout.m_rectRecentFloatingRect), DM_UNKNOWN, true);
        break;
    case commandDock:
        if (auto* mini = pThis->IsFloating() ? pThis->GetParentMiniFrame(FALSE) : nullptr) mini->OnDockToRecentPos();
        break;
    case commandAutoHide:
        pThis->ToggleAutoHide();
        break;
    case commandHide:
        pThis->OnPressCloseButton();
        break;
    case commandTabbedDocument:
        pThis->ConvertToTabbedDocument(TRUE);
        break;
    }
    return TRUE;
}

// Symbol: ?OnStyleChanged@CPane@@IEAAXHPEAUtagSTYLESTRUCT@@@Z
extern "C" void MS_ABI impl__OnStyleChanged_CPane__IEAAXHPEAUtagSTYLESTRUCT___Z(
    CPane* pThis, int nStyleType, STYLESTRUCT* lpStyleStruct) {
    pThis->Default();
    if (nStyleType != GWL_EXSTYLE) return;
    const DWORD changed = lpStyleStruct->styleOld ^ lpStyleStruct->styleNew;
    if (changed & WS_EX_LAYOUTRTL) pThis->OnRTLChanged((lpStyleStruct->styleNew & WS_EX_LAYOUTRTL) != 0);
}

// Symbol: ?PrepareToDock@CPane@@UEAAXPEAVCDockSite@@W4AFX_DOCK_METHOD@@@Z
extern "C" void MS_ABI impl__PrepareToDock_CPane__UEAAXPEAVCDockSite__W4AFX_DOCK_METHOD___Z(
    CPane* pThis, void* pDockBar, int dockMethod) {
    auto* site = static_cast<CDockSite*>(pDockBar);
    // The old site must not keep a pane that leaves it without UndockPane.
    if (auto* previous = SiteOf(*pThis); previous && previous != site && pThis->m_pDockBarRow)
        previous->RemovePane(pThis, DM_UNKNOWN);
    pThis->m_pParentDockBar = reinterpret_cast<CDockBar*>(site);
    pThis->RemoveFromMiniframe(site, static_cast<AFX_DOCK_METHOD>(dockMethod));
    pThis->SetPaneStyle((pThis->GetPaneStyle() & ~CBRS_FLOATING) | CBRS_BORDER_ANY);
    if (site) pThis->SetPaneAlignment(site->GetCurrentAlignment());
}

// Symbol: ?RemoveFromMiniframe@CPane@@MEAAXPEAVCWnd@@W4AFX_DOCK_METHOD@@@Z
extern "C" void MS_ABI impl__RemoveFromMiniframe_CPane__MEAAXPEAVCWnd__W4AFX_DOCK_METHOD___Z(
    CPane* pThis, CWnd* pNewParent, int dockMethod) {
    auto* previous = PermanentWindow(::GetParent(pThis->m_hWnd));
    auto* mini = pThis->GetParentMiniFrame(FALSE);
    pThis->OnBeforeChangeParent(pNewParent, FALSE);
    if (pNewParent) ReparentPane(pThis->m_hWnd, pNewParent->m_hWnd);
    if (mini) {
        ForgetFloatingFrame(*pThis);
        if (dockMethod == DM_MOUSE) {
            // The frame has the mouse until the user releases the button.
            pThis->m_hwndMiniFrameToBeClosed = mini->m_hWnd;
            mini->RemovePane(pThis, FALSE, TRUE);
            ::ShowWindow(pThis->m_hwndMiniFrameToBeClosed, SW_HIDE);
        } else {
            mini->RemovePane(pThis, FALSE, FALSE);
        }
    }
    pThis->OnAfterChangeParent(previous);
}

// Symbol: ?SaveState@CPane@@UEAAHPEB_WHI@Z
extern "C" int MS_ABI impl__SaveState_CPane__UEAAHPEB_WHI_Z(
    CPane* pThis, const wchar_t* lpszProfileName, int nIndex, unsigned int uiID) {
    impl__SaveState_CBasePane__UEAAHPEB_WHI_Z(pThis, lpszProfileName, nIndex, uiID);

    auto& recent = pThis->m_recentDockInfo.m_layout;
    auto* mini = pThis->IsFloating() ? pThis->GetParentMiniFrame(FALSE) : nullptr;
    if (mini) {
        ::GetWindowRect(mini->m_hWnd, &recent.m_rectRecentFloatingRect);
    } else if (pThis->m_hWnd) {   // The bar of a popup menu is saved without a window.
        impl__CalcRecentDockedRect_CPane__QEAAXXZ(pThis);
        recent.m_dwRecentAlignmentToFrame = pThis->GetCurrentAlignment();
        if (SiteOf(*pThis) && RowOf(*pThis))
            recent.m_nRecentRowIndex = impl__FindRowIndex_CDockSite__QEAAHPEAVCDockingPanesRow___Z(SiteOf(*pThis), RowOf(*pThis));
    }

    StoreOwner owner;
    CSettingsStore& store = owner.Create(FALSE);
    if (!store.CreateKey(StateSection(*pThis, lpszProfileName, nIndex, uiID))) return FALSE;
    store.Write(idValue, static_cast<int>(pThis->m_nID));
    store.Write(floatingRectValue, CRect(recent.m_rectRecentFloatingRect));
    store.Write(dockedRectValue, CRect(recent.m_recentSliderInfo.m_rectDockedRect));
    store.Write(alignmentValue, recent.m_dwRecentAlignmentToFrame);
    store.Write(rowValue, recent.m_nRecentRowIndex);
    store.Write(floatingValue, static_cast<int>(mini != nullptr));
    store.Write(widthValue, pThis->m_nMRUWidth);
    store.Write(pinValue, static_cast<int>(pThis->m_bPinState));
    return TRUE;
}

// Symbol: ?SetActiveInGroup@CPane@@UEAAXH@Z
extern "C" void MS_ABI impl__SetActiveInGroup_CPane__UEAAXH_Z(CPane* pThis, int bActive) { pThis->m_bActiveInGroup = bActive; }

// Symbol: ?SetBorders@CPane@@QEAAXHHHH@Z
extern "C" void MS_ABI impl__SetBorders_CPane__QEAAXHHHH_Z(
    CPane* pThis, int cxLeft, int cyTop, int cxRight, int cyBottom) {
    pThis->m_cxLeftBorder = cxLeft;
    pThis->m_cyTopBorder = cyTop;
    pThis->m_cxRightBorder = cxRight;
    pThis->m_cyBottomBorder = cyBottom;
}

// Symbol: ?SetBorders@CPane@@QEAAXPEBUtagRECT@@@Z
extern "C" void MS_ABI impl__SetBorders_CPane__QEAAXPEBUtagRECT___Z(CPane* pThis, const RECT* lpRect) {
    if (!lpRect) return;
    impl__SetBorders_CPane__QEAAXHHHH_Z(pThis, lpRect->left, lpRect->top, lpRect->right, lpRect->bottom);
}

// Symbol: ?SetDockState@CPane@@UEAAXPEAVCDockingManager@@@Z
extern "C" void MS_ABI impl__SetDockState_CPane__UEAAXPEAVCDockingManager___Z(
    CPane* pThis, CDockingManager* pDockManager) {
    // The state of the floating frames brings their panes back.
    if (!pDockManager || pThis->m_bRecentFloatingState) return;
    const auto& recent = pThis->m_recentDockInfo.m_layout;
    auto* site = pDockManager->FindDockSite(recent.m_dwRecentAlignmentToFrame, TRUE);
    if (!site) return;
    const RECT docked = recent.m_recentSliderInfo.m_rectDockedRect;
    pDockManager->DockPane(pThis, site->GetDockSiteID(), &docked);
    site->ShowPane(pThis, pThis->GetRecentVisibleState(), TRUE, FALSE);
}

// Symbol: ?SetDragMode@CPane@@MEAAXH@Z
extern "C" void MS_ABI impl__SetDragMode_CPane__MEAAXH_Z(CPane* pThis, int bOnOff) { pThis->m_bDragMode = bOnOff; }

// Symbol: ?SetVirtualRect@CPane@@QEAAXAEBVCRect@@H@Z
extern "C" void MS_ABI impl__SetVirtualRect_CPane__QEAAXAEBVCRect__H_Z(
    CPane* pThis, const RECT* pRect, int bMapToParent) {
    RECT virtualRect = *pRect;
    if (bMapToParent && pThis->m_hWnd) ::MapWindowPoints(pThis->m_hWnd, ::GetParent(pThis->m_hWnd), Points(virtualRect), 2);
    pThis->m_rectVirtual = CRect(virtualRect);
}

// Symbol: ?StoreRecentDockSiteInfo@CPane@@MEAAXXZ
extern "C" void MS_ABI impl__StoreRecentDockSiteInfo_CPane__MEAAXXZ(CPane* pThis) {
    auto& recent = pThis->m_recentDockInfo.m_layout;
    recent.m_pRecentDockBar = SiteOf(*pThis);
    recent.m_pRecentDockBarRow = RowOf(*pThis);
    if (recent.m_pRecentDockBar && recent.m_pRecentDockBarRow)
        recent.m_nRecentRowIndex = impl__FindRowIndex_CDockSite__QEAAHPEAVCDockingPanesRow___Z(
            recent.m_pRecentDockBar, recent.m_pRecentDockBarRow);
    impl__CalcRecentDockedRect_CPane__QEAAXXZ(pThis);
}

// Symbol: ?StretchPaneDeferWndPos@CPane@@UEAAHHAEAPEAX@Z
extern "C" int MS_ABI impl__StretchPaneDeferWndPos_CPane__UEAAHHAEAPEAX_Z(
    CPane* pThis, int nLength, void** phdwp) {
    const int expand = pThis->GetAvailableExpandSize();
    const int shrink = pThis->GetAvailableStretchSize();
    if ((nLength > 0 && expand <= 0) || (nLength < 0 && shrink <= 0)) return 0;
    int change = nLength > 0 ? (std::min)(nLength, expand) : (std::max)(nLength, -shrink);
    pThis->OnBeforeStretch(change);
    if (!change) return 0;

    CRect bounds = BoundsInParent(*pThis);
    if (pThis->IsHorizontal()) bounds.right += change;
    else bounds.bottom += change;
    *phdwp = pThis->MoveWindow(bounds, TRUE, static_cast<HDWP>(*phdwp));
    pThis->OnAfterStretch(change);
    return change;
}

// Symbol: ?UndockPane@CPane@@UEAAXH@Z
extern "C" void MS_ABI impl__UndockPane_CPane__UEAAXH_Z(CPane* pThis, int bDelay) {
    if (auto* site = SiteOf(*pThis)) site->RemovePane(pThis, DM_UNKNOWN);
    if (!bDelay) pThis->AdjustDockingLayout(nullptr);
}

// Symbol: ?UpdateVirtualRect@CPane@@QEAAXVCPoint@@@Z
extern "C" void MS_ABI impl__UpdateVirtualRect_CPane__QEAAXVCPoint___Z(
    CPane* pThis, void* ptOffsetPacked) {
    const CPoint offset = Unpack<CPoint>(ptOffsetPacked);
    pThis->m_rectVirtual.OffsetRect(offset.x, offset.y);
}

// Symbol: ?UpdateVirtualRect@CPane@@QEAAXVCSize@@@Z
extern "C" void MS_ABI impl__UpdateVirtualRect_CPane__QEAAXVCSize___Z(
    CPane* pThis, void* sizeNewPacked) {
    if (pThis->m_hWnd) SetVirtualBounds(*pThis, Unpack<CSize>(sizeNewPacked));
}

// Symbol: ?UpdateVirtualRect@CPane@@QEAAXXZ
extern "C" void MS_ABI impl__UpdateVirtualRect_CPane__QEAAXXZ(CPane* pThis) {
    if (pThis->m_hWnd) SetVirtualBounds(*pThis, pThis->CalcFixedLayout(FALSE, pThis->IsHorizontal()));
}
