// CMultiPaneFrameWnd: a floating window with several dockable panes.
// The panes are leaves of a tree in the embedded CPaneContainerManager.

#define OPENMFC_APPCORE_IMPL

#include "detail/PaneContainerLayout.h"
#include "detail/MultiPaneFrameSupport.h"
#include "detail/MfccoreSupport.h"
#include "detail/Pane16MsgmapSupport.h"
#include "detail/PaneFrameMembers.h"
#include "detail/CPaneFrameWndSupport.h"
#include "detail/VirtualCall.h"
#include "SmartDockingDrag.h"

#include <cstring>
#include <mutex>
#include <new>
#include <vector>

extern "C" {
CString* impl__GetCaptionText_CPaneFrameWnd__UEAA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ(void*, CString*);
void MS_ABI impl__AddPane_CPaneFrameWnd__UEAAXPEAVCBasePane___Z(void*, void*);
int MS_ABI impl__AddRemovePaneFromGlobalList_CPaneFrameWnd__SAHPEAVCBasePane__H_Z(void*, int);
int MS_ABI impl__OnCreate_CPaneFrameWnd__IEAAHPEAUtagCREATESTRUCTW___Z(void*, CREATESTRUCTW*);
__int64 MS_ABI impl__OnIdleUpdateCmdUI_CPaneFrameWnd__IEAA_J_K_J_Z(void*, unsigned __int64, __int64);
void MS_ABI impl__ArrangeCaptionButtons_CPaneFrameWnd__IEAAXXZ(void*);
void MS_ABI impl__SetRollUpTimer_CPaneFrameWnd__IEAAXXZ(void*);
void MS_ABI impl__KillRollupTimer_CPaneFrameWnd__IEAAXXZ(void*);

void* MS_ABI impl___0CPaneContainerManager__QEAA_XZ(void*);
void* MS_ABI impl___1CPaneContainerManager__UEAA_XZ(void*);
int MS_ABI impl__Create_CPaneContainerManager__UEAAHPEAVCWnd__PEAVCPaneDivider__PEAUCRuntimeClass___Z(void*, void*, void*, CRuntimeClass*);
void MS_ABI impl__AddPane_CPaneContainerManager__UEAAXPEAVCDockablePane___Z(void*, void*);
void* MS_ABI impl__AddPaneToRecentPaneContainer_CPaneContainerManager__UEAAPEAVCDockablePane__PEAV2_PEAVCPaneContainer___Z(void*, void*, void*);
int MS_ABI impl__AddPaneContainerManager_CPaneContainerManager__UEAAHPEAVCDockablePane__KAEAV1_H_Z(void*, void*, unsigned long, void*, int);
int MS_ABI impl__InsertPane_CPaneContainerManager__UEAAHPEAVCDockablePane__0KPEBUtagRECT__W4AFX_DOCK_METHOD___Z(
    void*, void*, void*, unsigned long, const RECT*, int);
void MS_ABI impl__GetWindowRect_CPaneContainerManager__UEBAXAEAVCRect___Z(const void*, CRect&);
int MS_ABI impl__RemovePaneFromPaneContainer_CPaneContainerManager__UEAAHPEAVCDockablePane___Z(void*, void*);
void MS_ABI impl__ResizePaneContainers_CPaneContainerManager__UEAAXVCRect__AEAPEAX_Z(void*, const RECT*, void**);
int MS_ABI impl__ReplacePane_CPaneContainerManager__UEAAHPEAVCDockablePane__0_Z(void*, void*, void*);
int MS_ABI impl__OnShowPane_CPaneContainerManager__UEAAHPEAVCDockablePane__H_Z(void*, void*, int);
void MS_ABI impl__GetMinSize_CPaneContainerManager__UEAAXAEAVCSize___Z(void*, CSize&);
void MS_ABI impl__EnableGrippers_CPaneContainerManager__UEAAXH_Z(void*, int);
void MS_ABI impl__HideAll_CPaneContainerManager__UEAAXXZ(void*);
void* MS_ABI impl__PaneFromPoint_CPaneContainerManager__UEAAPEAVCDockablePane__VCPoint__HHAEAH1_Z(void*, void*, int, int, int*, int*);
void* MS_ABI impl__GetFirstPane_CPaneContainerManager__UEBAPEAVCBasePane__XZ(void*);
void* MS_ABI impl__GetFirstVisiblePane_CPaneContainerManager__UEBAPEAVCWnd__XZ(void*);
void* MS_ABI impl__FindPaneContainer_CPaneContainerManager__UEAAPEAVCPaneContainer__PEAVCDockablePane__AEAH_Z(void*, void*, int*);
void MS_ABI impl__RemoveNonValidPanes_CPaneContainerManager__QEAAXXZ(void*);
int MS_ABI impl__GetTotalRefCount_CPaneContainerManager__QEBAHXZ(const void*);
void MS_ABI impl__Serialize_CPaneContainerManager__UEAAXAEAVCArchive___Z(void*, CArchive&);

int MS_ABI impl__AddPaneContainer_CPaneDivider__UEAAHAEAVCPaneContainerManager__H_Z(void*, void*, int);
CPaneDivider* MS_ABI impl__CreateDefaultPaneDivider_CDockablePane__SAPEAVCPaneDivider__KPEAVCWnd__PEAUCRuntimeClass___Z(
    DWORD, CWnd*, CRuntimeClass*);
void* MS_ABI impl__GetDefaultPaneDivider_CDockablePane__QEBAPEAVCPaneDivider__XZ(const CDockablePane*);
void MS_ABI impl__StoreDockInfo_CRecentDockSiteInfo__UEAAXPEAVCPaneContainer__PEAVCDockablePane___Z(void*, void*, void*);
void* MS_ABI impl__GetRecentPaneContainer_CRecentDockSiteInfo__QEAAPEAVCPaneContainer__H_Z(void*, int);
void* MS_ABI impl__GetRecentTabContainer_CRecentDockSiteInfo__QEAAPEAVCPaneContainer__H_Z(void*, int);
int MS_ABI impl__GetPaneAndAlignFromPoint_CGlobalUtils__QEAAHAEAVCPaneContainerManager__VCPoint__PEAPEAVCDockablePane__AEAKAEAH4_Z(
    void*, void*, long long, void**, unsigned long*, int*, int*);
void MS_ABI impl__CalcExpectedDockedRect_CGlobalUtils__QEAAXAEAVCPaneContainerManager__PEAVCWnd__VCPoint__AEAVCRect__AEAHPEAPEAVCDockablePane___Z(
    void*, void*, CWnd*, long long, RECT*, int*, void**);
void MS_ABI impl__ApplyRestoredTabInfo_CBaseTabbedPane__UEAAXH_Z(CBaseTabbedPane*, int);
extern int impl__m_nDockSensitivity_CDockingManager__2HA;
extern unsigned int impl__AFX_WM_CHECKEMPTYMINIFRAME__3IA;
}

