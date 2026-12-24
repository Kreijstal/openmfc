#include "rb.h"
struct F9:Fr{ int ret=0; LRESULT WindowProc(UINT m,WPARAM w,LPARAM l)override{ if(gLog&&m!=0x7f)P("  F>%x %lx\n",m,(long)LOWORD(w)); if(gLog&&ret&&m==WM_NOTIFY)return ret; return Fr::WindowProc(m,w,l);} };
struct T9:TB{ BOOL OnCmdMsg(UINT id,int c,void*e,AFX_CMDHANDLERINFO*h)override{ return TB::OnCmdMsg(id,c,e,h);} };
struct Pn:CPane{ CSize CalcFixedLayout(BOOL a,BOOL b)override{ if(gLog)P("  pn.calc %d %d\n",a,b); return CSize(b?32767:44,b?33:32767);} };
struct G9:Fr{};
int main(int ac,char**av){ setvbuf(stdout,0,_IONBF,0); AfxWinInit(GetModuleHandle(0),0,GetCommandLine(),0); AfxOleInit();
 F9*f=new F9; app.m_pMainWnd=f; f->Create(0,L"t",WS_OVERLAPPEDWINDOW,CRect(0,0,400,300)); f->ShowWindow(SW_SHOW); Pump(); f->EnableDocking(CBRS_ALIGN_ANY);
 { RB r; r.Create(f); CEdit e; e.Create(WS_CHILD,CRect(0,0,20,20),f,5); r.AddBar(&e); gLog=true; for(int rt:{0,5}){ f->ret=rt; for(int c:{(int)TTN_NEEDTEXTW,(int)TTN_NEEDTEXTA,(int)TTN_SHOW}){ NMTTDISPINFOW w{}; w.hdr.hwndFrom=e.m_hWnd; w.hdr.idFrom=5; w.hdr.code=c; P("rebar %d ret %d\n",c,rt); P("%ld\n",(long)r.SendMessage(WM_NOTIFY,5,(LPARAM)&w)); } } gLog=false; f->ret=0; 
  puts("dock variants"); f->RecalcLayout(); Style("not docked",r); f->DockPane(&r); Style("dockpane",r); f->RecalcLayout(); Style("recalc",r); r.DestroyWindow(); }
 { RB r; r.Create(f); CEdit e; e.Create(WS_CHILD,CRect(0,0,20,20),f,5); r.AddBar(&e); P("addpane %d\n",f->AddPane(&r)); Style("addpane",r); f->RecalcLayout(); Style("recalc",r); r.DestroyWindow(); }
 for(DWORD al:{(DWORD)CBRS_BOTTOM,(DWORD)CBRS_LEFT,(DWORD)CBRS_RIGHT}){ RB r; r.Create(f,RBS_BANDBORDERS,WS_CHILD|WS_VISIBLE|WS_CLIPSIBLINGS|WS_CLIPCHILDREN|al); CEdit e; e.Create(WS_CHILD,CRect(0,0,20,20),f,5); r.AddBar(&e); TB t; t.Mk(f); r.AddBar(&t); f->DockPane(&r); f->RecalcLayout(); Style("docked",r); Bands(r); TS("t",t); e.DestroyWindow(); t.DestroyWindow(); r.DestroyWindow(); }
 { CMFCStatusBar s; s.Create(f); UINT id[]={0}; s.SetIndicators(id,1); RB r; r.Create(f); TB t; t.Mk(f); r.AddBar(&t); TB u; u.Mk(f,TBSTYLE_FLAT,WS_CHILD|WS_VISIBLE|CBRS_TOP|CBRS_GRIPPER,3,950); u.EnableDocking(CBRS_ALIGN_ANY); f->DockPane(&r); f->DockPane(&u); f->RecalcLayout(); Style("r",r); TS("u",u); CRect c; s.GetWindowRect(c); f->ScreenToClient(c); P("sb %d %d %d %d\n",c.left,c.top,c.right,c.bottom); u.DestroyWindow(); t.DestroyWindow(); r.DestroyWindow(); s.DestroyWindow(); }
 END; }
