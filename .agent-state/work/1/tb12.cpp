#include "tb1.cpp"
struct Ar{ CMemFile m; void dump(const char*n){ ULONGLONG len=m.GetLength(); m.SeekToBegin(); std::vector<BYTE> v((size_t)len); m.Read(v.data(),(UINT)len); printf("  %s %d:",n,(int)len); for(size_t i=0;i+3<len&&i<200;i+=4)printf(" %x",*(int*)(v.data()+i)); puts(""); m.SeekToBegin(); } };
inline void RecG(CPane&p){ auto&i=p.m_recentDockInfo; printf("   recent G ");PR("f",i.m_rectRecentFloatingRect);printf(" al%x sl%d mf%d\n",i.m_dwRecentAlignmentToFrame,::IsWindow(i.m_hRecentDefaultSlider),::IsWindow(i.m_hRecentMiniFrame)); RI("sl",i.m_recentSliderInfo);RI("mf",i.m_recentMiniFrameInfo);}
#define L3(t) Lay(f,{&a,&b,&c},t)
int wmain(){ Frame f; Init(f); LPn a,b,c,d; a.Make(&f,L"A",100);b.Make(&f,L"B",101);c.Make(&f,L"C",102);d.Make(&f,L"D",103); b.minW=31; c.minW=44; TG&g=*new TG;

 #undef S
 #define S(x) do{printf("> %s\n",#x);Guard([&]{ x; });dep=0;Pump();}while(0)
 a.m_dwEnabledAlignment=0; for(DWORD al:{CBRS_ALIGN_LEFT,CBRS_ALIGN_TOP}) S(printf("0: %d\n",a.DockToFrameWindow(al))); a.m_dwEnabledAlignment=CBRS_ALIGN_LEFT; for(DWORD al:{CBRS_ALIGN_LEFT,CBRS_ALIGN_TOP}) S(printf("L: %d\n",a.DockToFrameWindow(al)));
 S(printf("w %d\n",a.DockToWindow(&b,CBRS_ALIGN_TOP))); S(b.DockToFrameWindow(CBRS_ALIGN_RIGHT)); S(printf("w %d\n",a.DockToWindow(&b,CBRS_ALIGN_TOP))); Lay(f,{&a,&b},"w");
 a.SetControlBarStyle(0); S(printf("s0 %d\n",a.DockToFrameWindow(CBRS_ALIGN_LEFT)));
 S(f.DockPane(&c)); c.m_dwEnabledAlignment=0; S(f.DockPane(&d)); Lay(f,{&a,&b,&c,&d},"dp");
 LPn r; r.Make(&f,L"R",120,CBRS_RIGHT); S(f.DockPane(&r)); LPn t; t.Make(&f,L"T",121,CBRS_TOP); S(f.DockPane(&t));LPn u; u.Make(&f,L"U",122,CBRS_BOTTOM); S(f.DockPane(&u,AFX_IDW_DOCKBAR_RIGHT));LPn v; v.Make(&f,L"V",123,CBRS_BOTTOM); S(f.DockPane(&v,0,CRect(0,0,70,60))); Lay(f,{&a,&b,&c,&d,&r,&t,&u,&v},"dp2");
 S(f.DockPane(&t)); S(f.DockPane(&u)); S(t.FloatPane(CRect(300,300,450,400),DM_SHOW,true)); S(f.DockPane(&t)); Lay(f,{&t,&u},"again");
 S(printf("lt %d\n",f.DockPaneLeftOf(&a,&b))); Lay(f,{&a,&b},"leftof");
 puts("done"); TerminateProcess(GetCurrentProcess(),0); }
