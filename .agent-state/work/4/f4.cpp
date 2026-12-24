#include "rib.h"
#include "xpcol.h"
TheApp app;
struct GR : CMFCRibbonButtonsGroup { using CMFCRibbonButtonsGroup::m_rect; using CMFCRibbonButtonsGroup::m_pRibbonBar; using CMFCRibbonButtonsGroup::m_arButtons; };
struct P3 : CMFCVisualManagerOffice2003 { void Colors() { int i=0;
#define D(n) n=RGB(11+i*7,240-i*6,5+i*8); Names()[n]=#n; ++i;
 D(m_clrBarGradientDark) D(m_clrBarGradientLight) D(m_clrToolBarGradientDark) D(m_clrToolBarGradientLight) D(m_clrToolbarDisabled) D(m_clrToolBarGradientVertLight) D(m_clrToolBarGradientVertDark) D(m_clrCustomizeButtonGradientDark) D(m_clrCustomizeButtonGradientLight) D(m_clrToolBarBottomLine) D(m_clrHighlightMenuItem) D(m_clrHighlightGradientLight) D(m_clrHighlightGradientDark) D(m_clrHighlightDnGradientLight) D(m_clrHighlightDnGradientDark) D(m_clrHighlightCheckedGradientLight) D(m_clrHighlightCheckedGradientDark) D(m_clrGripper) D(m_clrCaptionBarGradientLight) D(m_clrCaptionBarGradientDark)
 } };
int main(){ START; char n[299]; COLORREF c; auto looks=Looks(); auto&fr=*new Fr; fr.Create(0,L"f",WS_OVERLAPPEDWINDOW|WS_VISIBLE,CRect(0,0,300,200)); auto&bar=*new RBar; bar.Create(&fr); auto&st=*new CMFCRibbonStatusBar; st.Create(&fr);
 for(auto&k:looks) k.m->OnUpdateSystemColors(); KnownColors(); for(auto&k:looks){ ((XC*)k.m)->Colors(); if(k.n[0]!='x')((P3*)k.m)->Colors(); Watch(k.m); }
 for(auto&k:looks){ Use(k.m); auto&m=*k.m; for(CRect r:{CRect(10,12,60,41),CRect(3,4,80,22),CRect(5,5,9,9)}) for(int v=0;v<5;++v){ GR*g=new GR; RBtn*b=new RBtn,*b2=new RBtn; b->m_rect=r; b2->m_rect=r; if(v){ g->m_arButtons.Add(b); g->m_arButtons.Add(b2); b2->m_bIsHighlighted=v==2; } if(v==3)g->m_pRibbonBar=&bar; if(v==4)g->m_pRibbonBar=&st; sprintf(n,"%s group%d %d",k.n,v,(int)r.Width()); S(n, c=m.OnDrawRibbonButtonsGroup(d,g,r)); printf(" ret %s\n",N(c).c_str()); } S(FMT("%s group null",k.n), m.OnDrawRibbonButtonsGroup(d,0,CRect(10,12,60,41)));
  }
 DONE }
