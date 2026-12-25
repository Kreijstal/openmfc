#include "dop.h"
DOS_IMPL
App app;
DVTARGETDEVICE* D(){ return Dev(L"WINSPOOL",L"TestPrinter",nullptr); }
int main(){ Init(); 
 Host h; h.Attach(); LONG a=5,b=6; CALL(h.pr->GetPageInfo(&a,&b)); P(" %ld %ld\n",a,b); CALL(h.pr->SetInitialPageNum(4)); CALL(h.pr->GetPageInfo(&a,&b)); P(" %ld %ld\n",a,b); CALL(h.pr->SetInitialPageNum(-3)); CALL(h.pr->SetInitialPageNum(0)); CALL(h.pr->GetPageInfo(&a,&b)); P(" %ld %ld\n",a,b);
 View::last->pages=0; CALL(h.pr->GetPageInfo(&a,&b)); P(" %ld %ld\n",a,b); View::last->pages=3; View::last->refuse=true; a=5;b=6; CALL(h.pr->GetPageInfo(&a,&b)); P(" %ld %ld\n",a,b); View::last->refuse=false; CALL(h.pr->GetPageInfo(nullptr,&b)); P("%ld\n",b); CALL(h.pr->GetPageInfo(&a,nullptr)); P("%ld\n",a);
#define ALL {1,PAGESET_TOLASTPAGE}
 P("-- default page set, first\n"); Pr(h,0,D(),Set(1,1,{ALL}),nullptr,1);
 { Cb c; Pr(h,0,D(),Set(1,1,{ALL}),&c,1); P("cb refs %lu\n",c.refs); }
 for(int st=1;st<=6;st++) for(HRESULT r:{(HRESULT)S_FALSE,(HRESULT)E_ABORT}) if(st<3||r==S_FALSE){ Cb c; c.stopAt=st; c.later=r; P("stop %d %lx\n",st,r); Pr(h,0,D(),Set(1,1,{ALL}),&c,1); }
 DONE; }
