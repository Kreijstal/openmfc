// CPaneContainer: a node in the tree of docked or floating panes.

#define OPENMFC_APPCORE_IMPL

#include "detail/PaneContainers.h"
#include "detail/PaneContainerLayout.h"
#include "detail/ClassTables.h"
#include "detail/VirtualCall.h"

#include <cstdlib>
#include <memory>
#include <type_traits>

extern "C" {
CRuntimeClass* MS_ABI impl__GetRuntimeClass_CPaneContainer__UEBAPEAUCRuntimeClass__XZ(const CPaneContainer* container);
CRuntimeClass* MS_ABI impl__GetThisClass_CBaseTabbedPane__SAPEAUCRuntimeClass__XZ();
void MS_ABI impl__AfxThrowInvalidArgException__YAXXZ();
void MS_ABI impl__FreeReleasedPaneContainer_CPaneContainer__IEAAXXZ(void* container);
int MS_ABI impl__CheckAndRemoveNonValidPane_CPaneContainerManager__QEAAHPEAVCWnd___Z(void* manager, void* window);
void MS_ABI impl__StoreDockInfo_CRecentDockSiteInfo__UEAAXPEAVCPaneContainer__PEAVCDockablePane___Z(
    void* info, void* container, void* tabbedPane);
void MS_ABI impl__LoadSiblingPaneIDs_CBaseTabbedPane__SAXAEAVCArchive__AEAV__CList_II___Z(
    CArchive& archive, CList<UINT, UINT>& ids);
extern std::int32_t impl__m_bMaintainPercentage_CPaneContainer__2HA;
extern std::int32_t impl__m_bRetainInternalSliderPosition_CPaneContainer__2HA;
}

namespace {
using openmfc::detail::S_CPaneContainer;
using openmfc::detail::Virtual;

constexpr UINT placeFlags = SWP_NOZORDER | SWP_NOACTIVATE;
constexpr int deferredWindows = 10;
constexpr auto attachMethod = static_cast<AFX_DOCK_METHOD>(2);   // DM_DBL_CLICK
constexpr DWORD defaultPaneStyle = 0xf;   // AFX_DEFAULT_DOCKING_PANE_STYLE
constexpr int firstPaneSize = 30;   // of the first pane in a tree without visible panes

// The functions that build and destroy trees use this view of a node.
S_CPaneContainer* Raw(void* node) { return static_cast<S_CPaneContainer*>(node); }
CPaneContainer* Node(void* node) { return static_cast<CPaneContainer*>(node); }
const CPaneContainer* Node(const void* node) { return static_cast<const CPaneContainer*>(node); }
CDockablePane* Pane(void* pane) { return static_cast<CDockablePane*>(pane); }

// Classes of eight bytes are passed as an integer in the exported signatures.
template<class T> T Unpack(long long value) {
    static_assert(sizeof(T) == sizeof(value));
    T result;
    std::memcpy(static_cast<void*>(&result), &value, sizeof(value));
    return result;
}

struct LastPercent : CDockablePane {
    using CDockablePane::m_nLastPercent;
};

// The style counts and not CBasePane::IsVisible: the parent can be hidden.
bool IsShown(const CWnd* window) { return window && (window->GetStyle() & WS_VISIBLE) != 0; }

CRect ScreenRect(const CWnd* window) {
    CRect rect(0, 0, 0, 0);
    if (window && window->m_hWnd) window->GetWindowRect(rect);
    return rect;
}

CRect ToClient(const CWnd* site, CRect rect) {
    if (site && site->m_hWnd) site->ScreenToClient(rect);
    return rect;
}

CWnd* DockSite(const CPaneContainer& node) { return node.m_pContainerManager ? node.m_pContainerManager->m_pDockSite : nullptr; }
CWnd* DockSiteFrame(const CPaneContainer& node) {
    return node.m_pContainerManager ? node.m_pContainerManager->GetDockSiteFrameWnd() : nullptr;
}

bool IsHorz(const CPaneDivider* divider) { return divider && divider->CPaneDivider::IsHorizontal(); }
int Thickness(const CPaneDivider* divider) { return divider ? divider->m_dividerData.nWidth : 0; }

// Distances across the divider: from top to bottom for a horizontal one.
int Length(const CRect& rect, bool horz) { return horz ? rect.Height() : rect.Width(); }
int Length(const CSize& size, bool horz) { return horz ? size.cy : size.cx; }
int& Near(CRect& rect, bool horz) { return horz ? rect.top : rect.left; }
int& Far(CRect& rect, bool horz) { return horz ? rect.bottom : rect.right; }

// The strip of the given thickness that begins at a position inside the bounds.
CRect Strip(CRect bounds, int position, int thickness, bool horz) {
    Near(bounds, horz) = position;
    Far(bounds, horz) = position + thickness;
    return bounds;
}

// One side of a node. A pane hides a container on the same side.
struct Part {
    CDockablePane* pane;
    CPaneContainer* container;
    bool hiddenCounts;   // in a dock site that hides its panes automatically