namespace {
using openmfc::detail::ContainerPanes;
using openmfc::detail::Virtual;

constexpr UINT framePositionFlags = SWP_NOSIZE | SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_FRAMECHANGED;
constexpr DWORD autoRollUp = 0x10;   // AFX_CBRS_AUTO_ROLLUP

CMultiPaneFrameWnd* AsFrame(void* frame) { return static_cast<CMultiPaneFrameWnd*>(frame); }

template<class T> T* As(CObject* object) {
    return object && object->IsKindOf(RUNTIME_CLASS(T)) ? static_cast<T*>(object) : nullptr;
}

bool HasVisibleStyle(const CWnd& window) {
    return (::GetWindowLongPtrW(window.m_hWnd, GWL_STYLE) & WS_VISIBLE) != 0;
}

bool IsPermanent(HWND window, const CWnd* object) { return CWnd::FromHandlePermanent(window) == object; }

std::vector<CDockablePane*> PanesOf(CMultiPaneFrameWnd& frame) { return ContainerPanes(frame.GetContainerManager()); }

std::vector<CDockablePane*> VisiblePanesOf(CMultiPaneFrameWnd& frame) {
    auto panes = PanesOf(frame);
    panes.erase(std::remove_if(panes.begin(), panes.end(), [](auto* pane) { return !HasVisibleStyle(*pane); }), panes.end());
    return panes;
}

bool RollsUp(CMultiPaneFrameWnd& frame) {
    const auto panes = VisiblePanesOf(frame);
    return std::any_of(panes.begin(), panes.end(), [](auto* pane) { return (pane->GetControlBarStyle() & autoRollUp) != 0; });
}

long long Pack(CPoint point) {
    long long packed;
    static_assert(sizeof(packed) == sizeof(point));
    std::memcpy(&packed, &point, sizeof(packed));
    return packed;
}

CDockingManager* ManagerOf(CMultiPaneFrameWnd& frame) {
    CGlobalUtils utils;
    return utils.GetDockingManager(&frame);
}

void* ContainerOf(CMultiPaneFrameWnd& frame, CDockablePane* pane) {
    int left = FALSE;
    return pane ? Virtual<37>(impl__FindPaneContainer_CPaneContainerManager__UEAAPEAVCPaneContainer__PEAVCDockablePane__AEAH_Z)(
        frame.GetContainerManager(), pane, &left) : nullptr;
}

// Takes a pane that moved elsewhere out of the records of the frame.
void ForgetPane(CMultiPaneFrameWnd& frame, CBasePane& pane) {
    impl__AddRemovePaneFromGlobalList_CPaneFrameWnd__SAHPEAVCBasePane__H_Z(&pane, FALSE);
    const auto panes = PanesOf(frame);
    auto& embedded = openmfc::detail::MembersOf(frame).m_hEmbeddedBar;
    if (embedded == pane.m_hWnd) embedded = panes.empty() ? nullptr : panes.front()->m_hWnd;
}

void CloseIfEmpty(CMultiPaneFrameWnd& frame) {
    if (PanesOf(frame).empty()) ::PostMessageW(frame.m_hWnd, impl__AFX_WM_CHECKEMPTYMINIFRAME__3IA, 0, 0);
}

// Drops the panes that found another parent without telling the frame.
void DropMovedPanes(CMultiPaneFrameWnd& frame) {
    const HWND window = frame.m_hWnd;
    for (auto* pane : PanesOf(frame)) {
        if (!IsPermanent(window, &frame)) return;
        if (pane->m_hWnd && ::GetParent(pane->m_hWnd) != window) frame.RemovePane(pane, FALSE, TRUE);
    }
}

// Restoring a layout can leave a pane in its old frame without a record. It would be destroyed with the empty frame.
void RecordStrayPanes(CMultiPaneFrameWnd& frame) {
    const HWND window = frame.m_hWnd;
    for (HWND child = ::GetWindow(window, GW_CHILD); child; child = ::GetWindow(child, GW_HWNDNEXT)) {
        auto* pane = CWnd::FromHandlePermanent(child);
        if (!pane || !static_cast<CWnd*>(pane)->IsKindOf(RUNTIME_CLASS(CDockablePane))) continue;
        auto* stray = static_cast<CDockablePane*>(static_cast<CWnd*>(pane));
        const auto known = PanesOf(frame);
        if (std::find(known.begin(), known.end(), stray) == known.end()) frame.AddPane(stray);
        if (!IsPermanent(window, &frame)) return;
    }
}

// Docks the panes at their last places in the main frame.
void DockToRecentPlaces(CMultiPaneFrameWnd& frame, const std::vector<CDockablePane*>& panes) {
    const HWND window = frame.m_hWnd;
    auto* manager = ManagerOf(frame);
    for (auto* pane : panes) {
        pane->DockPane(pane, nullptr, static_cast<AFX_DOCK_METHOD>(2) /* DM_DBL_CLICK */);
        if (manager) manager->AdjustDockingLayout(nullptr);
        if (!IsPermanent(window, &frame)) return;
        DropMovedPanes(frame);
    }
}

// The pages of a group of tabs. A pane that was refused stays in the frame.
void AttachPanes(CMultiPaneFrameWnd& source, const std::vector<CDockablePane*>& panes, CDockablePane* target,
                 AFX_DOCK_METHOD method, bool followGroup) {
    const HWND window = source.m_hWnd;
    for (auto* pane : panes) {
        CDockablePane* group = nullptr;
        pane->AttachToTabWnd(target, method, TRUE, followGroup ? &group : nullptr);
        if (group) target = group;
        if (!IsPermanent(window, &source)) return;
        DropMovedPanes(source);
    }
    if (!source.GetFirstVisiblePane()) ::ShowWindow(window, SW_HIDE);
    source.OnPaneRecalcLayout();
}

// Panes that went to another window with their whole tree.
void AdoptPanes(CMultiPaneFrameWnd& source, const std::vector<CDockablePane*>& panes, CWnd& host, CPaneDivider* divider) {
    for (auto* pane : panes) {
        ForgetPane(source, *pane);
        openmfc::detail::AdoptTransferredPane(*pane, host, nullptr, divider);
    }
    const HWND window = source.m_hWnd;
    if (!source.GetFirstVisiblePane()) ::ShowWindow(window, SW_HIDE);
    if (IsPermanent(window, &source)) CloseIfEmpty(source);
}

// The first pane still belongs to the mouse when the user drags the frame.
void ContinueDrag(const std::vector<CDockablePane*>& panes, AFX_DOCK_METHOD method, BOOL changeHotPoint) {
    constexpr int byMouse = 1;   // DM_MOUSE
    if (method == byMouse && !panes.empty()) panes.front()->EnterDragMode(changeHotPoint);
}

LONG ThicknessOf(const RECT& bounds, DWORD side) {
    const LONG thickness = side & (CBRS_ALIGN_LEFT | CBRS_ALIGN_RIGHT) ? bounds.right - bounds.left : bounds.bottom - bounds.top;
    return (std::max)(thickness, 1L);
}

bool DockAtFrameEdge(CMultiPaneFrameWnd& frame, CDockingManager& manager, const DockingDrop& drop,
                     const std::vector<CDockablePane*>& panes, AFX_DOCK_METHOD method) {
    auto* owner = EnsureDockingState(&manager).parentFrame;
    if (!owner || !owner->m_hWnd) return false;
    CRect bounds;
    Virtual<13>(impl__GetWindowRect_CPaneContainerManager__UEBAXAEAVCRect___Z)(frame.GetContainerManager(), bounds);
    manager.AdjustRectToClientArea(bounds, drop.alignment);
    auto* divider = impl__CreateDefaultPaneDivider_CDockablePane__SAPEAVCPaneDivider__KPEAVCWnd__PEAUCRuntimeClass___Z(
        drop.alignment, owner, nullptr);
    if (!divider) return false;
    if (!Virtual<165>(impl__AddPaneContainer_CPaneDivider__UEAAHAEAVCPaneContainerManager__H_Z)(
            divider, frame.GetContainerManager(), drop.outerEdge)) {
        divider->DestroyWindow();
        return false;
    }
    AdoptPanes(frame, panes, *owner, divider);
    // Taking over the panes may have registered the divider with the size of the frame.
    const LONG thickness = ThicknessOf(*static_cast<const RECT*>(bounds), drop.alignment);
    auto& edges = EnsureDockingState(&manager).edgePanes;
    const auto edge = std::find_if(edges.begin(), edges.end(), [divider](const auto& slot) { return slot.divider == divider->m_hWnd; });
    if (edge == edges.end()) RegisterFrameEdgeDivider(manager, *divider, thickness, drop.outerEdge, nullptr);
    else edge->thickness = thickness;
    manager.AdjustDockingLayout(nullptr);
    ContinueDrag(panes, method, TRUE);   // at the new place
    return true;
}

bool DockBesidePane(CMultiPaneFrameWnd& frame, CDockablePane& target, DWORD side,
                    const std::vector<CDockablePane*>& panes, AFX_DOCK_METHOD method) {
    if (!target.DockPaneContainer(*reinterpret_cast<CPaneContainerManager*>(frame.GetContainerManager()), side, method)) return false;
    auto* divider = static_cast<CPaneDivider*>(
        impl__GetDefaultPaneDivider_CDockablePane__QEBAPEAVCPaneDivider__XZ(&target));
    auto* host = static_cast<CWnd*>(CWnd::FromHandlePermanent(::GetParent(target.m_hWnd)));
    if (host) AdoptPanes(frame, panes, *host, divider);
    target.RecalcLayout();
    if (auto* manager = divider ? DockingManagerForFrame(host) : nullptr) manager->RecalcLayout();
    ContinueDrag(panes, method, TRUE);
    return true;
}

void FinishDocking(CMultiPaneFrameWnd& frame, HWND window, const std::vector<CDockablePane*>& panes) {
    if (IsPermanent(window, &frame)) frame.OnSetRollUpTimer();
    for (auto* pane : panes) pane->OnAfterDockFromMiniFrame();
}

bool AcceptEachOther(const CDockablePane& target, const CDockablePane& pane) {
    return target.CanAcceptPane(&pane) && pane.CanAcceptPane(&target);
}

CPoint CursorPosition() {
    POINT point{};
    ::GetCursorPos(&point);
    return CPoint(point);
}

// A group of tabs in a stored layout gets its pages back. An empty one is of no use.
bool RestoreTabs(CDockablePane& pane) {
    auto* group = As<CBaseTabbedPane>(&pane);
    if (!group) return true;
    Virtual<247>(impl__ApplyRestoredTabInfo_CBaseTabbedPane__UEAAXH_Z)(group, TRUE);
    return group->GetTabs() && group->GetTabs()->GetTabsCount() > 0;
}
}  // namespace

