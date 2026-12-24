#define LOGL 0
#include "logged.h"
void Fill(Fx& x) { x.m->AddPane(x.a); x.m->InsertPane(x.b, x.a, CBRS_ALIGN_LEFT); x.m->InsertPane(x.c, x.a, CBRS_ALIGN_BOTTOM); }
struct MF : CMultiPaneFrameWnd { using CMultiPaneFrameWnd::m_barContainerManager; };
void Lst(const char* t, CObList& a) { P("%s", t); for (POSITION p = a.GetHeadPosition(); p;) P(" %s", N(a.GetNext(p))); P("\n"); }
void Run() {
    F = new Frame; F->EnableDocking(CBRS_ALIGN_ANY); F->ShowWindow(SW_SHOW); Flush();
    { Fx x = New("hidden panes in lists"); Fill(x); CSize z; x.m->GetMinSize(z); P("min %d %d count %d\n", z.cx, z.cy, x.m->GetPaneCount()); for (Pane* p : {x.a, x.b, x.c}) { p->GetMinSize(z); P(" pane %d %d\n", z.cx, z.cy); }
      x.c->CWnd::ShowWindow(SW_HIDE); CObList l, s; x.m->AddPanesToList(&l, &s); Lst("c hidden:", l); P("sliders %d\n", (int)s.GetCount()); l.RemoveAll(); x.a->CWnd::ShowWindow(SW_HIDE); x.b->CWnd::ShowWindow(SW_HIDE); x.m->AddPanesToList(&l, &s); Lst("all hidden:", l);
      x.b->CWnd::ShowWindow(SW_SHOW); P("grip %d %d %d\n", x.a->HasGripper(), x.b->HasGripper(), x.c->HasGripper()); g_log = 1; x.m->EnableGrippers(FALSE); P("grip %d %d %d\n", x.a->HasGripper(), x.b->HasGripper(), x.c->HasGripper()); x.m->EnableGrippers(TRUE); g_log = 0; P("grip %d %d %d\n", x.a->HasGripper(), x.b->HasGripper(), x.c->HasGripper()); x.m->GetMinSize(z); P("min, a c hidden %d %d count %d\n", z.cx, z.cy, x.m->GetPaneCount()); }
    Pane* p[4]; const char* nm[] = {"a", "b", "c", "d"}; for (int i = 0; i < 4; i++) { p[i] = Mk(nm[i], F, 200 + i, CRect(0, 0, 140, 150)); p[i]->EnableDocking(CBRS_ALIGN_ANY); }
    p[0]->FloatPane(CRect(400, 100, 700, 350), DM_SHOW); auto mf = (MF*)p[0]->GetParentMiniFrame(); Man* m = (Man*)&mf->m_barContainerManager; CSize z; m->GetMinSize(z); P("mini count %d frame %d min %d %d\n", m->GetPaneCount(), mf->GetPaneCount(), z.cx, z.cy);
    CDockablePane* tw = p[1]->AttachToTabWnd(p[0], DM_SHOW, TRUE, nullptr); g_names[tw] = "tab"; Flush(); m->GetMinSize(z); P("tabbed %d count %d frame %d min %d %d\n", tw != 0, m->GetPaneCount(), mf->GetPaneCount(), z.cx, z.cy);
    CRect w; mf->GetWindowRect(w); int tabs = 0, caps = 0, panes = 0; for (int y = w.top; y < w.bottom; y += 4) for (int x = w.left; x < w.right; x += 8) for (int s : {0, 5}) for (int e : {0, 1}) { BOOL t = 0, c = 0; auto q = m->PaneFromPoint(CPoint(x, y), s, e, t, c); tabs += t != 0; caps += c != 0; panes += q != 0; if (q && q != p[0]->GetParentTabbedPane() && q != tw) P("other %s\n", N(q)); } P("found tabs %d caps %d panes %d\n", tabs > 0, caps > 0, panes > 0);
    m->EnableGrippers(FALSE); m->EnableGrippers(TRUE);
    struct DF : CMultiPaneFrameWnd { using CMultiPaneFrameWnd::m_barContainerManager; void PostNcDestroy() override {} }; DF& df = *new DF; P("create %d\n", df.Create(L"x", WS_POPUP | WS_VISIBLE, CRect(300, 300, 600, 600), F)); df.AddPane(p[2]); P("derived frame count %d list %d vis %d first %s\n", df.GetPaneCount(), df.m_barContainerManager.GetPaneCount(), df.GetVisiblePaneCount(), N(df.GetPane()));
}
