// CDockingPanesRow: one row of bars in a dock site.

#define OPENMFC_APPCORE_IMPL

#include "detail/ClassTables.h"
#include "detail/FeaturePackDockSite.h"
#include "detail/ManualSmallStubImplementationsSupport.h"
#include "detail/MfccoreSupport.h"
#include "detail/DockingPanesRow.h"

#include <cstdlib>

extern "C" {
CRuntimeClass* MS_ABI impl__GetThisClass_CDockingPanesRow__SAPEAUCRuntimeClass__XZ();
extern unsigned char impl__afxGlobalData__3UAFX_GLOBAL_DATA__A[720];
void MS_ABI impl__Initialize_AFX_GLOBAL_DATA__QEAAXXZ(void* data);

bool MS_ABI impl__IsLeftOf_CPane__QEBA_NVCRect___N_Z(const CPane* pane, const CRect* rect, bool windowRect);
int MS_ABI impl__MoveByAlignment_CPane__QEAAHKH_Z(CPane* pane, unsigned long alignment, int offset);
void MS_ABI impl__UpdateVirtualRect_CPane__QEAAXXZ(CPane* pane);

int MS_ABI impl__ResizeRow_CDockSite__QEAAHPEAVCDockingPanesRow__HH_Z(void* site, void* row, int size, int adjustLayout);
void MS_ABI impl__RemoveRow_CDockSite__QEAAXPEAVCDockingPanesRow___Z(void* site, void* row);
void MS_ABI impl__ShowRow_CDockSite__QEAAXPEAVCDockingPanesRow__HH_Z(void* site, void* row, int show, int adjustLayout);
}

namespace {
constexpr auto dockByMouse = static_cast<AFX_DOCK_METHOD>(1);   // DM_MOUSE
constexpr UINT placeFlags = SWP_NOZORDER | SWP_NOACTIVATE;
constexpr int rowAlignBottom = 1;   // AFX_ROW_ALIGN_BOTTOM: the extra space comes first
constexpr int longestStretch = 0xffff;   // gives a shortened bar its full length back

CPane* AsPane(CObject* object) { return static_cast<CPane*>(object); }

CRect WindowRect(const CWnd* window) {
    CRect rect;
    if (window && window->m_hWnd) window->GetWindowRect(rect);
    return rect;
}

// Whether the rectangle begins before the bar.
bool IsBefore(const CRect& screen, const CPane* pane) {
    return impl__IsLeftOf_CPane__QEBA_NVCRect___N_Z(pane, &screen, true);
}

bool Same(const CRect& a, const CRect& b) { return ::EqualRect(a, b) != FALSE; }

BOOL ResizeRow(CDockingPanesRow& row, int size) {
    return row.m_pParentDockBar && impl__ResizeRow_CDockSite__QEAAHPEAVCDockingPanesRow__HH_Z(row.m_pParentDockBar, &row, size, TRUE);
}
}

static int AutoHideSpacing() {
    constexpr size_t autoHideToolBarSpacing = 660;   // AFX_GLOBAL_DATA::m_nAutoHideToolBarSpacing
    return *reinterpret_cast<const int*>(impl__afxGlobalData__3UAFX_GLOBAL_DATA__A + autoHideToolBarSpacing);
}

CDockingPanesRow::CDockingPanesRow(CDockSite* site, int offset, int height)
    : m_nRowHeight(height), m_nRowOffset(offset), m_dwRowAlignment(site ? site->GetCurrentAlignment() : 0),
      m_pParentDockBar(site) {}

CDockingPanesRow::~CDockingPanesRow() = default;

CRuntimeClass* CDockingPanesRow::GetRuntimeClass() const {
    return impl__GetThisClass_CDockingPanesRow__SAPEAUCRuntimeClass__XZ();
}

// A copy, because the program can change the row from its overrides.
std::vector<CPane*> CDockingPanesRow::Panes() const {
    std::vector<CPane*> panes;
    for (Position pos = m_lstControlBars.GetHeadPosition(); pos != nullptr;)
        if (auto* pane = AsPane(m_lstControlBars.GetNext(pos))) panes.push_back(pane);
    return panes;
}

void CDockingPanesRow::GetWindowRect(CRect& rect) const {
    rect = WindowRect(m_pParentDockBar);
    if (IsHorizontal()) {
        rect.top += m_nRowOffset;
        rect.bottom = rect.top + m_nRowHeight;
    } else {
        rect.left += m_nRowOffset;
        rect.right = rect.left + m_nRowHeight;
    }
}

void CDockingPanesRow::GetClientRect(CRect& rect) const {
    GetWindowRect(rect);
    rect.OffsetRect(-rect.left, -rect.top);
}

void CDockingPanesRow::ScreenToClient(CRect& rect) const {
    if (m_pParentDockBar && m_pParentDockBar->m_hWnd) m_pParentDockBar->ScreenToClient(rect);
}

CRect CDockingPanesRow::PaneRect(CPane* pane) const {
    CRect rect = WindowRect(pane);
    ScreenToClient(rect);
    return rect;
}

CPane* CDockingPanesRow::FindFirstVisiblePane(BOOL forward) const {
    auto panes = Panes();
    if (!forward) std::reverse(panes.begin(), panes.end());
    for (auto* pane : panes)
        if (Counts(pane)) return pane;
    return nullptr;
}

int CDockingPanesRow::GetVisibleCount() {
    const auto panes = Panes();
    return static_cast<int>(std::count_if(panes.begin(), panes.end(), [this](CPane* pane) { return Counts(pane); }));
}

int CDockingPanesRow::GetMaxPaneSize(BOOL skipHidden) const {
    int size = 0;
    for (auto* pane : Panes()) {
        if (!Counts(pane) && skipHidden) continue;
        size = (std::max)(size, Across(WindowRect(pane)));
    }
    return size + m_nExtraSpace;
}

BOOL CDockingPanesRow::IsExclusiveRow() const {
    BOOL exclusive = FALSE;
    for (auto* pane : Panes())
        if (!pane->DoesAllowSiblingBars()) exclusive = TRUE;
    return exclusive;
}

int CDockingPanesRow::GetAvailableLength(BOOL useVirtual) const {
    CRect row;
    GetWindowRect(row);
    int length = Length(row);
    for (auto* pane : Panes())
        if (Counts(pane)) length -= Length(useVirtual ? pane->m_rectVirtual : WindowRect(pane));
    return length;
}

// The bars leave this space on both sides of the row.
void CDockingPanesRow::GetAvailableSpace(CRect& rect) {
    GetWindowRect(rect);
    for (auto* pane : Panes()) {
        if (!Counts(pane)) continue;
        const CRect bar = WindowRect(pane);
        const CPoint length = Along(Length(bar));
        rect.DeflateRect(length.x, length.y);
    }
}

