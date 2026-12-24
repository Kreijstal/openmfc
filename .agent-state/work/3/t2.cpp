#include "logged.h"
void Run() {
    Frame& f = *new Frame; g_site = &f; f.ShowWindow(SW_SHOW);
    LM m; g_names[&m] = "m"; g_log = 2; m.Create(&f, nullptr, RUNTIME_CLASS(LC));
    Pane* a = Mk("a", &f, 101, CRect(0, 0, 200, 300)); Pane* b = Mk("b", &f, 102, CRect(10, 20, 160, 220)); Pane* c = Mk("c", &f, 103, CRect(0, 0, 100, 100)); Pane* d = Mk("d", &f, 104, CRect(0, 0, 80, 90)); Pane* e = Mk("e", &f, 105, CRect(0, 0, 80, 90));
    P("= AddPane a\n"); m.AddPane(a); P("= AddPane a again\n"); m.AddPane(a); Tree("a", &m);
    P("= ins b right\n"); m.InsertPane(b, a, CBRS_ALIGN_RIGHT); Tree("b", &m);
    P("= AddPane c\n"); m.AddPane(c); Tree("c added", &m);
    P("= AddPane e\n"); m.AddPane(e); Tree("e added", &m);
    P("= ins c top with rect\n"); { CRect r(5, 5, 60, 70); P("r %d\n", m.InsertPane(c, b, CBRS_ALIGN_TOP, r)); } Tree("c", &m);
    P("= ins into missing target\n"); P("r %d\n", m.InsertPane(d, d, CBRS_ALIGN_TOP)); Tree("d", &m);
    P("= queries\n"); CRect r; CSize s; m.GetWindowRect(r); m.GetAvailableSpace(r); m.GetMinSize(s); P("nc %d rc %d vc %d first %s fv %s root %d att %d empty %d\n", m.GetNodeCount(), m.GetTotalRefCount(), m.GetVisiblePaneCount(), N(m.GetFirstPane()), N(m.GetFirstVisiblePane()), m.IsRootPaneContainerVisible(), m.CanBeAttached(), m.IsEmpty());
    P("dyn %d flt %d\n", m.DoesAllowDynInsertBefore(), m.DoesContainFloatingPane());
    P("= resize\n"); HDWP h = 0; m.ResizePaneContainers(CRect(0, 0, 400, 400), h); Tree("resized", &m);
    P("= resize h\n"); h = BeginDeferWindowPos(10); m.ResizePaneContainers(CRect(10, 10, 300, 300), h); EndDeferWindowPos(h); Tree("resized", &m);
    for (UINT side : {CBRS_ALIGN_LEFT, CBRS_ALIGN_TOP, CBRS_ALIGN_RIGHT, CBRS_ALIGN_BOTTOM}) for (int ex = 0; ex < 2; ex++) { P("= resize side %x %d\n", side, ex); h = BeginDeferWindowPos(10); m.ResizePaneContainers(side, ex, 20, h); EndDeferWindowPos(h); Tree("resized", &m); }
    for (POSITION p = m.m_lstSliders.GetHeadPosition(); p;) { auto s = (CPaneDivider*)m.m_lstSliders.GetNext(p); int x, y, z; P("= minmax\n"); m.GetMinMaxOffset(s, x, y, z); P("%d %d %d\n", x, y, z);
        for (int o : {30, -20, 2000}) { P("= move %d\n", o); h = BeginDeferWindowPos(10); int r = m.OnPaneDividerMove(s, 0, o, h); EndDeferWindowPos(h); P("ret %d\n", r); Tree("moved", &m); } }
    P("= hide b\n"); b->CWnd::ShowWindow(SW_HIDE); P("r %d\n", m.OnShowPane(b, FALSE)); Tree("hidden", &m);
    P("= hide c\n"); c->CWnd::ShowWindow(SW_HIDE); P("r %d\n", m.OnShowPane(c, FALSE)); Tree("hidden", &m);
    P("root %d vc %d first %s fv %s\n", m.IsRootPaneContainerVisible(), m.GetVisiblePaneCount(), N(m.GetFirstPane()), N(m.GetFirstVisiblePane()));
    P("= show c\n"); c->CWnd::ShowWindow(SW_SHOW); P("r %d\n", m.OnShowPane(c, TRUE)); Tree("shown", &m);
    P("= show b\n"); b->CWnd::ShowWindow(SW_SHOW); P("r %d\n", m.OnShowPane(b, TRUE)); Tree("shown", &m);
    P("= grippers\n"); m.EnableGrippers(FALSE); m.SetResizeMode(TRUE); m.SetResizeMode(FALSE);
    P("= hideall\n"); m.HideAll(); Tree("hideall", &m); P("root %d\n", m.IsRootPaneContainerVisible());
    P("= store\n"); m.StoreRecentDockSiteInfo(c); m.StoreRecentDockSiteInfo(d); Tree("stored", &m, 1);
    P("= rm c\n"); P("r %d\n", m.RemovePaneFromPaneContainer(c)); Tree("rm", &m, 1); m.ReleaseEmptyPaneContainers(); Tree("rel", &m, 1);
    P("= replace b d\n"); P("r %d\n", m.ReplacePane(b, d)); Tree("repl", &m, 1);
    P("= replace d null\n"); P("r %d\n", m.ReplacePane(d, nullptr)); Tree("repl", &m, 1);
    P("= replace d a\n"); P("r %d\n", m.ReplacePane(d, a)); Tree("repl", &m, 1);
    P("= rm all\n"); m.RemoveAllPanesAndPaneDividers(); Tree("rmall", &m, 1);
}
