// CBaseTabbedPane — OpenMFC implementation.
// Sources: mfccore.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/DockingState.h"
#include "detail/MultiPaneFrameSupport.h"
#include "detail/MfccoreSupport.h"
#include "detail/Pane15MsgmapSupport.h"
#include <algorithm>
#include <cstdint>
#include <cstring>
#include <string>
#include <utility>
#include <vector>
#include "detail/VirtualCall.h"

extern "C" {
int MS_ABI impl__Dock_CDockablePane__MEAAHPEAVCBasePane__PEBUtagRECT__W4AFX_DOCK_METHOD___Z(
    CDockablePane* pThis, CBasePane* pTargetBar, const RECT* lpRect, int dockMethod);
int MS_ABI impl__ReplacePane_CDockablePane__QEAAHPEAV1_W4AFX_DOCK_METHOD__H_Z(
    CDockablePane* pane, CDockablePane* replacement, int method, BOOL registerWithFrame);
CPaneDivider* MS_ABI impl__GetDefaultPaneDivider_CDockablePane__QEBAPEAVCPaneDivider__XZ(const CDockablePane*);
int MS_ABI impl__FloatPane_CPane__UEAAHVCRect__W4AFX_DOCK_METHOD___N_Z(CPane* pane, const RECT* rect, int method, bool show);
int MS_ABI impl__GetTabFromHwnd_CMFCBaseTabCtrl__UEBAHPEAUHWND_____Z(const CMFCBaseTabCtrl*, HWND);
int MS_ABI impl__GetTabID_CMFCBaseTabCtrl__QEBAHH_Z(const CMFCBaseTabCtrl* pThis, int iTab);
int MS_ABI impl__IsTabVisible_CMFCBaseTabCtrl__UEBAHH_Z(const CMFCBaseTabCtrl*, int);
void MS_ABI impl__OnNcDestroy_CPane__IEAAXXZ(CPane* pThis);
void MS_ABI impl__StoreRecentDockSiteInfo_CDockablePane__MEAAXXZ(CDockablePane* pThis);
extern std::int32_t impl__m_bHandleMinSize_CPane__2HA;
}

using openmfc::detail::Virtual;

namespace {
constexpr auto DM_UNKNOWN = static_cast<AFX_DOCK_METHOD>(0);
constexpr auto DM_DBL_CLICK = static_cast<AFX_DOCK_METHOD>(2);
constexpr auto DM_SHOW = static_cast<AFX_DOCK_METHOD>(3);
// The header reserves the space of this public member.
using TabOrder = CArray<int, int>;
struct GroupAccess : CBaseTabbedPane {
    static TabOrder& Of(CBaseTabbedPane& group) {
        static_assert(sizeof(TabOrder) <= sizeof(_defaultTabOrderStorage));
        return *reinterpret_cast<TabOrder*>(group.*(&GroupAccess::_defaultTabOrderStorage));
    }
    static BOOL DestroysItself(const CBaseTabbedPane& group) { return group.*(&GroupAccess::m_bAutoDestroy); }
};
struct TabAccess : CMFCTabCtrl {
    // The tabs of a group are as high as tabs with icons.
    static void MakeRoomForIcons(CMFCTabCtrl& tabs) {
        CSize& size = tabs.*(&TabAccess::m_sizeImage);
        if (size.cy > 0) return;
        size = CSize(::GetSystemMetrics(SM_CXSMICON), ::GetSystemMetrics(SM_CYSMICON));
        static_cast<CMFCBaseTabCtrl&>(tabs).SetTabsHeight();
        tabs.RecalcLayout();
    }
};

TabOrder& TabOrderOf(CBaseTabbedPane& group) { return GroupAccess::Of(group); }

template<class Type> Type* As(CObject* object) {
    return object && object->IsKindOf(RUNTIME_CLASS(Type)) ? static_cast<Type*>(object) : nullptr;
}

int TabOf(const CMFCBaseTabCtrl& tabs, const CWnd* window) {
    return window && window->m_hWnd
        ? Virtual<137>(impl__GetTabFromHwnd_CMFCBaseTabCtrl__UEBAHPEAUHWND_____Z)(&tabs, window->m_hWnd) : -1;
}
bool IsVisibleTab(const CMFCBaseTabCtrl& tabs, int index) {
    return Virtual<161>(impl__IsTabVisible_CMFCBaseTabCtrl__UEBAHH_Z)(&tabs, index) != FALSE;
}

HICON WindowIcon(const CWnd& window, BOOL big) {
    return reinterpret_cast<HICON>(::SendMessageW(window.m_hWnd, WM_GETICON, big ? ICON_BIG : ICON_SMALL, 0));
}

template<class Function> void WithPaneState(const CWnd& pane, Function function) {
    std::lock_guard<std::mutex> lock(g_paneCoreStateMutex_Mfccore);
    function(g_paneCoreState_Mfccore[&pane]);
}

void RecordTabMembership(CWnd* window, CWnd* parent, BOOL tabbed) {
    if (!As<CDockablePane>(window)) return;
    WithPaneState(*window, [&](auto& state) {
        state.tabbed = tabbed;
        state.tabWindow = tabbed && parent ? parent->m_hWnd : nullptr;
        state.parent = parent;
    });
}
}

