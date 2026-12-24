#pragma once
#include <afxwin.h>
#include <afxext.h>
#include <afxcontrolbars.h>
#include <afxmultipaneframewnd.h>
#include <afxdocksite.h>
#include <afxautohidedocksite.h>
#include <cstdio>
#include <cstdarg>
#include <string>
#include <map>
#include <vector>
static int depth=0; static bool logging=true;
static std::map<const void*,std::string>& Names(){ static std::map<const void*,std::string> m; return m; }
static std::string N(const void*p){ if(!p)return "0"; auto i=Names().find(p); if(i!=Names().end())return i->second; auto*w=CWnd::FromHandlePermanent(0); (void)w; return "?"; }
static std::string W(CWnd*p){ if(!p)return "0"; auto i=Names().find(p); return i!=Names().end()?i->second:std::string("<")+CStringA(p->GetRuntimeClass()->m_lpszClassName).GetString()+">"; }
static std::string H(HWND h){ return h?W(CWnd::FromHandlePermanent(h)):"0"; }
static std::string R(const RECT*r){ if(!r)return "null"; char b[90]; sprintf(b,"(%ld,%ld,%ld,%ld)",r->left,r->top,r->right,r->bottom); return b; }
static std::string WR(CWnd*w){ CRect r; if(!w||!w->m_hWnd)return "-"; w->GetWindowRect(r); return R(r)+(w->GetStyle()&WS_VISIBLE?"v":"h"); }
static void P(const char*f,...){ if(!logging)return; printf("%*s",depth*2,""); va_list a; va_start(a,f); vprintf(f,a); va_end(a); puts(""); }
static void Stack(){ HMODULE h=GetModuleHandleA("openmfc.dll"); NT_TIB*t=(NT_TIB*)NtCurrentTeb(); for(DWORD64*q=(DWORD64*)&h;q<(DWORD64*)t->StackBase;++q){ long long o=(long long)*q-(long long)h; if(o>0x1000&&o<0x700000){ BYTE*c=(BYTE*)*q; if(c[-5]==0xE8||c[-2]==0xFF||c[-3]==0xFF||c[-6]==0xFF)printf(" +%llx",o);} } puts(""); }
struct Deeper{Deeper(){++depth;}~Deeper(){--depth;}};
#define L(...) P(__VA_ARGS__); Deeper deeper_
struct Pane:CDockablePane{
  using CDockablePane::m_nID; using CPane::m_recentDockInfo; using CPane::m_rectSavedDockedRect; using CBasePane::m_pDockSite; using CPane::m_pMiniFrameRTC; using CDockablePane::m_hDefaultSlider; void m_bRecentVisibleState_(BOOL v){m_bRecentVisibleState=v;} BOOL Grip()const{return m_bHasGripper;}
  const char*n; int minx=20,miny=20; BOOL attach=1,canfloat=1,dockable=1,accept=1; UINT id=0; bool quiet=false;
  Pane(const char*n_):n(n_){Names()[this]=n_;} ~Pane(){Names().erase(this);}
  BOOL Make(CWnd*p,UINT i,int w=120,int h=90,DWORD extra=CBRS_LEFT|CBRS_FLOAT_MULTI,DWORD cs=AFX_DEFAULT_DOCKING_PANE_STYLE){ id=i; bool l=logging; logging=false; BOOL r=Create(CString(n),p,CRect(0,0,w,h),TRUE,i,WS_CHILD|WS_VISIBLE|WS_CLIPSIBLINGS|WS_CLIPCHILDREN|extra,AFX_CBRS_REGULAR_TABS,cs); logging=l; return r; }
  void GetMinSize(CSize&s)const override{ s=CSize(minx,miny);} 
  BOOL CanBeAttached()const override{return attach;}
  BOOL CanFloat()const override{return canfloat;}
  BOOL CanBeDocked(CBasePane*s)const override{return dockable&&CDockablePane::CanBeDocked(s);}
  BOOL CanAcceptPane(const CBasePane*p)const override{ L("%s.CanAcceptPane(%s)",n,N(p).c_str()); return accept&&CDockablePane::CanAcceptPane(p);}
  void OnBeforeChangeParent(CWnd*w,BOOL d)override{L("%s.OnBeforeChangeParent(%s,%d)",n,W(w).c_str(),d);CDockablePane::OnBeforeChangeParent(w,d);}
  void OnAfterChangeParent(CWnd*w)override{L("%s.OnAfterChangeParent(%s)",n,W(w).c_str());CDockablePane::OnAfterChangeParent(w);}
  BOOL OnBeforeFloat(CRect&r,AFX_DOCK_METHOD m)override{L("%s.OnBeforeFloat(%s,%d)",n,R(r).c_str(),m);return CDockablePane::OnBeforeFloat(r,m);}
  void OnAfterFloat()override{L("%s.OnAfterFloat",n);CDockablePane::OnAfterFloat();}
  BOOL OnBeforeDock(CBasePane**p,LPCRECT r,AFX_DOCK_METHOD m)override{L("%s.OnBeforeDock(%s,%s,%d)",n,p?W(*p).c_str():"-",R(r).c_str(),m);return CDockablePane::OnBeforeDock(p,r,m);}
  void OnAfterDock(CBasePane*p,LPCRECT r,AFX_DOCK_METHOD m)override{L("%s.OnAfterDock(%s,%s,%d)",n,W(p).c_str(),R(r).c_str(),m);CDockablePane::OnAfterDock(p,r,m);}
  void OnAfterDockFromMiniFrame()override{L("%s.OnAfterDockFromMiniFrame",n);CDockablePane::OnAfterDockFromMiniFrame();}
  BOOL Dock(CBasePane*p,LPCRECT r,AFX_DOCK_METHOD m)override{L("%s.Dock(%s,%s,%d)",n,W(p).c_str(),R(r).c_str(),m);return CDockablePane::Dock(p,r,m);}
  BOOL DockPane(CBasePane*p,LPCRECT r,AFX_DOCK_METHOD m)override{L("%s.DockPane(%s,%s,%d)",n,W(p).c_str(),R(r).c_str(),m);return CDockablePane::DockPane(p,r,m);}
  BOOL DockToFrameWindow(DWORD a,LPCRECT r,DWORD f,CBasePane*rel,int i,BOOL o)override{L("%s.DockToFrameWindow(%lx,%s,%lx,%s,%d,%d)",n,a,R(r).c_str(),f,W(rel).c_str(),i,o);return CDockablePane::DockToFrameWindow(a,r,f,rel,i,o);}
  BOOL DockToWindow(CDockablePane*t,DWORD a,LPCRECT r=0)override{L("%s.DockToWindow(%s,%lx,%s)",n,W(t).c_str(),a,R(r).c_str());return CDockablePane::DockToWindow(t,a,r);}
  BOOL DockPaneContainer(CPaneContainerManager&m,DWORD a,AFX_DOCK_METHOD d)override{L("%s.DockPaneContainer(%d,%lx,%d)",n,m.GetPaneCount(),a,d);BOOL r=CDockablePane::DockPaneContainer(m,a,d);P("=%d",r);return r;}
  BOOL DockToRecentPos()override{L("%s.DockToRecentPos",n);return CDockablePane::DockToRecentPos();}
  BOOL FloatPane(CRect r,AFX_DOCK_METHOD m=DM_UNKNOWN,bool s=true)override{L("%s.FloatPane(%s,%d,%d)",n,R(r).c_str(),m,s);return CDockablePane::FloatPane(r,m,s);}
  void UndockPane(BOOL d)override{L("%s.UndockPane(%d)",n,d);CDockablePane::UndockPane(d);}
  void ShowPane(BOOL s,BOOL d,BOOL a)override{L("%s.ShowPane(%d,%d,%d)",n,s,d,a);CDockablePane::ShowPane(s,d,a);}
  void EnableGripper(BOOL b)override{L("%s.EnableGripper(%d)",n,b);CDockablePane::EnableGripper(b);}
  CDockablePane*AttachToTabWnd(CDockablePane*t,AFX_DOCK_METHOD m,BOOL a,CDockablePane**r)override{L("%s.AttachToTabWnd(%s,%d,%d,%d)",n,W(t).c_str(),m,a,r!=0);auto*x=CDockablePane::AttachToTabWnd(t,m,a,r);P("=%s",W(x).c_str());return x;}
  void StoreRecentDockSiteInfo()override{L("%s.StoreRecentDockSiteInfo",n);CDockablePane::StoreRecentDockSiteInfo();}
  void StoreRecentTabRelatedInfo()override{L("%s.StoreRecentTabRelatedInfo",n);CDockablePane::StoreRecentTabRelatedInfo();}
  void ConvertToTabbedDocument(BOOL b)override{L("%s.ConvertToTabbedDocument(%d)",n,b);CDockablePane::ConvertToTabbedDocument(b);}
  BOOL LoadState(LPCTSTR p,int i,UINT u)override{L("%s.LoadState(%ls,%d,%u)",n,p,i,u);return CDockablePane::LoadState(p,i,u);}
  BOOL SaveState(LPCTSTR p,int i,UINT u)override{L("%s.SaveState(%ls,%d,%u)",n,p,i,u);return CDockablePane::SaveState(p,i,u);}
  void AdjustLayout()override{L("%s.AdjustLayout",n);CDockablePane::AdjustLayout();}
  void RecalcLayout()override{L("%s.RecalcLayout",n);CDockablePane::RecalcLayout();}
  void EnterDragMode(BOOL b)override{L("%s.EnterDragMode(%d)",n,b);}
  void SetDockState(CDockingManager*m)override{L("%s.SetDockState(%d)",n,m!=0);CDockablePane::SetDockState(m);}
  CMFCAutoHideBar*SetAutoHideMode(BOOL b,DWORD a,CMFCAutoHideBar*c,BOOL t)override{L("%s.SetAutoHideMode(%d,%lx,%d,%d)",n,b,a,c!=0,t);return CDockablePane::SetAutoHideMode(b,a,c,t);}
  static bool msgs; void OnUpdateCmdUI(CFrameWnd*f,BOOL d)override{ if(msgs)P("%s.OnUpdateCmdUI(%s,%d)",n,W(f).c_str(),d); CDockablePane::OnUpdateCmdUI(f,d);} 
  LRESULT WindowProc(UINT m,WPARAM w,LPARAM l)override{ if(m==WM_DESTROY&&GetEnvironmentVariableA("DS",0,0)){ printf("%s destroyed chain",n); for(HWND q=m_hWnd;q;q=::GetParent(q))printf(" %p:%s",q,H(q).c_str()); puts(""); Stack(); } if(msgs&&logging){ if(m==WM_WINDOWPOSCHANGING){ auto*p=(WINDOWPOS*)l; P("%s:poschanging %x after=%d %d,%d %dx%d",n,p->flags,p->hwndInsertAfter!=0,p->x,p->y,p->cx,p->cy);} else if(m==WM_IDLEUPDATECMDUI)P("%s:idle %d",n,(int)w); else if(m==WM_NCPAINT)P("%s:ncpaint",n);} Deeper d; return CDockablePane::WindowProc(m,w,l);}
  void Slide(BOOL b,BOOL t)override{L("%s.Slide(%d,%d)",n,b,t);CDockablePane::Slide(b,t);}
};
bool Pane::msgs=false;
#define F_(...) L("F" __VA_ARGS__)
struct MF:CMultiPaneFrameWnd{
  DECLARE_SERIAL(MF)
public:
  using CMultiPaneFrameWnd::m_barContainerManager; using CMultiPaneFrameWnd::m_hWndLastFocused; using CPaneFrameWnd::m_pDockManager; using CPaneFrameWnd::m_bPinned; using CPaneFrameWnd::m_preDockStateCurr; using CPaneFrameWnd::m_pPreDockBar; using CPaneFrameWnd::m_rectRecentFloatingRect; using CPaneFrameWnd::m_hEmbeddedBar; using CPaneFrameWnd::m_hLastFocusWnd; using CPaneFrameWnd::m_bRolledUp; using CPaneFrameWnd::m_nRollTimerID; using CPaneFrameWnd::m_bEnablePreDockState; using CPaneFrameWnd::m_nRestoredEmbeddedBarID; using CPaneFrameWnd::m_bNoDelayedDestroy; using CPaneFrameWnd::m_dragFrameImpl; using CPaneFrameWnd::m_bIsMoving; using CPaneFrameWnd::m_pParentWndForSerialize; using CPaneFrameWnd::m_bActive; using CPaneFrameWnd::m_dwCaptionButtons;
  static int count; static MF*last; std::string n; 
  MF(){ last=this; n="F"+std::to_string(++count); Names()[this]=n; }
  ~MF(){ Names().erase(this); if(last==this)last=0; }
#define M_(f,...) L("%s." f,n.c_str(),##__VA_ARGS__)
  BOOL CanBeDockedToPane(const CDockablePane*p)const override{M_("CanBeDockedToPane(%s)",N(p).c_str());BOOL r=CMultiPaneFrameWnd::CanBeDockedToPane(p);P("=%d",r);return r;}
  void AddPane(CBasePane*p)override{M_("AddPane(%s)",W(p).c_str());CMultiPaneFrameWnd::AddPane(p);}
  void RemovePane(CBasePane*p,BOOL d=0,BOOL nd=1)override{M_("RemovePane(%s,%d,%d)",W(p).c_str(),d,nd);CMultiPaneFrameWnd::RemovePane(p,d,nd);}
  void ReplacePane(CBasePane*p,CBasePane*q)override{M_("ReplacePane(%s,%s)",W(p).c_str(),W(q).c_str());CMultiPaneFrameWnd::ReplacePane(p,q);}
  BOOL DockFrame(CPaneFrameWnd*f,AFX_DOCK_METHOD m)override{M_("DockFrame(%s,%d)",W(f).c_str(),m);BOOL r=CMultiPaneFrameWnd::DockFrame(f,m);P("=%d",r);return r;}
  BOOL DockPane(CDockablePane*p)override{M_("DockPane(%s)",W(p).c_str());BOOL r=CMultiPaneFrameWnd::DockPane(p);P("=%d",r);return r;}
  CDockablePane*DockPane(BOOL&b)override{M_("DockPane(&)");auto*r=CMultiPaneFrameWnd::CPaneFrameWnd::DockPane(b);P("=%s,%d",W(r).c_str(),b);return r;}
  int GetPaneCount()const override{ if(logging&&extra)P("%s.GetPaneCount",n.c_str()); return CMultiPaneFrameWnd::GetPaneCount();}
  int GetVisiblePaneCount()const override{ if(logging&&extra)P("%s.GetVisiblePaneCount",n.c_str());return CMultiPaneFrameWnd::GetVisiblePaneCount();}
  CWnd*GetFirstVisiblePane()const override{ if(logging&&extra)P("%s.GetFirstVisiblePane",n.c_str());return CMultiPaneFrameWnd::GetFirstVisiblePane();}
  CWnd*GetPane()const override{ if(logging&&extra)P("%s.GetPane",n.c_str());return CMultiPaneFrameWnd::GetPane();}
  BOOL CanBeAttached()const override{ if(logging&&extra)P("%s.CanBeAttached",n.c_str());return CMultiPaneFrameWnd::CanBeAttached();}
  static bool extra;
  void CloseMiniFrame()override{M_("CloseMiniFrame");CMultiPaneFrameWnd::CloseMiniFrame();}
  BOOL OnCloseMiniFrame()override{M_("OnCloseMiniFrame");return CMultiPaneFrameWnd::OnCloseMiniFrame();}
  BOOL SetPreDockState(AFX_PREDOCK_STATE s,CBasePane*p,AFX_DOCK_METHOD m)override{M_("SetPreDockState(%d,%s,%d)",s,W(p).c_str(),m);BOOL r=CMultiPaneFrameWnd::SetPreDockState(s,p,m);P("=%d",r);return r;}
  BOOL SaveState(LPCTSTR p,UINT u)override{M_("SaveState(%ls,%u)",p,u);return CMultiPaneFrameWnd::SaveState(p,u);}
  BOOL LoadState(LPCTSTR p,UINT u)override{M_("LoadState(%ls,%u)",p,u);return CMultiPaneFrameWnd::LoadState(p,u);}
  void SetDockState(CDockingManager*m)override{M_("SetDockState(%d)",m!=0);CMultiPaneFrameWnd::SetDockState(m);}
  void StoreRecentDockSiteInfo(CPane*p)override{M_("StoreRecentDockSiteInfo(%s)",W(p).c_str());CMultiPaneFrameWnd::StoreRecentDockSiteInfo(p);}
  void StoreRecentTabRelatedInfo(CDockablePane*p,CDockablePane*q)override{M_("StoreRecentTabRelatedInfo(%s,%s)",W(p).c_str(),W(q).c_str());CMultiPaneFrameWnd::StoreRecentTabRelatedInfo(p,q);}
  BOOL AddRecentPane(CDockablePane*p)override{M_("AddRecentPane(%s)",W(p).c_str());BOOL r=CMultiPaneFrameWnd::AddRecentPane(p);P("=%d",r);return r;}
  void DockRecentPaneToMainFrame(CDockablePane*p)override{M_("DockRecentPaneToMainFrame(%s)",W(p).c_str());CMultiPaneFrameWnd::DockRecentPaneToMainFrame(p);}
  void OnShowPane(CDockablePane*p,BOOL b)override{M_("OnShowPane(%s,%d)",W(p).c_str(),b);CMultiPaneFrameWnd::OnShowPane(p,b);}
  BOOL InsertPane(CBasePane*p,CBasePane*q,BOOL a)override{M_("InsertPane(%s,%s,%d)",W(p).c_str(),W(q).c_str(),a);return CMultiPaneFrameWnd::InsertPane(p,q,a);}
  void CalcExpectedDockedRect(CWnd*w,CPoint p,CRect&r,BOOL&b,CDockablePane**t)override{M_("CalcExpectedDockedRect(%s,%ld,%ld)",W(w).c_str(),p.x,p.y);CMultiPaneFrameWnd::CalcExpectedDockedRect(w,p,r,b,t);}
  CBasePane*PaneFromPoint(CPoint p,int s,BOOL v)override{M_("PaneFromPoint(%ld,%ld,%d,%d)",p.x,p.y,s,v);auto*r=CMultiPaneFrameWnd::PaneFromPoint(p,s,v);P("=%s",W(r).c_str());return r;}
  void RemoveNonValidPanes()override{M_("RemoveNonValidPanes");CMultiPaneFrameWnd::RemoveNonValidPanes();}
  void OnSetRollUpTimer()override{M_("OnSetRollUpTimer");CMultiPaneFrameWnd::OnSetRollUpTimer();}
  void OnKillRollUpTimer()override{M_("OnKillRollUpTimer");CMultiPaneFrameWnd::OnKillRollUpTimer();}
  void AdjustPaneFrames()override{M_("AdjustPaneFrames");CMultiPaneFrameWnd::AdjustPaneFrames();}
  void OnDockToRecentPos()override{M_("OnDockToRecentPos");CMultiPaneFrameWnd::OnDockToRecentPos();}
  void ConvertToTabbedDocument()override{M_("ConvertToTabbedDocument");CMultiPaneFrameWnd::ConvertToTabbedDocument();}
  void CheckGripperVisibility()override{M_("CheckGripperVisibility");CMultiPaneFrameWnd::CheckGripperVisibility();}
  void OnPaneRecalcLayout()override{M_("OnPaneRecalcLayout");CMultiPaneFrameWnd::OnPaneRecalcLayout();}
  void AdjustLayout()override{M_("AdjustLayout");CMultiPaneFrameWnd::AdjustLayout();}
  void SaveRecentFloatingState()override{M_("SaveRecentFloatingState");CMultiPaneFrameWnd::SaveRecentFloatingState();}
  CDockablePane*DockPaneStandard(BOOL&b)override{M_("DockPaneStandard");auto*r=CMultiPaneFrameWnd::DockPaneStandard(b);P("=%s,%d",W(r).c_str(),b);return r;}
  BOOL OnBeforeDock()override{M_("OnBeforeDock");BOOL r=CMultiPaneFrameWnd::OnBeforeDock();P("=%d",r);return r;}
  void OnMovePane(CPane*p,CPoint o)override{M_("OnMovePane(%s,%ld,%ld)",W(p).c_str(),o.x,o.y);CMultiPaneFrameWnd::OnMovePane(p,o);}
  void SetCaptionButtons(DWORD b)override{M_("SetCaptionButtons(%lx)",b);CMultiPaneFrameWnd::SetCaptionButtons(b);}
  void SizeToContent()override{M_("SizeToContent");CMultiPaneFrameWnd::SizeToContent();}
  void CalcMinSize(CSize&s,MINMAXINFO*m)override{M_("CalcMinSize(%ld,%ld)",s.cx,s.cy);CMultiPaneFrameWnd::CalcMinSize(s,m);}
  void EnterDragMode(HWND h)override{M_("EnterDragMode(%s)",H(h).c_str());}
  static bool msgs;
  LRESULT WindowProc(UINT m,WPARAM w,LPARAM l)override{
    if(msgs&&logging){ if(m==WM_WINDOWPOSCHANGING){ auto*p=(WINDOWPOS*)l; P("%s:poschanging %x after=%d %d,%d %dx%d",n.c_str(),p->flags,p->hwndInsertAfter!=0,p->x,p->y,p->cx,p->cy);} else if(m==WM_SHOWWINDOW)P("%s:showwindow %d",n.c_str(),(int)w); else if(m==WM_TIMER)P("%s:timer %x",n.c_str(),(int)w); else if(m==WM_DESTROY)P("%s:destroy",n.c_str()); else if(m==AFX_WM_CHECKEMPTYMINIFRAME)P("%s:checkempty %d",n.c_str(),(int)InSendMessage()); else if(m==WM_CLOSE)P("%s:close",n.c_str()); else if(m==WM_NCPAINT)P("%s:ncpaint",n.c_str()); }
    Deeper d; return CMultiPaneFrameWnd::WindowProc(m,w,l); }
  void OnPressButtons(UINT h)override{M_("OnPressButtons(%u)",h);CMultiPaneFrameWnd::OnPressButtons(h);}
};
int MF::count=0; MF*MF::last=0; bool MF::extra=false; bool MF::msgs=false;
IMPLEMENT_SERIAL(MF,CMultiPaneFrameWnd,1)
struct Mgr:CDockingManager{
  using CDockingManager::m_lstControlBars; using CDockingManager::m_lstMiniFrames; using CDockingManager::m_pParentWnd; using CDockingManager::m_dwEnabledDockBars; using CDockingManager::m_dwEnabledSlideBars; using CDockingManager::m_bIsPrintPreviewMode; using CDockingManager::m_lstBarsHiddenInPreview; using CDockingManager::m_uiCustomizeCmd; using CDockingManager::m_strCustomizeText; using CDockingManager::m_bControlBarsContextMenu; using CDockingManager::m_bControlBarsContextMenuToolbarsOnly; using CDockingManager::m_bControlBarsMenuIsShown; using CDockingManager::m_rectDockBarBounds; using CDockingManager::m_bAdjustingBarLayout; using CDockingManager::m_bRecalcLayout; using CDockingManager::m_bDisableSetDockState; using CDockingManager::m_bDisableRestoreDockState; using CDockingManager::m_bHiddenForOLE; using CDockingManager::m_pSDManager; using CDockingManager::m_lstAutoHideBars; using CDockingManager::m_pLastTargetBar; using CDockingManager::m_lstHiddenMDITabbedBars; using CDockingManager::m_lstBarsHiddenOnDeactivate; using CDockingManager::m_lstBarsHiddenForOLE; using CDockingManager::m_lstNonFloatingBars; using CDockingManager::m_SDParams; using CDockingManager::m_bSDParamsModified;
  using CDockingManager::AlignByRect; using CDockingManager::CalcPaneOffset; using CDockingManager::HideForPrintPreview; using CDockingManager::m_mapControlBarsInMenu;
  static bool finds;
  CBasePane*PaneFromPoint(CPoint p,int s,bool e,CRuntimeClass*c,BOOL v,const CBasePane*i)const override{L("M.PaneFromPoint(%ld,%ld,%d,%d,%s,%d,%s)",p.x,p.y,s,e,c?c->m_lpszClassName:"0",v,N(i).c_str());auto*r=CDockingManager::PaneFromPoint(p,s,e,c,v,i);P("=%s",W(r).c_str());return r;}
  CBasePane*PaneFromPoint(CPoint p,int s,DWORD&a,CRuntimeClass*c,const CBasePane*i)const override{L("M.PaneFromPoint2(%ld,%ld,%d)",p.x,p.y,s);auto*r=CDockingManager::PaneFromPoint(p,s,a,c,i);P("=%s,%lx",W(r).c_str(),a);return r;}
  CPaneFrameWnd*FrameFromPoint(CPoint p,CPaneFrameWnd*x,BOOL m)const override{L("M.FrameFromPoint(%ld,%ld,%s,%d)",p.x,p.y,W(x).c_str(),m);auto*r=CDockingManager::FrameFromPoint(p,x,m);P("=%s",W(r).c_str());return r;}
  AFX_CS_STATUS DeterminePaneAndStatus(CPoint p,int s,DWORD a,CBasePane**t,const CBasePane*i,const CBasePane*d)override{L("M.DeterminePaneAndStatus(%ld,%ld,%d,%lx,%s,%s)",p.x,p.y,s,a,N(i).c_str(),N(d).c_str());auto r=CDockingManager::DeterminePaneAndStatus(p,s,a,t,i,d);P("=%d,%s",r,t?W(*t).c_str():"-");return r;}
  BOOL AddMiniFrame(CPaneFrameWnd*f)override{L("M.AddMiniFrame(%s)",W(f).c_str());return CDockingManager::AddMiniFrame(f);}
  BOOL RemoveMiniFrame(CPaneFrameWnd*f)override{L("M.RemoveMiniFrame(%s)",W(f).c_str());return CDockingManager::RemoveMiniFrame(f);}
  CBasePane*FindPaneByID(UINT i,BOOL m)override{ if(!finds)return CDockingManager::FindPaneByID(i,m); L("M.FindPaneByID(%u,%d)",i,m);auto*r=CDockingManager::FindPaneByID(i,m);P("=%s",W(r).c_str());return r;}
  CDockSite*FindDockSite(DWORD a,BOOL o)override{L("M.FindDockSite(%lx,%d)",a,o);auto*r=CDockingManager::FindDockSite(a,o);P("=%s",W(r).c_str());return r;}
  CDockSite*FindDockSiteByPane(CPane*p)override{L("M.FindDockSiteByPane(%s)",W(p).c_str());return CDockingManager::FindDockSiteByPane(p);}
  void FixupVirtualRects()override{L("M.FixupVirtualRects");CDockingManager::FixupVirtualRects();}
  void RecalcLayout(BOOL b)override{L("M.RecalcLayout(%d)",b);CDockingManager::RecalcLayout(b);}
  void AdjustDockingLayout(HDWP h)override{L("M.AdjustDockingLayout(%d)",h!=0);CDockingManager::AdjustDockingLayout(h);}
  BOOL OnMoveMiniFrame(CWnd*f)override{L("M.OnMoveMiniFrame(%s)",W(f).c_str());BOOL r=CDockingManager::OnMoveMiniFrame(f);P("=%d",r);return r;}
  void AdjustPaneFrames()override{L("M.AdjustPaneFrames");CDockingManager::AdjustPaneFrames();}
  BOOL SaveState(LPCTSTR p,UINT u)override{L("M.SaveState");return CDockingManager::SaveState(p,u);}
  BOOL LoadState(LPCTSTR p,UINT u)override{L("M.LoadState");return CDockingManager::LoadState(p,u);}
  void SetDockState()override{L("M.SetDockState");CDockingManager::SetDockState();}
  BOOL ShowPanes(BOOL b)override{L("M.ShowPanes(%d)",b);BOOL r=CDockingManager::ShowPanes(b);P("=%d",r);return r;}
  void ShowDelayShowMiniFrames(BOOL b)override{L("M.ShowDelayShowMiniFrames(%d)",b);CDockingManager::ShowDelayShowMiniFrames(b);}
  void OnActivateFrame(BOOL b)override{L("M.OnActivateFrame(%d)",b);CDockingManager::OnActivateFrame(b);}
  BOOL AdjustRectToClientArea(CRect&r,DWORD a)override{L("M.AdjustRectToClientArea(%s,%lx)",R(r).c_str(),a);BOOL x=CDockingManager::AdjustRectToClientArea(r,a);P("=%d %s",x,R(r).c_str());return x;}
};
bool Mgr::finds=false;
struct Frame:CFrameWndEx{ using CFrameWndEx::m_dockManager; Mgr&m(){return static_cast<Mgr&>(m_dockManager);} Frame(){Names()[this]="Frame";}
  // The logged class adds no data, so the embedded manager can take over its table.
  void Hook(){ static Mgr t; *(void**)&m_dockManager=*(void**)&t; Names()[&m_dockManager]="M"; }
  BOOL PreCreateWindow(CREATESTRUCT&c)override{ return CFrameWndEx::PreCreateWindow(c);} 
  void Open(int w=800,int h=600){ Create(0,L"Frame",WS_OVERLAPPEDWINDOW,CRect(50,40,50+w,40+h)); ShowWindow(SW_SHOWNA);} };
struct App:CWinAppEx{ BOOL InitInstance()override{ CWinAppEx::InitInstance(); SetRegistryKey(L"OpenMfcDockProbe"); return TRUE;} };
static App theApp;
static void Pump(){ MSG m; for(int i=0;i<500&&PeekMessage(&m,0,0,0,PM_REMOVE);++i){ if(!AfxPreTranslateMessage(&m)){TranslateMessage(&m);DispatchMessage(&m);} } }
static void Start(){ setvbuf(stdout,0,_IONBF,0); setvbuf(stderr,0,_IONBF,0); AfxOleInit(); AfxWinInit(GetModuleHandle(0),0,GetCommandLine(),SW_SHOW); theApp.InitInstance(); }
static void Done(){ TerminateProcess(GetCurrentProcess(),0); }
struct Quiet{ bool l=logging; Quiet(){logging=false;} ~Quiet(){logging=l;} };
