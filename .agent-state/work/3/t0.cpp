#include <afxwin.h>
#include <afxext.h>
#include <afxcontrolbars.h>
#include <cstdio>
int A=(puts("static"),fflush(stdout),1);
CWinAppEx app;
int B=(puts("app"),fflush(stdout),1);
int main(){puts("main");fflush(stdout);printf("%d\n",AfxWinInit(::GetModuleHandle(nullptr), nullptr, ::GetCommandLine(), 0));fflush(stdout);::TerminateProcess(::GetCurrentProcess(), 0);}
