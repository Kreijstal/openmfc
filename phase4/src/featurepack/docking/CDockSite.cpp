// CDockSite: the bars along one side of a frame, in rows.

#define OPENMFC_APPCORE_IMPL

#include "detail/CbarcoreSupport.h"
#include "detail/FeaturePackDockSite.h"
#include "detail/ManualSmallStubImplementationsSupport.h"
#include "detail/MfccoreSupport.h"
#include "detail/DockingPanesRow.h"

#include <cstdlib>
#include <unordered_set>

extern "C" {
void* MS_ABI impl___0CDockingPanesRow__QEAA_PEAVCDockSite__HH_Z(void* row, void* site, int offset, int height);
void* MS_ABI impl___2_YAPEAX_K_Z(std::size_t size);

__int64 MS_ABI impl__Default_CWnd__IEAA_JXZ(CWnd* window);
void MS_ABI impl__OnDestroy_CWnd__IEAAXXZ(CWnd* window);
void MS_ABI impl__OnNcDestroy_CWnd__IEAAXXZ(CWnd* window);
void MS_ABI impl__AdjustDockingLayout_CBasePane__UEAAXPEAX_Z(CBasePane* pane, void* positions);

extern int impl__m_nDockSensitivity_CDockingManager__2HA;
extern void* impl__m_pActivePopupMenu_CMFCPopupMenu__1PEAV1_EA;
extern std::int32_t impl__m_bCustomizeMode_CMFCToolBar__1HA;
extern const unsigned char impl__wndBottom_CWnd__2V1_B[];

void* MS_ABI impl__AddRow_CDockSite__QEAAPEAVCDockingPanesRow__PEAU__POSITION__H_Z(void* site, void* position, int height);
void MS_ABI impl__RemoveRow_CDockSite__QEAAXPEAVCDockingPanesRow___Z(void* site, void* row);
int MS_ABI impl__AfxRegisterClass__YAHPEAUtagWNDCLASSW___Z(WNDCLASSW* type);
int MS_ABI impl__ResizeRow_CDockSite__QEAAHPEAVCDockingPanesRow__HH_Z(void* site, void* row, int size, int adjustLayout);
}

IMPLEMENT_DYNCREATE(CDockSite, CBasePane)

