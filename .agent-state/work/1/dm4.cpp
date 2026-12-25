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
#define E(id) W(L"edit",id,WS_TABSTOP|WS_GROUP)
#define G WS_TABSTOP|WS_GROUP
#define B(id,st,t) WA(0x80,id,(st)|G,0,0,t)
static void One(const char*n,std::vector<Item> v,int foc,UINT m,WPARAM w,std::function<void(D&)> f=nullptr){ D d; g_quiet=true; Open(d,v); SetF(d,foc); if(f) f(d); Pump(); printf("F%s at %d%s\n",n,d.Foc(),Def(d).c_str()); g_quiet=false; int r=Send(d,m,w); g_quiet=true; printf("  = %d now %d%s\n",r,d.Foc(),Def(d).c_str()); d.DestroyWindow(); }
int main(){ setvbuf(stdout,nullptr,_IONBF,0); RegAll(); AfxEnableControlContainer(); oldr=AfxGetResourceHandle(); const UINT S=WM_SYSCHAR;
 One("ret focus wless btn",{E(101),B(1,1,L"&O"),O(11,103,G)},103,WM_KEYDOWN,VK_RETURN); One("ret focus wless def",{E(101),B(1,1,L"&O"),O(11,103,G|BS_DEFPUSHBUTTON)},103,WM_KEYDOWN,VK_RETURN); One("ret focus win",{E(101),O(0,103,G)},103,WM_KEYDOWN,VK_RETURN);
 One("other hwnd",{E(101),O(1,103,G),B(1,1,L"&O")},103,WM_KEYDOWN,VK_TAB,[](D&d){ d.m_pCtrlCont->FindItem(103); }); One("keyup",{E(101),O(1,103,G),B(1,1,L"&O")},103,WM_KEYUP,VK_TAB); One("char tab",{E(101),O(1,103,G),B(1,1,L"&O")},103,WM_CHAR,VK_TAB); One("syskey",{E(101),O(1,103,G),B(1,1,L"&O")},103,WM_SYSKEYDOWN,'B'); One("tab wrap one",{O(1,103,G)},103,WM_KEYDOWN,VK_TAB); One("tab hidden",{E(101),O(1,103,G),O(0,104,G),E(105)},101,WM_KEYDOWN,VK_TAB,[](D&d){ d.m_pCtrlCont->FindItem(103)->ShowWindow(SW_HIDE); }); One("tab inv",{E(101),O(6,103,G),O(0,104,G),E(105)},101,WM_KEYDOWN,VK_TAB);
 { D d,e; g_quiet=true; std::vector<Item> v={E(101),O(1,103,G)}; Open(d,v); Open(e,v); SetF(e,103); g_quiet=false; puts("Fforeign at"); int r=Send(d,WM_KEYDOWN,VK_TAB); printf("  = %d\n",r); g_quiet=true; e.DestroyWindow(); d.DestroyWindow(); }
 END; }
