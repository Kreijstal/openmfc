// CBaseTabbedPane — OpenMFC implementation.
// Sources: mfccore.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/MultiPaneFrameSupport.h"
#include "detail/MfccoreSupport.h"
#include "detail/Pane15MsgmapSupport.h"
#include <algorithm>
#include <cstdint>
#include <cstring>
#include <utility>
#include <vector>
#include "detail/VirtualCall.h"

static_assert(sizeof(CBaseTabbedPane) == 0x518);

// The existing thunk calls the virtual CanFloat method on this object.
extern "C" int MS_ABI impl__CanFloat_CBasePane__UEBAHXZ(const CBasePane* pThis);
extern "C" void MS_ABI impl__RecalcLayout_CPane__UEAAXXZ(CPane* pThis);
extern "C" void MS_ABI impl__OnNcDestroy_CPane__IEAAXXZ(CPane* pThis);
extern "C" void MS_ABI impl__OnSetFocus_CDockablePane__IEAAXPEAVCWnd___Z(
    CDockablePane* pThis, CWnd* pOldWnd);
extern "C" void MS_ABI impl__OnSize_CBasePane__IEAAXIHH_Z(
    CBasePane* pThis, unsigned int nType, int cx, int cy);
extern "C" void MS_ABI impl__StoreRecentDockSiteInfo_CDockablePane__MEAAXXZ(CDockablePane* pThis);
extern "C" int MS_ABI impl__GetTabFromHwnd_CMFCBaseTabCtrl__UEBAHPEAUHWND_____Z(const CMFCBaseTabCtrl*, HWND);
extern "C" int MS_ABI impl__IsTabVisible_CMFCBaseTabCtrl__UEBAHH_Z(const CMFCBaseTabCtrl*, int);
extern "C" int MS_ABI impl__GetTabID_CMFCBaseTabCtrl__QEBAHH_Z(const CMFCBaseTabCtrl* pThis, int iTab);
extern "C" CWnd* MS_ABI impl__GetActiveWnd_CMFCBaseTabCtrl__UEBAPEAVCWnd__XZ(const CMFCBaseTabCtrl* pThis);
extern "C" std::int32_t impl__m_bHandleMinSize_CPane__2HA;
extern "C" CMFCAutoHideBar* MS_ABI impl__SetAutoHideMode_CDockablePane__UEAAPEAVCMFCAutoHideBar__HKPEAV2_H_Z(
    CDockablePane* pane, BOOL mode, DWORD alignment, CMFCAutoHideBar* bar, BOOL useTimer);
extern "C" void MS_ABI impl__UpdateVisibleState_CMFCAutoHideBar__QEAAXXZ(CMFCAutoHideBar* bar);
extern "C" void MS_ABI impl__OnBeforeChangeParent_CDockablePane__UEAAXPEAVCWnd__H_Z(
    CDockablePane* pThis, CWnd* pWndNewParent, int bDelay);
extern "C" void MS_ABI impl__OnAfterChangeParent_CDockablePane__UEAAXPEAVCWnd___Z(
    CDockablePane* pThis, CWnd* pWndOldParent);
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CAutoHideDockSite__SAPEAUCRuntimeClass__XZ();
extern "C" void MS_ABI impl__RepositionPanes_CAutoHideDockSite__UEAAXAEAVCRect___Z(void* pThis, CRect* pRect);
extern "C" void MS_ABI impl__RepositionPanes_CDockSite__UEAAXAEAVCRect___Z(void* pThis, CRect* pRect);
extern "C" CMDIChildWndEx* MS_ABI impl__ControlBarToTabbedDocument_CMDIFrameWndEx__UEAAPEAVCMDIChildWndEx__PEAVCDockablePane___Z(
    CMDIFrameWndEx* pThis, CDockablePane* pBar);
extern "C" int MS_ABI impl__RemovePane_CBaseTabbedPane__UEAAHPEAVCWnd___Z(CBaseTabbedPane* pThis, CWnd* pBar);
extern "C" void MS_ABI impl__ShowPane_CDockablePane__UEAAXHHH_Z(CDockablePane* pThis, int bShow, int bDelay, int bActivate);
extern "C" void MS_ABI impl__EnableGripper_CDockablePane__UEAAXH_Z(CDockablePane* pThis, int bEnable);
extern "C" void MS_ABI impl__StoreRecentTabRelatedInfo_CDockablePane__MEAAXXZ(CDockablePane* pThis);
extern "C" int MS_ABI impl__DockPane_CPane__UEAAHPEAVCBasePane__PEBUtagRECT__W4AFX_DOCK_METHOD___Z(
    CPane* pThis, CBasePane* pDockBar, const RECT* lpRect, int dockMethod);
extern "C" int MS_ABI impl__Dock_CDockablePane__MEAAHPEAVCBasePane__PEBUtagRECT__W4AFX_DOCK_METHOD___Z(
    CDockablePane* pThis, CBasePane* pTargetBar, const RECT* lpRect, int dockMethod);
extern "C" int MS_ABI impl__GetVisibleTabsNum_CMFCBaseTabCtrl__UEBAHXZ(const CMFCBaseTabCtrl* pThis);
extern "C" int MS_ABI impl__SetActiveTab_CMFCTabCtrl__UEAAHH_Z(CMFCTabCtrl* pThis, int iTab);
extern "C" void MS_ABI impl__RecalcLayout_CMFCTabCtrl__UEAAXXZ(CMFCTabCtrl* pThis);
extern "C" CWnd* MS_ABI impl__GetFirstVisibleTab_CBaseTabbedPane__UEAAPEAVCWnd__AEAH_Z(
    CBaseTabbedPane* pThis, int* pTabNumber);
extern "C" int MS_ABI impl__GetTabLabel_CMFCBaseTabCtrl__UEBAHHAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
    const CMFCBaseTabCtrl* pThis, int iTab, CString& strLabel);
extern "C" void MS_ABI impl__SetWindowTextW_CWnd__QEAAXPEB_W_Z(CWnd* pThis, const wchar_t* lpszString);
extern "C" void* MS_ABI impl__GetParentMiniFrame_CBasePane__UEBAPEAVCPaneFrameWnd__H_Z(
    const CBasePane* pThis, int bNoAssert);
extern "C" void* MS_ABI impl__GetDockSiteFrameWnd_CBasePane__UEBAPEAVCWnd__XZ(const CBasePane* pThis);
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMultiPaneFrameWnd__SAPEAUCRuntimeClass__XZ();
extern "C" void MS_ABI impl__OnPaneRecalcLayout_CPaneFrameWnd__UEAAXXZ(void* pThis);
extern "C" void MS_ABI impl__OnPaneRecalcLayout_CMultiPaneFrameWnd__UEAAXXZ(void* pThis);
extern "C" CDockingManager* MS_ABI impl__GetDockingManager_CGlobalUtils__QEAAPEAVCDockingManager__PEAVCWnd___Z(
    CGlobalUtils* pThis, CWnd* pWnd);
extern "C" void MS_ABI impl__ForceAdjustLayout_CGlobalUtils__QEAAXPEAVCDockingManager__HH_Z(
    void* pThis, CDockingManager* pDockManager, int bForce, int bForceInvisible);
extern "C" unsigned char impl__afxGlobalUtils__3VCGlobalUtils__A[16];

