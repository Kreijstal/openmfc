#pragma once
#include <afxwin.h>
#include <afxext.h>
#include <afxcontrolbars.h>
#include <stdio.h>
#include <shlwapi.h>
#include <string>
#include <map>
extern int g_log; inline int g_depth=0;
inline std::map<const void*,std::string> g_names;
inline std::string N(const void*p){ if(!p) return "0"; auto i=g_names.find(p); if(i!=g_names.end()) return i->second; return "?"; }
inline std::string W(CWnd*p){ if(!p) return "0"; auto s=N(p); if(s!="?") return s; return p->GetRuntimeClass()->m_lpszClassName; }
inline std::string WH(HWND h){ if(!h) return "0"; CWnd*p=CWnd::FromHandlePermanent(h); if(p) return W(p); wchar_t c[80]; GetClassNameW(h,c,80); char b[90]; sprintf(b,"%ls",c); return b; }
struct In{ In(){++g_depth;} ~In(){--g_depth;} };
#define L(...) do{ if(g_log){ for(int q=0;q<g_depth;++q) printf("  "); printf(__VA_ARGS__); puts(""); } }while(0)
inline std::string R(LPCRECT r){ if(!r) return "null"; char b[80]; sprintf(b,"(%ld,%ld %ldx%ld)",r->left,r->top,r->right-r->left,r->bottom-r->top); return b; }
template<class B> struct Log : B {
  using B::m_dwStyle; const char* n="pane";
  Log(const char*s="pane"):n(s){ g_names[static_cast<CWnd*>(this)]=s; }
  ~Log(){ g_names.erase(static_cast<CWnd*>(this)); }
  #define V(ret,name,decl,call,fmt,...) ret name decl override { L("%s." #name fmt,n,##__VA_ARGS__); In i; auto res=B::name call; L("%s." #name " -> %lld",n,(long long)res); return res; }
  #define VV(name,decl,call,fmt,...) void name decl override { L("%s." #name fmt,n,##__VA_ARGS__); In i; B::name call; }
  VV(PrepareToDock,(CDockSite*s,AFX_DOCK_METHOD m),(s,m)," %s %d",W(s).c_str(),m)
  V(BOOL,DockPane,(CBasePane*b,LPCRECT r,AFX_DOCK_METHOD m),(b,r,m)," %s %s %d",W(b).c_str(),R(r).c_str(),m)
  V(BOOL,DockByMouse,(CBasePane*b),(b)," %s",W(b).c_str())
  V(BOOL,FloatPane,(CRect r,AFX_DOCK_METHOD m,bool s),(r,m,s)," %s %d %d",R(r).c_str(),m,s)
  CSize MovePane(CRect r,BOOL f,HDWP&h) override { L("%s.MovePane %s %d %d",n,R(r).c_str(),f,h!=0); In i; CSize s=B::MovePane(r,f,h); L("-> %ld %ld",s.cx,s.cy); return s; }
  V(int,StretchPaneDeferWndPos,(int s,HDWP&h),(s,h)," %d %d",s,h!=0)
  CPane* DockPaneStandard(BOOL&b) override { L("%s.DockPaneStandard",n); In i; CPane*p=B::DockPaneStandard(b); L("-> %s %d",W(p).c_str(),b); return p; }
  AFX_CS_STATUS IsChangeState(int o,CBasePane**t) const override { L("%s.IsChangeState %d",n,o); In i; auto s=B::IsChangeState(o,t); L("-> %d %s",s,t?W(*t).c_str():"-"); return s; }
  CPaneFrameWnd* CreateDefaultMiniframe(CRect r) override { L("%s.CreateDefaultMiniframe %s",n,R(r).c_str()); In i; auto p=B::CreateDefaultMiniframe(r); L("-> %s",W(p).c_str()); return p; }
  V(BOOL,LoadState,(LPCTSTR p=NULL,int x=-1,UINT u=(UINT)-1),(p,x,u)," %ls %d %u",p?p:L"null",x,u)
  V(BOOL,SaveState,(LPCTSTR p=NULL,int x=-1,UINT u=(UINT)-1),(p,x,u)," %ls %d %u",p?p:L"null",x,u)
  VV(SetDockState,(CDockingManager*m),(m)," %d",m!=0)
  VV(OnProcessDblClk,(),(),"")
  V(BOOL,OnBeforeFloat,(CRect&r,AFX_DOCK_METHOD m),(r,m)," %s %d",R(r).c_str(),m)
  VV(OnAfterFloat,(),(),"")
  VV(UndockPane,(BOOL d),(d)," %d",d)
  VV(OnBeforeChangeParent,(CWnd*w,BOOL d),(w,d)," %s %d",W(w).c_str(),d)
  VV(OnAfterChangeParent,(CWnd*w),(w)," %s",W(w).c_str())
  VV(RecalcLayout,(),(),"")
  CSize CalcAvailableSize(CRect r) override { L("%s.CalcAvailableSize %s",n,R(r).c_str()); In i; CSize s=B::CalcAvailableSize(r); L("-> %ld %ld",s.cx,s.cy); return s; }
  VV(AdjustSizeImmediate,(BOOL b),(b)," %d",b)
  VV(OnPressCloseButton,(),(),"")
  VV(ConvertToTabbedDocument,(BOOL b),(b)," %d",b)
  V(BOOL,OnShowControlBarMenu,(CPoint p),(p)," %ld,%ld",p.x,p.y)
  V(BOOL,OnBeforeDock,(CBasePane**b,LPCRECT r,AFX_DOCK_METHOD m),(b,r,m)," %s %s %d",b?W(*b).c_str():"null",R(r).c_str(),m)
  VV(OnAfterDock,(CBasePane*b,LPCRECT r,AFX_DOCK_METHOD m),(b,r,m)," %s %s %d",W(b).c_str(),R(r).c_str(),m)
  VV(OnContinueMoving,(),(),"")
  VV(RemoveFromMiniframe,(CWnd*w,AFX_DOCK_METHOD m),(w,m)," %s %d",W(w).c_str(),m)
  VV(SetDragMode,(BOOL b),(b)," %d",b)
  V(BOOL,Dock,(CBasePane*b,LPCRECT r,AFX_DOCK_METHOD m),(b,r,m)," %s %s %d",W(b).c_str(),R(r).c_str(),m)
  VV(EnterDragMode,(BOOL b),(b)," %d",b)
  VV(OnRTLChanged,(BOOL b),(b)," %d",b)
  VV(StoreRecentDockSiteInfo,(),(),"")
  VV(OnBeforeStretch,(int&x),(x)," %d",x)
  VV(OnAfterStretch,(int x),(x)," %d",x)
  VV(ShowPane,(BOOL a,BOOL b,BOOL c),(a,b,c)," %d %d %d",a,b,c)
  VV(SetPaneAlignment,(DWORD a),(a)," %lx",a)
  VV(SetPaneStyle,(DWORD a),(a)," %lx",a)
  VV(OnRemoveFromMiniFrame,(CPaneFrameWnd*w),(w)," %s",W(w).c_str())
  VV(AdjustDockingLayout,(HDWP h),(h)," %d",h!=0)
  VV(AdjustLayout,(),(),"")
  VV(SetActiveInGroup,(BOOL b),(b)," %d",b)
  VV(SetExclusiveRowMode,(BOOL b),(b)," %d",b)
  VV(OnPaneContextMenu,(CWnd*w,CPoint p),(w,p)," %s %ld,%ld",W(w).c_str(),p.x,p.y)
  VV(OnMovePaneDivider,(CPaneDivider*d),(d),"")
  VV(ToggleAutoHide,(),(),"")
  #ifndef NOPOS
  HDWP MoveWindow(const CRect&r,BOOL p,HDWP h) override { L("%s.MoveWindow %s %d %d",n,R(r).c_str(),p,h!=0); In i; return B::MoveWindow(r,p,h); }
  HDWP SetWindowPos(const CWnd*a,int x,int y,int cx,int cy,UINT f,HDWP h) override { L("%s.SetWindowPos %s %d,%d %dx%d %x %d",n,a==&CWnd::wndTop?"top":a?"wnd":"0",x,y,cx,cy,f,h!=0); In i; return B::SetWindowPos(a,x,y,cx,cy,f,h); }
  #endif
  #ifdef CONSTS
  #define C(ret,name) ret name() const override { ret r=B::name(); L("%s." #name " -> %lld",n,(long long)r); return r; }
  C(BOOL,CanFloat) C(BOOL,IsTabbed) C(BOOL,IsHorizontal) C(DWORD,GetCurrentAlignment) C(BOOL,CanBeTabbedDocument) C(BOOL,IsDragMode) C(int,GetAvailableExpandSize) C(int,GetAvailableStretchSize) C(BOOL,DoesAllowSiblingBars)
  C(BOOL,IsDocked) C(BOOL,IsFloating) C(BOOL,IsVisible) C(BOOL,IsResizable) C(int,GetResizeStep) C(BOOL,CanBeClosed) C(DWORD,GetEnabledAlignment) C(BOOL,CanBeResized) C(int,GetCaptionHeight) C(BOOL,GetRecentVisibleState) C(DWORD,GetPaneStyle) C(DWORD,GetControlBarStyle) C(BOOL,GetExclusiveRowMode) C(BOOL,CanAutoHide) C(BOOL,IsMDITabbed) C(BOOL,CanBeAttached) C(BOOL,CanFocus)
  BOOL CanBeDocked(CBasePane*p) const override { BOOL r=B::CanBeDocked(p); L("%s.CanBeDocked %s -> %d",n,W(p).c_str(),r); return r; }
  BOOL CanAcceptPane(const CBasePane*p) const override { BOOL r=B::CanAcceptPane(p); L("%s.CanAcceptPane -> %d",n,r); return r; }
  CWnd* GetDockSiteFrameWnd() const override { auto r=B::GetDockSiteFrameWnd(); L("%s.GetDockSiteFrameWnd -> %s",n,W(r).c_str()); return r; }
  CDockSite* GetParentDockSite() const override { auto r=B::GetParentDockSite(); L("%s.GetParentDockSite -> %s",n,W(r).c_str()); return r; }
  CPaneFrameWnd* GetParentMiniFrame(BOOL a) const override { auto r=B::GetParentMiniFrame(a); L("%s.GetParentMiniFrame %d -> %s",n,a,W(r).c_str()); return r; }
  AFX_DOCK_TYPE GetDockingMode() const override { auto r=B::GetDockingMode(); L("%s.GetDockingMode -> %d",n,r); return r; }
  void GetMinSize(CSize&s) const override { B::GetMinSize(s); L("%s.GetMinSize -> %ld %ld",n,s.cx,s.cy); }
  void GetPaneName(CString&s) const override { B::GetPaneName(s); L("%s.GetPaneName -> %ls",n,s.GetString()); }
  #endif
  // state dump
  void Dump(const char*t){
    CRect r(0,0,0,0),v; if(this->m_hWnd){ this->GetWindowRect(r); CWnd*p=this->GetParentFrame(); if(p) p->ScreenToClient(r);} if(this->m_hWnd) this->GetVirtualRect(v); else v=this->m_rectVirtual;
    printf("[%s] %s rect %s virt %s parent %s vis %d style %lx cbs %lx ws %lx site %s bar %s row %s", t,n,R(r).c_str(),R(v).c_str(),this->m_hWnd?WH(::GetParent(this->m_hWnd)).c_str():"-",this->m_hWnd?::IsWindowVisible(this->m_hWnd):-1,this->m_dwStyle,this->m_dwControlBarStyle,this->GetStyle0(),W(this->m_pDockSite).c_str(),W(this->m_pParentDockBar).c_str(),this->Row().c_str());
    printf(" bvis %d rec %d first %d last %d act %d nid %u",this->m_bVisible,this->m_bRecentVisibleState,this->m_bFirstInGroup,this->m_bLastInGroup,this->m_bActiveInGroup,this->m_nID);
    printf(" saved %s rfs %d wfm %d wft %d", R(this->m_rectSavedDockedRect).c_str(),this->m_bRecentFloatingState,this->m_bWasFloatingBeforeMove,this->m_bWasFloatingBeforeTabbed);
    auto&d=this->m_recentDockInfo; printf(" recent fr %s al %lx tab %d row %d bar %s prow %d sl %d mini %d srect %s\n",R(d.m_rectRecentFloatingRect).c_str(),d.m_dwRecentAlignmentToFrame,d.m_nRecentTabNumber,d.m_nRecentRowIndex,W(d.m_pRecentDockBar).c_str(),d.m_pRecentDockBarRow!=0,d.m_hRecentDefaultSlider!=0,d.m_hRecentMiniFrame!=0,R(d.m_recentSliderInfo.m_rectDockedRect).c_str());
  }
  DWORD GetStyle0(){ return this->m_hWnd?::GetWindowLong(this->m_hWnd,GWL_STYLE):0; }
  std::string Row(){ auto*r=this->m_pDockBarRow; if(!r) return "0"; char b[90]; CDockSite*s=this->m_pParentDockBar; sprintf(b,"%d(off %d h %d n %d)",s?s->FindRowIndex(r):-9,r->GetRowOffset(),r->GetRowHeight(),(int)r->GetPaneList().GetCount()); return b; }
};
struct App : CWinAppEx { BOOL InitInstance() override { CWinAppEx::InitInstance(); SetRegistryKey(L"OpenMfcProbe"); InitCommonControls(); return TRUE; } };
inline void Pump(){ MSG m; while(PeekMessage(&m,0,0,0,PM_REMOVE)){ if(!AfxGetThread()->PreTranslateMessage(&m)){TranslateMessage(&m);DispatchMessage(&m);} } }
struct Frame : CFrameWndEx { using CFrameWndEx::m_dockManager; CWnd view;
  int Make(){ SetRect0(); if(!Create(NULL,L"f",WS_OVERLAPPEDWINDOW,CRect(20,20,820,620))) return 0; return 1; } void SetRect0(){}
  CDockSite* Site(DWORD a){ return m_dockManager.FindDockSite(a,TRUE); } void Names(){ for(auto x:{std::pair<DWORD,const char*>{CBRS_ALIGN_LEFT,"L"},{CBRS_ALIGN_TOP,"T"},{CBRS_ALIGN_RIGHT,"R"},{CBRS_ALIGN_BOTTOM,"B"}}) if(auto*s=Site(x.first)) g_names[(CWnd*)s]=x.second; g_names[(CWnd*)this]="frame"; } };