CSize CDockingPanesRow::CalcFixedLayout(BOOL stretch, BOOL horizontal) {
    constexpr int unlimited = 32767;
    if (!IsVisible()) return IsHorizontal() ? CSize(unlimited, 0) : CSize(0, unlimited);
    if (!GetVisibleCount()) return CSize(0, 0);
    CSize size(0, 0);
    for (auto* pane : Panes()) {
        if (!Counts(pane)) continue;
        const CSize bar = pane->CalcFixedLayout(stretch, horizontal);
        if (IsHorizontal()) size = CSize(size.cx + bar.cx, (std::max)(size.cy, bar.cy));
        else size = CSize((std::max)(size.cx, bar.cx), size.cy + bar.cy);
    }
    (IsHorizontal() ? size.cy : size.cx) += m_nExtraSpace;
    return size;
}

int CDockingPanesRow::CalcLastPaneOffset() const {
    if (m_lstControlBars.IsEmpty()) return 0;
    return Trail(PaneRect(AsPane(m_lstControlBars.GetTail())));
}

void CDockingPanesRow::GetGroupFromPane(CPane* pane, CObList& group) const {
    Position pos = pane ? m_lstControlBars.Find(pane) : nullptr;
    if (pos == nullptr) return;
    Position first = pos;
    while (pos != nullptr) {
        first = pos;
        if (AsPane(m_lstControlBars.GetPrev(pos))->m_bFirstInGroup) break;
    }
    while (first != nullptr) {
        auto* member = AsPane(m_lstControlBars.GetNext(first));
        group.AddTail(member);
        if (member->m_bLastInGroup) break;
    }
}

// Bars enter and leave the row.

void CDockingPanesRow::AttachPane(CPane* pane, const CRect& rect, UINT flags) {
    // A move without a size gets the far corner, which Windows ignores.
    const bool keepsSize = (flags & SWP_NOSIZE) != 0;
    pane->SetWindowPos(nullptr, rect.left, rect.top, keepsSize ? rect.right : rect.Width(),
        keepsSize ? rect.bottom : rect.Height(), flags, nullptr);
    OnInsertPane(pane);
    pane->m_pDockBarRow = reinterpret_cast<CDockBarRow*>(this);
    impl__UpdateVirtualRect_CPane__QEAAXXZ(pane);
}

void CDockingPanesRow::AddPane(CPane* pane, AFX_DOCK_METHOD, LPCRECT screen, BOOL last) {
    if (!pane) return;
    const CSize size = pane->CalcFixedLayout(FALSE, IsHorizontal());
    CRect rect;
    int across = m_nRowOffset;
    if (screen && !::IsRectEmpty(screen)) {
        rect = CRect(*screen);
        ScreenToClient(rect);
    } else if (m_nExtraAlignment == rowAlignBottom) {
        across += m_nExtraSpace;
    }
    if (last && (!screen || ::IsRectEmpty(screen)) && !m_lstControlBars.IsEmpty())
        rect.left = rect.top = CalcLastPaneOffset() + AutoHideSpacing();
    const CPoint corner = IsHorizontal() ? CPoint(rect.left, across) : CPoint(across, rect.top);
    AttachPane(pane, CRect(corner, size), placeFlags | SWP_FRAMECHANGED);
}

void CDockingPanesRow::AddPaneFromRow(CPane* pane, AFX_DOCK_METHOD method) {
    if (!pane) return;
    CRect rect = PaneRect(pane);
    int lead = Lead(rect);
    if (method == dockByMouse) {
        POINT cursor{};
        ::GetCursorPos(&cursor);
        if (m_pParentDockBar) ::ScreenToClient(m_pParentDockBar->m_hWnd, &cursor);
        lead = IsHorizontal() ? cursor.x : cursor.y;
    }
    const CPoint corner = IsHorizontal() ? CPoint(lead, m_nRowOffset) : CPoint(m_nRowOffset, lead);
    AttachPane(pane, CRect(corner, rect.Size()), placeFlags | SWP_NOSIZE);
}

void CDockingPanesRow::OnInsertPane(CPane* pane) {
    if (!pane) return;
    const CRect rect = WindowRect(pane);
    Position pos = m_lstControlBars.GetHeadPosition();
    while (pos != nullptr) {
        Position current = pos;
        auto* neighbor = AsPane(m_lstControlBars.GetNext(pos));
        if (!IsBefore(rect, neighbor)) continue;
        m_lstControlBars.InsertBefore(current, pane);
        pos = current;
        break;
    }
    if (pos == nullptr) m_lstControlBars.AddTail(pane);

    UpdateVisibleState(TRUE);
    const int size = Across(rect);
    if (size > m_nRowHeight) ResizeRow(*this, size + m_nExtraSpace);
    ArrangePanes(pane);
}

void CDockingPanesRow::RemovePane(CPane* pane) {
    Position pos = pane ? m_lstControlBars.Find(pane) : nullptr;
    if (pos == nullptr) return;
    HDWP positions = nullptr;
    pane->StretchPaneDeferWndPos(longestStretch, positions);
    pos = m_lstControlBars.Find(pane);
    if (pos != nullptr) m_lstControlBars.RemoveAt(pos);
    pane->m_pDockBarRow = nullptr;
    if (m_lstControlBars.IsEmpty()) {
        if (m_pParentDockBar) impl__RemoveRow_CDockSite__QEAAXPEAVCDockingPanesRow___Z(m_pParentDockBar, this);
        return;   // the row is gone
    }
    FixupVirtualRects(true, nullptr);
    ExpandStretchedPanes();
    UpdateVisibleState(FALSE);
    const int size = GetMaxPaneSize(FALSE);
    if (size < m_nRowHeight) ResizeRow(*this, size);
}

BOOL CDockingPanesRow::ReplacePane(CPane* pane, CPane* replacement) {
    Position pos = pane && replacement ? m_lstControlBars.Find(pane) : nullptr;
    if (pos == nullptr) return FALSE;
    m_lstControlBars.SetAt(pos, replacement);
    return TRUE;
}

// Visibility

void CDockingPanesRow::UpdateVisibleState(BOOL delay) {
    const auto panes = Panes();
    const BOOL visible = std::any_of(panes.begin(), panes.end(), [](CPane* pane) {
        return pane->m_hWnd && (pane->GetStyle() & WS_VISIBLE);
    });
    if (!visible != !m_bVisible) ShowDockSiteRow(visible, delay);
}

void CDockingPanesRow::ShowDockSiteRow(BOOL show, BOOL delay) {
    m_bVisible = show;
    if (m_pParentDockBar)
        impl__ShowRow_CDockSite__QEAAXPEAVCDockingPanesRow__HH_Z(m_pParentDockBar, this, show, !delay);
}

BOOL CDockingPanesRow::ShowPane(CPane* pane, BOOL show, BOOL delay) {
    if (!pane) return FALSE;
    if (pane->m_hWnd) ::ShowWindow(pane->m_hWnd, show ? SW_SHOWNA : SW_HIDE);
    UpdateVisibleState(delay);
    if (!show) {
        ExpandStretchedPanes();
    } else if (!delay) {
        pane->AdjustLayout();
        ArrangePanes(pane);
    }
    if (!delay) {
        CRect area;
        GetClientRect(area);
        if (m_pParentDockBar) m_pParentDockBar->RepositionPanes(area);
        RepositionPanes(area, static_cast<UINT>(-1), FALSE, 0);
    }
    return TRUE;
}

