#include "dv.h"
static LF*f; static LPn*p,*q,*r,*x; static HWND hd;
static LD* Dv(CDockablePane*p){ return (LD*)p->GetDefaultPaneDivider(); }
static void SS(const char*t){ L("== %s",t); Show(); CObList l; ((CDockingManager*)f->GetDockingManager())->GetPaneList(l,FALSE,0,TRUE); std::string s; for(POSITION i=l.GetHeadPosition();i;)s+=N(l.GetNext(i))+" "; L("list %s",s.c_str()); }
int main(int c,char**v){ Start(); g_log=false; f=MakeFrame(700,500); p=MakePane(f,"p",101,200,300); q=MakePane(f,"q",102,150,120); r=MakePane(f,"r",103); x=MakePane(f,"x",104); g_log=true;
 CPaneDivider::m_pContainerManagerRTC=RUNTIME_CLASS(LM); CPaneDivider::m_pSliderRTC=RUNTIME_CLASS(LD); g_contRTC=RUNTIME_CLASS(LC);
 Try("dock p",[]{ (p->EnableDocking(CBRS_ALIGN_ANY),p->DockToFrameWindow(CBRS_ALIGN_LEFT)); Pump(); SS("p"); Dv(p)->Dump("dp"); });
 Try("dock q below",[]{ L("%d",q->DockToWindow(p,CBRS_ALIGN_BOTTOM)); Pump(); SS("q"); });
 Try("dock x top",[]{ x->EnableDocking(CBRS_ALIGN_ANY); L("%d",x->DockToFrameWindow(CBRS_ALIGN_TOP)); Pump(); SS("x"); Dv(x)->Dump("dx"); hd=Dv(x)->m_hWnd; });
 Try("hide q",[]{ q->ShowPane(0,0,0); Pump(); SS("q hid"); q->ShowPane(1,0,0); Pump(); SS("q shown"); });
 Try("hide x",[]{ x->ShowPane(0,0,0); Pump(); SS("x hid"); x->ShowPane(1,0,0); Pump(); SS("x shown"); });
 Try("float x",[]{ x->FloatPane(CRect(300,300,400,400)); Pump(); SS("x fl"); L("win %d",IsWindow(hd)); });
 Try("float q",[]{ q->FloatPane(CRect(300,300,400,400)); Pump(); SS("q fl");  });
 Try("dock back x",[]{ x->DockToRecentPos(); Pump(); SS("x back"); });
 Try("dock back q",[]{ q->DockToRecentPos(); Pump(); SS("q back"); });
 Try("destroy x",[]{ hd=Dv(x)?Dv(x)->m_hWnd:0; x->DestroyWindow(); Pump(); SS("x gone"); L("win %d",IsWindow(hd)); });
 Try("destroy q",[]{ q->DestroyWindow(); Pump(); SS("q gone"); });
 Try("destroy p",[]{ hd=Dv(p)?Dv(p)->m_hWnd:0; p->DestroyWindow(); Pump(); SS("p gone"); L("win %d",IsWindow(hd)); });
 End(); }
