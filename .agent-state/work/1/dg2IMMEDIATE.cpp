#define MODE DT_IMMEDIATE
#include "dg.h"
#ifndef MODE
#define MODE DT_STANDARD
#endif
int wmain(){ Frame f; Init(f); f.GetDockingManager(); CDockingManager::SetDockingMode(MODE); Pane a,b,c; a.Make(&f,L"A",100);b.Make(&f,L"B",101);c.Make(&f,L"C",102); a.DockToFrameWindow(CBRS_ALIGN_LEFT); b.DockToFrameWindow(CBRS_ALIGN_RIGHT); c.DockToFrameWindow(CBRS_ALIGN_BOTTOM); Pump();
#define L(t) {Lay(f,{&a,&b,&c},t);Tops(f);}
 L("start"); printf("mode %x\n",a.GetDockingMode());
 int gx=30; auto grab=[&](Pane&p){ CRect r=p.GetParentMiniFrame()?({CRect q;p.GetParentMiniFrame()->GetWindowRect(q);q;}):({CRect q;p.GetWindowRect(q);q;}); CPoint s(r.left+gx,r.top+10); Down(s); return s; };
 auto drag=[&](Pane&p,std::initializer_list<CPoint> way,const char*t){ printf("##### %s\n",t); CPoint s=grab(p); Tops(f); int n=0; for(CPoint q:way){ CPoint z=Scr(f,q.x,q.y); MoveTo(z); printf("  at %d,%d\n",q.x,q.y); L("move"); } Up(); L("dropped"); Rec(p); };
 gx=400; drag(c,{CPoint(300,300),CPoint(300,200)},"c wide, float"); gx=30; drag(c,{CPoint(300,300),CPoint(300,558)},"c to bottom edge"); gx=200; f.RecalcLayout(); drag(c,{CPoint(300,300),CPoint(300,200)},"c mid, float"); drag(c,{CPoint(300,300),CPoint(75,300)},"c over a middle"); if(c.IsTabbed()){puts("tab");} 
 gx=30; drag(b,{CPoint(300,100),CPoint(320,100)},"b float"); drag(b,{CPoint(300,100),CPoint(75,8)},"b on caption of a"); if(CBaseTabbedPane*g=b.GetParentTabbedPane())Show1(f,g); drag(c,{CPoint(300,100),CPoint(145,300)},"c on right edge of a"); drag(c,{CPoint(300,100),CPoint(75,20)},"c top");
 puts("done"); TerminateProcess(GetCurrentProcess(),0); }
