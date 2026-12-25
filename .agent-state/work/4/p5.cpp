#include "srv.h"
#include "ctx.h"
void Run() {
  for (int mode = 0; mode < 1; ++mode) { printf("==== mode %d\n", mode);
    Ctx c(0); auto* it = c.it; auto* v = c.view; g_on = false; it->CreateNewItem(kClass); g.activate = true; g.ui = true; g.menus = false;
    if (mode == 1) c.main->LoadAccelTable(L"x");
    if (mode == 2) c.main->SetMenu(nullptr);
    if (mode == 3) { ::SetForegroundWindow(c.main->m_hWnd); c.main->ActivateFrame(-1); }
    if (mode == 4) c.main->SetMenuBarState(AFX_MBS_VISIBLE);
    it->DoVerb(0, v); g_on = true; L("state %d hook %d vis %lu", it->m_nItemState, !!c.main->m_pNotifyHook, c.main->GetMenuBarVisibility());
    HMENU m = MakeMenu(L"A|B");
    if (mode == 5) { HWND h = CreateWindowW(L"STATIC", L"", WS_OVERLAPPED, 0, 0, 10, 10, nullptr, m, nullptr, nullptr); L("menu %d", ::GetMenu(h) == m); }
    HMENU before = ::GetMenu(c.main->m_hWnd);
    Safe("set menu", [&] { it->OnSetMenu(CMenu::FromHandle(m), nullptr, v->m_hWnd); it->State(); L("same %d changed %d flags %x alt %d", ::GetMenu(c.main->m_hWnd) == m, ::GetMenu(c.main->m_hWnd) != before, c.main->m_nIdleFlags, c.main->m_hMenuAlt == m); c.main->SendMessage(WM_IDLEUPDATECMDUI, 1); L("same %d changed %d flags %x", ::GetMenu(c.main->m_hWnd) == m, ::GetMenu(c.main->m_hWnd) != before, c.main->m_nIdleFlags); });
    Safe("direct", [&] { c.main->OnUpdateFrameMenu(m); L("same %d", ::GetMenu(c.main->m_hWnd) == m); });
    Safe("set menu 0", [&] { it->OnSetMenu(nullptr, nullptr, nullptr); it->State(); L("same %d changed %d flags %x alt %d", ::GetMenu(c.main->m_hWnd) == m, ::GetMenu(c.main->m_hWnd) != before, c.main->m_nIdleFlags, c.main->m_hMenuAlt == m); c.main->SendMessage(WM_IDLEUPDATECMDUI, 1); L("same %d changed %d flags %x", ::GetMenu(c.main->m_hWnd) == m, ::GetMenu(c.main->m_hWnd) != before, c.main->m_nIdleFlags); });
  } }
MAIN
