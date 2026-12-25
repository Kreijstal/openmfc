#include <afxwin.h>
#include <cstdio>
struct App: CWinApp{} app;
int main(){ setvbuf(stdout,0,_IONBF,0); AfxWinInit(GetModuleHandle(0),0,GetCommandLine(),0); auto S=[&](const char*n){ printf("%s: init %d list %d mgr %d app %d\n",n,CDocManager::bStaticInit,CDocManager::pStaticList!=0,CDocManager::pStaticDocManager!=0,app.m_pDocManager!=0); }; S("a"); app.InitApplication(); S("b"); auto*t=new CMultiDocTemplate(1,0,0,0); app.AddDocTemplate(t); S("c"); app.InitApplication(); S("d"); TerminateProcess(GetCurrentProcess(),0); }