    bool IsEmpty() const { return !pane && (!container || container->IsEmpty()); }
    bool IsVisible() const { return IsShown(pane) || (container && container->IsVisible()); }
    bool TakesSpace() const { return IsVisible() || (hiddenCounts && !IsEmpty()); }
    CRect WindowRect(BOOL ignoreVisibility) const;   // on the screen
    CSize MinSize() const;
    int ResizeStep() const;
    int RecentPercent() const;
    void SetRecentPercent(int percent) const;
    // The rectangle is in the client area of the dock site.
    void Place(const CRect& rect, BOOL redrawPane, BOOL redrawContainer, HDWP& positions) const;
};

bool IsAutoHideMode(const CPaneContainer& node) {
    const CPaneDivider* divider = node.m_pContainerManager ? node.m_pContainerManager->m_pDefaultSlider : nullptr;
    return divider && divider->CPaneDivider::IsAutoHideMode();
}

Part Left(const CPaneContainer& node) { return {node.m_pBarLeftTop, node.m_pLeftContainer, IsAutoHideMode(node)}; }
Part Right(const CPaneContainer& node) { return {node.m_pBarRightBottom, node.m_pRightContainer, IsAutoHideMode(node)}; }

CRect Part::WindowRect(BOOL ignoreVisibility) const {
    CRect rect(0, 0, 0, 0);
    if (!ignoreVisibility && !TakesSpace()) return rect;
    if (pane) rect = ScreenRect(pane);
    else if (container) container->GetWindowRect(rect, FALSE);
    return rect;
}

CSize Part::MinSize() const {
    CSize size(0, 0);
    if (!TakesSpace()) return size;
    if (pane) pane->GetMinSize(size);
    else if (container) container->GetMinSize(size);
    return size;
}

int Part::RecentPercent() const {
    return pane ? static_cast<LastPercent*>(pane)->m_nLastPercent : container ? container->m_nRecentPercent : 0;
}

int Part::ResizeStep() const { return pane ? pane->GetResizeStep() : container ? container->GetResizeStep() : -1; }

void Part::SetRecentPercent(int percent) const {
    if (pane) static_cast<LastPercent*>(pane)->m_nLastPercent = percent;
    else if (container) container->m_nRecentPercent = percent;
}

void Part::Place(const CRect& rect, BOOL redrawPane, BOOL redrawContainer, HDWP& positions) const {
    if (pane) positions = pane->MoveWindow(rect, redrawPane, positions);
    else if (container) container->Resize(rect, positions, redrawContainer);
}

// How much of a change of its size a node allows. A change that makes it too
// small is cut off, or refused when it cannot be cut.
int AvailableChange(int length, int minimum, int change, bool grows, bool canCut) {
    if (length + (grows ? std::abs(change) : -std::abs(change)) >= minimum) return change;
    const int rest = canCut ? (std::max)(length - minimum, 0) : 0;
    return change < 0 ? -rest : rest;
}

// Stores the share that each side has and returns that of the left side in percent.
double MeasureLeftShare(const CPaneContainer& node, int& available) {
    CRect bounds;
    node.GetWindowRect(bounds, FALSE);
    const Part left = Left(node), right = Right(node);
    const bool horz = IsHorz(node.m_pSlider), leftVisible = left.TakesSpace(), rightVisible = right.TakesSpace();
    if (leftVisible && rightVisible && !node.m_pSlider) impl__AfxThrowInvalidArgException__YAXXZ();
    available = Length(bounds, horz);
    if (available <= 0) return 0;
    const double share = leftVisible ? double(Length(left.WindowRect(FALSE), horz)) / available * 100 : 0;
    if (leftVisible) left.SetRecentPercent(int(share));
    if (rightVisible) right.SetRecentPercent(100 - int(share));
    return share;
}

// While a side was hidden the other one had the whole node.
bool Overlaps(const CPaneContainer& node) {
    CRect left = Left(node).WindowRect(FALSE), right = Right(node).WindowRect(FALSE);
    const bool horz = IsHorz(node.m_pSlider);
    return Near(right, horz) < Far(left, horz) && Near(left, horz) < Far(right, horz);
}

// Places both sides and the divider between them. The length is that of the left side.
void Divide(CPaneContainer& node, const CRect& bounds, int length, BOOL redraw, HDWP& positions) {
    const bool horz = IsHorz(node.m_pSlider);
    CRect leftRect = bounds, rightRect = bounds;
    const int split = Near(leftRect, horz) + length;
    Far(leftRect, horz) = split;
    Near(rightRect, horz) = split + Thickness(node.m_pSlider);
    Left(node).Place(leftRect, redraw, redraw, positions);
    Right(node).Place(rightRect, redraw, redraw, positions);
    if (IsShown(node.m_pSlider))
        positions = node.m_pSlider->MoveWindow(Strip(bounds, split, Thickness(node.m_pSlider), horz), redraw, positions);
}

// The side that has come back takes its share from the one that fills the node.
void MakeRoom(CPaneContainer& node, const CRect& bounds, BOOL redraw, HDWP& positions) {
    const Part left = Left(node), right = Right(node);
    const bool horz = IsHorz(node.m_pSlider);
    const int length = Length(bounds, horz);
    const bool leftFills = Length(left.WindowRect(FALSE), horz) >= Length(right.WindowRect(FALSE), horz);
    const int percent = (leftFills ? right : left).RecentPercent(), returned = length * percent / 100;
    (leftFills ? left : right).SetRecentPercent(100 - percent);
    Divide(node, bounds, leftFills ? length - returned : returned, redraw, positions);
}

// The screen rectangle of one side after its border at the divider has moved.
CRect StretchedPart(const Part& part, int offset, bool left, bool horz) {
    CRect rect(0, 0, 0, 0);
    CSize minimum(0, 0);
    if (part.pane) {
        rect = ScreenRect(part.pane);
        part.pane->GetMinSize(minimum);
    } else if (part.container) {
        part.container->GetWindowRect(rect, FALSE);
        part.container->GetMinSize(minimum);
    }
    const int length = (std::max)(Length(rect, horz) + (left ? offset : -offset), Length(minimum, horz));
    if (left) Far(rect, horz) = Near(rect, horz) + length;
    else Near(rect, horz) = Far(rect, horz) - length;
    return rect;
}

// Makes room for the first pane of the left side and moves the pane there.
void PlaceNewPane(CPaneContainer& node, CDockablePane* pane, CWnd& site, const CRect& alone) {
    CRect own;
    node.GetWindowRect(own, FALSE);
    const Part right = Right(node);
    CPaneDivider* divider = node.m_pSlider;
    const bool ownVisible = !own.IsRectNull(), occupied = right.pane || right.container, split = divider && occupied;
    const bool horz = IsHorz(divider);
    own = ToClient(&site, own);

    // Without a visible pane here, take the place of the nearest visible part of the tree.
    const CPaneContainer* branch = &node;
    CPaneContainer* visible = node.m_pParentContainer;
    while (visible && !visible->IsVisible()) {
        branch = visible;
        visible = visible->m_pParentContainer;
    }
    CRect outer = alone;
    if (visible) {
        visible->GetWindowRect(outer, FALSE);
        outer = ToClient(&site, outer);
    }

    CSize minimum;
    pane->GetMinSize(minimum);
    CRect rect = ownVisible ? own : outer;
    rect.right = (std::max)(rect.right, rect.left + minimum.cx);
    rect.bottom = (std::max)(rect.bottom, rect.top + minimum.cy);
    if (split) rect = Strip(rect, Near(own, horz), Length(own, horz) / 2, horz);

    HDWP positions = ::BeginDeferWindowPos(deferredWindows);
    positions = pane->MoveWindow(rect, FALSE, positions);
    if (!occupied && divider) divider->CWnd::ShowWindow(SW_HIDE);
    if (occupied) {
        CRect rest(0, 0, 0, 0);
        if (right.pane) rest = ScreenRect(right.pane);
        else right.container->GetWindowRect(rest, FALSE);
        rest = ToClient(&site, rest);
        if (split) Near(rest, horz) = Far(rect, horz) + Thickness(divider);
        right.Place(rest, FALSE, FALSE, positions);
        if (split) positions = divider->MoveWindow(Strip(rect, Far(rect, horz), Thickness(divider), horz), FALSE, positions);
    } else if (!ownVisible && visible && visible->m_pSlider) {
        const bool left = visible->m_pLeftContainer == branch, across = IsHorz(visible->m_pSlider);
        const int thickness = Thickness(visible->m_pSlider);
        if (divider) {
            const int position = left ? Far(rect, across) : Near(rect, across) - thickness;
            const CRect present = ToClient(&site, ScreenRect(visible->m_pSlider));
            positions = divider->MoveWindow(Strip(present, position, thickness, across), FALSE, positions);
        }
        const int space = Length(rect, across) + thickness;
        visible->ResizePartOfPaneContainer(left ? space : -space, !left, positions);
    }
    if (positions) ::EndDeferWindowPos(positions);
}

// Divides the space of the node between its visible side and a pane that returns.
void ShareSpace(CPaneContainer& node, CDockablePane* pane, bool left, int percent) {
    const CWnd* site = DockSite(node);
    const bool horz = IsHorz(node.m_pSlider);
    const Part rest = left ? Right(node) : Left(node);
    CRect bounds;
    node.GetWindowRect(bounds, FALSE);
    bounds = ToClient(site, bounds);
    const int split = Near(bounds, horz) + Length(bounds, horz) * (left ? percent : 100 - percent) / 100;
    CRect leftRect = bounds, rightRect = bounds;
    Far(leftRect, horz) = split;
    Near(rightRect, horz) = split + Thickness(node.m_pSlider);
    const CRect divider = Strip(bounds, split, Thickness(node.m_pSlider), horz);

    HDWP positions = ::BeginDeferWindowPos(deferredWindows);
    positions = pane->MoveWindow(left ? leftRect : rightRect, FALSE, positions);
    rest.Place(left ? rightRect : leftRect, FALSE, FALSE, positions);
    positions = node.m_pSlider->MoveWindow(divider, FALSE, positions);
    if (positions) ::EndDeferWindowPos(positions);
}

CDockablePane* AddToTabs(CDockablePane* pane, CDockablePane* present) {
    CDockablePane* group = nullptr;
    pane->AttachToTabWnd(present, attachMethod, TRUE, &group);
    return group;
}

// Gives the space of a removed pane to the rest of the node or to its neighbour.
void FillReleasedSpace(CPaneContainer& node, CDockablePane* removed, const CRect& bounds) {
    HDWP positions = ::BeginDeferWindowPos(deferredWindows);
    if (CDockablePane* rest = node.m_pBarLeftTop ? node.m_pBarLeftTop : node.m_pBarRightBottom) {
        rest->MovePane(bounds, FALSE, positions);
    } else if (!node.IsEmpty()) {
        if (const CWnd* site = DockSiteFrame(node)) node.Resize(ToClient(site, bounds), positions, FALSE);
    } else {
        // The neighbour is on the other side of the first parent that is not empty now.
        const CPaneContainer* branch = &node;
        CPaneContainer* parent = node.m_pParentContainer;
        while (parent && parent->IsEmpty()) {
            branch = parent;
            parent = parent->m_pParentContainer;
        }
        if (parent && parent->m_pSlider) {
            const bool left = parent->m_pLeftContainer == branch, horz = IsHorz(parent->m_pSlider);
            // The parent's divider goes half the way, so ask for twice the space.
            const int space = 2 * (Length(ScreenRect(removed), horz) + 1) + Thickness(parent->m_pSlider);
            parent->StretchPaneContainer(left ? -space : space, !horz, !left, TRUE, positions);
        }
    }
    if (positions) ::EndDeferWindowPos(positions);
}
}

