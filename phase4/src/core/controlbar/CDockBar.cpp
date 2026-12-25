#define OPENMFC_APPCORE_IMPL

#include "detail/CControlBarInfoSupport.h"
#include "detail/ClassicDockingSupport.h"
#include "detail/ControlBarLayoutSupport.h"
#include "detail/DockContextSupport.h"
#include "detail/MessageMapEntries.h"
#include "openmfc/afxole.h"

#include <uxtheme.h>
#include <vssym32.h>

#include <algorithm>
#include <cstddef>
#include <new>
#include <vector>

extern "C" CRuntimeClass* impl__GetThisClass_CDockBar__SAPEAUCRuntimeClass__XZ();
extern "C" int MS_ABI impl__AfxEndDeferRegisterClass__YAHJ_Z(long classes);
extern "C" void MS_ABI impl__AfxSetWindowText__YAXPEAUHWND____PEB_W_Z(HWND window, const wchar_t* text);
extern "C" void MS_ABI impl__EraseNonClient_CControlBar__QEAAXXZ(CControlBar* bar);
extern "C" CFrameWnd* MS_ABI impl__GetDockingFrame_CControlBar__QEBAPEAVCFrameWnd__XZ(const CControlBar* bar);
extern "C" void MS_ABI impl__OnWindowPosChanging_CControlBar__QEAAXPEAUtagWINDOWPOS___Z(CControlBar* bar, WINDOWPOS* position);

using openmfc::detail::dock::DockContext;
using openmfc::detail::dock::SizeParentParams;

// Holds control bars in rows. For a bar at the left or at the right the rows are
// columns, so "along" and "across" below mean the direction of a row and the other one.
class CDockBar : public CControlBar {
public:
    explicit CDockBar(BOOL floating);
    ~CDockBar() override;
    CRuntimeClass* GetRuntimeClass() const override {
        return impl__GetThisClass_CDockBar__SAPEAUCRuntimeClass__XZ();
    }

    virtual BOOL Create(CWnd* parent, DWORD style, UINT id);
    virtual int GetDockedVisibleCount() const;
    CSize CalcFixedLayout(BOOL stretch, BOOL horizontal) override;
    BOOL IsDockBar() const override { return TRUE; }
    void DoPaint(CDC*) override {}
    void OnUpdateCmdUI(CFrameWnd*, BOOL) override {}

    static const AFX_MSGMAP* AFXAPI GetThisMessageMap();

    int GetDockedCount() const;
    CControlBar* GetDockedControlBar(int index) const;
    int FindBar(const void* entry, int exclude = -1) const;
    int Insert(CControlBar* bar, const CRect& rect, POINT middle);
    void DockControlBar(CControlBar* bar, const RECT* screenRect);
    void ReDockControlBar(CControlBar* bar, const RECT* screenRect);
    BOOL RemoveControlBar(CControlBar* bar, int exclude, int placeHolder);
    void RemovePlaceHolder(const void* barOrId);
    void ShowAll(BOOL show);
    void GetBarInfo(S_Ccontrolbarinfo& info) const;
    void SetBarInfo(const S_Ccontrolbarinfo& info, CFrameWnd* frame);

    void OnPaint();
    void OnNcPaint();
    void OnNcCalcSize(BOOL calcValidRects, NCCALCSIZE_PARAMS* params);
    BOOL OnEraseBkgnd(CDC* dc);
    void OnWindowPosChanging(WINDOWPOS* position);
    LRESULT OnSizeParent(WPARAM, LPARAM);

    BOOL m_bFloating;
    // Bars, null where a row ends, and the IDs of bars that may come back.
    // The first and the last element are null.
    CPtrArray m_arrBars;
    BOOL m_bLayoutQuery;
    CRect m_rectLayout;

private:
    const AFX_MSGMAP* GetMessageMap() const override;

    bool IsHorizontal() const { return (m_dwStyle & CBRS_ORIENT_HORZ) != 0; }
    bool IsAlreadyAt(const CControlBar* bar, const RECT* screenRect) const;
    void AdoptStyle(CControlBar* bar) const;
    void AdoptSizeStyle(const CControlBar* bar);
    void ShowTitleOf(const CControlBar* bar);
    int AddRow(CControlBar* bar);
    int Place(CControlBar* bar, int placeHolder, const RECT* screenRect);
    void TakeFromOldDock(CControlBar* bar, int position, int placeHolder);
    void RemoveEntry(int position);
    void ScheduleFrameLayout() const;
};

static_assert(offsetof(CDockBar, m_bFloating) == 0x148);
static_assert(offsetof(CDockBar, m_arrBars) == 0x150);
static_assert(offsetof(CDockBar, m_bLayoutQuery) == 0x178);
static_assert(offsetof(CDockBar, m_rectLayout) == 0x17c);
static_assert(sizeof(CDockBar) == 0x190);

