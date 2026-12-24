#include "sdg.h"
int wmain(int c,wchar_t**v){ setvbuf(stdout,0,_IONBF,0); AfxWinInit(GetModuleHandle(0),0,GetCommandLine(),0); app.InitInstance(); 
 CFrameWnd f; f.Create(0,L"f",WS_OVERLAPPEDWINDOW|WS_VISIBLE,CRect(50,40,750,540)); app.m_pMainWnd=&f;
 for(int mode=0;mode<3;++mode){ printf("##### mode %d\n",mode);
  if(mode==1)CDockingManager::SetDockingMode(DT_SMART,AFX_SDT_VS2008); if(mode==2){CDockingManager::SetDockingMode(DT_SMART,AFX_SDT_VS2005);CMFCVisualManager::SetDefaultManager(RUNTIME_CLASS(CMFCVisualManagerVS2008));}
  { S s; s.d(); if(!mode){DO(s.Show());DO(s.Highlight());DO(s.AdjustPos(CRect(1,1,200,300)));DO(printf("%d\n",s.IsPtIn(CPoint(1,1))));DO(s.Destroy());} }
  for(int i=-1;i<10;++i){ if(mode&&(i<0||i>8))continue; S s; printf("--- side %d\n",i); DO(s.Create((P)i,&f)); if(i<0||i>3)continue; if(!mode){DO(s.AdjustPos(CRect(100,100,401,402)));DO(s.AdjustPos(CRect(100,100,120,110)));DO(s.Show());DO(s.Show(3));} DO(s.Highlight());DO(s.Highlight(5)); DO(s.Highlight(0)); if(i==0&&!mode){DO(s.Create((P)2,&f));DO(s.W().DestroyWindow());DO(s.Highlight());DO(s.Destroy());DO(s.Destroy());DO(s.Create((P)1,0));DO(s.Destroy());DO(s.Highlight());} }
 }
 TerminateProcess(GetCurrentProcess(),0);}