void CDockingPanesRow::RedrawAll() {
    for (auto* pane : Panes())
        if (pane->m_hWnd) ::InvalidateRect(pane->m_hWnd, nullptr, TRUE);
}

int CDockingPanesRow::Resize(int offset) {
    m_nRowHeight += offset;
    for (auto* pane : Panes()) pane->RecalcLayout();
    return offset;
}

void CDockingPanesRow::Move(int offset) {
    m_nRowOffset += offset;
    for (auto* pane : Panes()) impl__MoveByAlignment_CPane__QEAAHKH_Z(pane, m_dwRowAlignment, offset);
}

// Moving single bars

void CDockingPanesRow::PlacePane(CPane* pane, const CRect& rect, HDWP& positions) {
    positions = static_cast<HDWP>(pane->SetWindowPos(nullptr, rect.left, rect.top, rect.Width(), rect.Height(),
        placeFlags, positions));
}

void CDockingPanesRow::MovePane(CPane* pane, int absoluteOffset, HDWP& positions) {
    if (!pane) return;
    CRect rect = PaneRect(pane);
    rect.OffsetRect(Along(absoluteOffset - Lead(rect)));
    PlacePane(pane, rect, positions);
}

void CDockingPanesRow::MovePane(CPane* pane, int offset, bool forward, HDWP& positions) {
    if (!pane) return;
    CRect rect = PaneRect(pane);
    rect.OffsetRect(Along(forward ? offset : -offset));
    PlacePane(pane, rect, positions);
}

void CDockingPanesRow::MovePane(CPane* pane, const CRect& screen, HDWP& positions) {
    if (!pane) return;
    CRect target = screen;
    ScreenToClient(target);
    MoveAlong(pane, target, positions);
}

// The bar gets the ends of the rectangle and stays where it is across the row.
void CDockingPanesRow::MoveAlong(CPane* pane, const CRect& target, HDWP& positions) {
    CRect rect = PaneRect(pane);
    if (Lead(rect) == Lead(target) && Trail(rect) == Trail(target)) return;
    if (IsHorizontal()) {
        rect.left = target.left;
        rect.right = target.right;
    } else {
        rect.top = target.top;
        rect.bottom = target.bottom;
    }
    PlacePane(pane, rect, positions);
}

void CDockingPanesRow::OffsetFromRect(const CRect& rect, CPoint& offset, bool forward) const {
    const int length = forward ? Length(rect) : -Length(rect);
    (IsHorizontal() ? offset.x : offset.y) = length;
}

// The bars on the way can move together until they reach the end of the row.
BOOL CDockingPanesRow::IsEnoughSpaceToMove(CPane* pane, bool forward, int& allowed) {
    if (!pane) return FALSE;
    CRect row;
    GetWindowRect(row);
    const CRect rect = WindowRect(pane);
    int space = forward ? Trail(row) - Trail(rect) : Lead(rect) - Lead(row);
    for (auto* other : Panes()) {
        if (!Counts(other) || other == pane) continue;
        if (IsBefore(rect, other) == forward) space -= Length(WindowRect(other));
    }
    allowed = forward ? space : -space;
    return space > 0;
}

// Drags a bar along the row. The bars that it meets make room.
void CDockingPanesRow::MovePane(CPane* pane, CPoint offset, BOOL swap, HDWP& positions) {
    if (!pane) return;
    int distance = IsHorizontal() ? offset.x : offset.y;
    const bool forward = distance >= 0;
    int allowed = 0;
    if (!IsEnoughSpaceToMove(pane, forward, allowed)) return;
    distance = forward ? (std::min)(distance, allowed) : (std::max)(distance, allowed);
    CRect target = WindowRect(pane);
    target.OffsetRect(Along(distance));
    if (GetVisibleCount() > 1) CheckPanes(target, pane, forward, Along(distance), swap, positions);
    ScreenToClient(target);
    PlacePane(pane, target, positions);
    ArrangePanes(pane);
}

BOOL CDockingPanesRow::CheckPanes(const CRect& target, CPane* pane, bool forward, CPoint offset, BOOL swap,
                                  HDWP& positions) {
    bool behind = true;   // bars before the moving one
    for (auto* other : Panes()) {
        if (other == pane) {
            behind = false;
            continue;
        }
        RECT common;
        const CRect rect = WindowRect(other);
        if (!Counts(other) || !::IntersectRect(&common, target, rect)) continue;
        if (swap && behind == forward) {
            // The moving bar has passed this one, which goes to its other side.
            CRect moved = target;
            ScreenToClient(moved);
            MovePane(other, behind ? Lead(moved) - Length(rect) : Trail(moved), positions);
            m_lstControlBars.RemoveAt(m_lstControlBars.Find(other));
            const Position pos = m_lstControlBars.Find(pane);
            if (behind) m_lstControlBars.InsertBefore(pos, other);
            else m_lstControlBars.InsertAfter(pos, other);
            ResolveIntersection(other, !forward, positions);
            return TRUE;
        }
        CPoint away(0, 0);
        OffsetFromRect(CRect(common), away, forward);
        MovePane(other, std::abs(IsHorizontal() ? away.x : away.y), forward, positions);
        ResolveIntersection(other, forward, positions);
        break;
    }
    MoveTrailingPanes(m_lstControlBars.Find(pane), offset, forward, pane, positions);
    return TRUE;
}

// Bars behind the moving one that had to leave their place follow it.
void CDockingPanesRow::MoveTrailingPanes(Position start, CPoint offset, bool forward, CPane* skip, HDWP& positions) {
    const int step = std::abs(IsHorizontal() ? offset.x : offset.y);
    while (start != nullptr) {
        auto* pane = AsPane(forward ? m_lstControlBars.GetPrev(start) : m_lstControlBars.GetNext(start));
        if (pane == skip || !Counts(pane)) continue;
        const int home = Lead(pane->m_rectVirtual), current = Lead(PaneRect(pane));
        if (home == current) continue;
        int distance = step;
        if ((home > current) == forward) distance = (std::min)(distance, std::abs(home - current));
        MovePane(pane, distance, forward, positions);
        ResolveIntersection(pane, !forward, positions);
    }
}

// Pushes the following bars out of the way.
void CDockingPanesRow::ResolveIntersection(CPane* pane, bool forward, HDWP& positions) {
    Position pos = pane ? m_lstControlBars.Find(pane) : nullptr;
    if (pos == nullptr) return;
    CRect limit;
    bool first = true;
    while (pos != nullptr) {
        auto* next = AsPane(forward ? m_lstControlBars.GetNext(pos) : m_lstControlBars.GetPrev(pos));
        if (!Counts(next)) continue;
        if (!first) {
            const CRect rect = WindowRect(next);
            const int overlap = forward ? Trail(limit) - Lead(rect) : Trail(rect) - Lead(limit);
            if (overlap > 0) MovePane(next, overlap, forward, positions);
        }
        first = false;
        limit = WindowRect(next);
    }
}

