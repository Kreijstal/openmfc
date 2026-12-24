#include "tb1.cpp"
struct Ar{ CMemFile m; void dump(const char*n){ ULONGLONG len=m.GetLength(); m.SeekToBegin(); std::vector<BYTE> v((size_t)len); m.Read(v.data(),(UINT)len); printf("  %s %d:",n,(int)len); for(size_t i=0;i+3<len&&i<200;i+=4)printf(" %x",*(int*)(v.data()+i)); puts(""); m.SeekToBegin(); } };
inline void RecG(CPane&p){ auto&i=p.m_recentDockInfo; printf("   recent G ");PR("f",i.m_rectRecentFloatingRect);printf(" al%x sl%d mf%d\n",i.m_dwRecentAlignmentToFrame,::IsWindow(i.m_hRecentDefaultSlider),::IsWindow(i.m_hRecentMiniFrame)); RI("sl",i.m_recentSliderInfo);RI("mf",i.m_recentMiniFrameInfo);}
#define L3(t) Lay(f,{&a,&b,&c},t)
int wmain(){ Frame f; Init(f); LPn a,b,c,d; a.Make(&f,L"A",100);b.Make(&f,L"B",101);c.Make(&f,L"C",102);d.Make(&f,L"D",103); b.minW=31; c.minW=44; TG&g=*new TG;

 #undef S
 #define S(x) do{printf("> %s\n",#x);Guard([&]{ x; });dep=0;Pump();}while(0)
 #define LA(t) Lay(f,{&a,&b,&c,&d},t)
 for(int m=0;m<4;++m) S(printf("=%d\n",a.Dock(0,0,(AFX_DOCK_METHOD)m))); LA("never");
 S(a.FloatPane(CRect(200,200,350,300),DM_SHOW,true)); LA("flt"); for(int m=0;m<4;++m){ S(printf("=%d\n",a.Dock(0,0,(AFX_DOCK_METHOD)m))); LA("back");} Rec(a);
 S(b.DockToFrameWindow(CBRS_ALIGN_RIGHT)); S(printf("=%d\n",b.Dock(0,0,DM_SHOW))); S(printf("=%d\n",a.Dock(&b,0,DM_SHOW))); LA("a to b"); 
 S(b.FloatPane(CRect(200,200,350,300),DM_SHOW,true)); S(printf("=%d\n",b.FloatPane(CRect(220,200,350,300),DM_SHOW,true))); S(printf("=%d\n",b.Dock(0,0,DM_UNKNOWN))); LA("b un"); S(printf("=%d\n",b.Dock(&a,0,DM_SHOW))); LA("b to a"); S(b.FloatPane(CRect(200,200,350,300),DM_SHOW,true)); S(printf("=%d\n",b.Dock(0,CRect(0,0,100,50),DM_SHOW))); LA("b rect");
 puts("== group"); g.Create(L"grp",&f,CRect(10,10,210,190),TRUE,200,WS_CHILD|WS_VISIBLE|CBRS_LEFT|CBRS_FLOAT_MULTI); g.EnableDocking(CBRS_ALIGN_ANY); g.SetAutoDestroy(TRUE); TG::on=true; printf("hide1 %d\n",g.IsHideSingleTab());
 S(g.AddTab(&c)); S(g.AddTab(&d)); for(int m=0;m<4;++m) S(printf("=%d\n",g.Dock(0,0,(AFX_DOCK_METHOD)m))); LA("gnever"); S(printf("=%d\n",g.Dock(&a,0,DM_SHOW))); LA("ga"); S(printf("=%d\n",g.Dock(0,CRect(0,0,100,50),DM_SHOW))); LA("grect");
 S(g.FloatPane(CRect(200,200,350,300),DM_SHOW,true)); for(int m=0;m<4;++m){ S(printf("=%d\n",g.Dock(0,0,(AFX_DOCK_METHOD)m))); LA("back");}
 { CRect x(0,0,0,0),y(0,0,0,0); g.GetTabArea(x,y); printf("chk %d\n",g.CheckTabbedBarAlignment()); }
 puts("done"); TerminateProcess(GetCurrentProcess(),0); }