CPaneContainer::CPaneContainer(CPaneContainerManager* manager, CDockablePane* left, CDockablePane* right, CPaneDivider* divider)
    : m_pBarLeftTop(left), m_pBarRightBottom(right), m_pSlider(divider),
      m_pLeftContainer(nullptr), m_pRightContainer(nullptr), m_pParentContainer(nullptr), m_pContainerManager(manager),
      m_nRecentPercent(50), m_nSavedLeftBarID(UINT(-1)), m_nSavedRightBarID(UINT(-1)), m_nSavedSliderID(UINT(-1)),
      m_dwRefCount(0), m_bIsRecentSliderHorz(FALSE), m_bSavedSliderVisibility(FALSE), m_bDisposed(FALSE),
      m_dwRecentSliderStyle(0), m_rectRecentSlider(0, 0, 0, 0), m_rectSavedSliderRect(0, 0, 0, 0) {}

// Only a constructor that fails gets here: the table of the class has the exported destructor.
CPaneContainer::~CPaneContainer() = default;

CRuntimeClass* CPaneContainer::GetRuntimeClass() const {
    return impl__GetRuntimeClass_CPaneContainer__UEBAPEAUCRuntimeClass__XZ(this);
}

void CPaneContainer::Serialize(CArchive& archive) { openmfc::detail::SerializePaneContainer(*Raw(this), archive); }

CPaneContainer* CPaneContainer::Copy(CPaneContainer* parent) {
    return Node(openmfc::detail::CopyVisiblePaneContainer(*Raw(this), Raw(parent)));
}

BOOL CPaneContainer::IsLeftPartEmpty(BOOL checkVisibility) const {
    return checkVisibility ? !Left(*this).IsVisible() : Left(*this).IsEmpty();
}

BOOL CPaneContainer::IsRightPartEmpty(BOOL checkVisibility) const {
    return checkVisibility ? !Right(*this).IsVisible() : Right(*this).IsEmpty();
}

BOOL CPaneContainer::IsPaneDividerHorz() const { return IsHorz(m_pSlider); }

int CPaneContainer::GetNodeCount() const {
    return 1 + (m_pLeftContainer ? m_pLeftContainer->GetNodeCount() : 0) +
           (m_pRightContainer ? m_pRightContainer->GetNodeCount() : 0);
}

int CPaneContainer::GetTotalReferenceCount() const {
    return m_dwRefCount + (m_pLeftContainer ? m_pLeftContainer->GetTotalReferenceCount() : 0) +
           (m_pRightContainer ? m_pRightContainer->GetTotalReferenceCount() : 0);
}

void CPaneContainer::SetPane(CDockablePane* pane, BOOL left) { (left ? m_pBarLeftTop : m_pBarRightBottom) = pane; }

void CPaneContainer::SetPaneContainer(CPaneContainer* container, BOOL left) {
    (left ? m_pLeftContainer : m_pRightContainer) = container;
    if (container) container->m_pParentContainer = this;
}

void CPaneContainer::SetPaneContainerManager(CPaneContainerManager* manager, BOOL deep) {
    m_pContainerManager = manager;
    if (!deep) return;
    if (m_pLeftContainer) m_pLeftContainer->SetPaneContainerManager(manager, TRUE);
    if (m_pRightContainer) m_pRightContainer->SetPaneContainerManager(manager, TRUE);
}

// The new node goes to the right side and replaces what is there.
void CPaneContainer::AddNode(CPaneContainer* container) {
    const auto isFull = [](const CPaneContainer& node) { return node.m_pBarLeftTop && node.m_pBarRightBottom; };
    if (!container || isFull(*this) || isFull(*container)) impl__AfxThrowInvalidArgException__YAXXZ();
    m_pBarRightBottom = nullptr;
    SetPaneContainer(container, FALSE);
}

// The new node takes the place of the pane that it shares with this tree.
BOOL CPaneContainer::AddSubPaneContainer(CPaneContainer* container, BOOL rightNodeNew) {
    if (!container) return FALSE;
    if (!m_pSlider && !container->m_pSlider) impl__AfxThrowInvalidArgException__YAXXZ();
    CDockablePane* shared = rightNodeNew ? container->m_pBarLeftTop : container->m_pBarRightBottom;
    for (const auto side : {BC_FIND_BY_LEFT_BAR, BC_FIND_BY_RIGHT_BAR}) {
        if (CPaneContainer* node = FindSubPaneContainer(shared, side)) {
            const BOOL left = side == BC_FIND_BY_LEFT_BAR;
            node->SetPane(nullptr, left);
            node->SetPaneContainer(container, left);
            return TRUE;
        }
    }
    return FALSE;
}

CPaneContainer* CPaneContainer::FindSubPaneContainer(const CObject* object, BC_FIND_CRITERIA criteria) {
    if (!object) impl__AfxThrowInvalidArgException__YAXXZ();
    const CObject* own = nullptr;
    switch (criteria) {
    case BC_FIND_BY_LEFT_BAR: own = m_pBarLeftTop; break;
    case BC_FIND_BY_RIGHT_BAR: own = m_pBarRightBottom; break;
    case BC_FIND_BY_SLIDER: own = m_pSlider; break;
    case BC_FIND_BY_CONTAINER: own = this; break;
    default: return nullptr;
    }
    if (own == object) return this;
    for (CPaneContainer* child : {m_pLeftContainer, m_pRightContainer})
        if (CPaneContainer* found = child ? child->FindSubPaneContainer(object, criteria) : nullptr) return found;
    return nullptr;
}

// The group that had a pane with this ID among its tabs when the tree was saved.
CDockablePane* CPaneContainer::FindTabbedPane(UINT id) {
    const auto contains = [id](const CList<UINT, UINT>& ids) {
        for (auto position = ids.GetHeadPosition(); position.pNode;)
            if (ids.GetNext(position) == id) return true;
        return false;
    };
    if (contains(m_lstSavedSiblingBarIDsLeft)) return m_pBarLeftTop;
    if (contains(m_lstSavedSiblingBarIDsRight)) return m_pBarRightBottom;
    for (CPaneContainer* child : {m_pLeftContainer, m_pRightContainer})
        if (CDockablePane* found = child ? child->FindTabbedPane(id) : nullptr) return found;
    return nullptr;
}

CList<UINT, UINT>* CPaneContainer::GetAssociatedSiblingPaneIDs(CDockablePane* pane) {
    if (pane == m_pBarLeftTop) return &m_lstSavedSiblingBarIDsLeft;
    if (pane == m_pBarRightBottom) return &m_lstSavedSiblingBarIDsRight;
    return nullptr;
}

BOOL CPaneContainer::SetUpByID(UINT id, CDockablePane* pane) {
    if (id == m_nSavedLeftBarID) {
        m_pBarLeftTop = pane;
        return TRUE;
    }
    if (id == m_nSavedRightBarID) {
        m_pBarRightBottom = pane;
        return TRUE;
    }
    return (m_pLeftContainer && m_pLeftContainer->SetUpByID(id, pane)) ||
           (m_pRightContainer && m_pRightContainer->SetUpByID(id, pane));
}

