#include "dk.h"
#define A(...) STEP(__VA_ARGS__); Lay(f,{&a,&b,&c},""); Rec(a);Rec(b);Rec(c)
int wmain(){ Frame f; Init(f); Pane a,b,c; Rec(a); a.Make(&f,L"A",100,CBRS_LEFT); b.Make(&f,L"B",101,CBRS_RIGHT); c.Make(&f,L"C",102,CBRS_LEFT);
 { CRecentDockSiteInfo x(&a),y(&b); a.m_recentDockInfo=x; }
 A(f.DockPane(&a);f.DockPane(&b));
 A(c.DockToWindow(&a,CBRS_ALIGN_BOTTOM));
 A(c.FloatPane(CRect(300,200,500,400)));
 A(c.DockToRecentPos());
 A(a.FloatPane(CRect(310,210,500,400)));
 A(a.DockToRecentPos());
 A(b.FloatPane(CRect(330,210,500,400)));
 A(b.DockToRecentPos());
 Pane*q=0; A(b.AttachToTabWnd(&a,DM_SHOW,TRUE,(CDockablePane**)&q));
 A(b.FloatPane(CRect(330,210,500,400)));
 A(b.DockToRecentPos());
 puts("done"); TerminateProcess(GetCurrentProcess(),0); }
