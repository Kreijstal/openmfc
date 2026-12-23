// CPaneContainerManager — OpenMFC implementation.
// Sources: cbarcore.cpp
//
// The bodies marked "decoded from retail" below were transcribed from retail
// export disassembly. mfc140.dll (ANSI) and mfc140u.dll (Unicode, the image
// OpenMFC reimplements) have byte-identical function bodies but different export
// RVAs; each RVA citation names its source image (mfc140.dll or mfc140u.dll).

#define OPENMFC_APPCORE_IMPL

#include "detail/PaneContainerLayout.h"
#include "detail/CPlexSupport.h"
#include "detail/MultiPaneFrameSupport.h"
#include "detail/MfccoreSupport.h"
#include "detail/CRecentPaneContainerInfoSupport.h"

#include <cstddef>
#include <memory>
#include <optional>
#include <unordered_set>
#include <cstdlib>
#include "detail/ClassTables.h"
#include "detail/VirtualCall.h"

// ---------------------------------------------------------------------------
// Retail CPaneContainerManager instance layout
//
// CPaneContainerManager has no declaration in include/openmfc/, so this
// translation unit models the retail object directly. Every offset below was
// read out of the retail constructor ??0CPaneContainerManager@@QEAA@XZ (entry
// RVA 0xa80b0, mfc140.dll), which writes exactly these slots, and matches the
// shipping atlmfc header afxpanecontainermanager.h member order:
//
//   +0x00  CObject vfptr
//   +0x08  CObList m_lstControlBars      (sizeof(CObList) == 0x38)
//   +0x40  CObList m_lstSliders
//   +0x78  CPaneContainer* m_pRootContainer
//   +0x80  CRuntimeClass*  m_pContainerRTC
//   +0x88  CPaneDivider*   m_pDefaultSlider
//   +0x90  BOOL            m_bDestroyRootContainer   (ctor stores 1)
//   +0x98  CWnd*           m_pDockSite
//   sizeof == 0xa0
//
// The offsets are transcribed from the mfc140u constructor at RVA 0xa7af0. The
// size is also pinned by ?CreateObject@CPaneContainerManager@@SAPEAVCObject@@XZ
// (mfc140u RVA 0xa7ab0), which passes 0xa0 to operator new; docking/RuntimeClasses.cpp
// records 160 for this class as well. The local shadow below asserts every offset.
//
// The two embedded CObLists are confirmed by every list-walking body in this
// file: they load the head pointer from +0x10 (= list base 0x08 + CObList's
// m_pNodeHead at +0x08) and from +0x48 (= 0x40 + 0x08), and step nodes with
// `node->pNext` at +0x00 / `node->data` at +0x10. ?IsEmpty@ (entry RVA 0xaa8e0, mfc140.dll)
// tests +0x20, which is m_lstControlBars.m_nCount.
//
// LIST REPRESENTATION -- deliberate, file-wide deviation.
// OpenMFC's CObList keeps its contents in a side table keyed by `this` and never
// populates the raw m_pNodeHead/m_nCount words (see the comment on
// OPENMFC_DECLARE_LIST_WRAPPER in include/openmfc/afx.h), and its iteration
// accessors (GetHeadPosition/GetNext/GetAt) are inline in retail so no impl__
// thunk exists to reach them from here. Reading the retail offsets would
// therefore always report an empty list. Instead this file keeps the pane list
// where the already-implemented entry points in it keep it -- the shared
// g_containerManagerPanes side table that ??0CPaneContainerManager, AddPane,
// GetFirstPane and CPaneContainer's constructor all use -- and keeps the slider
// list in the file-local table below. Both are ordered vectors, so the
// head-to-tail walk order retail relies on is preserved.
// ---------------------------------------------------------------------------

namespace {

constexpr size_t kOffRootContainer        = 0x78;
constexpr size_t kOffContainerRTC         = 0x80;
constexpr size_t kOffDefaultSlider        = 0x88;
constexpr size_t kOffDestroyRootContainer = 0x90;
constexpr size_t kOffDockSite             = 0x98;
constexpr size_t kOffLstControlBars       = 0x08;
constexpr size_t kOffLstSliders           = 0x40;
constexpr size_t kSizeCPaneContainerManager = 0xa0;

// Byte-shaped shadow: CPaneContainerManager is not declared in include/openmfc,
// so keep the retail member positions local without exposing a public type.
struct CPaneContainerManagerShadow {
    void* m_vfptr;
    unsigned char m_lstControlBars[0x38];
    unsigned char m_lstSliders[0x38];
    void* m_pRootContainer;
    CRuntimeClass* m_pContainerRTC;
    void* m_pDefaultSlider;
    int m_bDestroyRootContainer;
    unsigned char m_padding[4];
    void* m_pDockSite;
};
static_assert(sizeof(CObList) == 0x38, "retail embedded CObList size");
static_assert(offsetof(CPaneContainerManagerShadow, m_lstControlBars) == kOffLstControlBars,
              "CPaneContainerManager::m_lstControlBars offset");
static_assert(offsetof(CPaneContainerManagerShadow, m_lstSliders) == kOffLstSliders,
              "CPaneContainerManager::m_lstSliders offset");
static_assert(offsetof(CPaneContainerManagerShadow, m_pRootContainer) == kOffRootContainer,
              "CPaneContainerManager::m_pRootContainer offset");
static_assert(offsetof(CPaneContainerManagerShadow, m_pContainerRTC) == kOffContainerRTC,
              "CPaneContainerManager::m_pContainerRTC offset");
static_assert(offsetof(CPaneContainerManagerShadow, m_pDefaultSlider) == kOffDefaultSlider,
              "CPaneContainerManager::m_pDefaultSlider offset");
static_assert(offsetof(CPaneContainerManagerShadow, m_bDestroyRootContainer) == kOffDestroyRootContainer,
              "CPaneContainerManager::m_bDestroyRootContainer offset");
static_assert(offsetof(CPaneContainerManagerShadow, m_pDockSite) == kOffDockSite,
              "CPaneContainerManager::m_pDockSite offset");
static_assert(sizeof(CPaneContainerManagerShadow) == kSizeCPaneContainerManager,
              "CPaneContainerManager retail size");

// CDockablePane::m_bIsResizing, +0x46c. The member order in the shipping
// afxdockablepane.h puts it right after CRect m_rectRestored (+0x458) and
// BOOL m_bIsSliding (+0x468); docking/CDockablePane.cpp's layout comment pins
// the same offset. Retail ?SetResizeMode@ (entry RVA 0xa9f20, mfc140.dll) stores its
// argument there for every entry of m_lstControlBars.
constexpr size_t kOffPaneIsResizing = 0x46c;
// CPaneContainer::m_pContainerManager, +0x38, and sizeof(CPaneContainer) ==
// 0xf8. Both are read straight out of retail ?Create@CPaneContainerManager@@
// (entry RVA 0xa8230, mfc140.dll): the CRuntimeClass path stores `this` at
// 0x38(%rax) of the freshly created container (0xa8266) and the default path
// does `mov $0xf8,%ecx; call operator new` (0xa826c). The sibling shadow struct
// in docking/CPaneContainer.cpp pins both with static_asserts.
constexpr size_t kOffContainerManagerOfContainer = 0x38;
constexpr size_t kSizeCPaneContainer            = 0xf8;

// CBRS_ALIGN_*, as spelled in the shipping atlmfc afxres.h and as tested by
// retail ?CalcRects@ (entry RVA 0xa95d0, mfc140.dll: `test $0xa000,%r11d`, then
// `and $0xf000,%r11d` and four compares against 0x1000/0x2000/0x4000/0x8000).
// They are NOT taken from include/openmfc/afxole.h: that header defines
// CBRS_ALIGN_ANY as 0x000F, which is not the value retail masks with.
constexpr unsigned long kCbrsAlignLeft   = 0x1000UL;
constexpr unsigned long kCbrsAlignTop    = 0x2000UL;
constexpr unsigned long kCbrsAlignRight  = 0x4000UL;
constexpr unsigned long kCbrsAlignBottom = 0x8000UL;
constexpr unsigned long kCbrsAlignAny    = 0xF000UL;

// CPaneDivider::SS_STYLE, from the shipping afxpanedivider.h
// (SS_HORZ = 0x1, SS_VERT = 0x2); retail ?CalcRects@ writes 1 on the
// top/bottom path and 2 on the left/right path.
constexpr unsigned long kSliderStyleHorz = 0x1UL;
constexpr unsigned long kSliderStyleVert = 0x2UL;

// BC_FIND_CRITERIA::BC_FIND_BY_SLIDER, as dispatched by
// ?FindSubPaneContainer@CPaneContainer@@ (entry RVA 0xa5230, mfc140.dll).
constexpr int kFindBySlider = 2;

template <class T> inline T& Field(void* p, size_t off) {
    return *reinterpret_cast<T*>(static_cast<char*>(p) + off);
}
template <class T> inline const T& Field(const void* p, size_t off) {
    return *reinterpret_cast<const T*>(static_cast<const char*>(p) + off);
}

std::unordered_map<const void*, PaneState>& SliderStates() {
    static std::unordered_map<const void*, PaneState> s_sliders;
    return s_sliders;
}
std::vector<void*>& SliderList(const void* pThis) {
    return SliderStates()[pThis].panes;
}
void EraseSliderList(const void* pThis) {
    SliderStates().erase(pThis);
}

// Live-list accessors. The list walks below run with g_wave2Mutex held for the
// whole loop rather than over a copy: g_wave2Mutex is not recursive, and none of
// the thunks these loops call takes it (?IsKindOf@CObject@, ?GetStyle@CWnd@,
// ?ShowWindow@CWnd@, ?EnableGripper@CDockablePane@,
// ?SetDefaultPaneDivider@CDockablePane@, ?AddTail@CObList@ -- which uses
// g_collectionStateMutex -- and the USER32 rect calls). The two entry points
// that do have to call a g_wave2Mutex taker (ReplacePane -> FindPaneContainer,
// RemovePaneDivider -> nothing locking, but it re-reads the manager) drop the
// lock first; that is called out where it happens.
std::vector<void*>* PaneListLocked(const void* pThis) {
    auto it = g_containerManagerPanes.find(const_cast<void*>(pThis));
    return it == g_containerManagerPanes.end() ? nullptr : &it->second.panes;
}

} // namespace

// ---------------------------------------------------------------------------
// Cross-class entry points. BRIEFING S1: the C++ methods do not exist inside
// this DLL, only these exports, so every call goes through the thunk.
//
// Every list below is the retail-correct one, derived from the mangled name.
// Most of the sibling definitions now match it. Three still do not -- they are
// auto-generated placeholders whose parameter list omits the implicit `this`:
// ?EnableGripper@CDockablePane@@ (CDockablePane.cpp), ?SetDefaultPaneDivider@
// CDockablePane@@ (CDockablePane.cpp) and ?NotifyAboutRelease@CPaneDivider@@
// (CPaneDivider.cpp). The retail exports all take `this` in %rcx and those three
// placeholder bodies read none of their arguments, so calling them through the
// retail-correct list is harmless under the MS x64 ABI: the extra register
// argument is simply ignored. (Line numbers are deliberately not quoted here --
// the sibling files are edited independently and any number would go stale.)
// ---------------------------------------------------------------------------
extern "C" int MS_ABI impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(
    const CObject* pThis, const CRuntimeClass* pClass);
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CWnd__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CBasePane__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CDockablePane__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CBaseTabbedPane__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CPaneFrameWnd__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMultiPaneFrameWnd__SAPEAUCRuntimeClass__XZ();

extern "C" unsigned long MS_ABI impl__GetStyle_CWnd__QEBAKXZ(const CWnd* pThis);
extern "C" int MS_ABI impl__ShowWindow_CWnd__QEAAHH_Z(CWnd* pThis, int nCmdShow);
extern "C" int MS_ABI impl__GetDlgCtrlID_CWnd__QEBAHXZ(const CWnd* pThis);

extern "C" int MS_ABI impl__CanFloat_CBasePane__UEBAHXZ(const CBasePane* pThis);
extern "C" void MS_ABI impl__EnableGripper_CDockablePane__UEAAXH_Z(void* pThis, int bEnable);
extern "C" void MS_ABI impl__SetDefaultPaneDivider_CDockablePane__QEAAXPEAUHWND_____Z(
    void* pThis, HWND hSliderWnd);

extern "C" int MS_ABI impl__GetNodeCount_CPaneContainer__QEBAHXZ(const void* pThis);
extern "C" int MS_ABI impl__GetTotalReferenceCount_CPaneContainer__QEBAHXZ(const void* pThis);
extern "C" int MS_ABI impl__IsVisible_CPaneContainer__QEBAHXZ(const void* pThis);
extern "C" void MS_ABI impl__ReleaseEmptyPaneContainer_CPaneContainer__QEAAXXZ(void* pThis);
extern "C" void MS_ABI impl__RemoveNonValidPanes_CPaneContainer__QEAAXXZ(void* pThis);
extern "C" void* MS_ABI impl__FindTabbedPane_CPaneContainer__QEAAPEAVCDockablePane__I_Z(
    void* pThis, unsigned int nID);
extern "C" void MS_ABI impl__GetMinSize_CPaneContainer__UEBAXAEAVCSize___Z(
    const void* pThis, CSize& size);
extern "C" void MS_ABI impl__GetWindowRect_CPaneContainer__UEBAXAEAVCRect__H_Z(
    const void* pThis, CRect& rect, int bIgnoreVisibility);
extern "C" void MS_ABI impl__Resize_CPaneContainer__UEAAXVCRect__AEAPEAXH_Z(
    void* pThis, const RECT* pRect, void** phdwp, int bRedraw);
extern "C" int MS_ABI impl__StretchPaneContainer_CPaneContainer__UEAAHHHHHAEAPEAX_Z(
    void* pThis, int nOffset, int bStretchHorz, int bLeftBar, int bMoveSlider, void** phdwp);
extern "C" void* MS_ABI impl__FindSubPaneContainer_CPaneContainer__QEAAPEAV1_PEBVCObject__W4BC_FIND_CRITERIA_1__Z(
    void* pThis, const void* pObject, int criteria);
extern "C" void MS_ABI impl__SetPane_CPaneContainer__QEAAXPEAVCDockablePane__H_Z(
    void* pThis, void* pPane, int bLeftPane);

extern "C" void MS_ABI impl__FreeDataChain_CPlex__QEAAXXZ(CPlex*);
extern "C" void MS_ABI impl__Serialize_CPaneDivider__UEAAXAEAVCArchive___Z(void*, CArchive&);
extern "C" CDockablePane* MS_ABI impl__LoadTabbedPane_CPaneContainer__IEAAPEAVCDockablePane__AEAVCArchive__AEAV__CList_II___Z(
    CPaneContainer*, CArchive&, CList<UINT, UINT>&);
extern "C" void MS_ABI impl__SaveTabbedPane_CPaneContainer__IEAAXAEAVCArchive__PEAVCDockablePane___Z(
    CPaneContainer*, CArchive&, CDockablePane*);
extern "C" CBasePane* MS_ABI impl__FindPaneByID_CDockingManager__UEAAPEAVCBasePane__IH_Z(CDockingManager*, UINT, int);

extern "C" void MS_ABI impl__NotifyAboutRelease_CPaneDivider__UEAAXXZ(void* pThis);

extern "C" void MS_ABI impl__CheckPaneDividerVisibility_CPaneContainer__QEAAXXZ(void* pThis);
extern "C" void MS_ABI impl__DeletePane_CPaneContainer__UEAAXPEAVCDockablePane__W4BC_FIND_CRITERIA_1__Z(
    void* pThis, void* pPane, int criteria);
extern "C" void MS_ABI impl__SaveListOfRecentPanes_CRecentDockSiteInfo__QEAAXAEAV__CList_PEAUHWND____PEAU1___H_Z(
    void* pThis, void* pList, int bForSlider);
extern "C" void MS_ABI impl__StoreRecentDockSiteInfo_CPaneContainer__UEAAXPEAVCDockablePane___Z(
    void* pThis, void* pBar);
extern "C" void* MS_ABI impl___0CPaneContainer__QEAA_PEAVCPaneContainerManager__PEAVCDockablePane__1PEAVCPaneDivider___Z(
    void* pThis, void* pManager, void* pFirstPane, void* pSecondPane, void* pDivider);

extern "C" CObject* MS_ABI impl__CreateObject_CRuntimeClass__QEAAPEAVCObject__XZ(CRuntimeClass* pThis);
// ??2@YAPEAX_K@Z, MFC's exported operator new (detail/MemcoreSupport.cpp); the
// allocator retail ?CreateObject@CPaneContainerManager@@ calls (0x2840, mfc140.dll).
extern "C" void* MS_ABI impl___2_YAPEAX_K_Z(std::size_t size);
extern "C" void* MS_ABI impl___1CPaneContainer__UEAA_XZ(void*);
extern "C" void MS_ABI impl__AfxThrowInvalidArgException__YAXXZ();
extern "C" void MS_ABI impl__AfxThrowMemoryException__YAXXZ();

// ?m_nDefaultWidth@CPaneDivider@@2HA -- the exported static that retail
// ?CalcRects@ reads at 0x1803aab0c (mfc140.dll) when it reserves the divider
// band. Its definition is docking/StaticData.cpp:82.
extern "C" int impl__m_nDefaultWidth_CPaneDivider__2HA;


extern "C" int MS_ABI impl__CreateEx_CPaneDivider__UEAAHKKAEBUtagRECT__PEAVCWnd__IPEAUCCreateContext___Z(
    void*, DWORD, DWORD, const RECT&, CWnd*, UINT, CCreateContext*);
extern "C" void* impl__m_pSliderRTC_CPaneDivider__2PEAUCRuntimeClass__EA;
extern "C" void MS_ABI impl__RemovePaneDivider_CPaneContainerManager__UEAAXPEAVCPaneDivider___Z(void*, void*);
extern "C" void* MS_ABI impl__CreatePaneDivider_CPaneContainerManager__IEAAPEAVCPaneDivider__VCRect__KH_Z(
    void*, const RECT*, unsigned long, int);
extern "C" unsigned int impl__AFX_WM_CHECKEMPTYMINIFRAME__3IA;
extern "C" int MS_ABI impl__GetResizeStep_CPaneContainer__UEBAHXZ(const void*);

namespace {
using namespace openmfc::detail;

S_CPaneContainer* Root(const void* manager) {
    return manager ? Field<S_CPaneContainer*>(manager, kOffRootContainer) : nullptr;
}

struct PaneReservation {
    void* manager;
    S_CPaneContainer* container;
    bool leading;
};

std::unordered_map<CPane*, PaneReservation>& PaneReservations() {
    static std::unordered_map<CPane*, PaneReservation> reservations;
    return reservations;
}

void ClearRecentContainer(CPane& pane, const S_CPaneContainer* container) {
    auto& recent = pane.m_recentDockInfo.m_layout.m_recentSliderInfo;
    if (recent.m_pRecentBarContainer == container) recent.m_pRecentBarContainer = nullptr;
}

std::optional<PaneReservation> TakePaneReservation(CPane& pane) {
    std::lock_guard<std::mutex> lock(g_wave2Mutex);
    auto entry = PaneReservations().extract(&pane);
    if (entry.empty()) return std::nullopt;
    const auto& reservation = entry.mapped();
    ClearRecentContainer(pane, reservation.container);
    --reservation.container->m_nRefCount;
    return reservation;
}

void ForgetManagerReservations(void* manager) {
    std::lock_guard<std::mutex> lock(g_wave2Mutex);
    auto& reservations = PaneReservations();
    for (auto it = reservations.begin(); it != reservations.end();) {
        if (it->second.manager != manager) {
            ++it;
            continue;
        }
        ClearRecentContainer(*it->first, it->second.container);
        --it->second.container->m_nRefCount;
        it = reservations.erase(it);
    }
}

std::unordered_set<S_CPaneContainer*>& OwnedSplitNodes() {
    static std::unordered_set<S_CPaneContainer*> nodes;
    return nodes;
}

bool IsOwnedSplitNode(S_CPaneContainer* node) {
    std::lock_guard<std::mutex> lock(g_wave2Mutex);
    return OwnedSplitNodes().count(node) != 0;
}

void SetLeaf(S_CPaneContainer& node, bool first, void* pane) {
    void*& slot = first ? node.m_pLeftPane : node.m_pRightPane;
    std::lock_guard<std::mutex> lock(g_wave2Mutex);
    auto& state = g_containerPanes[&node];
    if (slot) {
        if (const auto entry = g_paneToContainer.find(slot);
            entry != g_paneToContainer.end() && entry->second == &node) g_paneToContainer.erase(entry);
        RemovePane(state, slot);
    }
    slot = pane;
    if (pane) {
        g_paneToContainer[pane] = &node;
        AddUniquePane(state, pane);
    }
}

void ClearSiblingIds(S_CListUINT& ids) {
    impl__FreeDataChain_CPlex__QEAAXXZ(static_cast<CPlex*>(ids.m_pBlocks));
    ids = {};
    ids.m_nBlockSize = 10;
}

void DestroySplitDivider(S_CPaneContainer& node) {
    auto* divider = static_cast<CPaneDivider*>(node.m_pSlider);
    if (!divider) return;
    node.m_pSlider = nullptr;
    openmfc::detail::Virtual<35>(impl__RemovePaneDivider_CPaneContainerManager__UEAAXPEAVCPaneDivider___Z)(node.m_pContainerManager, divider);
    if (divider->m_hWnd) divider->DestroyWindow();
}

void DestroySplitNode(S_CPaneContainer* node) {
    impl___1CPaneContainer__UEAA_XZ(node);
    delete node;
}

void DestroySplitChildren(S_CPaneContainer& node) {
    for (auto** slot : {&node.m_pLeftPaneContainer, &node.m_pRightPaneContainer}) {
        auto* child = *slot;
        if (!child || !IsOwnedSplitNode(child)) continue;
        *slot = nullptr;
        DestroySplitNode(child);
    }
}

void CollapseSplit(S_CPaneContainer* node) {
    while (node && node->m_pParentContainer && IsOwnedSplitNode(node) && !node->m_nRefCount) {
        const bool left = node->m_pLeftPane || node->m_pLeftPaneContainer;
        const bool right = node->m_pRightPane || node->m_pRightPaneContainer;
        if (left && right) break;
        auto* parent = node->m_pParentContainer;
        const bool first = parent->m_pLeftPaneContainer == node;
        auto*& slot = first ? parent->m_pLeftPaneContainer : parent->m_pRightPaneContainer;
        slot = left ? node->m_pLeftPaneContainer : node->m_pRightPaneContainer;
        if (slot) slot->m_pParentContainer = parent;
        else SetLeaf(*parent, first, left ? node->m_pLeftPane : node->m_pRightPane);
        node->m_pLeftPaneContainer = nullptr;
        node->m_pRightPaneContainer = nullptr;
        DestroySplitNode(node);
        node = parent;
    }
}
}

