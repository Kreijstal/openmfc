#include "rb.h"
struct T8:TB{ using CMFCToolBar::m_hWndOwner; using CMFCToolBar::m_pDockSite; };
struct E8:CEdit{ using CEdit::m_hWndOwner; };
struct F8:Fr{ LRESULT WindowProc(UINT m,WPARAM w,LPARAM l)override{ if(gLog&&m!=0x7f)P("  F>%x %lx\n",m,(long)LOWORD(w)); return Fr::WindowProc(m,w,l);} };
int main(){ setvbuf(stdout,0,_IONBF,0); AfxWinInit(GetModuleHandle(0),0,GetCommandLine(),0); AfxOleInit();
 F8*f=new F8; app.m_pMainWnd=f; f->Create(0,L"t",WS_OVERLAPPEDWINDOW,CRect(0,0,400,300)); f->ShowWindow(SW_SHOW); Pump(); f->EnableDocking(CBRS_ALIGN_ANY);
 RB r; P("own0 %d\n",r.m_hWndOwner!=0); r.Create(f); P("own1 %d\n",r.m_hWndOwner==f->m_hWnd);
 T8 t; P("tb %d\n",t.m_hWndOwner!=0); t.Mk(f); P("tb owner set %d site %d\n",t.m_hWndOwner==f->m_hWnd,(CWnd*)t.m_pDockSite==f); r.AddBar(&t); P("tb owner after %d rebar %d\n",t.m_hWndOwner==f->m_hWnd,t.m_hWndOwner==r.m_hWnd);
 T8 u; u.Mk(f); u.SetOwner(0); r.AddBar(&u); P("ownerless tb after %d rebar %d\n",u.m_hWndOwner==f->m_hWnd,u.m_hWndOwner==r.m_hWnd);
 E8 e; e.Create(WS_CHILD,CRect(0,0,20,20),f,5); P("edit %d\n",e.m_hWndOwner!=0); r.AddBar(&e); P("edit after %d %d\n",e.m_hWndOwner==f->m_hWnd,e.m_hWndOwner==r.m_hWnd);
 gLog=true; for(int c:{(int)TTN_NEEDTEXTW,(int)TTN_NEEDTEXTA,(int)TTN_SHOW}){ NMTTDISPINFOW w{}; w.hdr.hwndFrom=e.m_hWnd; w.hdr.idFrom=5; w.hdr.code=c; P("to tb %d\n",c); P("%ld\n",(long)t.SendMessage(WM_NOTIFY,5,(LPARAM)&w)); }
 END; }
