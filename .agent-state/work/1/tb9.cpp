#include "tb1.cpp"
struct Ar{ CMemFile m; void dump(const char*n){ ULONGLONG len=m.GetLength(); m.SeekToBegin(); std::vector<BYTE> v((size_t)len); m.Read(v.data(),(UINT)len); printf("  %s %d:",n,(int)len); for(size_t i=0;i+3<len&&i<200;i+=4)printf(" %x",*(int*)(v.data()+i)); puts(""); m.SeekToBegin(); } };
inline void RecG(CPane&p){ auto&i=p.m_recentDockInfo; printf("   recent G ");PR("f",i.m_rectRecentFloatingRect);printf(" al%x sl%d mf%d\n",i.m_dwRecentAlignmentToFrame,::IsWindow(i.m_hRecentDefaultSlider),::IsWindow(i.m_hRecentMiniFrame)); RI("sl",i.m_recentSliderInfo);RI("mf",i.m_recentMiniFrameInfo);}
#define L3(t) Lay(f,{&a,&b,&c},t)
int wmain(){ Frame f; Init(f); LPn a,b,c,d; a.Make(&f,L"A",100);b.Make(&f,L"B",101);c.Make(&f,L"C",102);d.Make(&f,L"D",103); b.minW=31; c.minW=44; TG&g=*new TG;

 #undef S
 #define FO() {HWND h=::GetFocus(); CWnd*q=CWnd::FromHandlePermanent(h); printf("   focus %S\n",q?(LPCWSTR)NameOf(q):L"none");}
 #define S(x) do{printf("> %s\n",#x);Guard([&]{ x; });dep=0;Pump();FO();}while(0)
 g.Create(L"grp",&f,CRect(10,10,210,190),TRUE,200,WS_CHILD|WS_VISIBLE|CBRS_LEFT|CBRS_FLOAT_MULTI); 
 S(d.SetFocus()); S(g.AddTab(&a)); S(d.SetFocus()); S(g.AddTab(&b)); S(d.SetFocus()); S(g.AddTab(&c,TRUE,FALSE)); S(d.SetFocus()); S(g.m_pTabWnd->SetActiveTab(0)); S(::SetFocus(0)); S(g.m_pTabWnd->SetActiveTab(1)); S(f.SetFocus()); S(g.m_pTabWnd->SetActiveTab(0));
 S(d.SetFocus()); S(g.m_pTabWnd->RemoveTab(0)); S(d.SetFocus()); S(g.RemovePane(&b)); S(g.AddTab(&a)); S(d.SetFocus()); S(g.ShowTab(&a,FALSE,FALSE,FALSE)); S(d.SetFocus()); S(g.ShowTab(&a,TRUE,FALSE,TRUE)); S(c.SetFocus()); S(g.ShowTab(&c,FALSE,FALSE,FALSE)); S(g.ShowWindow(SW_HIDE)); S(d.SetFocus()); S(g.ShowTab(&c,TRUE,FALSE,TRUE)); S(g.m_pTabWnd->SetActiveTab(0));
 puts("done"); TerminateProcess(GetCurrentProcess(),0); }