namespace {
// m_arDefaultTabsOrder (retail CArray<int,int> at +0x4f0, afxbasetabbedpane.h:170)
// lives in the 0x28-byte _defaultTabOrderStorage: vfptr +0x0, m_pData +0x8,
// m_nSize +0x10, m_nMaxSize +0x18, m_nGrowBy +0x20 (afxtempl.h CArray order).
// OpenMFC does not construct a CArray there, so the two operations retail
// inlines on it -- SetSize (the unexported template body at mfc140u RVA
// 0x15034) and Add -- are reproduced over that view, with CArray's own
// allocation rules (new BYTE[] / delete[], grow-by heuristic of afxtempl.h).
struct DefaultTabsOrderView {
    void* vfptr;
    int* m_pData;
    INT_PTR m_nSize;
    INT_PTR m_nMaxSize;
    INT_PTR m_nGrowBy;
};
static_assert(sizeof(DefaultTabsOrderView) == 0x28, "CArray<int,int> is 0x28 bytes");

DefaultTabsOrderView* DefaultTabsOrder(CBaseTabbedPane* pThis) {
    return reinterpret_cast<DefaultTabsOrderView*>(reinterpret_cast<unsigned char*>(pThis) + 0x4f0);
}

void DefaultTabsOrderSetSize(DefaultTabsOrderView* a, INT_PTR nNewSize) {
    if (nNewSize < 0) AfxThrowInvalidArgException();
    if (nNewSize == 0) {
        delete[] reinterpret_cast<BYTE*>(a->m_pData);
        a->m_pData = nullptr;
        a->m_nSize = a->m_nMaxSize = 0;
    } else if (a->m_pData == nullptr) {
        const INT_PTR nAlloc = std::max(nNewSize, a->m_nGrowBy);
        a->m_pData = reinterpret_cast<int*>(new BYTE[static_cast<size_t>(nAlloc) * sizeof(int)]);
        std::memset(a->m_pData, 0, static_cast<size_t>(nAlloc) * sizeof(int));
        a->m_nSize = nNewSize;
        a->m_nMaxSize = nAlloc;
    } else if (nNewSize <= a->m_nMaxSize) {
        if (nNewSize > a->m_nSize)
            std::memset(a->m_pData + a->m_nSize, 0, static_cast<size_t>(nNewSize - a->m_nSize) * sizeof(int));
        a->m_nSize = nNewSize;
    } else {
        INT_PTR nGrowBy = a->m_nGrowBy;
        if (nGrowBy == 0) nGrowBy = std::min<INT_PTR>(1024, std::max<INT_PTR>(4, a->m_nSize / 8));
        const INT_PTR nNewMax = std::max(nNewSize, a->m_nMaxSize + nGrowBy);
        int* pNew = reinterpret_cast<int*>(new BYTE[static_cast<size_t>(nNewMax) * sizeof(int)]);
        std::memcpy(pNew, a->m_pData, static_cast<size_t>(a->m_nSize) * sizeof(int));
        std::memset(pNew + a->m_nSize, 0, static_cast<size_t>(nNewSize - a->m_nSize) * sizeof(int));
        delete[] reinterpret_cast<BYTE*>(a->m_pData);
        a->m_pData = pNew;
        a->m_nSize = nNewSize;
        a->m_nMaxSize = nNewMax;
    }
}

struct TabbedPaneAccess : CBaseTabbedPane {
    static BOOL CaptionFromTab(const CBaseTabbedPane* p) {
        return p->*(&TabbedPaneAccess::m_bSetCaptionTextToTabName);
    }
};
BOOL TabbedPaneSetsCaptionText(const CBaseTabbedPane* p) {
    return TabbedPaneAccess::CaptionFromTab(p);
}

void RecordTabMembership(CWnd* window, CWnd* parent, BOOL tabbed) {
    if (!window->IsKindOf(RUNTIME_CLASS(CDockablePane))) return;
    std::lock_guard<std::mutex> lock(g_paneCoreStateMutex_Mfccore);
    auto& state = g_paneCoreState_Mfccore[window];
    state.tabbed = tabbed;
    state.tabWindow = tabbed && parent ? parent->m_hWnd : nullptr;
    state.parent = parent;
}
}

void openmfc::detail::FinishTabInsertion(CBaseTabbedPane& group, CWnd& pane, HWND previous) {
    if (previous != ::GetParent(group.m_hWnd) && pane.IsKindOf(RUNTIME_CLASS(CPane)))
        static_cast<CPane&>(pane).ReleaseFloatingFrame();
    RecordTabMembership(&pane, group.GetTabs(), TRUE);
}

// Symbol: ??0CBaseTabbedPane@@QEAA@H@Z
extern "C" void* MS_ABI impl___0CBaseTabbedPane__QEAA_H_Z(void* pThis, int iStyle) { return new (pThis) CBaseTabbedPane(iStyle); }
// Symbol: ??1CBaseTabbedPane@@UEAA@XZ
extern "C" void MS_ABI impl___1CBaseTabbedPane__UEAA_XZ(CBaseTabbedPane* pThis) { if (pThis) pThis->CBaseTabbedPane::~CBaseTabbedPane(); }
CBaseTabbedPane::CBaseTabbedPane(int) {
    static_assert(offsetof(CBaseTabbedPane, m_bAutoDestroy) == 0x4e0);
    static_assert(offsetof(CBaseTabbedPane, m_pTabWnd) == 0x4e8);
    static_assert(offsetof(CBaseTabbedPane, _defaultTabOrderStorage) == 0x4f0);   // m_arDefaultTabsOrder
    static_assert(offsetof(CBaseTabbedPane, m_bSetCaptionTextToTabName) == 0x4e4);
}

CBaseTabbedPane::~CBaseTabbedPane() {
    m_bAutoDestroy = FALSE;
    if (m_hWnd) DestroyWindow();
    delete m_pTabWnd;
    // Retail's member CArray destructor frees m_arDefaultTabsOrder's buffer.
    DefaultTabsOrderSetSize(DefaultTabsOrder(this), 0);
}

const AFX_MSGMAP* AFXAPI CBaseTabbedPane::GetThisMessageMap() {
    return &openmfc::detail::pane15msgmap::classCBaseTabbedPane_msgmap;
}

const AFX_MSGMAP* CBaseTabbedPane::GetMessageMap() const {
    return GetThisMessageMap();
}

void CBaseTabbedPane::PostNcDestroy() {
    CDockablePane::PostNcDestroy();
    delete std::exchange(m_pTabWnd, nullptr);
    if (m_bAutoDestroy) delete this;
}

void CBaseTabbedPane::OnSize(UINT, int, int) {
    Default();
    RecalcLayout();
}

void CBaseTabbedPane::RecalcLayout() {
    if (!m_pTabWnd || !m_pTabWnd->m_hWnd) return;
    RECT client{};
    ::GetClientRect(m_hWnd, &client);
    ::SetWindowPos(m_pTabWnd->m_hWnd, nullptr, 0, 0, client.right, client.bottom,
        SWP_NOACTIVATE | SWP_NOZORDER);
}

extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCOutlookBarTabCtrl__SAPEAUCRuntimeClass__XZ();
extern "C" int MS_ABI impl__SetActiveTab_CMFCOutlookBarTabCtrl__UEAAHH_Z(void*, int);
namespace {
void ActivatePaneTab(CMFCBaseTabCtrl* tabs, int index) {
    if (tabs->IsKindOf(impl__GetThisClass_CMFCOutlookBarTabCtrl__SAPEAUCRuntimeClass__XZ()))
        openmfc::detail::Virtual<135>(impl__SetActiveTab_CMFCOutlookBarTabCtrl__UEAAHH_Z)(tabs, index);
    else if (tabs->IsKindOf(RUNTIME_CLASS(CMFCTabCtrl)))
        static_cast<CMFCTabCtrl*>(tabs)->ActivateTab(index);
    else
        tabs->SetActiveTab(index);
}
}

BOOL CBaseTabbedPane::AddTab(CWnd* window, BOOL visible, BOOL activate, BOOL detachable) {
    return InsertTab(window, -1, visible, activate, detachable);
}

BOOL CBaseTabbedPane::InsertTab(CWnd* window, int index, BOOL visible, BOOL activate, BOOL detachable) {
    if (!m_pTabWnd || !m_pTabWnd->m_hWnd || !window || window == this || !window->m_hWnd) return FALSE;
    const int existing = openmfc::detail::Virtual<137>(impl__GetTabFromHwnd_CMFCBaseTabCtrl__UEBAHPEAUHWND_____Z)(m_pTabWnd, window->m_hWnd);
    if (existing >= 0) return ShowTab(window, visible, activate);
    const HWND oldParent = ::GetParent(window->m_hWnd);
    if (oldParent != m_pTabWnd->m_hWnd) {
        ::SetLastError(ERROR_SUCCESS);
        if (!::SetParent(window->m_hWnd, m_pTabWnd->m_hWnd) && ::GetLastError() != ERROR_SUCCESS) return FALSE;
    }
    if (index < 0 || index > m_pTabWnd->GetTabsCount()) index = m_pTabWnd->GetTabsCount();
    if (!m_pTabWnd->InsertTab(window, nullptr, index, static_cast<UINT>(-1), detachable)) {
        if (oldParent != m_pTabWnd->m_hWnd) ::SetParent(window->m_hWnd, oldParent);
        return FALSE;
    }
    openmfc::detail::FinishTabInsertion(*this, *window, oldParent);
    m_pTabWnd->ShowTab(index, visible, TRUE, FALSE);
    if (visible && activate) ActivatePaneTab(m_pTabWnd, index);
    return TRUE;
}

