#include <afxwin.h>
#include <afxext.h>
#include <afxcmn.h>
#include <afxpriv.h>
#include <cstdio>
#include <string>
int depth=0; bool logon=true; std::string out;
#define LOG(...) do{ if(logon){ printf("%*s",depth*2,""); printf(__VA_ARGS__); puts(""); } }while(0)
struct App:CWinApp{} app;
const char* Name(UINT m){ switch(m){
#define N(x) case x: return #x;
N(RB_INSERTBANDW)N(RB_INSERTBANDA)N(RB_SETPARENT)N(RB_GETRECT)N(RB_GETBANDCOUNT)N(RB_GETBANDINFOW)N(RB_GETBANDINFOA)N(RB_MAXIMIZEBAND)N(RB_SHOWBAND)N(RB_SETBANDINFOW)N(RB_SIZETORECT)N(RB_GETBARHEIGHT)N(RB_GETBARINFO)N(RB_SETBARINFO)N(RB_IDTOINDEX)N(RB_GETBANDBORDERS)N(RB_MOVEBAND)N(RB_DELETEBAND)N(RB_MINIMIZEBAND)N(RB_GETROWHEIGHT)N(RB_GETROWCOUNT)N(RB_HITTEST)
N(WM_CREATE)N(WM_NCCREATE)N(WM_SIZE)N(WM_MOVE)N(WM_WINDOWPOSCHANGING)N(WM_WINDOWPOSCHANGED)N(WM_NCCALCSIZE)N(WM_NCPAINT)N(WM_PAINT)N(WM_ERASEBKGND)N(WM_SHOWWINDOW)N(WM_STYLECHANGING)N(WM_STYLECHANGED)N(WM_NOTIFYFORMAT)N(WM_PARENTNOTIFY)N(WM_NOTIFY)N(WM_COMMAND)N(WM_SETREDRAW)N(WM_GETFONT)N(WM_SETFONT)N(WM_DESTROY)N(WM_NCDESTROY)N(WM_THEMECHANGED)N(WM_CTLCOLOREDIT)N(WM_CTLCOLORSTATIC)
N(WM_SIZEPARENT)N(WM_IDLEUPDATECMDUI)N(WM_INITIALUPDATE)N(WM_RECALCPARENT)N(WM_FLOATSTATUS)N(WM_SETMESSAGESTRING)N(WM_POPMESSAGESTRING)N(WM_QUERYAFXWNDPROC)N(WM_GETMINMAXINFO)N(WM_SIZECHILD)N(WM_HELPHITTEST)
N(WM_MOUSEMOVE)N(WM_LBUTTONDOWN)N(WM_LBUTTONUP)N(WM_CAPTURECHANGED)N(WM_GETICON)N(WM_SETTEXT)N(WM_GETTEXT)N(WM_NCHITTEST)N(WM_SETCURSOR)N(WM_WINDOWPOSCHANGING+0x1000)
} static char b[4][16]; static int i; i=(i+1)&3; sprintf(b[i],"0x%x",m); return b[i]; }
bool Skip(UINT m){ return m==WM_GETICON||m==WM_QUERYAFXWNDPROC||m==WM_NCHITTEST||m==WM_SETCURSOR; }
void Band(const REBARBANDINFOW*b){ LOG("band size %u mask %x style %x fore %lx back %lx text %ls cch %u image %d child %d min %u,%u cx %u bmp %d id %u cyc %u max %u int %u ideal %u lp %d",b->cbSize,b->fMask,b->fStyle,b->fMask&RBBIM_COLORS?b->clrFore:0,b->fMask&RBBIM_COLORS?b->clrBack:0,b->fMask&RBBIM_TEXT?b->lpText?b->lpText:L"NULL":L"-",b->fMask&RBBIM_TEXT?b->cch:0,b->fMask&RBBIM_IMAGE?b->iImage:0,b->fMask&RBBIM_CHILD?(b->hwndChild?::GetDlgCtrlID(b->hwndChild):-1):-2,b->fMask&RBBIM_CHILDSIZE?b->cxMinChild:0,b->fMask&RBBIM_CHILDSIZE?b->cyMinChild:0,b->fMask&RBBIM_SIZE?b->cx:0,b->fMask&RBBIM_BACKGROUND?b->hbmBack!=0:-1,b->fMask&RBBIM_ID?b->wID:0,b->fMask&RBBIM_CHILDSIZE?b->cyChild:0,b->fMask&RBBIM_CHILDSIZE?b->cyMaxChild:0,b->fMask&RBBIM_CHILDSIZE?b->cyIntegral:0,b->fMask&RBBIM_IDEALSIZE?b->cxIdeal:0,b->fMask&RBBIM_LPARAM?(int)b->lParam:0); }
struct Bar:CReBar{ using CReBar::m_nReBarBandInfoSize; int skipnc=0;
 LRESULT WindowProc(UINT m,WPARAM w,LPARAM l)override{ if(Skip(m))return CReBar::WindowProc(m,w,l); LPARAM ls=l; bool ptr=l>0xffffffffLL||l<-0x80000000LL; LOG("bar %s %llx %llx",Name(m),(m==WM_ERASEBKGND||m==WM_NCPAINT||m==WM_COMMAND)?0:w,ptr||m==WM_COMMAND||m==WM_PARENTNOTIFY||m==WM_NOTIFYFORMAT?0:l); if(m==RB_INSERTBANDW||m==RB_SETBANDINFOW)Band((REBARBANDINFOW*)l); ++depth; LRESULT r=CReBar::WindowProc(m,w,l); --depth; 
   if(m!=RB_SETPARENT&&m!=WM_CTLCOLORSTATIC)LOG("=> %lld",(long long)r); return r; }
 LRESULT DefWindowProc(UINT m,WPARAM w,LPARAM l)override{ if(!Skip(m))LOG("def %s",Name(m)); return CReBar::DefWindowProc(m,w,l); }
 CSize CalcFixedLayout(BOOL s,BOOL h)override{ LOG("fixed %d %d",s,h); ++depth; CSize z=CReBar::CalcFixedLayout(s,h); --depth; LOG("= %d,%d",z.cx,z.cy); return z; }
 CSize CalcDynamicLayout(int n,DWORD m)override{ LOG("dynamic %d %x",n,m); ++depth; CSize z=CReBar::CalcDynamicLayout(n,m); --depth; LOG("= %d,%d",z.cx,z.cy); return z; }
 BOOL PreCreateWindow(CREATESTRUCT&c)override{ LOG("precreate class %d style %lx ex %lx rect %d,%d,%d,%d id %d",c.lpszClass&&(ULONG_PTR)c.lpszClass>65535?(int)wcslen(c.lpszClass):-1,c.style,c.dwExStyle,c.x,c.y,c.cx,c.cy,(int)(INT_PTR)c.hMenu); if(c.lpszClass&&(ULONG_PTR)c.lpszClass>65535)LOG("class %ls",c.lpszClass); BOOL r=CReBar::PreCreateWindow(c); LOG("pre %d class %ls style %lx ex %lx",r,c.lpszClass,c.style,c.dwExStyle); return r; }
 void OnUpdateCmdUI(CFrameWnd*f,BOOL d)override{ LOG("update %d %d",f!=0,d); ++depth; CReBar::OnUpdateCmdUI(f,d); --depth; }
 void OnBarStyleChange(DWORD a,DWORD b)override{ LOG("stylechange %lx %lx",a,b); CReBar::OnBarStyleChange(a,b); }
 void CalcInsideRect(CRect&r,BOOL h)const override{ LOG("inside %d,%d,%d,%d %d",r.left,r.top,r.right,r.bottom,h); CReBar::CalcInsideRect(r,h); LOG("-> %d,%d,%d,%d",r.left,r.top,r.right,r.bottom); }
 void DoPaint(CDC*d)override{ LOG("dopaint"); CReBar::DoPaint(d); }
 void DrawBorders(CDC*d,CRect&r)override{ LOG("drawborders %d,%d,%d,%d",r.left,r.top,r.right,r.bottom); CReBar::DrawBorders(d,r); }
 void DrawGripper(CDC*d,const CRect&r)override{ LOG("gripper"); CReBar::DrawGripper(d,r); }
 void DrawNCGripper(CDC*d,const CRect&r)override{ LOG("ncgripper"); CReBar::DrawNCGripper(d,r); }
};
struct TB:CToolBar{ int nm; TB(int n):nm(n){} 
 CSize CalcFixedLayout(BOOL s,BOOL h)override{ LOG("tb%d fixed %d %d",nm,s,h); return CToolBar::CalcFixedLayout(s,h);} CSize CalcDynamicLayout(int n,DWORD m)override{ CSize z=CToolBar::CalcDynamicLayout(n,m); LOG("tb%d dynamic %d %x = %d,%d",nm,n,m,z.cx,z.cy); return z; }
 void OnUpdateCmdUI(CFrameWnd*f,BOOL d)override{ LOG("tb%d update %d %d",nm,f!=0,d); }
 LRESULT WindowProc(UINT m,WPARAM w,LPARAM l)override{ if(m==WM_IDLEUPDATECMDUI||m==WM_RECALCPARENT||m==WM_SIZEPARENT)LOG("tb%d %s %llx",nm,Name(m),(long long)w); return CToolBar::WindowProc(m,w,l); }
};
struct Frame:CFrameWnd{ 
 LRESULT WindowProc(UINT m,WPARAM w,LPARAM l)override{ if(m==WM_NOTIFY)LOG("frame notify %d from %d",((NMHDR*)l)->code,(int)((NMHDR*)l)->idFrom); if(m==WM_RECALCPARENT||m==WM_COMMAND||m==WM_PARENTNOTIFY)LOG("frame %s %llx",Name(m),(long long)w); return CFrameWnd::WindowProc(m,w,l); }
 void RecalcLayout(BOOL n)override{ LOG("recalc %d",n); ++depth; CFrameWnd::RecalcLayout(n); --depth; LOG("recalced"); }
};
struct Wnd:CWnd{ };
void St(Bar&b,const char*n){ CRect r; b.GetWindowRect(&r); CWnd*p=b.GetParent(); if(p)p->ScreenToClient(&r); CRect c; b.GetClientRect(&c); printf("%s: style %lx wstyle %lx ex %lx borders %d %d %d %d gap %d mru %u info %u rect %d,%d,%d,%d client %d,%d site %d owner %d count %d\n",n,b.m_dwStyle,b.GetStyle(),b.GetExStyle(),b.m_cxLeftBorder,b.m_cxRightBorder,b.m_cyTopBorder,b.m_cyBottomBorder,b.m_cxDefaultGap,b.m_nMRUWidth,b.m_nReBarBandInfoSize,r.left,r.top,r.right,r.bottom,c.right,c.bottom,b.m_pDockSite!=0,b.GetOwner()==p,b.m_nCount); }
int main(){ setvbuf(stdout,0,_IONBF,0); AfxWinInit(GetModuleHandle(0),0,GetCommandLine(),0); AfxGetMainWnd();
 DWORD ma=0,mi=0; printf("size %d class %s %s\n",(int)sizeof(CReBar),RUNTIME_CLASS(CReBar)->m_lpszClassName,RUNTIME_CLASS(CReBar)->m_pfnGetBaseClass()->m_lpszClassName);
 { Bar b; printf("ctor %d %d %d %d gap %d mru %u info %u style %x\n",b.m_cxLeftBorder,b.m_cxRightBorder,b.m_cyTopBorder,b.m_cyBottomBorder,b.m_cxDefaultGap,b.m_nMRUWidth,b.m_nReBarBandInfoSize,b.m_dwStyle); }
 Frame f; f.Create(0,L"f",WS_OVERLAPPEDWINDOW,CRect(100,100,700,500)); app.m_pMainWnd=&f;
 Bar b; BOOL ok=b.Create(&f); printf("create %d\n",ok); St(b,"b"); 
 UINT ids[]={100,101,0,102,103}; HBITMAP bm=CreateBitmap(64,15,1,4,0);
 TB t1(1),t2(2); logon=false; t1.CreateEx(&b,TBSTYLE_FLAT,WS_CHILD|WS_VISIBLE|CBRS_TOP|CBRS_TOOLTIPS|CBRS_FLYBY,CRect(0,0,0,0),201); t1.SetBitmap(bm); t1.SetButtons(ids,5); t2.CreateEx(&f,TBSTYLE_FLAT,WS_CHILD|WS_VISIBLE|CBRS_ALIGN_TOP,CRect(0,0,0,0),202); t2.SetBitmap(CreateBitmap(64,15,1,4,0)); t2.SetButtons(ids,3); logon=true;
 puts("== AddBar text"); ok=b.AddBar(&t1,L"Tools"); printf("add %d t1 style %lx parent %d\n",ok,t1.GetStyle(),t1.GetParent()==&b); St(b,"b");
 puts("== AddBar colours"); ok=b.AddBar(&t2,RGB(1,2,3),RGB(4,5,6),nullptr,RBBS_BREAK|RBBS_GRIPPERALWAYS); printf("add %d t2 style %lx bar %lx parent %d owner %d\n",ok,t2.GetStyle(),t2.m_dwStyle,t2.GetParent()==&b,t2.GetOwner()==&f); St(b,"b");
 CBitmap bg; bg.CreateBitmap(8,8,1,1,0); Wnd w; logon=false; w.Create(L"EDIT",L"x",WS_CHILD|WS_VISIBLE|WS_BORDER,CRect(0,0,120,22),&b,203); logon=true;
 puts("== AddBar bitmap"); ok=b.AddBar(&w,L"Edit",&bg); printf("add %d\n",ok); St(b,"b");
 puts("== layout"); f.RecalcLayout(TRUE); St(b,"b");
 puts("== show"); f.ShowWindow(SW_SHOW); f.UpdateWindow(); St(b,"b");
 puts("== idle"); b.SendMessage(WM_IDLEUPDATECMDUI,TRUE,0); b.OnUpdateCmdUI(&f,1);
 puts("== hide t2"); f.ShowControlBar(&t2,FALSE,FALSE); f.RecalcLayout(TRUE); St(b,"b"); puts("== show t2"); f.ShowControlBar(&t2,TRUE,FALSE); f.RecalcLayout(TRUE); St(b,"b");
 puts("== hide band"); LRESULT r=b.SendMessage(RB_SHOWBAND,0,0); printf("r %d vis %d\n",(int)r,::IsWindowVisible(t1)); r=b.SendMessage(RB_SHOWBAND,0,1); printf("r %d vis %d\n",(int)r,::IsWindowVisible(t1)); r=b.SendMessage(RB_SHOWBAND,77,1); printf("r %d\n",(int)r);
 puts("== recalcparent"); b.SendMessage(WM_RECALCPARENT,0,0);
 puts("== nc"); b.SendMessage(WM_NCPAINT,1,0); b.RedrawWindow(0,0,RDW_INVALIDATE|RDW_ERASE|RDW_FRAME|RDW_UPDATENOW);
 for(int s=0;s<2;++s)for(int h=0;h<2;++h){ b.CalcFixedLayout(s,h); }
 b.CalcDynamicLayout(200,LM_HORZ); b.CalcDynamicLayout(-1,LM_STRETCH);
 TerminateProcess(GetCurrentProcess(),0); }
