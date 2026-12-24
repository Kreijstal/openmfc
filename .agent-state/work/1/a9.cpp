#include "pc.h"
#define PP(...) puts("## " #__VA_ARGS__); Place(); __VA_ARGS__
void App::Main() {
    SETUP
    a->mn = CSize(20, 20); b->mn = CSize(30, 30); e->mn = CSize(40, 40); f->mn = CSize(50, 50); HDWP h = 0; CSize z; CRect rc;
    g_log = false; l = MakeCont("X", &m, e, f, s2); r = MakeCont("Z", &m, a, b, 0); r->GetMinSize(z); r->GetWindowRect(rc); printf("Z min %d,%d %s\n", (int)z.cx, (int)z.cy, R(rc).c_str());
    puts("horizontal: CalcAvailableSpace rect 100x200 min 50x94");
    for (int k = 0; k < 2; ++k) for (int n : { 50, 51, 106, 107 }) for (int g : { 1, -1 }) for (Cont* q : { l, r }) { CSize p = q->CalcAvailableSpace(CSize(n * g, 0), k), t = q->CalcAvailableSpace(CSize(0, n * g), k); printf("%s left %d n %d: %d,%d  %d,%d\n", N(q), k, n * g, (int)p.cx, (int)p.cy, (int)t.cx, (int)t.cy); }
    r = MakeCont("Z", &m, a, b, s); a->mn = CSize(320, 300); for (int k = 0; k < 2; ++k) for (int n : { 1, 100, 1000 }) for (int g : { 1, -1 }) { CSize p = r->CalcAvailableSpace(CSize(n * g, 0), k), t = r->CalcAvailableSpace(CSize(0, n * g), k); printf("too big left %d n %d: %d,%d  %d,%d\n", k, n * g, (int)p.cx, (int)p.cy, (int)t.cx, (int)t.cy); }
    a->mn = CSize(20, 20); g_log = true;
    puts("ResizePart limits"); Cont* full = Full(l, r); for (int n : { 79, 80, 81, 170, 171, 300, -79, -80, -81, -169, -170, -171, -300 }) for (int k = 0; k < 2; ++k) { Place(); TRY(l->ResizePartOfPaneContainer(n, k, h)); Place(); TRY(full->ResizePartOfPaneContainer(n, k, h)); }
    puts("ResizePart hidden"); Place(); a->ShowWindow(SW_HIDE); l->ResizePartOfPaneContainer(5, TRUE, h); b->ShowWindow(SW_HIDE); full->ResizePartOfPaneContainer(5, TRUE, h); Place(); l->SetPane(0, TRUE); l->ResizePartOfPaneContainer(5, TRUE, h); l->SetPane(0, FALSE); full->ResizePartOfPaneContainer(5, TRUE, h); full->SetPaneContainer(0, TRUE); full->ResizePartOfPaneContainer(5, TRUE, h);
    puts("OnMove"); 
    for (int n : { 10, -10, 77, 81, -78, -81, 165, 200, -200, 400, -400 }) { full = Full(l, r); printf("## %d\n", n); l->OnMoveInternalPaneDivider(n, h); Tree(l); Place(); r->OnMoveInternalPaneDivider(n, h); Tree(r); Place(); full->OnMoveInternalPaneDivider(n, h); Tree(full); }
    puts("steps"); full = Full(l, r); a->step = 7; b->step = 5; l->OnMoveInternalPaneDivider(10, h); a->step = b->step = -99;
    puts("hidden"); Place(); a->ShowWindow(SW_HIDE); TRY(l->OnMoveInternalPaneDivider(10, h)); a->ShowWindow(SW_SHOWNA); TRY(MakeCont("Q", &m, a, b, 0)->OnMoveInternalPaneDivider(10, h)); TRY(MakeCont("Q", &m, a, 0, s)->OnMoveInternalPaneDivider(10, h)); TRY(MakeCont("Q", &m, 0, a, s)->OnMoveInternalPaneDivider(10, h)); TRY(MakeCont("Q", &m, 0, 0, s)->OnMoveInternalPaneDivider(10, h));
}
