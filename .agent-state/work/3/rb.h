#include <afxwin.h>
#include <afxext.h>
#include <afxcontrolbars.h>
#include <cstdio>
#include <initializer_list>
CWinApp app;
static bool gLog=false; static int gCreateCount=0;
#define P(...) printf(__VA_ARGS__)
struct Fr:CFrameWndEx{ using CFrameWndEx::m_dockManager; int n=0; void RecalcLayout(BOOL b=TRUE)override{ if(gLog)P("  [frame RecalcLayout %d]\n",b); ++n; CFrameWndEx::RecalcLayout(b);} BOOL OnCmdMsg(UINT id,int c,void*e,AFX_CMDHANDLERINFO*h)override{ return CFrameWndEx::OnCmdMsg(id,c,e,h);} 
 LRESULT WindowProc(UINT m,WPARAM w,LPARAM l)override{ if(gLog&&(m==WM_NOTIFY||m==0x362||m==0x375||m==0x368)){ if(m==WM_NOTIFY)P("  [frame notify %d]\n",((NMHDR*)l)->code); else P("  [frame msg %x %lx %lx]\n",m,(long)w,(long)l);} return CFrameWndEx::WindowProc(m,w,l);} };
struct RB:CMFCReBar{ using CMFCReBar::OnNcCreate; using CMFCReBar::OnHeightChange; using CMFCReBar::OnNcCalcSize; using CMFCReBar::OnShowBand; using CMFCReBar::OnRecalcParent; using CMFCReBar::OnEraseBkgnd; using CMFCReBar::OnNcPaint; using CMFCReBar::_AddMFCToolBar; using CMFCReBar::m_nReBarBandInfoSize; using CMFCReBar::m_hWndOwner; using CMFCReBar::m_dwStyle; using CMFCReBar::m_dwControlBarStyle; using CMFCReBar::m_dwEnabledAlignment;
 bool lm=false; LRESULT WindowProc(UINT m,WPARAM w,LPARAM l)override{ if(lm)P("   >%x\n",m); LRESULT r=CMFCReBar::WindowProc(m,w,l); if(lm&&m!=0x204e&&m!=0xd&&m!=0xe&&m!=0x7f)P("   rb msg %x %lx -> %lx\n",m,m==0x4e||m==0x85||m==0x83||m==0x14||m==0x210||m==0x46||m==0x47||m==0x407||m==0x55?0:(long)w,m==0x407||m==0x14?0:(long)r); return r; }
 CSize CalcFixedLayout(BOOL a,BOOL b)override{ CSize s=CMFCReBar::CalcFixedLayout(a,b); if(gLog)P("  [rb CalcFixedLayout %d %d -> %d %d]\n",a,b,s.cx,s.cy); return s;}
 void AdjustLayout()override{ if(gLog)P("  [rb AdjustLayout]\n"); CMFCReBar::AdjustLayout(); }
 void AdjustDockingLayout(HDWP h=0)override{ if(gLog)P("  [rb AdjustDockingLayout]\n"); CMFCReBar::AdjustDockingLayout(h); }
 void RecalcLayout()override{ if(gLog)P("  [rb RecalcLayout]\n"); CMFCReBar::RecalcLayout(); }
 void SetPaneAlignment(DWORD a)override{ if(gLog)P("  [rb SetPaneAlignment %lx]\n",a); CMFCReBar::SetPaneAlignment(a);}
 BOOL ShowPaneX(){return 0;}
};
static void Style(const char*t,RB&r){ CRect c; ::GetWindowRect(r.m_hWnd,c); ::MapWindowPoints(0,::GetParent(r.m_hWnd),(POINT*)&c,2); CRect cl; ::GetClientRect(r.m_hWnd,cl); P("%s: style %08lx ex %lx pane %lx align %lx ctl %lx en %lx id %x wrect %d %d %d %d client %d %d bands %d owner %s vis %d border %d\n",t,r.GetStyle(),r.GetExStyle(),r.GetPaneStyle(),r.GetCurrentAlignment(),r.m_dwControlBarStyle,r.m_dwEnabledAlignment,r.GetDlgCtrlID(),c.left,c.top,c.right,c.bottom,cl.right,cl.bottom,(int)r.GetReBarCtrl().GetBandCount(),r.GetOwner()?(r.GetOwner()==r.GetParent()?"parent":"other"):"none",r.IsVisible(),0); }
static void Bands(RB&r){ int n=r.GetReBarCtrl().GetBandCount(); for(int i=0;i<n;++i){ REBARBANDINFO b{}; wchar_t t[80]=L""; b.cbSize=r.GetReBarBandInfoSize(); b.fMask=0x7ff; b.lpText=t; b.cch=80; r.GetReBarCtrl().GetBandInfo(i,&b); CRect k; r.GetReBarCtrl().GetRect(i,k); P("  band %d: style %x fore %lx back %lx text '%ls' img %d child %d min %d %d cx %d bmp %d id %d cyChild %d max %d int %d ideal %d lp %ld head %d rect %d %d %d %d childvis %d\n",i,b.fStyle,b.clrFore,b.clrBack,t,b.iImage,b.hwndChild!=0,b.cxMinChild,b.cyMinChild,b.cx,b.hbmBack!=0,b.wID,b.cyChild,b.cyMaxChild,b.cyIntegral,b.cxIdeal,(long)b.lParam,b.cxHeader,k.left,k.top,k.right,k.bottom,b.hwndChild?(GetWindowLong(b.hwndChild,GWL_STYLE)&WS_VISIBLE)!=0:-1);} }
static void Pump(){ MSG m; while(PeekMessage(&m,0,0,0,PM_REMOVE)){TranslateMessage(&m);DispatchMessage(&m);} }
#define END fflush(stdout); TerminateProcess(GetCurrentProcess(),0)
struct TB:CMFCToolBar{ using CMFCToolBar::m_pParentDockBar; BOOL Mk(CWnd*p,DWORD ex=TBSTYLE_FLAT,DWORD st=WS_CHILD|WS_VISIBLE|CBRS_TOP|CBRS_GRIPPER|CBRS_HIDE_INPLACE,int n=4,UINT id=900){ if(!CreateEx(p,ex,st,CRect(1,1,1,1),id))return FALSE; for(int i=0;i<n;++i)InsertButton(CMFCToolBarButton(1000+i,i,L"b")); return TRUE; }
 CSize CalcFixedLayout(BOOL a,BOOL b)override{ CSize s=CMFCToolBar::CalcFixedLayout(a,b); if(gLog)P("  [tb CalcFixedLayout %d %d -> %d %d]\n",a,b,s.cx,s.cy); return s;} 
 void AdjustLayout()override{ if(gLog)P("  [tb AdjustLayout]\n"); CMFCToolBar::AdjustLayout(); } void AdjustSize(){} 
 };
static void TS(const char*t,CBasePane&b){ CRect c; b.GetWindowRect(c); ::MapWindowPoints(0,::GetParent(b.m_hWnd),(POINT*)&c,2); P("%s: tb style %08lx pane %lx align %lx ctl %lx parent rebar %d owner %d docksite %d rect %d %d %d %d vis %d\n",t,b.GetStyle(),b.GetPaneStyle(),b.GetCurrentAlignment(),b.GetControlBarStyle(),b.GetParent()&&b.GetParent()->IsKindOf(RUNTIME_CLASS(CMFCReBar)),b.GetOwner()==AfxGetMainWnd()?2:b.GetOwner()==b.GetParent()?1:0,b.GetDockSiteFrameWnd()!=0,c.left,c.top,c.right,c.bottom,b.IsVisible()); }
