#pragma once
#include <afxwin.h>
#include <afxole.h>
#include <afxcontrolbars.h>
#include <afxodlgs.h>
#include <cstdio>
#include <cstdarg>
#include <vector>
#include <string>
inline void P(const char* f, ...) { va_list a; va_start(a,f); std::vprintf(f,a); va_end(a); std::printf("\n"); }
struct App : CWinAppEx { using CWinAppEx::SetRegistryKey; } theApp_;
struct Bar : CMFCToolBar {
  using CMFCToolBar::InsertButton; using CMFCToolBar::m_iHighlighted; using CMFCToolBar::m_bTracked;
  bool quiet=true;
  void OnUpdateCmdUI(CFrameWnd* f, BOOL b) override { if(!quiet) CMFCToolBar::OnUpdateCmdUI(f,b); }
};
struct Frame : CFrameWndEx {
  bool log=false;
  BOOL OnCommand(WPARAM w, LPARAM l) override { if(log) P("frame WM_COMMAND id %d code %x lp %d", LOWORD(w), HIWORD(w), l!=0); return CFrameWndEx::OnCommand(w,l); }
  BOOL OnNotify(WPARAM w, LPARAM l, LRESULT* r) override { if(log) P("frame WM_NOTIFY id %d code %d", (int)w, (int)((NMHDR*)l)->code); return CFrameWndEx::OnNotify(w,l,r); }
  BOOL OnCmdMsg(UINT id, int code, void* e, AFX_CMDHANDLERINFO* h) override { if(log && code!=-1) P("frame OnCmdMsg id %u code %x", id, code); return CFrameWndEx::OnCmdMsg(id,code,e,h); }
};
inline const char* R(const CRect& r) { static char b[8][64]; static int i; i=(i+1)&7; sprintf(b[i],"%d,%d,%d,%d",r.left,r.top,r.right,r.bottom); return b[i]; }
inline CRect In(CWnd* p, HWND w) { CRect r; ::GetWindowRect(w,r); p->ScreenToClient(r); return r; }
inline void Pump() { MSG m; while(::PeekMessage(&m,0,0,0,PM_REMOVE)) { if(!AfxPreTranslateMessage(&m)) { ::TranslateMessage(&m); ::DispatchMessage(&m);} } }
inline LONG CALLBACK Crash(EXCEPTION_POINTERS* e) { if(e->ExceptionRecord->ExceptionCode==0xC0000005){ static int n; if(n++<3) P("CRASH"); } return EXCEPTION_CONTINUE_SEARCH; }
inline Frame* Start() {
  setvbuf(stdout,nullptr,_IONBF,0);
  AddVectoredExceptionHandler(1,(PVECTORED_EXCEPTION_HANDLER)Crash);
  AfxWinInit(::GetModuleHandle(nullptr),nullptr,::GetCommandLine(),0); AfxOleInit();
  INITCOMMONCONTROLSEX c{sizeof c,ICC_WIN95_CLASSES|ICC_DATE_CLASSES}; InitCommonControlsEx(&c);
  theApp_.SetRegistryKey(L"probe"); theApp_.InitContextMenuManager(); 
  ::SetCursorPos(1000,700);
  auto* f=new Frame; f->Create(nullptr,L"f",WS_OVERLAPPEDWINDOW|WS_VISIBLE,CRect(20,20,720,520)); theApp_.m_pMainWnd=f; return f;
}
inline void Done() { P("done"); ::TerminateProcess(::GetCurrentProcess(),0); }
template<class F> void Try(const char* t, F f) { __try { f(); } __except(1) { P("%s crashed",t); } }
template<class F> void Thr(const char* t, F f) { try { f(); } catch(CException* e) { P("%s threw %s",t,e->GetRuntimeClass()->m_lpszClassName); e->Delete(); } catch(...) { P("%s threw other",t); } }
