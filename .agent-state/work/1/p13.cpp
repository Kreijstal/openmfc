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
int main(int argc, char**) { Start(); f = MakeFrame(); vert = false; auto P = [&](int x) { return CPoint(x, 0); }; V a = {{0, 100}, {100, 80}, {180, 60}, {300, 50}}, c = {{20, 100}, {130, 80}, {250, 60}, {400, 50}};
 for (int v1 : {-70, -20, -5, 5, 20, 70}) for (int d : {9, 40, -9, -40}) for (int fw = 0; fw < 2; ++fw) { printf("virt %d d %d fw %d ", v1, d, fw); RUN((a), Q(for (int i = 0; i < 4; ++i) { CRect z = X(b[i])->m_rectVirtual; z.OffsetRect(v1, 0); b[i]->SetVirtualRect(z, 0); }); P_MoveTrailing(r, fw ? r->m_lstControlBars.GetTailPosition() : r->m_lstControlBars.GetHeadPosition(), P(d), fw, fw ? b[3] : b[0], h)); RUN((c), Q(CRect z = X(b[1])->m_rectVirtual; z.OffsetRect(v1, 0); b[1]->SetVirtualRect(z, 0)); P_MoveTrailing(r, fw ? r->m_lstControlBars.GetTailPosition() : r->m_lstControlBars.GetHeadPosition(), P(d), fw, 0, h)); }
 // allowed offset, clamp
 for (int d : {5, 100, 226, 300, 500}) RUN((a), r->MovePane(b[1], P(d), 0, h)); for (int d : {-5, -100, -500}) RUN((c), r->MovePane(b[2], P(d), 1, h)); for (int d : {5, 100, 226, 300, 500}) RUN((a), r->MovePane(b[0], P(d), 1, h)); 
 for (int n1 : {5, -5, 30, -30, 400, -400}) { RUN((c), r->MovePane(b[1], n1, false, h)); }
 for (int fw = 0; fw < 2; ++fw) for (CRect q1 : {CRect(10, 20, 30, 50), CRect(-5, -7, -30, 9), CRect(0, 0, 0, 0)}) { CPoint p(7, 8); S3 t = Rows(CBRS_ALIGN_TOP); P_OffsetFromRect(t.r[0], q1, p, fw); printf("off %d,%d\n", p.x, p.y); t = Rows(CBRS_ALIGN_LEFT); P_OffsetFromRect(t.r[0], q1, p, fw); printf("off %d,%d\n", p.x, p.y); }
 puts("end"); DONE; }