namespace {
using openmfc::detail::mfccore::DockingManagerForFrame;
using RowPosition = CObList::POSITION;

constexpr auto dockByMouse = static_cast<AFX_DOCK_METHOD>(1);         // DM_MOUSE
constexpr auto dockByDoubleClick = static_cast<AFX_DOCK_METHOD>(2);   // DM_DBL_CLICK
constexpr auto dockAtRect = static_cast<AFX_DOCK_METHOD>(4);          // DM_RECT
constexpr int neighborGap = 10;   // between a bar and the one that is docked to the left of it
constexpr UINT placeFlags = SWP_NOZORDER | SWP_NOACTIVATE;

CDockSite& Site(void* object) { return *static_cast<CDockSite*>(object); }
const CDockSite& Site(const void* object) { return *static_cast<const CDockSite*>(object); }
CDockingPanesRow* AsRow(void* object) { return static_cast<CDockingPanesRow*>(object); }
CDockingPanesRow* AsRow(CObject* object) { return static_cast<CDockingPanesRow*>(object); }
CPane* AsPane(CObject* object) { return static_cast<CPane*>(object); }
CPoint Unpack(long long point) { return CPoint(static_cast<int>(point), static_cast<int>(point >> 32)); }

RowPosition ToPosition(void* value) {
    static_assert(sizeof(RowPosition) == sizeof(void*));
    RowPosition position;
    std::memcpy(static_cast<void*>(&position), &value, sizeof(value));
    return position;
}
void* FromPosition(RowPosition position) { return position.pNode; }

// Bars find out here whether the site that they point to still exists.
std::unordered_set<const CDockSite*>& SitesWithBars() {
    static std::unordered_set<const CDockSite*> sites;
    return sites;
}
std::mutex& SitesMutex() {
    static std::mutex mutex;
    return mutex;
}

// The site has been resized for a row that is not in its list yet, or not any more.
thread_local int rowChanges = 0;
struct RowChange {
    RowChange() { ++rowChanges; }
    ~RowChange() { --rowChanges; }
};

CDockingPanesRow* RowOf(const CPane& pane) { return reinterpret_cast<CDockingPanesRow*>(pane.m_pDockBarRow); }

std::vector<CDockingPanesRow*> Rows(const CDockSite& site) {
    std::vector<CDockingPanesRow*> rows;
    for (RowPosition pos = site.m_lstDockBarRows.GetHeadPosition(); pos != nullptr;)
        rows.push_back(AsRow(site.m_lstDockBarRows.GetNext(pos)));
    return rows;
}

std::vector<CPane*> Bars(const CDockSite& site) {
    std::vector<CPane*> bars;
    for (RowPosition pos = site.m_lstControlBars.GetHeadPosition(); pos != nullptr;)
        if (auto* bar = AsPane(site.m_lstControlBars.GetNext(pos))) bars.push_back(bar);
    return bars;
}

CRect WindowRect(const CWnd& window) {
    CRect rect;
    if (window.m_hWnd) window.GetWindowRect(rect);
    return rect;
}

CRect RectInParent(const CWnd& window) {
    CRect rect = WindowRect(window);
    if (window.m_hWnd) ::MapWindowPoints(nullptr, ::GetParent(window.m_hWnd), reinterpret_cast<POINT*>(static_cast<RECT*>(rect)), 2);
    return rect;
}

// The size of a bar across its row.
int Thickness(const CSize& size, bool horizontal) { return horizontal ? size.cy : size.cx; }

const CWnd* BottomOfZOrder() { return reinterpret_cast<const CWnd*>(impl__wndBottom_CWnd__2V1_B); }

void ResizeByOffset(CDockSite& site, int offset, BOOL adjustLayout) {
    CRect rect = RectInParent(site);
    switch (site.GetCurrentAlignment() & CBRS_ALIGN_ANY) {
    case CBRS_ALIGN_TOP: rect.bottom += offset; break;
    case CBRS_ALIGN_BOTTOM: rect.top -= offset; break;
    case CBRS_ALIGN_LEFT: rect.right += offset; break;
    case CBRS_ALIGN_RIGHT: rect.left -= offset; break;
    }
    site.MoveWindow(rect, TRUE, nullptr);
    if (adjustLayout) site.AdjustDockingLayout();
}

void MoveRowsAfter(const CDockSite& site, RowPosition pos, int offset) {
    if (pos == nullptr) return;
    site.m_lstDockBarRows.GetNext(pos);
    std::vector<CDockingPanesRow*> rows;
    while (pos != nullptr) rows.push_back(AsRow(site.m_lstDockBarRows.GetNext(pos)));
    for (auto* row : rows) row->Move(offset);
}

CDockingPanesRow* AddRow(CDockSite& site, RowPosition before, int height) {
    int offset = 0;
    for (RowPosition pos = site.m_lstDockBarRows.GetHeadPosition(); pos != nullptr && pos != before;) {
        auto* row = AsRow(site.m_lstDockBarRows.GetNext(pos));
        if (row->IsVisible()) offset += row->m_nRowHeight;
    }
    {
        const RowChange changing;
        ResizeByOffset(site, height, TRUE);
    }
    auto* row = site.CreateRow(&site, offset, height);
    if (!row) {
        ResizeByOffset(site, -height, TRUE);
        return nullptr;
    }
    if (before != nullptr) {
        const RowPosition pos = site.m_lstDockBarRows.InsertBefore(before, row);
        site.OnInsertRow(FromPosition(pos));
    } else {
        site.m_lstDockBarRows.AddTail(row);
    }
    return row;
}

CDockingPanesRow* AddRowAfter(CDockSite& site, CDockingPanesRow* row, int height) {
    RowPosition pos = site.m_lstDockBarRows.Find(row);
    if (pos != nullptr) site.m_lstDockBarRows.GetNext(pos);
    return AddRow(site, pos, height);
}

CDockingPanesRow* FindRow(const CDockSite& site, const CBasePane* bar) {
    for (auto* row : Rows(site))
        if (row->m_lstControlBars.Find(const_cast<CBasePane*>(bar)) != nullptr) return row;
    return nullptr;
}

// Without a row, "outer" tells that the point lies before the first one.
CDockingPanesRow* RowFromPoint(const CDockSite& site, CPoint point, bool& outer) {
    outer = false;
    for (auto* row : Rows(site)) {
        if (!row->IsVisible()) continue;
        CRect rect;
        row->GetWindowRect(rect);
        if (::PtInRect(rect, point)) return row;
    }
    const CRect rect = WindowRect(site);
    outer = site.IsHorizontal() ? point.y < rect.top : point.x < rect.left;
    return nullptr;
}

CPoint CursorPosition() {
    POINT cursor{};
    ::GetCursorPos(&cursor);
    return CPoint(cursor);
}

// A bar without an owner would send its commands to the site, its new parent, instead of the frame.
void KeepFrameAsOwner(const CDockSite& site, CPane& pane) {
    if (!pane.m_hWndOwner && site.m_hWnd) pane.m_hWndOwner = ::GetParent(site.m_hWnd);
}

// The row for a new bar. Exclusive rows and bars get no company.
CDockingPanesRow* RowForBar(CDockSite& site, CPane& pane, AFX_DOCK_METHOD method, LPCRECT screen, int height) {
    auto& rows = site.m_lstDockBarRows;
    CDockingPanesRow* row = nullptr;
    if (method == dockByMouse) {
        bool outer = false;
        row = RowFromPoint(site, CursorPosition(), outer);
        if (!row) return AddRow(site, outer ? rows.GetHeadPosition() : RowPosition(nullptr), height);
    } else if (method == dockAtRect && screen) {
        // The rectangle counts in the coordinates of the site here.
        bool outer = false;
        POINT corner{screen->left, screen->top};
        if (site.m_hWnd) ::ClientToScreen(site.m_hWnd, &corner);
        row = RowFromPoint(site, CPoint(corner), outer);
    } else if (method == dockByDoubleClick) {
        const auto& recent = pane.m_recentDockInfo.m_layout;
        RowPosition pos = rows.Find(recent.m_pRecentDockBarRow);
        if (recent.m_pRecentDockBarRow == nullptr || pos == nullptr)
            pos = recent.m_nRecentRowIndex >= 0 ? rows.FindIndex(recent.m_nRecentRowIndex) : RowPosition(nullptr);
        if (pos != nullptr) row = AsRow(rows.GetAt(pos));
    }
    if (!row) {
        row = AddRow(site, nullptr, height);
        if (!row || (method != dockAtRect && method != dockByDoubleClick)) return row;
    }
    if ((row->IsExclusiveRow() || !pane.DoesAllowSiblingBars()) && !row->IsEmpty())
        return method == dockByDoubleClick ? AddRow(site, rows.Find(row), height) : AddRowAfter(site, row, height);
    return row;
}

CString SiteWindowClass() {
    WNDCLASSW type{};
    type.style = CS_DBLCLKS;
    type.lpfnWndProc = ::DefWindowProcW;
    type.hInstance = AfxGetInstanceHandle();
    type.hCursor = ::LoadCursorW(nullptr, IDC_ARROW);
    type.hbrBackground = reinterpret_cast<HBRUSH>(COLOR_BTNFACE + 1);
    const auto number = [](const void* handle) { return static_cast<UINT>(reinterpret_cast<UINT_PTR>(handle)); };
    CString name;
    name.Format(L"Afx:DockPane:%x:%x:%x:%x", number(type.hInstance), type.style, number(type.hCursor), number(type.hbrBackground));
    type.lpszClassName = name.GetString();
    impl__AfxRegisterClass__YAHPEAUtagWNDCLASSW___Z(&type);
    return name;
}

int VisibleThickness(const CDockSite& site) {
    int thickness = 0;
    for (auto* row : Rows(site))
        if (row->IsVisible()) thickness += row->m_nRowHeight;
    return thickness;
}
}

// An empty site is a line at its side of the frame.
RECT openmfc::detail::mfccore::EmptyDockSiteBounds(RECT rect, DWORD alignment) {
    switch (alignment & CBRS_ALIGN_ANY) {
    case CBRS_ALIGN_TOP: rect.bottom = rect.top; break;
    case CBRS_ALIGN_BOTTOM: rect.top = rect.bottom; break;
    case CBRS_ALIGN_LEFT: rect.right = rect.left; break;
    case CBRS_ALIGN_RIGHT: rect.left = rect.right; break;
    }
    return rect;
}

// Places the bars for the length that the site is going to get.
bool openmfc::detail::mfccore::DockSiteRowsChange() { return rowChanges != 0; }

