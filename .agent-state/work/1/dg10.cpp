#include "dg.h"
#include "tb1.cpp"
struct Ar{ CMemFile m; void dump(const char*n){ ULONGLONG len=m.GetLength(); m.SeekToBegin(); std::vector<BYTE> v((size_t)len); m.Read(v.data(),(UINT)len); printf("  %s %d:",n,(int)len); for(size_t i=0;i+3<len&&i<200;i+=4)printf(" %x",*(int*)(v.data()+i)); puts(""); m.SeekToBegin(); } };
inline void RecG(CPane&p){ auto&i=p.m_recentDockInfo; printf("   recent G ");PR("f",i.m_rectRecentFloatingRect);printf(" al%x sl%d mf%d\n",i.m_dwRecentAlignmentToFrame,::IsWindow(i.m_hRecentDefaultSlider),::IsWindow(i.m_hRecentMiniFrame)); RI("sl",i.m_recentSliderInfo);RI("mf",i.m_recentMiniFrameInfo);}
#define L3(t) Lay(f,{&a,&b,&c},t)
int wmain(){ Frame f; Init(f); LPn a,b,c,d; a.Make(&f,L"A",100);b.Make(&f,L"B",101);c.Make(&f,L"C",102);d.Make(&f,L"D",103); b.minW=31; c.minW=44; TG&g=*new TG;

 g.Create(L"grp",&f,CRect(10,10,210,190),TRUE,200,WS_CHILD|WS_VISIBLE|CBRS_LEFT|CBRS_FLOAT_MULTI); TG::on=false;
 g.AddTab(&a);g.AddTab(&b);g.AddTab(&c); g.DockToFrameWindow(CBRS_ALIGN_LEFT); Pump2(); TG::on=true;
 for(int m:{DT_STANDARD,DT_IMMEDIATE}) for(int n:{3,2}){ CDockingManager::SetDockingMode((AFX_DOCK_TYPE)m); printf("##### mode %d n%d\n",m,n); L3("st");
  CMFCTabCtrl*t=g.GetTabWnd(); CRect r; t->GetTabRect(1,r); t->ClientToScreen(r); f.ScreenToClient(r); CPoint q=r.CenterPoint(); puts("> down"); Down(Scr(f,q.x,q.y)); puts("> out"); MoveTo(Scr(f,q.x+20,q.y+20)); L3("out"); Tops(f); puts("> move"); MoveTo(Scr(f,350,250)); Tops(f); puts("> up"); Up(); L3("up"); Tops(f); 
  if(n==2){ TG::on=false; for(LPn*p:{&a,&b,&c}) if(p->GetParentTabbedPane()!=&g) g.AddTab(p); g.DockToFrameWindow(CBRS_ALIGN_LEFT); g.ShowWindow(SW_SHOW); f.RecalcLayout(); Pump2(); TG::on=true; } }
 puts("done"); TerminateProcess(GetCurrentProcess(),0); }
