// CSplitterWnd: a window that divides its client area into rows and columns of panes.
//
// Rows and columns behave alike, so most of the work is written once for a Side: the
// rows with their horizontal bars, or the columns with their vertical bars.
#define OPENMFC_APPCORE_IMPL

#include "detail/WindowMessageSupport.h"
#include "openmfc/afxole.h"

#include <algorithm>

extern "C" int MS_ABI impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(const CObject* pThis, const CRuntimeClass* pClass);
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CView__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CScrollView__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CWnd__SAPEAUCRuntimeClass__XZ();
extern "C" void MS_ABI impl__AfxThrowResourceException__YAXXZ();
extern "C" int MS_ABI impl__AfxEndDeferRegisterClass__YAHJ_Z(long fToRegister);
extern "C" HINSTANCE MS_ABI impl__AfxFindResourceHandle__YAPEAUHINSTANCE____PEB_W0_Z(const wchar_t* lpszResource, const wchar_t* lpszType);
extern "C" void MS_ABI impl__Draw3dRect_CDC__QEAAXPEBUtagRECT__KK_Z(CDC* pThis, const RECT* lpRect, unsigned long clrTopLeft, unsigned long clrBottomRight);
extern "C" void MS_ABI impl__FillSolidRect_CDC__QEAAXPEBUtagRECT__K_Z(CDC* pThis, const RECT* lpRect, unsigned long clr);
extern "C" CBrush* MS_ABI impl__GetHalftoneBrush_CDC__SAPEAVCBrush__XZ();

// Defined below.
extern "C" CWnd* MS_ABI impl__GetSizingParent_CSplitterWnd__IEAAPEAVCWnd__XZ(CSplitterWnd* pThis);
extern "C" void MS_ABI impl__SetScrollStyle_CSplitterWnd__QEAAXK_Z(CSplitterWnd* pThis, unsigned long dwStyle);

namespace {

// Hit test codes. DoKeyboardSplit passes them to StartTracking, and programs compare them.
constexpr int kNothing = 0;
constexpr int kRowBox = 1;              // the box above the vertical scroll bar
constexpr int kColumnBox = 2;           // the box left of the horizontal scroll bar
constexpr int kBothBoxes = 3;           // keyboard only
constexpr int kFirstRowBar = 101;
constexpr int kFirstColumnBar = 201;
constexpr int kFirstCrossing = 301;
constexpr int kBars = 15;               // at most 16 rows and 16 columns

constexpr UINT kFirstHScroll = 0xEA00;  // AFX_IDW_HSCROLL_FIRST
constexpr UINT kFirstVScroll = 0xEA10;  // AFX_IDW_VSCROLL_FIRST
constexpr UINT kSizeBox = 0xEA20;       // AFX_IDW_SIZE_BOX
constexpr DWORD kDynamicSplit = 0x0001; // SPLS_DYNAMIC_SPLIT
constexpr UINT kInitialUpdate = 0x0364; // WM_INITIALUPDATE
constexpr WORD kCrossingCursor = 30979; // AFX_IDC_SMALLARROWS
constexpr WORD kRowCursor = 30980;      // AFX_IDC_HSPLITBAR
constexpr WORD kColumnCursor = 30981;   // AFX_IDC_VSPLITBAR
constexpr long kRegisterMdiFrame = 4;   // AFX_WNDMDIFRAME_REG
constexpr int kKeyboardStep = 16;

using Part = CSplitterWnd::CRowColInfo;

// What a hit test code means: the bar of a row, of a column, or both.
struct Hit {
    int row = -1, column = -1;          // the pane before the bar
    bool rowBox = false, columnBox = false;

    explicit Hit(int code) {
        rowBox = code == kRowBox || code == kBothBoxes;
        columnBox = code == kColumnBox || code == kBothBoxes;
        if (code >= kFirstRowBar && code < kFirstRowBar + kBars) row = code - kFirstRowBar;
        if (code >= kFirstColumnBar && code < kFirstColumnBar + kBars) column = code - kFirstColumnBar;
        if (code >= kFirstCrossing && code < kFirstCrossing + kBars * kBars) {
            row = (code - kFirstCrossing) / kBars;
            column = (code - kFirstCrossing) % kBars;
        }
    }
    bool MovesRow() const { return rowBox || row >= 0; }
    bool MovesColumn() const { return columnBox || column >= 0; }
};

// The rows or the columns of a splitter.
class Side {
public:
    Side(const CSplitterWnd* splitter, bool rows)
        : window(const_cast<CSplitterWnd*>(splitter)), rows(rows),
          count(rows ? window->m_nRows : window->m_nCols), maximum(rows ? window->m_nMaxRows : window->m_nMaxCols),
          parts(rows ? window->m_pRowInfo : window->m_pColInfo),
          splitter(rows ? window->m_cySplitter : window->m_cxSplitter),
          share(rows ? window->m_cyBorderShare : window->m_cxBorderShare),
          gap(rows ? window->m_cySplitterGap : window->m_cxSplitterGap),
          border(rows ? window->m_cyBorder : window->m_cxBorder),
          // The scroll bars that belong to one part each: vertical ones for rows.
          hasBars(rows ? window->m_bHasVScroll : window->m_bHasHScroll) {}

    Side Other() const { return Side(window, !rows); }
    int BarId(int index) const { return static_cast<int>((rows ? kFirstVScroll : kFirstHScroll) + index); }
    int PaneId(int index, int other) const { return rows ? window->IdFromRowCol(index, other) : window->IdFromRowCol(other, index); }
    CWnd* Pane(int index, int other) const { return window->GetDlgItem(PaneId(index, other)); }

    bool HasBox() const { return hasBars && count < maximum; }
    // The box takes the start of the first scroll bar.
    int BoxSpace(int index) const { return index == 0 && HasBox() ? splitter : 0; }

    // Where a part starts, measured from the border.
    int Offset(int index) const {
        int offset = 0;
        for (int i = 0; i < index && i < maximum; ++i) offset += parts[i].nCurSize + gap;
        return offset;
    }

    void Create(int newCount, int newMaximum, int size) {
        delete[] parts;
        parts = nullptr;
        parts = new Part[newMaximum];
        std::fill_n(parts, newMaximum, Part{size, size, -1});
        count = newCount;
        maximum = newMaximum;
    }

    void Arrange(int available);
    bool Split(int position);
    void Delete(int index);
    void Track(int position, int index);

private:
    void Undo(int index, int panes);