int openmfc::detail::mfccore::LayoutDockSiteRows(CDockSite& site, int available) {
    const bool horizontal = site.IsHorizontal() != FALSE;
    site.CalcFixedLayout(FALSE, horizontal);
    const int thickness = rowChanges ? Thickness(WindowRect(site).Size(), horizontal) : VisibleThickness(site);
    CRect area(0, 0, horizontal ? available : thickness, horizontal ? thickness : available);
    site.RepositionPanes(area);
    return thickness;
}

// For a bar that may be about to go away.
void openmfc::detail::mfccore::RemoveBarFromSite(CPane& bar) {
    auto* site = reinterpret_cast<CDockSite*>(bar.m_pParentDockBar);
    bool exists = false;
    {
        std::lock_guard<std::mutex> lock(SitesMutex());
        exists = SitesWithBars().count(site) != 0;
    }
    auto* row = exists ? FindRow(*site, &bar) : nullptr;
    if (exists) {
        const RowPosition pos = site->m_lstControlBars.Find(&bar);
        if (pos != nullptr) site->m_lstControlBars.RemoveAt(pos);
    }
    if (row) {
        row->m_lstControlBars.RemoveAt(row->m_lstControlBars.Find(&bar));
        if (row->m_lstControlBars.IsEmpty()) {
            impl__RemoveRow_CDockSite__QEAAXPEAVCDockingPanesRow___Z(site, row);
        } else if (site->m_hWnd) {
            row->UpdateVisibleState(FALSE);
            row->ExpandStretchedPanes();
        }
    }
    bar.m_pDockBarRow = nullptr;
    bar.m_pParentDockBar = nullptr;
}

void openmfc::detail::mfccore::DockBarInSite(CDockSite& site, CPane& bar, const RECT* screen) {
    bar.PrepareToDock(&site, dockAtRect);
    site.DockPane(&bar, dockAtRect, screen);
}

bool openmfc::detail::mfccore::DockBarLeftOf(CPane& bar, CPane& neighbor) {
    auto* site = neighbor.m_pDockBarRow ? RowOf(neighbor)->m_pParentDockBar : nullptr;
    return site && site->DockPaneLeftOf(&bar, &neighbor);
}

// The bar was shown, hidden or resized.
void openmfc::detail::mfccore::RelayoutBarOwner(CBasePane& bar) {
    auto* row = reinterpret_cast<CDockingPanesRow*>(bar.m_pDockBarRow);
    if (row && bar.m_hWnd) {
        auto* pane = static_cast<CPane*>(&bar);
        const bool visible = (bar.GetStyle() & WS_VISIBLE) != 0;
        row->UpdateVisibleState(TRUE);
        if (visible) {
            const int size = row->GetMaxPaneSize(TRUE);
            if (size != row->m_nRowHeight && row->m_pParentDockBar)
                impl__ResizeRow_CDockSite__QEAAHPEAVCDockingPanesRow__HH_Z(row->m_pParentDockBar, row, size, FALSE);
            row->ArrangePanes(pane);
        } else {
            row->ExpandStretchedPanes();
        }
    }
    if (auto* manager = DockingManagerForFrame(reinterpret_cast<CWnd*>(bar.m_pDockSite))) manager->RecalcLayout();
}

BOOL CDockSite::Create(DWORD style, const RECT& rect, CWnd* parent, DWORD controlBarStyle,
                       CCreateContext* context) {
    return CDockSite::CreateEx(0, style, rect, parent, controlBarStyle, context);
}

BOOL CDockSite::CreateEx(DWORD, DWORD style, const RECT&, CWnd* parent, DWORD controlBarStyle,
                         CCreateContext* context) {
    if (!parent || !parent->m_hWnd) return FALSE;
    SetPaneAlignment(style);
    m_dwControlBarStyle = controlBarStyle;
    const DWORD alignment = GetCurrentAlignment() & CBRS_ALIGN_ANY;
    switch (alignment) {
    case CBRS_ALIGN_TOP: m_nDockBarID = 0xe81b; break;      // AFX_IDW_DOCKBAR_TOP
    case CBRS_ALIGN_LEFT: m_nDockBarID = 0xe81c; break;     // AFX_IDW_DOCKBAR_LEFT
    case CBRS_ALIGN_RIGHT: m_nDockBarID = 0xe81d; break;    // AFX_IDW_DOCKBAR_RIGHT
    case CBRS_ALIGN_BOTTOM: m_nDockBarID = 0xe81e; break;   // AFX_IDW_DOCKBAR_BOTTOM
    }
    RECT client{};
    parent->GetClientRect(&client);
    const RECT bounds = openmfc::detail::mfccore::EmptyDockSiteBounds(client, alignment);
    if (!CWnd::CreateEx(0, SiteWindowClass(), nullptr, style | WS_CHILD | WS_CLIPCHILDREN | WS_CLIPSIBLINGS, bounds, parent,
                        m_nDockBarID, context)) return FALSE;
    m_pDockSite = reinterpret_cast<CDockSite*>(parent);
    return TRUE;
}

void CDockSite::SetDockingManager(CDockingManager* manager) {
    std::lock_guard<std::mutex> lock(g_paneCoreStateMutex_Cbarcore);
    g_dockSiteCoreState[this].manager = manager;
}

void CDockSite::PostNcDestroy() { CBasePane::PostNcDestroy(); }

CDockSite::~CDockSite() {
    CDockingManager* manager = nullptr;
    {
        std::lock_guard<std::mutex> lock(g_paneCoreStateMutex_Cbarcore);
        const auto state = g_dockSiteCoreState.find(this);
        if (state != g_dockSiteCoreState.end()) {
            manager = state->second.manager;
            g_dockSiteCoreState.erase(state);
        }
    }
    if (manager) openmfc::detail::mfccore::ForgetDockSite(manager, this);
    {
        std::lock_guard<std::mutex> lock(SitesMutex());
        SitesWithBars().erase(this);
    }
    while (!m_lstDockBarRows.IsEmpty()) delete AsRow(m_lstDockBarRows.RemoveHead());
}

UINT CDockSite::GetDockSiteID() const { return m_nDockBarID; }

extern "C" void MS_ABI impl__SwapRows_CDockSite__QEAAXPEAVCDockingPanesRow__0_Z(void* pThis, void* pFirstRow, void* pSecondRow);

// Symbol: ?CreateObject@CDockSite@@SAPEAVCObject@@XZ
extern "C" CObject* MS_ABI impl__CreateObject_CDockSite__SAPEAVCObject__XZ() {
    return CDockSite::CreateObject();
}

