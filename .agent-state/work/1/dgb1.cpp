#include "dg.h"
#ifndef MODE
#define MODE DT_STANDARD
#endif
int wmain(){ Frame f; Init(f); f.GetDockingManager(); CDockingManager::SetDockingMode(MODE); Pane a,b,c; a.Make(&f,L"A",100);b.Make(&f,L"B",101);c.Make(&f,L"C",102); a.DockToFrameWindow(CBRS_ALIGN_LEFT); b.DockToFrameWindow(CBRS_ALIGN_RIGHT); c.DockToFrameWindow(CBRS_ALIGN_BOTTOM); Pump();
#define L(t) {Lay(f,{&a,&b,&c},t);Tops(f);}
 L("start"); printf("mode %x\n",a.GetDockingMode());

 auto dbl=[&](CWnd*w,const char*t){ CRect q;w->GetWindowRect(q); printf("##### dbl %s\n",t); SetCursorPos(q.left+30,q.top+10); Pump2(); SetDoubleClickTime(500); for(int i=0;i<2;++i){mouse_event(MOUSEEVENTF_LEFTDOWN,0,0,0,0);mouse_event(MOUSEEVENTF_LEFTUP,0,0,0,0);} Pump2(100); L(t); Rec(a); Sleep(600); ::SetForegroundWindow(f); Pump2(60); };
 for(int m:{DT_STANDARD,DT_STANDARD}){ CDockingManager::SetDockingMode((AFX_DOCK_TYPE)m); printf("mode %d\n",m);
 dbl(&a,"a floats"); if(CPaneFrameWnd*x=a.GetParentMiniFrame()){ printf("DockToRecentPos %d\n",a.DockToRecentPos()); Pump2(); L("a docks"); }
 b.AttachToTabWnd(&a,DM_SHOW); Pump2(); CDockablePane*g=(CDockablePane*)b.GetParentTabbedPane(); dbl(g,"group floats"); if(CPaneFrameWnd*x=g->GetParentMiniFrame()) dbl(x,"group docks"); ((CTabbedPane*)g)->DetachPane(&b); b.DockToFrameWindow(CBRS_ALIGN_RIGHT); f.RecalcLayout(); Pump2(); }
 puts("done"); TerminateProcess(GetCurrentProcess(),0); }
