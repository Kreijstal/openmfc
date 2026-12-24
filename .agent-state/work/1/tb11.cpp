#include "tb1.cpp"
struct Ar{ CMemFile m; void dump(const char*n){ ULONGLONG len=m.GetLength(); m.SeekToBegin(); std::vector<BYTE> v((size_t)len); m.Read(v.data(),(UINT)len); printf("  %s %d:",n,(int)len); for(size_t i=0;i+3<len&&i<200;i+=4)printf(" %x",*(int*)(v.data()+i)); puts(""); m.SeekToBegin(); } };
inline void RecG(CPane&p){ auto&i=p.m_recentDockInfo; printf("   recent G ");PR("f",i.m_rectRecentFloatingRect);printf(" al%x sl%d mf%d\n",i.m_dwRecentAlignmentToFrame,::IsWindow(i.m_hRecentDefaultSlider),::IsWindow(i.m_hRecentMiniFrame)); RI("sl",i.m_recentSliderInfo);RI("mf",i.m_recentMiniFrameInfo);}
#define L3(t) Lay(f,{&a,&b,&c},t)
int wmain(){ Frame f; Init(f); LPn a,b,c,d; a.Make(&f,L"A",100);b.Make(&f,L"B",101);c.Make(&f,L"C",102);d.Make(&f,L"D",103); b.minW=31; c.minW=44; TG&g=*new TG;

 #undef S
 struct PP:CDockablePane{using CBasePane::m_dwEnabledAlignment;}; PP pp; printf("pane en%x id%d site%d\n",pp.m_dwEnabledAlignment,(pp.m_hWnd?pp.GetDlgCtrlID():0),0); pp.CDockablePane::Create(L"pp",&f,CSize(100,100),TRUE,500,WS_CHILD|WS_VISIBLE|CBRS_LEFT); printf("pane en%x id%d site%d\n",pp.m_dwEnabledAlignment,(pp.m_hWnd?pp.GetDlgCtrlID():0),0); printf("dock %d\n",pp.DockToFrameWindow(CBRS_ALIGN_LEFT));
 #define E2 ((PP&)(CDockablePane&)g)
 printf("grp en%x id%d site%d\n",E2.m_dwEnabledAlignment,0,0);
 g.Create(L"grp",&f,CRect(10,10,210,190),TRUE,200,WS_CHILD|WS_VISIBLE|CBRS_LEFT|CBRS_FLOAT_MULTI); 
 printf("grp en%x id%d site%d\n",E2.m_dwEnabledAlignment,0,0);
 { CTabbedPane t; printf("t en%x\n",((PP&)(CDockablePane&)t).m_dwEnabledAlignment); }
 // attach
 #define S(x) do{printf("> %s\n",#x);Guard([&]{ x; });dep=0;Pump();}while(0)
 TG::on=true; CDockablePane*tw=0; auto at=[&](LPn&x,CDockablePane&y,int m,BOOL ac){ tw=0; CDockablePane*r=x.AttachToTabWnd(&y,(AFX_DOCK_METHOD)m,ac,&tw); printf("   ret %S tw %S",r?(LPCWSTR)NameOf(r):L"0",tw?(LPCWSTR)NameOf(tw):L"0"); if(tw)printf(" cls %s ad en%x id%d",tw->GetRuntimeClass()->m_lpszClassName,((PP&)*tw).m_dwEnabledAlignment,tw->GetDlgCtrlID()); puts(""); };
 S(at(b,a,3,TRUE)); Lay(f,{&a,&b,&c,&d},"b to a, not docked"); S(a.DockToFrameWindow(CBRS_ALIGN_RIGHT)); Lay(f,{&a,&b,&c,&d},"a docked"); S(at(b,a,3,TRUE)); Lay(f,{&a,&b,&c,&d},"b to a"); S(at(c,a,3,FALSE)); Lay(f,{&a,&b,&c,&d},"c to a, inactive"); S(at(d,(CDockablePane&)*a.GetParentTabbedPane(),3,TRUE)); Lay(f,{&a,&b,&c,&d},"d to grp");
 S(at(b,a,3,TRUE)); Lay(f,{&a,&b,&c,&d},"b to a again");
 S(b.FloatPane(CRect(300,300,450,400),DM_SHOW,true)); 
 puts("done"); TerminateProcess(GetCurrentProcess(),0); }
