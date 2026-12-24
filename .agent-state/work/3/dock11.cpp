#include "docklog.h"
void Arr(CDockBar*d,const char*n){ printf("%s:",n); for(int i=0;i<d->m_arrBars.GetSize();++i){ INT_PTR v=(INT_PTR)d->m_arrBars[i]; printf(" %s",v==0?"0":v<65536?"id":"bar"); } printf(" count %d\n",d->GetDockedCount()); }
int main(){ setvbuf(stdout,0,_IONBF,0); AfxWinInit(GetModuleHandle(0),0,GetCommandLine(),0); 
 Frame f; F=&f; lg=false; f.Create(0,L"f",WS_OVERLAPPEDWINDOW,CRect(100,100,700,500)); FH=f; app.m_pMainWnd=&f; f.EnableDocking(CBRS_ALIGN_ANY); f.ShowWindow(SW_SHOW); CDockBar*t=(CDockBar*)f.GetControlBar(AFX_IDW_DOCKBAR_TOP);
 Arr(t,"empty"); { Bar a; Make(a,f,401,CBRS_TOP); a.EnableDocking(CBRS_ALIGN_ANY); f.DockControlBar(&a); f.RecalcLayout(1); Bar b; Make(b,f,400,CBRS_TOP); b.EnableDocking(CBRS_ALIGN_ANY); f.DockControlBar(&b); f.RecalcLayout(1); Arr(t,"two"); b.DestroyWindow(); Arr(t,"window destroyed"); printf("dockbar %d site %d ctx %d\n",b.m_pDockBar!=0,b.m_pDockSite!=0,b.m_pDockContext!=0); }
 Arr(t,"objects gone");
 { Bar*c=new Bar; Make(*c,f,402,CBRS_TOP); c->EnableDocking(CBRS_ALIGN_ANY); f.DockControlBar(c); Arr(t,"c"); delete c->m_pDockContext; c->m_pDockContext=0; Arr(t,"c context deleted"); printf("dockbar %d\n",c->m_pDockBar!=0); delete c; Arr(t,"c deleted without context"); }
 { Bar c; Make(c,f,402,CBRS_TOP); c.EnableDocking(CBRS_ALIGN_ANY); f.DockControlBar(&c); f.FloatControlBar(&c,CPoint(300,300)); Arr(t,"floated"); c.DestroyWindow(); Arr(t,"floated destroyed"); } Arr(t,"floated gone");
 { Bar c; Make(c,f,402,CBRS_TOP); c.EnableDocking(CBRS_ALIGN_ANY); f.DockControlBar(&c); CDockContext*x=new CDockContext(&c); Arr(t,"second context"); delete x; Arr(t,"second context deleted"); printf("dockbar %d\n",c.m_pDockBar!=0); }
 Arr(t,"end"); f.DestroyWindow(); puts("done");
 TerminateProcess(GetCurrentProcess(),0); }