BOOL CBaseTabbedPane::RemovePane(CWnd* window) {
    if (!m_pTabWnd || !window || !window->m_hWnd) return FALSE;
    const int index = openmfc::detail::Virtual<137>(impl__GetTabFromHwnd_CMFCBaseTabCtrl__UEBAHPEAUHWND_____Z)(m_pTabWnd, window->m_hWnd);
    if (!m_pTabWnd->RemoveTab(index)) return FALSE;
    if (::GetParent(window->m_hWnd) == m_pTabWnd->m_hWnd) {
        const HWND parent = ::GetParent(m_hWnd);
        RECT bounds{};
        ::GetWindowRect(window->m_hWnd, &bounds);
        ::MapWindowPoints(nullptr, parent, reinterpret_cast<POINT*>(&bounds), 2);
        ::SetParent(window->m_hWnd, parent);
        ::SetWindowPos(window->m_hWnd, nullptr, bounds.left, bounds.top, bounds.right - bounds.left,
            bounds.bottom - bounds.top, SWP_NOACTIVATE | SWP_NOZORDER);
        RecordTabMembership(window, static_cast<CWnd*>(CWnd::FromHandlePermanent(parent)), FALSE);
    }
    return TRUE;
}

BOOL CBaseTabbedPane::ShowTab(CWnd* window, BOOL show, BOOL activate) {
    if (!m_pTabWnd || !window || !window->m_hWnd) return FALSE;
    const int index = openmfc::detail::Virtual<137>(impl__GetTabFromHwnd_CMFCBaseTabCtrl__UEBAHPEAUHWND_____Z)(m_pTabWnd, window->m_hWnd);
    if (!m_pTabWnd->ShowTab(index, show, TRUE, FALSE)) return FALSE;
    if (show && activate) ActivatePaneTab(m_pTabWnd, index);
    return TRUE;
}

// Symbol: ?AddTab@CBaseTabbedPane@@UEAAHPEAVCWnd@@HHH@Z
extern "C" int MS_ABI impl__AddTab_CBaseTabbedPane__UEAAHPEAVCWnd__HHH_Z(
    CBaseTabbedPane* pThis, CWnd* pNewBar, int bVisible, int bSetActive, int bDetachable) {
    return pThis && pThis->CBaseTabbedPane::AddTab(pNewBar, bVisible, bSetActive, bDetachable);
}

extern "C" void MS_ABI impl__ApplyRestoredTabInfo_CMFCBaseTabCtrl__UEAAXH_Z(CMFCBaseTabCtrl*, int);
extern "C" void MS_ABI impl__Serialize_CMFCBaseTabCtrl__UEAAXAEAVCArchive___Z(CMFCBaseTabCtrl*, CArchive&);
extern "C" int MS_ABI impl__LoadState_CPane__UEAAHPEB_WHI_Z(CPane*, const wchar_t*, int, UINT);
extern "C" int MS_ABI impl__SaveState_CPane__UEAAHPEB_WHI_Z(CPane*, const wchar_t*, int, UINT);

// Symbol: ?ApplyRestoredTabInfo@CBaseTabbedPane@@UEAAXH@Z
extern "C" void MS_ABI impl__ApplyRestoredTabInfo_CBaseTabbedPane__UEAAXH_Z(
    CBaseTabbedPane* group, int useTabIndexes) {
    if (group && group->GetTabs())
        openmfc::detail::Virtual<150>(impl__ApplyRestoredTabInfo_CMFCBaseTabCtrl__UEAAXH_Z)(group->GetTabs(), useTabIndexes);
}

// OpenMFC approximation: retail RVA 0x140c0 (mfc140u) tail-jumps to the full CBasePane::CanFloat body at RVA 0xc7c0 (mfc140u). The existing base thunk dispatches to CPane::CanFloat here (TRUE), so this preserves the local base-class behavior but not retail's docking checks.
// Symbol: ?CanFloat@CBaseTabbedPane@@UEBAHXZ
extern "C" int MS_ABI impl__CanFloat_CBaseTabbedPane__UEBAHXZ(const CBaseTabbedPane* pThis) {
    return impl__CanFloat_CBasePane__UEBAHXZ(static_cast<const CBasePane*>(pThis));
}

// Symbol: ?ConvertToTabbedDocument@CBaseTabbedPane@@UEAAXH@Z
extern "C" void MS_ABI impl__ConvertToTabbedDocument_CBaseTabbedPane__UEAAXH_Z(
    CBaseTabbedPane* group, int activeOnly) {
    if (!group || !group->GetTabs()) return;
    auto* site = reinterpret_cast<CWnd*>(group->m_pDockSite);
    if (!site || !site->IsKindOf(RUNTIME_CLASS(CMDIFrameWndEx))) return;
    auto* frame = static_cast<CMDIFrameWndEx*>(site);
    auto* tabs = group->GetTabs();
    std::vector<HWND> panes;
    for (int index = 0; index < tabs->GetTabsCount(); ++index) {
        if (activeOnly && index != tabs->GetActiveTab()) continue;
        if (!openmfc::detail::Virtual<161>(impl__IsTabVisible_CMFCBaseTabCtrl__UEBAHH_Z)(tabs, index)) continue;
        auto* tab = tabs->GetTabWnd(index);
        if (tab && tab->IsKindOf(RUNTIME_CLASS(CDockablePane))) panes.push_back(tab->m_hWnd);
    }
    for (HWND hwnd : panes) {
        auto* tab = static_cast<CWnd*>(CWnd::FromHandlePermanent(hwnd));
        if (tab && tab->IsKindOf(RUNTIME_CLASS(CDockablePane)))
            frame->ControlBarToTabbedDocument(static_cast<CDockablePane*>(tab));
    }
}

// Symbol: ?DetachPane@CBaseTabbedPane@@UEAAHPEAVCWnd@@H@Z
extern "C" int MS_ABI impl__DetachPane_CBaseTabbedPane__UEAAHPEAVCWnd__H_Z(
    CBaseTabbedPane* pThis, CWnd* pBar, int bHide) {
    if (!pThis || !pThis->RemovePane(pBar)) return FALSE;
    ::ShowWindow(pBar->m_hWnd, bHide ? SW_HIDE : SW_SHOWNOACTIVATE);
    return TRUE;
}

