#include "sdlog.h"
int wmain(){ setvbuf(stdout,0,_IONBF,0); AfxWinInit(GetModuleHandle(0),0,GetCommandLine(),0);
 CFrameWnd f; f.Create(0,L"f",WS_OVERLAPPEDWINDOW|WS_VISIBLE,CRect(50,40,750,540)); app.m_pMainWnd=&f; CWnd d; d.CreateEx(0,L"STATIC",L"d",WS_POPUP,CRect(300,300,400,400),&f,0); Pump();
 {M m; m.dump(); 
  DO(m.OnMouseMove(CPoint(5,5))); DO(m.Show()); DO(m.Start(&d)); DO(m.HidePlace()); DO(m.ShowPlaceAt(CRect(1,2,3,4))); DO(m.Stop()); DO(m.Destroy());DO(m.SetOuterRect(CRect(1,2,3,4)));DO(m.OnPosChange());DO(m.CauseCancelMode());DO(m.ShowCentralGroup());DO(m.MoveCentralGroup(CRect(1,1,2,2)));
  DO(m.Create(&f,RUNTIME_CLASS(G),RUNTIME_CLASS(C)));
  for(auto p:m.m_arMarkers)printf("%s ",p?p->GetRuntimeClass()->m_lpszClassName:"-");puts("");
  DO(m.Create(&f,RUNTIME_CLASS(G),RUNTIME_CLASS(C)));
  DO(m.Show()); DO(m.OnMouseMove(CPoint(5,5)));
  DO(m.SetOuterRect(CRect(60,70,740,530)));
  DO(m.ShowCentralGroup()); DO(m.MoveCentralGroup(CRect(100,100,400,400)));
  DO(m.Start(&d)); DO(m.Start(&d)); DO(m.OnMouseMove(CPoint(5,5)));
  for(CPoint p:{CPoint(90,300),CPoint(400,90),CPoint(400,510),CPoint(715,300),CPoint(400,300)})DO(m.OnMouseMove(p));
  DO(m.ShowCentralGroup());DO(m.MoveCentralGroup(CRect(100,100,400,400)));
  for(CPoint p:{CPoint(250,250),CPoint(215,250),CPoint(285,250),CPoint(250,215),CPoint(250,285),CPoint(250,285)})DO(m.OnMouseMove(p));
  DO(m.MoveCentralGroup(CRect(100,100,500,500),1));
  for(CPoint p:{CPoint(300,300),CPoint(265,300)})DO(m.OnMouseMove(p));
  DO(m.MoveCentralGroup(CRect(100,100,500,500),1,CBRS_ALIGN_LEFT|CBRS_ALIGN_TOP));
  DO(m.MoveCentralGroup(CRect(100,100,500,500),0,0));
  DO(m.MoveCentralGroup(CRect(100,100,500,500),-1));
  DO(m.ShowCentralGroup(FALSE));DO(m.ShowCentralGroup(FALSE));DO(m.OnMouseMove(CPoint(300,300)));DO(m.ShowCentralGroup(TRUE,CBRS_ALIGN_TOP));DO(m.ShowCentralGroup(TRUE,CBRS_ALIGN_TOP));DO(m.ShowCentralGroup(TRUE));
  DO(m.ShowPlaceAt(CRect(100,110,200,210)));DO(m.ShowPlaceAt(CRect(100,110,200,210)));DO(m.ShowTabbedPlaceAt(CRect(100,110,300,310),20,40,15));DO(m.HidePlace());DO(m.HidePlace());DO(m.ShowPlaceAt(CRect(100,110,200,210)));
  DO(m.OnPosChange()); f.MoveWindow(60,60,600,400);DO(m.OnPosChange());
  DO(m.SetOuterRect(CRect(60,70,540,430)));DO(m.SetOuterRect(CRect(60,70,540,430)));
  DO(m.Show(FALSE));DO(m.OnMouseMove(CPoint(90,300)));DO(m.Show(FALSE));DO(m.Show());DO(m.Show(2));DO(m.CauseCancelMode());
  DO(m.OnMouseMove(CPoint(90,250)));
  DO(m.Stop());DO(m.Stop());DO(m.Show());DO(m.ShowCentralGroup());DO(m.ShowPlaceAt(CRect(100,110,200,210)));DO(m.OnMouseMove(CPoint(90,250)));DO(m.Start(0));DO(m.Destroy());DO(m.Destroy());
  DO(m.Create(&f,RUNTIME_CLASS(G),0));DO(m.Start(&d));puts("dtor");
 }
 {M m;puts("bad classes");try{DO(m.Create(&f,RUNTIME_CLASS(CWnd),RUNTIME_CLASS(C)));}catch(CException*e){printf("exc %s\n",e->GetRuntimeClass()->m_lpszClassName);}m.dump();
  try{DO(m.Create(&f,RUNTIME_CLASS(G),RUNTIME_CLASS(CWnd)));}catch(CException*e){printf("exc %s\n",e->GetRuntimeClass()->m_lpszClassName);}m.dump();}
 puts("done"); TerminateProcess(GetCurrentProcess(),0);}
