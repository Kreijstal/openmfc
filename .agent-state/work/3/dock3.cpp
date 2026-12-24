#include "docklog.h"
int main(){ setvbuf(stdout,0,_IONBF,0); AfxWinInit(GetModuleHandle(0),0,GetCommandLine(),0); SetWindowsHookEx(WH_GETMESSAGE,Hook,0,GetCurrentThreadId());
 Frame f; F=&f; lg=false; f.Create(0,L"f",WS_OVERLAPPEDWINDOW,CRect(100,100,700,500)); FH=f; app.m_pMainWnd=&f; f.EnableDocking(CBRS_ALIGN_ANY); f.ShowWindow(SW_SHOW);
 DWORD sts[]={CBRS_SIZE_DYNAMIC,0,CBRS_SIZE_FIXED,CBRS_SIZE_DYNAMIC|CBRS_FLOAT_MULTI,CBRS_FLOAT_MULTI,CBRS_SIZE_FIXED|CBRS_SIZE_DYNAMIC}; 
 for(DWORD st:sts)for(int side=0;side<6;++side){ Bar b; Make(b,f,400,(side==1?CBRS_LEFT:CBRS_TOP)|st,side==5?10:5); b.EnableDocking(CBRS_ALIGN_ANY|(st&CBRS_FLOAT_MULTI)); static const UINT ids[]={AFX_IDW_DOCKBAR_TOP,AFX_IDW_DOCKBAR_LEFT}; if(side<2)f.DockControlBar(&b,ids[side]); else f.FloatControlBar(&b,CPoint(300,250),side==3?CBRS_ALIGN_LEFT:side==4?CBRS_ALIGN_TOP|CBRS_SIZE_DYNAMIC:CBRS_ALIGN_TOP); f.RecalcLayout(1); lg=true; printf("#### style %lx side %d\n",st,side); b.P("start"); CRect r; b.GetWindowRect(&r); CPoint ps[]={{r.left+2,r.top+3},{r.right-3,r.bottom-4},{r.right-3,r.top-5},{r.left-7,r.bottom+9},{r.left+40,r.top+40}};
  for(CPoint p:ps){ Settle(); printf("## at %d,%d (bar %d,%d,%d,%d)\n",p.x,p.y,R4(r)); ::SetCursorPos(p.x,p.y); Post(b,{{KD,VK_ESCAPE,{}}}); HC=b.m_pDockContext; b.m_pDockContext->StartDrag(p); HC=0; }
  lg=false; b.DestroyWindow(); }
 TerminateProcess(GetCurrentProcess(),0); }