// CBaseTabbedPane::Dock -- transcribed from retail mfc140u entry RVA 0x147b0:
//     CPaneFrameWnd* pMiniFrame = GetParentMiniFrame();                 // vslot 140
//     int nTabsNum = m_pTabWnd->GetTabsNum();                          // tab vslot 109
//     BOOL bAllHaveRecent = TRUE;
//     if (pMiniFrame != NULL)
//         for (int i = 0; i < nTabsNum; i++)
//             if (m_pTabWnd->IsTabDetachable(i)) {                     // tab vslot 126
//                 CWnd* p = m_pTabWnd->GetTabWnd(i);                   // tab vslot 110
//                 if (p && p->IsKindOf(RUNTIME_CLASS(CDockablePane)) &&
//                     p->m_recentDockInfo.m_recentSliderInfo.m_pRecentBarContainer == NULL &&    // +0x358
//                     p->m_recentDockInfo.m_recentSliderInfo.m_pRecentContainerOfTabWnd == NULL) // +0x360
//                 { bAllHaveRecent = FALSE; break; }
//             }
//     if (dockMethod != DM_DBL_CLICK || !bAllHaveRecent)
//         return CDockablePane::Dock(pTargetBar, lpRect, dockMethod);
//     if (pMiniFrame != NULL ? m_recentDockInfo.m_recentSliderInfo.m_pRecentBarContainer   // +0x358
//                            : m_recentDockInfo.m_recentMiniFrameInfo.m_pRecentBarContainer) // +0x3c0
//         return CDockablePane::Dock(pTargetBar, lpRect, DM_DBL_CLICK);
//     ShowPane(FALSE, TRUE, FALSE);                                    // vslot 139
//     int nNonDetachedCount = 0;
//     for (int i = nTabsNum - 1; i >= 0; i--) {
//         CWnd* p = m_pTabWnd->GetTabWnd(i);
//         CDockablePane* pBar = (p && IsKindOf(CDockablePane)) ? p : NULL;
//         BOOL bVisible = m_pTabWnd->IsTabVisible(i);                   // tab vslot 161
//         BOOL bDetachable = m_pTabWnd->IsTabDetachable(i);
//         if (pBar && bVisible && bDetachable) {
//             m_pTabWnd->RemoveTab(i, FALSE);                          // tab vslot 104
//             pBar->EnableGripper(TRUE);                               // vslot 126
//             pBar->StoreRecentTabRelatedInfo();                       // vslot 224
//             pBar->DockPane(pBar, lpRect, DM_DBL_CLICK);              // vslot 128
//         } else nNonDetachedCount++;
//     }
//     if (nNonDetachedCount > 0) {
//         if (m_pTabWnd->GetVisibleTabsNum() == 0) {                   // tab vslot 107
//             ShowPane(FALSE, TRUE, FALSE); return TRUE;
//         }
//         if (m_pTabWnd->GetActiveTab() == -1) {                       // tab vslot 133
//             int iTab = -1; GetFirstVisibleTab(iTab);                 // vslot 246
//             m_pTabWnd->SetActiveTab(iTab);                           // tab vslot 135
//         }
//         m_pTabWnd->RecalcLayout();                                   // tab vslot 99
//         ShowPane(TRUE, TRUE, FALSE);
//         return CDockablePane::Dock(pTargetBar, lpRect, DM_DBL_CLICK);  // 0x43d10
//     }
//     DestroyWindow();                                                 // CWnd vslot 26
//     return FALSE;
// Slots were resolved from the CMFCTabCtrl (mfc140u RVA 0x3125d0) and
// CTabbedPane (0x3117e8) vftables. Deviation: with no pane/tab vtables modeled,
// the bodies those slots hold (CDockablePane::ShowPane/EnableGripper/
// StoreRecentTabRelatedInfo, CPane::DockPane, this class's GetFirstVisibleTab,
// the CMFCBaseTabCtrl/CMFCTabCtrl members) are called directly.
// Symbol: ?Dock@CBaseTabbedPane@@MEAAHPEAVCBasePane@@PEBUtagRECT@@W4AFX_DOCK_METHOD@@@Z
extern "C" int MS_ABI impl__Dock_CBaseTabbedPane__MEAAHPEAVCBasePane__PEBUtagRECT__W4AFX_DOCK_METHOD___Z(
    CBaseTabbedPane* pThis, CBasePane* pTargetBar, const RECT* pRect, int dockMethod) {
    if (pThis == nullptr) return FALSE;
    constexpr int kDockMethodDblClick = 2;   // DM_DBL_CLICK (afxbasepane.h AFX_DOCK_METHOD)
    CMFCTabCtrl* pTabs = pThis->GetTabs();
    if (pTabs == nullptr) {   // deviation: retail dereferences m_pTabWnd unconditionally
        return impl__Dock_CDockablePane__MEAAHPEAVCBasePane__PEBUtagRECT__W4AFX_DOCK_METHOD___Z(
            pThis, pTargetBar, pRect, dockMethod);
    }
    void* pMiniFrame = openmfc::detail::Virtual<140>(impl__GetParentMiniFrame_CBasePane__UEBAPEAVCPaneFrameWnd__H_Z)(pThis, FALSE);
    const int nTabsNum = pTabs->GetTabsCount();
    BOOL bAllHaveRecent = TRUE;
    if (pMiniFrame != nullptr) {
        for (int i = 0; i < nTabsNum; i++) {
            if (!pTabs->IsTabDetachable(i)) continue;
            CWnd* pWnd = pTabs->GetTabWnd(i);
            if (pWnd == nullptr || !pWnd->IsKindOf(RUNTIME_CLASS(CDockablePane))) continue;
            const CRecentPaneContainerInfoStorage& slider =
                static_cast<CDockablePane*>(pWnd)->m_recentDockInfo.m_layout.m_recentSliderInfo;
            if (slider.m_pRecentBarContainer == nullptr && slider.m_pRecentContainerOfTabWnd == nullptr) {
                bAllHaveRecent = FALSE;
                break;
            }
        }
    }
    if (dockMethod != kDockMethodDblClick || !bAllHaveRecent) {
        return impl__Dock_CDockablePane__MEAAHPEAVCBasePane__PEBUtagRECT__W4AFX_DOCK_METHOD___Z(
            pThis, pTargetBar, pRect, dockMethod);
    }
    const CRecentDockSiteInfoLayout& recent = pThis->m_recentDockInfo.m_layout;
    const void* pRecentContainer = pMiniFrame != nullptr
        ? recent.m_recentSliderInfo.m_pRecentBarContainer
        : recent.m_recentMiniFrameInfo.m_pRecentBarContainer;
    if (pRecentContainer != nullptr) {
        return impl__Dock_CDockablePane__MEAAHPEAVCBasePane__PEBUtagRECT__W4AFX_DOCK_METHOD___Z(
            pThis, pTargetBar, pRect, kDockMethodDblClick);
    }
    openmfc::detail::Virtual<139>(impl__ShowPane_CDockablePane__UEAAXHHH_Z)(pThis, FALSE, TRUE, FALSE);
    int nNonDetachedCount = 0;
    for (int i = nTabsNum - 1; i >= 0; i--) {
        CWnd* pWnd = pTabs->GetTabWnd(i);
        CDockablePane* pBar = (pWnd != nullptr && pWnd->IsKindOf(RUNTIME_CLASS(CDockablePane)))
            ? static_cast<CDockablePane*>(pWnd) : nullptr;
        const BOOL bVisible = openmfc::detail::Virtual<161>(impl__IsTabVisible_CMFCBaseTabCtrl__UEBAHH_Z)(pTabs, i);
        const BOOL bDetachable = pTabs->IsTabDetachable(i);
        if (pBar != nullptr && bVisible && bDetachable) {
            pTabs->RemoveTab(i, FALSE);
            openmfc::detail::Virtual<126>(impl__EnableGripper_CDockablePane__UEAAXH_Z)(pBar, TRUE);
            openmfc::detail::Virtual<224>(impl__StoreRecentTabRelatedInfo_CDockablePane__MEAAXXZ)(pBar);
            openmfc::detail::Virtual<128>(impl__DockPane_CPane__UEAAHPEAVCBasePane__PEBUtagRECT__W4AFX_DOCK_METHOD___Z)(
                pBar, pBar, pRect, kDockMethodDblClick);
        } else {
            nNonDetachedCount++;
        }
    }
    if (nNonDetachedCount > 0) {
        if (openmfc::detail::Virtual<107>(impl__GetVisibleTabsNum_CMFCBaseTabCtrl__UEBAHXZ)(pTabs) == 0) {
            openmfc::detail::Virtual<139>(impl__ShowPane_CDockablePane__UEAAXHHH_Z)(pThis, FALSE, TRUE, FALSE);
            return TRUE;
        }
        if (pTabs->GetActiveTab() == -1) {
            int iTab = -1;
            openmfc::detail::Virtual<246>(impl__GetFirstVisibleTab_CBaseTabbedPane__UEAAPEAVCWnd__AEAH_Z)(pThis, &iTab);
            openmfc::detail::Virtual<135>(impl__SetActiveTab_CMFCTabCtrl__UEAAHH_Z)(pTabs, iTab);
        }
        openmfc::detail::Virtual<99>(impl__RecalcLayout_CMFCTabCtrl__UEAAXXZ)(pTabs);
        openmfc::detail::Virtual<139>(impl__ShowPane_CDockablePane__UEAAXHHH_Z)(pThis, TRUE, TRUE, FALSE);
        return impl__Dock_CDockablePane__MEAAHPEAVCBasePane__PEBUtagRECT__W4AFX_DOCK_METHOD___Z(
            pThis, pTargetBar, pRect, kDockMethodDblClick);
    }
    pThis->DestroyWindow();   // CWnd vslot 26
    return FALSE;
}

// CBaseTabbedPane::FillDefaultTabsOrderArray -- transcribed from retail mfc140u
// entry RVA 0x14b10:
//     m_arDefaultTabsOrder.RemoveAll();                       // SetSize(0), 0x15034
//     int nTabs = m_pTabWnd->GetTabsNum();                    // tab vslot 109 (+0x368):
//                                                             //   `mov 0x150(%rcx),%eax`
//     for (int i = 0; i < nTabs; i++)
//         m_arDefaultTabsOrder.Add(m_pTabWnd->GetTabID(i));   // 0x16860
// GetTabsCount is OpenMFC's accessor for that tab count.
// Symbol: ?FillDefaultTabsOrderArray@CBaseTabbedPane@@QEAAXXZ
extern "C" void MS_ABI impl__FillDefaultTabsOrderArray_CBaseTabbedPane__QEAAXXZ(CBaseTabbedPane* pThis) {
    if (pThis == nullptr) return;
    DefaultTabsOrderView* pOrder = DefaultTabsOrder(pThis);
    DefaultTabsOrderSetSize(pOrder, 0);
    CMFCTabCtrl* pTabs = pThis->GetTabs();
    if (pTabs == nullptr) return;   // deviation: retail dereferences m_pTabWnd unconditionally
    const int nTabs = pTabs->GetTabsCount();
    for (int i = 0; i < nTabs; i++) {
        const int nID = impl__GetTabID_CMFCBaseTabCtrl__QEBAHH_Z(pTabs, i);
        const INT_PTR nIndex = pOrder->m_nSize;
        DefaultTabsOrderSetSize(pOrder, nIndex + 1);
        pOrder->m_pData[nIndex] = nID;
    }
}

