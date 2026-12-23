#define OPENMFC_APPCORE_IMPL

#include "detail/CControlBarInfoSupport.h"
#include "detail/ClassicDockingSupport.h"
#include "detail/ControlBarLayoutSupport.h"
#include "detail/DockContextSupport.h"
#include "detail/FrameLifetimeSupport.h"
#include "detail/MessageMapEntries.h"
#include "detail/ModuleThreadStateSupport.h"
#include "detail/VirtualCall.h"
#include "openmfc/afxole.h"

#include <uxtheme.h>
#include <windowsx.h>

#include <algorithm>
#include <climits>
#include <cstdlib>
#include <cwchar>
#include <new>

extern "C" void HandleByDefault();
extern "C" void MS_ABI impl__AfxThrowInvalidArgException__YAXXZ();
extern "C" void MS_ABI impl__Draw3dRect_CDC__QEAAXPEBUtagRECT__KK_Z(CDC*, const RECT*, COLORREF topLeft, COLORREF bottomRight);
extern "C" void MS_ABI impl__FillSolidRect_CDC__QEAAXHHHHK_Z(CDC*, int x, int y, int cx, int cy, COLORREF color);
extern "C" int MS_ABI impl__ExcludeClipRect_CDC__QEAAHPEBUtagRECT___Z(CDC*, const RECT*);
extern "C" int MS_ABI impl__IntersectClipRect_CDC__QEAAHPEBUtagRECT___Z(CDC*, const RECT*);
extern "C" void impl__StartDrag_CDockContext__UEAAXVCPoint___Z(void*, CPoint);
extern "C" void impl__ToggleDocking_CDockContext__UEAAXXZ(void*);
extern "C" void impl__GetBarInfo_CDockBar__QEAAXPEAVCControlBarInfo___Z(void*, void*);
extern "C" void impl__SetBarInfo_CDockBar__QEAAXPEAVCControlBarInfo__PEAVCFrameWnd___Z(void*, void*, CFrameWnd*);

using openmfc::detail::Virtual;
using openmfc::detail::dock::DockContext;

static_assert(offsetof(CControlBar, m_cyTopBorder) == 0xfc);
static_assert(offsetof(CControlBar, m_cyBottomBorder) == 0x100);
static_assert(offsetof(CControlBar, m_hReBarTheme) == 0x118);
static_assert(offsetof(CControlBar, m_nStateFlags) == 0x120);
static_assert(offsetof(CControlBar, m_dwStyle) == 0x124);
static_assert(offsetof(CControlBar, m_pDockSite) == 0x130);
static_assert(offsetof(CControlBar, m_pDockBar) == 0x138);
static_assert(offsetof(CControlBar, m_pDockContext) == 0x140);

namespace {

constexpr int delayFlags = openmfc::detail::dock::delayHide | openmfc::detail::dock::delayShow;
constexpr int statusSet = 8;

// The first timer waits until the mouse rests on an item, the second one
// notices when it has left the bar.
constexpr UINT_PTR waitTimer = 0xEC09;
constexpr UINT_PTR checkTimer = 0xEC0A;
constexpr UINT waitTime = 300;
constexpr UINT checkTime = 200;

constexpr UINT setMessageString = 0x0362;
constexpr UINT popMessageString = 0x0375;
constexpr UINT idleMessage = 0xE001;
constexpr UINT_PTR helpBaseCommand = 0x00010000;
constexpr UINT_PTR helpBaseControl = 0x00050000;

constexpr DWORD layoutStretch = 0x01;
constexpr DWORD layoutHorizontal = 0x02;
constexpr DWORD layoutMruWidth = 0x04;
constexpr DWORD layoutHorizontalDock = 0x08;
constexpr DWORD layoutVerticalDock = 0x10;
constexpr DWORD layoutCommit = 0x40;

constexpr int unlimited = 32767;
constexpr UINT notButton = 0x80000000;    // TTF_NOTBUTTON: the item is not a button

constexpr int borderWidth = 2;
constexpr int gripperSpace = 7;
constexpr int gripperOffset = 2;
constexpr int gripperWidth = 3;

// Parts of the "REBAR" theme.
constexpr int themeGripper = 1;
constexpr int themeGripperVertical = 2;

constexpr UINT onlyShowOrHide = SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE;

// The status bar text for the item under the mouse is kept once per thread.
// ModuleThreadStateSupport.h has other names for the two members.
struct FlybyStatus {
    INT_PTR& lastHit;
    CControlBar*& bar;
};

FlybyStatus ThreadFlybyStatus() {
    using State = AFX_MODULE_THREAD_STATE;
    static_assert(offsetof(State, m_bLastStatus) + sizeof(CControlBar*) == sizeof(State));
    State* state = impl__AfxGetModuleThreadState__YAPEAVAFX_MODULE_THREAD_STATE__XZ();
    return {reinterpret_cast<INT_PTR&>(state->m_nLastHitMessage),
            reinterpret_cast<CControlBar*&>(state->m_bLastStatus)};
}

CWnd* OwnerOf(const CWnd* window) {
    return window->m_hWndOwner ? CWnd::FromHandle(window->m_hWndOwner) : window->GetParent();
}

bool HasVisibleStyle(const CControlBar* bar) {
    return (::GetWindowLongW(bar->m_hWnd, GWL_STYLE) & WS_VISIBLE) != 0;
}

bool HasGripper(DWORD style) {
    return (style & (CBRS_GRIPPER | CBRS_FLOATING)) == CBRS_GRIPPER;
}

// Only these bars look like the bands of a rebar.
bool UsesRebarTheme(const CControlBar* bar) {
    return bar->IsKindOf(CToolBar::GetThisClass()) ||
           bar->IsKindOf(impl__GetThisClass_CDockBar__SAPEAUCRuntimeClass__XZ());
}

void CloseRebarTheme(CControlBar* bar) {
    if (bar->m_hReBarTheme) {
        ::CloseThemeData(bar->m_hReBarTheme);
        bar->m_hReBarTheme = nullptr;
    }
}

void OpenRebarTheme(CControlBar* bar) {
    if (!UsesRebarTheme(bar)) return;
    CloseRebarTheme(bar);
    if (bar->m_hWnd) bar->m_hReBarTheme = ::OpenThemeData(bar->m_hWnd, L"REBAR");
}

// The size of the frame around the client area at the left and at the top.
POINT ClientOffset(const CControlBar* bar) {
    RECT window{};
    ::GetWindowRect(bar->m_hWnd, &window);
    ::MapWindowPoints(nullptr, bar->m_hWnd, reinterpret_cast<POINT*>(&window), 2);
    return {-window.left, -window.top};
}

// The part of the rectangle next to its right or bottom edge.
void InvalidateEdge(const CControlBar* bar, int width, int height, bool right) {
    const RECT edge{right ? width - borderWidth : 0, right ? 0 : height - borderWidth, width, height};
    ::InvalidateRect(bar->m_hWnd, &edge, TRUE);
}

// Controls that show the background of the bar. Controls with contents of
// their own keep the colors of a window.
bool HasBarColors(const CWnd* control, UINT type) {
    switch (type) {
    case CTLCOLOR_MSGBOX:
    case CTLCOLOR_EDIT:
    case CTLCOLOR_SCROLLBAR:
        return false;
    case CTLCOLOR_LISTBOX: {
        // For the edit field of a combo box this is the combo box itself.
        wchar_t name[16];
        return control && ::GetClassNameW(control->m_hWnd, name, _countof(name)) &&
               !_wcsicmp(name, L"ComboBox") && (control->GetStyle() & 0x0f) == CBS_DROPDOWN;
    }
    }
    return true;
}

bool IsForOwner(UINT message) {
    switch (message) {
    case WM_COMMAND:
    case WM_NOTIFY:
    case WM_DRAWITEM:
    case WM_MEASUREITEM:
    case WM_DELETEITEM:
    case WM_COMPAREITEM:
    case WM_VKEYTOITEM:
    case WM_CHARTOITEM:
        return true;
    }
    return false;
}

template<class Info> bool HasText(const Info* tip) {
    if (tip->hinst || IS_INTRESOURCE(tip->lpszText)) return tip->hinst || tip->lpszText;
    return reinterpret_cast<INT_PTR>(tip->lpszText) == -1 || tip->lpszText[0];
}

// The owner was asked for the text of a tool tip and has none.
bool TipIsMissing(const NMHDR* header) {
    if (header->code == TTN_NEEDTEXTA) return !HasText(reinterpret_cast<const NMTTDISPINFOA*>(header));
    if (header->code == TTN_NEEDTEXTW) return !HasText(reinterpret_cast<const NMTTDISPINFOW*>(header));
    return false;
}

bool CanChangeStatusText(const CControlBar* bar, UINT message) {
    if (message == WM_LBUTTONDOWN || message == WM_LBUTTONUP) return true;
    return (bar->m_dwStyle & CBRS_FLYBY) &&
           ((message >= WM_MOUSEFIRST && message <= WM_MBUTTONDBLCLK) ||
            (message >= WM_NCMOUSEMOVE && message <= WM_NCMBUTTONDBLCLK));
}

} // namespace

