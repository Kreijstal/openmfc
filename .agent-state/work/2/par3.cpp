#include "vm.h"
#include <afxole.h>
CWinApp app; struct FX : CFrameWndEx {}; struct MC : CMDIChildWndEx {}; struct M : CMDIFrameWndEx {}; struct IP : COleIPFrameWndEx {}; struct DI : COleDocIPFrameWndEx {}; struct FV : CFormView { FV() : CFormView(1) {} };
template<class T> T* Make(T* d, DWORD st, CWnd* p) { struct { DLGTEMPLATE t; WORD z[3]; } t = {}; t.t.style = st; t.t.cx = 200; t.t.cy = 100; d->CreateIndirect(&t.t, p); return d; }
int main() { setvbuf(stdout, 0, _IONBF, 0); AfxWinInit(GetModuleHandle(0), 0, GetCommandLine(), 0); AfxOleInit();
  auto f = new CFrameWnd; f->Create(0, L"f", WS_OVERLAPPEDWINDOW, CRect(0, 0, 500, 300));
  auto x = new FX; x->Create(0, L"f", WS_OVERLAPPEDWINDOW, CRect(0, 0, 500, 300));
  auto x2 = new FX; x2->Create(0, L"f", WS_POPUP, CRect(0, 0, 500, 300));
  CWnd* k = new CWnd; k->CreateEx(0, AfxRegisterWndClass(0), L"g", WS_CHILD, CRect(0, 0, 500, 300), x, 0);
  CDialog* d1 = Make(new CDialog, WS_POPUP, x), *d2 = Make(new CDialog, WS_CHILD, x), *d3 = Make(new CDialogEx, WS_CHILD, f), *d4 = Make(new CDialogEx, WS_POPUP|WS_THICKFRAME, x), *d5 = Make(new CDialogEx, WS_POPUP|WS_THICKFRAME, 0);
  CWnd* di = new DI;
  for (CWnd* m : {(CWnd*)0, (CWnd*)f, (CWnd*)x, (CWnd*)d1}) { AfxGetThread()->m_pMainWnd = m; P("main\n"); int i = 0; for (CWnd* w : {(CWnd*)f, (CWnd*)x, (CWnd*)x2, k, (CWnd*)d1, (CWnd*)d2, (CWnd*)d3, (CWnd*)d4, (CWnd*)d5, di}) { P("%d ", i++); Bar b; Try("c", [&] { P("%d ", b.Create(w)); }); if (b.m_hWnd) P("%lx %p\n", b.GetStyle(), (void*)(b.GetParent() == w)); b.DestroyWindow(); } }
  AfxGetThread()->m_pMainWnd = 0; TerminateProcess(GetCurrentProcess(), 0); }
