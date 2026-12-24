#include "pch.h"
#include "ahbar.h"
App app; Frame f;
struct RowX:CDockingPanesRow{ using CDockingPanesRow::CalcLastPaneOffset; };
struct Site:CAutoHideDockSite{ using CAutoHideDockSite::m_nOffsetLeft; void PostNcDestroy()override{} };
int main(){ Start(); f.Make(); f.EnableDocking(CBRS_ALIGN_ANY); f.EnableAutoHidePanes(CBRS_ALIGN_ANY); f.ShowWindow(SW_SHOW); Pump(100);
 for(int v=0;v<2;++v){ P("variant parent %d hide %d style %d\n",v&1,(v>>1)&1,(v>>2)&1); auto*sp=new Site; Site&s=*sp; s.Create(WS_CHILD|((v&2)?0:WS_VISIBLE)|WS_CLIPCHILDREN,CRect(100,100,120,400),&f,0); s.SetPaneAlignment(CBRS_ALIGN_LEFT);
  for(int i=0;i<3;++i){ auto*p=new CDockablePane; p->Create(L"Pane",&f,CRect(0,0,120,120),TRUE,300+v*10+i,WS_CHILD|CBRS_LEFT|CBRS_FLOAT_MULTI); auto*b=new Bar; b->Create(0,WS_CHILD|WS_VISIBLE|CBRS_ALIGN_LEFT,CRect(0,0,10,10),&f,450+v*10+i,0,0); if(v&1)b->SetParent(&s); b->AddAutoHideWindow(p,CBRS_ALIGN_LEFT); if(v&4)b->SetWindowPos(0,0,0,18,41,SWP_NOMOVE,0); if(v&4)b->SetPaneStyle(0x56001f00); if(v&2)s.ShowWindow(SW_HIDE); b->m_nCount=i; if(v&1){b->m_bFirstInGroup=b->m_bLastInGroup=1;} if(v&4)b->SetActiveInGroup(TRUE); P(" bar%d",i); R("",In(b,&f)); if(s.GetDockSiteRowsList().GetCount()){ auto*r=(CDockingPanesRow*)s.GetDockSiteRowsList().GetHead(); CPane*t=(CPane*)r->GetPaneList().GetTail(); CRect w; b->GetWindowRect(w); CRect tr; t->GetWindowRect(tr); R(" tail",tr); P(" lastoffset %d\n",((RowX*)r)->CalcLastPaneOffset()); R(" new",w); P(" tail->IsLeftOf(new) %d %d\n",t->IsLeftOf(w,true),t->IsLeftOf(w,false)); } lb=true; s.DockPane(b,DM_RECT,0); lb=false; P(" vis site %d",(s.GetStyle()&WS_VISIBLE)!=0);
   auto*r=(CDockingPanesRow*)s.GetDockSiteRowsList().GetHead(); for(POSITION q=r->GetPaneList().GetHeadPosition();q;){ auto*x=(CPane*)r->GetPaneList().GetNext(q); P(" [%d]",x->m_nCount); R("",In(x,&s)); } }
 s.ShowWindow(SW_HIDE); } END; }
