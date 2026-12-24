#include "docklog.h"
int main(){ setvbuf(stdout,0,_IONBF,0); AfxWinInit(GetModuleHandle(0),0,GetCommandLine(),0); SetWindowsHookEx(WH_GETMESSAGE,Hook,0,GetCurrentThreadId());
 Frame f; F=&f; lg=false; f.Create(0,L"f",WS_OVERLAPPEDWINDOW,CRect(100,100,700,500)); FH=f; app.m_pMainWnd=&f; f.EnableDocking(CBRS_ALIGN_ANY); f.ShowWindow(SW_SHOW); CPoint o(0,0); f.ClientToScreen(&o); printf("client origin %d,%d\n",o.x,o.y);
 Bar b; Make(b,f,400,CBRS_TOP|CBRS_SIZE_DYNAMIC); b.EnableDocking(CBRS_ALIGN_ANY); f.DockControlBar(&b); f.RecalcLayout(1); lg=true; b.P("start");
 DragFrom(b,Cen(b),{{MV,0,{106,140}},{MV,0,{300,300}},{MV,0,{310,320}},{UP,0,{310,320}}},"to middle (float)");
 DragFrom(b,Cen(b),{{MV,0,{300,300}},{MV,0,{110,250}},{UP,0,{110,250}}},"to left edge");
 DragFrom(b,Cen(b),{{MV,0,{300,300}},{MV,0,{300,490}},{UP,0,{300,490}}},"to bottom edge");
 DragFrom(b,Cen(b),{{MV,0,{300,300}},{MV,0,{690,300}},{UP,0,{690,300}}},"to right edge");
 DragFrom(b,Cen(b),{{MV,0,{300,300}},{KD,VK_ESCAPE,{}},{UP,0,{690,300}}},"escape");
 DragFrom(b,Cen(b),{{MV,0,{300,300}},{MV,0,{300,130}},{KD,VK_CONTROL,{}},{KU,VK_CONTROL,{}},{KD,VK_CONTROL,{}},{UP,0,{300,130}}},"control over top");
 DragFrom(b,Cen(b),{{MV,0,{300,300}},{KD,VK_SHIFT,{}},{MV,0,{320,300}},{KU,VK_SHIFT,{}},{KD,VK_SHIFT,{}},{MV,0,{300,130}},{UP,0,{300,130}}},"shift");
 DragFrom(b,Cen(b),{{MV,0,{300,300}},{MV,0,{200,130}},{UP,0,{200,130}}},"to top");
 DragFrom(b,Cen(b),{{UP,0,Cen(b)}},"no move");
 DragFrom(b,Cen(b),{{MV,0,{300,300}},{WM_RBUTTONDOWN,0,{}},{MV,0,{320,300}},{UP,0,{320,300}}},"right button");
 DragFrom(b,Cen(b),{{MV,0,{300,300}},{KD,'A',{}},{KD,VK_RETURN,{}},{MV,0,{420,300}},{UP,0,{520,300}}},"up elsewhere");
 TerminateProcess(GetCurrentProcess(),0); }
