#include "tab.h"
TheApp app;
int main(){ START; static M m; Watch(&m); char n[199];
 auto&fr=*new Fr; fr.Create(0,L"f",WS_POPUP|WS_VISIBLE,CRect(0,0,300,200)); KnownColors();
 for(int cx:{0,8,16,24,32}) for(int s:{0,1,4,5,6})for(int l=0;l<2;++l){ Tabs&w=MakeTabs(&fr,s,l); w.fixed=1; w.area=CRect(17,l?0:12,217,l?30:40); if(cx){ HIMAGELIST h=ImageList_Create(cx,16,ILC_COLOR32,2,1); ImageList_AddIcon(h,LoadIcon(0,IDI_APPLICATION)); w.SetImageList(h); }
  for(int ic=-1;ic<(cx?1:0);++ic){ w.SetTabIcon(1,ic); for(int hh:{17,18,19,22,23})for(int a=0;a<2;++a){ std::string t=Records([&](CDC*d){ m.OnDrawTab(d,CRect(20,12,150,12+hh),1,a,&w); }); size_t p=t.find("textout"),q=t.find("alphablend"),g=t.find("polygon"); printf("cx%d s%d l%d th%d ic%d h%d a%d: %s %s %s\n",cx,s,l,w.GetTabsHeight(),ic,hh,a,p==t.npos?"-":t.substr(t.find("clip ",p)+5,t.find('\n',p)-t.find("clip ",p)-5).c_str(),q==t.npos?"-":t.substr(q+11,6).c_str(),g==t.npos?"":t.substr(g,40).c_str()); } } }
 DONE }
