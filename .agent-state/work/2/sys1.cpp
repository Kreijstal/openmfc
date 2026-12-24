#include "plog.h"
template<class B> struct W:B{ const char*nm; bool quiet=true; using B::m_nFlags;
 LRESULT WindowProc(UINT m,WPARAM w,LPARAM l)override{ if(!quiet&&!Noise(m)&&m!=WM_FLOATSTATUS&&m!=0x30f) P("%s %s w=%llx l=%llx",nm,M(m),m==WM_KILLFOCUS||m==WM_SETFOCUS||m==WM_CAPTURECHANGED?0ll:(long long)w,m==WM_SYSCOMMAND?(long long)l:0ll); Nest n; return B::WindowProc(m,w,l);}
 LRESULT DefWindowProc(UINT m,WPARAM w,LPARAM l)override{ if(m==WM_SYSCOMMAND) {if(!quiet)P("%s Def %s %llx %llx",nm,M(m),(long long)w,(long long)l); return 0;} return B::DefWindowProc(m,w,l);} void PostNcDestroy()override{} };
struct A:CWinApp{}app;
int main(){ setvbuf(stdout,0,_IONBF,0); AfxWinInit(::GetModuleHandle(0),0,GetCommandLineW(),0);
 W<CFrameWnd> par; par.nm="par"; par.Create(0,L"par",WS_OVERLAPPEDWINDOW|WS_VISIBLE,CRect(10,10,400,300)); names[par.m_hWnd]="par"; W<CFrameWnd> oth; oth.nm="oth"; oth.Create(0,L"oth",WS_OVERLAPPEDWINDOW|WS_VISIBLE,CRect(10,310,400,500)); names[oth.m_hWnd]="oth";
 W<CWnd> pop,pop2,kid,lone; pop.nm="pop";pop2.nm="pop2";kid.nm="kid";lone.nm="lone"; auto cls=AfxRegisterWndClass(CS_DBLCLKS);
 pop.CreateEx(0,cls,L"p",WS_POPUP|WS_VISIBLE,1,1,50,50,par.m_hWnd,0); pop2.CreateEx(0,cls,L"p",WS_POPUP|WS_VISIBLE,60,1,50,50,pop.m_hWnd,0); kid.CreateEx(0,cls,L"p",WS_CHILD|WS_VISIBLE,60,1,50,50,pop.m_hWnd,0); lone.CreateEx(0,cls,L"p",WS_POPUP|WS_VISIBLE,160,1,50,50,0,0);
 names[pop.m_hWnd]="pop";names[pop2.m_hWnd]="pop2";names[kid.m_hWnd]="kid";names[lone.m_hWnd]="lone";
 W<CWnd>*ws[]={&pop,&pop2,&kid,&lone}; 
 for(auto*w:ws) for(HWND act:{w==&kid?pop.m_hWnd:w->m_hWnd,par.m_hWnd,oth.m_hWnd}) for(UINT c:{SC_MOVE|2,SC_MOVE,SC_SIZE|1,SC_CLOSE,SC_KEYMENU,SC_NEXTWINDOW,SC_PREVWINDOW,SC_MOUSEMENU,SC_RESTORE,SC_MINIMIZE,SC_MAXIMIZE,SC_TASKLIST,0,0x1000}) for(LPARAM l:{(LPARAM)0,(LPARAM)VK_F6,(LPARAM)VK_TAB,(LPARAM)'-',(LPARAM)' ',(LPARAM)'a',(LPARAM)0x500000|VK_F6,(LPARAM)0x500000}){
   for(auto*q:{(W<CWnd>*)&par,(W<CWnd>*)&oth,&pop,&pop2,&kid,&lone}) q->quiet=true; par.quiet=oth.quiet=true;
   par.EnableWindow(TRUE); ::SetActiveWindow(act); for(auto*q:ws)q->quiet=false; par.quiet=oth.quiet=false;
   P("## %s act %s cmd %x l=%llx",w->nm,N(act),c,(long long)l); BOOL r=w->HandleFloatingSysCommand(c,l); P("=%d active %s focus %s",r,N(::GetActiveWindow()),N(::GetFocus())); }
 P("done"); DONE(); }
