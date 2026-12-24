#include "logged.h"
void Fill(Fx& x) { int l = g_log; g_log = 0; x.m->AddPane(x.a); x.m->InsertPane(x.b, x.a, CBRS_ALIGN_LEFT); x.m->InsertPane(x.c, x.a, CBRS_ALIGN_BOTTOM); int i = 0; for (POSITION p = x.m->m_lstSliders.GetHeadPosition(); p;) { auto s = x.m->m_lstSliders.GetNext(p); g_names[s] = i++ ? "s2" : "s1"; } g_log = l; }
void Run() {
    F = new Frame; F->ShowWindow(SW_SHOW); CPaneDivider::m_pSliderRTC = RUNTIME_CLASS(Div);
    { Fx x = New("SetDefault", true); Fill(x); auto s = (Div*)x.m->m_lstSliders.GetHead(); x.a->SetDefaultPaneDivider(s->m_hWnd); Defs(x); x.m->SetDefaultPaneDividerForPanes(x.def); Defs(x); x.m->SetDefaultPaneDividerForPanes(s); Defs(x); P("%d %d\n", s->IsDefault(), x.def->IsDefault());
      g_log = 4; x.m->SetDefaultPaneDividerForPanes(x.def); Defs(x); g_log = 1; }
    { Fx x = New("SetDefault docked", true); F->EnableDocking(CBRS_ALIGN_ANY); Fill(x); x.m->SetDefaultPaneDividerForPanes(x.def); Defs(x); }
    { Fx x = New("two", true), y = New("two", true, F, "n"); Fill(x); g_log = 1; g_names[y.def] = "ydef"; x.m->SetDefaultPaneDividerForPanes(y.def); Defs(x); P("m %s\n", N(x.m->m_pDefaultSlider)); }
    // points
    { Fx x = New("points", true); Fill(x); x.m->InsertPane(x.d, x.c, CBRS_ALIGN_RIGHT); Tree("t", x.m); g_log = 4; CRect o; F->GetClientRect(o); F->ClientToScreen(o);
      for (CPoint q : {CPoint(50, 50), CPoint(102, 50), CPoint(150, 50), CPoint(150, 198), CPoint(120, 250), CPoint(180, 250), CPoint(300, 300), CPoint(202, 100), CPoint(-3, 100), CPoint(50, 5)}) for (int sens : {0, 5}) for (int ex = 0; ex < 2; ex++) {
          BOOL tab = 7, cap = 7; CDockablePane* r = x.m->PaneFromPoint(o.TopLeft() + q, sens, ex, tab, cap); P("== (%d,%d) s%d e%d -> %s %d %d\n", q.x, q.y, sens, ex, N(r), tab, cap); }
      for (CPoint q : {CPoint(50, 50), CPoint(102, 50), CPoint(150, 5)}) { CPane* p = (CPane*)-1; POSITION pos = (POSITION)-1; UINT u = x.m->FindPane(q, &p, pos); P("FindPane %d,%d -> %x %s pos %s\n", q.x, q.y, u, p == (CPane*)-1 ? "unset" : N(p), pos == (POSITION)-1 ? "unset" : pos ? N(x.m->m_lstControlBars.GetAt(pos)) : "null");
        u = x.m->FindPane(o.TopLeft() + q, &p, pos); P("FindPane scr -> %x %s pos %s\n", u, p == (CPane*)-1 ? "unset" : N(p), pos == (POSITION)-1 ? "unset" : pos ? N(x.m->m_lstControlBars.GetAt(pos)) : "null"); }
      for (CRect q : {CRect(10, 10, 20, 20), CRect(60, 10, 160, 20), CRect(110, 100, 190, 220), CRect(500, 500, 510, 510), CRect(0, 0, 100, 300)}) for (int scr = 0; scr < 2; scr++) { CPane* p = (CPane*)-1; POSITION pos = (POSITION)-1; CRect z = q; if (scr) z.OffsetRect(o.TopLeft()); UINT u = x.m->FindPane(z, &p, pos); P("FindPane %s %d -> %x %s pos %s\n", R(q).c_str(), scr, u, p == (CPane*)-1 ? "unset" : N(p), pos == (POSITION)-1 ? "unset" : pos ? N(x.m->m_lstControlBars.GetAt(pos)) : "null"); }
      for (int hit : {99, (int)HTCAPTION, (int)HTNOWHERE, (int)HTCLIENT, (int)AFX_HTCLOSE}) { x.a->hit = hit; CDockablePane* t = (CDockablePane*)-1; BOOL r = x.m->CheckForMiniFrameAndCaption(o.TopLeft() + CPoint(150, 50), &t); P("mini hit %d -> %d %s\n", hit, r, t == (CDockablePane*)-1 ? "unset" : N(t)); BOOL tab = 7, cap = 7; CDockablePane* q = x.m->PaneFromPoint(o.TopLeft() + CPoint(150, 50), 5, FALSE, tab, cap); P("pfp %s %d %d\n", N(q), tab, cap); }
      { CDockablePane* t = (CDockablePane*)-1; BOOL r = x.m->CheckForMiniFrameAndCaption(o.TopLeft() + CPoint(150, 5), &t);  P("mini cap -> %d %s\n", r, t == (CDockablePane*)-1 ? "unset" : N(t)); r = x.m->CheckForMiniFrameAndCaption(CPoint(3000, 5), &t);  P("mini out -> %d %s\n", r, t == (CDockablePane*)-1 ? "unset" : N(t)); }
      x.a->CWnd::ShowWindow(SW_HIDE); { BOOL tab = 7, cap = 7; P("hidden: %s\n", N(x.m->PaneFromPoint(o.TopLeft() + CPoint(150, 50), 5, FALSE, tab, cap))); }
    }
}