namespace {

constexpr long controlBarClass = 2;    // AFX_WNDCONTROLBAR_REG
constexpr int overlap = 2;             // Neighbours share their borders.
constexpr int unlimited = 32767;
constexpr DWORD onlyMoves = 0x0800;    // MFS_MOVEFRAME: the edges of the frame do not resize it.
constexpr int titleLength = 260;

constexpr DWORD layoutHorizontal = 0x02;
constexpr DWORD layoutMruWidth = 0x04;
constexpr DWORD layoutHorizontalDock = 0x08;
constexpr DWORD layoutVerticalDock = 0x10;

void* const rowBreak = nullptr;
constexpr UINT placeHolderFlag = 0x10000;    // in the array of CControlBarInfo

constexpr UINT inPlace = SWP_NOZORDER | SWP_NOACTIVATE;
constexpr UINT onlyShowOrHide = inPlace | SWP_NOMOVE | SWP_NOSIZE;

bool IsPlaceHolder(const void* entry) {
    return entry && IS_INTRESOURCE(entry);
}

CControlBar* BarOf(void* entry) {
    return IS_INTRESOURCE(entry) ? nullptr : static_cast<CControlBar*>(entry);
}

void* PlaceHolder(UINT id) {
    return reinterpret_cast<void*>(static_cast<UINT_PTR>(LOWORD(id)));
}

UINT IdOf(const CControlBar* bar) {
    return static_cast<UINT>(::GetDlgCtrlID(bar->m_hWnd));
}

CDockBar* DockOf(const CControlBar* bar) {
    return static_cast<CDockBar*>(static_cast<CControlBar*>(bar->m_pDockBar));
}

CRect WindowRectIn(const CWnd* window, const CWnd* parent) {
    CRect rect;
    ::GetWindowRect(window->m_hWnd, rect);
    ::MapWindowPoints(nullptr, parent->m_hWnd, reinterpret_cast<POINT*>(&rect), 2);
    return rect;
}

DWORD DynamicLayoutMode(const CControlBar* bar) {
    constexpr DWORD dynamicFloating = CBRS_SIZE_DYNAMIC | CBRS_FLOATING;
    if ((bar->m_dwStyle & dynamicFloating) == dynamicFloating) return layoutHorizontal | layoutMruWidth;
    return bar->m_dwStyle & CBRS_ORIENT_HORZ ? layoutHorizontal | layoutHorizontalDock : layoutVerticalDock;
}

} // namespace

// ---------------------------------------------------------------------------
// Creation and destruction

CDockBar::CDockBar(BOOL floating) : m_bFloating(floating), m_bLayoutQuery(FALSE), m_rectLayout(0, 0, 0, 0) {
    m_bAutoDelete = TRUE;
    m_cxLeftBorder = m_cxRightBorder = m_cyTopBorder = m_cyBottomBorder = 0;
    m_arrBars.Add(nullptr);
}

CDockBar::~CDockBar() {
    for (INT_PTR i = 0; i < m_arrBars.GetSize(); ++i) {
        CControlBar* bar = BarOf(m_arrBars[i]);
        if (bar && bar->m_pDockBar == static_cast<CControlBar*>(this)) bar->m_pDockBar = nullptr;
    }
}

BOOL CDockBar::Create(CWnd* parent, DWORD style, UINT id) {
    if (!parent) AfxThrowInvalidArgException();
    m_dwStyle = style & CBRS_ALL;
    if (!impl__AfxEndDeferRegisterClass__YAHJ_Z(controlBarClass)) return FALSE;
    const RECT empty{};
    return CWnd::Create(L"AfxControlBar140u", nullptr, style, empty, parent, id, nullptr);
}

// Symbol: ??0CDockBar@@QEAA@H@Z
extern "C" void* MS_ABI impl___0CDockBar__QEAA_H_Z(void* self, int floating) {
    return ::new (self) CDockBar(floating);
}

// Symbol: ??1CDockBar@@UEAA@XZ
extern "C" void MS_ABI impl___1CDockBar__UEAA_XZ(void* self) {
    static_cast<CDockBar*>(self)->CDockBar::~CDockBar();
}

namespace openmfc::detail::dock {
CControlBar* NewDockBar() {
    return new CDockBar(FALSE);
}

bool IsFloatingBar(const void* bar) {
    return bar && static_cast<const CDockBar*>(static_cast<const CControlBar*>(bar))->m_bFloating;
}
}

// Symbol: ?Create@CDockBar@@UEAAHPEAVCWnd@@KI@Z
extern "C" int MS_ABI impl__Create_CDockBar__UEAAHPEAVCWnd__KI_Z(void* pThis, CWnd* pParentWnd, unsigned long dwStyle, unsigned int nID) {
    return static_cast<CDockBar*>(pThis)->CDockBar::Create(pParentWnd, dwStyle, nID);
}

