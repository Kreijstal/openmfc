#include "dk.h"
struct PD:CPaneDivider{using CPaneDivider::m_pContainerManager;};
CPaneContainerManager* CM(Pane&p){ auto*d=(PD*)p.GetDefaultPaneDivider(); return d?d->m_pContainerManager:0; }
struct PC:CPaneContainer{ using CPaneContainer::m_pSlider; };
void Tree(CPaneContainer*c,int n){ if(!c)return; auto*l=(CPaneContainer*)c->GetLeftPaneContainer(),*r=(CPaneContainer*)c->GetRightPaneContainer(); printf("   %*s[%S|%S] pct%d ref%d sl%d\n",n*2,"",(LPCWSTR)NameOf((CWnd*)c->GetLeftPane()),(LPCWSTR)NameOf((CWnd*)c->GetRightPane()),c->GetRecentPercent(),c->GetRefCount(),((PC*)c)->m_pSlider!=0); Tree(l,n+1);Tree(r,n+1); }
struct MM:CPaneContainerManager{using CPaneContainerManager::m_pRootContainer;};
int wmain(){ Frame f; Init(f); 
 for(int k=0;k<10;++k){ printf("###### %d\n",k); Pane a,b,c,e; a.Make(&f,L"A",100,CBRS_LEFT); b.Make(&f,L"B",101,CBRS_RIGHT); c.Make(&f,L"C",102,CBRS_LEFT); e.Make(&f,L"E",103,CBRS_LEFT);
  f.DockPane(&a); DWORD al=k%2?CBRS_ALIGN_RIGHT:CBRS_ALIGN_BOTTOM; c.DockToWindow(&a,al); if(k==4||k==5||k==9)e.DockToWindow(&c,k%2?CBRS_ALIGN_BOTTOM:CBRS_ALIGN_RIGHT); Pump(); auto*m=CM(a); BOOL l; CPaneContainer*q=m->FindPaneContainer(&c,l); printf("left %d\n",l); Lay(f,{&a,&c,&e},"start"); Tree(((MM*)m)->m_pRootContainer,0);
  Pane*x=&c,*rem=&c; if(k==2||k==3)x=&e; if(k==6||k==7)rem=x=&a; if(k>=8)x=&b;
  if(k<8){ rem->FloatPane(CRect(400,100,600,300)); Pump(); Lay(f,{&a,&c,&e},"floated"); Tree(((MM*)m)->m_pRootContainer,0); }
  if(k==6)q=m->FindPaneContainer(&c,l); if(k==7){x=&b; q=m->FindPaneContainer(&c,l);b.m_recentDockInfo.m_recentSliderInfo.m_bIsRecentLeftBar=0;b.m_recentDockInfo.m_recentSliderInfo.m_nRecentPercent=20;}
  CDockablePane*r=0; if(Guard([&]{r=m->AddPaneToRecentPaneContainer(x,q);}))printf("ret %S\n",(LPCWSTR)NameOf(r)); Tree(((MM*)m)->m_pRootContainer,0); Lay(f,{&a,&b,&c,&e},"added");
  f.m_dockManager.RecalcLayout(); Lay(f,{&a,&b,&c,&e},"recalc");
  for(Pane*p:{&a,&b,&c,&e}) if(p->m_hWnd)p->DestroyWindow(); Pump(); f.RecalcLayout();
 }
 puts("done"); TerminateProcess(GetCurrentProcess(),0); }
