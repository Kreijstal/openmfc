#include "h.h"
BEGIN
  Frame f; printf("frame %d\n",f.Make()); g_names[(CWnd*)&f]="frame";
  FP a("a"),b("b"),c("c");
  printf("create %d\n",a.Make(&f,100)); a.Dump("created");
  T(f.DockPane(&a)) a.Dump("dock-noenable");
  f.EnableDocking(CBRS_ALIGN_ANY); f.Names(); puts("frame enabled");
  T(f.DockPane(&a)) a.Dump("dock-noenable2");
  a.EnableDocking(CBRS_ALIGN_ANY); puts("== dock a");
  T(f.DockPane(&a)) a.Dump("docked");
  b.Make(&f,101); b.EnableDocking(CBRS_ALIGN_ANY); puts("== dock b"); T(f.DockPane(&b)) b.Dump("docked");
  c.Make(&f,102); c.EnableDocking(CBRS_ALIGN_ANY); puts("== dock c left of b"); T(f.DockPaneLeftOf(&c,&b)) a.Dump("");b.Dump("");c.Dump("docked");
  f.ShowWindow(SW_SHOW); f.RecalcLayout(); Pump(); a.Dump("shown");b.Dump("");c.Dump("");
  puts("== exp"); g_log=0; for(auto*p:{&a,&b,&c}) printf("%s exp %d str %d left(0) %d left(100) %d left(-5) %d\n",p->n,p->GetAvailableExpandSize(),p->GetAvailableStretchSize(),p->IsLeftOf(CRect(0,0,1,1)),p->IsLeftOf(CRect(300,0,500,1)),p->IsLeftOf(CRect(300,0,500,1),false)); g_log=1;
  puts("== dock a LEFT"); T(f.DockPane(&a,AFX_IDW_DOCKBAR_LEFT)) a.Dump("left");
  puts("== float b"); T(b.FloatPane(CRect(300,300,450,360),DM_UNKNOWN,true)) b.Dump("float"); c.Dump(""); Pump();
  puts("== float b again"); T(b.FloatPane(CRect(400,300,450,360),DM_UNKNOWN,true)) b.Dump("float"); 
  puts("== dock b"); T(f.DockPane(&b)) b.Dump("redocked"); Pump();
  puts("== undock c"); T(c.UndockPane(FALSE)) c.Dump("undocked"); Pump();
  puts("== dock c"); T(f.DockPane(&c)) c.Dump("docked"); Pump();
  puts("== undock c delay"); T(c.UndockPane(TRUE)) c.Dump("undocked"); 
  puts("== hide b"); T(b.ShowPane(FALSE,FALSE,FALSE)) b.Dump("hidden"); a.Dump("");
  puts("== dockPane b site"); T(b.DockPane(f.Site(CBRS_ALIGN_BOTTOM),NULL,DM_DBL_CLICK)) b.Dump("bottom");
  puts("== toggles"); T(a.ToggleAutoHide()) T(a.OnPressCloseButton()) a.Dump("closed"); Pump();
  puts("== destroy"); T(b.DestroyWindow()) b.Dump("destroyed"); T(a.DestroyWindow()) T(c.DestroyWindow()) f.DestroyWindow();
  puts("end"); END; }
