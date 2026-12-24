#include "spy.h"
PROBE_APP
void Run() {
    auto* f = NewFrame(); g_messages = false;
    auto* p = new TreePopup("root"); p->Create(f, 100, 100, SampleMenu(3), 0, 0); Pump(100);
    Section("hover sub"); Hover(*p, 5, 600);
    auto* s = SubOf(*p, 5); if (!s) { puts("no sub"); return; }
    Geo("sub", *s); SpyPopup::of(*s).Members("sub"); SpyPopup::of(*s).Windows("sub");
    Log("parent popup %d parent toolbar %d focus %s", s->GetParentPopupMenu() == p, s->GetParentToolBar() == p->GetMenuBar(), NameOf(GetFocus()).c_str());
    Section("hover sub sub"); Hover(*s, 0, 100); Hover(*s, 5, 600); auto* t = SubOf(*s, 5); if (!t) { puts("no subsub"); return; } Geo("subsub", *t); Log("parents %d", t->GetParentPopupMenu() == s);
    Section("move to other item of root"); Hover(*p, 0, 900); Log("root alive %d, active root %d", p->m_hWnd != 0, CMFCPopupMenu::GetActiveMenu() == p);
    Section("again and click in subsub"); Hover(*p, 5, 600); s = SubOf(*p, 5); Hover(*s, 0, 100); Hover(*s, 5, 600); t = SubOf(*s, 5); Hover(*t, 1, 100); g_messages = true; Click(); Pump(100); Log("active %d", CMFCPopupMenu::GetActiveMenu() != 0);
}
PROBE_MAIN()
