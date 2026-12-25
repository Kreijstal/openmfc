#pragma once
#include "openmfc/afxwin.h"

// What a frame remembers during print preview, as in the public headers.
class CPrintPreviewState {
public:
    UINT nIDMainPane;
    HMENU hMenu;
    DWORD dwStates;   // the visible control bars, one bit each
    CView* pViewActiveOld;
    BOOL (CALLBACK* lpfnCloseProc)(CFrameWnd* frame);
    HACCEL hAccelTable;
};
