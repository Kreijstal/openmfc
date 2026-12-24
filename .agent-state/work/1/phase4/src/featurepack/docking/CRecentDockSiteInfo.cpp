// CRecentDockSiteInfo: where a pane was before it was docked, floated or tabbed
// elsewhere. It holds one place at the frame and one in a floating frame.

#include "detail/ManualSmallStubImplementationsSupport.h"
#include "detail/CRecentPaneContainerInfoSupport.h"
#include "detail/PaneContainers.h"

#include <utility>
#include <vector>
#include "detail/ClassTables.h"
#include "detail/VirtualCall.h"

extern "C" void* MS_ABI impl___0CRecentPaneContainerInfo__QEAA_XZ(void* pThis);
extern "C" void* MS_ABI impl___4CRecentPaneContainerInfo__QEAAAEAV0_AEAV0__Z(void* pThis, void* pSrc);
extern "C" void* MS_ABI impl__GetDefaultPaneDivider_CDockablePane__QEBAPEAVCPaneDivider__XZ(const CDockablePane* pThis);
extern "C" void MS_ABI impl__AddRef_CPaneContainer__QEAAXXZ(void* pThis);

extern "C" void MS_ABI impl__Init_CRecentDockSiteInfo__QEAAXXZ(void* pThis);
extern "C" void MS_ABI impl__SaveListOfRecentPanes_CRecentDockSiteInfo__QEAAXAEAV__CList_PEAUHWND____PEAU1___H_Z(
    void* pThis, void* pLstOrg, int bForSlider);

namespace {
struct LastPercent : CDockablePane {
    static int Of(const CDockablePane& pane) { return pane.*(&LastPercent::m_nLastPercent); }
};

using PlaceInfo = S_Crecentpanecontainerinfo;   // CRecentPaneContainerInfo

CRecentDockSiteInfoLayout& Info(void* object) { return static_cast<CRecentDockSiteInfo*>(object)->m_layout; }

PlaceInfo& PlaceOf(CRecentDockSiteInfoLayout& info, BOOL atFrame) {
    return reinterpret_cast<PlaceInfo&>(atFrame ? info.m_recentSliderInfo : info.m_recentMiniFrameInfo);
}
PlaceInfo& PlaceOf(void* object, BOOL atFrame) { return PlaceOf(Info(object), atFrame); }

// The place keeps the container alive although the pane has left it.
void Refer(void*& slot, CPaneContainer* container) {
    if (container) impl__AddRef_CPaneContainer__QEAAXXZ(container);
    auto* previous = static_cast<CPaneContainer*>(std::exchange(slot, container));
    if (previous) previous->Release();
}

void ResetPlace(PlaceInfo& place) {
    place.m_rectDockedRect = {0, 0, 30, 30};
    place.m_nRecentPercent = 50;
    place.m_bIsRecentLeftBar = TRUE;
    place.m_pRecentBarContainer = place.m_pRecentContainerOfTabWnd = nullptr;
}

CDockablePane* DockablePaneOf(CPane* pane) {
    return pane && pane->IsKindOf(RUNTIME_CLASS(CDockablePane)) ? static_cast<CDockablePane*>(pane) : nullptr;
}

void ReplacePanes(PlaceInfo& place, const std::vector<HWND>& panes) {
    list_removeall(&place);
    for (HWND pane : panes) list_addtail(&place, pane);
}
} // namespace

// Symbol: ??0CRecentDockSiteInfo@@QEAA@PEAVCPane@@@Z
extern "C" void* MS_ABI impl___0CRecentDockSiteInfo__QEAA_PEAVCPane___Z(void* pThis, void* pPane) {
    const openmfc::detail::tables::InstallOnReturn installTable(pThis, openmfc::detail::tables::of::CRecentDockSiteInfo);
    auto& info = Info(pThis);
    impl___0CRecentPaneContainerInfo__QEAA_XZ(&info.m_recentSliderInfo);
    impl___0CRecentPaneContainerInfo__QEAA_XZ(&info.m_recentMiniFrameInfo);
    impl__Init_CRecentDockSiteInfo__QEAAXXZ(pThis);
    info.m_pBar = static_cast<CPane*>(pPane);
    return pThis;
}

// Symbol: ??1CRecentDockSiteInfo@@UEAA@XZ
extern "C" void MS_ABI impl___1CRecentDockSiteInfo__UEAA_XZ(void* pThis) {
    impl___1CRecentPaneContainerInfo__UEAA_XZ(&PlaceOf(pThis, FALSE));
    impl___1CRecentPaneContainerInfo__UEAA_XZ(&PlaceOf(pThis, TRUE));
}

// Copies made by the assignment operator hold no reference of their own, so
// the containers are only forgotten here.
// Symbol: ?CleanUp@CRecentDockSiteInfo@@QEAAXXZ
extern "C" void MS_ABI impl__CleanUp_CRecentDockSiteInfo__QEAAXXZ(void* pThis) {
    impl__Init_CRecentDockSiteInfo__QEAAXXZ(pThis);
    ResetPlace(PlaceOf(pThis, TRUE));
    ResetPlace(PlaceOf(pThis, FALSE));
}