DWORD CPaneContainer::Release() {
    if (--m_dwRefCount > 0) return m_dwRefCount;
    if (m_pContainerManager && m_pParentContainer) impl__FreeReleasedPaneContainer_CPaneContainer__IEAAXXZ(this);
    return 0;
}

void CPaneContainer::ReleaseEmptyPaneContainer() {
    if (m_pLeftContainer) m_pLeftContainer->ReleaseEmptyPaneContainer();
    if (m_pRightContainer) m_pRightContainer->ReleaseEmptyPaneContainer();
    if (m_dwRefCount <= 0 && m_pContainerManager && m_pParentContainer)
        impl__FreeReleasedPaneContainer_CPaneContainer__IEAAXXZ(this);
}

void CPaneContainer::RemoveNonValidPanes() {
    const auto isGone = [this](CDockablePane* pane) {
        return pane && m_pContainerManager &&
               !impl__CheckAndRemoveNonValidPane_CPaneContainerManager__QEAAHPEAVCWnd___Z(m_pContainerManager, pane);
    };
    if (isGone(m_pBarLeftTop)) m_pBarLeftTop = nullptr;
    if (isGone(m_pBarRightBottom)) m_pBarRightBottom = nullptr;
    if (m_pLeftContainer) m_pLeftContainer->RemoveNonValidPanes();
    if (m_pRightContainer) m_pRightContainer->RemoveNonValidPanes();
}

void CPaneContainer::CheckPaneDividerVisibility() {
    if (m_pLeftContainer) m_pLeftContainer->CheckPaneDividerVisibility();
    if (m_pRightContainer) m_pRightContainer->CheckPaneDividerVisibility();
    if (m_pSlider) m_pSlider->CWnd::ShowWindow(Left(*this).IsVisible() && Right(*this).IsVisible() ? SW_SHOW : SW_HIDE);
}

void CPaneContainer::GetWindowRect(CRect& rect, BOOL ignoreVisibility) const {
    rect = CRect(0, 0, 0, 0);
    for (const Part& part : {Left(*this), Right(*this)}) {
        CRect side = part.WindowRect(ignoreVisibility);
        if (side.IsRectNull()) continue;
        // A union leaves out empty rectangles, but the place of a flat pane counts.
        if (side.IsRectEmpty()) {
            const CSize minimum = part.MinSize();
            if (side.Width() == 0) side.right += minimum.cx;
            if (side.Height() == 0) side.bottom += minimum.cy;
        }
        ::UnionRect(rect, rect, side);
    }
}

void CPaneContainer::GetMinSizeLeft(CSize& size) const { size = Left(*this).MinSize(); }
void CPaneContainer::GetMinSizeRight(CSize& size) const { size = Right(*this).MinSize(); }

void CPaneContainer::GetMinSize(CSize& size) const {
    if (!m_pContainerManager) impl__AfxThrowInvalidArgException__YAXXZ();
    const CSize left = Left(*this).MinSize(), right = Right(*this).MinSize();
    size = CSize((std::max)(left.cx, right.cx), (std::max)(left.cy, right.cy));
    if (!IsShown(m_pSlider) && !(m_pSlider && IsAutoHideMode(*this))) {
        // Without a divider the size of a container counts more than that of a pane.
        if (!m_pBarLeftTop && Left(*this).TakesSpace()) size = left;
        if (!m_pBarRightBottom && Right(*this).TakesSpace()) size = right;
        return;
    }
    if (IsHorz(m_pSlider)) size.cy = left.cy + right.cy + Thickness(m_pSlider);
    else size.cx = left.cx + right.cx + Thickness(m_pSlider);
}

int CPaneContainer::GetResizeStep() const {
    const int left = Left(*this).ResizeStep(), right = Right(*this).ResizeStep();
    return (std::max)((std::max)(left, right), -1);
}

void CPaneContainer::CalculateRecentSize() {
    int available = 0;
    MeasureLeftShare(*this, available);
    if (m_pLeftContainer) m_pLeftContainer->CalculateRecentSize();
    if (m_pRightContainer) m_pRightContainer->CalculateRecentSize();
}

// The rectangle is in the client area of the dock site. The smaller side gets
// the larger part of new space, and gives up the smaller part of lost space.
void CPaneContainer::Resize(CRect rect, HDWP& positions, BOOL redraw) {
    const Part left = Left(*this), right = Right(*this);
    if (!left.TakesSpace() || !right.TakesSpace()) {
        if (left.TakesSpace()) left.Place(rect, redraw, redraw, positions);
        else if (right.TakesSpace()) right.Place(rect, redraw, redraw, positions);
        return;
    }
    if (m_pSlider && Overlaps(*this)) {
        MakeRoom(*this, rect, redraw, positions);
        return;
    }
    int before = 0;
    const double share = MeasureLeftShare(*this, before);
    const bool horz = IsHorz(m_pSlider), keepsShares = impl__m_bMaintainPercentage_CPaneContainer__2HA != FALSE;
    int length;
    if (impl__m_bRetainInternalSliderPosition_CPaneContainer__2HA && !keepsShares) {
        CRect present = ToClient(DockSite(*this), ScreenRect(m_pSlider));
        length = Near(present, horz) - Near(rect, horz);
        // The stored share is the part of one here, not of a hundred.
        const int part = before > 0 ? length / before : 0;
        left.SetRecentPercent(part);
        right.SetRecentPercent(100 - part);
    } else {
        const int change = Length(rect, horz) - before;
        length = Length(left.WindowRect(FALSE), horz) + int(change * (change > 0 && !keepsShares ? 100 - share : share) / 100);
    }
    Divide(*this, rect, length, redraw, positions);
}

void CPaneContainer::ResizePartOfPaneContainer(int offset, BOOL leftPart, HDWP& positions) {
    const Part part = leftPart ? Left(*this) : Right(*this);
    if (!m_pSlider || (!part.pane && !part.container)) return;
    const CRect rect = StretchedPart(part, offset, leftPart != FALSE, IsHorz(m_pSlider));
    if (const CWnd* site = DockSiteFrame(*this)) part.Place(ToClient(site, rect), FALSE, FALSE, positions);
}

int CPaneContainer::OnMoveInternalPaneDivider(int offset, HDWP& positions) {
    const CWnd* site = DockSite(*this);
    if (!m_pSlider || !site) return 0;
    const Part left = Left(*this), right = Right(*this);
    const CRect leftRect = ToClient(site, StretchedPart(left, offset, true, IsHorz(m_pSlider)));
    const CRect rightRect = ToClient(site, StretchedPart(right, offset, false, IsHorz(m_pSlider)));
    left.Place(leftRect, TRUE, FALSE, positions);
    right.Place(rightRect, TRUE, FALSE, positions);
    return offset;
}

// How far the node can be stretched at its right and bottom borders, or at the opposite ones.
CSize CPaneContainer::CalcAvailableSpace(CSize stretch, BOOL leftBar) {
    CRect rect;
    CSize minimum;
    GetWindowRect(rect, FALSE);
    GetMinSize(minimum);
    const auto grows = [leftBar](int change) { return leftBar ? change > 0 : change < 0; };
    return CSize(AvailableChange(rect.Width(), minimum.cx, stretch.cx, grows(stretch.cx), true),
                 AvailableChange(rect.Height(), minimum.cy, stretch.cy, grows(stretch.cy), false));
}

int CPaneContainer::CalcAvailablePaneSpace(int offset, CPane* pane, CPaneContainer* container, BOOL leftBar) {
    const bool horz = IsHorz(m_pSlider);
    if (pane) {
        CRect rect = ScreenRect(pane);
        (leftBar ? Far(rect, horz) : Near(rect, horz)) += offset;
        return Length(pane->CalcAvailableSize(rect), horz);
    }
    if (container) return Length(container->CalcAvailableSpace(horz ? CSize(0, offset) : CSize(offset, 0), leftBar), horz);
    return offset;
}

