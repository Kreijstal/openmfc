// The strip at a side of the frame with the buttons of hidden panes.
#define OPENMFC_APPCORE_IMPL
#include "detail/FeaturePackDockSite.h"
#include "detail/DockingPanesRow.h"
#include "detail/ManualSmallStubImplementationsSupport.h"
#include "detail/CMemDCSupport.h"

#include <new>
#include <vector>
#include "detail/VirtualCall.h"

extern "C" void* MS_ABI impl__RowFromPane_CDockSite__IEBAPEAVCDockingPanesRow__PEAVCBasePane___Z(
    const void* pThis, CBasePane* pBar);
extern "C" void* MS_ABI impl__AddRow_CDockSite__QEAAPEAVCDockingPanesRow__PEAU__POSITION__H_Z(
    void* site, void* position, int height);
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCAutoHideBar__SAPEAUCRuntimeClass__XZ();
extern "C" int impl__m_nExtraSpace_CAutoHideDockSite__1HA;

namespace {
constexpr auto dockAtRect = static_cast<AFX_DOCK_METHOD>(4);   // DM_RECT

CAutoHideDockSite& Site(void* site) { return *static_cast<CAutoHideDockSite*>(site); }
const CAutoHideDockSite& Site(const void* site) { return *static_cast<const CAutoHideDockSite*>(site); }

// All buttons of a site are in its only row.
CDockingPanesRow* FirstRow(const CDockSite& site) {
    return site.m_lstDockBarRows.IsEmpty() ? nullptr :
        static_cast<CDockingPanesRow*>(const_cast<CObject*>(site.m_lstDockBarRows.GetHead()));
}

// The buttons keep the order in which the panes were hidden. The bars of a
// tabbed group find each other by it.
void MoveToEnd(CDockingPanesRow& row, CPane& bar) {
    const auto pos = row.m_lstControlBars.Find(&bar);
    if (pos == nullptr || row.m_lstControlBars.GetTail() == &bar) return;
    row.m_lstControlBars.RemoveAt(pos);
    row.m_lstControlBars.AddTail(&bar);
}

CDockingPanesRow* AddButtonRow(CDockSite& site, int thickness) {
    const int extra = impl__m_nExtraSpace_CAutoHideDockSite__1HA;
    auto* row = static_cast<CDockingPanesRow*>(
        impl__AddRow_CDockSite__QEAAPEAVCDockingPanesRow__PEAU__POSITION__H_Z(&site, nullptr, thickness + extra));
    if (!row) return nullptr;
    // The free space is between the buttons and the view.
    const DWORD side = site.GetCurrentAlignment();
    openmfc::detail::mfccore::ConfigureAutoHideRow(row, extra, (side & (CBRS_ALIGN_RIGHT | CBRS_ALIGN_BOTTOM)) != 0);
    return row;
}
}

IMPLEMENT_DYNCREATE(CAutoHideDockSite, CDockSite)

// Symbol: ??0CAutoHideDockSite@@QEAA@XZ
extern "C" void* MS_ABI impl___0CAutoHideDockSite__QEAA_XZ(void* storage) {
    return storage ? ::new (storage) CAutoHideDockSite : nullptr;
}
// Symbol: ??1CAutoHideDockSite@@UEAA@XZ
extern "C" void MS_ABI impl___1CAutoHideDockSite__UEAA_XZ(void* site) {
    if (site) static_cast<CAutoHideDockSite*>(site)->CAutoHideDockSite::~CAutoHideDockSite();
}
// Symbol: ?CanAcceptPane@CAutoHideDockSite@@UEBAHPEBVCBasePane@@@Z
extern "C" int MS_ABI impl__CanAcceptPane_CAutoHideDockSite__UEBAHPEBVCBasePane___Z(
    const void* pThis, const CBasePane* pBar) {
    return Site(pThis).CAutoHideDockSite::CanAcceptPane(pBar);
}

BOOL CAutoHideDockSite::CanAcceptPane(const CBasePane* pane) const {
    return pane && (pane->IsKindOf(RUNTIME_CLASS(CMFCAutoHideBar)) ||
        pane->IsKindOf(impl__GetThisClass_CMFCAutoHideBar__SAPEAUCRuntimeClass__XZ()));
}

// Symbol: ?CreateObject@CAutoHideDockSite@@SAPEAVCObject@@XZ
extern "C" CObject* MS_ABI impl__CreateObject_CAutoHideDockSite__SAPEAVCObject__XZ() {
    return CAutoHideDockSite::CreateObject();
}