int CDockingPanesRow::GetOutOfBoundsOffset(CPane* pane, BOOL leftTop) const {
    if (!pane) return 0;
    CRect row;
    GetWindowRect(row);
    const CRect rect = WindowRect(pane);
    return leftTop ? Lead(row) - Lead(rect) : Trail(rect) - Trail(row);
}

// Moves a bar and those that touch the new place of their neighbor.
void CDockingPanesRow::ShiftPanes(CPane* pane, int offset, BOOL forward) {
    Position pos = pane ? m_lstControlBars.Find(pane) : nullptr;
    if (pos == nullptr) return;
    HDWP positions = nullptr;
    int edge = 0;
    bool first = true;
    while (pos != nullptr) {
        auto* next = AsPane(forward ? m_lstControlBars.GetNext(pos) : m_lstControlBars.GetPrev(pos));
        if (!Counts(next)) continue;
        const CRect rect = PaneRect(next);
        if (first) edge = (forward ? Lead(rect) : Trail(rect)) + offset;
        first = false;
        const int distance = forward ? edge - Lead(rect) : Trail(rect) - edge;
        if (distance <= 0) break;
        MovePane(next, distance, forward != FALSE, positions);
        edge += forward ? Length(rect) : -Length(rect);
    }
}

// The bars at the end lose their length when the row is too short.
void CDockingPanesRow::ShrinkFromEnd(int excessLength) {
    HDWP positions = nullptr;
    auto panes = Panes();
    std::reverse(panes.begin(), panes.end());
    for (auto* pane : panes) {
        if (!Counts(pane)) continue;
        excessLength -= pane->StretchPaneDeferWndPos(excessLength, positions);
        if (!excessLength) break;
        MovePane(pane, std::abs(excessLength), false, positions);
    }
}

void CDockingPanesRow::ArrangePanes(CPane* initial) {
    HDWP positions = nullptr;
    const int available = GetAvailableLength(FALSE);
    if (!initial) initial = FindFirstVisiblePane(TRUE);
    if (!initial) return;
    ResolveIntersection(initial, false, positions);
    ResolveIntersection(initial, true, positions);

    auto* first = FindFirstVisiblePane(TRUE);
    if (const int excess = GetOutOfBoundsOffset(first, TRUE); excess > 0) ShiftPanes(first, excess, TRUE);
    auto* last = FindFirstVisiblePane(FALSE);
    const int excess = GetOutOfBoundsOffset(last, FALSE) + (std::min)(available, 0);
    if (excess > 0) ShiftPanes(last, -excess, FALSE);
    if (available < 0) ShrinkFromEnd(available);
}

void CDockingPanesRow::ArrangePanes(int margin, int spacing) {
    HDWP positions = nullptr;
    int offset = margin;
    for (auto* pane : Panes()) {
        if (!Counts(pane)) continue;
        MovePane(pane, offset, positions);
        offset += Length(PaneRect(pane)) + spacing;
    }
}

void openmfc::detail::mfccore::ConfigureAutoHideRow(void* row, int extraSpace, BOOL trailingEdge) {
    static_cast<CDockingPanesRow*>(row)->SetExtra(extraSpace, trailingEdge);
}

void openmfc::detail::mfccore::ArrangeAutoHideRow(void* row, int offset) {
    auto* data = impl__afxGlobalData__3UAFX_GLOBAL_DATA__A;
    if (BOOL& initialized = *reinterpret_cast<BOOL*>(data); !initialized) {
        impl__Initialize_AFX_GLOBAL_DATA__QEAAXXZ(data);
        initialized = TRUE;
    }
    constexpr size_t autoHideToolBarSpacing = 660;   // AFX_GLOBAL_DATA::m_nAutoHideToolBarSpacing
    constexpr size_t autoHideToolBarMargin = 664;    // AFX_GLOBAL_DATA::m_nAutoHideToolBarMargin
    const auto member = [data](size_t offset) { return *reinterpret_cast<const int*>(data + offset); };
    static_cast<CDockingPanesRow*>(row)->ArrangePanes(offset + member(autoHideToolBarMargin), member(autoHideToolBarSpacing));
}

void CDockingPanesRow::ExpandStretchedPanes() {
    HDWP positions = nullptr;
    int available = GetAvailableLength(FALSE);
    for (auto* pane : Panes()) {
        if (!Counts(pane) || !available) continue;
        available -= pane->StretchPaneDeferWndPos(available, positions);
        if (available <= 0) break;   // only the first bar gives length away
    }
    ArrangePanes(static_cast<CPane*>(nullptr));
}

void CDockingPanesRow::AdjustPaneToRowArea(CPane* pane, const CRect& screenRow, HDWP& positions) {
    if (!pane) return;
    if (const int excess = Lead(screenRow) - Lead(WindowRect(pane)); excess > 0)
        MovePane(pane, Along(excess), FALSE, positions);
    if (const int excess = Trail(WindowRect(pane)) - Trail(screenRow); excess > 0)
        MovePane(pane, Along(-excess), FALSE, positions);
}

void CDockingPanesRow::FixupVirtualRects(bool moveBack, CPane* exclude) {
    HDWP positions = nullptr;
    for (auto* pane : Panes()) {
        if (pane == exclude || !Counts(pane)) continue;
        if (!moveBack) impl__UpdateVirtualRect_CPane__QEAAXXZ(pane);
        else MoveAlong(pane, pane->m_rectVirtual, positions);
    }
}

void CDockingPanesRow::MoveTowardsVirtualRects(int step) {
    HDWP positions = nullptr;
    for (auto* pane : Panes()) {
        if (!Counts(pane)) continue;
        const int distance = Lead(pane->m_rectVirtual) - Lead(PaneRect(pane));
        int allowed = 0;
        if (!distance || !IsEnoughSpaceToMove(pane, distance > 0, allowed)) continue;
        MovePane(pane, (std::min)({std::abs(distance), std::abs(step), std::abs(allowed)}), distance > 0, positions);
    }
}

