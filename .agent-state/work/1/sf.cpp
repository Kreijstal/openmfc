#include "ape.h"
CWinApp app;
int main(){ setvbuf(stdout,nullptr,_IONBF,0); AfxWinInit(GetModuleHandle(0),0,GetCommandLine(),0); OleInitialize(0);
 FONTDESC ds={sizeof ds,(LPWSTR)L"MS Shell Dlg"}; ds.cySize.int64=120000; ds.sWeight=400; ds.sCharset=1; IFont*f=0; OleCreateFontIndirect(&ds,IID_IFont,(void**)&f); f->AddRef(); f->AddRef(); f->AddRef();
 CFontHolder h(nullptr); auto r=[&](const char*n){ f->AddRef(); printf("%s %ld\n",n,f->Release()); }; r("start"); h.SetFont(f); r("set"); h.SetFont(f); r("again"); h.ReleaseFont(); r("release"); f->AddRef(); {CFontHolder g(nullptr); g.SetFont(f); r("set2");} r("dtor"); TerminateProcess(GetCurrentProcess(),0); }
