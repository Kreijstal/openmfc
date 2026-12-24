#define MODE DT_IMMEDIATE
#include "dg.h"
#ifndef MODE
#define MODE DT_STANDARD
#endif
int wmain(){ Frame f; Init(f); f.GetDockingManager(); CDockingManager::SetDockingMode(MODE); Pane a,b,c; a.Make(&f,L"A",100);b.Make(&f,L"B",101);c.Make(&f,L"C",102); a.DockToFrameWindow(CBRS_ALIGN_LEFT); b.DockToFrameWindow(CBRS_ALIGN_RIGHT); c.DockToFrameWindow(CBRS_ALIGN_BOTTOM); Pump();
#define L(t) {Lay(f,{&a,&b,&c},t);Tops(f);}
 L("start"); printf("mode %x\n",a.GetDockingMode());
 auto grab=[&](Pane&p){ CRect r=p.GetParentMiniFrame()?({CRect q;p.GetParentMiniFrame()->GetWindowRect(q);q;}):({CRect q;p.GetWindowRect(q);q;}); CPoint s(r.left+30,r.top+10); Down(s); return s; };
 auto drag=[&](Pane&p,std::initializer_list<CPoint> way,const char*t){ printf("##### %s\n",t); CPoint s=grab(p); Tops(f); int n=0; for(CPoint q:way){ CPoint z=Scr(f,q.x,q.y); MoveTo(z); printf("  at %d,%d\n",q.x,q.y); L("move"); } Up(); L("dropped"); Rec(p); };
 drag(a,{CPoint(60,40),CPoint(400,200),CPoint(420,220)},"a float in the middle");
 drag(a,{CPoint(300,100),CPoint(3,300)},"a to left edge");
 drag(a,{CPoint(300,100),CPoint(400,3)},"a to top edge");
 drag(a,{CPoint(300,200),CPoint(700,100)},"a over b");
 puts("done"); TerminateProcess(GetCurrentProcess(),0); }
