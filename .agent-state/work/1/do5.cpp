#include "dop.h"
DOS_IMPL
App app;
DVTARGETDEVICE* D(){ return Dev(L"WINSPOOL",L"TestPrinter",nullptr); }
int main(){ Init(); Host h; h.Attach(); Pr(h,0,D(),Set(1,1,{{1,1}}),nullptr,1); { Cb c; c.stopAt=1; puts("CANCEL"); Pr(h,0,D(),Set(1,1,{{1,2}}),&c,1);} puts("DONT"); Pr(h,16,D(),Set(1,1,{{1,2}}),nullptr,1);  puts("ABORT"); View::last->abortAt=2; Pr(h,0,D(),Set(1,1,{{1,2}}),nullptr,1); DONE; }
