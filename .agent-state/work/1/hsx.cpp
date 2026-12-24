#define DK 1
#define HD 2
#include "dg.h"
#ifndef DK
#define DK 0
#define HD 0
#endif
int wmain(){ Frame f0; Init(f0); f0.RecalcLayout();
 int dock=DK,hide=HD; for(int show=0;show<3;++show) for(int delay=0;delay<2;++delay){ f0.ShowWindow(SW_HIDE); Frame&f=*new Frame; f.Create(0,L"f",WS_OVERLAPPEDWINDOW|WS_VISIBLE,CRect(20,20,820,620)); f.EnableDocking(CBRS_ALIGN_ANY); f.EnableAutoHidePanes(CBRS_ALIGN_ANY); CWnd*v=new CWnd; v->CreateEx(0,AfxRegisterWndClass(0),L"",WS_CHILD|WS_VISIBLE,CRect(0,0,1,1),&f,AFX_IDW_PANE_FIRST); f.RecalcLayout(); Pane&a=*new Pane,&b=*new Pane; a.Make(&f,L"A",100);b.Make(&f,L"B",101);
  a.DockToFrameWindow(CBRS_ALIGN_LEFT); b.FloatPane(CRect(300,300,500,450)); if(hide==4){a.FloatPane(CRect(100,300,300,450));a.ShowPane(FALSE,FALSE,FALSE);} b.AttachToTabWnd(&a,DM_SHOW); CTabbedPane*g=(CTabbedPane*)a.GetParentTabbedPane(); if(!g){puts("none");continue;} if(hide<4&&!dock)((CPane*)g)->FloatPane(CRect(300,300,500,450)); f.RecalcLayout();
  auto S=[&](const char*t){ CPaneFrameWnd*m=g->GetParentMiniFrame(); printf("  %s A st%d vis%d B st%d vis%d G st%d vis%d mini %d tabs %d/%d act %d view %d %d\n",t,(a.GetStyle()&WS_VISIBLE)!=0,a.IsVisible(),(b.GetStyle()&WS_VISIBLE)!=0,b.IsVisible(),(g->GetStyle()&WS_VISIBLE)!=0,g->IsVisible(),m?(m->GetStyle()&WS_VISIBLE)!=0:-1,g->GetTabsNum(),g->GetVisibleTabsNum(),g->GetUnderlyingWindow()->GetActiveTab(),InF(f,*v).left,InF(f,*g).Width()); };
  printf("## dock %d hide %d show %d delay %d\n",dock,hide,show,delay); S("start");
  if(hide==0) g->ShowPane(FALSE,FALSE,FALSE); if(hide==1){a.ShowPane(FALSE,FALSE,FALSE);S("half");b.ShowPane(FALSE,FALSE,FALSE);} if(hide==2){b.ShowPane(FALSE,FALSE,FALSE);S("half");a.ShowPane(FALSE,FALSE,FALSE);} if(hide==3) g->GetParentMiniFrame()->SendMessage(WM_CLOSE);
  f.RecalcLayout(); S("hidden");
  if(show==0)a.ShowPane(TRUE,delay,FALSE); if(show==1)b.ShowPane(TRUE,delay,FALSE); if(show==2)g->ShowPane(TRUE,delay,FALSE); if(show==3)f.ShowPane(&b,TRUE,delay,TRUE);
  f.AdjustDockingLayout(); f.RecalcLayout(); S("shown"); f.ShowWindow(SW_HIDE); }
 puts("done"); TerminateProcess(GetCurrentProcess(),0); }
