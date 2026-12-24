#include "mdi.h"
void NameGroups(Frame& f) { static char b[8][8]; for (int i = 0; i < 8; ++i) { CMFCTabCtrl* t = G(f, i); if (t && !names.count(t)) { sprintf(b[i], "g%d", i); names[t] = b[i]; } } }
int guarded(const char* n, void (*fn)(void*), void* p) { __try { fn(p); return 1; } __except (1) { L("   %s: access violation", n); return 0; } }
void Api(Frame& f, const char* w) {
    AreaX* a = AreaOf(f); NameGroups(f); L("== api %s", w); int ix = 55;
    L(" first %s active %s activeByChild %s", N(a->GetFirstTabWnd()), N(a->FindActiveTabWnd()), N(a->FindActiveTabWndByActiveChild()));
    for (HWND h = ::GetWindow(f.m_hWndMDIClient, GW_CHILD); h; h = ::GetWindow(h, GW_HWNDNEXT)) { ix = 55; CMFCTabCtrl* t = a->FindTabWndByChild(h, ix); L(" find %s -> %s %d member %d", NH(h), N(t), ix, a->IsMemberOfMDITabGroup(CWnd::FromHandle(h))); }
    ix = 55; L(" find frame -> %s %d", N(a->FindTabWndByChild(f.m_hWnd, ix)), ix); ix = 55; L(" find null -> %s %d", N(a->FindTabWndByChild(0, ix)), ix);
    L(" member null %d", a->IsMemberOfMDITabGroup(nullptr));
    for (int i = 0; i < a->m_lstTabbedGroups.GetCount(); ++i) L(" next of %s -> %s", N(G(f, i)), N(PRIV(*a, GetNextTabWnd)(G(f, i), TRUE)));
    CRect c; ::GetWindowRect(f.m_hWndMDIClient, c);
    for (int x = 0; x < 6; ++x) for (int y = 0; y < 2; ++y) { CPoint p(c.left + 5 + x * (c.Width() - 10) / 5, c.top + 5 + y * (c.Height() - 10)); L(" from point %d,%d -> %s", p.x - c.left, p.y - c.top, N(PRIV(*a, TabWndFromPoint)(p))); }
    L(" from outside -> %s", N(PRIV(*a, TabWndFromPoint)(CPoint(c.right + 50, c.top + 5))));
    L(" keep edge %d", PRIV(*a, IsKeepClientEdge)());
}
START {
    Frame f; f.Open(TRUE, 1000, 700); Api(f, "disabled");
    CMDITabInfo i; f.EnableMDITabbedGroups(TRUE, i); Api(f, "enabled empty");
    Child* c[8]; const char* n[] = { "A","B","C","D","E","F","G","H" };
    for (int k = 0; k < 6; ++k) { c[k] = new Child(n[k]); c[k]->Open(f); } Upd(f);
    Api(f, "one group");
    AreaX* a = AreaOf(f); a->MDITabNewGroup(TRUE); f.MDIActivate(c[1]); a->MDITabNewGroup(TRUE); Pump(); NameGroups(f);
    Api(f, "three groups"); S(f, "three");
    L("move A g0->g2 idx0: %d", a->MoveWindowToTabGroup(G(f, 0), G(f, 2), 0)); Pump(); S(f, "moved A");
    L("move bad idx: %d", a->MoveWindowToTabGroup(G(f, 0), G(f, 2), 9)); Pump(); S(f, "bad idx");
    L("move default: %d", a->MoveWindowToTabGroup(G(f, 0), G(f, 1))); Pump(); S(f, "default");
    L("move same: %d", a->MoveWindowToTabGroup(G(f, 0), G(f, 0), 0)); Pump(); S(f, "same");
    f.MDIActivate(c[5]); Pump(); S(f, "act F");
    a->SetActiveTab(c[2]->m_hWnd); Pump(); S(f, "SetActiveTab C");
    f.SetActiveWindow(); L("removing g1 (nonempty)"); a->RemoveTabGroup(G(f, 1), FALSE); S(f, "removed w/o recalc"); Pump(); a->UpdateTabs(FALSE); Pump(); S(f, "update after");
    a->RemoveTabGroup(G(f, 1), TRUE); Pump(); S(f, "removed w recalc");
    Child* h = new Child("H"); h->Open(f); Upd(f); S(f, "H");
    c[2]->ShowWindow(SW_HIDE); Upd(f); S(f, "C hidden"); c[2]->ShowWindow(SW_SHOW); Upd(f); S(f, "C shown");
    f.DestroyWindow(); }
FINISH
