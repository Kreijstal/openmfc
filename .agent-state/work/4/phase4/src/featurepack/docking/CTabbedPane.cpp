// Panes that share one place, with a tab for each of them.
#define OPENMFC_APPCORE_IMPL

#include "detail/CbarcoreSupport.h"
#include "detail/MfccoreSupport.h"
#include "detail/Pane17MsgmapSupport.h"

#include <memory>
#include <vector>

extern "C" {
extern CRuntimeClass* impl__m_pTabWndRTC_CTabbedPane__2PEAUCRuntimeClass__EA;
int MS_ABI impl__OnCreate_CDockablePane__IEAAHPEAUtagCREATESTRUCTW___Z(CDockablePane*, CREATESTRUCTW*);
void MS_ABI impl__OnDestroy_CDockablePane__IEAAXXZ(CDockablePane* pThis);
int MS_ABI impl__DetachPane_CBaseTabbedPane__UEAAHPEAVCWnd__H_Z(CBaseTabbedPane*, CWnd*, BOOL);
int MS_ABI impl__FloatTab_CBaseTabbedPane__UEAAHPEAVCWnd__HW4AFX_DOCK_METHOD__H_Z(
    CBaseTabbedPane*, CWnd*, int, int, int);
void MS_ABI impl__EnableAutoColor_CMFCBaseTabCtrl__QEAAXH_Z(CMFCBaseTabCtrl*, BOOL enable);
void MS_ABI impl__SetAutoColors_CMFCBaseTabCtrl__QEAAXAEBV__CArray_KK___Z(
    CMFCBaseTabCtrl*, const CArray<COLORREF, COLORREF>& colors);
int MS_ABI impl__ModifyTabStyle_CMFCTabCtrl__QEAAHW4Style_1__Z(CMFCTabCtrl* pThis, int style);
}

// Symbol: ?m_arTabsAutoColors@CTabbedPane@@1V?$CArray@KK@@A
extern "C" CArray<COLORREF, COLORREF> impl__m_arTabsAutoColors_CTabbedPane__1V__CArray_KK__A{};
// Symbol: ?m_bIsTabsAutoColor@CTabbedPane@@1HA
extern "C" int impl__m_bIsTabsAutoColor_CTabbedPane__1HA = FALSE;
// Symbol: ?m_bTabsAlwaysTop@CTabbedPane@@2HA
extern "C" int impl__m_bTabsAlwaysTop_CTabbedPane__2HA = FALSE;
// Symbol: ?m_lstTabbedControlBars@CTabbedPane@@1V?$CList@PEAUHWND__@@PEAU1@@@A
extern "C" CList<HWND, HWND> impl__m_lstTabbedControlBars_CTabbedPane__1V__CList_PEAUHWND____PEAU1___A{};
// Symbol: ?m_StyleTabWnd@CTabbedPane@@2W4Style@CMFCTabCtrl@@A
extern "C" int impl__m_StyleTabWnd_CTabbedPane__2W4Style_CMFCTabCtrl__A = 0;

namespace {
constexpr UINT tabWindowId = 101;
constexpr int atBottom = 0;   // CMFCBaseTabCtrl::Location
constexpr int atTop = 1;

// The panes of all threads and frames that have a window.
CList<HWND, HWND>& TabbedPanes() { return impl__m_lstTabbedControlBars_CTabbedPane__1V__CList_PEAUHWND____PEAU1___A; }

CMFCTabCtrl* TabsOf(const CTabbedPane& pane) {
    auto* tabs = const_cast<CTabbedPane&>(pane).GetUnderlyingWindow();
    return tabs && tabs->IsKindOf(RUNTIME_CLASS(CMFCTabCtrl)) ? static_cast<CMFCTabCtrl*>(tabs) : nullptr;
}

// The border of the visual manager.
void ApplyBorder(CMFCBaseTabCtrl& tabs) {
    tabs.SetTabBorderSize(CMFCVisualManager::GetInstance()->GetDockingTabsBordersSize(), TRUE);
}

void ApplyAutoColors(CMFCTabCtrl& tabs) {
    const BOOL enabled = impl__m_bIsTabsAutoColor_CTabbedPane__1HA;
    const auto& colors = impl__m_arTabsAutoColors_CTabbedPane__1V__CArray_KK__A;
    impl__EnableAutoColor_CMFCBaseTabCtrl__QEAAXH_Z(&tabs, enabled);
    // Without colors of the program the tabs have their own.
    if (enabled && !colors.IsEmpty()) impl__SetAutoColors_CMFCBaseTabCtrl__QEAAXAEBV__CArray_KK___Z(&tabs, colors);
}
}

