#include "tb1.cpp"
struct Ar{ CMemFile m; void dump(const char*n){ ULONGLONG len=m.GetLength(); m.SeekToBegin(); std::vector<BYTE> v((size_t)len); m.Read(v.data(),(UINT)len); printf("  %s %d:",n,(int)len); for(size_t i=0;i+3<len&&i<200;i+=4)printf(" %x",*(int*)(v.data()+i)); puts(""); m.SeekToBegin(); } };
inline void RecG(CPane&p){ auto&i=p.m_recentDockInfo; printf("   recent G ");PR("f",i.m_rectRecentFloatingRect);printf(" al%x sl%d mf%d\n",i.m_dwRecentAlignmentToFrame,::IsWindow(i.m_hRecentDefaultSlider),::IsWindow(i.m_hRecentMiniFrame)); RI("sl",i.m_recentSliderInfo);RI("mf",i.m_recentMiniFrameInfo);}
#define L3(t) Lay(f,{&a,&b,&c},t)
int wmain(){ Frame f; Init(f); LPn a,b,c,d; a.Make(&f,L"A",100);b.Make(&f,L"B",101);c.Make(&f,L"C",102);d.Make(&f,L"D",103); b.minW=31; c.minW=44; TG&g=*new TG;
 g.Create(L"grp",&f,CRect(10,10,210,190),TRUE,200,WS_CHILD|WS_VISIBLE|CBRS_LEFT|CBRS_FLOAT_MULTI); g.EnableDocking(CBRS_ALIGN_ANY); g.SetAutoDestroy(TRUE);
 CWnd w; w.Create(L"STATIC",L"W",WS_CHILD|WS_VISIBLE,CRect(0,0,20,20),&f,77); HWND gh=g; 
 #define ORD() do{g.m_arDefaultTabsOrder.RemoveAll(); g.GetDefaultTabsOrder(); printf("ord:");for(int i=0;i<g.m_arDefaultTabsOrder.GetSize();++i)printf(" %d/%d",g.m_arDefaultTabsOrder[i],g.m_pTabWnd->GetTabID(i));puts("");}while(0)
 S(g.AddTab(&a)); S(g.AddTab(&w)); S(g.AddTab(&b)); S(g.AddTab(&c)); ORD(); S(g.FillDefaultTabsOrderArray()); printf("n %d\n",(int)g.m_arDefaultTabsOrder.GetSize());
 CWnd*ad=w.GetParent(); printf("w in %s '%S' ad==tab %d vis %d id %d adid %d\n",ad->GetRuntimeClass()->m_lpszClassName,(LPCWSTR)NameOf(ad),g.m_pTabWnd->GetTabWnd(1)==ad,w.IsWindowVisible(),w.GetDlgCtrlID(),ad->GetDlgCtrlID()); printf("tab wnd %d wrapped %d\n",g.m_pTabWnd->GetTabWnd(1)==&w,g.m_pTabWnd->GetTabWndNoWrapper(1)==&w); printf("find %d %d %d %d\n",g.FindPaneByID(77)==ad,g.FindPaneByID(77)==&w,g.FindBarByTabNumber(1)==&w,g.FindBarByTabNumber(1,TRUE)==&w);
 { CObList l; g.GetPaneList(l); printf("list %d",(int)l.GetCount()); CObList l2; g.GetPaneList(l2,RUNTIME_CLASS(CDockablePane)); printf(" %d\n",(int)l2.GetCount()); }
 S(printf("show %d\n",g.ShowTab(&w,FALSE,FALSE,FALSE)));
 S(printf("rem %d\n",g.RemovePane(&w))); printf("w parent %s vis %d adapter %d\n",w.GetParent()->GetRuntimeClass()->m_lpszClassName,w.IsWindowVisible(),IsWindow(*w.GetParent())); ORD();
 S(printf("rem %d\n",g.CBaseTabbedPane::RemovePane(&a))); S(g.AddTab(&a)); ORD();
 S(printf("base det %d\n",g.CBaseTabbedPane::DetachPane(&b))); L3("bd"); S(g.AddTab(&b)); S(printf("base flt %d\n",g.CBaseTabbedPane::FloatTab(&b,2,DM_SHOW))); L3("bf"); S(g.AddTab(&b)); S(g.DockToFrameWindow(CBRS_ALIGN_LEFT)); S(g.m_pTabWnd->SetActiveTab(1)); S(g.m_pTabWnd->ShowTab(0,FALSE));
 S(printf("ah %d\n",g.CBaseTabbedPane::SetAutoHideMode(TRUE,CBRS_ALIGN_LEFT,0,TRUE)!=0)); L3("ah"); 
 for(LPn*p:{&a,&b,&c}) printf("%S vis %d recent tab %d\n",(LPCWSTR)p->nm,p->IsVisible(),p->m_recentDockInfo.m_nRecentTabNumber);
 puts("done"); TerminateProcess(GetCurrentProcess(),0); }
