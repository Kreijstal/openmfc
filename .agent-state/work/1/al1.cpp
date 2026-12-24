#include "dg.h"
int wmain(){ Frame f; Init(f); Pump();
 DWORD sides[]={CBRS_ALIGN_TOP,CBRS_ALIGN_BOTTOM,CBRS_ALIGN_LEFT,CBRS_ALIGN_RIGHT};
 for(int flo=0;flo<2;++flo) for(int s=0;s<4;++s) for(int how=0;how<2;++how){
  Pane&a=*new Pane,&b=*new Pane; a.Make(&f,L"A",100+how*2);b.Make(&f,L"B",101+how*2);
  a.DockToFrameWindow(CBRS_ALIGN_LEFT); b.DockToFrameWindow(CBRS_ALIGN_RIGHT);
  auto S=[&](const char*t){ CDockablePane*g=(CDockablePane*)a.GetParentTabbedPane(); if(!g)g=(CDockablePane*)b.GetParentTabbedPane(); printf("%s A cur %x st %x B cur %x G cur %x\n",t,a.GetCurrentAlignment(),a.GetPaneStyle()&0xf000,b.GetCurrentAlignment(),g?g->GetCurrentAlignment():0); };
  printf("## flo %d side %x how %d\n",flo,sides[s],how);
  CDockablePane*g=b.AttachToTabWnd(&a,DM_SHOW); S("att"); g=(CDockablePane*)a.GetParentTabbedPane(); if(!g){puts("no g");continue;}
  g->DockToFrameWindow(sides[s]); S("dock"); if(flo){ g->FloatPane(CRect(300,300,500,450)); S("float"); }
  CTabbedPane*t=(CTabbedPane*)g;
  if(how==0) t->DetachPane(&b); else if(how==1) t->DetachPane(&a); else if(how==2) b.FloatPane(CRect(100,100,300,250)); else b.DockToFrameWindow(CBRS_ALIGN_BOTTOM);
  S("off"); Pump(); S("pump"); f.RecalcLayout(); a.ShowPane(FALSE,FALSE,FALSE); b.ShowPane(FALSE,FALSE,FALSE); }
 puts("done"); TerminateProcess(GetCurrentProcess(),0); }
