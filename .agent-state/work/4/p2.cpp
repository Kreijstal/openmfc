#include "srv.h"
#include "ctx.h"
void Run() { g_menuHook = [](HMENU m) { DumpMenu(m, "shared"); };
  for (int mode = 0; mode < 2; ++mode) { printf("==== mode %d\n", mode);
    Ctx c(mode); auto* it = c.it; auto* v = c.view; 
    Safe("create", [&] { it->CreateNewItem(kClass); it->State(); });
    Safe("verb plain", [&] { L("= %d", it->DoVerb(0, v)); it->State(); });
    Safe("verb no view", [&] { L("= %d", it->DoVerb(0, nullptr)); it->State(); });
    g.verb = E_FAIL; Safe("verb fail", [&] { L("= %d", it->DoVerb(0, v)); it->State(); });
    Safe("activate fail", [&] { it->Activate(0, v); it->State(); }); it->State();
    g.verb = OLEOBJ_S_CANNOT_DOVERB_NOW; Safe("verb s", [&] { MSG m{}; L("= %d", it->DoVerb(0, v, &m)); it->State(); });
    g.verb = OLEOBJ_S_INVALIDVERB; Safe("verb s2", [&] { L("= %d", it->DoVerb(99, v)); it->State(); });
    g.verb = S_OK; g.showOnVerb = true; Safe("verb open", [&] { L("= %d", it->DoVerb(OLEIVERB_OPEN, v)); it->State(); });
    Safe("verb again", [&] { L("= %d", it->DoVerb(OLEIVERB_OPEN, v)); it->State(); });
    Safe("close", [&] { it->Close(); it->State(); });
    g.showOnVerb = false; g.activate = true;
    Safe("ip", [&] { L("= %d", it->DoVerb(OLEIVERB_INPLACEACTIVATE, v)); it->State(); auto* w = it->GetInPlaceWindow(); L("win %d %d", !!w, w && w->m_hWnd == g_objs.back()->wnd); });
    Safe("rects", [&] { L("= %d", it->SetItemRects()); CRect a(1, 2, 3, 4), b(5, 6, 7, 8); L("= %d", it->SetItemRects(&a)); L("= %d", it->SetItemRects(&a, &b)); L("= %d", it->SetItemRects(nullptr, &b)); g.setrects = E_FAIL; L("= %d", it->SetItemRects(&a, &b)); it->State(); g.setrects = S_OK; });
    Safe("deactivate", [&] { it->Deactivate(); it->State(); });
    Safe("deactivate2", [&] { it->Deactivate(); it->State(); });
    Safe("deactivateUI2", [&] { it->DeactivateUI(); it->State(); });
    g.ui = true;
    Safe("ui", [&] { L("= %d", it->DoVerb(0, v)); it->State(); L("style %lx", v->GetStyle() & WS_CLIPCHILDREN); auto* w = it->GetInPlaceWindow(); L("win %d", w && w->m_hWnd == g_objs.back()->wnd); L("active in doc %d", c.doc->GetInPlaceActiveItem(v) == it); L("menu count %d hook %d", GetMenuItemCount(::GetMenu(c.main->m_hWnd)), !!c.frame->m_pNotifyHook); c.Title(); DumpMenu(::GetMenu(c.main->m_hWnd), "main"); });
    Safe("undo", [&] { L("= %d", it->ReactivateAndUndo()); it->State(); g.undo = E_FAIL; L("= %d", it->ReactivateAndUndo()); it->State(); g.undo = S_OK; });
    Safe("ui", [&] { L("= %d", it->DoVerb(0, v)); it->State(); });
    Safe("deactivateUI", [&] { it->DeactivateUI(); it->State(); L("style %lx", v->GetStyle() & WS_CLIPCHILDREN); L("hook %d", !!c.frame->m_pNotifyHook); DumpMenu(::GetMenu(c.main->m_hWnd), "main"); c.Title(); });
    Safe("deactivateUI", [&] { it->DeactivateUI(); it->State(); });
    Safe("deactivate fail", [&] { g.ipDeact = E_FAIL; it->Deactivate(); it->State(); g.ipDeact = S_OK; });
    Safe("ui", [&] { L("= %d", it->DoVerb(0, v)); it->State(); });
    Safe("deactivateUI fail", [&] { g.uiDeact = E_FAIL; it->DeactivateUI(); it->State(); g.uiDeact = S_OK; });
    Safe("ui hide", [&] { L("= %d", it->DoVerb(0, v)); it->State(); L("= %d", it->DoVerb(OLEIVERB_HIDE, v)); it->State(); });
    Safe("ui other view/null", [&] { L("= %d", it->DoVerb(0, v)); it->State(); L("= %d", it->DoVerb(0, nullptr)); it->State(); });
    g.verb = E_FAIL; Safe("ui verb fails while active", [&] { L("= %d", it->DoVerb(0, v)); it->State(); }); 
    it->Close(); it->State();
    Safe("ui verb fails after activation", [&] { L("= %d", it->DoVerb(0, v)); it->State(); }); g.verb = S_OK;
    Safe("site gone", [&] { it->Release(); it->State(); L("style %lx hook %d", v->GetStyle() & WS_CLIPCHILDREN, !!c.frame->m_pNotifyHook); });
    g.activate = false; g.ui = false;
    g.noInPlace = true; Safe("no inplace", [&] { it->CreateNewItem(kClass); L("= %d", it->SetItemRects()); L("%d", !!it->GetInPlaceWindow()); it->Deactivate(); it->State(); it->DeactivateUI(); it->State(); L("= %d", it->ReactivateAndUndo()); it->State(); });
    g.noInPlace = false; g.showOnVerb = true;
    Safe("open, then deactivate", [&] { it->DoVerb(0, v); it->Deactivate(); it->State(); it->DoVerb(0, v); it->DeactivateUI(); it->State(); L("= %d", it->SetItemRects()); it->Close(); });
    g.showOnVerb = false;
  } }
MAIN
