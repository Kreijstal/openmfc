#include "dop.h"
DOS_IMPL
App app;
DVTARGETDEVICE* D(const wchar_t*port=L"C:\\port.ps"){ return Dev(L"WINSPOOL",L"TestPrinter",port); }
#define ALL {1,PAGESET_TOLASTPAGE}
int main(){ Init(); DeleteFileW(L"C:\\prt.ps"); Host h; h.Attach(); auto&v=*View::last; const LONG L=PAGESET_TOLASTPAGE;
 #define N(x) P("# " #x "\n"); x
 N(Pr(h,0,D(),Set(1,1,{{1,1}}),nullptr,1)); N(Pr(h,PRINTFLAG_PRINTTOFILE,D(),Set(1,1,{{1,1}}),nullptr,1)); N(Pr(h,PRINTFLAG_RECOMPOSETODEVICE|PRINTFLAG_FORCEPROPERTIES,D(),Set(1,1,{{2,2}}),nullptr,1));
 for(DWORD f:{1,3,4,8,32}) { N(Pr(h,f&~2,D(),Set(1,1,{{2,2}}),nullptr,1)); }
 N(Pr(h,0,D(),nullptr,nullptr,1)); N(Pr(h,0,nullptr,Set(1,1,{{1,2}}),nullptr,1)); N(Pr(h,0,nullptr,nullptr,nullptr,1)); N(Pr(h,16,D(),nullptr,nullptr,1)); N(Pr(h,16,nullptr,nullptr,nullptr,1));
 N(Pr(h,0,D(),Set(1,0,{ALL}),nullptr,1)); N(Pr(h,0,D(),Set(0,1,{ALL}),nullptr,1)); N(Pr(h,0,D(),Set(0,0,{ALL}),nullptr,1)); N(Pr(h,0,D(),Set(1,1,{}),nullptr,1)); N(Pr(h,0,D(),Set(1,1,{{2,L}}),nullptr,1)); N(Pr(h,0,D(),Set(1,1,{{1,1},{3,3}}),nullptr,1)); N(Pr(h,0,D(),Set(1,1,{{3,3},{1,1}}),nullptr,1)); N(Pr(h,0,D(),Set(1,1,{{4,7}}),nullptr,1)); N(Pr(h,0,D(),Set(1,1,{{3,2}}),nullptr,1)); N(Pr(h,0,D(),Set(1,1,{{0,2}}),nullptr,1)); N(Pr(h,0,D(),Set(1,1,{{-5,2}}),nullptr,1)); N(Pr(h,0,D(),Set(1,1,{{2,9},{1,2}}),nullptr,1));
 for(LONG f:{0,2,3,4,9,-1,-5}) { P("first %ld\n",f); Pr(h,0,D(),Set(1,1,{ALL}),nullptr,f); } h.State(); h.pr->SetInitialPageNum(10); for(LONG f:{1,10,11,-1}) { P("initial 10 first %ld\n",f); Pr(h,0,D(),Set(1,1,{ALL}),nullptr,f); Pr(h,0,D(),Set(1,1,{{11,11}}),nullptr,f); Pr(h,0,D(),Set(1,0,{ALL}),nullptr,f); } h.State(); h.pr->SetInitialPageNum(-1);
 for(int a:{1,2,3}){ v.abortAt=a; P("abort %d\n",a); Cb c; Pr(h,0,D(),Set(1,1,{ALL}),&c,1); } v.abortAt=0; v.refuse=true; N(Pr(h,0,D(),Set(1,1,{ALL}),nullptr,1)); v.refuse=false; v.pages=0; { Cb c; c.stopAt=3; P("no max\n"); Pr(h,0,D(),Set(1,1,{{1,2}}),&c,1);} v.pages=3; 
 h.doc->SetTitle(L"My title"); N(Pr(h,0,D(),Set(1,1,{{1,1}}),nullptr,1)); { DVTARGETDEVICE*t=Dev(L"WINSPOOL",L"NoSuch",nullptr); N(Pr(h,0,t,Set(1,1,{ALL}),nullptr,1)); N(Pr(h,16,Dev(L"DISPLAY",nullptr,L"x"),Set(1,1,{ALL}),nullptr,1)); }
 DONE; }
