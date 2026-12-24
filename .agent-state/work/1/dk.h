#pragma once
#include "sd.h"
#include <afxpanecontainer.h>
#include <map>
struct Frame:CFrameWndEx{ using CFrameWndEx::m_dockManager; protected: void PostNcDestroy()override{} };
struct Pane:CDockablePane{ CString nm; int minW=20;
 using CDockablePane::Dock;using CPane::m_ptClientHotSpot; using CBasePane::m_dwEnabledAlignment; using CDockablePane::m_nLastPercent;using CDockablePane::m_hDefaultSlider;using CDockablePane::m_bHasGripper;
 BOOL Make(CWnd*p,LPCWSTR n,UINT id,DWORD st=CBRS_LEFT,CSize z=CSize(150,120)){ nm=n; BOOL b=Create(n,p,CRect(CPoint(0,0),z),TRUE,id,WS_CHILD|WS_VISIBLE|WS_CLIPSIBLINGS|WS_CLIPCHILDREN|st|CBRS_FLOAT_MULTI); EnableDocking(CBRS_ALIGN_ANY); return b;}
 void GetMinSize(CSize&s)const override{s=CSize(minW,minW);} };
inline CRect InF(HWND f,HWND w){ CRect r; ::GetWindowRect(w,r); ::MapWindowPoints(0,f,(POINT*)&r,2); return r; }
inline CPaneDivider* DivOf(Pane&p){ return p.GetDefaultPaneDivider(); }
struct DL{HWND f;}; 
inline BOOL CALLBACK EnumD(HWND h,LPARAM l){ CWnd*w=CWnd::FromHandlePermanent(h); if(w&&w->IsKindOf(RUNTIME_CLASS(CPaneDivider))){ CRect r=InF((HWND)l,h); printf("   div %s%s (%d,%d,%d,%d)\n",((CPaneDivider*)w)->IsDefault()?"def":"in",(GetWindowLong(h,GWL_STYLE)&WS_VISIBLE)?"":" hidden",r.left,r.top,r.right,r.bottom);} return TRUE; }
inline CString NameOf(CWnd*w){ CString s; if(!w)return L"-"; if(w->IsKindOf(RUNTIME_CLASS(CTabbedPane))){ s=L"G["; auto*t=((CTabbedPane*)w)->GetUnderlyingWindow(); for(int i=0;t&&i<t->GetTabsNum();++i){CString q;t->GetTabWnd(i)->GetWindowText(q);s+=q+(t->IsTabVisible(i)?L"":L"!")+(i==t->GetActiveTab()?L"*":L"");} s+=L"]";} else w->GetWindowText(s); return s; }
inline void Show1(Frame&f,CWnd*w){ CRect r=InF(f,*w); auto*p=(CDockablePane*)w; printf("   %S%s dk%d tb%d fl%d ah%d al%x grip%d (%d,%d,%d,%d)\n",(LPCWSTR)NameOf(w),(w->GetStyle()&WS_VISIBLE)?"":" hidden",p->IsDocked(),p->IsTabbed(),p->IsFloating(),p->IsAutoHideMode(),p->GetCurrentAlignment(),((Pane*)p)->m_bHasGripper,r.left,r.top,r.right,r.bottom); }
inline void Lay(Frame&f,std::initializer_list<Pane*> ps,const char*t){ printf("== %s\n",t); std::map<HWND,int> seen; for(auto p:ps){ if(!p->m_hWnd)continue; Show1(f,p); CWnd*g=p->GetParentTabbedPane(); if(g&&!seen[g->m_hWnd]++)Show1(f,g); CPaneFrameWnd*m=p->GetParentMiniFrame(); if(m&&!seen[m->m_hWnd]++){CRect r=InF(f,*m);printf("   mini %s%s of %S (%d,%d,%d,%d)\n",m->GetRuntimeClass()->m_lpszClassName,(m->GetStyle()&WS_VISIBLE)?"":" hidden",(LPCWSTR)NameOf(p),r.left,r.top,r.right,r.bottom);} } EnumChildWindows(f,EnumD,(LPARAM)f.m_hWnd); CRect c; if(CWnd*v=f.GetDlgItem(AFX_IDW_PANE_FIRST)){c=InF(f,*v);PR("   view",c);puts("");} }
inline void RI(const char*n,CRecentPaneContainerInfo&i){ printf("     %s ",n);PR("r",i.m_rectDockedRect);printf(" %d%% left%d n%d c%d tc%d",i.m_nRecentPercent,i.m_bIsRecentLeftBar,(int)i.m_lstRecentListOfBars.GetCount(),i.m_pRecentBarContainer!=0,i.m_pRecentContainerOfTabWnd!=0); if(i.m_pRecentBarContainer)printf(" ref%d",(int)i.m_pRecentBarContainer->GetRefCount()); puts("");}
inline void Rec(Pane&p){ auto&i=p.m_recentDockInfo; printf("   recent %S ",(LPCWSTR)p.nm);PR("f",i.m_rectRecentFloatingRect);printf(" al%x tab%d row%d bar%d brow%d sl%d mf%d\n",i.m_dwRecentAlignmentToFrame,i.m_nRecentTabNumber,i.m_nRecentRowIndex,i.m_pRecentDockBar!=0,i.m_pRecentDockBarRow!=0,::IsWindow(i.m_hRecentDefaultSlider),::IsWindow(i.m_hRecentMiniFrame)); RI("sl",i.m_recentSliderInfo);RI("mf",i.m_recentMiniFrameInfo);}
inline void Init(Frame&f){ setvbuf(stdout,0,_IONBF,0); AfxWinInit(GetModuleHandle(0),0,GetCommandLine(),0); AfxOleInit(); app.InitInstance(); f.Create(0,L"f",WS_OVERLAPPEDWINDOW|WS_VISIBLE,CRect(20,20,820,620)); app.m_pMainWnd=&f; f.EnableDocking(CBRS_ALIGN_ANY); f.EnableAutoHidePanes(CBRS_ALIGN_ANY); CWnd*v=new CWnd; v->CreateEx(0,AfxRegisterWndClass(0),L"",WS_CHILD|WS_VISIBLE,CRect(0,0,1,1),&f,AFX_IDW_PANE_FIRST); f.RecalcLayout(); Pump(); }
#define STEP(x) do{ printf("> %s\n",#x); Guard([&]{x;}); Pump(); }while(0)