void openmfc::detail::FinishTabInsertion(CBaseTabbedPane& group, CWnd& pane, HWND previous) {
    if (auto* floating = As<CPane>(&pane); floating && previous != ::GetParent(group.m_hWnd)) {
        auto* mini = static_cast<CPaneFrameWnd*>(As<CPaneFrameWnd>(static_cast<CWnd*>(CWnd::FromHandlePermanent(previous))));
        if (mini && group.GetParentMiniFrame(FALSE)) {
            // The pane still floats and remembers its docked place.
            WithPaneState(pane, [](auto& state) { state.floatingFrame = nullptr; });
            mini->RemovePane(floating);
        } else {
            floating->ReleaseFloatingFrame();
        }
    }
    RecordTabMembership(&pane, group.GetTabs(), TRUE);
}

// Symbol: ??0CBaseTabbedPane@@QEAA@H@Z
extern "C" void* MS_ABI impl___0CBaseTabbedPane__QEAA_H_Z(void* pThis, int iStyle) { return new (pThis) CBaseTabbedPane(iStyle); }
// Symbol: ??1CBaseTabbedPane@@UEAA@XZ
extern "C" void MS_ABI impl___1CBaseTabbedPane__UEAA_XZ(CBaseTabbedPane* pThis) { if (pThis) pThis->CBaseTabbedPane::~CBaseTabbedPane(); }
CBaseTabbedPane::CBaseTabbedPane(int bAutoDestroy) {
    m_bAutoDestroy = bAutoDestroy;
    m_bSetCaptionTextToTabName = TRUE;
    m_dwEnabledAlignment = CBRS_ALIGN_ANY;
    new (_defaultTabOrderStorage) TabOrder;
}

CBaseTabbedPane::~CBaseTabbedPane() {
    TabOrderOf(*this).~TabOrder();
    if (auto* tabs = std::exchange(m_pTabWnd, nullptr)) {
        tabs->DestroyWindow();
        delete tabs;
    }
}

const AFX_MSGMAP* AFXAPI CBaseTabbedPane::GetThisMessageMap() {
    return &openmfc::detail::pane15msgmap::classCBaseTabbedPane_msgmap;
}

const AFX_MSGMAP* CBaseTabbedPane::GetMessageMap() const {
    return GetThisMessageMap();
}

