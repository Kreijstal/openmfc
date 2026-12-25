#include "srv.h"
#include "ctx.h"
extern App theApp;
int Quits() { int n = 0, k = 0; MSG m; while (++k < 60 && PeekMessage(&m, nullptr, 0, 0, PM_REMOVE)) { if (m.message == WM_QUIT) ++n; else DispatchMessage(&m); } return n; }
void Run() {
  auto quiet = [&](auto f) { bool on = g_on; g_on = false; f(); g_on = on; };
  g.activate = g.ui = true;
  for (int mode = 0; mode < 2; ++mode) { printf("== mode %d\n", mode); Ctx c(mode); auto* it = c.it; quiet([&] { it->CreateNewItem(kClass); });
    ACCEL a[2] = {{FVIRTKEY, VK_F9, 5}, {FVIRTKEY, VK_F8, 6}}; c.doc->GetDocTemplate()->m_hAccelInPlace = CreateAcceleratorTable(a, 2);
    Safe("context", [&] { it->m_pView = c.view; CFrameWnd *f = nullptr, *d = nullptr; OLEINPLACEFRAMEINFO i{sizeof i}; L("= %d", it->OnGetWindowContext(&f, &d, &i)); L("accel %d %u mdi %d wnd %d f %d d %d", i.haccel == c.doc->GetDocTemplate()->m_hAccelInPlace, i.cAccelEntries, i.fMDIApp, i.hwndFrame == c.main->m_hWnd, f == c.main, d == c.frame); it->m_pView = nullptr; });
    Safe("ui", [&] { it->DoVerb(0, c.view); }); Safe("border", [&] { if (g_objs.back()->frame) { RECT r{1, 2, 3, 4}; g_objs.back()->frame->SetBorderSpace(&r); } L("%s", R(&c.main->m_rectBorder)); });
    Safe("deactivate ui", [&] { it->DeactivateUI(); L("%s", R(&c.main->m_rectBorder)); });
    Safe("ui again", [&] { it->DoVerb(0, c.view); }); Safe("deactivate", [&] { it->Deactivate(); });
    Safe("OnDeactivateUI(TRUE)", [&] { quiet([&] { it->DoVerb(0, c.view); }); it->OnDeactivateUI(TRUE); }); quiet([&] { it->Close(); }); }
  for (int state = 0; state < 5; ++state) for (int how = 0; how < 4; ++how) { printf("==== state %d how %d\n", state, how); Ctx c(how == 3); auto* it = c.it; theApp.m_pMainWnd = c.main; AfxOleSetUserCtrl(TRUE);
    quiet([&] { if (state) it->CreateNewItem(kClass); g.activate = state > 2; g.ui = state > 3; if (state > 1) it->DoVerb(0, c.view); c.doc->CDocument::SetModifiedFlag(FALSE); Quits(); }); it->State("before");
    HWND w = c.main->m_hWnd; L("canexit %d user %d", AfxOleCanExitApp(), AfxOleGetUserCtrl());
    Safe("close", [&] { if (how == 0) ::SendMessage(w, WM_CLOSE, 0, 0); if (how == 1) c.doc->OnCloseDocument(); if (how == 2) ::DestroyWindow(w); if (how == 3) ::SendMessage(c.frame->m_hWnd, WM_CLOSE, 0, 0); });
    L("window %d visible %d main %d quit %d canexit %d user %d items %d", IsWindow(w), IsWindowVisible(w), !!theApp.m_pMainWnd, Quits(), AfxOleCanExitApp(), AfxOleGetUserCtrl(), (int)c.doc->m_docItemList.GetCount()); theApp.m_pMainWnd = nullptr; quiet([&] { if (IsWindow(w)) ::DestroyWindow(w); Quits(); }); }
}
MAIN
