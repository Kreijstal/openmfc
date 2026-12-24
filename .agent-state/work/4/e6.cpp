#include "tab.h"
#include "looks.h"
TheApp app;

int main(){ START; char n[199]; const CRect r(20,12,95,30); auto&fr=*new Fr; fr.Create(0,L"f",WS_POPUP|WS_VISIBLE,CRect(10,20,310,220));
 KnownColors(); auto looks=Looks(); auto m=looks[0].m; m->OnUpdateSystemColors(); KnownColors(); Watch(m); Use(m); 
 for(int s:{0,3})for(int l=0;l<2;++l){ Tabs&w=MakeTabs(&fr,s,l,5); w.fixed=1; w.area=CRect(17,12,217,40);
  for(int act:{0,1,2,3,4})for(int first:{0,1,2}){ w.SetActiveTab(act); w.first=first; for(int a=0;a<2;++a)for(int i=0;i<5;++i) S(FMT("s%d l%d act%d first%d draw%d tab%d",s,l,act,first,a,i), m->OnDrawTab(d,r,i,a,&w)); }
  w.first=0; w.SetActiveTab(1); w.ShowTab(2,FALSE); for(int i=0;i<5;++i)S(FMT("hidden2 s%d l%d tab%d",s,l,i), m->OnDrawTab(d,r,i,0,&w)); w.ShowTab(2,TRUE);
  w.SetDrawFrame(FALSE); S(FMT("noframe s%d l%d",s,l), m->OnDrawTab(d,r,1,1,&w)); w.SetDrawFrame(TRUE); w.HideInactiveWindow(0);
  for(int q=0;q<6;++q){ if(q==0)w.m_iHighlighted=0; if(q==1)w.m_iHighlighted=1; if(q==2)w.closebtn=1; if(q==3){w.SetTabTextColor(0,RGB(9,8,7));w.SetTabTextColor(1,RGB(9,8,7));} if(q==4){w.m_bIsDlgControl=1; } if(q==5)w.EnableTabSwap(0); for(int a=0;a<2;++a)S(FMT("q%d s%d l%d tab%d",q,s,l,a), m->OnDrawTab(d,r,a,a,&w)); w.m_iHighlighted=-1; w.closebtn=0; if(q>=4){ w.m_bIsDlgControl=0; } if(q==3){w.SetTabTextColor(0,(COLORREF)-1);w.SetTabTextColor(1,(COLORREF)-1);} }
  for(CRect z:{CRect(20,12,28,30),CRect(20,12,95,16),CRect(20,12,21,13)})for(int a=0;a<2;++a)S(FMT("size%d,%d s%d l%d act%d",(int)z.Width(),(int)z.Height(),s,l,a), m->OnDrawTab(d,z,a,a,&w)); }
 DONE }
