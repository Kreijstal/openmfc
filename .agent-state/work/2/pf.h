#pragma once
#include <afxwin.h>
#include <afxext.h>
#include <afxcmn.h>
#include <afxcontrolbars.h>
#include <stdio.h>
#include <stdarg.h>
#include <string>
inline bool g_log = false; inline int g_ind = 0;
inline void L(const char* f, ...) { if(!g_log) return; for(int i=0;i<g_ind;i++) printf(" "); va_list a; va_start(a,f); vprintf(f,a); va_end(a); printf("\n"); }
struct Ind { Ind(){++g_ind;} ~Ind(){--g_ind;} };
class App : public CWinAppEx { public: using CWinApp::SetRegistryKey; BOOL InitInstance() override { return TRUE; } };
inline App theApp;
class Main : public CFrameWndEx { public:
  BOOL closeOk=TRUE; BOOL OnCloseMiniFrame(CPaneFrameWnd* p) override { L("Main::OnCloseMiniFrame"); return closeOk; }
  BOOL OnMoveMiniFrame(CWnd* p) override { L("Main::OnMoveMiniFrame"); return CFrameWndEx::OnMoveMiniFrame(p); }
  CDockingManager& DM(){ return m_dockManager; }
};
inline Main* g_main;
struct PaneX : CDockablePane { DECLARE_DYNCREATE(PaneX) public:
  const char* nm="pane"; void RV(BOOL b){ m_bRecentVisibleState=b; }
  void OnRemoveFromMiniFrame(CPaneFrameWnd* f) override { L("%s::OnRemoveFromMiniFrame %d",nm,f!=0); Ind i; CDockablePane::OnRemoveFromMiniFrame(f);}
  void SetDragMode(BOOL b) override { L("%s::SetDragMode %d",nm,b); Ind i; CDockablePane::SetDragMode(b);} 
  void OnAfterFloat() override { L("%s::OnAfterFloat",nm); Ind i; CDockablePane::OnAfterFloat(); }
  void OnPaneContextMenu(CWnd* w, CPoint p) override { L("%s::OnPaneContextMenu %d",nm,w==g_main); }
  BOOL OnShowControlBarMenu(CPoint p) override { L("%s::OnShowControlBarMenu",nm); return TRUE; }
  BOOL DockPane(CBasePane* b,LPCRECT r,AFX_DOCK_METHOD m) override { L("%s::DockPane bar%d rect%d m%d",nm,b==this?2:b!=0,r!=0,m); Ind i; return CDockablePane::DockPane(b,r,m);} 
  BOOL Dock(CBasePane* b,LPCRECT r,AFX_DOCK_METHOD m) override { L("%s::Dock bar%d rect%d m%d",nm,b!=0,r!=0,m); Ind i; return CDockablePane::Dock(b,r,m);} 
  CPane* DockPaneStandard(BOOL& b) override { L("%s::DockPaneStandard",nm); Ind i; auto r=CDockablePane::DockPaneStandard(b); L("-> %d %d",r!=0,b); return r; }
  CDockablePane* AttachToTabWnd(CDockablePane* t,AFX_DOCK_METHOD m,BOOL a,CDockablePane** pp) override { L("%s::AttachToTabWnd m%d act%d pp%d",nm,m,a,pp!=0); Ind i; return CDockablePane::AttachToTabWnd(t,m,a,pp);} 
  void UndockPane(BOOL d) override { L("%s::UndockPane",nm); CDockablePane::UndockPane(d);} 
  void OnBeforeChangeParent(CWnd*w,BOOL d) override { L("%s::OnBeforeChangeParent",nm); CDockablePane::OnBeforeChangeParent(w,d);} 
  void OnPressCloseButton() override { L("%s::OnPressCloseButton",nm); CDockablePane::OnPressCloseButton();} 
  void OnUpdateCmdUI(CFrameWnd* f, BOOL b) override { L("%s::OnUpdateCmdUI %d %d",nm,f==g_main,b); }
  void RecalcLayout() override { L("%s::RecalcLayout",nm); Ind i; CDockablePane::RecalcLayout(); }
  void AdjustLayout() override { L("%s::AdjustLayout",nm); Ind i; CDockablePane::AdjustLayout(); }
  BOOL CanBeClosed() const override { L("%s::CanBeClosed",nm); return CDockablePane::CanBeClosed(); }
  BOOL CanFocus() const override { L("%s::CanFocus",nm); return CDockablePane::CanFocus(); }
  BOOL CanAcceptPane(const CBasePane* p) const override { L("%s::CanAcceptPane",nm); return CDockablePane::CanAcceptPane(p); }
  void StoreRecentDockSiteInfo() override { L("%s::StoreRecentDockSiteInfo",nm); Ind i; CDockablePane::StoreRecentDockSiteInfo(); }
  BOOL SaveState(LPCTSTR s,int n,UINT u) override { L("%s::SaveState %ls %d %d",nm,s,n,(int)u); return FALSE; }
  BOOL LoadState(LPCTSTR s,int n,UINT u) override { L("%s::LoadState %ls %d %d",nm,s,n,(int)u); return FALSE; }
  void ShowPane(BOOL s,BOOL d,BOOL a) override { L("%s::ShowPane %d %d %d",nm,s,d,a); Ind i; CDockablePane::ShowPane(s,d,a); }
  void EnterDragMode(BOOL b=TRUE) override { L("%s::EnterDragMode %d",nm,b); Ind i; CDockablePane::EnterDragMode(b); }
  CSize CalcFixedLayout(BOOL a,BOOL b) override { CSize s=CDockablePane::CalcFixedLayout(a,b); L("%s::CalcFixedLayout %d %d -> %d %d",nm,a,b,s.cx,s.cy); return s; }
  void GetMinSize(CSize& s) const override { CDockablePane::GetMinSize(s); L("%s::GetMinSize %d %d",nm,s.cx,s.cy); }
  