// Symbol: ?GetRuntimeClass@CDockSite@@UEBAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetRuntimeClass_CDockSite__UEBAPEAUCRuntimeClass__XZ(const void*) {
    return CDockSite::GetThisClass();
}

// Symbol: ?GetThisClass@CDockSite@@SAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CDockSite__SAPEAUCRuntimeClass__XZ() {
    return CDockSite::GetThisClass();
}

// Symbol: ?Create@CDockSite@@UEAAHKAEBUtagRECT@@PEAVCWnd@@KPEAUCCreateContext@@@Z
extern "C" BOOL MS_ABI impl__Create_CDockSite__UEAAHKAEBUtagRECT__PEAVCWnd__KPEAUCCreateContext___Z(
    CDockSite* site, DWORD style, const RECT& rect, CWnd* parent, DWORD controlBarStyle, CCreateContext* context) {
    return site && site->CDockSite::Create(style, rect, parent, controlBarStyle, context);
}

// Symbol: ?CreateEx@CDockSite@@UEAAHKKAEBUtagRECT@@PEAVCWnd@@KPEAUCCreateContext@@@Z
extern "C" BOOL MS_ABI impl__CreateEx_CDockSite__UEAAHKKAEBUtagRECT__PEAVCWnd__KPEAUCCreateContext___Z(
    CDockSite* site, DWORD extended, DWORD style, const RECT& rect, CWnd* parent,
    DWORD controlBarStyle, CCreateContext* context) {
    return site && site->CDockSite::CreateEx(extended, style, rect, parent, controlBarStyle, context);
}

// Symbol: ?DockPane@CDockSite@@UEAAXPEAVCPane@@W4AFX_DOCK_METHOD@@PEBUtagRECT@@@Z
extern "C" void MS_ABI impl__DockPane_CDockSite__UEAAXPEAVCPane__W4AFX_DOCK_METHOD__PEBUtagRECT___Z(
    void* pThis, CPane* pPane, int nMethod, const RECT* lpRect) {
    if (!pPane) return;
    auto& site = Site(pThis);
    KeepFrameAsOwner(site, *pPane);
    const auto method = static_cast<AFX_DOCK_METHOD>(nMethod);
    {
        std::lock_guard<std::mutex> lock(SitesMutex());
        SitesWithBars().insert(&site);
    }
    if (site.m_lstControlBars.Find(pPane) == nullptr) site.m_lstControlBars.AddTail(pPane);
    // The pane goes back to where it was the last time.
    const bool recent = method == dockAtRect || method == dockByDoubleClick;
    CRect place(0, 0, 0, 0);
    if (recent) place = CRect(pPane->m_recentDockInfo.m_layout.m_recentSliderInfo.m_rectDockedRect);
    else if (lpRect) place = CRect(*lpRect);
    if (method == dockByDoubleClick && site.m_hWnd) site.ClientToScreen(place);
    const bool horizontal = site.IsHorizontal() != FALSE;
    auto* row = RowForBar(site, *pPane, method, lpRect, Thickness(pPane->CalcFixedLayout(FALSE, horizontal), horizontal));
    if (!row) return;
    if (method == dockAtRect && site.m_hWnd) site.ClientToScreen(place);   // a new row may have moved the site
    row->AddPane(pPane, method, place, FALSE);
    site.AdjustDockingLayout();
    if (site.m_hWnd && !(site.GetStyle() & WS_VISIBLE)) ::ShowWindow(site.m_hWnd, SW_SHOWNA);
}

// Symbol: ?DockPaneLeftOf@CDockSite@@UEAAHPEAVCPane@@0@Z
extern "C" int MS_ABI impl__DockPaneLeftOf_CDockSite__UEAAHPEAVCPane__0_Z(void* pThis, CPane* pPaneToDock, CPane* pLeftOf) {
    auto& site = Site(pThis);
    if (!pPaneToDock || !pLeftOf || pPaneToDock == pLeftOf) return FALSE;
    if (site.m_lstControlBars.Find(pLeftOf) == nullptr || !FindRow(site, pLeftOf)) return FALSE;
    const bool horizontal = site.IsHorizontal() != FALSE;
    const CSize size = pPaneToDock->CalcFixedLayout(FALSE, horizontal);
    CRect place = WindowRect(*pLeftOf);
    if (horizontal) {
        place.right = place.left - neighborGap;
        place.left = place.right - size.cx;
    } else {
        place.bottom = place.top - neighborGap;
        place.top = place.bottom - size.cy;
    }
    pPaneToDock->PrepareToDock(&site, dockAtRect);
    KeepFrameAsOwner(site, *pPaneToDock);
    auto* row = FindRow(site, pLeftOf);
    const RowPosition pos = site.m_lstControlBars.Find(pLeftOf);
    if (!row || pos == nullptr) return FALSE;
    if (site.m_lstControlBars.Find(pPaneToDock) == nullptr) site.m_lstControlBars.InsertBefore(pos, pPaneToDock);
    row->m_bIgnoreBarVisibility = TRUE;   // hidden bars keep their place in the order
    row->AddPane(pPaneToDock, dockAtRect, place, FALSE);
    site.AdjustDockingLayout();
    site.FixupVirtualRects();
    row->m_bIgnoreBarVisibility = FALSE;
    return TRUE;
}

// Symbol: ?OnSetWindowPos@CDockSite@@UEAAHPEBVCWnd@@AEBVCRect@@I@Z
extern "C" int MS_ABI impl__OnSetWindowPos_CDockSite__UEAAHPEBVCWnd__AEBVCRect__I_Z(
    void* pThis, const CWnd* pWndInsertAfter, const CRect& rect, unsigned int nFlags) {
    return Site(pThis).SetWindowPos(pWndInsertAfter, rect.left, rect.top, rect.Width(), rect.Height(),
        nFlags | SWP_NOACTIVATE, nullptr) != nullptr;
}

// Symbol: ?ResizeDockSite@CDockSite@@QEAAXHH@Z
extern "C" void MS_ABI impl__ResizeDockSite_CDockSite__QEAAXHH_Z(void* pThis, int cx, int cy) {
    auto& site = Site(pThis);
    CRect rect = RectInParent(site);
    if (site.GetCurrentAlignment() & (CBRS_ALIGN_TOP | CBRS_ALIGN_BOTTOM)) rect.right = rect.left + cx;
    else rect.bottom = rect.top + cy;
    site.OnSetWindowPos(BottomOfZOrder(), rect, placeFlags);
}

