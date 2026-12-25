#pragma once

#include "openmfc/afxole.h"

namespace openmfc::detail::dock {
// The members of CDockContext, see afxpriv.h.
struct DockContext {
    const void* vfptr;
    POINT m_ptLast;            // of the mouse
    RECT m_rectLast;           // the outline on the screen
    SIZE m_sizeLast;
    BOOL m_bDitherLast;
    RECT m_rectDragHorz;
    RECT m_rectDragVert;
    RECT m_rectFrameDragHorz;
    RECT m_rectFrameDragVert;
    CControlBar* m_pBar;
    CFrameWnd* m_pDockSite;
    DWORD m_dwDockStyle;       // where the bar can dock
    DWORD m_dwOverDockStyle;   // where the outline is, 0 for a floating bar
    DWORD m_dwStyle;           // where the bar was
    BOOL m_bFlip;              // Shift is down
    BOOL m_bForceFrame;        // Ctrl is down
    CDC* m_pDC;
    BOOL m_bDragging;
    int m_nHitTest;
    UINT m_uMRUDockID;
    RECT m_rectMRUDockPos;
    DWORD m_dwMRUFloatStyle;
    POINT m_ptMRUFloatPos;
};

// Ends a drag whose context is destroyed.
void ContextIsGoing(DockContext& context);
}