CMultiPaneFrameWnd::CMultiPaneFrameWnd() {
    impl___0CPaneContainerManager__QEAA_XZ(GetContainerManager());
}

CMultiPaneFrameWnd::~CMultiPaneFrameWnd() {
    DestroyPaneFrameWindow();
    impl___1CPaneContainerManager__UEAA_XZ(GetContainerManager());
}

namespace {
extern AFX_CLASSINIT multiPaneFrameClass;
CObject* AFXAPI CreateMultiPaneFrame() { return new CMultiPaneFrameWnd; }
}

CRuntimeClass* AFXAPI CMultiPaneFrameWnd::GetThisClass() {
    static CRuntimeClass type{"CMultiPaneFrameWnd", sizeof(CMultiPaneFrameWnd), VERSIONABLE_SCHEMA | 2, &CreateMultiPaneFrame,
                              &CPaneFrameWnd::GetThisClass, nullptr, &multiPaneFrameClass};
    return &type;
}

namespace {
AFX_CLASSINIT multiPaneFrameClass(CMultiPaneFrameWnd::GetThisClass());
}

CRuntimeClass* CMultiPaneFrameWnd::GetRuntimeClass() const { return GetThisClass(); }

const AFX_MSGMAP* CMultiPaneFrameWnd::GetMessageMap() const {
    return &openmfc::detail::pane16msgmap::classCMultiPaneFrameWnd_msgmap;
}

// Only the first pane comes in this way. Others are inserted beside a pane.
void CMultiPaneFrameWnd::AddPane(CBasePane* pane) {
    auto* dockable = As<CDockablePane>(pane);
    if (dockable && PanesOf(*this).empty()) {
        impl__AddPane_CPaneFrameWnd__UEAAXPEAVCBasePane___Z(this, dockable);
        Virtual<9>(impl__AddPane_CPaneContainerManager__UEAAXPEAVCDockablePane___Z)(GetContainerManager(), dockable);
    }
    OnSetRollUpTimer();
}

void CMultiPaneFrameWnd::RemovePane(CBasePane* pane, BOOL destroy) { RemovePane(pane, destroy, TRUE); }

CWnd* CMultiPaneFrameWnd::GetPane() const {
    return static_cast<CWnd*>(Virtual<30>(impl__GetFirstPane_CPaneContainerManager__UEBAPEAVCBasePane__XZ)(
        const_cast<void*>(GetContainerManager())));
}

CWnd* CMultiPaneFrameWnd::GetFirstVisiblePane() const {
    return static_cast<CWnd*>(Virtual<32>(impl__GetFirstVisiblePane_CPaneContainerManager__UEBAPEAVCWnd__XZ)(
        const_cast<void*>(GetContainerManager())));
}

// The public header has an empty function here. This library calls it after a
// change of the panes, so the native class arranges them.
void CMultiPaneFrameWnd::AdjustLayout() { OnPaneRecalcLayout(); }

int CMultiPaneFrameWnd::OnCreate(CREATESTRUCTW* create) {
    if (impl__OnCreate_CPaneFrameWnd__IEAAHPEAUtagCREATESTRUCTW___Z(this, create) == -1) return -1;
    return Virtual<5>(impl__Create_CPaneContainerManager__UEAAHPEAVCWnd__PEAVCPaneDivider__PEAUCRuntimeClass___Z)(
        GetContainerManager(), this, nullptr, nullptr) ? 0 : -1;
}

void CMultiPaneFrameWnd::OnClose() { CloseMiniFrame(); }

void CMultiPaneFrameWnd::OnSize(UINT, int, int) {
    Default();
    impl__ArrangeCaptionButtons_CPaneFrameWnd__IEAAXXZ(this);
    OnPaneRecalcLayout();
    ::SendMessageW(m_hWnd, WM_NCPAINT, 0, 0);
}

LRESULT CMultiPaneFrameWnd::OnCaptionDoubleClick(WPARAM hit, LPARAM position) {
    return CPaneFrameWnd::OnCaptionDoubleClick(hit, position);
}

