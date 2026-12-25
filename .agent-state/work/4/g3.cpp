#include "mdi.h"
void Z(Frame& f, const char* w, BOOL vert) { AreaX* a = AreaOf(f); std::string s; for (int i = 0; i < a->m_lstTabbedGroups.GetCount(); ++i) { CRect r = RP(G(f, i)->m_hWnd); char b[30]; sprintf(b, " %d-%d", vert?r.left:r.top, vert?r.right:r.bottom); s += b; } L("  %-8s%s", w, s.c_str()); }
void Run(BOOL vert, int v) {
    CMDITabInfo i; if (v & 1) i.m_tabLocation = CMFCTabCtrl::LOCATION_TOP; if (v & 2) i.m_bTabIcons = TRUE; if (v & 4) i.m_bReuseRemovedTabGroups = TRUE; if (v & 8) i.m_nTabBorderSize = 0;
    L("## vert %d top %d icons %d reuse %d border0 %d", vert, v&1, !!(v&2), !!(v&4), !!(v&8));
    Frame f; f.Open(TRUE, 1000, 1000); f.EnableMDITabbedGroups(TRUE, i);
    Child* c[6]; const char* n[] = { "A","B","C","D","E","F" };
    for (int k = 0; k < 6; ++k) { c[k] = new Child(n[k]); c[k]->Open(f); }
    Upd(f); AreaX* a = AreaOf(f);
    a->MDITabNewGroup(vert); Upd(f); Z(f, "new1", vert);
    f.MDIActivate(c[0]); a->MDITabNewGroup(vert); Z(f, "new2", vert); Upd(f); Z(f, "upd", vert);
    f.MDIActivate(c[1]); a->MDITabNewGroup(vert); Z(f, "new3", vert); Upd(f); Z(f, "upd", vert);
    f.MDIActivate(c[5]);  f.MDIActivate(c[2]); a->MDITabNewGroup(vert); Z(f, "new4", vert);
    while (CWnd* c = f.MDIGetActive()) c->DestroyWindow(); f.DestroyWindow();
}
START
for (int v : {0,1,2,4,8}) Run(1, v); Run(0,0); Run(0,2);
FINISH