// Symbol: ?ResizeDockSiteByOffset@CDockSite@@IEAAXHH@Z
extern "C" void MS_ABI impl__ResizeDockSiteByOffset_CDockSite__IEAAXHH_Z(void* pThis, int nOffset, int bAdjustLayout) {
    ResizeByOffset(Site(pThis), nOffset, bAdjustLayout);
}

// Symbol: ?ResizeRow@CDockSite@@QEAAHPEAVCDockingPanesRow@@HH@Z
extern "C" int MS_ABI impl__ResizeRow_CDockSite__QEAAHPEAVCDockingPanesRow__HH_Z(
    void* pThis, void* pRow, int nNewSize, int bAdjustLayout) {
    auto& site = Site(pThis);
    auto* row = AsRow(pRow);
    if (!row) return 0;
    if (nNewSize < row->m_nRowHeight && !row->IsEmpty()) {
        // A row is never thinner than its bars.
        const BOOL horizontal = site.IsHorizontal();
        nNewSize = (std::max)(nNewSize, Thickness(row->CalcFixedLayout(TRUE, horizontal), horizontal != FALSE));
        if (nNewSize >= row->m_nRowHeight) return 0;
    }
    const int offset = site.OnResizeRow(row, nNewSize - row->m_nRowHeight);
    ResizeByOffset(site, offset, bAdjustLayout);
    return offset;
}

// Symbol: ?ShowPane@CDockSite@@UEAAHPEAVCBasePane@@HHH@Z
extern "C" int MS_ABI impl__ShowPane_CDockSite__UEAAHPEAVCBasePane__HHH_Z(void* pThis, CBasePane* pPane, int bShow, int bDelay, int bActivate) {
    auto* row = pPane ? FindRow(Site(pThis), pPane) : nullptr;
    return row && row->ShowPane(static_cast<CPane*>(pPane), bShow, bDelay);
}

// Symbol: ?AdjustDockingLayout@CDockSite@@UEAAXXZ
extern "C" void MS_ABI impl__AdjustDockingLayout_CDockSite__UEAAXXZ(void* pThis) {
    impl__AdjustDockingLayout_CBasePane__UEAAXPEAX_Z(&Site(pThis), nullptr);
}

// Symbol: ?AdjustLayout@CDockSite@@UEAAXXZ
extern "C" void MS_ABI impl__AdjustLayout_CDockSite__UEAAXXZ(void* pThis) {
    for (auto* bar : Bars(Site(pThis))) bar->AdjustLayout();
}

// Symbol: ?FixupVirtualRects@CDockSite@@UEAAXXZ
extern "C" void MS_ABI impl__FixupVirtualRects_CDockSite__UEAAXXZ(void* pThis) {
    for (auto* row : Rows(Site(pThis))) row->FixupVirtualRects(false, nullptr);
}

// Symbol: ?OnInsertRow@CDockSite@@UEAAXPEAU__POSITION@@@Z
extern "C" void MS_ABI impl__OnInsertRow_CDockSite__UEAAXPEAU__POSITION___Z(void* pThis, void* pos) {
    auto& site = Site(pThis);
    const RowPosition row = ToPosition(pos);
    if (row != nullptr) MoveRowsAfter(site, row, AsRow(site.m_lstDockBarRows.GetAt(row))->m_nRowHeight);
}

// Symbol: ?OnRemoveRow@CDockSite@@UEAAXPEAU__POSITION@@H@Z
extern "C" void MS_ABI impl__OnRemoveRow_CDockSite__UEAAXPEAU__POSITION__H_Z(void* pThis, void* pos, int bByShow) {
    auto& site = Site(pThis);
    const RowPosition position = ToPosition(pos);
    if (position == nullptr) return;
    auto* row = AsRow(site.m_lstDockBarRows.GetAt(position));
    if (bByShow || row->IsVisible()) MoveRowsAfter(site, position, -row->m_nRowHeight);
}

// Symbol: ??0CDockSite@@QEAA@XZ
extern "C" void* MS_ABI impl___0CDockSite__QEAA_XZ(void* storage) {
    return storage ? ::new (storage) CDockSite : nullptr;
}

// Symbol: ??1CDockSite@@UEAA@XZ
extern "C" void MS_ABI impl___1CDockSite__UEAA_XZ(void* site) {
    if (site) static_cast<CDockSite*>(site)->CDockSite::~CDockSite();
}

// Symbol: ?AddRow@CDockSite@@QEAAPEAVCDockingPanesRow@@PEAU__POSITION@@H@Z
extern "C" void* MS_ABI impl__AddRow_CDockSite__QEAAPEAVCDockingPanesRow__PEAU__POSITION__H_Z(
    void* pThis, void* pos, int nHeight) {
    return AddRow(Site(pThis), ToPosition(pos), nHeight);
}

// Symbol: ?AlignDockSite@CDockSite@@QEAAXAEBVCRect@@AEAV2@H@Z
extern "C" void MS_ABI impl__AlignDockSite_CDockSite__QEAAXAEBVCRect__AEAV2_H_Z(
    void* pThis, const CRect* pRectToAlignBy, CRect* pRectResult, int bMoveImmediately) {
    auto& site = Site(pThis);
    const CSize size = pRectResult->Size();
    CRect rect = *pRectToAlignBy;
    switch (site.GetCurrentAlignment() & CBRS_ALIGN_ANY) {
    case CBRS_ALIGN_TOP: rect.bottom = rect.top + size.cy; break;
    case CBRS_ALIGN_BOTTOM: rect.top = rect.bottom - size.cy; break;
    case CBRS_ALIGN_LEFT: rect.right = rect.left + size.cx; break;
    case CBRS_ALIGN_RIGHT: rect.left = rect.right - size.cx; break;
    }
    *pRectResult = rect;
    if (!bMoveImmediately || !site.m_hWnd) return;
    ::MapWindowPoints(nullptr, ::GetParent(site.m_hWnd), reinterpret_cast<POINT*>(static_cast<RECT*>(rect)), 2);
    site.OnSetWindowPos(BottomOfZOrder(), rect, placeFlags);
}

// Symbol: ?CalcFixedLayout@CDockSite@@UEAA?AVCSize@@HH@Z
extern "C" CSize* MS_ABI impl__CalcFixedLayout_CDockSite__UEAA_AVCSize__HH_Z(
    void* pThis, CSize* pRet, int bStretch, int bHorz) {
    auto& site = Site(pThis);
    const bool horizontal = site.IsHorizontal() != FALSE;
    for (auto* row : Rows(site)) {
        if (!row->IsVisible()) continue;
        const int size = Thickness(row->CalcFixedLayout(bStretch, bHorz), horizontal);
        if (size != row->m_nRowHeight) impl__ResizeRow_CDockSite__QEAAHPEAVCDockingPanesRow__HH_Z(&site, row, size, FALSE);
    }
    return ::new (pRet) CSize(WindowRect(site).Size());
}

