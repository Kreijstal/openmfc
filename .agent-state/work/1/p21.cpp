#define NOPOS
#include "h.h"
struct K:FP{ K(const char*s):FP(s){} using CPane::m_pDockSite; }; struct TB:Log<CMFCToolBar>{ TB():Log("tb"){} };
BEGIN
  Frame f; g_log=0; f.Make(); g_names[(CWnd*)&f]="frame"; CWnd plain; plain.CreateEx(0,L"STATIC",L"",WS_POPUP,CRect(100,100,400,300),NULL,0); g_names[&plain]="plain"; g_log=1;
  CRect r(0,0,100,24); DWORD st=WS_CHILD|CBRS_TOP; CWnd kid; kid.CreateEx(0,L"STATIC",L"",WS_CHILD,CRect(0,0,99,99),&f,5); g_names[&kid]="kid"; CWnd noncpp;
 CWnd dlg,dl2,pf; g_log=1;
  for(DWORD c:{0,1,2,4,8,16,32,9}) for(CWnd*p:{(CWnd*)&plain,(CWnd*)&kid}) { K a("a"); BOOL q=9; bool th=false; try{ q=a.Create(NULL,st,r,p,100,c);}catch(CException*e){th=true;e->Delete();} printf("c%lx %s -> %d throws %d hwnd %d site %s mgr %d\n",c,W(p).c_str(),q,th,a.m_hWnd!=0,W(a.GetDockSiteFrameWnd()).c_str(),f.m_dockManager.FindPaneByID(100,TRUE)!=0); if(a.m_hWnd) a.DestroyWindow(); }
  puts("end"); END; }
