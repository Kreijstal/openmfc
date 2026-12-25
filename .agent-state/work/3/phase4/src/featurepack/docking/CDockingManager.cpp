// CDockingManager: docks, floats, hides, stores and restores the panes of a frame.

#define OPENMFC_APPCORE_IMPL

#include "detail/MfccoreSupport.h"
#include "detail/PaneContainerLayout.h"
#include "detail/PaneContainers.h"
#include "detail/MultiPaneFrameSupport.h"
#include "detail/PaneFrameMembers.h"
#include "detail/CSmartDockingInfoSupport.h"
#include "detail/FeaturePackDockSite.h"
#include "detail/CMFCAutoHideButtonSupport.h"
#include "detail/ClassicDockingSupport.h"
#include "detail/CMFCCaptionBarSupport.h"
#include "detail/SdkVirtualCall.h"
#include "openmfc/afxole.h"

#include <cstdlib>
#include <cstring>
#include <memory>
#include "detail/VirtualCall.h"
#include "SmartDockingDrag.h"

extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCReBar__SAPEAUCRuntimeClass__XZ();
extern "C" void* MS_ABI impl___0CSmartDockingInfo__QEAA_XZ(void* pThis);
extern "C" void MS_ABI impl__CopyTo_CSmartDockingInfo__QEAAXAEAV1__Z(void*, void*);
extern "C" std::int32_t impl__m_bSDParamsModified_CDockingManager__1HA;
extern "C" std::uint32_t impl__m_dockModeGlobal_CDockingManager__1W4AFX_DOCK_TYPE__A;
extern "C" int impl__m_nDockSensitivity_CDockingManager__2HA;
extern "C" std::uint32_t impl__m_nTimeOutBeforeDockingBarDock_CDockingManager__2IA;
extern "C" unsigned long MS_ABI impl__GetCurrentAlignment_CBasePane__UEBAKXZ(const CBasePane*);
extern "C" int MS_ABI impl__GetDlgCtrlID_CWnd__QEBAHXZ(const CWnd*);
extern "C" void* impl__m_pAutoHideToolbarRTC_CDockingManager__2PEAUCRuntimeClass__EA;
extern "C" BOOL MS_ABI impl__AfxIsExtendedFrameClass__YAHPEAVCWnd___Z(CWnd*);
extern "C" BOOL MS_ABI impl__Create_CMFCAutoHideBar__UEAAHPEB_WKAEBUtagRECT__PEAVCWnd__IKPEAUCCreateContext___Z(
    CMFCAutoHideBar*, const wchar_t*, DWORD, const RECT&, CWnd*, UINT, DWORD, CCreateContext*);
extern "C" void MS_ABI impl__DockPane_CAutoHideDockSite__UEAAXPEAVCPane__W4AFX_DOCK_METHOD__PEBUtagRECT___Z(
    void*, CPane*, int, const RECT*);
extern "C" void MS_ABI impl__RepositionPanes_CAutoHideDockSite__UEAAXAEAVCRect___Z(void*, CRect*);
extern "C" void MS_ABI impl__Slide_CDockablePane__UEAAXHH_Z(CDockablePane*, BOOL, BOOL);
extern "C" void* MS_ABI impl__GetDefaultPaneDivider_CDockablePane__QEBAPEAVCPaneDivider__XZ(const CDockablePane*);
extern "C" void MS_ABI impl__AlignAutoHidePane_CDockingManager__QEAAXPEAVCPaneDivider__H_Z(
    CDockingManager*, CPaneDivider*, BOOL);
extern "C" void MS_ABI impl__CalcPaneOffset_CDockingManager__IEAAXPEAVCAutoHideDockSite___Z(
    CDockingManager*, CAutoHideDockSite*);

extern "C" int MS_ABI impl__FindRowIndex_CDockSite__QEAAHPEAVCDockingPanesRow___Z(void*, void*);
extern "C" void* MS_ABI impl__FindPaneByID_CDockSite__QEAAPEAVCPane__I_Z(void*, unsigned int);
extern "C" HWND MS_ABI impl__GetSafeHwnd_CWnd__QEBAPEAUHWND____XZ(const CWnd*);
extern "C" BOOL MS_ABI impl__CheckAlignment_CGlobalUtils__QEBAHVCPoint__PEAVCBasePane__HPEBVCDockingManager__HAEAKKPEBUtagRECT___Z(
    const void*, long long, CBasePane*, int, const CDockingManager*, BOOL, DWORD*, DWORD, const RECT*);

extern "C" CString* MS_ABI impl__AFXGetRegPath__YA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__PEB_W0_Z(
    CString*, const wchar_t*, const wchar_t*);
extern "C" void MS_ABI impl__Serialize_CDockingManager__UEAAXAEAVCArchive___Z(CDockingManager*, CArchive&);
extern "C" void MS_ABI impl__Serialize_CMFCBaseTabCtrl__UEAAXAEAVCArchive___Z(CMFCBaseTabCtrl*, CArchive&);
extern "C" void MS_ABI impl__ApplyRestoredTabInfo_CBaseTabbedPane__UEAAXH_Z(CBaseTabbedPane*, int);
extern "C" void MS_ABI impl__Init_CPaneDivider__QEAAXHPEAVCWnd___Z(void*, int, CWnd*);
extern "C" void MS_ABI impl__Serialize_CPaneDivider__UEAAXAEAVCArchive___Z(void*, CArchive&);
extern "C" void MS_ABI impl__SetDockState_CPaneFrameWnd__UEAAXPEAVCDockingManager___Z(void*, void*);
extern "C" void MS_ABI impl__SetDockState_CMultiPaneFrameWnd__UEAAXPEAVCDockingManager___Z(void*, void*);
extern "C" void* impl__m_pSliderRTC_CPaneDivider__2PEAUCRuntimeClass__EA;
extern "C" void* impl__m_pParentWndForSerialize_CPaneFrameWnd__1PEAVCFrameWnd__EA;
extern "C" int impl__m_bRestoringDockState_CDockingManager__2HA;
extern "C" int impl__m_bSavingState_CDockingManager__2HA;
extern "C" void* MS_ABI impl__GetParentTabbedPane_CBasePane__QEBAPEAVCBaseTabbedPane__XZ(const CBasePane*);

namespace openmfc::detail::mfccore {
struct DockingProfileArchive {
    struct TabGroup {
        UINT id;
        std::vector<RestoredTab> tabs;
        int active;
    };
    struct AutoHidePane {
        UINT id;
        DWORD alignment;
        BOOL visible;
        RECT bounds;
        BOOL first;
        BOOL last;
        BOOL active;
    };
    std::vector<TabGroup> tabs;
    std::vector<std::unique_ptr<CPaneDivider>> edges;
    std::vector<std::unique_ptr<CPaneFrameWnd>> floating;
    std::vector<AutoHidePane> autoHide;
    std::vector<UINT> hiddenMdi;
    std::unordered_map<UINT, BOOL> visibility;
};
}

namespace {
constexpr wchar_t dockingProfileValue[] = L"DockingPaneAndPaneDividers";
constexpr DWORD maxDockingProfileBytes = 64 * 1024 * 1024;
constexpr DWORD visibilityRecord = 0x56464d4f; // OMFV

template<class T> class ScopedValue {
public:
    ScopedValue(T& value, T temporary) : slot(value), previous(std::exchange(value, temporary)) {}
    ~ScopedValue() { slot = previous; }
private:
    T& slot;
    T previous;
};

CString DockingProfilePath(const wchar_t* profile, UINT frameId) {
    alignas(CString) unsigned char storage[sizeof(CString)];
    auto* root = reinterpret_cast<CString*>(storage);
    impl__AFXGetRegPath__YA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__PEB_W0_Z(
        root, L"DockingManagers", profile);
    CString path(std::move(*root));
    root->~CString();
    CString section;
    section.Format(L"%sDockingManager-%d", path.GetString(), static_cast<int>(frameId));
    return section;
}

void ApplyDockingLayout(CDockingManager& manager, DockingProfileArchive& restored);

int ReadLayoutCount(CArchive& archive) {
    int count = 0;
    archive >> count;
    if (count < 0 || count > 65535) AfxThrowArchiveException(CArchiveException::badIndex, nullptr);
    return count;
}
}

extern "C" void* MS_ABI impl__FrameFromPoint_CDockingManager__UEBAPEAVCPaneFrameWnd__VCPoint__PEAV2_H_Z(
    const CDockingManager* manager, CPoint point, const CPaneFrameWnd* ignore, int multiOnly);
namespace {
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMultiPaneFrameWnd__SAPEAUCRuntimeClass__XZ();
extern "C" int MS_ABI impl__GetDockingStatus_CDockablePane__UEAA_AW4AFX_CS_STATUS__VCPoint__H_Z(
    CDockablePane* pane, void* point, int sensitivity);

struct DockSiteInfo {   // AFX_DOCKSITE_INFO
    DWORD alignment;
    CRuntimeClass* dockSiteRuntimeClass;
};

bool HasVisibleStyle(HWND window) { return (::GetWindowLongPtrW(window, GWL_STYLE) & WS_VISIBLE) != 0; }

bool IsVerticalEdge(DWORD side) {
    return side == CBRS_ALIGN_LEFT || side == CBRS_ALIGN_RIGHT;
}

// Runtime state that only this file needs.
struct ManagerExtras {
    std::unordered_map<UINT, HWND> menuPanes;   // the items of the last menu of panes
    bool menuShowsToolbarsOnly = false;
    bool menuShown = false;
    HWND menu = nullptr;
    bool published = false;                     // see PublicMembers
    std::unordered_set<HWND> resizedEdges;      // their stored thickness counts, not that of the panes
    RECT insideAutoHideSites{};                 // the part of the frame where hidden panes slide
    // The place over which the user holds a floating frame.
    CBasePane* target = nullptr;
    int status = NoDockingChange;
    ULONGLONG since = 0;
};

std::unordered_map<const CDockingManager*, ManagerExtras>& AllExtras() {
    static thread_local std::unordered_map<const CDockingManager*, ManagerExtras> extras;
    return extras;
}

ManagerExtras& ExtrasOf(const CDockingManager* manager) { return AllExtras()[manager]; }

std::vector<CPaneFrameWnd*> MiniFramesOf(const DockingManagerState& state) {
    std::vector<CPaneFrameWnd*> frames;
    for (void* frame : state.miniFrames)
        if (frame && static_cast<CPaneFrameWnd*>(frame)->m_hWnd) frames.push_back(static_cast<CPaneFrameWnd*>(frame));
    return frames;
}

CDockablePane* AsDockablePane(CWnd* window) {
    return window && window->m_hWnd && window->IsKindOf(RUNTIME_CLASS(CDockablePane)) ? static_cast<CDockablePane*>(window) : nullptr;
}

// Docked and automatically hidden panes, but no floating ones and no toolbars.
std::vector<CDockablePane*> DockedPanesOf(const DockingManagerState& state) {
    std::vector<CDockablePane*> panes;
    for (auto* pane : state.panes)
        if (auto* dockable = AsDockablePane(pane); dockable && !state.floatingPanes.count(pane)) panes.push_back(dockable);
    return panes;
}

template <typename T>
bool InsertManagerStateEntry(T**& entries, std::size_t& count, std::size_t& capacity,
                             std::size_t index, T* value) {
    if (index > count) index = count;
    if (count == capacity) {
        const std::size_t newCapacity = capacity == 0 ? 4 : capacity * 2;
        T** grown = static_cast<T**>(std::realloc(entries, newCapacity * sizeof(T*)));
        if (!grown) return false;
        entries = grown;
        capacity = newCapacity;
    }
    if (index < count) {
        std::memmove(entries + index + 1, entries + index, (count - index) * sizeof(T*));
    }
    entries[index] = value;
    ++count;
    return true;
}

CDockSite* CreateDockSiteForManager(CDockingManager* manager, const DockSiteInfo& info,
                                     std::size_t position) {
    auto& state = EnsureDockingState(manager);
    if (!state.parentFrame || !info.dockSiteRuntimeClass ||
        !info.dockSiteRuntimeClass->IsDerivedFrom(RUNTIME_CLASS(CDockSite))) return nullptr;

    std::unique_ptr<CDockSite> site(static_cast<CDockSite*>(info.dockSiteRuntimeClass->CreateObject()));
    if (!site || !site->Create(info.alignment, RECT{}, state.parentFrame, 0, nullptr))
        return nullptr;

    const bool autoHide = site->IsKindOf(RUNTIME_CLASS(CAutoHideDockSite));
    site->SetDockingManager(manager);
    state.dockSites.insert(state.dockSites.begin() + std::min(position, state.dockSites.size()),
                           {site.get(), info.alignment & CBRS_ALIGN_ANY, autoHide});
    return site.release();
}

constexpr DWORD dockingEdges[]{CBRS_ALIGN_TOP, CBRS_ALIGN_BOTTOM, CBRS_ALIGN_LEFT, CBRS_ALIGN_RIGHT};

// Takes the sites with the buttons of hidden panes from the edges of the area.
// Those at the top and the bottom are as wide as the area, the others lie between them.
std::vector<std::pair<HWND, RECT>> TakeAutoHideSites(const DockingManagerState& state, RECT& area) {
    std::vector<std::pair<HWND, RECT>> places;
    for (const DWORD side : dockingEdges) {
        for (const auto& entry : state.dockSites) {
            if (!entry.autoHide || entry.alignment != side || !entry.site->m_hWnd) continue;
            RECT current{};
            if (DockSiteRowsChange() || !entry.site->m_lstDockBarRows.IsEmpty()) ::GetWindowRect(entry.site->m_hWnd, &current);
            const LONG width = (std::min)(current.right - current.left, area.right - area.left);
            const LONG height = (std::min)(current.bottom - current.top, area.bottom - area.top);
            RECT place = area;
            switch (side) {
            case CBRS_ALIGN_LEFT: place.right = area.left += width; break;
            case CBRS_ALIGN_RIGHT: place.left = area.right -= width; break;
            case CBRS_ALIGN_TOP: place.bottom = area.top += height; break;
            case CBRS_ALIGN_BOTTOM: place.top = area.bottom -= height; break;
            }
            places.emplace_back(entry.site->m_hWnd, place);
        }
    }
    return places;
}

void LayoutAutoHideSites(CDockingManager& manager, const DockingManagerState& state, RECT available) {
    const auto places = TakeAutoHideSites(state, available);
    if (places.empty()) return;
    ExtrasOf(&manager).insideAutoHideSites = available;
    HDWP layout = ::BeginDeferWindowPos(static_cast<int>(places.size()));
    for (const auto& [window, bounds] : places) {
        if (!layout) break;
        layout = ::DeferWindowPos(layout, window, nullptr, bounds.left, bounds.top,
            bounds.right - bounds.left, bounds.bottom - bounds.top, SWP_NOZORDER | SWP_NOACTIVATE);
    }
    if (layout) ::EndDeferWindowPos(layout);
    for (const auto& entry : state.dockSites) {
        if (!entry.autoHide) continue;
        auto* site = static_cast<CAutoHideDockSite*>(entry.site);
        site->m_nOffsetLeft = site->m_nOffsetRight = 0;
    }
    for (const auto& entry : state.dockSites) {
        if (entry.autoHide)
            impl__CalcPaneOffset_CDockingManager__IEAAXPEAVCAutoHideDockSite___Z(
                &manager, static_cast<CAutoHideDockSite*>(entry.site));
    }
    for (const auto& entry : state.dockSites) {
        if (entry.autoHide && !entry.site->m_lstDockBarRows.IsEmpty())
            openmfc::detail::Virtual<168>(impl__RepositionPanes_CAutoHideDockSite__UEAAXAEAVCRect___Z)(entry.site, nullptr);
    }
    for (const auto& bar : state.autoHideBars) {
        for (auto pos = bar->m_lstAutoHideButtons.GetHeadPosition(); pos != nullptr;) {
            const auto* button = static_cast<const CMFCAutoHideButton*>(bar->m_lstAutoHideButtons.GetNext(pos));
            const auto* pane = button->m_pAutoHideWindow;
            if (!pane || !::IsWindowVisible(pane->m_hWnd)) continue;
            auto* divider = static_cast<CPaneDivider*>(
                impl__GetDefaultPaneDivider_CDockablePane__QEBAPEAVCPaneDivider__XZ(pane));
            impl__AlignAutoHidePane_CDockingManager__QEAAXPEAVCPaneDivider__H_Z(&manager, divider, TRUE);
        }
    }
}
} // namespace

namespace {
// The data members of the public class. Its inline functions read them, so
// they follow the state of the manager. Members that are not named here stay zero.
struct PublicMembers {
    void* table;
    BOOL m_bEnableAdjustLayout;
    BOOL m_bLockUpdate;
    BOOL m_bSizeFrame;
    RECT m_rectInPlace;
    CObList m_lstControlBars;
    BYTE m_otherLists[5][sizeof(CObList)];
    CObList m_lstMiniFrames;
    CFrameWnd* m_pParentWnd;
    RECT m_rectDockBarBounds;
    RECT m_rectClientAreaBounds;
    RECT m_rectOuterEdgeBounds;
    DWORD m_dwEnabledDockBars;
    DWORD m_dwEnabledSlideBars;
    void* m_lastTargets[2];
    LONG m_lastTarget[2];
    BOOL m_bIsPrintPreviewMode;
    BYTE m_lstBarsHiddenInPreview[sizeof(CObList)];
    CPaneFrameWnd* m_pActiveSlidingWnd;
    BOOL m_layoutFlags[4];
    BYTE m_hiddenWindowLists[2][sizeof(CObList)];
    CList<HWND, HWND> m_lstHiddenMDITabbedBars;
    CObject* m_pSDManager;
    BYTE m_mapControlBarsInMenu[sizeof(CObList)];
    BOOL m_bControlBarsMenuIsShown;
    BOOL m_bControlBarsContextMenu;
    BOOL m_bControlBarsContextMenuToolbarsOnly;
    BOOL m_bHiddenForOLE;
    UINT m_uiCustomizeCmd;
};

// An object of a class of the program, or a member of a frame, has room for the
// public members. Other managers are allocated with the smaller native size.
PublicMembers* PublicMembersOf(CDockingManager* manager) {
    const auto* state = FindDockingState(manager);
    if (!state || !state->parentFrame) return nullptr;
    const auto offset = reinterpret_cast<const BYTE*>(manager) - reinterpret_cast<const BYTE*>(state->parentFrame);
    const bool inFrame = offset > 0 && offset < state->parentFrame->GetRuntimeClass()->m_nObjectSize;
    if (!inFrame && !openmfc::detail::sdk::HasClientVtable(manager)) return nullptr;
    auto* members = reinterpret_cast<PublicMembers*>(manager);
    if (!std::exchange(ExtrasOf(manager).published, true)) {
        std::memset(static_cast<void*>(&members->m_bEnableAdjustLayout), 0, sizeof(*members) - offsetof(PublicMembers, m_bEnableAdjustLayout));
        members->m_bEnableAdjustLayout = TRUE;
        ::new (&members->m_lstControlBars) CObList;
        ::new (&members->m_lstMiniFrames) CObList;
        ::new (&members->m_lstHiddenMDITabbedBars) CList<HWND, HWND>;
    }
    return members;
}

RECT OuterDockingBounds(const DockingManagerState& state);

void PublishState(CDockingManager* manager) {
    auto* members = PublicMembersOf(manager);
    if (!members) return;
    const auto& state = *FindDockingState(manager);
    members->m_bLockUpdate = state.lockUpdate;
    if (state.parentFrame->m_hWnd) members->m_pParentWnd = state.parentFrame;
    members->m_rectClientAreaBounds = state.clientAreaBounds;
    // There are no outer edges before a side is enabled for docking.
    const bool docking = state.enabledAlignment || state.enabledAutoHideAlignment || !state.panes.empty();
    members->m_rectOuterEdgeBounds = docking ? OuterDockingBounds(state) : RECT{};
    members->m_rectDockBarBounds = members->m_rectOuterEdgeBounds;
    members->m_rectInPlace = state.inPlaceBounds.value_or(RECT{});
    members->m_dwEnabledDockBars = state.enabledAlignment;
    members->m_dwEnabledSlideBars = state.enabledAutoHideAlignment;
    members->m_bIsPrintPreviewMode = state.printPreviewMode;
    members->m_bHiddenForOLE = state.showPanesMode;
    members->m_bControlBarsContextMenu = state.paneContextMenu;
    members->m_bControlBarsContextMenuToolbarsOnly = ExtrasOf(manager).menuShowsToolbarsOnly;
    members->m_uiCustomizeCmd = state.paneContextMenuID;
    members->m_lstMiniFrames.RemoveAll();
    for (void* frame : state.miniFrames) members->m_lstMiniFrames.AddTail(static_cast<CPaneFrameWnd*>(frame));
    members->m_lstControlBars.RemoveAll();
    for (const auto& entry : state.dockSites) members->m_lstControlBars.AddTail(entry.site);
    for (auto* pane : DockedPanesOf(state)) members->m_lstControlBars.AddTail(pane);
    members->m_lstHiddenMDITabbedBars.RemoveAll();
    for (std::size_t i = 0; i < state.hiddenMDITabbedBarCount; ++i)
        members->m_lstHiddenMDITabbedBars.AddTail(reinterpret_cast<HWND>(state.hiddenMDITabbedBars[i]));
}

// The smart docking manager is created by an inline function of the program.
void ReleasePublicMembers(CDockingManager* manager) {
    const auto extras = AllExtras().find(manager);
    if (extras == AllExtras().end() || !extras->second.published) return;
    auto* members = reinterpret_cast<PublicMembers*>(manager);
    delete std::exchange(members->m_pSDManager, nullptr);
    members->m_lstMiniFrames.~CObList();
    members->m_lstHiddenMDITabbedBars.RemoveAll();
    members->m_lstControlBars.~CObList();
}
}

