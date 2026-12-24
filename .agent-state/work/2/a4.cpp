#include "pf.h"
#define MSGN(T,...) { printf("--%s\n",T); g_ind=1; TRY(__VA_ARGS__); g_ind=0; if(IsWindow(h)) f->M(" "); else puts(" dead"); }
int main(){ MakeMain(); NONCLIENTMETRICS n={sizeof n}; 
 PaneX* p; QUIET(p=MakePane(100)); g_log=true; F* f=MkP(p); HWND h=*f; f->defs=true; f->ShowWindow(SW_SHOWNOACTIVATE); Pump(20); f->M("start"); f->Btns();
 #define S(m,w,l) printf(" = %lld\n",(long long)SendMessage(h,m,w,l))
 MSGN("size blocked", f->noRecalc=true; f->SetWindowPos(0,0,0,300,250,SWP_NOMOVE|SWP_NOZORDER|SWP_NOACTIVATE)); { CRect c; p->GetClientRect(c); printf("pane %d %d\n",c.Width(),c.Height()); } f->noRecalc=false;
 MSGN("size", f->SetWindowPos(0,0,0,200,150,SWP_NOMOVE|SWP_NOZORDER|SWP_NOACTIVATE)); { CRect c; p->GetClientRect(c); printf("pane %d %d\n",c.Width(),c.Height()); }
 MSGN("move", f->SetWindowPos(0,60,70,0,0,SWP_NOSIZE|SWP_NOZORDER|SWP_NOACTIVATE));
 MSGN("hide",f->ShowWindow(SW_HIDE)); MSGN("show",f->ShowWindow(SW_SHOWNOACTIVATE));
 MSGN("WM_SIZE min", S(WM_SIZE,SIZE_MINIMIZED,0));
 MSGN("erase", CClientDC dc(f); S(WM_ERASEBKGND,(WPARAM)dc.m_hDC,0));
 MSGN("mouseactivate", S(WM_MOUSEACTIVATE,(WPARAM)h,MAKELPARAM(HTCLIENT,WM_LBUTTONDOWN)));
 MSGN("mouseactivate", S(WM_MOUSEACTIVATE,(WPARAM)h,MAKELPARAM(HTCAPTION,WM_LBUTTONDOWN)));
 for(int ht: {HTCLIENT,HTCAPTION,HTLEFT,HTTOP,HTTOPLEFT,HTTOPRIGHT,HTBOTTOMRIGHT,HTCLOSE,HTNOWHERE}) MSGN("setcursor", SetCursor(0); printf("ht %d",ht); S(WM_SETCURSOR,(WPARAM)h,MAKELPARAM(ht,WM_MOUSEMOVE)); HCURSOR c=GetCursor(); printf(" cur arrow%d we%d ns%d nwse%d nesw%d all%d\n",c==LoadCursor(0,IDC_ARROW),c==LoadCursor(0,IDC_SIZEWE),c==LoadCursor(0,IDC_SIZENS),c==LoadCursor(0,IDC_SIZENWSE),c==LoadCursor(0,IDC_SIZENESW),c==LoadCursor(0,IDC_SIZEALL)));
 CRect r(10,10,300,200); MSGN("sizing", S(WM_SIZING,WMSZ_RIGHT,(LPARAM)&r); printf(" r %d %d %d %d\n",r.left,r.top,r.right,r.bottom));
 MSGN("moving", S(WM_MOVING,0,(LPARAM)&r); printf(" r %d %d %d %d\n",r.left,r.top,r.right,r.bottom));
 MSGN("enter", S(WM_ENTERSIZEMOVE,0,0)); MSGN("exit", S(WM_EXITSIZEMOVE,0,0));
 MSGN("ncactivate1", S(WM_NCACTIVATE,1,0)); MSGN("ncactivate0", S(WM_NCACTIVATE,0,0));
 MSGN("activate", S(WM_ACTIVATE,1,0)); MSGN("floatstatus", for(int i: {1,2,4,8,16,32,64,1|4,2|4,3,0}) S(0x36D,i,0)); f->R("fs"); if(!f->IsWindowVisible()) f->ShowWindow(SW_SHOWNOACTIVATE); EnableWindow(h,TRUE);
 MSGN("idle", S(0x363,1,0)); MSGN("idle0", S(0x363,0,0)); 
 MSGN("char x", S(WM_CHAR,'x',0)); MSGN("char esc", S(WM_CHAR,27,0));
 MSGN("cancelmode", S(WM_CANCELMODE,0,0));
 MSGN("timer dock", S(WM_TIMER,0xec04,0)); MSGN("timer roll", S(WM_TIMER,0xec05,0)); MSGN("timer other", S(WM_TIMER,3,0));
 MSGN("setdocktimer", f->SetDockingTimer(100000)); MSGN("again", f->SetDockingTimer(100)); MSGN("kill",f->KillDockingTimer());
 MSGN("roll",f->SetRollUpTimer()); MSGN("roll again",f->SetRollUpTimer()); MSGN("killroll",f->KillRollupTimer());
 MSGN("ctx", S(WM_CONTEXTMENU,(WPARAM)h,MAKELPARAM(100,80))); MSGN("ctx kbd", S(WM_CONTEXTMENU,(WPARAM)h,-1));
 MSGN("setfocus", SetFocus(h)); printf("focus pane %d\n",GetFocus()==*p);
 MSGN("setfocus back", g_main->SetFocus()); 
 MSGN("settingchange", S(WM_SETTINGCHANGE,0,0)); 
 MSGN("minmax", MINMAXINFO m={}; S(WM_GETMINMAXINFO,0,(LPARAM)&m); printf("min %d %d\n",m.ptMinTrackSize.x,m.ptMinTrackSize.y));
 MSGN("checkempty", S(AFX_WM_CHECKEMPTYMINIFRAME,0,0)); MSGN("updtooltips", S(AFX_WM_UPDATETOOLTIPS,-1,0));
 MSGN("nccalc", CRect q(50,60,250,210); S(WM_NCCALCSIZE,0,(LPARAM)&q); printf("%d %d %d %d\n",q.left,q.top,q.right,q.bottom));
 MSGN("nchittest", for(POINT q: {CPoint(100,80),CPoint(100,75),CPoint(61,71),CPoint(258,150),CPoint(150,218),CPoint(245,85),CPoint(100,150),CPoint(5,5)}) S(WM_NCHITTEST,0,MAKELPARAM(q.x,q.y)));
 MSGN("ncmousemove cap", S(WM_NCMOUSEMOVE,HTCAPTION,MAKELPARAM(100,80))); MSGN("ncmousemove btn", S(WM_NCMOUSEMOVE,HTCLIENT,MAKELPARAM(245,85))); f->Btns();
 MSGN("ncmousemove away", S(WM_NCMOUSEMOVE,HTCAPTION,MAKELPARAM(100,80))); f->Btns();
 MSGN("nclbuttondown btn", S(WM_NCLBUTTONDOWN,HTCAPTION,MAKELPARAM(245,85))); f->Btns();
 MSGN("nclbuttondblclk", S(WM_NCLBUTTONDBLCLK,HTCAPTION,MAKELPARAM(100,80)));
 if(IsWindow(h)) MSGN("close", f->PostMessage(WM_CLOSE); Pump(20)); printf("alive %d vis %d panevis %d\n",IsWindow(h),IsWindowVisible(h),p->m_hWnd&&(p->GetStyle()&WS_VISIBLE)!=0);
 END; }
