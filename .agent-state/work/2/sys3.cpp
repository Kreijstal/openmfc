#include "plog.h"
int n; struct F:CMiniFrameWnd{ using CMiniFrameWnd::m_bInSys; using CMiniFrameWnd::m_bSysTracking; LRESULT WindowProc(UINT m,WPARAM w,LPARAM l)override{ if(m==WM_SYSCOMMAND){ P("sys %llx insys %d tr %d",(long long)w,m_bInSys,m_bSysTracking); if(++n>5) {P("deep");DONE();} } Nest q; return CMiniFrameWnd::WindowProc(m,w,l);} void PostNcDestroy()override{}
 LRESULT DefWindowProc(UINT m,WPARAM w,LPARAM l)override{if(m==WM_SYSCOMMAND){P("def"); return 0;} return CMiniFrameWnd::DefWindowProc(m,w,l);} };
struct A:CWinApp{}app;
int main(){ setvbuf(stdout,0,_IONBF,0); AfxWinInit(::GetModuleHandle(0),0,GetCommandLineW(),0);
 F f; f.CreateEx(0,0,L"x",WS_POPUP|WS_CAPTION|WS_SYSMENU|WS_VISIBLE,CRect(1,1,100,100)); f.SendMessage(WM_SYSCOMMAND,SC_MOVE|2,0); f.SendMessage(WM_SYSCOMMAND,SC_CLOSE,0); f.SendMessage(WM_SYSCOMMAND,SC_KEYMENU,'-'); P("end"); DONE(); }
