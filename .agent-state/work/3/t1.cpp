#include "tree.h"
void Run() {
    Frame& f = *new Frame; g_site = &f; f.ShowWindow(SW_SHOW);
    P("sizes %d %d\n", (int)sizeof(CPaneContainerManager), (int)sizeof(CPaneContainer));
    Man m; Tree("ctor", &m, 1); P("rtc %d empty %d\n", m.m_pContainerRTC == RUNTIME_CLASS(CPaneContainer), 0);
    P("Create %d\n", m.Create(&f, nullptr)); P("rtc %s site %s def %d\n", m.m_pContainerRTC ? m.m_pContainerRTC->m_lpszClassName : "null", N(m.m_pDockSite), m.m_pDefaultSlider != 0);
    Tree("create", &m, 1); P("empty %d\n", m.IsEmpty());
    Pane* a = Mk("a", &f, 101, CRect(0, 0, 200, 300)); Pane* b = Mk("b", &f, 102, CRect(10, 20, 160, 220)); Pane* c = Mk("c", &f, 103, CRect(0, 0, 100, 100)); Pane* d = Mk("d", &f, 104, CRect(0, 0, 80, 90));
    g_log = 1;
    m.AddPane(a); Tree("add a", &m, 1);
    P("ins b %d\n", m.InsertPane(b, a, CBRS_ALIGN_LEFT)); Tree("b left of a", &m, 1);
    P("ins c %d\n", m.InsertPane(c, a, CBRS_ALIGN_BOTTOM)); Tree("c below a", &m, 1);
    P("ins d %d\n", m.InsertPane(d, b, CBRS_ALIGN_TOP)); Tree("d above b", &m, 1);
    CRect r; m.GetWindowRect(r); f.ScreenToClient(r); P("wr %s\n", R(r).c_str()); m.GetAvailableSpace(r); P("avail %s\n", R(r).c_str());
    CSize s; m.GetMinSize(s); P("min %d %d\n", s.cx, s.cy); P("nodes %d refs %d panes %d vis %d\n", m.GetNodeCount(), m.GetTotalRefCount(), m.GetPaneCount(), m.GetVisiblePaneCount());
    P("rm %d\n", m.RemovePaneFromPaneContainer(a)); Tree("rm a", &m, 1);
    m.ReleaseEmptyPaneContainers(); Tree("release", &m, 1);
    P("rm %d\n", m.RemovePaneFromPaneContainer(a)); Tree("rm a again", &m, 1);
    P("rm %d\n", m.RemovePaneFromPaneContainer(b)); Tree("rm b", &m, 1);
    P("rm %d\n", m.RemovePaneFromPaneContainer(c)); Tree("rm c", &m, 1);
    P("rm %d\n", m.RemovePaneFromPaneContainer(d)); Tree("rm d", &m, 1); P("empty %d\n", m.IsEmpty());
}
