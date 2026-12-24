#include "pc.h"
void App::Main() {
    SETUP
    auto Lst = [&] { printf("mgr root %s bars %d sliders %d\n", N(m.m_pRootContainer), (int)m.m_lstControlBars.GetCount(), (int)m.m_lstSliders.GetCount()); };
    puts("-- Release dispose"); x = Full(l, r); l->AddRef(); l->AddRef(); printf("%d\n", (int)l->Release()); printf("%d\n", (int)l->Release()); l->m_bDisposed = TRUE; l->AddRef(); printf("%d\n", (int)l->Release()); Tree(x);
    puts("-- release empty nested"); x = Full(l, r); m.m_pRootContainer = x; l->AddRef(); l->SetPane(0, TRUE); l->SetPane(0, FALSE); TRY(printf("%d\n", (int)l->Release())); Lst(); 
    puts("-- ReleaseEmpty"); x = Full(l, r); m.m_pRootContainer = x; m.m_lstSliders.RemoveAll(); m.m_lstSliders.AddTail(s); m.m_lstSliders.AddTail(s2); m.m_lstSliders.AddTail(s3); TRY(x->ReleaseEmptyPaneContainer()); Tree(x); l->SetPane(0, TRUE); TRY(x->ReleaseEmptyPaneContainer()); Tree(x); l->SetPane(0, FALSE); TRY(x->ReleaseEmptyPaneContainer()); Tree(x); Lst();
    r->SetPane(0, TRUE); r->SetPane(0, FALSE); r->AddRef(); TRY(x->ReleaseEmptyPaneContainer()); Tree(x); Lst(); if (x->m_pRightContainer) { TRY(printf("%d\n", (int)r->Release())); TRY(x->ReleaseEmptyPaneContainer()); Tree(x); Lst(); } TRY(x->ReleaseEmptyPaneContainer()); Tree(x);
    puts("-- free"); s2 = MakeDiv("S2", 202, CRect(320, 100, 420, 104), CPaneDivider::SS_HORZ); s = MakeDiv("S", 201, CRect(110, 10, 114, 210), CPaneDivider::SS_VERT); s3 = MakeDiv("S3", 203, CRect(314, 10, 320, 210), CPaneDivider::SS_VERT);
    x = Full(l, r); m.m_pRootContainer = x; m.m_lstSliders.AddTail(s); m.m_lstSliders.AddTail(s2); m.m_lstSliders.AddTail(s3); TRY(l->FreeReleasedPaneContainer()); Tree(x); Lst(); TRY(printf("disp %d ref %d\n", l->m_bDisposed, (int)l->m_dwRefCount));
    puts("-- CleanUp"); TRY(r->CleanUp()); Tree(r); Lst();
    puts("-- NonValid"); s2 = MakeDiv("S2", 202, CRect(320, 100, 420, 104), CPaneDivider::SS_HORZ); s = MakeDiv("S", 201, CRect(110, 10, 114, 210), CPaneDivider::SS_VERT); x = Full(l, r); m.m_pRootContainer = x; m.m_lstControlBars.RemoveAll(); m.m_lstSliders.RemoveAll(); for (CObject* o : { (CObject*)a, (CObject*)b, (CObject*)e, (CObject*)f }) m.m_lstControlBars.AddTail(o); m.m_lstSliders.AddTail(s); m.m_lstSliders.AddTail(s2); m.m_lstSliders.AddTail(s3); TRY(x->RemoveNonValidPanes()); Tree(x); Lst();
    { bool q = g_log; HWND w = a->m_hWnd; a->Detach(); TRY(x->RemoveNonValidPanes()); Tree(x); Lst(); a->Attach(w); HWND ws = s->Detach(); TRY(x->RemoveNonValidPanes()); Tree(x); Lst(); ws = f->Detach(); TRY(x->RemoveNonValidPanes()); Tree(x); Lst(); }
}