// Symbol: ?CheckTabbedBarAlignment@CTabbedPane@@MEAAHXZ
extern "C" int MS_ABI impl__CheckTabbedBarAlignment_CTabbedPane__MEAAHXZ(void*) {
    return TRUE;   // the tabs fit at every side
}
// Symbol: ?CreateObject@CTabbedPane@@SAPEAVCObject@@XZ
extern "C" CObject* MS_ABI impl__CreateObject_CTabbedPane__SAPEAVCObject__XZ() {
    return CTabbedPane::CreateObject();
}
// Symbol: ?DetachPane@CTabbedPane@@UEAAHPEAVCWnd@@H@Z
extern "C" int MS_ABI impl__DetachPane_CTabbedPane__UEAAHPEAVCWnd__H_Z(CTabbedPane* group, CWnd* pane, BOOL hide) {
    return impl__DetachPane_CBaseTabbedPane__UEAAHPEAVCWnd__H_Z(group, pane, hide);
}
// Symbol: ?EnableTabAutoColor@CTabbedPane@@SAXH@Z
extern "C" void MS_ABI impl__ResetTabs_CTabbedPane__SAXXZ();
extern "C" void MS_ABI impl__EnableTabAutoColor_CTabbedPane__SAXH_Z(int enable) {
    impl__m_bIsTabsAutoColor_CTabbedPane__1HA = enable;
    impl__ResetTabs_CTabbedPane__SAXXZ();
}
// Symbol: ?FloatTab@CTabbedPane@@UEAAHPEAVCWnd@@HW4AFX_DOCK_METHOD@@H@Z
extern "C" int MS_ABI impl__FloatTab_CTabbedPane__UEAAHPEAVCWnd__HW4AFX_DOCK_METHOD__H_Z(
    CTabbedPane* group, CWnd* pane, int index, int method, int hide) {
    // The last pane stays; the whole group can float instead.
    if (!group || group->GetTabsNum() <= 1) return FALSE;
    return impl__FloatTab_CBaseTabbedPane__UEAAHPEAVCWnd__HW4AFX_DOCK_METHOD__H_Z(group, pane, index, method, hide);
}
// Symbol: ?GetTabArea@CTabbedPane@@UEBAXAEAVCRect@@0@Z
extern "C" void MS_ABI impl__GetTabArea_CTabbedPane__UEBAXAEAVCRect__0_Z(void* pThis, CRect* rectTabAreaTop, CRect* rectTabAreaBottom) {
    ::SetRectEmpty(*rectTabAreaTop);
    ::SetRectEmpty(*rectTabAreaBottom);
    auto* tabs = TabsOf(*static_cast<const CTabbedPane*>(pThis));
    if (!tabs) return;
    CRect& used = tabs->GetLocation() == atBottom ? *rectTabAreaBottom : *rectTabAreaTop;
    tabs->GetTabsRect(used);
    if (tabs->m_hWnd) ::MapWindowPoints(tabs->m_hWnd, nullptr, reinterpret_cast<POINT*>(static_cast<RECT*>(used)), 2);
}
// Symbol: ?IsTabLocationBottom@CTabbedPane@@UEBAHXZ
extern "C" int MS_ABI impl__IsTabLocationBottom_CTabbedPane__UEBAHXZ(void* pThis) {
    const auto* tabs = TabsOf(*static_cast<const CTabbedPane*>(pThis));
    return tabs ? tabs->GetLocation() == atBottom : !impl__m_bTabsAlwaysTop_CTabbedPane__2HA;
}
// Symbol: ?OnCreate@CTabbedPane@@IEAAHPEAUtagCREATESTRUCTW@@@Z
extern "C" int MS_ABI impl__OnCreate_CTabbedPane__IEAAHPEAUtagCREATESTRUCTW___Z(CTabbedPane* pane, CREATESTRUCTW* create) {
    return pane ? pane->OnCreate(create) : -1;
}