extern "C" void MS_ABI impl__ResetTimer_CControlBar__QEAAX_KI_Z(CControlBar* pThis, UINT64 nIDEvent, UINT uElapse);

namespace {

void FollowMouse(CControlBar* bar, const MSG& message) {
    POINT client = message.pt;
    ::ScreenToClient(bar->m_hWnd, &client);
    TOOLINFOW tool{};
    tool.cbSize = sizeof(tool);
    INT_PTR hit = bar->OnToolHitTest(CPoint(client), &tool);

    INT_PTR& lastHit = ThreadFlybyStatus().lastHit;
    const bool held = ::GetKeyState(VK_LBUTTON) < 0;
    if (message.message == WM_LBUTTONDOWN) {
        if (tool.uFlags & notButton) hit = -1;
    } else if (held) {
        hit = lastHit;    // The pressed button keeps the mouse.
    }

    if (hit >= 0) {
        if (message.message == WM_LBUTTONUP) {
            bar->SetStatusText(INT_PTR(-1));
            impl__ResetTimer_CControlBar__QEAAX_KI_Z(bar, checkTimer, checkTime);
        } else if (held || (bar->m_nStateFlags & statusSet)) {
            bar->SetStatusText(hit);
        } else if (hit != lastHit) {
            impl__ResetTimer_CControlBar__QEAAX_KI_Z(bar, waitTimer, waitTime);
        }
    } else if (!held) {
        ::KillTimer(bar->m_hWnd, checkTimer);
        bar->SetStatusText(INT_PTR(-1));
    }
    lastHit = hit;
}

} // namespace

// ---------------------------------------------------------------------------
// Style, borders and data

BOOL CControlBar::IsDockBar() const {
    return FALSE;
}

// Symbol: ?IsDockBar@CControlBar@@UEBAHXZ
extern "C" int MS_ABI impl__IsDockBar_CControlBar__UEBAHXZ(const CControlBar* pThis) {
    return pThis->CControlBar::IsDockBar();
}

void CControlBar::OnBarStyleChange(DWORD, DWORD) {}

// Symbol: ?OnBarStyleChange@CControlBar@@UEAAXKK@Z
extern "C" void MS_ABI impl__OnBarStyleChange_CControlBar__UEAAXKK_Z(CControlBar* pThis, DWORD dwOldStyle, DWORD dwNewStyle) {
    pThis->CControlBar::OnBarStyleChange(dwOldStyle, dwNewStyle);
}

void CControlBar::SetBarStyle(DWORD style) {
    if (style == m_dwStyle) return;
    const DWORD old = m_dwStyle;
    m_dwStyle = style;
    EnableToolTips((style & CBRS_TOOLTIPS) != 0);
    OnBarStyleChange(old, style);
}

// Symbol: ?SetBarStyle@CControlBar@@QEAAXK@Z
extern "C" void MS_ABI impl__SetBarStyle_CControlBar__QEAAXK_Z(CControlBar* pThis, DWORD dwStyle) {
    pThis->SetBarStyle(dwStyle);
}

// Symbol: ?SetBorders@CControlBar@@QEAAXHHHH@Z
extern "C" void MS_ABI impl__SetBorders_CControlBar__QEAAXHHHH_Z(CControlBar* pThis, int cxLeft, int cyTop, int cxRight, int cyBottom) {
    pThis->m_cxLeftBorder = cxLeft;
    pThis->m_cyTopBorder = cyTop;
    pThis->m_cxRightBorder = cxRight;
    pThis->m_cyBottomBorder = cyBottom;
}

// Symbol: ?SetInPlaceOwner@CControlBar@@QEAAXPEAVCWnd@@@Z
extern "C" void MS_ABI impl__SetInPlaceOwner_CControlBar__QEAAXPEAVCWnd___Z(CControlBar* pThis, CWnd* pOwner) {
    pThis->m_pInPlaceOwner = pOwner;
}

// Symbol: ?GetDockingFrame@CControlBar@@QEBAPEAVCFrameWnd@@XZ
extern "C" CFrameWnd* MS_ABI impl__GetDockingFrame_CControlBar__QEBAPEAVCFrameWnd__XZ(const CControlBar* pThis) {
    CFrameWnd* frame = pThis->GetParentFrame();
    return frame ? frame : static_cast<CFrameWnd*>(pThis->m_pDockSite);
}

