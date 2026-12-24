#include "vm.h"
#include <afxole.h>
CWinApp app;
struct FX : CFrameWndEx { using CFrameWndEx::m_dockManager; }; struct MX : CMDIFrameWndEx {using CMDIFrameWndEx::m_dockManager;}; struct CX : CMDIChildWndEx {using CMDIChildWndEx::m_dockManager;}; struct IP : COleIPFrameWndEx {using COleIPFrameWndEx::m_dockManager;}; struct Mini : CPaneFrameWnd {}; struct DP : CDockablePane {};
struct D : CDialog { template<class T> static T* Make(T* d, DWORD st) { struct { DLGTEMPLATE t; WORD z[3]; } t = {}; t.t.style = st; t.t.cx = 200; t.t.cy = 100; d->CreateIndirect(&t.t); return d; } };
struct DX : CDialogEx {};
template<class F> void Run(const char* n, CWnd* w, F dm, bool dlg = false) { P("== %s %d\n", n, w && w->m_hWnd != 0); Bar b; b.log = true; b.m_bIsDlgControl = dlg; BOOL r = 9; Try("c", [&] { P("%d\n", r = b.CreateEx(w, 0)); }); P("wnd %d", b.m_hWnd != 0); if (b.m_hWnd) { P(" style %lx pane %lx ctl %lx", b.GetStyle(), b.CBasePane::GetPaneStyle(), b.m_dwControlBarStyle); CRect c; b.GetWindowRect(c); if (b.GetParent()) b.GetParent()->ScreenToClient(c); PR(" ", c); CDockingManager* m = dm(); if (m) { CObList l; m->GetPaneList(l, TRUE); P("panes %d\n", (int)l.GetCount()); } P("parentsite dlg=%d\n", b.m_bIsDlgControl); b.Dump("s"); b.DestroyWindow(); } P("\n"); }
int main() { setvbuf(stdout, 0, _IONBF, 0); AfxWinInit(GetModuleHandle(0), 0, GetCommandLine(), 0); AfxOleInit();
  auto none = [] { return (CDockingManager*)0; };
  auto f = new CFrameWnd; f->Create(0, L"f", WS_OVERLAPPEDWINDOW, CRect(0, 0, 500, 300));
  Run("pre", f, none); 
  Run("frame", f, none); Run("frame dlgctl", f, none, true);
  auto w = new CWnd; w->CreateEx(0, AfxRegisterWndClass(0), L"g", WS_POPUP, CRect(0, 0, 500, 300), 0, 0); Run("wnd", w, none); Run("wnd dlgctl", w, none, true);
  auto fx = new FX; Try("fx", [&]{ fx->Create(0, L"f", WS_OVERLAPPEDWINDOW, CRect(0, 0, 500, 300)); }); Run("fx", fx, [&] { return &fx->m_dockManager; }); Run("fxd", fx, [&] { return &fx->m_dockManager; }, true);
  Run("frame", f, none);
  { auto k = new CWnd; k->CreateEx(0, AfxRegisterWndClass(0), L"g", WS_CHILD, CRect(0, 0, 500, 300), fx, 0); Run("child of fx", k, none); }
  Run("frame", f, none);
  { auto k = new CWnd; k->CreateEx(0, AfxRegisterWndClass(0), L"g", WS_CHILD, CRect(0, 0, 500, 300), f, 0); Run("child of f", k, none); }
  auto mx = new MX; mx->Create(0, L"f", WS_OVERLAPPEDWINDOW, CRect(0, 0, 500, 300)); Run("mx", mx, [&] { return &mx->m_dockManager; });
  auto ip = new IP; P("%d\n", ip->CFrameWnd::Create(0, L"c", WS_CHILD, CRect(0, 0, 100, 100), f)); Run("ip", ip, [&] { return &ip->m_dockManager; });
  auto dg = D::Make(new D, WS_POPUP); Run("dlg", dg, none); Run("dlgx", D::Make(new DX, WS_POPUP), none); Run("dlgc", D::Make((D*)new CDialog, WS_POPUP), none);
  Run("frame", f, none);
  { auto k = new CWnd; k->CreateEx(0, AfxRegisterWndClass(0), L"g", WS_CHILD, CRect(0, 0, 500, 300), dg, 0); Run("child of dlg", k, none); }
  auto dp = new DP; dp->Create(L"d", fx, CRect(0, 0, 50, 50), TRUE, 99, WS_CHILD); Run("dockable", dp, none);
  Run("desktop", CWnd::GetDesktopWindow(), none);
  { auto z = new CWnd; Run("nohwnd", z, none); auto zf = new FX; Run("nohwnd fx", zf, none); auto zd = new CDialog; Run("nohwnd dlg", zd, none);}
  TerminateProcess(GetCurrentProcess(), 0); }
