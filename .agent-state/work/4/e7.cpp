#include "mdi.h"
START
for (int mode = 0; mode < 2; ++mode) { L("## mode %d", mode);
    Frame f; f.Open(TRUE, 1000, 700); CMDITabInfo i; Child* c[8]; const char* nn[] = { "A","B","C","D","E" }; for (int k = 0; k < 4; ++k) { c[k] = new Child(nn[k]); c[k]->Open(f); } Pump(); f.MDIActivate(c[0]); Pump();
    Watch(f.m_hWndMDIClient, "client"); Watch(f.m_hWnd, "frame"); g_log = g_msgs = true;
    if (mode) f.EnableMDITabbedGroups(TRUE, i); else f.EnableMDITabs(TRUE, FALSE); g_log = g_msgs = false; S(f, "x");
    f.DestroyWindow(); }
FINISH
