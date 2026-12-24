#include "ed.h"
#include "detour.h"
App app; Detour*dT; BOOL WINAPI Track(TRACKMOUSEEVENT*t){ P(" TrackMouseEvent flags %x edit %d hover %d size %d",t->dwFlags,CWnd::FromHandlePermanent(t->hwndTrack)!=0,(int)t->dwHoverTime,(int)t->cbSize); return TRUE; }
Detour*dL; HMENU WINAPI Load(HINSTANCE h,LPCWSTR n){ P(" LoadMenu %d inst %d",(int)(INT_PTR)n,h==AfxGetResourceHandle()); if((INT_PTR)n==9) return 0; HMENU m=CreateMenu(),s=CreatePopupMenu(); AppendMenuW(s,0,50,L"First"); AppendMenuW(s,0,51,L"Second"); if((INT_PTR)n!=8) AppendMenuW(m,MF_POPUP,(UINT_PTR)s,L"Sub"); else AppendMenuW(m,0,5,L"noSub"); return m; }
Bt*b; EBar bar; Ed*e;
void S(){ bool o=on; on=false; HWND f=GetFocus(); CString t; int x=-1,y=-1; if(e->m_hWnd){ e->GetWindowText(t); e->GetSel(x,y);} P(" => tracked %d hot %d focus %s text '%ls' sel %d %d contents '%ls'",e->m_bTracked,b->m_bIsHotEdit,f==e->m_hWnd?"edit":f==app.m_pMainWnd->m_hWnd?"frame":f==0?"none":"other",(LPCWSTR)t,x,y,(LPCWSTR)b->m_strContents); on=o; }
int main(){ Start(); 
 { Bt q(3,1); Ed x(q); P("ctor tracked %d ref %d mode %d hwnd %d",x.m_bTracked,&x.m_buttonEdit==&q,x.GetMode(),x.m_hWnd!=0); }
 app.InitContextMenuManager(); Fr*F=new Fr; F->Create(0,L"x",WS_OVERLAPPEDWINDOW|WS_VISIBLE,CRect(50,50,650,450)); app.m_pMainWnd=F; SetCursorPos(700,700);
 bar.Create(F,AFX_DEFAULT_TOOLBAR_STYLE,501); b=new Bt(5,3,ES_AUTOHSCROLL,80); bar.InsertButton(b); bar.AdjustLayout(); Pump(); e=(Ed*)b->m_pWndEdit; e->SetWindowText(L"hello"); F->SetFocus(); Pump();
 dT=new Detour(L"user32","TrackMouseEvent",Track); dL=new Detour(L"user32","LoadMenuW",Load);
 on=true; P("move"); e->OnMouseMove(0,CPoint(3,3)); S(); P("move 2"); e->OnMouseMove(0,CPoint(4,3)); S(); P("leave"); e->OnMouseLeave(); S(); P("leave 2"); e->OnMouseLeave(); S();
 P("move out of client"); e->OnMouseMove(0,CPoint(-5,-5)); S(); P("move button down"); e->OnMouseLeave(); e->OnMouseMove(MK_LBUTTON,CPoint(3,3)); S();
 P("focus while tracked"); e->SetFocus(); S(); P("leave with focus"); e->OnMouseLeave(); S(); P("kill"); F->SetFocus(); S(); P("focus"); e->SetFocus(); S(); P("move with focus"); e->OnMouseMove(0,CPoint(3,3)); S(); P("kill while tracked"); F->SetFocus(); S(); e->OnMouseLeave(); S();
 P("disabled"); e->EnableWindow(FALSE); e->OnMouseMove(0,CPoint(3,3)); S(); e->OnMouseLeave(); e->EnableWindow(TRUE);
 P("click message"); e->SendMessage(WM_LBUTTONDOWN,1,MAKELPARAM(5,5)); S(); e->SendMessage(WM_LBUTTONUP,0,MAKELPARAM(5,5)); S(); F->SetFocus();
 Stop(); }
