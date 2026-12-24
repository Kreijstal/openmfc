#pragma once
#include <afxwin.h>
#include <afxext.h>
#include <afxpriv.h>
#include <afxole.h>
#include <afxcmn.h>
#include <stdio.h>
#include <string>
#include <map>
inline int depth=0;
#define P(...) (printf("%*s",depth*2,""),printf(__VA_ARGS__),printf("\n"))
struct Nest{Nest(){++depth;}~Nest(){--depth;}};
inline std::map<HWND,const char*> names;
inline const char* N(HWND h){ static char b[8][32]; static int i; if(!h) return "0"; if(names.count(h)) return names[h]; char*p=b[i++&7]; if(h==::GetDesktopWindow()) return "desktop"; wchar_t c[24]; if(::GetClassNameW(h,c,24)){ snprintf(p,32,"<%ls>",c); } else strcpy(p,"?"); return p;}
inline const char* N(const CWnd*w){return w?N(w->m_hWnd):"null";}
inline const char* M(UINT m){ static char b[8][16]; static int i; switch(m){
#define X(n) case n: return #n;
X(WM_CREATE)X(WM_DESTROY)X(WM_NCCREATE)X(WM_NCDESTROY)X(WM_NCACTIVATE)X(WM_ACTIVATE)X(WM_SETFOCUS)X(WM_KILLFOCUS)X(WM_ENABLE)X(WM_SYSCOMMAND)X(WM_CLOSE)X(WM_SIZE)X(WM_MOVE)X(WM_COMMAND)X(WM_SHOWWINDOW)X(WM_SETTEXT)X(WM_MDIACTIVATE)X(WM_HELP)X(WM_COMMANDHELP)X(WM_HELPHITTEST)X(WM_EXITHELPMODE)X(WM_FLOATSTATUS)X(WM_ACTIVATETOPLEVEL)X(WM_SETMESSAGESTRING)X(WM_POPMESSAGESTRING)X(WM_IDLEUPDATECMDUI)X(WM_INITIALUPDATE)X(WM_HELPPROMPTADDR)X(WM_QUERYCENTERWND)X(WM_DISABLEMODAL)X(WM_RECALCPARENT)X(WM_SIZEPARENT)X(WM_MOUSEACTIVATE)X(WM_CHILDACTIVATE)X(WM_CANCELMODE)X(WM_CAPTURECHANGED)X(WM_QUIT)X(WM_NCHITTEST)X(WM_GETMINMAXINFO)X(WM_NCCALCSIZE)X(WM_WINDOWPOSCHANGING)X(WM_WINDOWPOSCHANGED)X(WM_GETTEXT)X(WM_GETTEXTLENGTH)X(WM_STYLECHANGING)X(WM_STYLECHANGED)X(WM_ERASEBKGND)X(WM_PAINT)X(WM_NCPAINT)X(WM_SETCURSOR)X(WM_PARENTNOTIFY)X(WM_ACTIVATEAPP)X(WM_GETICON)X(WM_ENDSESSION)X(WM_QUERYENDSESSION)X(WM_MDIGETACTIVE)X(WM_MDISETMENU)X(WM_MDIREFRESHMENU)X(WM_MDIDESTROY)X(WM_MDICREATE)X(WM_QUERYOPEN)X(WM_KICKIDLE)
#undef X
} char*p=b[i++&7]; snprintf(p,16,"0x%x",m); return p;}
inline const char* R(const RECT&r){static char b[8][64];static int i;char*p=b[i++&7];snprintf(p,64,"(%ld,%ld,%ld,%ld)",r.left,r.top,r.right,r.bottom);return p;}
inline bool Noise(UINT m){ switch(m){case WM_NCHITTEST:case WM_NCPAINT:case WM_PAINT:case WM_ERASEBKGND:case WM_GETTEXT:case WM_GETTEXTLENGTH:case WM_SETCURSOR:case WM_GETICON:case WM_NCCALCSIZE:case WM_WINDOWPOSCHANGED:case WM_WINDOWPOSCHANGING:case WM_GETMINMAXINFO:case WM_NCMOUSEMOVE:case WM_MOUSEMOVE:case 0x0281:case 0x0282:case 0x31f:return true;} return m>=0xc000;}
// protected members of the base classes
template<class T> struct Open : T { using T::T; };
template<class F> F Exp(const char* n){ static HMODULE m=::GetModuleHandleW(L"mfc140u.dll")?::GetModuleHandleW(L"mfc140u.dll"):::GetModuleHandleW(L"openmfc.dll"); return (F)::GetProcAddress(m,n);}
#define DONE() ::TerminateProcess(::GetCurrentProcess(),0)
inline void Pump(){MSG m; while(::PeekMessageW(&m,0,0,0,PM_REMOVE)){ if(m.message==WM_QUIT){P("QUIT %d",(int)m.wParam);break;} ::TranslateMessage(&m);::DispatchMessageW(&m);} }
struct Guard{ };
