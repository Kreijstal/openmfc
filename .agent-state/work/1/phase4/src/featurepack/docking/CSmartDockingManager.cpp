// CSmartDockingManager: shows the guides at the edges of the frame and the
// central group while the user drags a pane, and the place where it would dock.

#include "detail/ManualSmallStubImplementationsSupport.h"
#include "featurepack/docking/SmartDocking.h"
#include "featurepack/docking/SmartDockingDrag.h"
#include "detail/PaneFrameMembers.h"

#include <new>
#include <utility>
#include "detail/ClassTables.h"
#include "detail/VirtualCall.h"

extern "C" void* MS_ABI impl___0CSmartDockingHighlighterWnd__QEAA_XZ(void* pThis);
extern "C" void MS_ABI impl___1CSmartDockingHighlighterWnd__UEAA_XZ(void* pThis);
extern "C" void MS_ABI impl__Create_CSmartDockingHighlighterWnd__QEAAXPEAVCWnd___Z(void* pThis, CWnd* owner);
extern "C" void MS_ABI impl__Hide_CSmartDockingHighlighterWnd__QEAAXXZ(void* pThis);
extern "C" void MS_ABI impl__ShowAt_CSmartDockingHighlighterWnd__QEAAXVCRect___Z(void* pThis, const RECT* place);
extern "C" void MS_ABI impl__ShowTabbedAt_CSmartDockingHighlighterWnd__QEAAXVCRect__0_Z(void* pThis, const RECT* place, const RECT* tab);
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CSmartDockingStandaloneGuide__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CSmartDockingGroupGuidesManager__SAPEAUCRuntimeClass__XZ();
extern "C" int impl__m_bTabsAlwaysTop_CTabbedPane__2HA;
extern "C" std::int32_t impl__m_bSDParamsModified_CDockingManager__1HA;
extern "C" void MS_ABI impl__PlaceTabPreDocking_CMFCDragFrameImpl__QEAAXPEAVCBaseTabbedPane__H_Z(void* storage, CBaseTabbedPane* group, int);
extern "C" void MS_ABI impl__RemoveTabPreDocking_CMFCDragFrameImpl__QEAAXPEAVCDockablePane___Z(void* storage, void*);

extern "C" void MS_ABI impl__Create_CSmartDockingStandaloneGuide__UEAAXW4SDMarkerPlace_1_PEAVCWnd___Z(void* pThis, int place, CWnd* owner);
extern "C" void MS_ABI impl__Show_CSmartDockingStandaloneGuide__UEAAXH_Z(void* pThis, int show);
extern "C" void MS_ABI impl__AdjustPos_CSmartDockingStandaloneGuide__UEAAXVCRect___Z(void* pThis, const RECT* host);
extern "C" void MS_ABI impl__Highlight_CSmartDockingStandaloneGuide__UEAAXH_Z(void* pThis, int highlighted);
extern "C" int MS_ABI impl__IsPtIn_CSmartDockingStandaloneGuide__UEBAHVCPoint___Z(const void* pThis, long long point);
extern "C" void MS_ABI impl__Create_CSmartDockingGroupGuidesManager__UEAAXPEAVCWnd___Z(void* pThis, CWnd* owner);
extern "C" void MS_ABI impl__Destroy_CSmartDockingGroupGuidesManager__UEAAXXZ(void* pThis);
extern "C" void MS_ABI impl__Show_CSmartDockingGroupGuidesManager__UEAAXH_Z(void* pThis, int show);
extern "C" int MS_ABI impl__AdjustPos_CSmartDockingGroupGuidesManager__UEAAHVCRect__H_Z(void* pThis, const RECT* host, int middle);
extern "C" void* inline__GetGuide_CSmartDockingGroupGuidesManager(void* pThis, int place);
extern "C" void MS_ABI impl__ShowGuide_CSmartDockingGroupGuidesManager__QEAAXW4SDMarkerPlace_CSmartDockingStandaloneGuide__HH_Z(
    void* pThis, int place, int show, int redraw);

