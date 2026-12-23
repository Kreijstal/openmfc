#include "tt.h"
App app;
int main() {
    Init();
    Frame f; f.Create(nullptr, L"f", WS_POPUP | WS_VISIBLE, CRect(0, 0, 600, 500));
    f.EnableDocking(CBRS_ALIGN_ANY);
    for (int a : {1, 0, 7, -1, 0}) { TBASE::EnableAnimation(a); P("anim %d\n", CMFCOutlookBarTabCtrl::IsAnimation()); }
    for (int m = 0; m < 3; ++m) {
        P("==== mode %d\n", m);
        BarTabs b; b.SetMode2003(m == 1); TTabs* t = new TTabs; CWnd plain;
        P(" mode before create %d\n", t->IsMode2003());
        if (m < 2) { b.Create(L"S", &f, CRect(0, 0, 200, 400), 900, WS_CHILD | WS_VISIBLE); b.Swap(t); b.CWnd::SetWindowPos(0, 0, 0, 220, 420, SWP_NOZORDER | SWP_NOACTIVATE);  }
        else { plain.Create(AfxRegisterWndClass(0), L"p", WS_CHILD | WS_VISIBLE, CRect(0,0,220,420), &f, 77); TR(t->Create(CRect(0, 0, 200, 400), &plain, 5)); }
        P(" mode %d\n", t->IsMode2003()); DumpTabs(t);
        CButton w[4]; for (int i = 0; i < 4; ++i) { wchar_t s[9]; wsprintf(s, L"W%d", i); w[i].Create(s, WS_CHILD, CRect(0,0,10,10), t, 300 + i); TR(t->AddControl(&w[i], s, i, i != 1)); }
        DumpTabs(t);
        for (int i = -2; i < 6; ++i) { TR(P(" det %d = %d\n", i, t->TBASE::IsTabDetachable(i))); TR(P(" num %d = %d\n", i, t->TBASE::GetTabNumberToDetach(i))); }
        for (int v = -2; v < 7; ++v) for (int mx : {0, 2, 4}) { int ov = t->m_nVisiblePageButtons, om = t->m_nMaxVisiblePageButtons; t->m_nVisiblePageButtons = v; t->m_nMaxVisiblePageButtons = mx; trace = v == 1 && mx == 2; int mo = t->TBASE::CanShowMorePageButtons(), fe = t->TBASE::CanShowFewerPageButtons(); trace = false; P(" v%d m%d more %d fewer %d\n", v, mx, mo, fe); t->m_nVisiblePageButtons = ov; t->m_nMaxVisiblePageButtons = om; }
        t->UpdateWindow();
        for (UINT al : {TA_LEFT, TA_CENTER, TA_RIGHT, 99}) { t->ValidateRect(0); t->SetPageButtonTextAlign(al, FALSE); P(" align %d", t->m_nPageButtonTextAlign); Upd(*t); t->SetPageButtonTextAlign(al, TRUE); P(" align %d", t->m_nPageButtonTextAlign); Upd(*t); }
        t->SetPageButtonTextAlign(TA_CENTER);
        P("erase %d %d\n", t->OnEraseBkgnd(0), (int)t->SendMessage(WM_ERASEBKGND));
        TR(t->TBASE::OnChangeTabs()); DumpTabs(t);
        for (int id = 0xf1ff; id <= 0xf20b; ++id) { P("cmd %x\n", id); TR(t->OnToolbarCommand(id)); P(" vpb %d act %d\n", t->m_nVisiblePageButtons, t->GetActiveTab()); }
        for (int id = 0xf1ff; id <= 0xf20b; ++id) { P("wm_command %x\n", id); TR(P("=%d\n", (int)t->SendMessage(WM_COMMAND, id))); P(" vpb %d act %d\n", t->m_nVisiblePageButtons, t->GetActiveTab()); }
        t->SetVisiblePageButtons(3); t->RecalcLayout(); t->UpdateWindow(); DumpTabs(t);
        CRect s = t->m_rectSplitter; CPoint mid = s.CenterPoint();
        auto cap = [&] { CWnd* c = CWnd::GetCapture(); P(" capture %s track %d pressed %d hi %d ready %d act %d vpb %d", c == t ? "tabs" : c ? "other" : "-", t->m_bIsTracking, t->m_iPressed, t->m_iHighlighted, t->m_bReadyToDetach, t->GetActiveTab(), t->m_nVisiblePageButtons); Upd(*t); };
        auto cur = [&](CPoint p) { t->ClientToScreen(&p); ::SetCursorPos(p.x, p.y); };
        CRect r0; t->GetTabRect(0, r0); CRect r2; t->GetTabRect(2, r2);
        std::vector<CPoint> pts{mid, r0.CenterPoint(), r2.CenterPoint(), CPoint(100, 200), CPoint(5, 5), CPoint(-5, -5)};
        for (CPoint p : pts) { P("point %d %d\n", (int)p.x, (int)p.y); cur(p); ::SetCursor(::LoadCursor(0, IDC_WAIT)); TR(P("setcursor=%d\n", t->OnSetCursor(t, HTCLIENT, WM_MOUSEMOVE))); HCURSOR c = ::GetCursor(); P(" cur %s\n", c == ::LoadCursor(0, IDC_WAIT) ? "same" : c == ::LoadCursor(0, IDC_ARROW) ? "arrow" : c == ::LoadCursor(0, IDC_SIZENS) ? "sizens" : c == ::LoadCursor(0, IDC_HAND) ? "hand" : c == GetGlobalData()->GetHandCursor() ? "ghand" : c == GetGlobalData()->m_hcurStretchVert ? "stretch" : c ? "other" : "null");
            cap(); TR(t->OnLButtonDown(MK_LBUTTON, p)); cap(); TR(t->OnMouseMove(MK_LBUTTON, p + CPoint(0, 1))); cap(); TR(t->OnMouseMove(MK_LBUTTON, p + CPoint(0, 45))); cap(); TR(t->OnMouseMove(MK_LBUTTON, p + CPoint(0, -30))); cap(); TR(t->OnLButtonUp(0, p)); cap();
            cur(p); TR(t->OnLButtonDown(MK_LBUTTON, p)); cap(); TR(t->OnCancelMode()); cap(); ::ReleaseCapture(); t->SetVisiblePageButtons(3); t->RecalcLayout(); t->SetActiveTab(0); t->UpdateWindow(); }
        DumpTabs(t);
        if (m < 2) { b.DestroyWindow(); } else { t->DestroyWindow(); plain.DestroyWindow(); }
    }
    DONE;
}
