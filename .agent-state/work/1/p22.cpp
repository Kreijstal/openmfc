#include "dock.h"
App app;
int main() { Start(); MakeFrame(); int id = 1;
  for (DWORD al : {CBRS_ALIGN_TOP, CBRS_ALIGN_LEFT}) for (int n = 0; n < 3; ++n) for (int vis = 0; vis < 2; ++vis) { auto* s = new CDockSite; s->Create(al | WS_CHILD | WS_VISIBLE, CRect(0, 0, 0, 0), g_frame, 0, 0); s->ResizeDockSite(600, 400); CDockingPanesRow r(s, 0, 20); r.SetExtra(7, AFX_ROW_ALIGN_TOP);
    for (int i = 0; i < n; ++i) { auto* b = new Bar; b->Make(s, id++, 50, 20); X(&r)->m_lstControlBars.AddTail(b); if (!vis || i) b->ShowWindow(SW_HIDE); }
    for (int rv : {1, 0}) for (int st : {0, 1}) for (int h : {0, 1}) { X(&r)->m_bVisible = rv; if (!st && !h) printf("rowvis %d\n", rv); CSize z = r.CalcFixedLayout(st, h); printf("al %x n %d vis %d st %d h %d: %d %d\n", al, n, vis, st, h, z.cx, z.cy); } CRect q; r.GetAvailableSpace(q); printf("avail %s %d\n", R(Local(s, g_frame)), r.GetAvailableLength()); X(&r)->m_lstControlBars.RemoveAll(); }
  DONE; }
