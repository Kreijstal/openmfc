#include "srv.h"
#include "ctx.h"
void Run() {
  for (int mode = 0; mode < 4; ++mode) { printf("==== mode %d\n", mode);
    Ctx c(mode & 1); auto* it = c.it; auto* v = c.view; 
    g_on = false; it->CreateNewItem(kClass); g_on = true;
    if (mode & 2) { c.main->m_hMenuDefault = ::GetMenu(c.main->m_hWnd); }
    CWnd* w = CWnd::FromHandle(c.main->m_hWnd); L("is frame %d auto %d", w->IsFrameWnd(), c.main->m_bAutoMenuEnable);
    g.activate = true; g.ui = false; Safe("ip", [&] { it->DoVerb(0, v); });
    HMENU m = MakeMenu(L"A|B");
    Safe("set menu ip", [&] { it->OnSetMenu(CMenu::FromHandle(m), nullptr, v->m_hWnd); it->State(); L("srv %d", it->m_hWndServer == v->m_hWnd); L("same %d", ::GetMenu(c.main->m_hWnd) == m); if (c.frame != c.main) L("child same %d", ::GetMenu(c.frame->m_hWnd) == m); });
    Safe("set menu ip", [&] { it->OnSetMenu(CMenu::FromHandle(m), nullptr, nullptr); it->State(); });
    Safe("set menu ip", [&] { it->OnSetMenu(nullptr, nullptr, nullptr); DumpMenu(::GetMenu(c.main->m_hWnd), "main"); it->State(); });
    Safe("set menu empty", [&] { CMenu e; it->OnSetMenu(&e, nullptr, nullptr); DumpMenu(::GetMenu(c.main->m_hWnd), "main"); it->State(); });
  } }
MAIN
