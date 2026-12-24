#include "pf.h"
int main(){ MakeMain(); SetCursorPos(1200,900); HICON ic=LoadIcon(0,IDI_WARNING); PaneX*p=MakePane(100); p->SetIcon(ic,FALSE); p->SetIcon(ic,TRUE); F*f=Mk(); f->AddPane(p); printf("icons %d %d\n",f->GetIcon(FALSE)==ic,f->GetIcon(TRUE)==ic);
 g_log=true; f->defs=true; WINDOWPLACEMENT w; 
 // roll points
 p->SetParent(f); f->OnPaneRecalcLayout(); f->ShowWindow(SW_SHOWNA); for(POINT q:{CPoint(100,70),CPoint(100,150),CPoint(51,61),CPoint(40,40),CPoint(249,209),CPoint(250,210)}) { SetCursorPos(q.x,q.y); printf("%d,%d down%d up%d\n",q.x,q.y,f->IsRollDown(),f->IsRollUp()); f->Pin(); printf(" pinned down%d up%d\n",f->IsRollDown(),f->IsRollUp()); f->Pin(FALSE);} 
 CWnd c; c.CreateEx(WS_EX_TOPMOST,AfxRegisterWndClass(0),L"",WS_POPUP|WS_VISIBLE,CRect(80,60,130,100),0,0); SetCursorPos(100,70); printf("covered down%d up%d\n",f->IsRollDown(),f->IsRollUp()); c.DestroyWindow(); f->ShowWindow(SW_HIDE); printf("hidden down%d up%d\n",f->IsRollDown(),f->IsRollUp());
 // idle paints, ncactivate with pane focus
 f->ShowWindow(SW_SHOWNA); f->ModifyStyle(MFS_SYNCACTIVE,0); p->SetFocus(); printf("focus p %d\n",GetFocus()==*p); f->m_bActive=FALSE; f->SendMessage(WM_NCACTIVATE,1,0); printf("act %d\n",f->m_bActive); f->m_bActive=TRUE; f->SendMessage(WM_NCACTIVATE,0,0); printf("act %d\n",f->m_bActive); f->defs=false; f->noRecalc=true; 
 { MSG m; f->m_nFlags|=0x200; printf("keep nosync %d ",(int)f->SendMessage(WM_NCACTIVATE,0,0)); f->ModifyStyle(0,MFS_SYNCACTIVE); printf("keep sync %d\n",(int)f->SendMessage(WM_NCACTIVATE,0,0)); f->m_nFlags&=~0x200; }
 END; }
