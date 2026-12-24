#include "rowpriv.h"
App app; Frame* f; int sn = 0, bn = 100; bool vert = false;
struct T { LogSite* s; RowX* r; Bar* b[4]; int n; };
CRect Ax(int a, int o, int len, int th) { return vert ? CRect(o, a, o + th, a + len) : CRect(a, o, a + len, o + th); }
T Make(std::vector<std::pair<int, int>> at, int hide = -1) { T t; t.s = new LogSite; bn = 100; char b[8]; sprintf(b, "S%d", ++sn); LogRow::No() = 0; g_names[t.s] = b; t.s->Create((vert ? CBRS_ALIGN_LEFT : CBRS_ALIGN_TOP) | WS_VISIBLE | WS_CHILD, CRect(0, 0, 0, 0), f, 0, 0);
  t.s->DockPane((t.b[0] = new Bar, t.b[0]->Make(f, bn++, at[0].second, 20), t.b[0]->PrepareToDock(t.s, DM_STANDARD), t.b[0]), DM_STANDARD, 0); t.r = X(t.b[0]->GetPaneRow()); t.n = at.size();
  for (int i = 1; i < t.n; ++i) { t.b[i] = new Bar; t.b[i]->Make(f, bn++, at[i].second, 20 + i); t.b[i]->PrepareToDock(t.s, DM_STANDARD); { CRect r = Ax(100 * i, 0, 10, 20); t.s->ClientToScreen(r); t.r->AddPane(t.b[i], DM_STANDARD, r, FALSE); } }
  for (int i = 0; i < t.n; ++i) { if (i == hide) t.b[i]->ShowWindow(SW_HIDE); CRect r = Ax(at[i].first, 0, at[i].second, 20 + i); t.b[i]->SetWindowPos(0, r.left, r.top, r.Width(), r.Height(), SWP_NOZORDER, 0); t.b[i]->SetVirtualRect(r, FALSE); }
  return t; }
