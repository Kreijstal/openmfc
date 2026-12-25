#pragma once
// What a frame puts aside while it shows a print preview (afxext.h).
#include "openmfc/afxwin.h"

class CPrintPreviewState {
public:
    UINT nIDMainPane;          // child window to hide
    HMENU hMenu;               // menu of the frame
    DWORD dwStates;            // one bit for each standard control bar that is visible
    CView* pViewActiveOld;     // view that becomes active again
    BOOL (CALLBACK* lpfnCloseProc)(CFrameWnd* frame);
    HACCEL hAccelTable;        // accelerators of the frame

    CPrintPreviewState();
};
static_assert(sizeof(CPrintPreviewState) == 48);
