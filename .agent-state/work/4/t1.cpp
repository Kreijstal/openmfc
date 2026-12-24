#include "mdi.h"
START
for (int mode = 0; mode < 2; ++mode) { Frame f; f.Open(TRUE, 1000, 700); CMDITabInfo i; if (mode) f.EnableMDITabbedGroups(TRUE, i); else f.EnableMDITabs(TRUE, FALSE); const char* n[] = { "A","Beta doc","Gamma","D" }; for (int k = 0; k < 4; ++k) (new Child(n[k]))->Open(f); Upd(f);
 CMFCTabCtrl* t = mode ? G(f, 0) : &AreaOf(f)->m_wndTab; auto R = [&](const char* w) { std::string s; for (int k = 0; k < t->GetTabsNum(); ++k) { CRect r; t->GetTabRect(k, r); char b[90]; sprintf(b, " %s%s(%d..%d)", k == t->GetActiveTab() ? "*" : "", N(t->GetTabWnd(k)), r.left, r.right); s += b; } L("%s:%s", w, s.c_str()); }; R("start");
 for (int start : { 0, 3 }) { CRect r; CPoint p = TabMid(t, start); Mouse(t, WM_LBUTTONDOWN, p); R("down"); std::string last; int to = start ? 0 : 200, st = start ? -1 : 1; for (int x = p.x; x != to; x += st) { Mouse(t, WM_MOUSEMOVE, CPoint(x, p.y)); std::string s; for (int k = 0; k < t->GetTabsNum(); ++k) s += *N(t->GetTabWnd(k)); if (s != last) { L(" x %d: %s", x, s.c_str()); last = s; } } Mouse(t, WM_LBUTTONUP, CPoint(to, p.y), 0); R("up"); }
 f.DestroyWindow(); }
FINISH