void CBaseTabbedPane::PostNcDestroy() {
    CDockablePane::PostNcDestroy();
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

namespace {
void RemoveQuietly(CBaseTabbedPane& group, int index) {
    group.GetTabs()->RemoveTab(index, FALSE);
    if (group.GetTabs()->GetTabsNum() == 0) group.OnActivateTab(-1);
}

void ShowTabText(CBaseTabbedPane& group, int index) {
    CString label;
    if (group.CanSetCaptionTextToTabName() && group.GetTabs()->GetTabLabel(index, label))
        group.SetWindowText(label);
}
}

BOOL CBaseTabbedPane::AddTab(CWnd* window, BOOL visible, BOOL activate, BOOL detachable) {
    auto* source = As<CBaseTabbedPane>(window);
    if (!source) return InsertTab(window, -1, visible, activate, detachable);
    auto* sourceTabs = source->GetTabs();
    if (source == this || !m_pTabWnd || !sourceTabs) return FALSE;
    // The tabs of the other group move to this one.
    const HWND group = m_hWnd, sourceWindow = source->m_hWnd;
    while (sourceTabs->GetTabsNum() > 0) {
        auto* pane = sourceTabs->GetTabWnd(0);
        const BOOL shown = IsVisibleTab(*sourceTabs, 0), detaches = sourceTabs->IsTabDetachable(0);
        if (auto* dockable = As<CDockablePane>(pane)) dockable->EnableGripper(FALSE);
        if (!sourceTabs->RemoveTab(0, FALSE)) break;
        if (pane && !AddTab(pane, shown, shown, detaches)) break;
        if (!::IsWindow(group) || !::IsWindow(sourceWindow)) return FALSE;
    }
    source->DestroyWindow();
    return TRUE;
}

BOOL CBaseTabbedPane::InsertTab(CWnd* window, int index, BOOL visible, BOOL activate, BOOL detachable) {
    if (!m_pTabWnd || !m_pTabWnd->m_hWnd || !window || window == this || !window->m_hWnd) return FALSE;
    auto* tabs = m_pTabWnd;
    const HWND oldParent = ::GetParent(window->m_hWnd);
    auto* pane = As<CDockablePane>(window);
    if (pane) pane->OnBeforeChangeParent(tabs, TRUE);
    if (oldParent != tabs->m_hWnd) {
        ::SetLastError(ERROR_SUCCESS);
        if (!::SetParent(window->m_hWnd, tabs->m_hWnd) && ::GetLastError() != ERROR_SUCCESS) return FALSE;
    }
    if (pane) {
        openmfc::detail::FinishTabInsertion(*this, *window, oldParent);
        pane->OnAfterChangeParent(static_cast<CWnd*>(CWnd::FromHandlePermanent(oldParent)));
        pane->EnableGripper(FALSE);   // the group has the caption
    }
    if (index < 0 || index > tabs->GetTabsNum()) index = tabs->GetTabsNum();
    std::wstring label(::GetWindowTextLengthW(window->m_hWnd) + 1, L'\0');
    label.resize(::GetWindowTextW(window->m_hWnd, label.data(), static_cast<int>(label.size())));
    if (!tabs->InsertTab(window, label.c_str(), index, static_cast<UINT>(-1), detachable)) {
        if (oldParent != tabs->m_hWnd) ::SetParent(window->m_hWnd, oldParent);
        return FALSE;
    }
    if (pane) {
        if (HICON icon = WindowIcon(*pane, FALSE)) tabs->SetTabHicon(index, icon);
        else TabAccess::MakeRoomForIcons(*tabs);
    }
    if (!visible) tabs->ShowTab(index, FALSE, TRUE, FALSE);
    else if (activate) {
        const bool changes = tabs->GetActiveTab() >= 0;
        const HWND added = window->m_hWnd;
        tabs->SetActiveTab(index);
        if (changes && ::IsWindow(added)) ::SetFocus(added);
    }
    return TRUE;
}

// The pane stays a child of the tab window until it gets its new place.
BOOL CBaseTabbedPane::RemovePane(CWnd* window) {
    if (!m_pTabWnd) return FALSE;
    const int index = TabOf(*m_pTabWnd, window);
    return index >= 0 && m_pTabWnd->RemoveTab(index);
}

BOOL CBaseTabbedPane::ShowTab(CWnd* window, BOOL show, BOOL activate) {
    return CBaseTabbedPane::ShowTab(window, show, FALSE, activate);
}

BOOL CBaseTabbedPane::ShowTab(CWnd* window, BOOL show, BOOL delay, BOOL activate) {
    const int index = m_pTabWnd ? TabOf(*m_pTabWnd, window) : -1;
    if (index < 0) return FALSE;
    const HWND group = m_hWnd;
    const BOOL shown = m_pTabWnd->ShowTab(index, show, TRUE, activate);
    if (CWnd::FromHandlePermanent(group) != this) return shown;
    // The first tab that is shown again gets its page back.
    if (show && m_pTabWnd->GetActiveTab() < 0) m_pTabWnd->SetActiveTab(index);
    // The group is visible as long as one of its tabs is, even when the user has closed all of it before.
    const BOOL any = m_pTabWnd->GetVisibleTabsNum() > 0;
    if (CWnd::FromHandlePermanent(group) == this && (show ? any && !(GetStyle() & WS_VISIBLE) : !any && (GetStyle() & WS_VISIBLE)))
        ShowPane(show, delay, activate);
    return shown;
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
        Virtual<150>(impl__ApplyRestoredTabInfo_CMFCBaseTabCtrl__UEAAXH_Z)(group->GetTabs(), useTabIndexes);
}

// Symbol: ?CanFloat@CBaseTabbedPane@@UEBAHXZ
extern "C" int MS_ABI impl__CanFloat_CBaseTabbedPane__UEBAHXZ(const CBaseTabbedPane* pThis) {
    return pThis->GetTabs() && pThis->CBasePane::CanFloat();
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
        if (!Virtual<161>(impl__IsTabVisible_CMFCBaseTabCtrl__UEBAHH_Z)(tabs, index)) continue;
        auto* tab = tabs->GetTabWnd(index);
        if (tab && tab->IsKindOf(RUNTIME_CLASS(CDockablePane))) panes.push_back(tab->m_hWnd);
    }
    for (HWND hwnd : panes) {
        auto* tab = static_cast<CWnd*>(CWnd::FromHandlePermanent(hwnd));
        if (tab && tab->IsKindOf(RUNTIME_CLASS(CDockablePane)))
            frame->ControlBarToTabbedDocument(static_cast<CDockablePane*>(tab));
    }
}