// Symbol: ?IsDockBar@CDockBar@@UEBAHXZ
extern "C" int MS_ABI impl__IsDockBar_CDockBar__UEBAHXZ(const void* /*pThis*/) {
    return TRUE;
}

// ---------------------------------------------------------------------------
// The array of bars

CControlBar* CDockBar::GetDockedControlBar(int index) const {
    return BarOf(m_arrBars[index]);
}

// Symbol: ?GetDockedControlBar@CDockBar@@IEBAPEAVCControlBar@@H@Z
extern "C" CControlBar* MS_ABI impl__GetDockedControlBar_CDockBar__IEBAPEAVCControlBar__H_Z(const void* pThis, int nPos) {
    return static_cast<const CDockBar*>(pThis)->GetDockedControlBar(nPos);
}

int CDockBar::GetDockedCount() const {
    int count = 0;
    for (int i = 0; i < m_arrBars.GetSize(); ++i)
        if (GetDockedControlBar(i)) ++count;
    return count;
}

// Symbol: ?GetDockedCount@CDockBar@@QEBAHXZ
extern "C" int MS_ABI impl__GetDockedCount_CDockBar__QEBAHXZ(const void* pThis) {
    return static_cast<const CDockBar*>(pThis)->GetDockedCount();
}

int CDockBar::GetDockedVisibleCount() const {
    int count = 0;
    for (int i = 0; i < m_arrBars.GetSize(); ++i) {
        const CControlBar* bar = GetDockedControlBar(i);
        if (bar && bar->IsVisible()) ++count;
    }
    return count;
}

// Symbol: ?GetDockedVisibleCount@CDockBar@@UEBAHXZ
extern "C" int MS_ABI impl__GetDockedVisibleCount_CDockBar__UEBAHXZ(const void* pThis) {
    return static_cast<const CDockBar*>(pThis)->CDockBar::GetDockedVisibleCount();
}

int CDockBar::FindBar(const void* entry, int exclude) const {
    for (int i = 0; i < m_arrBars.GetSize(); ++i)
        if (i != exclude && m_arrBars[i] == entry) return i;
    return -1;
}

// Symbol: ?FindBar@CDockBar@@QEAAHPEAVCControlBar@@H@Z
extern "C" int MS_ABI impl__FindBar_CDockBar__QEAAHPEAVCControlBar__H_Z(void* pThis, CControlBar* pBar, int nPosExclude) {
    return static_cast<const CDockBar*>(pThis)->FindBar(pBar, nPosExclude);
}

// Removes the row as well if this was the only entry in it.
void CDockBar::RemoveEntry(int position) {
    m_arrBars.RemoveAt(position);
    if (!m_arrBars[position - 1] && !m_arrBars[position]) m_arrBars.RemoveAt(position);
}

void CDockBar::RemovePlaceHolder(const void* barOrId) {
    const UINT id = IS_INTRESOURCE(barOrId) ? static_cast<UINT>(reinterpret_cast<UINT_PTR>(barOrId))
                                            : IdOf(static_cast<const CControlBar*>(barOrId));
    const int position = FindBar(PlaceHolder(id));
    if (position > 0) RemoveEntry(position);
}

// Symbol: ?RemovePlaceHolder@CDockBar@@QEAAXPEAVCControlBar@@@Z
extern "C" void MS_ABI impl__RemovePlaceHolder_CDockBar__QEAAXPEAVCControlBar___Z(void* pThis, CControlBar* pBar) {
    static_cast<CDockBar*>(pThis)->RemovePlaceHolder(pBar);
}

// Returns whether this was the last bar of a floating frame, which is destroyed
// then together with this object.
BOOL CDockBar::RemoveControlBar(CControlBar* bar, int exclude, int placeHolder) {
    const int position = bar ? FindBar(bar, exclude) : -1;
    if (position <= 0) AfxThrowInvalidArgException();

    void* const holder = PlaceHolder(IdOf(bar));
    if (placeHolder == 1 && FindBar(holder) <= 0) {
        m_arrBars[position] = holder;
    } else {
        RemoveEntry(position);
        // The other values than 1 and -1 forget the old place of the bar.
        if (placeHolder != 1 && placeHolder != -1) RemovePlaceHolder(bar);
    }

    if (m_bFloating) {
        CFrameWnd* frame = GetParentFrame();
        if (!GetDockedCount()) {
            if (frame) {
                frame->DestroyWindow();
                return TRUE;
            }
        } else if (frame && !GetDockedVisibleCount()) {
            frame->ShowWindow(SW_HIDE);
        }
    }
    ScheduleFrameLayout();
    return FALSE;
}

