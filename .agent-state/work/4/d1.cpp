#include "mdi.h"
Frame* pf;
void Drag(CMFCTabCtrl* t, int i, std::initializer_list<CPoint> clientPts, const char* w, bool up = true) {
    L("#### drag %s", w); g_msgs = true; CPoint p = TabMid(t, i); HWND th = t->m_hWnd;
    L(" down"); Mouse(t, WM_LBUTTONDOWN, p); L("  capture %s", NH(::GetCapture()));
    CPoint last = p; for (CPoint q : clientPts) { CPoint s = q; ::MapWindowPoints(pf->m_hWndMDIClient, th, &s, 1); L(" move %d,%d", q.x, q.y); Mouse(t, WM_MOUSEMOVE, s); last = s; L("  capture %s cursor %s", NH(::GetCapture()), ::GetCursor() == ::LoadCursor(0, IDC_ARROW) ? "arrow" : ::GetCursor() == ::LoadCursor(0, IDC_NO) ? "no" : "other"); AreaX* a = AreaOf(*pf); L("  newrect " RF " newvert %d", RA(a->m_rectNewTabGroup), a->m_bNewVericalGroup); }
    if (up) { L(" up"); Mouse(t, WM_LBUTTONUP, last, 0); } else { L(" cancel"); ::SendMessage(th, WM_CANCELMODE, 0, 0); }
    g_msgs = false; Pump(); S(*pf, w);
}
void Run(BOOL vert) {
    L("######## vert %d", vert);
    Frame f; pf = &f; f.Open(TRUE, 1000, 700); CMDITabInfo i; f.EnableMDITabbedGroups(TRUE, i);
    Child* c[8]; const char* n[] = { "A","B","C","D","E","F","G","H" };
    for (int k = 0; k < 6; ++k) { c[k] = new Child(n[k]); c[k]->Open(f); }
    Upd(f); AreaX* a = AreaOf(f); a->MDITabNewGroup(vert); Pump(); S(f, "start");
    Watch(f.m_hWndMDIClient, "client"); Watch(f.m_hWnd, "frame");
    CRect g1 = RP(G(f, 0)->m_hWnd), g2 = RP(G(f, 1)->m_hWnd);
    Drag(G(f, 0), 1, { CPoint(g1.CenterPoint()), CPoint(g2.left + 20, g2.top + 10), CPoint(g2.CenterPoint()) }, "B to second");
    Drag(G(f, 0), 0, { CPoint(g1.left + 20, g1.top + 10), CPoint(g1.CenterPoint()), CPoint(g1.left + 5, g1.CenterPoint().y), CPoint(g1.right - 5, g1.CenterPoint().y), CPoint(g1.CenterPoint().x, g1.bottom - 5) }, "A to own bottom");
    Drag(G(f, 0), 0, { CPoint(g1.right - 5, g1.CenterPoint().y) }, "to own right");
    Drag(G(f, 0), 0, { CPoint(-50, -50) }, "outside");
    Drag(G(f, 0), 0, { CPoint(g1.CenterPoint()) }, "cancelled", false);
    f.DestroyWindow();
}
START
Run(1); Run(0);
FINISH
