#include <afxwin.h>
#include <afxdlgs.h>
#include <afxdialogex.h>
#include <cmath>
#include <initializer_list>
#include <string>
#include <locale.h>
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
class App : public CWinApp { public: BOOL InitInstance() override; int DoMessageBox(LPCTSTR s,UINT,UINT) override { printf("box '%ls'\n",s); return IDOK; } } app;
class Sheet : public CPropertySheet { public: Sheet():CPropertySheet(L"s"){}
 LRESULT WindowProc(UINT m,WPARAM w,LPARAM l) override { if(m==WM_CLOSE||m==WM_SYSCOMMAND||m>=0x400&&m!=0x476||m==WM_DESTROY){printf("  > %04x %llx %llx\n",m,(unsigned long long)w,(unsigned long long)l);fflush(stdout);} LRESULT r=CPropertySheet::WindowProc(m,w,l); return r; } };
class Page : public CPropertyPage { public: BOOL ok=FALSE; alignas(8) BYTE t[64]{}; Page(){ auto d=(DLGTEMPLATE*)t; d->style=WS_CHILD|WS_CAPTION; d->cx=150; d->cy=60; m_psp.dwFlags|=PSP_DLGINDIRECT; m_psp.pResource=d; }
 BOOL OnQueryCancel() override { printf("query\n"); return ok; } void OnReset() override { printf("reset\n"); } };
class Dlg : public CDialogEx { public: using CDialogEx::SetBackgroundImage; using CDialogEx::m_hBkgrBitmap; };
struct Owner : CWnd {}; 
BOOL App::InitInstance(){ CWinApp::InitInstance();
 CWnd w; w.CreateEx(0,AfxRegisterWndClass(0),L"x",WS_OVERLAPPEDWINDOW,0,0,300,300,nullptr,nullptr); CEdit e; e.Create(WS_CHILD,CRect(0,0,90,20),&w,5);
 struct {double v;int d;} c[]={{1234565.f,6},{2.5,1},{.125,2},{123.456,1},{99.5,2},{0,6},{0.0001,3},{1.f/3,6},{5e-324,15}}; for(auto&x:c){ char g[64]={}; int dec=0,neg=0; int r=_ecvt_s(g,sizeof g,x.v,x.d,&dec,&neg); printf("ecvt %g/%d %d '%s' %d %d\n",x.v,x.d,r,g,dec,neg);}
 { CDataExchange dx(&w,TRUE); ULONGLONG u=7; for(auto s:{L"18446744073709551615",L"18446744073709551616",L"9223372036854775808",L"-1",L"99999999999999999999999"}) { e.SetWindowText(s); try{ DDX_Text(&dx,5,u); printf("%ls -> %llu\n",s,u);}catch(CException*x){x->Delete();printf("%ls refused\n",s);} LONGLONG i=7; try{ DDX_Text(&dx,5,i); printf("%ls -> %lld\n",s,i);}catch(CException*x){x->Delete();printf("%ls refused\n",s);} } }
 { alignas(8) BYTE t[64]{}; ((DLGTEMPLATE*)t)->style=WS_POPUP|WS_CAPTION; ((DLGTEMPLATE*)t)->cx=100; ((DLGTEMPLATE*)t)->cy=50; Dlg d; d.CreateIndirect((LPCDLGTEMPLATE)t,&w); HBITMAP b=CreateBitmap(8,8,1,32,nullptr); d.SetBackgroundImage(b); d.DestroyWindow(); printf("bitmap type %d member %d\n",(int)GetObjectType(b),d.m_hBkgrBitmap!=nullptr); }
 { Page p; p.ok=TRUE; struct M:Sheet{ bool once=true; LRESULT WindowProc(UINT m,WPARAM a,LPARAM l) override { if(m==WM_CLOSE||m==WM_SYSCOMMAND||m>=0x400&&m!=0x476||m==WM_DESTROY) printf("  M %04x %llx\n",m,(unsigned long long)a); if(m==WM_KICKIDLE&&once){once=false; printf("idle owner %d\n",GetParent()->IsWindowEnabled()); PostMessage(WM_SYSCOMMAND,SC_CLOSE);} return CPropertySheet::WindowProc(m,a,l);} } s; Page q; q.ok=TRUE; s.AddPage(&p); s.AddPage(&q); s.Construct(L"m",&w); INT_PTR r=s.DoModal(); printf("modal %d enabled %d modeless %d\n",(int)r,w.IsWindowEnabled(),(s.m_psh.dwFlags&PSH_MODELESS)!=0); }
 for(int k=0;k<2;++k){ Page p; Sheet s; s.AddPage(&p); s.Create(&w); printf("post %d\n",k); if(k) s.PostMessage(WM_CLOSE); else s.PostMessage(WM_SYSCOMMAND,SC_CLOSE); DWORD t=GetTickCount(); while(GetTickCount()-t<500){MSG m; while(PeekMessage(&m,0,0,0,PM_NOREMOVE)) AfxPumpMessage(); Sleep(5);} printf("alive %d\n",s.m_hWnd!=nullptr); p.ok=TRUE; if(s.m_hWnd) s.DestroyWindow(); }
 fflush(stdout); return FALSE; }
int main(){ setvbuf(stdout,nullptr,_IONBF,0); if(!AfxWinInit(GetModuleHandleW(nullptr),nullptr,L"",0)) return 1; app.InitInstance(); return 0; }
