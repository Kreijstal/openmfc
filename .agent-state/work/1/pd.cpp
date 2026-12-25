#include "dop.h"
DOS_IMPL
struct A: CWinApp { using CWinApp::m_hDevMode; using CWinApp::m_hDevNames; } app;
int main(){ setvbuf(stdout,nullptr,_IONBF,0); AfxWinInit(GetModuleHandle(0),0,GetCommandLine(),0); PRINTDLG d={sizeof d}; printf("defaults %d mode %d names %d\n",app.GetPrinterDeviceDefaults(&d),d.hDevMode!=0,d.hDevNames!=0); if(d.hDevNames){ DEVNAMES*n=(DEVNAMES*)GlobalLock(d.hDevNames); wchar_t*b=(wchar_t*)n; printf("%S|%S|%S\n",b+n->wDriverOffset,b+n->wDeviceOffset,b+n->wOutputOffset); } CPrintDialog p(FALSE); printf("def %d ",p.GetDefaults()); printf("dc %d\n",p.CreatePrinterDC()!=0); CPrintDialog q(FALSE); q.m_pd.hDevMode=d.hDevMode; q.m_pd.hDevNames=d.hDevNames; printf("dc %d\n",q.CreatePrinterDC()!=0); TerminateProcess(GetCurrentProcess(),0); }
