#include "tb1.cpp"
struct Ar{ CMemFile m; void dump(const char*n){ ULONGLONG len=m.GetLength(); m.SeekToBegin(); std::vector<BYTE> v((size_t)len); m.Read(v.data(),(UINT)len); printf("  %s %d:",n,(int)len); for(size_t i=0;i+3<len&&i<200;i+=4)printf(" %x",*(int*)(v.data()+i)); puts(""); m.SeekToBegin(); } };
inline void RecG(CPane&p){ auto&i=p.m_recentDockInfo; printf("   recent G ");PR("f",i.m_rectRecentFloatingRect);printf(" al%x sl%d mf%d\n",i.m_dwRecentAlignmentToFrame,::IsWindow(i.m_hRecentDefaultSlider),::IsWindow(i.m_hRecentMiniFrame)); RI("sl",i.m_recentSliderInfo);RI("mf",i.m_recentMiniFrameInfo);}
#define L3(t) Lay(f,{&a,&b,&c},t)
int wmain(){ Frame f; Init(f); LPn a,b,c,d; a.Make(&f,L"A",100);b.Make(&f,L"B",101);c.Make(&f,L"C",102);d.Make(&f,L"D",103); b.minW=31; c.minW=44; TG&g=*new TG;
 g.Create(L"grp",&f,CRect(10,10,210,190),TRUE,200,WS_CHILD|WS_VISIBLE|CBRS_LEFT|CBRS_FLOAT_MULTI); g.EnableDocking(CBRS_ALIGN_ANY); g.SetAutoDestroy(TRUE);
 CWnd w; w.Create(L"STATIC",L"W",WS_CHILD|WS_VISIBLE,CRect(0,0,20,20),&f,77);
 TG::on=false;
 S(g.AddTab(&a,1,1,0)); S(g.AddTab(&b,1,1,0)); S(g.AddTab(&c,1,1,0)); 
 S(g.m_pTabWnd->EnableTabDetach(1,TRUE)); S(g.m_pTabWnd->ShowTab(1,FALSE)); S(g.m_pTabWnd->ShowTab(1,TRUE));
 a.EnableDocking(0); S(;); a.SetControlBarStyle(0);b.SetControlBarStyle(0);c.SetControlBarStyle(0); S(;); 
 S(printf("add w %d\n",g.AddTab(&w))); S(g.m_pTabWnd->EnableTabDetach(1,FALSE)); S(printf("det %d\n",g.DetachPane(&w))); S(printf("det %d\n",g.DetachPane(&w,TRUE)));
 S(printf("rem %d\n",g.RemovePane(&w))); printf("%d %d\n",w.GetParent()==&f,w.IsWindowVisible());
 S(printf("flt %d\n",g.FloatTab(&w,1,DM_SHOW)));
 a.SetControlBarStyle(AFX_DEFAULT_DOCKING_PANE_STYLE);b.SetControlBarStyle(AFX_DEFAULT_DOCKING_PANE_STYLE);c.SetControlBarStyle(AFX_DEFAULT_DOCKING_PANE_STYLE);
 TG::on=true; S(printf("flt %d\n",g.FloatTab(&b,1,DM_SHOW,TRUE)));  L3("ft"); S(g.AddTab(&b)); S(printf("flt %d\n",g.FloatTab(&c,1,DM_MOUSE,FALSE)));  L3("ft"); S(g.AddTab(&c));
 S(printf("flt %d\n",g.FloatTab(&c,-1,DM_DBL_CLICK,FALSE)));  L3("ft"); S(g.AddTab(&c)); S(printf("flt %d\n",g.FloatTab(&d,1,DM_SHOW,FALSE)));  S(printf("det %d\n",g.DetachPane(&d)));
 S(printf("det hide %d\n",g.DetachPane(&c,TRUE))); L3("dh");  if(c.GetParentTabbedPane()!=&g) S(g.AddTab(&c));
 S(g.AddTab(&w)); S(g.DockToFrameWindow(CBRS_ALIGN_LEFT)); S(g.m_pTabWnd->SetActiveTab(1)); S(g.m_pTabWnd->ShowTab(2,FALSE)); 
 S(d.DockToFrameWindow(CBRS_ALIGN_LEFT)); S(printf("%d\n",d.SetAutoHideMode(TRUE,CBRS_ALIGN_LEFT,0,FALSE)!=0)); CMFCAutoHideBar*ab=d.GetAutoHideToolBar(); printf("bar %d\n",ab!=0);
 S(printf("ret %d\n",g.SetAutoHideMode(TRUE,CBRS_ALIGN_LEFT,ab,FALSE)!=0)); L3("ah"); printf("same %d %d %d\n",a.GetAutoHideToolBar()==ab,b.GetAutoHideToolBar()==a.GetAutoHideToolBar(),c.GetAutoHideToolBar()==a.GetAutoHideToolBar());
 printf("w par %s vis %d\n",w.GetParent()->GetRuntimeClass()->m_lpszClassName,w.IsWindowVisible());
 puts("done"); TerminateProcess(GetCurrentProcess(),0); }
