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
  puts("######## dockable"); struct DP:Log<CDockablePane>{DP():Log("d"){} using CPane::m_dragFrameImpl; void OnUpdateCmdUI(CFrameWnd*,BOOL) override{} } d; g_log=0; d.Create(L"Dock",&f,CRect(0,0,200,200),TRUE,103,WS_CHILD|WS_VISIBLE|CBRS_LEFT|CBRS_FLOAT_MULTI,AFX_CBRS_REGULAR_TABS,AFX_CBRS_FLOAT|AFX_CBRS_CLOSE|AFX_CBRS_RESIZE); d.EnableDocking(CBRS_ALIGN_ANY); f.DockPane(&d); Pump(); g_log=1;
  for(int m:{2,1}){ A=(FP*)(CPane*)&d; d.SetDockingMode((AFX_DOCK_TYPE)m); CRect r; d.GetWindowRect(r); f.ScreenToClient(r); auto X=[&](UINT u,int x,int y,const char*t){ CPoint p(x,y); f.ClientToScreen(&p); SetCursorPos(p.x,p.y); HWND h=GetCapture()?GetCapture():d.m_hWnd; CPoint q=p; ::ScreenToClient(h,&q); printf(" >> %s %s\n",t,WH(h).c_str()); T(SendMessage(h,u,u==WM_LBUTTONUP?0:MK_LBUTTON,MAKELPARAM(q.x,q.y))) Pump(); d.Dump(t); }; X(WM_LBUTTONDOWN,r.left+10,r.top+30,"down"); X(WM_MOUSEMOVE,r.left+60,r.top+80,"move"); X(WM_MOUSEMOVE,r.left+300,r.top+180,"move2"); X(WM_LBUTTONUP,r.left+300,r.top+180,"up"); }
  puts("end"); END; }
