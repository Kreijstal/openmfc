#include "ls.h"
BEGIN
  g_log=0; Frame f; f.Make(); Sites(f);
  FP a("a"),b("b"); a.Make(&f,100); b.Make(&f,101); a.EnableDocking(CBRS_ALIGN_ANY); b.EnableDocking(CBRS_ALIGN_ANY); f.DockPane(&a); f.ShowWindow(SW_SHOW); f.RecalcLayout(); Pump(); g_log=1; auto*T1=f.Site(0x2000),*B1=f.Site(0x8000);
  puts("## OBCP null"); T(a.OnBeforeChangeParent(NULL,FALSE)) a.Dump("x"); g_log=0; f.DockPane(&a); g_log=1; Pump();
  puts("## OBCP null delay"); T(a.OnBeforeChangeParent(NULL,TRUE)) a.Dump("x"); g_log=0; f.DockPane(&a); g_log=1; Pump();
  puts("## OBCP T"); T(a.OnBeforeChangeParent(T1,FALSE)) a.Dump("x"); g_log=0; f.DockPane(&a); g_log=1;Pump();
  puts("## OBCP B"); T(a.OnBeforeChangeParent(B1,FALSE)) a.Dump("x"); puts("## OACP"); T(a.OnAfterChangeParent(T1)) a.Dump("x"); g_log=0; f.DockPane(&a); g_log=1;Pump();
  puts("## RFM B"); T(a.RemoveFromMiniframe(B1,DM_MOUSE)) a.Dump("x"); g_log=0; f.DockPane(&a); g_log=1;Pump();
  puts("## RFM null"); T(a.RemoveFromMiniframe(NULL,DM_DBL_CLICK)) a.Dump("x"); g_log=0; f.DockPane(&a); g_log=1;Pump();
  puts("## PTD B"); T(a.PrepareToDock(B1,DM_MOUSE)) a.Dump("x"); g_log=0; f.DockPane(&a); g_log=1;Pump();
  puts("## undock"); T(a.UndockPane(TRUE)) a.Dump("x"); puts("## undock2"); T(a.UndockPane(FALSE)) a.Dump("x"); g_log=0; f.DockPane(&a); g_log=1;Pump();
  puts("## mba"); T(a.MoveByAlignment(CBRS_ALIGN_LEFT,30)) a.Dump("x"); puts("## asi"); T(a.AdjustSizeImmediate(TRUE)) a.Dump("x"); puts("## sds"); a.m_recentDockInfo.m_dwRecentAlignmentToFrame=0x2000; T(a.SetDockState(&f.m_dockManager)) a.Dump("x"); a.m_bRecentVisibleState=1;  T(a.SetDockState(&f.m_dockManager)) a.Dump("x");
  puts("## dock b mouse"); CRect r(0,0,0,0); a.GetWindowRect(r); T(b.DockPane(T1,NULL,DM_MOUSE)) b.Dump("x");
  puts("## float a"); T(a.FloatPane(CRect(300,300,400,350),DM_STANDARD,true)) a.Dump("x"); puts("## dbl"); T(a.DockPane(&a,NULL,DM_DBL_CLICK)) a.Dump("x"); 
  puts("## float a"); g_log=0; T(a.FloatPane(CRect(300,300,400,350),DM_STANDARD,true)) f.m_dockManager.DockPane(&b); g_log=1; puts("## OBCP floating"); T(a.OnBeforeChangeParent(T1,FALSE)) a.Dump("x"); T(a.OnAfterChangeParent(a.GetParentMiniFrame(TRUE))) a.Dump("x"); puts("## RFM floating"); CWnd*m=a.GetParentMiniFrame(TRUE); HWND mh=m->m_hWnd; T(a.RemoveFromMiniframe(T1,DM_MOUSE)) a.Dump("x"); printf("mini win %d closed %d\n",IsWindow(mh),a.m_hwndMiniFrameToBeClosed!=0); Pump(); printf("mini win %d closed %d\n",IsWindow(mh),a.m_hwndMiniFrameToBeClosed!=0); T(a.OnContinueMoving()) a.SendMessage(WM_LBUTTONUP); Pump(); printf("mini win %d closed %d drag %d\n",IsWindow(mh),a.m_hwndMiniFrameToBeClosed!=0,a.IsDragMode()); 
  g_log=0; a.FloatPane(CRect(300,300,400,350),DM_STANDARD,true); a.Dump("float2"); g_log=1; m=a.GetParentMiniFrame(TRUE); mh=m?m->m_hWnd:0; puts("## dockbymouse floating"); T(a.DockByMouse(T1)) a.Dump("x"); printf("mini win %d closed %d cap %s\n",IsWindow(mh),a.m_hwndMiniFrameToBeClosed!=0,WH(GetCapture()).c_str()); a.SendMessage(WM_LBUTTONUP);  Pump(); printf("mini win %d closed %d drag %d\n",IsWindow(mh),a.m_hwndMiniFrameToBeClosed!=0,a.IsDragMode()); 
  puts("## destroy floating"); b.FloatPane(CRect(300,300,400,350),DM_STANDARD,true); mh=::GetParent(b.m_hWnd); T(b.DestroyWindow()) b.Dump("x"); Pump(); printf("mini %d mgr %d\n",IsWindow(mh),f.m_dockManager.FindPaneByID(101,TRUE)!=0); puts("## destroy docked"); printf("mgr %d\n",f.m_dockManager.FindPaneByID(100,TRUE)!=0); T(a.DestroyWindow()) a.Dump("x"); printf("mgr %d\n",f.m_dockManager.FindPaneByID(100,TRUE)!=0);
  puts("end"); END; }