    CSplitterWnd* window;

public:
    const bool rows;
    int& count;
    int& maximum;
    Part*& parts;
    const int splitter, share, gap, border;
    const BOOL hasBars;
};

bool IsView(const CWnd* pane) {
    return pane && impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(pane, impl__GetThisClass_CView__SAPEAUCRuntimeClass__XZ());
}

DWORD Style(const CWnd* window) { return static_cast<DWORD>(::GetWindowLongW(window->m_hWnd, GWL_STYLE)); }
int VScrollWidth() { return ::GetSystemMetrics(SM_CXVSCROLL); }
int HScrollHeight() { return ::GetSystemMetrics(SM_CYHSCROLL); }
CPoint Unpack(long long point) { return CPoint(static_cast<int>(point), static_cast<int>(point >> 32)); }

CRect ClientRect(const CWnd* window) {
    RECT rect{};
    ::GetClientRect(window->m_hWnd, &rect);
    return CRect(rect);
}

// Every part but the last gets its ideal size as long as the next one keeps its minimum.
// The part where the space runs out gets the rest, and nothing is left for those after it.
void Side::Arrange(int available) {
    if (!parts) return;
    int left = (std::max)(available, 0);
    for (int i = 0; i < count; ++i) {
        Part& part = parts[i];
        if (i == count - 1) {
            part.nCurSize = left;
            break;
        }
        if (part.nIdealSize < part.nMinSize) part.nIdealSize = 0;
        const int rest = left - part.nIdealSize - gap;
        if (left == 0) {
            part.nCurSize = 0;
        } else if (rest > 0 && rest >= parts[i + 1].nMinSize) {
            part.nCurSize = part.nIdealSize;
            left = rest;
        } else {
            // The bar behind the part stays visible at the edge.
            const int bar = gap - 2;
            part.nCurSize = left > bar ? left - bar : left;
            left = 0;
        }
    }
}

bool Side::Split(int position) {
    if (!parts || count < 1 || count >= maximum) return false;
    const int last = count - 1, added = count;
    const int before = position - border;
    const int after = parts[last].nCurSize - before - splitter;
    if (before < parts[last].nMinSize || after < parts[added].nMinSize) return false;
    if (hasBars && !window->CreateScrollBarCtrl(rows ? SBS_VERT : SBS_HORZ, BarId(added))) return false;

    ++count;
    const Side other = Other();
    for (int i = 0; i < other.count; ++i) {
        const int across = other.parts[i].nCurSize;
        const SIZE size = {rows ? across : after, rows ? after : across};
        if (!window->CreateView(rows ? added : i, rows ? i : added, window->m_pDynamicViewClass, size, nullptr)) {
            Undo(added, i);
            return false;
        }
    }
    parts[last].nIdealSize = before;
    parts[added].nIdealSize = after;
    window->RecalcLayout();
    return true;
}

void Side::Undo(int index, int panes) {
    while (panes-- > 0) window->DeleteView(rows ? index : panes, rows ? panes : index);
    if (hasBars)
        if (HWND bar = ::GetDlgItem(window->m_hWnd, BarId(index))) ::DestroyWindow(bar);
    --count;
}

void Side::Delete(int index) {
    if (index < 0 || index >= count) return;
    int row, column;
    if (window->GetActivePane(&row, &column) && (rows ? row : column) == index) {
        const int next = (index + 1) % count;
        window->SetActivePane(rows ? next : row, rows ? column : next, nullptr);
    }
    // The parts behind it take the numbers of the ones before them.
    const int others = Other().count;
    for (int other = 0; other < others; ++other) {
        window->DeleteView(rows ? index : other, rows ? other : index);
        for (int i = index + 1; i < count; ++i)
            if (CWnd* pane = Pane(i, other)) ::SetWindowLongPtrW(pane->m_hWnd, GWLP_ID, PaneId(i - 1, other));
    }
    if (HWND bar = ::GetDlgItem(window->m_hWnd, BarId(index))) ::DestroyWindow(bar);
    for (int i = index + 1; i < count; ++i)
        if (HWND bar = ::GetDlgItem(window->m_hWnd, BarId(i))) ::SetWindowLongPtrW(bar, GWLP_ID, BarId(i - 1));
    --count;
    window->RecalcLayout();
}

void Side::Track(int position, int index) {
    if (!parts || index < 0 || index >= count) return;
    Part& part = parts[index];
    const int size = position - border - Offset(index);
    const bool dynamic = (Style(window) & kDynamicSplit) != 0;
    const auto remove = [&](int which) { rows ? window->DeleteRow(which) : window->DeleteColumn(which); };
    if (size < part.nMinSize) {
        part.nIdealSize = 0;
        if (dynamic) remove(index);
        return;
    }
    part.nIdealSize = size;
    if (dynamic && index + 1 < count && size + parts[index + 1].nMinSize > part.nCurSize + parts[index + 1].nCurSize)
        remove(index + 1);
}

// Collects the moves of the children, so that they happen together.
class Mover {
public:
    Mover(CSplitterWnd* parent, int count) : parent_(parent->m_hWnd), moves_(::BeginDeferWindowPos((std::max)(count, 1))) {}
    ~Mover() {
        if (moves_) ::EndDeferWindowPos(moves_);
    }
    Mover(const Mover&) = delete;
    Mover& operator=(const Mover&) = delete;

    void Move(HWND child, int x, int y, int width, int height) {
        if (!child) return;
        width = (std::max)(width, 0);
        height = (std::max)(height, 0);
        RECT now;
        ::GetWindowRect(child, &now);
        ::MapWindowPoints(nullptr, parent_, reinterpret_cast<POINT*>(&now), 2);
        const RECT target = {x, y, x + width, y + height};
        if (::EqualRect(&now, &target)) return;
        const UINT flags = SWP_NOACTIVATE | SWP_NOZORDER;
        if (moves_) moves_ = ::DeferWindowPos(moves_, child, nullptr, x, y, width, height, flags);
        else ::SetWindowPos(child, nullptr, x, y, width, height, flags);
    }

    void MoveBar(HWND bar, int x, int y, int width, int height) {
        if (!bar) return;
        // A scroll bar without room would draw outside of itself. Its border prevents that.
        const bool empty = width <= 1 || height <= 1;
        CWnd::ModifyStyle(bar, empty ? 0 : WS_BORDER, empty ? WS_BORDER : 0, 0);
        Move(bar, x, y, width, height);
    }

private:
    HWND parent_;
    HDWP moves_;
};

HCURSOR SplitCursor(WORD id, const wchar_t* fallback) {
    const auto name = MAKEINTRESOURCEW(id);
    HCURSOR cursor = ::LoadCursorW(impl__AfxFindResourceHandle__YAPEAUHINSTANCE____PEB_W0_Z(name, RT_GROUP_CURSOR), name);
    return cursor ? cursor : ::LoadCursorW(nullptr, fallback);
}

// Moves a bar that the user drags, one axis at a time.
void MoveTracker(CSplitterWnd* splitter, CRect& tracker, int x, int y) {
    if (!x && !y) return;
    splitter->OnInvertTracker(tracker);
    tracker.OffsetRect(x, y);
    splitter->OnInvertTracker(tracker);
}

// Sends the message of a shared scroll bar to all panes that it scrolls. Every pane
// starts from the same position, because each of them moves the bar.
void ScrollPanes(CSplitterWnd* splitter, UINT message, UINT code, UINT position, CScrollBar* bar) {
    if (!bar) return;
    const Side bars(splitter, message == WM_VSCROLL);
    const Side panes = bars.Other();
    const int index = ::GetDlgCtrlID(bar->m_hWnd) - bars.BarId(0);
    if (index < 0 || index >= bars.count) return;
    const int start = ::GetScrollPos(bar->m_hWnd, SB_CTL);
    for (int i = 0; i < panes.count; ++i) {
        if (i > 0) ::SetScrollPos(bar->m_hWnd, SB_CTL, start, FALSE);
        if (CWnd* pane = bars.Pane(index, i))
            ::SendMessageW(pane->m_hWnd, message, MAKEWPARAM(code, position), reinterpret_cast<LPARAM>(bar->m_hWnd));
    }
}

} // namespace

// ---------------------------------------------------------------------------
// Creation
// ---------------------------------------------------------------------------

