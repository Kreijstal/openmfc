#include "pf.h"
#define ST(T,...) { printf("--%s\n",T); g_ind=1; TRY(__VA_ARGS__); g_ind=0; if(IsWindow(h)) {f->M(" "); WR(" f",h);} else puts(" dead"); }
F* Start(PaneX* p,CRect r){ F*f=MkP(p,WS_POPUP,r); f->ShowWindow(SW_SHOWNOACTIVATE); g_main->SetForegroundWindow(); QUIET(Pump(50); f->SetForegroundWindow(); f->SetFocus(); Pump(100)); return f; }
int main(){ MakeMain(); Mouse(1200,900); CDockingManager::SetDockingMode(DT_IMMEDIATE); PaneX* p; QUIET(p=MakePane(100)); g_log=true; F* f=Start(p,CRect(50,60,250,210)); HWND h=*f; 
 f->M("start"); 
 ST("press", Mouse(100,72,LD)); 
 ST("move 2", Mouse(102,73)); ST("move 60", Mouse(160,132));  ST("move over main", Mouse(600,400));  
 ST("ctrl", Key(VK_CONTROL,0); Mouse(610,410);); ST("ctrl up", Key(VK_CONTROL,1)); ST("release", Mouse(610,410,LU)); 
 ST("press2", Mouse(620,412,LD)); ST("to edge", Mouse(307,450)); WR("p",*p); ST("on",Mouse(312,452)); WR("p",*p); ST("release2", Mouse(312,452,LU)); WR("p",*p); 
 ST("press3", Mouse(320,454,LD)); ST("to edge", Mouse(307,452)); ST("wait", Pump(800)); WR("p",*p); ST("away", Mouse(330,475)); ST("away2", Mouse(530,475)); WR("p",*p); ST("rel",Mouse(530,475,LU)); WR("p",*p); END; }