// Symbol: ?AddMiniFrame@CDockingManager@@UEAAHPEAVCPaneFrameWnd@@@Z
extern "C" int MS_ABI impl__AddMiniFrame_CDockingManager__UEAAHPEAVCPaneFrameWnd___Z(CDockingManager* pThis, void* pFrame) {
    if (!pThis || !pFrame) return FALSE;
    auto& frames = EnsureDockingState(pThis).miniFrames;
    if (std::find(frames.begin(), frames.end(), pFrame) != frames.end()) return FALSE;
    frames.push_back(pFrame);
    PublishState(pThis);
    return TRUE;
}
// Symbol: ?AddPane@CDockingManager@@QEAAHPEAVCBasePane@@HHH@Z
extern "C" int MS_ABI impl__AddPane_CDockingManager__QEAAHPEAVCBasePane__HHH_Z(
    CDockingManager* pThis, CBasePane* pPane, int tail, int, int) {
    if (!pThis || !pPane) return FALSE;
    auto& state = EnsureDockingState(pThis);
    // Status and caption bars never dock, but their frame lays them out as well.
    if (!pPane->m_pDockSite) pPane->m_pDockSite = reinterpret_cast<CDockSite*>(state.parentFrame);
    auto& panes = state.panes;
    if (ContainsPtr(panes, pPane)) return FALSE;
    panes.insert(tail ? panes.end() : panes.begin(), pPane);
    PublishState(pThis);
    return TRUE;
}
// Symbol: ?AdjustDockingLayout@CDockingManager@@UEAAXPEAX@Z
extern "C" void MS_ABI impl__AdjustDockingLayout_CDockingManager__UEAAXPEAX_Z(CDockingManager* pThis, void*) {
    if (pThis) pThis->RecalcLayout();
}
// Symbol: ?AdjustPaneFrames@CDockingManager@@UEAAXXZ
extern "C" void MS_ABI impl__AdjustPaneFrames_CDockingManager__UEAAXXZ(CDockingManager* pThis) {
    const DockingManagerState* state = FindDockingState(pThis);
    if (!state) return;
    constexpr UINT flags = SWP_NOSIZE | SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_FRAMECHANGED;
    for (auto* pane : DockedPanesOf(*state)) ::SetWindowPos(pane->m_hWnd, nullptr, -1, -1, -1, -1, flags);
    for (auto* frame : MiniFramesOf(*state)) {
        ::SetWindowPos(frame->m_hWnd, nullptr, -1, -1, -1, -1, flags);
        frame->AdjustPaneFrames();
    }
}
// Symbol: ?AdjustRectToClientArea@CDockingManager@@UEAAHAEAVCRect@@K@Z
extern "C" int MS_ABI impl__AdjustRectToClientArea_CDockingManager__UEAAHAEAVCRect__K_Z(CDockingManager* pThis, CRect* pRect, unsigned long side) {
    // A docked pane takes at most half of the remaining space.
    const DockingManagerState* state = FindDockingState(pThis);
    if (!state || !pRect) return FALSE;
    const RECT& client = state->clientAreaBounds;
    const bool vertical = side == CBRS_ALIGN_LEFT || side == CBRS_ALIGN_RIGHT;
    const LONG limit = (vertical ? client.right - client.left : client.bottom - client.top) / 2;
    if ((vertical ? pRect->Width() : pRect->Height()) < limit) return FALSE;
    switch (side) {
    case CBRS_ALIGN_LEFT: pRect->right = pRect->left + limit; return TRUE;
    case CBRS_ALIGN_RIGHT: pRect->left = pRect->right - limit; return TRUE;
    case CBRS_ALIGN_TOP: pRect->bottom = pRect->top + limit; return TRUE;
    case CBRS_ALIGN_BOTTOM: pRect->top = pRect->bottom - limit; return TRUE;
    default: return FALSE;
    }
}
CAutoHideDockSite* openmfc::detail::mfccore::FindAutoHideDockSite(const CDockingManager& manager, DWORD alignment) {
    const auto* state = FindDockingState(&manager);
    if (!state) return nullptr;
    for (auto it = state->dockSites.rbegin(); it != state->dockSites.rend(); ++it) {
        if (it->autoHide && it->alignment == alignment && it->site->m_hWnd)
            return static_cast<CAutoHideDockSite*>(it->site);
    }
    return nullptr;
}

void openmfc::detail::mfccore::PruneAutoHideBars(CDockingManager& manager) {
    auto& bars = EnsureDockingState(&manager).autoHideBars;
    bars.erase(std::remove_if(bars.begin(), bars.end(), [](const auto& bar) {
        return !bar->m_hWnd;
    }), bars.end());
}

CMFCAutoHideBar* openmfc::detail::mfccore::AttachAutoHideBar(
    CDockingManager& manager, CAutoHideDockSite& site, CDockablePane& pane, CMFCAutoHideBar* bar, DWORD alignment) {
    auto& state = EnsureDockingState(&manager);
    auto* frame = state.parentFrame;
    if (!frame || !frame->m_hWnd) return nullptr;
    if (bar) {
        if (::GetParent(bar->m_hWnd) != site.m_hWnd || site.m_lstControlBars.Find(bar) == nullptr ||
            !bar->AddAutoHideWindow(&pane, alignment)) return nullptr;
        bar->UpdateVisibleState();
        return bar;
    }

    PruneAutoHideBars(manager);
    if (!impl__AfxIsExtendedFrameClass__YAHPEAVCWnd___Z(frame)) return nullptr;
    auto* type = static_cast<CRuntimeClass*>(impl__m_pAutoHideToolbarRTC_CDockingManager__2PEAUCRuntimeClass__EA);
    if (!type) type = CMFCAutoHideBar::GetThisClass();
    if (!type->IsDerivedFrom(RUNTIME_CLASS(CMFCAutoHideBar))) return nullptr;
    std::unique_ptr<CMFCAutoHideBar> toolbar(static_cast<CMFCAutoHideBar*>(type->CreateObject()));
    if (!toolbar || !openmfc::detail::Virtual<180>(impl__Create_CMFCAutoHideBar__UEAAHPEB_WKAEBUtagRECT__PEAVCWnd__IKPEAUCCreateContext___Z)(
            toolbar.get(), nullptr, WS_CHILD | WS_CLIPSIBLINGS, RECT{0, 0, 1, 1}, frame, 1, 0, nullptr))
        return nullptr;
    const HWND window = toolbar->m_hWnd;
    toolbar->m_dwStyle = alignment;
    toolbar->SetPaneAlignment(alignment);
    toolbar->m_pDockSite = reinterpret_cast<CDockSite*>(frame);
    toolbar->m_bFirstInGroup = toolbar->m_bLastInGroup = TRUE;
    toolbar->SetActiveInGroup(TRUE);
    if (!toolbar->AddAutoHideWindow(&pane, alignment)) return nullptr;
    const CSize size = toolbar->LayoutButtons();
    ::SetWindowPos(window, nullptr, 0, 0, size.cx, size.cy, SWP_NOZORDER | SWP_NOACTIVATE | SWP_SHOWWINDOW);
    toolbar->PrepareToDock(&site, static_cast<AFX_DOCK_METHOD>(4) /* DM_RECT */);
    if (::GetParent(window) != site.m_hWnd) return nullptr;
    toolbar->m_bManagerOwned = true;
    openmfc::detail::Virtual<159>(impl__DockPane_CAutoHideDockSite__UEAAXPEAVCPane__W4AFX_DOCK_METHOD__PEBUtagRECT___Z)(
        &site, toolbar.get(), 4 /* DM_RECT */, nullptr);
    if (!toolbar->m_pDockBarRow) return nullptr;
    bar = toolbar.get();
    state.autoHideBars.push_back(std::move(toolbar));
    return bar;
}

// Symbol: ?AlignAutoHidePane@CDockingManager@@QEAAXPEAVCPaneDivider@@H@Z
extern "C" void MS_ABI impl__AlignAutoHidePane_CDockingManager__QEAAXPEAVCPaneDivider__H_Z(
    CDockingManager* manager, CPaneDivider* divider, BOOL positionAtEdge) {
    const auto* state = FindDockingState(manager);
    if (!state || !state->parentFrame || !divider || !divider->m_hWnd) return;
    auto* pane = static_cast<const CDockablePane*>(divider->GetFirstPane());
    if (!pane || !pane->m_hWnd || !pane->IsAutoHideMode()) return;
    const DWORD alignment = openmfc::detail::Virtual<103>(impl__GetCurrentAlignment_CBasePane__UEBAKXZ)(divider);
    const auto* site = FindAutoHideDockSite(*manager, alignment);
    if (!site) return;

    const HWND parent = state->parentFrame->m_hWnd;
    RECT bounds = ExtrasOf(manager).insideAutoHideSites;
    if (::IsRectEmpty(&bounds)) ::GetClientRect(parent, &bounds);
    RECT edge{}, paneRect{}, dividerRect{};
    ::GetWindowRect(site->m_hWnd, &edge);
    ::GetWindowRect(pane->m_hWnd, &paneRect);
    ::MapWindowPoints(nullptr, parent, reinterpret_cast<POINT*>(&edge), 2);
    ::MapWindowPoints(nullptr, parent, reinterpret_cast<POINT*>(&paneRect), 2);
    const LONG width = paneRect.right - paneRect.left;
    const LONG height = paneRect.bottom - paneRect.top;
    const int thickness = divider->m_dividerData.nWidth;

    if (alignment & CBRS_ORIENT_HORZ) {
        paneRect.left = bounds.left;
        paneRect.right = bounds.right;
        if (positionAtEdge && alignment == CBRS_ALIGN_TOP) {
            paneRect.top = edge.bottom;
            paneRect.bottom = paneRect.top + height;
        } else if (positionAtEdge) {
            paneRect.bottom = edge.top;
            paneRect.top = paneRect.bottom - height;
        }
        const LONG y = alignment == CBRS_ALIGN_TOP ? paneRect.bottom : paneRect.top - thickness;
        dividerRect = {paneRect.left, y, paneRect.right, y + thickness};
    } else {
        paneRect.top = bounds.top;
        paneRect.bottom = bounds.bottom;
        if (positionAtEdge && alignment == CBRS_ALIGN_LEFT) {
            paneRect.left = edge.right;
            paneRect.right = paneRect.left + width;
        } else if (positionAtEdge) {
            paneRect.right = edge.left;
            paneRect.left = paneRect.right - width;
        }
        const LONG x = alignment == CBRS_ALIGN_LEFT ? paneRect.right : paneRect.left - thickness;
        dividerRect = {x, paneRect.top, x + thickness, paneRect.bottom};
    }
    constexpr UINT flags = SWP_NOACTIVATE | SWP_NOZORDER;
    ::SetWindowPos(pane->m_hWnd, nullptr, paneRect.left, paneRect.top,
        paneRect.right - paneRect.left, paneRect.bottom - paneRect.top, flags);
    ::SetWindowPos(divider->m_hWnd, nullptr, dividerRect.left, dividerRect.top,
        dividerRect.right - dividerRect.left, dividerRect.bottom - dividerRect.top, flags);
}

// Symbol: ?AutoHidePane@CDockingManager@@QEAAPEAVCMFCAutoHideBar@@PEAVCDockablePane@@PEAV2@@Z
extern "C" CMFCAutoHideBar* MS_ABI impl__AutoHidePane_CDockingManager__QEAAPEAVCMFCAutoHideBar__PEAVCDockablePane__PEAV2__Z(
    CDockingManager* manager, CDockablePane* pane, CMFCAutoHideBar* bar) {
    if (!manager || !pane) return nullptr;
    const DWORD alignment = openmfc::detail::Virtual<103>(impl__GetCurrentAlignment_CBasePane__UEBAKXZ)(pane);
    return pane->BeginAutoHide(*manager, alignment, bar, FALSE);
}
// Symbol: ?BringBarsToTop@CDockingManager@@QEAAXKH@Z
extern "C" void MS_ABI impl__BringBarsToTop_CDockingManager__QEAAXKH_Z(
    CDockingManager* pThis, unsigned long alignment, int excludeDocked) {
    const DockingManagerState* state = FindDockingState(pThis);
    if (!state) return;
    auto panes = DockedPanesOf(*state);
    for (auto pane = panes.rbegin(); pane != panes.rend(); ++pane) {
        const bool skipped = (*pane)->IsAutoHideMode() ? !HasVisibleStyle((*pane)->m_hWnd) : excludeDocked != FALSE;
        if (skipped) continue;
        if (alignment && !((*pane)->GetCurrentAlignment() & alignment)) continue;
        ::SetWindowPos((*pane)->m_hWnd, HWND_TOP, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE);
    }
}
namespace {
CString NameOnMenu(const CBasePane& pane) {
    CString name;
    if (pane.IsKindOf(RUNTIME_CLASS(CPane))) {
        static_cast<const CPane&>(pane).GetPaneName(name);
    } else {
        const int length = pane.GetWindowTextLengthW();
        pane.GetWindowTextW(name.GetBuffer(length + 1), length + 1);
        name.ReleaseBuffer();
    }
    return name;
}

bool BelongsOnMenu(const CBasePane* pane) {
    return pane && pane->m_hWnd && pane->IsKindOf(RUNTIME_CLASS(CPane)) && static_cast<const CPane*>(pane)->AllowShowOnPaneMenu();
}

// Site by site and row by row, along the row.
std::vector<CBasePane*> ToolbarsForMenu(const DockingManagerState& state) {
    std::vector<CBasePane*> bars;
    for (const auto& entry : state.dockSites) {
        std::vector<void*> rows;
        for (auto position = entry.site->m_lstDockBarRows.GetHeadPosition(); position != nullptr;)
            rows.push_back(entry.site->m_lstDockBarRows.GetNext(position));
        std::vector<CPane*> docked;
        for (auto* pane : state.panes)
            if (BelongsOnMenu(pane) && !AsDockablePane(pane) && ::GetParent(pane->m_hWnd) == entry.site->m_hWnd)
                docked.push_back(static_cast<CPane*>(pane));
        const auto place = [&](const CPane* bar) {
            const auto row = std::find(rows.begin(), rows.end(), static_cast<void*>(bar->m_pDockBarRow)) - rows.begin();
            RECT bounds{};
            ::GetWindowRect(bar->m_hWnd, &bounds);
            return std::pair(row, IsVerticalEdge(entry.alignment) ? bounds.top : bounds.left);
        };
        std::stable_sort(docked.begin(), docked.end(), [&](auto* left, auto* right) { return place(left) < place(right); });
        bars.insert(bars.end(), docked.begin(), docked.end());
    }
    for (auto* pane : state.panes)
        if (BelongsOnMenu(pane) && !AsDockablePane(pane) && pane->IsKindOf(RUNTIME_CLASS(CMFCToolBar)) &&
            !ContainsPtr(bars, pane)) bars.push_back(pane);
    return bars;
}

// The pages of a group stand for it.
void AddDockableForMenu(CDockablePane& pane, std::vector<CBasePane*>& panes) {
    if (!pane.IsKindOf(RUNTIME_CLASS(CBaseTabbedPane))) {
        if (BelongsOnMenu(&pane) && !ContainsPtr(panes, static_cast<CBasePane*>(&pane))) panes.push_back(&pane);
        return;
    }
    auto* tabs = static_cast<CBaseTabbedPane&>(pane).GetTabs();
    for (int index = 0; tabs && index < tabs->GetTabsCount(); ++index)
        if (auto* page = AsDockablePane(tabs->GetTabWnd(index))) AddDockableForMenu(*page, panes);
}

std::vector<CBasePane*> DockablePanesForMenu(const DockingManagerState& state) {
    std::vector<CBasePane*> panes;
    for (auto* pane : DockedPanesOf(state)) AddDockableForMenu(*pane, panes);
    for (auto* pane : state.panes)
        if (auto* floating = AsDockablePane(pane)) AddDockableForMenu(*floating, panes);
    return panes;
}
}

// Symbol: ?BuildPanesMenu@CDockingManager@@QEAAXAEAVCMenu@@H@Z
extern "C" void MS_ABI impl__BuildPanesMenu_CDockingManager__QEAAXAEAVCMenu__H_Z(
    CDockingManager* pThis, CMenu* pMenu, int bToolbarsOnly) {
    const auto* state = FindDockingState(pThis);
    if (!state || !pMenu) return;
    auto& items = ExtrasOf(pThis).menuPanes;
    items.clear();
    const HMENU menu = pMenu->GetSafeHmenu();
    bool empty = true;
    const auto append = [&](const std::vector<CBasePane*>& panes) {
        if (!panes.empty() && !empty) ::AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);
        for (const auto* pane : panes) {
            const UINT id = static_cast<UINT>(::GetDlgCtrlID(pane->m_hWnd));
            ::AppendMenuW(menu, MF_STRING, id, NameOnMenu(*pane).GetString());
            items[id] = pane->m_hWnd;
            empty = false;
        }
    };
    append(ToolbarsForMenu(*state));
    if (!bToolbarsOnly) append(DockablePanesForMenu(*state));
    if (!state->paneContextMenuID) return;
    if (!empty) ::AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);
    ::AppendMenuW(menu, MF_STRING, state->paneContextMenuID, state->paneContextMenuName.GetString());
}
// Symbol: ?CalcExpectedDockedRect@CDockingManager@@QEAAXPEAVCWnd@@VCPoint@@AEAVCRect@@AEAHPEAPEAVCDockablePane@@@Z
extern "C" void MS_ABI impl__CalcExpectedDockedRect_CDockingManager__QEAAXPEAVCWnd__VCPoint__AEAVCRect__AEAHPEAPEAVCDockablePane___Z(
    CDockingManager* manager, CWnd* dragged, CPoint point, CRect* expected, BOOL* drawTab, CDockablePane** target) {
    if (drawTab) *drawTab = FALSE;
    if (target) *target = nullptr;
    if (!expected) return;
    expected->SetRectEmpty();
    if (!manager || !dragged || ::GetKeyState(VK_CONTROL) < 0) return;
    CWnd* window = dragged;
    if (window->IsKindOf(RUNTIME_CLASS(CPaneFrameWnd)))
        window = static_cast<CPaneFrameWnd*>(window)->GetFirstVisiblePane();
    if (!window || !window->IsKindOf(RUNTIME_CLASS(CBasePane))) return;
    auto* source = static_cast<CBasePane*>(window);
    const auto drop = DockingTarget(manager, point, impl__m_nDockSensitivity_CDockingManager__2HA,
        source->m_dwEnabledAlignment, source, source);
    if (drop.change == NoDockingChange) return;

    RECT bounds{};
    if (drop.pane) {
        if (!::GetWindowRect(drop.pane->m_hWnd, &bounds)) return;
        if (target) *target = drop.pane;
        if (drop.change == DelayDockToTab) {
            *expected = bounds;
            if (drawTab) *drawTab = TRUE;
            return;
        }
    } else {
        const auto* state = FindDockingState(manager);
        if (!state || !state->parentFrame || !::GetClientRect(state->parentFrame->m_hWnd, &bounds)) return;
        ::MapWindowPoints(state->parentFrame->m_hWnd, nullptr, reinterpret_cast<POINT*>(&bounds), 2);
    }

    RECT moving{};
    if (!::GetWindowRect(source->m_hWnd, &moving)) return;
    const LONG width = (std::min)(moving.right - moving.left, bounds.right - bounds.left);
    const LONG height = (std::min)(moving.bottom - moving.top, bounds.bottom - bounds.top);
    switch (drop.alignment) {
    case CBRS_ALIGN_LEFT: bounds.right = bounds.left + width; break;
    case CBRS_ALIGN_RIGHT: bounds.left = bounds.right - width; break;
    case CBRS_ALIGN_TOP: bounds.bottom = bounds.top + height; break;
    case CBRS_ALIGN_BOTTOM: bounds.top = bounds.bottom - height; break;
    default: return;
    }
    *expected = bounds;
}
namespace {
long long PackedDockPoint(CPoint point) {
    long long packed;
    std::memcpy(&packed, &point, sizeof(packed));
    return packed;
}

const CPaneFrameWnd* ParentPaneFrame(const CBasePane* pane) {
    for (HWND window = pane ? ::GetParent(pane->m_hWnd) : nullptr;
         window; window = ::GetParent(window)) {
        auto* owner = static_cast<CWnd*>(CWnd::FromHandlePermanent(window));
        if (owner && owner->IsKindOf(RUNTIME_CLASS(CPaneFrameWnd)))
            return static_cast<CPaneFrameWnd*>(owner);
    }
    return nullptr;
}
}

