#include "mdi.h"
#include <afxframewndex.h>
#include <afxmdiframewndex.h>
#include <afxcontrolbars.h>
struct A2:CWinAppEx{ BOOL ex=0; int ExitInstance()override{P("ExitInstance"); return 0;} } app;
bool Quit(){ MSG m; bool q=false; for(int i=0;i<3;i++){ while(::PeekMessage(&m,0,0,0,PM_REMOVE)){ if(m.message==WM_QUIT) q=true; else ::DispatchMessage(&m);} } return q; }
template<class T> struct D:T{ void PostNcDestroy()override{} using T::OnClose; };
struct FEx:CFrameWndEx{ void PostNcDestroy()override{} }; struct MEx:CMDIFrameWndEx{ void PostNcDestroy()override{} BOOL PreCreateWindow(CREATESTRUCT&c)override{ if(!c.hMenu) c.hMenu=MkMenu(true); return CMDIFrameWndEx::PreCreateWindow(c);} };
struct MF:CMDIFrameWnd{ void PostNcDestroy()override{} BOOL PreCreateWindow(CREATESTRUCT&c)override{ if(!c.hMenu) c.hMenu=MkMenu(true); return CMDIFrameWnd::PreCreateWindow(c);} }; struct PF:CFrameWnd{ void PostNcDestroy()override{} }; struct Plain:CWnd{};struct Dlg:CDialog{};
template<class F> void One(const char*n,F mk){ for(int uc=0;uc<2;uc++) for(int lock=0;lock<2;lock++) for(int how=0;how<3;how++){ CWnd*w=mk(); app.m_pMainWnd=w; Quit(); AfxOleSetUserCtrl(uc); if(lock) AfxOleLockApp(); P("## %s userctrl %d lock %d %s",n,uc,lock,how==0?"DestroyWindow":how==1?"WM_CLOSE":"::DestroyWindow"); if(how==0) w->DestroyWindow(); else if(how==1) w->SendMessage(WM_CLOSE); else ::DestroyWindow(w->m_hWnd); bool alive=w->m_hWnd!=0; P("quit %d main %d alive %d userctrl %d",Quit(),app.m_pMainWnd!=0,alive,AfxOleGetUserCtrl()); app.m_pMainWnd=0; if(alive) w->DestroyWindow(); if(lock) AfxOleUnlockApp(); P("later quit %d",Quit()); } }
int main(){ INIT(); AfxOleInit(); Quit(); 
 P("state dll %d system %d count %ld ctrl %d thread==app %d",AfxGetModuleState()->m_bDLL,AfxGetModuleState()->m_bSystem,AfxGetModuleState()->m_nObjectCount,AfxGetModuleState()->m_bUserCtrl,AfxGetThread()==AfxGetApp()); AfxPostQuitMessage(3); P("## direct"); P("quit %d",Quit()); for(int dll:{0,1}){ AfxGetModuleState()->m_bDLL=dll; P("## dll %d",dll); AfxPostQuitMessage(3); P("quit %d",Quit()); auto*w=new Plain; w->CreateEx(0,AfxRegisterWndClass(0),L"",WS_OVERLAPPEDWINDOW,0,0,9,9,0,0); app.m_pMainWnd=w; w->DestroyWindow(); P("destroy: quit %d",Quit()); }
 AfxGetModuleState()->m_bDLL=0;
 One("CWnd",[]{auto*w=new Plain; w->CreateEx(0,AfxRegisterWndClass(0),L"",WS_OVERLAPPEDWINDOW,0,0,9,9,0,0); return (CWnd*)w;});
 One("CFrameWnd",[]{auto*w=new PF; w->Create(0,L""); return (CWnd*)w;});
 One("CMDIFrameWnd",[]{auto*w=new MF; w->Create(0,L""); return (CWnd*)w;});
 One("CFrameWndEx",[]{auto*w=new FEx; w->Create(0,L""); return (CWnd*)w;});
 One("CMDIFrameWndEx",[]{auto*w=new MEx; w->Create(0,L""); return (CWnd*)w;});
 P("done"); DONE(); }
