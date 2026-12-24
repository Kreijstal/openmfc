#include "tab.h"
TheApp app;
int main(){ START; static M m; Watch(&m); char n[199]; auto&fr=*new Fr; fr.Create(0,L"f",WS_POPUP|WS_VISIBLE,CRect(0,0,300,200)); KnownColors();
 for(int wd:{240,130,90})for(int act=0;act<3;++act)for(int f=-1;f<3;++f){ Tabs&w=MakeTabs(&fr,4,0); w.SetWindowPos(0,0,0,wd,90,0); w.SetActiveTab(act); w.EnsureVisible(act); w.fixed=1; w.first=f; w.CMFCTabCtrl::GetTabsRect(w.area); printf("w%d active%d first%d real %d:",wd,act,f,w.CMFCTabCtrl::GetFirstVisibleTabNum()); for(int i=0;i<3;++i){ CRect q; w.GetTabRect(i,q); CallLog().clear(); std::string t=Records([&](CDC*d){m.OnDrawTab(d,CRect(33,5,64,29),i,0,&w);}); int k=0; size_t p=0; while((p=t.find("record29",p))!=t.npos){++k;p+=5;} printf(" tab%d[%d..%d] %d%s",i,(int)q.left,(int)q.right,k,CallLog().find("FIRST")!=std::string::npos?"F":""); } puts(""); }
 DONE }
