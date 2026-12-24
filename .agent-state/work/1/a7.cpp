#include "dv2.h"
static std::string U(LD*d){ return WRS(d); }
static void Du(LD*d,const char*t){ L("%s min %d max %d step %d capt %d last%s bounds%s hot %d,%d %d,%d win %s",t,d->m_nMinOffset,d->m_nMaxOffset,d->m_nStep,d->m_bCaptured,RS(d->m_rectLastDragRect).c_str(),RS(d->m_rectDragBounds).c_str(),d->m_ptHotTotal.x,d->m_ptHotTotal.y,d->m_ptHotDrag.x,d->m_ptHotDrag.y,WRS(d)); }
int main(int c,char**v){ Start(); g_log=false; f=MakeFrame(700,500); p=MakePane(f,"p",101,200,300); q=MakePane(f,"q",102,150,120); r=0; x=MakePane(f,"x",104); Rtc();
 (p->EnableDocking(CBRS_ALIGN_ANY),p->DockToFrameWindow(CBRS_ALIGN_LEFT)); q->DockToWindow(p,CBRS_ALIGN_BOTTOM); x->EnableDocking(CBRS_ALIGN_ANY); x->DockToFrameWindow(CBRS_ALIGN_RIGHT); Pump();
 static LD*a=Dv(p),*b=Inner(2),*e=Dv(x);
 #define Q(z) {g_log=false; z; g_log=true;}
 g_log=true;
 Try("click only",[]{ Q(MouseAt(a,WM_LBUTTONDOWN,0,3)); Du(a,"d"); MouseAt(a,WM_LBUTTONUP,0,3); Du(a,"u"); });
 Try("down+up elsewhere",[]{ Q(MouseAt(a,WM_LBUTTONDOWN,0,3)); MouseAt(a,WM_LBUTTONUP,30,3); Du(a,"u"); });
 Try("msg pos differs from cursor",[]{ Q(MouseAt(a,WM_LBUTTONDOWN,0,3)); a->SendMessage(WM_MOUSEMOVE,1,MAKELPARAM(50,3)); Du(a,"m"); a->SendMessage(WM_LBUTTONUP,0,MAKELPARAM(80,3)); Du(a,"u"); });
 for(int st:{10,37,1,-5}) Try("step",[=]{ g_step=st; Q(MouseAt(a,WM_LBUTTONDOWN,2,3)); Du(a,"d"); for(int m:{3,8,12,16,25,38,60,-3,-8,-12,-40,1000,-1000}){ Q(MouseAt(a,WM_MOUSEMOVE,m,3)); L("at %d",m); Du(a,"m"); } a->StopTracking(FALSE); Du(a,"s"); });
 for(int st:{10,37}) Try("step inner",[=]{ g_step=st; Q(MouseAt(b,WM_LBUTTONDOWN,2,2)); Du(b,"d"); for(int m:{3,8,12,16,25,38,60,-3,-8,-12,-40,1000,-1000}){ Q(MouseAt(b,WM_MOUSEMOVE,2,m)); L("at %d",m); Du(b,"m"); } b->StopTracking(FALSE); Du(b,"s"); });
 for(int st:{10,37}) Try("step right",[=]{ g_step=st; Q(MouseAt(e,WM_LBUTTONDOWN,2,2)); Du(e,"d"); for(int m:{3,8,12,16,25,38,60,-3,-8,-12,-40,1000,-1000}){ Q(MouseAt(e,WM_MOUSEMOVE,m,2)); L("at %d",m); Du(e,"m"); } e->StopTracking(FALSE); Du(e,"s"); });
 g_step=0;
 for(auto mm:{CPoint(0,0),CPoint(50,20),CPoint(-10,-5),CPoint(5,100),CPoint(-1,1)}) Try("minmax",[=]{ g_mm=true; g_mi=mm.x;g_mx=mm.y; MouseAt(a,WM_LBUTTONDOWN,2,3); Du(a,"d"); L("cap %d",GetCapture()==a->m_hWnd); for(int m:{3,40,-40}){ Q(MouseAt(a,WM_MOUSEMOVE,m,3)); Du(a,"m"); } a->StopTracking(FALSE); Du(a,"s"); if(GetCapture())ReleaseCapture(); });
 g_mm=false;
 Try("move without capture",[]{ MouseAt(a,WM_MOUSEMOVE,20,3); Du(a,"m"); MouseAt(a,WM_LBUTTONUP,20,3); a->StopTracking(TRUE); a->StopTracking(FALSE); Du(a,"m");});
 Try("cancel",[]{ Q(MouseAt(a,WM_LBUTTONDOWN,2,3)); Q(MouseAt(a,WM_MOUSEMOVE,22,3)); a->SendMessage(WM_CANCELMODE); Du(a,"c"); L("cap %d tr %d",GetCapture()==a->m_hWnd,a->m_pWndTrack!=0); });
 Try("capture lost",[]{ Q(MouseAt(a,WM_LBUTTONDOWN,2,3)); Q(MouseAt(a,WM_MOUSEMOVE,22,3)); a->lm=true; f->SetCapture(); a->lm=false; Du(a,"c"); L("tr %d",a->m_pWndTrack!=0); MouseAt(a,WM_MOUSEMOVE,32,3); Du(a,"m"); L("cap %s",N(CWnd::GetCapture()).c_str()); ReleaseCapture(); a->StopTracking(FALSE); });
 Try("escape",[]{ Q(MouseAt(a,WM_LBUTTONDOWN,2,3)); Q(MouseAt(a,WM_MOUSEMOVE,22,3)); a->SendMessage(WM_KEYDOWN,VK_ESCAPE); Du(a,"c"); a->StopTracking(FALSE);});
 Try("double down",[]{ Q(MouseAt(a,WM_LBUTTONDOWN,2,3)); Q(MouseAt(a,WM_MOUSEMOVE,22,3)); MouseAt(a,WM_LBUTTONDOWN,22,3); Du(a,"c"); L("tr %d",a->m_pWndTrack!=0); a->StopTracking(FALSE); L("tr %d",a->m_pWndTrack!=0); });
 Try("Move ret",[]{ g_ret=7; CPoint o(3,4); a->Move(o,1); L("%d,%d %s",o.x,o.y,U(a).c_str()); o=CPoint(3,4); b->Move(o,1); L("%d,%d %s",o.x,o.y,U(b).c_str()); g_ret=0; o=CPoint(3,4); b->Move(o,1); L("%d,%d %s",o.x,o.y,U(b).c_str()); g_ret=-99999; });
 Try("Move noadj",[]{ CPoint o(3,4); a->Move(o,0); L("%d,%d %s",o.x,o.y,U(a).c_str());Show(); o=CPoint(3,4); b->Move(o,0); L("%d,%d %s",o.x,o.y,U(b).c_str()); Show(); });
 Try("Move far",[]{ CPoint o(2000,2000); b->Move(o,1); L("%d,%d %s",o.x,o.y,U(b).c_str());Show(); o=CPoint(-2000,-2000); b->Move(o,1); L("%d,%d %s",o.x,o.y,U(b).c_str());Show(); o=CPoint(0,200);b->Move(o,1); o=CPoint(2000,2000); a->Move(o,1); L("%d,%d %s",o.x,o.y,U(a).c_str()); Show(); o=CPoint(-2000,-2000); a->Move(o,1); L("%d,%d %s",o.x,o.y,U(a).c_str()); Show(); });
 End(); }