// Symbol: ?AllocElements@CControlBar@@QEAAHHH@Z
extern "C" int MS_ABI impl__AllocElements_CControlBar__QEAAHHH_Z(CControlBar* pThis, int nCount, int nSize) {
    if (nCount < 0 || nSize < 0 || (nCount && !nSize)) impl__AfxThrowInvalidArgException__YAXXZ();
    void* data = nullptr;
    if (nCount) {
        if (nCount > INT_MAX / nSize) return FALSE;
        data = std::calloc(nCount, nSize);
        if (!data) return FALSE;
    }
    std::free(pThis->m_pData);
    pThis->m_pData = static_cast<UINT*>(data);
    pThis->m_nCount = nCount;
    return TRUE;
}

// ---------------------------------------------------------------------------
// Creation and destruction

BOOL CControlBar::PreCreateWindow(CREATESTRUCTW& cs) {
    if (!CWnd::PreCreateWindow(cs)) return FALSE;
    cs.style |= WS_CLIPSIBLINGS;

    // The usual styles CBRS_TOP etc. name the one border of a flat bar that
    // faces the client area. A bar gets the etched lines of a toolbar instead.
    const DWORD edges = m_dwStyle & (CBRS_ALIGN_ANY | CBRS_BORDER_ANY | CBRS_BORDER_3D);
    DWORD borders = 0;
    if (edges == CBRS_TOP) borders = CBRS_BORDER_TOP;
    else if (edges == CBRS_BOTTOM) borders = CBRS_BORDER_BOTTOM;
    else if (edges == CBRS_LEFT || edges == CBRS_RIGHT) borders = CBRS_BORDER_TOP | CBRS_BORDER_BOTTOM;
    if (borders) m_dwStyle = (m_dwStyle & ~CBRS_BORDER_ANY) | borders | CBRS_BORDER_3D;
    return TRUE;
}

// Symbol: ?PreCreateWindow@CControlBar@@UEAAHAEAUtagCREATESTRUCTW@@@Z
extern "C" int MS_ABI impl__PreCreateWindow_CControlBar__UEAAHAEAUtagCREATESTRUCTW___Z(CControlBar* pThis, CREATESTRUCTW& cs) {
    return pThis->CControlBar::PreCreateWindow(cs);
}

int CControlBar::OnCreate(CREATESTRUCTW*) {
    if (Default() == -1) return -1;
    if (m_dwStyle & CBRS_TOOLTIPS) EnableToolTips(TRUE);
    CWnd* parent = GetParent();
    if (parent && parent->IsFrameWnd()) {
        auto* frame = static_cast<CFrameWnd*>(parent);
        m_pDockSite = frame;
        openmfc::detail::frame::RegisterControlBar(frame, this);
    }
    OpenRebarTheme(this);
    return 0;
}

// The message handlers are protected members of the class.
struct ControlBarHandlers : CControlBar {
    static int Create(CControlBar* bar, CREATESTRUCTW* create) { return (bar->*&ControlBarHandlers::OnCreate)(create); }
    static void Destroy(CControlBar* bar) { (bar->*&ControlBarHandlers::OnDestroy)(); }
    static LRESULT SizeParent(CControlBar* bar, WPARAM wParam, LPARAM lParam) {
        return (bar->*&ControlBarHandlers::OnSizeParent)(wParam, lParam);
    }
    static LRESULT IdleUpdate(CControlBar* bar, WPARAM wParam, LPARAM lParam) {
        return (bar->*&ControlBarHandlers::OnIdleUpdateCmdUI)(wParam, lParam);
    }
};

// Symbol: ?OnCreate@CControlBar@@QEAAHPEAUtagCREATESTRUCTW@@@Z
extern "C" int MS_ABI impl__OnCreate_CControlBar__QEAAHPEAUtagCREATESTRUCTW___Z(CControlBar* pThis, CREATESTRUCTW* pCreateStruct) {
    return ControlBarHandlers::Create(pThis, pCreateStruct);
}

void CControlBar::OnDestroy() {
    const FlybyStatus status = ThreadFlybyStatus();
    if (status.bar == this) SetStatusText(INT_PTR(-1));
    if (status.bar == this) status.bar = nullptr;    // An override may not have done it.
    if (m_pDockSite) {
        openmfc::detail::frame::UnregisterControlBar(static_cast<CFrameWnd*>(m_pDockSite), this);
        m_pDockSite = nullptr;
    }
    CloseRebarTheme(this);
    CWnd::OnDestroy();
}

// Symbol: ?OnDestroy@CControlBar@@QEAAXXZ
extern "C" void MS_ABI impl__OnDestroy_CControlBar__QEAAXXZ(CControlBar* pThis) {
    ControlBarHandlers::Destroy(pThis);
}

// Symbol: ?OnThemeChanged@CControlBar@@QEAA_JXZ
extern "C" __int64 MS_ABI impl__OnThemeChanged_CControlBar__QEAA_JXZ(CControlBar* pThis) {
    OpenRebarTheme(pThis);
    return 1;    // Goes on to the default window procedure.
}

// ---------------------------------------------------------------------------
// Layout

CSize CControlBar::CalcFixedLayout(BOOL stretch, BOOL horizontal) {
    if (!stretch) return CSize(0, 0);
    return horizontal ? CSize(unlimited, 0) : CSize(0, unlimited);
}

// Symbol: ?CalcFixedLayout@CControlBar@@UEAA?AVCSize@@HH@Z
extern "C" CSize* MS_ABI impl__CalcFixedLayout_CControlBar__UEAA_AVCSize__HH_Z(
    CControlBar* bar, CSize* result, BOOL stretch, BOOL horizontal) {
    return ::new (result) CSize(bar->CControlBar::CalcFixedLayout(stretch, horizontal));
}

CSize CControlBar::CalcDynamicLayout(int, DWORD mode) {
    return CalcFixedLayout(mode & layoutStretch, mode & layoutHorizontal);
}

// Symbol: ?CalcDynamicLayout@CControlBar@@UEAA?AVCSize@@HK@Z
extern "C" CSize* MS_ABI impl__CalcDynamicLayout_CControlBar__UEAA_AVCSize__HK_Z(
    CControlBar* bar, CSize* result, int length, DWORD mode) {
    return ::new (result) CSize(bar->CControlBar::CalcDynamicLayout(length, mode));
}

