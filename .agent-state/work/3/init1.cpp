#include "spy.h"
#include <functional>
PROBE_APP
SpyFrame* f;
struct Btn : SpyButton { std::function<void(SpyPopup&)> pre; CMFCPopupMenu* CreatePopupMenu() override { Log("CreatePopupMenu"); auto* p = new SpyPopup("own", true); if (pre) pre(*p); return p; } };
std::string Items(CMFCToolBar& b) { std::string s; for (int i = 0; i < b.GetCount(); ++i) { char t[80]; auto* x = b.GetButton(i); auto* m = DYNAMIC_DOWNCAST(CMFCToolBarMenuButton, x); sprintf(t, " %d%s%s", (int)x->m_nID, x->m_nStyle & TBBS_SEPARATOR ? "s" : "", m && m->GetCommands().GetCount() ? "+" : ""); s += t; } return s; }
void Run() {
    f = NewFrame(); g_quiet = true;
    static CMFCToolBar h; h.Create(f, WS_CHILD | WS_VISIBLE | CBRS_TOP, 1001); f->EnableDocking(CBRS_ALIGN_ANY); h.EnableDocking(CBRS_ALIGN_ANY); f->DockPane(&h); f->RecalcLayout(); Pump(100); Names()[h.m_hWnd] = "toolbar";
    g_quiet = false; g_messages = false;
    for (int recent = 0; recent < 2; ++recent) { CMFCMenuBar::SetRecentlyUsedMenus(recent); Section(recent ? "recently used" : "not recently used"); Btn b; b.m_nID = -1; b.m_strText = L"x"; HMENU m = SampleMenu(1); b.CreateFromMenu(m); static_cast<SpyButton&>(b).m_pWndParent = &h; b.SetRect(CRect(10, 0, 50, 20));
        b.OpenPopupMenu(&h); auto* p = b.GetPopupMenu(); if (!p) { puts("none"); continue; } Log("items%s all shown %d hide %d", Items(*p->GetMenuBar()).c_str(), p->AreAllCommandsShown(), p->HideRarelyUsedCommands()); Pump(100);
        { CALL("ShowAllCommands"); p->ShowAllCommands(); } Log("items%s all shown %d hide %d", Items(*p->GetMenuBar()).c_str(), p->AreAllCommandsShown(), p->HideRarelyUsedCommands()); Geo("all", *p);
        // change the items and close: is the change kept by the button?
        p->InsertItem(CMFCToolBarMenuButton(170, 0, -1, L"New")); p->RemoveItem(0); { CALL("SaveState"); p->SaveState(); } { std::string s; POSITION o = b.GetCommands().GetHeadPosition(); while (o) { auto* c = (CMFCToolBarButton*)b.GetCommands().GetNext(o); char t[40]; sprintf(t, " %d", (int)c->m_nID); s += t; } Log("commands%s", s.c_str()); }
        { CALL("CloseMenu"); p->CloseMenu(); } Pump(20);
        { std::string s; POSITION o = b.GetCommands().GetHeadPosition(); while (o) { auto* c = (CMFCToolBarButton*)b.GetCommands().GetNext(o); char t[40]; sprintf(t, " %d", (int)c->m_nID); s += t; } Log("commands%s", s.c_str()); } }
    CMFCMenuBar::SetRecentlyUsedMenus(TRUE); { Section("root recently used"); auto* q = new SpyPopup("q", true); q->Create(f, 100, 100, SampleMenu(1)); Log("items%s all %d hide %d", Items(*q->GetMenuBar()).c_str(), q->AreAllCommandsShown(), q->HideRarelyUsedCommands()); { CALL("ShowAll"); q->ShowAllCommands(); } q->CloseMenu(); }
    CMFCMenuBar::SetRecentlyUsedMenus(FALSE);
    { Section("saved in the menu hash"); HMENU m = SampleMenu(0); auto* q = new SpyPopup("q", true); q->SetAutoDestroy(FALSE); q->Create(f, 100, 100, m); q->RemoveItem(0); q->SaveState(); q->CloseMenu(); q = new SpyPopup("q", true); q->Create(f, 100, 100, m); Log("items%s", Items(*q->GetMenuBar()).c_str()); q->CloseMenu(); }
    for (int k = 0; k < 4; ++k) { char n[60]; sprintf(n, "context %d", k); Section(n); auto* c = theApp.GetContextMenuManager(); HMENU m = SampleMenu(1); auto* q = c->ShowPopupMenu(m, 200, 200, f, k & 1, k & 2 ? TRUE : FALSE, FALSE); if (q) { SpyPopup::of(*q).Members("ctx"); Log("track %d msg %d items%s", SpyBar::of(*q->GetMenuBar()).m_bTrackMode, q->GetMessageWnd() != 0, Items(*q->GetMenuBar()).c_str()); q->SendMessage(WM_CLOSE); } Log("menu %d", IsMenu(m)); }
    Section("customize mode"); CMFCToolBar::SetCustomizeMode(TRUE); { auto* q = new SpyPopup("q", true); q->Create(f, 100, 100, SampleMenu(1)); Log("items%s visible %d active %d", Items(*q->GetMenuBar()).c_str(), q->IsWindowVisible(), CMFCPopupMenu::GetActiveMenu() == q); Geo("cust", *q); q->SendMessage(WM_ACTIVATEAPP, 0, 0); Pump(20); Log("alive %d", CMFCPopupMenu::GetActiveMenu() == q); if (CMFCPopupMenu::GetActiveMenu() == q) { q->SendMessage(WM_KEYDOWN, VK_ESCAPE); } Log("alive %d", CMFCPopupMenu::GetActiveMenu() == q); } CMFCToolBar::SetCustomizeMode(FALSE);
    Section("empty tools"); for (int e = 0; e < 2; ++e) { CMFCPopupMenu::AlwaysShowEmptyToolsEntry(e); theApp.EnableUserTools(6000, 6100, 6109); HMENU m = SampleMenu(0); AppendMenuW(m, MF_STRING, 6000, L"[User tools]"); auto* q = new SpyPopup("q"); q->Create(f, 100, 100, m); Log("entry %d items%s", e, Items(*q->GetMenuBar()).c_str()); q->CloseMenu(); }
}
PROBE_MAIN()
