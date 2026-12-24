#include "tb1.cpp"
struct Ar{ CMemFile m; void dump(const char*n){ ULONGLONG len=m.GetLength(); m.SeekToBegin(); std::vector<BYTE> v((size_t)len); m.Read(v.data(),(UINT)len); printf("  %s %d:",n,(int)len); for(size_t i=0;i+3<len&&i<200;i+=4)printf(" %x",*(int*)(v.data()+i)); puts(""); m.SeekToBegin(); } };
inline void RecG(CPane&p){ auto&i=p.m_recentDockInfo; printf("   recent G ");PR("f",i.m_rectRecentFloatingRect);printf(" al%x sl%d mf%d\n",i.m_dwRecentAlignmentToFrame,::IsWindow(i.m_hRecentDefaultSlider),::IsWindow(i.m_hRecentMiniFrame)); RI("sl",i.m_recentSliderInfo);RI("mf",i.m_recentMiniFrameInfo);}
#define L3(t) Lay(f,{&a,&b,&c},t)
int wmain(){ Frame f; Init(f); LPn a,b,c,d; a.Make(&f,L"A",100);b.Make(&f,L"B",101);c.Make(&f,L"C",102);d.Make(&f,L"D",103); b.minW=31; c.minW=44; TG&g=*new TG;

 #define T(t) {auto*k=g.m_pTabWnd; CRect r(0,0,0,0),u,v; k->GetTabsRect(r); if(k->GetTabsNum())k->GetTabWnd(0)->GetWindowRect(u); printf("%s h%d img%d,%d list%d bord%d ico%d hico%d loc%d",t,k->GetTabsHeight(),k->GetImageSize().cx,k->GetImageSize().cy,k->GetImageList()!=0,k->GetTabBorderSize(),k->GetTabsNum()?(int)k->GetTabIcon(0):-9,k->GetTabsNum()?k->GetTabHicon(0)!=0:0,k->GetLocation());PR(" r",r);PR(" p",u);puts("");}
 TG::on=false; g.Create(L"grp",&f,CRect(10,10,210,190),TRUE,200,WS_CHILD|WS_VISIBLE|CBRS_LEFT|CBRS_FLOAT_MULTI); T("new"); g.AddTab(&a); T("a"); g.AddTab(&b); T("b"); a.SetIcon(LoadIcon(0,IDI_ERROR),FALSE); T("ico"); g.CWnd::SetWindowPos(0,5,5,300,250,SWP_NOZORDER); T("size"); c.SetIcon(LoadIcon(0,IDI_ERROR),FALSE); g.AddTab(&c); T("c"); printf("%d %d\n",g.m_pTabWnd->GetTabHicon(2)!=0,(int)g.m_pTabWnd->GetTabIcon(2)); g.m_pTabWnd->SetTabsHeight(); T("seth");
 CMFCTabCtrl t; t.Create(CMFCTabCtrl::STYLE_3D,CRect(0,0,200,100),&f,55,CMFCTabCtrl::LOCATION_BOTTOM); printf("plain h%d\n",t.GetTabsHeight()); 
 CWnd*q=new CWnd; q->Create(L"STATIC",L"x",WS_CHILD,CRect(0,0,9,9),&t,5); t.AddTab(q,L"x"); printf("plain h%d %d\n",t.GetTabsHeight(),t.GetImageSize().cy);
 // hidden tabs
 S(g.SetFocus()); printf("focus C %d\n",::GetFocus()==c.m_hWnd); 
 puts("done"); TerminateProcess(GetCurrentProcess(),0); }
