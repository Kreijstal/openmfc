#pragma once
#include <afxwin.h>
#include <afxext.h>
#include <afxcontrolbars.h>
#include <afxpanedialog.h>
#include <afxdockablepaneadapter.h>
#include <afxautohidedocksite.h>
#include <afxdockingpanesrow.h>
#include <afxautohidebar.h>
#include <afxautohidebutton.h>
#include <afxpriv.h>
#include <afxocc.h>
#include <cstdio>
#include <vector>
#define P(...) printf(__VA_ARGS__)
struct App:CWinAppEx{ App(){ SetRegistryKey(L"OpenMfcProbe4"); } BOOL InitInstance()override{ return TRUE;} };
struct Frame:CFrameWndEx{ void PostNcDestroy()override{} CDockingManager* Man(){return &m_dockManager;} BOOL Make(int w=900,int h=600){ return Create(0,L"probe",WS_OVERLAPPEDWINDOW|WS_CLIPCHILDREN,CRect(0,0,w,h)); } };
inline void Pump(int ms=0){ MSG m; DWORD t=GetTickCount()+ms; do{ while(PeekMessage(&m,0,0,0,PM_REMOVE)){TranslateMessage(&m);DispatchMessage(&m);} if(ms)Sleep(5);}while(GetTickCount()<t); }
inline void R(const char*n,CRect r){ P("%s %ld,%ld %ldx%ld\n",n,r.left,r.top,(long)r.Width(),(long)r.Height()); }
inline CRect In(CWnd*w,CWnd*f){ CRect r; w->GetWindowRect(r); f->ScreenToClient(r); return r; }
inline void Start(){ setvbuf(stdout,0,_IONBF,0); AfxWinInit(GetModuleHandle(0),0,GetCommandLine(),0); AfxOleInit(); }
#define END TerminateProcess(GetCurrentProcess(),0)
static int CALLBACK Rec(HDC,HANDLETABLE*,const ENHMETARECORD*r,int,LPARAM){ if(r->iType==1||r->iType==14)return 1; printf(" %lu:",r->iType); for(DWORD i=0;i<(r->nSize-8)/4&&i<11;++i)printf(" %ld",(long)r->dParm[i]); puts(""); return 1; }
template<class F> void Meta(F f){ CDC d; d.Attach(CreateEnhMetaFile(0,0,0,0)); f(d); HENHMETAFILE m=CloseEnhMetaFile(d.Detach()); EnumEnhMetaFile(0,m,(ENHMFENUMPROC)Rec,0,0); DeleteEnhMetaFile(m); }
#include <dbghelp.h>
inline LONG CALLBACK Veh(EXCEPTION_POINTERS*e){ DWORD c=e->ExceptionRecord->ExceptionCode; if(c==0xE06D7363||c==0xC0000005){ static int n=0; if(n++<6){ if(c==0xE06D7363){ const DWORD*ti=(DWORD*)e->ExceptionRecord->ExceptionInformation[2]; char*b=(char*)e->ExceptionRecord->ExceptionInformation[3]; const DWORD*ca=(DWORD*)(b+ti[3]); const DWORD*ct=(DWORD*)(b+ca[1]); P("[throw %s]\n",b+ct[1]+16);} else P("[AV]\n"); } } return EXCEPTION_CONTINUE_SEARCH; }
struct VehI{ VehI(){ AddVectoredExceptionHandler(1,Veh);} }; static VehI vehi;