void openmfc::detail::CleanUpPaneContainer(S_CPaneContainer& container) {
    DestroySplitChildren(container);
    auto* divider = static_cast<CPaneDivider*>(container.m_pSlider);
    if (divider && !divider->m_dividerData.bDefaultDivider) DestroySplitDivider(container);
}

void openmfc::detail::SetContainerLeaf(S_CPaneContainer& node, bool leading, void* pane) {
    SetLeaf(node, leading, pane);
}

void openmfc::detail::DestroyPaneContainerState(S_CPaneContainer& container) {
    CleanUpPaneContainer(container);
    ClearSiblingIds(container.m_lstLeftSiblingIDs);
    ClearSiblingIds(container.m_lstRightSiblingIDs);
    container.m_bReleased = TRUE;
    std::lock_guard<std::mutex> lock(g_wave2Mutex);
    for (void* pane : {container.m_pLeftPane, container.m_pRightPane}) {
        const auto entry = g_paneToContainer.find(pane);
        if (entry != g_paneToContainer.end() && entry->second == &container) g_paneToContainer.erase(entry);
    }
    auto& reservations = PaneReservations();
    for (auto it = reservations.begin(); it != reservations.end();) {
        if (it->second.container == &container) {
            ClearRecentContainer(*it->first, &container);
            it = reservations.erase(it);
        } else {
            ++it;
        }
    }
    g_containerPanes.erase(&container);
    OwnedSplitNodes().erase(&container);
}

bool openmfc::detail::ReserveDividerPane(CPaneDivider& divider, CDockablePane& pane, const RECT& bounds) {
    if (!divider.m_dividerData.bDefaultDivider || divider.m_dividerData.bAutoHideMode) return false;
    int leading = FALSE;
    auto* node = reinterpret_cast<S_CPaneContainer*>(divider.FindPaneContainer(&pane, leading));
    if (!node) return false;
    const DWORD alignment = divider.GetPaneAlignment();

    std::lock_guard<std::mutex> lock(g_wave2Mutex);
    auto& reservations = PaneReservations();
    if (const auto found = reservations.find(&pane); found != reservations.end())
        return found->second.container == node && found->second.leading == (leading != FALSE);
    reservations.emplace(&pane, PaneReservation{divider.m_dividerData.pContainerManager, node, leading != FALSE});
    ++node->m_nRefCount;
    auto& info = pane.m_recentDockInfo.m_layout;
    info.m_pBar = &pane;
    info.m_hRecentDefaultSlider = divider.m_hWnd;
    info.m_dwRecentAlignmentToFrame = alignment;
    info.m_recentSliderInfo.m_rectDockedRect = bounds;
    info.m_recentSliderInfo.m_nRecentPercent = node->m_nPercent;
    info.m_recentSliderInfo.m_bIsRecentLeftBar = leading;
    info.m_recentSliderInfo.m_pRecentBarContainer = node;
    return true;
}

CPaneDivider* openmfc::detail::ReservedPaneDivider(CPane& pane) {
    std::lock_guard<std::mutex> lock(g_wave2Mutex);
    const auto entry = PaneReservations().find(&pane);
    return entry == PaneReservations().end() ? nullptr : Field<CPaneDivider*>(entry->second.manager, kOffDefaultSlider);
}

void openmfc::detail::ForgetDividerPane(CPane& pane) {
    if (auto reservation = TakePaneReservation(pane)) CollapseSplit(reservation->container);
}

void openmfc::detail::TransferDividerPane(CPane& previous, CPane& replacement) {
    std::lock_guard<std::mutex> lock(g_wave2Mutex);
    auto& reservations = PaneReservations();
    if (reservations.count(&replacement)) return;
    auto entry = reservations.extract(&previous);
    if (entry.empty()) return;
    ClearRecentContainer(previous, entry.mapped().container);
    entry.key() = &replacement;
    reservations.insert(std::move(entry));
}

// Same-file entry point, forward declared so ReplacePane can reach it the way
// retail does (retail calls it through this->vftable slot 0x128, which for an
// unsubclassed CPaneContainerManager is exactly this body).
extern "C" void* MS_ABI impl__FindPaneContainer_CPaneContainerManager__UEAAPEAVCPaneContainer__PEAVCDockablePane__AEAH_Z(
    void* pThis, void* pPane, int* pIndex);

extern "C" unsigned long MS_ABI impl__GetCurrentAlignment_CBasePane__UEBAKXZ(const CBasePane* pThis);
extern "C" void MS_ABI impl__ScreenToClient_CWnd__QEBAXPEAUtagRECT___Z(const CWnd* pThis, RECT* pRect);
extern "C" unsigned long MS_ABI impl__GetExStyle_CWnd__QEBAKXZ(const CWnd* pThis);

extern "C" int MS_ABI impl__GetCaptionHeight_CDockablePane__UEBAHXZ(const void* pThis);
extern "C" int MS_ABI impl__HitTest_CDockablePane__UEAAHVCPoint__H_Z(
    void* pThis, long long point, int bDetectCaption);

// Same-file entry point, forward declared so OnPaneDividerMove can reach it the
// way retail does (retail calls it through this->vftable slot 0x80, which for an
// unsubclassed CPaneContainerManager is exactly that body).
extern "C" void MS_ABI impl__ResizePaneContainers_CPaneContainerManager__UEAAXVCRect__AEAPEAX_Z(
    void* pThis, const RECT* pRect, void** phdwp);
extern "C" int MS_ABI impl__GetVisiblePaneCount_CPaneContainerManager__UEBAHXZ(const void* pThis);

namespace {

// DYNAMIC_DOWNCAST, the way every list walk in the retail bodies open-codes it:
// `if (p != NULL && p->IsKindOf(pRTC)) use p; else use NULL;`.
void* DynDowncast(void* p, CRuntimeClass* pRTC) {
    if (p == nullptr || pRTC == nullptr) return nullptr;
    return impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(
               static_cast<const CObject*>(p), pRTC) ? p : nullptr;
}

} // namespace

// Symbol: ??0CPaneContainerManager@@QEAA@XZ
// Decoded from retail ??0CPaneContainerManager@@QEAA@XZ, entry RVA 0xa80b0 (mfc140.dll)
// (mfc140.dll): the ctor stores the CPaneContainerManager vftable at +0x00 and
// the CObList vftable at +0x08 / +0x40, zeroes both lists' head/tail/count/free/
// blocks words, stores 10 (CObList's default block size) into both m_nBlockSize
// slots (+0x38, +0x70), sets m_bDestroyRootContainer (+0x90) to 1 and NULLs
// m_pRootContainer (+0x78), m_pContainerRTC (+0x80), m_pDefaultSlider (+0x88)
// and m_pDockSite (+0x98).
//
// DEVIATION: the three vftable slots are left NULL instead. OpenMFC publishes no
// vtable for CPaneContainerManager (the class has no C++ declaration) and none
// for the CObList sub-objects that a caller could reach from here, so there is
// nothing correct to store; NULL at least turns a stray virtual call into a
// clean null dereference instead of a jump through uninitialised memory. Zeroing
// the scalar members is what makes every body below that reads m_pRootContainer
// and friends safe -- before this the object was left entirely uninitialised.
extern "C" void* MS_ABI impl___0CPaneContainerManager__QEAA_XZ(void* pThis) {
    const openmfc::detail::tables::InstallOnReturn installTable(pThis, openmfc::detail::tables::of::CPaneContainerManager);
    if (pThis == nullptr) return pThis;
    std::memset(pThis, 0, kSizeCPaneContainerManager);
    Field<INT_PTR>(pThis, kOffLstControlBars + 0x30) = 10;  // m_lstControlBars.m_nBlockSize
    Field<INT_PTR>(pThis, kOffLstSliders + 0x30)     = 10;  // m_lstSliders.m_nBlockSize
    Field<int>(pThis, kOffDestroyRootContainer)      = TRUE;
    std::lock_guard<std::mutex> lock(g_wave2Mutex);
    g_containerManagerPanes[pThis] = {};
    EraseSliderList(pThis);
    return pThis;
}
// Symbol: ??1CPaneContainerManager@@UEAA@XZ
extern "C" void* MS_ABI impl___1CPaneContainerManager__UEAA_XZ(void* pThis) {
    if (!pThis) return nullptr;
    // A Release may happen while an ancestor is walking the tree. Reclaim
    // detached, manager-owned nodes only once those walks have completed.
    std::vector<S_CPaneContainer*> released;
    {
        std::lock_guard<std::mutex> lock(g_wave2Mutex);
        for (auto* node : OwnedSplitNodes())
            if (node->m_pContainerManager == pThis && node->m_bReleased) released.push_back(node);
    }
    for (auto* node : released) DestroySplitNode(node);
    ForgetManagerReservations(pThis);
    void* root = Field<void*>(pThis, kOffRootContainer);
    if (root) {
        auto& node = *static_cast<S_CPaneContainer*>(root);
        DestroySplitChildren(node);
        if (Field<BOOL>(pThis, kOffDestroyRootContainer)) {
            SetLeaf(node, true, nullptr);
            SetLeaf(node, false, nullptr);
        }
        Field<void*>(pThis, kOffRootContainer) = nullptr;
    }
    if (root && Field<BOOL>(pThis, kOffDestroyRootContainer)) {
        if (Field<CRuntimeClass*>(pThis, kOffContainerRTC)) delete static_cast<CObject*>(root);
        else {
            impl___1CPaneContainer__UEAA_XZ(root);
            ::operator delete(root);
        }
    }
    std::vector<void*> sliders;
    {
        std::lock_guard<std::mutex> lock(g_wave2Mutex);
        g_containerManagerPanes.erase(pThis);
        sliders.swap(SliderList(pThis));
        EraseSliderList(pThis);
    }
    for (void* value : sliders) {
        auto* divider = static_cast<CPaneDivider*>(value);
        divider->m_dividerData.pContainerManager = nullptr;
        if (divider->m_hWnd) divider->DestroyWindow();
    }
    return pThis;
}
// Symbol: ?AddPane@CPaneContainerManager@@UEAAXPEAVCDockablePane@@@Z
extern "C" void MS_ABI impl__AddPane_CPaneContainerManager__UEAAXPEAVCDockablePane___Z(void* pThis, void* pPane) {
    if (auto* root = Root(pThis); pPane && root && !root->m_pLeftPane && !root->m_pLeftPaneContainer)
        SetLeaf(*root, true, pPane);
    std::lock_guard<std::mutex> lock(g_wave2Mutex);
    AddUniquePane(g_containerManagerPanes[pThis], pPane);
}
// Symbol: ?FindPane@CPaneContainerManager@@IEAAIVCPoint@@PEAPEAVCPane@@AEAPEAU__POSITION@@@Z
extern "C" unsigned int MS_ABI impl__FindPane_CPaneContainerManager__IEAAIVCPoint__PEAPEAVCPane__AEAPEAU__POSITION___Z(
    void* pThis, CPoint, void** ppPane, void** ppPos) {
    std::lock_guard<std::mutex> lock(g_wave2Mutex);
    void* foundPane = FirstPane(g_containerManagerPanes[pThis]);
    if (ppPane) *ppPane = foundPane;
    if (ppPos) *ppPos = nullptr;
    return foundPane != nullptr ? 1U : 0U;
}
// Symbol: ?FindPane@CPaneContainerManager@@IEAAIVCRect@@PEAPEAVCPane@@AEAPEAU__POSITION@@@Z
extern "C" unsigned int MS_ABI impl__FindPane_CPaneContainerManager__IEAAIVCRect__PEAPEAVCPane__AEAPEAU__POSITION___Z(
    void* pThis, const CRect&, void** ppPane, void** ppPos) {
    std::lock_guard<std::mutex> lock(g_wave2Mutex);
    void* foundPane = FirstPane(g_containerManagerPanes[pThis]);
    if (ppPane) *ppPane = foundPane;
    if (ppPos) *ppPos = nullptr;
    return foundPane != nullptr ? 1U : 0U;
}
CWnd* openmfc::detail::PaneContainerDockSite(const void* manager) {
    return manager ? Field<CWnd*>(manager, kOffDockSite) : nullptr;
}

std::vector<CDockablePane*> openmfc::detail::ContainerPanes(const void* manager) {
    std::vector<CDockablePane*> panes;
    std::lock_guard<std::mutex> lock(g_wave2Mutex);
    if (const auto* registered = PaneListLocked(manager)) {
        panes.reserve(registered->size());
        for (void* pane : *registered) panes.push_back(static_cast<CDockablePane*>(pane));
    }
    return panes;
}

bool openmfc::detail::ContainerHasPane(const void* manager, const CDockablePane* pane) {
    std::lock_guard<std::mutex> lock(g_wave2Mutex);
    const auto* registered = PaneListLocked(manager);
    return registered && std::find(registered->begin(), registered->end(), pane) != registered->end();
}

// Symbol: ?FindPaneContainer@CPaneContainerManager@@UEAAPEAVCPaneContainer@@PEAVCDockablePane@@AEAH@Z
extern "C" void* MS_ABI impl__FindPaneContainer_CPaneContainerManager__UEAAPEAVCPaneContainer__PEAVCDockablePane__AEAH_Z(
    void* pThis, void* pPane, int* pIndex) {
    if (pIndex) *pIndex = FALSE;
    auto* root = Root(pThis);
    if (!root || !pPane) return nullptr;
    for (int side : {0, 1}) {
        if (void* node = impl__FindSubPaneContainer_CPaneContainer__QEAAPEAV1_PEBVCObject__W4BC_FIND_CRITERIA_1__Z(
                root, pPane, side)) {
            if (pIndex) *pIndex = side == 0;
            return node;
        }
    }
    return nullptr;
}
// Symbol: ?GetFirstPane@CPaneContainerManager@@UEBAPEAVCBasePane@@XZ
extern "C" void* MS_ABI impl__GetFirstPane_CPaneContainerManager__UEBAPEAVCBasePane__XZ(void* pThis) {
    std::lock_guard<std::mutex> lock(g_wave2Mutex);
    return FirstPane(g_containerManagerPanes[pThis]);
}
// Symbol: ?GetFirstVisiblePane@CPaneContainerManager@@UEBAPEAVCWnd@@XZ
extern "C" void* MS_ABI impl__GetFirstVisiblePane_CPaneContainerManager__UEBAPEAVCWnd__XZ(void* pThis) {
    for (auto* pane : ContainerPanes(pThis)) {
        if (pane && (::GetWindowLongPtrW(pane->m_hWnd, GWL_STYLE) & WS_VISIBLE)) return pane;
    }
    return nullptr;
}

// Symbol: ?AddPaneAndPaneDivider@CPaneContainerManager@@IEAAHPEAVCDockablePane@@0PEAU__POSITION@@K@Z
extern "C" int MS_ABI impl__AddPaneAndPaneDivider_CPaneContainerManager__IEAAHPEAVCDockablePane__0PEAU__POSITION__K_Z(
    void* pThis, void* pBarOriginal, void* pBarToInsert, void*, unsigned long dwAlignment) {
    if (!Root(pThis) || !pBarToInsert || pBarOriginal == pBarToInsert) return FALSE;
    const DWORD side = dwAlignment & kCbrsAlignAny;
    const bool horizontal = side == kCbrsAlignTop || side == kCbrsAlignBottom;
    const bool insertFirst = side == kCbrsAlignLeft || side == kCbrsAlignTop;
    if (!horizontal && side != kCbrsAlignLeft && side != kCbrsAlignRight) return FALSE;

    int first = FALSE;
    auto* parent = static_cast<S_CPaneContainer*>(
        openmfc::detail::Virtual<37>(impl__FindPaneContainer_CPaneContainerManager__UEAAPEAVCPaneContainer__PEAVCDockablePane__AEAH_Z)(
            pThis, pBarOriginal, &first));
    auto* host = static_cast<CWnd*>(Field<void*>(pThis, kOffDockSite));
    auto* target = static_cast<CDockablePane*>(pBarOriginal);
    auto* pane = static_cast<CDockablePane*>(pBarToInsert);
    if (!parent || !host || !host->m_hWnd || !pane->m_hWnd || !target->m_hWnd ||
        ::GetParent(target->m_hWnd) != host->m_hWnd ||
        openmfc::detail::Virtual<37>(impl__FindPaneContainer_CPaneContainerManager__UEAAPEAVCPaneContainer__PEAVCDockablePane__AEAH_Z)(
            pThis, pane, nullptr)) return FALSE;

    RECT bounds{};
    if (!::GetWindowRect(target->m_hWnd, &bounds)) return FALSE;
    ::MapWindowPoints(nullptr, host->m_hWnd, reinterpret_cast<POINT*>(&bounds), 2);
    RECT sash = bounds;
    if (horizontal) sash.bottom = sash.top + kPaneDividerThickness;
    else sash.right = sash.left + kPaneDividerThickness;
    auto* node = new (std::nothrow) S_CPaneContainer{};
    if (!node) return FALSE;
    auto* divider = static_cast<CPaneDivider*>(
        impl__CreatePaneDivider_CPaneContainerManager__IEAAPEAVCPaneDivider__VCRect__KH_Z(
            pThis, &sash, horizontal ? kSliderStyleHorz : kSliderStyleVert, -1));
    if (!divider) {
        delete node;
        return FALSE;
    }
    if (::GetParent(pane->m_hWnd) != host->m_hWnd) {
        ::SetLastError(ERROR_SUCCESS);
        if (!::SetParent(pane->m_hWnd, host->m_hWnd) && ::GetLastError() != ERROR_SUCCESS) {
            divider->DestroyWindow();
            delete node;
            return FALSE;
        }
    }

    SetLeaf(*parent, first != FALSE, nullptr);
    void* leading = insertFirst ? pBarToInsert : pBarOriginal;
    void* trailing = insertFirst ? pBarOriginal : pBarToInsert;
    impl___0CPaneContainer__QEAA_PEAVCPaneContainerManager__PEAVCDockablePane__1PEAVCPaneDivider___Z(
        node, pThis, leading, trailing, divider);
    node->m_bDividerHorz = horizontal;
    node->m_nField60 = horizontal ? kSliderStyleHorz : kSliderStyleVert;
    node->m_pParentContainer = parent;
    (first ? parent->m_pLeftPaneContainer : parent->m_pRightPaneContainer) = node;
    if (auto* root = Root(pThis); ::IsRectEmpty(&root->m_rect74)) root->m_rect74 = bounds;
    auto* outer = Field<CPaneDivider*>(pThis, kOffDefaultSlider);
    {
        std::lock_guard<std::mutex> lock(g_wave2Mutex);
        OwnedSplitNodes().insert(node);
        // Keep the target's neighbors in the same order as the tree.
        auto order = [&](PaneState& state) {
            RemovePane(state, pane);
            auto pos = std::find(state.panes.begin(), state.panes.end(), target);
            if (pos != state.panes.end() && !insertFirst) ++pos;
            state.panes.insert(pos, pane);
        };
        order(g_containerManagerPanes[pThis]);
        if (outer) order(g_dividerPanes[outer]);
    }
    impl__SetDefaultPaneDivider_CDockablePane__QEAAXPEAUHWND_____Z(pane, outer ? outer->m_hWnd : nullptr);
    openmfc::detail::Virtual<20>(impl__Resize_CPaneContainer__UEAAXVCRect__AEAPEAXH_Z)(node, &bounds, nullptr, TRUE);
    return TRUE;
}

namespace {
struct MovedWindow {
    HWND hwnd;
    RECT bounds;
};

bool HasVisibleStyle(const CWnd* window) {
    return window && (::GetWindowLongPtrW(window->m_hWnd, GWL_STYLE) & WS_VISIBLE);
}

// Prepare the visible copy and any dividers the source will need if both
// branches retain hidden or reserved panes. Do not edit the source until the
// destination can take every moving HWND.
class PaneTreeCopy {
public:
    struct Branch {
        S_CPaneContainer* copy;
        bool remains;
    };

    Branch Prepare(S_CPaneContainer& original, bool keepEmptyBranches, bool isRoot = true) {
        auto branch = [&](void* pane, S_CPaneContainer* child, void*& movingPane) {
            if (child) return Prepare(*child, keepEmptyBranches, false);
            if (HasVisibleStyle(static_cast<CDockablePane*>(pane))) {
                panes.push_back(pane);
                movingPane = pane;
            }
            return Branch{nullptr, pane && !movingPane};
        };
        void* leftPane = nullptr;
        void* rightPane = nullptr;
        const auto left = branch(original.m_pLeftPane, original.m_pLeftPaneContainer, leftPane);
        const auto right = branch(original.m_pRightPane, original.m_pRightPaneContainer, rightPane);
        const bool remains = left.remains || right.remains || original.m_nRefCount != 0;
        auto* divider = static_cast<CPaneDivider*>(original.m_pSlider);
        const bool moveDivider = HasVisibleStyle(divider);
        if (!isRoot && !keepEmptyBranches && !leftPane && !rightPane && !left.copy && !right.copy && !moveDivider)
            return {nullptr, remains};

        auto copy = std::make_unique<S_CPaneContainer>();
        copy->m_pLeftPane = leftPane;
        copy->m_pRightPane = rightPane;
        copy->m_pLeftPaneContainer = left.copy;
        copy->m_pRightPaneContainer = right.copy;
        copy->m_pSlider = moveDivider ? divider : nullptr;
        if (moveDivider) sliders.push_back(divider);
        auto* result = copy.get();
        nodes.push_back({&original, std::move(copy), moveDivider && left.remains && right.remains});
        return {result, remains};
    }

    bool PrepareSourceDividers(void* manager) {
        for (auto& node : nodes) {
            if (!node.replaceDivider) continue;
            auto* divider = static_cast<CPaneDivider*>(node.copy->m_pSlider);
            RECT size{};
            if (!::GetClientRect(divider->m_hWnd, &size)) return false;
            node.replacement = static_cast<CPaneDivider*>(
                impl__CreatePaneDivider_CPaneContainerManager__IEAAPEAVCPaneDivider__VCRect__KH_Z(manager, &size,
                    divider->m_dividerData.dwDividerStyle & ~WS_VISIBLE, -1));
            if (!node.replacement) return false;
        }
        return true;
    }

    ~PaneTreeCopy() {
        for (const auto& node : nodes) {
            if (!node.replacement) continue;
            openmfc::detail::Virtual<35>(impl__RemovePaneDivider_CPaneContainerManager__UEAAXPEAVCPaneDivider___Z)(
                node.original->m_pContainerManager, node.replacement);
            node.replacement->DestroyWindow();
        }
    }