namespace {
// A single pane needs no group. It takes the place of the group, which stays as an empty hidden window.
void ReplaceWithLastPane(CBaseTabbedPane& group, CDockablePane& pane) {
    const HWND window = pane.m_hWnd, groupWindow = group.m_hWnd, parent = ::GetParent(groupWindow);
    RECT bounds{};
    ::GetWindowRect(groupWindow, &bounds);
    ::MapWindowPoints(nullptr, parent, reinterpret_cast<POINT*>(&bounds), 2);
    group.GetTabs()->RemoveTab(0, FALSE);
    group.OnActivateTab(-1);
    pane.EnableGripper(TRUE);
    ::SetParent(window, parent);
    ::ShowWindow(groupWindow, SW_HIDE);
    ::SetWindowPos(window, nullptr, bounds.left, bounds.top, bounds.right - bounds.left, bounds.bottom - bounds.top,
        SWP_NOZORDER | SWP_NOACTIVATE);
    // The pane belongs to the side where the group was, not where it was docked itself before.
    pane.SetPaneAlignment(group.GetCurrentAlignment());
    impl__ReplacePane_CDockablePane__QEAAHPEAV1_W4AFX_DOCK_METHOD__H_Z(&group, &pane, 0, TRUE);
    {
        // Tabs that float return to this pane.
        std::lock_guard<std::mutex> lock(openmfc::docking_state::PaneCoreStateMutex());
        for (auto& entry : openmfc::docking_state::PaneCoreStates())
            if (auto& restore = entry.second.floatRestore; restore && restore->tabGroup == groupWindow) restore->tabGroup = window;
    }
    pane.ShowPane(TRUE, FALSE, FALSE);
}
}

