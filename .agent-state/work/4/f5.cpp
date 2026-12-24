#include "tab.h"
#include "xpcol.h"
TheApp app;
struct XT : CMFCVisualManagerOfficeXP { using CMFCVisualManagerOfficeXP::m_bDrawLastTabLine; };
int main(){ START; char n[199]; const CRect r(20,12,95,30); auto&fr=*new Fr; fr.Create(0,L"f",WS_POPUP|WS_VISIBLE,CRect(10,20,310,220));
 auto looks=Looks(); auto m=looks[0].m; m->OnUpdateSystemColors(); KnownColors(); Use(m); ((XT*)m)->m_bDrawLastTabLine=0;
 for(int s:{0,3}){ Tabs&w=MakeTabs(&fr,s,0,5); w.fixed=1; w.area=CRect(17,12,217,40);
  for(int act:{0,3,4})for(int h=0;h<2;++h){ w.ShowTab(4,!h); w.SetActiveTab(act); for(int a=0;a<2;++a)for(int i=0;i<5;++i){ std::string t=Records([&](CDC*d){m->OnDrawTab(d,r,i,a,&w);}); printf("s%d act%d hid%d a%d tab%d %s\n",s,act,h,a,i,t.find("line 95,27")!=t.npos?"line":"-"); } } }
 DONE }
