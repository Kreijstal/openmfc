#include "dock.h"
App app;
int main() { Start(); auto* f = MakeFrame(); Bar b; b.Make(f, 1, 50, 20); b.CPane::SetWindowPos(0, 100, 100, 50, 20, 4, 0); for (int x : {50, 101, 102, 103, 150, 200}) printf("%d", b.IsLeftOf(CRect(x, 90, x + 10, 120), true)); for (int x : {50, 99, 100, 101, 150, 200}) printf(" %d", b.IsLeftOf(CRect(x, 90, x + 10, 120), false)); puts("");
 for (int y : {50, 101, 102, 103, 300}) printf("%d%d ", b.IsLeftOf(CRect(300, y, 310, y+10), true), b.IsLeftOf(CRect(0, y, 10, y+10), true)); puts("");
 auto* s = new LogSite; g_names[s] = "S"; s->Create(CBRS_ALIGN_TOP | WS_CHILD | WS_VISIBLE, CRect(0, 0, 0, 0), f, 0, 0); b.PrepareToDock(s, DM_RECT); for (int x : {50, 101, 102, 103, 150, 200}) printf("%d", b.IsLeftOf(CRect(x, 90, x + 10, 120), true)); puts(""); DONE; }
