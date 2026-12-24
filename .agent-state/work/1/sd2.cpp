#include "sdlog.h"
struct Bar:CDockablePane{ using CBasePane::m_dwEnabledAlignment; afx_msg void OnCancelMode(){printf("bar cancel\n");CDockablePane::OnCancelMode();} DECLARE_MESSAGE_MAP() };
BEGIN_MESSAGE_MAP(Bar,CDockablePane) ON_WM_CANCELMODE() END_MESSAGE_MAP()
struct F:CFrameWndEx{using CFrameWndEx::m_dockManager;};
struct T:CMFCToolBar{};
struct W:CWnd{ LRESULT WindowProc(UINT m,WPARAM w,LPARAM l)override{ if(m==WM_CANCELMODE)puts("w cancel"); return CWnd::WindowProc(m,w,l);} };
int wmain(){ setvbuf(stdout,0,_IONBF,0); AfxWinInit(GetModuleHandle(0),0,GetCommandLine(),0); app.InitInstance(); 
 F f; f.Create(0,L"f",WS_OVERLAPPEDWINDOW|WS_VISIBLE,CRect(50,40,750,540)); app.m_pMainWnd=&f; f.EnableDocking(CBRS_ALIGN_ANY);
 Bar b; b.Create(L"b",&f,CRect(0,0,100,120),TRUE,100,WS_CHILD|WS_VISIBLE|CBRS_LEFT|CBRS_FLOAT_MULTI); b.EnableDocking(CBRS_ALIGN_LEFT|CBRS_ALIGN_TOP);
 Bar b2; b2.Create(L"b2",&f,CRect(0,0,100,120),TRUE,101,WS_CHILD|WS_VISIBLE|CBRS_LEFT|CBRS_FLOAT_MULTI); b2.EnableDocking(CBRS_ALIGN_RIGHT);
 W w; w.CreateEx(0,L"STATIC",L"d",WS_POPUP,CRect(300,300,400,400),&f,0); 
 b.FloatPane(CRect(300,200,450,350)); CPaneFrameWnd*mf=b.GetParentMiniFrame(); printf("mini %d\n",mf!=0); Pump();
 M m; m.Create(&f,RUNTIME_CLASS(G),RUNTIME_CLASS(C)); m.dump();
 DO(m.OnPosChange());
 CWnd* ws[]={&w,&b2,mf,&f}; 
 for(auto p:ws){ printf("=== dock %s\n",p?p->GetRuntimeClass()->m_lpszClassName:"-"); DO(m.SetOuterRect(CRect(10,10,600,400))); DO(m.Start(p)); DO(m.OnPosChange()); DO(m.ShowCentralGroup());DO(m.MoveCentralGroup(CRect(100,100,400,400),1)); 
  DO(m.ShowPlaceAt(CRect(100,110,200,210)));DO(m.ShowPlaceAt(CRect(100,110,220,210)));
  for(int i=0;i<4;++i){CPoint c[]={CPoint(66+16+15,72+195),CPoint(56+600-16-15,72+10+195),CPoint(56+305,82+16+15),CPoint(56+305,72+400-31)};DO(m.OnMouseMove(c[i]));DO(m.ShowPlaceAt(CRect(100,110,200+i,210)));}
  DO(m.OnMouseMove(CPoint(250,215)));DO(m.ShowPlaceAt(CRect(100,110,200,210)));DO(m.ShowTabbedPlaceAt(CRect(100,110,300,310),20,40,15));DO(m.ShowPlaceAt(CRect(100,110,200,210)));DO(m.HidePlace()); DO(m.OnMouseMove(CPoint(1,1)));
  DO(m.OnMouseMove(CPoint(250,250)));DO(m.ShowPlaceAt(CRect(100,110,200,210)));
  CTabbedPane::m_bTabsAlwaysTop=TRUE; DO(m.ShowTabbedPlaceAt(CRect(100,110,300,310),20,40,15)); CTabbedPane::m_bTabsAlwaysTop=FALSE;
  DO(m.CauseCancelMode()); DO(m.Stop()); }
 puts("=== change align"); 
 CDockingManager::SetDockingMode(DT_SMART); m.Start(mf); b.EnableDocking(CBRS_ALIGN_ANY); DO(m.SetOuterRect(CRect(10,10,600,400))); b.ShowPane(FALSE,FALSE,FALSE); DO(m.SetOuterRect(CRect(10,10,600,400))); m.Stop(); DO(m.Start(mf)); 
 DO(m.MoveCentralGroup(CRect(100,100,400,400),1)); DO(m.OnPosChange());DO(m.MoveCentralGroup(CRect(100,100,500,500),1)); m.Destroy();
 puts("done"); TerminateProcess(GetCurrentProcess(),0);}
