#include "pc.h"
void App::Main() {
    SETUP
    auto E = [&](Cont* c) { c->m_pBarLeftTop = c->m_pBarRightBottom = 0; };
    // mask: 1 left empty, 2 right empty, 4 left referenced, 8 right referenced, 16 middle referenced, 32 top has no pane, 64 left disposed, 128 middle on the left
    for (int k : { 1, 2, 3, 3 + 4, 3 + 8, 3 + 16, 3 + 32, 3 + 32 + 4, 3 + 64, 3 + 128, 1 + 128, 1 + 32, 1 + 64 , 3 + 16 + 32, 1 + 4 }) {
        s = MakeDiv("S", 201, CRect(110, 10, 114, 210), CPaneDivider::SS_VERT); s2 = MakeDiv("S2", 202, CRect(320, 100, 420, 104), CPaneDivider::SS_HORZ); 
        Cont *ll, *rr; Cont* y = Full(ll, rr); x = MakeCont("TOP", &m, 0, 0, 0); if (!(k & 32)) x->SetPane(a, !(k & 128)); x->SetPaneContainer(y, (k & 128) != 0); if (k & 1) E(ll); if (k & 2) E(rr); if (k & 4) ll->AddRef(); if (k & 8) rr->AddRef(); if (k & 16) y->AddRef(); if (k & 64) ll->m_bDisposed = 1; 
        printf("#### %d\n", k); m.m_pRootContainer = x; TRY(x->ReleaseEmptyPaneContainer()); Tree(x); puts("again"); TRY(x->ReleaseEmptyPaneContainer()); Tree(x); 
        printf("ll disp %d ref %d par %s mgr %s sl %d; rr disp %d ref %d par %s; y disp %d\n", ll->m_bDisposed, (int)ll->m_dwRefCount, N(ll->m_pParentContainer), N(ll->m_pContainerManager), ll->m_pSlider != 0, rr->m_bDisposed, (int)rr->m_dwRefCount, N(rr->m_pParentContainer), y->m_bDisposed); 
        if (k & 4) { printf("rel %d\n", (int)ll->Release()); printf("ll disp %d ref %d\n", ll->m_bDisposed, (int)ll->m_dwRefCount); Tree(x); } }
    puts("direct on middle"); { s = MakeDiv("S", 201, CRect(110, 10, 114, 210), CPaneDivider::SS_VERT); s2 = MakeDiv("S2", 202, CRect(320, 100, 420, 104), CPaneDivider::SS_HORZ);  Cont *ll, *rr; Cont* y = Full(ll, rr); x = MakeCont("TOP", &m, a, 0, 0); x->SetPaneContainer(y, FALSE); E(ll); E(rr); TRY(ll->ReleaseEmptyPaneContainer()); Tree(x); TRY(y->ReleaseEmptyPaneContainer()); Tree(x); TRY(y->FreeReleasedPaneContainer()); Tree(x); printf("y disp %d\n", y->m_bDisposed); TRY(y->FreeReleasedPaneContainer()); }
}
