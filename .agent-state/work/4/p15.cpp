#include "srv.h"
#include "ctx.h"
extern App theApp;
void Run() {
  auto* other = new CWnd; other->CreateEx(0, L"STATIC", L"x", WS_OVERLAPPEDWINDOW | WS_VISIBLE, CRect(0, 0, 50, 50), nullptr, 0);
  { Ctx c(0); auto* it = c.it; g_on = false; Frame* f[4] = {c.main}; View* v[4] = {c.view}; for (int i = 1; i < 4; ++i) { f[i] = new Frame; f[i]->Create(nullptr, L"F", WS_OVERLAPPEDWINDOW, CRect(0, 0, 300, 300)); v[i] = new View; CCreateContext cc{}; cc.m_pCurrentDoc = c.doc; v[i]->Create(nullptr, nullptr, WS_CHILD | WS_VISIBLE, CRect(0, 0, 300, 200), f[i], AFX_IDW_PANE_FIRST, &cc); f[i]->SetActiveView(v[i]); }
  for (int vis = 1; vis < 16; vis += (vis == 1 ? 2 : 4)) for (int act = -2; act < 4; ++act) for (int mw = -1; mw < 4; mw += 2) { for (int i = 0; i < 4; ++i) f[i]->ShowWindow(vis >> i & 1 ? SW_SHOW : SW_HIDE); if (act >= 0 && !(vis >> act & 1)) continue; if (act == -1) other->SetFocus(); else if (act == -2) ::SetFocus(nullptr); else { ::SetActiveWindow(f[act]->m_hWnd); v[act]->SetFocus(); }
    theApp.m_pMainWnd = mw < 0 ? nullptr : f[mw]; it->m_pView = nullptr; it->CanActivate(); int r = -1; for (int i = 0; i < 4; ++i) if (it->m_pView == v[i]) r = i; printf("vis %x act %d main %d -> %d\n", vis, act, mw, r); } theApp.m_pMainWnd = nullptr; }
  { Ctx c(1); g_on = true; auto* it = c.it; Safe("show child", [&] { it->OnShowItem(); }); it->m_pView = c.view; Safe("show child with view", [&] { it->OnShowItem(); }); }
  // two views in one frame
  { Ctx c(0); g_on = false; auto* it = c.it; auto* v2 = new View; CCreateContext cc{}; cc.m_pCurrentDoc = c.doc; v2->Create(nullptr, nullptr, WS_CHILD | WS_VISIBLE, CRect(0, 0, 300, 200), c.main, 777, &cc); it->CanActivate(); printf("one frame: %d %d\n", it->m_pView == c.view, it->m_pView == v2); c.main->SetActiveView(v2); it->m_pView = nullptr; it->CanActivate(); printf("one frame, second active: %d %d\n", it->m_pView == c.view, it->m_pView == v2); v2->SetFocus();  it->m_pView = nullptr; it->CanActivate(); printf("one frame, second focus: %d %d\n", it->m_pView == c.view, it->m_pView == v2); }
}
MAIN
