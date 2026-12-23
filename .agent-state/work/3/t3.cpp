#include "p5.h"
int main() { Start();
    for (DWORD st : {(DWORD)CBRS_LEFT, (DWORD)CBRS_TOP, (DWORD)CBRS_RIGHT, (DWORD)CBRS_BOTTOM, 0ul}) for (DWORD cb : {0ul, 4ul, 5ul}) { Bar b; P("hidden style %lx cbs %lx\n", st, cb); trace = false; struct C {}; TR(b.Create(L"h", fr, CRect(0, 0, 100, 100), 950, WS_CHILD | st, cb)); P(" vis %d\n", b.IsVisible()); b.DestroyWindow(); }
    for (int other = 0; other < 2; ++other) for (int force : {-1, 0, 1}) { Bar* b = Make(0); Bar* c = other ? Make(0, 901) : nullptr; b->force = force; CRect r; b->GetWindowRect(r); P("other %d force %d rect %s:", other, force, R(r).c_str()); for (CPoint p : {CPoint(r.left + 5, r.bottom + 5), CPoint(r.left - 1, r.top + 5), CPoint(r.right + 3, r.top + 50), CPoint(500, 200), CPoint(700, 700)}) P(" %d", b->GetDockingStatus(p, 5)); P("\n"); TR(b->GetDockingStatus(CPoint(r.left - 1, r.top + 5), 5)); Kill(b); if (c) Kill(c); }
    DONE; }
