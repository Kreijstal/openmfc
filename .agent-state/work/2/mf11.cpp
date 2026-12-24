#include "mfs.h"
static MF*Empty(World&w){ MF*e=new MF; Quiet q; e->Create(L"",WS_POPUP|WS_CAPTION|WS_SYSMENU|WS_THICKFRAME|WS_VISIBLE,CRect(10,10,200,200),&w.fr); Pump(); return e; }
static std::string CR(CWnd*w){ CRect r; w->GetClientRect(r); w->ClientToScreen(r); return R(r); }
static void Info(Pane&p){ auto&r=p.m_recentDockInfo; printf("  %s float %s align %lx tab %d row %d slider %d mini %s | S rect %s pct %d left %d list %d cont %d tabcont %d | M rect %s pct %d left %d list %d cont %d tabcont %d saved %s\n",p.n,R(r.m_rectRecentFloatingRect).c_str(),r.m_dwRecentAlignmentToFrame,r.m_nRecentTabNumber,r.m_nRecentRowIndex,r.m_hRecentDefaultSlider!=0,H(r.m_hRecentMiniFrame).c_str(),
 R(r.m_recentSliderInfo.m_rectDockedRect).c_str(),r.m_recentSliderInfo.m_nRecentPercent,r.m_recentSliderInfo.m_bIsRecentLeftBar,(int)r.m_recentSliderInfo.m_lstRecentListOfBars.GetCount(),r.m_recentSliderInfo.m_pRecentBarContainer!=0,r.m_recentSliderInfo.m_pRecentContainerOfTabWnd!=0,
 R(r.m_recentMiniFrameInfo.m_rectDockedRect).c_str(),r.m_recentMiniFrameInfo.m_nRecentPercent,r.m_recentMiniFrameInfo.m_bIsRecentLeftBar,(int)r.m_recentMiniFrameInfo.m_lstRecentListOfBars.GetCount(),r.m_recentMiniFrameInfo.m_pRecentBarContainer!=0,r.m_recentMiniFrameInfo.m_pRecentContainerOfTabWnd!=0,R(p.m_rectSavedDockedRect).c_str()); }
int main(int ac,char**av){ Multi w; auto&a=w.a,&b=w.b,&c=w.c,&d=w.d; MF*f=w.f; MF::msgs=true; 
 printf("client %s\n",CR(f).c_str()); { MF*e=Empty(w); { Quiet q; c.SetParent(e); e->AddPane(&c); } printf("client %s %s\n",CR(e).c_str(),WR(&c).c_str()); e->OnPaneRecalcLayout(); printf("client %s %s\n",CR(e).c_str(),WR(&c).c_str()); e->SetWindowPos(0,0,0,300,300,SWP_NOMOVE|SWP_NOZORDER); printf("client %s %s\n",CR(e).c_str(),WR(&c).c_str()); Quiet q; e->RemovePane(&c); c.SetParent(&w.fr);}
 puts("store b"); Info(b); f->StoreRecentDockSiteInfo(&b); Info(b); f->StoreRecentDockSiteInfo(&a); Info(a); puts("store other"); Info(d); f->StoreRecentDockSiteInfo(&d); Info(d);  puts("tab related"); f->StoreRecentTabRelatedInfo(&d,&a); Info(d);
 puts("drag b out: float"); b.FloatPane(CRect(700,300,900,500)); Pump(); w.Show(); Info(b); puts("add recent"); f->AddRecentPane(&b); Pump(); w.Show(); Info(b); puts("add recent again"); f->AddRecentPane(&b); Pump();w.Show();
 puts("add recent d"); f->AddRecentPane(&d); Pump(); w.Show(); 
 puts("dock b to main"); f->DockRecentPaneToMainFrame(&b); Pump(); w.Show();
 puts("dock d to main"); f->DockRecentPaneToMainFrame(&d); Pump(); w.Show();
 Done(); }
