#include "tab.h"
#include "looks.h"
TheApp app;
int main(){ START; char n[199]; const CRect r(20,12,95,30); auto&fr=*new Fr; fr.Create(0,L"f",WS_POPUP|WS_VISIBLE,CRect(0,0,300,200)); 
 Tabs*t[8][2]; for(int s=0;s<8;++s)for(int l=0;l<2;++l){ Tabs&w=*(t[s][l]=&MakeTabs(&fr,s,l)); w.fixed=1; w.area=CRect(17,l?0:12,217,l?30:40); } KnownColors(); auto looks=Looks(); KnownColors(); for(auto&k:looks){ k.m->OnUpdateSystemColors(); Watch(k.m); }
 for(auto&k:looks)for(int s:{0,1,4,5,6})for(int l=0;l<2;++l){ Tabs&w=*t[s][l]; Use(k.m); auto all=[&](const char*what){ for(int a=0;a<2;++a)for(int i=0;i<3;++i) S(FMT("%s %s s%d l%d act%d tab%d",k.n,what,s,l,a,i), k.m->OnDrawTab(d,r,i,a,&w)); };
  all("tab"); w.m_bIsDlgControl=1; all("dlg"); w.m_bIsDlgControl=0; w.SetTabBkColor(1,RGB(99,250,9)); all("bk"); w.SetTabBkColor(1,-1); w.m_iHighlighted=1; all("hot"); w.m_iHighlighted=-1;
  for(int dl=0;dl<2;++dl){ w.m_bIsDlgControl=dl; S(FMT("%s area s%d l%d dlg%d",k.n,s,l,dl), k.m->OnEraseTabsArea(d,r,&w)); S(FMT("%s btn s%d l%d dlg%d",k.n,s,l,dl), k.m->OnEraseTabsButton(d,r,0,&w)); S(FMT("%s frame s%d l%d dlg%d",k.n,s,l,dl), printf("%d ",k.m->OnEraseTabsFrame(d,r,&w))); } w.m_bIsDlgControl=0; w.m_bIsMDITab=1; S(FMT("%s area s%d l%d mdi",k.n,s,l), k.m->OnEraseTabsArea(d,r,&w)); S(FMT("%s frame s%d l%d mdi",k.n,s,l), printf("%d ",k.m->OnEraseTabsFrame(d,r,&w))); all("mdi"); w.m_bIsMDITab=0;
  for(int a=0;a<2;++a){ CBrush b; b.CreateSolidBrush(RGB(3,33,3)); S(FMT("%s fill s%d l%d act%d",k.n,s,l,a), k.m->OnFillTab(d,r,&b,1,a,&w)); CPen p(PS_SOLID,1,RGB(6,66,6)); S(FMT("%s resize s%d l%d vert%d",k.n,s,l,a), k.m->OnDrawTabResizeBar(d,&w,a,r,&b,&p)); }
  for(UINT st:{0u,1u,16u}) S(FMT("%s btnborder s%d l%d st%d",k.n,s,l,st), CRect q=r; k.m->OnDrawTabsButtonBorder(d,q,0,st,&w)); }
 DONE }
