#include <afxautohidedocksite.h>
#include "tb1.cpp"
struct Ar{ CMemFile m; void dump(const char*n){ ULONGLONG len=m.GetLength(); m.SeekToBegin(); std::vector<BYTE> v((size_t)len); m.Read(v.data(),(UINT)len); printf("  %s %d:",n,(int)len); for(size_t i=0;i+3<len&&i<200;i+=4)printf(" %x",*(int*)(v.data()+i)); puts(""); m.SeekToBegin(); } };
inline void RecG(CPane&p){ auto&i=p.m_recentDockInfo; printf("   recent G ");PR("f",i.m_rectRecentFloatingRect);printf(" al%x sl%d mf%d\n",i.m_dwRecentAlignmentToFrame,::IsWindow(i.m_hRecentDefaultSlider),::IsWindow(i.m_hRecentMiniFrame)); RI("sl",i.m_recentSliderInfo);RI("mf",i.m_recentMiniFrameInfo);}
#define L3(t) Lay(f,{&a,&b,&c},t)
int wmain(){ Frame f; Init(f); Pane a,b,c,d; a.Make(&f,L"A",100);b.Make(&f,L"B",101);c.Make(&f,L"C",102);d.Make(&f,L"D",103); b.minW=31; c.minW=44; TG&g=*new TG;

 #undef S
 #define S(x) do{printf("> %s\n",#x);Guard([&]{ x; });dep=0;Pump();}while(0)
 TG::on=false;
 auto sites=[&](const char*t){ printf("-- %s\n",t); for(CWnd*w=f.GetWindow(GW_CHILD);w;w=w->GetWindow(GW_HWNDNEXT)){ CWnd*p=CWnd::FromHandlePermanent(*w); if(p&&p->IsKindOf(RUNTIME_CLASS(CAutoHideDockSite))){ auto*s=(CAutoHideDockSite*)p; if(!(s->GetStyle()&WS_VISIBLE))continue; printf("   site %x",s->GetCurrentAlignment());PR("",InF(f,*s)); for(CWnd*b=s->GetWindow(GW_CHILD);b;b=b->GetWindow(GW_HWNDNEXT)){PR(" bar",InF(f,*b));printf("%s",b->IsWindowVisible()?"":"h");} puts(""); } } Lay(f,{&a,&b,&c,&d},t); };
 auto run=[&]{
 S(d.DockToFrameWindow(CBRS_ALIGN_LEFT));S(c.DockToFrameWindow(CBRS_ALIGN_TOP));S(b.DockToFrameWindow(CBRS_ALIGN_RIGHT));S(a.DockToFrameWindow(CBRS_ALIGN_BOTTOM)); sites("docked");
 S(d.SetAutoHideMode(TRUE,CBRS_ALIGN_LEFT,0,FALSE)); sites("d left"); S(c.SetAutoHideMode(TRUE,CBRS_ALIGN_TOP,0,FALSE)); sites("c top"); S(b.SetAutoHideMode(TRUE,CBRS_ALIGN_RIGHT,0,FALSE)); sites("b right"); S(a.SetAutoHideMode(TRUE,CBRS_ALIGN_BOTTOM,0,FALSE)); sites("a bottom");
 S(d.Slide(TRUE,FALSE)); sites("d slide"); S(d.ShowPane(TRUE,FALSE,TRUE)); sites("d shown"); 
 S(f.SetWindowPos(0,0,0,700,500,SWP_NOZORDER|SWP_NOMOVE)); sites("size"); S(f.SetWindowPos(0,0,0,800,600,SWP_NOZORDER|SWP_NOMOVE));
 S(d.SetAutoHideMode(FALSE,CBRS_ALIGN_LEFT,0,FALSE)); sites("d back"); S(c.SetAutoHideMode(FALSE,CBRS_ALIGN_TOP,0,FALSE)); sites("c back"); S(b.SetAutoHideMode(FALSE,CBRS_ALIGN_RIGHT,0,FALSE)); sites("b back"); S(a.SetAutoHideMode(FALSE,CBRS_ALIGN_BOTTOM,0,FALSE)); sites("a back"); };
 run();
 puts("done"); TerminateProcess(GetCurrentProcess(),0); }
