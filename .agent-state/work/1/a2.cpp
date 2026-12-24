#include "dv.h"
static LF*f; static LD*d,*s; static LPn*p,*q,*r,*x;

static CPaneContainerManager* M(){ return d->m_pContainerManager; }
int main(int c,char**v){ Start(); g_log=false; f=MakeFrame(); p=MakePane(f,"p",101,200,300); q=MakePane(f,"q",102,150,120); r=MakePane(f,"r",103); x=MakePane(f,"x",104); g_log=true;
 CPaneDivider::m_pContainerManagerRTC=RUNTIME_CLASS(LM); CPaneDivider::m_pSliderRTC=RUNTIME_CLASS(LD);
 Try("no manager",[]{ LD*n=new LD; n->Create(2|WS_VISIBLE,CRect(200,0,204,300),f,1); BOOL b=5; CRect rc(1,2,3,4); HDWP h=0; CPoint o(5,5);
   Try("first",[=]{L("%s",N(n->GetFirstPane()).c_str());}); Try("chk",[=]{L("%d",n->CheckVisibility());}); Try("cfp",[=]{L("%d",n->DoesContainFloatingPane());}); Try("dyn",[=]{L("%d",n->DoesAllowDynInsertBefore());});
   Try("root",[=]{L("%s",RS(n->GetRootContainerRect()).c_str());}); Try("panes",[=]{CObList l; n->GetPanes(l); n->GetPaneDividers(l); L("%d",(int)l.GetCount());}); Try("find",[=]{BOOL b=5; CPaneContainer*c=n->FindPaneContainer(p,b);L("%d,%d",c!=0,b);}); Try("tab",[=]{L("%d",n->FindTabbedPane(3)!=0);});
   Try("add",[=]{n->AddPane(p); L("p div %s",N(p->GetDefaultPaneDivider()).c_str());}); Try("rem",[=]{n->RemovePane(p);}); Try("ins",[=]{n->InsertPane(p,q,CBRS_ALIGN_TOP);}); Try("repl",[=]{n->ReplacePane(p,q);}); Try("addrec",[=]{n->AddRecentPane(p);});
   Try("repos",[=]{CRect z(0,0,10,10);HDWP h=0;n->RepositionPanes(z,h);}); Try("show",[=]{n->OnShowPane(p,1);n->OnShowPane(p,0);}); Try("notify",[=]{n->NotifyAboutRelease();}); Try("rel",[=]{n->ReleaseEmptyPaneContainers();}); Try("store",[=]{n->StoreRecentDockSiteInfo(p);n->StoreRecentTabRelatedInfo(p,q);});
   Try("move",[=]{CPoint o(5,7); n->Move(o,1); n->Dump("m"); o=CPoint(5,7); n->Move(o,0); n->Dump("m");}); Try("calc",[=]{CRect z(1,2,3,4);BOOL t=7;CDockablePane*g=q; n->CalcExpectedDockedRect(p,CPoint(100,100),z,t,&g); L("%s %d %s",RS(z).c_str(),t,N(g).c_str());});
   Try("destroy",[=]{n->DestroyWindow();}); });
 g_log=false; g_ind=0; p->SetDefaultPaneDivider(0); g_log=true;
 Try("make",[]{ d=new LD(TRUE,f); d->Create(2|WS_VISIBLE,CRect(200,0,204,300),f,1); d->SetPaneAlignment(CBRS_ALIGN_LEFT); d->Dump("d"); });
 Try("empty",[]{ L("%s",N(d->GetFirstPane()).c_str()); L("%d",d->CheckVisibility()); L("%d",d->DoesContainFloatingPane()); L("%d",d->DoesAllowDynInsertBefore()); L("%s",RS(d->GetRootContainerRect()).c_str()); CObList l; d->GetPanes(l); d->GetPaneDividers(l); L("%d",(int)l.GetCount()); d->NotifyAboutRelease(); d->ReleaseEmptyPaneContainers(); d->StoreRecentDockSiteInfo(p); d->StoreRecentTabRelatedInfo(p,q); });
 Show();
 Try("add",[]{ d->AddPane(p); Show(); d->Dump("d"); });
 Try("ins",[]{ d->InsertPane(q,p,CBRS_ALIGN_BOTTOM); Show(); });
 Try("ins rect",[]{ CRect z(0,0,60,77); d->InsertPane(r,p,CBRS_ALIGN_LEFT,&z); Show(); });
 Try("ins bad",[]{ L("%d",d->InsertPane(x,p,0)); L("%d",d->InsertPane(x,x,CBRS_ALIGN_TOP)); Show(); });
 Try("ins null",[]{ L("%d",d->InsertPane(x,0,CBRS_ALIGN_TOP)); Show(); });
 Try("queries",[]{ L("%s",N(d->GetFirstPane()).c_str()); L("%d",d->CheckVisibility()); L("%d",d->DoesContainFloatingPane()); L("%d",d->DoesAllowDynInsertBefore()); L("%s",RS(d->GetRootContainerRect()).c_str()); CObList l,m; d->GetPanes(l); d->GetPaneDividers(m); L("%d %d",(int)l.GetCount(),(int)m.GetCount()); BOOL b=5; L("%d",d->FindPaneContainer(p,b)!=0); L("b%d",b); L("%d",d->FindPaneContainer(x,b)!=0); L("b%d",b); d->NotifyAboutRelease(); d->ReleaseEmptyPaneContainers(); Show();});
 Try("find null",[]{ BOOL b=5; L("%d",d->FindPaneContainer(0,b)!=0);});
 Try("store",[]{ d->StoreRecentDockSiteInfo(q); auto&i=q->m_recentDockInfo; L("%d %s %d %d %d",i.GetRecentDockedPercent(TRUE),RS(i.GetRecentDockedRect(TRUE)).c_str(),i.IsRecentLeftPane(TRUE),i.GetRecentPaneContainer(TRUE)!=0,(int)i.GetRecentListOfPanes(TRUE).GetCount());});
 Try("repos",[]{ CRect z(0,0,300,350);HDWP h=0; d->RepositionPanes(z,h); L("h %d",h!=0); Show();});
 Try("repos dwp",[]{ CRect z(0,0,250,330);HDWP h=BeginDeferWindowPos(8); d->RepositionPanes(z,h); L("h %d",h!=0); Show(); EndDeferWindowPos(h); Show();});
 Try("repos small",[]{ CRect z(0,0,10,10);HDWP h=0; d->RepositionPanes(z,h); L("%s h %d",RS(z).c_str(),h!=0); Show();});
 Try("repos back",[]{ CRect z(0,0,250,330);HDWP h=0; d->RepositionPanes(z,h);Show();});
 Try("show",[]{ L("%d",q->ShowWindow(SW_HIDE)); d->OnShowPane(q,0); Show(); q->ShowWindow(SW_SHOW); d->OnShowPane(q,1); Show();});
 Try("hide all",[]{ for(auto*w:{p,q,r})w->ShowWindow(SW_HIDE); d->OnShowPane(q,0); Show(); L("chk %d",d->CheckVisibility()); Show(); for(auto*w:{p,q,r})w->ShowWindow(SW_SHOW); d->OnShowPane(q,1); Show(); L("chk %d",d->CheckVisibility()); Show();});
 Try("replace",[]{ d->ReplacePane(q,x); Show(); d->ReplacePane(x,q); Show(); });
 Try("remove",[]{ d->RemovePane(q); Show(); d->RemovePane(q); d->RemovePane(x); Show(); });
 Try("recent",[]{ L("%s",N(d->AddRecentPane(q)).c_str()); Show(); L("%s",N(d->AddRecentPane(x)).c_str()); Show();});
 Try("remove all",[]{ d->RemovePane(q); d->RemovePane(p); d->RemovePane(r); Show(); });
 End(); }
