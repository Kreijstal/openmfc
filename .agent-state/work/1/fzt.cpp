#define SEEDS 51,52,53,54
#include "fz.h"
int wmain(){ Frame f; Init(f); const DWORD al[]={CBRS_ALIGN_LEFT,CBRS_ALIGN_RIGHT,CBRS_ALIGN_TOP,CBRS_ALIGN_BOTTOM}; const char*an="LRTB";
 for(int s0:{SEEDS}){ printf("##### seed %d\n",s0); sd=s0*7919+1; Pane p[4]; const wchar_t*nn[]={L"A",L"B",L"C",L"E"}; for(int i=0;i<4;++i)p[i].Make(&f,nn[i],100+i,CBRS_LEFT,CSize(120+i*10,90+i*10)); for(int i=0;i<4;++i)f.DockPane(&p[i]); Pump(); Lin(f,p,4);
  for(int k=0;k<STEPS;++k){ Pane&x=p[R(4)]; Pane&y=p[R(4)]; int op=R(100); int a=R(4); int w=100+R(300),h=80+R(200); printf("%d.%d ",s0,k); Guard([&]{
    if(op<15){ printf("%S to side %c\n",(LPCWSTR)x.nm,an[a]); int r=x.DockToFrameWindow(al[a]); printf(" =%d",r);} 
    else if(op<45){ printf("%S to %S %c\n",(LPCWSTR)x.nm,(LPCWSTR)y.nm,an[a]); if(&x!=&y&&!y.IsFloating()){int r=x.DockToWindow(&y,al[a]);printf(" =%d",r);} }
    else if(op<60){ printf("%S float\n",(LPCWSTR)x.nm); if(!x.IsFloating()){int r=x.FloatPane(CRect(CPoint(200+w/3,100+h/3),CSize(w,h)));printf(" =%d",r);} }
    else if(op<75){ printf("%S recent\n",(LPCWSTR)x.nm); if(x.IsFloating()){int r=x.DockToRecentPos();printf(" =%d",r);} }
    else if(op<92){ BOOL v=!x.IsVisible(); printf("%S show %d\n",(LPCWSTR)x.nm,v); x.ShowPane(v,FALSE,FALSE); }
    else if(op<96){ printf("size %d %d\n",600+w,400+h); f.SetWindowPos(0,0,0,600+w,400+h,SWP_NOMOVE|SWP_NOZORDER); }
    else { puts("recalc"); f.RecalcLayout(); } }); Pump(); Lin(f,p,4); }
  for(int i=0;i<4;++i)p[i].DestroyWindow(); Pump(); f.RecalcLayout(); }
 puts("done"); TerminateProcess(GetCurrentProcess(),0); }
