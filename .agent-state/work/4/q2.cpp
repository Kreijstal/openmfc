#include "mdi.h"
START { Frame f; f.Open(TRUE,1000,700); f.EnableMDITabbedGroups(TRUE,CMDITabInfo()); for(const char* n:{"A","B","C"}) (new Child(n))->Open(f); Upd(f);
 L("items %x", f.GetMDITabsContextMenuAllowedItems()); f.MDITabNewGroup(TRUE); L("new"); f.MDITabMoveToNextGroup(FALSE); L("moved"); L("grouped %d groups %d", f.IsMDITabbedGroup(), (int)f.GetMDITabGroups().GetCount()); L("tabs %d", f.GetMDITabs().GetTabsNum());
 while (CWnd* w = f.MDIGetActive()) w->DestroyWindow(); f.DestroyWindow(); } FINISH
