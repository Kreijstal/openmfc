#include "dg.h"
#ifndef MODE
#define MODE DT_STANDARD
#endif
int wmain(){ Frame f; Init(f); f.GetDockingManager(); CDockingManager::SetDockingMode(MODE); Pane a,b,c; a.Make(&f,L"A",100);b.Make(&f,L"B",101);c.Make(&f,L"C",102); a.DockToFrameWindow(CBRS_ALIGN_LEFT); b.DockToFrameWindow(CBRS_ALIGN_RIGHT); c.DockToFrameWindow(CBRS_ALIGN_BOTTOM); Pump();
#define L(t) {Lay(f,{&a,&b,&c},t);Tops(f);}
 L("start"); printf("mode %x\n",a.GetDockingMode());

 for(int m:{DT_STANDARD,DT_IMMEDIATE}){ CDockingManager::SetDockingMode((AFX_DOCK_TYPE)m); printf("##### mode %d\n",m);
  auto dr=[&](CPoint from,const char*t){ printf("## %s\n",t); Down(Scr(f,from.x,from.y)); MoveTo(Scr(f,from.x+20,from.y+20)); MoveTo(Scr(f,350,250)); MoveTo(Scr(f,360,260)); L(t); Up(); L("up"); };
  dr(CPoint(60,60),"client of a"); if(a.IsFloating())a.DockToRecentPos(); 
  if(!b.IsTabbed()) b.AttachToTabWnd(&a,DM_SHOW); Pump2(); L("grp");
  dr(CPoint(60,60),"client of tab b"); if(b.IsFloating()){puts("b fl");break;}
  dr(CPoint(60,10),"caption of group"); if(CBaseTabbedPane*g=b.GetParentTabbedPane()){ if(g->IsFloating())g->DockToRecentPos();} f.RecalcLayout(); Pump2(); L("grp back");
  { CMFCTabCtrl*t=((CTabbedPane*)b.GetParentTabbedPane())->GetTabWnd(); CRect r; t->GetTabRect(1,r); t->ClientToScreen(r); f.ScreenToClient(r); dr(r.CenterPoint(),"tab of b"); }
  if(b.IsFloating()){ b.DockToRecentPos(); } Pump2(); L("b back"); }
 puts("done"); TerminateProcess(GetCurrentProcess(),0); }
