#include <afxwin.h>
#include <cstdio>
#include "printer.h"
int main(){ Remove(L"Probe A"); Remove(L"Probe B"); puts("removed"); fflush(stdout); TerminateProcess(GetCurrentProcess(),0); }
