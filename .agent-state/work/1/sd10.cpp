#include "sdlog.h"
struct W:CWnd{ LRESULT WindowProc(UINT m,WPARAM w,LPARAM l)override{ if(m==WM_CANCELMODE)puts("w cancel"); return CWnd::WindowProc(m,w,l);} };
struct Pf:CPaneFrameWnd{};
int wmain(){ setvbuf(stdout,0,_IONBF,0); AfxWinInit(GetModuleHandle(0),0,GetCommandLine(),0); app.InitInstance(); 
 struct Fx:CFrameWndEx{} f; f.Create(0,L"f",WS_OVERLAPPEDWINDOW|WS_VISIBLE,CRect(50,40,750,540)); app.m_pMainWnd=&f; W w; w.CreateEx(0,L"STATIC",L"d",WS_POPUP,CRect(300,300,400,400),&f,0);
 M m; m.Create(&f,RUNTIME_CLASS(G),RUNTIME_CLASS(C)); m.SetOuterRect(CRect(10,10,600,400));
 DO(m.CauseCancelMode());DO(m.MoveCentralGroup(CRect(100,100,400,400),1,CBRS_ALIGN_LEFT));DO(m.ShowCentralGroup(TRUE,CBRS_ALIGN_TOP));DO(m.ShowCentralGroup(FALSE));
 DO(m.Start(&w)); DO(m.MoveCentralGroup(CRect(100,100,400,400),1));DO(m.OnMouseMove(CPoint(250,250)));DO(m.ShowPlaceAt(CRect(100,110,200,210)));DO(m.MoveCentralGroup(CRect(100,100,500,400),1));DO(m.MoveCentralGroup(CRect(100,100,500,400),0));
 DO(m.OnMouseMove(CPoint(97,270)));DO(m.ShowPlaceAt(CRect(100,110,200,210)));DO(m.OnMouseMove(CPoint(1,1)));DO(m.Show(FALSE));DO(m.ShowCentralGroup());DO(m.ShowCentralGroup(FALSE));DO(m.ShowCentralGroup());DO(m.Show());DO(m.ShowCentralGroup(5));
 DO(m.MoveCentralGroup(CRect(100,100,500,400),7)); DO(m.Stop()); DO(m.ShowCentralGroup(FALSE)); DO(m.ShowCentralGroup(TRUE)); DO(m.CauseCancelMode()); w.DestroyWindow(); DO(m.Start(&w)); DO(m.CauseCancelMode());
 puts("done"); TerminateProcess(GetCurrentProcess(),0);}
