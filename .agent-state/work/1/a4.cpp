#include "dv.h"
static LF*f; static LD*d,*s; static LPn*p,*q,*r,*x; static HWND hd;
static void St(const char*t){ L("%s: win %d vis %d",t,::IsWindow(hd),(::GetWindowLong(hd,GWL_STYLE)&WS_VISIBLE)!=0); if(::IsWindow(hd)&&d->m_pContainerManager) L("  nodes %d refs %d",d->m_pContainerManager->GetNodeCount(),d->m_pContainerManager->GetTotalRefCount()); }
static void Make(DWORD al=CBRS_ALIGN_LEFT){ d=new LD(TRUE,f); d->Create(2|WS_VISIBLE,CRect(200,0,204,300),f,1); d->SetPaneAlignment(al); hd=d->m_hWnd; for(LPn*w:{p,q,r,x}){ w->SetDefaultPaneDivider(d->m_hWnd); w->ShowWindow(SW_SHOWNA);} d->lm=true; }
int main(int c,char**v){ Start(); g_log=false; f=MakeFrame(); p=MakePane(f,"p",101,200,300); q=MakePane(f,"q",102,150,120); r=MakePane(f,"r",103); x=MakePane(f,"x",104); g_log=true;
 CPaneDivider::m_pContainerManagerRTC=RUNTIME_CLASS(LM); CPaneDivider::m_pSliderRTC=RUNTIME_CLASS(LD); g_contRTC=RUNTIME_CLASS(LC);
 Try("one",[]{ Make(); d->AddPane(p); d->RemovePane(p); St("a"); Pump(); St("b"); if(IsWindow(hd)){d->NotifyAboutRelease(); St("c"); d->ReleaseEmptyPaneContainers(); St("d"); Pump(); St("e");} if(IsWindow(hd))d->DestroyWindow(); });
 Try("two",[]{ Make(); d->AddPane(p); d->InsertPane(q,p,CBRS_ALIGN_LEFT); d->RemovePane(p); d->RemovePane(q); St("a"); Pump(); St("b"); if(IsWindow(hd)){d->NotifyAboutRelease(); St("c"); d->ReleaseEmptyPaneContainers(); St("d"); Pump(); St("e");} if(IsWindow(hd))d->DestroyWindow(); });
 Try("two recent",[]{ Make(); d->AddPane(p); d->InsertPane(q,p,CBRS_ALIGN_LEFT); d->StoreRecentDockSiteInfo(q);  d->RemovePane(p); d->RemovePane(q); St("a"); Pump(); St("b"); Show(); if(IsWindow(hd)){d->NotifyAboutRelease(); St("c"); d->ReleaseEmptyPaneContainers(); St("d"); Pump(); St("e"); L("rec %s",N(d->AddRecentPane(q)).c_str()); Show(); St("f"); d->DestroyWindow(); } });
 Try("root recent",[]{ Make(); d->AddPane(p); d->StoreRecentDockSiteInfo(p);  d->RemovePane(p); St("a"); Show(); L("rec %s",N(d->AddRecentPane(p)).c_str()); Show(); St("f"); d->DestroyWindow();  });
 Try("both recent",[]{ Make(); d->AddPane(p); d->InsertPane(q,p,CBRS_ALIGN_LEFT);d->InsertPane(r,q,CBRS_ALIGN_LEFT); d->StoreRecentDockSiteInfo(x); d->StoreRecentTabRelatedInfo(x,r); L("%s",N(x->m_recentDockInfo.GetRecentTabContainer(1)).c_str());  x->m_recentDockInfo.StoreDockInfo((CPaneContainer*)d->FindPaneContainer(p,*new BOOL),0); Show(); g_log=true; L("rec %s",N(d->AddRecentPane(x)).c_str()); d->DestroyWindow();  });
 Try("last hidden",[]{ Make(); d->AddPane(p); p->ShowWindow(SW_HIDE); d->OnShowPane(p,0); St("a"); d->RemovePane(p); St("b"); });
 End(); }
