#include "dg.h"
int wmain(){ Frame f; Init(f); Pump(); DWORD sd[]={CBRS_ALIGN_TOP,CBRS_ALIGN_BOTTOM,CBRS_ALIGN_LEFT,CBRS_ALIGN_RIGHT};
 for(int m=0;m<3;++m) for(int s=0;s<4;++s) for(int t=0;t<4;++t){ Pane&a=*new Pane,&b=*new Pane; a.Make(&f,L"A",100);b.Make(&f,L"B",101); a.DockToFrameWindow(sd[s]); b.DockToFrameWindow(sd[t]); if(m)b.AttachToTabWnd(&a,DM_SHOW); CDockablePane*g=m?(CDockablePane*)a.GetParentTabbedPane():&a; if(!g)g=&a;
  g->SetAutoHideMode(TRUE,sd[m==2?s:t]); DWORD x=a.GetCurrentAlignment(),y=b.GetCurrentAlignment(); (m?b:a).SetAutoHideMode(FALSE,sd[m==2?s:t]); CDockablePane*h=(CDockablePane*)a.GetParentTabbedPane();
  printf("m%d at %x other/to %x : auto A %x B %x off A %x B %x G %x ah %d\n",m,sd[s],sd[t],x,y,a.GetCurrentAlignment(),b.GetCurrentAlignment(),h?h->GetCurrentAlignment():0,a.IsAutoHideMode()); CRect r=InF(f,h?*h:a); PR("  ",r); puts("");
  a.ShowPane(0,0,0);b.ShowPane(0,0,0); }
 puts("done"); TerminateProcess(GetCurrentProcess(),0); }