// Symbol: ?FindBarByTabNumber@CBaseTabbedPane@@UEAAPEAVCWnd@@HH@Z
extern "C" CWnd* MS_ABI impl__FindBarByTabNumber_CBaseTabbedPane__UEAAPEAVCWnd__HH_Z(
    CBaseTabbedPane* pThis, int nTabNum, int bGetWrappedBar) {
    (void)bGetWrappedBar;
    return pThis && pThis->GetTabs() ? pThis->GetTabs()->GetTabWnd(nTabNum) : nullptr;
}

// Symbol: ?FindPaneByID@CBaseTabbedPane@@UEAAPEAVCWnd@@I@Z
extern "C" CWnd* MS_ABI impl__FindPaneByID_CBaseTabbedPane__UEAAPEAVCWnd__I_Z(
    CBaseTabbedPane* pThis, unsigned int uBarID) {
    auto* tabs = pThis ? pThis->GetTabs() : nullptr;
    if (!tabs) return nullptr;
    for (int i = 0; i < tabs->GetTabsCount(); ++i) {
        auto* pane = tabs->GetTabWnd(i);
        if (pane && pane->m_hWnd && static_cast<UINT>(::GetDlgCtrlID(pane->m_hWnd)) == uBarID)
            return pane;
    }
    return nullptr;
}

// Symbol: ?FloatPane@CBaseTabbedPane@@MEAAHVCRect@@W4AFX_DOCK_METHOD@@_N@Z
extern "C" int MS_ABI impl__FloatPane_CBaseTabbedPane__MEAAHVCRect__W4AFX_DOCK_METHOD___N_Z(
    CBaseTabbedPane* group, const CRect* bounds, int method, bool show) {
    return group && bounds && group->FloatPaneWindow(*static_cast<const RECT*>(*bounds), method, show);
}

// Symbol: ?FloatTab@CBaseTabbedPane@@UEAAHPEAVCWnd@@HW4AFX_DOCK_METHOD@@H@Z
extern "C" int MS_ABI impl__FloatTab_CBaseTabbedPane__UEAAHPEAVCWnd__HW4AFX_DOCK_METHOD__H_Z(
    CBaseTabbedPane* group, CWnd* window, int index, int method, int hide) {
    auto* tabs = group ? group->GetTabs() : nullptr;
    if (!tabs || !window || !window->IsKindOf(RUNTIME_CLASS(CPane))) return FALSE;
    if (index < 0) index = openmfc::detail::Virtual<137>(impl__GetTabFromHwnd_CMFCBaseTabCtrl__UEBAHPEAUHWND_____Z)(tabs, window->m_hWnd);
    if (tabs->GetTabWnd(index) != window || !tabs->IsTabDetachable(index)) return FALSE;
    auto* pane = static_cast<CPane*>(window);
    return pane->FloatPaneWindow(pane->m_recentDockInfo.m_layout.m_rectRecentFloatingRect, method, !hide);
}

// Symbol: ?GetFirstVisibleTab@CBaseTabbedPane@@UEAAPEAVCWnd@@AEAH@Z
extern "C" CWnd* MS_ABI impl__GetFirstVisibleTab_CBaseTabbedPane__UEAAPEAVCWnd__AEAH_Z(
    CBaseTabbedPane* pThis, int* pTabNumber) {
    if (pTabNumber) *pTabNumber = -1;
    auto* tabs = pThis ? pThis->GetTabs() : nullptr;
    if (!tabs) return nullptr;
    for (int i = 0; i < tabs->GetTabsCount(); ++i) {
        if (openmfc::detail::Virtual<161>(impl__IsTabVisible_CMFCBaseTabCtrl__UEBAHH_Z)(tabs, i)) {
            if (pTabNumber) *pTabNumber = i;
            return tabs->GetTabWnd(i);
        }
    }
    return nullptr;
}

// CBaseTabbedPane::GetMinSize -- transcribed from retail mfc140u entry RVA 0x14ba0:
//     if (CPane::m_bHandleMinSize) {
//         CWnd* pWnd = m_pTabWnd->GetActiveWnd();             // tab vslot 134 (+0x430)
//         if (pWnd != NULL && pWnd->IsKindOf(RUNTIME_CLASS(CDockablePane))) {
//             ((CDockablePane*)pWnd)->GetMinSize(size);       // vslot 158 (+0x4f0)
//             return;
//         }
//     }
//     size = m_sizeMin;                                       // +0x200
// Slot 158 holds the inline CBasePane body `size = m_sizeMin` (unexported, RVA
// 0x8890) for every CDockablePane class except CBaseTabbedPane, the only
// exported override in that hierarchy; the dispatch is reproduced that way.
// Symbol: ?GetMinSize@CBaseTabbedPane@@UEBAXAEAVCSize@@@Z
extern "C" void MS_ABI impl__GetMinSize_CBaseTabbedPane__UEBAXAEAVCSize___Z(
    const CBaseTabbedPane* pThis, CSize* pSize) {
    if (pThis == nullptr || pSize == nullptr) return;
    if (impl__m_bHandleMinSize_CPane__2HA != 0 && pThis->GetTabs() != nullptr) {
        CWnd* pWnd = openmfc::detail::Virtual<134>(impl__GetActiveWnd_CMFCBaseTabCtrl__UEBAPEAVCWnd__XZ)(pThis->GetTabs());
        if (pWnd != nullptr && pWnd->IsKindOf(RUNTIME_CLASS(CDockablePane))) {
            if (pWnd->IsKindOf(RUNTIME_CLASS(CBaseTabbedPane))) {
                openmfc::detail::Virtual<158>(impl__GetMinSize_CBaseTabbedPane__UEBAXAEAVCSize___Z)(
                    static_cast<const CBaseTabbedPane*>(pWnd), pSize);
            } else {
                *pSize = static_cast<const CDockablePane*>(pWnd)->m_sizeMin;
            }
            return;
        }
    }
    *pSize = pThis->m_sizeMin;
}

// CBaseTabbedPane::GetPaneIcon -- transcribed from retail mfc140u entry RVA 0x14600:
//     HICON hIcon = (HICON)::SendMessage(m_hWnd, WM_GETICON, bBigIcon, 0);
//     if (hIcon == NULL && m_pTabWnd != NULL) {
//         CWnd* pWnd = m_pTabWnd->GetActiveWnd();             // tab vslot 134 (+0x430)
//         if (pWnd != NULL) hIcon = (HICON)::SendMessage(pWnd->m_hWnd, WM_GETICON, bBigIcon, 0);
//     }
//     return hIcon;
// Symbol: ?GetPaneIcon@CBaseTabbedPane@@UEAAPEAUHICON__@@H@Z
extern "C" HICON MS_ABI impl__GetPaneIcon_CBaseTabbedPane__UEAAPEAUHICON____H_Z(
    CBaseTabbedPane* pThis, int bBigIcon) {
    if (pThis == nullptr) return nullptr;
    const WPARAM wParam = static_cast<WPARAM>(static_cast<INT_PTR>(bBigIcon));
    HICON hIcon = reinterpret_cast<HICON>(::SendMessageW(pThis->m_hWnd, WM_GETICON, wParam, 0));
    if (hIcon == nullptr && pThis->GetTabs() != nullptr) {
        CWnd* pWnd = openmfc::detail::Virtual<134>(impl__GetActiveWnd_CMFCBaseTabCtrl__UEBAPEAVCWnd__XZ)(pThis->GetTabs());
        if (pWnd != nullptr)
            hIcon = reinterpret_cast<HICON>(::SendMessageW(pWnd->m_hWnd, WM_GETICON, wParam, 0));
    }
    return hIcon;
}