    void Commit(void* destination) {
        for (auto& node : nodes) {
            auto& original = *node.original;
            auto* copy = node.copy.release();
            const auto planned = *copy;
            impl___0CPaneContainer__QEAA_PEAVCPaneContainerManager__PEAVCDockablePane__1PEAVCPaneDivider___Z(
                copy, destination, nullptr, nullptr, nullptr);
            if (planned.m_pLeftPane) {
                SetLeaf(original, true, nullptr);
                SetLeaf(*copy, true, planned.m_pLeftPane);
            }
            if (planned.m_pRightPane) {
                SetLeaf(original, false, nullptr);
                SetLeaf(*copy, false, planned.m_pRightPane);
            }
            copy->m_nPercent = original.m_nPercent;
            copy->m_nField60 = original.m_nField60;
            copy->m_bDividerHorz = original.m_bDividerHorz;
            copy->m_rect64 = original.m_rect64;
            copy->m_rect74 = original.m_rect74;
            copy->m_pLeftPaneContainer = planned.m_pLeftPaneContainer;
            copy->m_pRightPaneContainer = planned.m_pRightPaneContainer;
            for (auto* child : {copy->m_pLeftPaneContainer, copy->m_pRightPaneContainer})
                if (child) child->m_pParentContainer = copy;
            if (auto* divider = static_cast<CPaneDivider*>(planned.m_pSlider)) {
                ::GetClientRect(divider->m_hWnd, &original.m_rect64);
                original.m_nField60 = divider->m_dividerData.dwDividerStyle;
                original.m_bDividerHorz = (original.m_nField60 & kSliderStyleHorz) != 0;
                original.m_pSlider = std::exchange(node.replacement, nullptr);
                copy->m_pSlider = divider;
                divider->m_dividerData.pContainerManager = destination;
            }
            std::lock_guard<std::mutex> lock(g_wave2Mutex);
            OwnedSplitNodes().insert(copy);
        }
    }

    std::vector<void*> panes;
    std::vector<void*> sliders;

private:
    struct Node {
        S_CPaneContainer* original;
        std::unique_ptr<S_CPaneContainer> copy;
        bool replaceDivider;
        CPaneDivider* replacement = nullptr;
    };
    std::vector<Node> nodes;
};

bool ReparentTreeWindows(std::vector<MovedWindow>& windows, HWND from, HWND to) {
    for (auto& window : windows) {
        if (!window.hwnd || ::GetParent(window.hwnd) != from || !::GetWindowRect(window.hwnd, &window.bounds))
            return false;
        ::MapWindowPoints(nullptr, from, reinterpret_cast<POINT*>(&window.bounds), 2);
    }
    if (from == to) return true;
    auto moved = windows.begin();
    for (; moved != windows.end(); ++moved) {
        ::SetLastError(ERROR_SUCCESS);
        if (!::SetParent(moved->hwnd, to) && ::GetLastError() != ERROR_SUCCESS) break;
    }
    if (moved == windows.end()) return true;
    while (moved != windows.begin()) {
        const auto& window = *--moved;
        ::SetParent(window.hwnd, from);
        const RECT& rect = window.bounds;
        ::SetWindowPos(window.hwnd, nullptr, rect.left, rect.top, rect.right - rect.left, rect.bottom - rect.top,
            SWP_NOZORDER | SWP_NOACTIVATE);
    }
    return false;
}

void ChangeTreeManager(S_CPaneContainer& node, void* manager) {
    node.m_pContainerManager = manager;
    if (auto* divider = static_cast<CPaneDivider*>(node.m_pSlider)) divider->m_dividerData.pContainerManager = manager;
    for (auto* child : {node.m_pLeftPaneContainer, node.m_pRightPaneContainer}) {
        if (child) ChangeTreeManager(*child, manager);
    }
}

bool HasOwnedChildren(const S_CPaneContainer& node) {
    for (auto* child : {node.m_pLeftPaneContainer, node.m_pRightPaneContainer}) {
        if (child && (!IsOwnedSplitNode(child) || !HasOwnedChildren(*child))) return false;
    }
    return true;
}

void ReconcileSliderIDs(const std::vector<void*>& sliders, HWND host) {
    std::unordered_set<HWND> transferred;
    for (void* value : sliders) transferred.insert(static_cast<CPaneDivider*>(value)->m_hWnd);
    std::unordered_set<UINT> ids;
    for (HWND child = ::GetWindow(host, GW_CHILD); child; child = ::GetWindow(child, GW_HWNDNEXT)) {
        if (!transferred.count(child)) ids.insert(static_cast<UINT>(::GetDlgCtrlID(child)));
    }
    for (void* value : sliders) {
        auto* divider = static_cast<CPaneDivider*>(value);
        UINT id = divider->m_dividerData.nID;
        while (!ids.insert(id).second) ++id;
        divider->m_dividerData.nID = id;
        ::SetWindowLongPtrW(divider->m_hWnd, GWLP_ID, id);
    }
}

bool TransferPaneTree(void* destination, void* source, CDockablePane* target, DWORD alignment, bool outerEdge,
    bool copyVisible) {
    auto* dest = Root(destination);
    auto* src = Root(source);
    if (!src || !dest || src == dest) return false;
    if (!copyVisible && (impl__GetTotalReferenceCount_CPaneContainer__QEBAHXZ(src) || !HasOwnedChildren(*src)))
        return false;
    auto* from = Field<CWnd*>(source, kOffDockSite);
    auto* to = Field<CWnd*>(destination, kOffDockSite);
    if (!from || !to || !from->m_hWnd || !to->m_hWnd) return false;
    auto panes = ContainerPanes(source);
    if (panes.empty()) return false;

    S_CPaneContainer* parent = dest;
    int leading = TRUE;
    RECT bounds{};
    if (target) {
        parent = static_cast<S_CPaneContainer*>(
            openmfc::detail::Virtual<37>(impl__FindPaneContainer_CPaneContainerManager__UEAAPEAVCPaneContainer__PEAVCDockablePane__AEAH_Z)(
                destination, target, &leading));
        if (!parent || !::GetWindowRect(target->m_hWnd, &bounds) || ::GetParent(target->m_hWnd) != to->m_hWnd)
            return false;
        ::MapWindowPoints(nullptr, to->m_hWnd, reinterpret_cast<POINT*>(&bounds), 2);
    } else {
        if (dest->m_pLeftPane || dest->m_pRightPane || dest->m_pLeftPaneContainer ||
            dest->m_pRightPaneContainer || !::GetClientRect(to->m_hWnd, &bounds)) return false;
    }
    const bool horizontal = alignment == kCbrsAlignTop || alignment == kCbrsAlignBottom;
    const bool incomingFirst = alignment == kCbrsAlignLeft || alignment == kCbrsAlignTop;
    if (target && !horizontal && !incomingFirst && alignment != kCbrsAlignRight) return false;

    PaneTreeCopy copy;
    auto moved = copyVisible ? nullptr : std::make_unique<S_CPaneContainer>();
    auto* attached = copyVisible ? copy.Prepare(*src, false).copy : moved.get();
    if (copyVisible) {
        const std::unordered_set<void*> movingPanes(copy.panes.begin(), copy.panes.end());
        panes.erase(std::remove_if(panes.begin(), panes.end(), [&](CDockablePane* pane) {
            return !movingPanes.count(pane);
        }), panes.end());
        if (panes.empty() || panes.size() != copy.panes.size()) return false;
    }
    std::vector<MovedWindow> windows;
    for (auto* pane : panes) {
        if (!pane || !pane->CanBeDocked() || pane->IsAutoHideMode() ||
            (target && !target->CanAcceptPane(pane))) return false;
        windows.push_back({pane->m_hWnd});
    }
    auto sliders = std::move(copy.sliders);
    if (!copyVisible) {
        std::lock_guard<std::mutex> guard(g_wave2Mutex);
        sliders = SliderList(source);
    }
    for (void* slider : sliders) windows.push_back({static_cast<CPaneDivider*>(slider)->m_hWnd});
    if (copyVisible && !copy.PrepareSourceDividers(source)) return false;
    auto join = target ? std::make_unique<S_CPaneContainer>() : nullptr;
    CPaneDivider* sash = nullptr;
    if (join) {
        const RECT initial{0, 0, kPaneDividerThickness, kPaneDividerThickness};
        sash = static_cast<CPaneDivider*>(
            impl__CreatePaneDivider_CPaneContainerManager__IEAAPEAVCPaneDivider__VCRect__KH_Z(
                destination, &initial, horizontal ? kSliderStyleHorz : kSliderStyleVert, -1));
        if (!sash) return false;
    }

    RECT sourceBounds{};
    ::GetClientRect(from->m_hWnd, &sourceBounds);
    if (!ReparentTreeWindows(windows, from->m_hWnd, to->m_hWnd)) {
        if (sash) sash->DestroyWindow();
        return false;
    }

    if (from != to) ReconcileSliderIDs(sliders, to->m_hWnd);
    if (join) {
        impl___0CPaneContainer__QEAA_PEAVCPaneContainerManager__PEAVCDockablePane__1PEAVCPaneDivider___Z(
            join.get(), destination, nullptr, nullptr, nullptr);
    }
    if (copyVisible) {
        copy.Commit(destination);
    } else {
        impl___0CPaneContainer__QEAA_PEAVCPaneContainerManager__PEAVCDockablePane__1PEAVCPaneDivider___Z(
            attached, destination, nullptr, nullptr, nullptr);
        const auto attachLeaf = [&](bool first, void* pane) {
            SetLeaf(*src, first, nullptr);
            SetLeaf(*attached, first, pane);
        };
        attachLeaf(true, src->m_pLeftPane);
        attachLeaf(false, src->m_pRightPane);
        attached->m_pLeftPaneContainer = std::exchange(src->m_pLeftPaneContainer, nullptr);
        attached->m_pRightPaneContainer = std::exchange(src->m_pRightPaneContainer, nullptr);
        attached->m_pSlider = std::exchange(src->m_pSlider, nullptr);
        attached->m_bDividerHorz = src->m_bDividerHorz;
        attached->m_nPercent = src->m_nPercent;
        attached->m_nField60 = src->m_nField60;
        for (auto* child : {attached->m_pLeftPaneContainer, attached->m_pRightPaneContainer})
            if (child) child->m_pParentContainer = attached;
        ChangeTreeManager(*attached, destination);
    }

    auto* divider = Field<CPaneDivider*>(destination, kOffDefaultSlider);
    auto* oldDivider = Field<CPaneDivider*>(source, kOffDefaultSlider);
    {
        std::lock_guard<std::mutex> guard(g_wave2Mutex);
        if (moved) OwnedSplitNodes().insert(moved.release());
        if (join) OwnedSplitNodes().insert(join.get());
        auto removeMovedPanes = [&](PaneState& state) {
            for (auto* pane : panes) RemovePane(state, pane);
        };
        removeMovedPanes(g_containerManagerPanes[source]);
        if (oldDivider) removeMovedPanes(g_dividerPanes[oldDivider]);
        auto& receiving = SliderList(destination);
        receiving.insert(receiving.end(), sliders.begin(), sliders.end());
        auto& remaining = SliderList(source);
        for (auto* slider : sliders)
            remaining.erase(std::remove(remaining.begin(), remaining.end(), slider), remaining.end());
    }

    if (join) {
        SetLeaf(*parent, leading != FALSE, nullptr);
        auto* split = join.release();
        split->m_pSlider = sash;
        split->m_bDividerHorz = horizontal;
        split->m_nField60 = horizontal ? kSliderStyleHorz : kSliderStyleVert;
        SetLeaf(*split, !incomingFirst, target);
        (incomingFirst ? split->m_pLeftPaneContainer : split->m_pRightPaneContainer) = attached;
        attached->m_pParentContainer = split;
        attached = split;
    }
    attached->m_pParentContainer = parent;
    (leading ? parent->m_pLeftPaneContainer : parent->m_pRightPaneContainer) = attached;
    if (::IsRectEmpty(&dest->m_rect74) && parent == dest) dest->m_rect74 = bounds;

    {
        std::lock_guard<std::mutex> guard(g_wave2Mutex);
        auto insert = [&](PaneState& state) {
            auto position = std::find(state.panes.begin(), state.panes.end(), target);
            if (position != state.panes.end() && !incomingFirst) ++position;
            state.panes.insert(position, panes.begin(), panes.end());
        };
        insert(g_containerManagerPanes[destination]);
        if (divider) insert(g_dividerPanes[divider]);
    }
    for (auto* pane : panes) AdoptTransferredPane(*pane, *to, from, divider);
    const bool sourceEmpty = ContainerPanes(source).empty();
    if (oldDivider) {
        if (sourceEmpty && !impl__GetTotalReferenceCount_CPaneContainer__QEBAHXZ(src))
            DestroySplitChildren(*src);
        if (!DividerHasVisiblePanes(oldDivider)) ::ShowWindow(oldDivider->m_hWnd, SW_HIDE);
        RefreshDividerPanes(oldDivider);
    }
    if (from->IsKindOf(RUNTIME_CLASS(CPaneFrameWnd))) {
        if (sourceEmpty) ::PostMessageW(from->m_hWnd, impl__AFX_WM_CHECKEMPTYMINIFRAME__3IA, 0, 0);
        else if (!impl__IsVisible_CPaneContainer__QEBAHXZ(src)) ::ShowWindow(from->m_hWnd, SW_HIDE);
    }

    if (divider) {
        CGlobalUtils utils;
        auto* manager = utils.GetDockingManager(to);
        if (manager && !target) {
            const DWORD side = divider->GetPaneAlignment();
            const LONG size = (side == kCbrsAlignLeft || side == kCbrsAlignRight)
                ? sourceBounds.right - sourceBounds.left : sourceBounds.bottom - sourceBounds.top;
            RegisterFrameEdgeDivider(*manager, *divider, (std::max)(1L, size), outerEdge, nullptr);
        }
        RefreshDividerPanes(divider);
        if (manager) manager->RecalcLayout();
    } else {
        openmfc::detail::Virtual<20>(impl__Resize_CPaneContainer__UEAAXVCRect__AEAPEAXH_Z)(attached, &bounds, nullptr, TRUE);
    }
    return true;
}
}

S_CPaneContainer* openmfc::detail::CopyVisiblePaneContainer(S_CPaneContainer& source, S_CPaneContainer* parent) {
    PaneTreeCopy copy;
    auto* root = copy.Prepare(source, true).copy;
    copy.Commit(source.m_pContainerManager);
    root->m_pParentContainer = parent;
    return root;
}

// Symbol: ?AddPaneContainerManager@CPaneContainerManager@@UEAAHAEAV1@H@Z
extern "C" int MS_ABI impl__AddPaneContainerManager_CPaneContainerManager__UEAAHAEAV1_H_Z(
    void* pThis, void* pSrcManager, int bOuterEdge) {
    return TransferPaneTree(pThis, pSrcManager, nullptr, 0, bOuterEdge != FALSE, true);
}

// Symbol: ?AddPaneContainerManager@CPaneContainerManager@@UEAAHPEAVCDockablePane@@KAEAV1@H@Z
extern "C" int MS_ABI impl__AddPaneContainerManager_CPaneContainerManager__UEAAHPEAVCDockablePane__KAEAV1_H_Z(
    void* pThis, void* pTargetControlBar, unsigned long dwAlignment, void* pSrcManager, int bCopy) {
    return pTargetControlBar && TransferPaneTree(pThis, pSrcManager,
        static_cast<CDockablePane*>(pTargetControlBar), dwAlignment & kCbrsAlignAny, false, bCopy != FALSE);
}

CDockablePane* openmfc::detail::MergeContainerTabs(CDockablePane& target, void* sourceManager) {
    if (!Root(sourceManager)) return nullptr;
    auto* sourceHost = Field<CWnd*>(sourceManager, kOffDockSite);
    return sourceHost && ::IsWindow(sourceHost->m_hWnd)
        ? AttachContainerTabs(target, *sourceHost, ContainerPanes(sourceManager), sourceManager) : nullptr;
}

// Symbol: ?AddPaneContainerManagerToDockablePane@CPaneContainerManager@@UEAAHPEAVCDockablePane@@AEAV1@@Z
// The retail entry walks the visible source leaves and attaches them to the
// target's tab group. Require the target to participate in this manager's tree.
extern "C" int MS_ABI impl__AddPaneContainerManagerToDockablePane_CPaneContainerManager__UEAAHPEAVCDockablePane__AEAV1__Z(
    void* pThis, void* pTargetControlBar, void* pSrcManager) {
    auto* target = static_cast<CDockablePane*>(pTargetControlBar);
    return target && pThis != pSrcManager && ContainerHasPane(pThis, target) &&
        openmfc::detail::Virtual<37>(impl__FindPaneContainer_CPaneContainerManager__UEAAPEAVCPaneContainer__PEAVCDockablePane__AEAH_Z)(
            pThis, target, nullptr) && MergeContainerTabs(*target, pSrcManager);
}

// Symbol: ?AddPanesToList@CPaneContainerManager@@QEAAXPEAVCObList@@0@Z
// Decoded from retail ?AddPanesToList@CPaneContainerManager@@QEAAXPEAVCObList@@0@Z,
// entry RVA 0xaa960 (mfc140.dll):
//
//   if (plstControlBars != NULL)
//       for (each object o in m_lstControlBars) {
//           CWnd* p = DYNAMIC_DOWNCAST(CWnd, o);
//           if (p->GetStyle() & WS_VISIBLE) plstControlBars->AddTail(p);
//       }
//   if (plstSliders != NULL)
//       for (each object o in m_lstSliders) { ... same, into plstSliders ... }
//
// (the RTTI pointer loaded before each IsKindOf is RUNTIME_CLASS(CWnd) at
// 0x1803352d0 in mfc140.dll; the WS_VISIBLE test is `bt $0x1c,%eax` on the
// GetStyle result).
//
// DEVIATION: retail calls GetStyle on the downcast result even when the downcast
// produced NULL; this skips those entries instead of faulting. The destination
// lists are real caller-owned CObLists, so those AddTail calls go through the
// CObList export.
extern "C" void MS_ABI impl__AddPanesToList_CPaneContainerManager__QEAAXPEAVCObList__0_Z(
    void* pThis, void* plstControlBars, void* plstSliders) {
    if (pThis == nullptr) return;
    std::lock_guard<std::mutex> lock(g_wave2Mutex);
    if (plstControlBars != nullptr) {
        auto* pWndClass = RUNTIME_CLASS(CWnd);
        std::vector<void*>* panes = PaneListLocked(pThis);
        if (panes != nullptr) {
            for (void* obj : *panes) {
                void* pWnd = DynDowncast(obj, pWndClass);
                if (pWnd == nullptr) continue;
                if (impl__GetStyle_CWnd__QEBAKXZ(static_cast<const CWnd*>(pWnd)) & WS_VISIBLE) {
                    static_cast<CObList*>(plstControlBars)->AddTail(static_cast<CObject*>(pWnd));
                }
            }
        }
    }
    if (plstSliders != nullptr) {
        for (void* obj : SliderList(pThis)) {
            auto* divider = static_cast<CPaneDivider*>(obj);
            if (divider->GetStyle() & WS_VISIBLE)
                static_cast<CObList*>(plstSliders)->AddTail(divider);
        }
    }
}

// Symbol: ?AddPaneToList@CPaneContainerManager@@QEAAXPEAVCDockablePane@@@Z
// Decoded from retail ?AddPaneToList@CPaneContainerManager@@QEAAXPEAVCDockablePane@@@Z,
// entry RVA 0xaad0 -- correction, entry RVA 0xaaad0 (mfc140.dll). The whole body
// is `add $0x8,%rcx; jmp CObList::AddTail`, i.e. m_lstControlBars.AddTail(pBar).
//
// DEVIATION: AddUniquePane, the helper the rest of this file's pane bookkeeping
// uses, drops a pane that is already in the list; retail's AddTail would append
// a duplicate.
extern "C" void MS_ABI impl__AddPaneToList_CPaneContainerManager__QEAAXPEAVCDockablePane___Z(
    void* pThis, void* pPane) {
    if (pThis == nullptr) return;
    std::lock_guard<std::mutex> lock(g_wave2Mutex);
    AddUniquePane(g_containerManagerPanes[pThis], pPane);
}

namespace {
void CollectPaneOrder(const S_CPaneContainer& node, std::vector<void*>& panes) {
    if (node.m_pLeftPane) panes.push_back(node.m_pLeftPane);
    if (node.m_pLeftPaneContainer) CollectPaneOrder(*node.m_pLeftPaneContainer, panes);
    if (node.m_pRightPane) panes.push_back(node.m_pRightPane);
    if (node.m_pRightPaneContainer) CollectPaneOrder(*node.m_pRightPaneContainer, panes);
}

void InsertInPaneOrder(PaneState& state, const std::vector<void*>& treeOrder, void* pane) {
    RemovePane(state, pane);
    auto next = std::find(treeOrder.begin(), treeOrder.end(), pane);
    if (next != treeOrder.end()) {
        for (++next; next != treeOrder.end(); ++next) {
            const auto successor = std::find(state.panes.begin(), state.panes.end(), *next);
            if (successor != state.panes.end()) {
                state.panes.insert(successor, pane);
                return;
            }
        }
    }
    state.panes.push_back(pane);
}
}

// Symbol: ?AddPaneToRecentPaneContainer@CPaneContainerManager@@UEAAPEAVCDockablePane@@PEAV2@PEAVCPaneContainer@@@Z
extern "C" void* MS_ABI impl__AddPaneToRecentPaneContainer_CPaneContainerManager__UEAAPEAVCDockablePane__PEAV2_PEAVCPaneContainer___Z(
    void* pThis, void* pBarToAdd, void* pRecentContainer) {
    auto* root = Root(pThis);
    auto* pane = static_cast<CDockablePane*>(pBarToAdd);
    if (!root || !pane || !pane->m_hWnd) return nullptr;
    if (!pRecentContainer) {
        impl__AfxThrowInvalidArgException__YAXXZ();
        return nullptr;
    }
    constexpr int findByContainer = 3;
    auto* node = static_cast<S_CPaneContainer*>(
        impl__FindSubPaneContainer_CPaneContainer__QEAAPEAV1_PEBVCObject__W4BC_FIND_CRITERIA_1__Z(
            root, pRecentContainer, findByContainer));
    auto* host = Field<CWnd*>(pThis, kOffDockSite);
    if (!node || !host || !host->m_hWnd) return nullptr;
    if (void* present = openmfc::detail::Virtual<37>(impl__FindPaneContainer_CPaneContainerManager__UEAAPEAVCPaneContainer__PEAVCDockablePane__AEAH_Z)(
            pThis, pane, nullptr)) return present == node ? pane : nullptr;

    auto* outer = Field<CPaneDivider*>(pThis, kOffDefaultSlider);
    const auto& recent = pane->m_recentDockInfo.m_layout;
    bool leading = (outer ? recent.m_recentSliderInfo : recent.m_recentMiniFrameInfo).m_bIsRecentLeftBar != FALSE;
    {
        std::lock_guard<std::mutex> lock(g_wave2Mutex);
        if (const auto found = PaneReservations().find(pane); found != PaneReservations().end()) {
            if (found->second.manager != pThis || found->second.container != node) return nullptr;
            leading = found->second.leading;
        }
    }
    if (leading ? node->m_pLeftPane || node->m_pLeftPaneContainer : node->m_pRightPane || node->m_pRightPaneContainer)
        return nullptr;

    CPaneDivider* replacement = nullptr;
    if (node->m_nField60 && !node->m_pSlider) {
        const RECT sash{0, 0, kPaneDividerThickness, kPaneDividerThickness};
        replacement = static_cast<CPaneDivider*>(
            impl__CreatePaneDivider_CPaneContainerManager__IEAAPEAVCPaneDivider__VCRect__KH_Z(
                pThis, &sash, node->m_nField60, -1));
        if (!replacement) return nullptr;
    }
    if (::GetParent(pane->m_hWnd) != host->m_hWnd) {
        ::SetLastError(ERROR_SUCCESS);
        if (!::SetParent(pane->m_hWnd, host->m_hWnd) && ::GetLastError() != ERROR_SUCCESS) {
            if (replacement) replacement->DestroyWindow();
            return nullptr;
        }
    }

    if (replacement) node->m_pSlider = replacement;
    SetLeaf(*node, leading, pane);
    TakePaneReservation(*pane);
    std::vector<void*> order;
    CollectPaneOrder(*root, order);
    {
        std::lock_guard<std::mutex> lock(g_wave2Mutex);
        InsertInPaneOrder(g_containerManagerPanes[pThis], order, pane);
        if (outer) InsertInPaneOrder(g_dividerPanes[outer], order, pane);
    }
    if (outer) {
        impl__SetDefaultPaneDivider_CDockablePane__QEAAXPEAUHWND_____Z(pane, outer->m_hWnd);
        RefreshDividerPanes(outer);
    }
    return pane;
}

