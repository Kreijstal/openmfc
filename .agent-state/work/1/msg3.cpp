#include "occ.h"
CWinApp app;
static std::string ord; static BOOL ans; static bool live;
struct Cont:COleControlContainer{ Cont(CWnd*w):COleControlContainer(w){} BOOL HandleSetFocus()override{ ord+='s'; return ans;} BOOL OnPaint(CDC*d)override{ ord+="P"; if(d->GetSafeHdc()&&GetDeviceCaps(d->m_hDC,TECHNOLOGY)>=0) ord+=d->IsKindOf(RUNTIME_CLASS(CPaintDC))?"p":"q"; return ans;} };
template<class B>struct Fr:B{ using CWnd::m_pCtrlCont; BOOL CreateControlContainer(COleControlContainer**p)override{ *p=new Cont(this); return TRUE;} LRESULT DefWindowProc(UINT m,WPARAM a,LPARAM b)override{ if(m==WM_PAINT||m==WM_SETFOCUS) ord+='d'; if(m==WM_ERASEBKGND) ord+='e'; return CWnd::DefWindowProc(m,a,b);} };
struct V:CView{ void OnDraw(CDC*)override{ord+="D";} void PostNcDestroy()override{} }; struct FV:Fr<V>{ };
template<class T>static void Go(const char*n,T&f){ for(int mode=1;mode<5;mode++){ CWnd c[nK]; live=false; if(mode) c[0].CreateControl(Cls(0),nullptr,WS_CHILD|WS_VISIBLE,CRect(0,0,50,50),&f,100); if(mode>1) c[3].CreateControl(Cls(3),nullptr,WS_CHILD|WS_VISIBLE,CRect(0,0,50,50),&f,101); ans=mode&1; if(mode==4) f.m_pCtrlCont->m_pSiteFocus=nullptr; ord.clear(); f.SendMessage(WM_SETFOCUS); printf("%s %d: %s",n,mode,ord.c_str()); ord.clear(); f.Invalidate(FALSE); f.UpdateWindow(); printf(" paint %s\n",ord.c_str()); } }
int main(){ setvbuf(stdout,nullptr,_IONBF,0); RegAll(); AfxEnableControlContainer(); g_quiet=true;
 { Fr<CWnd> f; f.CreateEx(0,AfxRegisterWndClass(0),L"x",WS_OVERLAPPEDWINDOW|WS_VISIBLE,0,0,300,300,0,0); Go("wnd",f); f.DestroyWindow(); }
 { Fr<CDialog> f; Tmpl t(true,WS_POPUP|WS_VISIBLE); f.CreateIndirect(t.p(),0); Go("dlg",f); f.DestroyWindow(); }
 { auto*f=new Fr<CFrameWnd>; f->Create(0,L"f"); f->ShowWindow(SW_SHOW); Go("frame",*f); f->DestroyWindow(); }
 END; }
