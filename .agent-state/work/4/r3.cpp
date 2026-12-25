// Which way of closing the main frame posts WM_QUIT?
#define _CRT_SECURE_NO_WARNINGS
#include <afxwin.h>
#include <afxole.h>
#include <stdio.h>
struct App3 : CWinApp { int run = 0; } app3;
struct Fr : CFrameWnd { DECLARE_DYNCREATE(Fr) static int alive; Fr() { ++alive; } ~Fr() { --alive; } BOOL DestroyWindow() override { printf("  DestroyWindow alive %d hwnd %d\n", alive, !!m_hWnd); return CFrameWnd::DestroyWindow(); } void PostNcDestroy() override { MSG m; printf("  PostNcDestroy quit %d\n", PeekMessage(&m, nullptr, WM_QUIT, WM_QUIT, PM_NOREMOVE)); CFrameWnd::PostNcDestroy(); } }; int Fr::alive = 0;
IMPLEMENT_DYNCREATE(Fr, CFrameWnd)
struct Vw : CView { DECLARE_DYNCREATE(Vw) void OnDraw(CDC*) override {} }; IMPLEMENT_DYNCREATE(Vw, CView)
struct PDoc : CDocument { DECLARE_DYNCREATE(PDoc) }; IMPLEMENT_DYNCREATE(PDoc, CDocument)
struct ODoc : COleDocument { DECLARE_DYNCREATE(ODoc) }; IMPLEMENT_DYNCREATE(ODoc, COleDocument)
int Filter(EXCEPTION_POINTERS* e) { printf("CRASH %lx %s\n", e->ExceptionRecord->ExceptionCode, e->ExceptionRecord->ExceptionInformation[0] ? "write" : "read"); return 1; }
template<class F> void Guard(F f) { __try { f(); } __except (Filter(GetExceptionInformation())) {} }
long Locks() { return AfxGetModuleState()->m_nObjectCount; }
void Case(int kind, int how, bool keep) {
    printf("== doc %d how %d keep %d dll %d\n", kind, how, keep, AfxGetModuleState()->m_bDLL);
    auto* t = new CSingleDocTemplate(1, kind ? RUNTIME_CLASS(ODoc) : RUNTIME_CLASS(PDoc), RUNTIME_CLASS(Fr), RUNTIME_CLASS(Vw)); app3.AddDocTemplate(t);
    CDocument* d = kind ? (CDocument*)new ODoc : new PDoc; t->AddDocument(d); auto* f = new Fr; CCreateContext x{}; x.m_pCurrentDoc = d; x.m_pNewViewClass = RUNTIME_CLASS(Vw);
    f->Create(nullptr, L"Main", WS_OVERLAPPEDWINDOW, CRect(0, 0, 300, 200), nullptr, nullptr, 0, &x); f->InitialUpdateFrame(d, FALSE); app3.m_pMainWnd = f; AfxOleSetUserCtrl(TRUE);
    if (kind == 2) new COleClientItem((COleDocument*)d); if (keep) AfxOleLockApp();
    HWND w = f->m_hWnd; printf("  locks %ld\n", Locks());
    Guard([&] { if (how == 0) SendMessage(w, WM_CLOSE, 0, 0); if (how == 1) d->OnCloseDocument(); if (how == 2) f->DestroyWindow(); });
    int q = 0; MSG m; while (PeekMessage(&m, nullptr, 0, 0, PM_REMOVE)) if (m.message == WM_QUIT) ++q; else DispatchMessage(&m);
    printf("  window %d main %d alive %d quit %d locks %ld user %d\n", IsWindow(w), !!app3.m_pMainWnd, Fr::alive, q, Locks(), AfxOleGetUserCtrl()); app3.m_pMainWnd = nullptr; if (keep) AfxOleUnlockApp(); if (how == 2 && kind < 2) {}
}
int main() { setvbuf(stdout, nullptr, _IONBF, 0); AfxWinInit(GetModuleHandle(nullptr), nullptr, GetCommandLine(), 0); AfxOleInit(); for (int dll = 0; dll < 2; ++dll) for (int keep = 0; keep < 2; ++keep) for (int how = 0; how < 3; ++how) for (int kind = 0; kind < 3; ++kind) { AfxGetModuleState()->m_bDLL = dll; if (kind < 2 || !how) Case(kind, how, keep); } TerminateProcess(GetCurrentProcess(), 0); }