// Symbol: ?CalcRects@CPaneContainerManager@@QEAAXAEAVCRect@@00AEAKKVCSize@@2@Z
// Decoded from retail ?CalcRects@CPaneContainerManager@@QEAAXAEAVCRect@@00AEAKKVCSize@@2@Z,
// entry RVA 0xa95d0 (mfc140.dll), 113 instructions, all of them pure integer
// geometry -- no call, no member of `this` is touched. The shipping
// afxpanecontainermanager.h declares it
//   void CalcRects(CRect& rectOriginal, CRect& rectInserted, CRect& rectSlider,
//                  DWORD& dwSliderStyle, DWORD dwAlignment,
//                  CSize sizeMinOriginal, CSize sizeMinInserted);
// and the argument slots the body reads match that exactly: rdx = rectOriginal,
// r8 = rectInserted, r9 = rectSlider, [rsp+0x28] = &dwSliderStyle,
// [rsp+0x30] = dwAlignment, [rsp+0x40] = sizeMinInserted. The sizeMinOriginal
// slot at [rsp+0x38] is never read -- that parameter is dead in retail.
//
//   // 0xa95d5..0xa960a -- grow rectInserted to sizeMinInserted
//   if (rectInserted.Width()  < sizeMinInserted.cx)
//       rectInserted.right  = rectInserted.left + sizeMinInserted.cx;
//   if (rectInserted.Height() < sizeMinInserted.cy)
//       rectInserted.bottom = rectInserted.top  + sizeMinInserted.cy;
//
//   int nSize; DWORD dwStyle;
//   if (dwAlignment & (CBRS_ALIGN_TOP | CBRS_ALIGN_BOTTOM))   // test $0xa000
//   {                                                         // 0xa9618
//       dwStyle = CPaneDivider::SS_HORZ;                      // ebx = 1
//       rectInserted.left  = rectSlider.left  = rectOriginal.left;
//       rectInserted.right = rectSlider.right = rectOriginal.right;
//       nSize = min(rectInserted.Height(), rectOriginal.Height() / 2);
//   }
//   else                                                      // 0xa9650
//   {
//       dwStyle = CPaneDivider::SS_VERT;                      // ebx = 2
//       rectInserted.top    = rectSlider.top    = rectOriginal.top;
//       rectInserted.bottom = rectSlider.bottom = rectOriginal.bottom;
//       nSize = min(rectInserted.Width(), rectOriginal.Width() / 2);
//   }
//   dwSliderStyle = dwStyle;                                  // 0xa9693, once,
//                                                             // after the branch
//   const int nDiv = CPaneDivider::m_nDefaultWidth;           // 0x1803aab0c
//   switch (dwAlignment & CBRS_ALIGN_ANY) {                   // 0xa968c
//   case CBRS_ALIGN_LEFT:                                     // 0xa9737
//       rectInserted.left  = rectOriginal.left;
//       rectInserted.right = rectOriginal.left + nSize;
//       rectOriginal.left  = rectOriginal.left + nDiv + nSize;
//       rectSlider.left    = rectInserted.right;
//       rectSlider.right   = rectOriginal.left;   break;
//   case CBRS_ALIGN_TOP:                                      // 0xa970a
//       rectInserted.top    = rectOriginal.top;
//       rectInserted.bottom = rectOriginal.top + nSize;
//       rectOriginal.top    = rectOriginal.top + nDiv + nSize;
//       rectSlider.top      = rectInserted.bottom;
//       rectSlider.bottom   = rectOriginal.top;   break;
//   case CBRS_ALIGN_RIGHT:                                    // 0xa96e7
//       rectInserted.right = rectOriginal.right;
//       rectInserted.left  = rectOriginal.right - nSize;
//       rectOriginal.right = rectOriginal.right - nDiv - nSize;
//       rectSlider.left    = rectOriginal.right;
//       rectSlider.right   = rectInserted.left;   break;
//   case CBRS_ALIGN_BOTTOM:                                   // 0xa96c1
//       rectInserted.top    = rectOriginal.bottom - nSize;
//       rectInserted.bottom = rectOriginal.bottom;
//       rectOriginal.bottom = rectOriginal.bottom - nSize - nDiv;
//       rectSlider.top      = rectOriginal.bottom;
//       rectSlider.bottom   = rectInserted.top;   break;
//   default: break;                                           // 0xa975d
//   }
//
// Note the asymmetry in the two `nSize` computations is retail's, not a
// transcription slip: the top/bottom path compares rectInserted.Height()
// against rectOriginal.Height()/2 with `cmovle` on the inserted value, the
// left/right path compares rectInserted.Width() against rectOriginal.Width()/2
// with `cmovle` on the same side. Both are min(); the halving is the signed
// `cltd; sub %edx,%eax; sar $1,%eax` idiom, i.e. division truncating toward
// zero, which is what C++ `/ 2` does.
//
// DEVIATION: the three CRect& parameters are NULL-checked (retail would fault),
// and &dwSliderStyle is too. The generated stub's parameter list omitted the
// implicit `this` and mistyped both CSize slots; the list below is the
// retail-correct one, with each 8-byte CSize taken as a packed 64-bit value the
// way retail reads it (`mov 0x40(%rsp),%rax` for cx, `shr $0x20,%rax` for cy).
extern "C" void MS_ABI impl__CalcRects_CPaneContainerManager__QEAAXAEAVCRect__00AEAKKVCSize__2_Z(
    void* pThis, RECT* pRectOriginal, RECT* pRectInserted, RECT* pRectSlider,
    unsigned long* pdwSliderStyle, unsigned long dwAlignment,
    unsigned long long sizeMinOriginal, unsigned long long sizeMinInserted) {
    (void)pThis;             // retail never dereferences `this` here either
    (void)sizeMinOriginal;   // dead parameter in retail -- see above
    if (pRectOriginal == nullptr || pRectInserted == nullptr || pRectSlider == nullptr) return;

    const LONG cxMinInserted = static_cast<LONG>(sizeMinInserted & 0xffffffffULL);
    const LONG cyMinInserted = static_cast<LONG>(sizeMinInserted >> 32);
    if (pRectInserted->right - pRectInserted->left < cxMinInserted) {
        pRectInserted->right = pRectInserted->left + cxMinInserted;
    }
    if (pRectInserted->bottom - pRectInserted->top < cyMinInserted) {
        pRectInserted->bottom = pRectInserted->top + cyMinInserted;
    }

    unsigned long dwStyle;
    LONG nSize;
    if ((dwAlignment & (kCbrsAlignTop | kCbrsAlignBottom)) != 0) {
        dwStyle = kSliderStyleHorz;
        pRectSlider->left  = pRectInserted->left  = pRectOriginal->left;
        pRectSlider->right = pRectInserted->right = pRectOriginal->right;
        const LONG nHalf = (pRectOriginal->bottom - pRectOriginal->top) / 2;
        const LONG nHave = pRectInserted->bottom - pRectInserted->top;
        nSize = nHave <= nHalf ? nHave : nHalf;
    } else {
        dwStyle = kSliderStyleVert;
        pRectSlider->top    = pRectInserted->top    = pRectOriginal->top;
        pRectSlider->bottom = pRectInserted->bottom = pRectOriginal->bottom;
        const LONG nHalf = (pRectOriginal->right - pRectOriginal->left) / 2;
        const LONG nHave = pRectInserted->right - pRectInserted->left;
        nSize = nHave <= nHalf ? nHave : nHalf;
    }
    if (pdwSliderStyle != nullptr) *pdwSliderStyle = dwStyle;

    const LONG nDiv = impl__m_nDefaultWidth_CPaneDivider__2HA;
    switch (dwAlignment & kCbrsAlignAny) {
    case kCbrsAlignLeft:
        pRectInserted->left  = pRectOriginal->left;
        pRectInserted->right = pRectOriginal->left + nSize;
        pRectOriginal->left  = pRectOriginal->left + nDiv + nSize;
        pRectSlider->left    = pRectInserted->right;
        pRectSlider->right   = pRectOriginal->left;
        break;
    case kCbrsAlignTop:
        pRectInserted->top    = pRectOriginal->top;
        pRectInserted->bottom = pRectOriginal->top + nSize;
        pRectOriginal->top    = pRectOriginal->top + nDiv + nSize;
        pRectSlider->top      = pRectInserted->bottom;
        pRectSlider->bottom   = pRectOriginal->top;
        break;
    case kCbrsAlignRight:
        pRectInserted->right = pRectOriginal->right;
        pRectInserted->left  = pRectOriginal->right - nSize;
        pRectOriginal->right = pRectOriginal->right - nDiv - nSize;
        pRectSlider->left    = pRectOriginal->right;
        pRectSlider->right   = pRectInserted->left;
        break;
    case kCbrsAlignBottom:
        pRectInserted->top    = pRectOriginal->bottom - nSize;
        pRectInserted->bottom = pRectOriginal->bottom;
        pRectOriginal->bottom = pRectOriginal->bottom - nSize - nDiv;
        pRectSlider->top      = pRectOriginal->bottom;
        pRectSlider->bottom   = pRectInserted->top;
        break;
    default:
        break;
    }
}

// Symbol: ?CanBeAttached@CPaneContainerManager@@UEBAHXZ
// Decoded from retail ?CanBeAttached@CPaneContainerManager@@UEBAHXZ, entry RVA
// 0xaada0 (mfc140.dll):
//
//   for (each object o in m_lstControlBars) {
//       CBasePane* p = DYNAMIC_DOWNCAST(CBasePane, o);
//       if (!p->CanBeAttached()) return FALSE;      // CBasePane vtable +0x328
//   }
//   return TRUE;                                    // TRUE for an empty list too
//
// CBasePane vtable slot +0x328 is CanBeAttached: in mfc140.dll's CBasePane
// vftable (0x1802d9fa8) it is the shared `xor %eax,%eax; ret` body at 0x7260,
// matching afxbasepane.h's inline `virtual BOOL CanBeAttached() const
// { return FALSE; }`, and CDockablePane's vftable (0x1802e3068) overrides the
// same slot with the shared `mov $1,%eax; ret` body at 0x3ae0.
//
// DEVIATIONS: OpenMFC's CBasePane::CanBeAttached returns TRUE, unlike retail's
// inline base implementation, which returns FALSE. Dispatch through the local
// virtual only for CDockablePane descendants (whose override returns TRUE); a
// valid non-CDockable CBasePane returns retail's default FALSE. Custom
// non-CDockable overrides are not represented. Retail also calls through a
// NULL `this` when the downcast fails; those entries are skipped here.
extern "C" int MS_ABI impl__CanBeAttached_CPaneContainerManager__UEBAHXZ(const void* pThis) {
    if (pThis == nullptr) return TRUE;
    CRuntimeClass* pBasePaneClass = impl__GetThisClass_CBasePane__SAPEAUCRuntimeClass__XZ();
    CRuntimeClass* pDockablePaneClass = impl__GetThisClass_CDockablePane__SAPEAUCRuntimeClass__XZ();
    std::lock_guard<std::mutex> lock(g_wave2Mutex);
    std::vector<void*>* panes = PaneListLocked(pThis);
    if (panes == nullptr) return TRUE;
    for (void* obj : *panes) {
        void* p = DynDowncast(obj, pBasePaneClass);
        if (p == nullptr) continue;
        if (DynDowncast(p, pDockablePaneClass) == nullptr) return FALSE;
        if (!static_cast<const CBasePane*>(p)->CanBeAttached()) return FALSE;
    }
    return TRUE;
}

// Symbol: ?CheckAndRemoveNonValidPane@CPaneContainerManager@@QEAAHPEAVCWnd@@@Z
// Decoded from retail ?CheckAndRemoveNonValidPane@CPaneContainerManager@@QEAAHPEAVCWnd@@@Z,
// entry RVA 0xaad00 (mfc140.dll):
//
//   if (pWnd != NULL) {
//       int nID = pWnd->GetDlgCtrlID();
//       if (::IsWindow(pWnd->m_hWnd) && nID != -1) return TRUE;
//       if (pWnd->IsKindOf(RUNTIME_CLASS(CBaseTabbedPane)) &&
//           ((CBaseTabbedPane*)pWnd)->GetTabsNum() > 0)   // vtable +0x758
//           return TRUE;
//   }
//   POSITION pos = m_lstControlBars.Find(pWnd);     // open-coded walk, 0xaad68
//   if (pos != NULL) m_lstControlBars.RemoveAt(pos); // 0xaad87 -> 0x2306f0
//   return FALSE;
//
// Only the FIRST node whose data equals pWnd is unlinked (the open-coded Find
// stops at the first match); this body erases the first match only, too.
//
// (All addresses in this note are mfc140.dll VAs/RVAs, not mfc140u ones.
// ::IsWindow is the import at 0x1802c5390, resolved with iat.py; the RTTI
// pointer is RUNTIME_CLASS(CBaseTabbedPane) at 0x1802db168; vtable +0x758 in
// CBaseTabbedPane's vftable 0x1802db2a8 is the body at 0x12eb0, which is exactly
// afxbasetabbedpane.h's inline `GetTabsNum()` --
// `m_pTabWnd == NULL ? 0 : m_pTabWnd->GetTabsNum()`.)
//
// DEVIATION: the GetTabsNum branch is NOT implemented. OpenMFC's
// CBaseTabbedPane (include/openmfc/afxmfc.h) is a 96-byte padding blob with no
// m_pTabWnd and no GetTabsNum virtual, and CBaseTabbedPane::GetTabsNum is inline
// in retail so there is no thunk either. This body therefore behaves as if
// GetTabsNum() returned 0, i.e. a destroyed-or-unidentified tabbed pane is
// removed here where retail would keep it while it still has tabs.
extern "C" int MS_ABI impl__CheckAndRemoveNonValidPane_CPaneContainerManager__QEAAHPEAVCWnd___Z(
    void* pThis, void* pWnd) {
    if (pThis == nullptr) return FALSE;
    if (pWnd != nullptr) {
        const int nID = impl__GetDlgCtrlID_CWnd__QEBAHXZ(static_cast<const CWnd*>(pWnd));
        if (::IsWindow(static_cast<const CWnd*>(pWnd)->GetSafeHwnd()) && nID != -1) return TRUE;
        // The GetTabsNum() half of retail's second test is unavailable -- see above.
        (void)impl__GetThisClass_CBaseTabbedPane__SAPEAUCRuntimeClass__XZ();
    }
    std::lock_guard<std::mutex> lock(g_wave2Mutex);
    std::vector<void*>* panes = PaneListLocked(pThis);
    if (panes != nullptr) {
        auto it = std::find(panes->begin(), panes->end(), pWnd);
        if (it != panes->end()) panes->erase(it);
    }
    return FALSE;
}

// Symbol: ?CheckForMiniFrameAndCaption@CPaneContainerManager@@UEAAHVCPoint@@PEAPEAVCDockablePane@@@Z
extern "C" int MS_ABI impl__CheckForMiniFrameAndCaption_CPaneContainerManager__UEAAHVCPoint__PEAPEAVCDockablePane___Z(
    void* pThis, long long point, void** target) {
    if (!target) return FALSE;
    *target = nullptr;
    if (!pThis) return FALSE;
    auto* frame = static_cast<CMultiPaneFrameWnd*>(DynDowncast(
        Field<CWnd*>(pThis, kOffDockSite), CMultiPaneFrameWnd::GetThisClass()));
    if (!frame || !::IsWindowVisible(frame->m_hWnd) ||
        openmfc::detail::Virtual<23>(impl__GetVisiblePaneCount_CPaneContainerManager__UEBAHXZ)(pThis) != 1) return FALSE;
    POINT cursor;
    std::memcpy(&cursor, &point, sizeof(cursor));
    if (!PaneFrameCaptionContains(*frame, CPoint(cursor))) return FALSE;
    *target = frame->GetFirstVisiblePane();
    return *target != nullptr;
}

extern "C" void* MS_ABI impl__MoveWindow_CBasePane__UEAAPEAXAEBVCRect__HPEAX_Z(
    CBasePane*, const RECT*, int, void*);

// Symbol: ?AddPaneAndPaneContainer@CPaneContainerManager@@IEAAHPEAVCDockablePane@@PEAVCPaneContainer@@K@Z
extern "C" int MS_ABI impl__AddPaneAndPaneContainer_CPaneContainerManager__IEAAHPEAVCDockablePane__PEAVCPaneContainer__K_Z(
    void* manager, void* original, void* container, DWORD alignment) {
    auto* root = Root(manager);
    auto* incoming = static_cast<S_CPaneContainer*>(container);
    auto* target = static_cast<CDockablePane*>(original);
    if (!root || !target || !incoming || !incoming->m_pContainerManager || root == incoming ||
        incoming->m_pParentContainer || incoming->m_bReleased) return FALSE;
    alignment &= kCbrsAlignAny;
    if (alignment != kCbrsAlignLeft && alignment != kCbrsAlignRight &&
        alignment != kCbrsAlignTop && alignment != kCbrsAlignBottom) return FALSE;
    if (auto* source = incoming->m_pContainerManager; source && source != manager) {
        // A live manager owns its root allocation. Transfer the contents and
        // leave its original root intact for the source manager's destructor.
        return Root(source) == incoming && TransferPaneTree(manager, source, target, alignment, false, false);
    }
    int first = FALSE;
    auto* parent = static_cast<S_CPaneContainer*>(
        openmfc::detail::Virtual<37>(impl__FindPaneContainer_CPaneContainerManager__UEAAPEAVCPaneContainer__PEAVCDockablePane__AEAH_Z)(
            manager, target, &first));
    auto* host = Field<CWnd*>(manager, kOffDockSite);
    if (!parent || !host || !host->m_hWnd || !target->m_hWnd || ::GetParent(target->m_hWnd) != host->m_hWnd)
        return FALSE;
    std::vector<void*> panes;
    CollectPaneOrder(*incoming, panes);
    if (panes.empty()) return FALSE;
    for (auto* value : panes) {
        auto* pane = static_cast<CDockablePane*>(value);
        if (pane == target || !pane->m_hWnd || ::GetParent(pane->m_hWnd) != host->m_hWnd) return FALSE;
    }

    RECT current{}, sash{};
    CRect inserted;
    CSize minCurrent, minInserted;
    if (!::GetWindowRect(target->m_hWnd, &current)) return FALSE;
    target->GetMinSize(minCurrent);
    openmfc::detail::Virtual<5>(impl__GetWindowRect_CPaneContainer__UEBAXAEAVCRect__H_Z)(incoming, inserted, FALSE);
    openmfc::detail::Virtual<6>(impl__GetMinSize_CPaneContainer__UEBAXAEAVCSize___Z)(incoming, minInserted);
    ::MapWindowPoints(nullptr, host->m_hWnd, reinterpret_cast<POINT*>(&current), 2);
    ::MapWindowPoints(nullptr, host->m_hWnd, reinterpret_cast<POINT*>(&inserted), 2);
    const auto packed = [](CSize size) {
        return static_cast<ULONGLONG>(static_cast<UINT>(size.cx)) | (static_cast<ULONGLONG>(size.cy) << 32);
    };
    DWORD style{};
    impl__CalcRects_CPaneContainerManager__QEAAXAEAVCRect__00AEAKKVCSize__2_Z(
        manager, &current, inserted, &sash, &style, alignment, packed(minCurrent), packed(minInserted));
    if (::IsRectEmpty(&current) || inserted.IsRectEmpty()) return FALSE;
    auto split = std::make_unique<S_CPaneContainer>();
    auto* divider = static_cast<CPaneDivider*>(
        impl__CreatePaneDivider_CPaneContainerManager__IEAAPEAVCPaneDivider__VCRect__KH_Z(manager, &sash, style, -1));
    if (!divider) return FALSE;
    const bool rtl = (::GetWindowLongPtrW(host->m_hWnd, GWL_EXSTYLE) & WS_EX_LAYOUTRTL) != 0;
    const bool originalFirst = rtl ? alignment == kCbrsAlignLeft :
        alignment == kCbrsAlignRight || alignment == kCbrsAlignBottom;
    impl___0CPaneContainer__QEAA_PEAVCPaneContainerManager__PEAVCDockablePane__1PEAVCPaneDivider___Z(
        split.get(), manager, nullptr, nullptr, divider);
    split->m_bDividerHorz = style == kSliderStyleHorz;
    split->m_nField60 = style;
    split->m_pParentContainer = parent;
    SetLeaf(*parent, first, nullptr);
    SetLeaf(*split, originalFirst, target);
    ChangeTreeManager(*incoming, manager);
    (originalFirst ? split->m_pRightPaneContainer : split->m_pLeftPaneContainer) = incoming;
    incoming->m_pParentContainer = split.get();
    (first ? parent->m_pLeftPaneContainer : parent->m_pRightPaneContainer) = split.get();
    std::vector<void*> order;
    CollectPaneOrder(*root, order);
    {
        std::lock_guard<std::mutex> lock(g_wave2Mutex);
        OwnedSplitNodes().insert(split.release());
        for (auto* pane : panes) {
            InsertInPaneOrder(g_containerManagerPanes[manager], order, pane);
            if (auto* outer = Field<CPaneDivider*>(manager, kOffDefaultSlider))
                InsertInPaneOrder(g_dividerPanes[outer], order, pane);
        }
    }
    openmfc::detail::Virtual<143>(impl__MoveWindow_CBasePane__UEAAPEAXAEBVCRect__HPEAX_Z)(target, &current, TRUE, nullptr);
    openmfc::detail::Virtual<20>(impl__Resize_CPaneContainer__UEAAXVCRect__AEAPEAXH_Z)(incoming, inserted, nullptr, TRUE);
    ::BringWindowToTop(divider->m_hWnd);
    return TRUE;
}