namespace openmfc::detail {
namespace {
constexpr int edgeGuides = 4;
constexpr DWORD guideSides[edgeGuides]{CBRS_ALIGN_LEFT, CBRS_ALIGN_RIGHT, CBRS_ALIGN_TOP, CBRS_ALIGN_BOTTOM};

// Both classes can be replaced by the program.
void ShowGuide(CObject* guide, BOOL show) {
    if (guide) Virtual<7>(impl__Show_CSmartDockingStandaloneGuide__UEAAXH_Z)(static_cast<void*>(guide), show);
}
void PlaceGuide(CObject* guide, const RECT* host) {
    RECT copy = *host;   // passed by value: the function owns it
    if (guide) Virtual<8>(impl__AdjustPos_CSmartDockingStandaloneGuide__UEAAXVCRect___Z)(
        static_cast<void*>(guide), static_cast<const RECT*>(&copy));
}
void ShowGroup(CObject* group, BOOL show) {
    if (group) Virtual<7>(impl__Show_CSmartDockingGroupGuidesManager__UEAAXH_Z)(static_cast<void*>(group), show);
}
BOOL PlaceGroup(CObject* group, const RECT* host, int middle) {
    RECT copy = *host;
    return group && Virtual<8>(impl__AdjustPos_CSmartDockingGroupGuidesManager__UEAAHVCRect__H_Z)(
        static_cast<void*>(group), static_cast<const RECT*>(&copy), middle);
}

DWORD EnabledSidesOf(CWnd* dockingWindow) {
    if (dockingWindow && dockingWindow->IsKindOf(RUNTIME_CLASS(CPaneFrameWnd))) {
        CWnd* pane = static_cast<CPaneFrameWnd*>(dockingWindow)->GetFirstVisiblePane();
        if (pane && pane->IsKindOf(RUNTIME_CLASS(CDockablePane))) return static_cast<CDockablePane*>(pane)->GetEnabledAlignment();
    }
    return CBRS_ALIGN_ANY;
}

SmartDockingManager& Manager(void* object) { return *static_cast<SmartDockingManager*>(object); }
} // namespace

SmartDockingManager::SmartDockingManager() {
    impl___0CSmartDockingHighlighterWnd__QEAA_XZ(&m_wndPlaceMarker);
    m_wndPlaceMarker.m_pDockingWnd = nullptr;
}

SmartDockingManager::~SmartDockingManager() {
    Destroy();
    impl___1CSmartDockingHighlighterWnd__UEAA_XZ(&m_wndPlaceMarker);
}

void SmartDockingManager::Create(CWnd* owner, CRuntimeClass* guideClass, CRuntimeClass* centralGroupClass) {
    auto* const defaultGuide = impl__GetThisClass_CSmartDockingStandaloneGuide__SAPEAUCRuntimeClass__XZ();
    auto* const defaultGroup = impl__GetThisClass_CSmartDockingGroupGuidesManager__SAPEAUCRuntimeClass__XZ();
    if (!guideClass) guideClass = defaultGuide;
    if (!centralGroupClass) centralGroupClass = defaultGroup;
    if (!guideClass->IsDerivedFrom(defaultGuide) || !centralGroupClass->IsDerivedFrom(defaultGroup)) return;

    Destroy();
    m_pwndOwner = owner;
    if (m_wndPlaceMarker.m_hWnd) m_wndPlaceMarker.DestroyWindow();
    impl__Create_CSmartDockingHighlighterWnd__QEAAXPEAVCWnd___Z(&m_wndPlaceMarker, owner);

    m_pCentralGroup = static_cast<SmartDockingCentralGroup*>(centralGroupClass->CreateObject());
    for (int place = LeftGuide; place < edgeGuides; ++place) {
        m_arMarkers[place] = guideClass->CreateObject();
        if (m_arMarkers[place]) Virtual<5>(impl__Create_CSmartDockingStandaloneGuide__UEAAXW4SDMarkerPlace_1_PEAVCWnd___Z)(
            static_cast<void*>(m_arMarkers[place]), place, owner);
    }
    if (m_pCentralGroup) {
        Virtual<5>(impl__Create_CSmartDockingGroupGuidesManager__UEAAXPEAVCWnd___Z)(static_cast<void*>(m_pCentralGroup), owner);
        for (int place = CentralLeftGuide; place < GuideCount; ++place)
            m_arMarkers[place] = static_cast<CObject*>(Virtual<9>(inline__GetGuide_CSmartDockingGroupGuidesManager)(
                static_cast<void*>(m_pCentralGroup), place));
    }
    m_bCreated = TRUE;
}

void SmartDockingManager::Destroy() {
    if (!m_bCreated) return;
    Stop();
    m_bCreated = FALSE;
    for (int place = LeftGuide; place < edgeGuides; ++place) delete std::exchange(m_arMarkers[place], nullptr);
    for (int place = CentralLeftGuide; place < GuideCount; ++place) m_arMarkers[place] = nullptr;
    if (m_pCentralGroup) {
        Virtual<6>(impl__Destroy_CSmartDockingGroupGuidesManager__UEAAXXZ)(static_cast<void*>(m_pCentralGroup));
        delete std::exchange(m_pCentralGroup, nullptr);
    }
}

void SmartDockingManager::Start(CWnd* dockingWindow) {
    if (!m_bCreated || m_bStarted) return;
    m_bStarted = m_bShown = TRUE;
    m_bCentralGroupShown = FALSE;
    m_pDockingWnd = m_wndPlaceMarker.m_pDockingWnd = dockingWindow;
    m_dwEnabledAlignment = EnabledSidesOf(dockingWindow);
    for (int place = LeftGuide; place < edgeGuides; ++place) {
        PlaceGuide(m_arMarkers[place], m_rcOuter);
        if (m_dwEnabledAlignment & guideSides[place]) ShowGuide(m_arMarkers[place], TRUE);
    }
}

void SmartDockingManager::Stop() {
    if (!m_bStarted) return;
    m_bStarted = FALSE;
    for (int place = LeftGuide; place < edgeGuides; ++place) ShowGuide(m_arMarkers[place], FALSE);
    ShowGroup(m_pCentralGroup, FALSE);
    m_nHiliteSideNo = NoGuide;
    HidePlace();
}

void SmartDockingManager::Show(BOOL show) {
    if (!m_bStarted || m_bShown == show) return;
    m_bShown = show;
    if (m_bCentralGroupShown) ShowGroup(m_pCentralGroup, show);
    for (int place = LeftGuide; place < edgeGuides; ++place)
        if (m_dwEnabledAlignment & guideSides[place]) ShowGuide(m_arMarkers[place], show);
    if (!show) HidePlace();
}

bool SmartDockingManager::IsUnder(int place, CPoint point) const {
    if (place == CentralMiddleGuide && !m_pCentralGroup->m_bMiddleIsOn) return false;
    long long packed;
    std::memcpy(&packed, &point, sizeof(packed));
    return Virtual<10>(impl__IsPtIn_CSmartDockingStandaloneGuide__UEBAHVCPoint___Z)(
        static_cast<const void*>(m_arMarkers[place]), packed);
}

// A central guide wins over a guide at the edge below it.
void SmartDockingManager::OnMouseMove(CPoint point) {
    if (!m_bStarted) return;
    m_nHiliteSideNo = NoGuide;
    for (int place = GuideCount - 1; place >= LeftGuide; --place) {
        if (!m_arMarkers[place]) continue;
        if (m_nHiliteSideNo == NoGuide && IsUnder(place, point)) m_nHiliteSideNo = place;
        Virtual<9>(impl__Highlight_CSmartDockingStandaloneGuide__UEAAXH_Z)(
            static_cast<void*>(m_arMarkers[place]), m_nHiliteSideNo == place);
    }
}

void SmartDockingManager::OnPosChange() {
    if (!m_bStarted) return;
    RECT bounds{};
    if (m_pwndOwner && m_pwndOwner->m_hWnd) {
        ::GetClientRect(m_pwndOwner->m_hWnd, &bounds);
        ::MapWindowPoints(m_pwndOwner->m_hWnd, nullptr, reinterpret_cast<POINT*>(&bounds), 2);
    }
    for (int place = LeftGuide; place < edgeGuides; ++place) PlaceGuide(m_arMarkers[place], &bounds);
    PlaceGroup(m_pCentralGroup, &bounds, -1);
}

void SmartDockingManager::SetOuterRect(CRect outer) {
    if (m_pwndOwner && m_pwndOwner->m_hWnd)
        ::MapWindowPoints(m_pwndOwner->m_hWnd, nullptr, reinterpret_cast<POINT*>(&outer), 2);
    m_rcOuter = outer;
    if (!m_bStarted) return;
    for (int place = LeftGuide; place < edgeGuides; ++place) {
        PlaceGuide(m_arMarkers[place], m_rcOuter);
        ShowGuide(m_arMarkers[place], TRUE);
    }
    PlaceGroup(m_pCentralGroup, m_rcOuter, -1);
}

void SmartDockingManager::EnableCentralGuides(DWORD enabledAlignment) {
    if (!m_pCentralGroup) return;
    for (const int side : {LeftGuide, TopGuide, RightGuide, BottomGuide})
        impl__ShowGuide_CSmartDockingGroupGuidesManager__QEAAXW4SDMarkerPlace_CSmartDockingStandaloneGuide__HH_Z(
            m_pCentralGroup, CentralLeftGuide + side, (enabledAlignment & guideSides[side]) != 0, TRUE);
}

void SmartDockingManager::MoveCentralGroup(const RECT& bounds, int middle, DWORD enabledAlignment) {
    if (!m_bStarted) return;
    EnableCentralGuides(enabledAlignment);
    if (PlaceGroup(m_pCentralGroup, &bounds, middle)) m_nHiliteSideNo = NoGuide;
}

void SmartDockingManager::ShowCentralGroup(BOOL show, DWORD enabledAlignment) {
    if (m_bCentralGroupShown == show) return;
    m_bCentralGroupShown = show;
    if (!m_bStarted || !m_bShown) return;
    EnableCentralGuides(enabledAlignment);
    ShowGroup(m_pCentralGroup, show);
}

void SmartDockingManager::ShowPlaceAt(const RECT& place) {
    if (m_bStarted && m_bShown && m_nHiliteSideNo != NoGuide)
        impl__ShowAt_CSmartDockingHighlighterWnd__QEAAXVCRect___Z(&m_wndPlaceMarker, &place);
}

void SmartDockingManager::ShowTabbedPlaceAt(const CRect& place, int tabOffset, int tabWidth, int tabHeight) {
    if (!m_bStarted) return;
    const int top = impl__m_bTabsAlwaysTop_CTabbedPane__2HA ? place.top - tabHeight : place.Height();
    const CRect tab(CPoint(tabOffset, top), CSize(tabWidth, tabHeight));
    impl__ShowTabbedAt_CSmartDockingHighlighterWnd__QEAAXVCRect__0_Z(&m_wndPlaceMarker, place, tab);
}

void SmartDockingManager::HidePlace() {
    if (m_bCreated) impl__Hide_CSmartDockingHighlighterWnd__QEAAXXZ(&m_wndPlaceMarker);
}

void SmartDockingManager::CauseCancelMode() {
    if (m_bStarted && m_pDockingWnd && ::IsWindow(m_pDockingWnd->m_hWnd))
        ::SendMessageW(m_pDockingWnd->m_hWnd, WM_CANCELMODE, 0, 0);
}
} // namespace openmfc::detail

