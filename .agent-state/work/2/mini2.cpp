#include "plog.h"
#include <random>
struct F : CMiniFrameWnd { const char*nm="mini"; bool quiet=false; BOOL sync=2;
 using CMiniFrameWnd::PreCreateWindow; using CMiniFrameWnd::m_bSysTracking;using CMiniFrameWnd::m_bInSys;using CMiniFrameWnd::m_bActive;using CMiniFrameWnd::m_strCaption;using CMiniFrameWnd::m_nFlags;
 LRESULT WindowProc(UINT m,WPARAM w,LPARAM l)override{ if(m==WM_NCCREATE) names[m_hWnd]=nm; if(quiet||Noise(m)) return CMiniFrameWnd::WindowProc(m,w,l); P("%s %s w=%llx l=%llx",nm,M(m),(m==WM_SETTEXT||m==WM_KILLFOCUS||m==WM_SETFOCUS)?0ull:(unsigned long long)w,m==WM_FLOATSTATUS||m==WM_NCACTIVATE||m==WM_SYSCOMMAND?(long long)l:0ll); LRESULT r; {Nest n; r=CMiniFrameWnd::WindowProc(m,w,l);} P("-> %lld act %d fl %x",(long long)r,m_bActive,m_nFlags); return r;}
 LRESULT DefWindowProc(UINT m,WPARAM w,LPARAM l)override{ if(!quiet&&!Noise(m)) P("%s Def %s w=%llx l=%llx",nm,M(m),(m==WM_SETTEXT||m==WM_KILLFOCUS||m==WM_SETFOCUS)?0ull:(unsigned long long)w,m==WM_FLOATSTATUS||m==WM_NCACTIVATE||m==WM_SYSCOMMAND?(long long)l:0ll); return CMiniFrameWnd::DefWindowProc(m,w,l);}
 void PostNcDestroy()override{}
};
struct Par:CFrameWnd{ const char*nm="par"; using CFrameWnd::m_nFlags; using CFrameWnd::m_pViewActive;
 LRESULT WindowProc(UINT m,WPARAM w,LPARAM l)override{ if(m==WM_NCCREATE) names[m_hWnd]=nm; if(Noise(m)) return CFrameWnd::WindowProc(m,w,l); P("%s %s w=%llx",nm,M(m),(m==WM_SETTEXT||m==WM_KILLFOCUS||m==WM_SETFOCUS||m==WM_ACTIVATE)?(unsigned long long)(m==WM_ACTIVATE?LOWORD(w):0):(unsigned long long)w); LRESULT r; {Nest n; r=CFrameWnd::WindowProc(m,w,l);} P("-> %lld",(long long)r); return r;}
 void PostNcDestroy()override{}};
