#include "mdi.h"
#include <tuple>
// hook, pseudo inactive, NCACTIVATE, mouse activate, frame title, direct calls
App app;
struct Hook{ template<int N> long long f(){return 0;} };
long long hookRet=0; int hookIdx;
#define H(n) virtual long long h##n(void*a,void*b,void*c){ P("hook slot %d (%lld)",n,(long long)(n==25?(long long)a&0xffffffff:0)); return hookRet; }
struct FakeHook{ H(0)H(1)H(2)H(3)H(4)H(5)H(6)H(7)H(8)H(9)H(10)H(11)H(12)H(13)H(14)H(15)H(16)H(17)H(18)H(19)H(20)H(21)H(22)H(23)H(24)H(25)H(26)H(27)H(28)H(29)H(30)H(31)H(32)H(33)H(34)H(35)H(36)H(37) } hook;
struct C2:Ch{ using CMDIChildWnd::OnMDIActivate; using CMDIChildWnd::OnNcActivate; using CMDIChildWnd::OnMouseActivate; using CMDIChildWnd::OnSize; LRESULT DefWindowProc(UINT m,WPARAM w,LPARAM l)override{ if(!quiet&&(m==WM_NCACTIVATE||m==WM_MDIACTIVATE||m==WM_MOUSEACTIVATE||m==WM_SIZE)){ P("%s def %s %lld %d",nm,M(m),m==WM_MDIACTIVATE?-1ll:(long long)w,l!=0);} return Ch::DefWindowProc(m,w,l);} };
int main(){ INIT(); Fr fr; fr.nm="frame"; fr.mm=MkMenu(true); fr.Create(0,L"fr",WS_OVERLAPPEDWINDOW|WS_VISIBLE|FWS_ADDTOTITLE,CRect(10,10,600,500)); fr.m_hMenuDefault=fr.mm; names[fr.m_hWndMDIClient]="client"; MClient mc; mc.SubclassWindow(fr.m_hWndMDIClient); app.m_pMainWnd=&fr; DWORD S=WS_CHILD|WS_VISIBLE|WS_OVERLAPPEDWINDOW; CRect q(1,2,153,154);
 C2 a,b; a.nm="A";b.nm="B"; a.logv=b.logv=fr.logv=false; a.Create(0,L"a",S,q,&fr); b.Create(0,L"b",S,q,&fr); V va; va.nm="va"; va.Create(0,0,WS_CHILD|WS_VISIBLE,CRect(0,0,9,9),&a,AFX_IDW_PANE_FIRST); names[va]="va"; a.SetActiveView(&va,FALSE); a.logv=b.logv=fr.logv=true;a.quiet=b.quiet=fr.quiet=false;
 for(int hk=0;hk<4;hk++){ a.m_pNotifyHook=hk&1?(COleFrameHook*)&hook:0; fr.m_pNotifyHook=hk&2?(COleFrameHook*)&hook:0; for(int ret=0;ret<2;ret++){ hookRet=ret; for(int act=0;act<2;act++) for(CWnd*x:{(CWnd*)0,(CWnd*)&a,(CWnd*)&b}) for(CWnd*y:{(CWnd*)0,(CWnd*)&b}){ if(hk==2&&(x||y)) continue; a.m_bPseudoInactive=TRUE; P("## hook %d ret %d act %d %s %s",hk,ret,act,N(x),N(y)); a.OnMDIActivate(act,x,y); P("pseudo %d",a.m_bPseudoInactive); a.m_pNotifyHook=hk&1?(COleFrameHook*)&hook:0; } } }
 a.m_pNotifyHook=0; fr.m_pNotifyHook=0;
 for(int ps=0;ps<2;ps++) for(int on=0;on<2;on++) for(int fl:{0,(int)WF_STAYACTIVE}) for(int en=0;en<2;en++){ a.quiet=true; fr.EnableWindow(1); a.EnableWindow(en); a.quiet=false; a.m_nFlags=fl; a.m_bPseudoInactive=ps; P("## nc ps %d on %d fl %x en %d",ps,on,fl,en); P("=%lld ps %d",(long long)a.SendMessage(WM_NCACTIVATE,on,7),a.m_bPseudoInactive); }
 a.quiet=true;a.EnableWindow(1);a.quiet=false;a.m_nFlags=0;a.m_bPseudoInactive=0; fr.logv=a.logv=b.logv=true;
 for(int act=0;act<2;act++) for(int hit:{HTCLIENT,HTCAPTION,HTCLOSE}) for(int msg:{WM_LBUTTONDOWN,WM_RBUTTONDOWN}){ a.quiet=b.quiet=true; fr.MDIActivate(act?&a:&b); a.quiet=b.quiet=false; P("## mouse act %d hit %d msg %x",act,hit,msg); P("=%lld",(long long)a.SendMessage(WM_MOUSEACTIVATE,(WPARAM)(HWND)fr,MAKELPARAM(hit,msg))); }
 for(int t:{0,1,2,3,4}){ P("## size %d",t); a.SendMessage(WM_SIZE,t,MAKELPARAM(50,60)); }
 DONE(); }
