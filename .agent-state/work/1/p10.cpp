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
 for (DWORD al : {T, B, R_}) for (int hh : {4, 40}) { printf("== al %x h %d:", al, hh); for (int y = -404; y < 500; y += 7) { S3 t = Rows(al); vert = al == R_; auto* z = Nb(160, 50, 18, t.s); CRect q = vert ? CRect(y, 50, y + hh, 100) : CRect(50, y, 100, y + hh); t.s->DockPane(z, DM_RECT, q); X(t.s); int k = t.s->FindRowIndex(z->GetPaneRow()); static int last = -1; if (k != last || y == -404) printf(" %d:%d", y, k); last = k; t.s->DestroyWindow(); } puts(""); }
 for (DWORD al : {T, L_, B, R_}) { printf("======== %x\n", al); vert = al & (L_ | R_);
  auto P = [&](int a, int o) { return vert ? CPoint(o, a) : CPoint(a, o); }; auto In_ = [&](int a, int o) { CPoint c = vert ? CPoint(o, a) : CPoint(a, o); g_frame->ClientToScreen(&c); return c; };
  SITE(al, L("."));
  for (int drag = 0; drag < 2; ++drag) for (int im = 0; im < 2; ++im) for (CPoint o : {CPoint(0, 0), CPoint(5, 0), CPoint(-5, 0), CPoint(150, 0), CPoint(30, 3), CPoint(0, 8), CPoint(0, -8), CPoint(0, 22), CPoint(0, -24), CPoint(5, 60), CPoint(0, -90), CPoint(0, 300)}) for (int k : {0, 1, 3, 2}) { CPoint of = P(o.x, o.y); printf("drag %d im %d off %d,%d bar %d", drag, im, o.x, o.y, k); SITE(al, X(b[k])->m_bDragMode = drag; X(b[k])->SetDockingMode(im ? DT_IMMEDIATE : DT_STANDARD); CRect w; b[k]->GetWindowRect(w); CPoint c = w.CenterPoint() + of; ::SetCursorPos(c.x, c.y); X(b[k])->m_rectDragImmediate = w; n = s->MovePane(b[k], MK_LBUTTON, of); Q(MSG m; while (PeekMessage(&m, 0, 0, 0, PM_REMOVE)) DispatchMessage(&m)); L("float %d", b[k]->IsFloating()); if (b[k]->IsFloating()) { CRect y; b[k]->GetParent()->GetWindowRect(y); L("%s", R(y)); b[k]->GetParent()->ShowWindow(0); }); }
 }
 puts("end"); DONE; }