// Symbol: ?GetThisClass@CMultiPaneFrameWnd@@SAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMultiPaneFrameWnd__SAPEAUCRuntimeClass__XZ() {
    return CMultiPaneFrameWnd::GetThisClass();
}
// Symbol: ?GetRuntimeClass@CMultiPaneFrameWnd@@UEBAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetRuntimeClass_CMultiPaneFrameWnd__UEBAPEAUCRuntimeClass__XZ(const void*) {
    return CMultiPaneFrameWnd::GetThisClass();
}
// Symbol: ??0CMultiPaneFrameWnd@@QEAA@XZ
extern "C" void* MS_ABI impl___0CMultiPaneFrameWnd__QEAA_XZ(void* pThis) {
    return pThis ? ::new (pThis) CMultiPaneFrameWnd : nullptr;
}
// Symbol: ??1CMultiPaneFrameWnd@@UEAA@XZ
extern "C" void* MS_ABI impl___1CMultiPaneFrameWnd__UEAA_XZ(void* pThis) {
    if (pThis) static_cast<CMultiPaneFrameWnd*>(pThis)->CMultiPaneFrameWnd::~CMultiPaneFrameWnd();
    return pThis;
}
// Symbol: ?AddPane@CMultiPaneFrameWnd@@UEAAXPEAVCBasePane@@@Z
extern "C" void MS_ABI impl__AddPane_CMultiPaneFrameWnd__UEAAXPEAVCBasePane___Z(void* pThis, void* pane) {
    if (pThis) static_cast<CMultiPaneFrameWnd*>(pThis)->CMultiPaneFrameWnd::AddPane(static_cast<CBasePane*>(pane));
}
// Symbol: ?RemovePane@CMultiPaneFrameWnd@@UEAAXPEAVCBasePane@@HH@Z
extern "C" void MS_ABI impl__RemovePane_CMultiPaneFrameWnd__UEAAXPEAVCBasePane__HH_Z(
    void* pThis, void* removed, int destroy, int) {
    // The frame never destroys a pane, whatever the caller asks for.
    auto* frame = AsFrame(pThis);
    auto* pane = static_cast<CBasePane*>(removed);
    if (!frame || !pane) return;
    if (auto* dockable = As<CDockablePane>(pane)) {
        Virtual<15>(impl__RemovePaneFromPaneContainer_CPaneContainerManager__UEAAHPEAVCDockablePane___Z)(frame->GetContainerManager(), dockable);
        if (PanesOf(*frame).empty()) frame->OnKillRollUpTimer();
        else frame->OnSetRollUpTimer();
    }
    if (!destroy || !PanesOf(*frame).empty()) {
        frame->CheckGripperVisibility();
        frame->OnPaneRecalcLayout();
        ::SendMessageW(frame->m_hWnd, WM_NCPAINT, 0, 0);
    }
    ForgetPane(*frame, *pane);
    CloseIfEmpty(*frame);
    frame->OnKillRollUpTimer();
}

// Symbol: ?GetPane@CMultiPaneFrameWnd@@UEBAPEAVCWnd@@XZ
extern "C" void* MS_ABI impl__GetPane_CMultiPaneFrameWnd__UEBAPEAVCWnd__XZ(void* pThis) { return pThis ? AsFrame(pThis)->CMultiPaneFrameWnd::GetPane() : nullptr; }
// Symbol: ?GetCaptionText@CMultiPaneFrameWnd@@UEAA?AV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@XZ
extern "C" CString* MS_ABI impl__GetCaptionText_CMultiPaneFrameWnd__UEAA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ(
    void* pThis, CString* pRet) {
    // Several panes have captions of their own.
    const auto panes = VisiblePanesOf(*AsFrame(pThis));
    ::new (pRet) CString;
    if (panes.size() == 1) {
        const HWND window = panes.front()->m_hWnd;
        const int length = ::GetWindowTextLengthW(window);
        ::GetWindowTextW(window, pRet->GetBuffer(length + 1), length + 1);
        pRet->ReleaseBuffer();
    }
    return pRet;
}
// Symbol: ?CalcExpectedDockedRect@CMultiPaneFrameWnd@@UEAAXPEAVCWnd@@VCPoint@@AEAVCRect@@AEAHPEAPEAVCDockablePane@@@Z
extern "C" void MS_ABI impl__CalcExpectedDockedRect_CMultiPaneFrameWnd__UEAAXPEAVCWnd__VCPoint__AEAVCRect__AEAHPEAPEAVCDockablePane___Z(
    void* pThis, CWnd* dragged, CPoint point, CRect* rect, int* drawTab, void** target) {
    impl__CalcExpectedDockedRect_CGlobalUtils__QEAAXAEAVCPaneContainerManager__PEAVCWnd__VCPoint__AEAVCRect__AEAHPEAPEAVCDockablePane___Z(
        nullptr, AsFrame(pThis)->GetContainerManager(), dragged, Pack(point), *rect, drawTab, target);
}

// Symbol: ?AddRecentPane@CMultiPaneFrameWnd@@UEAAHPEAVCDockablePane@@@Z
extern "C" int MS_ABI impl__AddRecentPane_CMultiPaneFrameWnd__UEAAHPEAVCDockablePane___Z(void* pThis, void* pBar) {
    auto* frame = AsFrame(pThis);
    auto* pane = static_cast<CDockablePane*>(pBar);
    if (!frame || !pane || !pane->m_hWnd) return FALSE;
    void* recent = impl__GetRecentPaneContainer_CRecentDockSiteInfo__QEAAPEAVCPaneContainer__H_Z(&pane->m_recentDockInfo, FALSE);
    if (!recent) recent = impl__GetRecentTabContainer_CRecentDockSiteInfo__QEAAPEAVCPaneContainer__H_Z(&pane->m_recentDockInfo, FALSE);
    if (!recent) return FALSE;

    const bool wasHidden = !frame->GetVisiblePaneCount();
    const RECT floating = pane->m_recentDockInfo.m_layout.m_rectRecentFloatingRect;
    auto* previous = static_cast<CWnd*>(CWnd::FromHandlePermanent(::GetParent(pane->m_hWnd)));
    ::SetParent(pane->m_hWnd, frame->m_hWnd);
    auto* added = static_cast<CDockablePane*>(
        Virtual<10>(impl__AddPaneToRecentPaneContainer_CPaneContainerManager__UEAAPEAVCDockablePane__PEAV2_PEAVCPaneContainer___Z)(
            frame->GetContainerManager(), pane, recent));
    if (!added) {
        if (previous) ::SetParent(pane->m_hWnd, previous->m_hWnd);
        return FALSE;
    }
    if (added == pane) openmfc::detail::AdoptTransferredPane(*pane, *frame, previous, nullptr);
    if (wasHidden && !::IsRectEmpty(&floating))
        ::SetWindowPos(frame->m_hWnd, nullptr, floating.left, floating.top, floating.right - floating.left,
                       floating.bottom - floating.top, SWP_NOZORDER | SWP_NOACTIVATE);
    frame->OnShowPane(added, TRUE);
    frame->OnSetRollUpTimer();
    return TRUE;
}

// Symbol: ?AdjustPaneFrames@CMultiPaneFrameWnd@@UEAAXXZ
extern "C" void MS_ABI impl__AdjustPaneFrames_CMultiPaneFrameWnd__UEAAXXZ(void* pThis) {
    for (auto* pane : PanesOf(*AsFrame(pThis)))
        ::SetWindowPos(pane->m_hWnd, nullptr, -1, -1, -1, -1, framePositionFlags);
}

