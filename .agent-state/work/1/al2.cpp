#include "dg.h"
int wmain(){ Frame f; Init(f); Pump(); DWORD sd[]={CBRS_ALIGN_TOP,CBRS_ALIGN_BOTTOM,CBRS_ALIGN_LEFT,CBRS_ALIGN_RIGHT};
 for(int st=0;st<4;++st) for(int t=0;t<4;++t) for(int s=0;s<4;++s){ Pane&a=*new Pane,&b=*new Pane; a.Make(&f,L"A",100);b.Make(&f,L"B",101);
  b.DockToFrameWindow(sd[t]); a.DockToFrameWindow(sd[(t+1)%4]); DWORD a0=a.GetCurrentAlignment(); if(st==1)a.FloatPane(CRect(300,300,500,450)); if(st==2)a.ShowPane(FALSE,FALSE,FALSE); if(st==3){ b.ShowPane(FALSE,FALSE,FALSE);}
 
  BOOL r=a.DockToWindow(&b,sd[s]); printf("st %d target %x was %x side %x -> r%d A %x B %x vis %d\n",st,sd[t],a0,sd[s],r,a.GetCurrentAlignment(),b.GetCurrentAlignment(),a.IsVisible());
  a.DestroyWindow(); b.DestroyWindow(); f.RecalcLayout(); }
 puts("done"); TerminateProcess(GetCurrentProcess(),0); }
