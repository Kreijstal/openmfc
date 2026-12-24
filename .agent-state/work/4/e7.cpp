#include "tab.h"
#include "looks.h"
TheApp app;
int main(){ START; char n[199]; const CRect r(20,12,95,30); auto&fr=*new Fr; fr.Create(0,L"f",WS_POPUP|WS_VISIBLE,CRect(0,0,300,200)); auto looks=Looks(); looks.insert(looks.begin(),{"base",new M}); 
 for(auto&k:looks) k.m->OnUpdateSystemColors(); KnownColors(); for(auto&k:looks) Watch(k.m);
 for(int s:{0,1,4,5,6,7})for(int l=0;l<2;++l){ Tabs&w=MakeTabs(&fr,s,l); w.fixed=1; w.area=CRect(17,l?0:12,217,l?30:40); for(int act:{0,1})for(int dl=0;dl<2;++dl){ w.SetActiveTab(act); w.m_bIsDlgControl=dl; w.SetTabBkColor(1,RGB(99,250,9)); for(auto&k:looks){ Use(k.m); S(FMT("%s frame s%d l%d act%d dlg%d",k.n,s,l,act,dl), printf("%d ",k.m->OnEraseTabsFrame(d,r,&w))); S(FMT("%s area s%d l%d act%d dlg%d",k.n,s,l,act,dl), k.m->OnEraseTabsArea(d,r,&w)); } } }
 DONE }