void CControlBar::CalcInsideRect(CRect& rect, BOOL horizontal) const {
    if (m_dwStyle & CBRS_BORDER_LEFT) rect.left += borderWidth;
    if (m_dwStyle & CBRS_BORDER_TOP) rect.top += borderWidth;
    if (m_dwStyle & CBRS_BORDER_RIGHT) rect.right -= borderWidth;
    if (m_dwStyle & CBRS_BORDER_BOTTOM) rect.bottom -= borderWidth;

    // The borders turn with the bar.
    const int gripper = HasGripper(m_dwStyle) ? gripperSpace : 0;
    if (horizontal)
        rect.DeflateRect(CRect(m_cxLeftBorder + gripper, m_cyTopBorder, m_cxRightBorder, m_cyBottomBorder));
    else
        rect.DeflateRect(CRect(m_cyTopBorder, m_cxLeftBorder + gripper, m_cyBottomBorder, m_cxRightBorder));
}

// Symbol: ?CalcInsideRect@CControlBar@@UEBAXAEAVCRect@@H@Z
extern "C" void MS_ABI impl__CalcInsideRect_CControlBar__UEBAXAEAVCRect__H_Z(const CControlBar* pThis, CRect& rect, int bHorz) {
    pThis->CControlBar::CalcInsideRect(rect, bHorz);
}

// Returns the alignment and the borders, with WS_VISIBLE for a bar that will be visible.
DWORD CControlBar::RecalcDelayShow(AFX_SIZEPARENTPARAMS* layout) {
    const bool shown = HasVisibleStyle(this);
    bool show = shown;
    if (m_nStateFlags & delayFlags) {
        show = (m_nStateFlags & openmfc::detail::dock::delayShow) != 0;
        if (show == shown) {
            m_nStateFlags &= ~delayFlags;
        } else if (layout->hDWP) {    // Without one, the caller only measures.
            layout->hDWP = ::DeferWindowPos(layout->hDWP, m_hWnd, nullptr, 0, 0, 0, 0,
                onlyShowOrHide | SWP_NOMOVE | (show ? SWP_SHOWWINDOW : SWP_HIDEWINDOW));
            m_nStateFlags &= ~delayFlags;
        }
    }
    return (m_dwStyle & (CBRS_ALIGN_ANY | CBRS_BORDER_ANY)) | (show ? WS_VISIBLE : 0);
}

// Symbol: ?RecalcDelayShow@CControlBar@@UEAAKPEAUAFX_SIZEPARENTPARAMS@@@Z
extern "C" DWORD MS_ABI impl__RecalcDelayShow_CControlBar__UEAAKPEAUAFX_SIZEPARENTPARAMS___Z(CControlBar* pThis, void* lpLayout) {
    return pThis->CControlBar::RecalcDelayShow(static_cast<AFX_SIZEPARENTPARAMS*>(lpLayout));
}

// The parent asks each bar to take its place at an edge of the free space.
LRESULT CControlBar::OnSizeParent(WPARAM, LPARAM lParam) {
    auto* layout = reinterpret_cast<AFX_SIZEPARENTPARAMS*>(lParam);
    const DWORD style = RecalcDelayShow(layout);
    if (!(style & WS_VISIBLE) || !(style & CBRS_ALIGN_ANY)) return 0;

    const bool horizontal = (style & CBRS_ORIENT_HORZ) != 0;
    DWORD mode = layout->bStretch ? layoutStretch : 0;
    if ((m_dwStyle & CBRS_SIZE_DYNAMIC) && (m_dwStyle & CBRS_FLOATING))
        mode |= layoutHorizontal | layoutMruWidth;
    else
        mode |= horizontal ? layoutHorizontal | layoutHorizontalDock : layoutVerticalDock;
    CSize size = CalcDynamicLayout(-1, mode);

    RECT& space = layout->rect;
    size.cx = std::min<LONG>(size.cx, space.right - space.left);
    size.cy = std::min<LONG>(size.cy, space.bottom - space.top);
    POINT place{space.left, space.top};
    if (horizontal) {
        layout->sizeTotal.cx = std::max<LONG>(layout->sizeTotal.cx, size.cx);
        layout->sizeTotal.cy += size.cy;
        if (style & CBRS_ALIGN_TOP) space.top += size.cy;
        else place.y = space.bottom -= size.cy;
    } else {
        layout->sizeTotal.cx += size.cx;
        layout->sizeTotal.cy = std::max<LONG>(layout->sizeTotal.cy, size.cy);
        if (style & CBRS_ALIGN_LEFT) space.left += size.cx;
        else place.x = space.right -= size.cx;
    }

    if (layout->hDWP) {
        const RECT window{place.x, place.y, place.x + size.cx, place.y + size.cy};
        impl__AfxRepositionWindow__YAXPEAUAFX_SIZEPARENTPARAMS__PEAUHWND____PEBUtagRECT___Z(layout, m_hWnd, &window);
    }
    return 0;
}

// Symbol: ?OnSizeParent@CControlBar@@QEAA_J_K_J@Z
extern "C" __int64 MS_ABI impl__OnSizeParent_CControlBar__QEAA_J_K_J_Z(CControlBar* pThis, UINT64 wParam, __int64 lParam) {
    return ControlBarHandlers::SizeParent(pThis, wParam, lParam);
}

// The borders at the right and at the bottom move with the edge of the window.
// Symbol: ?OnWindowPosChanging@CControlBar@@QEAAXPEAUtagWINDOWPOS@@@Z
extern "C" void MS_ABI impl__OnWindowPosChanging_CControlBar__QEAAXPEAUtagWINDOWPOS___Z(CControlBar* pThis, WINDOWPOS* pWndPos) {
    // The structure may have been changed by the caller, so this is not Default().
    ::DefWindowProcW(pThis->m_hWnd, WM_WINDOWPOSCHANGING, 0, reinterpret_cast<LPARAM>(pWndPos));
    if (pWndPos->flags & SWP_NOSIZE) return;

    RECT window{};
    ::GetWindowRect(pThis->m_hWnd, &window);
    const int width = window.right - window.left;
    const int height = window.bottom - window.top;
    if (pWndPos->cx != width && (pThis->m_dwStyle & CBRS_BORDER_RIGHT)) {
        InvalidateEdge(pThis, pWndPos->cx, pWndPos->cy, true);
        InvalidateEdge(pThis, width, pWndPos->cy, true);
    }
    if (pWndPos->cy != height && (pThis->m_dwStyle & CBRS_BORDER_BOTTOM)) {
        InvalidateEdge(pThis, pWndPos->cx, pWndPos->cy, false);
        InvalidateEdge(pThis, pWndPos->cx, height, false);
    }
}

// ---------------------------------------------------------------------------
// Painting

void CControlBar::DoPaint(CDC* dc) {
    CRect rect;
    ::GetClientRect(m_hWnd, rect);
    DrawBorders(dc, rect);
    DrawGripper(dc, rect);
}

