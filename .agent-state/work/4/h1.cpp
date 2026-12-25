#include "mdi.h"
void Run(int v) {
    CMDITabInfo i; if (v & 1) i.m_tabLocation = CMFCTabCtrl::LOCATION_BOTTOM; if (v & 8) i.m_nTabBorderSize = 0;  if (v&2) i.m_style=CMFCTabCtrl::STYLE_3D; if (v&4) i.m_bFlatFrame=FALSE;
    L("## bottom %d border0 %d 3d %d flatframe %d", v&1, !!(v&8), !!(v&2), !(v&4));
    Frame f; f.Open(TRUE, 1000, 700); f.EnableMDITabbedGroups(TRUE, i);
    Child* c[6]; const char* n[] = { "A","B","C","D","E","F" };
    for (int k = 0; k < 4; ++k) { c[k] = new Child(n[k]); c[k]->Open(f); }
    Upd(f); AreaX* a = AreaOf(f); a->MDITabNewGroup(!!(v&32)); Upd(f); ::SetWindowPos(f.m_hWndMDIClient,0,0,0,0,0,SWP_NOMOVE|SWP_NOSIZE|SWP_NOZORDER|SWP_FRAMECHANGED);
    CMFCTabCtrl *t = G(f,1), *o = G(f,0); CRect r = RP(o->m_hWnd); CRect ts; o->GetTabsRect(ts); CRect cl; o->GetClientRect(cl); L("  target " RF " tabs " RF " height %d first tab mid %d,%d", RA(r), RA(ts), o->GetTabsHeight(), TabMid(o,0).x, TabMid(o,0).y);
    CPoint m = TabMid(t, 0); Mouse(t, WM_LBUTTONDOWN, m);
    auto at = [&](int x, int y) { CPoint p(x, y); ::MapWindowPoints(o->m_hWnd, t->m_hWnd, &p, 1); Mouse(t, WM_MOUSEMOVE, p); CRect q = a->m_rectNewTabGroup; a->ScreenToClient(q); return q.IsRectEmpty() ? '.' : q.Height() < r.Height()*2/3 || q.Width()<r.Width()*2/3 ? 'n' : 'M'; };
    int y = TabMid(o,0).y; std::string s; for (int x = 0; x < 30; x += 1) s += at(x, y); s += "  "; for (int x = cl.right - 40; x < cl.right; x += 1) s += at(x, y); L("  x %s", s.c_str());
    s = ""; int top = (v&16) ? cl.bottom - 45 : 0; for (int k = 0; k < 45; ++k) s += at(100, top + k); L("  y %s", s.c_str());
    s = ""; for (int k = 0; k < 45; ++k) s += at(3, top + k); L("  y3 %s", s.c_str());
    Mouse(t, WM_LBUTTONUP, m, 0);
    while (CWnd* c = f.MDIGetActive()) c->DestroyWindow(); f.DestroyWindow();
}
START
for (int v : {0,1,17,3,19,2,32,33,49}) Run(v);
FINISH