// A horizontal stretch changes the height of a pane, and a vertical one its width.
void CPaneContainer::ResizePane(int offset, CPane* pane, CPaneContainer* container, BOOL horizontal, BOOL leftBar,
                                HDWP& positions) {
    if (pane) {
        CRect rect = ScreenRect(pane);
        if (horizontal) (leftBar ? rect.bottom : rect.top) += leftBar ? offset : -offset;
        else (leftBar ? rect.right : rect.left) += offset;
        pane->MovePane(rect, FALSE, positions);
    } else if (container) {
        container->StretchPaneContainer(offset, horizontal, leftBar, TRUE, positions);
    }
}

int CPaneContainer::StretchPaneContainer(int offset, BOOL horizontal, BOOL leftBar, BOOL moveDivider, HDWP& positions) {
    const CSize space = CalcAvailableSpace(horizontal ? CSize(offset, 0) : CSize(0, offset), leftBar);
    const int available = horizontal ? space.cx : space.cy;
    if (available == 0) return 0;
    const bool horz = IsHorz(m_pSlider);

    if (m_pSlider && horz != (horizontal != FALSE)) {
        // The sides lie one after the other: only the outer one changes, and the
        // divider goes half the way if both sides have the same space.
        const int left = std::abs(CalcAvailablePaneSpace(offset, m_pBarLeftTop, m_pLeftContainer, leftBar));
        const int right = std::abs(CalcAvailablePaneSpace(offset, m_pBarRightBottom, m_pRightContainer, leftBar));
        if (moveDivider) {
            const int half = left / 2 + 1, way = left != right ? available : available < 0 ? -half : half;
            CPoint delta = horz ? CPoint(0, way) : CPoint(way, 0);
            m_pSlider->Move(delta, TRUE);
        }
        const Part outer = leftBar ? Right(*this) : Left(*this);
        ResizePane(available, outer.pane, outer.container, horizontal, leftBar, positions);
        return available;
    }

    ResizePane(available, m_pBarLeftTop, m_pLeftContainer, horizontal, leftBar, positions);
    ResizePane(available, m_pBarRightBottom, m_pRightContainer, horizontal, leftBar, positions);
    const CWnd* site = DockSite(*this);
    if (moveDivider && IsShown(m_pSlider) && site) {
        CRect rect = ScreenRect(m_pSlider);
        (leftBar ? Far(rect, !horz) : Near(rect, !horz)) += available;
        positions = m_pSlider->MoveWindow(ToClient(site, rect), FALSE, positions);
    }
    return available;
}

void CPaneContainer::Move(CPoint leftTop) {
    const bool horz = IsHorz(m_pSlider);
    const auto moveWindow = [&](CBasePane* window) {
        window->SetWindowPos(nullptr, leftTop.x, leftTop.y, 0, 0, placeFlags | SWP_NOSIZE, nullptr);
    };
    const auto advance = [&](int length) { (horz ? leftTop.y : leftTop.x) += length; };
    const auto movePart = [&](const Part& part) {
        if (part.pane) {
            moveWindow(part.pane);
            advance(Length(ScreenRect(part.pane), horz));
        } else if (part.container) {
            CRect rect;
            part.container->GetWindowRect(rect, FALSE);
            part.container->Move(leftTop);
            advance(Length(rect, horz));
        }
    };
    movePart(Left(*this));
    if (m_pSlider) {
        moveWindow(m_pSlider);
        advance(Thickness(m_pSlider));
    }
    movePart(Right(*this));
}

// Moves a window to a distance from the left or top border of its parent.
void CPaneContainer::MoveWnd(CWnd* window, int offset, BOOL horizontal) {
    if (!window || !window->m_hWnd) return;
    const CRect rect = ToClient(window->GetParent(), ScreenRect(window));
    window->CWnd::SetWindowPos(nullptr, horizontal ? offset : rect.left, horizontal ? rect.top : offset,
                               rect.Width(), rect.Height(), placeFlags);
}

// When a pane disappears another one takes the whole node.
void CPaneContainer::OnShowPane(CDockablePane* pane, BOOL show) {
    if (show) return;
    CWnd* site = DockSiteFrame(*this);
    if (!site) return;
    CRect rect;
    GetWindowRect(rect, TRUE);
    rect = ToClient(site, rect);
    for (CDockablePane* other : {m_pBarLeftTop, m_pBarRightBottom}) {
        if (!other || other == pane) continue;
        other->SetWindowPos(nullptr, rect.left, rect.top, rect.Width(), rect.Height(), placeFlags, nullptr);
        return;
    }
    if (CPaneContainer* container = m_pLeftContainer ? m_pLeftContainer : m_pRightContainer) {
        HDWP positions = nullptr;
        container->Resize(rect, positions, TRUE);
    }
}

void CPaneContainer::StoreRecentDockSiteInfo(CDockablePane* pane) {
    if (!pane) return;
    Virtual<5>(impl__StoreDockInfo_CRecentDockSiteInfo__UEAAXPEAVCPaneContainer__PEAVCDockablePane___Z)(
        &pane->m_recentDockInfo, this, nullptr);
}

void CPaneContainer::RemovePane(CDockablePane* pane) {
    for (const auto side : {BC_FIND_BY_LEFT_BAR, BC_FIND_BY_RIGHT_BAR}) {
        if (CPaneContainer* node = FindSubPaneContainer(pane, side)) {
            node->DeletePane(pane, side);
            return;
        }
    }
}

void CPaneContainer::DeletePane(CDockablePane* pane, BC_FIND_CRITERIA side) {
    CRect bounds;
    GetWindowRect(bounds, FALSE);
    if (!pane) return;
    CDockablePane** place = side == BC_FIND_BY_LEFT_BAR ? &m_pBarLeftTop : side == BC_FIND_BY_RIGHT_BAR ? &m_pBarRightBottom : nullptr;
    if (place && *place == pane) {
        *place = nullptr;
        FillReleasedSpace(*this, pane, bounds);
    }
    // A node without a divider has only one pane, so nothing is left.
    if (!m_pSlider) {
        m_pBarLeftTop = m_pBarRightBottom = nullptr;
        m_pLeftContainer = m_pRightContainer = nullptr;
    }
}

// Adds a pane to the first left side in the tree that has no container, or to the tabs there.
CDockablePane* CPaneContainer::AddPane(CDockablePane* pane) {
    CWnd* site = DockSiteFrame(*this);
    if (!site) impl__AfxThrowInvalidArgException__YAXXZ();
    if (!pane) return nullptr;
    if (m_pLeftContainer) return m_pLeftContainer->AddPane(pane);
    if (m_pBarLeftTop) return AddToTabs(pane, m_pBarLeftTop);
    PlaceNewPane(*this, pane, *site, CRect(0, 0, firstPaneSize, firstPaneSize));
    m_pBarLeftTop = pane;
    return pane;
}

// The pane goes back to its side with its share, or to the tabs of the pane that is there now.
CDockablePane* CPaneContainer::AddRecentPane(CDockablePane* pane, BOOL left, int percent, const CRect& docked) {
    const Part place = left ? Left(*this) : Right(*this), rest = left ? Right(*this) : Left(*this);
    if (place.pane) return AddToTabs(pane, place.pane);
    if (place.container) return place.container->AddPane(pane);
    if (m_pSlider && rest.TakesSpace()) {
        ShareSpace(*this, pane, left != FALSE, percent);
    } else {
        CWnd* site = DockSiteFrame(*this);
        if (!site) impl__AfxThrowInvalidArgException__YAXXZ();
        PlaceNewPane(*this, pane, *site, docked);
    }
    SetPane(pane, left);
    return pane;
}

// A group of tabs is stored as -1 in place of the ID, the IDs of its panes,
// the group itself, the style of its window and the tabs.
void CPaneContainer::SaveTabbedPane(CArchive& archive, CDockablePane* pane) {
    if (!pane || !pane->IsKindOf(impl__GetThisClass_CBaseTabbedPane__SAPEAUCRuntimeClass__XZ())) return;
    auto* group = static_cast<CBaseTabbedPane*>(pane);
    archive << -1;
    group->SaveSiblingBarIDs(archive);
    archive.WriteObject(group);
    archive << group->GetStyle();
    group->SerializeTabWindow(archive);
}