CSplitterWnd::CSplitterWnd()
    :m_pDynamicViewClass(nullptr),m_nMaxRows(0),m_nMaxCols(0),
     m_cxSplitter(7),m_cySplitter(7),m_cxBorderShare(0),m_cyBorderShare(0),
     m_cxSplitterGap(7),m_cySplitterGap(7),m_cxBorder(2),m_cyBorder(2),
     m_nRows(0),m_nCols(0),m_bHasHScroll(FALSE),m_bHasVScroll(FALSE),
     m_pColInfo(nullptr),m_pRowInfo(nullptr),m_bTracking(FALSE),m_bTracking2(FALSE),
     m_ptTrackOffset(0,0),m_rectLimit(0,0,0,0),m_rectTracker(0,0,0,0),
     m_rectTracker2(0,0,0,0),m_htTrack(0)
{}

CSplitterWnd::~CSplitterWnd() {
    delete[] m_pRowInfo;
    delete[] m_pColInfo;
    m_pRowInfo = m_pColInfo = nullptr;
}

// Symbol: ?CreateCommon@CSplitterWnd@@IEAAHPEAVCWnd@@UtagSIZE@@KI@Z
extern "C" int MS_ABI impl__CreateCommon_CSplitterWnd__IEAAHPEAVCWnd__UtagSIZE__KI_Z(CSplitterWnd* pThis, CWnd* pParentWnd, SIZE sizeMin, unsigned long dwStyle, unsigned int nID)
{
    Side rows(pThis, true), columns(pThis, false);
    rows.Create(rows.count, rows.maximum, sizeMin.cy);
    columns.Create(columns.count, columns.maximum, sizeMin.cx);

    // The splitter has scroll bar controls and draws its border itself.
    impl__AfxEndDeferRegisterClass__YAHJ_Z(kRegisterMdiFrame);
    if (!pThis->CreateEx(0, L"AfxMDIFrame140u", nullptr, dwStyle & ~(WS_HSCROLL | WS_VSCROLL | WS_BORDER), 0, 0, 0, 0,
                         pParentWnd ? pParentWnd->m_hWnd : nullptr, reinterpret_cast<HMENU>(static_cast<UINT_PTR>(nID)), nullptr))
        return FALSE;
    try {
        impl__SetScrollStyle_CSplitterWnd__QEAAXK_Z(pThis, dwStyle);
    } catch (CException* error) {
        error->Delete();
        pThis->DestroyWindow();
        return FALSE;
    }
    return TRUE;
}

BOOL CSplitterWnd::Create(CWnd* pParentWnd, int nMaxRows, int nMaxCols,
                           SIZE sizeMin, CCreateContext* pContext, DWORD dwStyle, UINT nID) {
    if (nMaxRows < 1 || nMaxCols < 1) return FALSE;
    m_nMaxRows = nMaxRows;
    m_nMaxCols = nMaxCols;
    m_nRows = m_nCols = 1;
    if (!impl__CreateCommon_CSplitterWnd__IEAAHPEAVCWnd__UtagSIZE__KI_Z(this, pParentWnd, sizeMin, dwStyle, nID)) return FALSE;
    m_pDynamicViewClass = pContext ? pContext->m_pNewViewClass : nullptr;
    if (!CreateView(0, 0, m_pDynamicViewClass, sizeMin, pContext)) {
        DestroyWindow();
        return FALSE;
    }
    return TRUE;
}

BOOL CSplitterWnd::CreateStatic(CWnd* pParentWnd, int nRows, int nCols, DWORD dwStyle, UINT nID) {
    if (nRows < 0 || nCols < 0) return FALSE;
    m_nRows = m_nMaxRows = nRows;
    m_nCols = m_nMaxCols = nCols;
    return impl__CreateCommon_CSplitterWnd__IEAAHPEAVCWnd__UtagSIZE__KI_Z(this, pParentWnd, SIZE{0, 0}, dwStyle, nID);
}

BOOL CSplitterWnd::CreateView(int row, int col, CRuntimeClass* pViewClass, SIZE sizeInit, CCreateContext* pContext) {
    if (row < 0 || row >= m_nRows || col < 0 || col >= m_nCols || !m_pRowInfo || !m_pColInfo) return FALSE;
    m_pColInfo[col].nIdealSize = sizeInit.cx;
    m_pRowInfo[row].nIdealSize = sizeInit.cy;

    // Without a context the pane shows the document of the active one.
    CCreateContext context;
    if (!pContext) {
        CWnd* active = GetActivePane();
        if (IsView(active)) {
            context.m_pLastView = static_cast<CView*>(active);
            context.m_pCurrentDoc = context.m_pLastView->GetDocument();
            if (context.m_pCurrentDoc) context.m_pNewDocTemplate = context.m_pCurrentDoc->GetDocTemplate();
        }
    }

    CObject* object = nullptr;
    try {
        if (pViewClass) object = pViewClass->CreateObject();
    } catch (CException* error) {
        error->Delete();
    }
    if (!object) return FALSE;
    if (!impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(object, impl__GetThisClass_CWnd__SAPEAUCRuntimeClass__XZ())) {
        delete object;
        return FALSE;
    }

    auto* pane = static_cast<CWnd*>(object);
    const RECT rect = {0, 0, sizeInit.cx, sizeInit.cy};
    if (!pane->Create(nullptr, nullptr, WS_CHILD | WS_VISIBLE, rect, this, IdFromRowCol(row, col), pContext ? pContext : &context))
        return FALSE;   // the window has deleted the object
    if (!pContext) ::SendMessageW(pane->m_hWnd, kInitialUpdate, 0, 0);
    return TRUE;
}

BOOL CSplitterWnd::CreateScrollBarCtrl(DWORD style, UINT id) {
    return ::CreateWindowExW(0, L"SCROLLBAR", nullptr, style | WS_CHILD | WS_VISIBLE, 0, 0, 1, 1, m_hWnd,
                             reinterpret_cast<HMENU>(static_cast<UINT_PTR>(id)), AfxGetInstanceHandle(), nullptr) != nullptr;
}

// Symbol: ?OnNcCreate@CSplitterWnd@@IEAAHPEAUtagCREATESTRUCTW@@@Z
extern "C" int MS_ABI impl__OnNcCreate_CSplitterWnd__IEAAHPEAUtagCREATESTRUCTW___Z(CSplitterWnd* pThis, CREATESTRUCTW* lpcs)
{
    if (!pThis->Default()) return FALSE;
    // The panes have sunken borders of their own.
    if (HWND parent = ::GetParent(pThis->m_hWnd)) CWnd::ModifyStyleEx(parent, WS_EX_CLIENTEDGE, 0, SWP_FRAMECHANGED);
    return TRUE;
}

// ---------------------------------------------------------------------------
// Panes
// ---------------------------------------------------------------------------

CWnd* CSplitterWnd::GetPane(int row, int col) const { return GetDlgItem(IdFromRowCol(row, col)); }

CWnd* CSplitterWnd::GetActivePane(int* row, int* col) {
    CFrameWnd* frame = GetParentFrame();
    CWnd* active = frame ? frame->GetActiveView() : nullptr;
    if (!active) active = CWnd::FromHandle(::GetFocus());
    if (active && IsChildPane(active, row, col)) return active;
    if (row) *row = -1;
    if (col) *col = -1;
    return nullptr;
}

void CSplitterWnd::SetActivePane(int row, int col, CWnd* pWnd) {
    CWnd* pane = pWnd ? pWnd : GetPane(row, col);
    if (!pane) return;
    CFrameWnd* frame = IsView(pane) ? GetParentFrame() : nullptr;
    if (frame) frame->SetActiveView(static_cast<CView*>(pane));
    else pane->SetFocus();
}

