#include "e2e.h"
int F(EXCEPTION_POINTERS* e) { printf("CRASH %lx info %llx\n", e->ExceptionRecord->ExceptionCode, (unsigned long long)e->ExceptionRecord->ExceptionInformation[1]); void* st[30]; int n = CaptureStackBackTrace(0, 30, st, nullptr); (void)n; return 1; }
template<class Fn> void G(const char* n, Fn f) { printf("--%s\n", n); __try { f(); } __except (F(GetExceptionInformation())) {} }
void Run() {
  G("close by document", [&] { Box b(false); auto* it = new CItem(b.doc); it->CreateNewItem(kSrv); it->DoVerb(OLEIVERB_SHOW, b.view); L("close"); theApp.m_pMainWnd = nullptr; b.doc->OnCloseDocument(); L("closed servers %d", !!Last()); delete b.doc; L("locks %ld", AfxGetModuleState()->m_nObjectCount); });
  G("server frame destroyed", [&] { Box b(false); auto* it = new CItem(b.doc); it->CreateNewItem(kSrv); it->DoVerb(OLEIVERB_SHOW, b.view); auto* f = Last()->m_pInPlaceFrame; L("destroy ip frame"); f->DestroyWindow(); L("server %d", !!Last()); it->S(); it->Close(); it->S(); theApp.m_pMainWnd = nullptr; b.doc->OnCloseDocument(); });
  G("window destroyed", [&] { Box b(false); auto* it = new CItem(b.doc); it->CreateNewItem(kSrv); it->DoVerb(OLEIVERB_SHOW, b.view); L("destroy"); theApp.m_pMainWnd = nullptr; b.main->DestroyWindow(); L("destroyed server %d", !!Last()); it->S(); b.doc->OnCloseDocument(); L("closed"); });
}
E2E
