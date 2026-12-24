#include "tb1.cpp"
struct Ar{ CMemFile m; void dump(const char*n){ ULONGLONG len=m.GetLength(); m.SeekToBegin(); std::vector<BYTE> v((size_t)len); m.Read(v.data(),(UINT)len); printf("  %s %d:",n,(int)len); for(size_t i=0;i+3<len&&i<200;i+=4)printf(" %x",*(int*)(v.data()+i)); puts(""); m.SeekToBegin(); } };
inline void RecG(CPane&p){ auto&i=p.m_recentDockInfo; printf("   recent G ");PR("f",i.m_rectRecentFloatingRect);printf(" al%x sl%d mf%d\n",i.m_dwRecentAlignmentToFrame,::IsWindow(i.m_hRecentDefaultSlider),::IsWindow(i.m_hRecentMiniFrame)); RI("sl",i.m_recentSliderInfo);RI("mf",i.m_recentMiniFrameInfo);}
#define L3(t) Lay(f,{&a,&b,&c},t)
int wmain(){ Frame f; Init(f); LPn a,b,c,d; a.Make(&f,L"A",100);b.Make(&f,L"B",101);c.Make(&f,L"C",102);d.Make(&f,L"D",103); b.minW=31; c.minW=44; TG&g=*new TG;
 g.Create(L"grp",&f,CRect(10,10,210,190),TRUE,200,WS_CHILD|WS_VISIBLE|CBRS_LEFT|CBRS_FLOAT_MULTI); g.EnableDocking(CBRS_ALIGN_ANY); g.SetAutoDestroy(TRUE);
 S(g.AddTab(&a)); S(g.AddTab(&b));
 struct H:CPane{ static BOOL&h(){return CPane::m_bHandleMinSize;} };
 H::h()=TRUE; S(;); S(g.m_pTabWnd->ShowTab(1,FALSE)); H::h()=FALSE;S(g.m_pTabWnd->ShowTab(1,TRUE));
 a.SetIcon(LoadIcon(0,IDI_ERROR),FALSE); a.SetIcon(LoadIcon(0,IDI_HAND),TRUE);
 S(printf("%d %d\n",g.GetPaneIcon(0)==LoadIcon(0,IDI_ERROR),g.GetPaneIcon(1)!=0)); S(g.m_pTabWnd->SetActiveTab(0)); S(printf("%d %d\n",g.GetPaneIcon(0)==LoadIcon(0,IDI_ERROR),g.GetPaneIcon(1)!=0));
 S(g.StoreRecentDockSiteInfo());
 S(printf("dock0 %d\n",g.Dock(0,0,DM_UNKNOWN))); L3("dock0");
 S(f.DockPane(&g)); L3("DockPane"); S(g.DockToFrameWindow(CBRS_ALIGN_LEFT)); L3("left");
 S(g.StoreRecentDockSiteInfo()); Rec(a);RecG(g);
 a.cf=FALSE;b.cf=FALSE; S(printf("cf %d\n",g.CanFloat())); S(printf("float %d\n",g.FloatPane(CRect(300,300,500,450),DM_SHOW,true))); a.cf=b.cf=TRUE;
 S(printf("float %d\n",g.FloatPane(CRect(300,300,500,450),DM_SHOW,true))); L3("float"); Rec(a);RecG(g);
 S(printf("dock dbl %d\n",g.Dock(0,0,DM_DBL_CLICK))); L3("dock dbl"); 
 S(printf("store float\n")); S(printf("float %d\n",g.FloatPane(CRect(320,300,520,450),DM_SHOW,true))); L3("float2");
 S(d.DockToFrameWindow(CBRS_ALIGN_RIGHT)); S(printf("dock to d %d\n",g.Dock(&d,0,DM_SHOW))); L3("dock d");
 { Ar r; S(CArchive x(&r.m,CArchive::store);g.Serialize(x);x.Close()); r.dump("ser"); S(CArchive x(&r.m,CArchive::load);g.Serialize(x);x.Close()); }
 if(0){ Ar r; S(CArchive x(&r.m,CArchive::store);a.Serialize(x);x.Close()); r.dump("serA"); }
 S(g.DockToFrameWindow(CBRS_ALIGN_LEFT)); L3("left again");
 CMFCAutoHideBar*ab=0; S(ab=g.SetAutoHideMode(TRUE,CBRS_ALIGN_LEFT,0,TRUE);printf("bar %d\n",ab!=0)); L3("ah"); 
 S(printf("bar %d\n",a.IsAutoHideMode()&&a.SetAutoHideMode(FALSE,CBRS_ALIGN_LEFT,0,FALSE)!=0)); L3("ah back");
 S(printf("bar %d\n",g.SetAutoHideMode(FALSE,CBRS_ALIGN_LEFT,0,TRUE)!=0)); L3("ah off");
 S(g.StoreRecentDockSiteInfo());
 puts("done"); TerminateProcess(GetCurrentProcess(),0); }