using openmfc::detail::Manager;

// ---- the drag of a frame ---------------------------------------------------------

namespace {
using namespace openmfc::detail;
using mfccore::DockingDrop;

// The part of the frame, or the pane, over which the central guides are shown.
struct SmartTarget {
    CDockablePane* pane = nullptr;
    CRect bounds;                  // in screen coordinates
    bool found = false;
    bool takesTabs = false;
};

CMultiPaneFrameWnd* FloatingTargetAt(const CDockingManager& manager, const CMultiPaneFrameWnd& frame, CPoint point) {
    auto* other = const_cast<CDockingManager&>(manager).FrameFromPoint(point, const_cast<CMultiPaneFrameWnd*>(&frame), TRUE);
    return other && other->IsKindOf(CMultiPaneFrameWnd::GetThisClass()) ? static_cast<CMultiPaneFrameWnd*>(other) : nullptr;
}

SmartTarget SmartTargetAt(const CDockingManager& manager, const CMultiPaneFrameWnd& frame, CPoint point) {
    SmartTarget target;
    const auto* state = openmfc::detail::mfccore::FindDockingState(&manager);
    auto* dragged = const_cast<CMultiPaneFrameWnd&>(frame).GetFirstVisiblePane();
    if (!state || !state->parentFrame || !dragged || !dragged->IsKindOf(RUNTIME_CLASS(CDockablePane))) return target;
    const HWND host = state->parentFrame->m_hWnd;
    const auto* floating = FloatingTargetAt(manager, frame, point);
    const HWND parent = floating ? floating->m_hWnd : host;
    for (auto* candidate : state->panes) {
        if (!candidate || !candidate->m_hWnd || !candidate->IsKindOf(RUNTIME_CLASS(CDockablePane)) ||
            ::GetParent(candidate->m_hWnd) != parent || !::IsWindowVisible(candidate->m_hWnd)) continue;
        auto* pane = static_cast<CDockablePane*>(candidate);
        CRect bounds;
        ::GetWindowRect(pane->m_hWnd, bounds);
        if (pane->IsAutoHideMode() || !bounds.PtInRect(point)) continue;
        auto* first = static_cast<CDockablePane*>(dragged);
        if (!pane->CanAcceptPane(first) || !first->CanAcceptPane(pane)) return target;
        return {pane, bounds, true, pane->CanBeAttached() && first->CanBeAttached()};
    }
    if (floating) return target;
    RECT client = state->clientAreaBounds;
    ::MapWindowPoints(host, nullptr, reinterpret_cast<POINT*>(&client), 2);
    target.bounds = CRect(client);
    target.found = target.bounds.PtInRect(point) != FALSE;
    return target;
}

DWORD SideOfGuide(int place) {
    switch (place) {
    case LeftGuide: case CentralLeftGuide: return CBRS_ALIGN_LEFT;
    case RightGuide: case CentralRightGuide: return CBRS_ALIGN_RIGHT;
    case TopGuide: case CentralTopGuide: return CBRS_ALIGN_TOP;
    case BottomGuide: case CentralBottomGuide: return CBRS_ALIGN_BOTTOM;
    }
    return 0;
}

// The place that the frame would take, at most half of the area.
CRect PlaceAtSide(CRect area, DWORD side, CSize frame) {
    const LONG width = (std::min)(frame.cx, area.Width() / 2), height = (std::min)(frame.cy, area.Height() / 2);
    switch (side) {
    case CBRS_ALIGN_LEFT: area.right = area.left + width; break;
    case CBRS_ALIGN_RIGHT: area.left = area.right - width; break;
    case CBRS_ALIGN_TOP: area.bottom = area.top + height; break;
    case CBRS_ALIGN_BOTTOM: area.top = area.bottom - height; break;
    }
    return area;
}

SmartDockingManager* GuidesOf(const CDockingManager& manager) {
    auto** slot = openmfc::detail::SmartDockingSlot(manager);
    return slot ? static_cast<SmartDockingManager*>(*slot) : nullptr;
}

SmartDockingManager* CreateGuides(CDockingManager& manager, CWnd* owner) {
    auto** slot = openmfc::detail::SmartDockingSlot(manager);
    if (!slot) return nullptr;
    // New parameters need new guides.
    if (std::exchange(impl__m_bSDParamsModified_CDockingManager__1HA, FALSE)) delete std::exchange(*slot, nullptr);
    if (!*slot) {
        auto* guides = new SmartDockingManager;
        *slot = guides;
        guides->Create(owner, nullptr, nullptr);
    }
    return static_cast<SmartDockingManager*>(*slot);
}

// A tab in the group shows the place there instead of the dragged frame.
void PreviewTab(CMultiPaneFrameWnd& frame, CBaseTabbedPane* group) {
    auto* drag = &openmfc::detail::MembersOf(frame).m_dragFrameImpl;
    const bool hidden = !::IsWindowVisible(frame.m_hWnd);
    if (group) {
        impl__PlaceTabPreDocking_CMFCDragFrameImpl__QEAAXPEAVCBaseTabbedPane__H_Z(drag, group, TRUE);
        if (!hidden) ::ShowWindow(frame.m_hWnd, SW_HIDE);
    } else {
        impl__RemoveTabPreDocking_CMFCDragFrameImpl__QEAAXPEAVCDockablePane___Z(drag, nullptr);
        if (hidden) ::ShowWindow(frame.m_hWnd, SW_SHOWNA);
    }
}
}

