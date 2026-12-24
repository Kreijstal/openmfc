#include "pc.h"
#define PP(...) puts("## " #__VA_ARGS__); Place(); __VA_ARGS__
void App::Main() {
    SETUP
    a->mn = CSize(20, 20); b->mn = CSize(30, 30); e->mn = CSize(40, 40); f->mn = CSize(50, 50);
    g_log = false; l = MakeCont("X", &m, a, b, s); 
    puts("CalcAvailableSpace rect 304x200 min 54x30");
    for (int k = 0; k < 2; ++k) for (int n : { 1, 100, 169, 170, 171, 199, 200, 201, 249, 250, 251, 300, 303, 304, 305, 400 }) for (int g : { 1, -1 }) { CSize p = l->CalcAvailableSpace(CSize(n * g, 0), k), q = l->CalcAvailableSpace(CSize(0, n * g), k), t = l->CalcAvailableSpace(CSize(n * g, n * g), k), u = l->CalcAvailableSpace(CSize(n * g, -n * g), k); printf("left %d n %d: %d,%d  %d,%d  %d,%d  %d,%d\n", k, n * g, (int)p.cx, (int)p.cy, (int)q.cx, (int)q.cy, (int)t.cx, (int)t.cy, (int)u.cx, (int)u.cy); }
    g_log = true;
    puts("CalcAvailablePaneSpace"); r = MakeCont("Y", &m, e, f, s2);
    for (int k = 0; k < 2; ++k) for (int n : { 7, -7 }) { a->avail = CSize(3, 5); TRY(l->CalcAvailablePaneSpace(n, a, 0, k)); TRY(l->CalcAvailablePaneSpace(n, 0, r, k)); TRY(l->CalcAvailablePaneSpace(n, a, r, k)); TRY(l->CalcAvailablePaneSpace(n, 0, 0, k)); TRY(r->CalcAvailablePaneSpace(n, a, 0, k)); TRY(r->CalcAvailablePaneSpace(n, 0, l, k)); a->avail = CSize(-1, -1); }
    x = MakeCont("Z", &m, a, b, 0); a->ShowWindow(SW_HIDE); TRY(l->CalcAvailablePaneSpace(7, a, 0, 1)); TRY(x->CalcAvailablePaneSpace(7, b, 0, 1)); a->ShowWindow(SW_SHOWNA);
    puts("ResizePane"); HDWP h = 0;
    for (int hz = 0; hz < 2; ++hz) for (int k = 0; k < 2; ++k) { PP(printf("%d %d\n", hz, k)); TRY(l->ResizePane(7, a, 0, hz, k, h)); Place(); TRY(r->ResizePane(7, a, 0, hz, k, h)); Place(); TRY(l->ResizePane(7, 0, r, hz, k, h));  Place(); TRY(x->ResizePane(7, a, 0, hz, k, h)); Place(); TRY(l->ResizePane(7, a, r, hz, k, h)); Place(); }
    puts("hidden"); a->ShowWindow(SW_HIDE); TRY(l->ResizePane(7, a, 0, 0, 0, h)); TRY(l->ResizePane(0, b, 0, 0, 0, h));
    puts("ResizePart"); for (int n : { 7, -7 }) for (int k = 0; k < 2; ++k) { PP(printf("%d %d\n", n, k)); TRY(l->ResizePartOfPaneContainer(n, k, h)); Place(); TRY(r->ResizePartOfPaneContainer(n, k, h)); Place(); TRY(x->ResizePartOfPaneContainer(n, k, h)); }
    { Cont *ll, *rr, *full; PP(full = Full(ll, rr)); TRY(full->ResizePartOfPaneContainer(5, TRUE, h)); TRY(full->ResizePartOfPaneContainer(5, FALSE, h)); }
}
