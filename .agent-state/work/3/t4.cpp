#define LOGL 1
#include "logged.h"
Frame* G;
void Fill(Fx& x) { int l = g_log; g_log = 0; x.m->AddPane(x.a); x.m->InsertPane(x.b, x.a, CBRS_ALIGN_LEFT); x.m->InsertPane(x.c, x.a, CBRS_ALIGN_BOTTOM); if (x.def) { x.def->m_pContainerManager = nullptr; } g_log = l; }
void St(const char* t, Fx& x) { Tree(t, x.m); Defs(x); P("mgr of containers ok, parents %s %s %s\n", N(x.a->GetParent()), N(x.b->GetParent()), N(x.c->GetParent())); 
  for (POSITION p = x.m->m_lstSliders.GetHeadPosition(); p;) { auto s = (Div*)x.m->m_lstSliders.GetNext(p); P(" slider parent %s mgr %s\n", N(s->GetParent()), N(s->m_pContainerManager)); } }
std::string Mgrs(CPaneContainer* c0) { auto c = (Cont*)c0; if (!c) return ""; return std::string(N(c->m_pContainerManager)) + "(" + Mgrs(c->m_pLeftContainer) + "," + Mgrs(c->m_pRightContainer) + ")"; }
void Run() {
    F = new Frame; G = new Frame(500, 500); g_names[G] = "G"; F->ShowWindow(SW_SHOW); G->ShowWindow(SW_SHOW);
    for (int outer = 0; outer < 2; outer++) for (DWORD al : {CBRS_ALIGN_LEFT, CBRS_ALIGN_TOP, CBRS_ALIGN_RIGHT, CBRS_ALIGN_BOTTOM}) {
        Fx x = New("AddPCM outer", true), y = New("src", true, G, "n"); x.def->SetPaneAlignment(al); P("al %x outer %d\n", al, outer); Fill(x); Fill(y); if (al == CBRS_ALIGN_LEFT) { St("x", x); St("y", y); }
        P("ret %d\n", x.m->AddPaneContainerManager(*y.m, outer)); St("x", x); St("y", y); P("%s | %s\n", Mgrs(x.m->m_pRootContainer).c_str(), Mgrs(y.m->m_pRootContainer).c_str());
    }
    { Fx x = New("AddPCM into empty", true), y = New("src", true, G, "n"); Fill(y); P("ret %d\n", x.m->AddPaneContainerManager(*y.m, TRUE)); St("x", x); St("y", y); }
    { Fx x = New("AddPCM from empty", true), y = New("src", true, G, "n"); Fill(x); P("ret %d\n", x.m->AddPaneContainerManager(*y.m, TRUE)); St("x", x); St("y", y); }
    { Fx x = New("AddPCM one root pane", true), y = New("src", true, G, "n"); x.m->AddPane(x.a); y.m->AddPane(y.a); P("ret %d\n", x.m->AddPaneContainerManager(*y.m, TRUE)); St("x", x); St("y", y); }
    for (int copy = 0; copy < 2; copy++) for (DWORD al : {CBRS_ALIGN_LEFT, CBRS_ALIGN_TOP, CBRS_ALIGN_RIGHT, CBRS_ALIGN_BOTTOM, 0L}) {
        Fx x = New("AddPCM target", true), y = New("src", true, G, "n"); Fill(x); Fill(y); y.b->CWnd::ShowWindow(SW_HIDE); y.m->OnShowPane(y.b, FALSE);
        P("ret %d copy %d\n", x.m->AddPaneContainerManager(x.a, al, *y.m, copy), copy); St("x", x); St("y", y); P("%s | %s\n", Mgrs(x.m->m_pRootContainer).c_str(), Mgrs(y.m->m_pRootContainer).c_str());
    }
    { Fx x = New("ToDockable", true), y = New("src", true, G, "n"); Fill(x); Fill(y); y.b->CWnd::ShowWindow(SW_HIDE); y.m->OnShowPane(y.b, FALSE);
      P("ret %d\n", x.m->AddPaneContainerManagerToDockablePane(x.a, *y.m)); St("x", x); St("y", y); }
}