// Symbol: ?DoPaint@CControlBar@@UEAAXPEAVCDC@@@Z
extern "C" void MS_ABI impl__DoPaint_CControlBar__UEAAXPEAVCDC___Z(CControlBar* pThis, CDC* pDC) {
    pThis->CControlBar::DoPaint(pDC);
}

// Symbol: ?OnPaint@CControlBar@@QEAAXXZ
extern "C" void MS_ABI impl__OnPaint_CControlBar__QEAAXXZ(CControlBar* pThis) {
    CPaintDC dc(pThis);
    if (pThis->IsVisible()) pThis->DoPaint(&dc);
}

// Draws the lines at the edges of the window, whose top left corner is the
// origin, and takes their space off the rectangle.
void CControlBar::DrawBorders(CDC* dc, CRect& rect) {
    const DWORD style = m_dwStyle;
    if (!(style & CBRS_BORDER_ANY)) return;

    const CRect outer = rect;
    if (style & CBRS_BORDER_LEFT) rect.left += borderWidth;
    if (style & CBRS_BORDER_TOP) rect.top += borderWidth;
    if (style & CBRS_BORDER_RIGHT) rect.right -= borderWidth;
    if (style & CBRS_BORDER_BOTTOM) rect.bottom -= borderWidth;

    const auto line = [&](int x, int y, int cx, int cy, int color) {
        impl__FillSolidRect_CDC__QEAAXHHHHK_Z(dc, x, y, cx, cy, ::GetSysColor(color));
    };
    const bool etched = (style & CBRS_BORDER_3D) != 0;
    const int depth = etched ? 2 : 1;
    const int height = rect.Height();
    if (style & CBRS_BORDER_LEFT) line(0, rect.top, 1, height, COLOR_BTNSHADOW);
    if (style & CBRS_BORDER_TOP) line(0, 0, outer.right, 1, COLOR_BTNSHADOW);
    if (style & CBRS_BORDER_RIGHT) line(outer.right - depth, rect.top, 1, height, COLOR_BTNSHADOW);
    if (style & CBRS_BORDER_BOTTOM) line(0, outer.bottom - depth, outer.right, 1, COLOR_BTNSHADOW);
    if (!etched) return;
    if (style & CBRS_BORDER_LEFT) line(1, rect.top, 1, height, COLOR_BTNHIGHLIGHT);
    if (style & CBRS_BORDER_TOP) line(0, 1, outer.right, 1, COLOR_BTNHIGHLIGHT);
    if (style & CBRS_BORDER_RIGHT) line(outer.right - 1, rect.top, 1, height, COLOR_BTNHIGHLIGHT);
    if (style & CBRS_BORDER_BOTTOM) line(0, outer.bottom - 1, outer.right, 1, COLOR_BTNHIGHLIGHT);
}

// Symbol: ?DrawBorders@CControlBar@@UEAAXPEAVCDC@@AEAVCRect@@@Z
extern "C" void MS_ABI impl__DrawBorders_CControlBar__UEAAXPEAVCDC__AEAVCRect___Z(CControlBar* pThis, CDC* pDC, CRect& rect) {
    pThis->CControlBar::DrawBorders(pDC, rect);
}

void CControlBar::DrawGripper(CDC* dc, const CRect& rect) {
    if (HasGripper(m_dwStyle) && !DrawThemedGripper(dc, rect, FALSE)) DrawNonThemedGripper(dc, rect);
}

// Symbol: ?DrawGripper@CControlBar@@UEAAXPEAVCDC@@AEBVCRect@@@Z
extern "C" void MS_ABI impl__DrawGripper_CControlBar__UEAAXPEAVCDC__AEBVCRect___Z(CControlBar* pThis, CDC* pDC, const CRect& rect) {
    pThis->CControlBar::DrawGripper(pDC, rect);
}

void CControlBar::DrawNCGripper(CDC* dc, const CRect& rect) {
    if (HasGripper(m_dwStyle) && !DrawThemedGripper(dc, rect, TRUE)) DrawNonThemedGripper(dc, rect);
}

// Symbol: ?DrawNCGripper@CControlBar@@UEAAXPEAVCDC@@AEBVCRect@@@Z
extern "C" void MS_ABI impl__DrawNCGripper_CControlBar__UEAAXPEAVCDC__AEBVCRect___Z(CControlBar* pThis, CDC* pDC, const CRect& rect) {
    pThis->CControlBar::DrawNCGripper(pDC, rect);
}

// The gripper lies between the edge of the rectangle and the client area. In
// a client area there is no such space, so nothing is visible then.
BOOL CControlBar::DrawThemedGripper(CDC* dc, const CRect& rect, BOOL nonClient) {
    if (!m_hReBarTheme) return FALSE;
    const POINT client = nonClient ? ClientOffset(this) : POINT{0, 0};
    const auto centered = [nonClient](LONG edge, LONG clientEdge, LONG size) {
        // Rounds down for positions left of the origin, too.
        return nonClient ? ((edge + clientEdge) >> 1) - size / 2 : edge;
    };
    const auto between = [](LONG first, LONG second) { return std::minmax({first, second}); };

    SIZE part{};
    RECT gripper, space;
    int id;
    if (m_dwStyle & CBRS_ORIENT_HORZ) {
        id = themeGripperVertical;
        ::GetThemePartSize(m_hReBarTheme, dc->m_hDC, id, 0, nullptr, TS_TRUE, &part);
        const LONG x = centered(rect.left, client.x, part.cx);
        const auto [low, high] = between(rect.left, client.x);
        gripper = {x, rect.top + m_cyTopBorder, x + part.cx, rect.bottom - m_cyBottomBorder};
        space = {low, gripper.top, high, gripper.bottom};
    } else {
        id = themeGripper;
        ::GetThemePartSize(m_hReBarTheme, dc->m_hDC, id, 0, nullptr, TS_TRUE, &part);
        const LONG y = centered(rect.top, client.y, part.cy);
        const auto [low, high] = between(rect.top, client.y);
        gripper = {rect.left + m_cyTopBorder, y, rect.right - m_cyBottomBorder, y + part.cy};
        space = {gripper.left, low, gripper.right, high};
    }
    ::DrawThemeBackground(m_hReBarTheme, dc->m_hDC, id, 0, &gripper, &space);
    return TRUE;
}

// Symbol: ?DrawThemedGripper@CControlBar@@UEAAHPEAVCDC@@AEBVCRect@@H@Z
extern "C" int MS_ABI impl__DrawThemedGripper_CControlBar__UEAAHPEAVCDC__AEBVCRect__H_Z(CControlBar* pThis, CDC* pDC, const CRect& rect, int bNCArea) {
    return pThis->CControlBar::DrawThemedGripper(pDC, rect, bNCArea);
}