BOOL openmfc::detail::mfccore::DetachGroupTab(CBaseTabbedPane& group, int index, int method, BOOL hide) {
    auto* tabs = group.GetTabs();
    auto* window = tabs ? tabs->GetTabWnd(index) : nullptr;
    if (!window) return FALSE;
    if (!tabs->IsTabDetachable(index)) return TRUE;
    if (!window->IsKindOf(RUNTIME_CLASS(CDockablePane))) return tabs->RemoveTab(index);
    auto* pane = static_cast<CDockablePane*>(window);
    if (!pane->CanFloat()) return TRUE;

    const HWND groupWindow = group.m_hWnd, paneWindow = pane->m_hWnd;
    constexpr int byMouse = 1;   // DM_MOUSE
    // In the standard mode the outline shows the new place until the user releases the button.
    const bool outlined = method == byMouse && (pane->GetDockingMode() & 2 /* DT_STANDARD */);
    pane->EnableGripper(TRUE);
    if (method == byMouse && ::GetCapture() == tabs->m_hWnd) ::ReleaseCapture();
    group.FloatTab(pane, index, static_cast<AFX_DOCK_METHOD>(method), hide || outlined);
    if (CWnd::FromHandlePermanent(groupWindow) == &group && tabs->GetTabsNum() == 1 && group.AllowDestroyEmptyTabbedPane()) {
        auto* last = tabs->GetTabWnd(0);
        if (last && last->IsKindOf(RUNTIME_CLASS(CDockablePane))) ReplaceWithLastPane(group, static_cast<CDockablePane&>(*last));
    }
    if (outlined && !hide && CWnd::FromHandlePermanent(paneWindow) == pane) {
        // Only the frame is hidden, the pane can dock.
        ::ShowWindow(paneWindow, SW_SHOWNOACTIVATE);
        if (auto* mini = pane->GetParentMiniFrame(FALSE)) mini->BeginPaneDrag();
    }
    return TRUE;
}

// Symbol: ?DetachPane@CBaseTabbedPane@@UEAAHPEAVCWnd@@H@Z
extern "C" int MS_ABI impl__DetachPane_CBaseTabbedPane__UEAAHPEAVCWnd__H_Z(
    CBaseTabbedPane* pThis, CWnd* pBar, int bHide) {
    auto* tabs = pThis->GetTabs();
    const int index = tabs ? TabOf(*tabs, pBar) : -1;
    return index >= 0 && openmfc::detail::mfccore::DetachGroupTab(*pThis, index, DM_UNKNOWN, bHide);
}

// Symbol: ?Dock@CBaseTabbedPane@@MEAAHPEAVCBasePane@@PEBUtagRECT@@W4AFX_DOCK_METHOD@@@Z
extern "C" int MS_ABI impl__Dock_CBaseTabbedPane__MEAAHPEAVCBasePane__PEBUtagRECT__W4AFX_DOCK_METHOD___Z(
    CBaseTabbedPane* pThis, CBasePane* pTargetBar, const RECT* pRect, int dockMethod) {
    auto* tabs = pThis->GetTabs();
    if (tabs && (dockMethod == DM_DBL_CLICK || dockMethod == DM_SHOW) && !impl__GetDefaultPaneDivider_CDockablePane__QEBAPEAVCPaneDivider__XZ(pThis) &&
        !pThis->m_recentDockInfo.m_layout.m_hRecentDefaultSlider && !pThis->GetParentMiniFrame(FALSE)) {
        // The group never had a place at a side of the frame. Its panes go there one by one.
        const HWND group = pThis->m_hWnd;
        pThis->ShowPane(FALSE, TRUE, FALSE);
        for (int i = tabs->GetTabsNum() - 1; i >= 0; --i) {
            auto* pane = As<CDockablePane>(tabs->GetTabWnd(i));
            if (!pane) continue;
            RemoveQuietly(*pThis, i);
            pane->EnableGripper(TRUE);
            pane->StoreRecentTabRelatedInfo();
            pane->Dock(nullptr, nullptr, DM_DBL_CLICK);
            if (!::IsWindow(group)) return FALSE;
        }
        pThis->DestroyWindow();
        return FALSE;
    }
    return impl__Dock_CDockablePane__MEAAHPEAVCBasePane__PEBUtagRECT__W4AFX_DOCK_METHOD___Z(
        pThis, pTargetBar, pRect, dockMethod);
}