  BOOL OnBeforeFloat(CRect& r, AFX_DOCK_METHOD m) override { L("%s::OnBeforeFloat",nm); return CDockablePane::OnBeforeFloat(r,m);} 
  BOOL OnBeforeDock(CBasePane** pp, LPCRECT r, AFX_DOCK_METHOD m) override { L("%s::OnBeforeDock m%d",nm,m); return CDockablePane::OnBeforeDock(pp,r,m);} 
};
class F : public CPaneFrameWnd { DECLARE_SERIAL(F) public:
  using B=CPaneFrameWnd;
  bool deep=false;
#define N0(T,N) T N() override { L("F::" #N); Ind i; return B::N(); }
#define N0C(T,N) T N() const override { L("F::" #N); Ind i; return B::N(); }
#define Q(...) if(deep) L(__VA_ARGS__); Ind i_;
  BOOL CanBeDockedToPane(const CDockablePane* p) const override { L("F::CanBeDockedToPane"); Ind i; return B::CanBeDockedToPane(p); }
  N0C(BOOL,IsRollDown) N0C(BOOL,IsRollUp)
  int capHeight=-1;
  int GetCaptionHeight() const override { Q("F::GetCaptionHeight"); return capHeight>=0?capHeight:B::GetCaptionHeight(); }
  N0C(BOOL,CanBeAttached)
  void AddPane(CBasePane* p) override { L("F::AddPane %d",p!=0); Ind i; B::AddPane(p); }
  void RemovePane(CBasePane* p,BOOL d,BOOL n) override { L("F::RemovePane %d %d %d",p!=0,d,n); Ind i; B::RemovePane(p,d,n); }
  void ReplacePane(CBasePane* p,CBasePane* q) override { L("F::ReplacePane"); Ind i; B::ReplacePane(p,q); }
  CDockablePane* DockPane(BOOL& b) override { L("F::DockPane"); Ind i; auto r=B::DockPane(b); L("-> %d %d",r!=0,b); return r; }
  N0(void,CheckGripperVisibility)
  void SetCaptionButtons(DWORD d) override { L("F::SetCaptionButtons %x",d); Ind i; B::SetCaptionButtons(d); }
  BOOL SetPreDockState(AFX_PREDOCK_STATE s,CBasePane* p,AFX_DOCK_METHOD m) override { L("F::SetPreDockState %d %d %d",s,p!=0,m); Ind i; BOOL r= B::SetPreDockState(s,p,m); L("-> %d",r); return r; }
  void OnMovePane(CPane* p,CPoint o) override { L("F::OnMovePane %d %d",o.x,o.y); Ind i; B::OnMovePane(p,o); }
  N0(void,OnDockToRecentPos)
  BOOL OnBeforeDock() override { L("F::OnBeforeDock"); Ind i; BOOL r=B::OnBeforeDock(); L("-> %d",r); return r; }
  int GetPaneCount() const override { Q("F::GetPaneCount"); return B::GetPaneCount(); }
  int GetVisiblePaneCount() const override { Q("F::GetVisiblePaneCount"); return B::GetVisiblePaneCount(); }
  CWnd* GetPane() const override { Q("F::GetPane"); return B::GetPane(); }
  CWnd* GetFirstVisiblePane() const override { Q("F::GetFirstVisiblePane"); return B::GetFirstVisiblePane(); }
  AFX_DOCK_TYPE GetDockingMode() const override { L("F::GetDockingMode"); Ind i; auto r=B::GetDockingMode(); L("-> %d",r); return r; }
  N0(void,SizeToContent)
  CString GetCaptionText() override { Q("F::GetCaptionText"); return B::GetCaptionText(); }
  int border=-1;
  void CalcBorderSize(CRect& r) const override { Q("F::CalcBorderSize"); if(border>=0) r.SetRect(border,border,border,border); else B::CalcBorderSize(r); }
  CBasePane* PaneFromPoint(CPoint p,int n,BOOL c) override { L("F::PaneFromPoint %d %d",n,c); Ind i; return B::PaneFromPoint(p,n,c); }
  void GetCaptionRect(CRect& r) const override { Q("F::GetCaptionRect"); B::GetCaptionRect(r); }
  void OnPaneRecalcLayout() override { L("F::OnPaneRecalcLayout"); Ind i; if(!noRecalc) B::OnPaneRecalcLayout(); } N0(void,AdjustLayout)
  BOOL SaveState(LPCTSTR s,UINT u) override { L("F::SaveState"); Ind i; return B::SaveState(s,u); }
  BOOL LoadState(LPCTSTR s,UINT u) override { L("F::LoadState"); Ind i; return B::LoadState(s,u); }
  void SetDockState(CDockingManager* p) override { L("F::SetDockState"); Ind i; B::SetDockState(p); }
  void StoreRecentDockSiteInfo(CPane* p) override { L("F::StoreRecentDockSiteInfo"); Ind i; B::StoreRecentDockSiteInfo(p); }
  void StoreRecentTabRelatedInfo(CDockablePane* p,CDockablePane* q) override { L("F::StoreRecentTabRelatedInfo"); Ind i; B::StoreRecentTabRelatedInfo(p,q); }
  void OnShowPane(CDockablePane* p,BOOL s) override { L("F::OnShowPane %d",s); }
  LRESULT HitTest(CPoint p,BOOL d) override { LRESULT r=B::HitTest(p,d); Q("F::HitTest %d -> %d",d,(int)r); return r; }
  N0(void,RemoveNonValidPanes) N0(void,OnSetRollUpTimer) N0(void,OnKillRollUpTimer) N0(void,AdjustPaneFrames) N0(void,ConvertToTabbedDocument)
  BOOL Create(LPCTSTR n,DWORD s,const RECT& r,CWnd* p,CCreateContext* c=0) override { L("F::Create"); Ind i; return B::Create(n,s,r,p,c); }
  BOOL CreateEx(DWORD x,LPCTSTR n,DWORD s,const RECT& r,CWnd* p,CCreateContext* c=0) override { L("F::CreateEx"); Ind i; return B::CreateEx(x,n,s,r,p,c); }
  BOOL PreCreateWindow(CREATESTRUCT& cs) override { L("F::PreCreateWindow cls=%d",cs.lpszClass!=0); Ind i; BOOL r=B::PreCreateWindow(cs); L("-> %d cls=%d style=%x ex=%x",r,cs.lpszClass!=0,cs.style,cs.dwExStyle); return r; }
  void OnCapture(BOOL b) override { L("F::OnCapture %d",b); Ind i; B::OnCapture(b); }
  void EnterDragMode(HWND h) override { L("F::EnterDragMode %d",h!=0); Ind i; B::EnterDragMode(h); }
  void OnDrawBorder(CDC* d) override { Q("F::OnDrawBorder"); B::OnDrawBorder(d); }
  void OnDrawCaptionButtons(CDC* d) override { Q("F::OnDrawCaptionButtons"); B::OnDrawCaptionButtons(d); }
  N0(void,SaveRecentFloatingState) N0(BOOL,OnCloseMiniFrame) N0(void,CloseMiniFrame)
  void OnPressButtons(UINT n) override { L("F::OnPressButtons %d",n); Ind i; B::OnPressButtons(n); }
  CDockablePane* DockPaneStandard(BOOL& b) override { L("F::DockPaneStandard"); Ind i; auto r=B::DockPaneStandard(b); L("-> %d %d",r!=0,b); return r; }
  void AddButton(UINT n) override { L("F::AddButton %d",n); Ind i; B::AddButton(n); }
  void OnTrackCaptionButtons(CPoint p) override { L("F::OnTrackCaptionButtons"); Ind i; B::OnTrackCaptionButtons(p); }
  N0(void,StopCaptionButtonsTracking)
  void CalcMinSize(CSize& s,MINMAXINFO* m) override { L("F::CalcMinSize %d %d",s.cx,s.cy); Ind i; B::CalcMinSize(s,m); L("-> %d %d %d %d",s.cx,s.cy,m->ptMinTrackSize.x,m->ptMinTrackSize.y); }
  N0(void,OnCheckRollState) N0(void,RecalcCaptionHeight)
  void PostNcDestroy() override { L("F::PostNcDestroy"); Ind i; B::PostNcDestroy(); }
  bool defs=false; bool noRecalc=false; LRESULT DefWindowProc(UINT m,WPARAM w,LPARAM l) override { if(defs) L("def %x",m); Ind i; LRESULT r=B::DefWindowProc(m,w,l); return r; }
  ~F() { L("~F"); }
  void Btns() { printf("  buttons %d:",(int)m_lstCaptionButtons.GetCount()); for(POSITION p=m_lstCaptionButtons.GetHeadPosition();p;){ auto* b=(CMFCCaptionButton*)m_lstCaptionButtons.GetNext(p); CRect r=b->GetRect(); printf(" [%d (%d,%d,%d,%d)%s%s%s%s%s]",b->m_nHit,r.left,r.top,r.right,r.bottom,b->m_bPushed?" push":"",b->m_bFocused?" foc":"",b->m_bHidden?" hid":"",b->m_bEnabled?"":" dis",b->m_bDroppedDown?" drop":"");} printf("\n"); }
  void M(const char* t) {
    CWnd* pane=CWnd::FromHandlePermanent(m_hEmbeddedBar);
    char buf[1024]; sprintf(buf,"block%d act%d mov%d pre%d roll%d pin%d nodel%d tb%d delay%d tab%d cap%d hbr%d ch%d hit%d hot%d dockT%d rollT%d resID%d btn%x par%d dor%d last%d emb%d(%d) rf(%d,%d,%d,%d) min(%d,%d) redraw(%d,%d,%d,%d) hot(%d,%d) lst%d tip%d pdb%d dm%d pds%d drag(%d,%d)",
      m_bBlockMove,m_bActive,m_bIsMoving,(m_bEnablePreDockState,0),m_bRolledUp,m_bPinned,m_bNoDelayedDestroy,m_bHostsToolbar,m_bDelayShow,m_bTabDragRectDisplayed,m_bCaptured,
      m_nHeightBeforeRollUp,m_nCaptionHeight,m_nHit,m_nHot,m_nDockTimerID,m_nRollTimerID,m_nRestoredEmbeddedBarID,m_dwCaptionButtons,
      m_hParentWnd==g_main->m_hWnd?1:(m_hParentWnd?2:0),m_hWndToDestroyOnRelease!=0,m_hLastFocusWnd!=0,m_hEmbeddedBar!=0,pane!=0,
      m_rectRecentFloatingRect.left,m_rectRecentFloatingRect.top,m_rectRecentFloatingRect.right,m_rectRecentFloatingRect.bottom,m_sizeMinSize.cx,m_sizeMinSize.cy,
      m_rectRedraw.left,m_rectRedraw.top,m_rectRedraw.right,m_rectRedraw.bottom,m_ptHot.x,m_ptHot.y,(int)m_lstCaptionButtons.GetCount(),m_pToolTip!=0,m_pPreDockBar!=0,
      m_pDockManager==0?0:(m_pDockManager==&g_main->DM()?1:2),m_preDockStateCurr,m_dragFrameImpl.m_ptHot.x,m_dragFrameImpl.m_ptHot.y);
    static std::string last; std::string now=buf; printf("%s:",t); size_t i=0,j=0; if(last.empty()) printf(" %s",buf); else for(;;){ size_t a=now.find(' ',i),c=last.find(' ',j); std::string x=now.substr(i,a-i),y=last.substr(j,c-j); if(x!=y) printf(" %s",x.c_str()); if(a==std::string::npos||c==std::string::npos) break; i=a+1;j=c+1; } printf("\n"); last=now;
  }
  void R(const char* t){ CRect w,c; GetWindowRect(w); GetClientRect(c); ClientToScreen(c); printf("%s: win(%d,%d,%d,%d) client(%d,%d,%d,%d) style %x ex %x vis%d\n",t,w.left,w.top,w.right,w.bottom,c.left,c.top,c.right,c.bottom,GetStyle(),GetExStyle(),IsWindowVisible()); }
  // exposers
#define EX(N) using B::N;
  EX(m_bBlockMove) EX(m_bActive) EX(m_bIsMoving) EX(m_bEnablePreDockState) EX(m_bRolledUp) EX(m_bPinned) EX(m_bNoDelayedDestroy) EX(m_bHostsToolbar) EX(m_bDelayShow) EX(m_bTabDragRectDisplayed) EX(m_bCaptured) EX(m_nHeightBeforeRollUp) EX(m_nCaptionHeight) EX(m_nHit) EX(m_nHot) EX(m_nDockTimerID) EX(m_nRollTimerID) EX(m_nRestoredEmbeddedBarID) EX(m_dwCaptionButtons) EX(m_hParentWnd) EX(m_hWndToDestroyOnRelease) EX(m_hLastFocusWnd) EX(m_hEmbeddedBar) EX(m_rectRecentFloatingRect) EX(m_sizeMinSize) EX(m_rectRedraw) EX(m_ptHot) EX(m_lstCaptionButtons) EX(m_pToolTip) EX(m_pPreDockBar) EX(m_dragFrameImpl) EX(m_pDockManager) EX(m_preDockStateCurr) EX(m_mapFloatingBars) EX(m_pParentWndForSerialize)
  EX(MoveDragFrame) EX(MoveMiniFrame) EX(RemoveButton) EX(ShowButton) EX(FindButton) EX(ReplaceButton) EX(RemoveAllCaptionButtons) EX(ArrangeCaptionButtons) EX(SetCaptionButtonsToolTips) EX(RedrawCaptionButton) EX(CalcAlignedRect) EX(IsCustModeAndNotFloatingToolbar) EX(GetCaptionButtonTotalWidth) EX(SetRollUpTimer) EX(KillRollupTimer) EX(UpdateTooltips) EX(ForceAdjustLayout) EX(GetPaneList)
};

