#include "tab.h"
#include "looks.h"
TheApp app;
struct P3 : CMFCVisualManagerOffice2003 { void Colors() { int i=0;
#define C(n) n=RGB(11+i*7,240-i*6,5+i*8); Names()[n]=#n; ++i;
 C(m_clrBarGradientDark) C(m_clrBarGradientLight) C(m_clrToolBarGradientDark) C(m_clrToolBarGradientLight) C(m_clrToolbarDisabled) C(m_clrToolBarGradientVertLight) C(m_clrToolBarGradientVertDark) C(m_clrCustomizeButtonGradientDark) C(m_clrCustomizeButtonGradientLight) C(m_clrToolBarBottomLine) C(m_clrHighlightMenuItem) C(m_clrHighlightGradientLight) C(m_clrHighlightGradientDark) C(m_clrHighlightDnGradientLight) C(m_clrHighlightDnGradientDark) C(m_clrHighlightCheckedGradientLight) C(m_clrHighlightCheckedGradientDark) C(m_clrGripper) C(m_clrCaptionBarGradientLight) C(m_clrCaptionBarGradientDark)
 } };
int main(){ START; char n[199]; const CRect r(20,12,95,30); auto&fr=*new Fr; fr.Create(0,L"f",WS_POPUP|WS_VISIBLE,CRect(0,0,300,200)); 
 Tabs*t[8][2]; CMFCButton*bt[8][2]; for(int s=0;s<8;++s)for(int l=0;l<2;++l){ Tabs&w=*(t[s][l]=&MakeTabs(&fr,s,l)); w.fixed=1; w.area=CRect(17,l?0:12,217,l?30:40); (bt[s][l]=new CMFCButton)->Create(L"b",WS_CHILD|WS_VISIBLE,CRect(30,20,70,40),&w,77); }
 KnownColors(); auto looks=Looks(); looks.insert(looks.begin(),{"base",new M}); KnownColors();
 for(auto&k:looks){ if(k.n[0]!='b')k.m->OnUpdateSystemColors(); KnownColors(); if(k.n[0]=='2'||k.n[0]=='v')((P3*)k.m)->Colors(); Watch(k.m); }
 for(auto&k:looks)for(int s:{0,1,2,3,4,5,6,7})for(int l=0;l<2;++l){ Tabs&w=*t[s][l]; Use(k.m);
  for(int dl=0;dl<2;++dl)for(int md=0;md<2;++md){ w.m_bIsDlgControl=dl; w.m_bIsMDITab=md;
   S(FMT("%s area s%d l%d dlg%d mdi%d",k.n,s,l,dl,md), k.m->OnEraseTabsArea(d,r,&w)); S(FMT("%s btn s%d l%d dlg%d mdi%d",k.n,s,l,dl,md), k.m->OnEraseTabsButton(d,r,bt[s][l],&w)); S(FMT("%s frame s%d l%d dlg%d mdi%d",k.n,s,l,dl,md), printf("%d ",k.m->OnEraseTabsFrame(d,r,&w)));
   if(l==0)for(int v=0;v<2;++v){ CBrush b; b.CreateSolidBrush(RGB(3,33,3)); CPen p(PS_SOLID,1,RGB(6,66,6)); S(FMT("%s resize s%d dlg%d mdi%d vert%d",k.n,s,dl,md,v), k.m->OnDrawTabResizeBar(d,&w,v,r,&b,&p)); }
   for(int bk=0;bk<2;++bk){ w.SetTabBkColor(1,bk?RGB(99,250,9):-1); for(int i=0;i<2;++i)for(int a=0;a<2;++a){ CBrush b; b.CreateSolidBrush(RGB(3,33,3)); S(FMT("%s fill s%d l%d dlg%d mdi%d own%d act%d tab%d",k.n,s,l,dl,md,bk,a,i), k.m->OnFillTab(d,r,&b,i,a,&w)); } } w.SetTabBkColor(1,-1); } 
  w.m_bIsDlgControl=0; w.m_bIsMDITab=0; }
 DONE }
