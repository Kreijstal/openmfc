#define LOGL 0
#include "logged.h"
void Fill(Fx& x) { int l = g_log; g_log = 0; x.m->AddPane(x.a); x.m->InsertPane(x.b, x.a, CBRS_ALIGN_LEFT); x.m->InsertPane(x.c, x.a, CBRS_ALIGN_BOTTOM); int i = 0; for (POSITION p = x.m->m_lstSliders.GetHeadPosition(); p;) { auto s = x.m->m_lstSliders.GetNext(p); g_names[s] = i++ ? "s2" : "s1"; } g_log = l; }
void PL2(CObList& a, CObList& b) { P("panes"); for (POSITION p = a.GetHeadPosition(); p;) P(" %s", N(a.GetNext(p))); P(" sliders"); for (POSITION p = b.GetHeadPosition(); p;) P(" %s", N(b.GetNext(p))); P("\n"); }
Man* MgrOf(Pane* p) { CPaneDivider* d = p->Def(); return d ? (Man*)((Div*)d)->m_pContainerManager : nullptr; }
struct MF : CMultiPaneFrameWnd { using CMultiPaneFrameWnd::m_barContainerManager; };
void Run() {
    F = new Frame; F->ShowWindow(SW_SHOW); CPaneDivider::m_pSliderRTC = RUNTIME_CLASS(Div);
    { Fx x = New("lists"); Fill(x); CObList a, b; a.AddTail(x.d); x.m->AddPanesToList(&a, &b); PL2(a, b); x.c->CWnd::ShowWindow(SW_HIDE); x.m->OnShowPane(x.c, FALSE); x.m->AddPanesToList(&a, nullptr); PL2(a, b); x.m->AddPanesToList(nullptr, &b); PL2(a, b);
      P("empty %d", x.m->IsEmpty()); x.m->m_lstControlBars.RemoveAll(); P(" list empty %d", x.m->IsEmpty()); Man k; k.Create(F, nullptr); P(" %d", k.IsEmpty()); k.AddPaneToList(x.d); P(" tree empty %d\n", k.IsEmpty()); }
    { Fx x = New("outer: only empty nodes", true), y = New("n", true, F, "n"); Fill(x); Fill(y); auto c = (Cont*)((Cont*)((Cont*)x.m->m_pRootContainer)->m_pLeftContainer); c->AddRef(); for (Pane* p : {x.a, x.b, x.c}) x.m->RemovePaneFromPaneContainer(p); Tree("x", x.m); g_log = 2; P("ret %d\n", x.m->AddPaneContainerManager(*y.m, TRUE)); Tree("x", x.m); Defs(x); Defs(y); Tree("y", y.m); }
    { Fx x = New("outer: hidden", true), y = New("n", true, F, "n"); x.m->AddPane(x.a); x.a->CWnd::ShowWindow(SW_HIDE); Fill(y); P("ret %d\n", x.m->AddPaneContainerManager(*y.m, TRUE)); }
    { Fx x = New("outer: hidden source", true), y = New("n", true, F, "n"); Fill(y); y.b->CWnd::ShowWindow(SW_HIDE); P("ret %d\n", x.m->AddPaneContainerManager(*y.m, FALSE)); Tree("x", x.m); Tree("y", y.m); }
    { Fx x = New("both empty", true), y = New("n", true, F, "n"); P("ret %d\n", x.m->AddPaneContainerManager(*y.m, FALSE)); Tree("x", x.m); }
    { Fx x = New("target unknown", true), y = New("n", true, F, "n"); Fill(x); Fill(y); P("ret %d\n", x.m->AddPaneContainerManager(x.d, CBRS_ALIGN_LEFT, *y.m, FALSE)); Tree("x", x.m); P("dr %d\n", y.m->m_bDestroyRootContainer); TR(P("null %d\n", x.m->AddPaneContainerManager(nullptr, CBRS_ALIGN_LEFT, *y.m, FALSE))); P("todp %d\n", x.m->AddPaneContainerManagerToDockablePane(x.d, *y.m)); Tree("x", x.m); }
    { Fx x = New("empty source", true), y = New("n", true, F, "n"); Fill(x); P("ret %d\n", x.m->AddPaneContainerManager(x.a, CBRS_ALIGN_LEFT, *y.m, FALSE)); Tree("x", x.m); }
    CPaneDivider::m_pSliderRTC = RUNTIME_CLASS(CPaneDivider); CPaneDivider::m_pContainerManagerRTC = RUNTIME_CLASS(LM);
    Frame* H = new Frame; H->EnableDocking(CBRS_ALIGN_ANY); H->ShowWindow(SW_SHOW); Flush(); P("#### docked\n");
    Pane* p[8]; const char* nm[] = {"a", "b", "c", "d", "e", "f", "g", "h"}; for (int i = 0; i < 8; i++) { p[i] = Mk(nm[i], H, 200 + i, CRect(0, 0, 120 + 10 * i, 150)); p[i]->EnableDocking(CBRS_ALIGN_ANY); }
    auto [a, b, c, d, e, f, g, h] = p; auto Avail = [&](Pane* q) { CRect r; MgrOf(q)->GetAvailableSpace(r); H->ScreenToClient(r); CRect w; MgrOf(q)->GetWindowRect(w); H->ScreenToClient(w); CRect cl = H->GetDockingManager()->GetClientAreaBounds(); P("%s avail %s wnd %s client %s\n", N(q), R(r).c_str(), R(w).c_str(), R(cl).c_str()); };
    H->DockPane(a); Avail(a); b->EnableDocking(CBRS_ALIGN_ANY); b->SetPaneAlignment(CBRS_ALIGN_BOTTOM); H->DockPane(b, AFX_IDW_DOCKBAR_BOTTOM); Avail(a); Avail(b); c->SetPaneAlignment(CBRS_ALIGN_RIGHT); H->DockPane(c, AFX_IDW_DOCKBAR_RIGHT); Avail(a); Avail(b); Avail(c); d->SetPaneAlignment(CBRS_ALIGN_TOP); H->DockPane(d, AFX_IDW_DOCKBAR_TOP); Avail(a); Avail(b); Avail(c); Avail(d); 
    e->FloatPane(CRect(500, 100, 700, 300), DM_SHOW); auto mf = (CMultiPaneFrameWnd*)e->GetParentMiniFrame(); Man* mm = (Man*)&((MF*)mf)->m_barContainerManager; { CRect r; mm->GetAvailableSpace(r); P("mini avail %s\n", R(r).c_str()); }
    f->FloatPane(CRect(400, 400, 600, 600), DM_SHOW); auto mf2 = (CMultiPaneFrameWnd*)f->GetParentMiniFrame(); Man* m2 = (Man*)&((MF*)mf2)->m_barContainerManager; P("add %d\n", mm->AddPaneContainerManager(e, CBRS_ALIGN_RIGHT, *m2, TRUE)); Tree("mini", mm); P("defs %s %s\n", N(e->Def()), N(f->Def()));
    g->FloatPane(CRect(400, 400, 600, 600), DM_SHOW); auto m3 = (Man*)&((MF*)g->GetParentMiniFrame())->m_barContainerManager; g_names[mm] = "mini"; g_log = 2; P("todp %d\n", mm->AddPaneContainerManagerToDockablePane(e, *m3)); Tree("mini", mm); Tree("src", m3); P("parent class %s\n", g->GetParent()->GetRuntimeClass()->m_lpszClassName);
    P("todp3 %d\n", MgrOf(a)->AddPaneContainerManagerToDockablePane(a, *mm)); P("src\n"); Tree("src", mm); P("a in %s\n", a->GetParent()->GetRuntimeClass()->m_lpszClassName);
}
