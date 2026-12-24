#include "dg.h"
int wmain(){ Frame f0; Init(f0); const wchar_t*nn[]={L"A",L"B",L"C",L"D"};
 for(int third=TH;third<TH+1;++third) for(int act=0;act<12;++act){ f0.ShowWindow(SW_HIDE); Frame&f=*new Frame; f.Create(0,L"f",WS_OVERLAPPEDWINDOW|WS_VISIBLE,CRect(20,20,820,620)); f.EnableDocking(CBRS_ALIGN_ANY); f.EnableAutoHidePanes(CBRS_ALIGN_ANY); CWnd*v=new CWnd; v->CreateEx(0,AfxRegisterWndClass(0),L"",WS_CHILD|WS_VISIBLE,CRect(0,0,1,1),&f,AFX_IDW_PANE_FIRST); f.RecalcLayout();
  Pane*p=new Pane[4]; for(int i=0;i<4;++i)p[i].Make(&f,nn[i],100+i); Pane&a=p[0],&b=p[1],&c=p[2],&d=p[3];
  a.DockToFrameWindow(CBRS_ALIGN_LEFT); b.DockToFrameWindow(CBRS_ALIGN_BOTTOM); c.DockToFrameWindow(CBRS_ALIGN_RIGHT); d.DockToFrameWindow(CBRS_ALIGN_TOP); c.AttachToTabWnd(&b,DM_SHOW); if(third)d.AttachToTabWnd(&b,DM_SHOW); CTabbedPane*g=(CTabbedPane*)b.GetParentTabbedPane(); if(!g){puts("none");continue;}
  g->DetachPane(&b); printf("## third %d act %d\n",third,act);
  CDockablePane*o=third?(CDockablePane*)g:&c;
  const DWORD al[]={CBRS_ALIGN_LEFT,CBRS_ALIGN_TOP,CBRS_ALIGN_RIGHT,CBRS_ALIGN_BOTTOM}; a.DockToWindow(o,al[act%4]); if(act>=4&&act<8)a.DockToFrameWindow(CBRS_ALIGN_LEFT); if(act>=8)o->DockToFrameWindow(CBRS_ALIGN_TOP);
  f.RecalcLayout(); printf("r%d\n",b.DockToRecentPos()); f.RecalcLayout(); Lay(f,{&a,&b,&c,&d},"end"); f.ShowWindow(SW_HIDE); }
 puts("done"); TerminateProcess(GetCurrentProcess(),0); }