namespace {
// Highlights the guide under the mouse and the place that it stands for.
bool HighlightGuide(SmartDockingManager& guides, const CDockingManager& manager, CMultiPaneFrameWnd& frame, CPoint point) {
    guides.OnMouseMove(point);
    const int place = guides.HighlightedPlace();
    if (place == NoGuide) {
        PreviewTab(frame, nullptr);
        guides.HidePlace();
        return false;
    }
    const auto target = SmartTargetAt(manager, frame, point);
    if (place == CentralMiddleGuide) {
        auto* group = target.pane && target.pane->IsKindOf(RUNTIME_CLASS(CBaseTabbedPane))
            ? static_cast<CBaseTabbedPane*>(target.pane) : nullptr;
        PreviewTab(frame, group);
        constexpr int tabOffset = 10, tabWidth = 40, tabHeight = 15;
        if (group || !target.pane) guides.HidePlace();
        else {
            CRect page = target.bounds;
            (impl__m_bTabsAlwaysTop_CTabbedPane__2HA ? page.top : page.bottom) += impl__m_bTabsAlwaysTop_CTabbedPane__2HA ? tabHeight : -tabHeight;
            guides.ShowTabbedPlaceAt(page, tabOffset, tabWidth, tabHeight);
        }
        return true;
    }
    PreviewTab(frame, nullptr);
    CRect window;
    ::GetWindowRect(frame.m_hWnd, window);
    RECT outer = mfccore::OuterEdges(manager);
    ::MapWindowPoints(mfccore::FindDockingState(&manager)->parentFrame->m_hWnd, nullptr, reinterpret_cast<POINT*>(&outer), 2);
    const CRect area = place < CentralLeftGuide ? CRect(outer) : target.bounds;
    const CRect bounds = PlaceAtSide(area, SideOfGuide(place), window.Size());
    guides.ShowPlaceAt(*static_cast<const RECT*>(bounds));
    return true;
}
}

