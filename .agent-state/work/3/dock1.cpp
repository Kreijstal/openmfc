#include "docklog.h"
int main(){ setvbuf(stdout,0,_IONBF,0); AfxWinInit(GetModuleHandle(0),0,GetCommandLine(),0); printf("size %d frame %d,%d border %d,%d sm %d\n",(int)sizeof(CDockContext),GetSystemMetrics(32),GetSystemMetrics(33),GetSystemMetrics(5),GetSystemMetrics(6),GetSystemMetrics(51));
 Frame f; F=&f; lg=false; f.Create(0,L"f",WS_OVERLAPPEDWINDOW,CRect(100,100,700,500)); FH=f; app.m_pMainWnd=&f; f.EnableDocking(CBRS_ALIGN_ANY); f.ShowWindow(SW_SHOW);
 DWORD st[]={CBRS_TOP|CBRS_SIZE_DYNAMIC,CBRS_TOP,CBRS_LEFT|CBRS_SIZE_DYNAMIC,CBRS_LEFT|CBRS_SIZE_FIXED,CBRS_BOTTOM|CBRS_GRIPPER,CBRS_ALIGN_TOP|CBRS_FLOAT_MULTI|CBRS_SIZE_DYNAMIC};
 for(int k=0;k<6;++k){ Bar b; Make(b,f,400+k,st[k]); lg=true; printf("## bar %lx\n",st[k]); b.EnableDocking(CBRS_ALIGN_ANY|(k==5?CBRS_FLOAT_MULTI:0)); CDockContext&c=*b.m_pDockContext; 
  Dump(c,"enabled"); f.DockControlBar(&b); f.RecalcLayout(1); b.P("docked"); Dump(c,"docked"); 
  puts("# initloop"); c.InitLoop(); Dump(c,"init"); puts("# cancel"); c.CancelLoop(); Dump(c,"cancel"); printf("capture %d\n",GetCapture()!=0);
  if(k<2){ lg=false; f.FloatControlBar(&b,CPoint(300,300)); lg=true; b.P("floated"); Dump(c,"floated"); c.InitLoop(); Dump(c,"init"); c.CancelLoop(); 
   puts("# toggle"); c.ToggleDocking(); b.P("toggled"); Dump(c,"toggled"); c.ToggleDocking(); b.P("toggled"); Dump(c,"toggled"); c.ToggleDocking(); b.P("t3"); }
  lg=false; b.DestroyWindow(); }
 { alignas(16) char m[sizeof(CDockContext)]; memset(m,0xcd,sizeof m); Bar b; Make(b,f,410,CBRS_TOP); CDockContext*c=new(m)CDockContext(&b); Dump(*c,"raw"); c->~CDockContext(); }
 TerminateProcess(GetCurrentProcess(),0); }
