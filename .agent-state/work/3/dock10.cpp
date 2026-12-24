#include "docklog.h"
int main(){ setvbuf(stdout,0,_IONBF,0); AfxWinInit(GetModuleHandle(0),0,GetCommandLine(),0); 
 Frame f,g; F=&f; lg=false; f.Create(0,L"f",WS_OVERLAPPEDWINDOW,CRect(100,100,700,500)); FH=f; app.m_pMainWnd=&f; f.EnableDocking(CBRS_ALIGN_ANY); f.ShowWindow(SW_SHOW); g.Create(0,L"g",WS_OVERLAPPEDWINDOW,CRect(100,100,700,500)); g.EnableDocking(CBRS_ALIGN_ANY);
 Bar b; Make(b,f,400,CBRS_TOP); b.EnableDocking(CBRS_ALIGN_ANY); CDockContext&c=*b.m_pDockContext; printf("site f %d\n",c.m_pDockSite==&f); f.DockControlBar(&b); f.RecalcLayout(1); c.m_pDockSite=0; c.InitLoop(); printf("init site %d\n",c.m_pDockSite==&f); c.CancelLoop(); f.FloatControlBar(&b,CPoint(200,200)); printf("float site %d\n",c.m_pDockSite==&f); f.DockControlBar(&b); printf("dock site %d\n",c.m_pDockSite==&f); b.EnableDocking(CBRS_ALIGN_TOP); printf("enable site %d ctx same %d style %x\n",c.m_pDockSite==&f,b.m_pDockContext==&c,b.m_dwDockStyle);
 { Bar n; printf("no window "); CDockContext d(&n); printf("site %d\n",d.m_pDockSite!=0); }
 try{ CDockContext d(nullptr); puts("null ok"); }catch(CException*e){ printf("null bar %s\n",e->GetRuntimeClass()->m_lpszClassName); }
 TerminateProcess(GetCurrentProcess(),0); }
