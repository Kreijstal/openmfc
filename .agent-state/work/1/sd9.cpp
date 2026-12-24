#include "sdg.h"
#include <afxvisualmanageroffice2003.h>
#include <afxvisualmanagerofficexp.h>
#include <afxvisualmanagerwindows.h>
int wmain(int c,wchar_t**v){ setvbuf(stdout,0,_IONBF,0); AfxWinInit(GetModuleHandle(0),0,GetCommandLine(),0); app.InitInstance(); 
 CFrameWnd f; f.Create(0,L"f",WS_OVERLAPPEDWINDOW|WS_VISIBLE,CRect(50,40,750,540)); app.m_pMainWnd=&f;
 CRuntimeClass*rc[]={RUNTIME_CLASS(CMFCVisualManager),RUNTIME_CLASS(CMFCVisualManagerOfficeXP),RUNTIME_CLASS(CMFCVisualManagerOffice2003),RUNTIME_CLASS(CMFCVisualManagerWindows),RUNTIME_CLASS(CMFCVisualManagerVS2005),RUNTIME_CLASS(CMFCVisualManagerVS2008),RUNTIME_CLASS(CMFCVisualManagerOffice2007),RUNTIME_CLASS(CMFCVisualManagerWindows7)};
 for(auto r:rc){ CMFCVisualManager::SetDefaultManager(r); COLORREF b=0,d=0; struct V:CMFCVisualManager{using CMFCVisualManager::GetSmartDockingHighlightToneColor;}; auto*p=(V*)CMFCVisualManager::GetInstance(); printf("%s tone %06x theme %d\n",p->GetRuntimeClass()->m_lpszClassName,p->GetSmartDockingHighlightToneColor(),p->GetSmartDockingTheme()); S s; s.Create((P)0,&f); s.d(); }
 TerminateProcess(GetCurrentProcess(),0);}
