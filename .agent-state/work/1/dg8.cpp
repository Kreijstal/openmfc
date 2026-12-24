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
 auto hold=[&](int ms){ Pump2(ms); printf("  held %d\n",ms); L("held"); };
 auto drag2=[&](Pane&p,std::initializer_list<CPoint> way,const char*t,int ms){ printf("##### %s\n",t); grab(p); for(CPoint q:way) MoveTo(Scr(f,q.x,q.y)); L("arrived"); hold(ms); CPoint z; GetCursorPos(&z); MoveTo(z+CPoint(3,3)); hold(200); Up(); L("dropped"); Rec(p); };
 puts("timeouts");
 drag2(a,{CPoint(60,40),CPoint(400,200)},"tear off",100); 
 for(CPoint q:{CPoint(400,3),CPoint(100,3),CPoint(3,60),CPoint(3,410),CPoint(500,3)}){ grab(a); {CPoint h=a.m_ptClientHotSpot;printf("hot0 %d %d\n",h.x,h.y);} MoveTo(Scr(f,300,100)); MoveTo(Scr(f,q.x,q.y)); hold(1300); printf("## dock %d %d\n",q.x,q.y); {CPoint h=a.m_ptClientHotSpot;CRect w;a.GetWindowRect(w);printf("hot %d %d win %d %d drag\n",h.x,h.y,w.left,w.top);} MoveTo(Scr(f,q.x+8,q.y+8)); {CPoint h=a.m_ptClientHotSpot;printf("hot2 %d %d\n",h.x,h.y);} L("cont"); Up(); L("up"); }
 puts("done"); TerminateProcess(GetCurrentProcess(),0); }