void CSplitterWnd::DeleteView(int row, int col) {
    CWnd* pane = GetPane(row, col);
    CWnd* active = GetActivePane();
    if (!pane) return;
    if (active == pane) ActivateNext(FALSE);
    pane->DestroyWindow();
}

BOOL CSplitterWnd::SplitRow(int before) { return Side(this, true).Split(before); }
BOOL CSplitterWnd::SplitColumn(int before) { return Side(this, false).Split(before); }
void CSplitterWnd::DeleteRow(int row) { Side(this, true).Delete(row); }
void CSplitterWnd::DeleteColumn(int col) { Side(this, false).Delete(col); }

// ---------------------------------------------------------------------------
// Layout
// ---------------------------------------------------------------------------

void CSplitterWnd::GetInsideRect(CRect& rect) const {
    rect = ClientRect(this);
    rect.DeflateRect(m_cxBorder, m_cyBorder);
    if (m_bHasVScroll) rect.right -= VScrollWidth();
    if (m_bHasHScroll) rect.bottom -= HScrollHeight();
}

void CSplitterWnd::RecalcLayout() {
    if (!m_hWnd || !m_pRowInfo || !m_pColInfo) return;
    CRect inside;
    GetInsideRect(inside);
    Side rows(this, true), columns(this, false);
    columns.Arrange(inside.Width());
    rows.Arrange(inside.Height());

    if (HWND box = m_bHasHScroll && m_bHasVScroll ? ::GetDlgItem(m_hWnd, kSizeBox) : nullptr) {
        // The box sizes the parent when it lies in its corner, otherwise it only fills the space.
        const bool grip = impl__GetSizingParent_CSplitterWnd__IEAAPEAVCWnd__XZ(this) != nullptr;
        const DWORD filler = SBS_SIZEBOX | WS_DISABLED;
        if (CWnd::ModifyStyle(box, grip ? filler : SBS_SIZEGRIP, grip ? SBS_SIZEGRIP : filler, 0))
            ::InvalidateRect(box, nullptr, TRUE);
    }
    {
        const int vScroll = VScrollWidth(), hScroll = HScrollHeight();
        Mover mover(this, (m_nCols + 1) * (m_nRows + 1));
        if (m_bHasHScroll && m_bHasVScroll) mover.Move(::GetDlgItem(m_hWnd, kSizeBox), inside.right, inside.bottom, vScroll, hScroll);
        for (int c = 0; m_bHasHScroll && c < m_nCols; ++c) {
            const int box = columns.BoxSpace(c);
            mover.MoveBar(::GetDlgItem(m_hWnd, columns.BarId(c)), m_cxBorder + columns.Offset(c) + box, inside.bottom,
                          m_pColInfo[c].nCurSize - box, hScroll);
        }
        for (int r = 0; m_bHasVScroll && r < m_nRows; ++r) {
            const int box = rows.BoxSpace(r);
            mover.MoveBar(::GetDlgItem(m_hWnd, rows.BarId(r)), inside.right, m_cyBorder + rows.Offset(r) + box,
                          vScroll, m_pRowInfo[r].nCurSize - box);
        }
        for (int c = 0; c < m_nCols; ++c)
            for (int r = 0; r < m_nRows; ++r) {
                const HWND pane = ::GetDlgItem(m_hWnd, IdFromRowCol(r, c));
                CRect place(CPoint(m_cxBorder + columns.Offset(c), m_cyBorder + rows.Offset(r)),
                            CSize(m_pColInfo[c].nCurSize, m_pRowInfo[r].nCurSize));
                // A nested splitter and a pane with a sunken edge cover the border of this splitter.
                const auto* nested = static_cast<CWnd*>(CWnd::FromHandlePermanent(pane));
                if ((nested && nested->IsKindOf(RUNTIME_CLASS(CSplitterWnd))) ||
                    (::GetWindowLongPtrW(pane, GWL_EXSTYLE) & WS_EX_CLIENTEDGE)) place.InflateRect(m_cxBorder, m_cyBorder);
                mover.Move(pane, place.left, place.top, place.Width(), place.Height());
            }
    }
    DrawAllSplitBars(nullptr, inside.right, inside.bottom);
}

// Symbol: ?GetSizingParent@CSplitterWnd@@IEAAPEAVCWnd@@XZ
extern "C" CWnd* MS_ABI impl__GetSizingParent_CSplitterWnd__IEAAPEAVCWnd__XZ(CSplitterWnd* pThis)
{
    CWnd* parent = pThis->GetParent();
    if (!parent || (Style(parent) & (WS_THICKFRAME | WS_MAXIMIZE)) != WS_THICKFRAME) return nullptr;
    const CRect own = ClientRect(pThis), whole = ClientRect(parent);
    POINT corner = {own.right, own.bottom};
    ::MapWindowPoints(pThis->m_hWnd, parent->m_hWnd, &corner, 1);
    return corner.x == whole.right && corner.y == whole.bottom ? parent : nullptr;
}

// Symbol: ?GetScrollStyle@CSplitterWnd@@QEBAKXZ
extern "C" unsigned long MS_ABI impl__GetScrollStyle_CSplitterWnd__QEBAKXZ(const CSplitterWnd* pThis)
{
    return (pThis->m_bHasHScroll ? WS_HSCROLL : 0) | (pThis->m_bHasVScroll ? WS_VSCROLL : 0);
}

// Symbol: ?SetScrollStyle@CSplitterWnd@@QEAAXK@Z
extern "C" void MS_ABI impl__SetScrollStyle_CSplitterWnd__QEAAXK_Z(CSplitterWnd* pThis, unsigned long dwStyle)
{
    dwStyle &= WS_HSCROLL | WS_VSCROLL;
    if (dwStyle == impl__GetScrollStyle_CSplitterWnd__QEBAKXZ(pThis)) return;
    pThis->m_bHasHScroll = (dwStyle & WS_HSCROLL) != 0;
    pThis->m_bHasVScroll = (dwStyle & WS_VSCROLL) != 0;

    const auto bar = [pThis](UINT id, DWORD style) {
        HWND window = ::GetDlgItem(pThis->m_hWnd, id);
        if (!window) {
            if (!pThis->CreateScrollBarCtrl(style, id)) impl__AfxThrowResourceException__YAXXZ();
            window = ::GetDlgItem(pThis->m_hWnd, id);
        }
        return window;
    };
    for (bool rows : {false, true}) {
        const Side side(pThis, rows);
        for (int i = 0; i < side.count; ++i)
            ::ShowWindow(bar(side.BarId(i), rows ? SBS_VERT : SBS_HORZ), side.hasBars ? SW_SHOWNOACTIVATE : SW_HIDE);
    }
    if (pThis->m_bHasHScroll && pThis->m_bHasVScroll) bar(kSizeBox, SBS_SIZEBOX | WS_DISABLED);
    else if (HWND box = ::GetDlgItem(pThis->m_hWnd, kSizeBox)) ::DestroyWindow(box);
}

// ---------------------------------------------------------------------------
// Drawing
// ---------------------------------------------------------------------------

