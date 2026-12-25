#include "ipf.h"
struct HApp { };
void Where(Env& e, const char* n) { CRect a, b, c; e.f->GetWindowRect(&a); e.host.ScreenToClient(&a); e.view->GetWindowRect(&b); e.host.ScreenToClient(&b); e.view->GetClientRect(&c); e.view->ClientToScreen(&c); e.host.ScreenToClient(&c); L("%s frame%s view%s viewclient%s", n, R(&a), R(&b), R(&c)); }
struct MBar : CToolBar { void OnUpdateCmdUI(CFrameWnd* f, BOOL b) override { L("bar.OnUpdateCmdUI %s %d", f->GetRuntimeClass()->m_lpszClassName, b); } LRESULT WindowProc(UINT m, WPARAM w, LPARAM l) override { if (m == WM_IDLEUPDATECMDUI) L("bar.idle %d", (int)w); return CToolBar::WindowProc(m, w, l); } };
void Run() {
  Env e; g_on = false; e.Load(0); g_on = true; auto* f = e.f; f->logmsg = 0;
  auto test = [&](const char* n) { Safe(n, [&] { g_on = false; f->RepositionFrame(CRect(50, 60, 250, 200), CRect(0, 0, 1000, 1000)); g_on = true; Where(e, "full"); g_on = false; f->RepositionFrame(CRect(50, 60, 250, 200), CRect(70, 80, 150, 120)); g_on = true; Where(e, "clip"); g_on = false; f->RepositionFrame(CRect(50, 60, 250, 200), CRect(100, 80, 500, 500)); g_on = true; Where(e, "clip left"); g_on = false; f->RepositionFrame(CRect(50, 60, 250, 200), CRect(0, 0, 1000, 1000)); g_on = true; }); };
  test("plain"); e.view->ModifyStyleEx(WS_EX_CLIENTEDGE, 0, SWP_FRAMECHANGED); test("no edge"); e.view->ModifyStyle(WS_BORDER, 0, SWP_FRAMECHANGED); test("no border"); e.view->ModifyStyle(0, WS_VSCROLL | WS_HSCROLL, SWP_FRAMECHANGED); test("scroll");
  CToolBar tb; tb.CreateEx(f, TBSTYLE_FLAT, WS_CHILD | WS_VISIBLE | CBRS_ALIGN_TOP); UINT ids[] = {100, 101}; tb.SetButtons(ids, 2); tb.SetSizes(CSize(24, 24), CSize(16, 16)); test("top bar"); { CRect r; tb.GetWindowRect(&r); e.host.ScreenToClient(&r); L("bar %s", R(&r)); }
  CDialogBar* db = nullptr; CToolBar lb; lb.CreateEx(f, TBSTYLE_FLAT, WS_CHILD | WS_VISIBLE | CBRS_ALIGN_LEFT, CRect(0, 0, 0, 0), 600); lb.SetButtons(ids, 2); lb.SetSizes(CSize(24, 24), CSize(16, 16)); test("two bars"); { CRect r; lb.GetWindowRect(&r); e.host.ScreenToClient(&r); L("bar %s", R(&r)); }
  Safe("resizechild with bars", [&] { RECT r{0, 0, 300, 250}; f->SendMessage(0x369, 0, (LPARAM)&r); });
  Safe("recalcparent rect", [&] { RECT r{1, 2, 3, 4}; L("%d %s", (int)f->SendMessage(0x368, 0, (LPARAM)&r), R(&r)); L("%s", R(&r)); });
  f->ModifyStyle(WS_BORDER, WS_THICKFRAME, SWP_FRAMECHANGED); test("thick");
  Safe("poschanging", [&] { for (int s = 0; s < 4; ++s) { f->m_bUIActive = s & 1; f->m_bPreviewMode = s & 2; WINDOWPOS w{f->m_hWnd, nullptr, 7, 8, 300, 310, 0}; f->SendMessage(WM_WINDOWPOSCHANGING, 0, (LPARAM)&w); L("%d: %d %d %d %d fl%x after%d", s, w.x, w.y, w.cx, w.cy, w.flags, !!w.hwndInsertAfter); f->OnSize(0, 50, 60); } f->m_bUIActive = f->m_bPreviewMode = FALSE; });
  // bars in the container's windows
  auto* mw = new CWnd; mw->CreateEx(0, AfxRegisterWndClass(0), L"m", WS_OVERLAPPEDWINDOW | WS_VISIBLE, CRect(0, 0, 400, 300), nullptr, 0); HWND mh = mw->Detach(); e.cont.w = mh; e.cont2.w = mh;
  auto* m = new COleCntrFrameWnd(f); m->Attach(mh); auto* b1 = new MBar; b1->CreateEx(m, TBSTYLE_FLAT, WS_CHILD | WS_VISIBLE | CBRS_TOP); auto* b2 = new MBar; b2->CreateEx(m, TBSTYLE_FLAT, WS_CHILD | CBRS_BOTTOM, CRect(0, 0, 0, 0), AFX_IDW_STATUS_BAR);
  f->m_pMainFrame = m; f->logmsg = 1;
  Safe("idle", [&] { f->SendMessage(WM_IDLEUPDATECMDUI, 1, 0); }); Safe("idle0", [&] { f->SendMessage(WM_IDLEUPDATECMDUI, 0, 0); });
  Safe("idle flags", [&] { f->DelayRecalcLayout(TRUE); f->DelayUpdateFrameTitle(); L("%x", f->m_nIdleFlags); f->SendMessage(WM_IDLEUPDATECMDUI, 1, 0); L("%x", f->m_nIdleFlags); });
  Safe("idle flags main", [&] { m->DelayRecalcLayout(TRUE); f->SendMessage(WM_IDLEUPDATECMDUI, 1, 0); m->OnIdleUpdateCmdUI(); });
  Safe("barcheck", [&] { for (UINT id : {0xE800, 0xE801, 0xE804, 0x1234}) { L("%x: %d vis %d %d fl %x %x", id, f->OnBarCheck(id), b1->IsWindowVisible(), b2->IsWindowVisible(), b1->m_nStateFlags, b2->m_nStateFlags); } struct UI : CCmdUI { void Enable(BOOL b) override { L("Enable %d", b); m_bEnableChanged = TRUE; } void SetCheck(int n) override { L("SetCheck %d", n); } } ui; for (UINT id : {0xE800, 0xE801, 0xE804}) { ui.m_nID = id; ui.m_bContinueRouting = FALSE; L("upd %d", f->OnCmdMsg(id, CN_UPDATE_COMMAND_UI, &ui, nullptr)); L("cont %d", ui.m_bContinueRouting); } L("cmd %d", f->OnCmdMsg(ID_VIEW_TOOLBAR, CN_COMMAND, nullptr, nullptr)); });
  f->m_pDocFrame = m; f->m_pMainFrame = nullptr; Safe("barcheck docframe only", [&] { L("%d", f->OnBarCheck(0xE800)); }); f->m_pMainFrame = m;
  Safe("commands", [&] { L("m cmd %d", m->OnCmdMsg(ID_VIEW_TOOLBAR, CN_COMMAND, nullptr, nullptr)); });
  f->m_lpFrame = &e.cont; f->m_lpDocFrame = &e.cont2;
  Safe("destroy", [&] { f->DestroyWindow(); f->Dump("d"); L("refs %ld %ld", e.cont.refs, e.cont2.refs); });
  Safe("delete", [&] { delete f; L("refs %ld %ld", e.cont.refs, e.cont2.refs); });
}
MAIN