BOOL CControlBar::DrawNonThemedGripper(CDC* dc, const CRect& rect) {
    RECT gripper;
    if (m_dwStyle & CBRS_ORIENT_HORZ)
        gripper = {rect.left + gripperOffset, rect.top + m_cyTopBorder,
                   rect.left + gripperOffset + gripperWidth, rect.bottom - m_cyBottomBorder};
    else
        gripper = {rect.left + m_cyTopBorder, rect.top + gripperOffset,
                   rect.right - m_cyBottomBorder, rect.top + gripperOffset + gripperWidth};
    impl__Draw3dRect_CDC__QEAAXPEBUtagRECT__KK_Z(dc, &gripper, ::GetSysColor(COLOR_BTNHIGHLIGHT), ::GetSysColor(COLOR_BTNSHADOW));
    return TRUE;
}

// Symbol: ?DrawNonThemedGripper@CControlBar@@UEAAHPEAVCDC@@AEBVCRect@@@Z
extern "C" int MS_ABI impl__DrawNonThemedGripper_CControlBar__UEAAHPEAVCDC__AEBVCRect___Z(CControlBar* pThis, CDC* pDC, const CRect& rect) {
    return pThis->CControlBar::DrawNonThemedGripper(pDC, rect);
}

// Symbol: ?EraseNonClient@CControlBar@@QEAAXXZ
extern "C" void MS_ABI impl__EraseNonClient_CControlBar__QEAAXXZ(CControlBar* pThis) {
    CWindowDC dc(pThis);
    const POINT offset = ClientOffset(pThis);
    RECT client{}, window{};
    ::GetClientRect(pThis->m_hWnd, &client);
    ::OffsetRect(&client, offset.x, offset.y);
    impl__ExcludeClipRect_CDC__QEAAHPEBUtagRECT___Z(&dc, &client);

    ::GetWindowRect(pThis->m_hWnd, &window);
    CRect rect(0, 0, window.right - window.left, window.bottom - window.top);
    pThis->DrawBorders(&dc, rect);
    impl__IntersectClipRect_CDC__QEAAHPEBUtagRECT___Z(&dc, rect);    // The background must not cover the borders.
    ::SendMessageW(pThis->m_hWnd, WM_ERASEBKGND, reinterpret_cast<WPARAM>(dc.m_hDC), 0);
    pThis->DrawNCGripper(&dc, rect);
}

// Symbol: ?OnCtlColor@CControlBar@@QEAAPEAUHBRUSH__@@PEAVCDC@@PEAVCWnd@@I@Z
extern "C" HBRUSH MS_ABI impl__OnCtlColor_CControlBar__QEAAPEAUHBRUSH____PEAVCDC__PEAVCWnd__I_Z(CControlBar* pThis, CDC* pDC, CWnd* pWnd, UINT nCtlColor) {
    LONGLONG result = 0;
    if (pWnd && pWnd->SendChildNotifyLastMsg(&result)) return reinterpret_cast<HBRUSH>(result);
    if (!HasBarColors(pWnd, nCtlColor)) return reinterpret_cast<HBRUSH>(pThis->Default());
    ::SetBkColor(pDC->m_hDC, ::GetSysColor(COLOR_BTNFACE));
    ::SetTextColor(pDC->m_hDC, ::GetSysColor(COLOR_BTNTEXT));
    return ::GetSysColorBrush(COLOR_BTNFACE);
}

// ---------------------------------------------------------------------------
// Messages for the owner, and updating while the program is idle

LRESULT CControlBar::WindowProc(UINT message, WPARAM wParam, LPARAM lParam) {
    if (!IsForOwner(message)) return CWnd::WindowProc(message, wParam, lParam);

    LRESULT result = 0;
    if (OnWndMsg(message, wParam, lParam, &result)) return result;
    CWnd* owner = message == WM_COMMAND && m_pInPlaceOwner ? static_cast<CWnd*>(m_pInPlaceOwner) : OwnerOf(this);
    if (owner) {
        result = owner->SendMessageW(message, wParam, lParam);
        if (message != WM_NOTIFY || !TipIsMissing(reinterpret_cast<const NMHDR*>(lParam))) return result;
    }
    return CWnd::WindowProc(message, wParam, lParam);
}

// Symbol: ?WindowProc@CControlBar@@UEAA_JI_K_J@Z
extern "C" LRESULT MS_ABI impl__WindowProc_CControlBar__UEAA_JI_K_J_Z(
    CControlBar* bar, UINT message, WPARAM wParam, LPARAM lParam) {
    return bar->CControlBar::WindowProc(message, wParam, lParam);
}

void CControlBar::OnUpdateCmdUI(CFrameWnd*, BOOL) {}

LRESULT CControlBar::OnIdleUpdateCmdUI(WPARAM wParam, LPARAM) {
    if (m_nStateFlags & delayFlags) {
        const bool show = (m_nStateFlags & openmfc::detail::dock::delayShow) != 0;
        m_nStateFlags &= ~delayFlags;
        if (show != HasVisibleStyle(this))
            ::SetWindowPos(m_hWnd, nullptr, 0, 0, 0, 0,
                onlyShowOrHide | SWP_NOMOVE | (show ? SWP_SHOWWINDOW : SWP_HIDEWINDOW));
    }
    if (!HasVisibleStyle(this)) return 0;

    CWnd* owner = OwnerOf(this);
    CFrameWnd* target = owner && owner->IsFrameWnd() ? static_cast<CFrameWnd*>(owner) : GetParentFrame();
    if (target) OnUpdateCmdUI(target, static_cast<BOOL>(wParam));
    return 0;
}

// Symbol: ?OnIdleUpdateCmdUI@CControlBar@@QEAA_J_K_J@Z
extern "C" __int64 MS_ABI impl__OnIdleUpdateCmdUI_CControlBar__QEAA_J_K_J_Z(CControlBar* pThis, UINT64 wParam, __int64 lParam) {
    return ControlBarHandlers::IdleUpdate(pThis, wParam, lParam);
}

// Symbol: ?OnInitialUpdate@CControlBar@@QEAAXXZ
extern "C" void MS_ABI impl__OnInitialUpdate_CControlBar__QEAAXXZ(CControlBar* pThis) {
    ControlBarHandlers::IdleUpdate(pThis, TRUE, 0);
}

// Symbol: ?OnHelpHitTest@CControlBar@@QEAA_J_K_J@Z
extern "C" __int64 MS_ABI impl__OnHelpHitTest_CControlBar__QEAA_J_K_J_Z(CControlBar* pThis, UINT64 /*wParam*/, __int64 lParam) {
    const INT_PTR hit = pThis->OnToolHitTest(CPoint(GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)), nullptr);
    if (hit != -1) return helpBaseCommand + hit;
    const UINT id = ::GetDlgCtrlID(pThis->m_hWnd);
    return id ? helpBaseControl + id : 0;
}

