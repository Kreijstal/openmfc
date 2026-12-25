#include "mdi.h"
struct Bar : CMFCMenuBar { void PostNcDestroy() override {} };
struct Rib : CMFCRibbonBar { Rib() : CMFCRibbonBar(FALSE) {} void PostNcDestroy() override {} };
struct Item : COleClientItem { Item(COleDocument* d) : COleClientItem(d) {} using COleClientItem::m_nItemState; using COleClientItem::m_hWndServer; };
struct Doc : COleDocument { COleClientItem* item = nullptr; COleClientItem* GetInPlaceActiveItem(CWnd* w) override { return item; } };
struct View : CView { void OnDraw(CDC*) override {} void PostNcDestroy() override {} using CView::m_pDocument; };
HMENU mine;
const char* Which(Frame& f, HMENU h) { return !h ? "none" : h == mine ? "mine" : h == f.m_hMenuDefault ? "default" : "other"; }
void Bars(Frame& f, Bar* b) { std::string s = Which(f, ::GetMenu(f)); if (b && b->m_hWnd) { char t[80]; sprintf(t, " bar %d first '%ls'", b->GetCount(), b->GetCount() ? (LPCWSTR)b->GetButton(0)->m_strText : L"-"); s += t; } L("  menu %s", s.c_str()); }
int main() {
    Start();
    mine = CreateMenu(); HMENU sub = CreatePopupMenu(); AppendMenuW(sub, 0, 77, L"x"); AppendMenuW(mine, MF_POPUP, (UINT_PTR)sub, L"Mine"); AppendMenuW(mine, 0, 78, L"m2"); AppendMenuW(mine, 0, 79, L"m3");
    int only = getenv("KIND") ? atoi(getenv("KIND")) : -1; for (int kind = 0; kind < 6; ++kind) { if (only >= 0 && kind != only) continue;
        Frame f; Bar b; Rib r; app.m_pMainWnd = &f; f.logMessages = false; g_log = false; f.LoadFrame(IDR); f.EnableDocking(CBRS_ALIGN_ANY);
        if (kind == 1 || kind == 3) { b.Create(&f); b.EnableDocking(CBRS_ALIGN_ANY); f.DockPane(&b); } if (kind == 2 || kind == 4) r.Create(&f); if (kind == 3) b.ShowPane(FALSE, FALSE, FALSE); if (kind == 4) r.ShowPane(FALSE, FALSE, FALSE); if (kind == 5) b.Create(&f);
        f.ShowWindow(SW_SHOW); Pump(); g_log = true; L("==== kind %d", kind); Bars(f, &b);
        L("no child null"); f.OnUpdateFrameMenu(nullptr); Bars(f, &b); L("no child mine"); f.OnUpdateFrameMenu(mine); Bars(f, &b); L("OnSetMenu mine"); f.OnSetMenu(mine); Bars(f, &b); L("OnSetMenu 0"); f.OnSetMenu(nullptr); Bars(f, &b);
        Child c; g_log = false; c.Open(f, L"one"); Pump(); g_log = true; Bars(f, &b);
        L("child null"); f.OnUpdateFrameMenu(nullptr); Bars(f, &b); L("child mine"); f.OnUpdateFrameMenu(mine); Bars(f, &b); 
        View v; Doc d; d.m_bAutoDelete = FALSE; Item it(&d); CRect q(0, 0, 9, 9); v.Create(nullptr, L"v", WS_CHILD, q, &c, 55); v.m_pDocument = &d; g_log = false; c.SetActiveView(&v, FALSE); g_log = true; d.item = &it;
        L("item inactive"); f.OnUpdateFrameMenu(mine); Bars(f, &b); it.m_nItemState = COleClientItem::activeUIState; it.m_hWndServer = v.m_hWnd; L("item active %d mine", it.GetInPlaceWindow() != nullptr); f.OnUpdateFrameMenu(mine); Bars(f, &b); L("item active null"); f.OnUpdateFrameMenu(nullptr); Bars(f, &b); L("item OnSetMenu mine"); f.OnSetMenu(mine); Bars(f, &b); L("item OnSetMenu 0"); f.OnSetMenu(nullptr); Bars(f, &b);
        L("recalc"); f.RecalcLayout(); L("active recalc"); f.ActiveItemRecalcLayout(); 
        d.item = nullptr; it.m_hWndServer = nullptr; it.m_nItemState = COleClientItem::emptyState; g_log = false; c.SetActiveView(nullptr); v.m_pDocument = nullptr; v.DestroyWindow(); c.DestroyWindow(); f.DestroyWindow(); g_log = true;
    }
    Done();
}