// Symbol: ?CanBeDockedToPane@CMultiPaneFrameWnd@@UEBAHPEBVCDockablePane@@@Z
extern "C" int MS_ABI impl__CanBeDockedToPane_CMultiPaneFrameWnd__UEBAHPEBVCDockablePane___Z(const void* pThis, const void* pBar) {
    const auto* pane = static_cast<const CDockablePane*>(pBar);
    const auto panes = PanesOf(*AsFrame(const_cast<void*>(pThis)));
    return pane && !panes.empty() && AcceptEachOther(*pane, *panes.front());
}

// Symbol: ?CheckGripperVisibility@CMultiPaneFrameWnd@@UEAAXXZ
extern "C" void MS_ABI impl__CheckGripperVisibility_CMultiPaneFrameWnd__UEAAXXZ(void* pThis) {
    // The caption of the frame serves a single visible pane.
    auto* frame = AsFrame(pThis);
    if (::IsWindowVisible(frame->m_hWnd))
        Virtual<24>(impl__EnableGrippers_CPaneContainerManager__UEAAXH_Z)(frame->GetContainerManager(), frame->GetVisiblePaneCount() != 1);
}

// Symbol: ?CloseMiniFrame@CMultiPaneFrameWnd@@UEAAXXZ
extern "C" void MS_ABI impl__CloseMiniFrame_CMultiPaneFrameWnd__UEAAXXZ(void* pThis) {
    auto* frame = AsFrame(pThis);
    if (!frame->OnCloseMiniFrame()) return;
    ::ShowWindow(frame->m_hWnd, SW_HIDE);
    const auto panes = PanesOf(*frame);
    if (auto* manager = ManagerOf(*frame)) EnsureDockingState(manager).hiddenPanes.insert(panes.begin(), panes.end());
    {
        std::lock_guard<std::mutex> lock(g_paneCoreStateMutex_Mfccore);
        for (auto* pane : panes) g_paneCoreState_Mfccore[pane].visible = FALSE;
    }
    Virtual<25>(impl__HideAll_CPaneContainerManager__UEAAXXZ)(frame->GetContainerManager());
}

// Symbol: ?ConvertToTabbedDocument@CMultiPaneFrameWnd@@UEAAXXZ
extern "C" void MS_ABI impl__ConvertToTabbedDocument_CMultiPaneFrameWnd__UEAAXXZ(void* pThis) {
    auto* frame = AsFrame(pThis);
    const HWND window = frame->m_hWnd;
    for (auto* pane : VisiblePanesOf(*frame)) pane->ConvertToTabbedDocument(FALSE);
    if (window && IsPermanent(window, frame)) CloseIfEmpty(*frame);
}

// Symbol: ?CreateObject@CMultiPaneFrameWnd@@SAPEAVCObject@@XZ
extern "C" void* MS_ABI impl__CreateObject_CMultiPaneFrameWnd__SAPEAVCObject__XZ() {
    return CMultiPaneFrameWnd::GetThisClass()->CreateObject();
}

CDockablePane* openmfc::detail::DockMultiPaneFrameAtPoint(CMultiPaneFrameWnd& frame, CPoint point, BOOL& docked,
    int method) {
    docked = FALSE;
    const auto panes = VisiblePanesOf(frame);
    auto* manager = ManagerOf(frame);
    if (panes.empty() || !manager) return nullptr;
    auto* first = panes.front();
    const HWND window = frame.m_hWnd;
    const auto dockMethod = static_cast<AFX_DOCK_METHOD>(method);
    if (auto* receiver = As<CMultiPaneFrameWnd>(manager->FrameFromPoint(point, &frame, TRUE))) {
        if (!receiver->CanBeDockedToPane(first)) return nullptr;
        receiver->DockFrame(&frame, dockMethod);
    } else {
        CBasePane* target = nullptr;
        const int status = manager->DeterminePaneAndStatus(point, impl__m_nDockSensitivity_CDockingManager__2HA,
            CBRS_ALIGN_ANY, &target, first, first);
        if (status == NoDockingChange) return nullptr;
        frame.SetPreDockState(static_cast<AFX_PREDOCK_STATE>(status == DelayDockToTab ? PreDockToTab : PreDockRegular), target, dockMethod);
    }
    docked = ::GetParent(first->m_hWnd) != window;
    return docked ? first : nullptr;
}

// Symbol: ?DockFrame@CMultiPaneFrameWnd@@UEAAHPEAVCPaneFrameWnd@@W4AFX_DOCK_METHOD@@@Z
extern "C" int MS_ABI impl__DockFrame_CMultiPaneFrameWnd__UEAAHPEAVCPaneFrameWnd__W4AFX_DOCK_METHOD___Z(
    void* pThis, void* pDockedFrame, int dockMethod) {
    auto* frame = AsFrame(pThis);
    auto* source = As<CMultiPaneFrameWnd>(static_cast<CObject*>(pDockedFrame));
    if (!source || source == frame || !source->m_hWnd) return TRUE;

    void* found = nullptr;
    DWORD side = 0;
    BOOL tabArea = FALSE, caption = FALSE;
    impl__GetPaneAndAlignFromPoint_CGlobalUtils__QEAAHAEAVCPaneContainerManager__VCPoint__PEAPEAVCDockablePane__AEAKAEAH4_Z(
        nullptr, frame->GetContainerManager(), Pack(CursorPosition()), &found, &side, &tabArea, &caption);
    auto* target = static_cast<CDockablePane*>(found);
    if (!target) return TRUE;

    const auto method = static_cast<AFX_DOCK_METHOD>(dockMethod);
    const auto panes = VisiblePanesOf(*source);
    if (tabArea || caption) {
        AttachPanes(*source, panes, target, method, true);
    } else {
        if (!side || !Virtual<6>(impl__AddPaneContainerManager_CPaneContainerManager__UEAAHPEAVCDockablePane__KAEAV1_H_Z)(
                frame->GetContainerManager(), target, side, source->GetContainerManager(), TRUE)) return TRUE;
        AdoptPanes(*source, panes, *frame, nullptr);
    }
    frame->OnPaneRecalcLayout();
    ContinueDrag(panes, method, TRUE);
    frame->OnSetRollUpTimer();
    return FALSE;   // nothing is left to be docked
}

namespace {
// The pane leaves its place and gets one beside the target in this frame.
bool InsertBeside(CMultiPaneFrameWnd& frame, CDockablePane& pane, CDockablePane& target, DWORD side) {
    auto* previous = As<CMultiPaneFrameWnd>(static_cast<CWnd*>(CWnd::FromHandlePermanent(::GetParent(pane.m_hWnd))));
    pane.UndockPane(FALSE);
    if (previous && openmfc::detail::ContainerHasPane(previous->GetContainerManager(), &pane)) previous->RemovePane(&pane, FALSE, TRUE);
    ::SetParent(pane.m_hWnd, frame.m_hWnd);
    const bool inserted = Virtual<11>(impl__InsertPane_CPaneContainerManager__UEAAHPEAVCDockablePane__0KPEBUtagRECT__W4AFX_DOCK_METHOD___Z)(
        frame.GetContainerManager(), &pane, &target, side, nullptr, 0 /* DM_UNKNOWN */);
    if (inserted) openmfc::detail::AdoptTransferredPane(pane, frame, nullptr, nullptr);
    frame.CheckGripperVisibility();
    frame.OnPaneRecalcLayout();
    frame.OnSetRollUpTimer();
    return inserted;
}
}

