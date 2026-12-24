#include "sdlog.h"
struct F:CFrameWndEx{using CFrameWndEx::m_dockManager;};
#undef DO
#define DO(x) do{printf("> %s\n",#x);Guard([&]{x;});depth=0;m.dump();}while(0)
int wmain(){ setvbuf(stdout,0,_IONBF,0); AfxWinInit(GetModuleHandle(0),0,GetCommandLine(),0); app.InitInstance(); 
 F f; f.Create(0,L"f",WS_OVERLAPPEDWINDOW|WS_VISIBLE,CRect(50,40,750,540)); app.m_pMainWnd=&f; f.EnableDocking(CBRS_ALIGN_ANY);
 CDockablePane b; b.Create(L"b",&f,CRect(0,0,100,120),TRUE,100,WS_CHILD|WS_VISIBLE|CBRS_LEFT|CBRS_FLOAT_MULTI); b.EnableDocking(CBRS_ALIGN_LEFT|CBRS_ALIGN_TOP); b.FloatPane(CRect(300,200,450,350)); CPaneFrameWnd*mf=b.GetParentMiniFrame();
 CMFCToolBar t; t.Create(&f,WS_CHILD|WS_VISIBLE|CBRS_TOP|CBRS_FLOATING,102); t.EnableDocking(CBRS_ALIGN_LEFT); t.InsertSeparator(); t.FloatPane(CRect(400,400,500,450)); CPaneFrameWnd*tf=t.GetParentMiniFrame(); printf("tf %s\n",tf?tf->GetRuntimeClass()->m_lpszClassName:"-");
 M m; m.Create(&f,RUNTIME_CLASS(G),RUNTIME_CLASS(C)); m.SetOuterRect(CRect(10,10,600,400));
 DO(m.ShowTabbedPlaceAt(CRect(100,110,300,310),20,40,15)); DO(m.HidePlace());
 if(tf){DO(m.Start(tf));DO(m.Stop());}
 puts("=== left+top"); DO(m.Start(mf)); DO(m.OnMouseMove(CPoint(97,270)));DO(m.OnMouseMove(CPoint(112,291)));DO(m.OnMouseMove(CPoint(113,291)));DO(m.OnMouseMove(CPoint(82,263)));DO(m.OnMouseMove(CPoint(620,270)));DO(m.OnMouseMove(CPoint(97,270)));DO(m.ShowPlaceAt(CRect(100,110,200,210)));
 DO(m.Show(FALSE));DO(m.SetOuterRect(CRect(10,10,500,400)));DO(m.ShowCentralGroup());DO(m.MoveCentralGroup(CRect(100,100,400,400),1));DO(m.OnMouseMove(CPoint(250,250)));DO(m.ShowPlaceAt(CRect(100,110,200,210)));DO(m.ShowTabbedPlaceAt(CRect(100,110,300,310),20,40,15));DO(m.HidePlace());DO(m.Show(TRUE));DO(m.OnMouseMove(CPoint(250,250)));DO(m.MoveCentralGroup(CRect(100,100,500,400),1));DO(m.OnMouseMove(CPoint(97,270)));DO(m.MoveCentralGroup(CRect(100,100,600,400),1));DO(m.SetOuterRect(CRect(10,10,600,400)));DO(m.OnPosChange());
 DO(m.OnMouseMove(CPoint(87,300)));DO(m.Stop());DO(m.Start(mf)); DO(m.OnMouseMove(CPoint(97,270)));b.DestroyWindow();DO(m.CauseCancelMode());DO(m.OnMouseMove(CPoint(97,270)));f.DestroyWindow();m.dump();DO(m.OnMouseMove(CPoint(97,270)));DO(m.SetOuterRect(CRect(10,10,600,400)));DO(m.OnPosChange());DO(m.Destroy());
 DO(m.Create(0,RUNTIME_CLASS(G),RUNTIME_CLASS(C))); m.Destroy();
 puts("done"); TerminateProcess(GetCurrentProcess(),0);}