// Symbol: ?Create@CPaneContainerManager@@UEAAHPEAVCWnd@@PEAVCPaneDivider@@PEAUCRuntimeClass@@@Z
// Decoded from retail ?Create@CPaneContainerManager@@UEAAHPEAVCWnd@@PEAVCPaneDivider@@PEAUCRuntimeClass@@@Z,
// entry RVA 0xa8230 (mfc140.dll). The body is 34 instructions, 0xa8230 through
// the `ret` at 0xa82b4, plus the throw path at 0xa82b5. (An earlier revision of
// this comment said 401 instructions; that is how many disas.py prints before
// the next known export, not this function's length.)
//
//   m_pDockSite     = pParentWnd;      // 0x98, stored at 0xa8245
//   m_pContainerRTC = pContainerRTC;   // 0x80, stored at 0xa824c
//   if (m_pRootContainer != NULL)      // tested at 0xa823a, BEFORE those two
//       AfxThrowInvalidArgException(); // 0xa82b5 -> 0x225b80, no return
//   if (pContainerRTC != NULL) {
//       m_pRootContainer = pContainerRTC->CreateObject();   // 0x233380
//       m_pRootContainer->m_pContainerManager = this;       // +0x38, unguarded
//   } else {
//       void* p = operator new(0xf8);                       // 0x002840
//       m_pRootContainer = p ? new (p) CPaneContainer(this, NULL, NULL, NULL)
//                            : NULL;                        // ctor 0xa3750
//   }
//   m_pDefaultSlider = pDefaultSlider; // 0x88, stored at 0xa829e
//   return TRUE;
//
// The two member stores at 0xa8245/0xa824c are unconditional and happen whether
// or not the m_pRootContainer test then throws; the ordering above matches the
// instruction order.
//
// DEVIATIONS, all called out because they are visible:
//  * The CreateObject result is NULL-checked before its +0x38 is written; retail
//    would fault. Likewise pThis.
//  * AfxThrowInvalidArgException is called through its export and this body then
//    returns FALSE. Retail never reaches the return, but the OpenMFC helper is
//    not guaranteed to be noreturn, so the FALSE keeps the object untouched.
//  * The freshly allocated block is zeroed before the CPaneContainer constructor
//    runs. Retail's constructor writes the CPaneContainer vftable at +0x00;
//    OpenMFC's exported constructor (docking/CPaneContainer.cpp) deliberately
//    does not, so without the memset the root container would carry whatever
//    operator new left at +0x00 and a client virtual call would jump through it.
//    NULL at least faults cleanly.
extern "C" int MS_ABI impl__Create_CPaneContainerManager__UEAAHPEAVCWnd__PEAVCPaneDivider__PEAUCRuntimeClass___Z(
    void* pThis, void* pParentWnd, void* pDefaultSlider, CRuntimeClass* pContainerRTC) {
    if (pThis == nullptr) return FALSE;

    Field<void*>(pThis, kOffDockSite)     = pParentWnd;
    Field<void*>(pThis, kOffContainerRTC) = pContainerRTC;

    if (Field<void*>(pThis, kOffRootContainer) != nullptr) {
        impl__AfxThrowInvalidArgException__YAXXZ();
        return FALSE;
    }

    void* pRoot = nullptr;
    if (pContainerRTC != nullptr) {
        pRoot = impl__CreateObject_CRuntimeClass__QEAAPEAVCObject__XZ(pContainerRTC);
        if (pRoot != nullptr) {
            Field<void*>(pRoot, kOffContainerManagerOfContainer) = pThis;
        }
    } else {
        void* pMem = ::operator new(kSizeCPaneContainer);
        if (pMem != nullptr) {
            std::memset(pMem, 0, kSizeCPaneContainer);
            pRoot = impl___0CPaneContainer__QEAA_PEAVCPaneContainerManager__PEAVCDockablePane__1PEAVCPaneDivider___Z(
                pMem, pThis, nullptr, nullptr, nullptr);
        }
    }
    Field<void*>(pThis, kOffRootContainer) = pRoot;
    Field<void*>(pThis, kOffDefaultSlider) = pDefaultSlider;
    return pRoot != nullptr;
}

// Symbol: ?CreateObject@CPaneContainerManager@@SAPEAVCObject@@XZ
// Decoded from retail ?CreateObject@CPaneContainerManager@@SAPEAVCObject@@XZ,
// entry RVA 0xa8070 (mfc140.dll; 0xa7ab0 in mfc140u), the whole body:
//
//   void* p = ::operator new(0xa0);     // call 0x2840 = ??2@YAPEAX_K@Z, MFC's own export
//   if (p == NULL) return NULL;
//   return new (p) CPaneContainerManager;   // tail-jmp to ??0 at 0xa80b0
//
// The allocation goes through the same exported MFC operator new
// (detail/MemcoreSupport.cpp) retail calls.
//
// Inherited DEVIATION, not a new one: the object comes back with a NULL vfptr,
// because ??0CPaneContainerManager@@ above leaves all three vftable slots NULL
// (OpenMFC publishes no CPaneContainerManager vtable). That is the same object a
// client `new CPaneContainerManager` or CMultiPaneFrameWnd's embedded
// m_barContainerManager (CMultiPaneFrameWnd.cpp runs the same ctor thunk)
// already gets from this DLL. It is only usable by callers that reach this
// file's entry points through their exports directly, as the DLL-internal
// callers do. Most of this class's API is VIRTUAL (the UEAA/UEBA exports:
// Create, AddPane, FindPaneContainer, ...), and so is the destructor, so a
// client virtual call on the object -- including a plain `delete p` -- faults
// on the NULL vfptr. Note also that RuntimeClasses.cpp leaves
// classCPaneContainerManager.m_pfnCreateObject NULL, so
// RUNTIME_CLASS(CPaneContainerManager)->CreateObject() does not reach this
// export; only a direct call to the static does.
extern "C" void* MS_ABI impl__CreateObject_CPaneContainerManager__SAPEAVCObject__XZ() {
    void* p = impl___2_YAPEAX_K_Z(kSizeCPaneContainerManager);
    if (p == nullptr) return nullptr;
    return impl___0CPaneContainerManager__QEAA_XZ(p);
}

// Symbol: ?CreatePaneDivider@CPaneContainerManager@@IEAAPEAVCPaneDivider@@VCRect@@KH@Z
extern "C" void* MS_ABI impl__CreatePaneDivider_CPaneContainerManager__IEAAPEAVCPaneDivider__VCRect__KH_Z(
    void* pThis, const RECT* pRect, unsigned long dwStyle, int nID) {
    if (!pThis || !pRect) return nullptr;
    auto* host = Field<CWnd*>(pThis, kOffDockSite);
    if (!host || !host->m_hWnd) return nullptr;

    auto* type = static_cast<CRuntimeClass*>(impl__m_pSliderRTC_CPaneDivider__2PEAUCRuntimeClass__EA);
    if (!type) type = RUNTIME_CLASS(CPaneDivider);
    std::unique_ptr<CObject> object(type->CreateObject());
    if (!object || !object->IsKindOf(RUNTIME_CLASS(CPaneDivider))) return nullptr;
    auto* divider = static_cast<CPaneDivider*>(object.get());
    UINT id = nID < 0 ? 1U : static_cast<UINT>(nID);
    while (::GetDlgItem(host->m_hWnd, id)) ++id;
    if (!openmfc::detail::Virtual<172>(impl__CreateEx_CPaneDivider__UEAAHKKAEBUtagRECT__PEAVCWnd__IPEAUCCreateContext___Z)(
            divider, 0, dwStyle, *pRect, host, id, nullptr)) return nullptr;
    divider->m_dividerData.pContainerManager = pThis;
    {
        std::lock_guard<std::mutex> lock(g_wave2Mutex);
        SliderList(pThis).push_back(divider);
    }
    object.release();
    return divider;
}

// Symbol: ?DoesAllowDynInsertBefore@CPaneContainerManager@@UEBAHXZ
// Decoded from retail ?DoesAllowDynInsertBefore@CPaneContainerManager@@UEBAHXZ,
// entry RVA 0xaaae0 (mfc140.dll):
//
//   for (each object o in m_lstControlBars) {
//       CBasePane* p = DYNAMIC_DOWNCAST(CBasePane, o);
//       if (p->DoesAllowDynInsertBefore()) return TRUE;   // CBasePane vtable +0x310
//   }
//   return FALSE;
//
// DEVIATION: dispatched as CanFloat(). CBasePane vtable slot +0x310 holds the
// forwarder at 0x87b0, whose entire body is `jmp *this->vftable[0x3a8]`, and
// +0x3a8 is ?CanFloat@CBasePane@@UEBAHXZ -- exactly afxbasepane.h's inline
// `virtual BOOL DoesAllowDynInsertBefore() const { return CanFloat(); }`. Neither
// CBasePane nor CDockablePane overrides +0x310, but a derived class that did
// would be missed here, because OpenMFC's CBasePane has no
// DoesAllowDynInsertBefore virtual to dispatch on.
// DEVIATION: retail calls through the downcast result even when the downcast
// produced NULL (`xor %ebx,%ebx` at 0xaab12, then `mov (%rbx),%rax` at 0xaab14)
// and so faults; those entries are skipped here.
extern "C" int MS_ABI impl__DoesAllowDynInsertBefore_CPaneContainerManager__UEBAHXZ(const void* pThis) {
    if (pThis == nullptr) return FALSE;
    CRuntimeClass* pBasePaneClass = impl__GetThisClass_CBasePane__SAPEAUCRuntimeClass__XZ();
    std::lock_guard<std::mutex> lock(g_wave2Mutex);
    std::vector<void*>* panes = PaneListLocked(pThis);
    if (panes == nullptr) return FALSE;
    for (void* obj : *panes) {
        void* p = DynDowncast(obj, pBasePaneClass);
        if (p == nullptr) continue;
        if (openmfc::detail::Virtual<117>(impl__CanFloat_CBasePane__UEBAHXZ)(static_cast<const CBasePane*>(p))) return TRUE;
    }
    return FALSE;
}

// Symbol: ?DoesContainFloatingPane@CPaneContainerManager@@UEAAHXZ
// Decoded from retail ?DoesContainFloatingPane@CPaneContainerManager@@UEAAHXZ,
// entry RVA 0xaa850 (mfc140.dll):
//
//   for (each object o in m_lstControlBars) {
//       CBasePane* p = DYNAMIC_DOWNCAST(CBasePane, o);
//       if (p->CanFloat()) return TRUE;                   // CBasePane vtable +0x3a8
//   }
//   return FALSE;
//
// In both the CBasePane and CDockablePane vftables slot +0x3a8 holds
// ?CanFloat@CBasePane@@UEBAHXZ (0xc840 in mfc140.dll). That is exported, so this
// body calls its thunk (docking/Thunks.cpp), which itself does
// `pThis->CanFloat()` through OpenMFC's own C++ CBasePane vtable -- not through
// the retail +0x3a8 slot.
//
// DEVIATION: retail calls through the downcast result even when the downcast
// produced NULL (the `xor %ebx,%ebx` at 0xaa882 falls straight into the
// `mov (%rbx),%rax` at 0xaa884) and so faults; those entries are skipped here.
extern "C" int MS_ABI impl__DoesContainFloatingPane_CPaneContainerManager__UEAAHXZ(void* pThis) {
    if (pThis == nullptr) return FALSE;
    CRuntimeClass* pBasePaneClass = impl__GetThisClass_CBasePane__SAPEAUCRuntimeClass__XZ();
    std::lock_guard<std::mutex> lock(g_wave2Mutex);
    std::vector<void*>* panes = PaneListLocked(pThis);
    if (panes == nullptr) return FALSE;
    for (void* obj : *panes) {
        void* p = DynDowncast(obj, pBasePaneClass);
        if (p == nullptr) continue;
        if (openmfc::detail::Virtual<117>(impl__CanFloat_CBasePane__UEBAHXZ)(static_cast<const CBasePane*>(p))) return TRUE;
    }
    return FALSE;
}

// Symbol: ?EnableGrippers@CPaneContainerManager@@UEAAXH@Z
// Decoded from retail ?EnableGrippers@CPaneContainerManager@@UEAAXH@Z, entry RVA
// 0xaa760 (mfc140.dll):
//
//   for (each object o in m_lstControlBars)
//       if (o != NULL && o->IsKindOf(RUNTIME_CLASS(CDockablePane)))
//           ((CDockablePane*)o)->EnableGripper(bEnable);   // vtable +0x3f0
//
// (+0x3f0 in CDockablePane's vftable 0x1802e3068 is
// ?EnableGripper@CDockablePane@@UEAAXH@Z at 0x40160, which is exported.)
extern "C" void MS_ABI impl__EnableGrippers_CPaneContainerManager__UEAAXH_Z(void* pThis, int bEnable) {
    if (pThis == nullptr) return;
    CRuntimeClass* pDockableClass = impl__GetThisClass_CDockablePane__SAPEAUCRuntimeClass__XZ();
    std::lock_guard<std::mutex> lock(g_wave2Mutex);
    std::vector<void*>* panes = PaneListLocked(pThis);
    if (panes == nullptr) return;
    for (void* obj : *panes) {
        void* p = DynDowncast(obj, pDockableClass);
        if (p != nullptr) openmfc::detail::Virtual<126>(impl__EnableGripper_CDockablePane__UEAAXH_Z)(p, bEnable);
    }
}

// Symbol: ?FindTabbedPane@CPaneContainerManager@@QEAAPEAVCDockablePane@@I@Z
// Decoded from retail ?FindTabbedPane@CPaneContainerManager@@QEAAPEAVCDockablePane@@I@Z,
// entry RVA 0xaa350 (mfc140.dll): `m_pRootContainer == NULL ? NULL :
// m_pRootContainer->FindTabbedPane(nID)` -- the body is a load of +0x78, a NULL
// test and a tail jump to ?FindTabbedPane@CPaneContainer@@ (0xa7b50).
extern "C" void* MS_ABI impl__FindTabbedPane_CPaneContainerManager__QEAAPEAVCDockablePane__I_Z(
    void* pThis, unsigned int nID) {
    if (pThis == nullptr) return nullptr;
    void* pRoot = Field<void*>(pThis, kOffRootContainer);
    return pRoot == nullptr ? nullptr
                            : impl__FindTabbedPane_CPaneContainer__QEAAPEAVCDockablePane__I_Z(pRoot, nID);
}

// Symbol: ?GetAvailableSpace@CPaneContainerManager@@UEBAXAEAVCRect@@@Z
// Decoded from retail ?GetAvailableSpace@CPaneContainerManager@@UEBAXAEAVCRect@@@Z,
// entry RVA 0xa94e0 (mfc140.dll):
//
//   CRect rectOccupied; ::SetRectEmpty(&rectOccupied);
//   CRect rectTmp;      ::SetRectEmpty(&rectTmp);
//   for (each object o in m_lstControlBars) {
//       ::GetWindowRect(o->m_hWnd, &rectTmp);
//       ::UnionRect(&rectOccupied, &rectOccupied, &rectTmp);
//   }
//   for (each object o in m_lstSliders) { ... same ... }
//   GetWindowRect(rect);                      // this->vftable +0x68, i.e. the
//                                             // GetWindowRect below
//   ::SubtractRect(&rect, &rect, &rectOccupied);
//
// (SetRectEmpty / GetWindowRect / UnionRect / SubtractRect are the USER32
// imports at 0x1802c5368, 0x1802c5370, 0x1802c4d08 and 0x1802c4e50, all
// resolved with iat.py. The HWND is read straight from +0x40 of the list entry,
// i.e. CWnd::m_hWnd, without any downcast.)
//
// DEVIATION: entries with a NULL HWND are skipped rather than passed to
// ::GetWindowRect, and the recursive GetWindowRect call is made directly instead
// of through the vtable (retail's slot +0x68 is this same body for an
// unsubclassed manager).
extern "C" void MS_ABI impl__GetAvailableSpace_CPaneContainerManager__UEBAXAEAVCRect___Z(
    const void* pThis, CRect& rect);
// Symbol: ?GetWindowRect@CPaneContainerManager@@UEBAXAEAVCRect@@@Z
// Decoded from retail ?GetWindowRect@CPaneContainerManager@@UEBAXAEAVCRect@@@Z,
// entry RVA 0xa94c0 (mfc140.dll): the whole body is
// `m_pRootContainer->GetWindowRect(rect, FALSE)` through CPaneContainer vtable
// slot +0x28 (?GetWindowRect@CPaneContainer@@UEBAXAEAVCRect@@H@Z at 0xa3a70).
//
// DEVIATION: retail does not NULL-check m_pRootContainer and would fault; this
// leaves `rect` untouched instead.
extern "C" void MS_ABI impl__GetWindowRect_CPaneContainerManager__UEBAXAEAVCRect___Z(
    const void* pThis, CRect& rect) {
    if (pThis == nullptr) return;
    const void* pRoot = Field<void*>(pThis, kOffRootContainer);
    if (pRoot == nullptr) return;
    openmfc::detail::Virtual<5>(impl__GetWindowRect_CPaneContainer__UEBAXAEAVCRect__H_Z)(pRoot, rect, FALSE);
}

extern "C" void MS_ABI impl__GetAvailableSpace_CPaneContainerManager__UEBAXAEAVCRect___Z(
    const void* pThis, CRect& rect) {
    if (pThis == nullptr) return;
    RECT rectOccupied;
    ::SetRectEmpty(&rectOccupied);
    RECT rectTmp;
    ::SetRectEmpty(&rectTmp);
    {
        std::lock_guard<std::mutex> lock(g_wave2Mutex);
        std::vector<void*>* panes = PaneListLocked(pThis);
        if (panes != nullptr) {
            for (void* obj : *panes) {
                HWND hWnd = obj ? static_cast<const CWnd*>(obj)->GetSafeHwnd() : nullptr;
                if (hWnd == nullptr) continue;
                ::GetWindowRect(hWnd, &rectTmp);
                ::UnionRect(&rectOccupied, &rectOccupied, &rectTmp);
            }
        }
        for (void* obj : SliderList(pThis)) {
            HWND hWnd = obj ? static_cast<const CWnd*>(obj)->GetSafeHwnd() : nullptr;
            if (hWnd == nullptr) continue;
            ::GetWindowRect(hWnd, &rectTmp);
            ::UnionRect(&rectOccupied, &rectOccupied, &rectTmp);
        }
    }
    openmfc::detail::Virtual<13>(impl__GetWindowRect_CPaneContainerManager__UEBAXAEAVCRect___Z)(pThis, rect);
    ::SubtractRect(rect, rect, &rectOccupied);
}

namespace {
struct DefaultDividerResize {
    RECT bounds{};
    int direction = 1;
    LONG shrink = 0;
    LONG grow = 0;
};

bool IsVerticalDefaultDivider(DWORD side) {
    return side == CBRS_ALIGN_LEFT || side == CBRS_ALIGN_RIGHT;
}

LONG DividerThickness(const RECT& groupBounds, DWORD side) {
    return IsVerticalDefaultDivider(side) ? groupBounds.right - groupBounds.left :
                                           groupBounds.bottom - groupBounds.top;
}

LONG DefaultDividerMinimum(const S_CPaneContainer& root, DWORD side) {
    CSize minimum(0, 0);
    openmfc::detail::Virtual<6>(impl__GetMinSize_CPaneContainer__UEBAXAEAVCSize___Z)(&root, minimum);
    return IsVerticalDefaultDivider(side) ? minimum.cx : minimum.cy;
}

bool GetUnregisteredDividerResize(const S_CPaneContainer& root, const CPaneDivider& divider,
                                  LONG minimum, DefaultDividerResize& resize) {
    if (!divider.m_hWnd || divider.m_dividerData.bAutoHideMode) return false;
    const HWND parent = ::GetParent(divider.m_hWnd);
    RECT client{};
    if (!::GetClientRect(parent, &client)) return false;

    CRect boundsOnScreen(0, 0, 0, 0);
    openmfc::detail::Virtual<5>(impl__GetWindowRect_CPaneContainer__UEBAXAEAVCRect__H_Z)(&root, boundsOnScreen, FALSE);
    if (boundsOnScreen.IsRectEmpty()) return false;
    resize.bounds = *static_cast<const RECT*>(boundsOnScreen);
    ::MapWindowPoints(nullptr, parent, reinterpret_cast<POINT*>(&resize.bounds), 2);
    const RECT& bounds = resize.bounds;
    const DWORD side = divider.GetPaneAlignment();
    const LONG current = DividerThickness(bounds, side);
    resize.shrink = (std::max)(0L, current - (std::max)(1L, minimum));
    switch (side) {
    case CBRS_ALIGN_LEFT: resize.grow = client.right - bounds.right; break;
    case CBRS_ALIGN_TOP: resize.grow = client.bottom - bounds.bottom; break;
    case CBRS_ALIGN_RIGHT: resize.grow = bounds.left - client.left; resize.direction = -1; break;
    case CBRS_ALIGN_BOTTOM: resize.grow = bounds.top - client.top; resize.direction = -1; break;
    default: return false;
    }
    resize.grow = (std::max)(0L, resize.grow - divider.m_dividerData.nWidth);
    return true;
}

bool DefaultDividerOffsets(const S_CPaneContainer& root, const CPaneDivider& divider, int& low, int& high) {
    const DWORD side = divider.GetPaneAlignment();
    const LONG minimum = DefaultDividerMinimum(root, side);
    if (FrameEdgeDividerOffsets(divider, DividerThickness(root.m_rect74, side), minimum, low, high)) return true;
    DefaultDividerResize resize;
    if (!GetUnregisteredDividerResize(root, divider, minimum, resize)) return false;
    low = resize.direction > 0 ? -resize.shrink : -resize.grow;
    high = resize.direction > 0 ? resize.grow : resize.shrink;
    return true;
}

bool ApplyUnregisteredDividerResize(S_CPaneContainer& root, CPaneDivider& divider,
                                    LONG minimum, int offset, void** hdwp) {
    DefaultDividerResize resize;
    if (!GetUnregisteredDividerResize(root, divider, minimum, resize)) return false;
    const LONG delta = static_cast<LONG>((std::clamp)(static_cast<long long>(offset) * resize.direction,
        -static_cast<long long>(resize.shrink), static_cast<long long>(resize.grow)));
    if (!delta) return true;

    RECT& bounds = resize.bounds;
    RECT sash = bounds;
    const LONG width = divider.m_dividerData.nWidth;
    switch (divider.GetPaneAlignment()) {
    case CBRS_ALIGN_LEFT:
        bounds.right += delta;
        sash.left = bounds.right;
        sash.right = sash.left + width;
        break;
    case CBRS_ALIGN_TOP:
        bounds.bottom += delta;
        sash.top = bounds.bottom;
        sash.bottom = sash.top + width;
        break;
    case CBRS_ALIGN_RIGHT:
        bounds.left -= delta;
        sash.right = bounds.left;
        sash.left = sash.right - width;
        break;
    case CBRS_ALIGN_BOTTOM:
        bounds.top -= delta;
        sash.bottom = bounds.top;
        sash.top = sash.bottom - width;
        break;
    }
    const HWND window = divider.m_hWnd;
    openmfc::detail::Virtual<20>(impl__Resize_CPaneContainer__UEAAXVCRect__AEAPEAXH_Z)(&root, &bounds, hdwp, TRUE);
    constexpr UINT flags = SWP_NOZORDER | SWP_NOACTIVATE;
    if (hdwp && *hdwp)
        *hdwp = ::DeferWindowPos(static_cast<HDWP>(*hdwp), window, nullptr,
            sash.left, sash.top, sash.right - sash.left, sash.bottom - sash.top, flags);
    else
        ::SetWindowPos(window, nullptr, sash.left, sash.top, sash.right - sash.left, sash.bottom - sash.top, flags);
    return true;
}
}