bool openmfc::detail::mfccore::PaneFrameCaptionContains(const CPaneFrameWnd& frame, CPoint point) {
    RECT bounds{};
    POINT client{};
    return ::GetWindowRect(frame.m_hWnd, &bounds) && ::ClientToScreen(frame.m_hWnd, &client) &&
        ::PtInRect(&bounds, point) && point.y < client.y;
}

DockingDrop openmfc::detail::mfccore::DockingTarget(const CDockingManager* manager, CPoint point, int sensitivity,
    DWORD allowedAlignment, const CBasePane* ignore, const CBasePane* source) {
    if (!manager || (source && !source->CanBeDocked())) return {};
    const int tolerance = sensitivity >= 0 ? (std::min)(sensitivity, 32767) : 0;
    const auto* ignoredFrame = ParentPaneFrame(ignore ? ignore : source);
    auto* frame = static_cast<CPaneFrameWnd*>(
        openmfc::detail::Virtual<7>(impl__FrameFromPoint_CDockingManager__UEBAPEAVCPaneFrameWnd__VCPoint__PEAV2_H_Z)(manager, point, ignoredFrame, FALSE));
    if (frame && PaneFrameCaptionContains(*frame, point)) {
        auto* window = frame->GetFirstVisiblePane();
        if (window && window != ignore && window != source &&
            window->IsKindOf(RUNTIME_CLASS(CDockablePane)) &&
            (!source || static_cast<CBasePane*>(window)->CanAcceptPane(source)))
            return {static_cast<CDockablePane*>(window), 0, DelayDockToTab};
    }

    auto* target = openmfc::detail::Virtual<6>(impl__PaneFromPoint_CDockingManager__UEBAPEAVCBasePane__VCPoint__H_NPEAUCRuntimeClass__HPEBV2__Z)(
        manager, point, tolerance, true, RUNTIME_CLASS(CDockablePane), TRUE, ignore ? ignore : source);
    if (target && target != source && (!source || target->CanAcceptPane(source))) {
        auto* pane = static_cast<CDockablePane*>(target);
        if (!pane->IsAutoHideMode()) {
            const auto* paneFrame = ParentPaneFrame(pane);
            const bool acceptsSplit = !paneFrame || (source &&
                (source->m_dwStyle & CBRS_FLOAT_MULTI) && (pane->m_dwStyle & CBRS_FLOAT_MULTI));
            const DWORD alignment = (pane->GetPaneAlignment() | pane->m_dwStyle) & CBRS_ALIGN_ANY;
            if (acceptsSplit && (paneFrame || (allowedAlignment & alignment))) {
                const auto packed = PackedDockPoint(point);
                void* pointValue;
                std::memcpy(&pointValue, &packed, sizeof(pointValue));
                const int status = openmfc::detail::Virtual<212>(impl__GetDockingStatus_CDockablePane__UEAA_AW4AFX_CS_STATUS__VCPoint__H_Z)(
                    pane, pointValue, sensitivity);
                if (status == DelayDockToTab) return {pane, 0, DelayDockToTab};
                DWORD side = 0;
                impl__CheckAlignment_CGlobalUtils__QEBAHVCPoint__PEAVCBasePane__HPEBVCDockingManager__HAEAKKPEBUtagRECT___Z(
                    nullptr, packed, pane, tolerance, manager, FALSE, &side, allowedAlignment, nullptr);
                if (status == DelayDock || side) return {pane, side, DelayDock};
            }
        }
    }

    DWORD side = 0;
    BOOL outer = FALSE;
    if (impl__IsPointNearDockSite_CDockingManager__QEBAHVCPoint__AEAKAEAH_Z(manager, point, &side, &outer) &&
        (allowedAlignment & side)) return {nullptr, side, DelayDock, outer != FALSE};
    return {};
}

DockingDrop openmfc::detail::mfccore::PreDockTarget(const CDockingManager* manager, CPoint point,
    DWORD allowedAlignment, CDockablePane* target, int request) {
    if (!manager || (target && (!::IsWindow(target->m_hWnd) || target->IsAutoHideMode()))) return {};
    if (request == PreDockToTab)
        return target && target->CanBeAttached() ? DockingDrop{target, 0, DelayDockToTab} : DockingDrop{};
    if (request != PreDockRegular) return {};

    DWORD side = 0;
    const auto packed = PackedDockPoint(point);
    if (target) {
        if (impl__CheckAlignment_CGlobalUtils__QEBAHVCPoint__PEAVCBasePane__HPEBVCDockingManager__HAEAKKPEBUtagRECT___Z(
                nullptr, packed, target, impl__m_nDockSensitivity_CDockingManager__2HA, manager, FALSE,
                &side, allowedAlignment, nullptr)) return {target, side, DelayDock};
    } else {
        BOOL outer = FALSE;
        if (impl__IsPointNearDockSite_CDockingManager__QEBAHVCPoint__AEAKAEAH_Z(manager, point, &side, &outer) &&
            (allowedAlignment & side)) return {nullptr, side, DelayDock, outer != FALSE};
    }
    return {};
}

// Symbol: ?DeterminePaneAndStatus@CDockingManager@@UEAA?AW4AFX_CS_STATUS@@VCPoint@@HKPEAPEAVCBasePane@@PEBV4@2@Z
extern "C" int MS_ABI impl__DeterminePaneAndStatus_CDockingManager__UEAA_AW4AFX_CS_STATUS__VCPoint__HKPEAPEAVCBasePane__PEBV4_2_Z(
    CDockingManager* manager, CPoint point, int sensitivity, DWORD allowedAlignment, CBasePane** target,
    const CBasePane* ignore, const CBasePane* source) {
    if (!target) return NoDockingChange;
    const auto result = DockingTarget(manager, point, sensitivity, allowedAlignment, ignore, source);
    *target = result.pane;
    return result.change;
}
// Symbol: ?EnableAutoHidePanes@CDockingManager@@QEAAHK@Z
extern "C" BOOL MS_ABI impl__EnableAutoHidePanes_CDockingManager__QEAAHK_Z(CDockingManager* manager, DWORD sides) {
    if (!manager) return FALSE;
    auto& state = EnsureDockingState(manager);
    for (DWORD side : dockingEdges) {
        if (!(sides & side) || (state.enabledAutoHideAlignment & side)) continue;
        if (!(state.enabledAlignment & side) && !manager->EnableDocking(side)) return FALSE;
        const DockSiteInfo info{side, RUNTIME_CLASS(CAutoHideDockSite)};
        if (!CreateDockSiteForManager(manager, info, state.dockSites.size())) return FALSE;
        state.enabledAutoHideAlignment |= side;
    }
    manager->RecalcLayout();
    return TRUE;
}
// Symbol: ?EnablePaneContextMenu@CDockingManager@@QEAAXHIAEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@H@Z
extern "C" void MS_ABI impl__EnablePaneContextMenu_CDockingManager__QEAAXHIAEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__H_Z(
    CDockingManager* pThis, int bEnable, unsigned int uiCustomizeCmd, const CString* strCustomizeText, int bToolbarsOnly) {
    if (!pThis) return;
    DockingManagerState& state = EnsureDockingState(pThis);
    state.paneContextMenu = bEnable != FALSE;
    ExtrasOf(pThis).menuShowsToolbarsOnly = bToolbarsOnly != FALSE;
    state.paneContextMenuID = uiCustomizeCmd;
    state.paneContextMenuName = strCustomizeText ? *strCustomizeText : CString();
    PublishState(pThis);
}
namespace {
CBasePane* FindTabbedPaneById(CBasePane* pane, UINT id) {
    if (!pane || !pane->IsKindOf(RUNTIME_CLASS(CBaseTabbedPane))) return nullptr;
    auto* tabs = static_cast<CBaseTabbedPane*>(pane)->GetTabs();
    if (!tabs) return nullptr;
    for (int index = 0; index < tabs->GetTabsCount(); ++index) {
        auto* window = tabs->GetTabWnd(index);
        if (!window || !window->IsKindOf(RUNTIME_CLASS(CBasePane))) continue;
        auto* page = static_cast<CBasePane*>(window);
        if (PaneCommandID(page) == id) return page;
        if (auto* nested = FindTabbedPaneById(page, id)) return nested;
    }
    return nullptr;
}
}

// Symbol: ?FindPaneByID@CDockingManager@@UEAAPEAVCBasePane@@IH@Z
extern "C" CBasePane* MS_ABI impl__FindPaneByID_CDockingManager__UEAAPEAVCBasePane__IH_Z(
    CDockingManager* pThis, unsigned int nID, int bSearchMiniFrames) {
    const DockingManagerState* state = FindDockingState(pThis);
    if (!state) return nullptr;

    for (CBasePane* pane : state->panes) {
        if (!bSearchMiniFrames && state->floatingPanes.count(pane)) continue;
        if (PaneCommandID(pane) == nID) return pane;
    }

    for (auto* pane : state->panes) {
        if (!bSearchMiniFrames && state->floatingPanes.count(pane)) continue;
        if (auto* nested = FindTabbedPaneById(pane, nID)) return nested;
    }
    return nullptr;
}
// Symbol: ?FixupVirtualRects@CDockingManager@@UEAAXXZ
extern "C" void MS_ABI impl__FixupVirtualRects_CDockingManager__UEAAXXZ(CDockingManager* pThis) {
    const auto* state = FindDockingState(pThis);
    if (!state) return;
    const auto sites = state->dockSites;
    for (const auto& entry : sites)
        if (!entry.autoHide) entry.site->FixupVirtualRects();
    pThis->AdjustDockingLayout(nullptr);
}
// Symbol: ?FloatPane@CDockingManager@@QEAAXPEAVCBasePane@@VCPoint@@K@Z
extern "C" void MS_ABI impl__FloatPane_CDockingManager__QEAAXPEAVCBasePane__VCPoint__K_Z(
    CDockingManager* pThis, CBasePane* pPane, CPoint ptOffset, unsigned long dwAlignment) {
    if (pThis) pThis->FloatPane(pPane, ptOffset, dwAlignment);
}
// Symbol: ?FrameFromPoint@CDockingManager@@UEBAPEAVCPaneFrameWnd@@VCPoint@@PEAV2@H@Z
extern "C" void* MS_ABI impl__FrameFromPoint_CDockingManager__UEBAPEAVCPaneFrameWnd__VCPoint__PEAV2_H_Z(
    const CDockingManager* manager, CPoint point, const CPaneFrameWnd* ignore, int multiOnly) {
    const auto* state = FindDockingState(manager);
    if (!state) return nullptr;
    const auto* multiType = multiOnly ? impl__GetThisClass_CMultiPaneFrameWnd__SAPEAUCRuntimeClass__XZ() : nullptr;
    CPaneFrameWnd* bestFrame = nullptr;
    int bestRank = INT_MAX;
    for (void* value : state->miniFrames) {
        auto* frame = static_cast<CPaneFrameWnd*>(value);
        if (!frame || frame == ignore || !::IsWindowVisible(frame->m_hWnd)) continue;
        if (multiOnly && (!multiType || !frame->IsKindOf(multiType))) continue;
        RECT rect{};
        if (!::GetWindowRect(frame->m_hWnd, &rect) || !::PtInRect(&rect, point)) continue;
        const int rank = MiniFrameZRank(frame->m_hWnd);
        if (!bestFrame || rank < bestRank) {
            bestRank = rank;
            bestFrame = frame;
        }
    }
    return bestFrame;
}
// Symbol: ?GetPaneList@CDockingManager@@QEAAXAEAVCObList@@HPEAUCRuntimeClass@@H@Z
extern "C" void MS_ABI impl__GetPaneList_CDockingManager__QEAAXAEAVCObList__HPEAUCRuntimeClass__H_Z(
    CDockingManager* pThis, CObList* pList, int bIncludeHidden, CRuntimeClass* pRTCFilter, int bIncludeTabs) {
    const DockingManagerState* state = FindDockingState(pThis);
    if (!pList || !state) return;
    // The order is that of the docked windows from the outside, then the floating panes.
    std::vector<CWnd*> windows;
    for (const auto& entry : state->dockSites) {
        for (auto* pane : state->panes)
            if (pane && pane->m_hWnd && ::GetParent(pane->m_hWnd) == entry.site->m_hWnd) windows.push_back(pane);
    }
    for (const auto& entry : state->dockSites) windows.push_back(entry.site);
    std::vector<CWnd*> hidden, floating;
    for (auto* pane : state->panes) {
        if (!pane || ContainsPtr(windows, static_cast<CWnd*>(pane))) continue;
        const auto* dockable = AsDockablePane(pane);
        if (state->floatingPanes.count(pane)) floating.push_back(pane);
        else if (dockable && dockable->IsAutoHideMode()) hidden.push_back(pane);
        else windows.push_back(pane);
    }
    if (bIncludeHidden) windows.insert(windows.end(), hidden.begin(), hidden.end());
    windows.insert(windows.end(), floating.begin(), floating.end());
    for (auto* window : windows) {
        if (!pRTCFilter || window->IsKindOf(pRTCFilter)) pList->AddTail(window);
        if (!bIncludeTabs || !window->IsKindOf(RUNTIME_CLASS(CBaseTabbedPane))) continue;
        auto* tabs = static_cast<CBaseTabbedPane*>(window)->GetTabs();
        for (int index = 0; tabs && index < tabs->GetTabsCount(); ++index) {
            auto* page = tabs->GetTabWnd(index);
            if (page && (!pRTCFilter || page->IsKindOf(pRTCFilter))) pList->AddTail(page);
        }
    }
}
// Symbol: ?HideAutoHidePanes@CDockingManager@@QEAAXPEAVCDockablePane@@H@Z
extern "C" void MS_ABI impl__HideAutoHidePanes_CDockingManager__QEAAXPEAVCDockablePane__H_Z(
    CDockingManager* manager, CDockablePane* exclude, BOOL immediately) {
    const auto* state = FindDockingState(manager);
    if (!state) return;
    std::vector<HWND> windows;
    for (const auto& bar : state->autoHideBars) {
        for (auto pos = bar->m_lstAutoHideButtons.GetHeadPosition(); pos != nullptr;) {
            const auto* button = static_cast<const CMFCAutoHideButton*>(bar->m_lstAutoHideButtons.GetNext(pos));
            const auto* pane = button->m_pAutoHideWindow;
            if (pane && pane != exclude && ::IsWindowVisible(pane->m_hWnd)) windows.push_back(pane->m_hWnd);
        }
    }
    for (HWND window : windows) {
        auto* pane = static_cast<CWnd*>(CWnd::FromHandlePermanent(window));
        if (pane && pane->IsKindOf(RUNTIME_CLASS(CDockablePane)))
            openmfc::detail::Virtual<211>(impl__Slide_CDockablePane__UEAAXHH_Z)(static_cast<CDockablePane*>(pane), FALSE, !immediately);
    }
}
// Symbol: ?InsertPane@CDockingManager@@QEAAHPEAVCBasePane@@0H@Z
extern "C" int MS_ABI impl__InsertPane_CDockingManager__QEAAHPEAVCBasePane__0H_Z(
    CDockingManager* manager, CBasePane* pane, CBasePane* target, int after) {
    if (!manager || !pane || !target) return FALSE;
    auto& panes = EnsureDockingState(manager).panes;
    if (ContainsPtr(panes, pane)) return FALSE;
    const auto position = std::find(panes.begin(), panes.end(), target);
    if (position == panes.end()) return FALSE;
    panes.insert(after ? std::next(position) : position, pane);
    PublishState(manager);
    return TRUE;
}
// Symbol: ?LoadState@CDockingManager@@UEAAHPEB_WI@Z
extern "C" int MS_ABI impl__LoadState_CDockingManager__UEAAHPEB_WI_Z(
    CDockingManager* manager, const wchar_t* profile, UINT frameId) {
    if (!manager) return FALSE;
    const CString section = DockingProfilePath(profile, frameId);
    DWORD size = 0;
    if (::RegGetValueW(HKEY_CURRENT_USER, section, dockingProfileValue, RRF_RT_REG_BINARY,
            nullptr, nullptr, &size) != ERROR_SUCCESS || !size || size > maxDockingProfileBytes) return FALSE;
    std::vector<BYTE> bytes(size);
    if (::RegGetValueW(HKEY_CURRENT_USER, section, dockingProfileValue, RRF_RT_REG_BINARY,
            nullptr, bytes.data(), &size) != ERROR_SUCCESS || !size) return FALSE;

    auto& state = EnsureDockingState(manager);
    for (auto* pane : DockedPanesOf(state)) pane->LoadState(profile, -1, UINT(-1));
    for (auto* frame : MiniFramesOf(state)) frame->LoadState(profile, UINT(-1));
    auto previous = state.pendingLayout;
    try {
        CMemFile file(bytes.data(), size);
        CArchive archive(&file, CArchive::load | CArchive::bNoFlushOnDelete);
        openmfc::detail::Virtual<2>(impl__Serialize_CDockingManager__UEAAXAEAVCArchive___Z)(manager, archive);
        DWORD tag = 0;
        if (archive.Read(&tag, sizeof(tag)) == sizeof(tag) && tag == visibilityRecord) {
            auto& visibility = state.pendingLayout->visibility;
            for (int count = ReadLayoutCount(archive); count > 0; --count) {
                UINT id = 0;
                BOOL visible = FALSE;
                archive >> id >> visible;
                visibility[id] = visible;
            }
        }
        archive.Close();
        return TRUE;
    } catch (CException* error) {
        state.pendingLayout = std::move(previous);
        error->Delete();
        return FALSE;
    }
}
// Symbol: ?LockUpdate@CDockingManager@@QEAAXH@Z
extern "C" void MS_ABI impl__LockUpdate_CDockingManager__QEAAXH_Z(CDockingManager* pThis, int bLock) {
    if (!pThis) return;
    EnsureDockingState(pThis).lockUpdate = bLock != FALSE;
    PublishState(pThis);
}
// Symbol: ?OnActivateFrame@CDockingManager@@UEAAXH@Z
extern "C" void MS_ABI impl__OnActivateFrame_CDockingManager__UEAAXH_Z(CDockingManager* pThis, int bActivate) {
    if (!pThis || !bActivate) return;
    pThis->RecalcLayout();
    impl__RedrawAllMiniFrames_CDockingManager__QEAAXXZ(pThis);
}
// Symbol: ?OnClosePopupMenu@CDockingManager@@QEAAXXZ
extern "C" void MS_ABI impl__OnClosePopupMenu_CDockingManager__QEAAXXZ(CDockingManager* manager) {
    if (manager) ExtrasOf(manager).menuShown = false;
}
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CPreviewView__SAPEAUCRuntimeClass__XZ();
extern "C" void MS_ABI impl__SetDockingTimer_CPaneFrameWnd__QEAAXI_Z(void*, unsigned int);
extern "C" void MS_ABI impl__KillDockingTimer_CPaneFrameWnd__QEAAXXZ(void*);
// Symbol: ?OnMoveMiniFrame@CDockingManager@@UEAAHPEAVCWnd@@@Z
extern "C" int MS_ABI impl__OnMoveMiniFrame_CDockingManager__UEAAHPEAVCWnd___Z(CDockingManager* pThis, CWnd* pFrame) {
    // The drag itself shows the preview. Here a frame that rests over a place docks at once,
    // unless the pane uses the standard mode, where it docks when the button is released.
    const auto* state = FindDockingState(pThis);
    auto* frame = pFrame && pFrame->IsKindOf(RUNTIME_CLASS(CPaneFrameWnd)) ? static_cast<CPaneFrameWnd*>(pFrame) : nullptr;
    POINT cursor{};
    if (!state || !frame || !::GetCursorPos(&cursor)) return FALSE;
    if (auto* other = pThis->FrameFromPoint(CPoint(cursor), frame, TRUE)) {
        if (frame->IsKindOf(CMultiPaneFrameWnd::GetThisClass()) && !(frame->GetDockingMode() & 2 /* DT_STANDARD */))
            static_cast<CMultiPaneFrameWnd*>(other)->DockFrame(frame, static_cast<AFX_DOCK_METHOD>(1) /* DM_MOUSE */);
        return TRUE;
    }
    auto* pane = AsDockablePane(frame->GetFirstVisiblePane());
    if (!pane) return TRUE;

    CBasePane* target = nullptr;
    const int status = pThis->DeterminePaneAndStatus(CPoint(cursor), impl__m_nDockSensitivity_CDockingManager__2HA,
        pane->GetEnabledAlignment(), &target, pane, pane);
    auto& extras = ExtrasOf(pThis);
    constexpr auto byMouse = static_cast<AFX_DOCK_METHOD>(1);   // DM_MOUSE
    if (status == NoDockingChange) {
        extras.status = status;
        extras.target = nullptr;
        impl__KillDockingTimer_CPaneFrameWnd__QEAAXXZ(frame);
        return frame->SetPreDockState(static_cast<AFX_PREDOCK_STATE>(NoPreDock), nullptr, byMouse);
    }
    if (pane->GetDockingMode() & 2 /* DT_STANDARD */) return TRUE;
    const ULONGLONG now = ::GetTickCount64();
    if (extras.status != status || extras.target != target || !openmfc::detail::MembersOf(*frame).m_nDockTimerID) {
        extras.status = status;
        extras.target = target;
        extras.since = now;
        impl__SetDockingTimer_CPaneFrameWnd__QEAAXI_Z(frame, impl__m_nTimeOutBeforeDockingBarDock_CDockingManager__2IA);
        return TRUE;
    }
    // The timer can come a little early on this clock.
    if (now - extras.since + 20 < impl__m_nTimeOutBeforeDockingBarDock_CDockingManager__2IA) return TRUE;
    extras.status = NoDockingChange;
    impl__KillDockingTimer_CPaneFrameWnd__QEAAXXZ(frame);
    return frame->SetPreDockState(static_cast<AFX_PREDOCK_STATE>(status == DelayDockToTab ? PreDockToTab : PreDockRegular),
                                  target, byMouse);
}
// Symbol: ?OnPaneContextMenu@CDockingManager@@QEAAXVCPoint@@@Z
extern "C" void MS_ABI impl__OnPaneContextMenu_CDockingManager__QEAAXVCPoint___Z(CDockingManager* pThis, CPoint pt) {
    const auto* state = FindDockingState(pThis);
    if (!state || !state->paneContextMenu || !state->parentFrame) return;
    CMenu menu;
    if (!menu.CreatePopupMenu()) return;
    auto& extras = ExtrasOf(pThis);
    impl__BuildPanesMenu_CDockingManager__QEAAXAEAVCMenu__H_Z(pThis, &menu, extras.menuShowsToolbarsOnly);
    if (::GetMenuItemCount(menu.GetSafeHmenu()) <= 0) return;
    auto* popup = new CMFCPopupMenu;
    popup->m_bAutoDestroy = FALSE;
    extras.menuShown = true;   // the new menu asks for the state of its items
    extras.menu = nullptr;
    if (popup->Create(state->parentFrame, pt.x, pt.y, menu.Detach())) extras.menu = popup->m_hWnd;
    else extras.menuShown = false;
}
// Symbol: ?PaneFromPoint@CDockingManager@@UEBAPEAVCBasePane@@VCPoint@@H_NPEAUCRuntimeClass@@HPEBV2@@Z
extern "C" CBasePane* MS_ABI impl__PaneFromPoint_CDockingManager__UEBAPEAVCBasePane__VCPoint__H_NPEAUCRuntimeClass__HPEBV2__Z(
    const CDockingManager* manager, CPoint point, int sensitivity, bool exact,
    CRuntimeClass* filter, BOOL checkVisibility, const CBasePane* ignore) {
    const auto* state = FindDockingState(manager);
    if (!state) return nullptr;
    const auto* ignoredFrame = ParentPaneFrame(ignore);
    const auto matches = [point, filter, checkVisibility, ignore, &state](CWnd* candidate, int margin) {
        if (!candidate || candidate == ignore || !candidate->m_hWnd ||
            !candidate->IsKindOf(RUNTIME_CLASS(CBasePane)) || (filter && !candidate->IsKindOf(filter)))
            return false;
        if (ignore && ::IsChild(ignore->m_hWnd, candidate->m_hWnd)) return false;
        if (checkVisibility && (!::IsWindowVisible(candidate->m_hWnd) ||
            state->hiddenPanes.count(static_cast<CBasePane*>(candidate)))) return false;
        RECT bounds{};
        if (!::GetWindowRect(candidate->m_hWnd, &bounds)) return false;
        if (margin) ::InflateRect(&bounds, margin, margin);
        return ::PtInRect(&bounds, point) != FALSE;
    };
    auto* frame = static_cast<CPaneFrameWnd*>(
        openmfc::detail::Virtual<7>(impl__FrameFromPoint_CDockingManager__UEBAPEAVCPaneFrameWnd__VCPoint__PEAV2_H_Z)(manager, point, ignoredFrame, FALSE));
    if (frame && frame->IsKindOf(CMultiPaneFrameWnd::GetThisClass())) {
        const auto* multi = static_cast<const CMultiPaneFrameWnd*>(frame);
        for (auto* pane : openmfc::detail::ContainerPanes(multi->GetContainerManager())) {
            if (matches(pane, 0)) return pane;
        }
    } else if (frame) {
        auto* pane = frame->GetPane();
        if (matches(pane, 0)) return static_cast<CBasePane*>(pane);
    }
    const int margin = exact || sensitivity < 0 ? 0 : (std::min)(sensitivity, 32767);
    for (auto* pane : state->panes) {
        if (!state->floatingPanes.count(pane) && matches(pane, margin)) return pane;
    }
    for (const auto& entry : state->dockSites) {
        if (!entry.autoHide && matches(entry.site, margin)) return entry.site;
    }
    return nullptr;
}

