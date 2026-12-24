#include "pf.h"
int main(){ MakeMain(); SetCursorPos(1200,900); g_log=true; for(DWORD st:{(DWORD)WS_POPUP,(DWORD)(WS_POPUP|WS_CAPTION|WS_THICKFRAME)}) { F*f=Mk(st); f->ShowWindow(SW_SHOWNA); f->defs=true; for(int y:{65,85,95,120}) printf("%d: %d\n",y,(int)f->SendMessage(WM_NCHITTEST,0,MAKELPARAM(120,y))); printf("out %d\n",(int)f->SendMessage(WM_NCHITTEST,0,MAKELPARAM(5,5)));
 puts("moves"); f->SendMessage(WM_NCMOUSEMOVE,HTCAPTION,MAKELPARAM(120,65)); f->SendMessage(WM_CAPTURECHANGED); f->SendMessage(WM_KEYDOWN,VK_CONTROL); f->SendMessage(WM_LBUTTONUP); 
 puts("capture destroy"); f->EnterDragMode(0); f->DestroyWindow(); }
 puts("teardown focus"); g_log=false; PaneX*p=MakePane(100); F*f=MkP(p); g_log=true; f->EnterDragMode(0); f->ShowWindow(SW_SHOWNA); ReleaseCapture(); printf("cap %d\n",f->m_bCaptured); f->SendMessage(WM_LBUTTONUP); f->EnterDragMode(0); printf("moving %d\n",f->m_bIsMoving); f->SendMessage(WM_MOUSEMOVE,1,0); printf("same pos moving %d\n",f->m_bIsMoving); SetCursorPos(1201,900); f->SendMessage(WM_MOUSEMOVE,1,0); printf("1px moving %d\n",f->m_bIsMoving); f->SendMessage(WM_CANCELMODE); printf("cancel moving %d\n",f->m_bIsMoving);
 // timers
 f->SetDockingTimer(30); for(int i=0;i<12;++i){ Sleep(20); Pump(1);} printf("dock id %d\n",f->m_nDockTimerID); f->KillDockingTimer(); printf("rolltimeout %d\n",CPaneFrameWnd::m_nRollTimeOut);
 // icon
 HICON ic=LoadIcon(0,IDI_WARNING); p->SetIcon(ic,FALSE); p->SetIcon(ic,TRUE); f->AddPane(p); printf("icons %d %d\n",f->GetIcon(FALSE)==ic,f->GetIcon(TRUE)==ic);
 // SaveRecent alone / Enter alone
 p->m_bWasFloatingBeforeMove=FALSE; f->EnterDragMode(0); printf("enter was %d\n",p->m_bWasFloatingBeforeMove); f->m_bCaptured=false; f->SaveRecentFloatingState(); printf("save was %d hot %d %d\n",p->m_bWasFloatingBeforeMove,p->GetClientHotSpot().x,p->GetClientHotSpot().y); CRect r=p->m_recentDockInfo.m_rectRecentFloatingRect; printf("rec %d %d %d %d\n",r.left,r.top,r.right,r.bottom);
 p->m_bWasFloatingBeforeMove=FALSE; f->SendMessage(WM_LBUTTONDOWN,1,0); printf("down was %d\n",p->m_bWasFloatingBeforeMove);
 // widths with hidden
 f->SetCaptionButtons(31); f->ShowButton(9,TRUE); printf("total %d\n",f->GetCaptionButtonTotalWidth()); MINMAXINFO m={}; CSize s(10,20); f->capHeight=40; f->CalcMinSize(s,&m);
 // class of hosts
 class CP : public CPane { public: CP(){} }; CP*c=new CP; c->CPane::Create(0,WS_CHILD|WS_VISIBLE,CRect(0,0,40,40),g_main,140,AFX_CBRS_FLOAT|AFX_CBRS_CLOSE); F*g=MkP(c); printf("plain pane tb%d\n",g->m_bHostsToolbar); CRect b; g->CalcBorderSize(b); printf("border %d ht %d\n",b.left,(int)g->HitTest(CPoint(52,61),FALSE)); g->SizeToContent(); g->R("g"); g->AdjustLayout(); printf("act %d\n",(int)g->SendMessage(WM_MOUSEACTIVATE,(WPARAM)g->m_hWnd,MAKELPARAM(1,WM_LBUTTONDOWN))); g->SendMessage(WM_CONTEXTMENU,0,MAKELPARAM(90,70)); CRect q(50,60,400,210); g->SendMessage(WM_SIZING,2,(LPARAM)&q); printf("sizing %d %d\n",q.Width(),q.Height()); g->SendMessage(WM_CLOSE); 
 // pane style without close
 PaneX*nc; g_log=false; nc=MakePane(150); nc->SetControlBarStyle(AFX_CBRS_FLOAT); g_log=true; F*k=Mk(); k->AddPane(nc); k->SetCaptionButtons(2); k->Btns();
 // main RTL
 g_log=false; g_main->ModifyStyleEx(0,WS_EX_LAYOUTRTL); F*rt=Mk(); printf("rtl ex %x\n",rt->GetExStyle());
 END; }
