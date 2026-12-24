#include "dg.h"
static DWORD T0; static const char*Nm(HWND h){ static char b[4][60]; static int k; char*r=b[k++&3]; CWnd*w=h?CWnd::FromHandlePermanent(h):0; char t[20]="";  if(h)GetWindowTextA(h,t,20); sprintf(r,"%s(%s)",w?w->GetRuntimeClass()->m_lpszClassName:"-",t); return r; }
#define T(x) {DWORD n=GetTickCount(); printf("  %-6s %4d act %s foc %s fg %s\n",x,(int)((n-T0+200)/1000),Nm(::GetActiveWindow()),Nm(::GetFocus()),Nm(::GetForegroundWindow())); T0=GetTickCount();}
int wmain(){ Frame f0; Init(f0); const wchar_t*nn[]={L"A",L"B",L"C",L"D"};
 for(int third=0;third<1;++third) for(int act=0;act<9;++act){ f0.ShowWindow(SW_HIDE); Frame&f=*new Frame; f.Create(0,L"f",WS_OVERLAPPEDWINDOW|WS_VISIBLE,CRect(20,20,820,620)); f.EnableDocking(CBRS_ALIGN_ANY); f.EnableAutoHidePanes(CBRS_ALIGN_ANY); CWnd*v=new CWnd; v->CreateEx(0,AfxRegisterWndClass(0),L"",WS_CHILD|WS_VISIBLE,CRect(0,0,1,1),&f,AFX_IDW_PANE_FIRST); f.RecalcLayout();
  T0=GetTickCount(); Pane*p=new Pane[4]; for(int i=0;i<4;++i)p[i].Make(&f,nn[i],100+i); Pane&a=p[0],&b=p[1],&c=p[2],&d=p[3];
  a.DockToFrameWindow(CBRS_ALIGN_LEFT); b.DockToFrameWindow(CBRS_ALIGN_BOTTOM); c.DockToFrameWindow(CBRS_ALIGN_RIGHT); d.DockToFrameWindow(CBRS_ALIGN_TOP); c.AttachToTabWnd(&b,DM_SHOW); if(third)d.AttachToTabWnd(&b,DM_SHOW); CTabbedPane*g=(CTabbedPane*)b.GetParentTabbedPane(); if(!g){puts("none");continue;}
  T("setup"); g->DetachPane(&b); T("detach"); printf("## third %d act %d\n",third,act);
  CDockablePane*o=third?(CDockablePane*)g:&c;
  switch(act){ case 1:o->DockToFrameWindow(CBRS_ALIGN_LEFT);break; case 2:o->DockToWindow(&a,CBRS_ALIGN_BOTTOM);break; case 3:((CPane*)o)->FloatPane(CRect(300,300,500,450));break; case 4:((CPane*)o)->FloatPane(CRect(300,300,500,450));o->DockToRecentPos();break; case 5:o->ShowPane(FALSE,FALSE,FALSE);break; case 6:a.DockToWindow(o,CBRS_ALIGN_LEFT);break; case 7:o->DockToFrameWindow(CBRS_ALIGN_BOTTOM);break; case 8: o->ShowPane(FALSE,FALSE,FALSE);o->ShowPane(TRUE,FALSE,FALSE);break;}
  T("act"); f.RecalcLayout(); T("layout"); printf("r%d\n",b.DockToRecentPos()); f.RecalcLayout(); T("recent"); Lay(f,{&a,&b,&c,&d},"end"); f.ShowWindow(SW_HIDE); T("hide");}
 puts("done"); TerminateProcess(GetCurrentProcess(),0); }
