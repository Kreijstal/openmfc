#include "pch.h"
#include "ahbar.h"
App app; Frame f;
struct Site:CAutoHideDockSite{ void PostNcDestroy()override{} };
int main(){ Start(); f.Make(); f.EnableDocking(CBRS_ALIGN_ANY); f.EnableAutoHidePanes(CBRS_ALIGN_ANY); f.ShowWindow(SW_SHOW); Pump(100);
 int id=300; for(DWORD al:{CBRS_ALIGN_LEFT,CBRS_ALIGN_RIGHT,CBRS_ALIGN_TOP}) for(int v=0;v<6;++v){ P("%x variant last %d rect %d\n",al,v&1,v/2); auto*sp=new Site; Site&s=*sp; s.Create(WS_CHILD|WS_VISIBLE|WS_CLIPCHILDREN,al==CBRS_ALIGN_TOP?CRect(100,100,400,120):CRect(100,100,120,400),&f,0); s.SetPaneAlignment(al);
  for(int i=0;i<3;++i){ auto*b=new Bar; b->Create(0,WS_CHILD|WS_VISIBLE|al,CRect(0,0,10,10),&f,++id,0,0); b->SetParent(&s); auto*p=new CDockablePane; p->Create(L"Pane",&f,CRect(0,0,120,120),TRUE,++id,WS_CHILD|CBRS_LEFT|CBRS_FLOAT_MULTI); b->SetPaneAlignment(al); b->AddAutoHideWindow(p,al); lb=i>0; if(!i)s.DockPane(b,DM_RECT,0); else{ auto*r=(CDockingPanesRow*)s.GetDockSiteRowsList().GetHead(); CRect rc(20,40,60,70); s.ClientToScreen(rc); CRect e(0,0,0,0); P(" add %d\n",i); r->AddPane(b,DM_RECT,v/2==0?0:v/2==1?(LPCRECT)rc:(LPCRECT)e,v&1); lb=false; } b->m_nCount=i; }
  lb=false; auto*r=(CDockingPanesRow*)s.GetDockSiteRowsList().GetHead(); P(" h %d\n",r->GetRowHeight()); for(POSITION q=r->GetPaneList().GetHeadPosition();q;){ auto*x=(CPane*)r->GetPaneList().GetNext(q); P(" [%d]",x->m_nCount); R("",In(x,&s)); } 
 s.ShowWindow(SW_HIDE); } END; }
