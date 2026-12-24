#include "pf.h"
#define ST(T,...) { printf("--%s\n",T); g_ind=1; TRY(__VA_ARGS__); g_ind=0; if(IsWindow(h)) {f->M(" "); WR(" f",h);} else puts(" dead"); }
F* Start(PaneX* p,CRect r){ F*f=MkP(p,WS_POPUP,r); f->ShowWindow(SW_SHOWNOACTIVATE); g_main->SetForegroundWindow(); QUIET(Pump(50); f->SetForegroundWindow(); f->SetFocus(); Pump(100)); return f; }
int main(){ MakeMain(); Mouse(1200,900); CDockingManager::SetDockingMode(__argc>1?DT_STANDARD:DT_IMMEDIATE); PaneX* p; HWND h=0; F*f=0; 
 
 g_log=true; puts("== esc");
 PaneX* q; QUIET(q=MakePane(101)); q->nm="q"; f=Start(q,CRect(110,120,310,270)); h=*f; CRect fr; int cx=160,cy=132;
 ST("press", Mouse(cx,cy,LD)); ST("cap lost", ReleaseCapture(); Pump(20)); ST("move after", Mouse(cx+10,cy+10)); ST("release", Mouse(cx+10,cy+10,LU)); Pump(600);
 ST("press x", Mouse(cx+10,cy+10,LD)); ST("move",Mouse(cx+20,cy+20)); ST("cancelmode", f->SendMessage(WM_CANCELMODE)); ST("release", Mouse(cx+10,cy+10,LU)); Pump(600);
 f->GetWindowRect(fr); cx=fr.left+50; cy=fr.top+12;
 ST("press x", Mouse(cx+10,cy+10,LD)); ST("char esc", f->SendMessage(WM_CHAR,27,0)); ST("move",Mouse(cx+20,cy+20)); ST("release", Mouse(cx+10,cy+10,LU)); Pump(600);
 f->GetWindowRect(fr); cx=fr.left+50; cy=fr.top+12;
 ST("block", f->m_bBlockMove=true; Mouse(cx,cy,LD); Mouse(cx+30,cy+30)); ST("release",Mouse(cx+30,cy+30,LU)); f->m_bBlockMove=false; Pump(600);
 f->GetWindowRect(fr); cx=fr.right-10; cy=fr.top+12; f->defs=false; f->Btns();
 ST("hover btn", Mouse(cx,cy)); f->Btns(); printf("cap %d\n",GetCapture()==h); ST("press btn", Mouse(cx,cy,LD)); f->Btns(); ST("off btn", Mouse(cx-40,cy)); f->Btns(); ST("on btn", Mouse(cx,cy)); f->Btns(); ST("off again", Mouse(cx-40,cy)); ST("rel off", Mouse(cx-40,cy,LU)); f->Btns(); printf("cap %d\n",GetCapture()==h);
 f->SetRollUpTimer(); f->Btns(); cx-=19; ST("hover pin", Mouse(cx,cy)); ST("press pin", Mouse(cx,cy,LD)); ST("rel pin", Mouse(cx,cy,LU)); f->Btns(); f->KillRollupTimer(); f->M("killed"); cx+=19;
 ST("press close", Mouse(cx,cy,LD)); g_main->closeOk=FALSE; ST("rel close", Mouse(cx,cy,LU)); f->Btns(); g_main->closeOk=TRUE; Pump(500); ST("press close", Mouse(cx,cy,LD)); ST("rel close", Mouse(cx,cy,LU)); f->Btns();
 END; }
