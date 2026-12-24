#include "mdi.h"
void Run(BOOL vert) {
    L("######## vert %d", vert);
    Frame f; f.Open(); CMDITabInfo i; f.EnableMDITabbedGroups(TRUE, i);
    Child* c[6]; const char* n[] = { "A","B","C","D","E","F" };
    for (int k = 0; k < 5; ++k) { c[k] = new Child(n[k]); c[k]->Open(f); }
    Upd(f); S(f, "five");
    AreaX* a = AreaOf(f);
    a->MDITabNewGroup(vert); S(f, "new group from E"); Pump(); S(f, "pumped");
    f.MDIActivate(c[1]); S(f, "act B");
    a->MDITabNewGroup(vert); Pump(); S(f, "new group from B");
    a->MDITabMoveToNextGroup(TRUE); Pump(); S(f, "B next");
    a->MDITabMoveToNextGroup(FALSE); Pump(); S(f, "B prev");
    f.MDIActivate(c[0]); Pump(); a->MDITabNewGroup(!vert); Pump(); S(f, "other direction from A");
    a->MDITabMoveToNextGroup(FALSE); Pump(); S(f, "A prev");
    f.MDINext(); Pump(); S(f, "MDINext");
    f.MDINext(); Pump(); S(f, "MDINext");
    f.MDIPrev(); Pump(); S(f, "MDIPrev");
    f.SetWindowPos(0, 0, 0, 1000, 700, SWP_NOZORDER | SWP_NOMOVE); Pump(); S(f, "bigger");
    f.SetWindowPos(0, 0, 0, 640, 500, SWP_NOZORDER | SWP_NOMOVE); Pump(); S(f, "smaller");
    f.SetWindowPos(0, 0, 0, 90, 120, SWP_NOZORDER | SWP_NOMOVE); Pump(); S(f, "tiny");
    f.SetWindowPos(0, 0, 0, 800, 600, SWP_NOZORDER | SWP_NOMOVE); Pump(); S(f, "back");
    f.MDIMaximize(c[2]); Pump(); S(f, "max C");
    f.MDIRestore(c[2]); Pump(); S(f, "restore C");
    a->CloseAllWindows(G(f, 0)); Pump(); S(f, "close all of first");
    Child* g = new Child("G"); g->Open(f); Upd(f); S(f, "G opened");
    while (f.MDIGetActive()) { f.MDIGetActive()->SendMessage(WM_CLOSE); Pump(); S(f, "closed active"); }
    f.DestroyWindow();
}
START
Run(1); Run(0);
FINISH