// Symbol: ?PaneFromPoint@CDockingManager@@UEBAPEAVCBasePane@@VCPoint@@HAEAKPEAUCRuntimeClass@@PEBV2@@Z
extern "C" CBasePane* MS_ABI impl__PaneFromPoint_CDockingManager__UEBAPEAVCBasePane__VCPoint__HAEAKPEAUCRuntimeClass__PEBV2__Z(
    const CDockingManager* manager, CPoint point, int sensitivity, DWORD* alignment,
    CRuntimeClass* filter, const CBasePane* ignore) {
    if (!alignment) return nullptr;
    *alignment = 0;
    auto* pane = impl__PaneFromPoint_CDockingManager__UEBAPEAVCBasePane__VCPoint__H_NPEAUCRuntimeClass__HPEBV2__Z(
        manager, point, sensitivity, true, filter, FALSE, ignore);
    if (!pane || !impl__CheckAlignment_CGlobalUtils__QEBAHVCPoint__PEAVCBasePane__HPEBVCDockingManager__HAEAKKPEBUtagRECT___Z(
        nullptr, PackedDockPoint(point), pane, (std::clamp)(sensitivity, 0, 32767), manager,
        FALSE, alignment, CBRS_ALIGN_ANY, nullptr)) return nullptr;
    return pane;
}
// Symbol: ?ProcessPaneContextMenuCommand@CDockingManager@@QEAAHIHPEAXPEAUAFX_CMDHANDLERINFO@@@Z
extern "C" int MS_ABI impl__ProcessPaneContextMenuCommand_CDockingManager__QEAAHIHPEAXPEAUAFX_CMDHANDLERINFO___Z(
    CDockingManager* pThis, unsigned int nID, int code, void* extra, void*) {
    const auto* state = FindDockingState(pThis);
    if (!state || !state->paneContextMenu) return FALSE;
    auto& extras = ExtrasOf(pThis);
    const auto item = extras.menuPanes.find(nID);
    auto* pane = item != extras.menuPanes.end() ? static_cast<CBasePane*>(CWnd::FromHandlePermanent(item->second)) : nullptr;
    if (!pane) return FALSE;
    if (code == CN_UPDATE_COMMAND_UI) {
        if (!extras.menuShown || (extras.menu && !::IsWindow(extras.menu)) || !extra) return FALSE;
        static_cast<CCmdUI*>(extra)->SetCheck(pane->IsVisible());
        return TRUE;
    }
    if (code != CN_COMMAND) return FALSE;
    if (extra) return TRUE;   // a command object only asks for a handler
    pane->ShowPane(!pane->IsVisible(), FALSE, TRUE);
    extras.menuPanes.clear();
    pThis->RecalcLayout(TRUE);
    return TRUE;
}
// Symbol: ?RecalcLayout@CDockingManager@@UEAAXH@Z
extern "C" void MS_ABI impl__RecalcLayout_CDockingManager__UEAAXH_Z(CDockingManager* pThis, int) {
    if (!pThis) return;
    // An override of the pane or the frame may ask for the layout again.
    static thread_local bool active = false;
    if (active) return;
    ScopedValue running(active, true);
    if (const auto* state = FindDockingState(pThis)) {
        for (auto* pane : DockedPanesOf(*state)) pane->AdjustLayout();
        for (auto* frame : MiniFramesOf(*state)) frame->AdjustLayout();
    }
    pThis->AdjustDockingLayout(nullptr);
}
// Symbol: ?RedrawAllMiniFrames@CDockingManager@@QEAAXXZ
extern "C" void MS_ABI impl__RedrawAllMiniFrames_CDockingManager__QEAAXXZ(CDockingManager* pThis) {
    const DockingManagerState* state = FindDockingState(pThis);
    if (!state) return;
    for (const auto* frame : MiniFramesOf(*state))
        ::RedrawWindow(frame->m_hWnd, nullptr, nullptr, RDW_FRAME | RDW_INVALIDATE | RDW_UPDATENOW | RDW_ALLCHILDREN);
}
// Symbol: ?ReleaseEmptyPaneContainers@CDockingManager@@QEAAXXZ
extern "C" void MS_ABI impl__ReleaseEmptyPaneContainers_CDockingManager__QEAAXXZ(CDockingManager* pThis) {
    if (!pThis) return;
    DockingManagerState& state = EnsureDockingState(pThis);
    std::vector<CBasePane*> oldPanes = state.panes;
    state.panes.erase(std::remove_if(state.panes.begin(), state.panes.end(),
                                    [](CBasePane* pane) { return pane == nullptr || !pane->GetSafeHwnd(); }),
                     state.panes.end());

    const auto isAlive = [&state](CBasePane* pane) {
        return std::find(state.panes.begin(), state.panes.end(), pane) != state.panes.end();
    };
    for (CBasePane* pane : oldPanes) {
        if (!pane || isAlive(pane)) continue;
        state.hiddenPanes.erase(pane);
        state.floatingPanes.erase(pane);
        g_paneCoreState_Mfccore.erase(pane);
    }

    state.miniFrames.erase(std::remove_if(state.miniFrames.begin(), state.miniFrames.end(),
                                          [](void* frame) {
                                              if (!frame) return true;
                                              CWnd* wnd = static_cast<CWnd*>(frame);
                                              return wnd->GetSafeHwnd() == nullptr;
                                          }),
                           state.miniFrames.end());
}
// Symbol: ?RemoveHiddenMDITabbedBar@CDockingManager@@QEAAXPEAVCDockablePane@@@Z
extern "C" void MS_ABI impl__RemoveHiddenMDITabbedBar_CDockingManager__QEAAXPEAVCDockablePane___Z(CDockingManager* pThis, CDockablePane* pPane) {
    if (!pThis || !pPane) return;
    auto& state = EnsureDockingState(pThis);
    auto* end = state.hiddenMDITabbedBars + state.hiddenMDITabbedBarCount;
    auto* entry = std::find(state.hiddenMDITabbedBars, end, reinterpret_cast<CBasePane*>(pPane->m_hWnd));
    if (entry != end) {
        std::move(entry + 1, end, entry);
        --state.hiddenMDITabbedBarCount;
    }
    PublishState(pThis);
}
// Symbol: ?RemoveMiniFrame@CDockingManager@@UEAAHPEAVCPaneFrameWnd@@@Z
extern "C" int MS_ABI impl__RemoveMiniFrame_CDockingManager__UEAAHPEAVCPaneFrameWnd___Z(CDockingManager* pThis, void* pFrame) {
    if (!pThis || !pFrame) return FALSE;
    auto& frames = EnsureDockingState(pThis).miniFrames;
    auto oldSize = frames.size();
    frames.erase(std::remove(frames.begin(), frames.end(), pFrame), frames.end());
    PublishState(pThis);
    return frames.size() != oldSize;
}
// Symbol: ?RemovePaneFromDockManager@CDockingManager@@QEAAXPEAVCBasePane@@HHH0@Z
extern "C" void MS_ABI impl__RemovePaneFromDockManager_CDockingManager__QEAAXPEAVCBasePane__HHH0_Z(
    CDockingManager* pThis, CBasePane* pPane, int destroy, int adjustLayout, int, CBasePane* replacement) {
    if (!pThis || !pPane) return;
    // A toolbar belongs to its dock site.
    if (!destroy && pPane->GetParentDockSite() && !AsDockablePane(pPane)) return;
    const auto* state = FindDockingState(pThis);
    const auto slot = state ? std::find(state->panes.begin(), state->panes.end(), pPane) : decltype(state->panes.begin()){};
    const bool known = state && slot != state->panes.end();
    const auto position = known ? slot - state->panes.begin() : 0;
    RemoveDockingPane(pThis, pPane);
    if (known && replacement) {
        auto& panes = EnsureDockingState(pThis).panes;
        if (!ContainsPtr(panes, replacement)) panes.insert(panes.begin() + position, replacement);
    }
    PublishState(pThis);
    if (destroy) pPane->DestroyWindow();
    if (adjustLayout) pThis->AdjustDockingLayout(nullptr);
}
// Symbol: ?ReplacePane@CDockingManager@@QEAAHPEAVCDockablePane@@0@Z
extern "C" int MS_ABI impl__ReplacePane_CDockingManager__QEAAHPEAVCDockablePane__0_Z(
    CDockingManager* pThis, CDockablePane* pOldPane, CDockablePane* pNewPane) {
    if (!pThis || !pOldPane || !pNewPane) return FALSE;
    DockingManagerState& state = EnsureDockingState(pThis);
    auto it = std::find(state.panes.begin(), state.panes.end(), static_cast<CBasePane*>(pOldPane));
    if (it == state.panes.end()) return FALSE;
    *it = pNewPane;
    state.hiddenPanes.erase(pOldPane);
    state.floatingPanes.erase(pOldPane);
    PublishState(pThis);
    return TRUE;
}
// Symbol: ?ResortMiniFramesForZOrder@CDockingManager@@QEAAXXZ
extern "C" void MS_ABI impl__ResortMiniFramesForZOrder_CDockingManager__QEAAXXZ(CDockingManager* pThis) {
    if (!pThis) return;
    auto& frames = EnsureDockingState(pThis).miniFrames;
    std::stable_sort(frames.begin(), frames.end(), [](void* left, void* right) {
        return MiniFrameZRank(static_cast<CWnd*>(left)->m_hWnd) < MiniFrameZRank(static_cast<CWnd*>(right)->m_hWnd);
    });
    PublishState(pThis);
}
// Symbol: ?SaveState@CDockingManager@@UEAAHPEB_WI@Z
extern "C" int MS_ABI impl__SaveState_CDockingManager__UEAAHPEB_WI_Z(
    CDockingManager* manager, const wchar_t* profile, UINT frameId) {
    if (!manager) return FALSE;
    ScopedValue saving(impl__m_bSavingState_CDockingManager__2HA, TRUE);
    if (const auto* docking = FindDockingState(manager)) {
        for (auto* pane : DockedPanesOf(*docking)) pane->SaveState(profile, -1, UINT(-1));
        for (auto* frame : MiniFramesOf(*docking)) frame->SaveState(profile, UINT(-1));
    }
    try {
        CMemFile file;
        CArchive archive(&file, CArchive::store | CArchive::bNoFlushOnDelete);
        openmfc::detail::Virtual<2>(impl__Serialize_CDockingManager__UEAAXAEAVCArchive___Z)(manager, archive);
        const auto& state = EnsureDockingState(manager);
        std::unordered_map<UINT, BOOL> visibility;
        for (auto* pane : state.panes) {
            if (!pane || !pane->m_hWnd) continue;
            const UINT id = PaneCommandID(pane);
            if (id && id != UINT(-1)) visibility[id] = !state.hiddenPanes.count(pane) &&
                (::GetWindowLongPtrW(pane->m_hWnd, GWL_STYLE) & WS_VISIBLE) != 0;
        }
        // Native readers stop at the end of the layout. Plain panes use this
        // optional trailer to restore their visibility across processes.
        archive << visibilityRecord << static_cast<int>(visibility.size());
        for (const auto& [id, visible] : visibility) archive << id << visible;
        archive.Close();
        const auto size = file.GetLength();
        if (!size || size > maxDockingProfileBytes) return FALSE;
        std::unique_ptr<BYTE, decltype(&std::free)> bytes(file.Detach(), &std::free);
        const CString section = DockingProfilePath(profile, frameId);
        HKEY key = nullptr;
        if (::RegCreateKeyExW(HKEY_CURRENT_USER, section, 0, nullptr, 0, KEY_SET_VALUE,
                nullptr, &key, nullptr) != ERROR_SUCCESS) return FALSE;
        const auto status = ::RegSetValueExW(key, dockingProfileValue, 0, REG_BINARY,
            bytes.get(), static_cast<DWORD>(size));
        ::RegCloseKey(key);
        return status == ERROR_SUCCESS;
    } catch (CException* error) {
        error->Delete();
        return FALSE;
    }
}
// Symbol: ?SendMessageToMiniFrames@CDockingManager@@QEAAHI_K_J@Z
extern "C" int MS_ABI impl__SendMessageToMiniFrames_CDockingManager__QEAAHI_K_J_Z(
    CDockingManager* pThis, unsigned int message, unsigned __int64 wParam, __int64 lParam) {
    const DockingManagerState* state = FindDockingState(pThis);
    if (!state) return FALSE;
    std::vector<HWND> windows;
    for (auto* frame : MiniFramesOf(*state)) windows.push_back(frame->m_hWnd);
    for (HWND window : windows) ::SendMessageW(window, message, static_cast<WPARAM>(wParam), static_cast<LPARAM>(lParam));
    return TRUE;
}
CDockingManager::CDockingManager()
    : m_pParentWnd(nullptr) {
    memset(_dockingmanager_padding, 0, sizeof(_dockingmanager_padding));
    EnsureDockingState(this).parentFrame = nullptr;
}
CDockingManager::CDockingManager(CFrameWnd* pParentFrameWnd)
    : m_pParentWnd(nullptr) {
    memset(_dockingmanager_padding, 0, sizeof(_dockingmanager_padding));
    EnsureDockingState(this).parentFrame = pParentFrameWnd;
}
// The public members follow the native ones, so they are set up when their space exists.
CFrameDockingManager::CFrameDockingManager(CFrameWnd* frame) : CDockingManager(frame) { PublishState(this); }
CDockingManager::~CDockingManager() {
    if (const DockingManagerState* found = FindDockingState(this)) {
        DockingManagerState& state = const_cast<DockingManagerState&>(*found);
        state.pendingLayout.reset();
        while (!state.miniFrames.empty()) {
            auto* frame = static_cast<CWnd*>(state.miniFrames.back());
            state.miniFrames.pop_back();
            if (frame && frame->m_hWnd) frame->DestroyWindow();
        }
        while (!state.autoHideBars.empty()) {
            auto bar = std::move(state.autoHideBars.back());
            state.autoHideBars.pop_back();
            bar.reset();
        }
        while (!state.dockSites.empty()) {
            auto* site = state.dockSites.back().site;
            state.dockSites.pop_back();
            delete site;
        }
        std::free(state.hiddenMDITabbedBars);
        state.hiddenMDITabbedBars = nullptr;
        state.hiddenMDITabbedBarCount = state.hiddenMDITabbedBarCapacity = 0;
    }
    ReleasePublicMembers(this);
    RemoveDockingState(this);
    AllExtras().erase(this);
}
namespace {
bool IsReBar(const CBasePane* pane) {
    return pane && pane->IsKindOf(impl__GetThisClass_CMFCReBar__SAPEAUCRuntimeClass__XZ());
}

// Toolbars and menu bars go into the rows of a dock site.
CPane* DockSiteBar(CBasePane* pane) {
    if (!pane || !pane->m_hWnd || !pane->IsKindOf(RUNTIME_CLASS(CPane)) || IsReBar(pane) ||
        pane->IsKindOf(RUNTIME_CLASS(CDockablePane)) || pane->IsKindOf(RUNTIME_CLASS(CMFCCaptionBar))) return nullptr;
    return static_cast<CPane*>(pane);
}

CDockSite* DockSiteById(const DockingManagerState& state, UINT id) {
    for (const auto& entry : state.dockSites)
        if (!entry.autoHide && entry.site->GetDockSiteID() == id) return entry.site;
    return nullptr;
}

// The first side that both the frame and the bar allow.
CDockSite* DockSiteForBar(const DockingManagerState& state, const CPane& bar) {
    for (DWORD side : dockingEdges) {
        if (!(bar.GetEnabledAlignment() & side)) continue;
        for (const auto& entry : state.dockSites)
            if (!entry.autoHide && entry.alignment == side) return entry.site;
    }
    return nullptr;
}
}

