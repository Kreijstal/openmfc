#pragma once
#include "fz.h"
int ind=0; bool logOn=false;
struct Dp{Dp(){++ind;}~Dp(){--ind;}};
#define L_(...) do{ if(logOn){printf("%*s",ind*2+4,"");printf(__VA_ARGS__);puts("");} }while(0)
#define RR(r) (long)(r).left,(long)(r).top,(long)(r).right,(long)(r).bottom
inline CString NM(CWnd*w){ if(!w)return L"-"; return NameOf(w); }
class LC:public CPaneContainer{ DECLARE_DYNCREATE(LC) public: LC(){}
 CString N()const{ LC*t=(LC*)this; return L"<"+(m_pBarLeftTop?NM(m_pBarLeftTop):m_pLeftContainer?((LC*)m_pLeftContainer)->N():L"-")+L"|"+(m_pBarRightBottom?NM(m_pBarRightBottom):m_pRightContainer?((LC*)m_pRightContainer)->N():L"-")+L">"; }
 void OnShowPane(CDockablePane*p,BOOL b)override{ L_("%S OnShow %S %d",(LPCWSTR)N(),(LPCWSTR)NM(p),b); Dp d; CPaneContainer::OnShowPane(p,b);} 
 int StretchPaneContainer(int o,BOOL h,BOOL l,BOOL m,HDWP&w)override{ L_("%S Stretch %d h%d l%d m%d",(LPCWSTR)N(),o,h,l,m); int r;{Dp d; r=CPaneContainer::StretchPaneContainer(o,h,l,m,w);} L_("=%d",r); return r;}
 int OnMoveInternalPaneDivider(int o,HDWP&w)override{ L_("%S MoveInt %d",(LPCWSTR)N(),o); Dp d; return CPaneContainer::OnMoveInternalPaneDivider(o,w);} 
 void ResizePane(int o,CPane*p,CPaneContainer*c,BOOL h,BOOL l,HDWP&w)override{ L_("%S ResizePane %d %S h%d l%d",(LPCWSTR)N(),o,(LPCWSTR)NM(p),h,l); Dp d; CPaneContainer::ResizePane(o,p,c,h,l,w);} 
 void Resize(CRect r,HDWP&w,BOOL b)override{ CRect q; GetWindowRect(q); L_("%S Resize (%ld,%ld,%ld,%ld) rd%d from %dx%d pct%d",(LPCWSTR)N(),RR(r),b,q.Width(),q.Height(),m_nRecentPercent); Dp d; CPaneContainer::Resize(r,w,b);} 
 void ResizePartOfPaneContainer(int o,BOOL l,HDWP&w)override{ L_("%S ResizePart %d l%d",(LPCWSTR)N(),o,l); Dp d; CPaneContainer::ResizePartOfPaneContainer(o,l,w);} 
 void RemovePane(CDockablePane*p)override{ L_("%S Remove %S",(LPCWSTR)N(),(LPCWSTR)NM(p)); Dp d; CPaneContainer::RemovePane(p);} 
 void DeletePane(CDockablePane*p,BC_FIND_CRITERIA c)override{ L_("%S Delete %S %d",(LPCWSTR)N(),(LPCWSTR)NM(p),c); Dp d; CPaneContainer::DeletePane(p,c);} 
 void StoreRecentDockSiteInfo(CDockablePane*p)override{ L_("%S Store %S",(LPCWSTR)N(),(LPCWSTR)NM(p)); CPaneContainer::StoreRecentDockSiteInfo(p);} 
}; IMPLEMENT_DYNCREATE(LC,CPaneContainer)
class LM:public CPaneContainerManager{ DECLARE_DYNCREATE(LM) public:
 BOOL Create(CWnd*p,CPaneDivider*d,CRuntimeClass*)override{ return CPaneContainerManager::Create(p,d,RUNTIME_CLASS(LC)); }
 void ResizePaneContainers(CRect r,HDWP&w)override{ CRect q;GetWindowRect(q); L_("CM Resize (%ld,%ld,%ld,%ld) from (%ld,%ld,%ld,%ld)",RR(r),RR(q)); Dp d; CPaneContainerManager::ResizePaneContainers(r,w);} 
 void ResizePaneContainers(UINT s,BOOL e,int o,HDWP&w)override{ L_("CM Resize side %d %d %d",s,e,o); Dp d; CPaneContainerManager::ResizePaneContainers(s,e,o,w);} 
 BOOL OnShowPane(CDockablePane*p,BOOL b)override{ L_("CM OnShow %S %d",(LPCWSTR)NM(p),b); Dp d; return CPaneContainerManager::OnShowPane(p,b);} 
 BOOL RemovePaneFromPaneContainer(CDockablePane*p)override{ L_("CM RemovePFC %S",(LPCWSTR)NM(p)); Dp d; return CPaneContainerManager::RemovePaneFromPaneContainer(p);} 
 BOOL InsertPane(CDockablePane*p,CDockablePane*t,DWORD a,LPCRECT r,AFX_DOCK_METHOD m)override{ L_("CM Insert %S at %S %x m%d %d",(LPCWSTR)NM(p),(LPCWSTR)NM(t),a,m,r!=0); if(r)L_(" rect (%ld,%ld,%ld,%ld)",RR(*r)); Dp d; return CPaneContainerManager::InsertPane(p,t,a,r,m);} 
 void AddPane(CDockablePane*p)override{ L_("CM Add %S",(LPCWSTR)NM(p)); Dp d; CPaneContainerManager::AddPane(p);} 
 CDockablePane*AddPaneToRecentPaneContainer(CDockablePane*p,CPaneContainer*c)override{ L_("CM AddRecent %S",(LPCWSTR)NM(p)); Dp d; return CPaneContainerManager::AddPaneToRecentPaneContainer(p,c);} 
 int OnPaneDividerMove(CPaneDivider*s,UINT f,int o,HDWP&w)override{ L_("CM DivMove %d",o); Dp d; return CPaneContainerManager::OnPaneDividerMove(s,f,o,w);} 
 BOOL AddPaneContainerManager(CPaneContainerManager&s,BOOL b)override{ L_("CM AddCM %d",b); Dp d; return CPaneContainerManager::AddPaneContainerManager(s,b);} 
 BOOL AddPaneContainerManager(CDockablePane*t,DWORD a,CPaneContainerManager&s,BOOL b)override{ L_("CM AddCM at %S %x %d",(LPCWSTR)NM(t),a,b); Dp d; return CPaneContainerManager::AddPaneContainerManager(t,a,s,b);} 
 BOOL AddPaneContainerManagerToDockablePane(CDockablePane*t,CPaneContainerManager&s)override{ L_("CM AddCMToPane %S",(LPCWSTR)NM(t)); Dp d; return CPaneContainerManager::AddPaneContainerManagerToDockablePane(t,s);} 
 BOOL ReplacePane(CDockablePane*a,CDockablePane*b)override{ L_("CM Replace %S %S",(LPCWSTR)NM(a),(LPCWSTR)NM(b)); Dp d; return CPaneContainerManager::ReplacePane(a,b);} 
}; IMPLEMENT_DYNCREATE(LM,CPaneContainerManager)
class LD:public CPaneDivider{ DECLARE_DYNCREATE(LD) public:
 void OnShowPane(CDockablePane*p,BOOL b)override{ L_("Dv OnShow %S %d",(LPCWSTR)NM(p),b); Dp d; CPaneDivider::OnShowPane(p,b);} 
 HDWP MoveWindow(const CRect&r,BOOL b=TRUE,HDWP w=0)override{ L_("Dv Move (%ld,%ld,%ld,%ld) def%d",RR(r),IsDefault()); Dp d; return CPaneDivider::MoveWindow(r,b,w);} 
 BOOL CheckVisibility()override{ L_("Dv Check"); Dp d; return CPaneDivider::CheckVisibility();}
 void AddPane(CDockablePane*p)override{ L_("Dv Add %S",(LPCWSTR)NM(p)); Dp d; CPaneDivider::AddPane(p);} 
 CDockablePane*AddRecentPane(CDockablePane*p)override{ L_("Dv AddRecent %S",(LPCWSTR)NM(p)); Dp d; return CPaneDivider::AddRecentPane(p);} 
 void RemovePane(CDockablePane*p)override{ L_("Dv Remove %S",(LPCWSTR)NM(p)); Dp d; CPaneDivider::RemovePane(p);} 
 void Move(CPoint&o,BOOL a=TRUE)override{ L_("Dv MoveBy %d,%d %d",o.x,o.y,a); Dp d; CPaneDivider::Move(o,a);} 
 BOOL InsertPane(CDockablePane*p,CDockablePane*t,DWORD a,LPCRECT r)override{ L_("Dv Insert %S at %S %x",(LPCWSTR)NM(p),(LPCWSTR)NM(t),a); Dp d; return CPaneDivider::InsertPane(p,t,a,r);} 
 BOOL ReplacePane(CDockablePane*a,CDockablePane*b)override{ L_("Dv Replace"); Dp d; return CPaneDivider::ReplacePane(a,b);} 
 void ReleaseEmptyPaneContainers(){ }
}; IMPLEMENT_DYNCREATE(LD,CPaneDivider)
struct LgP:Pane{
 void ShowPane(BOOL s,BOOL dl,BOOL a)override{ L_("%S.ShowPane %d %d %d",(LPCWSTR)nm,s,dl,a); Dp d; CDockablePane::ShowPane(s,dl,a);} 
 void AdjustPaneToPaneContainer(CPaneDivider*v)override{ CRect r;GetWindowRect(r); L_("%S.AdjustToCont %d",(LPCWSTR)nm,v!=0); Dp d; CDockablePane::AdjustPaneToPaneContainer(v);} 
 HDWP MoveWindow(const CRect&r,BOOL b=TRUE,HDWP w=0)override{ L_("%S.MoveWindow (%ld,%ld,%ld,%ld)",(LPCWSTR)nm,RR(r)); Dp d; return CDockablePane::MoveWindow(r,b,w);} 
 HDWP SetWindowPos(const CWnd*q,int x,int y,int cx,int cy,UINT f,HDWP w=0)override{ L_("%S.SetWP %d,%d %d,%d f%x",(LPCWSTR)nm,x,y,cx,cy,f); Dp d; return CDockablePane::SetWindowPos(q,x,y,cx,cy,f,w);} 
 CSize MovePane(CRect r,BOOL b,HDWP&w)override{ L_("%S.MovePane (%ld,%ld,%ld,%ld)",(LPCWSTR)nm,RR(r)); Dp d; return CDockablePane::MovePane(r,b,w);} 
 CSize CalcAvailableSize(CRect r)override{ CSize s=CDockablePane::CalcAvailableSize(r); L_("%S.CalcAvail (%ld,%ld,%ld,%ld)=%d,%d",(LPCWSTR)nm,RR(r),s.cx,s.cy); return s;} 
 void AdjustDockingLayout(HDWP w=0){ L_("%S.AdjustDocking",(LPCWSTR)nm); Dp d; CDockablePane::AdjustDockingLayout(w);} 
 void RecalcLayout()override{ L_("%S.Recalc",(LPCWSTR)nm); Dp d; CDockablePane::RecalcLayout();} 
 void StoreRecentDockSiteInfo()override{ L_("%S.Store",(LPCWSTR)nm); Dp d; CDockablePane::StoreRecentDockSiteInfo();} 
 void StoreRecentTabRelatedInfo()override{ L_("%S.StoreTab",(LPCWSTR)nm); Dp d; CDockablePane::StoreRecentTabRelatedInfo();} 
 void UndockPane(BOOL b)override{ L_("%S.Undock %d",(LPCWSTR)nm,b); Dp d; CDockablePane::UndockPane(b);} 
 void OnBeforeChangeParent(CWnd*w,BOOL b)override{ L_("%S.BeforeParent %s %d",(LPCWSTR)nm,w?w->GetRuntimeClass()->m_lpszClassName:"-",b); Dp d; CDockablePane::OnBeforeChangeParent(w,b);} 
 void OnAfterChangeParent(CWnd*w)override{ L_("%S.AfterParent %s",(LPCWSTR)nm,w?w->GetRuntimeClass()->m_lpszClassName:"-"); Dp d; CDockablePane::OnAfterChangeParent(w);} 
 void RemoveFromMiniframe(CWnd*w,AFX_DOCK_METHOD m)override{ L_("%S.RemoveFromMini %d m%d",(LPCWSTR)nm,w!=0,m); Dp d; CDockablePane::RemoveFromMiniframe(w,m);} 
 BOOL OnBeforeDock(CBasePane**p,LPCRECT r,AFX_DOCK_METHOD m)override{ L_("%S.BeforeDock %d r%d m%d",(LPCWSTR)nm,p&&*p,r!=0,m); Dp d; return CDockablePane::OnBeforeDock(p,r,m);} 
 BOOL Dock(CBasePane*p,LPCRECT r,AFX_DOCK_METHOD m)override{ L_("%S.Dock %s r%d m%d",(LPCWSTR)nm,p?p->GetRuntimeClass()->m_lpszClassName:"-",r!=0,m); Dp d; return CDockablePane::Dock(p,r,m);} 
 void OnAfterDock(CBasePane*p,LPCRECT r,AFX_DOCK_METHOD m)override{ L_("%S.AfterDock %d m%d",(LPCWSTR)nm,p!=0,m); Dp d; CDockablePane::OnAfterDock(p,r,m);} 
 BOOL DockPane(CBasePane*p,LPCRECT r,AFX_DOCK_METHOD m)override{ L_("%S.DockPane %d r%d m%d",(LPCWSTR)nm,p!=0,r!=0,m); Dp d; return CDockablePane::DockPane(p,r,m);} 
 BOOL DockToFrameWindow(DWORD a,LPCRECT r=0,DWORD k=DT_DOCK_LAST,CBasePane*b=0,int n=-1,BOOL o=FALSE)override{ L_("%S.DockToFrame %x r%d %x %d %d",(LPCWSTR)nm,a,r!=0,k,n,o); Dp d; return CDockablePane::DockToFrameWindow(a,r,k,b,n,o);} 
 BOOL FloatPane(CRect r,AFX_DOCK_METHOD m,bool s)override{ L_("%S.Float m%d",(LPCWSTR)nm,m); Dp d; return CDockablePane::FloatPane(r,m,s);} 
 void EnableGripper(BOOL b)override{ L_("%S.Gripper %d",(LPCWSTR)nm,b); CDockablePane::EnableGripper(b);} 
 void CopyState(CDockablePane*p)override{ L_("%S.CopyState",(LPCWSTR)nm); CDockablePane::CopyState(p);} 
};
inline void UseLog(){ CPaneDivider::m_pContainerManagerRTC=RUNTIME_CLASS(LM); CPaneDivider::m_pSliderRTC=RUNTIME_CLASS(LD); }