// The dock site is going to have the given area in its own coordinates. The
// side is a WMSZ_ value for the edge of the site that moves.
void CDockingPanesRow::RepositionPanes(CRect& area, UINT side, BOOL expand, int offset) {
    if (!GetVisibleCount()) return;
    HDWP positions = nullptr;
    CRect row;
    GetWindowRect(row);
    if (IsExclusiveRow()) {
        AsPane(m_lstControlBars.GetHead())->SetWindowPos(nullptr, row.left, row.top,
            IsHorizontal() ? area.Width() : row.Width(), IsHorizontal() ? row.Height() : area.Height(),
            placeFlags | SWP_NOMOVE, nullptr);
        return;
    }

    CRect screen = area;
    if (m_pParentDockBar && m_pParentDockBar->m_hWnd) m_pParentDockBar->ClientToScreen(screen);
    const int growth = Length(area) - Length(row);
    const int available = GetAvailableLength(TRUE);
    int excess = available < 0 ? growth : available - std::abs(growth);
    if (!expand && (available < 0 || excess < 0)) {
        if (available >= 0 && growth > 0) excess = -excess;
        // The gaps between the bars go first.
        auto* last = FindFirstVisiblePane(FALSE);
        int gaps = 0;
        IsEnoughSpaceToMove(last, false, gaps);
        const int distance = (std::min)(available - GetOutOfBoundsOffset(last, FALSE), -gaps);
        if (growth < 0 && distance > 0) ShiftPanes(last, -distance, FALSE);
        ShrinkFromEnd(excess);
        return;
    }
    if (available < 0) {
        int moved = 0;
        bool first = true;
        for (auto* pane : Panes()) {
            if (!Counts(pane)) continue;
            if (moved) MovePane(pane, std::abs(moved), moved > 0, positions);
            if (first || excess > 0) {
                const int change = pane->StretchPaneDeferWndPos(excess, positions);
                excess -= change;
                moved += change;
            }
            first = false;
        }
    }
    AdjustPaneToRowArea(FindFirstVisiblePane(TRUE), screen, positions);
    AdjustPaneToRowArea(FindFirstVisiblePane(FALSE), screen, positions);

    const bool alongRow = IsHorizontal() ? side == WMSZ_LEFT || side == WMSZ_RIGHT : side == WMSZ_TOP || side == WMSZ_BOTTOM;
    if (expand && side != static_cast<UINT>(-1) && GetAvailableLength(TRUE) >= 0 && alongRow) MoveTowardsVirtualRects(offset);
}

// Transactions

void CDockingPanesRow::BeginTrans() {
    for (auto* pane : Panes())
        if (Counts(pane)) pane->m_rectBar = WindowRect(pane);
}

void CDockingPanesRow::CommitTrans() {
    HDWP positions = nullptr;
    for (auto* pane : Panes()) {
        if (!Counts(pane)) continue;
        CRect rect = pane->m_rectBar;
        ScreenToClient(rect);
        if (!Same(rect, PaneRect(pane))) PlacePane(pane, rect, positions);
    }
}

int CDockingPanesRow::GetAvailableLengthRect() const {
    CRect row;
    GetWindowRect(row);
    int length = Length(row);
    for (auto* pane : Panes())
        if (Counts(pane)) length -= Length(pane->m_rectBar);
    return length;
}

int CDockingPanesRow::StretchPaneRect(CPane* pane, int size) {
    if (!pane) return 0;
    const BOOL horizontal = pane->IsHorizontal();
    const int longer = pane->GetAvailableExpandSize(), shorter = pane->GetAvailableStretchSize();
    size = size > 0 ? (std::min)(size, longer) : (std::max)(size, -shorter);
    (horizontal ? pane->m_rectBar.right : pane->m_rectBar.bottom) += size;
    return size;
}

void CDockingPanesRow::MovePaneRect(CPane* pane, int offset, bool forward) {
    if (pane) pane->m_rectBar.OffsetRect(Along(forward ? offset : -offset));
}

void CDockingPanesRow::ResolveIntersectionRect(CPane* pane, bool forward) {
    Position pos = pane ? m_lstControlBars.Find(pane) : nullptr;
    if (pos == nullptr) return;
    const CPane* previous = nullptr;
    while (pos != nullptr) {
        auto* next = AsPane(forward ? m_lstControlBars.GetNext(pos) : m_lstControlBars.GetPrev(pos));
        if (!Counts(next)) continue;
        if (previous) {
            const CRect &limit = previous->m_rectBar, &rect = next->m_rectBar;
            const int overlap = forward ? Trail(limit) - Lead(rect) : Trail(rect) - Lead(limit);
            if (overlap > 0) MovePaneRect(next, overlap, forward);
        }
        previous = next;
    }
}

int CDockingPanesRow::GetOutOfBoundsOffsetRect(CPane* pane, BOOL leftTop) const {
    if (!pane) return 0;
    CRect row;
    GetWindowRect(row);
    return leftTop ? Lead(row) - Lead(pane->m_rectBar) : Trail(pane->m_rectBar) - Trail(row);
}

void CDockingPanesRow::ShiftPanesRect(CPane* pane, int offset, BOOL forward) {
    Position pos = pane ? m_lstControlBars.Find(pane) : nullptr;
    if (pos == nullptr) return;
    int edge = 0;
    bool first = true;
    while (pos != nullptr) {
        auto* next = AsPane(forward ? m_lstControlBars.GetNext(pos) : m_lstControlBars.GetPrev(pos));
        if (!Counts(next)) continue;
        if (first) edge = (forward ? Lead(next->m_rectBar) : Trail(next->m_rectBar)) + offset;
        first = false;
        const int distance = forward ? edge - Lead(next->m_rectBar) : Trail(next->m_rectBar) - edge;
        if (distance <= 0) break;
        MovePaneRect(next, distance, forward != FALSE);
        edge += forward ? Length(next->m_rectBar) : -Length(next->m_rectBar);
    }
}

void CDockingPanesRow::ArrangePanesRect(CPane* initial) {
    HDWP positions = nullptr;
    int available = GetAvailableLengthRect();
    if (!initial) initial = FindFirstVisiblePane(TRUE);
    if (!initial) return;
    ResolveIntersectionRect(initial, false);
    ResolveIntersectionRect(initial, true);

    auto* first = FindFirstVisiblePane(TRUE);
    if (const int excess = GetOutOfBoundsOffsetRect(first, TRUE); excess > 0) ShiftPanesRect(first, excess, TRUE);
    auto* last = FindFirstVisiblePane(FALSE);
    const int excess = GetOutOfBoundsOffsetRect(last, FALSE) + (std::min)(available, 0);
    if (excess > 0) ShiftPanesRect(last, -excess, FALSE);
    if (available >= 0) return;
    auto panes = Panes();
    std::reverse(panes.begin(), panes.end());
    for (auto* pane : panes) {
        if (!Counts(pane)) continue;
        available -= pane->StretchPaneDeferWndPos(available, positions);
        if (!available) break;
        MovePaneRect(pane, std::abs(available), false);
    }
}

void CDockingPanesRow::ExpandStretchedPanesRect() {
    BeginTrans();
    int available = GetAvailableLengthRect();
    for (auto* pane : Panes()) {
        if (!Counts(pane) || !available) continue;
        available -= StretchPaneRect(pane, available);
        if (available <= 0) break;
    }
    ArrangePanesRect(nullptr);
    CommitTrans();
}

namespace {
CDockingPanesRow* Row(void* object) { return static_cast<CDockingPanesRow*>(object); }
const CDockingPanesRow* Row(const void* object) { return static_cast<const CDockingPanesRow*>(object); }
CPoint Unpack(long long point) { return CPoint(static_cast<int>(point), static_cast<int>(point >> 32)); }

CObList::POSITION Position(void* value) {
    static_assert(sizeof(CObList::POSITION) == sizeof(void*));
    CObList::POSITION position;
    std::memcpy(static_cast<void*>(&position), &value, sizeof(value));
    return position;
}
}

