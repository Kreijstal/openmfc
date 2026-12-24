#include "pf.h"
#define ST(T,...) { printf("--%s\n",T); g_ind=1; TRY(__VA_ARGS__); g_ind=0; if(IsWindow(h)) f->M(" "); else puts(" dead"); }
int main(){ MakeMain(); Mouse(1200,900); PaneX* p; QUIET(p=MakePane(100)); g_log=true; F* f=MkP(p); HWND h=*f; f->ShowWindow(SW_SHOWNOACTIVATE); Pump(50); f->M("start"); f->Btns(); WR("f",h);
 g_main->SetForegroundWindow(); Pump(50); f->SetForegroundWindow(); f->SetFocus(); Pump(100); printf("fg f %d main %d active %d focus p %d\n",GetForegroundWindow()==h,GetForegroundWindow()==*g_main,GetActiveWindow()==h,GetFocus()==*p); f->defs=true; ST("hover caption", Mouse(100,72)); ST("press", Mouse(100,72,LD)); printf("capture %d active %d focus pane %d\n",GetCapture()==h,GetActiveWindow()==h,GetFocus()==*p);
 ST("move 2", Mouse(102,73)); WR("f",h); ST("move 60", Mouse(160,132)); WR("f",h); ST("move over main", Mouse(600,400)); WR("f",h); ST("release", Mouse(600,400,LU)); WR("f",h); WR("p",*p);
 ST("press2", Mouse(620,402,LD)); ST("to edge", Mouse(307,450)); if(IsWindow(h)) WR("f",h); WR("p",*p); ST("release2", Mouse(307,450,LU)); WR("p",*p); 
 QUIET(Pump(50)); WR("f",h); WR("p",*p);
 END; }