// ---------------------------------------------------------------------------
// Status bar text for the item under the mouse

BOOL CControlBar::SetStatusText(int) {
    return FALSE;
}

// Symbol: ?SetStatusText@CControlBar@@UEAAHH@Z
extern "C" int MS_ABI impl__SetStatusText_CControlBar__UEAAHH_Z(CControlBar* pThis, int nHit) {
    return pThis->CControlBar::SetStatusText(nHit);
}

BOOL CControlBar::SetStatusText(INT_PTR hit) {
    // A program that overrides the function with the int parameter learns
    // whether there is an item, and can take over.
    if (SetStatusText(hit > 0 ? 1 : -1)) return TRUE;

    CWnd* owner = OwnerOf(this);
    const FlybyStatus status = ThreadFlybyStatus();
    if (hit == -1) {
        status.bar = nullptr;
        if (!(m_nStateFlags & statusSet)) {
            ::KillTimer(m_hWnd, waitTimer);
            return FALSE;
        }
        m_nStateFlags &= ~statusSet;
        if (owner) owner->SendMessageW(popMessageString, idleMessage);
        return TRUE;
    }

    if ((m_nStateFlags & statusSet) && hit == status.lastHit) return FALSE;
    status.bar = this;
    m_nStateFlags |= statusSet;
    if (owner) owner->SendMessageW(setMessageString, hit);
    impl__ResetTimer_CControlBar__QEAAX_KI_Z(this, checkTimer, checkTime);
    return TRUE;
}

// Symbol: ?SetStatusText@CControlBar@@UEAAH_J@Z
extern "C" int MS_ABI impl__SetStatusText_CControlBar__UEAAH_J_Z(CControlBar* pThis, __int64 nHit) {
    return pThis->CControlBar::SetStatusText(INT_PTR(nHit));
}

// Symbol: ?ResetTimer@CControlBar@@QEAAX_KI@Z
extern "C" void MS_ABI impl__ResetTimer_CControlBar__QEAAX_KI_Z(CControlBar* pThis, UINT64 nIDEvent, UINT uElapse) {
    ::KillTimer(pThis->m_hWnd, waitTimer);
    ::KillTimer(pThis->m_hWnd, checkTimer);
    ::SetTimer(pThis->m_hWnd, nIDEvent, uElapse, nullptr);
}

// Symbol: ?OnTimer@CControlBar@@QEAAX_K@Z
extern "C" void MS_ABI impl__OnTimer_CControlBar__QEAAX_K_Z(CControlBar* pThis, UINT64 nIDEvent) {
    if (::GetKeyState(VK_LBUTTON) < 0) return;    // The pressed button keeps the mouse.

    const HWND window = pThis->m_hWnd;
    POINT screen{};
    ::GetCursorPos(&screen);
    POINT client = screen;
    ::ScreenToClient(window, &client);
    INT_PTR hit = pThis->OnToolHitTest(CPoint(client), nullptr);

    if (hit >= 0) {
        const auto isPartOfBar = [window](HWND other) { return other == window || ::IsChild(window, other); };
        const HWND capture = ::GetCapture();
        if (!pThis->IsTopParentActive() || !isPartOfBar(::WindowFromPoint(screen)) ||
            (capture && !isPartOfBar(capture)))
            hit = -1;
    }

    if (nIDEvent == waitTimer) ::KillTimer(window, waitTimer);
    if (hit < 0) {
        ::KillTimer(window, checkTimer);
        pThis->SetStatusText(INT_PTR(-1));
        ThreadFlybyStatus().lastHit = -1;
    } else if (nIDEvent == waitTimer) {
        pThis->SetStatusText(hit);
    }
}

BOOL CControlBar::PreTranslateMessage(MSG* message) {
    if (CWnd::PreTranslateMessage(message)) return TRUE;
    if (CanChangeStatusText(this, message->message)) FollowMouse(this, *message);

    // In help mode the program shows help instead of using accelerators.
    const CFrameWnd* top = GetTopLevelFrame();
    if (top && top->m_retailMiddle.m_bHelpMode) return FALSE;

    for (CWnd* window = OwnerOf(this); window; window = window->GetParentFrame())
        if (window->PreTranslateMessage(message)) return TRUE;
    return PreTranslateInput(message);
}

// Symbol: ?PreTranslateMessage@CControlBar@@UEAAHPEAUtagMSG@@@Z
extern "C" int MS_ABI impl__PreTranslateMessage_CControlBar__UEAAHPEAUtagMSG___Z(CControlBar* pThis, MSG* pMsg) {
    return pThis->CControlBar::PreTranslateMessage(pMsg);
}

// ---------------------------------------------------------------------------
// Docking

// Symbol: ?OnMouseActivate@CControlBar@@QEAAHPEAVCWnd@@II@Z
extern "C" int MS_ABI impl__OnMouseActivate_CControlBar__QEAAHPEAVCWnd__II_Z(CControlBar* pThis, CWnd* /*pDesktopWnd*/, UINT /*nHitTest*/, UINT /*message*/) {
    if (!impl__IsFloating_CControlBar__QEBAHXZ(pThis)) return static_cast<int>(pThis->Default());
    pThis->ActivateTopParent();
    return MA_NOACTIVATE;
}

namespace {

// A click between the items is for the bar as a whole.
DockContext* ContextForClick(CControlBar* bar, CPoint point) {
    if (!bar->m_pDockBar || bar->OnToolHitTest(point, nullptr) != -1) return nullptr;
    return static_cast<DockContext*>(bar->m_pDockContext);
}

} // namespace

// Symbol: ?OnLButtonDown@CControlBar@@QEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonDown_CControlBar__QEAAXIVCPoint___Z(CControlBar* pThis, UINT /*nFlags*/, CPoint point) {
    if (void* context = ContextForClick(pThis, point)) {
        POINT screen{point.x, point.y};
        ::ClientToScreen(pThis->m_hWnd, &screen);
        Virtual<0>(impl__StartDrag_CDockContext__UEAAXVCPoint___Z)(context, CPoint(screen));
    } else {
        pThis->Default();
    }
}

// Symbol: ?OnLButtonDblClk@CControlBar@@QEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonDblClk_CControlBar__QEAAXIVCPoint___Z(CControlBar* pThis, UINT /*nFlags*/, CPoint point) {
    if (void* context = ContextForClick(pThis, point))
        Virtual<2>(impl__ToggleDocking_CDockContext__UEAAXXZ)(context);
    else
        pThis->Default();
}

