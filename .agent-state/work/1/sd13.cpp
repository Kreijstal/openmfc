#include "sdg.h"
#include <afxvisualmanageroffice2003.h>
#include <afxvisualmanagerofficexp.h>
#include <afxvisualmanagerwindows.h>
int wmain(){ setvbuf(stdout,0,_IONBF,0); AfxWinInit(GetModuleHandle(0),0,GetCommandLine(),0); app.InitInstance(); 
 CRuntimeClass*rc[]={RUNTIME_CLASS(CMFCVisualManager),RUNTIME_CLASS(CMFCVisualManagerVS2005),RUNTIME_CLASS(CMFCVisualManagerOfficeXP),RUNTIME_CLASS(CMFCVisualManagerOffice2003),RUNTIME_CLASS(CMFCVisualManagerWindows),RUNTIME_CLASS(CMFCVisualManagerVS2005),RUNTIME_CLASS(CMFCVisualManagerVS2008),RUNTIME_CLASS(CMFCVisualManagerOffice2007),RUNTIME_CLASS(CMFCVisualManagerWindows7)};
 for(int k=0;k<2;++k)for(auto r:rc){ if(k)CDockingManager::SetDockingMode(DT_IMMEDIATE); CMFCVisualManager::SetDefaultManager(r); int a=CDockingManager::GetDockingMode(); auto*p=CMFCVisualManager::GetInstance(); printf("%d %s set %d inst %d\n",k,r->m_lpszClassName,a,CDockingManager::GetDockingMode()); }
 TerminateProcess(GetCurrentProcess(),0);}