// The caller has read the -1.
CDockablePane* CPaneContainer::LoadTabbedPane(CArchive& archive, CList<UINT, UINT>& siblings) {
    impl__LoadSiblingPaneIDs_CBaseTabbedPane__SAXAEAVCArchive__AEAV__CList_II___Z(archive, siblings);
    std::unique_ptr<CObject> object(archive.ReadObject(nullptr));
    DWORD style = 0;
    archive >> style;
    CWnd* site = DockSite(*this);
    if (!site || !object || !object->IsKindOf(impl__GetThisClass_CBaseTabbedPane__SAPEAUCRuntimeClass__XZ())) return nullptr;
    auto* group = static_cast<CBaseTabbedPane*>(object.get());
    const RECT rect = {group->m_rectSavedDockedRect.left, group->m_rectSavedDockedRect.top,
                       group->m_rectSavedDockedRect.right, group->m_rectSavedDockedRect.bottom};
    if (!group->Create(L"", site, rect, TRUE, UINT(-1), style, 0, defaultPaneStyle, nullptr)) return nullptr;
    group->SerializeTabWindow(archive);
    group->EnableDocking(CBRS_ALIGN_ANY);
    object.release();
    return group;
}

// How far the divider can go to each side. False if there is nothing to divide.
bool openmfc::detail::PaneSplitOffsets(const S_CPaneContainer& container, int& low, int& high) {
    const CPaneContainer& node = *Node(static_cast<const void*>(&container));
    low = high = 0;
    if (!node.m_pSlider || node.IsLeftPartEmpty(TRUE) || node.IsRightPartEmpty(TRUE)) return false;
    const bool horz = IsHorz(node.m_pSlider);
    CRect bounds, divider = ScreenRect(node.m_pSlider);
    CSize left, right;
    node.GetWindowRect(bounds, FALSE);
    node.GetMinSizeLeft(left);
    node.GetMinSizeRight(right);
    low = (std::min)(0, int(Near(bounds, horz) - Near(divider, horz)) + Length(left, horz));
    high = (std::max)(0, int(Far(bounds, horz) - Far(divider, horz)) - Length(right, horz));
    return true;
}

bool openmfc::detail::MovePaneSplit(S_CPaneContainer& container, int offset, void** hdwp) {
    CPaneContainer& node = *Node(static_cast<void*>(&container));
    int low = 0, high = 0;
    if (!PaneSplitOffsets(container, low, high)) return false;
    offset = (std::min)((std::max)(offset, low), high);
    if (offset == 0) return false;
    HDWP none = nullptr;
    HDWP& positions = hdwp ? *reinterpret_cast<HDWP*>(hdwp) : none;
    CRect divider = ToClient(node.m_pSlider->GetParent(), ScreenRect(node.m_pSlider));
    divider.OffsetRect(IsHorz(node.m_pSlider) ? CPoint(0, offset) : CPoint(offset, 0));
    node.OnMoveInternalPaneDivider(offset, positions);
    positions = node.m_pSlider->MoveWindow(divider, TRUE, positions);
    return true;
}

// Exported functions.

// Symbol: ??0CPaneContainer@@QEAA@PEAVCPaneContainerManager@@PEAVCDockablePane@@1PEAVCPaneDivider@@@Z
extern "C" void* MS_ABI impl___0CPaneContainer__QEAA_PEAVCPaneContainerManager__PEAVCDockablePane__1PEAVCPaneDivider___Z(
    void* pThis, void* pManager, void* pFirstPane, void* pSecondPane, void* pDivider) {
    const openmfc::detail::tables::InstallOnReturn installTable(pThis, openmfc::detail::tables::of::CPaneContainer);
    if (!pThis) return nullptr;
    return ::new (pThis) CPaneContainer(static_cast<CPaneContainerManager*>(pManager), Pane(pFirstPane), Pane(pSecondPane),
                                        static_cast<CPaneDivider*>(pDivider));
}

// Symbol: ??1CPaneContainer@@UEAA@XZ
extern "C" void* MS_ABI impl___1CPaneContainer__UEAA_XZ(void* pThis) {
    if (pThis) openmfc::detail::DestroyPaneContainerState(*Raw(pThis));
    return pThis;
}

// Symbol: ?AddPane@CPaneContainer@@QEAAPEAVCDockablePane@@PEAV2@@Z
extern "C" void* MS_ABI impl__AddPane_CPaneContainer__QEAAPEAVCDockablePane__PEAV2__Z(void* pThis, void* pPane) {
    return pThis ? Node(pThis)->AddPane(Pane(pPane)) : nullptr;
}

// Symbol: ?RemovePane@CPaneContainer@@UEAAXPEAVCDockablePane@@@Z
extern "C" void MS_ABI impl__RemovePane_CPaneContainer__UEAAXPEAVCDockablePane___Z(void* pThis, void* pPane) {
    if (pThis) Node(pThis)->CPaneContainer::RemovePane(Pane(pPane));
}

// Symbol: ?AddNode@CPaneContainer@@IEAAXPEAV1@@Z
extern "C" void MS_ABI impl__AddNode_CPaneContainer__IEAAXPEAV1__Z(void* pThis, void* pContainer) {
    if (pThis) Node(pThis)->AddNode(Node(pContainer));
}

// Symbol: ?AddRef@CPaneContainer@@QEAAXXZ
extern "C" void MS_ABI impl__AddRef_CPaneContainer__QEAAXXZ(void* pThis) {
    if (pThis) ++Node(pThis)->m_dwRefCount;
}

// Symbol: ?AddSubPaneContainer@CPaneContainer@@QEAAHPEAV1@H@Z
extern "C" int MS_ABI impl__AddSubPaneContainer_CPaneContainer__QEAAHPEAV1_H_Z(
    void* pThis, void* pContainer, int bRightNodeNew) {
    return pThis && Node(pThis)->AddSubPaneContainer(Node(pContainer), bRightNodeNew);
}

// Symbol: ?CalcAvailablePaneSpace@CPaneContainer@@UEAAHHPEAVCPane@@PEAV1@H@Z
extern "C" int MS_ABI impl__CalcAvailablePaneSpace_CPaneContainer__UEAAHHPEAVCPane__PEAV1_H_Z(
    void* pThis, int nOffset, void* pPane, void* pContainer, int bLeftBar) {
    if (!pThis) return 0;
    return Node(pThis)->CPaneContainer::CalcAvailablePaneSpace(nOffset, static_cast<CPane*>(pPane), Node(pContainer), bLeftBar);
}

// Symbol: ?CalcAvailableSpace@CPaneContainer@@UEAA?AVCSize@@V2@H@Z
extern "C" void* MS_ABI impl__CalcAvailableSpace_CPaneContainer__UEAA_AVCSize__V2_H_Z(
    void* pThis, SIZE* pRet, long long sizeAdd, int bLeftBar) {
    if (!pRet) return nullptr;
    return ::new (static_cast<void*>(pRet)) CSize(
        pThis ? Node(pThis)->CPaneContainer::CalcAvailableSpace(Unpack<CSize>(sizeAdd), bLeftBar) : CSize(0, 0));
}

// Symbol: ?CalculateRecentSize@CPaneContainer@@QEAAXXZ
extern "C" void MS_ABI impl__CalculateRecentSize_CPaneContainer__QEAAXXZ(void* pThis) {
    if (pThis) Node(pThis)->CalculateRecentSize();
}

// Symbol: ?CheckPaneDividerVisibility@CPaneContainer@@QEAAXXZ
extern "C" void MS_ABI impl__CheckPaneDividerVisibility_CPaneContainer__QEAAXXZ(void* pThis) {
    if (pThis) Node(pThis)->CheckPaneDividerVisibility();
}

