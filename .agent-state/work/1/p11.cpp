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
int main(int argc, char**) { Start(); f = MakeFrame(); vert = false; auto P = [&](int x) { return CPoint(x, 0); };
 std::vector<V> sets = {{{0, 100}, {100, 80}, {180, 60}, {300, 50}}, {{50, 100}, {150, 80}, {240, 60}, {300, 50}}, {{0, 100}, {60, 80}, {200, 60}, {400, 50}}, {{40, 100}, {145, 80}, {225, 60}, {546, 50}}};
 for (auto& a : sets) { puts("======== horz set");
  for (int k = 0; k < 4; ++k) for (int d : {5, 25, 70, 130, 400, -5, -25, -70, -130, -400}) { printf("k %d d %d ", k, d); RUN((a), r->MovePane(b[k], P(d), FALSE, h)); printf("k %d d %d SW ", k, d); RUN((a), r->MovePane(b[k], P(d), TRUE, h)); }
  for (int k = 0; k < 4; ++k) for (int j = 0; j < 5; ++j) for (int d : {9, -9}) for (int fw = 0; fw < 2; ++fw) { printf("k %d skip %d d %d fw %d ", k, j, d, fw); RUN((a), P_MoveTrailing(r, r->m_lstControlBars.Find(b[k]), P(d), fw, j == 4 ? 0 : b[j], h)); }
  for (int k = 0; k < 4; ++k) for (int lo : {0, 60, 120, 250}) for (int d : {30, -30}) for (int sw = 0; sw < 2; ++sw) { printf("k %d rect %d d %d sw %d ", k, lo, d, sw); RUN((a), n = r->CheckPanes(*new CRect(CPoint(lo + 2, 2), CSize(100, 20)), b[k], d > 0, P(d), sw, h)); }
 }
 puts("end"); DONE; }
