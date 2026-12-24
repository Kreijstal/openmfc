#include "dk.h"
#ifndef SEEDS
#define SEEDS 21,22,23,24,25,26
#endif
#ifndef STEPS
#define STEPS 25
#endif
static unsigned sd; int R(int n){ sd=sd*1103515245+12345; return (int)((sd>>16)&0x7fff)%n; }
void Lin(Frame&f,Pane*ps,int n){ for(int i=0;i<n;++i){ Pane&p=ps[i]; printf(" [%d %lx%s%s]",p.m_nLastPercent,p.GetCurrentAlignment()>>12,p.IsVisible()?"v":"",p.IsDocked()?"d":""); CRect r=InF(f,p); CWnd*g=p.GetParentTabbedPane(); CPaneFrameWnd*m=p.GetParentMiniFrame(); printf("  %S%s%s%s%s%s(%ld,%ld,%ld,%ld)",(LPCWSTR)p.nm,(p.GetStyle()&WS_VISIBLE)?"":"-",p.IsTabbed()?"t":"",m?"f":"",p.IsAutoHideMode()?"a":"",m&&!(m->GetStyle()&WS_VISIBLE)?"!":"",r.left,r.top,r.right,r.bottom); if(g&&!m){r=InF(f,*g);printf("%S%s",(LPCWSTR)NameOf(g),(g->GetStyle()&WS_VISIBLE)?"":"-");PR("",r);} if(m){CRect q;m->GetWindowRect(q);PR("@",q);} } CRect c=InF(f,*f.GetDlgItem(AFX_IDW_PANE_FIRST)); PR("  view",c); puts(""); }
