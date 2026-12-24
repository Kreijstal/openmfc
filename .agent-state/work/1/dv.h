#pragma once
#define _CRT_SECURE_NO_WARNINGS
#include <afxwin.h>
#include <afxcontrolbars.h>
#include <cstdio>
#include <map>
#include <string>
#include <functional>
static bool g_log=true; static int g_ind=0;
static std::map<const void*,std::string> g_names;
static std::string N(const void*p){ if(!p)return "null"; auto i=g_names.find(p); return i==g_names.end()?"?":i->second; }
#define L(...) do{ if(g_log){ for(int q=0;q<g_ind;++q)printf("  "); printf(__VA_ARGS__); puts(""); } }while(0)
struct Ind{ Ind(){++g_ind;} ~Ind(){--g_ind;} };
static std::string RS(CRect r){ char b[80]; sprintf(b,"(%d,%d,%d,%d)",r.left,r.top,r.right,r.bottom); return b; }
static CRect WR(const CWnd*w){ CRect r(0,0,0,0); ::GetWindowRect(w->m_hWnd,&r); HWND p=::GetParent(w->m_hWnd); if(p)::MapWindowPoints(0,p,(POINT*)&r,2); return r; }
#define WRS(w) RS(WR(w)).c_str()
static CRuntimeClass* g_contRTC=0;
class LC:public CPaneContainer{ DECLARE_DYNCREATE(LC) public: typedef CPaneContainer B; std::string nm; static int cnt;
 LC(){ nm="C"+std::to_string(++cnt); g_names[this]=nm; L("%s::ctor",nm.c_str());} ~LC(){L("%s::dtor",nm.c_str());g_names.erase(this);}
 void OnShowPane(CDockablePane*p,BOOL s){L("%s.OnShowPane(%s,%d)",nm.c_str(),N(p).c_str(),s);Ind i;B::OnShowPane(p,s);}
 void RemovePane(CDockablePane*p){L("%s.RemovePane(%s)",nm.c_str(),N(p).c_str());Ind i;B::RemovePane(p);}
 void DeletePane(CDockablePane*p,BC_FIND_CRITERIA c){L("%s.DeletePane(%s,%d)",nm.c_str(),N(p).c_str(),c);Ind i;B::DeletePane(p,c);}
 void StoreRecentDockSiteInfo(CDockablePane*p){L("%s.StoreRecent(%s)",nm.c_str(),N(p).c_str());Ind i;B::StoreRecentDockSiteInfo(p);}
 int StretchPaneContainer(int o,BOOL h,BOOL l,BOOL m,HDWP&d){L("%s.Stretch(%d,%d,%d,%d)",nm.c_str(),o,h,l,m);Ind i;return B::StretchPaneContainer(o,h,l,m,d);}
 int OnMoveInternalPaneDivider(int o,HDWP&d){L("%s.OnMoveInternal(%d,%d)",nm.c_str(),o,d!=0);Ind i;int r=B::OnMoveInternalPaneDivider(o,d);L("=%d",r);return r;}
 void Resize(CRect r,HDWP&d,BOOL b){L("%s.Resize(%s,%d,%d)",nm.c_str(),RS(r).c_str(),d!=0,b);Ind i;B::Resize(r,d,b);}
 void Serialize(CArchive&a){L("%s.Serialize",nm.c_str());Ind i;B::Serialize(a);}
 using B::m_nRecentPercent;using B::m_dwRefCount;using B::m_pSlider;
};
int LC::cnt=0; IMPLEMENT_DYNCREATE(LC,CPaneContainer)
static int g_step=0,g_ret=-99999; static bool g_mm=false; static int g_mi,g_mx;
class LM:public CPaneContainerManager{ DECLARE_DYNCREATE(LM) public:
 typedef CPaneContainerManager B;
 ~LM(){ L("LM::~"); }
 BOOL Create(CWnd*w,CPaneDivider*d,CRuntimeClass*r){ L("M.Create(%s,%s,%d)",N(w).c_str(),N(d).c_str(),r!=0);Ind i; return B::Create(w,d,g_contRTC?g_contRTC:r);}
 BOOL AddPaneContainerManager(CPaneContainerManager&m,BOOL o){ L("M.AddPCM(outer %d)",o);Ind i;return B::AddPaneContainerManager(m,o);}
 BOOL AddPaneContainerManager(CDockablePane*t,DWORD a,CPaneContainerManager&m,BOOL c){ L("M.AddPCM(%s,%lx,copy %d)",N(t).c_str(),a,c);Ind i;return B::AddPaneContainerManager(t,a,m,c);}
 BOOL AddPaneContainerManagerToDockablePane(CDockablePane*t,CPaneContainerManager&m){ L("M.AddPCMToPane");Ind i;return B::AddPaneContainerManagerToDockablePane(t,m);}
 void AddPane(CDockablePane*p){ L("M.AddPane(%s)",N(p).c_str());Ind i;B::AddPane(p);}
 CDockablePane* AddPaneToRecentPaneContainer(CDockablePane*p,CPaneContainer*c){ L("M.AddRecent(%s,%s)",N(p).c_str(),N(c).c_str());Ind i;return B::AddPaneToRecentPaneContainer(p,c);}
 BOOL InsertPane(CDockablePane*p,CDockablePane*t,DWORD a,LPCRECT r,AFX_DOCK_METHOD d){ L("M.InsertPane(%s,%s,%lx,%s,%d)",N(p).c_str(),N(t).c_str(),a,r?RS(*r).c_str():"-",d);Ind i;return B::InsertPane(p,t,a,r,d);}
 int OnPaneDividerMove(CPaneDivider*s,UINT f,int o,HDWP&h){ L("M.OnPaneDividerMove(%s,%u,%d,dwp %d)",N(s).c_str(),f,o,h!=0);Ind i;int r=B::OnPaneDividerMove(s,f,o,h);if(g_ret!=-99999)r=g_ret;L("=%d",r);return r;}
 void GetWindowRect(CRect&r)const{ B::GetWindowRect(r); L("M.GetWindowRect");}
 BOOL RemovePaneFromPaneContainer(CDockablePane*p){ L("M.RemovePane(%s)",N(p).c_str());Ind i;BOOL b=B::RemovePaneFromPaneContainer(p);L("=%d",b);return b;}
 void ResizePaneContainers(UINT s,BOOL e,int o,HDWP&h){ L("M.Resize(%u,%d,%d)",s,e,o);Ind i;B::ResizePaneContainers(s,e,o,h);}
 void ResizePaneContainers(CRect r,HDWP&h){ L("M.Resize(%s,dwp %d)",RS(r).c_str(),h!=0);Ind i;B::ResizePaneContainers(r,h);}
 BOOL ReplacePane(CDockablePane*a,CDockablePane*b){ L("M.ReplacePane(%s,%s)",N(a).c_str(),N(b).c_str());Ind i;return B::ReplacePane(a,b);}
 void GetMinMaxOffset(CPaneDivider*s,int&a,int&b,int&c){ B::GetMinMaxOffset(s,a,b,c); if(g_step)c=g_step; if(g_mm){a=g_mi;b=g_mx;} L("M.GetMinMaxOffset(%s)=%d,%d,%d",N(s).c_str(),a,b,c);}
 BOOL OnShowPane(CDockablePane*p,BOOL s){ L("M.OnShowPane(%s,%d)",N(p).c_str(),s);Ind i;BOOL b=B::OnShowPane(p,s);L("=%d",b);return b;}
 BOOL IsRootPaneContainerVisible()const{ BOOL b=B::IsRootPaneContainerVisible();L("M.IsRootVisible=%d",b);return b;}
 void GetMinSize(CSize&s){ B::GetMinSize(s);L("M.GetMinSize=%d,%d",s.cx,s.cy);}
 int GetVisiblePaneCount()const{ int n=B::GetVisiblePaneCount();L("M.GetVisiblePaneCount=%d",n);return n;}
 void EnableGrippers(BOOL e){ L("M.EnableGrippers(%d)",e);Ind i;B::EnableGrippers(e);}
 void HideAll(){L("M.HideAll");Ind i;B::HideAll();}
 BOOL DoesContainFloatingPane(){ BOOL b=B::DoesContainFloatingPane();L("M.DoesContainFloating=%d",b);return b;}
 BOOL DoesAllowDynInsertBefore()const{ BOOL b=B::DoesAllowDynInsertBefore();L("M.DoesAllowDyn=%d",b);return b;}
 CDockablePane*PaneFromPoint(CPoint p,int n,bool e,BOOL&t,BOOL&c){ CDockablePane*r=B::PaneFromPoint(p,n,e,t,c); L("M.PaneFromPoint(%d,%d,%d)=%s",p.x,p.y,n,N(r).c_str());return r;}
 BOOL CheckForMiniFrameAndCaption(CPoint p,CDockablePane**t){ L("M.CheckForMini");return B::CheckForMiniFrameAndCaption(p,t);}
 CBasePane*GetFirstPane()const{ CBasePane*p=B::GetFirstPane();L("M.GetFirstPane=%s",N(p).c_str());return p;}
 CWnd*GetDockSiteFrameWnd(){L("M.GetDockSiteFrameWnd");return B::GetDockSiteFrameWnd();}
 CWnd*GetFirstVisiblePane()const{ CWnd*p=B::GetFirstVisiblePane();L("M.GetFirstVisible=%s",N(p).c_str());return p;}
 BOOL CanBeAttached()const{L("M.CanBeAttached");return B::CanBeAttached();}
 void SetResizeMode(BOOL b){L("M.SetResizeMode(%d)",b);Ind i;B::SetResizeMode(b);}
 void RemovePaneDivider(CPaneDivider*d){L("M.RemovePaneDivider(%s)",N(d).c_str());Ind i;B::RemovePaneDivider(d);}
 void StoreRecentDockSiteInfo(CDockablePane*p){L("M.StoreRecent(%s)",N(p).c_str());Ind i;B::StoreRecentDockSiteInfo(p);}
 CPaneContainer*FindPaneContainer(CDockablePane*p,BOOL&l){ CPaneContainer*c=B::FindPaneContainer(p,l);L("M.FindPaneContainer(%s)=%d,%d",N(p).c_str(),c!=0,l);return c;}
};
IMPLEMENT_DYNCREATE(LM,CPaneContainerManager)
class LD:public CPaneDivider{ DECLARE_DYNCREATE(LD) public: typedef CPaneDivider B; std::string nm; static int cnt; bool lm=false;
 LD(){ nm="D"+std::to_string(++cnt); g_names[this]=nm; L("%s::ctor",nm.c_str());}
 LD(BOOL d,CWnd*p):B(d,p){ nm="D"+std::to_string(++cnt); g_names[this]=nm; L("%s::ctor(%d)",nm.c_str(),d);}
 ~LD(){ L("%s::dtor",nm.c_str()); g_names.erase(this);}
#define C nm.c_str()
 void Move(CPoint&p,BOOL a=1){ L("%s.Move(%d,%d,%d)",C,p.x,p.y,a);Ind i;B::Move(p,a);L("->%d,%d",p.x,p.y);}
 void AddPane(CDockablePane*p){L("%s.AddPane(%s)",C,N(p).c_str());Ind i;B::AddPane(p);}
 CDockablePane*AddRecentPane(CDockablePane*p){L("%s.AddRecentPane(%s)",C,N(p).c_str());Ind i;CDockablePane*r=B::AddRecentPane(p);L("=%s",N(r).c_str());return r;}
 BOOL InsertPane(CDockablePane*p,CDockablePane*t,DWORD a,LPCRECT r=0){L("%s.InsertPane(%s,%s,%lx,%s)",C,N(p).c_str(),N(t).c_str(),a,r?RS(*r).c_str():"-");Ind i;BOOL b=B::InsertPane(p,t,a,r);L("=%d",b);return b;}
 BOOL ReplacePane(CDockablePane*a,CDockablePane*b){L("%s.ReplacePane(%s,%s)",C,N(a).c_str(),N(b).c_str());Ind i;BOOL r=B::ReplacePane(a,b);L("=%d",r);return r;}
 void RemovePane(CDockablePane*p){L("%s.RemovePane(%s)",C,N(p).c_str());Ind i;B::RemovePane(p);}
 void RepositionPanes(CRect&r,HDWP&h){L("%s.RepositionPanes(%s,%d)",C,RS(r).c_str(),h!=0);Ind i;B::RepositionPanes(r,h);L("->%s",RS(r).c_str());}
 BOOL AddPaneContainer(CPaneContainerManager&m,BOOL o){L("%s.AddPaneContainer(%d)",C,o);Ind i;BOOL b=B::AddPaneContainer(m,o);L("=%d",b);return b;}
 BOOL AddPaneContainer(CDockablePane*t,CPaneContainerManager&m,DWORD a){L("%s.AddPaneContainer(%s,%lx)",C,N(t).c_str(),a);Ind i;BOOL b=B::AddPaneContainer(t,m,a);L("=%d",b);return b;}
 BOOL CheckVisibility(){L("%s.CheckVisibility",C);Ind i;BOOL b=B::CheckVisibility();L("=%d",b);return b;}
 void OnShowPane(CDockablePane*p,BOOL s){L("%s.OnShowPane(%s,%d)",C,N(p).c_str(),s);Ind i;B::OnShowPane(p,s);}
 BOOL DoesContainFloatingPane(){L("%s.DoesContainFloatingPane",C);Ind i;return B::DoesContainFloatingPane();}
 void CalcExpectedDockedRect(CWnd*w,CPoint p,CRect&r,BOOL&t,CDockablePane**x){L("%s.CalcExpected(%d,%d)",C,p.x,p.y);Ind i;B::CalcExpectedDockedRect(w,p,r,t,x);}
 void NotifyAboutRelease(){L("%s.NotifyAboutRelease",C);Ind i;B::NotifyAboutRelease();}
 BOOL Create(DWORD s,const RECT&r,CWnd*p,UINT n,CCreateContext*c=0){L("%s.Create(%lx,%s,%s,%d)",C,s,RS(r).c_str(),N(p).c_str(),n);Ind i;return B::Create(s,r,p,n,c);}
 BOOL CreateEx(DWORD x,DWORD s,const RECT&r,CWnd*p,UINT n,CCreateContext*c){L("%s.CreateEx(%lx,%lx,%s,%s,%d)",C,x,s,RS(r).c_str(),N(p).c_str(),(int)n);Ind i;return B::CreateEx(x,s,r,p,n,c);}
 void StopTracking(BOOL m){L("%s.StopTracking(%d) hot %d,%d drag %d,%d",C,m,m_ptHotTotal.x,m_ptHotTotal.y,m_ptHotDrag.x,m_ptHotDrag.y);Ind i;B::StopTracking(m);}
 CSize CalcFixedLayout(BOOL s,BOOL h){CSize z=B::CalcFixedLayout(s,h);L("%s.CalcFixedLayout=%d,%d",C,z.cx,z.cy);return z;}
 BOOL DoesAllowDynInsertBefore()const{L("%s.DoesAllowDyn",C);Ind i;return B::DoesAllowDynInsertBefore();}
 HDWP SetWindowPos(const CWnd*a,int x,int y,int cx,int cy,UINT f,HDWP h=0){L("%s.SetWindowPos(%s,%d,%d,%d,%d,%x,%d)",C,a?"w":"-",x,y,cx,cy,f,h!=0);Ind i;return B::SetWindowPos(a,x,y,cx,cy,f,h);}
 HDWP MoveWindow(CRect&r,BOOL p,HDWP h){L("%s.MoveWindow(%s,%d,%d)",C,RS(r).c_str(),p,h!=0);Ind i;return B::MoveWindow(r,p,h);}
 void RecalcLayout(){L("%s.RecalcLayout",C);Ind i;B::RecalcLayout();}
 void AdjustDockingLayout(HDWP h){L("%s.AdjustDockingLayout(%d)",C,h!=0);Ind i;B::AdjustDockingLayout(h);}
 void ShowPane(BOOL a,BOOL b,BOOL c){L("%s.ShowPane(%d%d%d)",C,a,b,c);Ind i;B::ShowPane(a,b,c);}
 DWORD GetCurrentAlignment()const{DWORD d=B::GetCurrentAlignment();L("%s.GetCurrentAlignment=%lx",C,d);return d;}
 void OnPaneNc(){}
 void DoPaint(CDC*d){L("%s.DoPaint",C);B::DoPaint(d);}
 void PostNcDestroy(){L("%s.PostNcDestroy",C);Ind i;B::PostNcDestroy();}
 BOOL DestroyWindow(){L("%s.DestroyWindow",C);Ind i;return B::DestroyWindow();}
 void Serialize(CArchive&ar){L("%s.Serialize",C);Ind i; ((CBasePane*)0,CPaneDivider::Serialize(ar));}
 LRESULT WindowProc(UINT m,WPARAM w,LPARAM l){ if(lm&&m!=0x7f&&m!=WM_NCHITTEST)L("%s msg %x %llx %llx",C,m,m==WM_SIZE||m==WM_MOUSEMOVE||m==WM_LBUTTONDOWN||m==WM_LBUTTONUP?(long long)w:0,m==WM_SIZE||m==WM_MOUSEMOVE?(long long)l:0); return B::WindowProc(m,w,l);}
 void Dump(const char*t){ L("%s %s: hwnd %d id %d style %lx width %d min %d max %d step %d capt %d def %d ah %d last%s bounds%s hot %d,%d drag %d,%d par %s mgr %d(%s) track %d",t,C,m_hWnd!=0,m_nID,m_dwDividerStyle,m_nWidth,m_nMinOffset,m_nMaxOffset,m_nStep,m_bCaptured,m_bDefaultDivider,m_bAutoHideMode,RS(m_rectLastDragRect).c_str(),RS(m_rectDragBounds).c_str(),m_ptHotTotal.x,m_ptHotTotal.y,m_ptHotDrag.x,m_ptHotDrag.y,N(m_pParentWndForSerialize).c_str(),m_pContainerManager!=0,m_pContainerManager?CString(m_pContainerManager->GetRuntimeClass()->m_lpszClassName).GetString()?(const char*)m_pContainerManager->GetRuntimeClass()->m_lpszClassName:"":"",m_pWndTrack!=0);
   if(m_hWnd) L("   win %s vis %d style %lx ex %lx ctl %d bpstyle %lx al %lx/%lx cbs %lx",WRS(this),(GetStyle()&WS_VISIBLE)!=0,GetStyle(),GetExStyle(),GetDlgCtrlID(),m_dwStyle,CBasePane::GetCurrentAlignment(),B::GetCurrentAlignment(),m_dwControlBarStyle); }
 using B::m_dwStyle; using B::m_bVisible; using B::m_nID;using B::m_dwDividerStyle;using B::m_nWidth;using B::m_nMinOffset;using B::m_nMaxOffset;using B::m_nStep;using B::m_bCaptured;using B::m_bDefaultDivider;using B::m_bAutoHideMode;using B::m_rectLastDragRect;using B::m_rectDragBounds;using B::m_ptHotTotal;using B::m_ptHotDrag;using B::m_pParentWndForSerialize;using B::m_pContainerManager;using B::m_pWndTrack; using B::StopTracking; using B::SetDefaultMode;
 using B::OnLButtonDown;using B::OnLButtonUp;using B::OnMouseMove;using B::OnCancelMode;using B::OnSetCursor;using B::OnPaint;using B::OnEraseBkgnd;
#undef C
};
int LD::cnt=0;
IMPLEMENT_DYNCREATE(LD,CPaneDivider)
class LPn:public CDockablePane{ DECLARE_DYNCREATE(LPn) public: std::string nm; CSize mn=CSize(20,20);
 ~LPn(){g_names.erase(this);}
 void AdjustPaneToPaneContainer(CPaneDivider*d){L("%s.AdjustPaneToPaneContainer(%s)",nm.c_str(),N(d).c_str());Ind i;CDockablePane::AdjustPaneToPaneContainer(d);}
 void GetMinSize(CSize&s)const{s=mn;}
 void AdjustDockingLayout(HDWP h){L("%s.AdjustDockingLayout",nm.c_str());Ind i;CDockablePane::AdjustDockingLayout(h);}
 void StoreRecentDockSiteInfo(){L("%s.StoreRecentDockSiteInfo",nm.c_str());Ind i;CDockablePane::StoreRecentDockSiteInfo();}
 BOOL CanFloat()const{ return CDockablePane::CanFloat();}
 using CDockablePane::m_rectSavedDockedRect; using CDockablePane::m_recentDockInfo;
};
IMPLEMENT_DYNCREATE(LPn,CDockablePane)
struct LApp:CWinAppEx{ using CWinAppEx::SetRegistryKey; BOOL InitInstance(){return TRUE;} } theApp;
struct LF:CFrameWndEx{ LF(){} void PostNcDestroy(){} using CFrameWndEx::m_dockManager; };
static void Start(){ setvbuf(stdout,0,_IONBF,0); AfxWinInit(GetModuleHandle(0),0,GetCommandLine(),0); AfxOleInit(); theApp.SetRegistryKey(L"OpenMfcDividerTest"); theApp.InitInstance(); }
static LF* MakeFrame(int w=600,int h=400){ LF*f=new LF; f->Create(0,L"f",WS_OVERLAPPEDWINDOW|WS_VISIBLE,CRect(10,10,10+w,10+h)); f->EnableDocking(CBRS_ALIGN_ANY); static CWnd view; view.Create(0,L"v",WS_CHILD|WS_VISIBLE,CRect(0,0,9,9),f,AFX_IDW_PANE_FIRST); g_names[f]="F"; return f; }
static LPn* MakePane(CWnd*f,const char*nm,UINT id,int w=100,int h=100){ LPn*p=new LPn; p->nm=nm; g_names[p]=nm; CStringA a(nm); p->Create(CString(a),f,CRect(0,0,w,h),TRUE,id,WS_CHILD|WS_VISIBLE|WS_CLIPSIBLINGS|WS_CLIPCHILDREN|CBRS_LEFT|CBRS_FLOAT_MULTI); return p; }
static int CrashF(EXCEPTION_POINTERS*e){ printf("CRASH %lx\n",e->ExceptionRecord->ExceptionCode); return EXCEPTION_EXECUTE_HANDLER; }
static void Guard(void(*f)()){ __try{ f(); }__except(CrashF(GetExceptionInformation())){} }
template<class F> void Try(const char*n,F f){ static std::function<void()> g; g=f; L("--- %s",n); int s=g_ind; Guard([]{ try{ g(); }catch(CException*e){ L("EXC %s",e->GetRuntimeClass()->m_lpszClassName); e->Delete(); } }); g_ind=s; }
static void End(){ ::TerminateProcess(::GetCurrentProcess(),0); }
static void Pump(){ MSG m; while(::PeekMessage(&m,0,0,0,PM_REMOVE)){ ::TranslateMessage(&m); ::DispatchMessage(&m);} }

static void Show(){ for(auto&e:g_names) if(auto*w=e.second.size()==1&&e.second[0]>='a'?(LPn*)e.first:0){ int b=1; auto&i=w->m_recentDockInfo; L("  %s %s vis %d div %s par %s | def %s pc %d rect %s left %d cont %s tab %s n %d",w->nm.c_str(),WRS(w),(w->GetStyle()&WS_VISIBLE)!=0,N(w->GetDefaultPaneDivider()).c_str(),N(w->GetParent()).c_str(),N(i.GetRecentDefaultPaneDivider()).c_str(),i.GetRecentDockedPercent(b),RS(i.GetRecentDockedRect(b)).c_str(),i.IsRecentLeftPane(b),N(i.GetRecentPaneContainer(b)).c_str(),N(i.GetRecentTabContainer(b)).c_str(),(int)i.GetRecentListOfPanes(b).GetCount()); }
 for(auto&e:g_names) if(e.second[0]=='D'&&((LD*)e.first)->m_hWnd) L("  %s %s vis %d",e.second.c_str(),WRS((LD*)e.first),(((LD*)e.first)->GetStyle()&WS_VISIBLE)!=0);  }
