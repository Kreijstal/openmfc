#include "spy.h"
#include <functional>
PROBE_APP
SpyFrame* f;
struct Btn : SpyButton { std::function<void(SpyPopup&)> pre; CMFCPopupMenu* CreatePopupMenu() override { Log("CreatePopupMenu"); auto* p = new SpyPopup("own", true); if (pre) pre(*p); return p; } };
std::string Items(CMFCToolBar& b) { std::string s; for (int i = 0; i < b.GetCount(); ++i) { char t[80]; auto* x = b.GetButton(i); auto* m = DYNAMIC_DOWNCAST(CMFCToolBarMenuButton, x); sprintf(t, " %d%s%s", (int)x->m_nID, x->m_nStyle & TBBS_SEPARATOR ? "s" : "", m && m->GetCommands().GetCount() ? "+" : ""); s += t; } return s; }
std::string Cmds(CMFCToolBarMenuButton& b) { std::string s; POSITION o = b.GetCommands().GetHeadPosition(); while (o) { auto* c = (CMFCToolBarButton*)b.GetCommands().GetNext(o); auto* m = DYNAMIC_DOWNCAST(CMFCToolBarMenuButton, c); char t[60]; sprintf(t, " %d%s", (int)c->m_nID, m && m->GetCommands().GetCount() ? "+" : ""); s += t; } return s; }
void Run() {
    f = NewFrame(); g_quiet = true;
    static CMFCToolBar h; h.Create(f, WS_CHILD | WS_VISIBLE | CBRS_TOP, 1001); f->EnableDocking(CBRS_ALIGN_ANY); h.EnableDocking(CBRS_ALIGN_ANY); f->DockPane(&h); f->RecalcLayout(); Pump(100); Names()[h.m_hWnd] = "toolbar";
    g_quiet = false; g_messages = false;
    CMFCMenuBar::SetRecentlyUsedMenus(TRUE); CMFCToolBar::SetCommandUsageOptions(3, 5); CList<UINT, UINT> basic; basic.AddTail(101); basic.AddTail(105); CMFCToolBar::SetBasicCommands(basic); for (int i = 0; i < 10; ++i) { CMFCToolBar::AddCommandUsage(103); }
    printf("rare 101 %d 102 %d\n", CMFCToolBar::IsCommandRarelyUsed(101), CMFCToolBar::IsCommandRarelyUsed(102));
    for (int k = 0; k < 4; ++k) { CMFCMenuBar::SetShowAllCommands(k & 1); char n[60]; sprintf(n, "rare: show all %d root %d", k & 1, k >> 1); Section(n); Btn b; b.m_nID = -1; b.m_strText = L"x"; HMENU m = SampleMenu(1); b.CreateFromMenu(m); static_cast<SpyButton&>(b).m_pWndParent = &h; b.SetRect(CRect(10, 0, 50, 20)); CMFCPopupMenu* p; if (k & 2) { p = new SpyPopup("own", true); p->Create(f, 100, 100, m); } else { b.OpenPopupMenu(&h); p = b.GetPopupMenu(); } Pump(50); g_quiet = false; 
        Log("items%s all shown %d hide %d", Items(*p->GetMenuBar()).c_str(), p->AreAllCommandsShown(), p->HideRarelyUsedCommands()); { CALL("ShowAllCommands"); p->ShowAllCommands(); } Log("items%s all shown %d", Items(*p->GetMenuBar()).c_str(), p->AreAllCommandsShown()); g_quiet = true; p->CloseMenu(); g_quiet = false; Log("cmds%s", Cmds(b).c_str()); }
    }
PROBE_MAIN()
