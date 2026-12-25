#pragma once
#include "plog.h"
// a frame or window that logs its messages (w/o noise) between quiet phases
template<class B> struct L:B{ const char*nm="?"; bool quiet=true; bool defs=false; using B::m_nFlags; using B::B;
 static const char* W(UINT m,WPARAM w){ static char b[8][24]; static int i; char*p=b[i++&7]; if(m==WM_ACTIVATE) snprintf(p,24,"%d",LOWORD(w)); else if(m==WM_KILLFOCUS||m==WM_SETFOCUS||m==WM_CAPTURECHANGED||m==WM_MDIACTIVATE||m==WM_PARENTNOTIFY||m==WM_PALETTECHANGED) snprintf(p,24,"%s",N((HWND)w)); else snprintf(p,24,"%llx",(unsigned long long)w); return p;}
 virtual void Extra(UINT,WPARAM,LPARAM){}
 LRESULT WindowProc(UINT m,WPARAM w,LPARAM l)override{ if(m==WM_NCCREATE) names[this->m_hWnd]=nm; if(quiet||Noise(m)) return B::WindowProc(m,w,l); P("%s %s %s%s",nm,M(m),W(m,w),l==0?"":l>0&&l<0x40000000&&(m==WM_COMMANDHELP||m==WM_COMMAND||m==WM_SYSCOMMAND||m==WM_SETMESSAGESTRING||m==WM_FLOATSTATUS)?" l":""); Extra(m,w,l); Nest n; LRESULT r=B::WindowProc(m,w,l); if(r&&m!=WM_NCACTIVATE&&m!=WM_NCCREATE&&m!=WM_SETTEXT&&m!=WM_HELPPROMPTADDR) P("= %llx",(unsigned long long)r); return r;}
 LRESULT DefWindowProc(UINT m,WPARAM w,LPARAM l)override{ if(!quiet&&defs&&!Noise(m)) P("%s Def %s %s",nm,M(m),W(m,w)); return B::DefWindowProc(m,w,l);}
 void PostNcDestroy()override{ if(!quiet) P("%s PostNcDestroy",nm);} };
struct App:CWinApp{ int DoMessageBox(LPCTSTR s,UINT t,UINT id)override{P("MessageBox %x %x '%ls'",t,id,s); return IDOK;} void WinHelp(DWORD_PTR d,UINT c)override{P("app WinHelp %llx %u",(long long)d,c);} void HtmlHelp(DWORD_PTR d,UINT c)override{P("app HtmlHelp %llx %u",(long long)d,c);} void WinHelpInternal(DWORD_PTR d,UINT c)override{P("app WinHelpInternal %llx %u",(long long)d,c);} };
#define INIT() setvbuf(stdout,0,_IONBF,0); AfxWinInit(::GetModuleHandle(0),0,GetCommandLineW(),0)
