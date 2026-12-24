#pragma once

#include "openmfc/afxmfc.h"

namespace openmfc::detail {

// The data members of CPaneFrameWnd in the order of the public header. Its
// inline functions and derived classes use them, so they are the only state of
// a frame. The class in openmfc/afxmfc.h reserves the space behind CWnd.
struct PaneFrameMembers {
    bool m_bBlockMove = false;

    BOOL m_bActive = FALSE;
    BOOL m_bIsMoving = FALSE;
    BOOL m_bEnablePreDockState = FALSE;
    BOOL m_bRolledUp = FALSE;
    BOOL m_bPinned = FALSE;
    BOOL m_bNoDelayedDestroy = FALSE;
    BOOL m_bHostsToolbar = TRUE;    // until another pane comes in
    BOOL m_bDelayShow = FALSE;
    bool m_bTabDragRectDisplayed = false;
    bool m_bCaptured = false;       // a drag is under way

    int m_nHeightBeforeRollUp = 0;
    UINT m_nCaptionHeight = 0;
    UINT m_nHit = 0;                // pressed button
    UINT m_nHot = 0;                // button under the mouse
    UINT m_nDockTimerID = 0;
    UINT m_nRollTimerID = 0;
    UINT m_nRestoredEmbeddedBarID = 0;

    DWORD m_dwCaptionButtons = 0;

    HWND m_hParentWnd = nullptr;
    HWND m_hWndToDestroyOnRelease = nullptr;
    HWND m_hLastFocusWnd = nullptr;
    HWND m_hEmbeddedBar = nullptr;

    RECT m_rectRecentFloatingRect{0, 0, 100, 100};
    SIZE m_sizeMinSize{};
    RECT m_rectRedraw{};            // limits the next painting of the caption
    POINT m_ptHot{-1, -1};
    CObList m_lstCaptionButtons;    // owns CMFCCaptionButton objects, the last one is at the right
    CToolTipCtrl* m_pToolTip = nullptr;
    CDockablePane* m_pPreDockBar = nullptr;
    CMFCDragFrameImpl m_dragFrameImpl;
    CDockingManager* m_pDockManager = nullptr;

    AFX_PREDOCK_STATE m_preDockStateCurr{};
};
static_assert(sizeof(CWnd) + sizeof(PaneFrameMembers) == sizeof(CPaneFrameWnd));

inline PaneFrameMembers& MembersOf(CPaneFrameWnd& frame) {
    return *reinterpret_cast<PaneFrameMembers*>(reinterpret_cast<BYTE*>(&frame) + sizeof(CWnd));
}
inline const PaneFrameMembers& MembersOf(const CPaneFrameWnd& frame) { return MembersOf(const_cast<CPaneFrameWnd&>(frame)); }

// The message map of CPaneFrameWnd, defined next to its handlers.
extern const AFX_MSGMAP_ENTRY paneFrameMessages[];

}  // namespace openmfc::detail
