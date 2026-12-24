#include "rowpriv.h"
App app; Frame* f; int sn = 0, bn = 100; bool vert = false;
struct T { LogSite* s; RowX* r; std::vector<Bar*> b; };
CRect Ax(int a, int o, int len, int th) { return vert ? CRect(o, a, o + th, a + len) : CRect(a, o, a + len, o + th); }
T Make(std::vector<std::pair<int, int>> at, DWORD al = 0) { T t; t.s = new LogSite; bn = 100; char b[8]; sprintf(b, "S%d", ++sn); LogRow::No() = 0; g_names[t.s] = b; t.s->Create((al ? al : vert ? CBRS_ALIGN_LEFT : CBRS_ALIGN_TOP) | WS_VISIBLE | WS_CHILD, CRect(0, 0, 0, 0), f, 0, 0);
  for (int i = 0; i < (int)at.size(); ++i) { auto* p = new Bar; t.b.push_back(p); p->Make(f, bn++, at[i].second, 20 + i); p->PrepareToDock(t.s, DM_STANDARD); if (!i) { t.s->DockPane(p, DM_STANDARD, 0); t.r = X(p->GetPaneRow()); } else { CRect r = Ax(550, 0, 10, 20); t.s->ClientToScreen(r); t.r->AddPane(p, DM_STANDARD, r, FALSE); } }
  for (int i = 0; i < (int)at.size(); ++i) { CRect r = Ax(at[i].first, 0, at[i].second, 20 + i); t.b[i]->m_quiet = true; t.b[i]->SetWindowPos(0, r.left, r.top, r.Width(), r.Height(), SWP_NOZORDER, 0); t.b[i]->SetVirtualRect(r, FALSE); t.b[i]->m_quiet = false; }
  return t; }
void Resz(T& t, int w) { CRect r = Local(t.s, f); if (vert) r.bottom = r.top + w; else r.right = r.left + w; t.s->SetWindowPos(0, r.left, r.top, r.Width(), r.Height(), SWP_NOZORDER, 0); }
#define RUN(at, ...) { T t = Make at; HDWP h = 0; auto& b = t.b; auto* r = t.r; auto* s = t.s; (void)r; (void)s; int n = -7; CRect q; (void)n; puts("# " #at " " #__VA_ARGS__); g_log = true; { __VA_ARGS__; } g_log = false; if (n != -7) printf(" n=%d\n", n); DumpRow(r, s); s->DestroyWindow(); }
#define Q(...) (g_log = false, [&] { __VA_ARGS__; }(), g_log = true)
typedef std::vector<std::pair<int, int>> V;
struct S3 { LogSite* s; std::vector<Bar*> b; std::vector<RowX*> r; };
S3 Rows(DWORD al, int n = 3, int two = 1) { S3 t; vert = al & (CBRS_ALIGN_LEFT | CBRS_ALIGN_RIGHT); t.s = new LogSite; bn = 100; LogRow::No() = 0; char b[8]; sprintf(b, "S"); g_names[t.s] = b; t.s->Create(al | WS_VISIBLE | WS_CHILD, CRect(0, 0, 0, 0), f, 0, 0);
  for (int i = 0; i < n + two; ++i) { auto* p = new Bar; t.b.push_back(p); p->Make(f, bn++, 60 + i * 10, 20 + i); p->m_quiet = true; p->PrepareToDock(t.s, DM_STANDARD); if (i < n) { t.s->DockPane(p, DM_STANDARD, 0); t.r.push_back(X(p->GetPaneRow())); } else { CRect q = Ax(200, 20, 10, 20); t.s->ClientToScreen(q); t.r[1]->AddPane(p, DM_STANDARD, q); } p->UpdateVirtualRect(); p->m_quiet = false; } return t; }
