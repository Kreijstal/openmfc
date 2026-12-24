#include "mdi.h"
void Z(Frame& f, const char* w, BOOL vert) { AreaX* a = AreaOf(f); std::string s; int t = 0; for (int i = 0; i < a->m_lstTabbedGroups.GetCount(); ++i) { CRect r = RP(G(f, i)->m_hWnd); int d = vert ? r.Width() : r.Height(); char b[30]; sprintf(b, " %d", d); s += b; t += d; } CRect c = RP(f.m_hWndMDIClient); L("%-14s total %d sum %d:%s  rest %d", w, vert ? c.Width() : c.Height(), t, s.c_str(), a->m_nTotalResizeRest); }
void Size(Frame& f, int w, int h) { f.SetWindowPos(0, 0, 0, w, h, SWP_NOZORDER | SWP_NOMOVE); Pump(); }
void Run(BOOL vert) {
    L("######## vert %d", vert);
    Frame f; f.Open(TRUE, 1000, 1000); CMDITabInfo i; f.EnableMDITabbedGroups(TRUE, i);
    Child* c[8]; const char* n[] = { "A","B","C","D","E","F","G","H" };
    for (int k = 0; k < 8; ++k) { c[k] = new Child(n[k]); c[k]->Open(f); }
    Upd(f); AreaX* a = AreaOf(f); L("margins %d %d", a->m_nResizeMargin, a->m_nNewGroupMargin);
    a->MDITabNewGroup(vert); Z(f, "new1", vert);
    a->UpdateMDITabbedGroups(FALSE); Z(f, "update", vert);
    f.MDIActivate(c[0]); Z(f, "act", vert); a->MDITabNewGroup(vert); Z(f, "new2", vert);
    a->UpdateMDITabbedGroups(FALSE); Z(f, "update", vert); f.RecalcLayout(); Z(f, "recalc", vert);
    f.MDIActivate(c[1]); a->MDITabNewGroup(vert); Z(f, "new3", vert);
    f.MDIActivate(c[2]); a->MDITabNewGroup(vert); Z(f, "new4", vert);
    f.MDIActivate(c[3]); a->MDITabNewGroup(vert); Z(f, "new5", vert);
    int szs[] = { 1010, 1011, 1012, 1013, 1017, 1000, 777, 1234, 900, 899, 898, 500, 640, 1100, 1300 };
    for (int s : szs) { Size(f, s, s); char b[20]; sprintf(b, "size %d", s); Z(f, b, vert); }
    c[1]->SendMessage(WM_CLOSE); Pump(); Z(f, "close B", vert);
    c[0]->SendMessage(WM_CLOSE); Pump(); Z(f, "close A", vert);
    c[7]->SendMessage(WM_CLOSE); Pump(); Z(f, "close H", vert);
    f.DestroyWindow();
}
START
Run(1); Run(0);
FINISH