void CSplitterWnd::OnDraw(CDC* dc) {
    CRect inside;
    GetInsideRect(inside);
    if (Side(this, true).HasBox())
        OnDrawSplitter(dc, splitBox, CRect(inside.right, inside.top, inside.right + VScrollWidth(), inside.top + m_cySplitter));
    if (Side(this, false).HasBox())
        OnDrawSplitter(dc, splitBox, CRect(inside.left, inside.bottom, inside.left + m_cxSplitter, inside.bottom + HScrollHeight()));
    DrawAllSplitBars(dc, inside.right, inside.bottom);
}

void CSplitterWnd::DrawAllSplitBars(CDC* dc, int width, int height) {
    if (!m_pRowInfo || !m_pColInfo) return;
    const CRect client = ClientRect(this);
    const Side rows(this, true), columns(this, false);
    // The bars follow from their own size and the share of the borders, not from the gap.
    int left = m_cxBorder;
    for (int c = 0; c < m_nCols - 1; ++c) {
        left += m_pColInfo[c].nCurSize + m_cxBorderShare;
        if (left > width) break;
        OnDrawSplitter(dc, splitBar, CRect(left, client.top, left + m_cxSplitter, client.bottom));
        left += m_cxSplitter + m_cxBorderShare;
    }
    int top = m_cyBorder;
    for (int r = 0; r < m_nRows - 1; ++r) {
        top += m_pRowInfo[r].nCurSize + m_cyBorderShare;
        if (top > height) break;
        OnDrawSplitter(dc, splitBar, CRect(client.left, top, client.right, top + m_cySplitter));
        top += m_cySplitter + m_cyBorderShare;
    }
    // A border goes around each pane, and around the scroll bars next to the last ones.
    for (int c = 0; c < m_nCols; ++c) {
        const int left = columns.Offset(c), right = left + m_pColInfo[c].nCurSize + 2 * m_cxBorder;
        for (int r = 0; r < m_nRows; ++r) {
            const int top = rows.Offset(r), bottom = top + m_pRowInfo[r].nCurSize + 2 * m_cyBorder;
            OnDrawSplitter(dc, splitBorder, CRect(left, top, right + (c == m_nCols - 1 && m_bHasVScroll ? VScrollWidth() : 0),
                                                  bottom + (r == m_nRows - 1 && m_bHasHScroll ? HScrollHeight() : 0)));
        }
    }
}

void CSplitterWnd::OnDrawSplitter(CDC* pDC, ESplitType nType, const CRect& rect) {
    if (!pDC) {
        ::RedrawWindow(m_hWnd, rect, nullptr, RDW_INVALIDATE | RDW_NOCHILDREN);
        return;
    }
    CRect inner = rect;
    const COLORREF face = ::GetSysColor(COLOR_BTNFACE), shadow = ::GetSysColor(COLOR_BTNSHADOW);
    const COLORREF light = ::GetSysColor(COLOR_BTNHIGHLIGHT), frame = ::GetSysColor(COLOR_WINDOWFRAME);
    const auto edge = [&](COLORREF topLeft, COLORREF bottomRight) {
        impl__Draw3dRect_CDC__QEAAXPEBUtagRECT__KK_Z(pDC, inner, topLeft, bottomRight);
        inner.DeflateRect(1, 1);
    };
    if (nType == splitBorder) {
        edge(shadow, light);
        edge(frame, face);
        return;
    }
    if (nType == splitBox) {
        edge(face, frame);
        edge(light, shadow);
    }
    impl__FillSolidRect_CDC__QEAAXPEBUtagRECT__K_Z(pDC, inner, face);
}

void CSplitterWnd::OnInvertTracker(const CRect& rect) {
    HDC dc = ::GetDC(m_hWnd);
    if (!dc) return;
    CBrush* halftone = impl__GetHalftoneBrush_CDC__SAPEAVCBrush__XZ();
    HGDIOBJ old = halftone ? ::SelectObject(dc, halftone->m_hObject) : nullptr;
    ::PatBlt(dc, rect.left, rect.top, rect.Width(), rect.Height(), PATINVERT);
    if (old) ::SelectObject(dc, old);
    ::ReleaseDC(m_hWnd, dc);
}

// Symbol: ?OnPaint@CSplitterWnd@@IEAAXXZ
extern "C" void MS_ABI impl__OnPaint_CSplitterWnd__IEAAXXZ(CSplitterWnd* pThis)
{
    CPaintDC dc(pThis);
    pThis->OnDraw(&dc);
}

// Symbol: ?OnPrintClient@CSplitterWnd@@IEAA_JPEAVCDC@@I@Z
extern "C" __int64 MS_ABI impl__OnPrintClient_CSplitterWnd__IEAA_JPEAVCDC__I_Z(CSplitterWnd* pThis, CDC* pDC, unsigned int nFlags)
{
    if (!pDC) return -1;
    pThis->OnDraw(pDC);
    return 0;
}

// ---------------------------------------------------------------------------
// Tracking
// ---------------------------------------------------------------------------

int CSplitterWnd::HitTest(CPoint point) const {
    if (!m_pRowInfo || !m_pColInfo) return kNothing;
    CRect inside;
    GetInsideRect(inside);
    const Side rows(this, true), columns(this, false);
    if (rows.HasBox() && CRect(inside.right, inside.top, inside.right + VScrollWidth(), inside.top + m_cySplitter - 1).PtInRect(point))
        return kRowBox;
    if (columns.HasBox() && CRect(inside.left, inside.bottom, inside.left + m_cxSplitter - 1, inside.bottom + HScrollHeight()).PtInRect(point))
        return kColumnBox;

    CRect client = ClientRect(this);
    client.DeflateRect(m_cxBorder, m_cyBorder);
    if (!client.PtInRect(point)) return kNothing;
    const auto bar = [](const Side& side, int position) {
        for (int i = 0; i < side.count - 1; ++i) {
            const int start = side.border + side.Offset(i) + side.parts[i].nCurSize;
            if (position >= start && position < start + side.gap) return i;
        }
        return -1;
    };
    const int row = bar(rows, point.y), column = bar(columns, point.x);
    if (row >= 0 && column >= 0) return kFirstCrossing + row * kBars + column;
    if (row >= 0) return kFirstRowBar + row;
    return column >= 0 ? kFirstColumnBar + column : kNothing;
}

// The origin takes the borders the other way round. That only shows in programs
// that give them different sizes, and those expect it.
void CSplitterWnd::GetHitRect(int hit, CRect& rect) {
    const CRect client = ClientRect(this);
    rect.left = m_cyBorder;
    rect.top = m_cxBorder;
    rect.right = rect.left + client.Width() - 2 * m_cxBorder;
    rect.bottom = rect.top + client.Height() - 2 * m_cyBorder;
    const Hit what(hit);
    if (what.MovesRow() == what.MovesColumn()) return;

    const Side side(this, what.MovesRow());
    const int index = side.rows ? what.row : what.column;
    const int width = side.splitter + 1 - 2 * side.border;
    int start = side.rows ? rect.top : rect.left;
    if (index >= 0 && index < side.maximum) start += side.Offset(index) + side.parts[index].nCurSize + side.share + 1;
    (side.rows ? rect.top : rect.left) = start;
    (side.rows ? rect.bottom : rect.right) = start + width;
}

void CSplitterWnd::SetSplitCursor(int ht) {
    const Hit what(ht);
    HCURSOR cursor;
    if (what.MovesRow() && what.MovesColumn()) cursor = SplitCursor(kCrossingCursor, IDC_SIZEALL);
    else if (what.MovesRow()) cursor = SplitCursor(kRowCursor, IDC_SIZENS);
    else if (what.MovesColumn()) cursor = SplitCursor(kColumnCursor, IDC_SIZEWE);
    else cursor = ::LoadCursorW(nullptr, IDC_ARROW);
    ::SetCursor(cursor);
}