// Symbol: ?RemoveControlBar@CDockBar@@QEAAHPEAVCControlBar@@HH@Z
extern "C" int MS_ABI impl__RemoveControlBar_CDockBar__QEAAHPEAVCControlBar__HH_Z(void* pThis, CControlBar* pBar, int nPosExclude, int nAddPlaceHolder) {
    return static_cast<CDockBar*>(pThis)->RemoveControlBar(pBar, nPosExclude, nAddPlaceHolder);
}

// Finds the place for a bar with this rectangle and returns its position. The
// middle selects the row, the leading edge the place in the row.
int CDockBar::Insert(CControlBar* bar, const CRect& rect, POINT middle) {
    const bool horizontal = IsHorizontal();
    // Only the borders of columns count one pixel more.
    const int shared = horizontal ? overlap : overlap + 1;
    const LONG edge = horizontal ? rect.left : rect.top;
    const LONG across = horizontal ? middle.y : middle.x;

    int place = 0;         // of the entry after which the bar belongs
    LONG rowEnd = 0;
    LONG rowSize = 0;
    for (int i = 0; across >= 0 && i < m_arrBars.GetSize(); ++i) {
        const CControlBar* other = GetDockedControlBar(i);
        if (other && other->IsVisible()) {
            const CRect bounds = WindowRectIn(other, this);
            rowSize = std::max<LONG>(rowSize, horizontal ? bounds.Height() : bounds.Width());
            if (edge > (horizontal ? bounds.left : bounds.top)) place = i;
        } else if (!m_arrBars[i]) {
            if (rowSize) rowEnd += rowSize - shared;
            if (across < rowEnd) {
                m_arrBars.InsertAt(place + 1, bar);
                return place + 1;
            }
            place = i;
            rowSize = 0;
        }
    }

    // Outside of all rows, so the bar gets a new one.
    const int position = across < 0 ? 1 : static_cast<int>(m_arrBars.GetSize());
    m_arrBars.InsertAt(position, rowBreak);
    m_arrBars.InsertAt(position, bar);
    return position;
}

// Symbol: ?Insert@CDockBar@@IEAAHPEAVCControlBar@@VCRect@@VCPoint@@@Z
extern "C" int MS_ABI impl__Insert_CDockBar__IEAAHPEAVCControlBar__VCRect__VCPoint___Z(void* pThis, CControlBar* pBarIns, const RECT* pRect, long long ptMid) {
    const POINT middle{static_cast<LONG>(ptMid), static_cast<LONG>(ptMid >> 32)};
    return static_cast<CDockBar*>(pThis)->Insert(pBarIns, *pRect, middle);
}

int CDockBar::AddRow(CControlBar* bar) {
    const int position = static_cast<int>(m_arrBars.Add(bar));
    m_arrBars.Add(nullptr);
    return position;
}

// ---------------------------------------------------------------------------
// Docking

void CDockBar::ScheduleFrameLayout() const {
    if (CFrameWnd* frame = impl__GetDockingFrame_CControlBar__QEBAPEAVCFrameWnd__XZ(this))
        openmfc::detail::dock::ScheduleLayout(frame);
}

bool CDockBar::IsAlreadyAt(const CControlBar* bar, const RECT* screenRect) const {
    if (DockOf(bar) != this) return false;
    if (!screenRect) return true;
    CRect current;
    ::GetWindowRect(bar->m_hWnd, current);
    return ::EqualRect(current, screenRect) != FALSE;
}

void CDockBar::AdoptStyle(CControlBar* bar) const {
    DWORD style = bar->m_dwStyle & ~(CBRS_ALIGN_ANY | CBRS_FLOATING);
    style |= (m_dwStyle & CBRS_ALIGN_ANY) | CBRS_BORDER_ANY;
    if (m_bFloating) style |= CBRS_FLOATING;
    bar->SetBarStyle(style);
}

void CDockBar::AdoptSizeStyle(const CControlBar* bar) {
    constexpr DWORD sizes = CBRS_SIZE_FIXED | CBRS_SIZE_DYNAMIC;
    m_dwStyle = (m_dwStyle & ~sizes) | (bar->m_dwStyle & sizes);
    // More bars can join one in its floating frame that allows it.
    if (m_bFloating) m_dwStyle |= bar->m_dwDockStyle & CBRS_FLOAT_MULTI;
}

void CDockBar::ShowTitleOf(const CControlBar* bar) {
    if (!m_hWnd) AfxThrowInvalidArgException();
    wchar_t title[titleLength] = L"";
    ::GetWindowTextW(bar->m_hWnd, title, titleLength);
    impl__AfxSetWindowText__YAXPEAUHWND____PEB_W_Z(m_hWnd, title);
}

