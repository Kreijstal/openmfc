#include "ed.h"
#include "detour.h"
App app; EBar bar; Fr*F; Bt* bs[4];
int Id(HWND h){ return h==0?0:h==F->m_hWnd?1:h==bar.m_hWnd?2:h==app.m_pMainWnd->m_hWnd?3:GetDlgCtrlID(h); }
Detour*dT,*dG,*dN,*dF; HWND WINAPI Tab(HWND d,HWND c,BOOL p){ HWND r=ORIG(dT,GetNextDlgTabItem(d,c,p)); if(on)P(" GetNextDlgTabItem dlg %d ctl %d prev %d -> %d",Id(d),Id(c),p,Id(r)); return r; }
HWND WINAPI Grp(HWND d,HWND c,BOOL p){ if(on)P(" GetNextDlgGroupItem"); return ORIG(dG,GetNextDlgGroupItem(d,c,p)); }
HWND WINAPI Foc(HWND w){ if(on)P(" SetFocus %d",Id(w)); return ORIG(dF,SetFocus(w)); }
void Keys(bool c,bool s,bool a){ BYTE k[256]={}; if(c) k[VK_CONTROL]=k[VK_LCONTROL]=0x80; if(s) k[VK_SHIFT]=k[VK_LSHIFT]=0x80; if(a) k[VK_MENU]=k[VK_LMENU]=0x80; SetKeyboardState(k); }
void T(const char*n,CWnd*e,UINT k,bool c=0,bool s=0){ Keys(c,s,0); MSG g={e->m_hWnd,WM_KEYDOWN,k,1}; P("%s from %d focus %d",n,Id(e->m_hWnd),Id(GetFocus())); on=true; int r=e->PreTranslateMessage(&g); on=false; Keys(0,0,0); P(" -> %d focus %d",r,Id(GetFocus())); }
int main(){ Start(); F=new Fr; F->Create(0,L"x",WS_OVERLAPPEDWINDOW|WS_VISIBLE,CRect(50,50,650,450)); app.m_pMainWnd=F; SetCursorPos(700,700);
 bar.Create(F,AFX_DEFAULT_TOOLBAR_STYLE,501); for(int i=0;i<4;++i){ bs[i]=new Bt(60+i,3,ES_AUTOHSCROLL,80); if(i==2) bar.InsertButton(new CMFCToolBarButton(40,-1,L"b",FALSE)); bar.InsertButton(bs[i]); } bar.AdjustLayout(); Pump();
 dT=new Detour(L"user32","GetNextDlgTabItem",Tab); dG=new Detour(L"user32","GetNextDlgGroupItem",Grp); dF=new Detour(L"user32","SetFocus",Foc);
 for(int ts=0;ts<2;++ts) { if(ts) for(auto b:bs) b->m_pWndEdit->ModifyStyle(0,WS_TABSTOP); P("== tabstop %d",ts); for(int i=0;i<4;++i) for(int s=0;s<4;++s) { bs[i]->m_pWndEdit->SetFocus(); T("tab",bs[i]->m_pWndEdit,VK_TAB,s&2,s&1); } }
 bs[1]->m_pWndEdit->EnableWindow(FALSE); bs[2]->m_pWndEdit->ShowWindow(SW_HIDE); bs[0]->m_pWndEdit->SetFocus(); T("disabled hidden",bs[0]->m_pWndEdit,VK_TAB); bs[1]->m_pWndEdit->EnableWindow(TRUE); bs[2]->m_pWndEdit->ShowWindow(SW_SHOW);
 F->SetFocus(); T("esc no focus",bs[0]->m_pWndEdit,VK_ESCAPE); T("copy no focus",bs[0]->m_pWndEdit,'C',1); bs[1]->m_pWndEdit->SetFocus(); T("copy focus other",bs[0]->m_pWndEdit,'C',1); T("tab focus other",bs[0]->m_pWndEdit,VK_TAB); T("esc focus other",bs[0]->m_pWndEdit,VK_ESCAPE); 
 // edit in a window without frame
 CWnd pop; pop.CreateEx(0,AfxRegisterWndClass(0),L"",WS_POPUP|WS_VISIBLE,CRect(0,0,200,100),0,0); Ed* x=(Ed*)bs[3]->CreateEdit(&pop,CRect(5,5,90,30)); x->SetFocus(); T("popup esc",x,VK_ESCAPE); T("popup tab",x,VK_TAB); 
 CWnd own; own.CreateEx(0,AfxRegisterWndClass(0),L"",WS_POPUP|WS_VISIBLE,CRect(0,0,200,100),F,0); Ed* y=(Ed*)bs[3]->CreateEdit(&own,CRect(5,5,90,30)); y->SetFocus(); T("owned esc",y,VK_ESCAPE);
 Ed* z=(Ed*)bs[3]->CreateEdit(F,CRect(5,205,90,230)); z->SetFocus(); T("in frame tab",z,VK_TAB);
 CFrameWnd* sub=new CFrameWnd; sub->Create(0,L"",WS_POPUP|WS_VISIBLE,CRect(0,0,200,100),F); Ed* w=(Ed*)bs[3]->CreateEdit(sub,CRect(5,5,90,30)); w->SetFocus(); T("subframe esc",w,VK_ESCAPE); P("sub focus %d",GetFocus()==sub->m_hWnd); app.m_pMainWnd=0; w->SetFocus(); app.m_pMainWnd=F; 
 Stop(); }
