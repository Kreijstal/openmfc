#include "dv2.h"
int main(int c,char**v){ Start(); g_log=false; f=MakeFrame(700,500); p=MakePane(f,"p",101,200,300); q=MakePane(f,"q",102,150,120); r=MakePane(f,"r",103); x=MakePane(f,"x",104); Rtc();
 g_log=true;
 Try("last",[]{ (r->EnableDocking(CBRS_ALIGN_ANY),r->DockToFrameWindow(CBRS_ALIGN_LEFT)); hd=Dv(r)->m_hWnd; Dv(r)->lm=true; r->DestroyWindow(); Pump(); SS("r gone"); L("win %d",IsWindow(hd)); CObList l; f->GetDockingManager()->GetPaneList(l,0,0,1); L("%d",(int)l.GetCount()); });
 g_log=false; (p->EnableDocking(CBRS_ALIGN_ANY),p->DockToFrameWindow(CBRS_ALIGN_LEFT)); q->DockToWindow(p,CBRS_ALIGN_BOTTOM); x->EnableDocking(CBRS_ALIGN_ANY); x->DockToFrameWindow(CBRS_ALIGN_RIGHT); Pump(); g_log=true;
 LD*a=Dv(p),*b=Inner(3),*e=Dv(x); 
 SS("start"); a->Dump("a"); b->Dump("b"); e->Dump("e");
 for(LD*d:{a,b,e}) { Try("track",[=]{ MouseAt(d,WM_LBUTTONDOWN,2,3); d->Dump("down"); L("cap %d",GetCapture()==d->m_hWnd); Tr("down"); MouseAt(d,WM_MOUSEMOVE,12,13); d->Dump("move"); Tr("move"); MouseAt(d,WM_MOUSEMOVE,32,-23); d->Dump("move"); Tr("move"); MouseAt(d,WM_MOUSEMOVE,-700,-700); d->Dump("move"); Tr("move"); MouseAt(d,WM_MOUSEMOVE,700,700); d->Dump("move"); Tr("move"); MouseAt(d,WM_MOUSEMOVE,22,23); MouseAt(d,WM_LBUTTONUP,22,23); d->Dump("up"); Tr("up"); L("cap %d",GetCapture()==d->m_hWnd); Pump(); SS("done"); }); }
 End(); }