// Deletes the children and the divider of the node. The default divider belongs to the dock site.
// Symbol: ?CleanUp@CPaneContainer@@IEAAXXZ
extern "C" void MS_ABI impl__CleanUp_CPaneContainer__IEAAXXZ(void* pThis) {
    if (pThis) openmfc::detail::CleanUpPaneContainer(*Raw(pThis));
}

// A copy takes over the visible panes and the dividers.
// Symbol: ?Copy@CPaneContainer@@UEAAPEAV1@PEAV1@@Z
extern "C" void* MS_ABI impl__Copy_CPaneContainer__UEAAPEAV1_PEAV1__Z(
    void* pThis, void* pParentContainer) {
    return pThis ? openmfc::detail::CopyVisiblePaneContainer(*Raw(pThis), Raw(pParentContainer)) : nullptr;
}

// Symbol: ?DeletePane@CPaneContainer@@UEAAXPEAVCDockablePane@@W4BC_FIND_CRITERIA@1@@Z
extern "C" void MS_ABI impl__DeletePane_CPaneContainer__UEAAXPEAVCDockablePane__W4BC_FIND_CRITERIA_1__Z(
    void* pThis, void* pPane, int criteria) {
    if (pThis) Node(pThis)->CPaneContainer::DeletePane(Pane(pPane), static_cast<CPaneContainer::BC_FIND_CRITERIA>(criteria));
}

// Symbol: ?FindSubPaneContainer@CPaneContainer@@QEAAPEAV1@PEBVCObject@@W4BC_FIND_CRITERIA@1@@Z
extern "C" void* MS_ABI impl__FindSubPaneContainer_CPaneContainer__QEAAPEAV1_PEBVCObject__W4BC_FIND_CRITERIA_1__Z(
    void* pThis, const void* pObject, int criteria) {
    if (!pThis) return nullptr;
    return Node(pThis)->FindSubPaneContainer(static_cast<const CObject*>(pObject),
                                             static_cast<CPaneContainer::BC_FIND_CRITERIA>(criteria));
}

// Symbol: ?FindTabbedPane@CPaneContainer@@QEAAPEAVCDockablePane@@I@Z
extern "C" void* MS_ABI impl__FindTabbedPane_CPaneContainer__QEAAPEAVCDockablePane__I_Z(
    void* pThis, unsigned int nID) {
    return pThis ? Node(pThis)->FindTabbedPane(nID) : nullptr;
}

// Symbol: ?GetAssociatedSiblingPaneIDs@CPaneContainer@@QEAAPEAV?$CList@II@@PEAVCDockablePane@@@Z
extern "C" void* MS_ABI impl__GetAssociatedSiblingPaneIDs_CPaneContainer__QEAAPEAV__CList_II__PEAVCDockablePane___Z(
    void* pThis, void* pPane) {
    return pThis ? Node(pThis)->GetAssociatedSiblingPaneIDs(Pane(pPane)) : nullptr;
}

// Symbol: ?GetMinSize@CPaneContainer@@UEBAXAEAVCSize@@@Z
extern "C" void MS_ABI impl__GetMinSize_CPaneContainer__UEBAXAEAVCSize___Z(
    const void* pThis, SIZE* pSize) {
    if (pThis && pSize) Node(pThis)->CPaneContainer::GetMinSize(*reinterpret_cast<CSize*>(pSize));
}

// Symbol: ?GetMinSizeLeft@CPaneContainer@@UEBAXAEAVCSize@@@Z
extern "C" void MS_ABI impl__GetMinSizeLeft_CPaneContainer__UEBAXAEAVCSize___Z(
    const void* pThis, SIZE* pSize) {
    if (pThis && pSize) Node(pThis)->CPaneContainer::GetMinSizeLeft(*reinterpret_cast<CSize*>(pSize));
}

// Symbol: ?GetMinSizeRight@CPaneContainer@@UEBAXAEAVCSize@@@Z
extern "C" void MS_ABI impl__GetMinSizeRight_CPaneContainer__UEBAXAEAVCSize___Z(
    const void* pThis, SIZE* pSize) {
    if (pThis && pSize) Node(pThis)->CPaneContainer::GetMinSizeRight(*reinterpret_cast<CSize*>(pSize));
}

// Symbol: ?GetNodeCount@CPaneContainer@@QEBAHXZ
extern "C" int MS_ABI impl__GetNodeCount_CPaneContainer__QEBAHXZ(const void* pThis) {
    return pThis ? Node(pThis)->GetNodeCount() : 0;
}

// Symbol: ?GetResizeStep@CPaneContainer@@UEBAHXZ
extern "C" int MS_ABI impl__GetResizeStep_CPaneContainer__UEBAHXZ(const void* pThis) {
    return pThis ? Node(pThis)->CPaneContainer::GetResizeStep() : -1;
}

// Symbol: ?GetTotalReferenceCount@CPaneContainer@@QEBAHXZ
extern "C" int MS_ABI impl__GetTotalReferenceCount_CPaneContainer__QEBAHXZ(const void* pThis) {
    return pThis ? Node(pThis)->GetTotalReferenceCount() : 0;
}

// Symbol: ?GetWindowRect@CPaneContainer@@UEBAXAEAVCRect@@H@Z
extern "C" void MS_ABI impl__GetWindowRect_CPaneContainer__UEBAXAEAVCRect__H_Z(
    const void* pThis, RECT* pRect, int bIgnoreVisibility) {
    if (pThis && pRect) Node(pThis)->CPaneContainer::GetWindowRect(*reinterpret_cast<CRect*>(pRect), bIgnoreVisibility);
}

// Symbol: ?IsEmpty@CPaneContainer@@QEBAHXZ
extern "C" int MS_ABI impl__IsEmpty_CPaneContainer__QEBAHXZ(const void* pThis) {
    return !pThis || Node(pThis)->IsEmpty();
}

// Symbol: ?IsLeftPane@CPaneContainer@@QEBAHPEAVCDockablePane@@@Z
extern "C" int MS_ABI impl__IsLeftPane_CPaneContainer__QEBAHPEAVCDockablePane___Z(const void* pThis, void* pPane) {
    return pThis && Node(pThis)->IsLeftPane(Pane(pPane));
}

// Symbol: ?IsLeftPaneContainer@CPaneContainer@@QEBAHXZ
extern "C" int MS_ABI impl__IsLeftPaneContainer_CPaneContainer__QEBAHXZ(const void* pThis) {
    return pThis && Node(pThis)->IsLeftPaneContainer();
}

// Symbol: ?IsLeftPartEmpty@CPaneContainer@@QEBAHH@Z
extern "C" int MS_ABI impl__IsLeftPartEmpty_CPaneContainer__QEBAHH_Z(const void* pThis, int bCheckVisibility) {
    return !pThis || Node(pThis)->IsLeftPartEmpty(bCheckVisibility);
}

// Symbol: ?IsPaneDividerHorz@CPaneContainer@@IEBAHXZ
extern "C" int MS_ABI impl__IsPaneDividerHorz_CPaneContainer__IEBAHXZ(const void* pThis) {
    return pThis && Node(pThis)->IsPaneDividerHorz();
}

// Symbol: ?IsRightPartEmpty@CPaneContainer@@QEBAHH@Z
extern "C" int MS_ABI impl__IsRightPartEmpty_CPaneContainer__QEBAHH_Z(const void* pThis, int bCheckVisibility) {
    return !pThis || Node(pThis)->IsRightPartEmpty(bCheckVisibility);
}

// Symbol: ?IsVisible@CPaneContainer@@QEBAHXZ
extern "C" int MS_ABI impl__IsVisible_CPaneContainer__QEBAHXZ(const void* pThis) {
    return pThis && Node(pThis)->IsVisible();
}

// Symbol: ?LoadTabbedPane@CPaneContainer@@IEAAPEAVCDockablePane@@AEAVCArchive@@AEAV?$CList@II@@@Z
extern "C" CDockablePane* MS_ABI impl__LoadTabbedPane_CPaneContainer__IEAAPEAVCDockablePane__AEAVCArchive__AEAV__CList_II___Z(
    CPaneContainer* container, CArchive& archive, CList<UINT, UINT>& siblingIds) {
    return container ? container->LoadTabbedPane(archive, siblingIds) : nullptr;
}

