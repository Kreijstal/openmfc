#include <afxwin.h>
#include <afxext.h>
#include <afxcontrolbars.h>
#include <afxvisualmanagervs2008.h>
#include <cstdio>
#include <string>
#include <functional>
#include <vector>
class App : public CWinAppEx { public: App(){ SetRegistryKey(L"OmSd"); } } app;
inline void Pump(){ MSG m; while(::PeekMessage(&m,0,0,0,PM_REMOVE)){ ::TranslateMessage(&m); ::DispatchMessage(&m);} }
inline void PR(const char* n,const RECT& r){ printf("%s(%ld,%ld,%ld,%ld)",n,r.left,r.top,r.right,r.bottom); }
template<class F> __declspec(noinline) void Call(F& f){ f(); }
template<class F> __declspec(noinline) bool Guard(F f){ __try{ Call(f); return true; }__except(EXCEPTION_EXECUTE_HANDLER){ puts("CRASH"); return false; } }
