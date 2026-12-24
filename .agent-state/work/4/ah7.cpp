#include "pch.h"
App app; Frame f;
struct Site:CAutoHideDockSite{ void PostNcDestroy()override{} };
int main(){ Start(); f.Make(); f.EnableDocking(CBRS_ALIGN_ANY); f.EnableAutoHidePanes(CBRS_ALIGN_ANY); f.ShowWindow(SW_SHOW); Pump(100);
 for(int v=0;v<3;++v){ auto*sp=new Site; Site&s=*sp; s.Create(WS_CHILD|WS_CLIPCHILDREN,CRect(100,100,120,400),&f,0); s.SetPaneAlignment(CBRS_ALIGN_LEFT);
 auto*b=new CMFCAutoHideBar; b->Create(0,WS_CHILD|WS_VISIBLE|CBRS_ALIGN_LEFT,CRect(0,0,10,10),&f,450+v,0,0); auto st=[&](const char*t){ P("%s parent site %d parentdocksite %d row %d framewnd %d owner %d\n",t,b->GetParent()==&s,b->GetParentDockSite()==&s,b->GetDockSiteRow()!=0,b->GetDockSiteFrameWnd()==&f,b->GetOwner()==&f); };
 st("created"); if(v==1){ b->SetParent(&s); st("SetParent"); b->OnAfterChangeParent(&s); st("OnAfter"); } if(v==2){ b->PrepareToDock(&s,DM_RECT); st("Prepare"); } s.DockPane(b,DM_RECT,0); st("docked"); }
 END; }