// Symbol: ?DockPane@CAutoHideDockSite@@UEAAXPEAVCPane@@W4AFX_DOCK_METHOD@@PEBUtagRECT@@@Z
extern "C" void MS_ABI impl__DockPane_CAutoHideDockSite__UEAAXPEAVCPane__W4AFX_DOCK_METHOD__PEBUtagRECT___Z(
    void* pThis, CPane* pane, int, const RECT* rect) {
    if (!pane) return;
    auto& site = Site(pThis);
    const bool horizontal = site.IsHorizontal() != FALSE;
    const CSize size = pane->CalcFixedLayout(FALSE, horizontal);
    if (site.m_lstControlBars.Find(pane) != nullptr) return;
    auto* row = FirstRow(site);
    if (!row) row = AddButtonRow(site, horizontal ? size.cy : size.cx);
    if (!row) return;
    site.m_lstControlBars.AddTail(pane);
    // A bar that did not come through PrepareToDock must still find the site when it goes away.
    if (!pane->m_pParentDockBar) pane->m_pParentDockBar = reinterpret_cast<CDockBar*>(&site);
    if (site.m_hWnd && !(site.GetStyle() & WS_VISIBLE)) site.ShowWindow(SW_SHOWNA);
    row->AddPane(pane, dockAtRect, rect, TRUE);
    if (!rect || ::IsRectEmpty(rect)) MoveToEnd(*row, *pane);
    site.AdjustDockingLayout();
    CRect unused(0, 0, 0, 0);
    site.RepositionPanes(unused);
}

// Symbol: ?GetAlignRect@CAutoHideDockSite@@QEBAXAEAVCRect@@@Z
extern "C" void MS_ABI impl__GetAlignRect_CAutoHideDockSite__QEBAXAEAVCRect___Z(const void* pThis, CRect* pRect) {
    const auto& site = Site(pThis);
    if (!site.m_hWnd) return;
    // The strip without its ends, which belong to the neighbouring strips.
    ::GetWindowRect(site.m_hWnd, *pRect);
    if (site.IsHorizontal()) {
        pRect->left += site.m_nOffsetLeft;
        pRect->right -= site.m_nOffsetRight;
    } else {
        pRect->top += site.m_nOffsetLeft;
        pRect->bottom -= site.m_nOffsetRight;
    }
}

// Symbol: ?OnPaint@CAutoHideDockSite@@IEAAXXZ
extern "C" void MS_ABI impl__OnPaint_CAutoHideDockSite__IEAAXXZ(void* pThis) {
    auto& site = Site(pThis);
    CPaintDC paint(&site);
    alignas(S_Cmemdc) unsigned char storage[sizeof(S_Cmemdc)];
    impl___0CMemDC__QEAA_AEAVCDC__PEAVCWnd___Z(storage, &paint, &site);
    auto* buffer = reinterpret_cast<S_Cmemdc*>(storage);
    CDC* dc = buffer->m_bMemDC ? reinterpret_cast<CDC*>(&buffer->m_dcMem) : &paint;
    CRect client;
    site.GetClientRect(client);
    CMFCVisualManager::GetInstance()->OnFillBarBackground(dc, &site, client, client);
    impl___1CMemDC__UEAA_XZ(storage);
}

// Symbol: ?RepositionPanes@CAutoHideDockSite@@UEAAXAEAVCRect@@@Z
extern "C" void MS_ABI impl__RepositionPanes_CAutoHideDockSite__UEAAXAEAVCRect___Z(void* pThis, CRect*) {
    auto& site = Site(pThis);
    std::vector<void*> rows;
    for (auto pos = site.m_lstDockBarRows.GetHeadPosition(); pos != nullptr;)
        rows.push_back(site.m_lstDockBarRows.GetNext(pos));
    for (auto* row : rows) openmfc::detail::mfccore::ArrangeAutoHideRow(row, site.m_nOffsetLeft);
}

// Symbol: ?UnSetAutoHideMode@CAutoHideDockSite@@QEAAXPEAVCMFCAutoHideBar@@@Z
extern "C" void MS_ABI impl__UnSetAutoHideMode_CAutoHideDockSite__QEAAXPEAVCMFCAutoHideBar___Z(
    void* pThis, CMFCAutoHideBar* pAutohideToolbar) {
    if (!pAutohideToolbar) return;
    auto* row = static_cast<CDockingPanesRow*>(
        impl__RowFromPane_CDockSite__IEBAPEAVCDockingPanesRow__PEAVCBasePane___Z(pThis, pAutohideToolbar));
    if (!row) return;
    // A group of tabs has one bar for each tab. The bars go away with their
    // buttons, and the row with its last bar.
    CObList group;
    row->GetGroupFromPane(pAutohideToolbar, group);
    CDockablePane* first = nullptr;
    while (!group.IsEmpty()) {
        auto* bar = static_cast<CMFCAutoHideBar*>(group.RemoveHead());
        auto* pane = bar->GetFirstAHWindow();
        bar->UnSetAutoHideMode(first);
        if (!first) first = pane;
    }
}

// Symbol: ?m_nExtraSpace@CAutoHideDockSite@@1HA
extern "C" int impl__m_nExtraSpace_CAutoHideDockSite__1HA = 2;
