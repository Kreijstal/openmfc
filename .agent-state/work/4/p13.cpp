#include "srv.h"
#include "ctx.h"
void Run() {
  auto quiet = [&](auto f) { bool on = g_on; g_on = false; f(); g_on = on; };
  { Ctx c(0); auto* it = c.it; auto* v = c.view; quiet([&] { it->CreateNewItem(kClass); it->m_pView = v; });
    auto site = static_cast<IOleInPlaceSite*>(it->GetInterface(&IID_IOleInPlaceSite)); auto cs = static_cast<IOleClientSite*>(it->GetInterface(&IID_IOleClientSite)); auto sink = static_cast<IAdviseSink*>(it->GetInterface(&IID_IAdviseSink));
    for (int t = 1; t < 4; ++t) { it->thr = t; printf("throw %d\n", t); RECT r{1, 2, 3, 4}, b; IOleInPlaceFrame* f; IOleInPlaceUIWindow* d; OLEINPLACEFRAMEINFO i{sizeof i};
      Safe("t", [&] { L("showwin %x", cs->OnShowWindow(TRUE)); }); Safe("t", [&] { L("ipact %x", site->OnInPlaceActivate()); }); Safe("t", [&] { L("uiact %x", site->OnUIActivate()); }); Safe("t", [&] { L("ipde %x", site->OnInPlaceDeactivate()); }); Safe("t", [&] { L("uide %x", site->OnUIDeactivate(0)); }); Safe("t", [&] { L("disc %x", site->DiscardUndoState()); }); Safe("t", [&] { L("undo %x", site->DeactivateAndUndo()); }); Safe("t", [&] { L("scroll %x", site->Scroll(SIZE{1, 1})); }); Safe("t", [&] { L("pos %x", site->OnPosRectChange(&r)); }); Safe("t", [&] { L("ctx %x", site->GetWindowContext(&f, &d, &r, &b, &i)); }); Safe("t", [&] { sink->OnViewChange(1, -1); }); Safe("t", [&] { sink->OnSave(); }); it->State(); }
    it->thr = 0; }
  for (int mode = 0; mode < 2; ++mode) for (int f = 0; f < 6; ++f) { printf("==== mode %d focus %d\n", mode, f); Ctx c(mode); auto* it = c.it; auto* v = c.view; quiet([&] { it->CreateNewItem(kClass); it->m_pView = v; });
    auto* w2 = new CEdit; w2->Create(WS_CHILD | WS_VISIBLE, CRect(0, 0, 10, 10), c.main, 77); auto* other = new CWnd; other->CreateEx(0, L"STATIC", L"x", WS_OVERLAPPEDWINDOW | WS_VISIBLE, CRect(0, 0, 50, 50), nullptr, 0);
    auto who = [&] { HWND h = ::GetFocus(); return !h ? "none" : h == c.main->m_hWnd ? "main" : h == c.frame->m_hWnd ? "child" : h == v->m_hWnd ? "view" : h == w2->m_hWnd ? "edit" : h == other->m_hWnd ? "other" : (g_objs.back() && h == g_objs.back()->wnd) ? "server" : "?"; };
    quiet([&] { g.activate = g.ui = true; it->DoVerb(0, v); if (f == 0) v->SetFocus(); if (f == 1) w2->SetFocus(); if (f == 2) ::SetFocus(g_objs.back()->wnd); if (f == 3) other->SetFocus(); if (f == 4) ::SetFocus(nullptr); if (f == 5) c.frame->SetFocus(); }); L("before %s", who()); auto site = static_cast<IOleInPlaceSite*>(it->GetInterface(&IID_IOleInPlaceSite));
    quiet([&] { site->OnUIDeactivate(FALSE); }); L("ui deact %s", who()); quiet([&] { site->OnInPlaceDeactivate(); }); L("ip deact %s", who()); c.main->m_pNotifyHook = c.frame->m_pNotifyHook = nullptr; c.main->ShowWindow(SW_HIDE); other->ShowWindow(SW_HIDE); }
  g.activate = g.ui = false;
  { Ctx c(0); auto* it = c.it; auto* v = c.view; quiet([&] { it->CreateNewItem(kClass); }); 
    Safe("show item no view, hidden", [&] { c.main->ShowWindow(SW_HIDE); it->OnShowItem(); L("visible %d", c.main->IsWindowVisible()); });
    Doc d2; auto* i2 = new Item(&d2); Safe("show item doc without view", [&] { i2->OnShowItem(); }); }
}
MAIN
