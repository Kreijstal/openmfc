// CMFCPopupMenu: the window that shows the items of a menu in a CMFCPopupMenuBar.
//
// The popup places itself next to its button, the bar inside of it and around the bar the
// logo, the tear-off caption, the grip for resizing and the arrows or the bar for scrolling.

#define OPENMFC_APPCORE_IMPL

#include "detail/CMFCColorButtonSupport.h"
#include "detail/CMFCDropDownListBoxSupport.h"
#include "detail/MenuFrame.h"
#include "detail/MenuTearOffSupport.h"
#include "detail/MessageMapEntries.h"
#include "detail/MfccoreSupport.h"
#include "detail/RibbonElementSideState.h"
#include "detail/VirtualCall.h"

#include <algorithm>
#include <commctrl.h>
#include <memory>
#include <oleacc.h>
#include <unordered_map>
#include <utility>

extern "C" {
extern std::uint32_t impl__m_AnimationType_CMFCPopupMenu__1W4ANIMATION_TYPE_1_A;
extern std::uint32_t impl__m_AnimationSpeed_CMFCPopupMenu__1IA;
extern std::int32_t impl__m_bForceShadow_CMFCPopupMenu__1HA;
extern std::int32_t impl__m_bForceMenuFocus_CMFCPopupMenu__1HA;
extern std::int32_t impl__m_bAlwaysShowEmptyToolsEntry_CMFCPopupMenu__1HA;
extern std::int32_t impl__m_nMinWidth_CMFCPopupMenu__1HA;
extern void* impl__m_pActivePopupMenu_CMFCPopupMenu__1PEAV1_EA;
extern std::int32_t impl__m_bMenuShadows_CMFCMenuBar__1HA;
extern std::int32_t impl__m_bRecentlyUsedMenus_CMFCMenuBar__1HA;
extern std::int32_t impl__m_bShowAllCommands_CMFCMenuBar__1HA;
extern std::int32_t impl__m_bCustomizeMode_CMFCToolBar__1HA;
extern CUIntList impl__m_lstBasicCommands_CMFCToolBar__1V__CList_II__A;
extern void* impl__afxUserToolsManager__3PEAVCUserToolsManager__EA;
extern CMenuHash impl__afxMenuHash__3VCMenuHash__A;
extern unsigned char impl__afxGlobalUtils__3VCGlobalUtils__A[16];

const wchar_t* MS_ABI impl__AfxRegisterWndClass__YAPEB_WIPEAUHICON____PEAUHBRUSH____0_Z(UINT, HCURSOR, HBRUSH, HICON);
LRESULT MS_ABI impl__Default_CWnd__IEAA_JXZ(CWnd*);
CFrameWnd* MS_ABI impl__GetTopLevelFrame_CWnd__QEBAPEAVCFrameWnd__XZ(const CWnd*);
int MS_ABI impl__OnCreate_CFrameWnd__IEAAHPEAUtagCREATESTRUCTW___Z(CFrameWnd*, CREATESTRUCTW*);
void MS_ABI impl__OnDestroy_CFrameWnd__IEAAXXZ(CFrameWnd*);
void MS_ABI impl__OnSize_CFrameWnd__IEAAXIHH_Z(CFrameWnd*, unsigned int, int, int);
int MS_ABI impl__OnSetCursor_CFrameWnd__IEAAHPEAVCWnd__II_Z(CFrameWnd*, CWnd*, unsigned int, unsigned int);
int MS_ABI impl__OnCmdMsg_CFrameWnd__UEAAHIHPEAXPEAUAFX_CMDHANDLERINFO___Z(void*, unsigned int, int, void*, void*);
int MS_ABI impl__PreTranslateMessage_CFrameWnd__UEAAHPEAUtagMSG___Z(CFrameWnd*, MSG*);
int MS_ABI impl__OnNotify_CWnd__MEAAH_K_JPEA_J_Z(CWnd*, WPARAM, LPARAM, LRESULT*);
void MS_ABI impl__AfxThrowInvalidArgException__YAXXZ();

CRuntimeClass* MS_ABI impl__GetThisClass_CMFCShowAllButton__SAPEAUCRuntimeClass__XZ();
CRuntimeClass* MS_ABI impl__GetThisClass_CMFCRibbonPanelMenu__SAPEAUCRuntimeClass__XZ();
CRuntimeClass* MS_ABI impl__GetThisClass_CMFCPropertyPage__SAPEAUCRuntimeClass__XZ();
CRuntimeClass* MS_ABI impl__GetThisClass_COleIPFrameWndEx__SAPEAUCRuntimeClass__XZ();
CRuntimeClass* MS_ABI impl__GetThisClass_COleDocIPFrameWndEx__SAPEAUCRuntimeClass__XZ();
void MS_ABI impl__SetActiveMenu_CDialogEx__IEAAXPEAVCMFCPopupMenu___Z(CDialogEx*, void*);
void MS_ABI impl__SetActiveMenu_CMFCPropertyPage__IEAAXPEAVCMFCPopupMenu___Z(void*, void*);
void MS_ABI impl__SetDroppedDown_CMFCRibbonBaseElement__IEAAXPEAVCMFCPopupMenu___Z(CMFCRibbonBaseElement*, CMFCPopupMenu*);
void* MS_ABI impl__GetParentWnd_CMFCRibbonBaseElement__UEBAPEAVCWnd__XZ(const void*);
void MS_ABI impl__Repos_CMFCShadowWnd__AEAAXXZ(void*);
void MS_ABI impl__CloseContextMenu_CMFCToolBarsMenuPropertyPage__QEAAXPEAVCMFCPopupMenu___Z(void*, void*);
int MS_ABI impl__StartTearOff_CPaneFrameWnd__QEAAHPEAVCMFCPopupMenu___Z(void*, void*);
int MS_ABI impl__AddPane_CDockingManager__QEAAHPEAVCBasePane__HHH_Z(CDockingManager*, CBasePane*, int, int, int);
CDockingManager* MS_ABI impl__GetDockingManager_CGlobalUtils__QEAAPEAVCDockingManager__PEAVCWnd___Z(CGlobalUtils*, CWnd*);
CBasePane* MS_ABI impl__FindPaneByID_CDockingManager__UEAAPEAVCBasePane__IH_Z(CDockingManager*, UINT, int);
void MS_ABI impl__RemovePaneFromDockManager_CDockingManager__QEAAXPEAVCBasePane__HHH0_Z(
    CDockingManager*, CBasePane*, int, int, int, CBasePane*);


void MS_ABI impl__Initialize_CMFCPopupMenu__IEAAXXZ(void*);
void MS_ABI impl__UpdateBottomWindows_CMFCPopupMenu__IEAAXH_Z(void*, int);
long MS_ABI impl__get_accChild_CMFCToolBar__MEAAJUtagVARIANT__PEAPEAUIDispatch___Z(CMFCToolBar*, VARIANT, IDispatch**);
long MS_ABI impl__get_accChildCount_CMFCToolBar__MEAAJPEAJ_Z(CMFCToolBar*, long*);
long MS_ABI impl__get_accName_CBasePane__UEAAJUtagVARIANT__PEAPEA_W_Z(CBasePane*, const VARIANT*, BSTR*);
}

namespace {
// The enumerations of the public class.
enum AnimationType : unsigned { NoAnimation, Unfold, Slide, Fade, SystemAnimation = 999 };
enum MenuArea { InMenu, InRightShadow, InBottomShadow, InLogo, Outside, InTearOffCaption };
enum LogoLocation { LogoLeft, LogoRight, LogoTop, LogoBottom };
enum DropDirection { DropNone, DropBottom, DropTop, DropRight, DropLeft };
enum GripKind { GripBottom, GripBottomRight, GripTop, GripTopRight };

constexpr UINT_PTR AnimationTimer = 0xec15;
constexpr UINT_PTR ScrollTimer = 0xec16;
constexpr UINT ScrollDelay = 80;
constexpr UINT BarID = 1;
constexpr UINT NoCommand = UINT(-1);
constexpr int VerticalGripHeight = 9;
constexpr int CornerGripSize = 12;
constexpr int TearOffCaptionHeight = 10;
constexpr int FadeStep = 10;

using openmfc::detail::Virtual;
using openmfc::detail::mfccore::DropDownListBox;

bool IsCustomizing() { return impl__m_bCustomizeMode_CMFCToolBar__1HA != FALSE; }
CMFCPopupMenu* ActiveMenu() { return static_cast<CMFCPopupMenu*>(impl__m_pActivePopupMenu_CMFCPopupMenu__1PEAV1_EA); }
void SetActiveMenu(CMFCPopupMenu* popup) { impl__m_pActivePopupMenu_CMFCPopupMenu__1PEAV1_EA = popup; }

// Where the menu opens relative to the place it was opened from.
enum class Origin { Point, Button, Side };

struct PopupLayout {
    Origin origin = Origin::Point;
    bool placed = false;
    bool running = false;       // The window is being moved, its messages only arrange the children.
    bool showAll = false;
    CSize natural{0, 0};        // The size without the limits of the screen
    CPoint location{0, 0};      // The position that was computed for this size
};

std::unordered_map<const CMFCPopupMenu*, PopupLayout>& Layouts() {
    // Outlives the thread: menus can be destroyed with it.
    static thread_local auto& layouts = *new std::unordered_map<const CMFCPopupMenu*, PopupLayout>;
    return layouts;
}

// A program can have deleted the menu in a function it overrides.
bool IsAlive(const CMFCPopupMenu* popup, HWND window) {
    return window && CWnd::FromHandlePermanent(window) == popup;
}

CMFCPopupMenuBar* BarOf(CMFCPopupMenu& popup) {
    auto* bar = popup.GetMenuBar();
    return bar && bar->m_hWnd ? bar : nullptr;
}

CMFCToolBar* ParentToolBar(const CMFCPopupMenu& popup) {
    auto* window = popup.m_pParentBtn ? popup.m_pParentBtn->m_pWndParent : nullptr;
    return window && window->IsKindOf(RUNTIME_CLASS(CMFCToolBar)) ? static_cast<CMFCToolBar*>(window) : nullptr;
}

CMFCPopupMenu* ParentMenu(const CMFCPopupMenu& popup) {
    const auto* bar = ParentToolBar(popup);
    if (!bar || !bar->IsKindOf(RUNTIME_CLASS(CMFCPopupMenuBar))) return nullptr;
    auto* window = static_cast<CWnd*>(CWnd::FromHandlePermanent(::GetParent(bar->m_hWnd)));
    return window && window->IsKindOf(RUNTIME_CLASS(CMFCPopupMenu)) ? static_cast<CMFCPopupMenu*>(window) : nullptr;
}

bool IsSame(CSize a, CSize b) { return a.cx == b.cx && a.cy == b.cy; }
bool IsSame(CPoint a, CPoint b) { return a.x == b.x && a.y == b.y; }
bool IsMirrored(HWND window) { return ::GetWindowLongPtrW(window, GWL_EXSTYLE) & WS_EX_LAYOUTRTL; }

RECT ScreenAt(POINT point) {
    MONITORINFO monitor{sizeof(monitor)};
    if (::GetMonitorInfoW(::MonitorFromPoint(point, MONITOR_DEFAULTTONEAREST), &monitor)) return monitor.rcWork;
    return {0, 0, ::GetSystemMetrics(SM_CXSCREEN), ::GetSystemMetrics(SM_CYSCREEN)};
}

CRect ClientOf(HWND window) {
    CRect client(0, 0, 0, 0);
    ::GetClientRect(window, client);
    return client;
}

// The menu without its shadow, in client coordinates.
CRect MenuRect(const CMFCPopupMenu& popup) {
    CRect menu = ClientOf(popup.m_hWnd);
    menu.right -= popup.m_iShadowSize;
    menu.bottom -= popup.m_iShadowSize;
    return menu;
}

bool HasScrollBar(const CMFCPopupMenu& popup) { return popup.m_bShowScrollBar && popup.m_bScrollable; }
bool HasTearOffCaption(const CMFCPopupMenu& popup) {
    return popup.m_pParentBtn && popup.m_pParentBtn->GetTearOff() && !IsCustomizing();
}
int GripHeight(CSize minimum) { return minimum.cx > 0 ? CornerGripSize : VerticalGripHeight; }
int GripHeight(const CMFCPopupMenu& popup) { return popup.m_bIsResizable ? GripHeight(popup.m_sizeMinResize) : 0; }
bool LogoIsVertical(const CMFCPopupMenu& popup) {
    return popup.m_nLogoLocation == LogoLeft || popup.m_nLogoLocation == LogoRight;
}

// The area of the parent button on the screen.
bool ParentAreaOnScreen(CMFCPopupMenu& popup, CRect& area) {
    area.SetRectEmpty();
    auto* window = popup.GetParentArea(area);
    if (!window || !window->GetSafeHwnd()) return false;
    ::MapWindowPoints(window->GetSafeHwnd(), nullptr, reinterpret_cast<POINT*>(&area), 2);
    return true;
}
}

// Scrolling

