#define LOGL 0
#include "logged.h"
void Fill(Fx& x) { int l = g_log; g_log = 0; x.m->AddPane(x.a); x.m->InsertPane(x.b, x.a, CBRS_ALIGN_LEFT); x.m->InsertPane(x.c, x.a, CBRS_ALIGN_BOTTOM); int i = 0; for (POSITION p = x.m->m_lstSliders.GetHeadPosition(); p;) { auto s = x.m->m_lstSliders.GetNext(p); g_names[s] = i++ ? "s2" : "s1"; } g_log = l; }
struct MF : CMultiPaneFrameWnd { using CMultiPaneFrameWnd::m_barContainerManager; void PostNcDestroy() override {} };
void Run() {
    F = new Frame; F->ShowWindow(SW_SHOW); CPaneDivider::m_pSliderRTC = RUNTIME_CLASS(Div);
    for (DWORD al : {CBRS_ALIGN_LEFT, CBRS_ALIGN_TOP, CBRS_ALIGN_RIGHT, CBRS_ALIGN_BOTTOM}) { Fx x = New("def slider moves", true); Fill(x); x.a->useMin = x.b->useMin = x.c->useMin = true; x.a->min = CSize(100, 150); x.def->m_dwDividerStyle = (al & (CBRS_ALIGN_LEFT | CBRS_ALIGN_RIGHT)) ? 2 : 1; x.def->SetPaneAlignment(al); HDWP h = 0; 
      for (int o : {10, -20, -60, -100, -200, -1000, 500}) { x.m->ResizePaneContainers(CRect(300, 300, 500, 600), h); int r = x.m->OnPaneDividerMove(x.def, 0, o, h); CRect w; x.m->GetWindowRect(w); F->ScreenToClient(w); P("al %x off %d -> %d %s\n", al, o, r, R(w).c_str()); } }
    { Fx x = New("create twice"); Fill(x); g_log = 2; TR(P("%d\n", x.m->Create(F, nullptr, RUNTIME_CLASS(LC)))); Tree("again", x.m); Man k; k.Create(F, nullptr); TR(P("%d\n", k.Create(F, nullptr))); Man q; TR(P("%d\n", q.Create(nullptr, nullptr))); P("site %d root %d\n", q.m_pDockSite != 0, q.m_pRootContainer != 0); TR(q.AddPane(nullptr)); Tree("null pane", &q); }
    { Fx x = New("no RTC"); Man m; m.Create(F, nullptr, nullptr); m.AddPane(x.a); g_log = 2; m.InsertPane(x.b, x.a, CBRS_ALIGN_TOP); P("class %s\n", ((Cont*)m.m_pRootContainer)->m_pLeftContainer->GetRuntimeClass()->m_lpszClassName); }
    { Fx x = New("not created"); Man m; TR(P("%d", m.IsEmpty())); }
}