// Enters the bar in the array, instead of the place holder if there is one, and
// moves its window. Without a rectangle the next layout decides the size.
int CDockBar::Place(CControlBar* bar, int placeHolder, const RECT* screenRect) {
    CRect rect(-overlap, -overlap, -overlap, -overlap);
    if (screenRect) {
        rect = CRect(*screenRect);
        ::MapWindowPoints(nullptr, m_hWnd, reinterpret_cast<POINT*>(&rect), 2);
    }

    int position = placeHolder;
    if (placeHolder > 0) m_arrBars[placeHolder] = bar;
    else if (screenRect) position = Insert(bar, rect, {rect.left + rect.Width() / 2, rect.top + rect.Height() / 2});
    else position = AddRow(bar);

    ::SetWindowPos(bar->m_hWnd, nullptr, rect.left, rect.top, rect.Width(), rect.Height(),
                   inPlace | SWP_NOCOPYBITS | (screenRect ? 0 : SWP_NOSIZE));
    if (::GetParent(bar->m_hWnd) != m_hWnd) ::SetParent(bar->m_hWnd, m_hWnd);
    return position;
}

void CDockBar::TakeFromOldDock(CControlBar* bar, int position, int placeHolder) {
    if (CDockBar* old = DockOf(bar)) {
        old->RemoveControlBar(bar, old == this ? position : -1, placeHolder);
    }
    bar->m_pDockBar = static_cast<CControlBar*>(this);
}

void CDockBar::DockControlBar(CControlBar* bar, const RECT* screenRect) {
    if (!bar) AfxThrowInvalidArgException();
    if (IsAlreadyAt(bar, screenRect)) return;

    ShowTitleOf(bar);
    AdoptSizeStyle(bar);
    AdoptStyle(bar);

    const bool hide = DockOf(bar) != this && ::IsWindowVisible(bar->m_hWnd);
    if (hide) ::SetWindowPos(bar->m_hWnd, nullptr, 0, 0, 0, 0, onlyShowOrHide | SWP_HIDEWINDOW);
    const int position = Place(bar, 0, screenRect);
    // A bar that begins to float can return to its place.
    const CDockBar* old = DockOf(bar);
    TakeFromOldDock(bar, position, m_bFloating && old && !old->m_bFloating ? 1 : 0);
    if (hide) ::SetWindowPos(bar->m_hWnd, nullptr, 0, 0, 0, 0, onlyShowOrHide | SWP_SHOWWINDOW);

    RemovePlaceHolder(bar);
    ScheduleFrameLayout();
}

// Symbol: ?DockControlBar@CDockBar@@QEAAXPEAVCControlBar@@PEBUtagRECT@@@Z
extern "C" void MS_ABI impl__DockControlBar_CDockBar__QEAAXPEAVCControlBar__PEBUtagRECT___Z(void* pThis, CControlBar* pBar, const RECT* lpRect) {
    static_cast<CDockBar*>(pThis)->DockControlBar(pBar, lpRect);
}

void CDockBar::ReDockControlBar(CControlBar* bar, const RECT* screenRect) {
    if (!bar) AfxThrowInvalidArgException();
    if (IsAlreadyAt(bar, screenRect)) return;

    const int placeHolder = FindBar(PlaceHolder(IdOf(bar)));
    ShowTitleOf(bar);
    AdoptSizeStyle(bar);
    AdoptStyle(bar);
    Place(bar, placeHolder, screenRect);
    // Within the same dock bar the first of the two entries goes, so a bar cannot
    // move to an earlier place.
    TakeFromOldDock(bar, -1, 0);
    ScheduleFrameLayout();
}

// Symbol: ?ReDockControlBar@CDockBar@@QEAAXPEAVCControlBar@@PEBUtagRECT@@@Z
extern "C" void MS_ABI impl__ReDockControlBar_CDockBar__QEAAXPEAVCControlBar__PEBUtagRECT___Z(void* pThis, CControlBar* pBar, const RECT* lpRect) {
    static_cast<CDockBar*>(pThis)->ReDockControlBar(pBar, lpRect);
}

void CDockBar::ShowAll(BOOL show) {
    for (int i = 0; i < m_arrBars.GetSize(); ++i) {
        CControlBar* bar = GetDockedControlBar(i);
        if (!bar) continue;
        if (CFrameWnd* frame = impl__GetDockingFrame_CControlBar__QEBAPEAVCFrameWnd__XZ(bar))
            frame->ShowControlBar(bar, show, TRUE);
    }
}

// Symbol: ?ShowAll@CDockBar@@QEAAXH@Z
extern "C" void MS_ABI impl__ShowAll_CDockBar__QEAAXH_Z(void* pThis, int bShow) {
    static_cast<CDockBar*>(pThis)->ShowAll(bShow);
}

// ---------------------------------------------------------------------------
// Saving and restoring

