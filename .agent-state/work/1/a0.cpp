#include "dv.h"
int main(){ puts("m"); setvbuf(stdout,0,_IONBF,0); puts("0"); AfxWinInit(GetModuleHandle(0),0,GetCommandLine(),0); puts("1"); AfxOleInit(); puts("2"); LF*f=new LF; puts("3"); try{ f->Create(0,L"f",WS_OVERLAPPEDWINDOW|WS_VISIBLE,CRect(10,10,600,400)); puts("4"); f->EnableDocking(CBRS_ALIGN_ANY); puts("5"); }catch(CException*e){ puts(e->GetRuntimeClass()->m_lpszClassName);} End(); }
