#include "scan.h"
START
{ Frame f; f.Open(TRUE, 600, 500); CMDITabInfo i; f.EnableMDITabbedGroups(TRUE, i); Child* c[8]; const char* n[] = { "A","B","C","D","E","F" }; for (int k = 0; k < 6; ++k) { c[k] = new Child(n[k]); c[k]->Open(f); } Upd(f); All(f, 0, "one"); f.DestroyWindow(); }
{ Frame f; f.Open(TRUE, 600, 500); CMDITabInfo i; f.EnableMDITabbedGroups(TRUE, i); (new Child("A"))->Open(f); Upd(f); All(f, 0, "single doc"); f.DestroyWindow(); }
for (int v = 1; v >= 0; --v) { Frame f; f.Open(TRUE, 600, 500); CMDITabInfo i; if (!v) i.m_tabLocation = CMFCTabCtrl::LOCATION_BOTTOM; f.EnableMDITabbedGroups(TRUE, i); Child* c[8]; const char* n[] = { "A","B","C","D","E","F" }; for (int k = 0; k < 6; ++k) { c[k] = new Child(n[k]); c[k]->Open(f); } Upd(f); AreaOf(f)->MDITabNewGroup(v); Pump(); All(f, 1, "two, second active"); f.MDIActivate(c[0]); Pump(); All(f, 0, "first active"); f.DestroyWindow(); }
FINISH