void openmfc::detail::mfccore::RegisterDockedPane(CDockingManager& manager, CBasePane& pane) {
    auto& state = EnsureDockingState(&manager);
    AddDockingPane(&manager, &pane);
    state.hiddenPanes.erase(&pane);
    state.floatingPanes.erase(&pane);
}

void CDockingManager::DockPane(CBasePane* pBar, UINT nDockBarID, LPCRECT lpRect) {
    if (!pBar) return;
    if (auto* pane = AsDockablePane(pBar); pane && !impl__m_bRestoringDockState_CDockingManager__2HA) {
        // It goes to the edge that the dock bar or its own style names, also when it is docked already.
        DWORD side = pane->m_dwStyle & CBRS_ALIGN_ANY;
        // AFX_IDW_DOCKBAR_...
        constexpr UINT topBar = 0xE81B, leftBar = 0xE81C, rightBar = 0xE81D, bottomBar = 0xE81E;
        switch (nDockBarID) {
        case topBar: side = CBRS_ALIGN_TOP; break;
        case leftBar: side = CBRS_ALIGN_LEFT; break;
        case rightBar: side = CBRS_ALIGN_RIGHT; break;
        case bottomBar: side = CBRS_ALIGN_BOTTOM; break;
        }
        CRect bounds;
        if (lpRect) bounds = *lpRect;
        else ::GetWindowRect(pane->m_hWnd, bounds);
        // A pane that can neither float nor be resized has no divider.
        constexpr DWORD canFloat = 1, canResize = 4;
        if (!(pane->m_dwControlBarStyle & (canFloat | canResize))) side = 0;
        if (side) AdjustRectToClientArea(bounds, side);
        if (side && pane->DockToFrameWindow(side, bounds, 0, nullptr, -1, FALSE)) return;
    }
    auto& state = EnsureDockingState(this);
    auto* bar = impl__m_bRestoringDockState_CDockingManager__2HA ? nullptr : DockSiteBar(pBar);
    if (!bar || !pBar->CanFloat()) {
        RegisterDockedPane(*this, *pBar);
        return;
    }
    bar->UndockPane(TRUE);
    auto* site = nDockBarID ? DockSiteById(state, nDockBarID) : DockSiteForBar(state, *bar);
    if (!site) return;
    AddDockingPane(this, bar);
    state.floatingPanes.erase(bar);
    if (HasVisibleStyle(bar->m_hWnd)) state.hiddenPanes.erase(bar);
    else state.hiddenPanes.insert(bar);
    bar->DockPane(site, lpRect, static_cast<AFX_DOCK_METHOD>(4) /* DM_RECT */);
}
BOOL CDockingManager::DockPaneLeftOf(CBasePane* pBarToDock, CBasePane* pBar) {
    // Only bars of dock sites have neighbours in a row.
    if (!DockSiteBar(pBarToDock) || !DockSiteBar(pBar)) return FALSE;
    if (!DockSiteBar(pBar)->m_pDockBarRow) return TRUE;

    DockingManagerState& state = EnsureDockingState(this);
    state.panes.erase(std::remove(state.panes.begin(), state.panes.end(), pBarToDock), state.panes.end());

    auto it = std::find(state.panes.begin(), state.panes.end(), pBar);
    if (it != state.panes.end()) {
        state.panes.insert(it, pBarToDock);
    } else {
        state.panes.push_back(pBarToDock);
    }

    state.hiddenPanes.erase(pBarToDock);
    state.floatingPanes.erase(pBarToDock);
    auto* bar = DockSiteBar(pBarToDock);
    auto* neighbor = DockSiteBar(pBar);
    if (bar && neighbor && DockBarLeftOf(*bar, *neighbor)) RecalcLayout();
    return TRUE;
}
BOOL CDockingManager::EnableDocking(DWORD dwDockStyle) {
    auto& state = EnsureDockingState(this);
    for (DWORD side : dockingEdges) {
        if (!(dwDockStyle & side) || (state.enabledAlignment & side)) continue;
        const DockSiteInfo info{side, RUNTIME_CLASS(CDockSite)};
        if (!CreateDockSiteForManager(this, info, state.dockSites.size())) return FALSE;
        state.enabledAlignment |= side;
    }
    RecalcLayout();
    return TRUE;
}

void openmfc::detail::mfccore::ForgetDockSite(CDockingManager* manager, CDockSite* site) {
    const auto* found = FindDockingState(manager);
    if (!found) return;
    auto& state = const_cast<DockingManagerState&>(*found);
    const auto entry = std::find_if(state.dockSites.begin(), state.dockSites.end(),
        [site](const auto& value) { return value.site == site; });
    if (entry == state.dockSites.end()) return;
    const auto removed = *entry;
    state.dockSites.erase(entry);
    const bool hasReplacement = std::any_of(state.dockSites.begin(), state.dockSites.end(),
        [removed](const auto& value) {
            return value.alignment == removed.alignment && value.autoHide == removed.autoHide;
        });
    if (!hasReplacement) {
        auto& enabled = removed.autoHide ? state.enabledAutoHideAlignment : state.enabledAlignment;
        enabled &= ~removed.alignment;
    }
}
void CDockingManager::FloatPane(CBasePane* pane, CPoint offset, DWORD) {
    if (!pane || !pane->IsKindOf(RUNTIME_CLASS(CPane))) return;
    RECT bounds{};
    if (!::GetWindowRect(pane->m_hWnd, &bounds)) return;
    ::OffsetRect(&bounds, offset.x, offset.y);
    static_cast<CPane*>(pane)->FloatPaneWindow(bounds, 5 /* DM_STANDARD */, true, this);
}
namespace {
CPaneDivider* DockedPaneDivider(const CBasePane* pane) {
    if (!pane || !pane->IsKindOf(RUNTIME_CLASS(CDockablePane))) return nullptr;
    auto* divider = static_cast<CPaneDivider*>(
        impl__GetDefaultPaneDivider_CDockablePane__QEBAPEAVCPaneDivider__XZ(static_cast<const CDockablePane*>(pane)));
    return divider && !divider->m_dividerData.bAutoHideMode ? divider : nullptr;
}

void ShowDockingWindows(DockingManagerState& state, CBasePane* pane, int command) {
    if (!pane->m_hWnd) return;
    if (state.floatingPanes.count(pane)) {
        ::ShowWindow(pane->m_hWnd, command);
        const HWND parent = ::GetParent(pane->m_hWnd);
        auto* window = static_cast<CWnd*>(CWnd::FromHandlePermanent(parent));
        if (window && window->IsKindOf(CMultiPaneFrameWnd::GetThisClass())) {
            static_cast<CMultiPaneFrameWnd*>(window)->OnShowPane(static_cast<CDockablePane*>(pane), command != SW_HIDE);
        } else {
            ::ShowWindow(parent, command);
        }
    } else if (auto* divider = DockedPaneDivider(pane)) {
        ::ShowWindow(pane->m_hWnd, command);
        divider->OnShowPane(static_cast<CDockablePane*>(pane), command != SW_HIDE);
    } else if (DockSiteBar(pane)) {
        ::ShowWindow(pane->m_hWnd, command);
        RelayoutBarOwner(*pane);
    }
}
}

void CDockingManager::HidePane(CBasePane* pane) {
    if (!pane) return;
    AddDockingPane(this, pane);
    auto& state = EnsureDockingState(this);
    state.hiddenPanes.insert(pane);
    {
        std::lock_guard<std::mutex> lock(g_paneCoreStateMutex_Mfccore);
        g_paneCoreState_Mfccore[pane].visible = FALSE;
    }
    ShowDockingWindows(state, pane, SW_HIDE);
}

void CDockingManager::ShowPane(CBasePane* pane, BOOL) {
    if (!pane) return;
    AddDockingPane(this, pane);
    auto& state = EnsureDockingState(this);
    state.hiddenPanes.erase(pane);
    {
        std::lock_guard<std::mutex> lock(g_paneCoreStateMutex_Mfccore);
        g_paneCoreState_Mfccore[pane].visible = TRUE;
    }
    ShowDockingWindows(state, pane, SW_SHOWNOACTIVATE);
}

namespace {
constexpr UINT frameContentId = 0xe900; // AFX_IDW_PANE_FIRST
constexpr LONG frameClientMargin = 4;

struct EdgePlacement {
    HWND divider;
    RECT bounds;   // of the panes
    RECT sash;
};

LONG EdgeSpan(const RECT& rect, bool vertical) {
    return (std::max)(0L, vertical ? rect.right - rect.left : rect.bottom - rect.top);
}

// The thickness of an edge is that of its visible panes. The stored one counts
// when the panes have not got it yet.
void MeasureEdges(const CDockingManager* manager, DockingManagerState& state) {
    auto resized = std::exchange(ExtrasOf(manager).resizedEdges, {});
    for (auto& edge : state.edgePanes) {
        auto* window = static_cast<CWnd*>(CWnd::FromHandlePermanent(edge.divider));
        if (resized.count(edge.divider) || !window || !window->IsKindOf(RUNTIME_CLASS(CPaneDivider))) continue;
        const auto* divider = static_cast<CPaneDivider*>(window);
        const auto* panes = static_cast<const CPaneContainerManager*>(divider->m_dividerData.pContainerManager);
        if (!panes || !panes->m_pRootContainer) continue;
        CRect bounds(0, 0, 0, 0);
        panes->m_pRootContainer->GetWindowRect(bounds, FALSE);
        const LONG thickness = IsVerticalEdge(divider->GetPaneAlignment()) ? bounds.Width() : bounds.Height();
        if (thickness > 0) edge.thickness = thickness;
    }
}

std::vector<EdgePlacement> PlaceEdgePanes(const DockingManagerState& state, RECT& remaining) {
    std::vector<EdgePlacement> positions;
    if (state.edgePanes.empty() || !state.parentFrame) return positions;
    const HWND host = state.parentFrame->m_hWnd;
    for (bool outer : {true, false}) {
        for (const auto& dock : state.edgePanes) {
            if (dock.outer != outer || ::GetParent(dock.divider) != host) continue;
            auto* window = static_cast<CWnd*>(CWnd::FromHandlePermanent(dock.divider));
            if (!window || !window->IsKindOf(RUNTIME_CLASS(CPaneDivider))) continue;
            auto* divider = static_cast<CPaneDivider*>(window);
            if (!HasVisibleStyle(dock.divider)) continue;   // all its panes are hidden

            const DWORD side = divider->GetPaneAlignment();
            const bool vertical = IsVerticalEdge(side);
            const LONG span = EdgeSpan(remaining, vertical), sashSize = divider->m_dividerData.nWidth;
            const LONG thickness = (std::clamp)(dock.thickness, 0L, (std::max)(span - sashSize, 0L));
            RECT bounds = remaining, sash = remaining;
            // Without enough space the divider keeps its width.
            switch (side) {
            case CBRS_ALIGN_LEFT:
                bounds.right = sash.left = remaining.left + thickness;
                sash.right = sash.left + sashSize;
                remaining.left = (std::min)(sash.right, remaining.right);
                break;
            case CBRS_ALIGN_RIGHT:
                sash.left = (std::max)(remaining.right - thickness - sashSize, remaining.left);
                bounds.left = sash.right = sash.left + sashSize;
                bounds.right = (std::max)(bounds.left, remaining.right);
                remaining.right = sash.left;
                break;
            case CBRS_ALIGN_TOP:
                bounds.bottom = sash.top = remaining.top + thickness;
                sash.bottom = sash.top + sashSize;
                remaining.top = (std::min)(sash.bottom, remaining.bottom);
                break;
            case CBRS_ALIGN_BOTTOM:
                sash.top = (std::max)(remaining.bottom - thickness - sashSize, remaining.top);
                bounds.top = sash.bottom = sash.top + sashSize;
                bounds.bottom = (std::max)(bounds.top, remaining.bottom);
                remaining.bottom = sash.top;
                break;
            default: continue;
            }
            positions.push_back({dock.divider, bounds, sash});
        }
    }
    return positions;
}

void ArrangeEdgePanes(const DockingManagerState& state, RECT& remaining, bool moveWindows = true) {
    auto positions = PlaceEdgePanes(state, remaining);
    if (!moveWindows) return;
    for (const auto& position : positions) {
        const RECT& rect = position.sash;
        ::SetWindowPos(position.divider, nullptr, rect.left, rect.top,
            EdgeSpan(rect, true), EdgeSpan(rect, false), SWP_NOZORDER | SWP_NOACTIVATE);
        auto* window = static_cast<CWnd*>(CWnd::FromHandlePermanent(position.divider));
        if (window && window->IsKindOf(RUNTIME_CLASS(CPaneDivider)))
            openmfc::detail::ResizeDividerPanes(static_cast<CPaneDivider*>(window), position.bounds);
    }
}

bool IsCaptionStrip(CBasePane* pane) {
    return pane && pane->m_hWnd && pane->IsKindOf(RUNTIME_CLASS(CMFCCaptionBar));
}

bool HasCaptionStrip(const DockingManagerState& state) {
    return std::any_of(state.panes.begin(), state.panes.end(), IsCaptionStrip);
}

// Cuts a strip off one side of the remaining space.
RECT TakeSide(RECT& remaining, DWORD side, LONG thickness) {
    RECT strip = remaining;
    thickness = (std::clamp)(thickness, 0L, EdgeSpan(remaining, IsVerticalEdge(side)));
    switch (side) {
    case CBRS_ALIGN_LEFT: strip.right = remaining.left += thickness; break;
    case CBRS_ALIGN_RIGHT: strip.left = remaining.right -= thickness; break;
    case CBRS_ALIGN_TOP: strip.bottom = remaining.top += thickness; break;
    default: strip.top = remaining.bottom -= thickness; break;
    }
    return strip;
}

void MoveBar(HWND window, const RECT& rect, UINT flags = 0) {
    ::SetWindowPos(window, nullptr, rect.left, rect.top, EdgeSpan(rect, true), EdgeSpan(rect, false),
        SWP_NOZORDER | SWP_NOACTIVATE | flags);
}

// Status bars and ribbons take the outer sides of the frame.
void ArrangeFrameBars(const DockingManagerState& state, RECT& remaining) {
    const HWND host = state.parentFrame ? state.parentFrame->m_hWnd : nullptr;
    const std::vector<CBasePane*> panes = state.panes;
    for (auto* pane : panes) {
        auto* bar = DockSiteBar(pane);
        if (!bar || bar->IsKindOf(RUNTIME_CLASS(CMFCToolBar)) || ::GetParent(bar->m_hWnd) != host ||
            !(::GetWindowLongPtrW(bar->m_hWnd, GWL_STYLE) & WS_VISIBLE)) continue;
        const DWORD side = bar->GetCurrentAlignment() & CBRS_ALIGN_ANY;
        if (!side) continue;
        // Some bars measure their parts for the width of the frame.
        const bool vertical = IsVerticalEdge(side);
        const CSize size = bar->CalcFixedLayout(FALSE, !vertical);
        MoveBar(bar->m_hWnd, TakeSide(remaining, side, vertical ? size.cx : size.cy));
    }
}

void ArrangeDockSites(const DockingManagerState& state, RECT& remaining) {
    const auto sites = state.dockSites;
    for (const auto& entry : sites) {
        if (entry.autoHide || !entry.site->m_hWnd) continue;
        const LONG thickness = state.printPreviewMode ? 0
            : LayoutDockSiteRows(*entry.site, EdgeSpan(remaining, !IsVerticalEdge(entry.alignment)));
        MoveBar(entry.site->m_hWnd, TakeSide(remaining, entry.alignment, thickness),
            thickness ? SWP_SHOWWINDOW : SWP_HIDEWINDOW);
    }
}

// Rebars, toolbars that are not in a dock site and panes without a divider sit
// on their side of the frame, in the order in which they were added.
bool IsFixedPane(const DockingManagerState& state, CBasePane* pane) {
    if (!pane || !pane->m_hWnd || !state.parentFrame || ::GetParent(pane->m_hWnd) != state.parentFrame->m_hWnd ||
        !(pane->m_dwStyle & CBRS_ALIGN_ANY)) return false;
    if (pane->IsKindOf(RUNTIME_CLASS(CDockablePane)))
        return !DockedPaneDivider(pane) && !static_cast<CDockablePane*>(pane)->IsAutoHideMode();
    return pane->IsKindOf(RUNTIME_CLASS(CMFCToolBar)) || IsReBar(pane);
}

void ArrangeFixedPanes(const DockingManagerState& state, RECT& remaining) {
    const std::vector<CBasePane*> panes = state.panes;
    for (auto* pane : panes) {
        if (!IsFixedPane(state, pane) || state.floatingPanes.count(pane) ||
            !(::GetWindowLongPtrW(pane->m_hWnd, GWL_STYLE) & WS_VISIBLE)) continue;
        const DWORD side = pane->m_dwStyle & CBRS_ALIGN_ANY;
        const bool vertical = IsVerticalEdge(side);
        const CSize size = pane->CalcFixedLayout(FALSE, !vertical);
        MoveBar(pane->m_hWnd, TakeSide(remaining, side, vertical ? size.cx : size.cy));
    }
}

// Caption bars span the frame below its toolbars. Those that were added before
// the docked panes also span the panes.
void ArrangeCaptionStrips(const DockingManagerState& state, RECT& remaining, bool beforePanes) {
    namespace sdk = openmfc::detail::sdk;
    bool panesBegan = false;
    for (auto* pane : state.panes) {
        if (pane && pane->IsKindOf(RUNTIME_CLASS(CDockablePane))) panesBegan = true;
        if (panesBegan == beforePanes) continue;
        if (!IsPaneVisibleForDocking(state, pane) || !IsCaptionStrip(pane) ||
            ::GetParent(pane->m_hWnd) != state.parentFrame->m_hWnd ||
            !(::GetWindowLongW(pane->m_hWnd, GWL_STYLE) & WS_VISIBLE)) continue;
        auto* bar = static_cast<CMFCCaptionBar*>(pane);
        CSize size;
        if (sdk::HasClientVtable(bar)) {
            // A member function returns its CSize through a hidden second argument.
            using Calculate = CSize* (*)(CMFCCaptionBar*, CSize*, BOOL, BOOL);
            reinterpret_cast<Calculate>((*reinterpret_cast<void* const* const*>(bar))[sdk::pane::CalcFixedLayout])(
                bar, &size, FALSE, TRUE);
        } else {
            size = bar->CalcFixedLayout(FALSE, TRUE);
        }
        const LONG height = (std::clamp)(LONG(size.cy), 0L, EdgeSpan(remaining, false));
        ::SetWindowPos(bar->m_hWnd, nullptr, remaining.left, remaining.top, EdgeSpan(remaining, true), height,
            SWP_NOZORDER | SWP_NOACTIVATE);
        remaining.top += height;
    }
}

RECT DockedFrameBounds(const DockingManagerState& state, const RECT& frameBounds) {
    RECT bounds = frameBounds;
    if (state.fitFrameClient) {
        // An MDI frame has no place for classic control bars.
        if (!state.parentFrame->IsKindOf(RUNTIME_CLASS(CMDIFrameWndEx)))
            state.parentFrame->RepositionBars(0, 0xffff, frameContentId, CWnd::reposQuery, &bounds, &frameBounds);
        const RECT& border = state.parentFrame->m_retailMiddle.m_rectBorder;
        bounds.left += border.left;
        bounds.top += border.top;
        bounds.right = (std::max)(bounds.left, bounds.right - border.right);
        bounds.bottom = (std::max)(bounds.top, bounds.bottom - border.bottom);
    }
    return bounds;
}

struct FrameEdgeResize {
    CDockingManager* manager = nullptr;
    DockingManagerState::EdgePane* edge = nullptr;
    LONG current = 0;
    LONG minDelta = 0;
    LONG maxDelta = 0;
    int growthDirection = 1; // Screen-independent client coordinates.
};

FrameEdgeResize GetFrameEdgeResize(const CPaneDivider& divider, LONG thickness, LONG minThickness) {
    if (!divider.m_hWnd || divider.m_dividerData.bAutoHideMode) return {};
    auto* frame = static_cast<CWnd*>(CWnd::FromHandlePermanent(::GetParent(divider.m_hWnd)));
    auto* manager = DockingManagerForFrame(frame);
    if (!FindDockingState(manager)) return {};
    auto& state = EnsureDockingState(manager);
    const auto edge = std::find_if(state.edgePanes.begin(), state.edgePanes.end(), [&](const auto& slot) {
        return slot.divider == divider.m_hWnd;
    });
    if (edge == state.edgePanes.end()) return {};
    FrameEdgeResize resize{manager, &*edge};
    if (state.lockUpdate || !openmfc::detail::DividerHasVisiblePanes(&divider)) return resize;
    const DWORD side = divider.GetPaneAlignment();
    const bool vertical = IsVerticalEdge(side);
    resize.current = (std::max)(0L, thickness);
    // If the parent is already smaller than the requested minimum, keep the
    // current thickness reachable and allow growing again as space becomes available.
    const LONG minimum = (std::max)(1L, minThickness);
    resize.minDelta = (std::min)(0L, minimum - resize.current);
    resize.maxDelta = (std::max)(0L, EdgeSpan(state.clientAreaBounds, vertical) - frameClientMargin);
    if (side == CBRS_ALIGN_RIGHT || side == CBRS_ALIGN_BOTTOM) resize.growthDirection = -1;
    return resize;
}
}