// Symbol: ?DockPane@CMultiPaneFrameWnd@@UEAAHPEAVCDockablePane@@@Z
extern "C" int MS_ABI impl__DockPane_CMultiPaneFrameWnd__UEAAHPEAVCDockablePane___Z(void* pThis, void* pBar) {
    auto* frame = AsFrame(pThis);
    auto* pane = static_cast<CDockablePane*>(pBar);
    if (!pane || !pane->m_hWnd) return TRUE;
    void* found = nullptr;
    DWORD side = 0;
    BOOL tabArea = FALSE, caption = FALSE;
    impl__GetPaneAndAlignFromPoint_CGlobalUtils__QEAAHAEAVCPaneContainerManager__VCPoint__PEAPEAVCDockablePane__AEAKAEAH4_Z(
        nullptr, frame->GetContainerManager(), Pack(CursorPosition()), &found, &side, &tabArea, &caption);
    if (!found || found == pane || tabArea || caption || !side) return TRUE;

    InsertBeside(*frame, *pane, *static_cast<CDockablePane*>(found), side);
    return FALSE;   // nothing is left to be docked
}

// Symbol: ?DockPaneStandard@CMultiPaneFrameWnd@@MEAAPEAVCDockablePane@@AEAH@Z
// The caller learns the result from the flag only.
extern "C" void* MS_ABI impl__DockPaneStandard_CMultiPaneFrameWnd__MEAAPEAVCDockablePane__AEAH_Z(
    void* pThis, int* wasDocked) {
    auto* frame = AsFrame(pThis);
    if (!frame->OnBeforeDock()) return nullptr;
    const auto panes = PanesOf(*frame);
    openmfc::detail::DockMultiPaneFrameAtPoint(*frame, CursorPosition(), *wasDocked, 5 /* DM_STANDARD */);
    if (*wasDocked) {
        for (auto* pane : panes) pane->OnAfterDockFromMiniFrame();
    }
    return nullptr;
}

// Symbol: ?DockRecentPaneToMainFrame@CMultiPaneFrameWnd@@UEAAXPEAVCDockablePane@@@Z
extern "C" void MS_ABI impl__DockRecentPaneToMainFrame_CMultiPaneFrameWnd__UEAAXPEAVCDockablePane___Z(void* pThis, void* pBar) {
    if (auto* pane = static_cast<CDockablePane*>(pBar)) DockToRecentPlaces(*AsFrame(pThis), {pane});
}

// Symbol: ?InsertPane@CMultiPaneFrameWnd@@UEAAHPEAVCBasePane@@0H@Z
extern "C" int MS_ABI impl__InsertPane_CMultiPaneFrameWnd__UEAAHPEAVCBasePane__0H_Z(void* pThis, void* pControlBar, void* pTarget, int bAfter) {
    impl__AddRemovePaneFromGlobalList_CPaneFrameWnd__SAHPEAVCBasePane__H_Z(pControlBar, TRUE);
    return TRUE;
}

// Symbol: ?LoadState@CMultiPaneFrameWnd@@UEAAHPEB_WI@Z
extern "C" int MS_ABI impl__LoadState_CMultiPaneFrameWnd__UEAAHPEB_WI_Z(void* pThis, const wchar_t* lpszProfileName, unsigned int uiID) {
    for (auto* pane : PanesOf(*AsFrame(pThis))) pane->LoadState(lpszProfileName, static_cast<int>(uiID), UINT(-1));
    return TRUE;
}

// Symbol: ?OnCheckEmptyState@CMultiPaneFrameWnd@@IEAA_J_K_J@Z
extern "C" __int64 MS_ABI impl__OnCheckEmptyState_CMultiPaneFrameWnd__IEAA_J_K_J_Z(void* pThis, unsigned __int64, __int64) {
    auto* frame = AsFrame(pThis);
    DropMovedPanes(*frame);
    if (PanesOf(*frame).empty()) RecordStrayPanes(*frame);
    if (!PanesOf(*frame).empty()) return 0;
    // Panes may still remember their place in an empty frame.
    if (impl__GetTotalRefCount_CPaneContainerManager__QEBAHXZ(frame->GetContainerManager())) ::ShowWindow(frame->m_hWnd, SW_HIDE);
    else frame->DestroyWindow();
    return 0;
}

// Symbol: ?OnCreate@CMultiPaneFrameWnd@@IEAAHPEAUtagCREATESTRUCTW@@@Z
extern "C" int MS_ABI impl__OnCreate_CMultiPaneFrameWnd__IEAAHPEAUtagCREATESTRUCTW___Z(void* pThis, CREATESTRUCTW* lpCreateStruct) { return AsFrame(pThis)->OnCreate(lpCreateStruct); }

// Symbol: ?OnDockToRecentPos@CMultiPaneFrameWnd@@UEAAXXZ
extern "C" void MS_ABI impl__OnDockToRecentPos_CMultiPaneFrameWnd__UEAAXXZ(void* pThis) {
    RecordStrayPanes(*AsFrame(pThis));
    const auto panes = PanesOf(*AsFrame(pThis));
    for (auto* pane : panes) pane->StoreRecentDockSiteInfo();
    const HWND window = AsFrame(pThis)->m_hWnd;
    DockToRecentPlaces(*AsFrame(pThis), panes);
    if (IsPermanent(window, AsFrame(pThis))) ::SendMessageW(window, impl__AFX_WM_CHECKEMPTYMINIFRAME__3IA, 0, 0);
}

// Symbol: ?OnGetMinMaxInfo@CMultiPaneFrameWnd@@IEAAXPEAUtagMINMAXINFO@@@Z
extern "C" void MS_ABI impl__OnGetMinMaxInfo_CMultiPaneFrameWnd__IEAAXPEAUtagMINMAXINFO___Z(
    void* pThis, MINMAXINFO* limits) {
    if (pThis) static_cast<CMultiPaneFrameWnd*>(pThis)->OnGetMinMaxInfo(limits);
}

void CMultiPaneFrameWnd::OnGetMinMaxInfo(MINMAXINFO* limits) {
    CSize smallest(0, 0);
    Virtual<22>(impl__GetMinSize_CPaneContainerManager__UEAAXAEAVCSize___Z)(GetContainerManager(), smallest);
    CalcMinSize(smallest, limits);
    Default();
}

// Symbol: ?OnIdleUpdateCmdUI@CMultiPaneFrameWnd@@IEAA_J_K_J@Z
extern "C" __int64 MS_ABI impl__OnIdleUpdateCmdUI_CMultiPaneFrameWnd__IEAA_J_K_J_Z(void* pThis, unsigned __int64 wParam, __int64) {
    return impl__OnIdleUpdateCmdUI_CPaneFrameWnd__IEAA_J_K_J_Z(pThis, wParam, 0);   // also asks the panes
}

// Symbol: ?OnKillRollUpTimer@CMultiPaneFrameWnd@@UEAAXXZ
extern "C" void MS_ABI impl__OnKillRollUpTimer_CMultiPaneFrameWnd__UEAAXXZ(void* pThis) {
    if (!RollsUp(*AsFrame(pThis))) impl__KillRollupTimer_CPaneFrameWnd__IEAAXXZ(pThis);
}

