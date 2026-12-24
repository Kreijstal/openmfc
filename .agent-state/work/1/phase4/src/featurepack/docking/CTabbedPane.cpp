// CTabbedPane — OpenMFC implementation.
// Sources: cbarcore.cpp, mfccore.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/CbarcoreSupport.h"
#include "detail/DockingState.h"
#include "detail/MfccoreSupport.h"
#include "detail/Pane17MsgmapSupport.h"

extern "C" CRuntimeClass* impl__m_pTabWndRTC_CTabbedPane__2PEAUCRuntimeClass__EA;
extern "C" int MS_ABI impl__OnCreate_CDockablePane__IEAAHPEAUtagCREATESTRUCTW___Z(CDockablePane*, CREATESTRUCTW*);
extern "C" int MS_ABI impl__ReplacePane_CDockablePane__QEAAHPEAV1_W4AFX_DOCK_METHOD__H_Z(
    CDockablePane* pane, CDockablePane* replacement, int method, BOOL registerWithFrame);

// Symbol: ?m_arTabsAutoColors@CTabbedPane@@1V?$CArray@KK@@A
extern "C" void* impl__m_arTabsAutoColors_CTabbedPane__1V__CArray_KK__A = nullptr;
// Symbol: ?m_bIsTabsAutoColor@CTabbedPane@@1HA
extern "C" int impl__m_bIsTabsAutoColor_CTabbedPane__1HA = FALSE;
// Symbol: ?m_bTabsAlwaysTop@CTabbedPane@@2HA
extern "C" int impl__m_bTabsAlwaysTop_CTabbedPane__2HA = FALSE;
// Symbol: ?m_lstTabbedControlBars@CTabbedPane@@1V?$CList@PEAUHWND__@@PEAU1@@@A
extern "C" void* impl__m_lstTabbedControlBars_CTabbedPane__1V__CList_PEAUHWND____PEAU1___A = nullptr;
// Symbol: ?m_StyleTabWnd@CTabbedPane@@2W4Style@CMFCTabCtrl@@A
extern "C" int impl__m_StyleTabWnd_CTabbedPane__2W4Style_CMFCTabCtrl__A = 0;
// Symbol: ?CheckTabbedBarAlignment@CTabbedPane@@MEAAHXZ
extern "C" int MS_ABI impl__CheckTabbedBarAlignment_CTabbedPane__MEAAHXZ(void*) { return TRUE; }
// Symbol: ?CreateObject@CTabbedPane@@SAPEAVCObject@@XZ
extern "C" CObject* MS_ABI impl__CreateObject_CTabbedPane__SAPEAVCObject__XZ() {
    return CTabbedPane::CreateObject();
}
namespace {
// A single pane needs no group. It takes the place of the group, which stays as an empty hidden window.
void ReplaceWithLastPane(CTabbedPane& group, CDockablePane& pane) {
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

BOOL openmfc::detail::mfccore::DetachGroupTab(CTabbedPane& group, int index, int method, BOOL hide) {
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

// Symbol: ?DetachPane@CTabbedPane@@UEAAHPEAVCWnd@@H@Z
extern "C" int MS_ABI impl__DetachPane_CTabbedPane__UEAAHPEAVCWnd__H_Z(CTabbedPane* group, CWnd* pane, BOOL hide) {
    auto* tabs = pane && pane->m_hWnd ? group->GetTabs() : nullptr;
    const int index = tabs ? tabs->GetTabFromHwnd(pane->m_hWnd) : -1;
    return index >= 0 && openmfc::detail::mfccore::DetachGroupTab(*group, index, 0 /* DM_UNKNOWN */, hide);
}
// Symbol: ?EnableTabAutoColor@CTabbedPane@@SAXH@Z
extern "C" void MS_ABI impl__EnableTabAutoColor_CTabbedPane__SAXH_Z(int enable) {
    impl__m_bIsTabsAutoColor_CTabbedPane__1HA = enable;
}
extern "C" int MS_ABI impl__FloatTab_CBaseTabbedPane__UEAAHPEAVCWnd__HW4AFX_DOCK_METHOD__H_Z(
    CBaseTabbedPane*, CWnd*, int, int, int);

// Symbol: ?FloatTab@CTabbedPane@@UEAAHPEAVCWnd@@HW4AFX_DOCK_METHOD@@H@Z
extern "C" int MS_ABI impl__FloatTab_CTabbedPane__UEAAHPEAVCWnd__HW4AFX_DOCK_METHOD__H_Z(
    CTabbedPane* group, CWnd* pane, int index, int method, int hide) {
    return impl__FloatTab_CBaseTabbedPane__UEAAHPEAVCWnd__HW4AFX_DOCK_METHOD__H_Z(group, pane, index, method, hide);
}
// Symbol: ?GetTabArea@CTabbedPane@@UEBAXAEAVCRect@@0@Z
extern "C" void MS_ABI impl__GetTabArea_CTabbedPane__UEBAXAEAVCRect__0_Z(
    CTabbedPane* pane, CRect& top, CRect& bottom) {
    // The areas are in screen coordinates. The tabs are only at one side.
    auto* tabs = pane->GetTabs();
    if (!tabs || !tabs->m_hWnd) return;
    tabs->GetTabArea(top, bottom);
    CRect& area = tabs->GetLocation() == CMFCBaseTabCtrl::LOCATION_TOP ? top : bottom;
    ::MapWindowPoints(tabs->m_hWnd, nullptr, reinterpret_cast<POINT*>(static_cast<RECT*>(area)), 2);
}
// Symbol: ?IsTabLocationBottom@CTabbedPane@@UEBAHXZ
extern "C" int MS_ABI impl__IsTabLocationBottom_CTabbedPane__UEBAHXZ(void*) {
    return !impl__m_bTabsAlwaysTop_CTabbedPane__2HA;
}
// Symbol: ?OnCreate@CTabbedPane@@IEAAHPEAUtagCREATESTRUCTW@@@Z
extern "C" int MS_ABI impl__OnCreate_CTabbedPane__IEAAHPEAUtagCREATESTRUCTW___Z(CTabbedPane* pane, CREATESTRUCTW* create) {
    return pane ? pane->OnCreate(create) : -1;
}

int CTabbedPane::OnCreate(CREATESTRUCTW* create) {
    if (impl__OnCreate_CDockablePane__IEAAHPEAUtagCREATESTRUCTW___Z(this, create) == -1) return -1;
    auto* type = impl__m_pTabWndRTC_CTabbedPane__2PEAUCRuntimeClass__EA;
    if (!type) type = CMFCTabCtrl::GetThisClass();
    if (!type->IsDerivedFrom(RUNTIME_CLASS(CMFCTabCtrl))) return -1;
    std::unique_ptr<CMFCTabCtrl> tabs(static_cast<CMFCTabCtrl*>(type->CreateObject()));
    RECT client{};
    ::GetClientRect(m_hWnd, &client);
    if (!tabs || !tabs->CreateTabs(impl__m_StyleTabWnd_CTabbedPane__2W4Style_CMFCTabCtrl__A,
            client, this, 1, impl__m_bTabsAlwaysTop_CTabbedPane__2HA ? 1 : 0, FALSE)) return -1;
    tabs->HideSingleTab(TRUE);
    tabs->AutoDestroyWindow(FALSE);   // A pane that leaves the group lives on.
    m_pTabWnd = tabs.release();
    return 0;
}
extern "C" void MS_ABI impl__OnDestroy_CDockablePane__IEAAXXZ(CDockablePane* pThis);
// Symbol: ?OnDestroy@CTabbedPane@@IEAAXXZ
extern "C" void MS_ABI impl__OnDestroy_CTabbedPane__IEAAXXZ(void* pThis) {
    {
        std::lock_guard<std::mutex> lock(g_tabbedPaneMutex);
        g_tabbedPanes.erase(pThis);
    }
    impl__OnDestroy_CDockablePane__IEAAXXZ(static_cast<CDockablePane*>(pThis));
}
// Symbol: ?OnPressCloseButton@CTabbedPane@@MEAAXXZ
extern "C" void MS_ABI impl__OnPressCloseButton_CTabbedPane__MEAAXXZ(CTabbedPane* pane) {
    if (auto* tabs = pane ? pane->GetTabs() : nullptr)
        pane->ShowTab(tabs->GetTabWnd(tabs->GetActiveTab()), FALSE, FALSE);
}
// Symbol: ?ResetTabs@CTabbedPane@@SAXXZ
extern "C" void MS_ABI impl__ResetTabs_CTabbedPane__SAXXZ() {
    std::lock_guard<std::mutex> lock(g_tabbedPaneMutex);
    g_tabbedPanes.clear();
}
// Symbol: ?SetTabAutoColors@CTabbedPane@@SAXAEBV?$CArray@KK@@@Z
extern "C" void MS_ABI impl__SetTabAutoColors_CTabbedPane__SAXAEBV__CArray_KK___Z(const void* colors) {
    impl__m_arTabsAutoColors_CTabbedPane__1V__CArray_KK__A = const_cast<void*>(colors);
    impl__m_bIsTabsAutoColor_CTabbedPane__1HA = TRUE;
}
// Symbol: ??0CTabbedPane@@QEAA@H@Z
extern "C" void* MS_ABI impl___0CTabbedPane__QEAA_H_Z(void* pThis, int iStyle) { return new (pThis) CTabbedPane(iStyle); }
// Symbol: ??1CTabbedPane@@UEAA@XZ
extern "C" void MS_ABI impl___1CTabbedPane__UEAA_XZ(CTabbedPane* pThis) { if (pThis) pThis->CTabbedPane::~CTabbedPane(); }
static_assert(sizeof(CTabbedPane) == 0x518);

CTabbedPane::CTabbedPane(int style) : CBaseTabbedPane(style) {}
CTabbedPane::~CTabbedPane() = default;

const AFX_MSGMAP* AFXAPI CTabbedPane::GetThisMessageMap() {
    return &openmfc::detail::pane17msgmap::classCTabbedPane_msgmap;
}
const AFX_MSGMAP* CTabbedPane::GetMessageMap() const {
    return GetThisMessageMap();
}
