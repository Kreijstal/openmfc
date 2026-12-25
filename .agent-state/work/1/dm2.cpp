#include "res.h"
CWinApp app;
struct D:RDlg{ LRESULT WindowProc(UINT m,WPARAM a,LPARAM b)override{ if(m==WM_NEXTDLGCTL||m==DM_SETDEFID) L("dlg %x %llx",m,m==WM_NEXTDLGCTL&&b?1ull:(ULONGLONG)a); return RDlg::WindowProc(m,a,b);} };
static void Key(int vk,bool d){ BYTE k[256]; GetKeyboardState(k); k[vk]=d?0x80:0; SetKeyboardState(k); }
static HWND Hw(D&d,int id){ auto*c=d.m_pCtrlCont; auto*s=c?c->FindItem(id):nullptr; return s?s->m_hWnd: ::GetDlgItem(d.m_hWnd,id); }
static void SetF(D&d,int id){ auto*c=d.m_pCtrlCont; auto*s=c?c->FindItem(id):nullptr; if(s) s->SetFocus(); else { if(c){ c->OnUIActivate(nullptr); c->m_pSiteFocus=nullptr; } ::SetFocus(::GetDlgItem(d.m_hWnd,id)); } }
static std::string Def(D&d){ char b[60]; std::string r; for(POSITION p=d.m_pCtrlCont->m_listSitesOrWnds.GetHeadPosition();p;){ auto*e=d.m_pCtrlCont->m_listSitesOrWnds.GetNext(p); if(e->m_pSite){ if(e->m_pSite->IsDefaultButton()){sprintf(b," D%d",e->m_pSite->m_nID); r+=b;} } else { LRESULT q=SendMessage(e->m_hWnd,WM_GETDLGCODE,0,0); if(q&DLGC_DEFPUSHBUTTON){sprintf(b," D%d",::GetDlgCtrlID(e->m_hWnd));r+=b;} if((q&DLGC_RADIOBUTTON)&&IsDlgButtonChecked(d.m_hWnd,::GetDlgCtrlID(e->m_hWnd))){ sprintf(b," C%d",::GetDlgCtrlID(e->m_hWnd)); r+=b; } } } return r; }
static HINSTANCE oldr; static void Open(D&d,std::vector<Item>&v,int defs=0){ Tmpl t(true,WS_POPUP|WS_VISIBLE|WS_CAPTION); Init in; for(auto&x:v){ t.add(x); if(x.cls&&x.cls[0]=='{') in.rec((WORD)x.id,WM_OCC_INITNEW,{}); } in.w(0); HINSTANCE h=MakeRes(t.b,in.b); AfxSetResourceHandle(h); d.Create(MAKEINTRESOURCE(1)); AfxSetResourceHandle(oldr); d.SetActiveWindow(); }
static void Pump(){ MSG m; while(PeekMessage(&m,0,0,0,PM_REMOVE)) DispatchMessage(&m); }
static int Send(D&d,UINT msg,WPARAM w,bool sh=false){ if(sh) Key(VK_SHIFT,true); MSG m={}; m.hwnd=::GetFocus(); m.message=msg; m.wParam=w; m.lParam=1; BOOL r=d.IsDialogMessage(&m); if(sh) Key(VK_SHIFT,false); return r; }
static Item O(int k,int id,DWORD st){ return DLGCTL(k,id,st,id%7*20,id%5*12,20,10); }
static void Seq(const char*n,std::vector<Item> v,std::vector<int> start){ D d; g_quiet=true; Open(d,v); if(!d.m_hWnd){puts("no dlg");return;} printf("F== %s at start\n",n); g_quiet=true; printf("  %d%s\n",d.Foc(),Def(d).c_str()); static unsigned seed=77; auto R=[&](unsigned q){seed=seed*1103515245+12345;return (seed>>16)%q;};
 for(int i=0;i<70;i++){ int k=R(14); UINT m=WM_KEYDOWN; WPARAM w=0; bool sh=false; const char*q=""; switch(k){ case 0:case 1:case 2: w=VK_TAB;q="tab";break; case 3:case 4: w=VK_TAB;sh=true;q="stab";break; case 5:w=VK_RIGHT;q="right";break; case 6:w=VK_UP;q="up";break; case 7:w=VK_RETURN;q="ret";break; case 8:w=VK_ESCAPE;q="esc";break; case 9:w='A';q="a";break; default: { static const char*c="blwskyrmcoq"; m=k<13?WM_SYSCHAR:WM_CHAR; w=c[R(11)]; static char bb[20]; sprintf(bb,"%s %c",k<13?"alt":"chr",(char)w); q=bb; } } int f=d.Foc(); printf("F%s %d %s at %d%s\n",n,i,q,f,Def(d).c_str()); g_quiet=false; int r=Send(d,m,w,sh); g_quiet=true; printf("  = %d now %d%s\n",r,d.Foc(),Def(d).c_str()); Pump(); } d.DestroyWindow(); }
#define E(id) W(L"edit",id,WS_TABSTOP|WS_GROUP)
#define B(id,st,t) WA(0x80,id,(st)|WS_TABSTOP|WS_GROUP,0,0,t)
#define G WS_TABSTOP|WS_GROUP
int main(){ setvbuf(stdout,nullptr,_IONBF,0); RegAll(); AfxEnableControlContainer(); oldr=AfxGetResourceHandle();
 Seq("lblwin",{E(101),O(2,102,WS_GROUP),O(0,103,G),B(1,BS_DEFPUSHBUTTON,L"&OK"),B(2,0,L"&Cancel")},{});
 Seq("lbledit",{B(1,BS_DEFPUSHBUTTON,L"&OK"),O(2,102,WS_GROUP),E(103),B(2,0,L"&Cancel")},{});
 Seq("lbledit2",{B(1,BS_DEFPUSHBUTTON,L"&OK"),O(2,102,0),W(L"edit",103,WS_TABSTOP),B(2,0,L"&Cancel")},{});
 Seq("wlblwin",{E(101),O(13,102,WS_GROUP),O(0,103,G),B(1,BS_DEFPUSHBUTTON,L"&OK"),B(2,0,L"&Cancel")},{});
 Seq("oledef",{E(101),O(1,1,G|BS_DEFPUSHBUTTON),O(1,2,G),O(3,104,G),E(105)},{});
 Seq("oledef2",{E(101),O(1,103,G|BS_DEFPUSHBUTTON),B(1,0,L"&OK"),O(1,2,G)},{});
 Seq("mix",{E(101),O(1,102,G),WA(0x82,103,WS_GROUP,0,0,L"&Stat"),O(0,104,G),O(2,105,WS_GROUP),O(3,106,G),WA(0x80,107,BS_AUTORADIOBUTTON|G,0,0,L"&Xone"),WA(0x80,108,BS_AUTORADIOBUTTON,0,0,L"&Yone"),O(10,110,G),O(11,111,WS_TABSTOP),O(0,114,WS_TABSTOP|WS_DISABLED),B(1,BS_DEFPUSHBUTTON,L"&OK"),WA(0x80,2,WS_TABSTOP,0,0,L"&Cancel")},{});
 END; }