// Symbol: ?OnLButtonDblClk@CMultiPaneFrameWnd@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonDblClk_CMultiPaneFrameWnd__IEAAXIVCPoint___Z(void* pThis, unsigned int, long long) {
    auto* frame = AsFrame(pThis);
    const HWND window = frame->m_hWnd;
    frame->OnDockToRecentPos();
    if (IsPermanent(window, frame)) frame->Default();
}

// Symbol: ?OnPaneRecalcLayout@CMultiPaneFrameWnd@@UEAAXXZ
extern "C" void MS_ABI impl__OnPaneRecalcLayout_CMultiPaneFrameWnd__UEAAXXZ(void* pThis) {
    auto* frame = AsFrame(pThis);
    if (!frame->m_hWnd) return;
    RECT client{};
    ::GetClientRect(frame->m_hWnd, &client);
    void* deferred = nullptr;
    Virtual<16>(impl__ResizePaneContainers_CPaneContainerManager__UEAAXVCRect__AEAPEAX_Z)(frame->GetContainerManager(), &client, &deferred);
}

// Symbol: ?OnSetFocus@CMultiPaneFrameWnd@@IEAAXPEAVCWnd@@@Z
extern "C" void MS_ABI impl__OnSetFocus_CMultiPaneFrameWnd__IEAAXPEAVCWnd___Z(void* pThis, CWnd*) {
    auto* frame = AsFrame(pThis);
    const auto panes = PanesOf(*frame);
    const bool known = std::any_of(panes.begin(), panes.end(), [frame](auto* pane) { return pane->m_hWnd == frame->m_hWndLastFocused; });
    const CWnd* pane = known ? nullptr : frame->GetFirstVisiblePane();
    if (known) ::SetFocus(frame->m_hWndLastFocused);
    else if (pane) ::SetFocus(pane->m_hWnd);
}

// Symbol: ?OnSetRollUpTimer@CMultiPaneFrameWnd@@UEAAXXZ
extern "C" void MS_ABI impl__OnSetRollUpTimer_CMultiPaneFrameWnd__UEAAXXZ(void* pThis) {
    if (RollsUp(*AsFrame(pThis))) impl__SetRollUpTimer_CPaneFrameWnd__IEAAXXZ(pThis);
}

// Symbol: ?OnShowPane@CMultiPaneFrameWnd@@UEAAXPEAVCDockablePane@@H@Z
extern "C" void MS_ABI impl__OnShowPane_CMultiPaneFrameWnd__UEAAXPEAVCDockablePane__H_Z(void* pThis, void* pBar, int bShow) {
    auto* frame = AsFrame(pThis);
    Virtual<20>(impl__OnShowPane_CPaneContainerManager__UEAAHPEAVCDockablePane__H_Z)(frame->GetContainerManager(), pBar, bShow);
    if (bShow) {
        if (!openmfc::detail::MembersOf(*frame).m_bDelayShow) ::ShowWindow(frame->m_hWnd, SW_SHOWNOACTIVATE);
        frame->OnSetRollUpTimer();
    } else if (!frame->GetVisiblePaneCount()) {
        ::ShowWindow(frame->m_hWnd, SW_HIDE);
        frame->OnKillRollUpTimer();
    }
    frame->CheckGripperVisibility();
    frame->OnPaneRecalcLayout();
    ::SetWindowPos(frame->m_hWnd, nullptr, 0, 0, 0, 0, framePositionFlags);
}

// Symbol: ?OnSize@CMultiPaneFrameWnd@@IEAAXIHH@Z
extern "C" void MS_ABI impl__OnSize_CMultiPaneFrameWnd__IEAAXIHH_Z(void* pThis, unsigned int type, int cx, int cy) { AsFrame(pThis)->OnSize(type, cx, cy); }

// Symbol: ?OnSizing@CMultiPaneFrameWnd@@IEAAXIPEAUtagRECT@@@Z
extern "C" void MS_ABI impl__OnSizing_CMultiPaneFrameWnd__IEAAXIPEAUtagRECT___Z(void* pThis, unsigned int, RECT*) { AsFrame(pThis)->Default(); }

// Symbol: ?PaneFromPoint@CMultiPaneFrameWnd@@UEAAPEAVCBasePane@@VCPoint@@HH@Z
extern "C" void* MS_ABI impl__PaneFromPoint_CMultiPaneFrameWnd__UEAAPEAVCBasePane__VCPoint__HH_Z(
    void* pThis, long long point, int nSensitivity, int bCheckVisibility) {
    BOOL tabArea = FALSE, caption = FALSE;
    return Virtual<28>(impl__PaneFromPoint_CPaneContainerManager__UEAAPEAVCDockablePane__VCPoint__HHAEAH1_Z)(
        AsFrame(pThis)->GetContainerManager(), reinterpret_cast<void*>(point), nSensitivity, TRUE, &tabArea, &caption);
}

// Symbol: ?RemoveNonValidPanes@CMultiPaneFrameWnd@@UEAAXXZ
extern "C" void MS_ABI impl__RemoveNonValidPanes_CMultiPaneFrameWnd__UEAAXXZ(void* pThis) { impl__RemoveNonValidPanes_CPaneContainerManager__QEAAXXZ(AsFrame(pThis)->GetContainerManager()); }

// Symbol: ?ReplacePane@CMultiPaneFrameWnd@@UEAAXPEAVCBasePane@@0@Z
extern "C" void MS_ABI impl__ReplacePane_CMultiPaneFrameWnd__UEAAXPEAVCBasePane__0_Z(void* pThis, void* pBarOrg, void* pBarReplaceWith) {
    auto* frame = AsFrame(pThis);
    auto* previous = As<CDockablePane>(static_cast<CObject*>(pBarOrg));
    auto* replacement = As<CDockablePane>(static_cast<CObject*>(pBarReplaceWith));
    if (previous && replacement && openmfc::detail::ContainerHasPane(frame->GetContainerManager(), previous) &&
        Virtual<18>(impl__ReplacePane_CPaneContainerManager__UEAAHPEAVCDockablePane__0_Z)(frame->GetContainerManager(), previous, replacement))
        openmfc::detail::ReplaceFloatingPaneRegistration(*frame, *previous, *replacement);
    frame->OnSetRollUpTimer();
}

// Symbol: ?SaveRecentFloatingState@CMultiPaneFrameWnd@@MEAAXXZ
extern "C" void MS_ABI impl__SaveRecentFloatingState_CMultiPaneFrameWnd__MEAAXXZ(void* pThis) {
    auto* frame = AsFrame(pThis);
    RECT bounds{};
    if (!::GetWindowRect(frame->m_hWnd, &bounds)) return;
    for (auto* pane : PanesOf(*frame)) pane->m_recentDockInfo.m_layout.m_rectRecentFloatingRect = bounds;
}

// Symbol: ?SaveState@CMultiPaneFrameWnd@@UEAAHPEB_WI@Z
extern "C" int MS_ABI impl__SaveState_CMultiPaneFrameWnd__UEAAHPEB_WI_Z(void* pThis, const wchar_t* lpszProfileName, unsigned int uiID) {
    for (auto* pane : PanesOf(*AsFrame(pThis))) pane->SaveState(lpszProfileName, static_cast<int>(uiID), UINT(-1));
    return TRUE;
}

