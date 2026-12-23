#define NOPOS
#include "ls.h"
Frame*F; FP*A;
struct Mini : CPaneFrameWnd { DECLARE_DYNCREATE(Mini) };
IMPLEMENT_DYNCREATE(Mini,CPaneFrameWnd)
void S(const char*t){ Pump(); auto&d=A->m_dragFrameImpl; printf("   <%s> cap %s captured %d dbl %d drag %d chs %ld,%ld hot %ld,%ld started %d rdrag %s rexp %s imm %s\n",t,WH(GetCapture()).c_str(),A->m_bCaptured,A->m_bDblClick,A->IsDragMode(),A->m_ptClientHotSpot.x,A->m_ptClientHotSpot.y,d.m_ptHot.x,d.m_ptHot.y,d.m_bDragStarted,R(d.m_rectDrag).c_str(),R(d.m_rectExpectedDocked).c_str(),R(A->m_rectDragImmediate).c_str()); int l=g_log; CRect r; A->GetWindowRect(r); F->ScreenToClient(r); CPaneFrameWnd*m=A->GetParentMiniFrame(FALSE); CRect mr(0,0,0,0); if(m) m->GetWindowRect(mr); printf("   win %s mini %s row %s\n",R(r).c_str(),R(mr).c_str(),A->Row().c_str()); }
void Mouse(UINT m,int x,int y,WPARAM w,const char*t){ CPoint p(x,y); F->ClientToScreen(&p); SetCursorPos(p.x,p.y); HWND h=A->m_hWnd; if(GetCapture()) h=GetCapture(); CPoint q=p; ::ScreenToClient(h,&q); printf(" >> %s to %s\n",t,WH(h).c_str()); T(SendMessage(h,m,w,MAKELPARAM(q.x,q.y))) S(t); }
void Drag(int mode){ printf("######## mode %d\n",mode); int l=g_log; g_log=0; F->DockPane(A,AFX_IDW_DOCKBAR_TOP); A->SetDockingMode((AFX_DOCK_TYPE)mode); g_log=l; S("start"); CRect r; A->GetWindowRect(r); F->ScreenToClient(r); int x=r.left+4,y=r.top+10;
  Mouse(WM_LBUTTONDOWN,x,y,MK_LBUTTON,"down"); Mouse(WM_MOUSEMOVE,x,y,MK_LBUTTON,"move0"); Mouse(WM_MOUSEMOVE,x+30,y+1,MK_LBUTTON,"move in row"); Mouse(WM_MOUSEMOVE,x+40,y+40,MK_LBUTTON,"move 40"); Mouse(WM_MOUSEMOVE,x+200,y+200,MK_LBUTTON,"move out"); Mouse(WM_MOUSEMOVE,x+210,y+220,MK_LBUTTON,"move out2"); Mouse(WM_LBUTTONUP,x+210,y+220,0,"up"); }
BEGIN
  g_log=0; Frame f; F=&f; f.Make(); Sites(f); FP a("a"); A=&a; FP b("b");
  a.Make(&f,100,WS_CHILD|WS_VISIBLE|CBRS_TOP|CBRS_GRIPPER); b.Make(&f,101); a.EnableDocking(CBRS_ALIGN_ANY); b.EnableDocking(CBRS_ALIGN_ANY);
  f.DockPane(&b); f.DockPane(&a); f.ShowWindow(SW_SHOW); f.RecalcLayout(); g_log=1; 
#ifdef WHAT
  WHAT
#else
  Drag(1); Drag(2);
  puts("######## not dockable/floatable"); a.EnableDocking(0); Mouse(WM_LBUTTONDOWN,5,30,MK_LBUTTON,"down nodock"); Mouse(WM_LBUTTONUP,5,30,0,"up"); a.EnableDocking(CBRS_ALIGN_ANY); a.SetControlBarStyle(0);  Mouse(WM_LBUTTONDOWN,5,30,MK_LBUTTON,"down nofloat"); Mouse(WM_LBUTTONUP,5,30,0,"up"); a.SetControlBarStyle(9);
  a.m_bDisableMove=true;  Mouse(WM_LBUTTONDOWN,5,30,MK_LBUTTON,"down disabled"); Mouse(WM_LBUTTONUP,5,30,0,"up"); a.m_bDisableMove=false;
  puts("######## floating pane"); g_log=0; a.FloatPane(CRect(300,300,450,360),DM_STANDARD,true); g_log=1; for(int m:{1,2}){ a.SetDockingMode((AFX_DOCK_TYPE)m); Mouse(WM_LBUTTONDOWN,280,280,MK_LBUTTON,"down fl"); Mouse(WM_MOUSEMOVE,290,295,MK_LBUTTON,"move fl"); Mouse(WM_LBUTTONUP,290,295,0,"up fl"); }
  puts("######## esc"); g_log=0; F->DockPane(A,AFX_IDW_DOCKBAR_TOP); g_log=1; for(int m:{1,2}) for(UINT u:{(UINT)WM_CHAR,(UINT)WM_CANCELMODE,(UINT)WM_CAPTURECHANGED}) { a.SetDockingMode((AFX_DOCK_TYPE)m); Mouse(WM_LBUTTONDOWN,5,30,MK_LBUTTON,"down"); Mouse(WM_MOUSEMOVE,60,60,MK_LBUTTON,"move"); printf("   send %x\n",u); if(u==WM_CAPTURECHANGED) ReleaseCapture(); else a.SendMessage(u,27,1); S("sent"); Mouse(WM_LBUTTONUP,60,60,0,"up"); }
  puts("######## dblclk"); for(int m:{1,2}) { a.SetDockingMode((AFX_DOCK_TYPE)m); g_log=0; F->DockPane(A,AFX_IDW_DOCKBAR_TOP); g_log=1; Mouse(WM_LBUTTONDBLCLK,5,30,MK_LBUTTON,"dbl"); Mouse(WM_LBUTTONUP,5,30,0,"up"); Mouse(WM_LBUTTONDBLCLK,280,280,MK_LBUTTON,"dbl fl"); Mouse(WM_LBUTTONUP,280,280,0,"up fl"); }
#endif
  puts("end"); END; }