void CDockBar::GetBarInfo(S_Ccontrolbarinfo& info) const {
    info.m_bDockBar = TRUE;
    info.m_bFloating = m_bFloating;
    info.m_bHorz = IsHorizontal();
    if (m_bFloating) {
        RECT window{};
        ::GetWindowRect(m_hWnd, &window);
        info.m_pointPos = {window.left, window.top};
    }
    for (INT_PTR i = 0; i < m_arrBars.GetSize(); ++i) {
        void* entry = m_arrBars[i];
        if (const CControlBar* bar = BarOf(entry)) info.m_arrBarID.Add(IdOf(bar));
        else info.m_arrBarID.Add(entry ? placeHolderFlag | static_cast<UINT>(reinterpret_cast<UINT_PTR>(entry)) : 0);
    }
}

// Symbol: ?GetBarInfo@CDockBar@@QEAAXPEAVCControlBarInfo@@@Z
extern "C" void MS_ABI impl__GetBarInfo_CDockBar__QEAAXPEAVCControlBarInfo___Z(void* pThis, void* pInfoRaw) {
    static_cast<const CDockBar*>(pThis)->GetBarInfo(*static_cast<S_Ccontrolbarinfo*>(pInfoRaw));
}

// Bars that the saved state does not know stay behind those that it knows.
void CDockBar::SetBarInfo(const S_Ccontrolbarinfo& info, CFrameWnd* frame) {
    int count = static_cast<int>(info.m_arrBarID.GetSize());
    while (count > 0 && !info.m_arrBarID[count - 1]) --count;

    for (int i = 1; i < count; ++i) {
        const UINT id = info.m_arrBarID[i];
        if (id & ~0xffffu) {
            RemovePlaceHolder(PlaceHolder(id));
            m_arrBars.InsertAt(i, PlaceHolder(id));
            continue;
        }

        CControlBar* bar = id ? frame->GetControlBar(id) : nullptr;
        if (!bar) {
            if (i >= m_arrBars.GetSize() || m_arrBars[i]) m_arrBars.InsertAt(i, rowBreak);
            continue;
        }
        // Taking the only bar out would destroy the frame.
        const bool stays = m_bFloating && DockOf(bar) == this && GetDockedCount() == 1;
        if (!stays) {
            if (::GetParent(bar->m_hWnd) != m_hWnd) ::SetParent(bar->m_hWnd, m_hWnd);
            if (CDockBar* old = DockOf(bar)) old->RemoveControlBar(bar, -1, -1);
            bar->m_pDockBar = static_cast<CControlBar*>(this);
        } else {
            RemoveEntry(FindBar(bar));
            ScheduleFrameLayout();
        }
        RemovePlaceHolder(bar);
        AdoptStyle(bar);
        m_arrBars.InsertAt(i, bar);
        if (m_bFloating) {
            m_dwStyle |= bar->m_dwDockStyle & CBRS_FLOAT_MULTI;
            // The frame was created before its bars were known.
            CFrameWnd* floating = GetParentFrame();
            if (floating && (bar->m_dwStyle & CBRS_SIZE_DYNAMIC)) CWnd::ModifyStyle(floating->m_hWnd, onlyMoves, 0, 0);
        }
        if (i == 1) {
            const int length = ::GetWindowTextLengthW(bar->m_hWnd);
            std::vector<wchar_t> title(length + 1);
            ::GetWindowTextW(bar->m_hWnd, title.data(), length + 1);
            impl__AfxSetWindowText__YAXPEAUHWND____PEB_W_Z(m_hWnd, title.data());
        }
    }

    // The row of the last bar ends here.
    if (count > 0) {
        const INT_PTR size = m_arrBars.GetSize();
        if (count < size ? m_arrBars[count] != nullptr : m_arrBars[size - 1] != nullptr)
            m_arrBars.InsertAt(count, rowBreak);
    }
}

// Symbol: ?SetBarInfo@CDockBar@@QEAAXPEAVCControlBarInfo@@PEAVCFrameWnd@@@Z
extern "C" void MS_ABI impl__SetBarInfo_CDockBar__QEAAXPEAVCControlBarInfo__PEAVCFrameWnd___Z(void* pThis, void* pInfoRaw, CFrameWnd* pFrameWnd) {
    if (!pInfoRaw || !pFrameWnd) AfxThrowInvalidArgException();
    static_cast<CDockBar*>(pThis)->SetBarInfo(*static_cast<const S_Ccontrolbarinfo*>(pInfoRaw), pFrameWnd);
}

// ---------------------------------------------------------------------------
// Layout