namespace {
CMFCToolBarButton* LastItem(const CMFCPopupMenuBar& bar) { return bar.GetCount() ? bar.GetButton(bar.GetCount() - 1) : nullptr; }

int MaxScrollOffset(const CMFCPopupMenuBar& bar) {
    const auto* last = LastItem(bar);
    const int row = bar.GetRowHeight();
    if (!last || row <= 0) return 0;
    const int hidden = last->m_rect.bottom + bar.m_iOffset * row - ClientOf(bar.m_hWnd).bottom;
    return hidden > 0 ? (hidden + row - 1) / row : 0;
}

void UpdateScrollRange(CMFCPopupMenu& popup) {
    const auto* bar = BarOf(popup);
    if (!bar || !popup.m_wndScrollBarVert.m_hWnd) return;
    SCROLLINFO info{sizeof(info), SIF_ALL};
    info.nMax = MaxScrollOffset(*bar);
    info.nPage = 1;
    info.nPos = bar->m_iOffset;
    ::SetScrollInfo(popup.m_wndScrollBarVert.m_hWnd, SB_CTL, &info, TRUE);
}

// Puts the bar and what surrounds it into the window.
void ArrangeChildren(CMFCPopupMenu& popup) {
    auto* bar = BarOf(popup);
    if (!bar) return;
    const int border = popup.GetBorderSize();
    CRect inner = MenuRect(popup);
    inner.DeflateRect(border, border);
    CRect items = inner;

    popup.m_rectTearOffCaption.SetRectEmpty();
    if (HasTearOffCaption(popup)) {
        popup.m_rectTearOffCaption = CRect(inner.left, inner.top, inner.right, inner.top + TearOffCaptionHeight);
        items.top += TearOffCaptionHeight;
    }
    if (const int grip = GripHeight(popup)) {
        popup.m_rectResize = inner;
        if (popup.m_bIsResizeBarOnTop) {
            popup.m_rectResize.bottom = inner.top + grip;
            items.top += grip;
        } else {
            popup.m_rectResize.top = inner.bottom - grip;
            items.bottom -= grip;
        }
    }
    switch (popup.m_nLogoLocation) {
    case LogoLeft: items.left += popup.m_iLogoWidth; break;
    case LogoRight: items.right -= popup.m_iLogoWidth; break;
    case LogoTop: items.top += popup.m_iLogoWidth; break;
    case LogoBottom: items.bottom -= popup.m_iLogoWidth; break;
    }

    const HWND scrollBar = popup.m_wndScrollBarVert.m_hWnd;
    if (HasScrollBar(popup)) {
        const int width = ::GetSystemMetrics(SM_CXVSCROLL);
        items.right -= width;
        ::SetWindowPos(scrollBar, nullptr, items.right, items.top, width, items.Height(),
                       SWP_NOZORDER | SWP_NOACTIVATE | SWP_SHOWWINDOW);
    } else {
        if (scrollBar) ::ShowWindow(scrollBar, SW_HIDE);
        const int arrow = popup.m_iScrollBtnHeight;
        if (!popup.m_rectScrollUp.IsRectEmpty()) {
            popup.m_rectScrollUp = CRect(items.left, items.top + border, items.right, items.top + border + arrow);
            items.top = popup.m_rectScrollUp.bottom;
        }
        if (!popup.m_rectScrollDn.IsRectEmpty()) {
            popup.m_rectScrollDn = CRect(items.left, items.bottom - arrow, items.right, items.bottom);
            items.bottom = popup.m_rectScrollDn.top - border;
        }
    }
    popup.m_nMenuBarHeight = items.Height();
    if (IsCustomizing()) bar->AdjustLocations();
    ::SetWindowPos(bar->m_hWnd, nullptr, items.left, items.top, items.Width(), items.Height(),
                   SWP_NOZORDER | SWP_NOACTIVATE);
}

// Shows and hides the arrows or updates the scroll bar.
bool AdjustScroll(CMFCPopupMenu& popup, bool force) {
    if (!popup.m_bScrollable || !BarOf(popup)) return false;
    if (HasScrollBar(popup)) {
        UpdateScrollRange(popup);
        return true;
    }
    const bool up = popup.IsScrollUpAvailable();
    const bool down = popup.IsScrollDnAvailable();
    if (!force && up != (popup.m_rectScrollUp.IsRectEmpty() != FALSE) && down != (popup.m_rectScrollDn.IsRectEmpty() != FALSE))
        return true;
    const CRect shown(0, 0, 1, 1), hidden(0, 0, 0, 0);
    popup.m_rectScrollUp = up ? shown : hidden;
    popup.m_rectScrollDn = down ? shown : hidden;
    ArrangeChildren(popup);
    ::RedrawWindow(popup.m_hWnd, nullptr, nullptr, RDW_INVALIDATE | RDW_UPDATENOW);
    return true;
}

void ScrollTo(CMFCPopupMenu& popup, int offset) {
    auto* bar = BarOf(popup);
    if (!bar || !popup.m_bScrollable) return;
    offset = std::clamp(offset, 0, MaxScrollOffset(*bar));
    if (offset == bar->m_iOffset) return;
    bar->m_iOffset = offset;
    bar->AdjustLocations();
    ::InvalidateRect(bar->m_hWnd, nullptr, TRUE);
    ::UpdateWindow(bar->m_hWnd);
    AdjustScroll(popup, false);
}

void MakeItemVisible(CMFCPopupMenu& popup, int index) {
    auto* bar = BarOf(popup);
    const auto* item = bar ? bar->GetButton(index) : nullptr;
    const int row = bar ? bar->GetRowHeight() : 0;
    if (!item || row <= 0) return;
    const int hidden = item->m_rect.bottom - ClientOf(bar->m_hWnd).bottom;
    if (item->m_rect.top < 0) ScrollTo(popup, bar->m_iOffset - (row - item->m_rect.top) / row);
    else if (hidden > 0) ScrollTo(popup, bar->m_iOffset + (hidden + row - 1) / row);
}

void SetScrollMode(CMFCPopupMenu& popup, int mode) {
    if (mode == popup.m_iScrollMode) return;
    const int previous = std::exchange(popup.m_iScrollMode, mode);
    for (const int changed : {previous, mode})
        if (changed) ::InvalidateRect(popup.m_hWnd, changed < 0 ? popup.m_rectScrollUp : popup.m_rectScrollDn, TRUE);
    if (mode) ::SetTimer(popup.m_hWnd, ScrollTimer, ScrollDelay, nullptr);
    else ::KillTimer(popup.m_hWnd, ScrollTimer);
}

// The arrow below a point of the client area, if it can still scroll.
int ScrollModeAt(CMFCPopupMenu& popup, POINT point) {
    if (popup.m_rectScrollUp.PtInRect(point) && popup.IsScrollUpAvailable()) return -1;
    if (popup.m_rectScrollDn.PtInRect(point) && popup.IsScrollDnAvailable()) return 1;
    return 0;
}

void ScrollByTimer(CMFCPopupMenu& popup) {
    POINT cursor{};
    ::GetCursorPos(&cursor);
    ::ScreenToClient(popup.m_hWnd, &cursor);
    const auto& arrow = popup.m_iScrollMode < 0 ? popup.m_rectScrollUp : popup.m_rectScrollDn;
    const auto* bar = BarOf(popup);
    if (bar && arrow.PtInRect(cursor)) ScrollTo(popup, bar->m_iOffset + popup.m_iScrollMode);
    else SetScrollMode(popup, 0);
}
}

// Layout

namespace {
bool IsShadowVisible(const CMFCPopupMenu& popup, const RECT& bounds) {
    if (IsCustomizing()) return false;
    if (impl__m_bForceShadow_CMFCPopupMenu__1HA) return true;
    // The shadow is only drawn above the window of the program.
    const auto* frame = impl__GetTopLevelFrame_CWnd__QEBAPEAVCFrameWnd__XZ(&popup);
    RECT window{}, common{};
    return frame && ::GetWindowRect(frame->m_hWnd, &window) && ::IntersectRect(&common, &window, &bounds) &&
        ::EqualRect(&common, &bounds);
}

// Finds the position on the screen and limits the height to it. For a menu that is mirrored the
// location is the upper right corner.
void PlaceOnScreen(CMFCPopupMenu& popup, PopupLayout& layout, CSize& size) {
    const RECT screen = ScreenAt(popup.m_ptLocation);
    const int border = popup.GetBorderSize();
    const int available = screen.bottom - screen.top;
    const int height = size.cy;
    CRect area(0, 0, 0, 0);
    int y = (std::min)(int(popup.m_ptLocation.y), int(screen.bottom));
    popup.m_bScrollable = popup.m_bHasBeenResized = FALSE;
    popup.m_bIsResizeBarOnTop = FALSE;

    const auto limit = [&](int allowed) {
        size.cy = (std::min)(int(size.cy), allowed);
        popup.m_bScrollable = TRUE;
    };
    // The grip is at the edge that is free to move.
    const auto openUpwards = [&] {
        popup.m_bIsAnimDown = FALSE;
        popup.m_bIsResizeBarOnTop = popup.m_bIsResizable;
    };
    const int below = screen.bottom - y;
    if (height > below) {
        if (layout.origin == Origin::Button && ParentAreaOnScreen(popup, area)) {
            const int above = area.top - screen.top;
            if (below >= above) {
                limit(below);
            } else {
                openUpwards();
                popup.m_DropDirection = DropNone;
                y = area.top - height;
                if (y < screen.top) {
                    y = screen.top;
                    limit(height > available ? above : height);
                }
                if (y + size.cy > screen.bottom) limit(screen.bottom - y);
            }
        } else if (height > available) {
            y = screen.top;
            limit(available);
            popup.m_DropDirection = DropNone;
            if (layout.origin == Origin::Point) openUpwards();
        } else {
            openUpwards();
            const bool side = ParentAreaOnScreen(popup, area) && layout.origin == Origin::Side;
            y = (side ? area.bottom + border : y) - height;
            if (y < screen.top) popup.m_DropDirection = DropNone;
            y = (std::min)(y, int(screen.bottom) - height);
        }
    }
    y = (std::max)(y, int(screen.top));
    popup.m_bHasBeenResized = size.cy != height;
    if (HasScrollBar(popup)) size.cx += ::GetSystemMetrics(SM_CXVSCROLL);

    const int width = size.cx;
    const bool mirrored = IsMirrored(popup.m_hWnd);
    int x = popup.m_ptLocation.x;
    if (popup.m_bRightAlign && !layout.placed) {
        if (layout.origin == Origin::Button && ParentAreaOnScreen(popup, area)) x = mirrored ? area.left + width : area.right - width;
        else x -= width - 1;
    }
    const int gap = ParentMenu(popup) ? border : 0;
    if (mirrored ? x - width < screen.left : x + width > screen.right) {
        if (layout.origin == Origin::Side && ParentAreaOnScreen(popup, area)) {
            x = mirrored ? area.right + gap + width : area.left - gap - width;
            popup.m_DropDirection = mirrored ? DropRight : DropLeft;
        } else {
            x = mirrored ? screen.left + width + 1 : screen.right - width - 1;
            popup.m_DropDirection = DropNone;
        }
    }
    x = mirrored ? (std::min)(x, int(screen.right)) : (std::max)(x, int(screen.left));
    popup.m_ptLocation = CPoint(x, y);
}

CSize NaturalSize(CMFCPopupMenu& popup, CSize items) {
    const int border = popup.GetBorderSize();
    CSize size(items.cx + 2 * border, items.cy + 2 * border + GripHeight(popup));
    if (HasTearOffCaption(popup)) size.cy += TearOffCaptionHeight;
    (LogoIsVertical(popup) ? size.cx : size.cy) += popup.m_iLogoWidth;
    return size;
}

RECT WindowBounds(const CMFCPopupMenu& popup, CSize size) {
    const int width = size.cx + popup.m_iShadowSize;
    const int left = IsMirrored(popup.m_hWnd) ? popup.m_ptLocation.x - width : popup.m_ptLocation.x;
    return {left, popup.m_ptLocation.y, left + width, popup.m_ptLocation.y + size.cy + popup.m_iShadowSize};
}

void LayoutMenu(CMFCPopupMenu& popup) {
    auto* bar = BarOf(popup);
    if (!popup.m_hWnd || !bar) return;
    const CSize items = bar->CalcSize(TRUE);
    auto& layout = Layouts()[&popup];
    if (layout.running) {
        ArrangeChildren(popup);
        ::UpdateWindow(popup.m_hWnd);
        return;
    }

    const CSize natural = NaturalSize(popup, items);
    CSize size = natural;
    if (popup.m_bWasResized) {
        size = CSize(popup.m_sizeCurrent.cx, popup.m_sizeCurrent.cy + GripHeight(popup));
        popup.m_bScrollable = size.cy < natural.cy;
        popup.m_ptLocation.y = (std::max)(int(popup.m_ptLocation.y), int(ScreenAt(popup.m_ptLocation).top));
    } else if (layout.placed && IsSame(natural, layout.natural) && IsSame(popup.m_ptLocation, layout.location)) {
        size = popup.m_FinalSize;
    } else {
        const int rowHeight = bar->GetRowHeight();
        const bool limited = popup.m_nMaxHeight > 0 && size.cy > popup.m_nMaxHeight && rowHeight > 0;
        if (limited) {
            // Whole items are visible.
            const int rows = (std::max)(1, (popup.m_nMaxHeight - 2 * popup.GetBorderSize()) / rowHeight);
            size.cy -= (std::max)(0, int(items.cy) - (rows * rowHeight + 2));
        }
        PlaceOnScreen(popup, layout, size);
        if (limited && !popup.m_bScrollable) {
            popup.m_bScrollable = TRUE;
            if (popup.m_bShowScrollBar) size.cx += ::GetSystemMetrics(SM_CXVSCROLL);
        }
        if (!layout.placed && popup.m_iShadowSize && !IsShadowVisible(popup, WindowBounds(popup, size)))
            popup.m_iShadowSize = 0;
        layout.placed = true;
        layout.natural = natural;
        layout.location = popup.m_ptLocation;
    }
    popup.m_FinalSize = size;
    if (!popup.m_bScrollable) {
        bar->m_iOffset = 0;
        popup.m_rectScrollUp.SetRectEmpty();
        popup.m_rectScrollDn.SetRectEmpty();
    }

    const RECT bounds = WindowBounds(popup, size);
    layout.running = true;
    ::SetWindowPos(popup.m_hWnd, nullptr, bounds.left, bounds.top, bounds.right - bounds.left, bounds.bottom - bounds.top,
                   SWP_NOZORDER | SWP_NOACTIVATE);
    layout.running = false;
    ArrangeChildren(popup);
    AdjustScroll(popup, false);
}

void SetMinimumSize(CMFCPopupMenu& popup, CSize minimum) {
    popup.m_sizeMinResize = minimum;
    popup.m_bIsResizable = minimum.cx != 0 || minimum.cy != 0;
}
}

// Resizing

namespace {
UINT GripHitTest(const CMFCPopupMenu& popup, CPoint client) {
    if (!popup.m_bIsResizable || !popup.m_rectResize.PtInRect(client)) return HTCLIENT;
    if (popup.m_sizeMinResize.cx <= 0) return popup.m_bIsResizeBarOnTop ? HTTOP : HTBOTTOM;
    if (client.x < popup.m_rectResize.right - CornerGripSize) return HTCLIENT;
    return popup.m_bIsResizeBarOnTop ? HTTOPRIGHT : HTBOTTOMRIGHT;
}

class Resizing {
public:
    explicit Resizing(CMFCPopupMenu& popup)
        : popup_(popup), border_(popup.GetBorderSize()), shadow_(popup.m_iShadowSize), grip_(GripHeight(popup)),
          screen_(ScreenAt(popup.m_ptLocation)) {
        RECT window{};
        ::GetWindowRect(popup.m_hWnd, &window);
        left_ = window.left;
        right_ = window.right;
        bottom_ = (std::min)(window.bottom, screen_.bottom - 1);
    }

    void MoveTo(POINT pointer) {
        // A resized menu has no shadow until the button is released.
        popup_.m_iShadowSize = 0;
        const CSize minimum = popup_.m_sizeMinResize;
        CSize size = popup_.m_FinalSize;
        if (minimum.cx > 0) {
            const int width = IsMirrored(popup_.m_hWnd) ? right_ - pointer.x : pointer.x - left_;
            size.cx = (std::max)(int(minimum.cx), width + 2 * border_ + shadow_);
        }
        const bool top = popup_.m_bIsResizeBarOnTop != FALSE;
        const int height = top ? bottom_ - pointer.y : pointer.y - popup_.m_ptLocation.y;
        const int tallest = screen_.bottom - screen_.top - 2 * border_ - grip_;
        size.cy = std::clamp(height, (std::min)(int(minimum.cy), tallest), tallest);
        if (top && height > minimum.cy) popup_.m_ptLocation.y = pointer.y - grip_ - border_ - 1;
        if (popup_.m_bWasResized && IsSame(size, popup_.m_sizeCurrent)) return;
        popup_.m_sizeCurrent = size;
        popup_.m_bWasResized = TRUE;
        popup_.RecalcLayout(TRUE);
        ::RedrawWindow(popup_.m_hWnd, nullptr, nullptr, RDW_INVALIDATE | RDW_UPDATENOW | RDW_ALLCHILDREN);
    }

    void Finish() {
        popup_.m_iShadowSize = shadow_;
        if (popup_.m_bWasResized) popup_.RecalcLayout(TRUE);
    }

private:
    CMFCPopupMenu& popup_;
    int border_, shadow_, grip_;
    RECT screen_;
    int left_ = 0, right_ = 0, bottom_ = 0;
};

// Follows the pointer until the button is released.
bool TrackResize(CMFCPopupMenu& popup) {
    if (!popup.m_bIsResizable || IsCustomizing()) return false;
    const HWND window = popup.m_hWnd;
    Resizing resizing(popup);
    auto* bar = BarOf(popup);
    ::SetCapture(window);
    popup.m_bResizeTracking = TRUE;
    if (bar) bar->m_bResizeTracking = TRUE;

    MSG message{};
    while (::GetCapture() == window) {
        const BOOL result = ::GetMessageW(&message, nullptr, 0, 0);
        if (result <= 0) {
            if (!result) ::PostQuitMessage(static_cast<int>(message.wParam));
            break;
        }
        if (message.message == WM_LBUTTONUP || message.message == WM_RBUTTONDOWN ||
            (message.message == WM_KEYDOWN && message.wParam == VK_ESCAPE)) break;
        if (message.message == WM_MOUSEMOVE) resizing.MoveTo(message.pt);
        else ::DispatchMessageW(&message);
        if (!IsAlive(&popup, window)) return true;
    }
    popup.m_bResizeTracking = FALSE;
    if (bar) bar->m_bResizeTracking = FALSE;
    resizing.Finish();
    if (::GetCapture() == window) ::ReleaseCapture();
    ::InvalidateRect(window, nullptr, TRUE);
    return true;
}
}

