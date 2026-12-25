#pragma once
#include <afxwin.h>
#include <afxext.h>
#include <afxole.h>
#include <afxcontrolbars.h>
#include <cstdio>
#include <cstdlib>
#include <string>
#define P(...) std::printf(__VA_ARGS__)
inline LONG CALLBACK Crash(EXCEPTION_POINTERS* x) {
    if (x->ExceptionRecord->ExceptionCode == EXCEPTION_ACCESS_VIOLATION) std::printf("CRASH\n");
    return EXCEPTION_CONTINUE_SEARCH;
}
struct App : CWinAppEx { App() : CWinAppEx(FALSE) {} };
inline App theApp;
struct ImplPeek : CFrameImpl {
    using CFrameImpl::m_uiUserToolbarFirst; using CFrameImpl::m_uiUserToolbarLast; using CFrameImpl::m_nIDDefaultResource;
    using CFrameImpl::m_bIsWindowRgn; using CFrameImpl::m_bHasBorder; using CFrameImpl::m_bIsMDIChildFrame; using CFrameImpl::m_bIsOleInPlaceActive;
    using CFrameImpl::m_bHadCaption; using CFrameImpl::m_bLoadDockState; using CFrameImpl::m_hDefaultMenu; using CFrameImpl::m_lstCaptionSysButtons;
    using CFrameImpl::m_pMenuBar; using CFrameImpl::m_pFrame; using CFrameImpl::m_pDockManager; using CFrameImpl::m_pRibbonBar; using CFrameImpl::m_pRibbonStatusBar;
    using CFrameImpl::m_FullScreenMgr;
};
inline void PumpAll(int n = 500) { MSG m; while (n-- && ::PeekMessageW(&m, nullptr, 0, 0, PM_REMOVE)) if (!AfxPreTranslateMessage(&m)) { ::TranslateMessage(&m); ::DispatchMessageW(&m); } }
inline CRect WB(HWND h) { CRect r; ::GetWindowRect(h, r); return r; }
inline CRect PB(HWND h) { CRect r = WB(h); ::MapWindowPoints(nullptr, ::GetParent(h), (POINT*)(RECT*)r, 2); return r; }
inline void R(const char* t, const CRect& r) { P("%s %d,%d %dx%d\n", t, r.left, r.top, r.Width(), r.Height()); }
inline void Start() {
    std::setvbuf(stdout, nullptr, _IONBF, 0);
    ::AddVectoredExceptionHandler(1, Crash);
    AfxWinInit(::GetModuleHandleW(nullptr), nullptr, ::GetCommandLineW(), SW_SHOW);
    AfxOleInit();
}
inline void Start(const wchar_t* key) {
    Start();
    free((void*)theApp.m_pszRegistryKey); theApp.m_pszRegistryKey = _wcsdup(key);
    free((void*)theApp.m_pszProfileName); theApp.m_pszProfileName = _wcsdup(key);
}
[[noreturn]] inline void End() { P("end\n"); ::TerminateProcess(::GetCurrentProcess(), 0); ::abort(); }
// Like CMDIChildWnd::Create of Microsoft's DLL: the window is shown after its creation.
inline BOOL OpenChild(CMDIChildWndEx& c, const wchar_t* t, DWORD style, const RECT& r, CMDIFrameWndEx& f) {
    if (!static_cast<CMDIChildWnd&>(c).Create(nullptr, t, style & ~(WS_VISIBLE | WS_MAXIMIZE), r, &f)) return FALSE;
    if (style & WS_VISIBLE) { c.BringWindowToTop(); c.ShowWindow(style & WS_MAXIMIZE ? SW_SHOWMAXIMIZED : SW_SHOW); }
    return TRUE;
}
