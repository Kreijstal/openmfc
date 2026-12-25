#include "ipf.h"
struct MB : CToolBar { const char* n = "bar"; void OnUpdateCmdUI(CFrameWnd* f, BOOL b) override { L("%s.OnUpdateCmdUI %d", n, b); } LRESULT WindowProc(UINT m, WPARAM w, LPARAM l) override { if (m == WM_IDLEUPDATECMDUI) L("%s.idle %d", n, (int)w); return CToolBar::WindowProc(m, w, l); } };
struct PW : CWnd { const char* n; LRESULT WindowProc(UINT m, WPARAM w, LPARAM l) override { if (m == WM_IDLEUPDATECMDUI) L("%s.idle %d", n, (int)w); return CWnd::WindowProc(m, w, l); } };
struct CF : COleCntrFrameWnd { CF(IPF* f) : COleCntrFrameWnd(f) {} };
void Run() { Env e; g_on = false; e.Load(0); auto* f = e.f; f->logmsg = 0; HWND h = e.host.Detach(); auto* m = new CF(f); m->Attach(h); f->m_pMainFrame = m; f->m_lpFrame = &e.cont;
  auto mk = [&](CWnd* p, const char* n, UINT id) { auto* b = new MB; b->n = n; b->CreateEx(p, TBSTYLE_FLAT, WS_CHILD | WS_VISIBLE | CBRS_TOP, CRect(0, 0, 0, 0), id); return b; }; mk(f, "own", 300); auto* mb = mk(m, "main", 301); mk(m, "hidden", 302)->ShowWindow(SW_HIDE);
  auto pw = [&](CWnd* p, const char* n) { auto* w = new PW; w->n = n; w->Create(L"STATIC", L"", WS_CHILD | WS_VISIBLE, CRect(0, 0, 9, 9), p, 44); }; pw(m, "plain"); pw(mb, "inbar"); pw(f, "infra"); g_on = true;
  int depth = 0; Safe("idle", [&] { f->SendMessage(WM_IDLEUPDATECMDUI, 1, 0); }); Safe("idle 0", [&] { f->SendMessage(WM_IDLEUPDATECMDUI, 0, 0); });
  f->ShowWindow(SW_SHOW); m->ShowWindow(SW_SHOW); Safe("idle visible", [&] { f->SendMessage(WM_IDLEUPDATECMDUI, 1, 0); }); }
MAIN
