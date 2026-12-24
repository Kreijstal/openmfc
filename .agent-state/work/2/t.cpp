#include "vm.h"
CWinApp app;
struct FX : CFrameWndEx {};
int main() { setvbuf(stdout, 0, _IONBF, 0); AfxWinInit(GetModuleHandle(0), 0, GetCommandLine(), 0);
  auto f = new CFrameWnd; P("%d\n", f->Create(0, L"f", WS_OVERLAPPEDWINDOW, CRect(0, 0, 500, 300))); P("%d\n", IsWindow(*f));
  auto g = new CWnd; P("%d\n", g->CreateEx(0, AfxRegisterWndClass(0), L"g", WS_POPUP, CRect(0, 0, 500, 300), 0, 0));
  for (CWnd* w : {(CWnd*)f, g}) { Bar b; Try("c", [&] { P("%d\n", b.Create(w)); }); { CMFCStatusBar q; Try("q", [&] { P("%d\n", q.Create(w)); }); } { CMFCToolBar q; Try("q", [&] { P("%d\n", q.Create(w)); }); } }
  auto x = new FX; P("%d\n", x->Create(0, L"f", WS_OVERLAPPEDWINDOW, CRect(0, 0, 500, 300)));
  for (CWnd* w : {(CWnd*)x}) { Bar b; Try("c", [&] { P("%d\n", b.Create(w)); });} 
  TerminateProcess(GetCurrentProcess(), 0); }
