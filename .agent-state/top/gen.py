import re,sys
W='/tmp/claude-0/-home-user-openmfc/7f9baf88-242c-5d11-b3f0-13853e1c96f6/scratchpad/ag/3/'
out=r'''#define OPENMFC_APPCORE_IMPL

#include "detail/PaneContainers.h"
#include "detail/PaneContainerLayout.h"
#include "detail/MultiPaneFrameSupport.h"
#include "detail/ClassTables.h"

#include <cstring>
#include <optional>
#include <unordered_map>
#include <utility>
#include <vector>

using openmfc::detail::S_CPaneContainer;

extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CDockablePane__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CBaseTabbedPane__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CPaneFrameWnd__SAPEAUCRuntimeClass__XZ();

extern "C" void MS_ABI impl__SetResizeMode_CDockablePane__QEAAXH_Z(CDockablePane*, int resize);
extern "C" void MS_ABI impl__SetDefaultPaneDivider_CDockablePane__QEAAXPEAUHWND_____Z(CDockablePane*, HWND divider);
extern "C" void MS_ABI impl__SaveListOfRecentPanes_CRecentDockSiteInfo__QEAAXAEAV__CList_PEAUHWND____PEAU1___H_Z(
    CRecentDockSiteInfo*, CList<HWND, HWND>& panes, int forDivider);

extern "C" void* MS_ABI impl___0CPaneContainer__QEAA_PEAVCPaneContainerManager__PEAVCDockablePane__1PEAVCPaneDivider___Z(
    CPaneContainer*, CPaneContainerManager* manager, CDockablePane* left, CDockablePane* right, CPaneDivider* divider);
extern "C" CDockablePane* MS_ABI impl__AddPane_CPaneContainer__QEAAPEAVCDockablePane__PEAV2__Z(CPaneContainer*, CDockablePane* pane);
extern "C" void MS_ABI impl__AddRef_CPaneContainer__QEAAXXZ(CPaneContainer*);
extern "C" unsigned long MS_ABI impl__Release_CPaneContainer__QEAAKXZ(CPaneContainer*);
extern "C" void MS_ABI impl__CalculateRecentSize_CPaneContainer__QEAAXXZ(CPaneContainer*);
extern "C" void MS_ABI impl__CheckPaneDividerVisibility_CPaneContainer__QEAAXXZ(CPaneContainer*);
extern "C" CPaneContainer* MS_ABI impl__FindSubPaneContainer_CPaneContainer__QEAAPEAV1_PEBVCObject__W4BC_FIND_CRITERIA_1__Z(
    CPaneContainer*, const CObject* object, CPaneContainer::BC_FIND_CRITERIA criterion);
extern "C" CDockablePane* MS_ABI impl__FindTabbedPane_CPaneContainer__QEAAPEAVCDockablePane__I_Z(CPaneContainer*, UINT id);
extern "C" int MS_ABI impl__GetNodeCount_CPaneContainer__QEBAHXZ(const CPaneContainer*);
extern "C" int MS_ABI impl__GetTotalReferenceCount_CPaneContainer__QEBAHXZ(const CPaneContainer*);
extern "C" int MS_ABI impl__IsVisible_CPaneContainer__QEBAHXZ(const CPaneContainer*);
extern "C" CDockablePane* MS_ABI impl__LoadTabbedPane_CPaneContainer__IEAAPEAVCDockablePane__AEAVCArchive__AEAV__CList_II___Z(
    CPaneContainer*, CArchive& archive, CList<UINT, UINT>& siblingIds);
extern "C" void MS_ABI impl__SaveTabbedPane_CPaneContainer__IEAAXAEAVCArchive__PEAVCDockablePane___Z(
    CPaneContainer*, CArchive& archive, CDockablePane* pane);
extern "C" void MS_ABI impl__ReleaseEmptyPaneContainer_CPaneContainer__QEAAXXZ(CPaneContainer*);
extern "C" void MS_ABI impl__RemoveNonValidPanes_CPaneContainer__QEAAXXZ(CPaneContainer*);
extern "C" void MS_ABI impl__SetPane_CPaneContainer__QEAAXPEAVCDockablePane__H_Z(CPaneContainer*, CDockablePane* pane, int left);
extern "C" void MS_ABI impl__SetPaneContainer_CPaneContainer__QEAAXPEAV1_H_Z(CPaneContainer*, CPaneContainer* child, int left);
extern "C" void MS_ABI impl__SetPaneContainerManager_CPaneContainer__IEAAXPEAVCPaneContainerManager__H_Z(
    CPaneContainer*, CPaneContainerManager* manager, int deep);
extern "C" int MS_ABI impl__SetUpByID_CPaneContainer__QEAAHIPEAVCDockablePane___Z(CPaneContainer*, UINT id, CDockablePane* pane);

extern "C" void MS_ABI impl__Init_CPaneDivider__QEAAXHPEAVCWnd___Z(void*, int isDefault, CWnd* parent);
extern "C" int impl__m_nDefaultWidth_CPaneDivider__2HA;
extern "C" void* impl__m_pSliderRTC_CPaneDivider__2PEAUCRuntimeClass__EA;

extern "C" void MS_ABI impl__AddPanesToList_CPaneContainerManager__QEAAXPEAVCObList__0_Z(void*, void* panes, void* dividers);
extern "C" int MS_ABI impl__AddPaneAndPaneContainer_CPaneContainerManager__IEAAHPEAVCDockablePane__PEAVCPaneContainer__K_Z(
    void*, void* original, void* container, DWORD alignment);
extern "C" int MS_ABI impl__AddPaneAndPaneDivider_CPaneContainerManager__IEAAHPEAVCDockablePane__0PEAU__POSITION__K_Z(
    void*, void* original, void* added, void* position, unsigned long alignment);
extern "C" void MS_ABI impl__CalcRects_CPaneContainerManager__QEAAXAEAVCRect__00AEAKKVCSize__2_Z(
    void*, RECT* original, RECT* inserted, RECT* divider, unsigned long* style, unsigned long alignment,
    unsigned long long minimumOriginal, unsigned long long minimumInserted);
extern "C" void* MS_ABI impl__CreatePaneDivider_CPaneContainerManager__IEAAPEAVCPaneDivider__VCRect__KH_Z(
    void*, const RECT* bounds, unsigned long style, int id);
extern "C" void MS_ABI impl__NotifyPaneDivider_CPaneContainerManager__QEAAXXZ(void*);
extern "C" int MS_ABI impl__CheckAndRemoveNonValidPane_CPaneContainerManager__QEAAHPEAVCWnd___Z(void*, void*);
extern "C" void MS_ABI impl__ReleaseEmptyPaneContainers_CPaneContainerManager__QEAAXXZ(void*);

static_assert(sizeof(CPaneContainer) == sizeof(S_CPaneContainer), "two views of the same object");

namespace {
constexpr int createNewId = -1;

CPaneContainerManager& Manager(void* object) { return *static_cast<CPaneContainerManager*>(object); }
const CPaneContainerManager& Manager(const void* object) { return *static_cast<const CPaneContainerManager*>(object); }

CPaneContainer& Container(S_CPaneContainer& container) { return reinterpret_cast<CPaneContainer&>(container); }
S_CPaneContainer* Layout(CPaneContainer* container) { return reinterpret_cast<S_CPaneContainer*>(container); }

// HDWP is an untyped pointer behind the exported signatures.
HDWP& Positions(void** hdwp) {
    static_assert(sizeof(HDWP) == sizeof(void*));
    thread_local HDWP none;
    if (!hdwp) none = nullptr;
    return hdwp ? *reinterpret_cast<HDWP*>(hdwp) : none;
}

template<class To, class From> To BitCast(const From& value) {
    static_assert(sizeof(To) == sizeof(From));
    To result;
    std::memcpy(static_cast<void*>(&result), &value, sizeof(result));
    return result;
}

bool HasVisibleStyle(const CWnd* window) {
    return window && (::GetWindowLongPtrW(window->m_hWnd, GWL_STYLE) & WS_VISIBLE) != 0;
}

bool IsDockable(const CObject* pane) {
    return pane && pane->IsKindOf(impl__GetThisClass_CDockablePane__SAPEAUCRuntimeClass__XZ());
}

bool IsTabbedPane(const CObject* pane) {
    return pane && pane->IsKindOf(impl__GetThisClass_CBaseTabbedPane__SAPEAUCRuntimeClass__XZ());
}

CPaneFrameWnd* MiniFrame(CWnd* window) {
    return window && window->IsKindOf(impl__GetThisClass_CPaneFrameWnd__SAPEAUCRuntimeClass__XZ())
        ? static_cast<CPaneFrameWnd*>(window) : nullptr;
}

// The objects of a list at this moment. A function of the program may change
// the list while the caller goes through it.
template<class Window> std::vector<Window*> Items(const CObList& list) {
    std::vector<Window*> items;
    items.reserve(list.GetCount());
    for (auto position = list.GetHeadPosition(); position != CObList::POSITION(nullptr);)
        if (auto* item = list.GetNext(position)) items.push_back(static_cast<Window*>(item));
    return items;
}

std::vector<CDockablePane*> Panes(const CPaneContainerManager& manager) {
    return Items<CDockablePane>(manager.m_lstControlBars);
}

bool RemoveItem(CObList& list, CObject* item) {
    const auto position = list.Find(item);
    if (position == CObList::POSITION(nullptr)) return false;
    list.RemoveAt(position);
    return true;
}

CPaneContainer* FindContainer(const CPaneContainerManager& manager, const CObject* object,
                              CPaneContainer::BC_FIND_CRITERIA criterion) {
    if (!object) AfxThrowInvalidArgException();
    return manager.m_pRootContainer
        ? impl__FindSubPaneContainer_CPaneContainer__QEAAPEAV1_PEBVCObject__W4BC_FIND_CRITERIA_1__Z(
              manager.m_pRootContainer, object, criterion)
        : nullptr;
}

CRect ToDockSite(const CPaneContainerManager& manager, CRect rect) {
    if (manager.m_pDockSite) ::MapWindowPoints(nullptr, manager.m_pDockSite->m_hWnd, reinterpret_cast<POINT*>(&rect), 2);
    return rect;
}

CRect WindowRect(const CWnd& window) {
    CRect rect(0, 0, 0, 0);
    ::GetWindowRect(window.m_hWnd, &rect);
    return rect;
}

bool IsVerticalEdge(DWORD alignment) { return alignment == CBRS_ALIGN_LEFT || alignment == CBRS_ALIGN_RIGHT; }
bool IsLeadingEdge(DWORD alignment) { return alignment == CBRS_ALIGN_LEFT || alignment == CBRS_ALIGN_TOP; }

CPaneDivider* NewDivider(CPaneContainerManager& manager) {
    auto* type = static_cast<CRuntimeClass*>(impl__m_pSliderRTC_CPaneDivider__2PEAUCRuntimeClass__EA);
    auto* divider = type ? static_cast<CPaneDivider*>(type->CreateObject()) : new CPaneDivider;
    if (!divider) AfxThrowMemoryException();
    impl__Init_CPaneDivider__QEAAXHPEAVCWnd___Z(divider, FALSE, manager.m_pDockSite);
    divider->m_dividerData.pContainerManager = &manager;
    divider->m_dividerData.destroyWithWindow = true;
    return divider;
}

void DestroyDivider(CPaneDivider* divider) {
    if (!divider) return;
    if (divider->m_hWnd) divider->DestroyWindow();
    else delete divider;
}

void DeleteContainer(CPaneContainer* container) {
    if (!container) return;
    if (container->m_dwRefCount <= 0) {
        delete container;
        return;
    }
    // A pane still remembers it as its recent place. Keep the object, but
    // without a connection to this tree.
    openmfc::detail::CleanUpPaneContainer(*Layout(container));
    container->m_pBarLeftTop = container->m_pBarRightBottom = nullptr;
    container->m_pParentContainer = nullptr;
    container->m_pContainerManager = nullptr;
    container->m_bDisposed = TRUE;
}

// Places that panes have left for a floating frame, an auto-hide bar or an
// MDI tab. The reference keeps the container in the tree until they return.
class ReservedPlaces {
public:
    static ReservedPlaces& Instance() {
        static ReservedPlaces places;
        return places;
    }

    void Set(CPane& pane, CPaneContainer& container) {
        impl__AddRef_CPaneContainer__QEAAXXZ(&container);
        CPaneContainer* previous = nullptr;
        {
            std::lock_guard<std::mutex> lock(mutex_);
            previous = std::exchange(places_[&pane], &container);
        }
        if (previous) impl__Release_CPaneContainer__QEAAKXZ(previous);
    }

    // The container if it still is part of a tree.
    CPaneContainer* Get(CPane& pane) {
        std::lock_guard<std::mutex> lock(mutex_);
        const auto found = places_.find(&pane);
        return found != places_.end() && !found->second->m_bDisposed ? found->second : nullptr;
    }

    void Remove(CPane& pane) {
        CPaneContainer* container = nullptr;
        {
            std::lock_guard<std::mutex> lock(mutex_);
            const auto found = places_.find(&pane);
            if (found == places_.end()) return;
            container = found->second;
            places_.erase(found);
        }
        impl__Release_CPaneContainer__QEAAKXZ(container);
    }

    void Move(CPane& from, CPane& to) {
        std::lock_guard<std::mutex> lock(mutex_);
        auto place = places_.extract(&from);
        if (place.empty()) return;
        place.key() = &to;
        places_.insert(std::move(place));
    }

private:
    std::mutex mutex_;
    std::unordered_map<CPane*, CPaneContainer*> places_;
};
}

CPaneContainer* openmfc::detail::NewPaneContainer(CPaneContainerManager& manager, CPaneContainer* parent) {
    CPaneContainer* container;
    if (manager.m_pContainerRTC) {
        container = static_cast<CPaneContainer*>(manager.m_pContainerRTC->CreateObject());
        if (!container) AfxThrowMemoryException();
        container->m_pContainerManager = &manager;
    } else {
        container = static_cast<CPaneContainer*>(::operator new(sizeof(CPaneContainer)));
        impl___0CPaneContainer__QEAA_PEAVCPaneContainerManager__PEAVCDockablePane__1PEAVCPaneDivider___Z(
            container, &manager, nullptr, nullptr, nullptr);
    }
    container->m_pParentContainer = parent;
    return container;
}

// Part of CPaneContainer that this file provides.

void openmfc::detail::CleanUpPaneContainer(S_CPaneContainer& object) {
    auto& container = Container(object);
    for (auto* child : {&CPaneContainer::m_pLeftContainer, &CPaneContainer::m_pRightContainer}) {
        if (!(container.*child)) continue;
        CleanUpPaneContainer(*Layout(container.*child));
        DeleteContainer(std::exchange(container.*child, nullptr));
    }
    DestroyDivider(std::exchange(container.m_pSlider, nullptr));
}

void openmfc::detail::DestroyPaneContainerState(S_CPaneContainer& object) {
    auto& container = Container(object);
    CleanUpPaneContainer(object);
    container.m_lstSavedSiblingBarIDsLeft.RemoveAll();
    container.m_lstSavedSiblingBarIDsRight.RemoveAll();
}

void openmfc::detail::SetContainerLeaf(S_CPaneContainer& object, bool leading, void* pane) {
    auto& container = Container(object);
    (leading ? container.m_pBarLeftTop : container.m_pBarRightBottom) = static_cast<CDockablePane*>(pane);
}

// The visible panes and dividers move to the copy. The source keeps the hidden
// ones and remembers where its divider was.
S_CPaneContainer* openmfc::detail::CopyVisiblePaneContainer(S_CPaneContainer& object, S_CPaneContainer* parent) {
    auto& source = Container(object);
    if (!source.m_pContainerManager) return nullptr;
    auto* copy = NewPaneContainer(*source.m_pContainerManager, reinterpret_cast<CPaneContainer*>(parent));

    if (HasVisibleStyle(source.m_pBarLeftTop)) copy->m_pBarLeftTop = std::exchange(source.m_pBarLeftTop, nullptr);
    if (source.m_pLeftContainer) copy->m_pLeftContainer = source.m_pLeftContainer->Copy(copy);
    if (HasVisibleStyle(source.m_pBarRightBottom)) copy->m_pBarRightBottom = std::exchange(source.m_pBarRightBottom, nullptr);
    if (source.m_pRightContainer) copy->m_pRightContainer = source.m_pRightContainer->Copy(copy);

    if (HasVisibleStyle(source.m_pSlider)) {
        source.m_dwRecentSliderStyle = source.m_pSlider->m_dividerData.dwDividerStyle;
        source.m_bIsRecentSliderHorz = source.m_pSlider->IsHorizontal();
        ::GetClientRect(source.m_pSlider->m_hWnd, &source.m_rectRecentSlider);
        copy->m_pSlider = std::exchange(source.m_pSlider, nullptr);
    }
    return Layout(copy);
}

// Archive format: both pane IDs (or a marker and the tab group), the ID and
// the state of the divider, then for each half whether a container follows.
void openmfc::detail::SerializePaneContainer(S_CPaneContainer& object, CArchive& archive) {
    auto& container = Container(object);
    constexpr int tabbedMarker = -1;
    struct Half {
        CDockablePane*& pane;
        CPaneContainer*& child;
        UINT& savedId;
        CList<UINT, UINT>& siblingIds;
    } halves[] = {
        {container.m_pBarLeftTop, container.m_pLeftContainer, container.m_nSavedLeftBarID, container.m_lstSavedSiblingBarIDsLeft},
        {container.m_pBarRightBottom, container.m_pRightContainer, container.m_nSavedRightBarID, container.m_lstSavedSiblingBarIDsRight},
    };

    if (archive.IsStoring()) {
        for (auto& half : halves) {
            if (IsTabbedPane(half.pane))
                impl__SaveTabbedPane_CPaneContainer__IEAAXAEAVCArchive__PEAVCDockablePane___Z(&container, archive, half.pane);
            else
                archive << (half.pane ? ::GetDlgCtrlID(half.pane->m_hWnd) : 0);
        }
        archive << (container.m_pSlider ? static_cast<int>(container.m_pSlider->m_dividerData.nID) : 0);
        if (container.m_pSlider) container.m_pSlider->Serialize(archive);
        for (auto& half : halves) {
            archive << (half.child ? 1 : 0);
            if (half.child) half.child->Serialize(archive);
        }
        return;
    }

    auto* manager = container.m_pContainerManager;
    if (!manager || !manager->m_pDockSite) AfxThrowArchiveException(CArchiveException::genericException, nullptr);
    for (auto& half : halves) {
        int id = 0;
        archive >> id;
        half.savedId = static_cast<UINT>(id);
        half.pane = id == tabbedMarker
            ? impl__LoadTabbedPane_CPaneContainer__IEAAPEAVCDockablePane__AEAVCArchive__AEAV__CList_II___Z(&container, archive, half.siblingIds)
            : nullptr;
        half.child = nullptr;
    }
    int dividerId = 0;
    archive >> dividerId;
    container.m_nSavedSliderID = static_cast<UINT>(dividerId);
    container.m_pSlider = nullptr;
    if (dividerId) {
        std::unique_ptr<CPaneDivider> divider(NewDivider(*manager));
        LoadSplitPaneDivider(*divider, archive, *manager->m_pDockSite, static_cast<UINT>(dividerId));
        divider->m_dividerData.pContainerManager = manager;
        divider->m_dividerData.destroyWithWindow = true;
        manager->m_lstSliders.AddTail(divider.get());
        container.m_pSlider = divider.release();
    }
    for (auto& half : halves) {
        int exists = 0;
        archive >> exists;
        if (!exists) continue;
        half.child = NewPaneContainer(*manager, &container);
        half.child->Serialize(archive);
    }
}

// The rest of the library reaches the trees through these functions.

bool openmfc::detail::ReserveDividerPane(CPaneDivider& divider, CDockablePane& pane, const RECT&) {
    auto* object = divider.m_dividerData.pContainerManager;
    if (!object || !pane.m_hWnd) return false;
    BOOL left = FALSE;
    auto* container = Manager(object).FindPaneContainer(&pane, left);
    if (!container) return false;
    ReservedPlaces::Instance().Set(pane, *container);
    return Manager(object).RemovePaneFromPaneContainer(&pane) != FALSE;
}

CPaneDivider* openmfc::detail::ReservedPaneDivider(CPane& pane) {
    auto* container = ReservedPlaces::Instance().Get(pane);
    return container && container->m_pContainerManager ? container->m_pContainerManager->m_pDefaultSlider : nullptr;
}

void openmfc::detail::ForgetDividerPane(CPane& pane) { ReservedPlaces::Instance().Remove(pane); }

void openmfc::detail::TransferDividerPane(CPane& previous, CPane& replacement) {
    ReservedPlaces::Instance().Move(previous, replacement);
}

CWnd* openmfc::detail::PaneContainerDockSite(const void* manager) {
    return manager ? Manager(manager).m_pDockSite : nullptr;
}

std::vector<CDockablePane*> openmfc::detail::ContainerPanes(const void* manager) {
    return manager ? Panes(Manager(manager)) : std::vector<CDockablePane*>{};
}

bool openmfc::detail::ContainerHasPane(const void* manager, const CDockablePane* pane) {
    return manager && pane &&
        Manager(manager).m_lstControlBars.Find(const_cast<CDockablePane*>(pane)) != CObList::POSITION(nullptr);
}

bool openmfc::detail::DetachContainerPane(void* manager, CDockablePane& pane) {
    return ContainerHasPane(manager, &pane) && Manager(manager).RemovePaneFromPaneContainer(&pane);
}

void openmfc::detail::AttachDividerPane(CPaneDivider* divider, CDockablePane* pane) {
    if (!divider || !pane || !divider->m_dividerData.pContainerManager) return;
    auto& manager = Manager(divider->m_dividerData.pContainerManager);
    if (ContainerHasPane(&manager, pane)) return;
    auto* reserved = ReservedPlaces::Instance().Get(*pane);
    if (reserved && reserved->m_pContainerManager == &manager) {
        manager.AddPaneToRecentPaneContainer(pane, reserved);
        return;
    }
    const auto panes = Panes(manager);
    if (panes.empty()) manager.AddPane(pane);
    else manager.InsertPane(pane, panes.back(), divider->IsHorizontal() ? CBRS_ALIGN_RIGHT : CBRS_ALIGN_BOTTOM, nullptr, DM_UNKNOWN);
}

bool openmfc::detail::MovePaneDivider(CPaneDivider& divider, int offset, void** hdwp) {
    auto* manager = divider.m_dividerData.pContainerManager;
    if (!manager) return false;
    Manager(manager).OnPaneDividerMove(&divider, 0, offset, Positions(hdwp));
    return true;
}

void openmfc::detail::ResizeDividerPanes(CPaneDivider* divider, const RECT& bounds) {
    if (!divider || !divider->m_dividerData.pContainerManager) return;
    HDWP positions = nullptr;
    Manager(divider->m_dividerData.pContainerManager).ResizePaneContainers(CRect(bounds), positions);
}

bool openmfc::detail::DividerHasVisiblePanes(const CPaneDivider* divider) {
    return divider && divider->m_dividerData.pContainerManager &&
        Manager(divider->m_dividerData.pContainerManager).IsRootPaneContainerVisible();
}

void openmfc::detail::RefreshDividerPanes(CPaneDivider* divider) {
    if (!DividerHasVisiblePanes(divider)) return;
    const auto& manager = Manager(divider->m_dividerData.pContainerManager);
    CRect bounds(0, 0, 0, 0);
    manager.GetWindowRect(bounds);
    if (!::IsRectEmpty(&bounds)) ResizeDividerPanes(divider, ToDockSite(manager, bounds));
}

CDockablePane* openmfc::detail::MergeContainerTabs(CDockablePane& target, void* source) {
    CDockablePane* group = nullptr;
    if (!source) return nullptr;
    for (auto* pane : Panes(Manager(source)))
        if (HasVisibleStyle(pane)) pane->AttachToTabWnd(group ? group : &target, DM_MOUSE, TRUE, &group);
    return group;
}

namespace {
// Windows on their way to another dock site. They wait outside of its client
// area until the new tree gives them a position.
void MoveToDockSite(CPaneContainerManager& manager, const std::vector<CDockablePane*>& panes,
                    const std::vector<CPaneDivider*>& dividers) {
    auto* site = manager.m_pDockSite;
    CGlobalUtils utils;
    const bool registered = site && utils.GetDockingManager(site);
    for (auto* pane : panes) {
        const CRect bounds = WindowRect(*pane);
        auto* previous = static_cast<CWnd*>(CWnd::FromHandlePermanent(::GetParent(pane->m_hWnd)));
        pane->SetWindowPos(nullptr, bounds.left - bounds.right, bounds.top - bounds.bottom, 100, 100,
            SWP_NOZORDER | SWP_NOSIZE | SWP_NOACTIVATE, nullptr);
        if (!site) continue;
        ::SetParent(pane->m_hWnd, site->m_hWnd);
        if (registered && previous != site)
            openmfc::detail::AdoptTransferredPane(*pane, *site, previous, manager.m_pDefaultSlider);
    }
    for (auto* divider : dividers) {
        if (site) ::SetParent(divider->m_hWnd, site->m_hWnd);
        divider->m_dividerData.pContainerManager = &manager;
    }
}

struct TransferredTree {
    CPaneContainer* container = nullptr;
    std::vector<CDockablePane*> panes;
    std::vector<CPaneDivider*> dividers;
};

// The visible part of a copied tree, or the whole tree of the other manager.
TransferredTree TakeTree(CPaneContainerManager& destination, CPaneContainerManager& source, bool copy) {
    TransferredTree tree;
    if (!source.m_pRootContainer) return tree;
    CObList panes, dividers;
    impl__AddPanesToList_CPaneContainerManager__QEAAXPEAVCObList__0_Z(&source, &panes, &dividers);
    tree.panes = Items<CDockablePane>(panes);
    tree.dividers = Items<CPaneDivider>(dividers);
    if (copy) {
        tree.container = source.m_pRootContainer->Copy(destination.m_pRootContainer);
        for (auto* pane : tree.panes) RemoveItem(source.m_lstControlBars, pane);
        for (auto* divider : tree.dividers) RemoveItem(source.m_lstSliders, divider);
    } else {
        tree.container = source.m_pRootContainer;
        source.m_bDestroyRootContainer = FALSE;
    }
    MoveToDockSite(destination, tree.panes, tree.dividers);
    impl__SetPaneContainerManager_CPaneContainer__IEAAXPEAVCPaneContainerManager__H_Z(tree.container, &destination, TRUE);
    return tree;
}

void FinishTransfer(CPaneContainerManager& manager, const TransferredTree& tree) {
    for (auto* divider : tree.dividers) manager.m_lstSliders.AddTail(divider);
    for (auto* pane : Panes(manager)) pane->EnableGripper(TRUE);
    impl__CalculateRecentSize_CPaneContainer__QEAAXXZ(manager.m_pRootContainer);
    impl__CheckPaneDividerVisibility_CPaneContainer__QEAAXXZ(manager.m_pRootContainer);
}

// The new container takes the place of the pane in the tree.
bool SplitPane(CPaneContainerManager& manager, CDockablePane* target, CPaneContainer& split) {
    for (const bool left : {true, false}) {
        auto* owner = FindContainer(manager, target,
            left ? CPaneContainer::BC_FIND_BY_LEFT_BAR : CPaneContainer::BC_FIND_BY_RIGHT_BAR);
        if (!owner || owner == &split) continue;
        impl__SetPane_CPaneContainer__QEAAXPEAVCDockablePane__H_Z(owner, nullptr, left);
        impl__SetPaneContainer_CPaneContainer__QEAAXPEAV1_H_Z(owner, &split, left);
        return true;
    }
    return false;
}

void CalcSplit(CPaneContainerManager& manager, CRect& original, CRect& inserted, CRect& divider, DWORD& style,
               DWORD alignment, CSize minimumOriginal, CSize minimumInserted) {
    impl__CalcRects_CPaneContainerManager__QEAAXAEAVCRect__00AEAKKVCSize__2_Z(&manager, &original, &inserted, &divider,
        &style, alignment, BitCast<unsigned long long>(static_cast<const SIZE&>(minimumOriginal)),
        BitCast<unsigned long long>(static_cast<const SIZE&>(minimumInserted)));
}

CPaneDivider* MakeDivider(CPaneContainerManager& manager, const CRect& bounds, DWORD style) {
    return static_cast<CPaneDivider*>(impl__CreatePaneDivider_CPaneContainerManager__IEAAPEAVCPaneDivider__VCRect__KH_Z(
        &manager, &bounds, style, createNewId));
}

void MovePaneTo(CDockablePane& pane, const CRect& bounds) {
    pane.SetWindowPos(nullptr, bounds.left, bounds.top, bounds.Width(), bounds.Height(), SWP_NOZORDER | SWP_NOACTIVATE, nullptr);
}

// The rectangle of the whole tree after a drag of the divider at the edge of
// the frame. It does not become smaller than the panes allow.
CRect ResizeAtEdge(CRect bounds, DWORD alignment, int offset, CSize minimum) {
    switch (alignment & CBRS_ALIGN_ANY) {
    case CBRS_ALIGN_LEFT: bounds.right = (std::max)(bounds.right + offset, bounds.left + minimum.cx); break;
    case CBRS_ALIGN_TOP: bounds.bottom = (std::max)(bounds.bottom + offset, bounds.top + minimum.cy); break;
    case CBRS_ALIGN_RIGHT: bounds.left = (std::min)(bounds.left + offset, bounds.right - minimum.cx); break;
    case CBRS_ALIGN_BOTTOM: bounds.top = (std::min)(bounds.top + offset, bounds.bottom - minimum.cy); break;
    }
    return bounds;
}

int FirstTabId(CDockablePane* pane) {
    auto* tabs = static_cast<CBaseTabbedPane*>(pane)->GetTabs();
    auto* first = tabs && tabs->GetTabsNum() > 0 ? tabs->GetTabWnd(0) : nullptr;
    if (IsTabbedPane(first)) return FirstTabId(static_cast<CDockablePane*>(first));
    return first ? ::GetDlgCtrlID(first->m_hWnd) : 0;
}
}

// Symbol: ??0CPaneContainerManager@@QEAA@XZ
@@impl___0CPaneContainerManager__QEAA_XZ
{
    if (!pThis) return nullptr;
    const openmfc::detail::tables::InstallOnReturn installTable(pThis, openmfc::detail::tables::of::CPaneContainerManager);
    auto& manager = Manager(pThis);
    new (&manager.m_lstControlBars) CObList;
    new (&manager.m_lstSliders) CObList;
    manager.m_pRootContainer = nullptr;
    manager.m_pContainerRTC = nullptr;
    manager.m_pDefaultSlider = nullptr;
    manager.m_bDestroyRootContainer = TRUE;
    manager.m_pDockSite = nullptr;
    return pThis;
}
@@impl___1CPaneContainerManager__UEAA_XZ
{
    if (!pThis) return nullptr;
    // The dividers report their end to the manager. An override of the
    // program cannot be called any more.
    *static_cast<void***>(pThis) = openmfc::detail::tables::Table(openmfc::detail::tables::of::CPaneContainerManager);
    auto& manager = Manager(pThis);
    auto* root = std::exchange(manager.m_pRootContainer, nullptr);
    if (manager.m_bDestroyRootContainer) DeleteContainer(root);
    manager.m_lstSliders.~CObList();
    manager.m_lstControlBars.~CObList();
    return pThis;
}
@@impl__AddPane_CPaneContainerManager__UEAAXPEAVCDockablePane___Z
{
    auto& manager = Manager(pThis);
    auto* pane = static_cast<CDockablePane*>(pPane);
    manager.m_lstControlBars.AddTail(pane);
    if (manager.m_pRootContainer) impl__SetPane_CPaneContainer__QEAAXPEAVCDockablePane__H_Z(manager.m_pRootContainer, pane, TRUE);
}
@@impl__FindPane_CPaneContainerManager__IEAAIVCPoint__PEAPEAVCPane__AEAPEAU__POSITION___Z
{ return static_cast<UINT>(HTERROR); }
@@impl__FindPane_CPaneContainerManager__IEAAIVCRect__PEAPEAVCPane__AEAPEAU__POSITION___Z
{ return static_cast<UINT>(HTERROR); }
@@impl__FindPaneContainer_CPaneContainerManager__UEAAPEAVCPaneContainer__PEAVCDockablePane__AEAH_Z
{
    const auto& manager = Manager(static_cast<const void*>(pThis));
    const auto* pane = static_cast<CDockablePane*>(pPane);
    int unused;
    int& left = pIndex ? *pIndex : unused;
    left = FALSE;
    if (auto* container = FindContainer(manager, pane, CPaneContainer::BC_FIND_BY_LEFT_BAR)) {
        left = TRUE;
        return container;
    }
    return FindContainer(manager, pane, CPaneContainer::BC_FIND_BY_RIGHT_BAR);
}
@@impl__GetFirstPane_CPaneContainerManager__UEBAPEAVCBasePane__XZ
{
    const auto panes = Panes(Manager(pThis));
    return panes.empty() ? nullptr : panes.front();
}
@@impl__GetFirstVisiblePane_CPaneContainerManager__UEBAPEAVCWnd__XZ
{
    for (auto* pane : Panes(Manager(pThis)))
        if (HasVisibleStyle(pane)) return static_cast<CWnd*>(pane);
    return nullptr;
}
@@impl__AddPaneAndPaneDivider_CPaneContainerManager__IEAAHPEAVCDockablePane__0PEAU__POSITION__K_Z
{
    auto& manager = Manager(pThis);
    auto* original = static_cast<CDockablePane*>(pBarOriginal);
    auto* added = static_cast<CDockablePane*>(pBarToInsert);
    const DWORD alignment = dwAlignment & CBRS_ALIGN_ANY;

    CRect originalRect = ToDockSite(manager, WindowRect(*original));
    CRect addedRect = ToDockSite(manager, WindowRect(*added));
    CRect dividerRect(0, 0, 0, 0);
    DWORD style = 0;
    CSize originalMinimum(0, 0), addedMinimum(0, 0);
    original->GetMinSize(originalMinimum);
    added->GetMinSize(addedMinimum);
    CalcSplit(manager, originalRect, addedRect, dividerRect, style, alignment, originalMinimum, addedMinimum);
    MovePaneTo(*original, originalRect);
    MovePaneTo(*added, addedRect);

    auto* divider = MakeDivider(manager, dividerRect, style);
    if (!divider) return FALSE;
    const bool before = IsLeadingEdge(alignment);
    const auto position = BitCast<CObList::POSITION>(pPosition);
    if (position == CObList::POSITION(nullptr)) {
        if (before) manager.m_lstControlBars.AddHead(added);
        else manager.m_lstControlBars.AddTail(added);
    } else if (before) {
        manager.m_lstControlBars.InsertBefore(position, added);
    } else {
        manager.m_lstControlBars.InsertAfter(position, added);
    }

    auto* split = openmfc::detail::NewPaneContainer(manager);
    split->m_pSlider = divider;
    const bool replaced = SplitPane(manager, original, *split);
    split->m_pBarLeftTop = before ? added : original;
    split->m_pBarRightBottom = before ? original : added;
    if (!replaced) {
        // The divider stays in the list of the manager.
        split->m_pSlider = nullptr;
        delete split;
    }
    return replaced;
}

@@impl__AddPaneContainerManager_CPaneContainerManager__UEAAHAEAV1_H_Z
{
    // Only an empty manager can take over a whole tree, so there is no inner
    // or outer edge to choose.
    auto& manager = Manager(pThis);
    auto& source = Manager(pSrcManager);
    if (!manager.m_lstControlBars.IsEmpty() || !manager.m_pRootContainer || !source.m_pRootContainer) return FALSE;

    impl__ReleaseEmptyPaneContainer_CPaneContainer__QEAAXXZ(manager.m_pRootContainer);
    const auto tree = TakeTree(manager, source, true);
    manager.m_lstSliders.RemoveAll();
    impl__SetPaneContainer_CPaneContainer__QEAAXPEAV1_H_Z(manager.m_pRootContainer, tree.container, TRUE);
    for (auto* pane : tree.panes) {
        manager.m_lstControlBars.AddTail(pane);
        impl__SetDefaultPaneDivider_CDockablePane__QEAAXPEAUHWND_____Z(pane,
            manager.m_pDefaultSlider ? manager.m_pDefaultSlider->m_hWnd : nullptr);
    }
    FinishTransfer(manager, tree);
    return TRUE;
}
@@impl__AddPaneContainerManager_CPaneContainerManager__UEAAHPEAVCDockablePane__KAEAV1_H_Z
{
    auto& manager = Manager(pThis);
    auto& source = Manager(pSrcManager);
    auto* target = static_cast<CDockablePane*>(pTargetControlBar);
    BOOL left = FALSE;
    if (!manager.FindPaneContainer(target, left) || !source.m_pRootContainer || &source == &manager) return FALSE;

    const DWORD alignment = dwAlignment & CBRS_ALIGN_ANY;
    const auto tree = TakeTree(manager, source, bCopy != FALSE);
    auto position = manager.m_lstControlBars.Find(target);
    for (auto* pane : tree.panes) {
        if (IsLeadingEdge(alignment)) manager.m_lstControlBars.InsertBefore(position, pane);
        else position = manager.m_lstControlBars.InsertAfter(position, pane);
    }
    impl__AddPaneAndPaneContainer_CPaneContainerManager__IEAAHPEAVCDockablePane__PEAVCPaneContainer__K_Z(
        &manager, target, tree.container, alignment);
    FinishTransfer(manager, tree);
    return TRUE;
}
@@impl__AddPaneContainerManagerToDockablePane_CPaneContainerManager__UEAAHPEAVCDockablePane__AEAV1__Z
{
    auto* target = static_cast<CDockablePane*>(pTargetControlBar);
    BOOL left = FALSE;
    if (!Manager(pThis).FindPaneContainer(target, left)) return FALSE;
    openmfc::detail::MergeContainerTabs(*target, pSrcManager);
    return TRUE;
}
@@impl__AddPanesToList_CPaneContainerManager__QEAAXPEAVCObList__0_Z
{
    const auto& manager = Manager(static_cast<const void*>(pThis));
    const auto addVisible = [](const CObList& source, void* target) {
        if (!target) return;
        for (auto* window : Items<CWnd>(source))
            if (HasVisibleStyle(window)) static_cast<CObList*>(target)->AddTail(window);
    };
    addVisible(manager.m_lstControlBars, plstControlBars);
    addVisible(manager.m_lstSliders, plstSliders);
}
@@impl__AddPaneToList_CPaneContainerManager__QEAAXPEAVCDockablePane___Z
{ Manager(pThis).m_lstControlBars.AddTail(static_cast<CDockablePane*>(pPane)); }
@@impl__AddPaneToRecentPaneContainer_CPaneContainerManager__UEAAPEAVCDockablePane__PEAV2_PEAVCPaneContainer___Z
{
    auto& manager = Manager(pThis);
    auto* pane = static_cast<CDockablePane*>(pBarToAdd);
    auto* container = static_cast<CPaneContainer*>(pRecentContainer);
    if (!pane || !container) AfxThrowInvalidArgException();
    if (container->m_bDisposed) return nullptr;

    const bool empty = !container->m_pBarLeftTop && !container->m_pBarRightBottom &&
        !container->m_pLeftContainer && !container->m_pRightContainer;
    if (!container->m_pSlider && !empty)
        container->m_pSlider = MakeDivider(manager, container->m_rectRecentSlider, container->m_dwRecentSliderStyle);
    // A container without a free half puts the pane into a tab group.
    auto* added = impl__AddPane_CPaneContainer__QEAAPEAVCDockablePane__PEAV2__Z(container, pane);
    if (added == pane) manager.m_lstControlBars.AddHead(pane);
    if (added && manager.m_pRootContainer) impl__CheckPaneDividerVisibility_CPaneContainer__QEAAXXZ(manager.m_pRootContainer);
    return added;
}
@@impl__CalcRects_CPaneContainerManager__QEAAXAEAVCRect__00AEAKKVCSize__2_Z
{
    // The inserted part keeps its size within its minimum and half of the
    // space. The divider and the original part share the rest.
    const SIZE minimum = BitCast<SIZE>(sizeMinInserted);
    const int dividerWidth = impl__m_nDefaultWidth_CPaneDivider__2HA;
    RECT& original = *pRectOriginal;
    RECT& inserted = *pRectInserted;
    RECT& divider = *pRectSlider;
    const auto size = [](LONG wanted, LONG least, LONG available) { return (std::min)((std::max)(wanted, least), available / 2); };

    if (dwAlignment & (CBRS_ALIGN_TOP | CBRS_ALIGN_BOTTOM)) {
        const LONG height = size(inserted.bottom - inserted.top, minimum.cy, original.bottom - original.top);
        *pdwSliderStyle = SS_HORZ;
        inserted.left = divider.left = original.left;
        inserted.right = divider.right = original.right;
        if (dwAlignment == CBRS_ALIGN_TOP) {
            inserted.top = original.top;
            divider.top = inserted.bottom = inserted.top + height;
            original.top = divider.bottom = divider.top + dividerWidth;
        } else if (dwAlignment == CBRS_ALIGN_BOTTOM) {
            inserted.bottom = original.bottom;
            divider.bottom = inserted.top = inserted.bottom - height;
            original.bottom = divider.top = divider.bottom - dividerWidth;
        }
    } else {
        const LONG width = size(inserted.right - inserted.left, minimum.cx, original.right - original.left);
        *pdwSliderStyle = SS_VERT;
        inserted.top = divider.top = original.top;
        inserted.bottom = divider.bottom = original.bottom;
        if (dwAlignment == CBRS_ALIGN_LEFT) {
            inserted.left = original.left;
            divider.left = inserted.right = inserted.left + width;
            original.left = divider.right = divider.left + dividerWidth;
        } else if (dwAlignment == CBRS_ALIGN_RIGHT) {
            inserted.right = original.right;
            divider.right = inserted.left = inserted.right - width;
            original.right = divider.left = divider.right - dividerWidth;
        }
    }
}
@@impl__CanBeAttached_CPaneContainerManager__UEBAHXZ
{
    for (auto* pane : Panes(Manager(pThis)))
        if (!pane->CanBeAttached()) return FALSE;
    return TRUE;
}
@@impl__CheckAndRemoveNonValidPane_CPaneContainerManager__QEAAHPEAVCWnd___Z
{
    auto* window = static_cast<CWnd*>(pWnd);
    if (!window) return FALSE;
    if (::IsWindow(window->m_hWnd)) return TRUE;
    RemoveItem(Manager(pThis).m_lstControlBars, window);
    return FALSE;
}
@@impl__CheckForMiniFrameAndCaption_CPaneContainerManager__UEAAHVCPoint__PEAPEAVCDockablePane___Z
{
    // The caption of a floating frame stands for the caption of its only pane.
    if (!target) return FALSE;
    *target = nullptr;
    const auto& manager = Manager(static_cast<const void*>(pThis));
    auto* frame = MiniFrame(manager.m_pDockSite);
    if (!frame || manager.GetVisiblePaneCount() != 1) return FALSE;
    CRect caption(0, 0, 0, 0);
    frame->GetCaptionRect(caption);
    caption.OffsetRect(WindowRect(*frame).TopLeft());
    if (!caption.PtInRect(BitCast<POINT>(point))) return FALSE;
    auto* pane = manager.GetFirstVisiblePane();
    if (IsDockable(pane)) *target = static_cast<CDockablePane*>(pane);
    return *target != nullptr;
}
@@impl__AddPaneAndPaneContainer_CPaneContainerManager__IEAAHPEAVCDockablePane__PEAVCPaneContainer__K_Z
{
    auto& owner = Manager(manager);
    auto* pane = static_cast<CDockablePane*>(original);
    auto* added = static_cast<CPaneContainer*>(container);
    alignment &= CBRS_ALIGN_ANY;

    CSize paneMinimum(0, 0), addedMinimum(0, 0);
    pane->GetMinSize(paneMinimum);
    added->GetMinSize(addedMinimum);
    CRect addedRect(0, 0, 0, 0), dividerRect(0, 0, 0, 0);
    added->GetWindowRect(addedRect, FALSE);
    addedRect = ToDockSite(owner, addedRect);
    CRect paneRect = ToDockSite(owner, WindowRect(*pane));
    DWORD style = 0;
    CalcSplit(owner, paneRect, addedRect, dividerRect, style, alignment, paneMinimum, addedMinimum);

    HDWP positions = nullptr;
    pane->MoveWindow(paneRect, TRUE, nullptr);
    added->Resize(addedRect, positions, FALSE);
    added->Move(addedRect.TopLeft());

    auto* divider = MakeDivider(owner, dividerRect, style);
    if (!divider) return FALSE;
    auto* split = openmfc::detail::NewPaneContainer(owner);
    split->m_pSlider = divider;
    if (!SplitPane(owner, pane, *split)) {
        split->m_pSlider = nullptr;
        delete split;
        return FALSE;
    }
    const BOOL leading = IsLeadingEdge(alignment) || !alignment;
    impl__SetPaneContainer_CPaneContainer__QEAAXPEAV1_H_Z(split, added, leading);
    impl__SetPane_CPaneContainer__QEAAXPEAVCDockablePane__H_Z(split, pane, !leading);
    return TRUE;
}
@@impl__Create_CPaneContainerManager__UEAAHPEAVCWnd__PEAVCPaneDivider__PEAUCRuntimeClass___Z
{
    auto& manager = Manager(pThis);
    if (manager.m_pRootContainer) AfxThrowInvalidArgException();
    manager.m_pDockSite = static_cast<CWnd*>(pParentWnd);
    manager.m_pDefaultSlider = static_cast<CPaneDivider*>(pDefaultSlider);
    manager.m_pContainerRTC = pContainerRTC;
    manager.m_pRootContainer = openmfc::detail::NewPaneContainer(manager);
    return TRUE;
}
@@impl__CreateObject_CPaneContainerManager__SAPEAVCObject__XZ
{ return impl___0CPaneContainerManager__QEAA_XZ(::operator new(sizeof(CPaneContainerManager))); }
@@impl__CreatePaneDivider_CPaneContainerManager__IEAAPEAVCPaneDivider__VCRect__KH_Z
{
    // Loaded dividers keep their IDs, so new ones continue after the largest.
    static int lastId = 0;
    const int id = nID == createNewId ? ++lastId : nID;
    lastId = (std::max)(lastId, id);

    auto& manager = Manager(pThis);
    auto* divider = NewDivider(manager);
    const CRect bounds = pRect ? CRect(*pRect) : CRect(0, 0, 0, 0);
    if (!divider->CreateEx(0, dwStyle, bounds, manager.m_pDockSite, static_cast<UINT>(id), nullptr)) {
        delete divider;
        return nullptr;
    }
    manager.m_lstSliders.AddTail(divider);
    return divider;
}
@@impl__DoesAllowDynInsertBefore_CPaneContainerManager__UEBAHXZ
{
    for (auto* pane : Panes(Manager(pThis)))
        if (pane->DoesAllowDynInsertBefore()) return TRUE;
    return FALSE;
}
@@impl__DoesContainFloatingPane_CPaneContainerManager__UEAAHXZ
{
    for (auto* pane : Panes(Manager(pThis)))
        if (pane->CanFloat()) return TRUE;
    return FALSE;
}
@@impl__EnableGrippers_CPaneContainerManager__UEAAXH_Z
{
    for (auto* pane : Panes(Manager(pThis)))
        if (IsDockable(pane)) pane->EnableGripper(bEnable);
}
@@impl__FindTabbedPane_CPaneContainerManager__QEAAPEAVCDockablePane__I_Z
{
    auto* root = Manager(pThis).m_pRootContainer;
    return root ? impl__FindTabbedPane_CPaneContainer__QEAAPEAVCDockablePane__I_Z(root, nID) : nullptr;
}
@@impl__GetWindowRect_CPaneContainerManager__UEBAXAEAVCRect___Z
{
    const auto* root = Manager(pThis).m_pRootContainer;
    if (root) root->GetWindowRect(rect, FALSE);
    else rect.SetRectEmpty();
}
@@impl__GetAvailableSpace_CPaneContainerManager__UEBAXAEAVCRect___Z
{
    const auto& manager = Manager(pThis);
    manager.GetWindowRect(rect);
    for (auto* pane : Panes(manager)) {
        const CRect occupied = WindowRect(*pane), space = rect;
        ::SubtractRect(&rect, &space, &occupied);
    }
}
@@impl__GetMinMaxOffset_CPaneContainerManager__UEAAXPEAVCPaneDivider__AEAH11_Z
{
    const auto& manager = Manager(static_cast<const void*>(pThis));
    const auto* divider = static_cast<CPaneDivider*>(pSlider);
    *pMinOffset = *pMaxOffset = 0;
    *pStep = -1;
    if (divider && divider == manager.m_pDefaultSlider) {
        if (manager.m_pRootContainer) *pStep = manager.m_pRootContainer->GetResizeStep();
        return;
    }
    const auto* container = divider ? FindContainer(manager, divider, CPaneContainer::BC_FIND_BY_SLIDER) : nullptr;
    if (!container) return;

    CRect bounds(0, 0, 0, 0);
    container->GetWindowRect(bounds, FALSE);
    const CRect bar = WindowRect(*divider);
    CSize left(0, 0), right(0, 0);
    container->GetMinSizeLeft(left);
    container->GetMinSizeRight(right);
    if (divider->IsHorizontal()) {
        *pMinOffset = bounds.top - bar.top + left.cy + 1;
        *pMaxOffset = bounds.bottom - bar.bottom - right.cy - 1;
    } else {
        *pMinOffset = bounds.left - bar.left + left.cx;
        *pMaxOffset = bounds.right - bar.right - right.cx - 1;
    }
    *pStep = container->GetResizeStep();
}
@@impl__GetMinSize_CPaneContainerManager__UEAAXAEAVCSize___Z
{
    const auto* root = Manager(pThis).m_pRootContainer;
    if (root) root->GetMinSize(size);
    else size = CSize(0, 0);
}
@@impl__GetNodeCount_CPaneContainerManager__QEBAHXZ
{
    const auto* root = Manager(pThis).m_pRootContainer;
    return root ? impl__GetNodeCount_CPaneContainer__QEBAHXZ(root) : 0;
}
@@impl__GetTotalRefCount_CPaneContainerManager__QEBAHXZ
{
    const auto* root = Manager(pThis).m_pRootContainer;
    return root ? impl__GetTotalReferenceCount_CPaneContainer__QEBAHXZ(root) : 0;
}
@@impl__GetVisiblePaneCount_CPaneContainerManager__UEBAHXZ
{
    int count = 0;
    for (auto* pane : Panes(Manager(pThis))) count += HasVisibleStyle(pane);
    return count;
}
@@impl__HideAll_CPaneContainerManager__UEAAXXZ
{
    const auto& manager = Manager(static_cast<const void*>(pThis));
    for (auto* list : {&manager.m_lstControlBars, &manager.m_lstSliders})
        for (auto* window : Items<CWnd>(*list)) ::ShowWindow(window->m_hWnd, SW_HIDE);
}
@@impl__InsertPane_CPaneContainerManager__UEAAHPEAVCDockablePane__0KPEBUtagRECT__W4AFX_DOCK_METHOD___Z
{
    const auto position = Manager(pThis).m_lstControlBars.Find(static_cast<CDockablePane*>(pTargetControlBar));
    if (position == CObList::POSITION(nullptr)) return FALSE;
    const DWORD alignment = dwAlignment & CBRS_ALIGN_ANY;
    if (!IsVerticalEdge(alignment) && alignment != CBRS_ALIGN_TOP && alignment != CBRS_ALIGN_BOTTOM) return FALSE;
    return impl__AddPaneAndPaneDivider_CPaneContainerManager__IEAAHPEAVCDockablePane__0PEAU__POSITION__K_Z(
        pThis, pTargetControlBar, pControlBarToInsert, BitCast<void*>(position), alignment);
}
@@impl__IsEmpty_CPaneContainerManager__QEBAHXZ
{ return Manager(pThis).m_lstControlBars.IsEmpty(); }
@@impl__IsRootPaneContainerVisible_CPaneContainerManager__UEBAHXZ
{
    const auto* root = Manager(pThis).m_pRootContainer;
    return root && impl__IsVisible_CPaneContainer__QEBAHXZ(root);
}
@@impl__NotifyPaneDivider_CPaneContainerManager__QEAAXXZ
{
    if (auto* divider = Manager(pThis).m_pDefaultSlider) divider->NotifyAboutRelease();
}
@@impl__FreeReleasedPaneContainer_CPaneContainer__IEAAXXZ
{
    // Nothing remembers the container any more. If one half is empty, the
    // other one takes its place in the parent.
    auto& container = *static_cast<CPaneContainer*>(pThis);
    auto* parent = container.m_pParentContainer;
    const bool leftEmpty = !container.m_pBarLeftTop && !container.m_pLeftContainer;
    const bool rightEmpty = !container.m_pBarRightBottom && !container.m_pRightContainer;
    if (!parent || container.m_dwRefCount > 0 || container.m_bDisposed || (!leftEmpty && !rightEmpty)) return;
    const bool left = parent->m_pLeftContainer == &container;
    if (!left && parent->m_pRightContainer != &container) return;

    auto* pane = leftEmpty ? container.m_pBarRightBottom : container.m_pBarLeftTop;
    auto* child = leftEmpty ? container.m_pRightContainer : container.m_pLeftContainer;
    (left ? parent->m_pLeftContainer : parent->m_pRightContainer) = child;
    if (child) child->m_pParentContainer = parent;
    if (pane) (left ? parent->m_pBarLeftTop : parent->m_pBarRightBottom) = pane;

    container.m_pBarLeftTop = container.m_pBarRightBottom = nullptr;
    container.m_pLeftContainer = container.m_pRightContainer = nullptr;
    DestroyDivider(std::exchange(container.m_pSlider, nullptr));
    // Callers of Release may still look at the object, so it is not deleted.
    container.m_bDisposed = TRUE;
}
@@impl__OnPaneDividerMove_CPaneContainerManager__UEAAHPEAVCPaneDivider__IHAEAPEAX_Z
{
    auto& manager = Manager(pThis);
    auto* divider = static_cast<CPaneDivider*>(pSlider);
    if (!divider || !manager.m_pRootContainer) return 0;
    CRect bounds(0, 0, 0, 0);
    CSize minimum(0, 0);
    manager.m_pRootContainer->GetWindowRect(bounds, FALSE);
    manager.m_pRootContainer->GetMinSize(minimum);
    if (divider == manager.m_pDefaultSlider) {
        const CRect resized = ResizeAtEdge(ToDockSite(manager, bounds), divider->GetCurrentAlignment(), nOffset, minimum);
        manager.ResizePaneContainers(resized, Positions(phdwp));
        return 0;
    }
    auto* container = FindContainer(manager, divider, CPaneContainer::BC_FIND_BY_SLIDER);
    return container ? container->OnMoveInternalPaneDivider(nOffset, Positions(phdwp)) : 0;
}
@@impl__OnShowPane_CPaneContainerManager__UEAAHPEAVCDockablePane__H_Z
{
    auto& manager = Manager(pThis);
    if (manager.m_pRootContainer) impl__CheckPaneDividerVisibility_CPaneContainer__QEAAXXZ(manager.m_pRootContainer);
    return manager.IsRootPaneContainerVisible();
}
@@impl__PaneFromPoint_CPaneContainerManager__UEAAPEAVCDockablePane__VCPoint__HHAEAH1_Z
{
    // The tab area and the caption of a pane always count. Otherwise an exact
    // search accepts the border zone below the caption, and a tolerant one
    // the pane under the point or else the first one that is close enough.
    const CPoint screen(BitCast<POINT>(point));
    CDockablePane* inside = nullptr;
    CDockablePane* nearby = nullptr;
    *pbIsTabArea = FALSE;
    for (auto* pane : Panes(Manager(pThis))) {
        if (!HasVisibleStyle(pane)) continue;
        CRect top(0, 0, 0, 0), bottom(0, 0, 0, 0);
        pane->GetTabArea(top, bottom);
        if (top.PtInRect(screen) || bottom.PtInRect(screen)) {
            *pbIsTabArea = TRUE;
            return pane;
        }
        if (pane->HitTest(screen, TRUE) == HTCAPTION) {
            *pbCaption = TRUE;
            return pane;
        }
        const CRect window = WindowRect(*pane);
        CRect content = window;
        content.top += pane->GetCaptionHeight();
        if (bExactBar) {
            CRect middle = content;
            middle.InflateRect(-nSensitivity, -nSensitivity);
            if (content.PtInRect(screen) && (!nSensitivity || !middle.PtInRect(screen))) return pane;
            continue;
        }
        CRect zone = window;
        zone.InflateRect(nSensitivity, nSensitivity);
        if (!zone.PtInRect(screen)) continue;
        if (!nSensitivity) return pane;
        if (!nearby) nearby = pane;
        if (!inside && content.PtInRect(screen)) inside = pane;
    }
    return inside ? inside : nearby;
}
@@impl__ReleaseEmptyPaneContainers_CPaneContainerManager__QEAAXXZ
{
    if (auto* root = Manager(pThis).m_pRootContainer) impl__ReleaseEmptyPaneContainer_CPaneContainer__QEAAXXZ(root);
    impl__NotifyPaneDivider_CPaneContainerManager__QEAAXXZ(pThis);
}
@@impl__RemoveAllPanesAndPaneDividers_CPaneContainerManager__QEAAXXZ
{
    Manager(pThis).m_lstControlBars.RemoveAll();
    Manager(pThis).m_lstSliders.RemoveAll();
}
@@impl__RemoveNonValidPanes_CPaneContainerManager__QEAAXXZ
{
    auto& manager = Manager(pThis);
    for (auto* pane : Panes(manager)) impl__CheckAndRemoveNonValidPane_CPaneContainerManager__QEAAHPEAVCWnd___Z(pThis, pane);
    if (manager.m_pRootContainer) impl__RemoveNonValidPanes_CPaneContainer__QEAAXXZ(manager.m_pRootContainer);
}
@@impl__RemovePaneDivider_CPaneContainerManager__UEAAXPEAVCPaneDivider___Z
{
    auto& manager = Manager(pThis);
    auto* divider = static_cast<CPaneDivider*>(pSlider);
    if (!divider) AfxThrowInvalidArgException();
    RemoveItem(manager.m_lstSliders, divider);
    if (auto* container = FindContainer(manager, divider, CPaneContainer::BC_FIND_BY_SLIDER)) container->m_pSlider = nullptr;
}
@@impl__RemovePaneFromPaneContainer_CPaneContainerManager__UEAAHPEAVCDockablePane___Z
{
    auto& manager = Manager(pThis);
    auto* pane = static_cast<CDockablePane*>(pControlBar);
    BOOL left = FALSE;
    auto* container = manager.FindPaneContainer(pane, left);
    if (!container) return FALSE;

    CList<HWND, HWND> neighbours;
    for (auto* member : Panes(manager)) neighbours.AddTail(member->m_hWnd);
    impl__SaveListOfRecentPanes_CRecentDockSiteInfo__QEAAXAEAV__CList_PEAUHWND____PEAU1___H_Z(
        &pane->m_recentDockInfo, neighbours, !MiniFrame(manager.m_pDockSite));
    RemoveItem(manager.m_lstControlBars, pane);
    container->DeletePane(pane, left ? CPaneContainer::BC_FIND_BY_LEFT_BAR : CPaneContainer::BC_FIND_BY_RIGHT_BAR);
    return TRUE;
}
@@impl__ReplacePane_CPaneContainerManager__UEAAHPEAVCDockablePane__0_Z
{
    auto& manager = Manager(pThis);
    auto* previous = static_cast<CDockablePane*>(pBarOld);
    auto* replacement = static_cast<CDockablePane*>(pBarNew);
    const auto position = previous ? manager.m_lstControlBars.Find(previous) : CObList::POSITION(nullptr);
    if (position == CObList::POSITION(nullptr)) {
        manager.m_lstControlBars.AddTail(replacement);
        return TRUE;
    }
    BOOL left = FALSE;
    if (auto* container = manager.FindPaneContainer(previous, left)) {
        impl__SetPane_CPaneContainer__QEAAXPEAVCDockablePane__H_Z(container, replacement, left);
        manager.m_lstControlBars.SetAt(position, replacement);
    }
    return TRUE;
}
@@impl__ResizePaneContainers_CPaneContainerManager__UEAAXIHHAEAPEAX_Z
{
    const bool horizontal = nSide == HTCLIENT || nSide == HTCAPTION;
    if (auto* root = Manager(pThis).m_pRootContainer)
        root->StretchPaneContainer(bExpand ? nOffset : -nOffset, horizontal, TRUE, TRUE, Positions(phdwp));
}
@@impl__ResizePaneContainers_CPaneContainerManager__UEAAXVCRect__AEAPEAX_Z
{
    if (auto* root = Manager(pThis).m_pRootContainer) root->Resize(CRect(*pRect), Positions(phdwp), FALSE);
}
@@impl__Serialize_CPaneContainerManager__UEAAXAEAVCArchive___Z
{
    constexpr int tabbedMarker = -1;
    auto& owner = Manager(manager);
    if (!owner.m_pRootContainer) AfxThrowArchiveException(CArchiveException::genericException, nullptr);
    if (ar.IsStoring()) {
        impl__ReleaseEmptyPaneContainers_CPaneContainerManager__QEAAXXZ(manager);
        owner.m_pRootContainer->Serialize(ar);
        const auto panes = Panes(owner);
        ar << static_cast<int>(panes.size());
        for (auto* pane : panes) {
            const bool tabbed = IsTabbedPane(pane);
            if (tabbed) ar << tabbedMarker;
            ar << (tabbed ? FirstTabId(pane) : ::GetDlgCtrlID(pane->m_hWnd));
        }
        return;
    }

    owner.m_pRootContainer->Serialize(ar);
    // The panes of a frame window belong to a divider at one of its edges.
    if (!owner.m_pDefaultSlider && !MiniFrame(owner.m_pDockSite)) AfxThrowArchiveException(CArchiveException::none, nullptr);
    CGlobalUtils utils;
    auto* dockingManager = utils.GetDockingManager(owner.m_pDockSite);
    int count = 0;
    ar >> count;
    for (int index = 0; index < count; ++index) {
        int id = 0;
        ar >> id;
        CDockablePane* pane = nullptr;
        if (id == tabbedMarker) {
            ar >> id;
            pane = impl__FindTabbedPane_CPaneContainer__QEAAPEAVCDockablePane__I_Z(owner.m_pRootContainer, static_cast<UINT>(id));
        } else if (dockingManager) {
            auto* found = dockingManager->FindPaneByID(static_cast<UINT>(id), TRUE);
            if (IsDockable(found)) pane = static_cast<CDockablePane*>(found);
            if (pane) impl__SetUpByID_CPaneContainer__QEAAHIPEAVCDockablePane___Z(owner.m_pRootContainer, static_cast<UINT>(id), pane);
        }
        if (pane) owner.m_lstControlBars.AddTail(pane);
    }
}
@@impl__SetDefaultPaneDividerForPanes_CPaneContainerManager__QEAAXPEAVCPaneDivider___Z
{
    // Microsoft's DLL disconnects the panes from their divider for every
    // argument. CDockablePane::SetDefaultPaneDivider connects them again.
    for (auto* pane : Panes(Manager(pThis))) impl__SetDefaultPaneDivider_CDockablePane__QEAAXPEAUHWND_____Z(pane, nullptr);
}
@@impl__SetResizeMode_CPaneContainerManager__UEAAXH_Z
{
    for (auto* pane : Panes(Manager(pThis)))
        if (IsDockable(pane)) impl__SetResizeMode_CDockablePane__QEAAXH_Z(pane, bResize);
}
@@impl__StoreRecentDockSiteInfo_CPaneContainerManager__UEAAXPEAVCDockablePane___Z
{
    auto* pane = static_cast<CDockablePane*>(pBar);
    BOOL left = FALSE;
    if (auto* container = Manager(pThis).FindPaneContainer(pane, left)) container->StoreRecentDockSiteInfo(pane);
}
'''
base=open(W+'base/phase4/src/featurepack/docking/CPaneContainerManager.cpp').read()
sig={}
for m in re.finditer(r'(// Symbol: [^\n]*\n(?:(?://[^\n]*\n)*))(extern "C" [^{;]*?\b(impl_\w+)\([^{;]*\))\s*[{;]',base):
    sig[m.group(3)]=(m.group(1).split('\n')[0]+'\n',m.group(2))
used=set()
first=True
def rep(m):
    n=m.group(1); used.add(n); s,d=sig[n]
    if n=='impl___0CPaneContainerManager__QEAA_XZ': s=''
    if 'AddPaneAndPaneDivider' in n: d=d.replace('void*, unsigned long dwAlignment','void* pPosition, unsigned long dwAlignment')
    return ('' if s=='' else '\n')+s+d+(' ' if m.group(2)[0]=='{' else '')
out=re.sub(r'@@(\w+)\n(\{ ?)',lambda m: rep(m)+m.group(2),out)
print(set(sig)-used)
open(W+'src/phase4/src/featurepack/docking/CPaneContainerManager.cpp','w').write(out)