// Symbol: ?CalcWindowRect@CDockSite@@MEAAXPEAUtagRECT@@I@Z
extern "C" void MS_ABI impl__CalcWindowRect_CDockSite__MEAAXPEAUtagRECT__I_Z(
    void* pThis, RECT* lpClientRect, unsigned int nAdjustType) {
    Site(pThis).CWnd::CalcWindowRect(lpClientRect, nAdjustType);
}

// Symbol: ?CanAcceptPane@CDockSite@@UEBAHPEBVCBasePane@@@Z
extern "C" int MS_ABI impl__CanAcceptPane_CDockSite__UEBAHPEBVCBasePane___Z(const void* pThis, const CBasePane* pBar) {
    return pBar != nullptr;
}

// Symbol: ?CreateRow@CDockSite@@UEAAPEAVCDockingPanesRow@@PEAV1@HH@Z
extern "C" void* MS_ABI impl__CreateRow_CDockSite__UEAAPEAVCDockingPanesRow__PEAV1_HH_Z(
    void*, void* site, int offset, int height) {
    void* row = impl___2_YAPEAX_K_Z(sizeof(CDockingPanesRow));
    return impl___0CDockingPanesRow__QEAA_PEAVCDockSite__HH_Z(row, site, offset, height);
}

// Symbol: ?FindNextVisibleRow@CDockSite@@IEAAPEAVCDockingPanesRow@@AEAPEAU__POSITION@@H@Z
extern "C" void* MS_ABI impl__FindNextVisibleRow_CDockSite__IEAAPEAVCDockingPanesRow__AEAPEAU__POSITION__H_Z(
    void* pThis, void** pPos, int bForward) {
    const auto& rows = Site(pThis).m_lstDockBarRows;
    RowPosition pos = ToPosition(*pPos);
    if (pos == nullptr) pos = bForward ? rows.GetHeadPosition() : rows.GetTailPosition();
    else if (bForward) rows.GetNext(pos);
    else rows.GetPrev(pos);
    while (pos != nullptr) {
        const RowPosition current = pos;
        auto* row = AsRow(bForward ? rows.GetNext(pos) : rows.GetPrev(pos));
        if (!row->IsVisible()) continue;
        *pPos = FromPosition(current);
        return row;
    }
    *pPos = nullptr;
    return nullptr;
}

// Symbol: ?FindPaneByID@CDockSite@@QEAAPEAVCPane@@I@Z
extern "C" void* MS_ABI impl__FindPaneByID_CDockSite__QEAAPEAVCPane__I_Z(void* pThis, unsigned int nID) {
    for (auto* bar : Bars(Site(pThis)))
        if (static_cast<UINT>(bar->GetDlgCtrlID()) == nID) return bar;
    return nullptr;
}

// Symbol: ?FindRowByRect@CDockSite@@IEAAPEAVCDockingPanesRow@@VCRect@@@Z
extern "C" void* MS_ABI impl__FindRowByRect_CDockSite__IEAAPEAVCDockingPanesRow__VCRect___Z(void* pThis, const CRect* pRectRow) {
    const POINT corner{pRectRow->left, pRectRow->top};
    for (auto* row : Rows(Site(pThis))) {
        if (!row->IsVisible()) continue;
        CRect rect;
        row->GetWindowRect(rect);
        row->ScreenToClient(rect);
        if (::PtInRect(rect, corner)) return row;
    }
    return nullptr;
}

// Symbol: ?FindRowIndex@CDockSite@@QEAAHPEAVCDockingPanesRow@@@Z
extern "C" int MS_ABI impl__FindRowIndex_CDockSite__QEAAHPEAVCDockingPanesRow___Z(void* pThis, void* pRow) {
    const auto rows = Rows(Site(pThis));
    const auto found = std::find(rows.begin(), rows.end(), AsRow(pRow));
    return found == rows.end() ? 0 : static_cast<int>(found - rows.begin());
}

// Symbol: ?IsDragMode@CDockSite@@UEBAHXZ
extern "C" int MS_ABI impl__IsDragMode_CDockSite__UEBAHXZ(const void* pThis) {
    const auto bars = Bars(Site(pThis));
    return std::any_of(bars.begin(), bars.end(), [](const CPane* bar) { return bar->IsDragMode(); });
}

// Symbol: ?IsLastRow@CDockSite@@QEBA_NPEAVCDockingPanesRow@@@Z
extern "C" bool MS_ABI impl__IsLastRow_CDockSite__QEBA_NPEAVCDockingPanesRow___Z(const void* pThis, void* pRow) {
    const auto& rows = Site(pThis).m_lstDockBarRows;
    return pRow && !rows.IsEmpty() && (AsRow(rows.GetHead()) == pRow || AsRow(rows.GetTail()) == pRow);
}

// Symbol: ?IsRectWithinDockSite@CDockSite@@QEAAHVCRect@@AEAVCPoint@@@Z
extern "C" int MS_ABI impl__IsRectWithinDockSite_CDockSite__QEAAHVCRect__AEAVCPoint___Z(
    void* pThis, const CRect* pRect, CPoint* pPtDelta) {
    const auto& site = Site(pThis);
    const CRect bounds = WindowRect(site);
    const auto distance = [](int first, int last, int low, int high) {
        return first < low ? low - first : last > high ? high - last : 0;
    };
    *pPtDelta = CPoint(0, 0);
    if (site.IsHorizontal()) pPtDelta->x = distance(pRect->left, pRect->right, bounds.left, bounds.right);
    else pPtDelta->y = std::abs(distance(pRect->top, pRect->bottom, bounds.top, bounds.bottom));   // without a direction
    return !pPtDelta->x && !pPtDelta->y;
}

