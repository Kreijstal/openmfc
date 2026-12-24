#include "mdi.h"
void Line(Frame& f, const char* w) { AreaX* a = AreaOf(f); std::string z; for (HWND h = ::GetWindow(f.m_hWndMDIClient, GW_CHILD); h; h = ::GetWindow(h, GW_HWNDNEXT)) { CWnd* x = CWnd::FromHandlePermanent(h); if (names.count(x)) { z += N(x); if (!::IsWindowVisible(h)) z += "-"; } }
  auto one = [&](CMFCTabCtrl* t) { std::string s = "["; for (int i = 0; i < t->GetTabsNum(); ++i) { if (i == t->GetActiveTab()) s += "*"; s += N(t->GetTabWnd(i)); } return s + "]"; }; std::string s; if (!a) s = "none"; else { if (a->m_bTabIsEnabled) s += one(&a->m_wndTab); for (POSITION p = a->m_lstTabbedGroups.GetHeadPosition(); p;) s += one((CMFCTabCtrl*)a->m_lstTabbedGroups.GetNext(p)); }
  L("%-28s z %-8s active %-5s %s", w, z.c_str(), N(f.MDIGetActive()), s.c_str()); }
START
for (int mode = 0; mode < 2; ++mode) for (int n = 1; n < 6; ++n) for (int act = 0; act < n; ++act) { if (n == 5 && act != 2) continue; if (n == 1 && act) continue;
    Frame f; f.Open(TRUE, 1000, 700); CMDITabInfo i; Child* c[8]; const char* nn[] = { "A","B","C","D","E" }; for (int k = 0; k < n; ++k) { c[k] = new Child(nn[k]); c[k]->Open(f); } Pump(); f.MDIActivate(c[act]); Pump();
    L("## mode %d n %d act %s", mode, n, nn[act]); Line(f, "before"); if (mode) f.EnableMDITabbedGroups(TRUE, i); else f.EnableMDITabs(TRUE, FALSE); Line(f, "enabled"); Pump(); Line(f, "pump"); Upd(f); Line(f, "upd"); 
    if (n == 4) { for (int k = 0; k < 4; ++k) { f.MDIActivate(c[(k * 3 + act) % 4]); Line(f, "activate"); } c[1]->ShowWindow(SW_HIDE); Upd(f); Line(f, "hide B"); c[1]->ShowWindow(SW_SHOW); Upd(f); Line(f, "show B"); f.MDINext(); Line(f, "next"); f.MDIActivate(c[1]); Line(f, "act B"); Upd(f); Line(f, "upd"); 
       CMFCTabCtrl* t = mode ? G(f, 0) : &AreaOf(f)->m_wndTab; t->MoveTab(0, 2); Line(f, "MoveTab 0-2"); Upd(f); Line(f, "upd"); t->SwapTabs(0, 1); Line(f, "SwapTabs"); f.MDINext(); Line(f, "next"); f.MDINext(); Line(f, "next"); 
       c[0]->SendMessage(WM_CLOSE); Line(f, "close A"); f.MDIGetActive()->SendMessage(WM_CLOSE); Line(f, "close active"); Pump(); Line(f, "pump"); f.MDIGetActive()->SendMessage(WM_CLOSE); Line(f, "close active"); Pump(); }
    f.DestroyWindow(); }
FINISH