// Painting

namespace {
CRect LogoRect(const CMFCPopupMenu& popup, int border) {
    CRect logo = MenuRect(popup);
    logo.DeflateRect(border, border);
    const int size = popup.m_iLogoWidth + border;
    switch (popup.m_nLogoLocation) {
    case LogoLeft: logo.right = logo.left + size; break;
    case LogoRight: logo.left = logo.right - size; break;
    case LogoTop: logo.bottom = logo.top + size; break;
    case LogoBottom: logo.top = logo.bottom - size; break;
    }
    return logo;
}

void PaintScrollArrows(CMFCPopupMenu& popup, CDC& dc, CMFCVisualManager& manager) {
    auto* bar = BarOf(popup);
    if (!popup.m_bScrollable || HasScrollBar(popup) || !bar) return;
    const auto paint = [&](const CRect& bounds, bool down) {
        CRect arrow = bounds;
        const bool hot = popup.m_iScrollMode == (down ? 1 : -1);
        manager.OnDrawMenuScrollButton(&dc, arrow, down, hot, FALSE, FALSE);
    };
    if (popup.IsScrollUpAvailable()) paint(popup.m_rectScrollUp, false);
    if (popup.IsScrollDnAvailable() && !popup.m_rectScrollDn.IsRectEmpty()) {
        CRect gap = popup.m_rectScrollDn;
        gap.top -= popup.GetBorderSize() + 1;
        gap.bottom = popup.m_rectScrollDn.top;
        manager.OnFillBarBackground(&dc, bar, gap, gap, FALSE);
        paint(popup.m_rectScrollDn, true);
    }
}

void PaintMenu(CMFCPopupMenu& popup, CDC& dc) {
    auto* manager = CMFCVisualManager::GetInstance();
    if (!manager || !popup.m_hWnd) return;
    const CRect menu = MenuRect(popup);
    const int border = popup.GetBorderSize();
    if (popup.m_iShadowSize && !popup.m_pWndShadow) {
        // The shadow does not fall on the button the menu hangs on.
        CRect button(0, 0, 0, 0);
        if (const auto* toolbar = ParentMenu(popup) ? nullptr : ParentToolBar(popup)) {
            button = popup.m_pParentBtn->m_rect;
            --button.right;
            --button.bottom;
            ::MapWindowPoints(toolbar->m_hWnd, popup.m_hWnd, reinterpret_cast<POINT*>(&button), 2);
        }
        constexpr int darkest = 100, brightest = 65;
        manager->OnDrawMenuShadow(&dc, menu, button, popup.m_iShadowSize, darkest, brightest, &popup.m_bmpShadowBottom,
                                  &popup.m_bmpShadowRight, IsMirrored(popup.m_hWnd));
    }
    manager->OnDrawMenuBorder(&dc, &popup, menu);
    PaintScrollArrows(popup, dc, *manager);
    if (popup.m_iLogoWidth)
        openmfc::detail::menu::Frame(popup).DrawLogo(&dc, popup, LogoRect(popup, border));
    if (!popup.m_rectTearOffCaption.IsRectEmpty())
        manager->OnDrawTearOffCaption(&dc, popup.m_rectTearOffCaption, popup.m_bIsTearOffCaptionActive);
    if (popup.m_bIsResizable) {
        const bool corner = popup.m_sizeMinResize.cx > 0;
        const int kind = popup.m_bIsResizeBarOnTop ? (corner ? GripTopRight : GripTop) : corner ? GripBottomRight : GripBottom;
        manager->OnDrawMenuResizeBar(&dc, popup.m_rectResize, kind);
    }
}
}

// Animation

namespace {
AnimationType AnimationOf(const CMFCPopupMenu& popup) {
    if (popup.m_bDisableAnimation) return NoAnimation;
    const auto type = static_cast<AnimationType>(impl__m_AnimationType_CMFCPopupMenu__1W4ANIMATION_TYPE_1_A);
    if (type != SystemAnimation) return type;
    BOOL animate = FALSE, fade = FALSE;
    ::SystemParametersInfoW(SPI_GETMENUANIMATION, 0, &animate, 0);
    ::SystemParametersInfoW(SPI_GETMENUFADE, 0, &fade, 0);
    return !animate ? NoAnimation : fade ? Fade : Slide;
}

void StartAnimation(CMFCPopupMenu& popup) {
    const auto* bar = BarOf(popup);
    const auto type = AnimationOf(popup);
    if (!bar || type == NoAnimation) return;
    RECT window{};
    ::GetWindowRect(popup.m_hWnd, &window);
    popup.m_AnimSize = CSize(window.right - window.left, window.bottom - window.top);
    if (type == Unfold) popup.m_AnimSize.cx = bar->GetColumnWidth();
    if (type != Fade) popup.m_AnimSize.cy = bar->GetRowHeight();
    popup.m_iFadePercent = 0;
    popup.m_bAnimationIsDone = FALSE;
    ::ShowWindow(bar->m_hWnd, SW_HIDE);
    ::SetTimer(popup.m_hWnd, AnimationTimer, impl__m_AnimationSpeed_CMFCPopupMenu__1IA, nullptr);
}

void FinishAnimation(CMFCPopupMenu& popup) {
    popup.m_bAnimationIsDone = TRUE;
    ::KillTimer(popup.m_hWnd, AnimationTimer);
    if (auto* bar = BarOf(popup)) ::ShowWindow(bar->m_hWnd, SW_SHOWNOACTIVATE);
}

void StepAnimation(CMFCPopupMenu& popup) {
    if (popup.m_bAnimationIsDone) return;
    const auto* bar = BarOf(popup);
    const CRect client = ClientOf(popup.m_hWnd);
    bool done = !bar;
    const auto type = AnimationOf(popup);
    switch (type) {
    case Unfold:
    case Slide:
        if (!bar) break;
        if (type == Unfold) popup.m_AnimSize.cx += bar->GetColumnWidth();
        popup.m_AnimSize.cy += bar->GetRowHeight();
        done = popup.m_AnimSize.cy >= client.bottom || (type == Unfold && popup.m_AnimSize.cx >= client.right);
        if (done) popup.m_AnimSize = CSize(client.right, client.bottom);
        break;
    case Fade:
        popup.m_iFadePercent += FadeStep;
        done = popup.m_iFadePercent > 100;
        break;
    default: done = true;
    }
    if (done) FinishAnimation(popup);
    ::RedrawWindow(popup.m_hWnd, nullptr, nullptr, RDW_INVALIDATE | RDW_UPDATENOW | (done ? RDW_ALLCHILDREN : RDW_NOCHILDREN));
}

// A memory device context with one of the pictures of the animation.
class Picture {
public:
    Picture(HDC like, const CBitmap& bitmap) : previous_(nullptr) {
        dc_.m_hDC = dc_.m_hAttribDC = ::CreateCompatibleDC(like);
        if (dc_.m_hDC) previous_ = ::SelectObject(dc_.m_hDC, bitmap.m_hObject);
    }
    ~Picture() {
        if (!dc_.m_hDC) return;
        ::SelectObject(dc_.m_hDC, previous_);
        ::DeleteDC(dc_.m_hDC);
        dc_.m_hDC = dc_.m_hAttribDC = nullptr;
    }
    Picture(const Picture&) = delete;
    Picture& operator=(const Picture&) = delete;
    HDC handle() const { return dc_.m_hDC; }
    CDC& dc() { return dc_; }

private:
    CDC dc_;
    HGDIOBJ previous_;
};

bool CreatePicture(CBitmap& bitmap, COLORREF*& pixels, HDC dc, CSize size) {
    BITMAPINFO info{};
    info.bmiHeader.biSize = sizeof(info.bmiHeader);
    info.bmiHeader.biWidth = size.cx;
    info.bmiHeader.biHeight = size.cy;
    info.bmiHeader.biPlanes = 1;
    info.bmiHeader.biBitCount = 32;
    void* bits = nullptr;
    bitmap.m_hObject = ::CreateDIBSection(dc, &info, DIB_RGB_COLORS, &bits, nullptr, 0);
    pixels = static_cast<COLORREF*>(bits);
    return bitmap.m_hObject && bits;
}

void DeletePictures(CMFCPopupMenu& popup) {
    for (auto* bitmap : {&popup.m_bmpScreenSrc, &popup.m_bmpScreenDst, &popup.m_bmpScreenTmp})
        if (bitmap->m_hObject) ::DeleteObject(std::exchange(bitmap->m_hObject, nullptr));
    popup.m_cFadeSrcBits = popup.m_cFadeDstBits = popup.m_cFadeTmpBits = nullptr;
}

// Takes a picture of the screen below the menu and one of the finished menu above it.
bool PreparePictures(CMFCPopupMenu& popup, HDC target, CSize size) {
    if (!CreatePicture(popup.m_bmpScreenSrc, popup.m_cFadeSrcBits, target, size) ||
        !CreatePicture(popup.m_bmpScreenDst, popup.m_cFadeDstBits, target, size) ||
        !CreatePicture(popup.m_bmpScreenTmp, popup.m_cFadeTmpBits, target, size)) {
        DeletePictures(popup);
        return false;
    }
    Picture screen(target, popup.m_bmpScreenSrc);
    ::BitBlt(screen.handle(), 0, 0, size.cx, size.cy, target, 0, 0, SRCCOPY);
    Picture menu(target, popup.m_bmpScreenDst);
    ::BitBlt(menu.handle(), 0, 0, size.cx, size.cy, screen.handle(), 0, 0, SRCCOPY);
    popup.DoPaint(&menu.dc());
    if (auto* bar = BarOf(popup)) {
        RECT position{};
        ::GetWindowRect(bar->m_hWnd, &position);
        ::MapWindowPoints(nullptr, popup.m_hWnd, reinterpret_cast<POINT*>(&position), 2);
        ::IntersectClipRect(menu.handle(), position.left, position.top, position.right, position.bottom);
        ::SetViewportOrgEx(menu.handle(), position.left, position.top, nullptr);
        bar->DoPaint(&menu.dc());
    }
    ::GdiFlush();
    return true;
}

COLORREF Blend(COLORREF from, COLORREF to, int percent) {
    COLORREF result = 0;
    for (int shift = 0; shift < 24; shift += 8) {
        const int a = (from >> shift) & 0xff, b = (to >> shift) & 0xff;
        result |= COLORREF(a + (b - a) * percent / 100) << shift;
    }
    return result;
}

void PaintAnimation(CMFCPopupMenu& popup, CDC& dc) {
    const HDC target = dc.GetSafeHdc();
    const CRect client = ClientOf(popup.m_hWnd);
    const CSize size(client.right, client.bottom);
    if (!target || size.cx <= 0 || size.cy <= 0) return;
    if (!popup.m_bmpScreenDst.m_hObject && !PreparePictures(popup, target, size)) return;

    const auto type = AnimationOf(popup);
    if (type == Fade) {
        const int percent = (std::min)(popup.m_iFadePercent, 100);
        for (int i = 0; i < size.cx * size.cy; ++i)
            popup.m_cFadeTmpBits[i] = Blend(popup.m_cFadeSrcBits[i], popup.m_cFadeDstBits[i], percent);
        ::GdiFlush();
        const Picture mixed(target, popup.m_bmpScreenTmp);
        ::BitBlt(target, 0, 0, size.cx, size.cy, mixed.handle(), 0, 0, SRCCOPY);
        return;
    }
    // The upper left part of the menu grows out of the edge the menu hangs on.
    const Picture menu(target, popup.m_bmpScreenDst);
    const int width = popup.m_AnimSize.cx, height = popup.m_AnimSize.cy;
    ::BitBlt(target, popup.m_bIsAnimRight ? 0 : size.cx - width, popup.m_bIsAnimDown ? 0 : size.cy - height, width, height,
             menu.handle(), 0, 0, SRCCOPY);
}
}

// Dialogs and frames that know the open menu

namespace {
// Dialogs watch the mouse themselves while one of their menus is open.
CWnd* ParentDialog(const CMFCPopupMenu& popup) {
    const CMFCPopupMenu* root = &popup;
    while (const auto* parent = ParentMenu(*root)) root = parent;
    const auto isDialog = [](const CWnd* window) {
        return window && (window->IsKindOf(RUNTIME_CLASS(CDialogEx)) ||
                          window->IsKindOf(impl__GetThisClass_CMFCPropertyPage__SAPEAUCRuntimeClass__XZ()));
    };
    if (isDialog(root->m_pMessageWnd)) return root->m_pMessageWnd;
    for (HWND window = root->m_hWnd ? ::GetParent(root->m_hWnd) : nullptr; window; window = ::GetParent(window)) {
        auto* owner = static_cast<CWnd*>(CWnd::FromHandlePermanent(window));
        if (isDialog(owner)) return owner;
        if (owner && owner->IsFrameWnd()) break;
    }
    return nullptr;
}

bool NotifyDialog(CMFCPopupMenu& popup, bool activate) {
    auto* dialog = ParentDialog(popup);
    if (!dialog) return false;
    auto* menu = activate ? &popup : nullptr;
    if (dialog->IsKindOf(RUNTIME_CLASS(CDialogEx)))
        impl__SetActiveMenu_CDialogEx__IEAAXPEAVCMFCPopupMenu___Z(static_cast<CDialogEx*>(dialog), menu);
    else impl__SetActiveMenu_CMFCPropertyPage__IEAAXPEAVCMFCPopupMenu___Z(dialog, menu);
    return true;
}
}

// Items