// Symbol: ?MovePane@CDockSite@@UEAAHPEAVCPane@@IVCPoint@@@Z
extern "C" int MS_ABI impl__MovePane_CDockSite__UEAAHPEAVCPane__IVCPoint___Z(
    void* pThis, CPane* pWnd, unsigned int nFlags, long long ptOffset) {
    auto& site = Site(pThis);
    if (!pWnd) return FALSE;
    const CPoint offset = Unpack(ptOffset);
    CRect rect = WindowRect(*pWnd);
    rect.OffsetRect(offset);
    CBasePane* target = nullptr;
    if (static_cast<int>(pWnd->IsChangeState(impl__m_nDockSensitivity_CDockingManager__2HA, &target)))
        return pWnd->FloatPane(rect, dockByMouse, true);

    auto* row = FindRow(site, pWnd);
    if (!row) return FALSE;
    const bool horizontal = site.IsHorizontal() != FALSE;
    const int height = Thickness(rect.Size(), horizontal);
    // A bar that is thicker than its row counts from the inner edge of the row.
    const int across = (horizontal ? offset.y : offset.x) + (std::max)(0, height - row->m_nRowHeight);
    const bool overlaps = std::abs(across) < row->m_nRowHeight;
    // The bar holds on to its row for two thirds of its thickness.
    const bool leaves = std::abs(across) > height * 2 / 3;
    if (leaves && row->m_lstControlBars.GetCount() > 1 && (across > 0 || overlaps)) {
        // It gets a row of its own next to the one of its neighbors.
        row->RemovePane(pWnd);
        auto* added = across > 0 ? AddRowAfter(site, row, height) : AddRow(site, site.m_lstDockBarRows.Find(row), height);
        if (added) added->AddPaneFromRow(pWnd, dockByMouse);
        return FALSE;
    }
    // Its center chooses another row. Across, it counts from the start of its row.
    CRect own;
    row->GetWindowRect(own);
    CPoint center = rect.CenterPoint();
    if (horizontal) center.y = own.top + offset.y + height / 2;
    else center.x = own.left + offset.x + height / 2;
    bool outer = false;
    auto* next = leaves ? RowFromPoint(site, center, outer) : nullptr;
    if (next == row || (!next && (overlaps || !horizontal))) {
        HDWP positions = nullptr;
        row->MovePane(pWnd, offset, TRUE, positions);
    } else if (next && row->IsExclusiveRow()) {
        impl__SwapRows_CDockSite__QEAAXPEAVCDockingPanesRow__0_Z(&site, next, row);
    } else if (next && next->IsExclusiveRow()) {
        impl__SwapRows_CDockSite__QEAAXPEAVCDockingPanesRow__0_Z(&site, row, next);
    } else if (next) {
        row->RemovePane(pWnd);
        next->AddPaneFromRow(pWnd, dockByMouse);
    }
    return FALSE;
}

// Symbol: ?OnContextMenu@CDockSite@@IEAAXPEAVCWnd@@VCPoint@@@Z
extern "C" void MS_ABI impl__OnContextMenu_CDockSite__IEAAXPEAVCWnd__VCPoint___Z(void* pThis, CWnd* pWnd, long long point) {
    auto& site = Site(pThis);
    if (impl__m_pActivePopupMenu_CMFCPopupMenu__1PEAV1_EA || impl__m_bCustomizeMode_CMFCToolBar__1HA) return;
    if (auto* frame = site.GetTopLevelFrame()) site.OnPaneContextMenu(frame, Unpack(point));
}

// Symbol: ?OnDestroy@CDockSite@@IEAAXXZ
extern "C" void MS_ABI impl__OnDestroy_CDockSite__IEAAXXZ(void* pThis) {
    impl__OnDestroy_CWnd__IEAAXXZ(&Site(pThis));
}

// Symbol: ?OnEraseBkgnd@CDockSite@@IEAAHPEAVCDC@@@Z
extern "C" int MS_ABI impl__OnEraseBkgnd_CDockSite__IEAAHPEAVCDC___Z(void* pThis, CDC* pDC) {
    auto& site = Site(pThis);
    CRect client;
    site.GetClientRect(client);
    CMFCVisualManager::GetInstance()->OnFillBarBackground(pDC, &site, client, client);
    return TRUE;
}

// Symbol: ?OnNcDestroy@CDockSite@@IEAAXXZ
extern "C" void MS_ABI impl__OnNcDestroy_CDockSite__IEAAXXZ(void* site) {
    auto* window = static_cast<CDockSite*>(site);
    impl__OnNcDestroy_CWnd__IEAAXXZ(window);
    delete window;
}

// Symbol: ?OnPaint@CDockSite@@IEAAXXZ
extern "C" void MS_ABI impl__OnPaint_CDockSite__IEAAXXZ(void* pThis) {
    CPaintDC dc(&Site(pThis));   // the background is all there is
}

// Symbol: ?OnResizeRow@CDockSite@@UEAAHPEAVCDockingPanesRow@@H@Z
extern "C" int MS_ABI impl__OnResizeRow_CDockSite__UEAAHPEAVCDockingPanesRow__H_Z(void* pThis, void* pRow, int nOffset) {
    auto& site = Site(pThis);
    auto* row = AsRow(pRow);
    if (!row) return 0;
    const int change = row->Resize(nOffset);
    if (!row->IsVisible()) return 0;   // the site keeps its size
    MoveRowsAfter(site, site.m_lstDockBarRows.Find(row), change);
    return change;
}

// Symbol: ?OnShowRow@CDockSite@@UEAAXPEAU__POSITION@@H@Z
extern "C" void MS_ABI impl__OnShowRow_CDockSite__UEAAXPEAU__POSITION__H_Z(void* pThis, void* pos, int bShow) {
    if (bShow) Site(pThis).OnInsertRow(pos);
    else Site(pThis).OnRemoveRow(pos, TRUE);
}

// Symbol: ?OnSize@CDockSite@@IEAAXIHH@Z
extern "C" void MS_ABI impl__OnSize_CDockSite__IEAAXIHH_Z(void* pThis, unsigned int nType, int cx, int cy) {
    impl__Default_CWnd__IEAA_JXZ(&Site(pThis));
}

// Symbol: ?PaneFromPoint@CDockSite@@UEAAPEAVCPane@@VCPoint@@@Z
extern "C" void* MS_ABI impl__PaneFromPoint_CDockSite__UEAAPEAVCPane__VCPoint___Z(void* pThis, long long pt) {
    for (auto* bar : Bars(Site(pThis)))
        if (::PtInRect(WindowRect(*bar), Unpack(pt))) return bar;
    return nullptr;
}