// Symbol: ?GetPaneList@CBaseTabbedPane@@UEAAXAEAVCObList@@PEAUCRuntimeClass@@@Z
extern "C" void MS_ABI impl__GetPaneList_CBaseTabbedPane__UEAAXAEAVCObList__PEAUCRuntimeClass___Z(
    CBaseTabbedPane* pThis, CObList* pList, CRuntimeClass* pRTCFilter) {
    auto* tabs = pThis ? pThis->GetUnderlyingWindow() : nullptr;
    if (!tabs || !pList) return;
    for (int i = 0; i < tabs->GetTabsCount(); ++i) {
        auto* pane = tabs->GetTabWnd(i);
        if (pane && (!pRTCFilter || pane->IsKindOf(pRTCFilter))) pList->AddTail(pane);
    }
}

// Symbol: ?LoadSiblingPaneIDs@CBaseTabbedPane@@SAXAEAVCArchive@@AEAV?$CList@II@@@Z
extern "C" void MS_ABI impl__LoadSiblingPaneIDs_CBaseTabbedPane__SAXAEAVCArchive__AEAV__CList_II___Z(
    CArchive& ar, CList<UINT, UINT>& ids) {
    int count = 0;
    ar >> count;
    if (count < 0 || count > 65535) AfxThrowArchiveException(CArchiveException::badIndex, nullptr);
    std::vector<UINT> saved;
    for (int i = 0; i < count; ++i) {
        UINT id;
        ar >> id;
        saved.push_back(id);
    }
    for (auto id : saved) ids.AddTail(id);
}

// Symbol: ?LoadState@CBaseTabbedPane@@MEAAHPEB_WHI@Z
extern "C" int MS_ABI impl__LoadState_CBaseTabbedPane__MEAAHPEB_WHI_Z(
    CBaseTabbedPane* group, const wchar_t* profile, int index, UINT id) {
    if (!group) return FALSE;
    impl__LoadState_CPane__UEAAHPEB_WHI_Z(group, profile, index, id);
    auto* tabs = group->GetTabs();
    const auto* state = tabs ? FindTabCtrlState(tabs) : nullptr;
    if (state) {
        const auto pages = state->tabs;
        for (const auto& page : pages)
            if (page.window && page.window->IsKindOf(RUNTIME_CLASS(CPane)))
                openmfc::detail::Virtual<141>(impl__LoadState_CPane__UEAAHPEB_WHI_Z)(static_cast<CPane*>(page.window), profile, index, id);
    }
    return TRUE;
}

// CBaseTabbedPane::OnChangeActiveTab (AFX_WM_CHANGE_ACTIVE_TAB handler) --
// transcribed from retail mfc140u entry RVA 0x14680:
//     int iTabNum = (int)wp;
//     CString strLabel;
//     if (m_pTabWnd != NULL && m_pTabWnd->GetTabLabel(iTabNum, strLabel)   // tab vslot 113
//         && m_bSetCaptionTextToTabName /*+0x4e4*/)
//         SetWindowText(strLabel);                                        // 0x2a9790
//     OnActivateTab(iTabNum);                                             // vslot 253
//     if (CPane::m_bHandleMinSize) {
//         CPaneFrameWnd* pMiniFrame = GetParentMiniFrame();               // vslot 140
//         if (pMiniFrame != NULL) pMiniFrame->OnPaneRecalcLayout();       // frame vslot 117
//         else afxGlobalUtils.ForceAdjustLayout(
//                  afxGlobalUtils.GetDockingManager(GetDockSiteFrameWnd()), FALSE, FALSE);
//     }
//     return 0;
// Deviations: OnActivateTab's library body is the empty inline of
// afxbasetabbedpane.h:163 (slot 253 is a folded `ret`); with no vtable modeled
// it is not dispatched, so an application override is not reached. The
// mini-frame recalc is reached through the CPaneFrameWnd / CMultiPaneFrameWnd
// exported bodies selected with IsKindOf.
// Symbol: ?OnChangeActiveTab@CBaseTabbedPane@@IEAA_J_K_J@Z
extern "C" __int64 MS_ABI impl__OnChangeActiveTab_CBaseTabbedPane__IEAA_J_K_J_Z(
    CBaseTabbedPane* pThis, unsigned __int64 wParam, __int64 lParam) {
    (void)lParam;
    if (pThis == nullptr) return 0;
    const int iTabNum = static_cast<int>(wParam);
    CString strLabel;
    CMFCTabCtrl* pTabs = pThis->GetTabs();
    if (pTabs != nullptr &&
        openmfc::detail::Virtual<113>(impl__GetTabLabel_CMFCBaseTabCtrl__UEBAHHAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z)(
            pTabs, iTabNum, strLabel) &&
        TabbedPaneSetsCaptionText(pThis)) {
        impl__SetWindowTextW_CWnd__QEAAXPEB_W_Z(pThis, strLabel.GetString());
    }
    pThis->OnActivateTab(iTabNum);
    if (impl__m_bHandleMinSize_CPane__2HA != 0) {
        void* pMiniFrame = openmfc::detail::Virtual<140>(impl__GetParentMiniFrame_CBasePane__UEBAPEAVCPaneFrameWnd__H_Z)(pThis, FALSE);
        if (pMiniFrame != nullptr) {
            if (static_cast<CObject*>(pMiniFrame)->IsKindOf(
                    impl__GetThisClass_CMultiPaneFrameWnd__SAPEAUCRuntimeClass__XZ()))
                openmfc::detail::Virtual<117>(impl__OnPaneRecalcLayout_CMultiPaneFrameWnd__UEAAXXZ)(pMiniFrame);
            else
                openmfc::detail::Virtual<117>(impl__OnPaneRecalcLayout_CPaneFrameWnd__UEAAXXZ)(pMiniFrame);
        } else {
            void* pUtils = impl__afxGlobalUtils__3VCGlobalUtils__A;
            CDockingManager* pManager = impl__GetDockingManager_CGlobalUtils__QEAAPEAVCDockingManager__PEAVCWnd___Z(
                static_cast<CGlobalUtils*>(pUtils),
                static_cast<CWnd*>(openmfc::detail::Virtual<105>(impl__GetDockSiteFrameWnd_CBasePane__UEBAPEAVCWnd__XZ)(pThis)));
            impl__ForceAdjustLayout_CGlobalUtils__QEAAXPEAVCDockingManager__HH_Z(pUtils, pManager, FALSE, FALSE);
        }
    }
    return 0;
}

// CBaseTabbedPane::OnEraseBkgnd -- retail mfc140u RVA 0x3a60 is the folded
// `mov $1,%eax ; ret` body: the background is never erased, return TRUE.
// Symbol: ?OnEraseBkgnd@CBaseTabbedPane@@IEAAHPEAVCDC@@@Z
extern "C" int MS_ABI impl__OnEraseBkgnd_CBaseTabbedPane__IEAAHPEAVCDC___Z(
    CBaseTabbedPane* pThis, CDC* pDC) {
    (void)pThis; (void)pDC;
    return TRUE;
}

// CWnd::OnNcDestroy invokes PostNcDestroy after detaching the HWND. The
// tab control and any window-owned pane are released there.
// Symbol: ?OnNcDestroy@CBaseTabbedPane@@IEAAXXZ
extern "C" void MS_ABI impl__OnNcDestroy_CBaseTabbedPane__IEAAXXZ(CBaseTabbedPane* pThis) {
    if (pThis) impl__OnNcDestroy_CPane__IEAAXXZ(static_cast<CPane*>(pThis));
}

// OpenMFC approximation from mfc140.dll ANSI-twin entry RVA 0x140a0:
// call CDockablePane::OnSetFocus (entry RVA 0x46260, mfc140). Retail then
// asks private vslot +0x750 for this pane's tab control and calls SetFocus on
// it; OpenMFC has no safe accessor for that unexported virtual, so that step
// is omitted.
// Symbol: ?OnSetFocus@CBaseTabbedPane@@IEAAXPEAVCWnd@@@Z
extern "C" void MS_ABI impl__OnSetFocus_CBaseTabbedPane__IEAAXPEAVCWnd___Z(
    CBaseTabbedPane* pThis, CWnd* pOldWnd) {
    if (pThis) {
        impl__OnSetFocus_CDockablePane__IEAAXPEAVCWnd___Z(
            static_cast<CDockablePane*>(pThis), pOldWnd);
    }
}

