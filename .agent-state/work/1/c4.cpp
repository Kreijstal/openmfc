#include "dv2.h"
int main(int c,char**v){ Start(); g_log=false; f=MakeFrame(700,500); p=MakePane(f,"p",101,200,300); Rtc(); 
 p->EnableDocking(CBRS_ALIGN_ANY); p->DockToFrameWindow(CBRS_ALIGN_LEFT); LD*d=Dv(p); g_log=true;
 L("site %s mgr %d",N(d->GetDockSiteFrameWnd()).c_str(),f->GetDockingManager()!=0); L("nodes %d refs %d empty %d",d->m_pContainerManager->GetNodeCount(),d->m_pContainerManager->GetTotalRefCount(),d->m_pContainerManager->IsEmpty()); d->RemovePane(p); L("nodes %d refs %d empty %d",d->m_pContainerManager->GetNodeCount(),d->m_pContainerManager->GetTotalRefCount(),d->m_pContainerManager->IsEmpty()); f->GetDockingManager()->RemovePaneFromDockManager(d,TRUE,FALSE,FALSE,0); End(); }
