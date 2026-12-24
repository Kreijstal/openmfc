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
int main(int argc, char**) { Start(); f = MakeFrame(); vert = false; auto P = [&](int x) { return CPoint(x, 0); }; V a = {{0, 100}, {100, 80}, {180, 60}, {300, 50}};
 auto F = [&](std::vector<Bar*>& b) { std::string t; for (auto* x : b) t += x->m_bDisableMove ? '1' : '0'; L("flags %s", t.c_str()); };
 RUN((a), F(b); P_Resolve(r, b[1], true, h); F(b)); RUN((a), Q(r->MovePane(b[0], 30, h)); F(b); P_Resolve(r, b[0], true, h); F(b)); RUN((a), r->MovePane(b[1], 30, true, h); F(b)); RUN((a), r->MovePane(b[1], 30, h); F(b)); RUN((a), r->MovePane(b[1], CRect(3, 4, 55, 66), h); F(b)); RUN((a), P_Shift(r, b[0], 30, TRUE); F(b));
 RUN((a), r->CheckPanes(*new CRect(62, 2, 162, 22), b[3], true, P(30), 0, h); F(b)); RUN((a), r->CheckPanes(*new CRect(62, 2, 162, 22), b[3], true, P(30), 1, h); F(b)); RUN((a), r->CheckPanes(*new CRect(62, 2, 162, 22), b[0], false, P(30), 0, h); F(b)); RUN((a), r->CheckPanes(*new CRect(62, 2, 162, 22), b[0], false, P(30), 1, h); F(b));
 RUN((a), r->MovePane(b[1], P(30), 0, h); F(b)); RUN((a), r->MovePane(b[1], P(-30), 0, h); F(b)); RUN((a), r->ArrangePanes(0); F(b)); RUN((a), r->RepositionPanes(q = CRect(0, 0, 300, 20)); F(b));
 for (int k = 0; k < 4; ++k) for (int fw = 0; fw < 2; ++fw) { printf("k %d fw %d ", k, fw); RUN((a), b[0]->m_bDisableMove = b[1]->m_bDisableMove = b[2]->m_bDisableMove = b[3]->m_bDisableMove = true; P_MoveTrailing(r, r->m_lstControlBars.Find(b[k]), P(fw ? 9 : -9), fw, b[1], h); F(b)); printf("ResolveX k %d fw %d", k, fw); RUN((V{{0, 100}, {60, 80}, {90, 60}, {120, 50}}), b[k]->m_bDisableMove = true; P_Resolve(r, b[1], fw, h); F(b)); }
 RUN((a), for (auto* x : b) x->m_bDisableMove = true; r->ArrangePanes(b[1]); F(b)); RUN((V{{0, 100}, {60, 80}, {90, 60}, {120, 50}}), for (auto* x : b) x->m_bDisableMove = true; r->ArrangePanes(b[1]); F(b)); RUN((V{{0, 100}, {60, 80}, {90, 60}, {120, 50}}), for (auto* x : b) x->m_bDisableMove = true; r->MovePane(b[1], P(30), 0, h); F(b));
 RUN((a), for (auto* x : b) x->m_bDisableMove = true; r->CheckPanes(*new CRect(62, 2, 162, 22), b[3], true, P(30), 0, h); F(b)); RUN((a), b[0]->m_bDisableMove = true; r->CheckPanes(*new CRect(62, 2, 162, 22), b[3], true, P(30), 0, h); F(b));
 puts("end"); DONE; }