// Symbol: ?OnSize@CBaseTabbedPane@@IEAAXIHH@Z
extern "C" void MS_ABI impl__OnSize_CBaseTabbedPane__IEAAXIHH_Z(
    CBaseTabbedPane* pThis, unsigned int nType, int cx, int cy) {
    if (pThis) pThis->OnSize(nType, cx, cy);
}

// Symbol: ?RecalcLayout@CBaseTabbedPane@@UEAAXXZ
extern "C" void MS_ABI impl__RecalcLayout_CBaseTabbedPane__UEAAXXZ(CBaseTabbedPane* pThis) {
    if (pThis) pThis->CBaseTabbedPane::RecalcLayout();
}

// Symbol: ?RemovePane@CBaseTabbedPane@@UEAAHPEAVCWnd@@@Z
extern "C" int MS_ABI impl__RemovePane_CBaseTabbedPane__UEAAHPEAVCWnd___Z(
    CBaseTabbedPane* pThis, CWnd* pBar) {
    return pThis && pThis->CBaseTabbedPane::RemovePane(pBar);
}

// Symbol: ?SaveSiblingBarIDs@CBaseTabbedPane@@UEAAXAEAVCArchive@@@Z
extern "C" void MS_ABI impl__SaveSiblingBarIDs_CBaseTabbedPane__UEAAXAEAVCArchive___Z(
    CBaseTabbedPane* group, CArchive& ar) {
    auto* tabs = group ? group->GetTabs() : nullptr;
    const auto* state = tabs ? FindTabCtrlState(tabs) : nullptr;
    std::vector<int> ids;
    if (state) {
        for (const auto& tab : state->tabs)
            if (!tab.temporary && tab.window && tab.window->m_hWnd)
                ids.push_back(::GetDlgCtrlID(tab.window->m_hWnd));
    }
    ar << static_cast<int>(ids.size());
    for (int id : ids) ar << id;
}

// Symbol: ?SaveState@CBaseTabbedPane@@MEAAHPEB_WHI@Z
extern "C" int MS_ABI impl__SaveState_CBaseTabbedPane__MEAAHPEB_WHI_Z(
    CBaseTabbedPane* group, const wchar_t* profile, int index, UINT id) {
    if (!group) return FALSE;
    impl__SaveState_CPane__UEAAHPEB_WHI_Z(group, profile, index, id);
    auto* tabs = group->GetTabs();
    const auto* state = tabs ? FindTabCtrlState(tabs) : nullptr;
    if (state) {
        for (const auto& tab : state->tabs)
            if (tab.window && tab.window->IsKindOf(RUNTIME_CLASS(CPane)) &&
                !openmfc::detail::Virtual<142>(impl__SaveState_CPane__UEAAHPEB_WHI_Z)(static_cast<CPane*>(tab.window), profile, index, id))
                return FALSE;
    }
    return TRUE;
}

// Retail mfc140.dll ANSI-twin entry RVA 0x13ca0 is a tail jump to
// CDockablePane::Serialize (entry RVA 0x45660, mfc140); delegate through its
// existing C-ABI thunk.
// Symbol: ?Serialize@CBaseTabbedPane@@UEAAXAEAVCArchive@@@Z
extern "C" void MS_ABI impl__Serialize_CBaseTabbedPane__UEAAXAEAVCArchive___Z(
    CBaseTabbedPane* pThis, CArchive& archive) {
    if (pThis) pThis->CBaseTabbedPane::Serialize(archive);
}

void CBaseTabbedPane::Serialize(CArchive& archive) {
    CDockablePane::Serialize(archive);
}

// Symbol: ?SerializeTabWindow@CBaseTabbedPane@@UEAAXAEAVCArchive@@@Z
extern "C" void MS_ABI impl__SerializeTabWindow_CBaseTabbedPane__UEAAXAEAVCArchive___Z(
    CBaseTabbedPane* group, CArchive& archive) {
    if (group && group->GetTabs())
        openmfc::detail::Virtual<2>(impl__Serialize_CMFCBaseTabCtrl__UEAAXAEAVCArchive___Z)(group->GetTabs(), archive);
}