bool openmfc::detail::FollowSmartGuide(CDockingManager& manager, CMultiPaneFrameWnd& frame, CPoint point) {
    const auto* state = mfccore::FindDockingState(&manager);
    if (!state || !state->parentFrame || !state->parentFrame->m_hWnd) return false;
    auto* guides = CreateGuides(manager, state->parentFrame);
    if (!guides) return false;
    if (!guides->IsStarted()) {
        guides->SetOuterRect(CRect(mfccore::OuterEdges(manager)));
        guides->Start(&frame);
    }
    return HighlightGuide(*guides, manager, frame, point);
}

void openmfc::detail::MoveSmartGuides(CDockingManager& manager, CMultiPaneFrameWnd& frame, CPoint point) {
    auto* guides = GuidesOf(manager);
    if (!guides || !guides->IsStarted()) return;
    const auto target = SmartTargetAt(manager, frame, point);
    if (target.found) guides->MoveCentralGroup(*static_cast<const RECT*>(target.bounds), target.takesTabs, CBRS_ALIGN_ANY);
    guides->ShowCentralGroup(target.found, CBRS_ALIGN_ANY);
    HighlightGuide(*guides, manager, frame, point);
}

DockingDrop openmfc::detail::SmartDockingDrop(const CDockingManager& manager, const CMultiPaneFrameWnd& frame, CPoint point) {
    const auto* guides = GuidesOf(manager);
    const int place = guides && guides->IsStarted() ? guides->HighlightedPlace() : int(NoGuide);
    if (place == NoGuide) return {};
    const auto target = SmartTargetAt(manager, frame, point);
    if (place == CentralMiddleGuide) return {target.pane, 0, target.pane ? mfccore::DelayDockToTab : mfccore::NoDockingChange, false};
    const bool atFrame = place < CentralLeftGuide;
    return {atFrame ? nullptr : target.pane, SideOfGuide(place), mfccore::DelayDock, atFrame};
}