namespace {
// The items of a drop down list are drawn by the list.
class ListItem final : public CMFCToolBarMenuButton {
public:
    ListItem(const CMFCToolBarMenuButton& source, DropDownListBox& list) : CMFCToolBarMenuButton(source), list_(list) {}
    void OnDraw(CDC* dc, const CRect& bounds, CMFCToolBarImages* images, BOOL horizontal, BOOL customize, BOOL hot,
                BOOL border, BOOL gray) override {
        m_rect = bounds;
        if (hot) ::FillRect(dc->GetSafeHdc(), bounds, ::GetSysColorBrush(COLOR_HIGHLIGHT));
        list_.OnDrawItem(dc, this, hot);
    }
    SIZE OnCalculateSize(CDC* dc, const CSize& size, BOOL horizontal) override {
        const SIZE usual = CMFCToolBarMenuButton::OnCalculateSize(dc, size, horizontal);
        const CSize result = list_.OnGetItemSize(dc, this, CSize(usual.cx, usual.cy));
        return {result.cx, result.cy};
    }

private:
    DropDownListBox& list_;
};

void ReplaceListItems(CMFCPopupMenuBar& bar, DropDownListBox& list) {
    for (int i = 0; i < bar.GetCount(); ++i) {
        const auto* source = bar.GetMenuItem(i);
        if (!source || (source->m_nStyle & TBSTYLE_SEP)) continue;
        auto item = std::make_unique<ListItem>(*source, list);
        item->m_bText = TRUE;
        bar.RemoveButton(i);
        if (bar.InsertButton(item.get(), INT_PTR(i)) >= 0) item.release();
    }
}

// The placeholder for the user tools gives way to the tools of the program.
void InsertUserTools(CMFCPopupMenuBar& bar) {
    const auto* manager = static_cast<CUserToolsManager*>(impl__afxUserToolsManager__3PEAVCUserToolsManager__EA);
    if (!manager || IsCustomizing()) return;
    int index = bar.GetCount() - 1;
    while (index >= 0 && bar.GetButton(index)->m_nID != manager->GetToolsEntryCmd()) --index;
    if (index < 0 || !manager->GetToolsEntryCmd()) return;

    const auto insert = [&bar](CMFCToolBarMenuButton& item, int position) {
        item.m_bText = TRUE;
        bar.InsertButton(item, INT_PTR(position < bar.GetCount() ? position : -1));
    };
    const CMFCToolBarMenuButton placeholder(*bar.GetMenuItem(index));
    const int count = bar.GetCount();
    bar.RemoveButton(index);
    // The separators around it stay.
    while (bar.GetCount() < count - 1) {
        CMFCToolBarButton separator;
        separator.m_nStyle = TBSTYLE_SEP;
        if (bar.InsertButton(separator, INT_PTR(index < bar.GetCount() ? index : -1)) < 0) break;
    }
    const auto& tools = manager->GetUserTools();
    if (tools.IsEmpty() && impl__m_bAlwaysShowEmptyToolsEntry_CMFCPopupMenu__1HA) {
        CMFCToolBarMenuButton entry(placeholder);
        insert(entry, index + 1);
    }
    for (auto position = tools.GetHeadPosition(); position != nullptr;) {
        const auto* tool = static_cast<const CUserTool*>(tools.GetNext(position));
        CMFCToolBarMenuButton entry(tool->GetCommandId(), nullptr, 0, tool->m_strLabel);
        insert(entry, index++);
    }
}

bool ShowsAllCommands(const CMFCPopupMenu& popup) {
    return !popup.HideRarelyUsedCommands() || !impl__m_bRecentlyUsedMenus_CMFCMenuBar__1HA ||
        impl__m_bShowAllCommands_CMFCMenuBar__1HA || impl__m_lstBasicCommands_CMFCToolBar__1V__CList_II__A.IsEmpty() ||
        Layouts()[&popup].showAll;
}

bool FillMenuBar(CMFCPopupMenu& popup) {
    auto* bar = popup.GetMenuBar();
    if (!bar) return false;
    const auto* button = popup.m_pParentBtn;
    if (button && button->m_bMenuPaletteMode) {
        bar->m_bPaletteMode = TRUE;
        bar->m_bPaletteRows = button->GetPaletteRows();
        bar->m_bDisableSideBarInXPMode = TRUE;
    }
    if (popup.m_hMenu) {
        // A context menu can have been changed by the user.
        const bool stored = !button && impl__afxMenuHash__3VCMenuHash__A.LoadMenuBar(popup.m_hMenu, bar);
        if (!stored && !bar->ImportFromMenu(popup.m_hMenu, ShowsAllCommands(popup))) return false;
    }
    if (bar->m_bPaletteMode)
        for (int i = bar->GetCount() - 1; i >= 0; --i)
            if (bar->GetButton(i)->m_nStyle & TBSTYLE_SEP) bar->RemoveButton(i);
    InsertUserTools(*bar);
    const auto state = g_popupMenuStates.find(&popup);
    if (state != g_popupMenuStates.end() && state->second.dropDownList) ReplaceListItems(*bar, *state->second.dropDownList);
    return true;
}
}

bool openmfc::detail::mfccore::ReloadPopupItems(CMFCPopupMenu& popup, HMENU menu, bool useCache) {
    auto* bar = popup.GetMenuBar();
    if (!bar || !menu) return false;
    const bool stored = useCache && impl__afxMenuHash__3VCMenuHash__A.LoadMenuBar(menu, bar);
    if (!stored && !bar->ImportFromMenu(menu, TRUE)) return false;
    if (popup.m_bShown) popup.RecalcLayout(TRUE);
    return true;
}

bool openmfc::detail::mfccore::HasManagedPopupWindow(const CMFCPopupMenu* popup) {
    return popup && ::IsWindow(popup->GetSafeHwnd());
}

void openmfc::detail::mfccore::SelectDropDownPopupRow(DropDownListBox& list, int index) {
    auto* bar = BarOf(list);
    if (!bar || index < 0 || index >= bar->GetCount()) return;
    bar->m_iHighlighted = index;
    MakeItemVisible(list, index);
    ::RedrawWindow(bar->m_hWnd, nullptr, nullptr, RDW_INVALIDATE | RDW_ERASE);
}

// Torn-off menus

