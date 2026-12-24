#include "rowpriv.h"
App app; Frame* f; int sn = 0, bn = 100;
int main() { Start(); f = MakeFrame();
 for (int prep = 0; prep < 2; ++prep) for (int m = 0; m < 6; ++m) for (int last = 0; last < 2; ++last) { for (int x : {-30, 0, 140, 210, 240, 260, 300, 330, 340, 400, 590}) { auto* s = new LogSite; g_names[s] = "S"; s->Create(CBRS_ALIGN_TOP | WS_VISIBLE | WS_CHILD, CRect(0, 0, 0, 0), f, 0, 0);
   Bar b[3]; b[0].Make(f, 100, 100, 20); b[1].Make(f, 101, 80, 21); b[2].Make(f, 102, 60, 22); for (auto& y : b) if (prep) y.PrepareToDock(s, (AFX_DOCK_METHOD)m); s->DockPane(&b[0], DM_STANDARD, 0); auto* r = b[0].GetPaneRow();
   CRect q(200, 0, 280, 20); s->ClientToScreen(q); r->AddPane(&b[1], DM_STANDARD, q, 0);
   q = CRect(x, 0, x + 10, 20); s->ClientToScreen(q); CPoint c = q.TopLeft(); SetCursorPos(c.x, c.y + 3); for (auto& y : b) X(&y)->m_recentDockInfo.m_recentSliderInfo.m_rectDockedRect = CRect(x + 1, 0, x + 70, 10); g_log = m == 1 && x == 240; r->AddPane(&b[2], (AFX_DOCK_METHOD)m, q, last); g_log = false; if (x == -30) printf("prep %d meth %d last %d:\n", prep, m, last); printf(" x %d:", x); for (POSITION p = X(r)->m_lstControlBars.GetHeadPosition(); p;) { auto* y = (CPane*)X(r)->m_lstControlBars.GetNext(p); printf(" %d@%d", y->GetDlgCtrlID() - 100, Local(y, s).left); } puts(""); s->DestroyWindow(); } }
 DONE; }