void openmfc::detail::StopSmartDocking(CDockingManager& manager) {
    if (auto* guides = GuidesOf(manager)) guides->Stop();
}

// Symbol: ??0CSmartDockingManager@@QEAA@XZ
extern "C" void* MS_ABI impl___0CSmartDockingManager__QEAA_XZ(void* pThis) {
    const openmfc::detail::tables::InstallOnReturn installTable(pThis, openmfc::detail::tables::of::CSmartDockingManager);
    return ::new (pThis) openmfc::detail::SmartDockingManager;
}
// Symbol: ??1CSmartDockingManager@@UEAA@XZ
extern "C" void MS_ABI impl___1CSmartDockingManager__UEAA_XZ(void* pThis) {
    if (pThis) Manager(pThis).openmfc::detail::SmartDockingManager::~SmartDockingManager();
}

// Symbol: ?CauseCancelMode@CSmartDockingManager@@QEAAXXZ
extern "C" void MS_ABI impl__CauseCancelMode_CSmartDockingManager__QEAAXXZ(void* pThis) {
    if (pThis) Manager(pThis).CauseCancelMode();
}

// Symbol: ?Create@CSmartDockingManager@@QEAAXPEAVCWnd@@PEAUCRuntimeClass@@1@Z
extern "C" void MS_ABI impl__Create_CSmartDockingManager__QEAAXPEAVCWnd__PEAUCRuntimeClass__1_Z(
    void* pThis, CWnd* pwndOwner, CRuntimeClass* prtMarker, CRuntimeClass* prtCentralGroup) {
    if (pThis) Manager(pThis).Create(pwndOwner, prtMarker, prtCentralGroup);
}