// Symbol: ?AddPane@CDockingPanesRow@@UEAAXPEAVCPane@@W4AFX_DOCK_METHOD@@PEBUtagRECT@@H@Z
extern "C" void MS_ABI impl__AddPane_CDockingPanesRow__UEAAXPEAVCPane__W4AFX_DOCK_METHOD__PEBUtagRECT__H_Z(
    void* pThis, CPane* pPane, int dockMethod, const RECT* pRect, int bAddLast) {
    Row(pThis)->CDockingPanesRow::AddPane(pPane, static_cast<AFX_DOCK_METHOD>(dockMethod), pRect, bAddLast);
}

// Symbol: ?AddPaneFromRow@CDockingPanesRow@@UEAAXPEAVCPane@@W4AFX_DOCK_METHOD@@@Z
extern "C" void MS_ABI impl__AddPaneFromRow_CDockingPanesRow__UEAAXPEAVCPane__W4AFX_DOCK_METHOD___Z(
    void* pThis, CPane* pBar, int dockMethod) {
    Row(pThis)->CDockingPanesRow::AddPaneFromRow(pBar, static_cast<AFX_DOCK_METHOD>(dockMethod));
}

// Symbol: ?AdjustPaneToRowArea@CDockingPanesRow@@IEAAXPEAVCPane@@AEBVCRect@@AEAPEAX@Z
extern "C" void MS_ABI impl__AdjustPaneToRowArea_CDockingPanesRow__IEAAXPEAVCPane__AEBVCRect__AEAPEAX_Z(void* pThis, CPane* pPane, const CRect* pRectRow, void** phdwp) {
    Row(pThis)->AdjustPaneToRowArea(pPane, *pRectRow, *phdwp);
}

// Symbol: ?ArrangePanes@CDockingPanesRow@@UEAAXHH@Z
extern "C" void MS_ABI impl__ArrangePanes_CDockingPanesRow__UEAAXHH_Z(
    void* pThis, int nMargin, int nSpacing) {
    Row(pThis)->CDockingPanesRow::ArrangePanes(nMargin, nSpacing);
}

// Symbol: ?ArrangePanes@CDockingPanesRow@@UEAAXPEAVCPane@@@Z
extern "C" void MS_ABI impl__ArrangePanes_CDockingPanesRow__UEAAXPEAVCPane___Z(void* pThis, CPane* pInitialBar) {
    Row(pThis)->CDockingPanesRow::ArrangePanes(pInitialBar);
}

// Symbol: ?ArrangePanesRect@CDockingPanesRow@@IEAAXPEAVCPane@@@Z
extern "C" void MS_ABI impl__ArrangePanesRect_CDockingPanesRow__IEAAXPEAVCPane___Z(void* pThis, CPane* pInitialBar) {
    Row(pThis)->ArrangePanesRect(pInitialBar);
}

// Symbol: ?BeginTrans@CDockingPanesRow@@IEAAXXZ
extern "C" void MS_ABI impl__BeginTrans_CDockingPanesRow__IEAAXXZ(void* pThis) {
    Row(pThis)->BeginTrans();
}

// Symbol: ?CalcFixedLayout@CDockingPanesRow@@UEAA?AVCSize@@HH@Z
extern "C" CSize* MS_ABI impl__CalcFixedLayout_CDockingPanesRow__UEAA_AVCSize__HH_Z(
    void* pThis, CSize* pRet, int bStretch, int bHorz) {
    return ::new (pRet) CSize(Row(pThis)->CDockingPanesRow::CalcFixedLayout(bStretch, bHorz));
}

// Symbol: ?CalcLastPaneOffset@CDockingPanesRow@@IEAAHXZ
extern "C" int MS_ABI impl__CalcLastPaneOffset_CDockingPanesRow__IEAAHXZ(void* pThis) {
    return Row(pThis)->CalcLastPaneOffset();
}

// Symbol: ?CheckPanes@CDockingPanesRow@@IEAAHAEAVCRect@@PEAVCPane@@_NVCPoint@@HAEAPEAX@Z
extern "C" int MS_ABI impl__CheckPanes_CDockingPanesRow__IEAAHAEAVCRect__PEAVCPane___NVCPoint__HAEAPEAX_Z(void* pThis, CRect* pRect, CPane* pBar, bool bForward, long long ptOffset, int bSwap, void** phdwp) {
    return Row(pThis)->CheckPanes(*pRect, pBar, bForward, Unpack(ptOffset), bSwap, *phdwp);
}

// Symbol: ?CommitTrans@CDockingPanesRow@@IEAAXXZ
extern "C" void MS_ABI impl__CommitTrans_CDockingPanesRow__IEAAXXZ(void* pThis) {
    Row(pThis)->CommitTrans();
}

// Symbol: ?ExpandStretchedPanes@CDockingPanesRow@@QEAAXXZ
extern "C" void MS_ABI impl__ExpandStretchedPanes_CDockingPanesRow__QEAAXXZ(void* pThis) {
    Row(pThis)->ExpandStretchedPanes();
}

// Symbol: ?ExpandStretchedPanesRect@CDockingPanesRow@@QEAAXXZ
extern "C" void MS_ABI impl__ExpandStretchedPanesRect_CDockingPanesRow__QEAAXXZ(void* pThis) {
    Row(pThis)->ExpandStretchedPanesRect();
}

// Symbol: ?FindFirstVisiblePane@CDockingPanesRow@@IEAAPEAVCPane@@H@Z
extern "C" CPane* MS_ABI impl__FindFirstVisiblePane_CDockingPanesRow__IEAAPEAVCPane__H_Z(
    void* pThis, int bForward) {
    return Row(pThis)->FindFirstVisiblePane(bForward);
}

// Symbol: ?FixupVirtualRects@CDockingPanesRow@@QEAAX_NPEAVCPane@@@Z
extern "C" void MS_ABI impl__FixupVirtualRects_CDockingPanesRow__QEAAX_NPEAVCPane___Z(
    void* pThis, bool bMoveBackToVirtualRect, CPane* pBarToExclude) {
    Row(pThis)->FixupVirtualRects(bMoveBackToVirtualRect, pBarToExclude);
}

// Symbol: ?GetAvailableLength@CDockingPanesRow@@UEBAHH@Z
extern "C" int MS_ABI impl__GetAvailableLength_CDockingPanesRow__UEBAHH_Z(
    const void* pThis, int bUseVirtualRect) {
    return Row(pThis)->CDockingPanesRow::GetAvailableLength(bUseVirtualRect);
}

// Symbol: ?GetAvailableLengthRect@CDockingPanesRow@@IEAAHXZ
extern "C" int MS_ABI impl__GetAvailableLengthRect_CDockingPanesRow__IEAAHXZ(void* pThis) {
    return Row(pThis)->GetAvailableLengthRect();
}

// Symbol: ?GetAvailableSpace@CDockingPanesRow@@UEAAXAEAVCRect@@@Z
extern "C" void MS_ABI impl__GetAvailableSpace_CDockingPanesRow__UEAAXAEAVCRect___Z(
    void* pThis, CRect* pRect) {
    Row(pThis)->CDockingPanesRow::GetAvailableSpace(*pRect);
}

