#define LOGL 0
#include "logged.h"
struct MF : CMultiPaneFrameWnd { using CMultiPaneFrameWnd::m_barContainerManager; void PostNcDestroy() override {} };
void Fill(Fx& x) { int l = g_log; g_log = 0; x.m->AddPane(x.a); x.m->InsertPane(x.b, x.a, CBRS_ALIGN_LEFT); x.m->InsertPane(x.c, x.a, CBRS_ALIGN_BOTTOM); int i = 0; for (POSITION p = x.m->m_lstSliders.GetHeadPosition(); p;) { auto s = x.m->m_lstSliders.GetNext(p); g_names[s] = i++ ? "s2" : "s1"; } g_log = l; }
void Bars(Pane* p) { for (int k = 0; k < 2; k++) { auto& l = p->m_recentDockInfo.GetRecentListOfPanes(k); P("%s", k ? " slider:" : "mini:"); for (POSITION q = l.GetHeadPosition(); q;) P(" %s", N(CWnd::FromHandlePermanent(l.GetNext(q)))); } P("\n"); }
void Map(Man* m, CPoint o, CRect area, CSize step) { for (int y = area.top; y < area.bottom; y += step.cy) { std::string s, s2; for (int x = area.left; x < area.right; x += step.cx) { CDockablePane* t = 0; BOOL r = m->CheckForMiniFrameAndCaption(o + CPoint(x, y), &t); s += r ? (t ? toupper(N(t)[0]) : '!') : (t ? N(t)[0] : '.'); BOOL tab = 0, cap = 0; auto q = m->PaneFromPoint(o + CPoint(x, y), 0, TRUE, tab, cap); char ch = q ? N(q)[0] : '.'; if (cap) ch = toupper(ch); if (tab) ch = '#'; s2 += ch; } P("%4d %s  %s\n", y, s.c_str(), s2.c_str()); } }
void Run() {
    F = new Frame; F->EnableDocking(CBRS_ALIGN_ANY); F->ShowWindow(SW_SHOW); Flush();
    { Fx x = New("limit"); Fill(x); auto s = (Div*)x.m->m_lstSliders.GetHead(); HDWP h = 0; x.a->useMin = x.b->useMin = x.c->useMin = true; for (int w : {60, 89, 90, 91, 92, 95, 96, 97, 98, 99}) { x.b->min.cx = 5; x.a->min.cx = 100 + w - 5 - 4; P("w%d %d ", w, x.m->OnPaneDividerMove(s, 0, 0, h)); } P("\n"); x.a->min.cx = 1; for (int t : {190, 195, 196, 197, 199, 200, 201, 300}) { x.a->min.cy = t; x.c->min.cy = 100; P("h%d %d ", t, x.m->OnPaneDividerMove(s, 0, 0, h)); } P("\n"); }
    { Fx x = New("bars slider"); Fill(x); x.m->RemovePaneFromPaneContainer(x.a); Bars(x.a); }
    { MF& mf = *new MF; mf.Create(L"x", WS_POPUP | WS_VISIBLE, CRect(300, 300, 600, 600), F); g_names[&mf] = "mf"; Fx x = New("bars mini", false, &mf); Fill(x); x.m->RemovePaneFromPaneContainer(x.a); Bars(x.a); }
    { MF& mf = *new MF; mf.Create(L"x", WS_POPUP | WS_VISIBLE, CRect(300, 300, 600, 600), F); g_names[&mf] = "mf"; Fx x = New("bars mini, with def", true, &mf); Fill(x); x.m->RemovePaneFromPaneContainer(x.a); Bars(x.a); }
    Pane* p[8]; const char* nm[] = {"a", "b", "c", "d", "e", "f", "g", "h"}; for (int i = 0; i < 8; i++) { p[i] = Mk(nm[i], F, 200 + i, CRect(0, 0, 120 + 10 * i, 150)); p[i]->EnableDocking(CBRS_ALIGN_ANY); }
    auto [a, b, c, d, e, f, g, h] = p;
    e->FloatPane(CRect(500, 100, 700, 250), DM_SHOW); auto mf = (MF*)e->GetParentMiniFrame(); Flush(); CRect w; mf->GetWindowRect(w); P("wnd %s client %s\n", R(w).c_str(), WR(e).c_str()); Man* m = (Man*)&mf->m_barContainerManager; Map(m, w.TopLeft(), CRect(-8, -6, 210, 60), CSize(8, 4));
    f->FloatPane(CRect(200, 400, 400, 600), DM_SHOW); P("%d\n", m->AddPaneContainerManager(e, CBRS_ALIGN_RIGHT, *(Man*)&((MF*)f->GetParentMiniFrame())->m_barContainerManager, TRUE)); Flush(); Map(m, w.TopLeft(), CRect(-8, -6, 210, 60), CSize(8, 4));
    CDockablePane* tw = g->AttachToTabWnd(f, DM_SHOW, TRUE, nullptr); g_names[tw] = "tab"; Flush(); Tree("t", m); Map(m, w.TopLeft(), CRect(-8, -6, 210, 160), CSize(8, 5));
    f->FloatPane(CRect(200, 400, 400, 600), DM_SHOW); g->AttachToTabWnd(f, DM_SHOW, TRUE, nullptr); 
}
