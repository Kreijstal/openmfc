#include "dk.h"
inline HWND lastWin;
inline void Tops(Frame&f){ DWORD me=GetCurrentProcessId(); for(HWND h=GetTopWindow(0);h;h=GetWindow(h,GW_HWNDNEXT)){ DWORD p;GetWindowThreadProcessId(h,&p); if(p!=me||!IsWindowVisible(h)||h==f.m_hWnd)continue; CWnd*w=CWnd::FromHandlePermanent(h); CRect r;GetWindowRect(h,r); char c[100];GetClassNameA(h,c,100); if(!w&&strstr(c,"tooltips"))continue; printf("     top %s",w?w->GetRuntimeClass()->m_lpszClassName:"?");PR("",r);puts(""); } HWND c=GetCapture(); CWnd*cw=c?CWnd::FromHandlePermanent(c):0; printf("     capture %s\n",cw?cw->GetRuntimeClass()->m_lpszClassName:c?"?":"-"); }
inline void Pump2(int ms=30){ DWORD t=GetTickCount(); do{ MSG m; for(int n=0;n<20&&::PeekMessage(&m,0,0,0,PM_REMOVE);++n){ ::TranslateMessage(&m); ::DispatchMessage(&m);} Sleep(5);}while(GetTickCount()-t<(DWORD)ms); }
inline void MoveTo(CPoint p){ SetCursorPos(p.x,p.y); mouse_event(MOUSEEVENTF_MOVE,0,0,0,0); Pump2(); }
inline void Down(CPoint p){ SetDoubleClickTime(1);  MoveTo(p); mouse_event(MOUSEEVENTF_LEFTDOWN,0,0,0,0); Pump2(); }
inline void Up(){ mouse_event(MOUSEEVENTF_LEFTUP,0,0,0,0); Pump2(); ::SetForegroundWindow(AfxGetMainWnd()->m_hWnd); Pump2(60); }
inline CPoint Scr(Frame&f,int x,int y){ CPoint p(x,y); f.ClientToScreen(&p); return p; }
