#include "dk.h"
int dep=0;
#define LG(...) do{printf("%*s",dep*2+4,"");printf(__VA_ARGS__);puts("");}while(0)
struct DD{DD(){++dep;}~DD(){--dep;}};
struct LPn:Pane{ BOOL cf=TRUE;
 BOOL CanFloat()const override{ LG("%S.CanFloat",(LPCWSTR)nm); return cf&&CDockablePane::CanFloat(); }
 void GetMinSize(CSize&s)const override{ s=CSize(minW,minW+3); LG("%S.GetMin",(LPCWSTR)nm);} 
 HICON GetPaneIcon(BOOL b)override{ LG("%S.Icon %d",(LPCWSTR)nm,b); return (HICON)(INT_PTR)(b?0x11:0x22);} 
 void StoreRecentDockSiteInfo()override{ LG("%S.Store",(LPCWSTR)nm); CDockablePane::StoreRecentDockSiteInfo();} 
 void StoreRecentTabRelatedInfo()override{ LG("%S.StoreTab",(LPCWSTR)nm); CDockablePane::StoreRecentTabRelatedInfo();} 
 void OnBeforeChangeParent(CWnd*w,BOOL b)override{ LG("%S.BeforeP %s %d",(LPCWSTR)nm,w?w->GetRuntimeClass()->m_lpszClassName:"-",b); DD d; CDockablePane::OnBeforeChangeParent(w,b);} 
 void OnAfterChangeParent(CWnd*w)override{ LG("%S.AfterP %s",(LPCWSTR)nm,w?w->GetRuntimeClass()->m_lpszClassName:"-"); DD d; CDockablePane::OnAfterChangeParent(w);} 
 void EnableGripper(BOOL b)override{ LG("%S.Gripper %d",(LPCWSTR)nm,b); CDockablePane::EnableGripper(b);} 
 CMFCAutoHideBar* SetAutoHideMode(BOOL m,DWORD a,CMFCAutoHideBar*b,BOOL t)override{ LG("%S.AH %d %x %d %d",(LPCWSTR)nm,m,a,b!=0,t); DD d; return CDockablePane::SetAutoHideMode(m,a,b,t);} 
 BOOL Dock(CBasePane*p,LPCRECT r,AFX_DOCK_METHOD m)override{ LG("%S.Dock m%d",(LPCWSTR)nm,m); DD d; return CDockablePane::Dock(p,r,m);} 
 void ShowPane(BOOL s,BOOL l,BOOL a)override{ LG("%S.ShowPane %d %d %d",(LPCWSTR)nm,s,l,a); DD d; CDockablePane::ShowPane(s,l,a);} 
 BOOL FloatPane(CRect r,AFX_DOCK_METHOD m,bool s)override{ LG("%S.Float m%d %d",(LPCWSTR)nm,m,s); DD d; return CDockablePane::FloatPane(r,m,s);} 
 LRESULT WindowProc(UINT m,WPARAM w,LPARAM l)override{ if(m==WM_SETFOCUS)LG("%S SETFOCUS",(LPCWSTR)nm); if(m==WM_DESTROY)LG("%S DESTROY",(LPCWSTR)nm); return CDockablePane::WindowProc(m,w,l);} 
};
class TG:public CTabbedPane{ DECLARE_SERIAL(TG) public: static bool on; TG():CTabbedPane(TRUE){puts("TG()");} ~TG(){puts("~TG");} using CBaseTabbedPane::m_bAutoDestroy; using CBaseTabbedPane::m_pTabWnd; using CBaseTabbedPane::m_arDefaultTabsOrder; using CBaseTabbedPane::m_bSetCaptionTextToTabName;using CBaseTabbedPane::StoreRecentDockSiteInfo;using CDockablePane::Dock;using CDockablePane::m_bHasGripper;
#define GL(...) if(on)LG(__VA_ARGS__)
 BOOL AddTab(CWnd*w,BOOL v=TRUE,BOOL a=TRUE,BOOL d=TRUE)override{ GL("G.AddTab %S %d %d %d",(LPCWSTR)NameOf(w),v,a,d); DD x; return CTabbedPane::AddTab(w,v,a,d);} 
 BOOL FloatTab(CWnd*w,int i,AFX_DOCK_METHOD m,BOOL h=FALSE)override{ GL("G.FloatTab %S %d m%d %d",(LPCWSTR)NameOf(w),i,m,h); DD x; return CTabbedPane::FloatTab(w,i,m,h);} 
 BOOL DetachPane(CWnd*w,BOOL h=FALSE)override{ GL("G.Detach %S %d",(LPCWSTR)NameOf(w),h); DD x; return CTabbedPane::DetachPane(w,h);} 
 BOOL RemovePane(CWnd*w)override{ GL("G.Remove %S",(LPCWSTR)NameOf(w)); DD x; return CTabbedPane::RemovePane(w);} 
 BOOL ShowTab(CWnd*w,BOOL s,BOOL d,BOOL a)override{ GL("G.ShowTab %S %d %d %d",(LPCWSTR)NameOf(w),s,d,a); DD x; return CTabbedPane::ShowTab(w,s,d,a);} 
 void RecalcLayout()override{ GL("G.Recalc"); DD x; CTabbedPane::RecalcLayout();} 
 void OnActivateTab(int i)override{ GL("G.OnActivate %d",i);} 
 BOOL FloatPane(CRect r,AFX_DOCK_METHOD m,bool s)override{ GL("G.Float m%d %d",m,s); DD x; return CTabbedPane::FloatPane(r,m,s);} 
 BOOL Dock(CBasePane*p,LPCRECT r,AFX_DOCK_METHOD m)override{ GL("G.Dock %d r%d m%d",p!=0,r!=0,m); DD x; return CTabbedPane::Dock(p,r,m);} 
 void ShowPane(BOOL s,BOOL l,BOOL a)override{ GL("G.ShowPane %d %d %d",s,l,a); DD x; CTabbedPane::ShowPane(s,l,a);} 
 void StoreRecentDockSiteInfo()override{ GL("G.Store"); DD x; CTabbedPane::StoreRecentDockSiteInfo();} 
 CMFCAutoHideBar* SetAutoHideMode(BOOL m,DWORD a,CMFCAutoHideBar*b,BOOL t)override{ GL("G.AH %d %x %d %d",m,a,b!=0,t); DD d; return CTabbedPane::SetAutoHideMode(m,a,b,t);} 
 BOOL CheckTabbedBarAlignment()override{ BOOL b=CTabbedPane::CheckTabbedBarAlignment(); GL("G.CheckAl =%d",b); return b;}
 void SetWindowTextLog(){}
 LRESULT WindowProc(UINT m,WPARAM w,LPARAM l)override{ if(on&&(m==WM_SETTEXT||m==WM_SETFOCUS||m==WM_CLOSE||m==WM_DESTROY)){ if(m==WM_SETTEXT)LG("G text '%S'",(LPCWSTR)l); else LG("G msg %x",m);} return CTabbedPane::WindowProc(m,w,l);} 
 void st(){ if(!m_hWnd){puts("  [no wnd]");return;} CString t;GetWindowText(t); CRect r,q(0,0,0,0),c;GetClientRect(c); if(m_pTabWnd&&m_pTabWnd->m_hWnd){m_pTabWnd->GetWindowRect(q);ScreenToClient(q);} CRect a1(0,0,0,0),a2(0,0,0,0);if(m_pTabWnd)GetTabArea(a1,a2); CSize ms(0,0);GetMinSize(ms); printf("  [%S '%S' ad%d cap%d n%d act%d grip%d min%dx%d cf%d ord%d",(LPCWSTR)NameOf(this),(LPCWSTR)t,m_bAutoDestroy,m_bSetCaptionTextToTabName,m_pTabWnd?m_pTabWnd->GetTabsNum():-1,m_pTabWnd?m_pTabWnd->GetActiveTab():-1,m_bHasGripper,ms.cx,ms.cy,CanFloat(),(int)m_arDefaultTabsOrder.GetSize());PR(" c",c);PR(" t",q);PR(" a",a1);PR("",a2);puts("]");}
}; bool TG::on=true; IMPLEMENT_SERIAL(TG,CTabbedPane,VERSIONABLE_SCHEMA|2)
#define S(x) do{printf("> %s\n",#x);Guard([&]{ x; });dep=0;Pump();g.st();}while(0)