// Symbol: ?GetRecentDefaultPaneDivider@CRecentDockSiteInfo@@QEAAPEAVCPaneDivider@@XZ
extern "C" void* MS_ABI impl__GetRecentDefaultPaneDivider_CRecentDockSiteInfo__QEAAPEAVCPaneDivider__XZ(void* pThis) {
    auto* window = static_cast<CWnd*>(CWnd::FromHandlePermanent(Info(pThis).m_hRecentDefaultSlider));
    return window && window->IsKindOf(RUNTIME_CLASS(CPaneDivider)) ? window : nullptr;
}

// Symbol: ?GetRecentDockedPercent@CRecentDockSiteInfo@@QEAAHH@Z
extern "C" int MS_ABI impl__GetRecentDockedPercent_CRecentDockSiteInfo__QEAAHH_Z(void* pThis, int bForSlider) {
    return PlaceOf(pThis, bForSlider).m_nRecentPercent;
}

// Symbol: ?GetRecentDockedRect@CRecentDockSiteInfo@@QEAAAEAVCRect@@H@Z
extern "C" void* MS_ABI impl__GetRecentDockedRect_CRecentDockSiteInfo__QEAAAEAVCRect__H_Z(void* pThis, int bForSlider) {
    return &PlaceOf(pThis, bForSlider).m_rectDockedRect;
}

// Symbol: ?GetRecentListOfPanes@CRecentDockSiteInfo@@QEAAAEAV?$CList@PEAUHWND__@@PEAU1@@@H@Z
extern "C" void* MS_ABI impl__GetRecentListOfPanes_CRecentDockSiteInfo__QEAAAEAV__CList_PEAUHWND____PEAU1___H_Z(void* pThis, int bForSlider) {
    return &PlaceOf(pThis, bForSlider).m_lstRecentListOfBars;
}

// Symbol: ?GetRecentPaneContainer@CRecentDockSiteInfo@@QEAAPEAVCPaneContainer@@H@Z
extern "C" void* MS_ABI impl__GetRecentPaneContainer_CRecentDockSiteInfo__QEAAPEAVCPaneContainer__H_Z(void* pThis, int bForSlider) {
    return PlaceOf(pThis, bForSlider).m_pRecentBarContainer;
}

// Symbol: ?GetRecentTabContainer@CRecentDockSiteInfo@@QEAAPEAVCPaneContainer@@H@Z
extern "C" void* MS_ABI impl__GetRecentTabContainer_CRecentDockSiteInfo__QEAAPEAVCPaneContainer__H_Z(void* pThis, int bForSlider) {
    return PlaceOf(pThis, bForSlider).m_pRecentContainerOfTabWnd;
}

// Symbol: ?Init@CRecentDockSiteInfo@@QEAAXXZ
extern "C" void MS_ABI impl__Init_CRecentDockSiteInfo__QEAAXXZ(void* pThis) {
    auto& info = Info(pThis);
    info.m_rectRecentFloatingRect = {10, 10, 110, 110};
    info.m_dwRecentAlignmentToFrame = CBRS_ALIGN_LEFT;
    info.m_nRecentTabNumber = -1;
    info.m_nRecentRowIndex = 0;
    info.m_pRecentDockBar = nullptr;
    info.m_pRecentDockBarRow = nullptr;
    info.m_hRecentDefaultSlider = info.m_hRecentMiniFrame = nullptr;
}

// Symbol: ?IsRecentLeftPane@CRecentDockSiteInfo@@QEAAHH@Z
extern "C" int MS_ABI impl__IsRecentLeftPane_CRecentDockSiteInfo__QEAAHH_Z(void* pThis, int bForSlider) {
    return PlaceOf(pThis, bForSlider).m_bIsRecentLeftBar;
}

// Symbol: ?SaveListOfRecentPanes@CRecentDockSiteInfo@@QEAAXAEAV?$CList@PEAUHWND__@@PEAU1@@@H@Z
extern "C" void MS_ABI impl__SaveListOfRecentPanes_CRecentDockSiteInfo__QEAAXAEAV__CList_PEAUHWND____PEAU1___H_Z(
    void* pThis, void* pLstOrg, int bForSlider) {
    if (!pLstOrg) return;
    const auto& source = *static_cast<const CList<HWND, HWND>*>(pLstOrg);
    std::vector<HWND> panes;
    for (auto position = source.GetHeadPosition(); position != nullptr;) panes.push_back(source.GetNext(position));
    ReplacePanes(PlaceOf(pThis, bForSlider), panes);
}