IMPLEMENT_DYNCREATE(PaneX,CDockablePane)
IMPLEMENT_SERIAL(F,CPaneFrameWnd,VERSIONABLE_SCHEMA|1)
inline Main* MakeMain(){ setvbuf(stdout,nullptr,_IONBF,0); AfxWinInit(GetModuleHandle(0),0,GetCommandLine(),0); AfxOleInit(); theApp.InitInstance(); theApp.SetRegistryKey(L"PfProbe"); InitCommonControls();
  g_main=new Main; g_main->Create(0,L"Main",WS_OVERLAPPEDWINDOW|WS_VISIBLE,CRect(300,200,900,700),0,0,0,0); g_main->EnableDocking(CBRS_ALIGN_ANY); AfxGetApp()->m_pMainWnd=g_main; return g_main; }
inline PaneX* MakePane(int id, const wchar_t* t=L"Pane", CSize s=CSize(150,120)){ auto* p=new PaneX; p->CDockablePane::Create(t,g_main,CRect(CPoint(0,0),s),TRUE,id,WS_CHILD|WS_VISIBLE|WS_CLIPSIBLINGS|WS_CLIPCHILDREN|CBRS_LEFT,AFX_CBRS_REGULAR_TABS,AFX_CBRS_FLOAT|AFX_CBRS_CLOSE|AFX_CBRS_RESIZE); p->EnableDocking(CBRS_ALIGN_ANY); return p; }
inline F* Mk(DWORD st=WS_POPUP,CRect r=CRect(50,60,250,210)){ F* f=new F; bool l=g_log; g_log=false; f->Create(L"T",st,r,g_main); g_log=l; return f; }
inline F* MkP(CBasePane* p,DWORD st=WS_POPUP,CRect r=CRect(50,60,250,210)){ F*f=Mk(st,r); bool l=g_log; g_log=false; p->SetParent(f); f->AddPane(p); f->OnPaneRecalcLayout(); g_log=l; return f; }
#define QUIET(...) { bool l_=g_log; g_log=false; __VA_ARGS__; g_log=l_; }
inline void Pump(int ms=0){ DWORD e=GetTickCount()+ms; MSG m; do { int n=0; while(n++<200 && PeekMessage(&m,0,0,0,PM_REMOVE)){ if(!AfxGetThread()->PreTranslateMessage(&m)){ TranslateMessage(&m); DispatchMessage(&m);} } if(ms) Sleep(5);} while(GetTickCount()<e); }
#define END TerminateProcess(GetCurrentProcess(),0); return 0
#define TRY(...) try { __VA_ARGS__; } catch(CException* e){ printf("threw %s\n",e->GetRuntimeClass()->m_lpszClassName); e->Delete(); }
inline void Mouse(int x,int y,DWORD f=0){ SetCursorPos(x,y); Pump(10); if(f) mouse_event(f,0,0,0,0); Pump(25); }
#define LD MOUSEEVENTF_LEFTDOWN
#define LU MOUSEEVENTF_LEFTUP
inline void Key(int k,bool up){ keybd_event(k,0,up?KEYEVENTF_KEYUP:0,0); Pump(20); }
inline void WR(const char* t,HWND h){ if(!IsWindow(h)){ printf("%s: gone\n",t); return;} CRect r; GetWindowRect(h,r); printf("%s: (%d,%d,%d,%d) vis%d parent %s\n",t,r.left,r.top,r.right,r.bottom,(GetWindowLong(h,GWL_STYLE)&WS_VISIBLE)!=0,GetParent(h)==*g_main?"main":GetParent(h)?"other":"none"); }
