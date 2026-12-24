#include "docklog.h"
int main(){ setvbuf(stdout,0,_IONBF,0); AfxWinInit(GetModuleHandle(0),0,GetCommandLine(),0); 
 Frame f; F=&f; lg=false; f.Create(0,L"f",WS_OVERLAPPEDWINDOW,CRect(100,100,700,500)); FH=f; app.m_pMainWnd=&f; f.EnableDocking(CBRS_ALIGN_ANY); f.ShowWindow(SW_SHOW);
 { Bar c; Make(c,f,402,CBRS_TOP); c.EnableDocking(CBRS_ALIGN_ANY); f.FloatControlBar(&c,CPoint(300,300)); CDockBar*d=c.m_pDockBar; CFrameWnd*m=c.GetParentFrame(); HWND h=*m; c.DestroyWindow(); printf("floating bar destroyed: dockbar %d frame %d\n",c.m_pDockBar!=0,IsWindow(h)); }
 { Bar c; Make(c,f,402,CBRS_TOP); c.EnableDocking(CBRS_ALIGN_ANY); f.FloatControlBar(&c,CPoint(300,300)); c.GetParentFrame()->DestroyWindow(); printf("mini frame destroyed: dockbar %d window %d\n",c.m_pDockBar!=0,c.m_hWnd!=0); }
 { Bar c; Make(c,f,402,CBRS_TOP); c.EnableDocking(CBRS_ALIGN_ANY); f.DockControlBar(&c); f.GetControlBar(AFX_IDW_DOCKBAR_TOP)->DestroyWindow(); printf("dock bar destroyed: dockbar %d window %d\n",c.m_pDockBar!=0,c.m_hWnd!=0); }
 { Bar c; Make(c,f,402,CBRS_LEFT); c.EnableDocking(CBRS_ALIGN_ANY); f.DockControlBar(&c); f.DestroyWindow(); printf("frame destroyed: dockbar %d window %d\n",c.m_pDockBar!=0,c.m_hWnd!=0); }
 puts("done"); TerminateProcess(GetCurrentProcess(),0); }