void openmfc::detail::mfccore::RegisterFrameEdgeDivider(
    CDockingManager& manager, CPaneDivider& divider, LONG thickness, bool outer, const CBasePane* relative) {
    auto& edges = EnsureDockingState(&manager).edgePanes;
    auto* neighbor = DockedPaneDivider(relative);
    auto position = neighbor ? std::find_if(edges.begin(), edges.end(), [&](const auto& edge) {
        return edge.divider == neighbor->m_hWnd;
    }) : edges.end();
    edges.insert(position, {divider.m_hWnd, thickness, outer});
    ExtrasOf(&manager).resizedEdges.insert(divider.m_hWnd);
}

void openmfc::detail::mfccore::ForgetFrameEdgeDivider(const CPaneDivider& divider) {
    auto* frame = static_cast<CWnd*>(CWnd::FromHandlePermanent(::GetParent(divider.m_hWnd)));
    auto* manager = DockingManagerForFrame(frame);
    if (!FindDockingState(manager)) return;
    auto& edges = EnsureDockingState(manager).edgePanes;
    edges.erase(std::remove_if(edges.begin(), edges.end(), [&](const auto& edge) {
        return edge.divider == divider.m_hWnd;
    }), edges.end());
}

bool openmfc::detail::mfccore::FrameEdgeDividerOffsets(
    const CPaneDivider& divider, LONG thickness, LONG minThickness, int& low, int& high) {
    const auto resize = GetFrameEdgeResize(divider, thickness, minThickness);
    if (!resize.edge) return false;
    low = resize.growthDirection > 0 ? resize.minDelta : -resize.maxDelta;
    high = resize.growthDirection > 0 ? resize.maxDelta : -resize.minDelta;
    return true;
}

bool openmfc::detail::mfccore::MoveFrameEdgeDivider(
    CPaneDivider& divider, LONG thickness, LONG minThickness, int offset) {
    const auto resize = GetFrameEdgeResize(divider, thickness, minThickness);
    if (!resize.edge) return false;
    const LONG delta = static_cast<LONG>((std::clamp)(static_cast<long long>(offset) * resize.growthDirection,
        static_cast<long long>(resize.minDelta), static_cast<long long>(resize.maxDelta)));
    if (delta) {
        resize.edge->thickness = resize.current + delta;
        ExtrasOf(resize.manager).resizedEdges.insert(divider.m_hWnd);
        resize.manager->RecalcLayout();
    }
    return true;
}

void openmfc::detail::mfccore::AdjustDockedFrameClient(const CDockingManager* manager) {
    const auto* state = FindDockingState(manager);
    if (!state || state->lockUpdate || state->inPlaceBounds || !state->fitFrameClient ||
        !state->parentFrame) return;
    auto* frame = state->parentFrame;
    const HWND host = frame->m_hWnd;
    const HWND content = ::GetDlgItem(host, frameContentId);
    if (!content || ::GetParent(content) != host) return;
    auto* window = static_cast<CWnd*>(CWnd::FromHandlePermanent(content));
    // The print preview hides the view and shows its own one in the same place.
    if (state->printPreviewMode && window && window->IsKindOf(RUNTIME_CLASS(CView)) &&
        !window->IsKindOf(impl__GetThisClass_CPreviewView__SAPEAUCRuntimeClass__XZ())) return;
    RECT bounds = state->clientAreaBounds;
    if (window) window->CalcWindowRect(&bounds, 0);
    const LONG style = ::GetWindowLongW(content, GWL_STYLE);
    constexpr LONG clipped = WS_CLIPSIBLINGS | WS_CLIPCHILDREN;
    if ((style & clipped) != clipped) ::SetWindowLongW(content, GWL_STYLE, style | clipped);
    ::SetWindowPos(content, HWND_BOTTOM, bounds.left, bounds.top, EdgeSpan(bounds, true),
        EdgeSpan(bounds, false), SWP_NOACTIVATE);
}

void CDockingManager::RecalcLayout() {
    DockingManagerState& state = EnsureDockingState(this);
    // Moving the bars calls back into the layout.
    static thread_local std::vector<const CDockingManager*> active;
    if (state.lockUpdate || std::find(active.begin(), active.end(), this) != active.end()) return;
    struct Active {
        explicit Active(const CDockingManager* manager) { active.push_back(manager); }
        ~Active() { active.pop_back(); }
    } marked(this);
    // A minimized frame has no room. Its panes keep their sizes until it is restored.
    if (state.parentFrame && state.parentFrame->m_hWnd && ::IsIconic(state.parentFrame->m_hWnd)) {
        PublishState(this);
        return;
    }
    if (state.inPlaceBounds) {
        LayoutInPlacePanes(this, *state.inPlaceBounds, true);
        return;
    }

    RECT client{0, 0, 0, 0};
    HWND parent = state.parentFrame ? state.parentFrame->GetSafeHwnd() : nullptr;
    if (parent) {
        ::GetClientRect(parent, &client);
        const RECT frameBounds = client;
        const bool hasStrip = state.parentFrame && HasCaptionStrip(state);
        state.fitFrameClient = state.fitFrameClient || !state.edgePanes.empty() || hasStrip;
        RECT inner = frameBounds;
        ArrangeFrameBars(state, inner);
        ArrangeDockSites(state, inner);
        state.fitFrameClient = state.fitFrameClient || !::EqualRect(&inner, &frameBounds);
        client = DockedFrameBounds(state, frameBounds);
        client.left += inner.left - frameBounds.left;
        client.top += inner.top - frameBounds.top;
        client.right = (std::max)(client.left, client.right - (frameBounds.right - inner.right));
        client.bottom = (std::max)(client.top, client.bottom - (frameBounds.bottom - inner.bottom));
        TakeAutoHideSites(state, client);
        if (hasStrip) ArrangeCaptionStrips(state, client, true);
        const RECT beforePanes = client;
        ArrangeFixedPanes(state, client);
        state.fitFrameClient = state.fitFrameClient || !::EqualRect(&beforePanes, &client);
        MeasureEdges(this, state);
        ArrangeEdgePanes(state, client);
        if (hasStrip) ArrangeCaptionStrips(state, client, false);
        state.clientAreaBounds = client;
        LayoutAutoHideSites(*this, state, inner);
        PublishState(this);
        // An MDI frame places its client window itself, a program can override that.
        if (state.parentFrame->IsKindOf(RUNTIME_CLASS(CMDIFrameWndEx)))
            static_cast<CMDIFrameWndEx*>(state.parentFrame)->AdjustClientArea();
        else
            AdjustDockedFrameClient(this);
    }
}

RECT openmfc::detail::mfccore::LayoutInPlacePanes(CDockingManager* manager, const RECT& available,
                                                 bool moveWindows) {
    using namespace openmfc::detail::dock;
    auto& state = EnsureDockingState(manager);
    if (state.positioningInPlace || state.lockUpdate) return state.clientAreaBounds;
    state.inPlaceBounds = available;
    RECT remaining = available;
    const HWND parent = state.parentFrame ? state.parentFrame->m_hWnd : nullptr;
    HDWP layout = nullptr;
    if (parent && !::IsRectEmpty(&available)) {
        ArrangeEdgePanes(state, remaining, moveWindows);
        for (auto* pane : state.panes) {
            if (!IsPaneVisibleForDocking(state, pane) || state.floatingPanes.count(pane) ||
                DockedPaneDivider(pane)) continue;
            const HWND window = pane->m_hWnd;
            if (!window || ::GetParent(window) != parent || !(::GetWindowLongW(window, GWL_STYLE) & WS_VISIBLE))
                continue;

            RECT current{};
            if (!::GetWindowRect(window, &current)) continue;
            DWORD alignment = pane->GetPaneAlignment() & alignAny;
            if (!alignment) alignment = openmfc::detail::Virtual<103>(impl__GetCurrentAlignment_CBasePane__UEBAKXZ)(pane) & alignAny;
            const bool horizontal = alignment == alignTop || alignment == alignBottom;
            const LONG currentSize = horizontal ? current.bottom - current.top : current.right - current.left;
            auto& saved = state.inPlacePaneSizes[pane];
            if (saved.window != window || saved.alignment != alignment || saved.lastLayout != currentSize)
                saved = {window, alignment, currentSize, currentSize};
            const LONG availableSize = horizontal ? remaining.bottom - remaining.top : remaining.right - remaining.left;
            const LONG thickness = (std::clamp)(saved.preferred, 0L, availableSize);
            RECT position = remaining;
            switch (alignment) {
            case alignLeft: remaining.left += thickness; position.right = remaining.left; break;
            case alignTop: remaining.top += thickness; position.bottom = remaining.top; break;
            case alignRight: remaining.right -= thickness; position.left = remaining.right; break;
            case alignBottom: remaining.bottom -= thickness; position.top = remaining.bottom; break;
            default: continue;
            }
            if (moveWindows) {
                // Defer the physical moves until the registry walk has completed.
                if (!layout) layout = ::BeginDeferWindowPos(8);
                if (layout) layout = ::DeferWindowPos(layout, window, nullptr, position.left, position.top,
                    position.right - position.left, position.bottom - position.top, SWP_NOZORDER | SWP_NOACTIVATE);
                if (layout) saved.lastLayout = thickness;
            }
        }
    }
    state.clientAreaBounds = remaining;
    if (layout) {
        state.positioningInPlace = true;
        ::EndDeferWindowPos(layout);
        state.positioningInPlace = false;
    }
    if (moveWindows) {
        RECT bounds = available;
        ArrangeDockSites(state, bounds);
        LayoutAutoHideSites(*manager, state, available);
        PublishState(manager);
    }
    return remaining;
}
void CDockingManager::SetDockState() {
    DockingManagerState& state = EnsureDockingState(this);
    if (auto restored = std::exchange(state.pendingLayout, {})) {
        ApplyDockingLayout(*this, *restored);
        AdjustDockingLayout(nullptr);
        RecalcLayout(TRUE);
        return;
    }
    std::lock_guard<std::mutex> lock(g_paneCoreStateMutex_Mfccore);
    for (CBasePane* pane : state.panes) {
        if (!pane) continue;
        PaneCoreState& paneState = g_paneCoreState_Mfccore[pane];
        paneState.visible = state.hiddenPanes.find(pane) == state.hiddenPanes.end();
        paneState.canFloat = paneState.canFloat || state.floatingPanes.find(pane) != state.floatingPanes.end();
        if (state.enabledAlignment != 0 && paneState.alignment == 0) {
            paneState.alignment = state.enabledAlignment;
        }
    }
}
// Symbol: ?m_SDParams@CDockingManager@@1VCSmartDockingInfo@@A
extern "C" S_Csmartdockinginfo impl__m_SDParams_CDockingManager__1VCSmartDockingInfo__A = {
    nullptr, 93, 93, 5,
    0x00FF00FFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu,
    {0, 0, 0, 0, 0}, {0, 0, 0, 0, 0}, 0, FALSE, FALSE
};

namespace {
struct DockingSmartParamsInitializer {
    DockingSmartParamsInitializer() { impl___0CSmartDockingInfo__QEAA_XZ(&impl__m_SDParams_CDockingManager__1VCSmartDockingInfo__A); }
};
DockingSmartParamsInitializer g_dockingSmartParamsInitializer;
}

CObject** openmfc::detail::SmartDockingSlot(const CDockingManager& manager) {
    auto* members = PublicMembersOf(const_cast<CDockingManager*>(&manager));
    return members ? &members->m_pSDManager : nullptr;
}

RECT openmfc::detail::mfccore::OuterEdges(const CDockingManager& manager) {
    const auto* state = FindDockingState(&manager);
    return state ? OuterDockingBounds(*state) : RECT{};
}

// Symbol: ?AddDockSite@CDockingManager@@QEAAHAEBUAFX_DOCKSITE_INFO@@PEAPEAVCDockSite@@@Z
extern "C" BOOL MS_ABI impl__AddDockSite_CDockingManager__QEAAHAEBUAFX_DOCKSITE_INFO__PEAPEAVCDockSite___Z(
    CDockingManager* manager, const DockSiteInfo* info, CDockSite** result) {
    if (result) *result = nullptr;
    if (!manager || !info) return FALSE;
    auto* site = CreateDockSiteForManager(manager, *info, EnsureDockingState(manager).dockSites.size());
    if (result) *result = site;
    return site != nullptr;
}

// Symbol: ?AddHiddenMDITabbedBar@CDockingManager@@QEAAXPEAVCDockablePane@@@Z
extern "C" void MS_ABI impl__AddHiddenMDITabbedBar_CDockingManager__QEAAXPEAVCDockablePane___Z(
    CDockingManager* pThis, CDockablePane* pPane) {
    if (!pThis || !pPane) return;
    auto& state = EnsureDockingState(pThis);
    InsertManagerStateEntry(state.hiddenMDITabbedBars, state.hiddenMDITabbedBarCount, state.hiddenMDITabbedBarCapacity,
                            state.hiddenMDITabbedBarCount, reinterpret_cast<CBasePane*>(pPane->m_hWnd));
    PublishState(pThis);
}

// Symbol: ?AlignByRect@CDockingManager@@IEAAXAEBVCRect@@AEAV2@KHH@Z
extern "C" void MS_ABI impl__AlignByRect_CDockingManager__IEAAXAEBVCRect__AEAV2_KHH_Z(
    CDockingManager*, const CRect* pAnchor, CRect* pTarget, unsigned long dwAlignment,
    int horizontal, int) {
    const LONG width = pTarget->Width(), height = pTarget->Height();
    if (dwAlignment & (CBRS_ALIGN_LEFT | CBRS_ALIGN_RIGHT)) {
        pTarget->top = pAnchor->top;
        pTarget->bottom = pAnchor->bottom;
    } else if (dwAlignment & (CBRS_ALIGN_TOP | CBRS_ALIGN_BOTTOM)) {
        pTarget->left = pAnchor->left;
        pTarget->right = pAnchor->right;
    }
    switch (dwAlignment) {
    case CBRS_ALIGN_LEFT: pTarget->left = pAnchor->left; pTarget->right = pTarget->left + width; break;
    case CBRS_ALIGN_RIGHT: pTarget->right = pAnchor->right; pTarget->left = pTarget->right - width; break;
    case CBRS_ALIGN_TOP: pTarget->top = pAnchor->top; pTarget->bottom = pTarget->top + height; break;
    case CBRS_ALIGN_BOTTOM: pTarget->bottom = pAnchor->bottom; pTarget->top = pTarget->bottom - height; break;
    }
    // The far edge also moves by the difference between the two sizes.
    if (horizontal) pTarget->right -= (pAnchor->right - pAnchor->left) - pTarget->Width();
    else pTarget->bottom -= (pAnchor->bottom - pAnchor->top) - pTarget->Height();
}