// Symbol: ?GetClientRect@CDockingPanesRow@@QEBAXAEAVCRect@@@Z
extern "C" void MS_ABI impl__GetClientRect_CDockingPanesRow__QEBAXAEAVCRect___Z(
    const void* pThis, CRect* pRect) {
    Row(pThis)->GetClientRect(*pRect);
}

// Symbol: ?GetGroupFromPane@CDockingPanesRow@@QEAAXPEAVCPane@@AEAVCObList@@@Z
extern "C" void MS_ABI impl__GetGroupFromPane_CDockingPanesRow__QEAAXPEAVCPane__AEAVCObList___Z(
    void* pThis, CPane* pBar, CObList* pList) {
    Row(pThis)->GetGroupFromPane(pBar, *pList);
}

// Symbol: ?GetMaxPaneSize@CDockingPanesRow@@QEBAHH@Z
extern "C" int MS_ABI impl__GetMaxPaneSize_CDockingPanesRow__QEBAHH_Z(
    const void* pThis, int bSkipHiddenBars) {
    return Row(pThis)->GetMaxPaneSize(bSkipHiddenBars);
}

// Symbol: ?GetOutOfBoundsOffset@CDockingPanesRow@@AEAAHPEAVCPane@@H@Z
extern "C" int MS_ABI impl__GetOutOfBoundsOffset_CDockingPanesRow__AEAAHPEAVCPane__H_Z(
    void* pThis, CPane* pBar, int bLeftTopBound) {
    return Row(pThis)->GetOutOfBoundsOffset(pBar, bLeftTopBound);
}

// Symbol: ?GetOutOfBoundsOffsetRect@CDockingPanesRow@@IEAAHPEAVCPane@@H@Z
extern "C" int MS_ABI impl__GetOutOfBoundsOffsetRect_CDockingPanesRow__IEAAHPEAVCPane__H_Z(
    void* pThis, CPane* pBar, int bLeftTopBound) {
    return Row(pThis)->GetOutOfBoundsOffsetRect(pBar, bLeftTopBound);
}

// Symbol: ?GetVisibleCount@CDockingPanesRow@@UEAAHXZ
extern "C" int MS_ABI impl__GetVisibleCount_CDockingPanesRow__UEAAHXZ(void* pThis) {
    return Row(pThis)->CDockingPanesRow::GetVisibleCount();
}

// Symbol: ?GetWindowRect@CDockingPanesRow@@QEBAXAEAVCRect@@@Z
extern "C" void MS_ABI impl__GetWindowRect_CDockingPanesRow__QEBAXAEAVCRect___Z(
    const void* pThis, CRect* pRect) {
    Row(pThis)->GetWindowRect(*pRect);
}

// Symbol: ?IsEnoughSpaceToMove@CDockingPanesRow@@AEAAHPEAVCPane@@_NAEAH@Z
extern "C" int MS_ABI impl__IsEnoughSpaceToMove_CDockingPanesRow__AEAAHPEAVCPane___NAEAH_Z(
    void* pThis, CPane* pControlBar, bool bForward, int* pnAllowedOffset) {
    return Row(pThis)->IsEnoughSpaceToMove(pControlBar, bForward, *pnAllowedOffset);
}

// Symbol: ?IsExclusiveRow@CDockingPanesRow@@UEBAHXZ
extern "C" int MS_ABI impl__IsExclusiveRow_CDockingPanesRow__UEBAHXZ(const void* pThis) {
    return Row(pThis)->CDockingPanesRow::IsExclusiveRow();
}

// Symbol: ?Move@CDockingPanesRow@@UEAAXH@Z
extern "C" void MS_ABI impl__Move_CDockingPanesRow__UEAAXH_Z(void* pThis, int nOffset) {
    Row(pThis)->CDockingPanesRow::Move(nOffset);
}

// Symbol: ?MovePane@CDockingPanesRow@@QEAAXPEAVCPane@@H_NAEAPEAX@Z
extern "C" void MS_ABI impl__MovePane_CDockingPanesRow__QEAAXPEAVCPane__H_NAEAPEAX_Z(
    void* pThis, CPane* pBar, int nOffset, bool bForward, void** phdwp) {
    Row(pThis)->MovePane(pBar, nOffset, bForward, *phdwp);
}

// Symbol: ?MovePane@CDockingPanesRow@@QEAAXPEAVCPane@@HAEAPEAX@Z
extern "C" void MS_ABI impl__MovePane_CDockingPanesRow__QEAAXPEAVCPane__HAEAPEAX_Z(
    void* pThis, CPane* pBar, int nAbsoluteOffset, void** phdwp) {
    Row(pThis)->MovePane(pBar, nAbsoluteOffset, *phdwp);
}

// Symbol: ?MovePane@CDockingPanesRow@@QEAAXPEAVCPane@@VCPoint@@HAEAPEAX@Z
extern "C" void MS_ABI impl__MovePane_CDockingPanesRow__QEAAXPEAVCPane__VCPoint__HAEAPEAX_Z(void* pThis, CPane* pBar, long long ptOffset, int bSwap, void** phdwp) {
    Row(pThis)->MovePane(pBar, Unpack(ptOffset), bSwap, *phdwp);
}

// Symbol: ?MovePane@CDockingPanesRow@@QEAAXPEAVCPane@@VCRect@@AEAPEAX@Z
extern "C" void MS_ABI impl__MovePane_CDockingPanesRow__QEAAXPEAVCPane__VCRect__AEAPEAX_Z(
    void* pThis, CPane* pBar, const CRect* pRectTarget, void** phdwp) {
    Row(pThis)->MovePane(pBar, *pRectTarget, *phdwp);
}

// Symbol: ?MovePaneRect@CDockingPanesRow@@IEAAXPEAVCPane@@H_N@Z
extern "C" void MS_ABI impl__MovePaneRect_CDockingPanesRow__IEAAXPEAVCPane__H_N_Z(
    void* pThis, CPane* pBar, int nOffset, bool bForward) {
    Row(pThis)->MovePaneRect(pBar, nOffset, bForward);
}

// Symbol: ?MoveTrailingPanes@CDockingPanesRow@@AEAAXPEAU__POSITION@@VCPoint@@_NPEAVCPane@@AEAPEAX@Z
extern "C" void MS_ABI impl__MoveTrailingPanes_CDockingPanesRow__AEAAXPEAU__POSITION__VCPoint___NPEAVCPane__AEAPEAX_Z(void* pThis, void* pos, long long ptOffset, bool bForward, CPane* pBarToExclude, void** phdwp) {
    Row(pThis)->MoveTrailingPanes(Position(pos), Unpack(ptOffset), bForward, pBarToExclude, *phdwp);
}

// Symbol: ?OffsetFromRect@CDockingPanesRow@@AEAAXAEBVCRect@@AEAVCPoint@@_N@Z
extern "C" void MS_ABI impl__OffsetFromRect_CDockingPanesRow__AEAAXAEBVCRect__AEAVCPoint___N_Z(
    void* pThis, const CRect* pRect, CPoint* pPoint, bool bForward) {
    Row(pThis)->OffsetFromRect(*pRect, *pPoint, bForward);
}