// Moves the bars unless m_bLayoutQuery is set. A bar that would begin behind the
// end of m_rectLayout starts a new row, which remains in the array.
CSize CDockBar::CalcFixedLayout(BOOL stretch, BOOL horizontal) {
    CRect inside = m_rectLayout;
    if (inside.IsRectEmpty()) {
        const CFrameWnd* frame = impl__GetDockingFrame_CControlBar__QEBAPEAVCFrameWnd__XZ(this);
        if (!frame) AfxThrowInvalidArgException();
        ::GetClientRect(frame->m_hWnd, inside);
    } else {
        CalcInsideRect(inside, horizontal);
    }
    const LONG available = horizontal ? inside.Width() : inside.Height();

    AFX_SIZEPARENTPARAMS layout{};
    if (!m_bLayoutQuery) layout.hDWP = ::BeginDeferWindowPos(static_cast<int>(m_arrBars.GetSize()));

    LONG along = -overlap;
    LONG across = -overlap;
    LONG rowSize = 0;
    LONG length = 0;
    LONG depth = 0;
    const auto endRow = [&] {
        if (!rowSize) return;
        across += rowSize - overlap;
        length = std::max(length, along);
        depth = std::max(depth, across);
        along = -overlap;
        rowSize = 0;
    };
    for (int i = 0; i < m_arrBars.GetSize(); ++i) {
        CControlBar* bar = GetDockedControlBar(i);
        if (bar) {
            const bool visible = bar->IsVisible() != FALSE;
            bool moves = false;
            CRect rect;
            if (visible) {
                const CSize size = bar->CalcDynamicLayout(-1, DynamicLayoutMode(bar));
                const LONG barLength = horizontal ? size.cx : size.cy;
                const CRect old = WindowRectIn(bar, this);

                LONG start = horizontal ? old.left : old.top;
                if (start + barLength > available) start = available + overlap - barLength;
                start = m_bFloating ? along : std::max(start, along);
                if (start >= available - overlap && m_arrBars[i - 1]) {
                    m_arrBars.InsertAt(i++, rowBreak);
                    endRow();
                    start = along = -overlap;
                }

                const CPoint corner = horizontal ? CPoint(start, across) : CPoint(across, start);
                rect.SetRect(corner.x, corner.y, corner.x + size.cx, corner.y + size.cy);
                moves = !::EqualRect(rect, old);
                along = start + barLength - overlap;
                rowSize = std::max<LONG>(rowSize, horizontal ? size.cy : size.cx);
            }
            bar->RecalcDelayShow(&layout);
            if (moves && !m_bLayoutQuery) {
                if (layout.hDWP)
                    impl__AfxRepositionWindow__YAXPEAUAFX_SIZEPARENTPARAMS__PEAUHWND____PEBUtagRECT___Z(&layout, bar->m_hWnd, rect);
                auto* context = static_cast<DockContext*>(bar->m_pDockContext);
                if (context && !(bar->m_dwStyle & CBRS_FLOATING)) context->m_rectMRUDockPos = *static_cast<const RECT*>(rect);
            }
        } else if (!m_arrBars[i]) {
            endRow();
        }
    }
    if (layout.hDWP) ::EndDeferWindowPos(layout.hDWP);

    CSize size = horizontal ? CSize(length, depth) : CSize(depth, length);
    CRect borders(0, 0, 0, 0);
    CalcInsideRect(borders, horizontal);
    if (size.cx) size.cx -= borders.Width();
    if (size.cy) size.cy -= borders.Height();
    if (stretch) (horizontal ? size.cx : size.cy) = unlimited;
    return size;
}

// Symbol: ?CalcFixedLayout@CDockBar@@UEAA?AVCSize@@HH@Z
extern "C" CSize* MS_ABI impl__CalcFixedLayout_CDockBar__UEAA_AVCSize__HH_Z(CDockBar* pThis, CSize* pRet, int bStretch, int bHorz) {
    return ::new (pRet) CSize(pThis->CDockBar::CalcFixedLayout(bStretch, bHorz));
}

LRESULT CDockBar::OnSizeParent(WPARAM wParam, LPARAM lParam) {
    struct EndLayout {
        CDockBar* bar;
        ~EndLayout() {
            bar->m_bLayoutQuery = FALSE;
            bar->m_rectLayout.SetRectEmpty();
        }
    } end{this};
    const auto* layout = reinterpret_cast<const SizeParentParams*>(lParam);
    m_bLayoutQuery = layout->hDWP == nullptr;
    m_rectLayout = layout->rect;
    return CControlBar::OnSizeParent(wParam, lParam);
}

// Symbol: ?OnSizeParent@CDockBar@@IEAA_J_K_J@Z
extern "C" __int64 MS_ABI impl__OnSizeParent_CDockBar__IEAA_J_K_J_Z(void* pThis, unsigned __int64 wParam, __int64 lParam) {
    return static_cast<CDockBar*>(pThis)->OnSizeParent(wParam, lParam);
}

void CDockBar::OnNcCalcSize(BOOL, NCCALCSIZE_PARAMS* params) {
    CRect borders(0, 0, 0, 0);
    CalcInsideRect(borders, m_dwStyle & CBRS_ORIENT_HORZ);
    RECT& client = params->rgrc[0];
    client.left += borders.left;
    client.top += borders.top;
    client.right += borders.right;
    client.bottom += borders.bottom;
}

