#include "tab.h"
TheApp app;
int main(){ START; static M m; Watch(&m); char n[199];
 auto&fr=*new Fr; fr.Create(0,L"f",WS_POPUP|WS_VISIBLE,CRect(0,0,300,200)); 
 for(int s:{0,1,4,5,6})for(int l=0;l<2;++l){ Tabs&w=MakeTabs(&fr,s,l); if(s==4)w.SetWindowPos(0,0,0,130,90,0); CRect q; w.GetTabsRect(q); printf("%d %d tabs %d,%d,%d,%d height %d border %d\n",s,l,RC(q),w.GetTabsHeight(),w.GetTabBorderSize()); for(int i=0;i<3;++i){ w.GetTabRect(i,q); printf("  tab%d %d,%d,%d,%d\n",i,RC(q)); } 
  if(s==4||s==5) for(int hh:{12,17,22,23,30}) for(int i=0;i<3;++i){ std::string t=Records([&](CDC*d){ m.OnDrawTab(d,CRect(30,20,95,20+hh),i,0,&w); }); printf("h%d tab%d:",hh,i); size_t p=0; while((p=t.find("record29:",p))!=t.npos){ size_t e=t.find('\n',p); printf(" [%s]",t.substr(p+10,e-p-10).c_str()); p=e; } puts(""); } }
 DONE }
