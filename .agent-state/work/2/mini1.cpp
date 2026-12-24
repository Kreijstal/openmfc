#include "plog.h"
struct F : CMiniFrameWnd { const char*nm="mini"; BOOL track=TRUE;
 using CMiniFrameWnd::PreCreateWindow; using CMiniFrameWnd::m_bSysTracking;using CMiniFrameWnd::m_bInSys;using CMiniFrameWnd::m_bActive;using CMiniFrameWnd::m_strCaption;using CMiniFrameWnd::m_nFlags;
 BOOL PreCreateWindow(CREATESTRUCT&cs)override{ P("PreCreate in style %08lx ex %08lx class %ls menu %p param %p rect %d %d %d %d parent %s",cs.style,cs.dwExStyle,cs.lpszClass?L"set":L"null",cs.hMenu,cs.lpCreateParams,cs.x,cs.y,cs.cx,cs.cy,N(cs.hwndParent)); BOOL r=CMiniFrameWnd::PreCreateWindow(cs); P("  -> %d style %08lx ex %08lx",r,cs.style,cs.dwExStyle); return r;}
 LRESULT WindowProc(UINT m,WPARAM w,LPARAM l)override{ if(m==WM_NCCREATE) names[m_hWnd]=nm; if(Noise(m)) return CMiniFrameWnd::WindowProc(m,w,l); P("%s %s w=%llx",nm,M(m),(m==WM_SETTEXT||m==WM_KILLFOCUS||m==WM_SETFOCUS)?0ull:(unsigned long long)w); LRESULT r; {Nest n; r=CMiniFrameWnd::WindowProc(m,w,l);} P("-> %lld",(long long)r); return r;}
 void PostNcDestroy()override{}
 void st(const char*t){P("%s: active %d caption '%ls' flags %x style %08lx ex %08lx",t,m_bActive,(LPCWSTR)m_strCaption,m_nFlags,GetStyle(),GetExStyle());}
};
struct A:CWinApp{}app;
int main(){ setvbuf(stdout,0,_IONBF,0); AfxWinInit(::GetModuleHandle(0),0,GetCommandLineW(),0);
 P("sizeof %zu",sizeof(CMiniFrameWnd));
 { F f; P("new: %d '%ls' sys %d in %d",f.m_bActive,(LPCWSTR)f.m_strCaption,f.m_bSysTracking,f.m_bInSys);} 
 DWORD st[]={0,WS_THICKFRAME,WS_CAPTION,WS_THICKFRAME|WS_CAPTION,WS_BORDER,WS_DLGFRAME,WS_POPUP|WS_SYSMENU,MFS_4THICKFRAME,MFS_THICKFRAME,MFS_4THICKFRAME|WS_CAPTION,MFS_THICKFRAME|WS_CAPTION,MFS_THICKFRAME|MFS_4THICKFRAME|WS_CAPTION,MFS_MOVEFRAME|WS_CAPTION,MFS_MOVEFRAME|MFS_THICKFRAME|WS_CAPTION|WS_THICKFRAME,WS_CHILD,WS_CHILD|WS_BORDER};
 DWORD ex[]={0,WS_EX_TOOLWINDOW,WS_EX_CLIENTEDGE,WS_EX_DLGMODALFRAME,WS_EX_WINDOWEDGE};
 for(DWORD s:st)for(DWORD e:ex){CRect r(100,100,300,200),q=r;CMiniFrameWnd::CalcBorders(r,s,e);::AdjustWindowRectEx(q,s,FALSE,e);P("borders %lx %lx %s%s",s,e,R(r),r==q?" =adjust":"");}
 CFrameWnd par; par.Create(0,L"par",WS_OVERLAPPEDWINDOW|WS_VISIBLE,CRect(10,10,400,300)); names[par.m_hWnd]="par";
 for(int k=0;k<9;k++){ F f; DWORD s[]={WS_POPUP|WS_CAPTION|WS_SYSMENU,WS_POPUP|WS_CAPTION|WS_SYSMENU|MFS_THICKFRAME,WS_POPUP|WS_CAPTION|WS_SYSMENU|MFS_4THICKFRAME,WS_POPUP|WS_CAPTION|MFS_SYNCACTIVE,WS_POPUP|WS_CAPTION|MFS_MOVEFRAME,WS_POPUP|WS_CAPTION|MFS_THICKFRAME|MFS_MOVEFRAME,WS_POPUP|WS_BORDER,WS_CHILD|WS_CAPTION,WS_POPUP|WS_CAPTION|WS_THICKFRAME|MFS_THICKFRAME|MFS_4THICKFRAME};
  P("=== create %lx",s[k]); BOOL r=k&1? f.CMiniFrameWnd::Create(0,k==3?0:L"title",s[k],CRect(50,60,250,160),&par,7):f.CreateEx(k==4?WS_EX_TOPMOST:0,0,L"title",s[k],CRect(50,60,250,160),&par,0);
  P("created %d",r); WNDCLASSW wc{}; wchar_t cn[99]; ::GetClassNameW(f.m_hWnd,cn,99); GetClassInfoW(AfxGetInstanceHandle(),cn,&wc); P("class '%ls' style %x cur %d icon %d br %d",cn,wc.style,wc.hCursor==::LoadCursor(0,IDC_ARROW),!!wc.hIcon,!!wc.hbrBackground); f.st("created"); CRect wr; f.GetWindowRect(wr); P("rect %s id %d parent %s owner %s text %d",R(wr),(int)::GetWindowLongPtr(f.m_hWnd,GWLP_ID),N(f.GetParent()),N(::GetWindow(f.m_hWnd,GW_OWNER)),f.GetWindowTextLength()); 
  MINMAXINFO mm{}; mm.ptMinTrackSize={11,12}; f.OnGetMinMaxInfo(&mm); P("minmax %ld %ld",mm.ptMinTrackSize.x,mm.ptMinTrackSize.y);
  CRect w; f.GetWindowRect(w); char line[256]; for(int y=w.top-1;y<=w.bottom;y+=(y<w.top+30||y>w.bottom-12)?3:20){ int n=0; for(int x=w.left-1;x<=w.right;x+=(x<w.left+25||x>w.right-28)?4:40) n+=sprintf(line+n,"%lld/%lld ",(long long)f.OnNcHitTest(CPoint(x,y)),(long long)::DefWindowProc(f.m_hWnd,WM_NCHITTEST,0,MAKELPARAM(x,y))); P("hit %d %s",y-w.top,line);} 
  if(k<4){P("--flags"); for(WPARAM fl:{1,2,4,8,0x10,0x20,0x40,0x44,0x48,3,0xc,0x80,0}){P("float %x",(int)fl);LRESULT q;{Nest n;q=f.SendMessage(WM_FLOATSTATUS,fl,5);}P("= %lld vis %d en %d act %d fl %x",(long long)q,f.IsWindowVisible(),f.IsWindowEnabled(),f.m_bActive,f.m_nFlags);} }
  P("center %lld",(long long)(f.OnQueryCenterWnd(1,2)==(LRESULT)par.m_hWnd)); P("dest"); f.DestroyWindow(); P("end active %d",f.m_bActive);}
 DONE(); }
