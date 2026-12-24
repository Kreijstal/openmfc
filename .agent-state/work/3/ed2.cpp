#include "ed.h"
App app; Bt*b; EBar bar; Ed*e; Fr*F;
const char* Clip(){ static char r[90]; strcpy(r,"-"); if(OpenClipboard(0)){ HANDLE h=GetClipboardData(CF_UNICODETEXT); if(h){ sprintf(r,"%ls",(LPCWSTR)GlobalLock(h)); GlobalUnlock(h);} CloseClipboard(); } return r; }
void SetClip(const wchar_t*t){ if(OpenClipboard(0)){ EmptyClipboard(); HGLOBAL g=GlobalAlloc(GMEM_MOVEABLE,100); wcscpy((wchar_t*)GlobalLock(g),t); GlobalUnlock(g); SetClipboardData(CF_UNICODETEXT,g); CloseClipboard(); } }
void Keys(bool c,bool s,bool a){ BYTE k[256]={}; if(c) k[VK_CONTROL]=k[VK_LCONTROL]=0x80; if(s) k[VK_SHIFT]=k[VK_LSHIFT]=0x80; if(a) k[VK_MENU]=k[VK_LMENU]=0x80; SetKeyboardState(k); }
void Try(UINT m,WPARAM w,LPARAM l,bool c,bool s,bool a,const char*n){ on=false; e->EnableWindow(); F->SetFocus(); e->SetReadOnly(FALSE); e->SetWindowText(L"abcdef"); e->SetFocus(); e->SetSel(1,3); SetClip(L"XY"); Pump(); e->SetSel(1,3); Keys(c,s,a); MSG g={e->m_hWnd,m,w,l}; on=true; printf("%s%s%s%s msg %x:\n",c?"ctrl+":"",s?"shift+":"",a?"alt+":"",n,m); int r=e->PreTranslateMessage(&g); on=false; Keys(0,0,0); CString t; e->GetWindowText(t); int x,y; e->GetSel(x,y); HWND f=GetFocus(); P(" -> %d focus %s text '%ls' sel %d %d clip '%s' hot %d",r,f==e->m_hWnd?"edit":f==F->m_hWnd?"frame":f==0?"none":"other",(LPCWSTR)t,x,y,Clip(),b->m_bIsHotEdit); }
int main(){ Start(); F=new Fr; F->Create(0,L"x",WS_OVERLAPPEDWINDOW|WS_VISIBLE,CRect(50,50,650,450)); app.m_pMainWnd=F; SetCursorPos(700,700);
 bar.Create(F,AFX_DEFAULT_TOOLBAR_STYLE,501); b=new Bt(5,3,ES_AUTOHSCROLL,80); bar.InsertButton(b); bar.AdjustLayout(); Pump(); e=(Ed*)b->m_pWndEdit;
 struct{int k;const char*n;} ks[]={{VK_ESCAPE,"esc"},{VK_RETURN,"enter"},{VK_TAB,"tab"},{VK_UP,"up"},{VK_DOWN,"down"},{VK_LEFT,"left"},{VK_HOME,"home"},{VK_END,"end"},{VK_DELETE,"del"},{VK_BACK,"back"},{VK_INSERT,"ins"},{'A',"A"},{'C',"C"},{'X',"X"},{'V',"V"},{'Z',"Z"},{'Y',"Y"},{'S',"S"},{VK_F10,"f10"},{VK_F4,"f4"},{VK_NEXT,"pgdn"},{VK_SPACE,"space"}};
 for(int m=0;m<8;++m) for(auto&k:ks) if(m<4||k.k==VK_RETURN||k.k==VK_ESCAPE||k.k==VK_BACK||k.k=='C'||k.k=='A'||k.k==VK_TAB||k.k==VK_DOWN||k.k==VK_DELETE||k.k==VK_INSERT) Try(m>=4?WM_SYSKEYDOWN:WM_KEYDOWN,k.k,1,m&1,m&2,m&4,k.n);
 P("== other messages"); for(UINT m: {WM_KEYUP,WM_CHAR,WM_SYSKEYUP,WM_LBUTTONDOWN,WM_MOUSEMOVE,WM_PASTE}) for(int k: {VK_RETURN,VK_ESCAPE,(int)'C'}) Try(m,k,1,1,0,0,"k");
 for(int k: {VK_ESCAPE,VK_RETURN,(int)'C',(int)'V'}) Try(WM_KEYDOWN,k,0x40000001,k>='A',0,0,"repeat");
 P("== without focus"); for(int k: {VK_ESCAPE,VK_RETURN,VK_TAB,(int)'C'}) { F->SetFocus(); Pump(); Keys(k=='C',0,0); MSG g={e->m_hWnd,WM_KEYDOWN,(WPARAM)k,1}; on=true; int r=e->PreTranslateMessage(&g); on=false; P("%d -> %d frame focus %d",k,r,GetFocus()==F->m_hWnd); Keys(0,0,0);} 
 Stop(); }
