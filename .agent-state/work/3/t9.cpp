#define LOGL 0
#include "logged.h"
void Fill(Fx& x) { int l = g_log; g_log = 0; x.m->AddPane(x.a); x.m->InsertPane(x.b, x.a, CBRS_ALIGN_LEFT); x.m->InsertPane(x.c, x.a, CBRS_ALIGN_BOTTOM); int i = 0; for (POSITION p = x.m->m_lstSliders.GetHeadPosition(); p;) { auto s = x.m->m_lstSliders.GetNext(p); g_names[s] = i++ ? "s2" : "s1"; } g_log = l; }
void Link(Fx& x) { x.def->SetPaneContainerManager(x.m); for (POSITION p = x.m->m_lstControlBars.GetHeadPosition(); p;) ((CDockablePane*)x.m->m_lstControlBars.GetNext(p))->SetDefaultPaneDivider(x.def->m_hWnd); }
void Rec(Pane* p) { auto& r = p->m_recentDockInfo.m_recentSliderInfo; P("recent %s: %s pct %d left %d cont %s tab %s bars", N(p), R(r.m_rectDockedRect).c_str(), r.m_nRecentPercent, r.m_bIsRecentLeftBar, CN(r.m_pRecentBarContainer).c_str(), CN(r.m_pRecentContainerOfTabWnd).c_str()); for (POSITION q = r.m_lstRecentListOfBars.GetHeadPosition(); q;) P(" %s", N(CWnd::FromHandlePermanent(r.m_lstRecentListOfBars.GetNext(q)))); auto& m = p->m_recentDockInfo.m_recentMiniFrameInfo; P(" | mini cont %s\n", CN(m.m_pRecentBarContainer).c_str()); }
void Run() {
    F = new Frame; F->ShowWindow(SW_SHOW); CPaneDivider::m_pSliderRTC = RUNTIME_CLASS(Div);
    for (int hide = 0; hide < 2; hide++) for (int w = 0; w < 3; w++) { Fx x = New("recent", true); Fill(x); x.m->InsertPane(x.d, x.c, CBRS_ALIGN_RIGHT); Link(x); Pane* q = w == 0 ? x.b : w == 1 ? x.c : x.a; g_log = 2; P("store %s\n", N(q)); q->StoreRecentDockSiteInfo(); Rec(q); P("again\n"); x.m->StoreRecentDockSiteInfo(q); Rec(q); Tree("stored", x.m, 1);
        P("remove %d\n", x.m->RemovePaneFromPaneContainer(q)); x.m->ReleaseEmptyPaneContainers(); Tree("removed", x.m); Rec(q); if (hide) { q->CWnd::ShowWindow(SW_HIDE); }
        CDockablePane* r = x.m->AddPaneToRecentPaneContainer(q, q->m_recentDockInfo.m_recentSliderInfo.m_pRecentBarContainer); P("-> %s\n", N(r)); Tree("readded", x.m); Rec(q); }
    { Fx x = New("recent odd", true); Fill(x); Link(x); g_log = 2; TR(P("-> %s\n", N(x.m->AddPaneToRecentPaneContainer(x.d, nullptr)))); Tree("null", x.m); TR(P("-> %s\n", N(x.m->AddPaneToRecentPaneContainer(x.d, x.m->m_pRootContainer)))); Tree("root", x.m); BOOL l; TR(P("-> %s\n", N(x.m->AddPaneToRecentPaneContainer(x.e, x.m->FindPaneContainer(x.a, l))))); Tree("full", x.m); }
}