namespace {
constexpr wchar_t TornMenuProperty[] = L"OpenMFC.TornMenu";
constexpr int StandardDockMethod = 5;   // DM_STANDARD

// The toolbar a menu turns into. It deletes itself with its window.
class TornMenuBar final : public CMFCToolBar {
public:
    ~TornMenuBar() override {
        deleting_ = true;
        if (m_hWnd) DestroyWindow();
    }
    bool CreateIn(CFrameWnd& frame, UINT id, const wchar_t* title) {
        constexpr DWORD style = WS_CHILD | WS_VISIBLE | CBRS_TOP | CBRS_TOOLTIPS | CBRS_FLYBY | CBRS_SIZE_DYNAMIC;
        if (!Create(&frame, style, id)) return false;
        ::SetWindowTextW(m_hWnd, title ? title : L"");
        ::SetPropW(m_hWnd, TornMenuProperty, static_cast<CBasePane*>(this));
        openmfc::detail::RetainTearOffID(id, true);
        id_ = id;
        return true;
    }

protected:
    void PostNcDestroy() override {
        openmfc::detail::RetainTearOffID(id_, false);
        CMFCToolBar::PostNcDestroy();
        if (!deleting_) delete this;
    }

private:
    UINT id_ = 0;
    bool deleting_ = false;
};

CString TearOffTitle(const CString& label) {
    CString title;
    for (const wchar_t* c = label.GetString(); *c && *c != L'\t'; ++c) {
        if (*c == L'&' && !*++c) break;
        title += *c;
    }
    return title;
}

CMFCToolBar* CreateTornMenu(CFrameWnd& frame, UINT id, const wchar_t* title) {
    auto bar = std::make_unique<TornMenuBar>();
    return bar->CreateIn(frame, id, title) ? bar.release() : nullptr;
}

CPaneFrameWnd* FloatingFrame(const CPane& pane) {
    auto* parent = static_cast<CWnd*>(CWnd::FromHandlePermanent(::GetParent(pane.GetSafeHwnd())));
    return parent && parent->IsKindOf(RUNTIME_CLASS(CPaneFrameWnd)) ? static_cast<CPaneFrameWnd*>(parent) : nullptr;
}

BOOL AllowTearOff(CFrameWnd& frame, CMFCPopupMenu& popup, CPane& bar) {
    if (frame.IsKindOf(RUNTIME_CLASS(CFrameWndEx))) return static_cast<CFrameWndEx&>(frame).OnTearOffMenu(&popup, &bar);
    if (frame.IsKindOf(RUNTIME_CLASS(CMDIFrameWndEx))) return static_cast<CMDIFrameWndEx&>(frame).OnTearOffMenu(&popup, &bar);
    if (frame.IsKindOf(impl__GetThisClass_COleIPFrameWndEx__SAPEAUCRuntimeClass__XZ()) ||
        frame.IsKindOf(impl__GetThisClass_COleDocIPFrameWndEx__SAPEAUCRuntimeClass__XZ())) {
        constexpr auto allow = +[](CFrameWnd*, CMFCPopupMenu*, CPane*) -> BOOL { return TRUE; };
        return Virtual<132>(allow)(&frame, &popup, &bar);
    }
    return TRUE;
}

CDockingManager* DockingManagerOf(CFrameWnd& frame) {
    return impl__GetDockingManager_CGlobalUtils__QEAAPEAVCDockingManager__PEAVCWnd___Z(
        reinterpret_cast<CGlobalUtils*>(impl__afxGlobalUtils__3VCGlobalUtils__A), &frame);
}

// The next moves of the mouse drag the toolbar until the button is released.
bool TearOffMenu(CMFCPopupMenu& popup, CPoint client) {
    auto* button = popup.m_pParentBtn;
    auto* frame = impl__GetTopLevelFrame_CWnd__QEBAPEAVCFrameWnd__XZ(&popup);
    auto* manager = frame ? DockingManagerOf(*frame) : nullptr;
    const UINT id = button ? button->GetTearOff() : 0;
    if (!id || !manager) return false;

    POINT screen = client;
    ::ClientToScreen(popup.m_hWnd, &screen);
    auto* existing = impl__FindPaneByID_CDockingManager__UEAAPEAVCBasePane__IH_Z(manager, id, TRUE);
    auto* bar = existing && existing->IsKindOf(RUNTIME_CLASS(CPane)) ? static_cast<CPane*>(existing) : nullptr;
    const bool created = !bar;
    if (created) bar = popup.CreateTearOffBar(frame, id, TearOffTitle(button->m_strText));
    if (!bar) return false;
    if (!AllowTearOff(*frame, popup, *bar)) {
        if (created) bar->DestroyWindow();
        return false;
    }
    popup.DestroyWindow();   // Deletes the menu.

    if (created) {
        bar->EnableDocking(CBRS_ALIGN_ANY);
        impl__AddPane_CDockingManager__QEAAHPEAVCBasePane__HHH_Z(manager, bar, TRUE, FALSE, FALSE);
        openmfc::detail::TrackTearOffToolbar(*frame, *bar, true);
    }
    const CSize size = bar->CalcFixedLayout(FALSE, TRUE);
    const RECT bounds{screen.x - 5, screen.y - 5, screen.x - 5 + size.cx, screen.y - 5 + size.cy};
    if (FloatingFrame(*bar)) ::SetWindowPos(FloatingFrame(*bar)->GetSafeHwnd(), nullptr, bounds.left, bounds.top, 0, 0,
                                            SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
    else bar->FloatPaneWindow(bounds, StandardDockMethod, true, manager);
    bar->ShowPane(TRUE, FALSE, FALSE);
    if (auto* floating = FloatingFrame(*bar); floating && ::GetKeyState(VK_LBUTTON) < 0)
        impl__StartTearOff_CPaneFrameWnd__QEAAHPEAVCMFCPopupMenu___Z(floating, nullptr);
    return true;
}
}

bool openmfc::detail::IsManagedTearOffToolbar(const CBasePane& pane) {
    return ::GetPropW(pane.GetSafeHwnd(), TornMenuProperty) == &pane;
}

bool openmfc::detail::CaptureTearOffToolbar(CFrameWnd&, CBasePane& pane, TearOffToolbarProfile& profile) {
    if (!IsManagedTearOffToolbar(pane)) return false;
    auto& bar = static_cast<CMFCToolBar&>(pane);
    profile.menu.reset(::CreatePopupMenu());
    if (!profile.menu) return false;
    for (int i = 0; i < bar.GetCount(); ++i)
        if (!AppendPopupMenuButton(profile.menu.get(), *bar.GetButton(i))) return false;
    wchar_t title[256]{};
    ::GetWindowTextW(bar.m_hWnd, title, 256);
    const auto* floating = FloatingFrame(bar);
    profile.id = static_cast<UINT>(::GetDlgCtrlID(bar.m_hWnd));
    profile.title = title;
    profile.floating = floating != nullptr;
    return ::GetWindowRect(floating ? floating->GetSafeHwnd() : bar.m_hWnd, profile.bounds) != FALSE;
}

bool openmfc::detail::RestoreTearOffToolbar(CFrameWnd& frame, CDockingManager& manager, const TearOffToolbarProfile& profile) {
    if (!profile.id || !profile.menu || impl__FindPaneByID_CDockingManager__UEAAPEAVCBasePane__IH_Z(&manager, profile.id, TRUE))
        return false;
    auto* bar = CreateTornMenu(frame, profile.id, profile.title);
    if (!bar) return false;
    const int count = ::GetMenuItemCount(profile.menu.get());
    for (int i = 0; i < count; ++i) {
        const std::unique_ptr<CMFCToolBarMenuButton> item(CreateMenuButtonFromMenu(profile.menu.get(), i, RUNTIME_CLASS(CMFCToolBarMenuButton)));
        if (!item) continue;
        if (item->m_nID) bar->InsertButton(*item, INT_PTR(-1));
        else bar->InsertSeparator(-1);
    }
    bar->EnableDocking(CBRS_ALIGN_ANY);
    impl__AddPane_CDockingManager__QEAAHPEAVCBasePane__HHH_Z(&manager, bar, TRUE, FALSE, FALSE);
    TrackTearOffToolbar(frame, *bar, true);
    if (profile.floating) return bar->FloatPaneWindow(*static_cast<LPCRECT>(profile.bounds), StandardDockMethod, true, &manager);
    manager.DockPane(bar);
    return true;
}

// The class

CMFCPopupMenu::CMFCPopupMenu() : CMFCPopupMenu(nullptr, nullptr) {}

CMFCPopupMenu::CMFCPopupMenu(CMFCToolBarsMenuPropertyPage* page, const wchar_t* name)
    : m_strCaption(name ? name : L""), m_pMenuCustomizationPage(page) {
    impl__Initialize_CMFCPopupMenu__IEAAXXZ(this);
}

CMFCPopupMenu::~CMFCPopupMenu() {
    const auto state = g_popupMenuStates.find(this);
    if (m_hWnd) {
        if (state != g_popupMenuStates.end()) state->second.deleteOnClose = false;
        CWnd::DestroyWindow();
    }
    if (ActiveMenu() == this) SetActiveMenu(nullptr);
    if (m_pParentBtn && m_pParentBtn->m_pPopupMenu == this) m_pParentBtn->m_pPopupMenu = nullptr;
    DeletePictures(*this);
    const bool shared = state != g_popupMenuStates.end() && state->second.menuLifetime.get() == m_hMenu;
    if (m_bAutoDestroy && m_hMenu && !shared) ::DestroyMenu(m_hMenu);
    Layouts().erase(this);
    openmfc::detail::mfccore::ClearPopupMenuState(this);
}

CMFCPopupMenu* CMFCPopupMenu::GetActiveMenu() { return ActiveMenu(); }

CMFCPopupMenu* CMFCPopupMenu::GetSafeActivePopupMenu() {
    auto* popup = ActiveMenu();
    return popup && IsAlive(popup, popup->m_hWnd) ? popup : nullptr;
}

void CMFCPopupMenu::SetForceMenuFocus(BOOL force) { impl__m_bForceMenuFocus_CMFCPopupMenu__1HA = force; }

BOOL CMFCPopupMenu::ActivatePopupMenu(CFrameWnd* frame, CMFCPopupMenu* popup) {
    if (!frame) {
        // The menu of a color button has no frame that could be told.
        if (dynamic_cast<CMFCColorPopupMenu*>(popup ? popup : ActiveMenu())) SetActiveMenu(popup);
        return TRUE;
    }
    const openmfc::detail::menu::Frame target(frame);
    if (!target || popup == ActiveMenu()) return TRUE;
    SetActiveMenu(popup);
    return target.Show(popup);
}

BOOL CMFCPopupMenu::Create(CWnd* parent, int x, int y, HMENU menu, BOOL locked, BOOL ownMessages) {
    if (!parent) AfxThrowInvalidArgException();
    auto* bar = GetMenuBar();
    if (m_hWnd || !bar || (menu && !::IsMenu(menu))) return FALSE;
    if (x == -1 && y == -1) {
        // The position for menus that open by the keyboard.
        constexpr int distance = 5;
        POINT origin{};
        ::ClientToScreen(parent->GetSafeHwnd(), &origin);
        x = origin.x + distance;
        y = origin.y + distance;
    }
    m_hMenu = menu;
    m_ptLocation = m_ptLocationInitial = CPoint(x, y);
    if (ownMessages) m_pMessageWnd = parent;
    bar->m_bLocked = locked;

    auto& state = g_popupMenuStates[this];
    state.parent = parent;
    state.parentWindow = parent->GetSafeHwnd();
    if (const auto* toolbar = ParentToolBar(*this); toolbar && !ParentMenu(*this))
        state.commandWindow = toolbar->m_hWndOwner ? toolbar->m_hWndOwner : ::GetParent(toolbar->m_hWnd);
    // These callers delete a menu that could not be created.
    const bool keepOnFailure = state.contextMenu || state.dropDownList ||
        IsKindOf(impl__GetThisClass_CMFCRibbonPanelMenu__SAPEAUCRuntimeClass__XZ());
    if (keepOnFailure) state.deleteOnClose = false;

    const wchar_t* className = impl__AfxRegisterWndClass__YAPEB_WIPEAUHICON____PEAUHBRUSH____0_Z(
        CS_SAVEBITS, ::LoadCursorW(nullptr, IDC_ARROW), reinterpret_cast<HBRUSH>(COLOR_BTNFACE + 1), nullptr);
    const DWORD layout = IsMirrored(parent->GetSafeHwnd()) ? WS_EX_LAYOUTRTL : 0;
    const CString caption = m_strCaption;
    // Submenus belong to the window that owns the first menu.
    HWND owner = parent->GetSafeHwnd();
    if (const auto* menu = ParentMenu(*this)) owner = ::GetWindow(menu->m_hWnd, GW_OWNER);
    // A frame can refuse the menu, which then has deleted itself.
    if (!CWnd::CreateEx(layout, className, caption, WS_POPUP, m_ptLocation.x, m_ptLocation.y, 0, 0,
                        owner, nullptr, nullptr)) return FALSE;
    if (keepOnFailure) g_popupMenuStates[this].deleteOnClose = true;

    impl__UpdateBottomWindows_CMFCPopupMenu__IEAAXH_Z(this, FALSE);
    StartAnimation(*this);
    ::SetWindowPos(m_hWnd, HWND_TOP, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_SHOWWINDOW);
    return TRUE;
}

BOOL CMFCPopupMenu::CreateForButton(CWnd* parent, const CRect& anchor, HMENU menu, CMFCToolBarMenuButton* button, BOOL horizontal) {
    if (!parent || !button) return FALSE;
    m_pParentBtn = button;
    if (button->m_pWndMessage) m_pMessageWnd = button->m_pWndMessage;
    const bool mirrored = IsMirrored(parent->GetSafeHwnd());
    const bool submenu = parent->IsKindOf(RUNTIME_CLASS(CMFCPopupMenuBar)) != FALSE;
    auto& layout = Layouts()[this];
    CPoint point;
    if (submenu || !horizontal) {
        // A submenu overlaps the border of its parent.
        layout.origin = Origin::Side;
        m_DropDirection = mirrored ? DropLeft : DropRight;
        const int gap = submenu ? 1 : 0;
        point = CPoint(mirrored ? anchor.left - gap : anchor.right + gap, anchor.top - 2 * gap);
    } else {
        layout.origin = Origin::Button;
        m_DropDirection = DropBottom;
        point = CPoint(mirrored ? anchor.right : anchor.left, anchor.bottom - 1);
        if (button->m_bShowAtRightSide) point = CPoint(mirrored ? anchor.left + 1 : anchor.right - 1, anchor.top);
    }
    return Create(parent, point.x, point.y, menu, FALSE, FALSE);
}

// Closes this menu with its submenus. The menu it was opened from stays open.
void CMFCPopupMenu::CloseMenu(BOOL focusBar) {
    const HWND window = m_hWnd;
    if (!window) return;
    SaveState();
    m_bAutoDestroyParent = FALSE;
    if (auto* parent = ParentMenu(*this)) {
        if (ActiveMenu()) SetActiveMenu(parent);
        NotifyDialog(*parent, true);
    } else {
        ActivatePopupMenu(impl__GetTopLevelFrame_CWnd__QEBAPEAVCFrameWnd__XZ(this), nullptr);
        NotifyDialog(*this, false);
        const auto* bar = ParentToolBar(*this);
        if (focusBar && bar && bar->m_hWnd) ::SetFocus(bar->m_hWnd);
    }
    if (!IsAlive(this, window)) return;
    if (m_bTobeDstroyed) DestroyWindow();   // Its WM_CLOSE has called this function.
    else ::SendMessageW(window, WM_CLOSE, 0, 0);
}

// The button keeps the items that the user has changed.
void CMFCPopupMenu::SaveState() {
    if (!IsCustomizing() || !m_pParentBtn) return;
    const auto* bar = GetMenuBar();
    if (!bar) return;
    const openmfc::detail::TearOffMenuHandle menu(bar->ExportToMenu());
    if (menu) m_pParentBtn->CreateFromMenu(menu.get());
}

int CMFCPopupMenu::GetMenuItemCount() const {
    const auto* bar = const_cast<CMFCPopupMenu*>(this)->GetMenuBar();
    return bar ? bar->GetCount() : 0;
}
CMFCToolBarMenuButton* CMFCPopupMenu::GetMenuItem(int index) const {
    const auto* bar = const_cast<CMFCPopupMenu*>(this)->GetMenuBar();
    // Programs find separators by their style.
    return bar ? static_cast<CMFCToolBarMenuButton*>(bar->GetButton(index)) : nullptr;
}
CMFCToolBarMenuButton* CMFCPopupMenu::GetSelItem() {
    const auto* bar = GetMenuBar();
    return bar ? bar->GetMenuItem(bar->m_iHighlighted) : nullptr;
}

// Finds the submenu that contains the command.
CMFCToolBarMenuButton* CMFCPopupMenu::FindSubItemByCommand(UINT command) const {
    for (int i = 0; i < GetMenuItemCount(); ++i) {
        auto* item = GetMenuItem(i);
        if (!item) continue;
        for (auto position = item->m_listCommands.GetHeadPosition(); position != nullptr;) {
            const auto* entry = static_cast<const CMFCToolBarButton*>(item->m_listCommands.GetNext(position));
            if (entry && entry->m_nID == command) return item;
        }
    }
    return nullptr;
}

int CMFCPopupMenu::InsertItem(const CMFCToolBarMenuButton& button, int index) {
    auto* bar = GetMenuBar();
    return bar ? bar->InsertButton(button, INT_PTR(index)) : -1;
}
int CMFCPopupMenu::InsertSeparator(int index) {
    auto* bar = GetMenuBar();
    return bar ? bar->InsertSeparator(index) : -1;
}

void CMFCPopupMenu::EnableResize(CSize minimum) {
    const bool enable = minimum.cx != 0 || minimum.cy != 0;
    SetMinimumSize(*this, enable ? CSize(minimum.cx, minimum.cy + GripHeight(minimum)) : minimum);
}
void CMFCPopupMenu::EnableVertResize(int minimum) { SetMinimumSize(*this, CSize(0, minimum)); }

void CMFCPopupMenu::SetMaxWidth(int width) {
    m_iMaxWidth = width;
    if (auto* bar = GetMenuBar()) bar->m_iMaxWidth = width;
    if (m_hWnd) RecalcLayout(TRUE);
}

BOOL CMFCPopupMenu::HideRarelyUsedCommands() const { return m_pParentBtn != nullptr; }

// Exports of functions with a definition above

// Symbol: ??0CMFCPopupMenu@@IEAA@PEAVCMFCToolBarsMenuPropertyPage@@PEB_W@Z
extern "C" void* MS_ABI impl___0CMFCPopupMenu__IEAA_PEAVCMFCToolBarsMenuPropertyPage__PEB_W_Z(
    void* memory, CMFCToolBarsMenuPropertyPage* page, const wchar_t* name) {
    return new (memory) CMFCPopupMenu(page, name);
}
// Symbol: ?ActivatePopupMenu@CMFCPopupMenu@@SAHPEAVCFrameWnd@@PEAV1@@Z
extern "C" int MS_ABI impl__ActivatePopupMenu_CMFCPopupMenu__SAHPEAVCFrameWnd__PEAV1__Z(CFrameWnd* pTopFrame, CMFCPopupMenu* pPopupMenu) {
    return CMFCPopupMenu::ActivatePopupMenu(pTopFrame, pPopupMenu);
}
// Symbol: ?GetSafeActivePopupMenu@CMFCPopupMenu@@SAPEAV1@XZ
extern "C" CMFCPopupMenu* MS_ABI impl__GetSafeActivePopupMenu_CMFCPopupMenu__SAPEAV1_XZ() {
    return CMFCPopupMenu::GetSafeActivePopupMenu();
}
// Symbol: ?GetMenuItemCount@CMFCPopupMenu@@QEBAHXZ
extern "C" int MS_ABI impl__GetMenuItemCount_CMFCPopupMenu__QEBAHXZ(const CMFCPopupMenu* pThis) {
    return pThis ? pThis->GetMenuItemCount() : 0;
}
// Symbol: ?GetMenuItem@CMFCPopupMenu@@QEBAPEAVCMFCToolBarMenuButton@@H@Z
extern "C" CMFCToolBarMenuButton* MS_ABI impl__GetMenuItem_CMFCPopupMenu__QEBAPEAVCMFCToolBarMenuButton__H_Z(const CMFCPopupMenu* pThis, int nIndex) {
    return pThis ? pThis->GetMenuItem(nIndex) : nullptr;
}
// Symbol: ?GetSelItem@CMFCPopupMenu@@QEAAPEAVCMFCToolBarMenuButton@@XZ
extern "C" CMFCToolBarMenuButton* MS_ABI impl__GetSelItem_CMFCPopupMenu__QEAAPEAVCMFCToolBarMenuButton__XZ(CMFCPopupMenu* pThis) {
    return pThis ? pThis->GetSelItem() : nullptr;
}
// Symbol: ?FindSubItemByCommand@CMFCPopupMenu@@QEBAPEAVCMFCToolBarMenuButton@@I@Z
extern "C" CMFCToolBarMenuButton* MS_ABI impl__FindSubItemByCommand_CMFCPopupMenu__QEBAPEAVCMFCToolBarMenuButton__I_Z(const CMFCPopupMenu* pThis, unsigned int uiCmd) {
    return pThis ? pThis->FindSubItemByCommand(uiCmd) : nullptr;
}
// Symbol: ?InsertItem@CMFCPopupMenu@@QEAAHAEBVCMFCToolBarMenuButton@@H@Z
extern "C" int MS_ABI impl__InsertItem_CMFCPopupMenu__QEAAHAEBVCMFCToolBarMenuButton__H_Z(CMFCPopupMenu* pThis, const CMFCToolBarMenuButton* pButton, int iInsertAt) {
    return pThis && pButton ? pThis->InsertItem(*pButton, iInsertAt) : -1;
}
// Symbol: ?InsertSeparator@CMFCPopupMenu@@QEAAHH@Z
extern "C" int MS_ABI impl__InsertSeparator_CMFCPopupMenu__QEAAHH_Z(CMFCPopupMenu* pThis, int iInsertAt) {
    return pThis ? pThis->InsertSeparator(iInsertAt) : -1;
}
// Symbol: ?CloseMenu@CMFCPopupMenu@@QEAAXH@Z
extern "C" void MS_ABI impl__CloseMenu_CMFCPopupMenu__QEAAXH_Z(CMFCPopupMenu* pThis, int bSetFocusToBar) {
    if (pThis) pThis->CloseMenu(bSetFocusToBar);
}
// Symbol: ?EnableResize@CMFCPopupMenu@@QEAAXVCSize@@@Z
extern "C" void MS_ABI impl__EnableResize_CMFCPopupMenu__QEAAXVCSize___Z(CMFCPopupMenu* pThis, CSize sizeMinResize) {
    if (pThis) pThis->EnableResize(sizeMinResize);
}
// Symbol: ?EnableVertResize@CMFCPopupMenu@@QEAAXH@Z
extern "C" void MS_ABI impl__EnableVertResize_CMFCPopupMenu__QEAAXH_Z(CMFCPopupMenu* pThis, int nMinResize) {
    if (pThis) pThis->EnableVertResize(nMinResize);
}
// Symbol: ?HideRarelyUsedCommands@CMFCPopupMenu@@QEBAHXZ
extern "C" int MS_ABI impl__HideRarelyUsedCommands_CMFCPopupMenu__QEBAHXZ(const CMFCPopupMenu* pThis) {
    return pThis ? pThis->HideRarelyUsedCommands() : FALSE;
}
// Symbol: ?SaveState@CMFCPopupMenu@@UEAAXXZ
extern "C" void MS_ABI impl__SaveState_CMFCPopupMenu__UEAAXXZ(void* pThis) {
    if (pThis) static_cast<CMFCPopupMenu*>(pThis)->CMFCPopupMenu::SaveState();
}
// Symbol: ?SetMaxWidth@CMFCPopupMenu@@QEAAXH@Z
extern "C" void MS_ABI impl__SetMaxWidth_CMFCPopupMenu__QEAAXH_Z(void* pThis, int width) {
    if (pThis) static_cast<CMFCPopupMenu*>(pThis)->SetMaxWidth(width);
}

// Exports without a definition in the class

namespace {
CMFCPopupMenu* Popup(void* self) { return static_cast<CMFCPopupMenu*>(self); }
const CMFCPopupMenu* Popup(const void* self) { return static_cast<const CMFCPopupMenu*>(self); }
}

// Symbol: ?Initialize@CMFCPopupMenu@@IEAAXXZ
extern "C" void MS_ABI impl__Initialize_CMFCPopupMenu__IEAAXXZ(void* pThis) {
    auto* popup = Popup(pThis);
    if (!popup) return;
    popup->m_bAutoDestroyParent = popup->m_bAutoDestroy = TRUE;
    popup->m_iMaxWidth = popup->m_nMaxHeight = -1;
    popup->m_bAnimationIsDone = popup->m_bIsAnimRight = popup->m_bIsAnimDown = TRUE;
    popup->m_QuickType = 2;   // QUICK_CUSTOMIZE_NONE
    const auto* manager = CMFCVisualManager::GetInstance();
    popup->m_iShadowSize = manager && impl__m_bMenuShadows_CMFCMenuBar__1HA ? manager->GetMenuShadowDepth() : 0;
    constexpr int arrowHeight = 9;
    popup->m_iScrollBtnHeight = arrowHeight + 2 * (manager ? manager->GetPopupMenuBorderSize() : 2);
    g_popupMenuStates[popup].deleteOnClose = true;
    popup->EnableActiveAccessibility();
}
// Symbol: ?GetBorderSize@CMFCPopupMenu@@MEBAHXZ
extern "C" int MS_ABI impl__GetBorderSize_CMFCPopupMenu__MEBAHXZ(const void* pThis) {
    const auto* manager = pThis ? CMFCVisualManager::GetInstance() : nullptr;
    return manager ? manager->GetPopupMenuBorderSize() : 0;
}
// Symbol: ?GetParentArea@CMFCPopupMenu@@UEAAPEAVCWnd@@AEAVCRect@@@Z
extern "C" CWnd* MS_ABI impl__GetParentArea_CMFCPopupMenu__UEAAPEAVCWnd__AEAVCRect___Z(void* pThis, CRect& rectArea) {
    const auto* popup = Popup(pThis);
    if (popup && popup->m_pParentBtn) {
        rectArea = popup->m_pParentBtn->m_rect;
        return popup->m_pParentBtn->m_pWndParent;
    }
    if (popup && popup->m_pParentRibbonElement) {
        rectArea = CRect(openmfc::ribbon_side::Rect(popup->m_pParentRibbonElement));
        return static_cast<CWnd*>(impl__GetParentWnd_CMFCRibbonBaseElement__UEBAPEAVCWnd__XZ(popup->m_pParentRibbonElement));
    }
    return nullptr;
}
// Symbol: ?GetParentPopupMenu@CMFCPopupMenu@@QEBAPEAV1@XZ
extern "C" void* MS_ABI impl__GetParentPopupMenu_CMFCPopupMenu__QEBAPEAV1_XZ(const void* pThis) {
    return pThis ? ParentMenu(*Popup(pThis)) : nullptr;
}
// Symbol: ?GetParentToolBar@CMFCPopupMenu@@QEBAPEAVCMFCToolBar@@XZ
extern "C" CMFCToolBar* MS_ABI impl__GetParentToolBar_CMFCPopupMenu__QEBAPEAVCMFCToolBar__XZ(const void* pThis) {
    return pThis ? ParentToolBar(*Popup(pThis)) : nullptr;
}
// Symbol: ?FindMenuWithConnectedFloaty@CMFCPopupMenu@@KAPEAV1@XZ
extern "C" void* MS_ABI impl__FindMenuWithConnectedFloaty_CMFCPopupMenu__KAPEAV1_XZ() {
    for (auto* popup = ActiveMenu(); popup; popup = ParentMenu(*popup))
        if (popup->m_hwndConnectedFloaty) return popup;
    return nullptr;
}
// Symbol: ?CheckArea@CMFCPopupMenu@@QEBA?AW4MENUAREA_TYPE@1@AEBVCPoint@@@Z
extern "C" int MS_ABI impl__CheckArea_CMFCPopupMenu__QEBA_AW4MENUAREA_TYPE_1_AEBVCPoint___Z(const void* pThis, const CPoint& ptScreen) {
    const auto* popup = Popup(pThis);
    if (!popup || !popup->m_hWnd) return Outside;
    POINT point = ptScreen;
    ::ScreenToClient(popup->m_hWnd, &point);
    const CRect client = ClientOf(popup->m_hWnd);
    if (!client.PtInRect(point)) return Outside;
    if (popup->m_iLogoWidth) {
        CRect logo = client;
        switch (popup->m_nLogoLocation) {
        case LogoLeft: logo.right = logo.left + popup->m_iLogoWidth; break;
        case LogoRight: logo.left = logo.right - popup->m_iLogoWidth; break;
        case LogoTop: logo.bottom = logo.top + popup->m_iLogoWidth; break;
        case LogoBottom: logo.top = logo.bottom - popup->m_iLogoWidth; break;
        }
        if (logo.PtInRect(point)) return InLogo;
    }
    const CRect menu = MenuRect(*popup);
    if (popup->m_iShadowSize && point.x > menu.right) return InRightShadow;
    if (popup->m_iShadowSize && point.y > menu.bottom) return InBottomShadow;
    return popup->m_rectTearOffCaption.PtInRect(point) ? InTearOffCaption : InMenu;
}
// Symbol: ?CollapseSubmenus@CMFCPopupMenu@@IEAAXXZ
extern "C" void MS_ABI impl__CollapseSubmenus_CMFCPopupMenu__IEAAXXZ(void* pThis) {
    auto* bar = pThis ? Popup(pThis)->GetMenuBar() : nullptr;
    for (int i = 0; bar && i < bar->GetCount(); ++i)
        if (auto* item = bar->GetMenuItem(i)) item->OnCancelMode();
}
// Symbol: ?InitMenuBar@CMFCPopupMenu@@MEAAHXZ
extern "C" int MS_ABI impl__InitMenuBar_CMFCPopupMenu__MEAAHXZ(void* pThis) {
    auto* popup = Popup(pThis);
    if (!popup || !FillMenuBar(*popup)) return FALSE;
    const HWND window = popup->m_hWnd;
    auto* frame = impl__GetTopLevelFrame_CWnd__QEBAPEAVCFrameWnd__XZ(popup);
    if (ActiveMenu() == popup) SetActiveMenu(nullptr);   // The commands are shown again.
    if (!CMFCPopupMenu::ActivatePopupMenu(frame, popup)) {
        if (IsAlive(popup, window)) popup->CloseMenu(FALSE);
        return FALSE;
    }
    if (!IsAlive(popup, window)) return FALSE;
    auto* bar = popup->GetMenuBar();
    if (!bar->m_bAreAllCommandsShown) {
        const std::unique_ptr<CObject> button(impl__GetThisClass_CMFCShowAllButton__SAPEAUCRuntimeClass__XZ()->CreateObject());
        if (button) bar->InsertButton(static_cast<const CMFCToolBarButton&>(*button), INT_PTR(-1));
    }
    // A dialog has no frame that disables commands without a handler, so they stay enabled.
    if (auto* target = popup->m_pParentBtn ? nullptr : bar->GetCommandTarget())
        bar->OnUpdateCmdUI(static_cast<CFrameWnd*>(target), FALSE);
    popup->RecalcLayout(TRUE);
    return TRUE;
}
// Symbol: ?ShowAllCommands@CMFCPopupMenu@@QEAAXXZ
extern "C" void MS_ABI impl__ShowAllCommands_CMFCPopupMenu__QEAAXXZ(void* pThis) {
    auto* popup = Popup(pThis);
    if (!popup || !popup->HideRarelyUsedCommands() || !popup->m_hWnd) return;
    auto& layout = Layouts()[popup];
    layout.showAll = true;
    layout.natural = CSize(0, 0);
    popup->m_ptLocation = popup->m_ptLocationInitial;
    const HWND window = popup->m_hWnd;
    ::ShowWindow(window, SW_HIDE);
    popup->InitMenuBar();
    if (IsAlive(popup, window)) ::ShowWindow(window, SW_SHOWNOACTIVATE);
}
// Symbol: ?AdjustScroll@CMFCPopupMenu@@IEAAHH@Z
extern "C" int MS_ABI impl__AdjustScroll_CMFCPopupMenu__IEAAHH_Z(void* pThis, int bForceMenuBarResize) {
    return pThis && AdjustScroll(*Popup(pThis), bForceMenuBarResize != FALSE);
}
// Symbol: ?SetScrollBar@CMFCPopupMenu@@IEAAXXZ
extern "C" void MS_ABI impl__SetScrollBar_CMFCPopupMenu__IEAAXXZ(void* pThis) {
    if (pThis) UpdateScrollRange(*Popup(pThis));
}
// Symbol: ?IsScrollUpAvailable@CMFCPopupMenu@@MEAAHXZ
extern "C" int MS_ABI impl__IsScrollUpAvailable_CMFCPopupMenu__MEAAHXZ(void* pThis) {
    const auto* bar = pThis ? Popup(pThis)->GetMenuBar() : nullptr;
    return bar && bar->m_iOffset > 0;
}
// Symbol: ?IsScrollDnAvailable@CMFCPopupMenu@@MEAAHXZ
extern "C" int MS_ABI impl__IsScrollDnAvailable_CMFCPopupMenu__MEAAHXZ(void* pThis) {
    const auto* bar = pThis ? BarOf(*Popup(pThis)) : nullptr;
    const auto* last = bar ? LastItem(*bar) : nullptr;
    return last && last->m_rect.top >= ClientOf(bar->m_hWnd).bottom;
}
// Symbol: ?RecalcLayout@CMFCPopupMenu@@UEAAXH@Z
extern "C" void MS_ABI impl__RecalcLayout_CMFCPopupMenu__UEAAXH_Z(void* pThis, int) {
    if (pThis) LayoutMenu(*Popup(pThis));
}
// Symbol: ?TriggerResize@CMFCPopupMenu@@QEAAXXZ
extern "C" void MS_ABI impl__TriggerResize_CMFCPopupMenu__QEAAXXZ(void* pThis) {
    auto* popup = Popup(pThis);
    if (!popup || !popup->m_hWnd) return;
    AdjustScroll(*popup, false);
    ::RedrawWindow(popup->m_hWnd, nullptr, nullptr, RDW_INVALIDATE | RDW_UPDATENOW);
}
// Symbol: ?StartResize@CMFCPopupMenu@@IEAAHXZ
extern "C" int MS_ABI impl__StartResize_CMFCPopupMenu__IEAAHXZ(void* pThis) {
    return pThis && Popup(pThis)->m_hWnd && TrackResize(*Popup(pThis));
}
// Symbol: ?EnableMenuLogo@CMFCPopupMenu@@QEAAXHW4LOGO_LOCATION@1@@Z
extern "C" void MS_ABI impl__EnableMenuLogo_CMFCPopupMenu__QEAAXHW4LOGO_LOCATION_1__Z(void* pThis, int logoWidth, int location) {
    auto* popup = Popup(pThis);
    if (!popup) return;
    popup->m_iLogoWidth = logoWidth;
    popup->m_nLogoLocation = location;
    popup->RecalcLayout(TRUE);
}
// Symbol: ?RemoveItem@CMFCPopupMenu@@QEAAHH@Z
extern "C" int MS_ABI impl__RemoveItem_CMFCPopupMenu__QEAAHH_Z(void* pThis, int iIndex) {
    auto* bar = pThis ? Popup(pThis)->GetMenuBar() : nullptr;
    return bar && bar->RemoveButton(iIndex);
}
// Symbol: ?RemoveAllItems@CMFCPopupMenu@@QEAAXXZ
extern "C" void MS_ABI impl__RemoveAllItems_CMFCPopupMenu__QEAAXXZ(void* pThis) {
    if (auto* bar = pThis ? Popup(pThis)->GetMenuBar() : nullptr) bar->RemoveAllButtons();
}
// Symbol: ?PostCommand@CMFCPopupMenu@@QEAAHI@Z
extern "C" int MS_ABI impl__PostCommand_CMFCPopupMenu__QEAAHI_Z(void* pThis, unsigned int uiCommandID) {
    const auto* target = pThis ? Popup(pThis)->m_pMessageWnd : nullptr;
    return target && target->GetSafeHwnd() && ::PostMessageW(target->GetSafeHwnd(), WM_COMMAND, uiCommandID, 0);
}
// Symbol: ?SetAnimationSpeed@CMFCPopupMenu@@SAXI@Z
extern "C" void MS_ABI impl__SetAnimationSpeed_CMFCPopupMenu__SAXI_Z(unsigned int nElapse) {
    constexpr unsigned longest = 200;
    if (nElapse && nElapse <= longest) impl__m_AnimationSpeed_CMFCPopupMenu__1IA = nElapse;
}
// Symbol: ?SetParentRibbonElement@CMFCPopupMenu@@QEAAXPEAVCMFCRibbonBaseElement@@@Z
extern "C" void MS_ABI impl__SetParentRibbonElement_CMFCPopupMenu__QEAAXPEAVCMFCRibbonBaseElement___Z(void* pThis, CMFCRibbonBaseElement* pElem) {
    if (pThis) Popup(pThis)->m_pParentRibbonElement = pElem;
}
// Symbol: ?SetQuickMode@CMFCPopupMenu@@QEAAXXZ
extern "C" void MS_ABI impl__SetQuickMode_CMFCPopupMenu__QEAAXXZ(void* pThis) {
    if (pThis) Popup(pThis)->m_bQuickCusomize = TRUE;
}
// Symbol: ?NotifyParentDlg@CMFCPopupMenu@@IEAAHH@Z
extern "C" int MS_ABI impl__NotifyParentDlg_CMFCPopupMenu__IEAAHH_Z(void* pThis, int bMsgWhat) {
    return pThis && NotifyDialog(*Popup(pThis), bMsgWhat != FALSE);
}

// Symbol: ?UpdateShadow@CMFCPopupMenu@@QEAAXPEAUtagRECT@@@Z
extern "C" void MS_ABI impl__UpdateShadow_CMFCPopupMenu__QEAAXPEAUtagRECT___Z(void* pThis, RECT* lprectScreen) {
    auto* popup = Popup(pThis);
    if (!popup || !popup->m_hWnd || !popup->m_iShadowSize || !::IsWindowVisible(popup->m_hWnd)) return;
    RECT window{};
    ::GetWindowRect(popup->m_hWnd, &window);
    if (lprectScreen) {
        RECT right = window, bottom = window, common{};
        right.left = right.right - popup->m_iShadowSize;
        bottom.top = bottom.bottom - popup->m_iShadowSize;
        if (!::IntersectRect(&common, &right, lprectScreen) && !::IntersectRect(&common, &bottom, lprectScreen)) return;
    }
    // What lies below the shadow has to be painted before the shadow can be drawn above it again.
    const int shadow = std::exchange(popup->m_iShadowSize, 0);
    const auto resize = [&](int extra) {
        ::SetWindowPos(popup->m_hWnd, nullptr, 0, 0, window.right - window.left - extra, window.bottom - window.top - extra,
                       SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE);
    };
    auto& layout = Layouts()[popup];
    const bool running = std::exchange(layout.running, true);
    resize(shadow);
    impl__UpdateBottomWindows_CMFCPopupMenu__IEAAXH_Z(popup, FALSE);
    for (auto* bitmap : {&popup->m_bmpShadowRight, &popup->m_bmpShadowBottom})
        if (bitmap->m_hObject) ::DeleteObject(std::exchange(bitmap->m_hObject, nullptr));
    popup->m_iShadowSize = shadow;
    resize(0);
    layout.running = running;
    ::RedrawWindow(popup->m_hWnd, nullptr, nullptr, RDW_INVALIDATE | RDW_UPDATENOW);
}
// Symbol: ?UpdateAllShadows@CMFCPopupMenu@@SAXPEAUtagRECT@@@Z
extern "C" void MS_ABI impl__UpdateAllShadows_CMFCPopupMenu__SAXPEAUtagRECT___Z(RECT* lprectScreen) {
    for (auto* popup = ActiveMenu(); popup; popup = ParentMenu(*popup))
        impl__UpdateShadow_CMFCPopupMenu__QEAAXPEAUtagRECT___Z(popup, lprectScreen);
}
// Paints the windows below the menu, whose picture the animation and the shadow use.
// Symbol: ?UpdateBottomWindows@CMFCPopupMenu@@IEAAXH@Z
extern "C" void MS_ABI impl__UpdateBottomWindows_CMFCPopupMenu__IEAAXH_Z(void* pThis, int bCheckOnly) {
    const auto* popup = Popup(pThis);
    if (!popup || !popup->m_hWnd || bCheckOnly) return;
    constexpr UINT update = RDW_UPDATENOW | RDW_ALLCHILDREN;
    if (const HWND owner = ::GetWindow(popup->m_hWnd, GW_OWNER)) ::RedrawWindow(owner, nullptr, nullptr, update);
    for (const auto* parent = ParentMenu(*popup); parent; parent = ParentMenu(*parent))
        ::RedrawWindow(parent->m_hWnd, nullptr, nullptr, update);
}

// Symbol: ?DoPaint@CMFCPopupMenu@@MEAAXPEAVCDC@@@Z
extern "C" void MS_ABI impl__DoPaint_CMFCPopupMenu__MEAAXPEAVCDC___Z(void* pThis, CDC* pDC) {
    if (pThis && pDC) PaintMenu(*Popup(pThis), *pDC);
}
// Symbol: ?DrawFade@CMFCPopupMenu@@MEAAXPEAVCDC@@@Z
extern "C" void MS_ABI impl__DrawFade_CMFCPopupMenu__MEAAXPEAVCDC___Z(void* pThis, CDC* pDC) {
    if (pThis && pDC) PaintAnimation(*Popup(pThis), *pDC);
}

// Symbol: ?CreateTearOffBar@CMFCPopupMenu@@MEAAPEAVCPane@@PEAVCFrameWnd@@IPEB_W@Z
extern "C" CPane* MS_ABI impl__CreateTearOffBar_CMFCPopupMenu__MEAAPEAVCPane__PEAVCFrameWnd__IPEB_W_Z(
    void* pThis, CFrameWnd* frame, UINT id, const wchar_t* title) {
    auto* items = pThis ? Popup(pThis)->GetMenuBar() : nullptr;
    auto* bar = items && frame ? CreateTornMenu(*frame, id, title) : nullptr;
    for (int i = 0; bar && i < items->GetCount(); ++i) {
        const auto* item = items->GetButton(i);
        if (item->m_nStyle & TBSTYLE_SEP) bar->InsertSeparator(-1);
        else bar->InsertButton(*item, INT_PTR(-1));
    }
    return bar;
}
// Symbol: ?TearOff@CMFCPopupMenu@@MEAAHVCPoint@@@Z
extern "C" int MS_ABI impl__TearOff_CMFCPopupMenu__MEAAHVCPoint___Z(void* pThis, long long point) {
    return pThis && TearOffMenu(*Popup(pThis), CPoint(static_cast<DWORD>(point), static_cast<int>(point >> 32)));
}

// Commands and accessibility

// Symbol: ?OnCmdMsg@CMFCPopupMenu@@UEAAHIHPEAXPEAUAFX_CMDHANDLERINFO@@@Z
extern "C" int MS_ABI impl__OnCmdMsg_CMFCPopupMenu__UEAAHIHPEAXPEAUAFX_CMDHANDLERINFO___Z(
    void* pThis, unsigned int nID, int nCode, void* pExtra, void* pHandlerInfo) {
    auto* popup = Popup(pThis);
    if (!popup) return FALSE;
    if (auto* target = popup->m_pMessageWnd)
        if (target->OnCmdMsg(nID, nCode, pExtra, static_cast<AFX_CMDHANDLERINFO*>(pHandlerInfo))) return TRUE;
    return impl__OnCmdMsg_CFrameWnd__UEAAHIHPEAXPEAUAFX_CMDHANDLERINFO___Z(popup, nID, nCode, pExtra, pHandlerInfo);
}
// Symbol: ?PreTranslateMessage@CMFCPopupMenu@@UEAAHPEAUtagMSG@@@Z
extern "C" int MS_ABI impl__PreTranslateMessage_CMFCPopupMenu__UEAAHPEAUtagMSG___Z(void* pThis, MSG* pMsg) {
    auto* popup = Popup(pThis);
    if (!popup || !pMsg) return FALSE;
    const HWND tip = popup->m_wndToolTip.m_hWnd;
    if (tip && pMsg->message >= WM_MOUSEFIRST && pMsg->message <= WM_MOUSELAST)
        ::SendMessageW(tip, TTM_RELAYEVENT, 0, reinterpret_cast<LPARAM>(pMsg));
    return impl__PreTranslateMessage_CFrameWnd__UEAAHPEAUtagMSG___Z(popup, pMsg);
}
// Symbol: ?OnNotify@CMFCPopupMenu@@MEAAH_K_JPEA_J@Z
extern "C" int MS_ABI impl__OnNotify_CMFCPopupMenu__MEAAH_K_JPEA_J_Z(
    void* pThis, unsigned __int64 wParam, __int64 lParam, __int64* pResult) {
    auto* popup = Popup(pThis);
    if (!popup) return FALSE;
    const auto* header = reinterpret_cast<const NMHDR*>(lParam);
    // The tip appears above the menu.
    if (header && header->hwndFrom && header->hwndFrom == popup->m_wndToolTip.m_hWnd && header->code == UINT(TTN_SHOW))
        ::SetWindowPos(header->hwndFrom, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
    return impl__OnNotify_CWnd__MEAAH_K_JPEA_J_Z(popup, wParam, lParam, pResult);
}

namespace {
bool IsSelf(const VARIANT& child) { return child.vt == VT_I4 && child.lVal == CHILDID_SELF; }
bool IsItem(const VARIANT& child) { return child.vt == VT_I4 && child.lVal > CHILDID_SELF; }
}

// Symbol: ?get_accChild@CMFCPopupMenu@@MEAAJUtagVARIANT@@PEAPEAUIDispatch@@@Z
extern "C" long MS_ABI impl__get_accChild_CMFCPopupMenu__MEAAJUtagVARIANT__PEAPEAUIDispatch___Z(
    void* pThis, VARIANT varChild, IDispatch** ppdispChild) {
    auto* bar = pThis ? Popup(pThis)->GetMenuBar() : nullptr;
    return bar ? impl__get_accChild_CMFCToolBar__MEAAJUtagVARIANT__PEAPEAUIDispatch___Z(bar, varChild, ppdispChild) : E_INVALIDARG;
}
// Symbol: ?get_accChildCount@CMFCPopupMenu@@MEAAJPEAJ@Z
extern "C" long MS_ABI impl__get_accChildCount_CMFCPopupMenu__MEAAJPEAJ_Z(void* pThis, long* pcountChildren) {
    auto* bar = pThis ? Popup(pThis)->GetMenuBar() : nullptr;
    return bar ? impl__get_accChildCount_CMFCToolBar__MEAAJPEAJ_Z(bar, pcountChildren) : E_INVALIDARG;
}
// Symbol: ?get_accName@CMFCPopupMenu@@MEAAJUtagVARIANT@@PEAPEA_W@Z
extern "C" long MS_ABI impl__get_accName_CMFCPopupMenu__MEAAJUtagVARIANT__PEAPEA_W_Z(
    void* pThis, VARIANT varChild, wchar_t** pszName) {
    auto* popup = Popup(pThis);
    if (!popup || !pszName) return E_INVALIDARG;
    if (IsSelf(varChild)) {
        *pszName = ::SysAllocString(popup->m_strCaption);
        return S_OK;
    }
    if (!IsItem(varChild)) {
        *pszName = nullptr;
        return S_OK;
    }
    auto* bar = popup->GetMenuBar();
    return bar ? impl__get_accName_CBasePane__UEAAJUtagVARIANT__PEAPEA_W_Z(bar, &varChild, pszName) : E_INVALIDARG;
}
// Symbol: ?get_accParent@CMFCPopupMenu@@MEAAJPEAPEAUIDispatch@@@Z
extern "C" long MS_ABI impl__get_accParent_CMFCPopupMenu__MEAAJPEAPEAUIDispatch___Z(void* pThis, IDispatch** ppdispParent) {
    if (!pThis || !ppdispParent) return E_INVALIDARG;
    *ppdispParent = nullptr;
    const auto* bar = ParentToolBar(*Popup(pThis));
    if (!bar) return S_FALSE;
    return ::AccessibleObjectFromWindow(bar->m_hWnd, DWORD(OBJID_CLIENT), IID_IAccessible, reinterpret_cast<void**>(ppdispParent));
}
// Symbol: ?get_accRole@CMFCPopupMenu@@MEAAJUtagVARIANT@@PEAU2@@Z
extern "C" long MS_ABI impl__get_accRole_CMFCPopupMenu__MEAAJUtagVARIANT__PEAU2__Z(
    void* pThis, VARIANT varChild, VARIANT* pvarRole) {
    auto* bar = pThis ? Popup(pThis)->GetMenuBar() : nullptr;
    if (!bar || !pvarRole) return E_INVALIDARG;
    if (IsItem(varChild)) return bar->get_accRole(varChild, pvarRole);
    pvarRole->vt = VT_I4;
    pvarRole->lVal = IsSelf(varChild) ? ROLE_SYSTEM_MENUPOPUP : ROLE_SYSTEM_PUSHBUTTON;
    return S_OK;
}
// Symbol: ?get_accState@CMFCPopupMenu@@MEAAJUtagVARIANT@@PEAU2@@Z
extern "C" long MS_ABI impl__get_accState_CMFCPopupMenu__MEAAJUtagVARIANT__PEAU2__Z(
    void* pThis, VARIANT varChild, VARIANT* pvarState) {
    auto* bar = pThis ? Popup(pThis)->GetMenuBar() : nullptr;
    if (!bar || !pvarState) return E_INVALIDARG;
    if (IsItem(varChild)) return bar->get_accState(varChild, pvarState);
    if (!IsSelf(varChild)) return S_FALSE;
    pvarState->vt = VT_I4;
    pvarState->lVal = STATE_SYSTEM_FOCUSABLE | STATE_SYSTEM_FOCUSED;
    return S_OK;
}

// Messages

// Symbol: ?OnCreate@CMFCPopupMenu@@IEAAHPEAUtagCREATESTRUCTW@@@Z
extern "C" int MS_ABI impl__OnCreate_CMFCPopupMenu__IEAAHPEAUtagCREATESTRUCTW___Z(void* pThis, CREATESTRUCTW* lpCreateStruct) {
    auto* popup = Popup(pThis);
    if (!popup || impl__OnCreate_CFrameWnd__IEAAHPEAUtagCREATESTRUCTW___Z(popup, lpCreateStruct) == -1) return -1;
    auto* bar = popup->GetMenuBar();
    if (!bar) return -1;
    if (IsCustomizing()) popup->m_iShadowSize = 0;
    const HWND owner = ::GetWindow(popup->m_hWnd, GW_OWNER);
    const DWORD barStyle = WS_CHILD | WS_VISIBLE;
    if (!bar->Create(popup, barStyle, BarID)) return -1;
    bar->m_hWndOwner = owner ? owner : bar->m_hWndOwner;
    bar->m_bTrackMode = popup->m_bTrackMode;
    bar->m_iMaxWidth = popup->m_iMaxWidth;
    bar->m_iMinWidth = impl__m_nMinWidth_CMFCPopupMenu__1HA;
    if (popup->m_bShowScrollBar) {
        bar->m_bDropDownListMode = TRUE;
        if (!popup->m_wndScrollBarVert.m_hWnd)
            popup->m_wndScrollBarVert.Create(WS_CHILD | SBS_VERT, RECT{}, popup, BarID);
        const auto state = g_popupMenuStates.find(popup);
        if (state != g_popupMenuStates.end() && state->second.dropDownList)
            bar->m_iMinWidth = (std::max)(bar->m_iMinWidth, state->second.dropDownList->minWidth);
    }
    if (HasTearOffCaption(*popup)) {
        auto& tip = popup->m_wndToolTip;
        tip.CWnd::CreateEx(WS_EX_TOPMOST, TOOLTIPS_CLASSW, nullptr, WS_POPUP | TTS_NOPREFIX | TTS_ALWAYSTIP, 0, 0, 0, 0,
                           popup->m_hWnd, nullptr, nullptr);
    }
    if (!popup->InitMenuBar()) return -1;   // The menu can be deleted now.
    NotifyDialog(*popup, true);
    return 0;
}

// Symbol: ?OnDestroy@CMFCPopupMenu@@IEAAXXZ
extern "C" void MS_ABI impl__OnDestroy_CMFCPopupMenu__IEAAXXZ(void* pThis) {
    auto* popup = Popup(pThis);
    if (!popup) return;
    for (const UINT_PTR timer : {AnimationTimer, ScrollTimer}) ::KillTimer(popup->m_hWnd, timer);
    // The toolbar stays active if another of its menus opens instead.
    auto* toolbar = ParentMenu(*popup) || !popup->m_pParentBtn || popup->m_pParentBtn->m_bToBeClosed ? nullptr : ParentToolBar(*popup);
    if (popup->m_pParentBtn) popup->SaveState();
    if (popup->m_pMenuCustomizationPage)
        impl__CloseContextMenu_CMFCToolBarsMenuPropertyPage__QEAAXPEAVCMFCPopupMenu___Z(popup->m_pMenuCustomizationPage, popup);

    if (auto* parent = popup->m_bAutoDestroyParent ? ParentMenu(*popup) : nullptr) {
        // The parent deletes the button of this menu.
        if (popup->m_pParentBtn->m_pPopupMenu == popup) popup->m_pParentBtn->m_pPopupMenu = nullptr;
        popup->m_pParentBtn = nullptr;
        ::SendMessageW(parent->m_hWnd, WM_CLOSE, 0, 0);
    }
    openmfc::detail::menu::Frame(*popup).Closed(*popup);
    if (ActiveMenu() == popup) {
        NotifyDialog(*popup, false);
        SetActiveMenu(nullptr);
    }
    if (toolbar && toolbar->m_hWnd && ::GetFocus() != toolbar->m_hWnd && !IsCustomizing())
        toolbar->Deactivate();
    if (popup->m_pWndShadow) {
        auto* shadow = reinterpret_cast<CWnd*>(std::exchange(popup->m_pWndShadow, nullptr));
        shadow->DestroyWindow();
    }
    impl__OnDestroy_CFrameWnd__IEAAXXZ(popup);
}

// Symbol: ?PostNcDestroy@CMFCPopupMenu@@MEAAXXZ
extern "C" void MS_ABI impl__PostNcDestroy_CMFCPopupMenu__MEAAXXZ(void* pThis) {
    auto* popup = Popup(pThis);
    if (!popup) return;
    auto* button = std::exchange(popup->m_pParentBtn, nullptr);
    if (popup->m_pParentRibbonElement)
        impl__SetDroppedDown_CMFCRibbonBaseElement__IEAAXPEAVCMFCPopupMenu___Z(popup->m_pParentRibbonElement, nullptr);
    if (button) {
        const auto state = g_popupMenuStates.find(popup);
        button->OnPopupClosed(popup, state != g_popupMenuStates.end() ? state->second.parentWindow : nullptr);
        button->OnCancelMode();
    }
    const auto state = g_popupMenuStates.find(popup);
    const bool owned = !button && popup->IsKindOf(impl__GetThisClass_CMFCRibbonPanelMenu__SAPEAUCRuntimeClass__XZ());
    if (!owned && state != g_popupMenuStates.end() && state->second.deleteOnClose) delete popup;
}

// Symbol: ?OnActivateApp@CMFCPopupMenu@@IEAAXHK@Z
extern "C" void MS_ABI impl__OnActivateApp_CMFCPopupMenu__IEAAXHK_Z(void* pThis, int bActive, unsigned long) {
    auto* popup = Popup(pThis);
    if (popup && !bActive && !IsCustomizing()) ::PostMessageW(popup->m_hWnd, WM_CLOSE, 0, 0);
}
// Symbol: ?OnMouseActivate@CMFCPopupMenu@@IEAAHPEAVCWnd@@II@Z
extern "C" int MS_ABI impl__OnMouseActivate_CMFCPopupMenu__IEAAHPEAVCWnd__II_Z(void*, CWnd*, unsigned int, unsigned int) {
    return MA_NOACTIVATE;
}
// Symbol: ?OnShowWindow@CMFCPopupMenu@@IEAAXHI@Z
extern "C" void MS_ABI impl__OnShowWindow_CMFCPopupMenu__IEAAXHI_Z(void* pThis, int, unsigned int) {
    if (pThis) impl__Default_CWnd__IEAA_JXZ(Popup(pThis));
}
// Symbol: ?OnSize@CMFCPopupMenu@@IEAAXIHH@Z
extern "C" void MS_ABI impl__OnSize_CMFCPopupMenu__IEAAXIHH_Z(void* pThis, unsigned int nType, int cx, int cy) {
    if (pThis) impl__OnSize_CFrameWnd__IEAAXIHH_Z(Popup(pThis), nType, cx, cy);
}
// Symbol: ?OnWindowPosChanged@CMFCPopupMenu@@IEAAXPEAUtagWINDOWPOS@@@Z
extern "C" void MS_ABI impl__OnWindowPosChanged_CMFCPopupMenu__IEAAXPEAUtagWINDOWPOS___Z(void* pThis, WINDOWPOS*) {
    auto* popup = Popup(pThis);
    if (!popup) return;
    impl__Default_CWnd__IEAA_JXZ(popup);
    if (popup->m_pWndShadow) impl__Repos_CMFCShadowWnd__AEAAXXZ(popup->m_pWndShadow);
}
// Symbol: ?OnEraseBkgnd@CMFCPopupMenu@@IEAAHPEAVCDC@@@Z
extern "C" int MS_ABI impl__OnEraseBkgnd_CMFCPopupMenu__IEAAHPEAVCDC___Z(void*, CDC*) { return TRUE; }
// Symbol: ?OnPaint@CMFCPopupMenu@@IEAAXXZ
extern "C" void MS_ABI impl__OnPaint_CMFCPopupMenu__IEAAXXZ(void* pThis) {
    auto* popup = Popup(pThis);
    if (!popup) return;
    CPaintDC dc(popup);
    popup->m_bShown = TRUE;
    if (popup->m_bAnimationIsDone) popup->DoPaint(&dc);
    else popup->DrawFade(&dc);
}
// Symbol: ?OnTimer@CMFCPopupMenu@@IEAAX_K@Z
extern "C" void MS_ABI impl__OnTimer_CMFCPopupMenu__IEAAX_K_Z(void* pThis, unsigned __int64 nIDEvent) {
    auto* popup = Popup(pThis);
    if (!popup) return;
    if (nIDEvent == AnimationTimer) StepAnimation(*popup);
    else if (nIDEvent == ScrollTimer) ScrollByTimer(*popup);
    else impl__Default_CWnd__IEAA_JXZ(popup);
}

// Symbol: ?OnKeyDown@CMFCPopupMenu@@IEAAXIII@Z
extern "C" void MS_ABI impl__OnKeyDown_CMFCPopupMenu__IEAAXIII_Z(
    void* pThis, unsigned int nChar, unsigned int, unsigned int) {
    auto* popup = Popup(pThis);
    auto* bar = popup ? BarOf(*popup) : nullptr;
    if (!bar) return;
    const HWND window = popup->m_hWnd;
    auto* parent = ParentMenu(*popup);
    const bool mirrored = IsMirrored(window);
    if (nChar == VK_ESCAPE) {
        popup->m_bEscClose = TRUE;
        popup->CloseMenu(TRUE);
        return;
    }
    if (nChar == UINT(mirrored ? VK_RIGHT : VK_LEFT)) {
        if (parent) popup->m_pParentBtn->OnCancelMode();
        else if (auto* toolbar = ParentToolBar(*popup)) toolbar->PrevMenu();
        return;
    }
    if (nChar == UINT(mirrored ? VK_LEFT : VK_RIGHT)) {
        auto* item = popup->GetSelItem();
        if (item && item->OpenPopupMenu(bar)) {
            if (auto* submenu = item->GetOpenPopup()) ::SendMessageW(submenu->m_hWnd, WM_KEYDOWN, VK_HOME, 0);
        } else if (parent) {
            ::SendMessageW(parent->m_hWnd, WM_KEYDOWN, nChar, 0);
        } else if (auto* toolbar = ParentToolBar(*popup)) {
            toolbar->NextMenu();
        }
        return;
    }
    const int highlighted = bar->m_iHighlighted;
    const BOOL handled = bar->OnKey(nChar);
    if (!IsAlive(popup, window)) return;
    if (bar->m_iHighlighted != highlighted && bar->m_iHighlighted >= 0) {
        MakeItemVisible(*popup, bar->m_iHighlighted);
        if (bar->m_bDropDownListMode) popup->OnChangeHot(bar->m_iHighlighted);
    }
    if (!handled) impl__Default_CWnd__IEAA_JXZ(popup);
}

// Symbol: ?OnMouseMove@CMFCPopupMenu@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnMouseMove_CMFCPopupMenu__IEAAXIVCPoint___Z(void* pThis, unsigned int, long long point) {
    auto* popup = Popup(pThis);
    if (!popup) return;
    const CPoint client(static_cast<DWORD>(point), static_cast<int>(point >> 32));
    if (popup->m_bTearOffTracking) {
        if (popup->m_rectTearOffCaption.PtInRect(client)) return;
        popup->m_bTearOffTracking = popup->m_bIsTearOffCaptionActive = FALSE;
        ::ReleaseCapture();
        popup->TearOff(client);   // The menu can be deleted now.
        return;
    }
    SetScrollMode(*popup, ScrollModeAt(*popup, client));
}
// Symbol: ?OnLButtonDown@CMFCPopupMenu@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonDown_CMFCPopupMenu__IEAAXIVCPoint___Z(void* pThis, unsigned int, long long point) {
    auto* popup = Popup(pThis);
    const CPoint client(static_cast<DWORD>(point), static_cast<int>(point >> 32));
    if (!popup || !popup->m_rectTearOffCaption.PtInRect(client)) return;
    popup->m_bTearOffTracking = popup->m_bIsTearOffCaptionActive = TRUE;
    ::SetCapture(popup->m_hWnd);
    ::RedrawWindow(popup->m_hWnd, popup->m_rectTearOffCaption, nullptr, RDW_INVALIDATE | RDW_UPDATENOW);
}
// Symbol: ?OnLButtonUp@CMFCPopupMenu@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonUp_CMFCPopupMenu__IEAAXIVCPoint___Z(void* pThis, unsigned int, long long) {
    auto* popup = Popup(pThis);
    if (!popup || !popup->m_bTearOffTracking) return;
    popup->m_bTearOffTracking = popup->m_bIsTearOffCaptionActive = FALSE;
    ::ReleaseCapture();
    ::RedrawWindow(popup->m_hWnd, popup->m_rectTearOffCaption, nullptr, RDW_INVALIDATE | RDW_UPDATENOW);
}
// Symbol: ?OnMouseWheel@CMFCPopupMenu@@IEAAHIFVCPoint@@@Z
extern "C" int MS_ABI impl__OnMouseWheel_CMFCPopupMenu__IEAAHIFVCPoint___Z(void* pThis, unsigned int, short zDelta, long long) {
    auto* popup = Popup(pThis);
    const auto* bar = popup ? BarOf(*popup) : nullptr;
    const int notches = zDelta / WHEEL_DELTA;
    for (int i = 0; bar && i < std::abs(notches); ++i) ScrollTo(*popup, bar->m_iOffset - (notches > 0 ? 1 : -1));
    return TRUE;
}
// Symbol: ?OnVScroll@CMFCPopupMenu@@IEAAXIIPEAVCScrollBar@@@Z
extern "C" void MS_ABI impl__OnVScroll_CMFCPopupMenu__IEAAXIIPEAVCScrollBar___Z(
    void* pThis, unsigned int nSBCode, unsigned int nPos, CScrollBar*) {
    auto* popup = Popup(pThis);
    const auto* bar = popup ? BarOf(*popup) : nullptr;
    if (!bar) return;
    SCROLLINFO info{sizeof(info), SIF_PAGE};
    if (popup->m_wndScrollBarVert.m_hWnd) ::GetScrollInfo(popup->m_wndScrollBarVert.m_hWnd, SB_CTL, &info);
    const int page = static_cast<int>(info.nPage);
    int offset = bar->m_iOffset;
    switch (nSBCode) {
    case SB_LINEUP: --offset; break;
    case SB_LINEDOWN: ++offset; break;
    case SB_PAGEUP: offset -= page; break;
    case SB_PAGEDOWN: offset += page; break;
    case SB_TOP: offset = 0; break;
    case SB_BOTTOM: offset = MaxScrollOffset(*bar); break;
    case SB_THUMBPOSITION:
    case SB_THUMBTRACK: offset = static_cast<int>(nPos); break;
    default: return;
    }
    ScrollTo(*popup, offset);
}

