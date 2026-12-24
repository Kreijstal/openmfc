#include "tt.h"
struct RBt:CMFCRibbonButton{ BOOL dt=TRUE; RBt(int a=0,int b=0):CMFCRibbonButton(5,L"rib",a,b){} CSize GetImageSize(RibbonImageType t)const override{ P(" size?%d",t); return CSize(16,16);} BOOL IsDrawTooltipImage()const override{ return dt; } void DrawImage(CDC*d,RibbonImageType t,CRect r)override{ P(" draw?%d",t);} };
struct Tb:CMFCToolBar{ int HitTest(CPoint p)override{ P("  tb.hit\n"); return 0;} };
int main(){ BEGIN
 { Tip t; t.Create(f); CMFCToolTipInfo i; i.m_bBalloonTooltip=TRUE; t.SetParams(&i); WR("late balloon",t); t.SetDescription(L"d"); gLog=true; Track(t,*f,L"Lab"); gLog=false; WR("late balloon",t); Untrack(t,*f); t.SetParams(0); WR("back",t); t.DestroyWindow(); }
 { CMFCToolTipInfo i; i.m_bBalloonTooltip=TRUE; Tip t(&i); t.Create(f); t.SetParams(0); WR("balloon off",t); t.DestroyWindow(); }
 { Tip t; RBt b; b.dt=FALSE; t.SetHotRibbonButton(&b); CSize s=t.CMFCToolTipCtrl::GetIconSize(); P("no tooltip image %d %d type %d draw %d\n",s.cx,s.cy,t.m_nRibbonImageType,t.CMFCToolTipCtrl::OnDrawIcon(0,CRect(1,1,2,2))); HICON ic=LoadIcon(0,IDI_APPLICATION); CMFCRibbonButton h(6,L"x",ic,FALSE,ic); t.SetHotRibbonButton(&h); s=t.CMFCToolTipCtrl::GetIconSize(); P("icon button %d %d type %d\n",s.cx,s.cy,t.m_nRibbonImageType); t.m_pRibbonButton=0; }
 static Tb tb; tb.Create(f); tb.InsertButton(CMFCToolBarButton(1000,0,L"b")); { Tip t; t.Create(&tb); RBt b; t.SetHotRibbonButton(&b); t.SetDescription(L"d"); gLog=true; Track(t,tb,L"Lab"); gLog=false; P("\n"); Mem(t); Untrack(t,tb); t.DestroyWindow(); }
 { Tip t; t.Create(&tb); t.m_Params.m_bDrawIcon=FALSE; t.SetDescription(L"d"); gLog=true; Track(t,tb,L"Lab"); gLog=false; Mem(t); t.DestroyWindow(); }
 { Tip t; P("no window: "); LRESULT r=5; NMHDR n{}; t.OnPop(&n,&r); P("%ld\n",(long)r); }
 { CMFCToolTipInfo a; a.m_nGradientAngle=33; a.m_clrFill=1; CMFCToolTipInfo b; b=a; P("%d %ld\n",b.m_nGradientAngle,b.m_clrFill); P("class %hs %d\n",RUNTIME_CLASS(CMFCToolTipCtrl)->m_lpszClassName,RUNTIME_CLASS(CMFCToolTipCtrl)->m_nObjectSize); CObject*o=RUNTIME_CLASS(CMFCToolTipCtrl)->CreateObject(); P("created %d\n",o&&o->IsKindOf(RUNTIME_CLASS(CToolTipCtrl))); delete o; }
 { // the manager
  CTooltipManager*m=app.m_pMainWnd?((CWinAppEx*)0,(CTooltipManager*)0):0; }
 END; }
