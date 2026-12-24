#include "dv.h"
static LF*f; static LD*d,*s; static LPn*p,*q,*r,*x;
int main(int c,char**v){ Start(); g_log=false; f=MakeFrame(); p=MakePane(f,"p",101,200,300); q=MakePane(f,"q",102,150,120); r=MakePane(f,"r",103); x=MakePane(f,"x",104); g_log=true;
 CPaneDivider::m_pContainerManagerRTC=RUNTIME_CLASS(LM); CPaneDivider::m_pSliderRTC=RUNTIME_CLASS(LD); g_contRTC=RUNTIME_CLASS(LC);
 Try("make",[]{ d=new LD(TRUE,f); d->Create(2|WS_VISIBLE,CRect(200,0,204,300),f,1); d->SetPaneAlignment(CBRS_ALIGN_LEFT);  });
 Try("add",[]{ d->AddPane(p); p->SetDefaultPaneDivider(d->m_hWnd); L("div %s",N(p->GetDefaultPaneDivider()).c_str()); d->InsertPane(q,p,CBRS_ALIGN_BOTTOM); Show(); });
 Try("store q",[]{ d->StoreRecentDockSiteInfo(q); Show(); });
 Try("remove q",[]{ d->RemovePane(q); Show(); });
 Try("recent q",[]{ q->m_recentDockInfo; L("%s",N(d->AddRecentPane(q)).c_str()); Show(); });
 Try("hide",[]{ q->ShowWindow(SW_HIDE); d->OnShowPane(q,0); Show(); q->ShowWindow(SW_SHOW); d->OnShowPane(q,1); Show(); });
 Try("hide x",[]{ d->OnShowPane(x,0); d->OnShowPane(x,1); });
 Try("tab related",[]{ d->StoreRecentTabRelatedInfo(x,p); Show(); });
 Try("recent x",[]{ L("%s",N(d->AddRecentPane(x)).c_str()); Show(); });
 Try("recent x again",[]{ L("%s",N(d->AddRecentPane(x)).c_str()); Show(); });
 Try("recent r",[]{ L("%s",N(d->AddRecentPane(r)).c_str()); Show(); });
 Try("remove all",[]{ d->lm=true; d->RemovePane(q); d->RemovePane(p); d->RemovePane(x); L("last gone"); Show(); });
 Try("pump",[]{Pump();Show();});
 Try("release",[]{d->ReleaseEmptyPaneContainers();Show();});
 Try("pump",[]{Pump();Show();});
 End(); }