// CBaseTabbedPane::SetAutoHideMode -- transcribed from retail mfc140u entry RVA 0x14110:
//     BOOL bHandleMinSize = CPane::m_bHandleMinSize;
//     if (bHandleMinSize) CPane::m_bHandleMinSize = FALSE;
//     CDockablePane* pActiveTabBar = NULL;
//     int nActiveTab = m_pTabWnd->GetActiveTab();                   // tab vslot 133
//     int nTabsNum = m_pTabWnd->GetTabsNum();                       // tab vslot 109
//     CObList lstTmp;
//     ShowPane(FALSE, TRUE, FALSE);                                 // vslot 139
//     int nNonDetachedCount = 0;
//     for (int i = nTabsNum - 1; i >= 0; i--) {
//         CDockablePane* pBar = DYNAMIC_DOWNCAST(CDockablePane, m_pTabWnd->GetTabWnd(i));
//         BOOL bVisible = m_pTabWnd->IsTabVisible(i), bDetachable = m_pTabWnd->IsTabDetachable(i);
//         if (pBar && bVisible && bDetachable) {
//             m_pTabWnd->RemoveTab(i, FALSE);
//             pBar->EnableGripper(TRUE);                            // vslot 126
//             pBar->StoreRecentTabRelatedInfo();                    // vslot 224
//             CWnd* pOldParent = CWnd::FromHandle(::GetParent(pBar->m_hWnd));
//             pBar->OnBeforeChangeParent(m_pDockSite, FALSE);       // vslot 137
//             CWnd::FromHandle(::SetParent(pBar->m_hWnd, m_pDockSite->GetSafeHwnd()));
//             pBar->m_hWndOwner = m_pDockSite->GetSafeHwnd();       // +0xa0
//             pBar->OnAfterChangeParent(pOldParent);                // vslot 138
//             lstTmp.AddHead(pBar);
//             if (i == nActiveTab) pActiveTabBar = pBar;
//         } else nNonDetachedCount++;
//     }
//     BOOL bActiveSet = FALSE; CMFCAutoHideBar* pAutoHideBar = NULL;
//     for (POSITION pos = lstTmp.GetHeadPosition(); pos != NULL;) {
//         CDockablePane* pBar = (CDockablePane*)lstTmp.GetNext(pos);
//         ENSURE(pBar != NULL && pBar->IsKindOf(RUNTIME_CLASS(CDockablePane)));
//         BOOL bUseTimerForActive = (pBar == pActiveTabBar) && bUseTimer;
//         pAutoHideBar = pBar->SetAutoHideMode(TRUE, dwAlignment, NULL, bUseTimerForActive);  // vslot 220
//         if (pAutoHideBar != NULL) {
//             pAutoHideBar->m_bFirstInGroup  = (lstTmp.GetHead() == pBar);   // +0x1ac
//             pAutoHideBar->m_bLastInGroup   = (lstTmp.GetTail() == pBar);   // +0x1b0
//             pAutoHideBar->m_bActiveInGroup = (pBar == pActiveTabBar);      // +0x1b4
//             if (!bActiveSet) bActiveSet = (pBar == pActiveTabBar);
//         }
//     }
//     if (pAutoHideBar != NULL) {
//         if (!bActiveSet) pAutoHideBar->m_bActiveInGroup = TRUE;
//         CRect rect(0, 0, 0, 0);
//         pAutoHideBar->GetParentDockSite()->RepositionPanes(rect);   // +0x128, site vslot 168
//     }
//     CMFCAutoHideBar* pResult = pCurrAutoHideBar;
//     if (nNonDetachedCount > 0) {
//         if (m_pTabWnd->GetVisibleTabsNum() == 0) ShowPane(FALSE, TRUE, FALSE);
//         else {
//             if (m_pTabWnd->GetActiveTab() == -1) {
//                 int iTab = -1; GetFirstVisibleTab(iTab); m_pTabWnd->SetActiveTab(iTab);
//             }
//             m_pTabWnd->RecalcLayout();
//             ShowPane(TRUE, TRUE, FALSE);
//             pResult = CDockablePane::SetAutoHideMode(bMode, dwAlignment, pCurrAutoHideBar, bUseTimer);
//         }
//     }
//     if (pResult != NULL) pResult->UpdateVisibleState();          // 0x8dd0
//     CPane::m_bHandleMinSize = bHandleMinSize;
//     lstTmp.RemoveAll();
//     return pResult;
// Deviation: as in Dock above, the bodies the resolved slots hold are called
// directly; the dock site's RepositionPanes override (CAutoHideDockSite vs
// CDockSite, slot 168 of each vftable) is selected with IsKindOf. The local
// CObList is a std::vector with the same head-insertion order.
// Symbol: ?SetAutoHideMode@CBaseTabbedPane@@UEAAPEAVCMFCAutoHideBar@@HKPEAV2@H@Z
extern "C" CMFCAutoHideBar* MS_ABI impl__SetAutoHideMode_CBaseTabbedPane__UEAAPEAVCMFCAutoHideBar__HKPEAV2_H_Z(
    CBaseTabbedPane* pThis, int bMode, unsigned long dwAlignment,
    CMFCAutoHideBar* pCurrAutoHideBar, int bUseTimer) {
    if (pThis == nullptr) return nullptr;
    CMFCTabCtrl* pTabs = pThis->GetTabs();
    if (pTabs == nullptr) return nullptr;   // deviation: retail dereferences m_pTabWnd unconditionally
    const std::int32_t bHandleMinSize = impl__m_bHandleMinSize_CPane__2HA;
    if (bHandleMinSize) impl__m_bHandleMinSize_CPane__2HA = FALSE;

    CDockablePane* pActiveTabBar = nullptr;
    const int nActiveTab = pTabs->GetActiveTab();
    const int nTabsNum = pTabs->GetTabsCount();
    std::vector<CDockablePane*> lstTmp;
    openmfc::detail::Virtual<139>(impl__ShowPane_CDockablePane__UEAAXHHH_Z)(pThis, FALSE, TRUE, FALSE);
    int nNonDetachedCount = 0;
    CWnd* pDockSite = reinterpret_cast<CWnd*>(pThis->m_pDockSite);
    for (int i = nTabsNum - 1; i >= 0; i--) {
        CWnd* pWnd = pTabs->GetTabWnd(i);
        CDockablePane* pBar = (pWnd != nullptr && pWnd->IsKindOf(RUNTIME_CLASS(CDockablePane)))
            ? static_cast<CDockablePane*>(pWnd) : nullptr;
        const BOOL bVisible = openmfc::detail::Virtual<161>(impl__IsTabVisible_CMFCBaseTabCtrl__UEBAHH_Z)(pTabs, i);
        const BOOL bDetachable = pTabs->IsTabDetachable(i);
        if (pBar != nullptr && bVisible && bDetachable) {
            pTabs->RemoveTab(i, FALSE);
            openmfc::detail::Virtual<126>(impl__EnableGripper_CDockablePane__UEAAXH_Z)(pBar, TRUE);
            openmfc::detail::Virtual<224>(impl__StoreRecentTabRelatedInfo_CDockablePane__MEAAXXZ)(pBar);
            CWnd* pOldParent = CWnd::FromHandle(::GetParent(pBar->m_hWnd));
            openmfc::detail::Virtual<137>(impl__OnBeforeChangeParent_CDockablePane__UEAAXPEAVCWnd__H_Z)(pBar, pDockSite, FALSE);
            const HWND hSite = pDockSite != nullptr ? pDockSite->m_hWnd : nullptr;
            CWnd::FromHandle(::SetParent(pBar->m_hWnd, hSite));
            pBar->m_hWndOwner = hSite;
            openmfc::detail::Virtual<138>(impl__OnAfterChangeParent_CDockablePane__UEAAXPEAVCWnd___Z)(pBar, pOldParent);
            lstTmp.insert(lstTmp.begin(), pBar);
            if (i == nActiveTab) pActiveTabBar = pBar;
        } else {
            nNonDetachedCount++;
        }
    }

    BOOL bActiveSet = FALSE;
    CMFCAutoHideBar* pAutoHideBar = nullptr;
    for (CDockablePane* pBar : lstTmp) {
        const BOOL bUseTimerForActive = (pBar == pActiveTabBar && bUseTimer) ? TRUE : FALSE;
        pAutoHideBar = openmfc::detail::Virtual<220>(impl__SetAutoHideMode_CDockablePane__UEAAPEAVCMFCAutoHideBar__HKPEAV2_H_Z)(
            pBar, TRUE, dwAlignment, nullptr, bUseTimerForActive);
        if (pAutoHideBar != nullptr) {
            CPane* pAHPane = reinterpret_cast<CPane*>(pAutoHideBar);
            pAHPane->m_bFirstInGroup = lstTmp.front() == pBar;
            pAHPane->m_bLastInGroup = lstTmp.back() == pBar;
            pAHPane->m_bActiveInGroup = pBar == pActiveTabBar;
            if (!bActiveSet) bActiveSet = pBar == pActiveTabBar;
        }
    }
    if (pAutoHideBar != nullptr) {
        CPane* pAHPane = reinterpret_cast<CPane*>(pAutoHideBar);
        if (!bActiveSet) pAHPane->m_bActiveInGroup = TRUE;
        CRect rect(0, 0, 0, 0);
        CWnd* pSite = reinterpret_cast<CWnd*>(pAHPane->m_pParentDockBar);
        if (pSite != nullptr && pSite->IsKindOf(impl__GetThisClass_CAutoHideDockSite__SAPEAUCRuntimeClass__XZ()))
            openmfc::detail::Virtual<168>(impl__RepositionPanes_CAutoHideDockSite__UEAAXAEAVCRect___Z)(pSite, &rect);
        else
            openmfc::detail::Virtual<168>(impl__RepositionPanes_CDockSite__UEAAXAEAVCRect___Z)(pSite, &rect);
    }

    CMFCAutoHideBar* pResult = pCurrAutoHideBar;
    if (nNonDetachedCount > 0) {
        if (openmfc::detail::Virtual<107>(impl__GetVisibleTabsNum_CMFCBaseTabCtrl__UEBAHXZ)(pTabs) == 0) {
            openmfc::detail::Virtual<139>(impl__ShowPane_CDockablePane__UEAAXHHH_Z)(pThis, FALSE, TRUE, FALSE);
        } else {
            if (pTabs->GetActiveTab() == -1) {
                int iTab = -1;
                openmfc::detail::Virtual<246>(impl__GetFirstVisibleTab_CBaseTabbedPane__UEAAPEAVCWnd__AEAH_Z)(pThis, &iTab);
                openmfc::detail::Virtual<135>(impl__SetActiveTab_CMFCTabCtrl__UEAAHH_Z)(pTabs, iTab);
            }
            openmfc::detail::Virtual<99>(impl__RecalcLayout_CMFCTabCtrl__UEAAXXZ)(pTabs);
            openmfc::detail::Virtual<139>(impl__ShowPane_CDockablePane__UEAAXHHH_Z)(pThis, TRUE, TRUE, FALSE);
            pResult = impl__SetAutoHideMode_CDockablePane__UEAAPEAVCMFCAutoHideBar__HKPEAV2_H_Z(
                pThis, bMode, dwAlignment, pCurrAutoHideBar, bUseTimer);
        }
    }
    if (pResult != nullptr) impl__UpdateVisibleState_CMFCAutoHideBar__QEAAXXZ(pResult);
    impl__m_bHandleMinSize_CPane__2HA = bHandleMinSize;
    return pResult;
}

// Symbol: ?ShowTab@CBaseTabbedPane@@UEAAHPEAVCWnd@@HHH@Z
extern "C" int MS_ABI impl__ShowTab_CBaseTabbedPane__UEAAHPEAVCWnd__HHH_Z(
    CBaseTabbedPane* pThis, CWnd* pBar, int bShow, int bDelay, int bActivate) {
    (void)bDelay;
    return pThis && pThis->CBaseTabbedPane::ShowTab(pBar, bShow, bActivate);
}

// OpenMFC approximation from the mfc140.dll ANSI-twin entry RVA 0x13b70:
// delegate to CDockablePane::StoreRecentDockSiteInfo. Retail tail-jumps to it
// after walking m_pTabWnd's tabs and calling StoreRecentDockSiteInfo on CPane
// tabs; the tab pointer is side-table state, and safe synchronized access adds
// a C++ runtime symbol rejected by the per-file link audit, so that loop is omitted.
// Symbol: ?StoreRecentDockSiteInfo@CBaseTabbedPane@@MEAAXXZ
extern "C" void MS_ABI impl__StoreRecentDockSiteInfo_CBaseTabbedPane__MEAAXXZ(CBaseTabbedPane* pThis) {
    if (pThis) {
        impl__StoreRecentDockSiteInfo_CDockablePane__MEAAXXZ(
            static_cast<CDockablePane*>(pThis));
    }
}