// Symbol: ?GetMinMaxOffset@CPaneContainerManager@@UEAAXPEAVCPaneDivider@@AEAH11@Z
extern "C" void MS_ABI impl__GetMinMaxOffset_CPaneContainerManager__UEAAXPEAVCPaneDivider__AEAH11_Z(
    void* pThis, void* pSlider, int* pMinOffset, int* pMaxOffset, int* pStep) {
    int low = 0, high = 0, step = -1;
    if (auto* root = Root(pThis); root && pSlider) {
        auto& divider = *static_cast<CPaneDivider*>(pSlider);
        const bool isDefault = pSlider == Field<void*>(pThis, kOffDefaultSlider);
        auto* node = isDefault ? root : static_cast<S_CPaneContainer*>(
            impl__FindSubPaneContainer_CPaneContainer__QEAAPEAV1_PEBVCObject__W4BC_FIND_CRITERIA_1__Z(
                root, pSlider, kFindBySlider));
        if (node && (isDefault ? DefaultDividerOffsets(*node, divider, low, high) : PaneSplitOffsets(*node, low, high))) {
            // The tracking window follows screen coordinates even on a mirrored host.
            if ((divider.m_dividerData.dwDividerStyle & kSliderStyleVert) &&
                (::GetWindowLongPtrW(::GetParent(divider.m_hWnd), GWL_EXSTYLE) & WS_EX_LAYOUTRTL)) {
                std::swap(low, high);
                low = -low;
                high = -high;
            }
            step = openmfc::detail::Virtual<9>(impl__GetResizeStep_CPaneContainer__UEBAHXZ)(node);
        }
    }
    if (pMinOffset) *pMinOffset = low;
    if (pMaxOffset) *pMaxOffset = high;
    if (pStep) *pStep = step;
}

// Symbol: ?GetMinSize@CPaneContainerManager@@UEAAXAEAVCSize@@@Z
// Decoded from retail ?GetMinSize@CPaneContainerManager@@UEAAXAEAVCSize@@@Z,
// entry RVA 0xaa660 (mfc140.dll):
//
//   size = CSize(0, 0);                                 // movq $0,(%rdx)
//   if (m_pRootContainer != NULL) m_pRootContainer->GetMinSize(size);
//
// (CPaneContainer vtable +0x30 is ?GetMinSize@CPaneContainer@@UEBAXAEAVCSize@@@Z
// at 0xa3ca0.)
extern "C" void MS_ABI impl__GetMinSize_CPaneContainerManager__UEAAXAEAVCSize___Z(
    void* pThis, CSize& size) {
    size.cx = 0;
    size.cy = 0;
    if (pThis == nullptr) return;
    void* pRoot = Field<void*>(pThis, kOffRootContainer);
    if (pRoot != nullptr) openmfc::detail::Virtual<6>(impl__GetMinSize_CPaneContainer__UEBAXAEAVCSize___Z)(pRoot, size);
}

// Symbol: ?GetNodeCount@CPaneContainerManager@@QEBAHXZ
// Decoded from retail ?GetNodeCount@CPaneContainerManager@@QEBAHXZ, entry RVA
// 0xaa8c0 (mfc140.dll): `m_pRootContainer == NULL ? 0 :
// m_pRootContainer->GetNodeCount()` -- a load of +0x78, a NULL test and a tail
// jump to ?GetNodeCount@CPaneContainer@@ (0xa7c60).
extern "C" int MS_ABI impl__GetNodeCount_CPaneContainerManager__QEBAHXZ(const void* pThis) {
    if (pThis == nullptr) return 0;
    const void* pRoot = Field<void*>(pThis, kOffRootContainer);
    return pRoot == nullptr ? 0 : impl__GetNodeCount_CPaneContainer__QEBAHXZ(pRoot);
}

// Symbol: ?GetTotalRefCount@CPaneContainerManager@@QEBAHXZ
// Decoded from retail ?GetTotalRefCount@CPaneContainerManager@@QEBAHXZ, entry
// RVA 0xaa8f0 (mfc140.dll): `m_pRootContainer == NULL ? 0 :
// m_pRootContainer->GetTotalReferenceCount()` -- tail jump to 0xa7e70.
extern "C" int MS_ABI impl__GetTotalRefCount_CPaneContainerManager__QEBAHXZ(const void* pThis) {
    if (pThis == nullptr) return 0;
    const void* pRoot = Field<void*>(pThis, kOffRootContainer);
    return pRoot == nullptr ? 0 : impl__GetTotalReferenceCount_CPaneContainer__QEBAHXZ(pRoot);
}

// Symbol: ?GetVisiblePaneCount@CPaneContainerManager@@UEBAHXZ
// Decoded from retail ?GetVisiblePaneCount@CPaneContainerManager@@UEBAHXZ, entry
// RVA 0xaa6a0 (mfc140.dll):
//
//   int n = 0;
//   for (each object o in m_lstControlBars) {
//       CBasePane* p = DYNAMIC_DOWNCAST(CBasePane, o);
//       if (p->GetStyle() & WS_VISIBLE) n++;
//   }
//   return n;
//
// (the RTTI pointer is RUNTIME_CLASS(CBasePane) at 0x1802da490; the call is
// ?GetStyle@CWnd@@QEBAKXZ at 0x2a75a0 and the test is `bt $0x1c,%eax`.)
//
// DEVIATION: retail calls GetStyle through the NULL the downcast produced for a
// non-CBasePane entry; those entries are skipped here.
extern "C" int MS_ABI impl__GetVisiblePaneCount_CPaneContainerManager__UEBAHXZ(const void* pThis) {
    if (pThis == nullptr) return 0;
    CRuntimeClass* pBasePaneClass = impl__GetThisClass_CBasePane__SAPEAUCRuntimeClass__XZ();
    int nCount = 0;
    std::lock_guard<std::mutex> lock(g_wave2Mutex);
    std::vector<void*>* panes = PaneListLocked(pThis);
    if (panes == nullptr) return 0;
    for (void* obj : *panes) {
        void* p = DynDowncast(obj, pBasePaneClass);
        if (p == nullptr) continue;
        if (impl__GetStyle_CWnd__QEBAKXZ(static_cast<const CWnd*>(p)) & WS_VISIBLE) nCount++;
    }
    return nCount;
}

// Symbol: ?HideAll@CPaneContainerManager@@UEAAXXZ
// Decoded from retail ?HideAll@CPaneContainerManager@@UEAAXXZ, entry RVA
// 0xaa7c0 (mfc140.dll):
//
//   for (each object o in m_lstControlBars)
//       if (o != NULL && o->IsKindOf(RUNTIME_CLASS(CWnd))) ((CWnd*)o)->ShowWindow(SW_HIDE);
//   for (each object o in m_lstSliders)
//       ... same ...
//
// (RUNTIME_CLASS(CWnd) is at 0x1803352d0; the call is ?ShowWindow@CWnd@@QEAAHH@Z
// at 0x2a79e0 with edx = 0 = SW_HIDE.)
extern "C" void MS_ABI impl__HideAll_CPaneContainerManager__UEAAXXZ(void* pThis) {
    if (pThis == nullptr) return;
    CRuntimeClass* pWndClass = impl__GetThisClass_CWnd__SAPEAUCRuntimeClass__XZ();
    std::lock_guard<std::mutex> lock(g_wave2Mutex);
    std::vector<void*>* panes = PaneListLocked(pThis);
    if (panes != nullptr) {
        for (void* obj : *panes) {
            void* p = DynDowncast(obj, pWndClass);
            if (p != nullptr) impl__ShowWindow_CWnd__QEAAHH_Z(static_cast<CWnd*>(p), SW_HIDE);
        }
    }
    for (void* obj : SliderList(pThis)) {
        void* p = DynDowncast(obj, pWndClass);
        if (p != nullptr) impl__ShowWindow_CWnd__QEAAHH_Z(static_cast<CWnd*>(p), SW_HIDE);
    }
}

// Symbol: ?InsertPane@CPaneContainerManager@@UEAAHPEAVCDockablePane@@0KPEBUtagRECT@@W4AFX_DOCK_METHOD@@@Z
// Decoded from retail ?InsertPane@CPaneContainerManager@@UEAAHPEAVCDockablePane@@0KPEBUtagRECT@@W4AFX_DOCK_METHOD@@@Z,
// entry RVA 0xa8970 (mfc140.dll). An earlier revision of this comment called it
// 209 instructions that call CalcRects and AddPaneAndPaneContainer; that is the
// count disas.py prints before the next known export, and neither of those two
// is called from here. The real body is 29 instructions, 0xa8970 through the
// `ret` at 0xa89c1 plus the throw at 0xa89c2 (0xa89d0 starts
// ?AddPaneToRecentPaneContainer@):
//
//   if (m_pRootContainer == NULL) AfxThrowInvalidArgException();  // 0x225b80
//   BOOL bResult = FALSE;
//   if (pTargetControlBar != NULL) {
//       POSITION pos = <first node of m_lstControlBars whose data ==
//                       pTargetControlBar>;                        // 0xa898b
//       if (pos != NULL)
//           bResult = AddPaneAndPaneDivider(pTargetControlBar,     // 0xa9a00
//                                           pControlBarToInsert, pos,
//                                           dwAlignment);
//   }
//   return bResult;
//
// `lpRect` and `dockMethod` are never read: their stack slots are untouched and
// the two registers holding them at entry are dead.
//
// The argument order into AddPaneAndPaneDivider is retail's (0xa89a6..0xa89b4):
// rdx = pTargetControlBar becomes pBarOriginal and r8 = pControlBarToInsert
// becomes pBarToInsert, i.e. the two are swapped relative to this function's
// own parameter order.
//
// DEVIATION: OpenMFC keeps m_lstControlBars in the side table described at the
// top of this file and has no POSITION to hand on, so NULL is passed for
// posNearestBar where retail passes the found node. The insertion locates the
// target in the tree and orders the side-table list around it.
extern "C" int MS_ABI impl__InsertPane_CPaneContainerManager__UEAAHPEAVCDockablePane__0KPEBUtagRECT__W4AFX_DOCK_METHOD___Z(
    void* pThis, void* pControlBarToInsert, void* pTargetControlBar,
    unsigned long dwAlignment, const RECT* lpRect, int dockMethod) {
    (void)lpRect;      // dead in retail too -- see above
    (void)dockMethod;  // dead in retail too -- see above
    if (pThis == nullptr) return FALSE;
    if (Field<void*>(pThis, kOffRootContainer) == nullptr) {
        impl__AfxThrowInvalidArgException__YAXXZ();
        return FALSE;
    }
    if (pTargetControlBar == nullptr) return FALSE;

    bool bFound = false;
    {
        std::lock_guard<std::mutex> lock(g_wave2Mutex);
        std::vector<void*>* panes = PaneListLocked(pThis);
        bFound = panes != nullptr &&
                 std::find(panes->begin(), panes->end(), pTargetControlBar) != panes->end();
    }
    if (!bFound) return FALSE;
    return impl__AddPaneAndPaneDivider_CPaneContainerManager__IEAAHPEAVCDockablePane__0PEAU__POSITION__K_Z(
        pThis, pTargetControlBar, pControlBarToInsert, nullptr, dwAlignment);
}

// Symbol: ?IsEmpty@CPaneContainerManager@@QEBAHXZ
// Decoded from retail ?IsEmpty@CPaneContainerManager@@QEBAHXZ, entry RVA 0xaa8e0
// (mfc140.dll) / 0xaa320 (mfc140u.dll): the whole body is
// `xor %eax,%eax; cmp %rax,0x20(%rcx); sete %al`, i.e.
// `return m_lstControlBars.GetCount() == 0;` -- +0x20 is m_nCount of the CObList
// embedded at +0x08.
//
// DEVIATION: reads the side-table pane list rather than that raw word, for the
// reason given in the layout comment at the top of this file.
extern "C" int MS_ABI impl__IsEmpty_CPaneContainerManager__QEBAHXZ(const void* pThis) {
    if (pThis == nullptr) return TRUE;
    std::lock_guard<std::mutex> lock(g_wave2Mutex);
    auto it = g_containerManagerPanes.find(const_cast<void*>(pThis));
    return (it == g_containerManagerPanes.end() || it->second.panes.empty()) ? TRUE : FALSE;
}

// Symbol: ?IsRootPaneContainerVisible@CPaneContainerManager@@UEBAHXZ
// Decoded from retail ?IsRootPaneContainerVisible@CPaneContainerManager@@UEBAHXZ,
// entry RVA 0xaa690 (mfc140.dll): `m_pRootContainer == NULL ? FALSE :
// m_pRootContainer->IsVisible()` -- tail jump to ?IsVisible@CPaneContainer@@
// (entry RVA 0xa7150, mfc140.dll).
extern "C" int MS_ABI impl__IsRootPaneContainerVisible_CPaneContainerManager__UEBAHXZ(const void* pThis) {
    if (pThis == nullptr) return FALSE;
    const void* pRoot = Field<void*>(pThis, kOffRootContainer);
    return pRoot == nullptr ? FALSE : impl__IsVisible_CPaneContainer__QEBAHXZ(pRoot);
}

// Symbol: ?NotifyPaneDivider@CPaneContainerManager@@QEAAXXZ
// Decoded from retail ?NotifyPaneDivider@CPaneContainerManager@@QEAAXXZ, entry
// RVA 0xaab50 (mfc140.dll):
//
//   if (m_pDefaultSlider != NULL) m_pDefaultSlider->NotifyAboutRelease();
//
// (+0x550 in CPaneDivider's vftable 0x1802f4d28 is
// ?NotifyAboutRelease@CPaneDivider@@UEAAXXZ at 0xad460, which is exported.)
extern "C" void MS_ABI impl__NotifyPaneDivider_CPaneContainerManager__QEAAXXZ(void* pThis) {
    if (pThis == nullptr) return;
    void* pSlider = Field<void*>(pThis, kOffDefaultSlider);
    if (pSlider != nullptr) openmfc::detail::Virtual<170>(impl__NotifyAboutRelease_CPaneDivider__UEAAXXZ)(pSlider);
}

// Symbol: ?FreeReleasedPaneContainer@CPaneContainer@@IEAAXXZ
// Keep the detached node available to callers of Release. Only nodes allocated
// by this manager enter its deferred cleanup path. Caller storage stays theirs.
extern "C" void MS_ABI impl__FreeReleasedPaneContainer_CPaneContainer__IEAAXXZ(void* pThis) {
    auto* node = static_cast<S_CPaneContainer*>(pThis);
    if (!node || node->m_bReleased || node->m_nRefCount > 0) return;
    const int used = int(node->m_pLeftPane != nullptr) + int(node->m_pRightPane != nullptr) +
        int(node->m_pLeftPaneContainer != nullptr) + int(node->m_pRightPaneContainer != nullptr);
    if (used > 1) return;
    auto* parent = node->m_pParentContainer;
    auto* divider = static_cast<CPaneDivider*>(node->m_pSlider);
    if (!parent || parent == Root(node->m_pContainerManager) || (divider && divider->m_dividerData.bDefaultDivider)) {
        impl__NotifyPaneDivider_CPaneContainerManager__QEAAXXZ(node->m_pContainerManager);
        return;
    }
    const bool first = parent->m_pLeftPaneContainer == node;
    if (!first && parent->m_pRightPaneContainer != node) {
        impl__AfxThrowInvalidArgException__YAXXZ();
        return;
    }
    auto*& slot = first ? parent->m_pLeftPaneContainer : parent->m_pRightPaneContainer;
    slot = node->m_pLeftPaneContainer ? node->m_pLeftPaneContainer : node->m_pRightPaneContainer;
    if (slot) slot->m_pParentContainer = parent;
    if (auto* pane = node->m_pLeftPane ? node->m_pLeftPane : node->m_pRightPane) {
        SetLeaf(*node, node->m_pLeftPane != nullptr, nullptr);
        SetLeaf(*parent, first, pane);
    }
    node->m_pLeftPaneContainer = node->m_pRightPaneContainer = node->m_pParentContainer = nullptr;
    node->m_bReleased = TRUE;
    if (divider) DestroySplitDivider(*node);
}

namespace {
bool MoveContainerDivider(void* manager, CPaneDivider& divider, int offset, void** hdwp) {
    auto* root = Root(manager);
    if (!root) return false;
    if (&divider == Field<CPaneDivider*>(manager, kOffDefaultSlider)) {
        const DWORD side = divider.GetPaneAlignment();
        const LONG minimum = DefaultDividerMinimum(*root, side);
        return MoveFrameEdgeDivider(divider, DividerThickness(root->m_rect74, side), minimum, offset) ||
               ApplyUnregisteredDividerResize(*root, divider, minimum, offset, hdwp);
    }
    auto* node = static_cast<S_CPaneContainer*>(
        impl__FindSubPaneContainer_CPaneContainer__QEAAPEAV1_PEBVCObject__W4BC_FIND_CRITERIA_1__Z(
            root, &divider, kFindBySlider));
    return node && MovePaneSplit(*node, offset, hdwp);
}
}

bool openmfc::detail::MovePaneDivider(CPaneDivider& divider, int offset, void** hdwp) {
    return MoveContainerDivider(divider.m_dividerData.pContainerManager, divider, offset, hdwp);
}

// Symbol: ?OnPaneDividerMove@CPaneContainerManager@@UEAAHPEAVCPaneDivider@@IHAEAPEAX@Z
extern "C" int MS_ABI impl__OnPaneDividerMove_CPaneContainerManager__UEAAHPEAVCPaneDivider__IHAEAPEAX_Z(
    void* pThis, void* pSlider, unsigned int, int nOffset, void** phdwp) {
    if (!pThis || !pSlider) return FALSE;
    const bool isDefault = pSlider == Field<void*>(pThis, kOffDefaultSlider);
    const bool moved = MoveContainerDivider(pThis, *static_cast<CPaneDivider*>(pSlider), nOffset, phdwp);
    // Retail returns a success flag only for internal dividers.
    return moved && !isDefault;
}

// Symbol: ?OnShowPane@CPaneContainerManager@@UEAAHPEAVCDockablePane@@H@Z
// Decoded from retail ?OnShowPane@CPaneContainerManager@@UEAAHPEAVCDockablePane@@H@Z,
// entry RVA 0xa8de0 (mfc140.dll). An earlier revision of this comment described
// this as 377 instructions driven by CPaneContainer::OnShowPane; that is wrong
// on both counts. The export is thirteen instructions long, 0xa8de0 through the
// tail jump at 0xa8e09 (0xa8e10 is where ?OnPaneDividerMove@ begins); 377 is
// how many instructions disas.py prints before the next known export:
//
//   if (m_pRootContainer != NULL)                       // +0x78
//       m_pRootContainer->CheckPaneDividerVisibility();  // direct call 0xa71c0
//   return this->IsRootPaneContainerVisible();           // vtable +0xa8, tail jmp
//
// Neither `pBar` (rdx) nor `bShow` (r8d) is read anywhere in the body -- both
// registers are dead from entry. CPaneContainer::CheckPaneDividerVisibility is
// really implemented in docking/CPaneContainer.cpp, so this does real work.
//
// DEVIATION: IsRootPaneContainerVisible is called as this file's own body rather
// than through vtable slot +0xa8; for an unsubclassed CPaneContainerManager that
// slot is exactly this body, but an override in a derived class would be missed.
extern "C" int MS_ABI impl__OnShowPane_CPaneContainerManager__UEAAHPEAVCDockablePane__H_Z(
    void* pThis, void* pBar, int bShow) {
    (void)pBar;   // dead in retail too -- see above
    (void)bShow;  // dead in retail too -- see above
    if (pThis == nullptr) return FALSE;
    void* pRoot = Field<void*>(pThis, kOffRootContainer);
    if (pRoot != nullptr) {
        impl__CheckPaneDividerVisibility_CPaneContainer__QEAAXXZ(pRoot);
    }
    return openmfc::detail::Virtual<21>(impl__IsRootPaneContainerVisible_CPaneContainerManager__UEBAHXZ)(pThis);
}

