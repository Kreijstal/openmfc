#include "plog.h"
struct F : CMiniFrameWnd { LRESULT force=-99; bool quiet=true; 
 using CMiniFrameWnd::m_bSysTracking;using CMiniFrameWnd::m_bInSys;using CMiniFrameWnd::m_bActive;using CMiniFrameWnd::m_strCaption;using CMiniFrameWnd::m_nFlags; using CMiniFrameWnd::DefWindowProc;
 LRESULT WindowProc(UINT m,WPARAM w,LPARAM l)override{ if(quiet) return CMiniFrameWnd::WindowProc(m,w,l); if(m==WM_WINDOWPOSCHANGING){auto*p=(WINDOWPOS*)l; P("POSCHANGING after %s %d %d %d %d flags %x",N(p->hwndInsertAfter),p->x,p->y,p->cx,p->cy,p->flags);} else if(m==WM_STYLECHANGING){auto*s=(STYLESTRUCT*)l;P("STYLE %d %lx->%lx",(int)w,s->styleOld,s->styleNew);} else if(!Noise(m)) P("%s w=%llx l=%llx",M(m),(long long)w,(long long)l); Nest n; return CMiniFrameWnd::WindowProc(m,w,l);}
 LRESULT DefWindowProc(UINT m,WPARAM w,LPARAM l)override{ if(m==WM_NCHITTEST&&force!=-99) return force; if(!quiet&&(m==WM_SYSCOMMAND||m==WM_NCACTIVATE)) {P("Def %s %llx %llx",M(m),(long long)w,(long long)l); if(m==WM_SYSCOMMAND) return 0;} return CMiniFrameWnd::DefWindowProc(m,w,l);}
 void PostNcDestroy()override{}
};
struct Par:CFrameWnd{ bool quiet=true; LRESULT WindowProc(UINT m,WPARAM w,LPARAM l)override{ if(!quiet&&!Noise(m)) P("par %s w=%llx l=%llx",M(m),(long long)w,(long long)l); Nest n; return CFrameWnd::WindowProc(m,w,l);}  LRESULT DefWindowProc(UINT m,WPARAM w,LPARAM l)override{ if(!quiet&&m==WM_SYSCOMMAND) {P("par Def %s %llx %llx",M(m),(long long)w,(long long)l); return 0;} return CFrameWnd::DefWindowProc(m,w,l);} void PostNcDestroy()override{}};
struct A:CWinApp{}app;
int main(){ setvbuf(stdout,0,_IONBF,0); AfxWinInit(::GetModuleHandle(0),0,GetCommandLineW(),0);
 Par par; par.Create(0,L"par",WS_OVERLAPPEDWINDOW|WS_VISIBLE,CRect(10,10,400,300)); names[par.m_hWnd]="par";
 P("frame %d %d edge %d %d border %d %d pad %d",GetSystemMetrics(SM_CXFRAME),GetSystemMetrics(SM_CYFRAME),GetSystemMetrics(SM_CXEDGE),GetSystemMetrics(SM_CYEDGE),GetSystemMetrics(SM_CXBORDER),GetSystemMetrics(SM_CYBORDER),GetSystemMetrics(92));
 for(DWORD s:{0u,(UINT)WS_THICKFRAME,(UINT)MFS_4THICKFRAME,(UINT)(MFS_4THICKFRAME|MFS_THICKFRAME),(UINT)MFS_THICKFRAME,(UINT)MFS_MOVEFRAME,(UINT)(MFS_MOVEFRAME|MFS_4THICKFRAME),(UINT)MFS_BLOCKSYSMENU,(UINT)(MFS_BLOCKSYSMENU|MFS_4THICKFRAME|WS_BORDER),(UINT)(MFS_BLOCKSYSMENU|MFS_MOVEFRAME)}){
  F f; f.CreateEx(0,0,L"title",WS_POPUP|s,CRect(100,200,300,300),&par); names[f.m_hWnd]="mini"; P("== %lx",s);
  for(int h=-2;h<=22;h++){ std::string o; f.force=h; char b[99]; LRESULT last=-77; for(int y=195;y<306;y++){ LRESULT r=f.SendMessage(WM_NCHITTEST,0,MAKELPARAM(150,y)); if(r!=last){sprintf(b,"y%d:%lld ",y,(long long)r);o+=b;last=r;} } last=-77; o+="| "; for(int x=95;x<306;x++){LRESULT r=f.SendMessage(WM_NCHITTEST,0,MAKELPARAM(x,250)); if(r!=last){sprintf(b,"x%d:%lld ",x,(long long)r);o+=b;last=r;} } char t[64]; sprintf(t,"y195:%d | x95:%d ",h,h); if(o!=t) P("%d: %s",h,o.c_str()); }
  f.DestroyWindow(); }
 for(DWORD s:{(UINT)MFS_SYNCACTIVE,0u}){ F f; f.CreateEx(0,0,L"title",WS_POPUP|WS_CAPTION|WS_SYSMENU|s,CRect(100,200,300,300),&par); names[f.m_hWnd]="mini"; P("== float %lx",s); f.quiet=false; par.quiet=false;
  for(int w:{1,2,3,0xc,0x30,0x3f,0x40,0x15,0x2a}){ P("float %x",w); LRESULT r=f.SendMessage(WM_FLOATSTATUS,w,0); P("=%lld",(long long)r); }
  f.EnableWindow(TRUE); f.ShowWindow(SW_SHOW); P("== sys"); f.force=-99;
  for(int act:{0,1}) for(UINT c:{SC_MOVE,SC_SIZE,SC_CLOSE,SC_KEYMENU,SC_NEXTWINDOW,SC_PREVWINDOW,SC_MOUSEMENU,SC_RESTORE,SC_MINIMIZE,SC_MAXIMIZE,SC_VSCROLL,SC_HSCROLL,SC_TASKLIST,SC_SCREENSAVE,SC_HOTKEY,SC_MONITORPOWER,SC_CONTEXTHELP,0x1000,0xf800,0xe146}) for(int lo:{0,2,8,3}) for(LPARAM l:{(LPARAM)0,(LPARAM)0x500040,(LPARAM)'-',(LPARAM)' ',(LPARAM)'a'}){ if(l&&l!=0x500040&&c!=SC_KEYMENU) continue; f.m_nFlags=0; P("sys %x+%d l=%llx act%d",c,lo,(long long)l,act); f.SendMessage(WM_SYSCOMMAND,c+lo,l); }
  f.quiet=par.quiet=true; f.DestroyWindow(); }
 DONE(); }