// Symbol: ?Serialize@CMultiPaneFrameWnd@@UEAAXAEAVCArchive@@@Z
extern "C" void MS_ABI impl__Serialize_CMultiPaneFrameWnd__UEAAXAEAVCArchive___Z(
    void* self, CArchive& archive) {
    if (self) static_cast<CMultiPaneFrameWnd*>(self)->CMultiPaneFrameWnd::Serialize(archive);
}

void CMultiPaneFrameWnd::Serialize(CArchive& archive) {
    CPaneFrameWnd::Serialize(archive);
    impl__Serialize_CPaneContainerManager__UEAAXAEAVCArchive___Z(GetContainerManager(), archive);
}

// Symbol: ?SetDockState@CMultiPaneFrameWnd@@UEAAXPEAVCDockingManager@@@Z
extern "C" void MS_ABI impl__SetDockState_CMultiPaneFrameWnd__UEAAXPEAVCDockingManager___Z(
    void* self, void* dockManager) {
    auto* frame = AsFrame(self);
    auto* manager = static_cast<CDockingManager*>(dockManager);
    if (!frame || !manager) return;
    bool visible = false;
    std::vector<HWND> previous;
    for (auto* pane : PanesOf(*frame)) {
        previous.push_back(::GetParent(pane->m_hWnd));
        const BOOL show = pane->GetRecentVisibleState();
        const bool tabbed = pane->IsKindOf(RUNTIME_CLASS(CBaseTabbedPane));
        if (RestoreTabs(*pane) && openmfc::detail::RestorePaneInFloatingFrame(*pane, *frame, *manager, show || tabbed)) {
            visible = visible || show || tabbed;
        } else {
            openmfc::detail::DetachContainerPane(frame->GetContainerManager(), *pane);
            if (tabbed) pane->DestroyWindow();
        }
    }
    openmfc::detail::FinishFloatingFrameRestore(*frame, visible);
    frame->OnPaneRecalcLayout();
    for (HWND window : previous) {
        auto* other = As<CMultiPaneFrameWnd>(static_cast<CWnd*>(CWnd::FromHandlePermanent(window)));
        if (other && other != frame) ::PostMessageW(window, impl__AFX_WM_CHECKEMPTYMINIFRAME__3IA, 0, 0);
    }
}


// Symbol: ?SetPreDockState@CMultiPaneFrameWnd@@UEAAHW4AFX_PREDOCK_STATE@@PEAVCBasePane@@W4AFX_DOCK_METHOD@@@Z
// FALSE means that the panes were docked and the frame is empty.
extern "C" int MS_ABI impl__SetPreDockState_CMultiPaneFrameWnd__UEAAHW4AFX_PREDOCK_STATE__PEAVCBasePane__W4AFX_DOCK_METHOD___Z(
    void* pThis, int request, void* bar, int method) {
    auto* frame = AsFrame(pThis);
    auto* target = As<CDockablePane>(static_cast<CObject*>(bar));
    const auto dockMethod = static_cast<AFX_DOCK_METHOD>(method);
    if (request == NoPreDock || (bar && !target)) return TRUE;
    if (request == PreDockToTab && (!target || !target->CanBeAttached())) return TRUE;

    const auto panes = VisiblePanesOf(*frame);
    for (auto* pane : panes) pane->StoreRecentDockSiteInfo();
    if (panes.empty() || (target && !AcceptEachOther(*target, *panes.front()))) return TRUE;
    const HWND window = frame->m_hWnd;
    if (request == PreDockToTab) {
        openmfc::detail::EndPaneFrameDockDrag(*frame);
        AttachPanes(*frame, panes, target, dockMethod, false);
        return TRUE;   // the frame goes away on its own
    }

    auto* manager = ManagerOf(*frame);
    const auto drop = PreDockTarget(manager, CursorPosition(), CBRS_ALIGN_ANY, target, request);
    if (drop.change == NoDockingChange) return TRUE;
    if (!(target ? DockBesidePane(*frame, *target, drop.alignment, panes, dockMethod)
                 : DockAtFrameEdge(*frame, *manager, drop, panes, dockMethod))) return TRUE;
    FinishDocking(*frame, window, panes);
    return FALSE;
}

bool openmfc::detail::DockFrameAt(CMultiPaneFrameWnd& frame, const DockingDrop& drop) {
    constexpr auto byGuide = static_cast<AFX_DOCK_METHOD>(5);   // DM_STANDARD: the drag is over
    auto* manager = ManagerOf(frame);
    const auto panes = VisiblePanesOf(frame);
    if (!manager || panes.empty() || drop.change == NoDockingChange) return false;
    if (drop.pane && !AcceptEachOther(*drop.pane, *panes.front())) return false;
    for (auto* pane : panes) pane->StoreRecentDockSiteInfo();
    const HWND window = frame.m_hWnd;
    if (drop.change == DelayDockToTab) {
        if (!drop.pane) return false;
        AttachPanes(frame, panes, drop.pane, byGuide, false);
        return true;
    }
    bool docked = false;
    if (drop.pane && drop.pane->GetParentMiniFrame(FALSE)) {
        // Another floating frame takes the panes one after the other.
        auto* target = drop.pane;
        DWORD side = drop.alignment;
        for (auto* pane : panes) {
            auto* receiver = As<CMultiPaneFrameWnd>(target->GetParentMiniFrame(FALSE));
            if (!receiver || !InsertBeside(*receiver, *pane, *target, side)) break;
            docked = true;
            target = pane;
        }
    } else {
        docked = drop.pane ? DockBesidePane(frame, *drop.pane, drop.alignment, panes, byGuide)
                           : DockAtFrameEdge(frame, *manager, drop, panes, byGuide);
    }
    if (docked) FinishDocking(frame, window, panes);
    return docked;
}

// Symbol: ?StoreRecentDockSiteInfo@CMultiPaneFrameWnd@@UEAAXPEAVCPane@@@Z
extern "C" void MS_ABI impl__StoreRecentDockSiteInfo_CMultiPaneFrameWnd__UEAAXPEAVCPane___Z(void* pThis, void* pBar) {
    if (auto* pane = As<CDockablePane>(static_cast<CObject*>(static_cast<CPane*>(pBar))))
        impl__StoreDockInfo_CRecentDockSiteInfo__UEAAXPEAVCPaneContainer__PEAVCDockablePane___Z(
            &pane->m_recentDockInfo, ContainerOf(*AsFrame(pThis), pane), nullptr);
}

// Symbol: ?StoreRecentTabRelatedInfo@CMultiPaneFrameWnd@@UEAAXPEAVCDockablePane@@0@Z
extern "C" void MS_ABI impl__StoreRecentTabRelatedInfo_CMultiPaneFrameWnd__UEAAXPEAVCDockablePane__0_Z(void* pThis, void* pDockingBar, void* pTabbedBar) {
    auto* pane = static_cast<CDockablePane*>(pDockingBar);
    auto* group = static_cast<CDockablePane*>(pTabbedBar);
    if (pane && group)
        impl__StoreDockInfo_CRecentDockSiteInfo__UEAAXPEAVCPaneContainer__PEAVCDockablePane___Z(
            &pane->m_recentDockInfo, ContainerOf(*AsFrame(pThis), group), group);
}
