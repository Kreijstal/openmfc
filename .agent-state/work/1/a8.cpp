#include "dv2.h"
static void Du(LD*d,const char*t){ L("%s min %d max %d step %d capt %d last%s bounds%s ah %d win %s vis %d al %lx",t,d->m_nMinOffset,d->m_nMaxOffset,d->m_nStep,d->m_bCaptured,RS(d->m_rectLastDragRect).c_str(),RS(d->m_rectDragBounds).c_str(),d->m_bAutoHideMode,WRS(d),(d->GetStyle()&WS_VISIBLE)!=0,d->CBasePane::GetCurrentAlignment()); }
static void Wait(int ms){ DWORD e=GetTickCount()+ms; while(GetTickCount()<e){Pump();Sleep(5);} }
#define Q(z) {g_log=false; z; g_log=true;}
int main(int c,char**v){ Start(); g_log=false; f=MakeFrame(700,500); p=MakePane(f,"p",101,200,300); q=MakePane(f,"q",102,150,120); r=0; x=MakePane(f,"x",104); Rtc();
 f->EnableAutoHidePanes(CBRS_ALIGN_ANY); (p->EnableDocking(CBRS_ALIGN_ANY),p->DockToFrameWindow(CBRS_ALIGN_LEFT)); q->DockToWindow(p,CBRS_ALIGN_BOTTOM); Pump();
 g_log=true;
 Try("step stop",[]{ LD*a=Dv(p); g_step=10; for(int m:{8,17,-17,-23}){ Q(MouseAt(a,WM_LBUTTONDOWN,2,3)); Q(MouseAt(a,WM_MOUSEMOVE,2+m,3)); Q(a->StopTracking(TRUE)); L("%d",m); Du(a,"s");} LD*b=Inner(2); for(int m:{8,17,-17,-23}){ Q(MouseAt(b,WM_LBUTTONDOWN,2,3)); Q(MouseAt(b,WM_MOUSEMOVE,2,2+m)); Q(b->StopTracking(TRUE)); L("%d",m); Du(b,"s");}  g_step=0; });
 for(DWORD al:{CBRS_ALIGN_LEFT,CBRS_ALIGN_RIGHT,CBRS_ALIGN_TOP,CBRS_ALIGN_BOTTOM}) Try("autohide",[=]{ L("al %lx",al); g_log=false; x->ShowWindow(SW_SHOWNA); x->EnableDocking(CBRS_ALIGN_ANY); x->DockToFrameWindow(al); Pump(); g_log=true; x->ToggleAutoHide(); LD*a=Dv(x); L("div %s",N(a).c_str()); Du(a,"ah"); a->Dump("ah"); 
   Q(x->Slide(TRUE,TRUE); Wait(600)); L("x %s vis %d",WRS(x),x->IsWindowVisible()); Du(a,"out");
   int dx=al==CBRS_ALIGN_LEFT||al==CBRS_ALIGN_RIGHT?1:0; int sg=al==CBRS_ALIGN_LEFT||al==CBRS_ALIGN_TOP?1:-1;
   MouseAt(a,WM_LBUTTONDOWN,2,2); Du(a,"d"); Q(MouseAt(a,WM_MOUSEMOVE,2+dx*sg*30,2+!dx*sg*30)); Du(a,"m"); L("trk"); Tr("m"); MouseAt(a,WM_LBUTTONUP,2+dx*sg*30,2+!dx*sg*30); Du(a,"u"); L("x %s vis %d",WRS(x),x->IsWindowVisible()); CSize z=a->CalcFixedLayout(1,1);
   CPoint o(5,6); a->Move(o,0); Du(a,"mv"); L("x %s vis %d",WRS(x),x->IsWindowVisible());
   a->CheckVisibility(); L("dyn %d float %d",a->DoesAllowDynInsertBefore(),a->DoesContainFloatingPane()); a->OnShowPane(x,0); Du(a,"sh"); a->OnShowPane(x,1);
   Q(MouseAt(a,WM_LBUTTONDOWN,2,2); MouseAt(a,WM_MOUSEMOVE,1000*sg,1000*sg)); Du(a,"far"); Q(MouseAt(a,WM_MOUSEMOVE,-1000*sg,-1000*sg)); Du(a,"far"); a->StopTracking(1);  Du(a,"far"); L("x %s",WRS(x));
   x->ToggleAutoHide(); Pump(); L("div %s",N(Dv(x)).c_str()); });
 End(); }