void CSplitterWnd::StartTracking(int hit) {
    if (hit == kNothing) return;
    const Hit what(hit);
    const bool both = what.MovesRow() && what.MovesColumn();

    GetInsideRect(m_rectLimit);
    const int width = m_rectLimit.Width(), height = m_rectLimit.Height();
    if (both) {
        GetHitRect(what.rowBox ? kRowBox : kFirstRowBar + what.row, m_rectTracker);
        GetHitRect(what.columnBox ? kColumnBox : kFirstColumnBar + what.column, m_rectTracker2);
    } else {
        GetHitRect(hit, m_rectTracker);
    }

    // The mouse holds the middle of the tracker. A bar moves between the start of its
    // pane and the end of the window.
    m_ptTrackOffset = CPoint(0, 0);
    if (what.MovesRow()) {
        const int size = m_rectTracker.Height();
        m_ptTrackOffset.y = -(size / 2);
        m_rectLimit.bottom -= size;
        if (what.row >= 0) m_rectLimit.top = m_cxBorder + Side(this, true).Offset(what.row);
    }
    if (what.MovesColumn()) {
        const int size = both ? m_rectTracker2.Width() : m_rectTracker.Width();
        m_ptTrackOffset.x = -(size / 2);
        m_rectLimit.right -= size;
        if (what.column >= 0) m_rectLimit.left = m_cyBorder + Side(this, false).Offset(what.column);
    }
    if (what.rowBox && what.columnBox) {
        m_rectTracker.OffsetRect(0, m_ptTrackOffset.y + height / 2);
        m_rectTracker2.OffsetRect(m_ptTrackOffset.x + width / 2, 0);
    }
    m_bTracking2 = both;

    CWnd* active = GetActivePane();
    if (IsView(active)) static_cast<CView*>(active)->OnActivateFrame(WA_INACTIVE, GetParentFrame());
    ::SetCapture(m_hWnd);
    SetFocus();
    // The tracker inverts what is on the screen, so everything has to be painted.
    ::RedrawWindow(m_hWnd, nullptr, nullptr, RDW_ALLCHILDREN | RDW_UPDATENOW);

    m_bTracking = TRUE;
    OnInvertTracker(m_rectTracker);
    if (m_bTracking2) OnInvertTracker(m_rectTracker2);
    m_htTrack = hit;
    SetSplitCursor(hit);
}

void CSplitterWnd::StopTracking(BOOL accept) {
    if (!m_bTracking) return;
    if (::GetCapture() == m_hWnd) ::ReleaseCapture();
    OnInvertTracker(m_rectTracker);
    if (m_bTracking2) OnInvertTracker(m_rectTracker2);
    const bool both = m_bTracking2 != FALSE;
    m_bTracking = m_bTracking2 = FALSE;

    CWnd* active = GetActivePane();
    // From the tracker to the end of the pane before it.
    m_rectTracker.OffsetRect(-1, -1);
    m_rectTracker2.OffsetRect(-1, -1);
    if (accept) {
        const Hit what(m_htTrack);
        const int y = m_rectTracker.top, x = both ? m_rectTracker2.left : m_rectTracker.left;
        if (what.rowBox) SplitRow(y);
        if (what.columnBox) SplitColumn(x);
        if (what.row >= 0) TrackRowSize(y, what.row);
        if (what.column >= 0) TrackColumnSize(x, what.column);
        if (what.row >= 0 || what.column >= 0) RecalcLayout();
    }
    // The pane may be gone, or another one may be active.
    if (GetActivePane() == active && active) {
        SetActivePane(-1, -1, active);
        active->SetFocus();
    }
}

void CSplitterWnd::TrackRowSize(int size, int row) { Side(this, true).Track(size, row); }
void CSplitterWnd::TrackColumnSize(int size, int col) { Side(this, false).Track(size, col); }

// Symbol: ?OnSetCursor@CSplitterWnd@@IEAAHPEAVCWnd@@II@Z
extern "C" int MS_ABI impl__OnSetCursor_CSplitterWnd__IEAAHPEAVCWnd__II_Z(CSplitterWnd* pThis, CWnd* pWnd, unsigned int nHitTest, unsigned int message)
{
    // OnMouseMove chooses the cursor over the splitter itself.
    if (nHitTest == HTCLIENT && pWnd == pThis && !pThis->m_bTracking) return TRUE;
    return static_cast<int>(pThis->Default());
}

// Symbol: ?OnMouseMove@CSplitterWnd@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnMouseMove_CSplitterWnd__IEAAXIVCPoint___Z(CSplitterWnd* pThis, unsigned int nFlags, long long ptPacked)
{
    CPoint point = Unpack(ptPacked);
    if (::GetCapture() != pThis->m_hWnd) pThis->StopTracking(FALSE);
    if (!pThis->m_bTracking) {
        pThis->SetSplitCursor(pThis->HitTest(point));
        return;
    }
    const CRect& limit = pThis->m_rectLimit;
    point += pThis->m_ptTrackOffset;
    point.x = (std::min)((std::max)(point.x, limit.left), limit.right);
    point.y = (std::min)((std::max)(point.y, limit.top), limit.bottom);
    const Hit what(pThis->m_htTrack);
    if (what.MovesRow()) MoveTracker(pThis, pThis->m_rectTracker, 0, point.y - pThis->m_rectTracker.top);
    if (what.MovesColumn()) {
        CRect& tracker = pThis->m_bTracking2 ? pThis->m_rectTracker2 : pThis->m_rectTracker;
        MoveTracker(pThis, tracker, point.x - tracker.left, 0);
    }
}

// Symbol: ?OnLButtonDown@CSplitterWnd@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonDown_CSplitterWnd__IEAAXIVCPoint___Z(CSplitterWnd* pThis, unsigned int nFlags, long long ptPacked)
{
    if (!pThis->m_bTracking) pThis->StartTracking(pThis->HitTest(Unpack(ptPacked)));
}

// Symbol: ?OnLButtonDblClk@CSplitterWnd@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonDblClk_CSplitterWnd__IEAAXIVCPoint___Z(CSplitterWnd* pThis, unsigned int nFlags, long long ptPacked)
{
    const Hit what(pThis->HitTest(Unpack(ptPacked)));
    pThis->StopTracking(FALSE);
    if (what.rowBox) pThis->SplitRow(pThis->m_pRowInfo[0].nCurSize / 2);
    if (what.columnBox) pThis->SplitColumn(pThis->m_pColInfo[0].nCurSize / 2);
    if ((what.row < 0 && what.column < 0) || !(Style(pThis) & kDynamicSplit)) return;

    // Of the two parts at the bar, the one with the active pane stays.
    int row = -1, column = -1;
    pThis->GetActivePane(what.row >= 0 ? &row : nullptr, what.column >= 0 ? &column : nullptr);
    if (what.row >= 0) pThis->DeleteRow(what.row == row ? row + 1 : what.row);
    if (what.column >= 0) pThis->DeleteColumn(what.column == column ? column + 1 : what.column);
}

// Symbol: ?OnLButtonUp@CSplitterWnd@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonUp_CSplitterWnd__IEAAXIVCPoint___Z(CSplitterWnd* pThis, unsigned int nFlags, long long ptPacked)
{
    pThis->StopTracking(TRUE);
}

