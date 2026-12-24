#include "cl.h"
std::function<void(const char*)> snap=[](const char*){};
struct Q:LgP{ void AdjustPaneToPaneContainer(CPaneDivider*v)override{ snap("adj<"); CDockablePane::AdjustPaneToPaneContainer(v); snap("adj>"); } void AdjustDockingLayout(HDWP h=0){ snap("adl<"); CDockablePane::AdjustDockingLayout(h); snap("adl>"); } };
struct GG2:LD{};
int wmain(){ Frame f; Init(f); UseLog(); logOn=false; Q a,b,c; a.Make(&f,L"A",100); b.Make(&f,L"B",101); c.Make(&f,L"C",102); f.DockPane(&a); b.DockToWindow(&a,CBRS_ALIGN_BOTTOM); Pump();
 auto T=[&](Pane&p){CRect r=InF(f,p);printf(" %S%s(%d..%d,%d..%d)p%d",(LPCWSTR)p.nm,p.IsVisible()?"":"-",r.left,r.right,r.top,r.bottom,p.m_nLastPercent);};
 CPaneDivider*in=0; for(CWnd*w=f.GetWindow(GW_CHILD);w;w=w->GetWindow(GW_HWNDNEXT)){CWnd*q=CWnd::FromHandlePermanent(*w); if(q&&q->IsKindOf(RUNTIME_CLASS(CPaneDivider))&&!((CPaneDivider*)q)->IsDefault())in=(CPaneDivider*)q;}
 snap=[&](const char*t){ printf("  %s",t); T(a);T(b); if(c.IsDocked()&&c.IsVisible())T(c); CRect r=InF(f,*in); printf(" d(%d)%d\n",r.top,(in->GetStyle()&WS_VISIBLE)!=0); };
 for(int s:{100,448}){ CPoint o(0,s-InF(f,a).Height()); in->Move(o); Pump(); f.RecalcLayout(); snap("start"); b.ShowPane(0,0,0); a.ShowPane(0,0,0); snap("hid"); puts("show a"); a.ShowPane(1,0,0); puts("show b"); b.ShowPane(1,0,0); b.ShowPane(0,0,0); a.ShowPane(0,0,0); puts("show b"); b.ShowPane(1,0,0); b.ShowPane(1,0,0); puts("show a"); a.ShowPane(1,0,0); }
 puts("direct"); struct PD:CPaneDivider{using CPaneDivider::m_pContainerManager;}; auto*cm=((PD*)a.GetDefaultPaneDivider())->m_pContainerManager; a.m_nLastPercent=30; b.m_nLastPercent=40; cm->OnShowPane(&a,TRUE); snap("cm a 1"); a.GetDefaultPaneDivider()->OnShowPane(&b,TRUE); snap("dv b 1"); BOOL l; CPaneContainer*c1=cm->FindPaneContainer(&a,l); c1->OnShowPane(&a,TRUE); snap("cont a 1"); cm->OnShowPane(&a,FALSE); snap("cm a 0");
 TerminateProcess(GetCurrentProcess(),0); }
