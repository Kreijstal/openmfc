#include <afxwin.h>
#include <afxcontrolbars.h>
#include <cstdio>
#include <vector>
#define P(...) (printf(__VA_ARGS__), putchar('\n'))
struct App : CWinAppEx { using CWinAppEx::SetRegistryKey; }; struct Frame : CFrameWndEx { Frame(){} ~Frame(){} };
inline void Start(){ setvbuf(stdout,0,_IONBF,0); AfxWinInit(GetModuleHandle(0),0,GetCommandLine(),0); AfxOleInit(); ((App*)AfxGetApp())->SetRegistryKey(L"OpenMFCToolbarEdits"); INITCOMMONCONTROLSEX i={sizeof i,ICC_WIN95_CLASSES|ICC_USEREX_CLASSES}; InitCommonControlsEx(&i);}
inline void Stop(){ P("done"); TerminateProcess(GetCurrentProcess(),0); }
inline void Pump(){ MSG m; while(PeekMessage(&m,0,0,0,PM_REMOVE)){ if(!AfxGetThread()->PreTranslateMessage(&m)){TranslateMessage(&m);DispatchMessage(&m);} } }
inline const char* Rc(const RECT& r){ static char b[8][60]; static int n; char*p=b[n=(n+1)%8]; sprintf(p,"(%ld %ld %ld %ld)",r.left,r.top,r.right,r.bottom); return p; }
// bytes that changed in an object, as int index of dwords
struct Snap { std::vector<int> v; void*p; Snap(void*o,size_t n):v((int*)o,(int*)((char*)o+n)),p(o){} void Diff(const char*t){ int*q=(int*)p; for(size_t i=0;i<v.size();++i) if(q[i]!=v[i]) printf("  %s +%zu: %d -> %d\n",t,i*4,v[i],q[i]); v.assign(q,q+v.size()); } };