// Symbol: ?CalcPaneOffset@CDockingManager@@IEAAXPEAVCAutoHideDockSite@@@Z
extern "C" void MS_ABI impl__CalcPaneOffset_CDockingManager__IEAAXPEAVCAutoHideDockSite___Z(
    CDockingManager* manager, CAutoHideDockSite* site) {
    if (!manager || !site) return;
    const auto widthOf = [manager](DWORD side) {
        const auto* neighbor = FindAutoHideDockSite(*manager, side);
        RECT bounds{};
        if (neighbor) ::GetWindowRect(neighbor->m_hWnd, &bounds);
        return static_cast<int>(bounds.right - bounds.left);
    };
    const auto visibleSite = [manager](DWORD side) {
        auto* neighbor = FindAutoHideDockSite(*manager, side);
        return neighbor && ::IsWindowVisible(neighbor->m_hWnd) ? neighbor : nullptr;
    };
    // The buttons at the top and the bottom begin and end beside the vertical sites.
    switch (site->GetCurrentAlignment() & CBRS_ALIGN_ANY) {
    case CBRS_ALIGN_LEFT:
        for (DWORD side : {DWORD(CBRS_ALIGN_TOP), DWORD(CBRS_ALIGN_BOTTOM)})
            if (auto* neighbor = visibleSite(side)) neighbor->m_nOffsetLeft = widthOf(CBRS_ALIGN_LEFT);
        break;
    case CBRS_ALIGN_RIGHT:
        if (auto* bottom = visibleSite(CBRS_ALIGN_BOTTOM)) bottom->m_nOffsetRight = widthOf(CBRS_ALIGN_RIGHT);
        break;
    case CBRS_ALIGN_TOP:
        site->m_nOffsetRight = widthOf(CBRS_ALIGN_RIGHT);
        break;
    }
}

// Symbol: ?Create@CDockingManager@@QEAAHPEAVCFrameWnd@@@Z
extern "C" int MS_ABI impl__Create_CDockingManager__QEAAHPEAVCFrameWnd___Z(
    CDockingManager* pThis, CFrameWnd* pFrame) {
    if (!pThis) return FALSE;
    EnsureDockingState(pThis).parentFrame = pFrame;
    PublishState(pThis);
    return TRUE;
}

// Symbol: ?FindDockSite@CDockingManager@@UEAAPEAVCDockSite@@KH@Z
extern "C" void* MS_ABI impl__FindDockSite_CDockingManager__UEAAPEAVCDockSite__KH_Z(
    CDockingManager* pThis, unsigned long alignment, int bOuter) {
    // The first site of a side is the outer one, the last lies nearest to the view.
    const auto* state = FindDockingState(pThis);
    if (!state) return nullptr;
    const auto matches = [alignment](const auto& entry) { return entry.alignment == alignment; };
    if (bOuter) {
        const auto site = std::find_if(state->dockSites.begin(), state->dockSites.end(), matches);
        return site != state->dockSites.end() ? site->site : nullptr;
    }
    const auto site = std::find_if(state->dockSites.rbegin(), state->dockSites.rend(), matches);
    return site != state->dockSites.rend() ? site->site : nullptr;
}

// Symbol: ?FindDockSiteByPane@CDockingManager@@UEAAPEAVCDockSite@@PEAVCPane@@@Z
extern "C" void* MS_ABI impl__FindDockSiteByPane_CDockingManager__UEAAPEAVCDockSite__PEAVCPane___Z(
    CDockingManager* pThis, CPane* pPane) {
    const auto* state = FindDockingState(pThis);
    if (!state || !pPane) return nullptr;
    for (const auto& entry : state->dockSites)
        if (entry.site->m_lstControlBars.Find(pPane) != nullptr) return entry.site;
    return nullptr;
}

namespace {
extern "C" int MS_ABI impl__IsVisible_CBasePane__UEBAHXZ(const CBasePane*);
extern "C" void MS_ABI impl__ShowPane_CBasePane__UEAAXHHH_Z(CBasePane*, int, int, int);
extern "C" void MS_ABI impl__ShowPane_CDockablePane__UEAAXHHH_Z(CDockablePane*, int, int, int);

void SetPreviewPaneVisibility(CBasePane* pane, BOOL visible) {
    if (pane->IsKindOf(RUNTIME_CLASS(CDockablePane))) {
        auto* dockable = static_cast<CDockablePane*>(pane);
        openmfc::detail::Virtual<139>(impl__ShowPane_CDockablePane__UEAAXHHH_Z)(dockable, visible, TRUE, FALSE);
        if (dockable->IsAutoHideMode()) {
            auto* divider = static_cast<CPaneDivider*>(
                impl__GetDefaultPaneDivider_CDockablePane__QEBAPEAVCPaneDivider__XZ(dockable));
            if (divider) ::ShowWindow(divider->m_hWnd, visible ? SW_SHOWNOACTIVATE : SW_HIDE);
        }
    } else {
        openmfc::detail::Virtual<139>(impl__ShowPane_CBasePane__UEAAXHHH_Z)(pane, visible, TRUE, FALSE);
    }
}

void HidePanesForPreview(DockingManagerState& state, const std::vector<CBasePane*>& panes) {
    for (auto* pane : panes) {
        if (!pane || !pane->m_hWnd || !HasVisibleStyle(pane->m_hWnd) || !pane->HideInPrintPreviewMode()) continue;
        state.printPreviewHiddenBars.push_back(pane->m_hWnd);
        SetPreviewPaneVisibility(pane, FALSE);
    }
}

// The bars in a dock site disappear together with it.
std::vector<CBasePane*> PanesOutsideSites(const DockingManagerState& state) {
    auto panes = state.panes;
    panes.erase(std::remove_if(panes.begin(), panes.end(), [&state](auto* pane) {
        const HWND parent = pane && pane->m_hWnd ? ::GetParent(pane->m_hWnd) : nullptr;
        return !parent || state.floatingPanes.count(pane) || std::any_of(state.dockSites.begin(), state.dockSites.end(),
            [parent](const auto& entry) { return entry.site->m_hWnd == parent; });
    }), panes.end());
    return panes;
}
}

// Symbol: ?HideForPrintPreview@CDockingManager@@IEAAXAEBVCObList@@@Z
extern "C" void MS_ABI impl__HideForPrintPreview_CDockingManager__IEAAXAEBVCObList___Z(
    CDockingManager* manager, const CObList* panes) {
    if (!manager || !panes) return;
    std::vector<CBasePane*> bars;
    for (auto position = panes->GetHeadPosition(); position != nullptr;) {
        auto* object = panes->GetNext(position);
        if (object && object->IsKindOf(RUNTIME_CLASS(CBasePane))) bars.push_back(static_cast<CBasePane*>(object));
    }
    HidePanesForPreview(EnsureDockingState(manager), bars);
}

namespace {
// The view together with the docked panes around it.
RECT OuterDockingBounds(const DockingManagerState& state) {
    RECT bounds = state.clientAreaBounds;
    const auto include = [&](HWND window) {
        RECT rect{};
        if (!HasVisibleStyle(window) || !::GetWindowRect(window, &rect)) return;
        ::MapWindowPoints(nullptr, state.parentFrame->m_hWnd, reinterpret_cast<POINT*>(&rect), 2);
        ::UnionRect(&bounds, &bounds, &rect);
    };
    for (const auto& edge : state.edgePanes) {
        const auto* divider = static_cast<const CPaneDivider*>(CWnd::FromHandlePermanent(edge.divider));
        if (!divider) continue;
        include(edge.divider);
        for (const auto* pane : openmfc::detail::ContainerPanes(divider->m_dividerData.pContainerManager)) include(pane->m_hWnd);
    }
    for (auto* pane : state.panes)
        if (IsFixedPane(state, pane)) include(pane->m_hWnd);
    return bounds;
}
}

// Symbol: ?InsertDockSite@CDockingManager@@QEAAHAEBUAFX_DOCKSITE_INFO@@KPEAPEAVCDockSite@@@Z
extern "C" BOOL MS_ABI impl__InsertDockSite_CDockingManager__QEAAHAEBUAFX_DOCKSITE_INFO__KPEAPEAVCDockSite___Z(
    CDockingManager* manager, const DockSiteInfo* info, DWORD afterAlignment, CDockSite** result) {
    if (result) *result = nullptr;
    if (!manager || !info) return FALSE;

    const auto& sites = EnsureDockingState(manager).dockSites;
    const auto match = std::find_if(sites.begin(), sites.end(), [afterAlignment](const auto& entry) {
        return entry.alignment == (afterAlignment & CBRS_ALIGN_ANY);
    });
    const auto position = match == sites.end() ? sites.size() : std::size_t(match - sites.begin() + 1);
    auto* site = CreateDockSiteForManager(manager, *info, position);
    if (result) *result = site;
    return site != nullptr;
}

// Symbol: ?IsPointNearDockSite@CDockingManager@@QEBAHVCPoint@@AEAKAEAH@Z
extern "C" BOOL MS_ABI impl__IsPointNearDockSite_CDockingManager__QEBAHVCPoint__AEAKAEAH_Z(
    const CDockingManager* manager, CPoint point, DWORD* alignment, BOOL* outerEdge) {
    *alignment = 0;
    *outerEdge = FALSE;
    const auto* state = FindDockingState(manager);
    if (!state || !state->parentFrame || !state->parentFrame->m_hWnd) return FALSE;
    const auto isNear = [&](RECT bounds, BOOL outside) {
        ::MapWindowPoints(state->parentFrame->m_hWnd, nullptr, reinterpret_cast<POINT*>(&bounds), 2);
        return impl__CheckAlignment_CGlobalUtils__QEBAHVCPoint__PEAVCBasePane__HPEBVCDockingManager__HAEAKKPEBUtagRECT___Z(
            nullptr, PackedDockPoint(point), nullptr, impl__m_nDockSensitivity_CDockingManager__2HA, manager, outside,
            alignment, CBRS_ALIGN_ANY, &bounds) != FALSE;
    };
    if (isNear(OuterDockingBounds(*state), TRUE)) return *outerEdge = TRUE;
    return isNear(state->clientAreaBounds, FALSE);
}