// Symbol: ?RectSideFromPoint@CDockSite@@SAHAEBVCRect@@AEBVCPoint@@@Z
extern "C" int MS_ABI impl__RectSideFromPoint_CDockSite__SAHAEBVCRect__AEBVCPoint___Z(const CRect* pRect, const CPoint* pPoint) {
    const int left = pPoint->x - pRect->left, right = pRect->right - pPoint->x;
    const int top = pPoint->y - pRect->top, bottom = pRect->bottom - pPoint->y;
    const int nearest = (std::min)({left, right, top, bottom});
    if (nearest == left) return HTLEFT;
    if (nearest == right) return HTRIGHT;
    return nearest == top ? HTTOP : HTBOTTOM;
}

// Symbol: ?RemovePane@CDockSite@@UEAAXPEAVCPane@@W4AFX_DOCK_METHOD@@@Z
extern "C" void MS_ABI impl__RemovePane_CDockSite__UEAAXPEAVCPane__W4AFX_DOCK_METHOD___Z(void* pThis, CPane* pWnd, int dockMethod) {
    auto& site = Site(pThis);
    const RowPosition pos = pWnd ? site.m_lstControlBars.Find(pWnd) : nullptr;
    if (pos == nullptr) return;
    site.m_lstControlBars.RemoveAt(pos);
    if (auto* row = FindRow(site, pWnd)) row->RemovePane(pWnd);
}

// Symbol: ?RemoveRow@CDockSite@@QEAAXPEAVCDockingPanesRow@@@Z
extern "C" void MS_ABI impl__RemoveRow_CDockSite__QEAAXPEAVCDockingPanesRow___Z(void* pThis, void* pRow) {
    auto& site = Site(pThis);
    auto* row = AsRow(pRow);
    RowPosition pos = row ? site.m_lstDockBarRows.Find(row) : nullptr;
    if (pos == nullptr) return;
    if (row->IsVisible()) {
        const RowChange changing;
        ResizeByOffset(site, -row->m_nRowHeight, TRUE);
    }
    site.OnRemoveRow(FromPosition(pos), FALSE);
    pos = site.m_lstDockBarRows.Find(row);
    if (pos != nullptr) site.m_lstDockBarRows.RemoveAt(pos);
    delete row;
}

// Symbol: ?ReplacePane@CDockSite@@QEAAHPEAVCPane@@0@Z
extern "C" int MS_ABI impl__ReplacePane_CDockSite__QEAAHPEAVCPane__0_Z(void* pThis, CPane* pOldBar, CPane* pNewBar) {
    auto& bars = Site(pThis).m_lstControlBars;
    const RowPosition pos = pOldBar && pNewBar ? bars.Find(pOldBar) : nullptr;
    if (pos == nullptr) return FALSE;
    bars.SetAt(pos, pNewBar);
    return TRUE;
}

// Symbol: ?RepositionPanes@CDockSite@@UEAAXAEAVCRect@@@Z
extern "C" void MS_ABI impl__RepositionPanes_CDockSite__UEAAXAEAVCRect___Z(void* pThis, CRect* pRectNew) {
    const auto& site = Site(pThis);
    if (!pRectNew) return;
    const CSize size = WindowRect(site).Size();
    const int width = pRectNew->Width() - size.cx, height = pRectNew->Height() - size.cy;
    for (auto* row : Rows(site)) {
        if (!width && !height) row->ExpandStretchedPanesRect();
        if (width) row->RepositionPanes(*pRectNew, WMSZ_RIGHT, width > 0, std::abs(width));
        if (height) row->RepositionPanes(*pRectNew, WMSZ_BOTTOM, height > 0, std::abs(height));
    }
}

// Symbol: ?RowFromPane@CDockSite@@IEBAPEAVCDockingPanesRow@@PEAVCBasePane@@@Z
extern "C" void* MS_ABI impl__RowFromPane_CDockSite__IEBAPEAVCDockingPanesRow__PEAVCBasePane___Z(const void* pThis, CBasePane* pBar) {
    return pBar ? FindRow(Site(pThis), pBar) : nullptr;
}

// Symbol: ?RowFromPoint@CDockSite@@IEBAPEAVCDockingPanesRow@@VCPoint@@AEA_N@Z
extern "C" void* MS_ABI impl__RowFromPoint_CDockSite__IEBAPEAVCDockingPanesRow__VCPoint__AEA_N_Z(
    const void* pThis, long long pt, bool* pbOuterRow) {
    return RowFromPoint(Site(pThis), Unpack(pt), *pbOuterRow);
}

// Symbol: ?ShowRow@CDockSite@@QEAAXPEAVCDockingPanesRow@@HH@Z
extern "C" void MS_ABI impl__ShowRow_CDockSite__QEAAXPEAVCDockingPanesRow__HH_Z(void* pThis, void* pRow, int bShow, int bAdjustLayout) {
    auto& site = Site(pThis);
    auto* row = AsRow(pRow);
    const RowPosition pos = row ? site.m_lstDockBarRows.Find(row) : nullptr;
    if (pos == nullptr) return;
    site.OnShowRow(FromPosition(pos), bShow);
    ResizeByOffset(site, bShow ? row->m_nRowHeight : -row->m_nRowHeight, bAdjustLayout);
}

// Symbol: ?SwapRows@CDockSite@@QEAAXPEAVCDockingPanesRow@@0@Z
extern "C" void MS_ABI impl__SwapRows_CDockSite__QEAAXPEAVCDockingPanesRow__0_Z(void* pThis, void* pFirstRow, void* pSecondRow) {
    auto& site = Site(pThis);
    auto& rows = site.m_lstDockBarRows;
    auto *first = AsRow(pFirstRow), *second = AsRow(pSecondRow);
    const RowPosition firstPos = first ? rows.Find(first) : nullptr, secondPos = second ? rows.Find(second) : nullptr;
    if (firstPos == nullptr || secondPos == nullptr) return;
    // Only visible neighbors, but hidden rows may lie between them.
    const auto neighbor = [&](bool forward) {
        RowPosition pos = firstPos;
        for (forward ? rows.GetNext(pos) : rows.GetPrev(pos); pos != nullptr;) {
            auto* row = AsRow(forward ? rows.GetNext(pos) : rows.GetPrev(pos));
            if (row->IsVisible()) return row;
        }
        return static_cast<CDockingPanesRow*>(nullptr);
    };
    int direction = 0;
    if (neighbor(true) == second) direction = 1;
    else if (neighbor(false) == second) direction = -1;
    if (!direction) return;
    second->Move(-direction * first->m_nRowHeight);
    first->Move(direction * second->m_nRowHeight);
    rows.SetAt(firstPos, second);
    rows.SetAt(secondPos, first);
    site.FixupVirtualRects();
}