#define RUN(x) { T t = Make(at, hide); HDWP h = 0; Bar** b = t.b; auto* r = t.r; auto* s = t.s; (void)b; (void)r; (void)s; int n = -7; CRect q; CPoint p(11, 12); (void)n; puts("# " #x); g_log = true; { x; } g_log = false; if (n != -7) printf(" n=%d\n", n); DumpRow(r, s); s->DestroyWindow(); }
int main() { Start(); f = MakeFrame();
 for (int o = 0; o < 2; ++o) { vert = o; int LL = vert ? 396 : 596;
  std::vector<std::vector<std::pair<int, int>>> sets = {{{0, 100}, {150, 80}, {300, 60}}, {{0, 100}, {60, 80}, {90, 60}}, {{-20, 100}, {150, 80}, {LL - 40, 60}}, {{0, 250}, {200, 230}, {420, 240}}};
  for (int st = 0; st < 5; ++st) { int hide = st == 4 ? 1 : -1; auto at = sets[st == 4 ? 0 : st]; printf("======== %s set %d hide %d\n", vert ? "vert" : "horz", st, hide);
   RUN(n = r->GetAvailableLength(FALSE)); RUN(n = r->GetAvailableLength(TRUE)); RUN(n = r->GetAvailableLengthRect()); RUN(n = r->CalcLastPaneOffset()); RUN(r->GetAvailableSpace(q)); RUN(n = r->GetVisibleCount()); RUN(n = r->GetMaxPaneSize(TRUE)); RUN(n = r->GetMaxPaneSize(FALSE)); RUN(n = r->IsExclusiveRow());
   RUN(n = r->FindFirstVisiblePane(TRUE)->GetDlgCtrlID()); RUN(n = r->FindFirstVisiblePane(FALSE)->GetDlgCtrlID());
   for (int k = 0; k < 3; ++k) for (int fw = 0; fw < 2; ++fw) { printf("-- k %d fw %d\n", k, fw);
     RUN(n = P_OutOfBounds(r, b[k], fw)); RUN(n = r->GetOutOfBoundsOffsetRect(b[k], fw)); RUN(P_IsEnough(r, b[k], fw, n)); RUN(P_Shift(r, b[k], 13, fw)); RUN(r->ShiftPanesRect(b[k], 13, fw)); RUN(P_Resolve(r, b[k], fw, h)); RUN(r->ResolveIntersectionRect(b[k], fw));
     RUN(r->MovePaneRect(b[k], 17, fw)); RUN(r->MovePane(b[k], 17, (bool)fw, h)); RUN(r->MovePane(b[k], fw ? 40 : 210, h)); RUN(r->MovePane(b[k], vert ? CPoint(0, fw ? 25 : -25) : CPoint(fw ? 25 : -25, 0), FALSE, h)); RUN(r->MovePane(b[k], vert ? CPoint(0, fw ? 90 : -90) : CPoint(fw ? 90 : -90, 0), TRUE, h));
     RUN(P_MoveTrailing(r, r->m_lstControlBars.Find(b[k]), vert ? CPoint(0, fw ? 9 : -9) : CPoint(fw ? 9 : -9, 0), fw, b[1], h)); RUN(P_OffsetFromRect(r, CRect(10, 20, 130, 145), p, fw); L("p %d,%d", p.x, p.y)); }
   for (int k = 0; k < 3; ++k) { printf("-- k %d\n", k); RUN(r->ArrangePanes(b[k])); RUN(r->ArrangePanesRect(b[k])); RUN(n = r->StretchPaneRect(b[k], -30)); RUN(n = r->StretchPaneRect(b[k], 30)); RUN(r->MovePane(b[k], vert ? CRect(0, 77, 20, 99) : CRect(77, 0, 99, 20), h)); RUN(r->OnResizePane(b[k])); RUN(r->RemovePane(b[k])); RUN(r->FixupVirtualRects(false, b[k])); RUN(r->FixupVirtualRects(true, b[k])); RUN(r->ShowPane(b[k], FALSE, FALSE)); RUN(r->ShowPane(b[k], TRUE, FALSE)); RUN(r->ShowPane(b[k], FALSE, TRUE)); RUN(r->AdjustPaneToRowArea(b[k], CRect(2, 3, 300, 33), h)); RUN(CObList l; r->GetGroupFromPane(b[k], l); for (POSITION q1 = l.GetHeadPosition(); q1;) L("group %s", Nm(l.GetNext(q1)))); RUN(r->OnInsertPane(b[k])); }
   RUN(r->ArrangePanes(0)); RUN(r->ArrangePanesRect(0)); RUN(r->ArrangePanes(3, 4)); RUN(r->ExpandStretchedPanes()); RUN(r->ExpandStretchedPanesRect()); RUN(r->FixupVirtualRects(false)); RUN(r->FixupVirtualRects(true)); RUN(r->BeginTrans()); RUN(r->CommitTrans()); RUN(r->UpdateVisibleState(0)); RUN(r->UpdateVisibleState(1)); RUN(r->ShowDockSiteRow(0, 0)); RUN(r->ShowDockSiteRow(1, 0)); RUN(r->ShowDockSiteRow(0, 1)); RUN(n = r->Resize(5)); RUN(n = r->Resize(-5)); RUN(r->Move(7)); RUN(n = r->ResizeByPaneDivider(3));
   RUN(q = CRect(0, 0, 500, 300); r->RepositionPanes(q, (UINT)-1, 0, 0)); RUN(q = CRect(0, 0, 500, 300); r->RepositionPanes(q, 0, 1, 10)); RUN(q = CRect(0, 0, 500, 300); r->RepositionPanes(q, 1, 1, 10)); RUN(q = CRect(0, 0, 900, 700); r->RepositionPanes(q, 2, 1, 0)); RUN(r->RedrawAll()); RUN(r->CalcFixedLayout(0, 1)); RUN(r->CalcFixedLayout(1, 0));
  } }
 puts("end"); DONE; }