// Symbol: ?OnCancelMode@CSplitterWnd@@IEAAXXZ
extern "C" void MS_ABI impl__OnCancelMode_CSplitterWnd__IEAAXXZ(CSplitterWnd* pThis)
{
    pThis->StopTracking(FALSE);
}

// Symbol: ?OnKeyDown@CSplitterWnd@@IEAAXIII@Z
extern "C" void MS_ABI impl__OnKeyDown_CSplitterWnd__IEAAXIII_Z(CSplitterWnd* pThis, unsigned int nChar, unsigned int nRepCnt, unsigned int nFlags)
{
    int x = 0, y = 0;
    switch (nChar) {
    case VK_ESCAPE: pThis->StopTracking(FALSE); return;
    case VK_RETURN: pThis->StopTracking(TRUE); return;
    case VK_LEFT: x = -kKeyboardStep; break;
    case VK_RIGHT: x = kKeyboardStep; break;
    case VK_UP: y = -kKeyboardStep; break;
    case VK_DOWN: y = kKeyboardStep; break;
    default: pThis->Default(); return;
    }
    if (!pThis->m_bTracking) return;
    // The tracker follows the mouse.
    const Hit what(pThis->m_htTrack);
    const CRect& limit = pThis->m_rectLimit;
    POINT cursor{};
    ::GetCursorPos(&cursor);
    ::ScreenToClient(pThis->m_hWnd, &cursor);
    if (what.MovesColumn()) cursor.x += x;
    if (what.MovesRow()) cursor.y += y;
    cursor.x = (std::min)((std::max)(cursor.x, static_cast<LONG>(limit.left)), static_cast<LONG>(limit.right));
    cursor.y = (std::min)((std::max)(cursor.y, static_cast<LONG>(limit.top)), static_cast<LONG>(limit.bottom));
    ::ClientToScreen(pThis->m_hWnd, &cursor);
    ::SetCursorPos(cursor.x, cursor.y);
}

// ---------------------------------------------------------------------------
// Other messages
// ---------------------------------------------------------------------------

// Symbol: ?OnSize@CSplitterWnd@@IEAAXIHH@Z
extern "C" void MS_ABI impl__OnSize_CSplitterWnd__IEAAXIHH_Z(CSplitterWnd* pThis, unsigned int nType, int cx, int cy)
{
    if (nType != SIZE_MINIMIZED && cx > 0 && cy > 0) pThis->RecalcLayout();
    pThis->Default();
}

// Symbol: ?OnDisplayChange@CSplitterWnd@@IEAAXXZ
extern "C" void MS_ABI impl__OnDisplayChange_CSplitterWnd__IEAAXXZ(CSplitterWnd* pThis)
{
    if (::IsWindowVisible(pThis->m_hWnd) && !::IsIconic(pThis->m_hWnd)) pThis->RecalcLayout();
}

// Symbol: ?OnSysCommand@CSplitterWnd@@IEAAXI_J@Z
extern "C" void MS_ABI impl__OnSysCommand_CSplitterWnd__IEAAXI_J_Z(CSplitterWnd* pThis, unsigned int nID, __int64 lParam)
{
    // The size box in the corner sizes the parent.
    CWnd* parent = (nID & 0xFFF0) == SC_SIZE ? impl__GetSizingParent_CSplitterWnd__IEAAPEAVCWnd__XZ(pThis) : nullptr;
    if (parent) ::SendMessageW(parent->m_hWnd, WM_SYSCOMMAND, nID, lParam);
    else pThis->Default();
}

BOOL CSplitterWnd::OnCommand(WPARAM wp, LPARAM lp) {
    if (CWnd::OnCommand(wp, lp)) return TRUE;
    // The frame returns zero for a command that it has passed on.
    CFrameWnd* frame = GetParentFrame();
    return frame && ::SendMessageW(frame->m_hWnd, WM_COMMAND, wp, lp) == 0;
}

BOOL CSplitterWnd::OnNotify(WPARAM wp, LPARAM lp, LRESULT* result) {
    if (CWnd::OnNotify(wp, lp, result)) return TRUE;
    CFrameWnd* frame = GetParentFrame();
    if (!frame) return FALSE;
    const LRESULT answer = ::SendMessageW(frame->m_hWnd, WM_NOTIFY, wp, lp);
    if (result) *result = answer;
    return TRUE;
}

// Symbol: ?OnHScroll@CSplitterWnd@@IEAAXIIPEAVCScrollBar@@@Z
extern "C" void MS_ABI impl__OnHScroll_CSplitterWnd__IEAAXIIPEAVCScrollBar___Z(CSplitterWnd* pThis, unsigned int nSBCode, unsigned int nPos, CScrollBar* pScrollBar)
{
    ScrollPanes(pThis, WM_HSCROLL, nSBCode, nPos, pScrollBar);
}

// Symbol: ?OnVScroll@CSplitterWnd@@IEAAXIIPEAVCScrollBar@@@Z
extern "C" void MS_ABI impl__OnVScroll_CSplitterWnd__IEAAXIIPEAVCScrollBar___Z(CSplitterWnd* pThis, unsigned int nSBCode, unsigned int nPos, CScrollBar* pScrollBar)
{
    ScrollPanes(pThis, WM_VSCROLL, nSBCode, nPos, pScrollBar);
}

// Symbol: ?OnMouseWheel@CSplitterWnd@@IEAAHIFVCPoint@@@Z
extern "C" int MS_ABI impl__OnMouseWheel_CSplitterWnd__IEAAHIFVCPoint___Z(CSplitterWnd* pThis, unsigned int fFlags, short zDelta, long long ptPacked)
{
    if (pThis->m_bTracking) return TRUE;
    const CRuntimeClass* scrollView = impl__GetThisClass_CScrollView__SAPEAUCRuntimeClass__XZ();
    for (int row = 0; row < pThis->m_nRows; ++row) {
        for (int col = 0; col < pThis->m_nCols; ++col) {
            CWnd* pane = pThis->GetPane(row, col);
            if (!pane || !impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(pane, scrollView)) continue;
            // A view with scroll bars of its own does not scroll with the others.
            CScrollBar* vertical = pane->GetScrollBarCtrl(SB_VERT);
            CScrollBar* horizontal = pane->GetScrollBarCtrl(SB_HORZ);
            if (!vertical && !horizontal) continue;
            // The next pane at a shared bar starts from the same position.
            if (col == pThis->m_nCols - 1) vertical = nullptr;
            if (row == pThis->m_nRows - 1) horizontal = nullptr;
            const int y = vertical ? ::GetScrollPos(vertical->m_hWnd, SB_CTL) : 0;
            const int x = horizontal ? ::GetScrollPos(horizontal->m_hWnd, SB_CTL) : 0;
            static_cast<CScrollView*>(pane)->DoMouseWheel(fFlags, zDelta, Unpack(ptPacked));
            if (vertical) ::SetScrollPos(vertical->m_hWnd, SB_CTL, y, FALSE);
            if (horizontal) ::SetScrollPos(horizontal->m_hWnd, SB_CTL, x, FALSE);
        }
    }
    return TRUE;
}

// ---------------------------------------------------------------------------
// Exports of the virtual functions
// ---------------------------------------------------------------------------

