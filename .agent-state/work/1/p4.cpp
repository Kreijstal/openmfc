#include "h.h"
struct XP : FP { XP(const char*s):FP(s){} int before=1,can=1,fl=1; BOOL OnBeforeDock(CBasePane**b,LPCRECT r,AFX_DOCK_METHOD m) override { BOOL x=FP::OnBeforeDock(b,r,m); return x&&before; } BOOL CanBeDocked(CBasePane*p) const override { return can&&FP::CanBeDocked(p);} BOOL OnBeforeFloat(CRect&r,AFX_DOCK_METHOD m) override { BOOL x=FP::OnBeforeFloat(r,m); return x&&fl; } };
Frame*F; XP*A;
void D(const char*t){ Pump(); A->Dump(t); }
void Reset(){ int l=g_log; g_log=0; F->DockPane(A,AFX_IDW_DOCKBAR_TOP); A->m_recentDockInfo.m_rectRecentFloatingRect=CRect(200,200,320,260); A->ShowPane(TRUE,FALSE,TRUE); Pump(); g_log=l; }
BEGIN
  g_log=0; Frame f; F=&f; f.Make(); f.EnableDocking(CBRS_ALIGN_ANY); f.Names(); XP a("a"); A=&a; FP b("b");
  a.Make(&f,100); b.Make(&f,101); a.EnableDocking(CBRS_ALIGN_ANY); b.EnableDocking(CBRS_ALIGN_ANY);
  f.DockPane(&b); f.ShowWindow(SW_SHOW); f.RecalcLayout(); g_log=1; auto B=f.Site(CBRS_ALIGN_BOTTOM);
  for(int m=0;m<6;++m){ Reset(); printf("######## float method %d\n",m); T(a.FloatPane(CRect(300,300,450,360),(AFX_DOCK_METHOD)m,m!=3)) D("floated");
    printf("#### dock B null method %d\n",m); T(a.DockPane(B,NULL,(AFX_DOCK_METHOD)m)) D("dockedB"); }
  for(int m=0;m<6;++m){ Reset(); g_log=0; a.FloatPane(CRect(300,300,450,360),DM_STANDARD,true); g_log=1; CRect r(80,500,200,524); f.ClientToScreen(r); printf("######## dock B rect method %d\n",m); T(a.DockPane(B,r,(AFX_DOCK_METHOD)m)) D("dockedB rect"); }
  Reset(); puts("######## float empty rect"); T(a.FloatPane(CRect(0,0,0,0),DM_UNKNOWN,true)) D("fe");
  Reset(); puts("######## before=0"); a.before=0; T(a.DockPane(B,NULL,DM_STANDARD)) D("x"); a.before=1;
  puts("######## can=0"); a.can=0; T(a.DockPane(B,NULL,DM_STANDARD)) D("x"); a.can=1;
  puts("######## fl=0"); a.fl=0; T(a.FloatPane(CRect(300,300,450,360),DM_UNKNOWN,true)) D("x"); a.fl=1;
  puts("######## cannot float"); a.SetControlBarStyle(0); T(a.FloatPane(CRect(300,300,450,360),DM_UNKNOWN,true)) D("x"); a.SetControlBarStyle(9);
  puts("######## dock on pane b"); T(a.DockPane(&b,NULL,DM_STANDARD)) D("x");
  Reset(); puts("######## undock"); T(a.UndockPane(FALSE)) D("undocked"); Reset(); g_log=0; a.FloatPane(CRect(300,300,450,360),DM_STANDARD,true); g_log=1; puts("######## undock floating"); T(a.UndockPane(TRUE)) D("undocked1"); T(a.UndockPane(FALSE)) D("undocked0");
  Reset(); puts("######## dblclk docked"); T(a.OnProcessDblClk()) D("dbl1"); puts("#### again"); T(a.OnProcessDblClk()) D("dbl2");
  Reset(); puts("######## dock mouse T"); T(a.DockByMouse(f.Site(CBRS_ALIGN_TOP))) D("x"); T(a.DockByMouse(B)) D("B"); 
  puts("end"); END; }