#define SITE(al, ...) { S3 t = Rows(al); HDWP h = 0; auto& b = t.b; auto& r = t.r; auto* s = t.s; (void)r; (void)s; (void)h; int n = -7; CRect q; puts("@ " #__VA_ARGS__); g_log = true; { __VA_ARGS__; } g_log = false; if (n != -7) printf(" n=%d\n", n); Dump(s, "after"); s->DestroyWindow(); }
#define PP(i, o, l, st) Q(CRect z = Ax(o, 0, l, 10 + i); b[i]->SetWindowPos(0, z.left, z.top, 0, 0, SWP_NOSIZE | SWP_NOZORDER, 0))
Bar* Nb(int id, int cx, int cy, CDockSite* s = 0) { bool l = g_log; g_log = false; auto* z = new Bar; z->Make(f, id, cx, cy); if (s) z->PrepareToDock(s, DM_STANDARD); g_log = l; return z; }
int main(int argc, char**) { Start(); f = MakeFrame(); DWORD T = CBRS_ALIGN_TOP, L_ = CBRS_ALIGN_LEFT, B = CBRS_ALIGN_BOTTOM, R_ = CBRS_ALIGN_RIGHT;
 for (DWORD al : {T, L_, B, R_}) { printf("======== %x\n", al); vert = al & (L_ | R_);
  SITE(al, L("."));
  for (int z : {0, 5, 21, 22, 23, 30, 80}) for (int a = 0; a < 2; ++a) { printf("size %d adj %d", z, a); SITE(al, n = s->ResizeRow(r[1], z, a)); }
  SITE(al, s->ShowRow(r[1], FALSE, TRUE); s->ShowRow(r[1], TRUE, FALSE)); SITE(al, s->ShowRow(r[0], FALSE, FALSE); s->ShowRow(r[0], FALSE, FALSE); n = s->ResizeRow(r[0], 50, 1));
  SITE(al, s->SwapRows(r[0], r[2])); SITE(al, s->SwapRows(r[2], r[1])); SITE(al, s->SwapRows(r[1], r[2]));  SITE(al, s->SwapRows(r[1], r[1])); SITE(al, s->ShowRow(r[1], 0, 0); s->SwapRows(r[0], r[2]));
  SITE(al, s->RemoveRow(r[1])); SITE(al, s->ShowRow(r[1], 0, 0); s->RemoveRow(r[1]));
  SITE(al, s->RemovePane(b[1], DM_STANDARD)); SITE(al, s->RemovePane(b[1], DM_MOUSE); s->RemovePane(b[3], DM_MOUSE)); SITE(al, s->RemovePane(b[0], DM_UNKNOWN); L("%d %d", X(b[0])->m_pDockBarRow != 0, X(b[0])->m_pParentDockBar != 0)); SITE(al, s->RemovePane(Nb(140, 5, 5), DM_UNKNOWN));
  SITE(al, s->ShowPane(b[1], 0, 0, 0)); SITE(al, s->ShowPane(b[0], 0, 1, 0); s->ShowPane(b[0], 1, 1, 1)); SITE(al, n = s->ShowPane(Nb(140, 5, 5), 1, 0, 0)); SITE(al, n = s->ShowPane(0, 1, 0, 0));
  SITE(al, s->AdjustDockingLayout()); SITE(al, s->AdjustLayout()); SITE(al, s->FixupVirtualRects());
  SITE(al, auto* w = s->AddRow(X(s)->m_lstDockBarRows.GetHeadPosition(), 33); L("row %s", Nm(w))); SITE(al, auto* w = s->AddRow(0, 33); L("row %s", Nm(w))); SITE(al, auto* w = s->AddRow(X(s)->m_lstDockBarRows.FindIndex(1), 0)); SITE(al, s->ShowRow(r[1], 0, 0); s->AddRow(X(s)->m_lstDockBarRows.FindIndex(2), 7));
  SITE(al, POSITION p = 0; L("%s %d", Nm(X(s)->FindNextVisibleRow(p, FALSE)), p != 0)); SITE(al, POSITION p = 0; L("%s %d", Nm(X(s)->FindNextVisibleRow(p, TRUE)), p != 0));
  SITE(al, Q(s->SetWindowPos(0, 0, 0, 300, 200, SWP_NOMOVE | SWP_NOZORDER, 0)); CSize z = s->CalcFixedLayout(0, !vert); L("%d %d", z.cx, z.cy));
  SITE(al, r[1]->SetExtra(10, AFX_ROW_ALIGN_BOTTOM); r[1]->AddPane(Nb(150, 50, 15, s), DM_STANDARD)); SITE(al, r[1]->SetExtra(10, AFX_ROW_ALIGN_TOP); r[1]->AddPane(Nb(150, 50, 15, s), DM_STANDARD));
  SITE(al, n = s->ReplacePane(b[1], Nb(150, 50, 30, s))); SITE(al, n = s->ReplacePane(b[1], Nb(151, 50, 30, 0))); SITE(al, n = s->ReplacePane(Nb(152, 5, 5), b[1]));
  for (int m : {1, 2, 3, 4, 5}) { printf("method %d", m); SITE(al, auto* z = Nb(160, 50, 18, s); z->SetExclusiveRowMode(TRUE); CRect q1 = vert ? CRect(25, 50, 45, 100) : CRect(50, 25, 100, 45); s->ClientToScreen(q1); CPoint c = q1.TopLeft(); SetCursorPos(c.x, c.y); s->DockPane(z, (AFX_DOCK_METHOD)m, q1)); printf("method %d null", m); SITE(al, auto* z = Nb(160, 50, 18, s); b[1]->SetExclusiveRowMode(TRUE); CRect q1 = vert ? CRect(25, 50, 45, 100) : CRect(50, 25, 100, 45); s->ClientToScreen(q1); CPoint c = q1.TopLeft(); SetCursorPos(c.x, c.y); s->DockPane(z, (AFX_DOCK_METHOD)m, 0)); }
  for (int m : {1, 2, 3, 4}) for (int k : {0, 2, 7}) { printf("method %d recent row %d", m, k); SITE(al, auto* z = Nb(160, 50, 18, s); z->m_recentDockInfo.m_nRecentRowIndex = k; z->m_recentDockInfo.m_recentSliderInfo.m_rectDockedRect = vert ? CRect(3, 44, 20, 99) : CRect(44, 3, 99, 20); z->m_recentDockInfo.m_pRecentDockBarRow = k == 7 ? r[2] : k == 2 ? (CDockingPanesRow*)0x10 : 0; s->DockPane(z, (AFX_DOCK_METHOD)m, 0)); }
  for (int y : {-30, -3, 0, 10, 19, 20, 30, 45, 62, 66, 70, 75, 100}) { printf("mouse at %d", y); SITE(al, auto* z = Nb(160, 50, 18, s); CRect q1 = vert ? CRect(y, 50, y + 20, 100) : CRect(50, y, 100, y + 20); s->ClientToScreen(q1); CPoint c = q1.TopLeft(); SetCursorPos(c.x, c.y); s->DockPane(z, DM_MOUSE, 0)); }
 }
 puts("end"); DONE; }
