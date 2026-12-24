#include <afxwin.h>
#include <afxdlgs.h>
#include <afxpriv.h>
#include <float.h>
#include <stdio.h>
#include <stdlib.h>

#include <cstdio>
#include <cstring>
namespace diag {
inline LONG CALLBACK Report(EXCEPTION_POINTERS* info) {
    const DWORD code = info->ExceptionRecord->ExceptionCode;
    if (code != 0xc0000005 && code != 0xe06d7363 && code != 0xc0000374 && code != 0xc0000409 && code != 0xc00000fd) return 0;
    void* frames[40]; const int count = ::RtlCaptureStackBackTrace(0, 40, frames, nullptr);
    std::printf("DIAG exception %lx at %p kind %llx address %llx\n", code, info->ExceptionRecord->ExceptionAddress, (unsigned long long)info->ExceptionRecord->ExceptionInformation[0], (unsigned long long)info->ExceptionRecord->ExceptionInformation[1]);
    for (int i = 0; i < count; ++i) { HMODULE m = nullptr; char name[MAX_PATH] = ""; ::GetModuleHandleExA(6, (LPCSTR)frames[i], &m); ::GetModuleFileNameA(m, name, MAX_PATH); const char* s = std::strrchr(name, '\\'); std::printf("DIAG   %s+%llx\n", s ? s + 1 : name, (unsigned long long)((char*)frames[i] - (char*)m)); }
    std::fflush(stdout); return 0;
}
struct Install { Install() { std::setvbuf(stdout, nullptr, _IONBF, 0); ::AddVectoredExceptionHandler(1, Report); } }; static Install install;
}

extern AFX_EXT_API void AFXAPI AfxTextFloatFormat(CDataExchange*,int,void*,double,int);
class App : public CWinApp { public: BOOL InitInstance() override; } app;
class Sheet : public CPropertySheet { public: Sheet():CPropertySheet(L"s"){}
 LRESULT WindowProc(UINT m,WPARAM w,LPARAM l) override { if(m!=WM_KICKIDLE){printf("  > %04x %llx %llx\n",m,(unsigned long long)w,(unsigned long long)l);fflush(stdout);} LRESULT r=CPropertySheet::WindowProc(m,w,l); return r; } };
class Page : public CPropertyPage { public: BOOL ok=FALSE; alignas(8) BYTE t[64]{}; Page(){ auto d=(DLGTEMPLATE*)t; d->style=WS_CHILD|WS_CAPTION; d->cx=150; d->cy=60; m_psp.dwFlags|=PSP_DLGINDIRECT; m_psp.pResource=d; }
 BOOL OnQueryCancel() override { printf("query\n"); return ok; } void OnReset() override { printf("reset\n"); } };
BOOL App::InitInstance(){ CWinApp::InitInstance();
 CWnd w; w.CreateEx(0,AfxRegisterWndClass(0),L"x",WS_OVERLAPPEDWINDOW,0,0,300,300,nullptr,nullptr); CEdit e; e.Create(WS_CHILD,CRect(0,0,90,20),&w,5);
 struct {double v;int d;} c[]={{1.5,15},{1./3,15},{1.f/3,6},{0,15},{1234565.f,6},{1234567,6},{1234567,7},{.1,15},{-0.00001,15},{0.0001,15},{0.012,15},{1e15,15},{1e16,15},{1e100,15},{1e-300,15},{100,15},{2.5,1},{0.5,6},{123456789012345678.,17}};
 for(auto&x:c){ CDataExchange dx(&w,FALSE); AfxTextFloatFormat(&dx,5,nullptr,x.v,x.d); CString s; e.GetWindowText(s); char g[64]={},h[64]={}; int r=_gcvt_s(g,sizeof g,x.v,x.d); sprintf_s(h,"%.*g",x.d,x.v); printf("%.17g/%d mfc '%ls' gcvt %d '%s' printf '%s'\n",x.v,x.d,s.GetString(),r,g,h);} fflush(stdout);
 for(int k=0;k<2;++k){ Page p; Sheet s; s.AddPage(&p); s.Create(&w); printf("post %d\n",k); if(k) s.PostMessage(WM_CLOSE); else s.PostMessage(WM_SYSCOMMAND,SC_CLOSE); DWORD t=GetTickCount(); while(GetTickCount()-t<500){MSG m; while(PeekMessage(&m,0,0,0,PM_NOREMOVE)) AfxPumpMessage(); Sleep(5);} printf("alive %d\n",s.m_hWnd!=nullptr); p.ok=TRUE; if(s.m_hWnd) s.DestroyWindow(); }
 fflush(stdout); return FALSE; }
int main(){ setvbuf(stdout,nullptr,_IONBF,0); if(!AfxWinInit(GetModuleHandleW(nullptr),nullptr,L"",0)) return 1; app.InitInstance(); return 0; }
