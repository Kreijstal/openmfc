#include "tab.h"
TheApp app;
int main(){ START; static M m; Watch(&m); char n[199];
 auto&fr=*new Fr; fr.Create(0,L"f",WS_POPUP|WS_VISIBLE,CRect(0,0,300,200)); KnownColors();
 for(int s:{0,1,4,5,6}){ Tabs&w=MakeTabs(&fr,s,0); w.fixed=1; w.area=CRect(17,12,217,40); { HIMAGELIST h=ImageList_Create(16,16,ILC_COLOR32,2,1); ImageList_AddIcon(h,LoadIcon(0,IDI_APPLICATION)); w.SetImageList(h); }
  for(int ic=-1;ic<1;++ic)for(int a=0;a<2;++a){ w.SetTabIcon(1,ic); printf("s%d ic%d a%d:",s,ic,a); for(int cw=10;cw<100;cw+=7){ std::string t=Records([&](CDC*d){ m.OnDrawTab(d,CRect(20,12,20+cw,30),1,a,&w); }); size_t p=t.find("textout"),q=t.find("alphablend"); int L,T,R,Bo; if(p!=t.npos){ sscanf(t.c_str()+t.find("clip ",p)+5,"%d,%d,%d,%d",&L,&T,&R,&Bo); int tx=atoi(t.c_str()+p+8); printf(" %d:%d..%d@%d",cw,L-20,R-20-cw,tx-20);} else printf(" %d:-",cw); if(q!=t.npos)printf("i%d",atoi(t.c_str()+q+11)-20); } puts(""); } }
 DONE }
