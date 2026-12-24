#include <afxwin.h>
#include <afxext.h>
#include <afxcmn.h>
#include <cstdio>
CWinApp app; typedef HRESULT (CALLBACK*DV)(DLLVERSIONINFO*);
void V(const char*n){ HMODULE h=GetModuleHandleW(L"comctl32"); printf("%s: mod %d ",n,h!=0); HMODULE l=LoadLibraryW(L"comctl32.dll"); DLLVERSIONINFO v{sizeof v}; DV f=(DV)GetProcAddress(l,"DllGetVersion"); f(&v); printf("ver %lu.%lu ",v.dwMajorVersion,v.dwMinorVersion); CReBar b; printf("size %u\n",b.GetReBarBandInfoSize()); }
int main(){ setvbuf(stdout,0,_IONBF,0); 
 wchar_t t[300]; GetTempPathW(300,t); wcscat_s(t,L"om_v6.manifest"); FILE*o=_wfopen(t,L"wb"); fputs("<?xml version='1.0' encoding='UTF-8' standalone='yes'?><assembly xmlns='urn:schemas-microsoft-com:asm.v1' manifestVersion='1.0'><dependency><dependentAssembly><assemblyIdentity type='win32' name='Microsoft.Windows.Common-Controls' version='6.0.0.0' processorArchitecture='*' publicKeyToken='6595b64144ccf1df' language='*'/></dependentAssembly></dependency></assembly>",o); fclose(o); ACTCTXW a{sizeof a}; a.lpSource=t; HANDLE h=CreateActCtxW(&a); ULONG_PTR c=0; 
 if(__argc>1||getenv("V6FIRST")){} BOOL first=GetCurrentProcessId()&0; 
 V("plain"); printf("ctx %d act %d\n",h!=INVALID_HANDLE_VALUE,ActivateActCtx(h,&c)); V("v6 active"); DeactivateActCtx(0,c); V("after"); TerminateProcess(GetCurrentProcess(),0); }
