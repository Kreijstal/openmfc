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
template<class F> void T(const char*n,F f){ printf("%s: ",n); try{ f(); }catch(CException*e){ printf("exception %s\n",e->GetRuntimeClass()->m_lpszClassName); e->Delete(); } }
int main(){ setvbuf(stdout,0,_IONBF,0); AddVectoredExceptionHandler(1,Veh); AfxWinInit(GetModuleHandle(0),0,GetCommandLine(),0);
 auto show=[](CSettingsStore&s){ Peek&p=(Peek&)s; printf("%s ro %d admin %d user %d\n",s.GetRuntimeClass()->m_lpszClassName,p.m_bReadOnly,p.m_bAdmin,(int)p.m_dwUserData); };
 T("sp00",[&]{ SP s; show(s.Create(0,0)); printf("%d\n", s.P()!=0); });
 T("sp57",[&]{ SP s(77); show(s.Create(5,7)); });
 T("twice",[&]{ SP s; auto*a=&s.Create(0,0); auto*b=&s.Create(1,1); printf("same %d\n",a==b); show(*b);});
 T("derived",[&]{ printf("set %d\n",CSettingsStoreSP::SetRuntimeClass(RUNTIME_CLASS(Store))); SP s(3); show(s.Create(1,0)); });
 T("null",[&]{ printf("set %d\n",CSettingsStoreSP::SetRuntimeClass(NULL)); SP s(3); show(s.Create(1,0)); });
 T("wrong",[&]{ printf("set %d\n",CSettingsStoreSP::SetRuntimeClass(RUNTIME_CLASS(CWnd))); });
 T("instance",[&]{ auto f=Fn<HINSTANCE(*)()>("?AfxGetInstanceHandleHelper@@YAPEAUHINSTANCE__@@XZ"); if(f){ printf("%d\n", f()==AfxGetInstanceHandle()); AfxGetModuleState()->m_hCurrentInstanceHandle=(HINSTANCE)0x1230000; printf("%p\n",f()); AfxGetModuleState()->m_hCurrentInstanceHandle=GetModuleHandle(0);} });
 T("mapsocket",[&]{ CMapPtrToPtr m; for(int i=0;i<40;++i) m[(void*)(ULONG_PTR)(i*37)]=(void*)(ULONG_PTR)i; POSITION p=m.GetStartPosition(); while(p){void*k,*v; m.GetNextAssoc(p,k,v); printf("%d ",(int)(ULONG_PTR)k);} puts(""); });
 T("app",[&]{ printf("%d pol %d\n",app.CWinApp::InitApplication(),app.pol); printf("reg %d\n",app.CWinApp::Register()); auto r=Fn<BOOL(*)(void*)>("?Register@CWinApp@@UEAAHXZ"); printf("%d\n",r(0)); });
 T("rich",[&]{ AfxInitRichEdit2(); CWnd w; w.CreateEx(0,AfxRegisterWndClass(0),L"x",WS_OVERLAPPED,0,0,100,100,0,0); HWND h; { Rich r; printf("%d ",r.Create(WS_CHILD,CRect(0,0,9,9),&w,1)); h=r.m_hWnd; } printf("window left %d\n",IsWindow(h)); w.DestroyWindow(); });
 auto quit=Fn<void(*)(int)>("?AfxPostQuitMessage@@YAXH@Z");
 T("quit",[&]{ MSG m; printf("before %d ",PeekMessage(&m,0,WM_QUIT,WM_QUIT,PM_REMOVE)); quit(5); BOOL b=PeekMessage(&m,0,0,0,PM_REMOVE); while(b&&m.message!=WM_QUIT) b=PeekMessage(&m,0,0,0,PM_REMOVE); printf("msg %x code %d\n",m.message,(int)m.wParam); quit(-2); b=PeekMessage(&m,0,0,0,PM_REMOVE); printf("again %d %x %d\n",b,m.message,(int)m.wParam); });
 T("fixed",[&]{ struct FA{UINT a,b;void*bl;void*fr;CRITICAL_SECTION cs;char pad[64];}; auto c=Fn<void*(*)(void*,UINT,UINT)>("??0CFixedAlloc@@QEAA@II@Z"); auto al=Fn<void*(*)(void*)>("?Alloc@CFixedAlloc@@QEAAPEAXXZ"); auto d=Fn<void(*)(void*)>("??1CFixedAlloc@@QEAA@XZ"); if(!c)return; for(UINT s:{0u,1u,3u,8u,20u,100u}) for(UINT n:{0u,1u,2u,64u}){ FA f; memset(&f,0xcc,sizeof f); try{ printf("%u,%u: same %d ",s,n,c(&f,s,n)==(void*)&f); printf("size %u count %u %p %p cs %d ",f.a,f.b,f.bl,f.fr,f.cs.LockCount); if(n){ char*p=(char*)al(&f),*q=(char*)al(&f); printf("d %d",(n>1)?(int)(q-p):0);} d(&f); }catch(CException*e){ printf("%s",e->GetRuntimeClass()->m_lpszClassName); e->Delete(); } puts(""); } });
 TerminateProcess(GetCurrentProcess(),0); }
