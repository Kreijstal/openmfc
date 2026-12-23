#include "ob.h"
// Model of the missing tab control functions, on top of Microsoft's class.
struct MTabs : Tabs {
    BOOL IsMode2003() const { auto* bar = DYNAMIC_DOWNCAST(CMFCOutlookBar, GetParent()); return bar && bar->IsMode2003(); }
    BOOL IsTabDetachable(int i) const override { return !IsMode2003() && CMFCBaseTabCtrl::IsTabDetachable(i); }
    int GetTabNumberToDetach(int i) const override { return i == -1 ? m_iPressed : i; }
    BOOL CanShowMorePageButtons() const override { return m_nVisiblePageButtons < m_nMaxVisiblePageButtons; }
    BOOL CanShowFewerPageButtons() const override { return m_nVisiblePageButtons > 0; }
    void OnChangeTabs() override { m_nVisiblePageButtons = -1; }
    void SetPageButtonTextAlign(UINT a, BOOL redraw = TRUE) { m_nPageButtonTextAlign = a; if (redraw && GetSafeHwnd()) RedrawWindow(); }
    static void EnableAnimation(BOOL b) { m_bEnableAnimation = b; }
    void OnToolbarCommand(UINT id) {
        switch (id) { case 0xf200: OnShowMorePageButtons(); break; case 0xf201: OnShowFewerPageButtons(); break; case 0xf202: OnShowOptions(); break; }
    }
    BOOL OnEraseBkgnd(CDC*) { return TRUE; }
    void OnLButtonDown(UINT f, CPoint p) { if (m_rectSplitter.PtInRect(p)) { m_bIsTracking = TRUE; SetCapture(); return; } CMFCBaseTabCtrl::OnLButtonDown(f, p); }
    void OnLButtonUp(UINT f, CPoint p) { if (m_bIsTracking) { ReleaseCapture(); m_bIsTracking = FALSE; } CMFCBaseTabCtrl::OnLButtonUp(f, p); }
    void OnCancelMode() { CMFCBaseTabCtrl::OnCancelMode(); if (m_bIsTracking) { ReleaseCapture(); m_bIsTracking = FALSE; } }
    BOOL OnSetCursor(CWnd* w, UINT h, UINT m) {
        CPoint p; ::GetCursorPos(&p); ScreenToClient(&p);
        if (m_rectSplitter.PtInRect(p)) { ::SetCursor(::LoadCursor(0, IDC_SIZENS)); return TRUE; }
        if (GetTabFromPoint(p) >= 0) { ::SetCursor(GetGlobalData()->GetHandCursor()); return TRUE; }
        return CMFCBaseTabCtrl::OnSetCursor(w, h, m);
    }
    DECLARE_MESSAGE_MAP()
};
BEGIN_MESSAGE_MAP(MTabs, Tabs)
    ON_WM_ERASEBKGND() ON_WM_LBUTTONDOWN() ON_WM_LBUTTONUP() ON_WM_CANCELMODE() ON_WM_SETCURSOR() ON_COMMAND_RANGE(0xf200, 0xf20a, &MTabs::OnToolbarCommand)
END_MESSAGE_MAP()