// Symbol: ?GetBarInfo@CControlBar@@QEAAXPEAVCControlBarInfo@@@Z
extern "C" void MS_ABI impl__GetBarInfo_CControlBar__QEAAXPEAVCControlBarInfo___Z(
    CControlBar* bar, void* storage) {
    auto& info = *static_cast<S_Ccontrolbarinfo*>(storage);
    info.m_nBarID = ::GetDlgCtrlID(bar->m_hWnd);
    info.m_pBar = bar;
    info.m_bVisible = bar->IsVisible();
    info.m_nMRUWidth = bar->m_nMRUWidth;

    if (const auto* dock = static_cast<const CControlBar*>(bar->m_pDockBar)) {
        RECT window{};
        ::GetWindowRect(bar->m_hWnd, &window);
        ::MapWindowPoints(nullptr, dock->m_hWnd, reinterpret_cast<POINT*>(&window), 2);
        info.m_pointPos = {window.left, window.top};
        if (const auto* context = static_cast<const DockContext*>(bar->m_pDockContext)) {
            info.m_bDocking = TRUE;
            info.m_uMRUDockID = context->m_uMRUDockID;
            info.m_rectMRUDockPos = context->m_rectMRUDockPos;
            info.m_dwMRUFloatStyle = context->m_dwMRUFloatStyle;
            info.m_ptMRUFloatPos = context->m_ptMRUFloatPos;
        }
    }
    if (bar->IsDockBar()) impl__GetBarInfo_CDockBar__QEAAXPEAVCControlBarInfo___Z(bar, storage);
}

// Symbol: ?SetBarInfo@CControlBar@@QEAAXPEAVCControlBarInfo@@PEAVCFrameWnd@@@Z
extern "C" void MS_ABI impl__SetBarInfo_CControlBar__QEAAXPEAVCControlBarInfo__PEAVCFrameWnd___Z(
    CControlBar* bar, void* storage, CFrameWnd* frame) {
    if (bar->IsDockBar()) {
        impl__SetBarInfo_CDockBar__QEAAXPEAVCControlBarInfo__PEAVCFrameWnd___Z(bar, storage, frame);
        return;
    }

    const auto& info = *static_cast<const S_Ccontrolbarinfo*>(storage);
    bar->m_nMRUWidth = info.m_nMRUWidth;
    bar->CalcDynamicLayout(0, layoutHorizontal | layoutMruWidth | layoutCommit);
    if (auto* context = static_cast<DockContext*>(bar->m_pDockContext); context && info.m_bDocking) {
        context->m_uMRUDockID = info.m_uMRUDockID;
        context->m_rectMRUDockPos = info.m_rectMRUDockPos;
        context->m_dwMRUFloatStyle = info.m_dwMRUFloatStyle;
        context->m_ptMRUFloatPos = info.m_ptMRUFloatPos;
    }
    // The position is one in the dock bar.
    ::SetWindowPos(bar->m_hWnd, nullptr, info.m_pointPos.x, info.m_pointPos.y, 0, 0,
        onlyShowOrHide | (info.m_bVisible ? SWP_SHOWWINDOW : SWP_HIDEWINDOW) | (bar->m_pDockBar ? 0 : SWP_NOMOVE));
}

OPENMFC_BEGIN_MESSAGE_MAP(CControlBar, CWnd)
    ON_WM_CREATE()
    ON_WM_DESTROY()
    ON_MESSAGE(openmfc::detail::dock::sizeParentMessage, &ThisClass::OnSizeParent)
    ON_MESSAGE(0x0363, &ThisClass::OnIdleUpdateCmdUI)
    OPENMFC_EXPORTED_HANDLER(WM_TIMER, 0, 0, 0, AfxSig_v_up_v, impl__OnTimer_CControlBar__QEAAX_K_Z)
    OPENMFC_EXPORTED_HANDLER(WM_PAINT, 0, 0, 0, AfxSig_v_v_v, impl__OnPaint_CControlBar__QEAAXXZ)
    OPENMFC_EXPORTED_HANDLER(0x19, 0, 0, 0, AfxSig_CTLCOLOR, impl__OnCtlColor_CControlBar__QEAAPEAUHBRUSH____PEAVCDC__PEAVCWnd__I_Z)
    OPENMFC_EXPORTED_HANDLER(WM_WINDOWPOSCHANGING, 0, 0, 0, AfxSig_v_v_WINDOWPOS, impl__OnWindowPosChanging_CControlBar__QEAAXPEAUtagWINDOWPOS___Z)
    OPENMFC_EXPORTED_HANDLER(WM_SHOWWINDOW, 0, 0, 0, AfxSig_v_u_u, HandleByDefault)
    OPENMFC_EXPORTED_HANDLER(WM_LBUTTONDOWN, 0, 0, 0, AfxSig_v_u_p, impl__OnLButtonDown_CControlBar__QEAAXIVCPoint___Z)
    OPENMFC_EXPORTED_HANDLER(WM_LBUTTONDBLCLK, 0, 0, 0, AfxSig_v_u_p, impl__OnLButtonDblClk_CControlBar__QEAAXIVCPoint___Z)
    OPENMFC_EXPORTED_HANDLER(WM_MOUSEACTIVATE, 0, 0, 0, AfxSig_i_W_uu, impl__OnMouseActivate_CControlBar__QEAAHPEAVCWnd__II_Z)
    OPENMFC_EXPORTED_HANDLER(WM_CANCELMODE, 0, 0, 0, AfxSig_v_v_v, HandleByDefault)
    OPENMFC_EXPORTED_HANDLER(WM_THEMECHANGED, 0, 0, 0, AfxSig_l, impl__OnThemeChanged_CControlBar__QEAA_JXZ)
    OPENMFC_EXPORTED_HANDLER(0x364, 0, 0, 0, AfxSig_v_v_v, impl__OnInitialUpdate_CControlBar__QEAAXXZ)
    OPENMFC_EXPORTED_HANDLER(0x366, 0, 0, 0, AfxSig_l_w_l, impl__OnHelpHitTest_CControlBar__QEAA_J_K_J_Z)
    OPENMFC_EXPORTED_HANDLER(WM_ERASEBKGND, 0, 0, 0, AfxSig_b_D_v, HandleByDefault)
END_MESSAGE_MAP()

// Symbol: ?GetMessageMap@CControlBar@@MEBAPEBUAFX_MSGMAP@@XZ
extern "C" const AFX_MSGMAP* impl__GetMessageMap_CControlBar__MEBAPEBUAFX_MSGMAP__XZ(const void*) {
    return CControlBar::GetThisMessageMap();
}

// Symbol: ?GetThisMessageMap@CControlBar@@KAPEBUAFX_MSGMAP@@XZ
extern "C" const AFX_MSGMAP* impl__GetThisMessageMap_CControlBar__KAPEBUAFX_MSGMAP__XZ() {
    return CControlBar::GetThisMessageMap();
}
