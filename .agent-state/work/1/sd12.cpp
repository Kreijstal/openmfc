#include "sdg.h"
#include <afxvisualmanagerwindows.h>
int wmain(){ setvbuf(stdout,0,_IONBF,0); AfxWinInit(GetModuleHandle(0),0,GetCommandLine(),0); app.InitInstance(); 
 CFrameWnd f; f.Create(0,L"f",WS_OVERLAPPEDWINDOW|WS_VISIBLE,CRect(50,40,750,540)); 
 #define T printf("%d mode %d\n",__LINE__,CDockingManager::GetDockingMode())
 T; CDockingManager::SetDockingMode(DT_SMART,AFX_SDT_VS2005);T; CDockingManager::SetDockingMode(DT_IMMEDIATE);T; CDockingManager::SetDockingMode(DT_SMART,AFX_SDT_VS2005);T; CMFCVisualManager::SetDefaultManager(RUNTIME_CLASS(CMFCVisualManagerVS2008));T; {S s; s.Create((P)0,&f);printf("%d\n",s.W().GetStyle());s.d();} T; CMFCVisualManager::GetInstance();T; {S s; s.Create((P)0,&f);s.d();}
 CDockingManager::SetDockingMode(DT_SMART,AFX_SDT_VS2005);T;{S s; s.Create((P)0,&f);s.d();} CMFCVisualManager::SetDefaultManager(RUNTIME_CLASS(CMFCVisualManagerWindows));CMFCVisualManager::GetInstance();T;{S s; s.Create((P)0,&f);s.d();} CDockingManager::SetDockingMode(DT_SMART,AFX_SDT_VS2008);T;CMFCVisualManager::SetDefaultManager(RUNTIME_CLASS(CMFCVisualManager));CMFCVisualManager::GetInstance();T;{S s; s.Create((P)0,&f);s.d();}
 TerminateProcess(GetCurrentProcess(),0);}
