#include "pf.h"
#define ST(T,...) { printf("--%s\n",T); g_ind=1; TRY(__VA_ARGS__); g_ind=0; if(IsWindow(h)) {f->M(" "); WR(" f",h);} else puts(" dead"); }
int main(){ MakeMain(); CDockingManager::SetDockingMode(DT_IMMEDIATE); PaneX* q; QUIET(q=MakePane(101)); q->nm="q"; g_log=true; F*f=MkP(q,WS_POPUP,CRect(110,120,310,270)); HWND h=*f; f->ShowWindow(SW_SHOWNOACTIVATE); QUIET(f->SetFocus()); SetCursorPos(160,132); f->M("start");
 LPARAM lp=MAKELPARAM(47,-9);
 #define FL printf("  flags recentfloat%d wasmove%d wastab%d hotspot(%d,%d)\n",q->m_bRecentFloatingState,q->m_bWasFloatingBeforeMove,q->m_bWasFloatingBeforeTabbed,q->GetClientHotSpot().x,q->GetClientHotSpot().y)
 for(int i=0;i<3;++i){ FL; ST("down", f->SendMessage(WM_LBUTTONDOWN,MK_LBUTTON,lp)); printf(" cap %d\n",GetCapture()==h); FL; ST("up", f->SendMessage(WM_LBUTTONUP,0,lp)); printf(" cap %d\n",GetCapture()==h); }
 SetForegroundWindow(*g_main); g_main->SetFocus(); ST("down inactive", f->SendMessage(WM_LBUTTONDOWN,MK_LBUTTON,lp)); FL; ST("up", f->SendMessage(WM_LBUTTONUP,0,lp));
 for(int m=0;m<4;++m){ printf("=== esc %d\n",m); f->ShowWindow(SW_SHOWNOACTIVATE); q->m_bRecentFloatingState=m&1; q->m_bWasFloatingBeforeMove=(m&2)!=0; f->SendMessage(WM_LBUTTONDOWN,MK_LBUTTON,lp); FL; SetCursorPos(200,170); ST("move",f->SendMessage(WM_MOUSEMOVE,MK_LBUTTON,lp)); FL; ST("esc", f->SendMessage(WM_CHAR,27,0)); printf(" cap %d\n",GetCapture()==h); FL; WR("q",*q); ST("up", f->SendMessage(WM_LBUTTONUP,0,lp)); if(!IsWindow(h)||f->GetPane()==0){ f=MkP(q,WS_POPUP,CRect(110,120,310,270)); h=*f; } SetCursorPos(160,132); }
 puts("=== standard esc"); CDockingManager::SetDockingMode(DT_STANDARD); f->ShowWindow(SW_SHOWNOACTIVATE); f->SendMessage(WM_LBUTTONDOWN,MK_LBUTTON,lp); SetCursorPos(200,170); ST("move",f->SendMessage(WM_MOUSEMOVE,MK_LBUTTON,lp)); ST("esc", f->SendMessage(WM_CHAR,27,0)); printf(" cap %d\n",GetCapture()==h); FL; ST("up", f->SendMessage(WM_LBUTTONUP,0,lp));
 END; }
