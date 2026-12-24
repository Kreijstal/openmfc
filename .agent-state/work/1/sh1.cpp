#include "fz.h"
int wmain(){ Frame f; Init(f); const wchar_t*nn[]={L"A",L"B",L"C",L"E"};
 #define S(x) printf("%s\n",#x); x; Pump(); Lin(f,p,4)
 for(int k=0;k<5;++k){ printf("##### seed %d\n",k); Pane p[4]; for(int i=0;i<4;++i)p[i].Make(&f,nn[i],100+i,k==1?CBRS_RIGHT:k==2?CBRS_TOP:k==3?CBRS_BOTTOM:CBRS_LEFT,CSize(120+i*10,90+i*10)); auto&a=p[0];auto&b=p[1];auto&c=p[2];auto&e=p[3]; for(int i=0;i<4;++i)f.DockPane(&p[i]); Pump(); Lin(f,p,4);
  S(c.ShowPane(0,0,0)); S(c.ShowPane(1,0,0)); S(b.ShowPane(0,0,0)); S(a.ShowPane(0,0,0)); S(b.ShowPane(1,0,0)); S(a.ShowPane(1,0,0)); S(e.ShowPane(0,0,0)); S(b.ShowPane(0,0,0)); S(e.ShowPane(1,0,0));S(b.ShowPane(1,0,0));
  S(f.SetWindowPos(0,0,0,600,500,SWP_NOMOVE)); S(b.ShowPane(0,0,0)); S(b.ShowPane(1,0,0)); S(f.SetWindowPos(0,0,0,400,300,SWP_NOMOVE)); S(f.SetWindowPos(0,0,0,800,600,SWP_NOMOVE)); 
  b.DockToWindow(&a,k<2?CBRS_ALIGN_BOTTOM:CBRS_ALIGN_RIGHT); Pump(); Lin(f,p,4); S(b.ShowPane(0,0,0)); S(b.ShowPane(1,0,0)); S(a.ShowPane(0,0,0)); S(a.ShowPane(1,0,0)); S(a.ShowPane(0,0,0)); S(b.ShowPane(0,0,0)); S(a.ShowPane(1,0,0)); S(b.ShowPane(1,0,0));
  if(k==4){ c.DockToWindow(&b,CBRS_ALIGN_BOTTOM); Pump(); Lin(f,p,4); S(b.ShowPane(0,0,0)); S(c.ShowPane(0,0,0)); S(b.ShowPane(1,0,0)); S(c.ShowPane(1,0,0)); S(b.ShowPane(0,0,0));S(c.ShowPane(0,0,0));S(c.ShowPane(1,0,0));S(b.ShowPane(1,0,0));S(a.ShowPane(0,0,0));S(b.ShowPane(0,0,0));S(a.ShowPane(1,0,0));S(b.ShowPane(1,0,0));}
  for(int i=0;i<4;++i)p[i].DestroyWindow(); Pump(); f.RecalcLayout(); } puts("done"); TerminateProcess(GetCurrentProcess(),0); }
