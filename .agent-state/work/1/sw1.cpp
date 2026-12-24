#include "cl.h"
struct Q:LgP{ bool pr=false; void AdjustPaneToPaneContainer(CPaneDivider*v)override{ CRect r;GetWindowRect(r); int a=r.Height(); int lp=m_nLastPercent; CDockablePane::AdjustPaneToPaneContainer(v); GetWindowRect(r); if(pr)printf(" [adj h%d->%d p%d->%d]",a,r.Height(),lp,m_nLastPercent); } };
int wmain(){ Frame f; Init(f); Q a,b; a.Make(&f,L"A",100); b.Make(&f,L"B",101); f.DockPane(&a); b.DockToWindow(&a,CBRS_ALIGN_BOTTOM); Pump(); a.pr=b.pr=true;
 auto H=[&](Pane&p){CRect r;p.GetWindowRect(r);return r.Height();};
 CPaneDivider*in=0; for(CWnd*w=f.GetWindow(GW_CHILD);w;w=w->GetWindow(GW_HWNDNEXT)){CWnd*q=CWnd::FromHandlePermanent(*w); if(q&&q->IsKindOf(RUNTIME_CLASS(CPaneDivider))&&!((CPaneDivider*)q)->IsDefault())in=(CPaneDivider*)q;}
 for(int s:{60,100,150,200,277,281,300,350,400,448,470,500}){ CPoint o(0,s-H(a)); in->Move(o); Pump(); int h=H(a),h2=H(b); f.RecalcLayout(); printf("A %d B %d p%d,%d",h,h2,a.m_nLastPercent,b.m_nLastPercent); b.ShowPane(0,0,0); printf(" | hideB p%d,%d",a.m_nLastPercent,b.m_nLastPercent); b.ShowPane(1,0,0); printf(" -> A %d B %d p%d,%d",H(a),H(b),a.m_nLastPercent,b.m_nLastPercent); 
  CPoint o2(0,s-H(a)); in->Move(o2); f.RecalcLayout(); a.ShowPane(0,0,0); a.ShowPane(1,0,0); printf(" | hide/showA -> A %d B %d\n",H(a),H(b)); }
 TerminateProcess(GetCurrentProcess(),0); }