// Symbol: ?OnNcCalcSize@CDockBar@@IEAAXHPEAUtagNCCALCSIZE_PARAMS@@@Z
extern "C" void MS_ABI impl__OnNcCalcSize_CDockBar__IEAAXHPEAUtagNCCALCSIZE_PARAMS___Z(void* pThis, int bCalcValidRects, NCCALCSIZE_PARAMS* lpncsp) {
    static_cast<CDockBar*>(pThis)->OnNcCalcSize(bCalcValidRects, lpncsp);
}

void CDockBar::OnWindowPosChanging(WINDOWPOS* position) {
    impl__OnWindowPosChanging_CControlBar__QEAAXPEAUtagWINDOWPOS___Z(this, position);
}

// Symbol: ?OnWindowPosChanging@CDockBar@@IEAAXPEAUtagWINDOWPOS@@@Z
extern "C" void MS_ABI impl__OnWindowPosChanging_CDockBar__IEAAXPEAUtagWINDOWPOS___Z(void* pThis, WINDOWPOS* lpWndPos) {
    static_cast<CDockBar*>(pThis)->OnWindowPosChanging(lpWndPos);
}

// ---------------------------------------------------------------------------
// Painting. Everything between the bars is background.

// Symbol: ?DoPaint@CDockBar@@UEAAXPEAVCDC@@@Z
extern "C" void MS_ABI impl__DoPaint_CDockBar__UEAAXPEAVCDC___Z(void* /*pThis*/, CDC* /*pDC*/) {}

void CDockBar::OnPaint() {
    CPaintDC dc(this);
    if (IsVisible() && GetDockedVisibleCount()) DoPaint(&dc);
}

// Symbol: ?OnPaint@CDockBar@@IEAAXXZ
extern "C" void MS_ABI impl__OnPaint_CDockBar__IEAAXXZ(void* pThis) {
    static_cast<CDockBar*>(pThis)->OnPaint();
}

void CDockBar::OnNcPaint() {
    impl__EraseNonClient_CControlBar__QEAAXXZ(this);
}

// Symbol: ?OnNcPaint@CDockBar@@IEAAXXZ
extern "C" void MS_ABI impl__OnNcPaint_CDockBar__IEAAXXZ(void* pThis) {
    static_cast<CDockBar*>(pThis)->OnNcPaint();
}

BOOL CDockBar::OnEraseBkgnd(CDC* dc) {
    if (!dc) return FALSE;
    RECT clip{};
    ::GetClipBox(dc->m_hDC, &clip);
    if (!m_hReBarTheme || FAILED(::DrawThemeBackground(m_hReBarTheme, dc->m_hDC, RP_BACKGROUND, 0, &clip, nullptr)))
        ::FillRect(dc->m_hDC, &clip, ::GetSysColorBrush(COLOR_BTNFACE));
    return TRUE;
}

// Symbol: ?OnEraseBkgnd@CDockBar@@IEAAHPEAVCDC@@@Z
extern "C" int MS_ABI impl__OnEraseBkgnd_CDockBar__IEAAHPEAVCDC___Z(void* pThis, CDC* pDC) {
    return static_cast<CDockBar*>(pThis)->OnEraseBkgnd(pDC);
}

// The bars update themselves.
// Symbol: ?OnUpdateCmdUI@CDockBar@@MEAAXPEAVCFrameWnd@@H@Z
extern "C" void MS_ABI impl__OnUpdateCmdUI_CDockBar__MEAAXPEAVCFrameWnd__H_Z(void* /*pThis*/, CFrameWnd* /*pTarget*/, int /*bDisableIfNoHndler*/) {}

OPENMFC_BEGIN_MESSAGE_MAP(CDockBar, CControlBar)
    ON_WM_PAINT()
    OPENMFC_MAP_ENTRY(WM_NCPAINT, 0, 0, 0, AfxSig_v_v_v, &ThisClass::OnNcPaint)
    ON_WM_NCCALCSIZE()
    ON_WM_ERASEBKGND()
    ON_WM_WINDOWPOSCHANGING()
    ON_MESSAGE(openmfc::detail::dock::sizeParentMessage, &ThisClass::OnSizeParent)
END_MESSAGE_MAP()

// Symbol: ?GetMessageMap@CDockBar@@MEBAPEBUAFX_MSGMAP@@XZ
extern "C" const AFX_MSGMAP* impl__GetMessageMap_CDockBar__MEBAPEBUAFX_MSGMAP__XZ(const void*) {
    return CDockBar::GetThisMessageMap();
}

// Symbol: ?GetThisMessageMap@CDockBar@@KAPEBUAFX_MSGMAP@@XZ
extern "C" const AFX_MSGMAP* impl__GetThisMessageMap_CDockBar__KAPEBUAFX_MSGMAP__XZ() {
    return CDockBar::GetThisMessageMap();
}