struct A:CWinApp{}app;
int main(){ setvbuf(stdout,0,_IONBF,0); AfxWinInit(::GetModuleHandle(0),0,GetCommandLineW(),0);
 std::mt19937 rng(5); { F f; for(int i=0;i<200;i++){ CREATESTRUCT cs{}; cs.style=rng()&rng()&0xffffff00|(rng()&0x1f00); cs.dwExStyle=rng()&rng(); if(i&1) cs.lpszClass=L"x"; cs.hwndParent=i&2?::GetDesktopWindow():0; cs.x=1;cs.cx=5; auto o=cs; BOOL r=f.PreCreateWindow(cs); P("pre %lx %lx -> %d +%lx -%lx ex +%lx -%lx cls %ls %d %d",o.style,o.dwExStyle,r,cs.style&~o.style,o.style&~cs.style,cs.dwExStyle&~o.dwExStyle,o.dwExStyle&~cs.dwExStyle,cs.lpszClass&&HIWORD(cs.lpszClass)?cs.lpszClass:L"0",cs.x,cs.cx);} }
 int same=0,d=0; for(int i=0;i<4000;i++){ DWORD s=rng()&rng(),e=rng()&rng(); if(i&1){s&=0xff0000;} CRect r(100,100,300,200),q=r,q2=r; CMiniFrameWnd::CalcBorders(r,s,e); ::AdjustWindowRectEx(q,s,FALSE,WS_EX_TOOLWINDOW); if(r==q) same++; else if(d++<8) P("cb %lx %lx %s vs %s",s,e,R(r),R(q)); } P("same %d",same);
 Par par; par.Create(0,L"par",WS_OVERLAPPEDWINDOW|WS_VISIBLE,CRect(10,10,400,300));
 DWORD st[]={WS_POPUP|WS_VISIBLE|WS_CAPTION|WS_SYSMENU,WS_POPUP|WS_CAPTION|WS_SYSMENU|MFS_4THICKFRAME,WS_POPUP|WS_CAPTION|WS_SYSMENU|MFS_THICKFRAME,WS_POPUP|WS_CAPTION|WS_SYSMENU|MFS_THICKFRAME|MFS_MOVEFRAME,WS_POPUP|WS_CAPTION|WS_SYSMENU|MFS_BLOCKSYSMENU,WS_POPUP|WS_CAPTION|WS_SYSMENU|MFS_SYNCACTIVE|MFS_4THICKFRAME|MFS_MOVEFRAME, WS_POPUP|WS_THICKFRAME,WS_POPUP|WS_CAPTION|WS_SYSMENU|WS_THICKFRAME|MFS_MOVEFRAME|MFS_BLOCKSYSMENU};
 for(DWORD s:st){ F f; P("=== %lx",s); f.quiet=true; f.CreateEx(0,0,L"title",s,CRect(50,60,250,160),&par); P("active %d fl %x",f.m_bActive,f.m_nFlags);
  HMENU sm=::GetSystemMenu(f.m_hWnd,FALSE); int n=::GetMenuItemCount(sm); P("sysmenu %d",n); for(int i=0;i<n;i++) P("  %x %x",::GetMenuItemID(sm,i),::GetMenuState(sm,i,MF_BYPOSITION));
  CRect w; f.GetWindowRect(w); char line[400]; for(int y=w.top;y<w.bottom;y+=(y<w.top+30||y>w.bottom-12)?3:20){ int k=0; for(int x=w.left;x<w.right;x+=(x<w.left+25||x>w.right-28)?4:40){ LRESULT a=f.SendMessage(WM_NCHITTEST,0,MAKELPARAM(x,y)),b=::DefWindowProc(f.m_hWnd,WM_NCHITTEST,0,MAKELPARAM(x,y)); k+=sprintf(line+k,a==b?"%lld ":"%lld/%lld ",(long long)a,(long long)b);} P("hit %d %s",y-w.top,line);} 
  MINMAXINFO mm{}; f.SendMessage(WM_GETMINMAXINFO,0,(LPARAM)&mm); P("mm %ld %ld",mm.ptMinTrackSize.x,mm.ptMinTrackSize.y);
  f.quiet=false; P("sync flag tests"); for(WPARAM fl:{0x40,0x4,0x40,0x8,0x40,0x44,0x48,0x14,0xc,0x20,0x30,0x10,0x11,2,3,8}){ LRESULT q=f.SendMessage(WM_FLOATSTATUS,fl,0); P("float %x = %lld vis %d en %d act %d",(int)fl,(long long)q,f.IsWindowVisible(),f.IsWindowEnabled(),f.m_bActive);}
  P("ncactivate direct"); for(int fl:{0,WF_STAYACTIVE,WF_KEEPMINIACTIVE,WF_STAYACTIVE|WF_KEEPMINIACTIVE,WF_STAYDISABLED}) for(int en=0;en<2;en++) for(int pf=0;pf<2;pf++) for(int a=0;a<2;a++){ f.quiet=true; f.EnableWindow(en); f.quiet=false; f.m_nFlags=fl; if(pf) par.m_nFlags|=WF_STAYACTIVE; else par.m_nFlags&=~WF_STAYACTIVE; P("fl %x en %d par %d nca %d",fl,en,pf,a); LRESULT q=f.SendMessage(WM_NCACTIVATE,a,a?7:0); P("= %lld act %d fl %x",(long long)q,f.m_bActive,f.m_nFlags); }
  f.m_nFlags=0; f.quiet=true; f.DestroyWindow(); }
 DONE(); }
