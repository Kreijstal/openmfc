#include "dv2.h"
int main(int c,char**v){ Start(); g_log=false; f=MakeFrame(700,500); p=MakePane(f,"p",101,200,300); q=MakePane(f,"q",102); Rtc(); 
 CWnd pl; pl.Create(0,L"x",WS_CHILD,CRect(0,0,300,300),f,55); g_names[&pl]="plain"; q->EnableDocking(CBRS_ALIGN_ANY); q->FloatPane(CRect(100,100,300,300)); CWnd*mini=q->GetParentMiniFrame(); g_names[mini]="mini"; g_log=true;
 LD*n=new LD(TRUE,f);  for(CWnd*w:{(CWnd*)f,&pl,mini}) for(int def=0;def<2;++def){ LD*n=new LD(def,0); n->CreateEx(0,2,CRect(0,0,4,40),w,-1,0); L("%s: site %s mini %s",N(w).c_str(),N(n->GetDockSiteFrameWnd()).c_str(),N(n->GetParentMiniFrame()).c_str()); n->DestroyWindow(); }
 g_log=false; p->EnableDocking(CBRS_ALIGN_ANY); p->DockToFrameWindow(CBRS_ALIGN_LEFT); q->DockToWindow(p,CBRS_ALIGN_TOP); LD*d=Dv(p); g_log=true; L("edge %s",N(d->GetDockSiteFrameWnd()).c_str()); CObList l; d->GetPaneDividers(l); if(l.GetCount())L("inner %s",N(((LD*)l.GetHead())->GetDockSiteFrameWnd()).c_str());
 End(); }
