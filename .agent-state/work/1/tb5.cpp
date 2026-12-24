#include "tb1.cpp"
struct Ar{ CMemFile m; void dump(const char*n){ ULONGLONG len=m.GetLength(); m.SeekToBegin(); std::vector<BYTE> v((size_t)len); m.Read(v.data(),(UINT)len); printf("  %s %d:",n,(int)len); for(size_t i=0;i+3<len&&i<200;i+=4)printf(" %x",*(int*)(v.data()+i)); puts(""); m.SeekToBegin(); } };
inline void RecG(CPane&p){ auto&i=p.m_recentDockInfo; printf("   recent G ");PR("f",i.m_rectRecentFloatingRect);printf(" al%x sl%d mf%d\n",i.m_dwRecentAlignmentToFrame,::IsWindow(i.m_hRecentDefaultSlider),::IsWindow(i.m_hRecentMiniFrame)); RI("sl",i.m_recentSliderInfo);RI("mf",i.m_recentMiniFrameInfo);}
#define L3(t) Lay(f,{&a,&b,&c},t)
int wmain(){ Frame f; Init(f); LPn a,b,c,d; a.Make(&f,L"A",100);b.Make(&f,L"B",101);c.Make(&f,L"C",102);d.Make(&f,L"D",103); b.minW=31; c.minW=44; TG&g=*new TG;
 g.Create(L"grp",&f,CRect(10,10,210,190),TRUE,200,WS_CHILD|WS_VISIBLE|CBRS_LEFT|CBRS_FLOAT_MULTI); g.EnableDocking(CBRS_ALIGN_ANY); g.SetAutoDestroy(TRUE);
 CWnd w; w.Create(L"STATIC",L"W",WS_CHILD|WS_VISIBLE,CRect(0,0,20,20),&f,77); HWND gh=g; 
 TG::on=false; dep=0;
 S(g.AddTab(&a,1,1,0)); S(g.AddTab(&b,1,1,1)); S(g.AddTab(&c,1,1,1)); 
 DWORD st=g.GetControlBarStyle(); g.SetControlBarStyle(0); printf("nostyle %d\n",g.CanFloat()); g.m_pTabWnd->EnableTabDetach(1,FALSE);printf("nostyle %d\n",g.CanFloat()); g.m_pTabWnd->EnableTabDetach(2,FALSE);printf("nostyle %d\n",g.CanFloat()); g.SetControlBarStyle(st);printf("style %d\n",g.CanFloat()); g.m_pTabWnd->EnableTabDetach(0,TRUE); g.m_pTabWnd->EnableTabDetach(1,TRUE);g.m_pTabWnd->EnableTabDetach(2,TRUE);
 for(auto*p:{&a,&b,&c})p->SetControlBarStyle(0); printf("style0 %d\n",g.CanFloat());  for(auto*p:{&a,&b,&c})p->SetControlBarStyle(AFX_DEFAULT_DOCKING_PANE_STYLE);
 TG::on=true;
 b.cf=FALSE; S(printf("det nocf %d\n",g.DetachPane(&b))); b.cf=TRUE;
 S(d.DockToFrameWindow(CBRS_ALIGN_LEFT)); S(g.DockToFrameWindow(CBRS_ALIGN_LEFT)); S(g.m_pTabWnd->SetActiveTab(1)); 
 S(printf("%d\n",d.SetAutoHideMode(TRUE,CBRS_ALIGN_LEFT,0,FALSE)!=0)); CMFCAutoHideBar*ab=d.GetAutoHideToolBar(); printf("bar %d\n",ab!=0); CMFCAutoHideBar*x=0;
 S(x=g.SetAutoHideMode(TRUE,CBRS_ALIGN_LEFT,ab,FALSE)); printf("ret %d %d\n",x!=0,x==ab); L3("ah"); printf("same %d %d %d\n",a.GetAutoHideToolBar()==ab,b.GetAutoHideToolBar()==a.GetAutoHideToolBar(),c.GetAutoHideToolBar()==a.GetAutoHideToolBar());
 S(a.SetAutoHideMode(FALSE,CBRS_ALIGN_LEFT,0,FALSE)); L3("back"); S(d.SetAutoHideMode(FALSE,CBRS_ALIGN_LEFT,0,FALSE)); Lay(f,{&a,&b,&c,&d},"d back"); if(!IsWindow(gh)){puts("g gone");ExitProcess(0);}
 S(printf("det %d\n",g.DetachPane(&b))); Lay(f,{&a,&b,&c,&d},"det b"); S(printf("det %d\n",g.DetachPane(&c)));  printf("g %d\n",IsWindow(gh)); Lay(f,{&a,&b,&c,&d},"det c"); 
 if(IsWindow(gh)) printf("gpar %s\n",g.GetParent()->GetRuntimeClass()->m_lpszClassName);
 // floating group
 if(IsWindow(gh)){ S(g.AddTab(&a)); S(g.AddTab(&b)); S(g.FloatPane(CRect(300,300,500,450),DM_SHOW,true)); Lay(f,{&a,&b,&c,&d},"float"); S(printf("det %d\n",g.DetachPane(&a))); printf("g %d\n",IsWindow(gh)); Lay(f,{&a,&b,&c,&d},"det a"); }
 puts("done"); TerminateProcess(GetCurrentProcess(),0); }