// Symbol: ?GetActivePane@CSplitterWnd@@UEAAPEAVCWnd@@PEAH0@Z
extern "C" void* MS_ABI impl__GetActivePane_CSplitterWnd__UEAAPEAVCWnd__PEAH0_Z(CSplitterWnd* pThis, int* pRow, int* pCol)
{
    return pThis->CSplitterWnd::GetActivePane(pRow, pCol);
}

// Symbol: ?OnDrawSplitter@CSplitterWnd@@MEAAXPEAVCDC@@W4ESplitType@1@AEBVCRect@@@Z
extern "C" void MS_ABI impl__OnDrawSplitter_CSplitterWnd__MEAAXPEAVCDC__W4ESplitType_1_AEBVCRect___Z(CSplitterWnd* pThis, CDC* pDC, int nType, const RECT* pRect)
{
    pThis->CSplitterWnd::OnDrawSplitter(pDC, static_cast<CSplitterWnd::ESplitType>(nType), CRect(*pRect));
}

// Symbol: ?CreateScrollBarCtrl@CSplitterWnd@@UEAAHKI@Z
extern "C" int MS_ABI impl__CreateScrollBarCtrl_CSplitterWnd__UEAAHKI_Z(CSplitterWnd* pThis, unsigned long dwStyle, unsigned int nID)
{
    return pThis->CSplitterWnd::CreateScrollBarCtrl(dwStyle, nID);
}

// Symbol: ?DeleteColumn@CSplitterWnd@@UEAAXH@Z
extern "C" void MS_ABI impl__DeleteColumn_CSplitterWnd__UEAAXH_Z(CSplitterWnd* pThis, int colDelete)
{
    pThis->CSplitterWnd::DeleteColumn(colDelete);
}

// Symbol: ?DeleteRow@CSplitterWnd@@UEAAXH@Z
extern "C" void MS_ABI impl__DeleteRow_CSplitterWnd__UEAAXH_Z(CSplitterWnd* pThis, int rowDelete)
{
    pThis->CSplitterWnd::DeleteRow(rowDelete);
}

// Symbol: ?DeleteView@CSplitterWnd@@UEAAXHH@Z
extern "C" void MS_ABI impl__DeleteView_CSplitterWnd__UEAAXHH_Z(CSplitterWnd* pThis, int row, int col)
{
    pThis->CSplitterWnd::DeleteView(row, col);
}

// Symbol: ?DrawAllSplitBars@CSplitterWnd@@MEAAXPEAVCDC@@HH@Z
extern "C" void MS_ABI impl__DrawAllSplitBars_CSplitterWnd__MEAAXPEAVCDC__HH_Z(CSplitterWnd* pThis, CDC* pDC, int cxInside, int cyInside)
{
    pThis->CSplitterWnd::DrawAllSplitBars(pDC, cxInside, cyInside);
}

// Symbol: ?GetHitRect@CSplitterWnd@@MEAAXHAEAVCRect@@@Z
extern "C" void MS_ABI impl__GetHitRect_CSplitterWnd__MEAAXHAEAVCRect___Z(CSplitterWnd* pThis, int ht, RECT* pRectHit)
{
    pThis->CSplitterWnd::GetHitRect(ht, *reinterpret_cast<CRect*>(pRectHit));
}

// Symbol: ?GetInsideRect@CSplitterWnd@@MEBAXAEAVCRect@@@Z
extern "C" void MS_ABI impl__GetInsideRect_CSplitterWnd__MEBAXAEAVCRect___Z(const CSplitterWnd* pThis, RECT* pRect)
{
    pThis->CSplitterWnd::GetInsideRect(*reinterpret_cast<CRect*>(pRect));
}

// Symbol: ?HitTest@CSplitterWnd@@MEBAHVCPoint@@@Z
extern "C" int MS_ABI impl__HitTest_CSplitterWnd__MEBAHVCPoint___Z(const CSplitterWnd* pThis, long long ptPacked)
{
    return pThis->CSplitterWnd::HitTest(Unpack(ptPacked));
}

// Symbol: ?OnCommand@CSplitterWnd@@MEAAH_K_J@Z
extern "C" int MS_ABI impl__OnCommand_CSplitterWnd__MEAAH_K_J_Z(CSplitterWnd* pThis, unsigned __int64 wParam, __int64 lParam)
{
    return pThis->CSplitterWnd::OnCommand(wParam, lParam);
}

// Symbol: ?OnDraw@CSplitterWnd@@MEAAXPEAVCDC@@@Z
extern "C" void MS_ABI impl__OnDraw_CSplitterWnd__MEAAXPEAVCDC___Z(CSplitterWnd* pThis, CDC* pDC)
{
    pThis->CSplitterWnd::OnDraw(pDC);
}

// Symbol: ?OnNotify@CSplitterWnd@@MEAAH_K_JPEA_J@Z
extern "C" int MS_ABI impl__OnNotify_CSplitterWnd__MEAAH_K_JPEA_J_Z(CSplitterWnd* pThis, unsigned __int64 wParam, __int64 lParam, __int64* pResult)
{
    return pThis->CSplitterWnd::OnNotify(wParam, lParam, pResult);
}

// Symbol: ?SplitRow@CSplitterWnd@@UEAAHH@Z
extern "C" int MS_ABI impl__SplitRow_CSplitterWnd__UEAAHH_Z(CSplitterWnd* pThis, int cyBefore)
{
    return pThis->CSplitterWnd::SplitRow(cyBefore);
}

// Symbol: ?SplitColumn@CSplitterWnd@@UEAAHH@Z
extern "C" int MS_ABI impl__SplitColumn_CSplitterWnd__UEAAHH_Z(CSplitterWnd* pThis, int cxBefore)
{
    return pThis->CSplitterWnd::SplitColumn(cxBefore);
}

// Symbol: ?StartTracking@CSplitterWnd@@MEAAXH@Z
extern "C" void MS_ABI impl__StartTracking_CSplitterWnd__MEAAXH_Z(CSplitterWnd* pThis, int ht)
{
    pThis->CSplitterWnd::StartTracking(ht);
}

// Symbol: ?StopTracking@CSplitterWnd@@MEAAXH@Z
extern "C" void MS_ABI impl__StopTracking_CSplitterWnd__MEAAXH_Z(CSplitterWnd* pThis, int bAccept)
{
    pThis->CSplitterWnd::StopTracking(bAccept);
}

// Symbol: ?TrackColumnSize@CSplitterWnd@@MEAAXHH@Z
extern "C" void MS_ABI impl__TrackColumnSize_CSplitterWnd__MEAAXHH_Z(CSplitterWnd* pThis, int x, int col)
{
    pThis->CSplitterWnd::TrackColumnSize(x, col);
}

// Symbol: ?TrackRowSize@CSplitterWnd@@MEAAXHH@Z
extern "C" void MS_ABI impl__TrackRowSize_CSplitterWnd__MEAAXHH_Z(CSplitterWnd* pThis, int y, int row)
{
    pThis->CSplitterWnd::TrackRowSize(y, row);
}

extern "C" const AFX_MSGMAP* MS_ABI impl__GetThisMessageMap_CSplitterWnd__KAPEBUAFX_MSGMAP__XZ();
const AFX_MSGMAP* CSplitterWnd::GetThisMessageMap() {return impl__GetThisMessageMap_CSplitterWnd__KAPEBUAFX_MSGMAP__XZ();}
const AFX_MSGMAP* CSplitterWnd::GetMessageMap() const {return CSplitterWnd::GetThisMessageMap();}
