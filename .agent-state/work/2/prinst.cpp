#include <afxwin.h>
#include <cstdio>
#include "printer.h"
int main(){ BOOL a=Install(L"Probe A"); BOOL b=Install(L"Probe B"); BOOL c=SetDefaultPrinterW(L"Probe A"); printf("%d %d %d\n",a,b,c); fflush(stdout); TerminateProcess(GetCurrentProcess(),0); }