// Symbol: ?OnInsertPane@CDockingPanesRow@@MEAAXPEAVCPane@@@Z
extern "C" void MS_ABI impl__OnInsertPane_CDockingPanesRow__MEAAXPEAVCPane___Z(
    void* pThis, CPane* pControlBar) {
    Row(pThis)->CDockingPanesRow::OnInsertPane(pControlBar);
}

// Symbol: ?OnResizePane@CDockingPanesRow@@UEAAXPEAVCBasePane@@@Z
extern "C" void MS_ABI impl__OnResizePane_CDockingPanesRow__UEAAXPEAVCBasePane___Z(void* pThis, CBasePane* pPane) {
    Row(pThis)->CDockingPanesRow::OnResizePane(pPane);
}

// Symbol: ?RedrawAll@CDockingPanesRow@@QEAAXXZ
extern "C" void MS_ABI impl__RedrawAll_CDockingPanesRow__QEAAXXZ(void* pThis) {
    Row(pThis)->RedrawAll();
}

// Symbol: ?RemovePane@CDockingPanesRow@@UEAAXPEAVCPane@@@Z
extern "C" void MS_ABI impl__RemovePane_CDockingPanesRow__UEAAXPEAVCPane___Z(
    void* pThis, CPane* pControlBar) {
    Row(pThis)->CDockingPanesRow::RemovePane(pControlBar);
}

// Symbol: ?ReplacePane@CDockingPanesRow@@UEAAHPEAVCPane@@0@Z
extern "C" int MS_ABI impl__ReplacePane_CDockingPanesRow__UEAAHPEAVCPane__0_Z(
    void* pThis, CPane* pBarOld, CPane* pBarNew) {
    return Row(pThis)->CDockingPanesRow::ReplacePane(pBarOld, pBarNew);
}

// Symbol: ?RepositionPanes@CDockingPanesRow@@UEAAXAEAVCRect@@IHH@Z
extern "C" void MS_ABI impl__RepositionPanes_CDockingPanesRow__UEAAXAEAVCRect__IHH_Z(void* pThis, CRect* pRectNew, unsigned int nSide, int bExpand, int nOffset) {
    Row(pThis)->CDockingPanesRow::RepositionPanes(*pRectNew, nSide, bExpand, nOffset);
}

// Symbol: ?Resize@CDockingPanesRow@@UEAAHH@Z
extern "C" int MS_ABI impl__Resize_CDockingPanesRow__UEAAHH_Z(void* pThis, int nOffset) {
    return Row(pThis)->CDockingPanesRow::Resize(nOffset);
}

// Symbol: ?ResolveIntersection@CDockingPanesRow@@AEAAXPEAVCPane@@_NAEAPEAX@Z
extern "C" void MS_ABI impl__ResolveIntersection_CDockingPanesRow__AEAAXPEAVCPane___NAEAPEAX_Z(
    void* pThis, CPane* pBar, bool bForward, void** phdwp) {
    Row(pThis)->ResolveIntersection(pBar, bForward, *phdwp);
}

// Symbol: ?ResolveIntersectionRect@CDockingPanesRow@@IEAAXPEAVCPane@@_N@Z
extern "C" void MS_ABI impl__ResolveIntersectionRect_CDockingPanesRow__IEAAXPEAVCPane___N_Z(
    void* pThis, CPane* pBar, bool bForward) {
    Row(pThis)->ResolveIntersectionRect(pBar, bForward);
}

// Symbol: ?ScreenToClient@CDockingPanesRow@@QEBAXAEAVCRect@@@Z
extern "C" void MS_ABI impl__ScreenToClient_CDockingPanesRow__QEBAXAEAVCRect___Z(
    const void* pThis, CRect* pRect) {
    Row(pThis)->ScreenToClient(*pRect);
}

// Symbol: ?ShiftPanes@CDockingPanesRow@@AEAAXPEAVCPane@@HH@Z
extern "C" void MS_ABI impl__ShiftPanes_CDockingPanesRow__AEAAXPEAVCPane__HH_Z(
    void* pThis, CPane* pBar, int nOffset, int bForward) {
    Row(pThis)->ShiftPanes(pBar, nOffset, bForward);
}

// Symbol: ?ShiftPanesRect@CDockingPanesRow@@IEAAXPEAVCPane@@HH@Z
extern "C" void MS_ABI impl__ShiftPanesRect_CDockingPanesRow__IEAAXPEAVCPane__HH_Z(
    void* pThis, CPane* pBar, int nOffset, int bForward) {
    Row(pThis)->ShiftPanesRect(pBar, nOffset, bForward);
}

// Symbol: ?ShowDockSiteRow@CDockingPanesRow@@UEAAXHH@Z
extern "C" void MS_ABI impl__ShowDockSiteRow_CDockingPanesRow__UEAAXHH_Z(
    void* pThis, int bShow, int bDelay) {
    Row(pThis)->CDockingPanesRow::ShowDockSiteRow(bShow, bDelay);
}

// Symbol: ?ShowPane@CDockingPanesRow@@UEAAHPEAVCPane@@HH@Z
extern "C" int MS_ABI impl__ShowPane_CDockingPanesRow__UEAAHPEAVCPane__HH_Z(
    void* pThis, CPane* pBar, int bShow, int bDelay) {
    return Row(pThis)->CDockingPanesRow::ShowPane(pBar, bShow, bDelay);
}

// Symbol: ?StretchPaneRect@CDockingPanesRow@@IEAAHPEAVCPane@@H@Z
extern "C" int MS_ABI impl__StretchPaneRect_CDockingPanesRow__IEAAHPEAVCPane__H_Z(
    void* pThis, CPane* pBar, int nStretchSize) {
    return Row(pThis)->StretchPaneRect(pBar, nStretchSize);
}

// Symbol: ?UpdateVisibleState@CDockingPanesRow@@UEAAXH@Z
extern "C" void MS_ABI impl__UpdateVisibleState_CDockingPanesRow__UEAAXH_Z(void* pThis, int bDelay) {
    Row(pThis)->CDockingPanesRow::UpdateVisibleState(bDelay);
}

// Symbol: ??0CDockingPanesRow@@QEAA@PEAVCDockSite@@HH@Z
extern "C" void* MS_ABI impl___0CDockingPanesRow__QEAA_PEAVCDockSite__HH_Z(
    void* self, void* site, int offset, int height) {
    const openmfc::detail::tables::InstallOnReturn installTable(self, openmfc::detail::tables::of::CDockingPanesRow);
    return self ? ::new (self) CDockingPanesRow(static_cast<CDockSite*>(site), offset, height) : nullptr;
}

// Symbol: ??1CDockingPanesRow@@UEAA@XZ
extern "C" void MS_ABI impl___1CDockingPanesRow__UEAA_XZ(void* self) {
    if (self) static_cast<CDockingPanesRow*>(self)->CDockingPanesRow::~CDockingPanesRow();
}
