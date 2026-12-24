#include "mdi.h"
void NameG(Frame& f) { static char b[80][8]; static int k; for (int i = 0; i < 8; ++i) { CMFCTabCtrl* t = G(f, i); if (t && !names.count(t)) { sprintf(b[k], "g%d", k); names[t] = b[k++]; } } }
WPARAM gw; LPARAM gl; 
LRESULT CALLBACK FW(HWND h, UINT m, WPARAM w, LPARAM l, UINT_PTR, DWORD_PTR) { if (m == AFX_WM_ON_MOVETOTABGROUP) { L("  frame MOVETOTABGROUP w %s l %s", NH((HWND)w) , NH((HWND)l)); L("    as pointers %s %s", N((void*)w), N((void*)l)); } return DefSubclassProc(h, m, w, l); }
void Drop(Frame& f, int g, CPoint to, const char* w) { NameG(f); CMFCTabCtrl* t = G(f, g); L("drop %s: %s active tab %d to %d,%d", w, N(t), t->GetActiveTab(), to.x, to.y); Mouse(t, WM_LBUTTONDOWN, TabMid(t, t->GetActiveTab())); CPoint p = to; ::MapWindowPoints(f.m_hWndMDIClient, t->m_hWnd, &p, 1); Mouse(t, WM_MOUSEMOVE, p); Mouse(t, WM_LBUTTONUP, p, 0); Pump(); NameG(f); S(f, w); CRect n = AreaOf(f)->m_rectNewTabGroup; L("  rect after " RF " capture %d", RA(n), ::GetCapture() != 0); }
CPoint Hdr(Frame& f, int g) { CRect r = RP(G(f, g)->m_hWnd); return CPoint(r.left + 10, r.top + 10); }
CPoint RightOf(Frame& f, int g) { CRect r = RP(G(f, g)->m_hWnd); return CPoint(r.right - 8, r.CenterPoint().y); }
CPoint BottomOf(Frame& f, int g) { CRect r = RP(G(f, g)->m_hWnd); return CPoint(r.CenterPoint().x, r.bottom - 8); }
START
{ Frame f; f.Open(TRUE, 1000, 700); CMDITabInfo i; f.EnableMDITabbedGroups(TRUE, i); Child* c[8]; const char* n[] = { "A","B","C","D","E","F" }; for (int k = 0; k < 6; ++k) { c[k] = new Child(n[k]); c[k]->Open(f); } Upd(f); SetWindowSubclass(f, FW, 9, 0); AreaX* a = AreaOf(f);
  Drop(f, 0, RightOf(f, 0), "F right"); Drop(f, 0, RightOf(f, 1), "E right of g1"); Drop(f, 0, Hdr(f, 2), "D to E's"); Drop(f, 2, Hdr(f, 0), "from g2 to g0"); Drop(f, 1, Hdr(f, 0), "last one of g1 to g0"); Drop(f, 0, CPoint(300, 300), "centre"); f.ctx = FALSE; Drop(f, 0, CPoint(300, 300), "centre, FALSE");
  L("api"); f.MDIActivate(c[0]); a->MDITabNewGroup(FALSE); Pump(); NameG(f); S(f, "new"); a->MDITabMoveToNextGroup(); Pump(); S(f, "next"); f.DestroyWindow(); }
{ Frame f; f.Open(TRUE, 1000, 700); CMDITabInfo i; i.m_bReuseRemovedTabGroups = TRUE; f.EnableMDITabbedGroups(TRUE, i); Child* c[8]; const char* n[] = { "A","B","C","D","E","F" }; for (int k = 0; k < 6; ++k) { c[k] = new Child(n[k]); c[k]->Open(f); } Upd(f); NameG(f); AreaX* a = AreaOf(f);
  Drop(f, 0, BottomOf(f, 0), "F bottom"); Drop(f, 0, BottomOf(f, 0), "E bottom of g0"); Drop(f, 1, Hdr(f, 0), "back"); a->MDITabNewGroup(TRUE); Pump(); NameG(f); S(f, "reused"); a->RemoveTabGroup(G(f, 0)); Pump(); S(f, "removed first");  a->MDITabNewGroup(TRUE); Pump(); NameG(f); S(f, "again"); f.DestroyWindow(); }
FINISH
