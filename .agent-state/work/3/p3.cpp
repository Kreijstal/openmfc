#include "tt.h"
App app;
struct TestTabs : TTabs { using TTabs::m_nMaxVisiblePageButtons; int down = 0; };
int main() {
    Init(); Frame f; f.Create(nullptr, L"f", WS_POPUP | WS_VISIBLE, CRect(0, 0, 600, 500)); f.EnableDocking(CBRS_ALIGN_ANY);
    TTabs* nw = new TTabs; TR(nw->SetPageButtonTextAlign(TA_LEFT, TRUE)); P("%d\n", nw->m_nPageButtonTextAlign); delete nw;
    for (int m = 0; m < 2; ++m) {
        P("==== mode %d\n", m); BarTabs b; b.SetMode2003(m); TTabs* t = new TTabs; b.Create(L"S", &f, CRect(0, 0, 200, 400), 900, WS_CHILD | WS_VISIBLE); b.Swap(t); b.CWnd::SetWindowPos(0, 0, 0, 220, 420, SWP_NOZORDER | SWP_NOACTIVATE);
        CButton w[4]; for (int i = 0; i < 4; ++i) { wchar_t s[9]; wsprintf(s, L"W%d", i); w[i].Create(s, WS_CHILD, CRect(0,0,10,10), t, 300 + i); t->AddControl(&w[i], s, i, 1); }
        t->UpdateWindow(); TR(t->SetPageButtonTextAlign(TA_LEFT, FALSE)); TR(t->SetPageButtonTextAlign(TA_LEFT, TRUE)); TR(t->SetPageButtonTextAlign(TA_RIGHT, TRUE));
        for (int pr : {-1, 0, 2, 9}) for (int i = -3; i < 6; ++i) { t->m_iPressed = pr; t->m_iHighlighted = 3; P(" %d", t->TBASE::GetTabNumberToDetach(i)); } P("\n"); t->m_iPressed = t->m_iHighlighted = -1;
        t->SetVisiblePageButtons(3); TR(t->OnChangeTabs()); P(" vpb %d max %d\n", t->m_nVisiblePageButtons, t->m_nMaxVisiblePageButtons);
        t->SetVisiblePageButtons(2); t->RecalcLayout(); t->UpdateWindow();
        auto cap = [&] { CWnd* c = CWnd::GetCapture(); P(" capture %s track %d pressed %d hi %d ready %d act %d vpb %d focus %d hot %d,%d\n", c == t ? "tabs" : c ? "other" : "-", t->m_bIsTracking, t->m_iPressed, t->m_iHighlighted, t->m_bReadyToDetach, t->GetActiveTab(), t->m_nVisiblePageButtons, ::GetFocus() == t->m_hWnd, (int)t->m_ptHot.x, (int)t->m_ptHot.y); };
        CRect s = t->m_rectSplitter; CRect r1; t->GetTabRect(1, r1);
        std::vector<CPoint> pts{s.TopLeft(), s.BottomRight(), CPoint(s.right - 1, s.bottom - 1), CPoint(s.left - 1, s.top), CPoint(s.left, s.top - 1), r1.CenterPoint(), CPoint(0, 0)};
        for (CPoint p : pts) { P("point %d %d\n", (int)p.x, (int)p.y); CPoint q(p); t->ClientToScreen(&q); ::SetCursorPos(q.x, q.y);
            for (UINT h : {HTCLIENT, HTNOWHERE, HTERROR}) { ::SetCursor(::LoadCursor(0, IDC_WAIT)); int r = t->SendMessage(WM_SETCURSOR, (WPARAM)(h == HTERROR ? f.m_hWnd : t->m_hWnd), MAKELPARAM(h, WM_MOUSEMOVE)); HCURSOR c = ::GetCursor(); P(" r%d %s\n", r, c == ::LoadCursor(0, IDC_WAIT) ? "same" : c == ::LoadCursor(0, IDC_ARROW) ? "arrow" : c == ::LoadCursor(0, IDC_SIZENS) ? "sizens" : c == ::LoadCursor(0, IDC_HAND) ? "hand" : c ? "other" : "null"); }
            TR(t->SendMessage(WM_LBUTTONDOWN, MK_LBUTTON, MAKELPARAM(p.x, p.y))); cap(); TR(t->SendMessage(WM_CANCELMODE)); cap();
            TR(t->SendMessage(WM_LBUTTONDOWN, MK_LBUTTON, MAKELPARAM(p.x, p.y))); TR(t->SendMessage(WM_LBUTTONDOWN, MK_LBUTTON, MAKELPARAM(p.x, p.y))); cap(); TR(t->SendMessage(WM_LBUTTONUP, 0, MAKELPARAM(p.x, p.y))); cap(); TR(t->SendMessage(WM_LBUTTONUP, 0, MAKELPARAM(p.x, p.y))); cap(); TR(t->SendMessage(WM_CANCELMODE)); 
            t->SetActiveTab(0); }
        t->SendMessage(WM_LBUTTONDOWN, MK_LBUTTON, MAKELPARAM(s.left, s.top)); ::ReleaseCapture(); cap(); TR(t->SendMessage(WM_CANCELMODE)); cap();
        t->m_bIsTracking = 1; f.SetCapture(); TR(t->SendMessage(WM_LBUTTONUP)); cap(); t->m_bIsTracking = 1; f.SetCapture(); TR(t->SendMessage(WM_CANCELMODE)); cap(); ::ReleaseCapture();
        b.DestroyWindow();
    }
    CMFCOutlookBarTabCtrl* n = nullptr; DONE;
}