int CTabbedPane::OnCreate(CREATESTRUCTW* create) {
    if (impl__OnCreate_CDockablePane__IEAAHPEAUtagCREATESTRUCTW___Z(this, create) == -1) return -1;
    auto* type = impl__m_pTabWndRTC_CTabbedPane__2PEAUCRuntimeClass__EA;
    if (!type || !type->IsDerivedFrom(RUNTIME_CLASS(CMFCTabCtrl))) return -1;
    std::unique_ptr<CMFCTabCtrl> tabs(static_cast<CMFCTabCtrl*>(type->CreateObject()));
    RECT client{};
    ::GetClientRect(m_hWnd, &client);
    if (!tabs || !tabs->CreateTabs(impl__m_StyleTabWnd_CTabbedPane__2W4Style_CMFCTabCtrl__A,
            client, this, tabWindowId, impl__m_bTabsAlwaysTop_CTabbedPane__2HA ? atTop : atBottom, FALSE)) return -1;
    m_pTabWnd = tabs.release();
    m_pTabWnd->AutoDestroyWindow(FALSE);   // A pane that leaves the group lives on.
    m_pTabWnd->HideSingleTab(TRUE);
    ApplyBorder(*m_pTabWnd);
    if (impl__m_bIsTabsAutoColor_CTabbedPane__1HA) ApplyAutoColors(*m_pTabWnd);
    TabbedPanes().AddTail(m_hWnd);
    return 0;
}
// Symbol: ?OnDestroy@CTabbedPane@@IEAAXXZ
extern "C" void MS_ABI impl__OnDestroy_CTabbedPane__IEAAXXZ(void* pThis) {
    auto* pane = static_cast<CTabbedPane*>(pThis);
    const auto position = TabbedPanes().Find(pane->m_hWnd);
    if (position != nullptr) TabbedPanes().RemoveAt(position);
    impl__OnDestroy_CDockablePane__IEAAXXZ(pane);
}
// Symbol: ?OnPressCloseButton@CTabbedPane@@MEAAXXZ
extern "C" void MS_ABI impl__OnPressCloseButton_CTabbedPane__MEAAXXZ(CTabbedPane* pane) {
    // The button closes the active tab, and with the last one the group.
    auto* tabs = pane ? pane->GetUnderlyingWindow() : nullptr;
    if (!tabs) return;
    const int active = tabs->GetActiveTab();
    if (active < 0 || !tabs->IsTabVisible(active)) return;
    tabs->ShowTab(active, FALSE, TRUE, TRUE);
    if (!tabs->GetVisibleTabsNum()) pane->ShowPane(FALSE, FALSE, FALSE);
}
// Symbol: ?ResetTabs@CTabbedPane@@SAXXZ
extern "C" void MS_ABI impl__ResetTabs_CTabbedPane__SAXXZ() {
    std::vector<HWND> windows;
    for (auto position = TabbedPanes().GetHeadPosition(); position != nullptr;)
        windows.push_back(TabbedPanes().GetNext(position));
    for (HWND window : windows) {
        auto* pane = static_cast<CWnd*>(CWnd::FromHandlePermanent(window));
        if (!pane || !pane->IsKindOf(RUNTIME_CLASS(CTabbedPane))) continue;
        auto* tabs = TabsOf(static_cast<CTabbedPane&>(*pane));
        if (!tabs) continue;
        ApplyAutoColors(*tabs);
        ApplyBorder(*tabs);
        impl__ModifyTabStyle_CMFCTabCtrl__QEAAHW4Style_1__Z(tabs, impl__m_StyleTabWnd_CTabbedPane__2W4Style_CMFCTabCtrl__A);
        tabs->RecalcLayout();
        if (tabs->m_hWnd) ::InvalidateRect(tabs->m_hWnd, nullptr, TRUE);
    }
}
// Symbol: ?SetTabAutoColors@CTabbedPane@@SAXAEBV?$CArray@KK@@@Z
extern "C" void MS_ABI impl__SetTabAutoColors_CTabbedPane__SAXAEBV__CArray_KK___Z(const CArray<COLORREF, COLORREF>& colors) {
    auto& own = impl__m_arTabsAutoColors_CTabbedPane__1V__CArray_KK__A;
    if (&colors != &own) own.Copy(colors);
    impl__ResetTabs_CTabbedPane__SAXXZ();
}
// Symbol: ??0CTabbedPane@@QEAA@H@Z
extern "C" void* MS_ABI impl___0CTabbedPane__QEAA_H_Z(void* pThis, int iStyle) { return new (pThis) CTabbedPane(iStyle); }
// Symbol: ??1CTabbedPane@@UEAA@XZ
extern "C" void MS_ABI impl___1CTabbedPane__UEAA_XZ(CTabbedPane* pThis) { if (pThis) pThis->CTabbedPane::~CTabbedPane(); }

CTabbedPane::CTabbedPane(int style) : CBaseTabbedPane(style) {}
CTabbedPane::~CTabbedPane() = default;

const AFX_MSGMAP* AFXAPI CTabbedPane::GetThisMessageMap() {
    return &openmfc::detail::pane17msgmap::classCTabbedPane_msgmap;
}
const AFX_MSGMAP* CTabbedPane::GetMessageMap() const {
    return GetThisMessageMap();
}
