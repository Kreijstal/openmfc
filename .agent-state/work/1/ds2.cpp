#include "dg.h"
#ifndef MODE
#define MODE DT_SMART
#endif
int wmain(){ Frame f; Init(f); f.GetDockingManager(); CDockingManager::SetDockingMode(MODE); Pane a,b,c; a.Make(&f,L"A",100);b.Make(&f,L"B",101);c.Make(&f,L"C",102); a.DockToFrameWindow(CBRS_ALIGN_LEFT); b.DockToFrameWindow(CBRS_ALIGN_RIGHT); c.DockToFrameWindow(CBRS_ALIGN_BOTTOM); Pump();
#define L(t) {Lay(f,{&a,&b,&c},t);Tops(f);}
 L("start"); printf("mode %x\n",a.GetDockingMode());

 auto reset=[&]{ for(Pane*p:{&a,&b,&c}) if(p->GetParentTabbedPane()) p->GetParentTabbedPane()->DetachPane(p); b.DockToFrameWindow(CBRS_ALIGN_RIGHT); c.DockToFrameWindow(CBRS_ALIGN_BOTTOM); if(a.IsFloating())a.DockToFrameWindow(CBRS_ALIGN_LEFT); a.FloatPane(CRect(300,250,450,370),DM_SHOW,true); f.RecalcLayout(); Pump2(60); };
 auto start=[&](CPoint first){ CRect q;a.GetParentMiniFrame()->GetWindowRect(q); Down(CPoint(q.left+30,q.top+10)); MoveTo(CPoint(q.left+50,q.top+30)); MoveTo(Scr(f,first.x,first.y)); };
 auto TopR=[&]{ HWND h=GetTopWindow(0); for(;h;h=GetWindow(h,GW_HWNDNEXT)){ DWORD p;GetWindowThreadProcessId(h,&p); if(p!=GetCurrentProcessId()||!IsWindowVisible(h)||h==f.m_hWnd)continue; CWnd*w=CWnd::FromHandlePermanent(h); if(!w)continue; CRect r;GetWindowRect(h,r); char c[99];GetClassNameA(h,c,99); f.ScreenToClient(r); int cx=-1; CRgn g; g.CreateRectRgn(0,0,0,0); int k=GetWindowRgn(h,g); CRect gb(0,0,0,0); if(k>1)g.GetRgnBox(gb); BYTE al=0;DWORD fl=0;COLORREF cr=0; GetLayeredWindowAttributes(h,&cr,&al,&fl); printf("     %s",w->GetRuntimeClass()->m_lpszClassName);PR("",r); printf(" rgn%d",k);PR("",gb); if(k==3){ int n=g.GetRegionData(0,0); std::vector<BYTE> v(n); auto*d=(RGNDATA*)v.data(); g.GetRegionData(d,n); for(DWORD i=0;i<d->rdh.nCount;++i)PR(" ",((RECT*)d->Buffer)[i]); } printf(" ex%x al%d\n",GetWindowLong(h,GWL_EXSTYLE),al);} };
 struct T{const char*n;CPoint over,at;}; std::vector<T> ts;
 auto add=[&](const char*n,CPoint o,CPoint at){ts.push_back({n,o,at});};
 add("frame left",CPoint(317,219),CPoint(31,281)); add("frame right",CPoint(317,219),CPoint(756,281)); add("frame top",CPoint(317,219),CPoint(394,31)); add("frame bottom",CPoint(317,219),CPoint(394,530));
 CPoint vc(317,219),bc(713,281),cc(317,502); struct G{const char*n;CPoint d;} gs[]={{"L",{-29,0}},{"R",{29,0}},{"T",{0,-29}},{"B",{0,29}},{"M",{0,0}}};
 for(auto&g:gs)add(("view "+std::string(g.n)).c_str(),vc,vc+g.d); 
 static std::vector<std::string> names; ts.clear(); names.reserve(99);
 auto add2=[&](std::string n,CPoint o,CPoint at){names.push_back(n);ts.push_back({names.back().c_str(),o,at});};
 add2("frame left",vc,CPoint(31,281)); add2("frame right",vc,CPoint(756,281)); add2("frame top",vc,CPoint(394,31)); add2("frame bottom",vc,CPoint(394,530));
 for(auto&g:gs)add2(std::string("view ")+g.n,vc,vc+g.d); for(auto&g:gs)add2(std::string("b ")+g.n,bc,bc+g.d); for(auto&g:gs)add2(std::string("c ")+g.n,cc,cc+g.d);
 
#define DRAG(name,...) { printf("##### %s\n",name); reset(); __VA_ARGS__; }
 { reset(); CRect r; DRAG("tab on b", start(bc); TopR(); Up(); Lay(f,{&a,&b,&c},"t")); 
 b.SetWindowText(L"A much longer caption"); DRAG("tab on b long", start(bc); TopR(); Up()); 
 DRAG("tab on c", start(cc); TopR(); Up()); if(!c.IsTabbed())puts("no tab");
 // third pane on a group
 Pane d; d.Make(&f,L"D",110); d.FloatPane(CRect(400,300,550,420),DM_SHOW,true); Pump2(); { CRect q;d.GetParentMiniFrame()->GetWindowRect(q); Down(CPoint(q.left+30,q.top+10)); MoveTo(CPoint(q.left+50,q.top+30)); CRect gr=InF(f,*a.GetParentTabbedPane()); MoveTo(Scr(f,gr.CenterPoint().x,gr.CenterPoint().y)); puts("over group"); TopR(); MoveTo(Scr(f,gr.CenterPoint().x-29,gr.CenterPoint().y)); puts("left of group"); TopR(); 
 keybd_event(VK_CONTROL,0,0,0); Pump2(60); puts("ctrl"); TopR(); MoveTo(Scr(f,gr.CenterPoint().x-28,gr.CenterPoint().y)); puts("ctrl move"); TopR(); keybd_event(VK_CONTROL,0,KEYEVENTF_KEYUP,0); Pump2(60); puts("ctrl up"); TopR(); MoveTo(Scr(f,gr.CenterPoint().x-29,gr.CenterPoint().y)); puts("move"); TopR(); Up(); Lay(f,{&a,&b,&c,&d},"d"); TopR(); } 
 // a over floating d
 reset(); d.FloatPane(CRect(400,300,700,520),DM_SHOW,true); Pump2(); if(d.IsFloating()){ CRect q=InF(f,*d.GetParentMiniFrame()); start(q.CenterPoint()); puts("over floating"); TopR(); MoveTo(Scr(f,q.CenterPoint().x-29,q.CenterPoint().y)); puts("floating L"); TopR(); Up(); Lay(f,{&a,&d},"in floating"); }
 // escape
 reset(); start(CPoint(31,281)); TopR(); keybd_event(VK_ESCAPE,0,0,0); keybd_event(VK_ESCAPE,0,KEYEVENTF_KEYUP,0); Pump2(60); puts("escape"); TopR(); Lay(f,{&a},"escape"); Up(); TopR();
 // caption drop in smart mode: no guides
 }
 puts("done"); TerminateProcess(GetCurrentProcess(),0); }
