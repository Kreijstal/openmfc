#include "plog.h"
template<class B> struct W:B{ const char*nm; bool quiet=true; CWnd*steal=0; using B::m_nFlags;
 LRESULT WindowProc(UINT m,WPARAM w,LPARAM l)override{ if(!quiet&&!Noise(m)&&m!=WM_FLOATSTATUS&&m!=0x30f&&m!=WM_KILLFOCUS&&m!=WM_NCACTIVATE&&m!=WM_STYLECHANGED&&m!=WM_STYLECHANGING&&m!=WM_ACTIVATETOPLEVEL) P("%s %s w=%llx l=%llx",nm,M(m),m==WM_KILLFOCUS||m==WM_SETFOCUS||m==WM_CAPTURECHANGED||m==WM_CANCELMODE?0ll:(long long)(m==WM_ACTIVATE?LOWORD(w):w),m==WM_SYSCOMMAND?(long long)l:0ll); Nest n; return B::WindowProc(m,w,l);}
 LRESULT DefWindowProc(UINT m,WPARAM w,LPARAM l)override{ if(m==WM_SYSCOMMAND) {if(!quiet)P("%s Def %s %llx %llx",nm,M(m),(long long)w,(long long)l); if(steal) steal->SetFocus(); return 0;} return B::DefWindowProc(m,w,l);} void PostNcDestroy()override{} };
struct A:CWinApp{}app;
int main(){ setvbuf(stdout,0,_IONBF,0); AfxWinInit(::GetModuleHandle(0),0,GetCommandLineW(),0);
 W<CFrameWnd> par; par.nm="par"; par.Create(0,L"par",WS_OVERLAPPEDWINDOW|WS_VISIBLE,CRect(10,10,400,300)); names[par.m_hWnd]="par"; W<CFrameWnd> oth; oth.nm="oth"; oth.Create(0,L"oth",WS_OVERLAPPEDWINDOW|WS_VISIBLE,CRect(10,310,400,500)); names[oth.m_hWnd]="oth";
 W<CMiniFrameWnd> mini; mini.nm="mini"; mini.Create(0,L"m",WS_POPUP|WS_CAPTION|WS_SYSMENU|WS_VISIBLE,CRect(1,1,100,100),&par); names[mini.m_hWnd]="mini";
 W<CWnd> pk,mk,ok; auto mkk=[](W<CWnd>&w,const char*n,CWnd&p){ w.nm=n; w.CreateEx(0,AfxRegisterWndClass(0),L"",WS_CHILD|WS_VISIBLE,0,0,9,9,p.m_hWnd,(HMENU)5); names[w.m_hWnd]=n;}; mkk(pk,"parkid",par);mkk(mk,"minikid",mini);mkk(ok,"othkid",oth);
 auto quiet=[&](bool q){par.quiet=oth.quiet=mini.quiet=pk.quiet=mk.quiet=ok.quiet=q;};
 BYTE k0[256]={}; ::SetKeyboardState(k0);
 int keys[][3]={{0,0,0},{VK_MENU,0,0},{VK_F4,0,0},{VK_MENU,VK_F4,0},{VK_CONTROL,VK_F4,0},{VK_MENU,VK_F4,VK_SHIFT},{VK_SHIFT,0,0},{VK_CONTROL,0,0},{VK_LBUTTON,0,0},{VK_F6,0,0},{VK_F6,VK_SHIFT,0}};
 for(auto&ky:keys) for(UINT c:{SC_CLOSE,SC_CLOSE|3,SC_KEYMENU,SC_NEXTWINDOW,SC_PREVWINDOW,SC_MOVE|2,SC_MOVE}) for(LPARAM l:{(LPARAM)0,(LPARAM)VK_F6,(LPARAM)'-',(LPARAM)0x700000}) for(int how=0;how<2;how++){
  quiet(true); ok.SetFocus(); mk.SetFocus(); BYTE kb[256]={}; for(int q:ky) if(q) kb[q]=0x80; ::SetKeyboardState(kb); quiet(false);
  P("## keys %x %x %x cmd %x l=%llx %s",ky[0],ky[1],ky[2],c,(long long)l,how?"direct":"msg"); LRESULT r= how? mini.HandleFloatingSysCommand(c,l):mini.SendMessage(WM_SYSCOMMAND,c,l); P("=%lld active %s focus %s",(long long)r,N(::GetActiveWindow()),N(::GetFocus())); }
 ::SetKeyboardState(k0); P("@@ focus"); CWnd*all[]={&pk,&mk,&ok,&par,&mini,&oth}; for(CWnd*f:all) for(CWnd*st:{(CWnd*)0,(CWnd*)&ok,(CWnd*)&pk,(CWnd*)&mk}){ quiet(true); f->SetFocus(); P("focus %s steal %s active %s",N(::GetFocus()),N(st),N(::GetActiveWindow())); quiet(false); par.steal=st; mini.HandleFloatingSysCommand(SC_KEYMENU,'-'); quiet(true); P("=> active %s focus %s",N(::GetActiveWindow()),N(::GetFocus())); }
 // parent disabled / child tests
 par.steal=0; quiet(true); mk.SetFocus(); par.EnableWindow(FALSE); quiet(false); P("disabled %d",mini.HandleFloatingSysCommand(SC_KEYMENU,'-')); P("disabled %d",mini.HandleFloatingSysCommand(SC_NEXTWINDOW,VK_F6)); P("active %s focus %s",N(::GetActiveWindow()),N(::GetFocus()));
 P("done"); DONE(); }
