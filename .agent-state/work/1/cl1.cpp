#include "cl.h"
int wmain(){ Frame f; Init(f); UseLog(); LgP p[4]; const wchar_t*nn[]={L"A",L"B",L"C",L"E"}; for(int i=0;i<4;++i)p[i].Make(&f,nn[i],100+i,CBRS_LEFT,CSize(120+i*10,90+i*10)); auto&a=p[0];auto&b=p[1];auto&c=p[2];auto&e=p[3];
 #define SH(x) printf("%s\n",#x); logOn=true; x; logOn=false; Pump(); Lin2()
 auto Lin2=[&]{ for(int i=0;i<4;++i){CRect r=InF(f,p[i]);printf("  %S%s(%ld,%ld,%ld,%ld)",(LPCWSTR)p[i].nm,p[i].IsVisible()?"":"-",r.left,r.top,r.right,r.bottom);} puts("");};
 f.DockPane(&a); f.DockPane(&b); Pump(); c.DockToWindow(&b,CBRS_ALIGN_BOTTOM); Pump(); Lin2(); SH(c.ShowPane(0,0,0)); SH(c.ShowPane(1,0,0)); SH(e.DockToWindow(&b,CBRS_ALIGN_LEFT)); SH(c.ShowPane(0,0,0)); SH(c.ShowPane(1,0,0)); SH(b.ShowPane(0,0,0)); SH(b.ShowPane(1,0,0));
 TerminateProcess(GetCurrentProcess(),0); }
