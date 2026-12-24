#include "sdg.h"
struct GM:CSmartDockingGroupGuidesManager{ using CSmartDockingGroupGuidesManager::m_arMarkers; };
int wmain(){ setvbuf(stdout,0,_IONBF,0); AfxWinInit(GetModuleHandle(0),0,GetCommandLine(),0); app.InitInstance(); 
 CFrameWnd f; f.Create(0,L"f",WS_OVERLAPPEDWINDOW|WS_VISIBLE,CRect(50,40,750,540)); GM g; g.Create(&f); g.AdjustPos(CRect(100,100,401,402),0); for(int k=0;k<2;++k){ CRect r;g.GetWindowRect(r); printf("mid %d hidden %d",k,g.m_arMarkers[4].IsPtIn(r.CenterPoint())); g.Show(); printf(" shown %d",g.m_arMarkers[4].IsPtIn(r.CenterPoint())); g.Show(FALSE); g.AdjustPos(CRect(100,100,401,402),1);puts("");}
 printf("sizes %zu %zu %zu %zu\n",sizeof(CSmartDockingManager),sizeof(CSmartDockingStandaloneGuide),sizeof(CSmartDockingGroupGuide),sizeof(CSmartDockingGroupGuidesManager));
 TerminateProcess(GetCurrentProcess(),0);}
