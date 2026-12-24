#include "rb.h"
int main(){ setvbuf(stdout,0,_IONBF,0); AfxWinInit(GetModuleHandle(0),0,GetCommandLine(),0); AfxOleInit();
 Fr*f=new Fr; app.m_pMainWnd=f; f->Create(0,L"t",WS_OVERLAPPEDWINDOW,CRect(0,0,400,300)); f->ShowWindow(SW_SHOW); Pump(); f->EnableDocking(CBRS_ALIGN_ANY);
 RB r; r.lm=true; gLog=true; r.Create(f); CStatic s; s.Create(L"st",WS_CHILD,CRect(0,0,30,40),f,78); P("--add hidden static\n"); r.AddBar(&s,L"x"); P("--pump\n"); Pump(); 
 CStatic s2; s2.Create(L"st",WS_CHILD,CRect(0,0,30,40),f,78); P("--add hidden band\n"); r.AddBar(&s2,L"x",0,RBBS_HIDDEN); P("vis %d\n",(int)(s2.GetStyle()>>28)); P("--pump\n"); Pump(); 
 P("--showband 1 1\n"); r.SendMessage(RB_SHOWBAND,1,1); P("--pump\n"); Pump(); P("--showband 1 1 again\n"); r.SendMessage(RB_SHOWBAND,1,1); P("--pump\n"); Pump(); P("--showband 7\n"); r.SendMessage(RB_SHOWBAND,7,1); P("--pump\n"); Pump();
 P("--recalc parent\n"); r.SendMessage(0x368); P("--exported AddBar failing: r2 no hwnd\n"); 
 TB t; t.Mk(f); P("--add tb\n"); r.AddBar(&t); P("--pump\n"); Pump();
 P("--align\n"); r.SetPaneAlignment(CBRS_ALIGN_LEFT); P("--dock\n"); f->DockPane(&r); P("--pump\n"); Pump(); P("--move\n"); f->SetWindowPos(0,0,0,333,300,SWP_NOMOVE); Pump(); P("--destroy\n"); r.DestroyWindow();
 END; }