// Symbol: ?OnNcHitTest@CMFCPopupMenu@@IEAA_JVCPoint@@@Z
extern "C" __int64 MS_ABI impl__OnNcHitTest_CMFCPopupMenu__IEAA_JVCPoint___Z(void* pThis, long long point) {
    auto* popup = Popup(pThis);
    if (!popup) return HTNOWHERE;
    POINT client{static_cast<LONG>(static_cast<DWORD>(point)), static_cast<LONG>(point >> 32)};
    ::ScreenToClient(popup->m_hWnd, &client);
    const UINT grip = GripHitTest(*popup, CPoint(client));
    return grip != HTCLIENT ? grip : impl__Default_CWnd__IEAA_JXZ(popup);
}
// Symbol: ?OnNcLButtonDown@CMFCPopupMenu@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnNcLButtonDown_CMFCPopupMenu__IEAAXIVCPoint___Z(void* pThis, unsigned int nHitTest, long long) {
    auto* popup = Popup(pThis);
    if (!popup) return;
    const bool grip = nHitTest == HTBOTTOM || nHitTest == HTBOTTOMRIGHT || nHitTest == HTTOP || nHitTest == HTTOPRIGHT;
    if (!grip || !TrackResize(*popup)) impl__Default_CWnd__IEAA_JXZ(popup);
}
// Symbol: ?OnSetCursor@CMFCPopupMenu@@IEAAHPEAVCWnd@@II@Z
extern "C" int MS_ABI impl__OnSetCursor_CMFCPopupMenu__IEAAHPEAVCWnd__II_Z(
    void* pThis, CWnd* pWnd, unsigned int nHitTest, unsigned int message) {
    auto* popup = Popup(pThis);
    if (!popup) return FALSE;
    const wchar_t* cursor = nullptr;
    if (popup->m_bIsResizable && (nHitTest == HTBOTTOM || nHitTest == HTTOP)) cursor = IDC_SIZENS;
    // The right corner is the left one on the screen if the menu is mirrored.
    else if (popup->m_bIsResizable && (nHitTest == HTBOTTOMRIGHT || nHitTest == HTTOPRIGHT))
        cursor = (nHitTest == HTBOTTOMRIGHT) != IsMirrored(popup->m_hWnd) ? IDC_SIZENWSE : IDC_SIZENESW;
    if (!cursor) return impl__OnSetCursor_CFrameWnd__IEAAHPEAVCWnd__II_Z(popup, pWnd, nHitTest, message);
    ::SetCursor(::LoadCursorW(nullptr, cursor));
    return TRUE;
}

