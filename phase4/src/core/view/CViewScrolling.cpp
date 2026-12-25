// Scroll bars of a view. Views in a splitter window can share its scroll bars.
#define OPENMFC_APPCORE_IMPL
#include "detail/WindowMessageSupport.h"
#include "openmfc/afxole.h"

CScrollBar* CView::GetScrollBarCtrl(int axis) const {
    if (GetStyle() & (axis == SB_HORZ ? WS_HSCROLL : WS_VSCROLL)) return nullptr;
    CSplitterWnd* splitter = GetParentSplitter(this, TRUE);
    if (!splitter) return nullptr;
    // The identifier of a pane is made of its row and column; there are 16 of each.
    constexpr UINT firstPane = 0xe900, firstHorizontal = 0xea00, firstVertical = 0xea10;   // AFX_IDW_PANE_FIRST, AFX_IDW_HSCROLL_FIRST, AFX_IDW_VSCROLL_FIRST
    const UINT pane = static_cast<UINT>(::GetDlgCtrlID(m_hWnd)) - firstPane;
    if (pane > 0xff) return nullptr;
    const UINT scrollId = axis == SB_HORZ ? firstHorizontal + pane % 16 : firstVertical + pane / 16;
    return static_cast<CScrollBar*>(splitter->GetDlgItem(static_cast<int>(scrollId)));
}
// Symbol: ?GetScrollBarCtrl@CView@@UEBAPEAVCScrollBar@@H@Z
extern "C" CScrollBar* MS_ABI impl__GetScrollBarCtrl_CView__UEBAPEAVCScrollBar__H_Z(const CView* self, int axis) { return self->CView::GetScrollBarCtrl(axis); }

// Only views that scroll override these.
BOOL CView::OnScroll(UINT,UINT,BOOL) { return FALSE; }
BOOL CView::OnScrollBy(CSize,BOOL) {return FALSE;}
// Symbol: ?OnScroll@CView@@UEAAHIIH@Z
extern "C" BOOL MS_ABI impl__OnScroll_CView__UEAAHIIH_Z(CView*,UINT,UINT,BOOL) {return FALSE;}
// Symbol: ?OnScrollBy@CView@@UEAAHVCSize@@H@Z
extern "C" BOOL MS_ABI impl__OnScrollBy_CView__UEAAHVCSize__H_Z(CView*,CSize,BOOL) {return FALSE;}