// Symbol: ?Move@CPaneContainer@@UEAAXVCPoint@@@Z
extern "C" void MS_ABI impl__Move_CPaneContainer__UEAAXVCPoint___Z(void* pThis, long long point) {
    if (pThis) Node(pThis)->CPaneContainer::Move(Unpack<CPoint>(point));
}

// Symbol: ?MoveWnd@CPaneContainer@@IEAAXPEAVCWnd@@HH@Z
extern "C" void MS_ABI impl__MoveWnd_CPaneContainer__IEAAXPEAVCWnd__HH_Z(
    void* pThis, CWnd* pWnd, int nOffset, int bHorz) {
    if (pThis) Node(pThis)->MoveWnd(pWnd, nOffset, bHorz);
}

// Symbol: ?OnMoveInternalPaneDivider@CPaneContainer@@UEAAHHAEAPEAX@Z
extern "C" int MS_ABI impl__OnMoveInternalPaneDivider_CPaneContainer__UEAAHHAEAPEAX_Z(
    void* pThis, int nOffset, void** phdwp) {
    return pThis && phdwp ? Node(pThis)->CPaneContainer::OnMoveInternalPaneDivider(nOffset, *reinterpret_cast<HDWP*>(phdwp)) : 0;
}

// Symbol: ?OnShowPane@CPaneContainer@@UEAAXPEAVCDockablePane@@H@Z
extern "C" void MS_ABI impl__OnShowPane_CPaneContainer__UEAAXPEAVCDockablePane__H_Z(
    void* pThis, void* pPane, int bShow) {
    if (pThis) Node(pThis)->CPaneContainer::OnShowPane(Pane(pPane), bShow);
}

// Symbol: ?Release@CPaneContainer@@QEAAKXZ
extern "C" unsigned long MS_ABI impl__Release_CPaneContainer__QEAAKXZ(void* pThis) {
    return pThis ? Node(pThis)->Release() : 0;
}

// Symbol: ?ReleaseEmptyPaneContainer@CPaneContainer@@QEAAXXZ
extern "C" void MS_ABI impl__ReleaseEmptyPaneContainer_CPaneContainer__QEAAXXZ(void* pThis) {
    if (pThis) Node(pThis)->ReleaseEmptyPaneContainer();
}

// Symbol: ?RemoveNonValidPanes@CPaneContainer@@QEAAXXZ
extern "C" void MS_ABI impl__RemoveNonValidPanes_CPaneContainer__QEAAXXZ(void* pThis) {
    if (pThis) Node(pThis)->RemoveNonValidPanes();
}

// Symbol: ?Resize@CPaneContainer@@UEAAXVCRect@@AEAPEAXH@Z
extern "C" void MS_ABI impl__Resize_CPaneContainer__UEAAXVCRect__AEAPEAXH_Z(
    void* pThis, const RECT* pRect, void** phdwp, int bRedraw) {
    if (pThis && pRect && phdwp) Node(pThis)->CPaneContainer::Resize(CRect(*pRect), *reinterpret_cast<HDWP*>(phdwp), bRedraw);
}

// Symbol: ?ResizePane@CPaneContainer@@UEAAXHPEAVCPane@@PEAV1@HHAEAPEAX@Z
extern "C" void MS_ABI impl__ResizePane_CPaneContainer__UEAAXHPEAVCPane__PEAV1_HHAEAPEAX_Z(
    void* pThis, int nOffset, void* pPane, void* pContainer,
    int bStretchHorz, int bLeftBar, void** phdwp) {
    if (!pThis || !phdwp) return;
    Node(pThis)->CPaneContainer::ResizePane(nOffset, static_cast<CPane*>(pPane), Node(pContainer), bStretchHorz, bLeftBar,
                                            *reinterpret_cast<HDWP*>(phdwp));
}

// Symbol: ?ResizePartOfPaneContainer@CPaneContainer@@UEAAXHHAEAPEAX@Z
extern "C" void MS_ABI impl__ResizePartOfPaneContainer_CPaneContainer__UEAAXHHAEAPEAX_Z(
    void* pThis, int nOffset, int bLeftPart, void** phdwp) {
    if (pThis && phdwp) Node(pThis)->CPaneContainer::ResizePartOfPaneContainer(nOffset, bLeftPart, *reinterpret_cast<HDWP*>(phdwp));
}

// Symbol: ?SaveTabbedPane@CPaneContainer@@IEAAXAEAVCArchive@@PEAVCDockablePane@@@Z
extern "C" void MS_ABI impl__SaveTabbedPane_CPaneContainer__IEAAXAEAVCArchive__PEAVCDockablePane___Z(
    CPaneContainer* container, CArchive& archive, CDockablePane* pane) {
    if (container) container->SaveTabbedPane(archive, pane);
}

// Symbol: ?Serialize@CPaneContainer@@UEAAXAEAVCArchive@@@Z
extern "C" void MS_ABI impl__Serialize_CPaneContainer__UEAAXAEAVCArchive___Z(
    CPaneContainer* container, CArchive& archive) {
    if (container) openmfc::detail::SerializePaneContainer(*Raw(container), archive);
}

// Symbol: ?SetPane@CPaneContainer@@QEAAXPEAVCDockablePane@@H@Z
extern "C" void MS_ABI impl__SetPane_CPaneContainer__QEAAXPEAVCDockablePane__H_Z(void* pThis, void* pPane, int bLeftPane) {
    if (pThis) Node(pThis)->SetPane(Pane(pPane), bLeftPane);
}

// Symbol: ?SetPaneContainer@CPaneContainer@@QEAAXPEAV1@H@Z
extern "C" void MS_ABI impl__SetPaneContainer_CPaneContainer__QEAAXPEAV1_H_Z(void* pThis, void* pContainer, int bLeftPane) {
    if (pThis) Node(pThis)->SetPaneContainer(Node(pContainer), bLeftPane);
}

// Symbol: ?SetPaneContainerManager@CPaneContainer@@IEAAXPEAVCPaneContainerManager@@H@Z
extern "C" void MS_ABI impl__SetPaneContainerManager_CPaneContainer__IEAAXPEAVCPaneContainerManager__H_Z(
    void* pThis, void* pManager, int bRecursive) {
    if (pThis) Node(pThis)->SetPaneContainerManager(static_cast<CPaneContainerManager*>(pManager), bRecursive);
}

// Symbol: ?SetUpByID@CPaneContainer@@QEAAHIPEAVCDockablePane@@@Z
extern "C" int MS_ABI impl__SetUpByID_CPaneContainer__QEAAHIPEAVCDockablePane___Z(
    void* pThis, unsigned int nID, void* pPane) {
    return pThis && Node(pThis)->SetUpByID(nID, Pane(pPane));
}

// Symbol: ?StoreRecentDockSiteInfo@CPaneContainer@@UEAAXPEAVCDockablePane@@@Z
extern "C" void MS_ABI impl__StoreRecentDockSiteInfo_CPaneContainer__UEAAXPEAVCDockablePane___Z(
    void* pThis, void* pPane) {
    if (pThis) Node(pThis)->CPaneContainer::StoreRecentDockSiteInfo(Pane(pPane));
}

// Symbol: ?StretchPaneContainer@CPaneContainer@@UEAAHHHHHAEAPEAX@Z
extern "C" int MS_ABI impl__StretchPaneContainer_CPaneContainer__UEAAHHHHHAEAPEAX_Z(
    void* pThis, int nOffset, int bStretchHorz, int bLeftBar, int bMoveSlider, void** phdwp) {
    if (!pThis || !phdwp) return 0;
    return Node(pThis)->CPaneContainer::StretchPaneContainer(nOffset, bStretchHorz, bLeftBar, bMoveSlider,
                                                             *reinterpret_cast<HDWP*>(phdwp));
}