// Symbol: ?SetInfo@CRecentDockSiteInfo@@UEAAXHAEAV1@@Z
extern "C" void MS_ABI impl__SetInfo_CRecentDockSiteInfo__UEAAXHAEAV1__Z(void* pThis, int bForSlider, void* pSrcInfo) {
    if (!pSrcInfo || pSrcInfo == pThis) return;
    auto& info = Info(pThis);
    auto& source = Info(pSrcInfo);
    if (bForSlider) {
        info.m_dwRecentAlignmentToFrame = source.m_dwRecentAlignmentToFrame;
        info.m_hRecentDefaultSlider = source.m_hRecentDefaultSlider;
    } else {
        info.m_rectRecentFloatingRect = source.m_rectRecentFloatingRect;
        info.m_hRecentMiniFrame = source.m_hRecentMiniFrame;
    }
    // The side stays: the pane may take the free half of another container.
    auto& place = PlaceOf(info, bForSlider);
    auto& from = PlaceOf(source, bForSlider);
    place.m_rectDockedRect = from.m_rectDockedRect;
    place.m_nRecentPercent = from.m_nRecentPercent;
    Refer(place.m_pRecentBarContainer, static_cast<CPaneContainer*>(from.m_pRecentBarContainer));
    Refer(place.m_pRecentContainerOfTabWnd, static_cast<CPaneContainer*>(from.m_pRecentContainerOfTabWnd));
    impl__SaveListOfRecentPanes_CRecentDockSiteInfo__QEAAXAEAV__CList_PEAUHWND____PEAU1___H_Z(
        pThis, &from.m_lstRecentListOfBars, bForSlider);
}

// Symbol: ?StoreDockInfo@CRecentDockSiteInfo@@UEAAXPEAVCPaneContainer@@PEAVCDockablePane@@@Z
extern "C" void MS_ABI impl__StoreDockInfo_CRecentDockSiteInfo__UEAAXPEAVCPaneContainer__PEAVCDockablePane___Z(
    void* pThis, void* pRecentContainer, void* pTabbedBar) {
    auto& info = Info(pThis);
    auto* pane = DockablePaneOf(info.m_pBar);
    if (!pane) return;
    // A page of a tabbed group has the place of the group.
    auto* group = static_cast<CDockablePane*>(pTabbedBar);
    auto* holder = group ? group : pane;

    RECT bounds{};
    if (pane->m_hWnd) ::GetWindowRect(pane->m_hWnd, &bounds);
    CWnd* host = nullptr;
    auto* divider = static_cast<CWnd*>(impl__GetDefaultPaneDivider_CDockablePane__QEBAPEAVCPaneDivider__XZ(holder));
    if (divider) {
        info.m_dwRecentAlignmentToFrame = holder->GetCurrentAlignment();
        info.m_hRecentDefaultSlider = divider->m_hWnd;
        host = holder->GetDockSiteFrameWnd();
    } else if ((host = holder->GetParentMiniFrame(FALSE)) != nullptr) {
        info.m_hRecentMiniFrame = host->m_hWnd;
        RECT floating{};
        ::GetWindowRect(host->m_hWnd, &floating);
        info.m_rectRecentFloatingRect = floating;
    }
    if (host && host->m_hWnd) ::MapWindowPoints(nullptr, host->m_hWnd, reinterpret_cast<POINT*>(&bounds), 2);

    auto& place = PlaceOf(info, divider != nullptr);
    auto* container = static_cast<CPaneContainer*>(pRecentContainer);
    place.m_rectDockedRect = bounds;
    place.m_nRecentPercent = LastPercent::Of(*holder);
    if (container) place.m_bIsRecentLeftBar = container->IsLeftPane(holder);
    Refer(place.m_pRecentBarContainer, group ? nullptr : container);
    Refer(place.m_pRecentContainerOfTabWnd, group ? container : nullptr);
}

// Symbol: ??4CRecentDockSiteInfo@@QEAAAEAV0@AEAV0@@Z
extern "C" void* MS_ABI impl___4CRecentDockSiteInfo__QEAAAEAV0_AEAV0__Z(void* pThis, void* pSrc) {
    if (!pSrc || pSrc == pThis) return pThis;
    auto& info = Info(pThis);
    const auto& source = Info(pSrc);
    info.m_rectRecentFloatingRect = source.m_rectRecentFloatingRect;
    info.m_dwRecentAlignmentToFrame = source.m_dwRecentAlignmentToFrame;
    info.m_nRecentTabNumber = source.m_nRecentTabNumber;
    info.m_nRecentRowIndex = source.m_nRecentRowIndex;
    info.m_pRecentDockBar = source.m_pRecentDockBar;
    info.m_pRecentDockBarRow = source.m_pRecentDockBarRow;
    info.m_hRecentDefaultSlider = source.m_hRecentDefaultSlider;
    info.m_hRecentMiniFrame = source.m_hRecentMiniFrame;
    for (const BOOL atFrame : {TRUE, FALSE})
        impl___4CRecentPaneContainerInfo__QEAAAEAV0_AEAV0__Z(&PlaceOf(pThis, atFrame), &PlaceOf(pSrc, atFrame));
    return pThis;
}
