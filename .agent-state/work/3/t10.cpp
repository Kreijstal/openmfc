#define LOGL 0
#include "logged.h"
void Fill(Fx& x) { int l = g_log; g_log = 0; x.m->AddPane(x.a); x.m->InsertPane(x.b, x.a, CBRS_ALIGN_LEFT); x.m->InsertPane(x.c, x.a, CBRS_ALIGN_BOTTOM); int i = 0; for (POSITION p = x.m->m_lstSliders.GetHeadPosition(); p;) { auto s = x.m->m_lstSliders.GetNext(p); g_names[s] = i++ ? "s2" : "s1"; } g_log = l; }
Cont* C(Fx& x, Pane* p) { BOOL l; return (Cont*)x.m->Man::FindPaneContainer(p, l); }
void Run() {
    F = new Frame; F->ShowWindow(SW_SHOW); CPaneDivider::m_pSliderRTC = RUNTIME_CLASS(Div);
    { Fx x = New("container AddPane"); Fill(x); auto c = C(x, x.a); c->AddRef(); x.m->RemovePaneFromPaneContainer(x.a); g_log = 2; P("-> %s\n", N(c->AddPane(x.a))); Tree("added", x.m); g_log = 0;
      g_log = 2; P("release %d\n", c->Release()); P("release %d disp %d\n", c->Release(), c->m_bDisposed); Tree("released", x.m); }
    { Fx x = New("released while empty"); Fill(x); auto c = C(x, x.a); c->AddRef(); c->AddRef(); x.m->RemovePaneFromPaneContainer(x.a); x.m->RemovePaneFromPaneContainer(x.c); x.m->ReleaseEmptyPaneContainers(); Tree("held", x.m); g_log = 2; P("release %d\n", c->Release()); P("release %d disp %d mgr %d par %d\n", c->Release(), c->m_bDisposed, c->m_pContainerManager != 0, c->m_pParentContainer != 0); Tree("released", x.m); 
      P("notify "); x.m->ReleaseEmptyPaneContainers(); P("add to a disposed container\n"); TR(P("-> %s\n", N(x.m->AddPaneToRecentPaneContainer(x.a, c)))); Tree("d", x.m); }
    { Fx x = New("held when manager dies"); Fill(x); auto c = C(x, x.a); c->AddRef(); g_log = 2; delete x.m; }
    { Fx x = New("release, still full"); Fill(x); auto c = C(x, x.a); c->AddRef(); x.m->RemovePaneFromPaneContainer(x.a);  g_log = 2; P("release %d disp %d mgr %d\n", c->Release(), c->m_bDisposed, c->m_pContainerManager != 0); Tree("released", x.m); }
    { Fx x = New("add over"); Fill(x); auto c = C(x, x.a);  g_log = 2; P("-> %s\n", N(c->AddPane(x.d))); Tree("a", x.m); }
    { Fx x = New("FreeReleased direct"); Fill(x); auto c = C(x, x.a); g_log = 2; c->FreeReleasedPaneContainer(); P("disp %d\n", c->m_bDisposed); Tree("a", x.m); }
    { Fx x = New("own container"); g_log = 2; { LC* c0 = new LC; Cont* c = (Cont*)(CPaneContainer*)c0; c->SetPaneContainerManager(x.m, FALSE); c->AddRef(); P("r %d disp %d\n", c->Release(), c->m_bDisposed); } }
    { Fx x = New("copy container"); Fill(x); g_log = 2; x.b->CWnd::ShowWindow(SW_HIDE); Cont* k = (Cont*)x.m->m_pRootContainer->Copy(nullptr); P("copy %s src %s\n", CN(k).c_str(), CN(x.m->m_pRootContainer).c_str()); Node(k, 1); Tree("src", x.m); }
    { Fx x = New("copy container 2"); Fill(x); x.m->InsertPane(x.d, x.c, CBRS_ALIGN_RIGHT); g_log = 2; x.a->CWnd::ShowWindow(SW_HIDE); auto r = C(x, x.a); r->AddRef(); r->SetRecentPercent(33); Cont* k = (Cont*)r->Copy(x.m->m_pRootContainer); P("copy %s src %s\n", CN(k).c_str(), CN(x.m->m_pRootContainer).c_str()); Node(k, 1, 1); Tree("src", x.m, 1); }
}