// Symbol: ?FillDefaultTabsOrderArray@CBaseTabbedPane@@QEAAXXZ
extern "C" void MS_ABI impl__FillDefaultTabsOrderArray_CBaseTabbedPane__QEAAXXZ(CBaseTabbedPane* pThis) {
    auto& order = TabOrderOf(*pThis);
    order.RemoveAll();
    if (const auto* tabs = pThis->GetTabs())
        for (int i = 0; i < tabs->GetTabsNum(); ++i) order.Add(impl__GetTabID_CMFCBaseTabCtrl__QEBAHH_Z(tabs, i));
}

// Symbol: ?FindBarByTabNumber@CBaseTabbedPane@@UEAAPEAVCWnd@@HH@Z
extern "C" CWnd* MS_ABI impl__FindBarByTabNumber_CBaseTabbedPane__UEAAPEAVCWnd__HH_Z(
    CBaseTabbedPane* pThis, int nTabNum, int bGetWrappedBar) {
    auto* tabs = pThis ? pThis->GetTabs() : nullptr;
    if (!tabs) return nullptr;
    return bGetWrappedBar ? tabs->GetTabWndNoWrapper(nTabNum) : tabs->GetTabWnd(nTabNum);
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
    return impl__FloatPane_CPane__UEAAHVCRect__W4AFX_DOCK_METHOD___N_Z(group, *bounds, method, show);
}

// Symbol: ?FloatTab@CBaseTabbedPane@@UEAAHPEAVCWnd@@HW4AFX_DOCK_METHOD@@H@Z
extern "C" int MS_ABI impl__FloatTab_CBaseTabbedPane__UEAAHPEAVCWnd__HW4AFX_DOCK_METHOD__H_Z(
    CBaseTabbedPane* group, CWnd* window, int index, int method, int hide) {
    // The tab goes even if the window is no pane.
    if (auto* tabs = group->GetTabs()) tabs->RemoveTab(index);
    auto* pane = As<CDockablePane>(window);
    if (!pane) return FALSE;
    pane->StoreRecentTabRelatedInfo();
    return pane->FloatPane(CRect(pane->m_recentDockInfo.m_layout.m_rectRecentFloatingRect),
        static_cast<AFX_DOCK_METHOD>(method), !hide);
}

// Symbol: ?GetFirstVisibleTab@CBaseTabbedPane@@UEAAPEAVCWnd@@AEAH@Z
extern "C" CWnd* MS_ABI impl__GetFirstVisibleTab_CBaseTabbedPane__UEAAPEAVCWnd__AEAH_Z(
    CBaseTabbedPane* pThis, int* pTabNumber) {
    if (pTabNumber) *pTabNumber = -1;
    auto* tabs = pThis ? pThis->GetTabs() : nullptr;
    if (!tabs) return nullptr;
    for (int i = 0; i < tabs->GetTabsCount(); ++i) {
        if (Virtual<161>(impl__IsTabVisible_CMFCBaseTabCtrl__UEBAHH_Z)(tabs, i)) {
            if (pTabNumber) *pTabNumber = i;
            return tabs->GetTabWnd(i);
        }
    }
    return nullptr;
}

// Symbol: ?GetMinSize@CBaseTabbedPane@@UEBAXAEAVCSize@@@Z
extern "C" void MS_ABI impl__GetMinSize_CBaseTabbedPane__UEBAXAEAVCSize___Z(
    const CBaseTabbedPane* pThis, CSize* pSize) {
    auto* tabs = impl__m_bHandleMinSize_CPane__2HA ? pThis->GetTabs() : nullptr;
    if (auto* active = tabs ? As<CPane>(tabs->GetActiveWnd()) : nullptr) active->GetMinSize(*pSize);
    else pThis->CDockablePane::GetMinSize(*pSize);
}

// Symbol: ?GetPaneIcon@CBaseTabbedPane@@UEAAPEAUHICON__@@H@Z
extern "C" HICON MS_ABI impl__GetPaneIcon_CBaseTabbedPane__UEAAPEAUHICON____H_Z(
    CBaseTabbedPane* pThis, int bBigIcon) {
    auto* tabs = pThis->GetTabs();
    auto* active = tabs ? tabs->GetActiveWnd() : nullptr;
    return active && active->m_hWnd ? WindowIcon(*active, bBigIcon) : nullptr;
}

