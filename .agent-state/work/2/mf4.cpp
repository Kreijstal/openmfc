#include "mfs.h"
static LONG WINAPI Crash(EXCEPTION_POINTERS*e){ puts("CRASH"); TerminateProcess(GetCurrentProcess(),0); return 0; }
static void St(MF*h){ if(!IsWindow(h->m_hWnd)){puts("  gone");return;} printf("  state %d bar %s embedded %s\n",h->m_preDockStateCurr,W(h->m_pPreDockBar).c_str(),H(h->m_hEmbeddedBar).c_str()); }
static bool Alive(MF*h){ return Names().count(h)!=0; }
static void Case(World&w,const char*t,AFX_PREDOCK_STATE s,CBasePane*bar,AFX_DOCK_METHOD m,POINT p){ printf("--- %s\n",t); MF*h; { Quiet q; if(w.c.GetParentMiniFrame(TRUE)==0) w.c.FloatPane(CRect(620,320,800,500)); Pump(); h=(MF*)w.c.GetParentMiniFrame(TRUE);} SetCursorPos(p.x,p.y); h->SetPreDockState(s,bar,m); Pump(); if(Alive(h)) {St(h); { P("again"); h->SetPreDockState(s,bar,m);} h->SetPreDockState(PDS_NOTHING,0,m); Pump(); if(Alive(h))St(h);} Show(0,{&w.a,&w.b,&w.c}); }
int main(int ac,char**){ World w; SetUnhandledExceptionFilter(Crash); auto&a=w.a,&b=w.b,&c=w.c,&d=w.d; MF*f=w.Float(a,CRect(300,100,600,400)); MF*g=w.Float(b,CRect(820,100,950,300)); 
 Case(w,"nothing",PDS_NOTHING,0,DM_MOUSE,{590,200});
 Case(w,"regular a right",PDS_DOCK_REGULAR,&a,DM_MOUSE,{590,200});
 Case(w,"regular a far",PDS_DOCK_REGULAR,&a,DM_MOUSE,{10,10});
 Case(w,"tab a",PDS_DOCK_TO_TAB,&a,DM_MOUSE,{400,110});
 Case(w,"regular d (docked)",PDS_DOCK_REGULAR,&d,DM_MOUSE,{420,500});
 Case(w,"regular frame edge",PDS_DOCK_REGULAR,0,DM_MOUSE,{60,300});
 Case(w,"regular frame edge std",PDS_DOCK_REGULAR,0,DM_STANDARD,{845,300});
 Done(); }
