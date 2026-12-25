#include "docklog.h"
#include "crashlog.h"
Bar*B;
int main(){ setvbuf(stdout,0,_IONBF,0); AfxWinInit(GetModuleHandle(0),0,GetCommandLine(),0); Frame f; F=&f; lg=false; f.Create(0,L"f",WS_OVERLAPPEDWINDOW,CRect(100,100,700,500)); FH=f; app.m_pMainWnd=&f; f.EnableDocking(CBRS_ALIGN_ANY); f.ShowWindow(SW_SHOW);
 for(int k=0;k<3;++k){ B=new Bar; Make(*B,f,400,CBRS_TOP); B->EnableDocking(CBRS_ALIGN_ANY); f.DockControlBar(B); f.RecalcLayout(1); static int mode; mode=k; f.SetTimer(1,50,[](HWND,UINT,UINT_PTR,DWORD){ KillTimer(FH,1); if(mode==0)delete B; else if(mode==1)B->DestroyWindow(); else PostQuitMessage(3); }); B->m_pDockContext->StartDrag(Cen(*B)); printf("back %d cap %d\n",k,GetCapture()!=0); if(k)delete B; }
 MSG m; int q=0; while(PeekMessage(&m,0,0,0,PM_REMOVE))if(m.message==WM_QUIT)q=1+(int)m.wParam;else DispatchMessage(&m); printf("quit %d top bars %d lock free %d\n",q,((CDockBar*)f.GetControlBar(AFX_IDW_DOCKBAR_TOP))->GetDockedCount(),LockWindowUpdate(f)); 
 TerminateProcess(GetCurrentProcess(),0); }