#define END ::TerminateProcess(::GetCurrentProcess(),0)
#define BEGIN int g_log=1; App app; int main(){ setvbuf(stdout,nullptr,_IONBF,0); AfxWinInit(GetModuleHandle(0),0,L"",0); app.InitInstance();
#define T(...) try{ __VA_ARGS__; }catch(CException*e){ g_depth=0; printf("throws %s in %s\n",e->GetRuntimeClass()->m_lpszClassName,#__VA_ARGS__); e->Delete(); }
struct FP : Log<CPane> { CSize z{100,24}; FP(const char*s="p"):Log(s){} using CPane::m_pMiniFrameRTC; using CPane::m_ptClientHotSpot;using CPane::m_sizeMin;using CPane::m_bExclusiveRow;using CPane::m_bPinState;using CPane::m_bCaptured; using CPane::m_dwEnabledAlignment; using CPane::m_pData; using CPane::m_nID; using CPane::m_bDblClick; using CPane::m_rectVirtual; using CBasePane::m_bRecentVisibleState; using CBasePane::m_bVisible; using CPane::m_dragFrameImpl; using CPane::m_rectDragImmediate; using CPane::m_bDisableChangeHot; using CPane::m_hwndMiniFrameToBeClosed;
 CSize CalcFixedLayout(BOOL s,BOOL h) override { return h?z:CSize(z.cy,z.cx); }
 BOOL Make(CWnd*f,UINT id,DWORD st=WS_CHILD|WS_VISIBLE|CBRS_TOP,DWORD cbs=AFX_DEFAULT_PANE_STYLE){ return Create(NULL,st,CRect(0,0,100,24),f,id,cbs); } };
