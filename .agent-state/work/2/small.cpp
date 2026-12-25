#include <afxwin.h>
#include <afxcontrolbars.h>
#include <afxrich.h>
#include <cstdio>
#include <initializer_list>
static LONG CALLBACK Veh(EXCEPTION_POINTERS*p){ if(p->ExceptionRecord->ExceptionCode==0xc0000005) printf("AV\n"); return EXCEPTION_CONTINUE_SEARCH; }
template<class T> T Fn(const char*n){ HMODULE m=GetModuleHandleW(L"openmfc.dll"); if(!m) m=GetModuleHandleW(L"mfc140u.dll"); T f=(T)GetProcAddress(m,n); if(!f) printf("missing %s\n",n); return f; }
struct Store: CSettingsStore{ DECLARE_DYNCREATE(Store) Store(){printf("Store()\n");} ~Store(){printf("~Store\n");} };
IMPLEMENT_DYNCREATE(Store,CSettingsStore)
struct NoCreate: CSettingsStore{ DECLARE_DYNAMIC(NoCreate) }; IMPLEMENT_DYNAMIC(NoCreate,CSettingsStore)
struct Peek: CSettingsStore{ using CSettingsStore::m_bReadOnly; using CSettingsStore::m_bAdmin; using CSettingsStore::m_dwUserData; };
struct SP: CSettingsStoreSP{ SP(DWORD_PTR d=0):CSettingsStoreSP(d){} CSettingsStore* P(){return m_pRegistry;} };
struct App: CWinAppEx{ int pol=0; BOOL LoadSysPolicies() override{ ++pol; return CWinAppEx::LoadSysPolicies(); } } app;
struct Map: CMapPtrToPtr{ using CMapPtrToPtr::HashKey; };
struct Rich: CRichEditCtrl{ BOOL DestroyWindow() override{ printf("DestroyWindow\n"); return CRichEditCtrl::DestroyWindow(); } };
class CFixedAlloc{ public: __declspec(dllimport) CFixedAlloc(UINT,UINT); UINT GetAllocSize(){return m_nAllocSize;} __declspec(dllimport) void*Alloc(); __declspec(dllimport) void Free(void*); __declspec(dllimport) void FreeAll(); __declspec(dllimport) ~CFixedAlloc(); UINT m_nAllocSize; UINT m_nBlockSize; void*m_pBlocks; void*m_pNodeFree; CRITICAL_SECTION m_protect; };
struct FA:CFixedAlloc{ FA(UINT a,UINT b):CFixedAlloc(a,b){} };
template<class F> void T(const char*n,F f){ printf("%s: ",n); try{ f(); }catch(CException*e){ printf("exception %s\n",e->GetRuntimeClass()->m_lpszClassName); e->Delete(); } }
int main(){ setvbuf(stdout,0,_IONBF,0); AddVectoredExceptionHandler(1,Veh); AfxWinInit(GetModuleHandle(0),0,GetCommandLine(),0);
 auto show=[](CSettingsStore&s){ Peek&p=(Peek&)s; printf("%s ro %d admin %d user %d\n",s.GetRuntimeClass()->m_lpszClassName,p.m_bReadOnly,p.m_bAdmin,(int)p.m_dwUserData); };
 T("sp00",[&]{ SP s; show(s.Create(0,0)); printf("%d\n", s.P()!=0); });
 T("sp57",[&]{ SP s(77); show(s.Create(5,7)); });
 T("twice",[&]{ SP s; auto*a=&s.Create(0,0); auto*b=&s.Create(1,1); printf("same %d\n",a==b); show(*b);});
 T("derived",[&]{ printf("set %d\n",CSettingsStoreSP::SetRuntimeClass(RUNTIME_CLASS(Store))); SP s(3); show(s.Create(1,0)); });
 T("null",[&]{ printf("set %d\n",CSettingsStoreSP::SetRuntimeClass(NULL)); SP s(3); show(s.Create(1,0)); });
 T("wrong",[&]{ printf("set %d\n",CSettingsStoreSP::SetRuntimeClass(RUNTIME_CLASS(CWnd))); });
 T("mapsocket",[&]{ CMapPtrToPtr m; for(int i=0;i<40;++i) m[(void*)(ULONG_PTR)(i*37)]=(void*)(ULONG_PTR)i; POSITION p=m.GetStartPosition(); while(p){void*k,*v; m.GetNextAssoc(p,k,v); printf("%d ",(int)(ULONG_PTR)k);} puts(""); });
 T("big",[&]{ CMapPtrToPtr m; m.InitHashTable(1009); srand(7); for(int i=0;i<60;++i){ ULONGLONG k=((ULONGLONG)rand()<<49)^((ULONGLONG)rand()<<31)^((ULONGLONG)rand()<<15)^rand(); m[(void*)k]=0; } POSITION p=m.GetStartPosition(); while(p){void*k,*v; m.GetNextAssoc(p,k,v); printf("%llx ",(ULONGLONG)k);} puts(""); });
 T("app",[&]{ int ia=app.CWinApp::InitApplication(); printf("%d pol %d\n",ia,app.pol); printf("reg %d\n",app.CWinApp::Register()); });
 T("rich",[&]{ AfxInitRichEdit2(); CWnd w; w.CreateEx(0,AfxRegisterWndClass(0),L"x",WS_OVERLAPPED,0,0,100,100,0,0); HWND h; { Rich r; printf("%d ",r.Create(WS_CHILD,CRect(0,0,9,9),&w,1)); h=r.m_hWnd; } printf("window left %d\n",IsWindow(h)); w.DestroyWindow(); });
 auto quit=&AfxPostQuitMessage;
 T("quit",[&]{ MSG m; printf("before %d ",PeekMessage(&m,0,WM_QUIT,WM_QUIT,PM_REMOVE)); quit(5); BOOL b=PeekMessage(&m,0,0,0,PM_REMOVE); while(b&&m.message!=WM_QUIT) b=PeekMessage(&m,0,0,0,PM_REMOVE); printf("msg %x code %d\n",m.message,(int)m.wParam); quit(-2); b=PeekMessage(&m,0,0,0,PM_REMOVE); printf("again %d %x %d\n",b,m.message,(int)m.wParam); });
 T("fixed",[&]{ for(UINT z:{0u,1u,3u,8u,20u,100u}) for(UINT n:{0u,1u,2u,64u}){ alignas(16) char raw[sizeof(CFixedAlloc)+64]; memset(raw,0xcc,sizeof raw); auto*f=::new(raw) FA(z,n); printf("%u,%u: size %u lock %d ",z,n,f->GetAllocSize(),f->m_protect.LockCount); char*p=(char*)f->Alloc(),*q=(char*)f->Alloc(); printf("d %d block %u",(int)(q-p),f->m_nBlockSize); f->~FA(); puts(""); } });
 TerminateProcess(GetCurrentProcess(),0); }
