#include "srv.h"
#include "ctx.h"
void Run() {
  for (int mode = 0; mode < 2; ++mode) { printf("==== mode %d\n", mode);
    Ctx c(mode); auto* it = c.it; auto* v = c.view; auto site = [&] { return static_cast<IOleInPlaceSite*>(it->GetInterface(&IID_IOleInPlaceSite)); }; auto cs = [&] { return static_cast<IOleClientSite*>(it->GetInterface(&IID_IOleClientSite)); };
    g_on = false; it->CreateNewItem(kClass); g_on = true;
    DumpMenu(::GetMenu(c.main->m_hWnd), "main");
    Safe("set menu inactive", [&] { HMENU m = MakeMenu(L"A|B"); it->OnSetMenu(CMenu::FromHandle(m), nullptr, v->m_hWnd); DumpMenu(::GetMenu(c.main->m_hWnd), "main"); it->OnSetMenu(nullptr, nullptr, nullptr); });
    Safe("site calls inactive", [&] { HWND h = (HWND)1; L("%x", site()->GetWindow(&h)); L("h%d", !!h); L("CSH %x", site()->ContextSensitiveHelp(TRUE)); L("scroll %x", site()->Scroll(SIZE{3, 4})); L("discard %x", site()->DiscardUndoState()); L("undo %x", site()->DeactivateAndUndo()); L("can %x", site()->CanInPlaceActivate()); it->State(); });
    Safe("poschange", [&] { RECT r{1, 2, 3, 4}; L("%x", site()->OnPosRectChange(&r)); });
    Safe("ctx null", [&] { IOleInPlaceFrame* f = (IOleInPlaceFrame*)1; IOleInPlaceUIWindow* d = (IOleInPlaceUIWindow*)1; RECT a, b; OLEINPLACEFRAMEINFO i{sizeof i}; L("%x f%d d%d", site()->GetWindowContext(&f, &d, &a, &b, &i), !!f, !!d); it->State(); });
    g.activate = true; g.ui = false; Safe("ip", [&] { it->DoVerb(0, v); });
    Safe("set menu ip", [&] { HMENU m = MakeMenu(L"A|B"); it->OnSetMenu(CMenu::FromHandle(m), nullptr, v->m_hWnd); it->State(); DumpMenu(::GetMenu(c.main->m_hWnd), "main"); it->OnSetMenu(nullptr, nullptr, nullptr); DumpMenu(::GetMenu(c.main->m_hWnd), "main"); });
    Safe("site calls", [&] { HWND h; L("%x", site()->GetWindow(&h)); L("view %d", h == v->m_hWnd); L("CSH %x", site()->ContextSensitiveHelp(TRUE)); L("help %d", c.main->m_bHelpMode); L("CSH %x", site()->ContextSensitiveHelp(TRUE)); L("CSH %x", site()->ContextSensitiveHelp(FALSE)); L("help %d", c.main->m_bHelpMode); L("scroll %x", site()->Scroll(SIZE{3, 4})); L("discard %x", site()->DiscardUndoState());  L("can %x", site()->CanInPlaceActivate()); it->State(); });
    Safe("poschange", [&] { RECT r{1, 2, 3, 4}; L("%x", site()->OnPosRectChange(&r)); });
    Safe("ui", [&] { L("%x", site()->OnUIActivate()); it->State(); L("%x", site()->OnUIActivate()); it->State(); L("%x", site()->OnUIDeactivate(TRUE)); it->State(); });
    g.ui = true; Safe("ui", [&] { it->DoVerb(0, v); });
    Safe("deactivate and undo", [&] { L("%x", site()->DeactivateAndUndo()); it->State(); });
    Safe("ui", [&] { it->DoVerb(0, v); });
    Safe("poschange", [&] { RECT r{1, 2, 30, 40}; L("%x", site()->OnPosRectChange(&r)); });
    Safe("show", [&] { L("%x", cs()->OnShowWindow(TRUE)); it->State(); L("%x", cs()->OnShowWindow(FALSE)); it->State(); L("%x", cs()->ShowObject()); L("%x", cs()->RequestNewObjectLayout()); IOleContainer* k = (IOleContainer*)1; L("%x", cs()->GetContainer(&k)); L("%d", !!k); });
    Safe("frame close", [&] { it->Close(); it->State(); });
    Safe("moniker", [&] { for (int a = 1; a < 5; ++a) for (int w = 1; w < 4; ++w) { IMoniker* m = nullptr; HRESULT x = cs()->GetMoniker(a, w, &m); L("%d %d: %x %d mon%d", a, w, x, !!m, it->m_bMoniker); if (m) m->Release(); } });
    Safe("save", [&] { L("%x", cs()->SaveObject()); it->State(); g.dirty = true; L("%x", cs()->SaveObject()); it->State(); g.save = E_FAIL; L("%x", cs()->SaveObject()); g.save = S_OK; g.dirty = false; g.noPersist = true; L("%x", cs()->SaveObject()); g.noPersist = false; });
    Safe("vsplit scroll", [&] { L("%d", it->OnScrollBy(CSize(1, 1))); });
    g.activate = g.ui = false;
  } }
MAIN