namespace {
const AFX_MSGMAP_ENTRY popupMenuEntries[] = {
    OPENMFC_EXPORTED_HANDLER(WM_CREATE, 0, 0, 0, AfxSig_is, impl__OnCreate_CMFCPopupMenu__IEAAHPEAUtagCREATESTRUCTW___Z)
    OPENMFC_EXPORTED_HANDLER(WM_SIZE, 0, 0, 0, AfxSig_v_u_ii, impl__OnSize_CMFCPopupMenu__IEAAXIHH_Z)
    OPENMFC_EXPORTED_HANDLER(WM_PAINT, 0, 0, 0, AfxSig_v_v_v, impl__OnPaint_CMFCPopupMenu__IEAAXXZ)
    OPENMFC_EXPORTED_HANDLER(WM_MOUSEACTIVATE, 0, 0, 0, AfxSig_i_W_uu, impl__OnMouseActivate_CMFCPopupMenu__IEAAHPEAVCWnd__II_Z)
    OPENMFC_EXPORTED_HANDLER(WM_DESTROY, 0, 0, 0, AfxSig_v_v_v, impl__OnDestroy_CMFCPopupMenu__IEAAXXZ)
    OPENMFC_EXPORTED_HANDLER(WM_KEYDOWN, 0, 0, 0, AfxSig_v_u_uu, impl__OnKeyDown_CMFCPopupMenu__IEAAXIII_Z)
    OPENMFC_EXPORTED_HANDLER(WM_ERASEBKGND, 0, 0, 0, AfxSig_b_D_v, impl__OnEraseBkgnd_CMFCPopupMenu__IEAAHPEAVCDC___Z)
    OPENMFC_EXPORTED_HANDLER(WM_TIMER, 0, 0, 0, AfxSig_v_up_v, impl__OnTimer_CMFCPopupMenu__IEAAX_K_Z)
    OPENMFC_EXPORTED_HANDLER(WM_MOUSEMOVE, 0, 0, 0, AfxSig_v_u_p, impl__OnMouseMove_CMFCPopupMenu__IEAAXIVCPoint___Z)
    OPENMFC_EXPORTED_HANDLER(WM_LBUTTONDOWN, 0, 0, 0, AfxSig_v_u_p, impl__OnLButtonDown_CMFCPopupMenu__IEAAXIVCPoint___Z)
    OPENMFC_EXPORTED_HANDLER(WM_LBUTTONUP, 0, 0, 0, AfxSig_v_u_p, impl__OnLButtonUp_CMFCPopupMenu__IEAAXIVCPoint___Z)
    OPENMFC_EXPORTED_HANDLER(WM_SHOWWINDOW, 0, 0, 0, AfxSig_v_u_u, impl__OnShowWindow_CMFCPopupMenu__IEAAXHI_Z)
    OPENMFC_EXPORTED_HANDLER(WM_SETCURSOR, 0, 0, 0, AfxSig_b_W_uu, impl__OnSetCursor_CMFCPopupMenu__IEAAHPEAVCWnd__II_Z)
    OPENMFC_EXPORTED_HANDLER(WM_VSCROLL, 0, 0, 0, AfxSig_vwwW, impl__OnVScroll_CMFCPopupMenu__IEAAXIIPEAVCScrollBar___Z)
    OPENMFC_EXPORTED_HANDLER(WM_MOUSEWHEEL, 0, 0, 0, AfxSig_bwsp, impl__OnMouseWheel_CMFCPopupMenu__IEAAHIFVCPoint___Z)
    OPENMFC_EXPORTED_HANDLER(WM_NCHITTEST, 0, 0, 0, AfxSig_l_p, impl__OnNcHitTest_CMFCPopupMenu__IEAA_JVCPoint___Z)
    OPENMFC_EXPORTED_HANDLER(WM_NCLBUTTONDOWN, 0, 0, 0, AfxSig_v_u_p, impl__OnNcLButtonDown_CMFCPopupMenu__IEAAXIVCPoint___Z)
    OPENMFC_EXPORTED_HANDLER(WM_ACTIVATEAPP, 0, 0, 0, AfxSig_vww, impl__OnActivateApp_CMFCPopupMenu__IEAAXHK_Z)
    OPENMFC_EXPORTED_HANDLER(WM_WINDOWPOSCHANGED, 0, 0, 0, AfxSig_v_v_WINDOWPOS, impl__OnWindowPosChanged_CMFCPopupMenu__IEAAXPEAUtagWINDOWPOS___Z)
    {0, 0, 0, 0, AfxSig_end, nullptr}
};
}
namespace openmfc::detail::mfc06msgmap {
const AFX_MSGMAP* AFXAPI gbm_CMFCPopupMenu();
extern const AFX_MSGMAP classCMFCPopupMenu_msgmap{gbm_CMFCPopupMenu, popupMenuEntries};
}