// Symbol: ?GetPaneList@CBaseTabbedPane@@UEAAXAEAVCObList@@PEAUCRuntimeClass@@@Z
extern "C" void MS_ABI impl__GetPaneList_CBaseTabbedPane__UEAAXAEAVCObList__PEAUCRuntimeClass___Z(
    CBaseTabbedPane* pThis, CObList* pList, CRuntimeClass* pRTCFilter) {
    auto* tabs = pThis ? pThis->GetUnderlyingWindow() : nullptr;
    if (!tabs || !pList) return;
    for (int i = 0; i < tabs->GetTabsCount(); ++i) {
        auto* pane = tabs->GetTabWnd(i);
        if (pane && (!pRTCFilter || pane->GetRuntimeClass() == pRTCFilter)) pList->AddTail(pane);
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
                Virtual<141>(impl__LoadState_CPane__UEAAHPEB_WHI_Z)(static_cast<CPane*>(page.window), profile, index, id);
    }
    return TRUE;
}

// Symbol: ?OnChangeActiveTab@CBaseTabbedPane@@IEAA_J_K_J@Z
extern "C" __int64 MS_ABI impl__OnChangeActiveTab_CBaseTabbedPane__IEAA_J_K_J_Z(
    CBaseTabbedPane* pThis, unsigned __int64 wParam, __int64) {
    if (pThis->GetTabs()) ShowTabText(*pThis, static_cast<int>(wParam));
    pThis->OnActivateTab(static_cast<int>(wParam));
    return 0;
}

// Symbol: ?OnEraseBkgnd@CBaseTabbedPane@@IEAAHPEAVCDC@@@Z
extern "C" int MS_ABI impl__OnEraseBkgnd_CBaseTabbedPane__IEAAHPEAVCDC___Z(
    CBaseTabbedPane*, CDC*) { return TRUE; }   // the tab window covers it

// Symbol: ?OnNcDestroy@CBaseTabbedPane@@IEAAXXZ
extern "C" void MS_ABI impl__OnNcDestroy_CBaseTabbedPane__IEAAXXZ(CBaseTabbedPane* pThis) {
    // Classes of programs derive PostNcDestroy from the public classes, so the group is deleted here.
    const BOOL destroyed = GroupAccess::DestroysItself(*pThis);
    impl__OnNcDestroy_CPane__IEAAXXZ(pThis);
    if (destroyed) delete pThis;
}

// Symbol: ?OnSetFocus@CBaseTabbedPane@@IEAAXPEAVCWnd@@@Z
extern "C" void MS_ABI impl__OnSetFocus_CBaseTabbedPane__IEAAXPEAVCWnd___Z(
    CBaseTabbedPane* pThis, CWnd*) {
    auto* tabs = pThis->GetTabs();
    auto* active = tabs ? tabs->GetActiveWnd() : nullptr;
    if (active && active->m_hWnd) ::SetFocus(active->m_hWnd);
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
                !Virtual<142>(impl__SaveState_CPane__UEAAHPEB_WHI_Z)(static_cast<CPane*>(tab.window), profile, index, id))
                return FALSE;
    }
    return TRUE;
}

// Symbol: ?Serialize@CBaseTabbedPane@@UEAAXAEAVCArchive@@@Z
extern "C" void MS_ABI impl__Serialize_CBaseTabbedPane__UEAAXAEAVCArchive___Z(
    CBaseTabbedPane* pThis, CArchive& archive) { pThis->CBaseTabbedPane::Serialize(archive); }

void CBaseTabbedPane::Serialize(CArchive& archive) {
    CDockablePane::Serialize(archive);
}

// Symbol: ?SerializeTabWindow@CBaseTabbedPane@@UEAAXAEAVCArchive@@@Z
extern "C" void MS_ABI impl__SerializeTabWindow_CBaseTabbedPane__UEAAXAEAVCArchive___Z(
    CBaseTabbedPane* group, CArchive& archive) {
    if (group && group->GetTabs())
        Virtual<2>(impl__Serialize_CMFCBaseTabCtrl__UEAAXAEAVCArchive___Z)(group->GetTabs(), archive);
}