// Symbol: ?PaneFromPoint@CPaneContainerManager@@UEAAPEAVCDockablePane@@VCPoint@@HHAEAH1@Z
// Decoded from retail ?PaneFromPoint@CPaneContainerManager@@UEAAPEAVCDockablePane@@VCPoint@@HHAEAH1@Z,
// entry RVA 0xaa3d0 (mfc140.dll), 0xaa3d0..0xaa650. The shipping
// afxpanecontainermanager.h declares it
//   virtual CDockablePane* PaneFromPoint(CPoint point, int nSensitivity,
//                                        BOOL bExactBar, BOOL& bIsTabArea,
//                                        BOOL& bCaption);
// and the argument slots match: rdx = point, r8d = nSensitivity,
// r9d = bExactBar, [rsp+0x28] = &bIsTabArea, [rsp+0x30] = &bCaption.
//
//   bIsTabArea = FALSE;                                   // 0xaa40a; bCaption
//                                                         // is NOT initialised
//   for (each object o in m_lstControlBars) {             // head at +0x10
//       CDockablePane* p = DYNAMIC_DOWNCAST(CDockablePane, o);
//       if (p == NULL) continue;
//       if (!(p->GetStyle() & WS_VISIBLE)) continue;      // bt $0x1c
//       CRect rect;   ::GetWindowRect(p->m_hWnd, &rect);
//       CRect rectTabAreaTop, rectTabAreaBottom;
//       p->GetTabArea(rectTabAreaTop, rectTabAreaBottom); // vtable +0x668
//       if (::PtInRect(&rectTabAreaTop, point) ||
//           ::PtInRect(&rectTabAreaBottom, point)) { bIsTabArea = TRUE; return p; }
//       if (p->HitTest(point, TRUE) == HTCAPTION)         // vtable +0x678
//           { bCaption = TRUE; return p; }
//       rect.top    += p->GetCaptionHeight();             // vtable +0x358
//       rect.bottom -= rectTabAreaBottom.Height();        // 0xaa4fc..0xaa506
//       if (!::PtInRect(&rect, point)) continue;
//       <smart-docking-manager branch -- see DEVIATIONS>   // 0xaa513..0xaa54f
//       ::InflateRect(&rect, -nSensitivity, -nSensitivity);
//       if (!::PtInRect(&rect, point)) return p;          // in the border band
//       if (nSensitivity == 0) return p;
//   }
//   if (bExactBar) return NULL;                           // 0xaa58f
//   for (each object o in m_lstControlBars) {             // second pass
//       CDockablePane* p = DYNAMIC_DOWNCAST(CDockablePane, o);
//       CRect rect;   ::GetWindowRect(p->m_hWnd, &rect);
//       ::InflateRect(&rect, nSensitivity, nSensitivity);
//       if (::PtInRect(&rect, point)) return p;
//   }
//   return NULL;
//
// The sense of the deflated test is retail's and was read twice: 0xaa575 is
// `je` on the ::PtInRect result, so it is the point landing OUTSIDE the rect
// shrunk by nSensitivity -- i.e. within nSensitivity of the pane's border --
// that selects the pane; a point deep inside keeps searching.
//
// Slot identifications, read out of the retail CDockablePane vftable at
// 0x1802e3068 (mfc140.dll): +0x358 is ?GetCaptionHeight@CDockablePane@@UEBAHXZ
// (0x46520), +0x678 is ?HitTest@CDockablePane@@UEAAHVCPoint@@H@Z (0x40e20), and
// +0x668 is the unexported body at 0x3fc20, whose whole text is
// `::SetRectEmpty(rectTabAreaTop); ::SetRectEmpty(rectTabAreaBottom);` -- that is
// afxdockablepane.h's base GetTabArea, which CTabbedPane overrides. HTCAPTION is
// 2, which is what the `cmp $0x2,%eax` at 0xaa4da tests.
//
// DEVIATIONS:
//  * GetTabArea is NOT dispatched; both tab rects stay empty, which is exactly
//    the retail base-class behaviour for a plain CDockablePane but wrong for a
//    CTabbedPane. OpenMFC's only GetTabArea body for this hierarchy,
//    ?GetTabArea@CTabbedPane@@ (docking/CTabbedPane.cpp:54), fills its second
//    out-parameter with the *pane* area rather than the bottom tab strip, so
//    wiring it in here would report a hit anywhere in the pane as a tab hit and
//    would subtract the pane height from rect.bottom. Leaving both rects empty
//    loses the tab-area report; using that body would produce wrong answers.
//    See the headerRequest filed with this change.
//  * The smart-docking branch at 0xaa513 is not reproduced. Retail takes
//    ::GetParent(p->m_hWnd), wraps it with CWnd::FromHandle (0x289180), asks
//    afxGlobalUtils (0x1803aacf8) for the CDockingManager that owns it
//    (?GetDockingManager@CGlobalUtils@@, 0x6ccc0) and, when that manager's
//    +0x308 object has non-zero +0x8 and +0xc, sets bCaption from its +0x1b8
//    field (`bCaption = (v == 8)`, taken only when (unsigned)(v-4) <= 4) and
//    returns the pane. Those three CDockingManager offsets are not modelled in
//    this repo and inventing them is not an option, so this body always takes
//    retail's fall-through at 0xaa555, which is the path retail itself takes
//    when no docking manager is found.
//  * Entries whose CDockablePane downcast fails are skipped in the SECOND pass
//    too; retail passes the NULL through to ::GetWindowRect there.
//  * `this` is NULL-checked.
// The generated stub's parameter list omitted the implicit `this` and both
// out-parameters. The by-value CPoint is one 8-byte register argument under the
// MS x64 ABI (retail hands it straight to ::PtInRect as a POINT), so it is taken
// here as an opaque 64-bit value, exactly as CDockablePane::HitTest does.
extern "C" void* MS_ABI impl__PaneFromPoint_CPaneContainerManager__UEAAPEAVCDockablePane__VCPoint__HHAEAH1_Z(
    void* pThis, long long point, int nSensitivity, int bExactBar,
    int* pbIsTabArea, int* pbCaption) {
    POINT pt;
    std::memcpy(&pt, &point, sizeof(pt));
    if (pbIsTabArea != nullptr) *pbIsTabArea = FALSE;
    if (pThis == nullptr) return nullptr;

    CRuntimeClass* pDockableClass = impl__GetThisClass_CDockablePane__SAPEAUCRuntimeClass__XZ();
    std::lock_guard<std::mutex> lock(g_wave2Mutex);
    std::vector<void*>* panes = PaneListLocked(pThis);
    if (panes == nullptr) return nullptr;

    for (void* obj : *panes) {
        void* p = DynDowncast(obj, pDockableClass);
        if (p == nullptr) continue;
        if (!(impl__GetStyle_CWnd__QEBAKXZ(static_cast<const CWnd*>(p)) & WS_VISIBLE)) continue;

        RECT rect = {0, 0, 0, 0};
        ::GetWindowRect(static_cast<const CWnd*>(p)->GetSafeHwnd(), &rect);

        // GetTabArea (retail: CDockablePane vtable +0x668) -- base behaviour only,
        // see the DEVIATIONS note above.
        const RECT rectTabAreaTop    = {0, 0, 0, 0};
        const RECT rectTabAreaBottom = {0, 0, 0, 0};
        if (::PtInRect(&rectTabAreaTop, pt) || ::PtInRect(&rectTabAreaBottom, pt)) {
            if (pbIsTabArea != nullptr) *pbIsTabArea = TRUE;
            return p;
        }

        if (openmfc::detail::Virtual<207>(impl__HitTest_CDockablePane__UEAAHVCPoint__H_Z)(p, point, TRUE) == HTCAPTION) {
            if (pbCaption != nullptr) *pbCaption = TRUE;
            return p;
        }

        rect.top    += openmfc::detail::Virtual<107>(impl__GetCaptionHeight_CDockablePane__UEBAHXZ)(p);
        rect.bottom += rectTabAreaBottom.top - rectTabAreaBottom.bottom;
        if (!::PtInRect(&rect, pt)) continue;

        // retail's smart-docking branch sits here -- see the DEVIATIONS note.
        ::InflateRect(&rect, -nSensitivity, -nSensitivity);
        if (!::PtInRect(&rect, pt)) return p;
        if (nSensitivity == 0) return p;
    }

    if (bExactBar) return nullptr;

    for (void* obj : *panes) {
        void* p = DynDowncast(obj, pDockableClass);
        if (p == nullptr) continue;
        RECT rect = {0, 0, 0, 0};
        ::GetWindowRect(static_cast<const CWnd*>(p)->GetSafeHwnd(), &rect);
        ::InflateRect(&rect, nSensitivity, nSensitivity);
        if (::PtInRect(&rect, pt)) return p;
    }
    return nullptr;
}

// Symbol: ?ReleaseEmptyPaneContainers@CPaneContainerManager@@QEAAXXZ
// Decoded from retail ?ReleaseEmptyPaneContainers@CPaneContainerManager@@QEAAXXZ,
// entry RVA 0xaae10 (mfc140.dll):
//
//   if (m_pRootContainer != NULL) m_pRootContainer->ReleaseEmptyPaneContainer();
extern "C" void MS_ABI impl__ReleaseEmptyPaneContainers_CPaneContainerManager__QEAAXXZ(void* pThis) {
    if (pThis == nullptr) return;
    void* pRoot = Field<void*>(pThis, kOffRootContainer);
    if (pRoot != nullptr) impl__ReleaseEmptyPaneContainer_CPaneContainer__QEAAXXZ(pRoot);
}

// Symbol: ?RemoveAllPanesAndPaneDividers@CPaneContainerManager@@QEAAXXZ
// Decoded from retail ?RemoveAllPanesAndPaneDividers@CPaneContainerManager@@QEAAXXZ,
// entry RVA 0xaaa20 (mfc140.dll):
//
//   for (each node in m_lstControlBars) {
//       CBasePane* p = DYNAMIC_DOWNCAST(CBasePane, node->data);
//       if (p->GetStyle() & WS_VISIBLE) m_lstControlBars.RemoveAt(node);
//   }
//   for (each node in m_lstSliders) { ... same, m_lstSliders.RemoveAt(node) ... }
//
// The WS_VISIBLE sense is deliberate and was read twice: `bt $0x1c,%eax` followed
// by `jae <continue>` skips the RemoveAt when bit 28 is clear, so it is the
// VISIBLE entries that get unlinked and hidden ones that stay. Neither list's
// elements are destroyed -- only unlinked.
//
// DEVIATION: entries whose CBasePane downcast fails are skipped instead of being
// passed to GetStyle as NULL.
extern "C" void MS_ABI impl__RemoveAllPanesAndPaneDividers_CPaneContainerManager__QEAAXXZ(void* pThis) {
    if (pThis == nullptr) return;
    CRuntimeClass* pBasePaneClass = impl__GetThisClass_CBasePane__SAPEAUCRuntimeClass__XZ();
    std::lock_guard<std::mutex> lock(g_wave2Mutex);
    std::vector<void*>* panes = PaneListLocked(pThis);
    if (panes != nullptr) {
        for (size_t i = 0; i < panes->size();) {
            void* p = DynDowncast((*panes)[i], pBasePaneClass);
            if (p != nullptr &&
                (impl__GetStyle_CWnd__QEBAKXZ(static_cast<const CWnd*>(p)) & WS_VISIBLE)) {
                panes->erase(panes->begin() + static_cast<long>(i));
            } else {
                ++i;
            }
        }
    }
    std::vector<void*>& sliders = SliderList(pThis);
    for (size_t i = 0; i < sliders.size();) {
        void* p = DynDowncast(sliders[i], pBasePaneClass);
        if (p != nullptr &&
            (impl__GetStyle_CWnd__QEBAKXZ(static_cast<const CWnd*>(p)) & WS_VISIBLE)) {
            sliders.erase(sliders.begin() + static_cast<long>(i));
        } else {
            ++i;
        }
    }
}

// Symbol: ?RemoveNonValidPanes@CPaneContainerManager@@QEAAXXZ
// Decoded from retail ?RemoveNonValidPanes@CPaneContainerManager@@QEAAXXZ, entry
// RVA 0xaace0 (mfc140.dll):
//
//   if (m_pRootContainer != NULL) m_pRootContainer->RemoveNonValidPanes();
extern "C" void MS_ABI impl__RemoveNonValidPanes_CPaneContainerManager__QEAAXXZ(void* pThis) {
    if (pThis == nullptr) return;
    void* pRoot = Field<void*>(pThis, kOffRootContainer);
    if (pRoot != nullptr) impl__RemoveNonValidPanes_CPaneContainer__QEAAXXZ(pRoot);
}

// Symbol: ?RemovePaneDivider@CPaneContainerManager@@UEAAXPEAVCPaneDivider@@@Z
extern "C" void MS_ABI impl__RemovePaneDivider_CPaneContainerManager__UEAAXPEAVCPaneDivider___Z(
    void* pThis, void* pSlider) {
    if (!pThis || !pSlider) return;
    auto& owner = static_cast<CPaneDivider*>(pSlider)->m_dividerData.pContainerManager;
    if (owner == pThis) owner = nullptr;
    {
        std::lock_guard<std::mutex> lock(g_wave2Mutex);
        auto& sliders = SliderList(pThis);
        sliders.erase(std::remove(sliders.begin(), sliders.end(), pSlider), sliders.end());
    }
    if (auto* root = Root(pThis)) {
        auto* node = static_cast<S_CPaneContainer*>(
            impl__FindSubPaneContainer_CPaneContainer__QEAAPEAV1_PEBVCObject__W4BC_FIND_CRITERIA_1__Z(
                root, pSlider, kFindBySlider));
        if (node) node->m_pSlider = nullptr;
    }
}

// Symbol: ?RemovePaneFromPaneContainer@CPaneContainerManager@@UEAAHPEAVCDockablePane@@@Z
// Retail entry RVA 0xa8c30 (mfc140.dll), 112 instructions -- an earlier revision
// of this comment said 401, which is what disas.py prints before the next known
// export. What it actually does:
//
//   if (m_pRootContainer == NULL) return FALSE;
//   BOOL bLeftBar = FALSE;
//   CPaneContainer* p = FindPaneContainer(pControlBar, bLeftBar);  // vtable +0x128
//   if (p == NULL) return FALSE;
//   p->DeletePane(pControlBar, bLeftBar ? BC_FIND_BY_LEFT_BAR       // vtable +0x60
//                                       : BC_FIND_BY_RIGHT_BAR);
//   m_pRootContainer->CheckPaneDividerVisibility();                 // 0xa71c0
//   if (p->m_pSlider != NULL) {                                     // +0x18
//       if (m_lstSliders does not contain p->m_pSlider)
//           AfxThrowInvalidArgException();                          // 0x225b80
//       p->m_pSlider->ShowWindow(SW_HIDE);                          // 0x2a79e0
//   }
//   POSITION pos = <node of m_lstControlBars holding pControlBar>;
//   if (pos != NULL) {
//       CList<HWND,HWND> lst;                    // stack local, vftable 0x1802e7198
//       for (each o in m_lstControlBars)
//           lst.AddTail(DYNAMIC_DOWNCAST(CWnd, o) ? o->m_hWnd : NULL);
//       pControlBar->m_recentDockInfo.SaveListOfRecentPanes(          // 0xd2310
//           lst, !m_pDockSite->IsKindOf(<CRuntimeClass at 0x1803aa418>));
//       m_lstControlBars.RemoveAt(pos);                             // 0x2306f0
//   }
//   return TRUE;
//
// (+0x2b8 of CDockablePane is the CRecentDockSiteInfo the save call is made on;
// 0xd2310 (mfc140.dll) resolves to ?SaveListOfRecentPanes@CRecentDockSiteInfo@@QEAAXAEAV?$CList@PEAUHWND__@@PEAU1@@@H@Z.)
// There is no ReleaseEmptyPaneContainer call, no sibling re-parenting and no
// divider destruction anywhere in the body; the earlier description of those was
// wrong.
extern "C" int MS_ABI impl__RemovePaneFromPaneContainer_CPaneContainerManager__UEAAHPEAVCDockablePane___Z(
    void* pThis, void* pControlBar) {
    if (pThis == nullptr || Field<void*>(pThis, kOffRootContainer) == nullptr) return FALSE;

    int bLeftBar = FALSE;
    void* pContainer = openmfc::detail::Virtual<37>(impl__FindPaneContainer_CPaneContainerManager__UEAAPEAVCPaneContainer__PEAVCDockablePane__AEAH_Z)(
        pThis, pControlBar, &bLeftBar);
    if (pContainer == nullptr) return FALSE;

    using RecentList = openmfc::detail::crecentpanecontainerinfo::ListS;
    using RecentNode = openmfc::detail::crecentpanecontainerinfo::CNode;
    struct RecentNodes {
        RecentNode* head = nullptr;
        RecentNode* tail = nullptr;
        ~RecentNodes() {
            while (head != nullptr) {
                RecentNode* next = head->pNext;
                std::free(head);
                head = next;
            }
        }
        bool Append(HWND hWnd) {
            RecentNode* node = static_cast<RecentNode*>(std::malloc(sizeof(RecentNode)));
            if (node == nullptr) return false;
            node->pNext = nullptr;
            node->pPrev = tail;
            node->data = hWnd;
            if (tail != nullptr) tail->pNext = node; else head = node;
            tail = node;
            return true;
        }
    } recentNodes;

    bool bFound = false;
    bool bAllocationFailed = false;
    {
        std::lock_guard<std::mutex> lock(g_wave2Mutex);
        std::vector<void*>* panes = PaneListLocked(pThis);
        if (panes != nullptr) {
            bFound = pControlBar != nullptr &&
                     std::find(panes->begin(), panes->end(), pControlBar) != panes->end();
            if (bFound) {
                CRuntimeClass* pWndClass = impl__GetThisClass_CWnd__SAPEAUCRuntimeClass__XZ();
                for (void* obj : *panes) {
                    void* pWnd = DynDowncast(obj, pWndClass);
                    if (!recentNodes.Append(pWnd != nullptr
                            ? static_cast<CWnd*>(pWnd)->m_hWnd : nullptr)) {
                        bAllocationFailed = true;
                        break;
                    }
                }
            }
        }
    }

    if (bAllocationFailed) {
        impl__AfxThrowMemoryException__YAXXZ();
        return FALSE;
    }

    if (bFound) {
        RecentList sourceList{};
        sourceList.pNodeHead = recentNodes.head;

        CWnd* pDockSite = static_cast<CWnd*>(Field<void*>(pThis, kOffDockSite));
        const bool bPaneFrame = DynDowncast(
            pDockSite, impl__GetThisClass_CPaneFrameWnd__SAPEAUCRuntimeClass__XZ()) != nullptr;
        // CDockablePane::m_recentDockInfo is the 0x120-byte member at +0x2b8.
        impl__SaveListOfRecentPanes_CRecentDockSiteInfo__QEAAXAEAV__CList_PEAUHWND____PEAU1___H_Z(
            static_cast<char*>(pControlBar) + 0x2b8, &sourceList, bPaneFrame ? FALSE : TRUE);

    }

    auto* node = static_cast<S_CPaneContainer*>(pContainer);
    auto* outer = Field<CPaneDivider*>(pThis, kOffDefaultSlider);
    if (outer) {
        outer->RemovePane(static_cast<CDockablePane*>(pControlBar));
    } else {
        SetLeaf(*node, bLeftBar != FALSE, nullptr);
        {
            std::lock_guard<std::mutex> lock(g_wave2Mutex);
            RemovePane(g_containerManagerPanes[pThis], pControlBar);
        }
        CollapseSplit(node);
        if (auto* root = Root(pThis); !::IsRectEmpty(&root->m_rect74))
            openmfc::detail::Virtual<20>(impl__Resize_CPaneContainer__UEAAXVCRect__AEAPEAXH_Z)(root, &root->m_rect74, nullptr, TRUE);
    }
    return TRUE;
}

// Symbol: ?ReplacePane@CPaneContainerManager@@UEAAHPEAVCDockablePane@@0@Z
// Decoded from retail ?ReplacePane@CPaneContainerManager@@UEAAHPEAVCDockablePane@@0@Z,
// entry RVA 0xa9e80 (mfc140.dll):
//
//   POSITION pos = <first node of m_lstControlBars whose data == pBarOld>;
//   if (pos == NULL) { m_lstControlBars.AddTail(pBarNew); return TRUE; }
//   BOOL bLeftBar = FALSE;
//   CPaneContainer* pContainer = FindPaneContainer(pBarOld, bLeftBar);  // vtable +0x128
//   if (pContainer == NULL) return TRUE;                                // nothing else happens
//   if (bLeftBar) pContainer->m_pBarLeftTop = pBarNew;                  // +0x08
//   else          pContainer->m_pBarRightBottom = pBarNew;              // +0x10
//   m_lstControlBars.InsertAfter(pos, pBarNew);                         // 0x230690
//   m_lstControlBars.RemoveAt(pos);
//   return TRUE;                                                       // every path
//
// The two container stores are exactly what ?SetPane@CPaneContainer@@ (entry RVA
// 0xa5200, mfc140.dll) does, so they go through that export here.
//
// The pane list is also used by default dividers whose root pane has no
// g_paneToContainer entry, so update the list independently of the node lookup.
extern "C" int MS_ABI impl__ReplacePane_CPaneContainerManager__UEAAHPEAVCDockablePane__0_Z(
    void* pThis, void* pBarOld, void* pBarNew) {
    if (pThis == nullptr) return TRUE;
    {
        std::lock_guard<std::mutex> lock(g_wave2Mutex);
        std::vector<void*>* panes = PaneListLocked(pThis);
        const bool bFound = panes != nullptr &&
                            std::find(panes->begin(), panes->end(), pBarOld) != panes->end();
        if (!bFound) {
            AddUniquePane(g_containerManagerPanes[pThis], pBarNew);
            return TRUE;
        }
    }
    int bLeftBar = FALSE;
    void* pContainer = openmfc::detail::Virtual<37>(impl__FindPaneContainer_CPaneContainerManager__UEAAPEAVCPaneContainer__PEAVCDockablePane__AEAH_Z)(
        pThis, pBarOld, &bLeftBar);
    auto* node = static_cast<S_CPaneContainer*>(pContainer);
    if (node) SetLeaf(*node, bLeftBar != FALSE, pBarNew);
    {
        std::lock_guard<std::mutex> lock(g_wave2Mutex);
        std::vector<void*>* panes = PaneListLocked(pThis);
        if (panes) {
            auto pos = std::find(panes->begin(), panes->end(), pBarOld);
            if (pos != panes->end()) {
                if (pBarNew) *pos = pBarNew;
                else panes->erase(pos);
            }
        }
    }
    if (node && !pBarNew) CollapseSplit(node);
    return TRUE;
}

bool openmfc::detail::DetachContainerPane(void* manager, CDockablePane& pane) {
    return ContainerHasPane(manager, &pane) &&
        openmfc::detail::Virtual<18>(impl__ReplacePane_CPaneContainerManager__UEAAHPEAVCDockablePane__0_Z)(manager, &pane, nullptr);
}

void openmfc::detail::AttachDividerPane(CPaneDivider* divider, CDockablePane* pane) {
    void* manager = divider->m_dividerData.pContainerManager;
    auto* root = Root(manager);
    if (!root || !pane) return;
    if (openmfc::detail::Virtual<37>(impl__FindPaneContainer_CPaneContainerManager__UEAAPEAVCPaneContainer__PEAVCDockablePane__AEAH_Z)(
            manager, pane, nullptr)) return;
    S_CPaneContainer* recent = nullptr;
    {
        std::lock_guard<std::mutex> lock(g_wave2Mutex);
        if (const auto found = PaneReservations().find(pane);
            found != PaneReservations().end() && found->second.manager == manager) recent = found->second.container;
    }
    if (recent) {
        if (openmfc::detail::Virtual<10>(impl__AddPaneToRecentPaneContainer_CPaneContainerManager__UEAAPEAVCDockablePane__PEAV2_PEAVCPaneContainer___Z)(
                manager, pane, recent)) return;
        ForgetDividerPane(*pane);
    }
    if (!root->m_pLeftPane && !root->m_pLeftPaneContainer) {
        SetLeaf(*root, true, pane);
    } else {
        void* first = nullptr;
        {
            std::lock_guard<std::mutex> lock(g_wave2Mutex);
            first = FirstPane(g_containerManagerPanes[manager]);
        }
        const DWORD alignment = divider->GetPaneAlignment();
        const DWORD side = alignment == kCbrsAlignTop || alignment == kCbrsAlignBottom
            ? kCbrsAlignRight : kCbrsAlignBottom;
        if (first && impl__AddPaneAndPaneDivider_CPaneContainerManager__IEAAHPEAVCDockablePane__0PEAU__POSITION__K_Z(
                manager, first, pane, nullptr, side)) return;
    }
    std::lock_guard<std::mutex> lock(g_wave2Mutex);
    AddUniquePane(g_containerManagerPanes[manager], pane);
}

