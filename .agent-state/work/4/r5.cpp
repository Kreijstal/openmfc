#include "srv.h"
#include "ctx.h"
extern App theApp;
void Run() { auto quiet = [&](auto f) { bool on = g_on; g_on = false; f(); g_on = on; };
  for (int mode = 0; mode < 2; ++mode) { Ctx c(mode); auto* it = c.it; auto* v = c.view; quiet([&] { it->CreateNewItem(kClass); it->m_pView = v; v->SetFocus(); }); auto* cw = new CWnd; cw->CreateEx(0, AfxRegisterWndClass(0), L"", WS_CHILD | WS_VISIBLE, CRect(0, 0, 9, 9), v, 9); auto* cf = new CFrameWnd; cf->Create(nullptr, L"", WS_CHILD | WS_VISIBLE, CRect(0, 0, 9, 9), v); auto* tf = new CFrameWnd; tf->Create(nullptr, L"top");
    struct { const char* n; CWnd* w; } t[] = {{"null", nullptr}, {"main", c.main}, {"child frame of view", cf}, {"child of view", cw}, {"other top", tf}};
    for (int which = 0; which < 2; ++which) for (auto& x : t) { printf("== mode %d %s = %s\n", mode, which ? "main wnd" : "active wnd", x.n); Safe("s", [&] { (which ? theApp.m_pMainWnd : theApp.m_pActiveWnd) = x.w; it->OnShowItem(); }); theApp.m_pMainWnd = theApp.m_pActiveWnd = nullptr; }
    printf("== focus in child frame\n"); cf->SetFocus(); Safe("s", [&] { it->OnShowItem(); }); printf("== focus in child\n"); cw->SetFocus(); Safe("s", [&] { it->OnShowItem(); L("focus child %d", GetFocus() == cw->m_hWnd); }); printf("== main hidden\n"); c.main->ShowWindow(SW_HIDE); Safe("s", [&] { it->OnShowItem(); }); }
}
MAIN
