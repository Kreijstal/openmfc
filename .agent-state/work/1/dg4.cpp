#include "dg.h"
#ifndef MODE
#define MODE DT_IMMEDIATE
#endif
HHOOK hk; HWND mf; LRESULT CALLBACK HP(int c,WPARAM w,LPARAM l){ auto*m=(CWPSTRUCT*)l; if(m->hwnd==mf||IsChild(mf,m->hwnd))printf("   s%s %x %x\n",m->hwnd==mf?"":"c",m->message,(int)m->wParam); return CallNextHookEx(hk,c,w,l);} LRESULT CALLBACK HG(int c,WPARAM w,LPARAM l){ auto*m=(MSG*)l; if(w)printf("   p%s %x %x\n",m->hwnd==mf?"":"o",m->message,(int)m->wParam); return CallNextHookEx(hk,c,w,l);} int wmain(){ Frame f; Init(f); f.GetDockingManager(); CDockingManager::SetDockingMode(MODE); Pane a,b,c; a.Make(&f,L"A",100);b.Make(&f,L"B",101);c.Make(&f,L"C",102); a.DockToFrameWindow(CBRS_ALIGN_LEFT); b.DockToFrameWindow(CBRS_ALIGN_RIGHT); c.DockToFrameWindow(CBRS_ALIGN_BOTTOM); Pump();
#define L(t) {Lay(f,{&a,&b,&c},t);Tops(f);}
 L("start"); printf("mode %x\n",a.GetDockingMode());
 auto grab=[&](Pane&p){ CRect r=p.GetParentMiniFrame()?({CRect q;p.GetParentMiniFrame()->GetWindowRect(q);q;}):({CRect q;p.GetWindowRect(q);q;}); CPoint s(r.left+30,r.top+10); Down(s); return s; };
 auto drag=[&](Pane&p,std::initializer_list<CPoint> way,const char*t){ printf("##### %s\n",t); CPoint s=grab(p); Tops(f); int n=0; for(CPoint q:way){ CPoint z=Scr(f,q.x,q.y); MoveTo(z); printf("  at %d,%d\n",q.x,q.y); L("move"); } Up(); L("dropped"); Rec(p); };
 { CRect q;a.GetWindowRect(q); mf=a; hk=SetWindowsHookEx(WH_CALLWNDPROC,HP,0,GetCurrentThreadId()); SetWindowsHookEx(WH_GETMESSAGE,HG,0,GetCurrentThreadId()); SetTimer(0,0,300,[](HWND,UINT,UINT_PTR,DWORD){ printf("timer cap %p\n",GetCapture()); }); Down(CPoint(q.left+30,q.top+10)); Tops(f); puts("down ok"); MoveTo(CPoint(q.left+32,q.top+12)); Tops(f); puts("mv ok"); MoveTo(CPoint(q.left+60,q.top+40)); Tops(f); puts("mv2 ok");MoveTo(CPoint(q.left+90,q.top+60)); Tops(f); Up(); Tops(f);}
 puts("done"); TerminateProcess(GetCurrentProcess(),0); }
