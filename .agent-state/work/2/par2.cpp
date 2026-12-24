#include "vm.h"
#include <afxole.h>
#include <afxpriv.h>
CWinApp app; struct FX : CFrameWndEx {}; 
struct Mini : CMiniFrameWnd {}; struct MC : CMDIChildWndEx {}; struct M : CMDIFrameWndEx {};
int main() { setvbuf(stdout, 0, _IONBF, 0); AfxWinInit(GetModuleHandle(0), 0, GetCommandLine(), 0); AfxOleInit();
  auto f = new CFrameWnd; f->Create(0, L"f", WS_OVERLAPPEDWINDOW, CRect(0, 0, 500, 300));
  auto x = new FX; x->Create(0, L"f", WS_OVERLAPPEDWINDOW, CRect(0, 0, 500, 300));
  for (CWnd* w : {(CWnd*)f, (CWnd*)x}) for (DWORD st : {0ul, (DWORD)WS_CHILD, (DWORD)WS_POPUP, (DWORD)(WS_CHILD | WS_VISIBLE | CBRS_TOP), (DWORD)(WS_CHILD | CBRS_ALIGN_ANY), (DWORD)WS_CHILD|WS_VSCROLL|WS_BORDER}) for (DWORD c : {0ul, 0xfffffffful, (DWORD)WS_CHILD}) {
    Bar b; b.log = 1; P("%d %lx %lx: ", w == x, st, c); BOOL r = 9; Try("c", [&] { P("%d ", r = b.CreateEx(w, c, st, 5)); }); if (b.m_hWnd) { CRect k; b.GetWindowRect(k); w->ScreenToClient(k); P("style %lx ex %lx pane %lx ctl %lx id %d\n", b.GetStyle(), b.GetExStyle(), b.CBasePane::GetPaneStyle(), b.m_dwControlBarStyle, b.GetDlgCtrlID()); PR(" ", k); b.DestroyWindow(); } }
  Try("stat", [&] { CStatusBar s; P("CStatusBar %d\n", s.Create(f)); s.DestroyWindow(); });
  Try("tb", [&] { CMFCToolBar s; P("tb %d\n", s.Create(f)); s.DestroyWindow(); });
  Try("mini", [&] { auto s = new Mini; P("mini %d\n", s->Create(0, L"", WS_POPUP, CRect(0, 0, 9, 9), f)); Bar b; P("%d\n", b.Create(s)); b.DestroyWindow(); });
  Try("pf", [&] { auto s = new CPaneFrameWnd; P("pf %d\n", s->Create(0, WS_POPUP, CRect(0, 0, 9, 9), x)); Bar b; P("%d\n", b.Create(s)); b.DestroyWindow(); });
  Try("twice", [&] { Bar b; P("%d\n", b.Create(x)); P("%d\n", b.Create(x)); b.DestroyWindow(); });
  Try("two", [&] { Bar b, c; P("%d\n", b.Create(x)); P("%d\n", c.Create(x)); c.DestroyWindow(); b.DestroyWindow(); P("%d\n", b.Create(x));b.DestroyWindow(); });
  TerminateProcess(GetCurrentProcess(), 0); }