namespace {
CDockablePane* LayoutPane(CDockingManager& manager, UINT id) {
    if (!id || id == UINT(-1)) return nullptr;
    auto* pane = openmfc::detail::Virtual<11>(impl__FindPaneByID_CDockingManager__UEAAPEAVCBasePane__IH_Z)(&manager, id, TRUE);
    return pane && pane->IsKindOf(RUNTIME_CLASS(CDockablePane)) ? static_cast<CDockablePane*>(pane) : nullptr;
}

std::vector<DockingProfileArchive::AutoHidePane> AutoHideRecords(const DockingManagerState& state) {
    std::vector<DockingProfileArchive::AutoHidePane> records;
    for (const auto& bar : state.autoHideBars) {
        for (auto pos = bar->m_lstAutoHideButtons.GetHeadPosition(); pos != nullptr;) {
            const auto* button = static_cast<const CMFCAutoHideButton*>(bar->m_lstAutoHideButtons.GetNext(pos));
            const auto* pane = button->m_pAutoHideWindow;
            if (!pane || !pane->m_hWnd || !pane->IsAutoHideMode()) continue;
            RECT bounds{};
            ::GetWindowRect(pane->m_hWnd, &bounds);
            if (::IsRectEmpty(&bounds)) bounds = *static_cast<const RECT*>(pane->m_rectSavedDockedRect);
            records.push_back({PaneCommandID(pane), bar->GetPaneAlignment(), ::IsWindowVisible(pane->m_hWnd),
                bounds, bar->m_bFirstInGroup, bar->m_bLastInGroup, bar->m_bActiveInGroup});
        }
    }
    return records;
}

int TabbedPaneReference(CDockablePane& pane) {
    if (!pane.IsKindOf(RUNTIME_CLASS(CBaseTabbedPane))) return 0;
    const auto* tabs = FindTabCtrlState(static_cast<CBaseTabbedPane&>(pane).GetTabs());
    if (!tabs) return 0;
    for (const auto& tab : tabs->tabs) {
        if (!tab.window || !tab.window->m_hWnd || tab.temporary) continue;
        const int id = ::GetDlgCtrlID(tab.window->m_hWnd);
        if (id && id != -1) return id;
    }
    return 0;
}

void StoreDockingLayout(const DockingManagerState& state, CArchive& archive) {
    std::vector<CBaseTabbedPane*> groups;
    for (auto* pane : state.panes) {
        if (!pane || !pane->m_hWnd || !pane->IsKindOf(RUNTIME_CLASS(CBaseTabbedPane))) continue;
        const UINT id = PaneCommandID(pane);
        if (id && id != UINT(-1) && static_cast<CBaseTabbedPane*>(pane)->GetTabs()) groups.push_back(static_cast<CBaseTabbedPane*>(pane));
    }
    archive << static_cast<int>(groups.size());
    for (auto* group : groups) {
        archive << PaneCommandID(group);
        openmfc::detail::Virtual<2>(impl__Serialize_CMFCBaseTabCtrl__UEAAXAEAVCArchive___Z)(group->GetTabs(), archive);
    }

    // From the view outwards: each divider and then its panes, the last one first.
    struct Edge {
        CPaneDivider* divider;
        std::vector<CDockablePane*> panes;
    };
    std::vector<Edge> edges;
    int count = 0;
    for (const auto& slot : state.edgePanes) {
        auto* divider = static_cast<CPaneDivider*>(CWnd::FromHandlePermanent(slot.divider));
        if (!divider || divider->m_dividerData.bAutoHideMode) continue;
        auto panes = openmfc::detail::ContainerPanes(divider->m_dividerData.pContainerManager);
        if (panes.empty()) continue;
        count += 1 + static_cast<int>(panes.size());
        edges.push_back({divider, std::move(panes)});
    }
    archive << count;
    for (auto edge = edges.rbegin(); edge != edges.rend(); ++edge) {
        archive << 0;
        openmfc::detail::Virtual<2>(impl__Serialize_CPaneDivider__UEAAXAEAVCArchive___Z)(edge->divider, archive);
        for (auto pane = edge->panes.rbegin(); pane != edge->panes.rend(); ++pane) {
            const int id = ::GetDlgCtrlID((*pane)->m_hWnd);
            archive << 1 << id;
            if (id == -1) archive << TabbedPaneReference(**pane);
        }
    }

    std::vector<CPaneFrameWnd*> frames;
    for (void* value : state.miniFrames) {
        auto* frame = static_cast<CPaneFrameWnd*>(value);
        if (!frame || !frame->m_hWnd) continue;
        frame->RemoveNonValidPanes();
        if (frame->GetPane()) frames.push_back(frame);
    }
    archive << static_cast<int>(frames.size());
    for (auto* frame : frames) archive.WriteObject(frame);

    const auto hidden = AutoHideRecords(state);
    archive << static_cast<int>(hidden.size());
    for (const auto& record : hidden) {
        archive << record.id << record.alignment << record.visible;
        archive.Write(&record.bounds, sizeof(record.bounds));
        archive << record.first << record.last << record.active;
    }

    archive << static_cast<int>(state.hiddenMDITabbedBarCount);
    for (std::size_t index = 0; index < state.hiddenMDITabbedBarCount; ++index)
        archive << static_cast<UINT>(::GetDlgCtrlID(reinterpret_cast<HWND>(state.hiddenMDITabbedBars[index])));
}

void LoadDockingLayout(CDockingManager& manager, CArchive& archive) {
    auto& state = EnsureDockingState(&manager);
    auto* owner = state.parentFrame;
    if (!owner || !owner->m_hWnd) AfxThrowArchiveException(CArchiveException::generic, nullptr);
    auto draft = std::make_shared<DockingProfileArchive>();
    for (int count = ReadLayoutCount(archive); count > 0; --count) {
        UINT id = 0;
        archive >> id;
        CMFCBaseTabCtrl tabs;
        openmfc::detail::Virtual<2>(impl__Serialize_CMFCBaseTabCtrl__UEAAXAEAVCArchive___Z)(&tabs, archive);
        auto& loaded = EnsureTabCtrlState(&tabs);
        draft->tabs.push_back({id, std::move(*loaded.restoredTabs), loaded.restoredActiveTab});
    }
    for (int count = ReadLayoutCount(archive); count > 0; --count) {
        int kind = 0;
        archive >> kind;
        if (kind == 1) {
            // The native order also names the leaves. Loaded divider trees
            // already resolve these references through their membership list.
            int id = 0;
            archive >> id;
            if (id == -1) archive >> id;
            continue;
        }
        if (kind) AfxThrowArchiveException(CArchiveException::badFormat, nullptr);
        auto* type = static_cast<CRuntimeClass*>(impl__m_pSliderRTC_CPaneDivider__2PEAUCRuntimeClass__EA);
        if (!type) type = RUNTIME_CLASS(CPaneDivider);
        std::unique_ptr<CObject> object(type->CreateObject());
        if (!object || !object->IsKindOf(RUNTIME_CLASS(CPaneDivider)))
            AfxThrowArchiveException(CArchiveException::badClass, nullptr);
        std::unique_ptr<CPaneDivider> divider(static_cast<CPaneDivider*>(object.release()));
        impl__Init_CPaneDivider__QEAAXHPEAVCWnd___Z(divider.get(), TRUE, owner);
        openmfc::detail::Virtual<2>(impl__Serialize_CPaneDivider__UEAAXAEAVCArchive___Z)(divider.get(), archive);
        if (!divider->m_hWnd || !divider->m_dividerData.bDefaultDivider)
            AfxThrowArchiveException(CArchiveException::badFormat, nullptr);
        divider->SetPaneAlignment(divider->m_dwStyle & CBRS_ALIGN_ANY);
        divider->m_dividerData.destroyWithWindow = false;
        ::ShowWindow(divider->m_hWnd, SW_HIDE);
        draft->edges.push_back(std::move(divider));
    }
    std::reverse(draft->edges.begin(), draft->edges.end());

    ScopedValue parent(impl__m_pParentWndForSerialize_CPaneFrameWnd__1PEAVCFrameWnd__EA, static_cast<void*>(owner));
    for (int count = ReadLayoutCount(archive); count > 0; --count) {
        auto* frame = static_cast<CPaneFrameWnd*>(archive.ReadObject(RUNTIME_CLASS(CPaneFrameWnd)));
        if (!frame || !frame->m_hWnd ||
            std::any_of(draft->floating.begin(), draft->floating.end(), [frame](const auto& item) { return item.get() == frame; }))
            AfxThrowArchiveException(CArchiveException::badClass, nullptr);
        std::unique_ptr<CPaneFrameWnd> item(frame);
        auto& frames = state.miniFrames;
        frames.erase(std::remove(frames.begin(), frames.end(), frame), frames.end());
        draft->floating.push_back(std::move(item));
    }
    for (int count = ReadLayoutCount(archive); count > 0; --count) {
        DockingProfileArchive::AutoHidePane record{};
        archive >> record.id >> record.alignment >> record.visible;
        archive.EnsureRead(&record.bounds, sizeof(record.bounds));
        archive >> record.first >> record.last >> record.active;
        draft->autoHide.push_back(record);
    }
    for (int count = ReadLayoutCount(archive); count > 0; --count) {
        UINT id = 0;
        archive >> id;
        draft->hiddenMdi.push_back(id);
    }
    state.pendingLayout = std::move(draft);
}

LONG MeasureStoredEdge(const CPaneDivider& divider, RECT& remaining, HWND owner) {
    RECT sash{};
    if (!::GetWindowRect(divider.m_hWnd, &sash)) return 0;
    ::MapWindowPoints(nullptr, owner, reinterpret_cast<POINT*>(&sash), 2);
    LONG thickness = 0;
    switch (divider.GetPaneAlignment()) {
    case CBRS_ALIGN_LEFT:
        thickness = sash.left - remaining.left;
        remaining.left = sash.right;
        break;
    case CBRS_ALIGN_RIGHT:
        thickness = remaining.right - sash.right;
        remaining.right = sash.left;
        break;
    case CBRS_ALIGN_TOP:
        thickness = sash.top - remaining.top;
        remaining.top = sash.bottom;
        break;
    case CBRS_ALIGN_BOTTOM:
        thickness = remaining.bottom - sash.bottom;
        remaining.bottom = sash.top;
        break;
    }
    return (std::max)(thickness, 1L);
}

// Restoring moves pages out of the present tab groups, so these must not destroy them.
void KeepPagesOf(CBasePane* pane) {
    if (!pane || !pane->m_hWnd) return;
    auto* group = pane->IsKindOf(RUNTIME_CLASS(CBaseTabbedPane)) ? static_cast<CBaseTabbedPane*>(pane) :
        static_cast<CBaseTabbedPane*>(impl__GetParentTabbedPane_CBasePane__QEBAPEAVCBaseTabbedPane__XZ(pane));
    if (group && group->GetTabs()) group->GetTabs()->AutoDestroyWindow(FALSE);
}

void KeepRestoredPages(CDockingManager& manager, CBaseTabbedPane& restored) {
    const auto* state = restored.GetTabs() ? FindTabCtrlState(restored.GetTabs()) : nullptr;
    if (!state || !state->restoredTabs) return;
    for (const auto& tab : *state->restoredTabs) KeepPagesOf(LayoutPane(manager, tab.controlId));
}

bool RestoreDockedPane(CDockingManager& manager, CFrameWnd& owner, CPaneDivider& edge,
                       CDockablePane& pane, BOOL visible) {
    if (!pane.m_hWnd) return false;
    const HWND previous = ::GetParent(pane.m_hWnd);
    auto* group = static_cast<CBaseTabbedPane*>(impl__GetParentTabbedPane_CBasePane__QEBAPEAVCBaseTabbedPane__XZ(&pane));
    if (previous != owner.m_hWnd) {
        ::SetLastError(ERROR_SUCCESS);
        if (!::SetParent(pane.m_hWnd, owner.m_hWnd) && ::GetLastError() != ERROR_SUCCESS) return false;
    }
    if (group) group->RemovePane(&pane);
    auto* parent = static_cast<CWnd*>(CWnd::FromHandlePermanent(previous));
    openmfc::detail::AdoptTransferredPane(pane, owner, parent, &edge);
    if (pane.IsKindOf(RUNTIME_CLASS(CBaseTabbedPane))) {
        auto* tabs = static_cast<CBaseTabbedPane*>(&pane);
        KeepRestoredPages(manager, *tabs);
        openmfc::detail::Virtual<247>(impl__ApplyRestoredTabInfo_CBaseTabbedPane__UEAAXH_Z)(tabs, TRUE);
        if (!tabs->GetTabs() || !tabs->GetTabs()->GetTabsCount()) {
            edge.RemovePane(tabs);
            tabs->DestroyWindow();
            return false;
        }
    }
    if (visible) manager.ShowPane(&pane); else manager.HidePane(&pane);
    return true;
}

// The bars of the dock sites have loaded their side, row and place. When these
// differ from the present ones, all bars are docked again in their order.
void RestoreSiteBars(CDockingManager& manager, const DockingManagerState& state) {
    struct Place {
        CPane* bar;
        CDockSite* site;
        int row;
        RECT bounds;
    };
    std::vector<Place> places;
    bool moved = false;
    for (auto* pane : state.panes) {
        auto* bar = DockSiteBar(pane);
        if (!bar || !bar->m_bIsRestoredFromRegistry || bar->m_bRecentFloatingState || !bar->m_pParentDockBar) continue;
        const auto& recent = bar->m_recentDockInfo.m_layout;
        const auto site = std::find_if(state.dockSites.begin(), state.dockSites.end(), [&](const auto& entry) {
            return !entry.autoHide && entry.alignment == (recent.m_dwRecentAlignmentToFrame & CBRS_ALIGN_ANY);
        });
        if (site == state.dockSites.end()) continue;
        places.push_back({bar, site->site, recent.m_nRecentRowIndex, recent.m_recentSliderInfo.m_rectDockedRect});
        moved = moved || reinterpret_cast<CDockSite*>(bar->m_pParentDockBar) != site->site ||
            impl__FindRowIndex_CDockSite__QEAAHPEAVCDockingPanesRow___Z(site->site, bar->m_pDockBarRow) != recent.m_nRecentRowIndex;
    }
    if (!moved) return;
    std::stable_sort(places.begin(), places.end(), [](const Place& left, const Place& right) {
        return std::tie(left.row, left.bounds.left, left.bounds.top) < std::tie(right.row, right.bounds.left, right.bounds.top);
    });
    for (const auto& place : places) place.bar->UndockPane(TRUE);
    for (const auto& place : places) {
        auto& recent = place.bar->m_recentDockInfo.m_layout;
        recent.m_pRecentDockBar = place.site;
        recent.m_pRecentDockBarRow = nullptr;
        recent.m_nRecentRowIndex = place.row;
        recent.m_recentSliderInfo.m_rectDockedRect = place.bounds;
        place.bar->DockPane(place.site, nullptr, static_cast<AFX_DOCK_METHOD>(2) /* DM_DBL_CLICK */);
    }
}

void ApplyDockingLayout(CDockingManager& manager, DockingProfileArchive& restored) {
    auto& state = EnsureDockingState(&manager);
    auto* owner = state.parentFrame;
    if (!owner || !owner->m_hWnd) return;
    ScopedValue lockLayout(state.lockUpdate, true);
    ScopedValue restoring(impl__m_bRestoringDockState_CDockingManager__2HA, 0);
    for (const auto& record : AutoHideRecords(state)) {
        if (auto* pane = LayoutPane(manager, record.id); pane && pane->IsAutoHideMode())
            pane->SetAutoHideMode(FALSE, record.alignment, nullptr, FALSE);
    }
    for (auto* pane : state.panes) {
        if (!pane || !pane->m_hWnd) continue;
        const UINT id = PaneCommandID(pane);
        if (!id || id == UINT(-1)) continue;
        const auto saved = restored.visibility.find(id);
        pane->m_bRecentVisibleState = saved != restored.visibility.end() ? saved->second :
            (!state.hiddenPanes.count(pane) && (::GetWindowLongPtrW(pane->m_hWnd, GWL_STYLE) & WS_VISIBLE) != 0);
    }
    for (auto* pane : state.panes) KeepPagesOf(pane);
    impl__m_bRestoringDockState_CDockingManager__2HA = TRUE;

    auto previousEdges = std::exchange(state.edgePanes, {});
    RECT frameBounds{};
    ::GetClientRect(owner->m_hWnd, &frameBounds);
    state.fitFrameClient = state.fitFrameClient || !restored.edges.empty();
    auto remaining = DockedFrameBounds(state, frameBounds);
    for (auto& entry : restored.edges) {
        auto* edge = entry.get();
        if (!edge->m_hWnd) continue;
        const LONG thickness = MeasureStoredEdge(*edge, remaining, owner->m_hWnd);
        const auto panes = openmfc::detail::ContainerPanes(edge->m_dividerData.pContainerManager);
        bool added = false;
        for (auto* pane : panes) {
            const HWND window = pane->m_hWnd;
            const BOOL visible = pane->m_bRecentVisibleState;
            if (RestoreDockedPane(manager, *owner, *edge, *pane, visible)) added = true;
            else if (::IsWindow(window)) edge->RemovePane(pane);
        }
        if (added) {
            RegisterFrameEdgeDivider(manager, *edge, thickness, false, nullptr);
            edge->m_dividerData.destroyWithWindow = true;
            entry.release();
        }
    }
    for (auto& record : restored.tabs) {
        auto* pane = LayoutPane(manager, record.id);
        if (!pane || !pane->IsKindOf(RUNTIME_CLASS(CBaseTabbedPane))) continue;
        auto* group = static_cast<CBaseTabbedPane*>(pane);
        if (auto* tabs = group->GetTabs()) {
            auto& values = EnsureTabCtrlState(tabs);
            values.restoredTabs = std::move(record.tabs);
            values.restoredActiveTab = record.active;
            KeepRestoredPages(manager, *group);
            openmfc::detail::Virtual<247>(impl__ApplyRestoredTabInfo_CBaseTabbedPane__UEAAXH_Z)(group, TRUE);
        }
    }
    for (auto& item : restored.floating) {
        // From here on the frame goes away with its window. SetDockState destroys it when its pane is gone.
        auto* frame = item.release();
        const HWND window = frame->m_hWnd;
        frame->AutoDestroyWithWindow();
        if (frame->IsKindOf(CMultiPaneFrameWnd::GetThisClass()))
            openmfc::detail::Virtual<121>(impl__SetDockState_CMultiPaneFrameWnd__UEAAXPEAVCDockingManager___Z)(frame, &manager);
        else
            openmfc::detail::Virtual<121>(impl__SetDockState_CPaneFrameWnd__UEAAXPEAVCDockingManager___Z)(frame, &manager);
        if (CWnd::FromHandlePermanent(window)) impl__AddMiniFrame_CDockingManager__UEAAHPEAVCPaneFrameWnd___Z(&manager, frame);
    }
    RestoreSiteBars(manager, state);
    std::unordered_set<HWND> reservedEdges;
    for (auto* pane : state.panes) {
        if (!pane || !pane->IsKindOf(RUNTIME_CLASS(CPane))) continue;
        if (auto* edge = openmfc::detail::ReservedPaneDivider(*static_cast<CPane*>(pane)))
            reservedEdges.insert(edge->m_hWnd);
    }
    for (const auto& old : previousEdges) {
        auto* edge = static_cast<CPaneDivider*>(CWnd::FromHandlePermanent(old.divider));
        if (!edge) continue;
        for (auto* pane : openmfc::detail::ContainerPanes(edge->m_dividerData.pContainerManager)) {
            if (pane->IsKindOf(RUNTIME_CLASS(CBaseTabbedPane))) {
                auto* group = static_cast<CBaseTabbedPane*>(pane);
                if (group->GetTabs() && !group->GetTabs()->GetTabsCount()) group->DestroyWindow();
            }
        }
        if (reservedEdges.count(old.divider) ||
                !openmfc::detail::ContainerPanes(edge->m_dividerData.pContainerManager).empty())
            state.edgePanes.push_back(old);
        else
            edge->DestroyWindow();
    }
    CMFCAutoHideBar* groupBar = nullptr;
    for (const auto& record : restored.autoHide) {
        auto* pane = LayoutPane(manager, record.id);
        if (record.first) groupBar = nullptr;
        if (!pane || pane->IsAutoHideMode()) continue;
        if (auto* bar = pane->SetAutoHideMode(TRUE, record.alignment, groupBar, FALSE)) {
            bar->m_bFirstInGroup = record.first;
            bar->m_bLastInGroup = record.last;
            bar->m_bActiveInGroup = record.active;
            groupBar = record.last ? nullptr : bar;
            if (!::IsRectEmpty(&record.bounds) && !::IsRectEmpty(&frameBounds)) {
                const int width = static_cast<int>((std::min)(static_cast<long long>(record.bounds.right) - record.bounds.left,
                    static_cast<long long>(frameBounds.right)));
                const int height = static_cast<int>((std::min)(static_cast<long long>(record.bounds.bottom) - record.bounds.top,
                    static_cast<long long>(frameBounds.bottom)));
                ::SetWindowPos(pane->m_hWnd, nullptr, 0, 0, width, height,
                    SWP_NOACTIVATE | SWP_NOZORDER | SWP_NOMOVE);
            }
            if (record.visible) {
                auto* divider = static_cast<CPaneDivider*>(
                    impl__GetDefaultPaneDivider_CDockablePane__QEBAPEAVCPaneDivider__XZ(pane));
                impl__AlignAutoHidePane_CDockingManager__QEAAXPEAVCPaneDivider__H_Z(&manager, divider, TRUE);
                ::ShowWindow(pane->m_hWnd, SW_SHOWNOACTIVATE);
                if (divider) ::ShowWindow(divider->m_hWnd, SW_SHOWNOACTIVATE);
            }
        }
    }
    // The saved places leave room for the auto-hide buttons, which were not there when the edges were measured.
    RECT inner = frameBounds;
    TakeAutoHideSites(state, inner);
    for (const auto& [side, strip] : {std::pair<DWORD, LONG>{CBRS_ALIGN_LEFT, inner.left - frameBounds.left},
                                      {CBRS_ALIGN_TOP, inner.top - frameBounds.top},
                                      {CBRS_ALIGN_RIGHT, frameBounds.right - inner.right},
                                      {CBRS_ALIGN_BOTTOM, frameBounds.bottom - inner.bottom}}) {
        const auto first = std::find_if(state.edgePanes.begin(), state.edgePanes.end(), [side = side](const auto& edge) {
            auto* divider = static_cast<CPaneDivider*>(CWnd::FromHandlePermanent(edge.divider));
            return divider && divider->GetPaneAlignment() == side;
        });
        if (first != state.edgePanes.end() && first->thickness > strip) first->thickness -= strip;
    }
    for (auto* pane : state.panes) {
        if (!pane || !pane->m_hWnd || state.floatingPanes.count(pane) ||
                impl__GetParentTabbedPane_CBasePane__QEBAPEAVCBaseTabbedPane__XZ(pane)) continue;
        if (pane->IsKindOf(RUNTIME_CLASS(CDockablePane)) && static_cast<CDockablePane*>(pane)->IsAutoHideMode()) continue;
        const auto saved = restored.visibility.find(PaneCommandID(pane));
        if (saved == restored.visibility.end()) continue;
        if (saved->second) manager.ShowPane(pane); else manager.HidePane(pane);
        if (!DockedPaneDivider(pane))
            ::ShowWindow(pane->m_hWnd, saved->second ? SW_SHOWNOACTIVATE : SW_HIDE);
    }
    for (std::size_t i = 0; i < state.hiddenMDITabbedBarCount; ++i) {
        const HWND window = reinterpret_cast<HWND>(state.hiddenMDITabbedBars[i]);
        auto* pane = static_cast<CWnd*>(CWnd::FromHandlePermanent(window));
        if (pane && pane->IsKindOf(RUNTIME_CLASS(CDockablePane)))
            static_cast<CDockablePane*>(pane)->m_bIsMDITabbed = FALSE;
    }
    state.hiddenMDITabbedBarCount = 0;
    for (UINT id : restored.hiddenMdi) {
        if (auto* pane = LayoutPane(manager, id)) {
            if (pane->m_bIsMDITabbed) continue;
            manager.HidePane(pane);
            pane->m_bIsMDITabbed = TRUE;
            impl__AddHiddenMDITabbedBar_CDockingManager__QEAAXPEAVCDockablePane___Z(&manager, pane);
        }
    }
}
}

// Symbol: ?Serialize@CDockingManager@@UEAAXAEAVCArchive@@@Z
extern "C" void MS_ABI impl__Serialize_CDockingManager__UEAAXAEAVCArchive___Z(
    CDockingManager* manager, CArchive& archive) {
    if (manager) manager->CDockingManager::Serialize(archive);
}

void CDockingManager::Serialize(CArchive& archive) {
    if (archive.IsStoring()) StoreDockingLayout(EnsureDockingState(this), archive);
    else LoadDockingLayout(*this, archive);
}

// Symbol: ?SetAutohideZOrder@CDockingManager@@QEAAXPEAVCDockablePane@@@Z
extern "C" void MS_ABI impl__SetAutohideZOrder_CDockingManager__QEAAXPEAVCDockablePane___Z(
    CDockingManager*, CDockablePane* pane) {
    // The divider stays above its pane.
    const auto* divider = pane ? static_cast<CPaneDivider*>(
        impl__GetDefaultPaneDivider_CDockablePane__QEBAPEAVCPaneDivider__XZ(pane)) : nullptr;
    if (divider) ::SetWindowPos(pane->m_hWnd, divider->m_hWnd, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
}

// Symbol: ?SetDockingMode@CDockingManager@@SAXW4AFX_DOCK_TYPE@@W4AFX_SMARTDOCK_THEME@@@Z
extern "C" void MS_ABI impl__SetDockingMode_CDockingManager__SAXW4AFX_DOCK_TYPE__W4AFX_SMARTDOCK_THEME___Z(
    int dockingMode, int theme) {
    // Smart docking moves the pane at once unless the standard mode is asked for.
    constexpr int immediate = 1, standard = 2, smart = 0x80;   // DT_IMMEDIATE, DT_STANDARD, DT_SMART
    if ((dockingMode & smart) && !(dockingMode & standard)) dockingMode |= immediate;
    impl__m_dockModeGlobal_CDockingManager__1W4AFX_DOCK_TYPE__A = static_cast<std::uint32_t>(dockingMode);
    openmfc::docking_state::DockingSmartTheme() = theme;
}

// Symbol: ?SetPrintPreviewMode@CDockingManager@@QEAAXHPEAUCPrintPreviewState@@@Z
extern "C" void MS_ABI impl__SetPrintPreviewMode_CDockingManager__QEAAXHPEAUCPrintPreviewState___Z(
    CDockingManager* manager, int preview, CPrintPreviewState*) {
    if (!manager) return;
    auto& state = EnsureDockingState(manager);
    if (state.printPreviewMode == (preview != FALSE)) return;
    state.printPreviewMode = preview != FALSE;
    PublishState(manager);
    if (preview) {
        state.printPreviewHiddenBars.clear();
        const auto frames = state.miniFrames;
        for (void* value : frames) {
            const auto* frame = static_cast<const CWnd*>(value);
            if (!frame || !::IsWindowVisible(frame->m_hWnd)) continue;
            state.printPreviewHiddenBars.push_back(frame->m_hWnd);
            ::ShowWindow(frame->m_hWnd, SW_HIDE);
        }
        HidePanesForPreview(state, PanesOutsideSites(state));
    } else {
        for (HWND window : std::exchange(state.printPreviewHiddenBars, {})) {
            auto* object = static_cast<CWnd*>(CWnd::FromHandlePermanent(window));
            if (object && object->IsKindOf(RUNTIME_CLASS(CBasePane))) SetPreviewPaneVisibility(static_cast<CBasePane*>(object), TRUE);
            else if (object) ::ShowWindow(window, SW_SHOWNOACTIVATE);
        }
    }
    manager->RecalcLayout();   // hides the dock sites or brings them back
}

// Symbol: ?SetSmartDockingParams@CDockingManager@@SAXAEAVCSmartDockingInfo@@@Z
extern "C" void MS_ABI impl__SetSmartDockingParams_CDockingManager__SAXAEAVCSmartDockingInfo___Z(
    void* pParams) {
    if (!pParams) return;
    impl__CopyTo_CSmartDockingInfo__QEAAXAEAV1__Z(pParams, &impl__m_SDParams_CDockingManager__1VCSmartDockingInfo__A);
    impl__m_bSDParamsModified_CDockingManager__1HA = TRUE;
}

// Symbol: ?ShowDelayShowMiniFrames@CDockingManager@@UEAAXH@Z
extern "C" void MS_ABI impl__ShowDelayShowMiniFrames_CDockingManager__UEAAXH_Z(
    CDockingManager* manager, int show) {
    const auto* state = FindDockingState(manager);
    if (!state) return;
    const auto frames = state->miniFrames;
    for (void* frame : frames)
        if (frame) openmfc::detail::ApplyDelayedMiniFrameVisibility(*static_cast<CPaneFrameWnd*>(frame), show);
}

// Symbol: ?ShowPanes@CDockingManager@@UEAAHH@Z
extern "C" int MS_ABI impl__ShowPanes_CDockingManager__UEAAHH_Z(CDockingManager* manager, int show) {
    // Panes with CBRS_HIDE_INPLACE make room for an active embedded object.
    if (!manager) return FALSE;
    auto& state = EnsureDockingState(manager);
    if (state.showPanesMode == !show) return FALSE;
    state.showPanesMode = !show;
    PublishState(manager);
    std::vector<HWND> windows;
    if (show) {
        windows = std::exchange(state.panesHiddenForInPlace, {});
    } else {
        for (auto* pane : state.panes)
            if (pane && pane->m_hWnd && (pane->GetPaneStyle() & CBRS_HIDE_INPLACE) && HasVisibleStyle(pane->m_hWnd)) windows.push_back(pane->m_hWnd);
        state.panesHiddenForInPlace = windows;
    }
    for (HWND window : windows) {
        auto* pane = static_cast<CWnd*>(CWnd::FromHandlePermanent(window));
        if (pane && pane->IsKindOf(RUNTIME_CLASS(CBasePane))) static_cast<CBasePane*>(pane)->ShowPane(show, TRUE, FALSE);
    }
    manager->AdjustDockingLayout(nullptr);
    return FALSE;
}