// Symbol: ?SetAutoHideMode@CBaseTabbedPane@@UEAAPEAVCMFCAutoHideBar@@HKPEAV2@H@Z
extern "C" CMFCAutoHideBar* MS_ABI impl__SetAutoHideMode_CBaseTabbedPane__UEAAPEAVCMFCAutoHideBar__HKPEAV2_H_Z(
    CBaseTabbedPane* pThis, int bMode, unsigned long dwAlignment,
    CMFCAutoHideBar* pCurrAutoHideBar, int bUseTimer) {
    auto* tabs = pThis->GetTabs();
    auto* frame = static_cast<CWnd*>(pThis->GetDockSiteFrameWnd());
    if (!tabs || !frame) return pCurrAutoHideBar;
    const HWND group = pThis->m_hWnd;
    pThis->ShowPane(FALSE, TRUE, FALSE);

    // Every visible tab becomes a pane of its own.
    std::vector<HWND> panes;
    const auto* active = tabs->GetActiveWnd();
    const HWND activeWindow = active ? active->m_hWnd : nullptr;
    for (int i = tabs->GetTabsNum() - 1; i >= 0; --i) {
        if (!IsVisibleTab(*tabs, i)) continue;
        auto* pane = As<CDockablePane>(tabs->GetTabWnd(i));
        if (!pane) continue;
        const HWND window = pane->m_hWnd;
        RemoveQuietly(*pThis, i);
        pane->EnableGripper(TRUE);
        pane->StoreRecentTabRelatedInfo();
        pane->OnBeforeChangeParent(frame, FALSE);
        ::SetParent(window, frame->m_hWnd);
        RecordTabMembership(pane, frame, FALSE);
        pane->OnAfterChangeParent(tabs);
        panes.insert(panes.begin(), window);
        if (!::IsWindow(group)) return pCurrAutoHideBar;
    }
    tabs->RecalcLayout();
    int order = 0;
    for (HWND window : panes) {
        auto* pane = As<CDockablePane>(static_cast<CWnd*>(CWnd::FromHandlePermanent(window)));
        if (!pane) continue;
        auto* bar = pane->SetAutoHideMode(TRUE, dwAlignment, nullptr, std::exchange(bUseTimer, FALSE));
        if (bar) {
            // The bars of the tabs stay together.
            bar->m_bFirstInGroup = window == panes.front();
            bar->m_bLastInGroup = window == panes.back();
            bar->m_bActiveInGroup = window == activeWindow;
        }
        openmfc::detail::mfccore::RememberHiddenTab(*pane, group, order++, window == activeWindow);
    }
    if (::IsWindow(group) && tabs->GetTabsNum() > 0) pThis->ShowPane(FALSE, TRUE, FALSE);
    return pCurrAutoHideBar;
}

// Symbol: ?ShowTab@CBaseTabbedPane@@UEAAHPEAVCWnd@@HHH@Z
extern "C" int MS_ABI impl__ShowTab_CBaseTabbedPane__UEAAHPEAVCWnd__HHH_Z(
    CBaseTabbedPane* pThis, CWnd* pBar, int bShow, int bDelay, int bActivate) {
    return pThis && pThis->CBaseTabbedPane::ShowTab(pBar, bShow, bDelay, bActivate);
}

// Symbol: ?StoreRecentDockSiteInfo@CBaseTabbedPane@@MEAAXXZ
extern "C" void MS_ABI impl__StoreRecentDockSiteInfo_CBaseTabbedPane__MEAAXXZ(CBaseTabbedPane* pThis) {
    impl__StoreRecentDockSiteInfo_CDockablePane__MEAAXXZ(pThis);
    const auto* tabs = pThis->GetTabs();
    for (int i = 0; tabs && i < tabs->GetTabsNum(); ++i)
        if (auto* pane = As<CDockablePane>(tabs->GetTabWnd(i)))
            pane->StoreRecentTabRelatedInfo();
}
