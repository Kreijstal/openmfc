#include "pc.h"
void App::Main() {
    SETUP
    auto Lst = [&] { printf("mgr root %s bars %d sliders %d\n", N(m.m_pRootContainer), (int)m.m_lstControlBars.GetCount(), (int)m.m_lstSliders.GetCount()); };
    auto E = [&](Cont* c) { c->m_pBarLeftTop = c->m_pBarRightBottom = 0; };
    puts("-- release empty"); x = Full(l, r); m.m_pRootContainer = x; l->AddRef(); E(l); TRY(printf("%d\n", (int)l->Release())); Tree(x); TRY(l->ReleaseEmptyPaneContainer()); Tree(x);
    puts("-- free empty"); l->AddRef(); TRY(l->FreeReleasedPaneContainer()); Tree(x); l->Release(); Tree(x); TRY(l->FreeReleasedPaneContainer()); Tree(x);
    puts("-- disposed then release"); x = Full(l, r); m.m_pRootContainer = x; E(l); l->m_bDisposed = 1; TRY(x->ReleaseEmptyPaneContainer()); Tree(x);
    puts("-- disposed ref 1"); x = Full(l, r); m.m_pRootContainer = x; E(l); l->m_bDisposed = 1; l->AddRef(); TRY(x->ReleaseEmptyPaneContainer()); Tree(x); TRY(printf("%d\n", (int)l->Release())); Tree(x);
    puts("-- disposed with panes"); x = Full(l, r); m.m_pRootContainer = x; l->m_bDisposed = 1;  TRY(x->ReleaseEmptyPaneContainer()); Tree(x);
    puts("-- disposed right"); s = MakeDiv("S", 201, CRect(110, 10, 114, 210), CPaneDivider::SS_VERT); x = Full(l, r); m.m_pRootContainer = x; E(r); r->m_bDisposed = 1; TRY(x->ReleaseEmptyPaneContainer()); Tree(x);
    s2 = MakeDiv("S2", 202, CRect(320, 100, 420, 104), CPaneDivider::SS_HORZ); puts("-- both"); x = Full(l, r); m.m_pRootContainer = x; E(r); E(l); TRY(x->ReleaseEmptyPaneContainer()); Tree(x); x->FreeReleasedPaneContainer(); Tree(x);
    puts("-- without slider"); x = Full(l, r); m.m_pRootContainer = x; l->SetPaneDivider(0); E(l); TRY(x->ReleaseEmptyPaneContainer()); Tree(x);
    puts("-- three levels"); { Cont *ll, *rr; Cont* y = Full(ll, rr); x = MakeCont("TOP", &m, a, 0, 0); x->SetPaneContainer(y, FALSE); E(ll); E(rr); m.m_pRootContainer = x; TRY(x->ReleaseEmptyPaneContainer()); Tree(x); TRY(ll->FreeReleasedPaneContainer()); TRY(rr->FreeReleasedPaneContainer()); Tree(x); TRY(x->ReleaseEmptyPaneContainer()); Tree(x); }
    puts("-- real");
    Pane* p[4]; const char* nm[] = { "P0", "P1", "P2", "P3" };
    for (int i = 0; i < 4; ++i) { p[i] = MakePane(nm[i], 400 + i, CRect(0, 0, 150 + 10 * i, 120 + 10 * i)); p[i]->EnableDocking(CBRS_ALIGN_ANY); }
    g_log = false; g_frame->DockPane(p[0], AFX_IDW_DOCKBAR_LEFT); p[1]->DockToWindow(p[0], CBRS_ALIGN_BOTTOM); p[2]->DockToWindow(p[0], CBRS_ALIGN_RIGHT); p[3]->DockToWindow(p[1], CBRS_ALIGN_RIGHT); g_frame->RecalcLayout();
    CPaneDivider* d = (CPaneDivider*)CWnd::FromHandlePermanent(((Pane*)p[0])->m_hDefaultSlider); struct DD : CPaneDivider { using CPaneDivider::m_pContainerManager; }; Mgr* mm = (Mgr*)((DD*)d)->m_pContainerManager; g_names[mm] = "RM"; Tree(mm->m_pRootContainer); 
    for (int i : { 2, 0, 3, 1 }) { printf("float %d\n", i); p[i]->FloatPane(CRect(500, 100 * i, 650, 100 * i + 90)); g_frame->RecalcLayout(); if (!::IsWindow(((Pane*)p[1])->m_hDefaultSlider)) break; Tree(mm->m_pRootContainer); Rec(p[i]); }
}