// Symbol: ?Destroy@CSmartDockingManager@@QEAAXXZ
extern "C" void MS_ABI impl__Destroy_CSmartDockingManager__QEAAXXZ(void* pThis) {
    if (pThis) Manager(pThis).Destroy();
}

// Symbol: ?HidePlace@CSmartDockingManager@@QEAAXXZ
extern "C" void MS_ABI impl__HidePlace_CSmartDockingManager__QEAAXXZ(void* pThis) {
    if (pThis) Manager(pThis).HidePlace();
}

// Symbol: ?MoveCentralGroup@CSmartDockingManager@@QEAAXVCRect@@HK@Z
extern "C" void MS_ABI impl__MoveCentralGroup_CSmartDockingManager__QEAAXVCRect__HK_Z(
    void* pThis, const RECT* pRect, int nMiddleIsOn, DWORD dwEnabledAlignment) {
    if (pThis && pRect) Manager(pThis).MoveCentralGroup(*pRect, nMiddleIsOn, dwEnabledAlignment);
}

// Symbol: ?OnMouseMove@CSmartDockingManager@@QEAAXVCPoint@@@Z
extern "C" void MS_ABI impl__OnMouseMove_CSmartDockingManager__QEAAXVCPoint___Z(void* pThis, long long point) {
    if (pThis) Manager(pThis).OnMouseMove(openmfc::detail::UnpackPoint(point));
}

// Symbol: ?OnPosChange@CSmartDockingManager@@QEAAXXZ
extern "C" void MS_ABI impl__OnPosChange_CSmartDockingManager__QEAAXXZ(void* pThis) {
    if (pThis) Manager(pThis).OnPosChange();
}

// Symbol: ?SetOuterRect@CSmartDockingManager@@QEAAXVCRect@@@Z
extern "C" void MS_ABI impl__SetOuterRect_CSmartDockingManager__QEAAXVCRect___Z(void* pThis, const RECT* pRcOuter) {
    if (pThis && pRcOuter) Manager(pThis).SetOuterRect(*pRcOuter);
}

// Symbol: ?Show@CSmartDockingManager@@QEAAXH@Z
extern "C" void MS_ABI impl__Show_CSmartDockingManager__QEAAXH_Z(void* pThis, int bShow) {
    if (pThis) Manager(pThis).Show(bShow);
}

// Symbol: ?ShowCentralGroup@CSmartDockingManager@@QEAAXHK@Z
extern "C" void MS_ABI impl__ShowCentralGroup_CSmartDockingManager__QEAAXHK_Z(
    void* pThis, int bShow, DWORD dwEnabledAlignment) {
    if (pThis) Manager(pThis).ShowCentralGroup(bShow, dwEnabledAlignment);
}

// Symbol: ?ShowPlaceAt@CSmartDockingManager@@QEAAXVCRect@@@Z
extern "C" void MS_ABI impl__ShowPlaceAt_CSmartDockingManager__QEAAXVCRect___Z(void* pThis, const RECT* pRect) {
    if (pThis && pRect) Manager(pThis).ShowPlaceAt(*pRect);
}

// Symbol: ?ShowTabbedPlaceAt@CSmartDockingManager@@QEAAXVCRect@@HHH@Z
extern "C" void MS_ABI impl__ShowTabbedPlaceAt_CSmartDockingManager__QEAAXVCRect__HHH_Z(
    void* pThis, const RECT* pRect, int nTabXOffset, int nTabWidth, int nTabHeight) {
    if (pThis && pRect) Manager(pThis).ShowTabbedPlaceAt(*pRect, nTabXOffset, nTabWidth, nTabHeight);
}

// Symbol: ?Start@CSmartDockingManager@@QEAAXPEAVCWnd@@@Z
extern "C" void MS_ABI impl__Start_CSmartDockingManager__QEAAXPEAVCWnd___Z(void* pThis, CWnd* pDockingWnd) {
    if (pThis) Manager(pThis).Start(pDockingWnd);
}

// Symbol: ?Stop@CSmartDockingManager@@QEAAXXZ
extern "C" void MS_ABI impl__Stop_CSmartDockingManager__QEAAXXZ(void* pThis) {
    if (pThis) Manager(pThis).Stop();
}
