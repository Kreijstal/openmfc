#include "tb1.cpp"
struct Ar{ CMemFile m; void dump(const char*n){ ULONGLONG len=m.GetLength(); m.SeekToBegin(); std::vector<BYTE> v((size_t)len); m.Read(v.data(),(UINT)len); printf("  %s %d:",n,(int)len); for(size_t i=0;i+3<len&&i<200;i+=4)printf(" %x",*(int*)(v.data()+i)); puts(""); m.SeekToBegin(); } };
inline void RecG(CPane&p){ auto&i=p.m_recentDockInfo; printf("   recent G ");PR("f",i.m_rectRecentFloatingRect);printf(" al%x sl%d mf%d\n",i.m_dwRecentAlignmentToFrame,::IsWindow(i.m_hRecentDefaultSlider),::IsWindow(i.m_hRecentMiniFrame)); RI("sl",i.m_recentSliderInfo);RI("mf",i.m_recentMiniFrameInfo);}
#define L3(t) Lay(f,{&a,&b,&c},t)
int wmain(){ Frame f; Init(f); LPn a,b,c,d; a.Make(&f,L"A",100);b.Make(&f,L"B",101);c.Make(&f,L"C",102);d.Make(&f,L"D",103); b.minW=31; c.minW=44; TG&g=*new TG;

 g.Create(L"grp",&f,CRect(10,10,210,190),TRUE,200,WS_CHILD|WS_VISIBLE|CBRS_LEFT|CBRS_FLOAT_MULTI); 
 #undef S
 #define S(x) do{printf("> %s\n",#x);Guard([&]{ x; });dep=0;Pump();}while(0)
 TG::on=false; a.SetControlBarStyle(0); printf("pane style0 float %d\n",a.CDockablePane::CanFloat()); a.SetControlBarStyle(AFX_DEFAULT_DOCKING_PANE_STYLE);
 g.AddTab(&a);g.AddTab(&b);g.AddTab(&c); g.DockToFrameWindow(CBRS_ALIGN_LEFT); g.m_pTabWnd->SetActiveTab(1); L3("start");
 S(g.SetAutoHideMode(TRUE,CBRS_ALIGN_LEFT,0,FALSE)); L3("hidden"); Rec(b); S(c.SetAutoHideMode(FALSE,CBRS_ALIGN_LEFT,0,FALSE)); L3("c back"); 
 S(g.SetAutoHideMode(TRUE,CBRS_ALIGN_LEFT,0,FALSE)); S(b.SetAutoHideMode(FALSE,CBRS_ALIGN_LEFT,0,FALSE)); L3("b back");
 S(a.ShowPane(FALSE,FALSE,FALSE)); L3("a hid"); S(g.SetAutoHideMode(TRUE,CBRS_ALIGN_LEFT,0,FALSE)); L3("hidden"); S(c.SetAutoHideMode(FALSE,CBRS_ALIGN_LEFT,0,FALSE)); L3("c back"); 
 S(a.ShowPane(TRUE,FALSE,FALSE)); L3("a shown"); S(g.SetAutoHideMode(TRUE,CBRS_ALIGN_LEFT,0,FALSE)); S(b.ShowPane(FALSE,FALSE,FALSE)); L3("b hide in ah"); S(a.SetAutoHideMode(FALSE,CBRS_ALIGN_LEFT,0,FALSE)); L3("a back");
 // two times single
 S(d.AttachToTabWnd(&a,DM_SHOW)); 
 S(a.ToggleAutoHide()); L3("toggle"); S(a.ToggleAutoHide()); L3("toggle back");
 puts("done"); TerminateProcess(GetCurrentProcess(),0); }