void openmfc::detail::ResizeDividerPanes(CPaneDivider* divider, const RECT& bounds) {
    if (auto* root = divider ? Root(divider->m_dividerData.pContainerManager) : nullptr)
        openmfc::detail::Virtual<20>(impl__Resize_CPaneContainer__UEAAXVCRect__AEAPEAXH_Z)(root, &bounds, nullptr, TRUE);
}

bool openmfc::detail::DividerHasVisiblePanes(const CPaneDivider* divider) {
    const auto* root = divider ? Root(divider->m_dividerData.pContainerManager) : nullptr;
    return root && impl__IsVisible_CPaneContainer__QEBAHXZ(root);
}

void openmfc::detail::RefreshDividerPanes(CPaneDivider* divider) {
    const auto* root = divider ? Root(divider->m_dividerData.pContainerManager) : nullptr;
    if (root && !::IsRectEmpty(&root->m_rect74)) ResizeDividerPanes(divider, root->m_rect74);
}

// Symbol: ?ResizePaneContainers@CPaneContainerManager@@UEAAXIHHAEAPEAX@Z
// Decoded from retail ?ResizePaneContainers@CPaneContainerManager@@UEAAXIHHAEAPEAX@Z,
// entry RVA 0xa9de0 (mfc140.dll):
//
//   if (m_pRootContainer == NULL) return;
//   m_pRootContainer->StretchPaneContainer(                 // vtable +0x78
//       bExpand ? nOffset : -nOffset,
//       (UINT)(nSide - 1) <= 1,      // setbe on (nSide-1) vs 1 -> nSide is 1 or 2
//       TRUE,                        // bLeftBar
//       TRUE,                        // bMoveSlider
//       hdwp);
extern "C" void MS_ABI impl__ResizePaneContainers_CPaneContainerManager__UEAAXIHHAEAPEAX_Z(
    void* pThis, unsigned int nSide, int bExpand, int nOffset, void** phdwp) {
    if (pThis == nullptr) return;
    void* pRoot = Field<void*>(pThis, kOffRootContainer);
    if (pRoot == nullptr) return;
    const int bStretchHorz = (nSide - 1u) <= 1u ? TRUE : FALSE;
    openmfc::detail::Virtual<15>(impl__StretchPaneContainer_CPaneContainer__UEAAHHHHHAEAPEAX_Z)(
        pRoot, bExpand ? nOffset : -nOffset, bStretchHorz, TRUE, TRUE, phdwp);
}

// Symbol: ?ResizePaneContainers@CPaneContainerManager@@UEAAXVCRect@@AEAPEAX@Z
// Decoded from retail ?ResizePaneContainers@CPaneContainerManager@@UEAAXVCRect@@AEAPEAX@Z,
// entry RVA 0xa9e40 (mfc140.dll):
//
//   if (m_pRootContainer == NULL) return;
//   m_pRootContainer->Resize(rect, hdwp, FALSE);            // vtable +0xa0
//
// (`rect` is a by-value CRect, so it arrives as a pointer and retail copies the
// 16 bytes into its own outgoing slot before the call.)
extern "C" void MS_ABI impl__ResizePaneContainers_CPaneContainerManager__UEAAXVCRect__AEAPEAX_Z(
    void* pThis, const RECT* pRect, void** phdwp) {
    if (pThis == nullptr) return;
    void* pRoot = Field<void*>(pThis, kOffRootContainer);
    if (pRoot == nullptr) return;
    RECT rectCopy = pRect ? *pRect : RECT{0, 0, 0, 0};
    openmfc::detail::Virtual<20>(impl__Resize_CPaneContainer__UEAAXVCRect__AEAPEAXH_Z)(pRoot, &rectCopy, phdwp, FALSE);
}

namespace {

constexpr unsigned maxArchiveDepth = 128;
constexpr unsigned maxArchiveNodes = 16384;

class ArchivedSiblingIds : public CList<UINT, UINT> {
public:
    void TransferTo(S_CListUINT& ids) {
        ClearSiblingIds(ids);
        ids.m_pNodeHead = std::exchange(m_pNodeHead, nullptr);
        ids.m_pNodeTail = std::exchange(m_pNodeTail, nullptr);
        ids.m_nCount = std::exchange(m_nCount, 0);
        ids.m_pNodeFree = std::exchange(m_pNodeFree, nullptr);
        ids.m_pBlocks = std::exchange(m_pBlocks, nullptr);
        ids.m_nBlockSize = m_nBlockSize;
    }
};

struct ArchivedLeaf {
    int id = 0;
    ArchivedSiblingIds siblingIds;
    std::unique_ptr<CDockablePane> tabbed;
    CDockablePane* pane = nullptr;
};

struct ArchivedContainer {
    ArchivedLeaf leaves[2];
    int dividerId = 0;
    std::unique_ptr<CPaneDivider> divider;
    std::unique_ptr<ArchivedContainer> children[2];
    std::unique_ptr<S_CPaneContainer> storage;
};

int FirstStoredTabId(CDockablePane* pane) {
    if (!pane || !pane->IsKindOf(RUNTIME_CLASS(CBaseTabbedPane))) return 0;
    auto* tabs = static_cast<CBaseTabbedPane*>(pane)->GetTabs();
    const auto* state = openmfc::detail::mfccore::FindTabCtrlState(tabs);
    if (!state) return 0;
    for (const auto& tab : state->tabs) {
        const HWND hwnd = tab.window ? tab.window->m_hWnd : nullptr;
        if (!hwnd || tab.temporary) continue;
        const int id = ::GetDlgCtrlID(hwnd);
        if (id && id != -1) return id;
    }
    return 0;
}

void WriteContainer(const S_CPaneContainer& node, CArchive& ar, unsigned depth, unsigned& remaining) {
    if (depth == maxArchiveDepth || !remaining)
        AfxThrowArchiveException(CArchiveException::badIndex, nullptr);
    --remaining;
    for (auto* leaf : {node.m_pLeftPane, node.m_pRightPane}) {
        auto* pane = static_cast<CDockablePane*>(leaf);
        const int id = pane && pane->m_hWnd ? ::GetDlgCtrlID(pane->m_hWnd) : 0;
        if (id == -1 && FirstStoredTabId(pane))
            impl__SaveTabbedPane_CPaneContainer__IEAAXAEAVCArchive__PEAVCDockablePane___Z(nullptr, ar, pane);
        else
            ar << (id == -1 ? 0 : id);
    }
    auto* divider = static_cast<CPaneDivider*>(node.m_pSlider);
    const int dividerId = divider && divider->m_hWnd && !divider->m_dividerData.bDefaultDivider
        ? ::GetDlgCtrlID(divider->m_hWnd) : 0;
    ar << dividerId;
    if (dividerId) openmfc::detail::Virtual<2>(impl__Serialize_CPaneDivider__UEAAXAEAVCArchive___Z)(divider, ar);
    for (auto* child : {node.m_pLeftPaneContainer, node.m_pRightPaneContainer}) {
        ar << int(child != nullptr);
        if (child) WriteContainer(*child, ar, depth + 1, remaining);
    }
}

void ReadContainer(ArchivedContainer& draft, S_CPaneContainer& context, CArchive& ar,
                   unsigned depth, unsigned& remaining) {
    if (depth == maxArchiveDepth || !remaining)
        AfxThrowArchiveException(CArchiveException::badIndex, nullptr);
    --remaining;
    for (auto& leaf : draft.leaves) {
        ar >> leaf.id;
        if (leaf.id == -1) {
            leaf.tabbed.reset(
                impl__LoadTabbedPane_CPaneContainer__IEAAPEAVCDockablePane__AEAVCArchive__AEAV__CList_II___Z(
                    reinterpret_cast<CPaneContainer*>(&context), ar, leaf.siblingIds));
            leaf.pane = leaf.tabbed.get();
        }
    }
    ar >> draft.dividerId;
    if (draft.dividerId) {
        auto* host = PaneContainerDockSite(context.m_pContainerManager);
        if (!host || !host->m_hWnd) AfxThrowInvalidArgException();
        auto* type = static_cast<CRuntimeClass*>(impl__m_pSliderRTC_CPaneDivider__2PEAUCRuntimeClass__EA);
        if (!type) type = RUNTIME_CLASS(CPaneDivider);
        std::unique_ptr<CObject> object(type->CreateObject());
        if (!object || !object->IsKindOf(RUNTIME_CLASS(CPaneDivider)))
            AfxThrowArchiveException(CArchiveException::badClass, nullptr);
        draft.divider.reset(static_cast<CPaneDivider*>(object.release()));
        LoadSplitPaneDivider(*draft.divider, ar, *host, static_cast<UINT>(draft.dividerId));
    }
    for (unsigned side = 0; side < 2; ++side) {
        int present = 0;
        ar >> present;
        if (!present) continue;
        if (present != TRUE || draft.leaves[side].id)
            AfxThrowArchiveException(CArchiveException::badFormat, nullptr);
        auto& child = draft.children[side];
        child = std::make_unique<ArchivedContainer>();
        child->storage = std::make_unique<S_CPaneContainer>();
        ReadContainer(*child, context, ar, depth + 1, remaining);
    }
}

void IndexLeaves(ArchivedContainer& draft, std::unordered_map<int, ArchivedLeaf*>& panes,
                 std::unordered_map<int, CDockablePane*>& groups) {
    for (auto& leaf : draft.leaves) {
        if (leaf.id == -1) {
            auto position = leaf.siblingIds.GetHeadPosition();
            while (position != nullptr)
                groups.emplace(static_cast<int>(leaf.siblingIds.GetNext(position)), leaf.tabbed.get());
        } else if (leaf.id) {
            if (!panes.emplace(leaf.id, &leaf).second)
                AfxThrowArchiveException(CArchiveException::badFormat, nullptr);
        }
    }
    for (auto& child : draft.children)
        if (child) IndexLeaves(*child, panes, groups);
}

void CollectEmptyArchivedGroups(const S_CPaneContainer& node, std::vector<HWND>& empty) {
    const void* panes[] = {node.m_pLeftPane, node.m_pRightPane};
    const S_CListUINT* ids[] = {&node.m_lstLeftSiblingIDs, &node.m_lstRightSiblingIDs};
    for (unsigned side = 0; side < 2; ++side) {
        const auto* pane = static_cast<const CDockablePane*>(panes[side]);
        if (!ids[side]->m_nCount || !pane || !pane->IsKindOf(RUNTIME_CLASS(CBaseTabbedPane))) continue;
        auto* tabs = static_cast<const CBaseTabbedPane*>(pane)->GetTabs();
        if (tabs && !tabs->GetTabsCount()) empty.push_back(pane->m_hWnd);
    }
    for (auto* child : {node.m_pLeftPaneContainer, node.m_pRightPaneContainer})
        if (child) CollectEmptyArchivedGroups(*child, empty);
}

void InstallContainer(S_CPaneContainer& node, ArchivedContainer& draft) {
    node.m_nField44 = draft.leaves[0].id;
    node.m_nField48 = draft.leaves[1].id;
    node.m_nField4C = draft.dividerId;
    node.m_pSlider = draft.divider.get();
    node.m_nPercent = 50;
    node.m_bRestoreDividerPosition = draft.divider != nullptr;
    node.m_nField60 = draft.divider ? draft.divider->m_dividerData.dwDividerStyle : 0;
    node.m_bDividerHorz = (node.m_nField60 & kSliderStyleHorz) != 0;
    if (draft.divider) {
        if (node.m_pContainerManager) {
            std::lock_guard<std::mutex> lock(g_wave2Mutex);
            SliderList(node.m_pContainerManager).push_back(draft.divider.get());
            draft.divider->m_dividerData.pContainerManager = node.m_pContainerManager;
        }
        draft.divider.release();
    }
    S_CListUINT* siblingLists[] = {&node.m_lstLeftSiblingIDs, &node.m_lstRightSiblingIDs};
    S_CPaneContainer** links[] = {&node.m_pLeftPaneContainer, &node.m_pRightPaneContainer};
    for (unsigned side = 0; side < 2; ++side) {
        auto& leaf = draft.leaves[side];
        leaf.siblingIds.TransferTo(*siblingLists[side]);
        SetLeaf(node, side == 0, leaf.pane);
        leaf.tabbed.release();
        auto& child = draft.children[side];
        if (!child) {
            *links[side] = nullptr;
            continue;
        }
        auto* storage = child->storage.get();
        storage->m_pContainerManager = node.m_pContainerManager;
        storage->m_pParentContainer = &node;
        {
            std::lock_guard<std::mutex> lock(g_wave2Mutex);
            OwnedSplitNodes().insert(storage);
        }
        *links[side] = child->storage.release();
        InstallContainer(*storage, *child);
    }
}

void ReplaceContainer(S_CPaneContainer& node, ArchivedContainer& draft) {
    std::vector<HWND> emptyGroups;
    CollectEmptyArchivedGroups(node, emptyGroups);
    CleanUpPaneContainer(node);
    InstallContainer(node, draft);
    for (HWND hwnd : emptyGroups) if (::IsWindow(hwnd)) ::DestroyWindow(hwnd);
}

}

void openmfc::detail::SerializePaneContainer(S_CPaneContainer& node, CArchive& ar) {
    unsigned remaining = maxArchiveNodes;
    if (ar.IsStoring()) {
        WriteContainer(node, ar, 0, remaining);
        return;
    }
    ArchivedContainer draft;
    ReadContainer(draft, node, ar, 0, remaining);
    ReplaceContainer(node, draft);
}

// Symbol: ?Serialize@CPaneContainerManager@@UEAAXAEAVCArchive@@@Z
extern "C" void MS_ABI impl__Serialize_CPaneContainerManager__UEAAXAEAVCArchive___Z(
    void* manager, CArchive& ar) {
    auto* root = Root(manager);
    if (!root) return;
    unsigned remaining = maxArchiveNodes;
    if (ar.IsStoring()) {
        std::vector<std::pair<int, int>> ordered;
        for (auto* pane : ContainerPanes(manager)) {
            if (!pane || !pane->m_hWnd) continue;
            const int id = ::GetDlgCtrlID(pane->m_hWnd);
            if (id == -1) {
                const int sibling = FirstStoredTabId(pane);
                if (sibling) ordered.emplace_back(id, sibling);
            } else if (id) {
                ordered.emplace_back(id, 0);
            }
        }
        if (ordered.size() > maxArchiveNodes * 2)
            AfxThrowArchiveException(CArchiveException::badIndex, nullptr);
        WriteContainer(*root, ar, 0, remaining);
        ar << static_cast<int>(ordered.size());
        for (const auto& [id, sibling] : ordered) {
            ar << id;
            if (id == -1) ar << sibling;
        }
        return;
    }

    ArchivedContainer draft;
    ReadContainer(draft, *root, ar, 0, remaining);
    std::unordered_map<int, ArchivedLeaf*> panes;
    std::unordered_map<int, CDockablePane*> groups;
    IndexLeaves(draft, panes, groups);

    auto* host = PaneContainerDockSite(manager);
    CGlobalUtils utils;
    auto* docking = utils.GetDockingManager(host);
    if (!docking && host) docking = utils.GetDockingManager(host->GetParentFrame());
    if (!docking) AfxThrowArchiveException(CArchiveException::generic, nullptr);
    int count = 0;
    ar >> count;
    if (count < 0 || count > int(maxArchiveNodes * 2))
        AfxThrowArchiveException(CArchiveException::badIndex, nullptr);
    PaneState ordered;
    for (int index = 0; index < count; ++index) {
        int id = 0;
        ar >> id;
        if (id == -1) {
            ar >> id;
            const auto found = groups.find(id);
            if (found != groups.end()) AddUniquePane(ordered, found->second);
        } else if (const auto found = panes.find(id); found != panes.end()) {
            auto* pane = openmfc::detail::Virtual<11>(impl__FindPaneByID_CDockingManager__UEAAPEAVCBasePane__IH_Z)(docking, id, TRUE);
            if (pane && pane->IsKindOf(RUNTIME_CLASS(CDockablePane))) {
                found->second->pane = static_cast<CDockablePane*>(pane);
                AddUniquePane(ordered, pane);
            }
        }
    }

    auto* divider = Field<CPaneDivider*>(manager, kOffDefaultSlider);
    PaneState dividerOrder;
    if (divider) dividerOrder = ordered;
    ForgetManagerReservations(manager);
    ReplaceContainer(*root, draft);
    std::lock_guard<std::mutex> lock(g_wave2Mutex);
    if (divider) g_dividerPanes[divider] = std::move(dividerOrder);
    g_containerManagerPanes[manager] = std::move(ordered);
}

// Symbol: ?SetDefaultPaneDividerForPanes@CPaneContainerManager@@QEAAXPEAVCPaneDivider@@@Z
// Decoded from retail ?SetDefaultPaneDividerForPanes@CPaneContainerManager@@QEAAXPEAVCPaneDivider@@@Z,
// entry RVA 0xaa910 (mfc140.dll):
//
//   for (each object o in m_lstControlBars)
//       if (o != NULL && o->IsKindOf(RUNTIME_CLASS(CDockablePane)))
//           ((CDockablePane*)o)->SetDefaultPaneDivider(NULL);
//
// The NULL is not a transcription slip: the `pSlider` parameter arrives in %rdx,
// is never spilled and never re-read -- %rdx is overwritten with the
// RUNTIME_CLASS pointer for the IsKindOf call and then zeroed with
// `xor %edx,%edx` (0xaa93f) immediately before the call to
// ?SetDefaultPaneDivider@CDockablePane@@QEAAXPEAUHWND__@@@Z (0x455f0), on the
// single unconditional path that reaches it. Retail really does clear every
// pane's default divider here regardless of the argument.
extern "C" void MS_ABI impl__SetDefaultPaneDividerForPanes_CPaneContainerManager__QEAAXPEAVCPaneDivider___Z(
    void* pThis, void* pSlider) {
    if (pThis == nullptr) return;
    (void)pSlider;  // dead in retail too -- see above
    CRuntimeClass* pDockableClass = impl__GetThisClass_CDockablePane__SAPEAUCRuntimeClass__XZ();
    std::vector<void*> panes;
    {
        std::lock_guard<std::mutex> lock(g_wave2Mutex);
        if (const auto* registered = PaneListLocked(pThis)) panes = *registered;
    }
    for (void* obj : panes) {
        void* p = DynDowncast(obj, pDockableClass);
        if (p != nullptr) {
            impl__SetDefaultPaneDivider_CDockablePane__QEAAXPEAUHWND_____Z(p, nullptr);
        }
    }
}

// Symbol: ?SetResizeMode@CPaneContainerManager@@UEAAXH@Z
// Decoded from retail ?SetResizeMode@CPaneContainerManager@@UEAAXH@Z, entry RVA
// 0xa9f20 (mfc140.dll):
//
//   for (each node in m_lstControlBars)
//       *(int*)((char*)node->data + 0x46c) = bResize;
//
// +0x46c is CDockablePane::m_bIsResizing (see kOffPaneIsResizing above). Retail
// writes it with no type check and no NULL check at all -- the loop body is
// literally `mov 0x10(%r8),%rax; mov (%r8),%r8; mov %edx,0x46c(%rax)`.
//
// DEVIATION: guarded with IsKindOf(CDockablePane). m_lstControlBars only ever
// receives CDockablePane* through AddPaneToList/AddPane, so the guard changes
// nothing for well-formed state, but without it a shorter CBasePane-derived
// object reaching this list would be corrupted -- OpenMFC's panes are not all
// the retail size.
extern "C" void MS_ABI impl__SetResizeMode_CPaneContainerManager__UEAAXH_Z(void* pThis, int bResize) {
    if (pThis == nullptr) return;
    CRuntimeClass* pDockableClass = impl__GetThisClass_CDockablePane__SAPEAUCRuntimeClass__XZ();
    std::lock_guard<std::mutex> lock(g_wave2Mutex);
    std::vector<void*>* panes = PaneListLocked(pThis);
    if (panes == nullptr) return;
    for (void* obj : *panes) {
        void* p = DynDowncast(obj, pDockableClass);
        if (p != nullptr) Field<int>(p, kOffPaneIsResizing) = bResize;
    }
}

// Symbol: ?StoreRecentDockSiteInfo@CPaneContainerManager@@UEAAXPEAVCDockablePane@@@Z
// Decoded from retail ?StoreRecentDockSiteInfo@CPaneContainerManager@@UEAAXPEAVCDockablePane@@@Z,
// entry RVA 0xa8bc0 (mfc140.dll). Nineteen instructions, 0xa8bc0..0xa8c06:
//
//   BOOL bLeftBar = TRUE;                                  // movl $1, 0x30(%rsp)
//   CPaneContainer* p = this->FindPaneContainer(pBar, bLeftBar);  // vtable +0x128
//   if (p != NULL) p->StoreRecentDockSiteInfo(pBar);        // vtable +0x68
//
// The `1` seeded into the bLeftBar local at 0xa8bd1 is not a typo in this
// transcription: it really is TRUE, not FALSE, and it is written before the
// FindPaneContainer call, which overwrites it.
//
// CPaneContainerManager vtable +0x128 is FindPaneContainer and CPaneContainer
// vtable +0x68 is StoreRecentDockSiteInfo; both slot numbers follow from the
// declaration order in the shipping afxpanecontainermanager.h /
// afxpanecontainer.h after CObject's five slots, and +0x128 is corroborated by
// ?RemovePaneFromPaneContainer@ (0xa8c68) using the same slot for the same call.
//
// DEVIATIONS: FindPaneContainer is called as this file's own body rather than
// through the vtable, so a derived override would be missed. And
// ?StoreRecentDockSiteInfo@CPaneContainer@@ is implemented in
// docking/CPaneContainer.cpp, but it ends in ?StoreDockInfo@CRecentDockSiteInfo@@,
// which is still an empty stub -- so the call is structurally faithful and
// currently records nothing. (An earlier revision of this comment called the
// CPaneContainer half itself a generated stub; it is not.)
extern "C" void MS_ABI impl__StoreRecentDockSiteInfo_CPaneContainerManager__UEAAXPEAVCDockablePane___Z(
    void* pThis, void* pBar) {
    if (pThis == nullptr) return;
    int bLeftBar = TRUE;
    void* pContainer = openmfc::detail::Virtual<37>(impl__FindPaneContainer_CPaneContainerManager__UEAAPEAVCPaneContainer__PEAVCDockablePane__AEAH_Z)(
        pThis, pBar, &bLeftBar);
    if (pContainer != nullptr) {
        openmfc::detail::Virtual<13>(impl__StoreRecentDockSiteInfo_CPaneContainer__UEAAXPEAVCDockablePane___Z)(pContainer, pBar);
    }
}
