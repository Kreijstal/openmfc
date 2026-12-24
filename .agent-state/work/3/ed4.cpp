#include "ed.h"
#include "detour.h"
App app; Bt*b; EBar bar; Ed*e; Fr*F; 
Detour*dT; BOOL WINAPI Track(TRACKMOUSEEVENT*t){ if(on)P(" TrackMouseEvent"); return TRUE; }
Detour*dL,*dF,*dD; HMENU WINAPI Load(HINSTANCE h,LPCWSTR n){ P(" LoadMenu %d inst %d",(int)(INT_PTR)n,h==AfxGetResourceHandle()); if((INT_PTR)n==9) return 0; HMENU m=CreateMenu(),s=CreatePopupMenu(); AppendMenuW(s,0,50,L"First"); AppendMenuW(s,0,51,L"Second"); if((INT_PTR)n!=8) AppendMenuW(m,MF_POPUP,(UINT_PTR)s,L"Sub"); else AppendMenuW(m,0,5,L"noSub"); return m; }
BOOL WINAPI Dest(HMENU m){ if(on)P(" DestroyMenu"); return ORIG(dD,DestroyMenu(m)); }
Detour*dP; BOOL WINAPI Track2(HMENU m,UINT f,int x,int y,HWND w,LPTPMPARAMS p){ P(" TrackPopupMenuEx at %d %d items %d",x,y,GetMenuItemCount(m)); return FALSE; }
Detour*dQ; BOOL WINAPI Track3(HMENU m,UINT f,int x,int y,int r,HWND w,const RECT* p){ P(" TrackPopupMenu at %d %d items %d flags %x wnd %s",x,y,GetMenuItemCount(m),f,w==e->m_hWnd?"edit":w==bar.m_hWnd?"bar":w==F->m_hWnd?"frame":"?"); return FALSE; }
HRSRC WINAPI Find(HMODULE h,LPCWSTR n,LPCWSTR t){ if(on&&t==RT_MENU)P(" FindResource menu %d",(int)(INT_PTR)n); return ORIG(dF,FindResourceW(h,n,t)); }
void S(){ P(" => tracked %d hot %d focus %d",e->m_bTracked,b->m_bIsHotEdit,GetFocus()==e->m_hWnd); }
int main(){ Start(); F=new Fr; F->Create(0,L"x",WS_OVERLAPPEDWINDOW|WS_VISIBLE,CRect(50,50,650,450)); app.m_pMainWnd=F; SetCursorPos(700,700);
 bar.Create(F,AFX_DEFAULT_TOOLBAR_STYLE,501); b=new Bt(5,3,ES_AUTOHSCROLL,80); bar.InsertButton(b); bar.AdjustLayout(); Pump(); e=(Ed*)b->m_pWndEdit; e->SetWindowText(L"hello"); F->SetFocus(); Pump();
 dT=new Detour(L"user32","TrackMouseEvent",Track); dL=new Detour(L"user32","LoadMenuW",Load); dP=new Detour(L"user32","TrackPopupMenuEx",Track2); dQ=new Detour(L"user32","TrackPopupMenu",Track3); dF=new Detour(L"kernel32","FindResourceW",Find); dD=new Detour(L"user32","DestroyMenu",Dest);
 on=true; P("focus not hot"); e->SetFocus(); on=false; F->SetFocus(); on=true; e->OnMouseMove(0,CPoint(1,1)); e->SetFocus(); F->SetFocus(); S(); P("move after kill, tracked"); e->OnMouseMove(0,CPoint(2,2)); S(); e->OnMouseLeave(); S(); P("set hot by hand"); b->m_bIsHotEdit=TRUE; e->OnMouseMove(0,CPoint(2,2)); S(); b->m_bIsHotEdit=FALSE; e->OnMouseMove(0,CPoint(2,2)); S(); e->OnMouseLeave();
 for(int mgr=0;mgr<2;++mgr){ P("== manager %d",mgr); static Mgr*m; if(mgr){ m=new Mgr; P("have %d",app.GetContextMenuManager()!=0); b->SetContextMenuID(7); e->OnContextMenu(e,CPoint(1,2)); P("init %d",app.InitContextMenuManager()); P("app mine %d",app.GetContextMenuManager()==m); }
  for(UINT id: {0,7,8,9}) for(int fo=0;fo<2;++fo) { on=false; if(fo) e->SetFocus(); else F->SetFocus(); on=true; b->SetContextMenuID(id); P("menu %u",id); e->OnContextMenu(e,CPoint(300,200)); S(); } 
  P("by keyboard"); b->SetContextMenuID(7); e->OnContextMenu(e,CPoint(-1,-1)); P("by message"); e->SendMessage(WM_CONTEXTMENU,(WPARAM)e->m_hWnd,MAKELPARAM(70,80)); b->SetContextMenuID(0); if(!mgr){P("no menu, message"); e->SendMessage(WM_CONTEXTMENU,(WPARAM)e->m_hWnd,MAKELPARAM(70,80)); }
 }
 on=false; Stop(); }
