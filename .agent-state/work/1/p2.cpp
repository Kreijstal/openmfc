#include "dock.h"
#include <afxrebar.h>
#include <afxdockablepane.h>
App app;
struct DP : CDockablePane {};
int main() { Start(); auto* f = MakeFrame();
  // side
  { CRect r(100, 100, 200, 160); for (int y : {98, 100, 101, 105, 115, 129, 130, 131, 145, 155, 159, 160, 162}) { for (int x : {95, 99, 100, 101, 110, 125, 149, 150, 151, 175, 190, 199, 200, 201, 205}) printf("%3d", CDockSite::RectSideFromPoint(r, CPoint(x, y))); puts(""); }
    CRect q(10, 10, 30, 90); for (int y = 8; y < 94; y += 5) { for (int x = 7; x < 34; x += 2) printf("%3d", CDockSite::RectSideFromPoint(q, CPoint(x, y))); puts(""); }
    CRect e(5, 5, 5, 5), n(30, 30, 10, 10); printf("empty %d inv %d\n", CDockSite::RectSideFromPoint(e, CPoint(5, 5)), CDockSite::RectSideFromPoint(n, CPoint(20, 12))); }
  LogSite* st[4]; DWORD al[] = {CBRS_ALIGN_TOP, CBRS_ALIGN_LEFT, CBRS_ALIGN_BOTTOM, CBRS_ALIGN_RIGHT}; const char* nm[] = {"T", "L", "B", "R"};
  for (int i = 0; i < 4; ++i) { st[i] = new LogSite; g_names[st[i]] = nm[i]; DO(st[i]->Create(al[i] | WS_VISIBLE | WS_CHILD, CRect(i, 10, 50, 60), f, 0x12345, 0)); printf("ctl %x style %x ex %x st %x cb %x rows %d\n", st[i]->GetDlgCtrlID(), st[i]->GetStyle(), st[i]->GetExStyle(), X(st[i])->m_dwStyle, X(st[i])->m_dwControlBarStyle, st[i]->GetDockSiteRowsList().GetCount()); Dump(st[i], "c"); }
  { LogSite z; g_names[&z] = "Z"; DO(z.CreateEx(WS_EX_CLIENTEDGE, WS_CHILD, CRect(1, 2, 30, 40), f, 0, 0)); printf("ctl %x style %x ex %x\n", z.GetDlgCtrlID(), z.GetStyle(), z.GetExStyle()); z.m_msgs = true; DO(z.DestroyWindow()); }
  { LogSite* z = new LogSite; g_names[z] = "Z2"; DO(z->Create(CBRS_ALIGN_TOP | CBRS_ALIGN_LEFT | WS_CHILD, CRect(1, 2, 30, 40), f, 0, 0)); printf("ctl %x style %x\n", z->GetDlgCtrlID(), z->GetStyle()); DO(z->DestroyWindow()); }
  for (int o = 0; o < 2; ++o) { auto* s = st[o]; printf("==== site %s\n", nm[o]); auto* c = X(s);
    Bar* b = new Bar[7]; for (int i = 0; i < 7; ++i) { b[i].Make(f, 100 * (o + 1) + i, 80 + i * 10, 20 + i * 2); }
    for (int i = 0; i < 5; ++i) s->DockPane(&b[i], DM_STANDARD, 0);
    Dump(s, "five"); CRect r; { CDockingPanesRow* w = (CDockingPanesRow*)c->m_lstDockBarRows.GetHead(); w->GetWindowRect(r); s->ScreenToClient(r); printf("rowrect %s\n", R(r)); w->GetClientRect(r); printf("client %s\n", R(r)); CRect g(5, 6, 7, 80); w->ScreenToClient(g); CRect g2(5, 6, 7, 80); s->ScreenToClient(g2); printf("s2c %d %d %d %d\n", g.left - g2.left, g.top - g2.top, g.right - g2.right, g.bottom - g2.bottom); w->GetAvailableSpace(r); printf("space %s\n", R(r)); }
    s->ShowPane(&b[2], FALSE, FALSE, FALSE); Dump(s, "hidden 2");
    CDockingPanesRow* rows[5]; int n = 0; for (POSITION p = c->m_lstDockBarRows.GetHeadPosition(); p;) rows[n++] = (CDockingPanesRow*)c->m_lstDockBarRows.GetNext(p);
    for (int i = 0; i < n; ++i) printf("last %d ix %d\n", s->IsLastRow(rows[i]), s->FindRowIndex(rows[i])); printf("ix0 %d ix? %d last0 %d\n", s->FindRowIndex(0), s->FindRowIndex((CDockingPanesRow*)s), s->IsLastRow(0));
    for (int i = 0; i < 6; ++i) printf("row of %d %s id %d\n", i, Nm(c->RowFromPane(&b[i])), s->FindPaneByID(100 * (o + 1) + i) != 0); printf("%s\n", Nm(c->RowFromPane(0)));
    s->ShowWindow(SW_SHOW);
    for (int k = -6; k < 126; k += 3) { CPoint p = o ? CPoint(k, 4) : CPoint(4, k); s->ClientToScreen(&p); bool outer = false, outer2 = true; auto* w = c->RowFromPoint(p, outer); auto* w2 = c->RowFromPoint(p, outer2); auto* q = s->PaneFromPoint(p); printf(" %d:%s%d%d %s/%d", k, Nm(w), outer, outer2, Nm(q), w == w2); } puts("");
    { CPoint p = o ? CPoint(14, 400) : CPoint(800, 14); s->ClientToScreen(&p); bool x = false; printf("beyond %s %d %s\n", Nm(c->RowFromPoint(p, x)), x, Nm(s->PaneFromPoint(p))); p = o ? CPoint(14, 95) : CPoint(95, 14); s->ClientToScreen(&p); printf("beside %s %d %s\n", Nm(c->RowFromPoint(p, x)), x, Nm(s->PaneFromPoint(p))); }
    DO(c->RowFromPoint(CPoint(0, 0), *new bool(false))); DO(s->PaneFromPoint(CPoint(5, 5)));
    for (int fw = 0; fw < 2; ++fw) { POSITION p = fw ? c->m_lstDockBarRows.GetHeadPosition() : c->m_lstDockBarRows.GetTailPosition(); while (p) { POSITION was = p; auto* w = c->FindNextVisibleRow(p, fw); printf(" next%d %s from %d to %d", fw, Nm(w), s->Ix(was), p ? s->Ix(p) : -9); if (!w || p == was) break; } puts(""); }
    { POSITION p = 0; printf("null pos %s\n", Nm(c->FindNextVisibleRow(p, 1))); }
    for (CRect q : {CRect(0, 0, 10, 10), CRect(0, 0, 596, 20), CRect(0, 22, 596, 46), CRect(0, 42, 200, 60), CRect(0, 20, 596, 42), CRect(0, 20, 5, 42), CRect(10, 1000, 20, 1010), CRect(20, 0, 42, 300), CRect(20, 0, 42, 396), CRect(0,0,0,0)}) printf(" byrect %s %s", R(q), Nm(c->FindRowByRect(q))); puts("");
    for (int i = 0; i < n; ++i) { CRect q; rows[i]->GetClientRect(q); CRect w; rows[i]->GetWindowRect(w); printf(" by client %s, window %s", Nm(c->FindRowByRect(q)), Nm(c->FindRowByRect(w))); } puts(""); DO(c->FindRowByRect(CRect(0, 0, 1, 1)));
    CRect wr; s->GetWindowRect(wr); for (CRect q : {CRect(wr), CRect(wr.left + 5, wr.top + 5, wr.left + 25, wr.top + 25), CRect(wr.left - 5, wr.top - 7, wr.left + 25, wr.top + 25), CRect(wr.right - 5, wr.bottom - 7, wr.right + 25, wr.bottom + 25), CRect(wr.left - 50, wr.top - 70, wr.left - 5, wr.top - 5), CRect(wr.right + 3, wr.top + 3, wr.right + 9, wr.top + 9), CRect(0,0,0,0), CRect(wr.left-5,wr.top-6,wr.right+7,wr.bottom+8), CRect(wr.left+3,wr.bottom+3,wr.left+9,wr.bottom+20)}) { CPoint d(77, 88); BOOL z = s->IsRectWithinDockSite(q, d); printf(" within %d (%d,%d)", z, d.x, d.y); } puts("");
    for (int st1 = 0; st1 < 2; ++st1) for (int h = 0; h < 2; ++h) { CSize z = s->CalcFixedLayout(st1, h); printf(" fixed %d %d: %d %d", st1, h, z.cx, z.cy); } puts(""); DO(s->CalcFixedLayout(0, 1)); DO(s->CalcFixedLayout(1, 0));
    CRect q(5, 6, 50, 60); DO(c->CalcWindowRect(q, 0)); puts(R(q));
    CDockSite other; CPane* gen = (CPane*)CPane::CreateObject(); CDockablePane* dp = new CDockablePane; CMFCReBar rb; CMFCToolBar tb; CMFCStatusBar sb;
    printf("accept %d %d %d %d %d %d\n", s->CanAcceptPane(&other), s->CanAcceptPane(gen), s->CanAcceptPane(dp), s->CanAcceptPane(&rb), s->CanAcceptPane(&tb), s->CanAcceptPane(&sb));
    X(&b[1])->m_bDragMode = TRUE; printf("drag %d", s->IsDragMode()); DO(s->IsDragMode()); X(&b[1])->m_bDragMode = FALSE; printf("drag %d\n", s->IsDragMode()); DO(s->IsDragMode());
    DO(s->CanAcceptPane(&b[0]));
    printf("ids %d\n", s->GetDockSiteID());
  }
  for (int o = 0; o < 4; ++o) for (int im = 0; im < 2; ++im) { CRect res(1, 2, 3, 4); DO(st[o]->AlignDockSite(CRect(10, 20, 400, 300), res, im)); printf("align %s %d %s\n", nm[o], im, R(res)); Dump(st[o], "al"); }
  DO(st[0]->OnSetWindowPos(&CWnd::wndTop, CRect(3, 4, 300, 90), SWP_NOZORDER)); Dump(st[0], "osw"); DO(st[1]->OnSetWindowPos(&CWnd::wndBottom, CRect(3, 4, 30, 90), SWP_NOZORDER | SWP_NOMOVE)); Dump(st[1], "osw");
  DO(st[0]->ResizeDockSite(250, 77)); Dump(st[0], "rds"); DO(st[1]->ResizeDockSite(55, 200)); Dump(st[1], "rds"); DO(st[2]->ResizeDockSite(55, 200)); Dump(st[2], "rds"); DO(st[3]->ResizeDockSite(55, 200)); Dump(st[3], "rds"); DO(X(st[3])->ResizeDockSite(55, 200));
  for (int o = 0; o < 4; ++o) for (int a = 0; a < 2; ++a) { DO(X(st[o])->ResizeDockSiteByOffset(9, a)); Dump(st[o], "off"); DO(X(st[o])->ResizeDockSiteByOffset(-4, a)); Dump(st[o], "off"); DO(X(st[o])->ResizeDockSiteByOffset(0, a)); }
  DONE; }
