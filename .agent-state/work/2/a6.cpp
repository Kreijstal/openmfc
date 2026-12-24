#include "pf.h"
#define ST(T,...) { printf("--%s\n",T); g_ind=1; TRY(__VA_ARGS__); g_ind=0; if(IsWindow(h)) {f->M(" "); WR(" f",h);} else puts(" dead"); }
F* Start(PaneX* p,CRect r){ F*f=MkP(p,WS_POPUP,r); f->ShowWindow(SW_SHOWNOACTIVATE); g_main->SetForegroundWindow(); QUIET(Pump(50); f->SetForegroundWindow(); f->SetFocus(); Pump(100)); return f; }
int main(){ MakeMain(); Mouse(1200,900); CDockingManager::SetDockingMode(DT_IMMEDIATE); PaneX* p; QUIET(p=MakePane(100)); g_log=true; F* f=Start(p,CRect(50,60,250,210)); HWND h=*f; 
 f->M("start"); 
 ST("press", Mouse(100,72,LD)); 
 ST("move 2", Mouse(102,73)); ST("move 60", Mouse(160,132));  ST("move over main", Mouse(600,400));  
 ST("ctrl", Key(VK_CONTROL,0); Mouse(610,410);); ST("ctrl up", Key(VK_CONTROL,1)); ST("release", Mouse(610,410,LU)); 
 ST("press2", Mouse(620,412,LD)); ST("to edge", Mouse(307,450)); WR("p",*p); ST("on",Mouse(312,452)); WR("p",*p); ST("release2", Mouse(312,452,LU)); WR("p",*p); 
 g_log=true; puts("== esc");
 PaneX* q; QUIET(q=MakePane(101)); q->nm="q"; f=Start(q,CRect(50,60,250,210)); h=*f; ST("press", Mouse(100,72,LD)); ST("move", Mouse(160,132)); ST("esc", Key(VK_ESCAPE,0);Key(VK_ESCAPE,1)); ST("move after", Mouse(170,142)); ST("release", Mouse(170,142,LU));
 CRect fr; f->GetWindowRect(fr); int cx=fr.left+50,cy=fr.top+12; ST("press no move", Mouse(cx,cy,LD)); ST("rel", Mouse(cx,cy,LU));
 ST("press", Mouse(cx,cy,LD)); ST("cap lost", ReleaseCapture(); Pump(20)); ST("move after", Mouse(cx+10,cy+10)); ST("release", Mouse(cx+10,cy+10,LU));
 ST("press x", Mouse(cx+10,cy+10,LD)); ST("cancelmode", f->SendMessage(WM_CANCELMODE)); ST("release", Mouse(cx+10,cy+10,LU));
 ST("block", f->m_bBlockMove=true; Mouse(cx,cy,LD); Mouse(cx+30,cy+30)); ST("release",Mouse(cx+30,cy+30,LU)); f->m_bBlockMove=false;
 f->GetWindowRect(fr); cx=fr.left+50,cy=fr.top+12; ST("dblclk", Mouse(cx,cy,LD); Mouse(cx,cy,LU); Mouse(cx,cy,LD); Mouse(cx,cy,LU));
 END; }
