#include "dg.h"
#ifndef MODE
#define MODE DT_STANDARD
#endif
static bool on; static LRESULT CALLBACK GM(int c,WPARAM w,LPARAM l){ MSG*m=(MSG*)l; if(on&&w==PM_REMOVE&&((m->message>=WM_MOUSEFIRST&&m->message<=WM_MOUSELAST)||(m->message>=WM_NCMOUSEMOVE&&m->message<=WM_NCMBUTTONDBLCLK)||m->message==WM_TIMER)){ CWnd*x=CWnd::FromHandlePermanent(m->hwnd); CWnd*k=CWnd::GetCapture(); printf("   msg %x wp %x %s cap %s pt %d,%d\n",m->message,(int)m->wParam,x?x->GetRuntimeClass()->m_lpszClassName:"?",k?k->GetRuntimeClass()->m_lpszClassName:"-",m->pt.x,m->pt.y);} return CallNextHookEx(0,c,w,l);}
int wmain(){ SetWindowsHookEx(WH_GETMESSAGE,GM,0,GetCurrentThreadId()); Frame f; Init(f); f.GetDockingManager(); CDockingManager::SetDockingMode(MODE); Pane a,b,c; a.Make(&f,L"A",100);b.Make(&f,L"B",101);c.Make(&f,L"C",102); a.DockToFrameWindow(CBRS_ALIGN_LEFT); b.DockToFrameWindow(CBRS_ALIGN_RIGHT); c.DockToFrameWindow(CBRS_ALIGN_BOTTOM); Pump();
#define L(t) {Lay(f,{&a,&b,&c},t);Tops(f);}
 L("start"); printf("mode %x\n",a.GetDockingMode());

 auto dbl=[&](CWnd*w,const char*t){ CRect q;w->GetWindowRect(q); printf("##### dbl %s\n",t); SetCursorPos(q.left+30,q.top+10); Pump2(); SetDoubleClickTime(500);on=1; for(int i=0;i<2;++i){mouse_event(MOUSEEVENTF_LEFTDOWN,0,0,0,0);mouse_event(MOUSEEVENTF_LEFTUP,0,0,0,0);} Pump2(100); on=0; L(t); Rec(a); Sleep(600); ::SetForegroundWindow(f); Pump2(60); };
 for(int m:{DT_STANDARD,DT_STANDARD}){ CDockingManager::SetDockingMode((AFX_DOCK_TYPE)m); printf("mode %d\n",m);
 dbl(&a,"a floats"); if(CPaneFrameWnd*x=a.GetParentMiniFrame()) dbl(x,"a docks");
 b.AttachToTabWnd(&a,DM_SHOW); Pump2(); CDockablePane*g=(CDockablePane*)b.GetParentTabbedPane(); dbl(g,"group floats"); if(CPaneFrameWnd*x=g->GetParentMiniFrame()) dbl(x,"group docks"); ((CTabbedPane*)g)->DetachPane(&b); b.DockToFrameWindow(CBRS_ALIGN_RIGHT); f.RecalcLayout(); Pump2(); }
 puts("done"); TerminateProcess(GetCurrentProcess(),0); }
