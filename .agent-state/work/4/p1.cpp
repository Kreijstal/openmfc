#include "dp.h"
int main() {
    F* f = Start();
    f->EnableDocking(CBRS_ALIGN_ANY); f->EnableAutoHidePanes(CBRS_ALIGN_ANY); f->ShowWindow(SW_SHOWNOACTIVATE);
    P a, b, c; names[&a] = "a"; names[&b] = "b"; names[&c] = "c";
    a.Dump("ctor"); a.Tail("ctor"); b.Dump("x"); 
    a.chat = 1; a.msgs = 0;
    Log("canauto %d", a.CanAutoHide());
    Log("create %d", a.Create(L"Pane a", f, CRect(0, 0, 200, 150), TRUE, 100, WS_CHILD | WS_VISIBLE | WS_CLIPSIBLINGS | WS_CLIPCHILDREN | CBRS_LEFT | CBRS_FLOAT_MULTI));
    a.Dump("create"); a.Tail("create"); a.Place("create"); a.chat = 0;
    wchar_t cn[200]; ::GetClassNameW(a, cn, 200); Log("class %ls style %x ex %x id %d", wcschr(cn, ':'), a.GetStyle(), a.GetExStyle(), a.GetDlgCtrlID());
    CREATESTRUCT cs{}; 
    b.Create(L"Pane b", f, CSize(180, 120), TRUE, 101); b.Dump("size create"); b.Place("b");
    Log("b style %x", b.GetStyle());
    P d; d.Dump("d"); Log("nogrip %d", d.Create(L"d", f, CRect(5, 6, 100, 90), FALSE, 102, WS_CHILD | CBRS_RIGHT, AFX_CBRS_OUTLOOK_TABS, AFX_CBRS_CLOSE)); d.Dump("d"); d.Tail("d"); Log("style %x", d.GetStyle());
    P e; Try("null", [&] { Log("noparent %d", e.Create(L"d", nullptr, CRect(5, 6, 100, 90), FALSE, 102, WS_CHILD | CBRS_RIGHT)); });
    puts("--- dock a"); a.EnableDocking(CBRS_ALIGN_ANY); b.EnableDocking(CBRS_ALIGN_ANY); f->DockPane(&a); a.Dump("docked"); a.Tail("docked"); a.Place("docked"); Pump();
    puts("--- dock b"); f->DockPane(&b); b.Dump("docked"); b.Place("b"); a.Place("a"); Pump(); a.Dump("a");
    puts("--- attach c"); c.Create(L"Pane c", f, CSize(180, 120), TRUE, 103); c.EnableDocking(CBRS_ALIGN_ANY); c.Dump("");
    CDockablePane* tab = nullptr; auto* r = c.AttachToTabWnd(&b, DM_SHOW, TRUE, &tab); Log("tabbed %s", W(r).c_str()); if (r) names[r] = "tabs"; c.Dump("tabbed"); c.Tail("tabbed"); b.Dump("b"); b.Tail("b"); b.Place("b"); c.Place("c");
    puts("--- float a"); a.FloatPane(CRect(300, 300, 500, 450)); a.Dump("float"); a.Tail("float"); a.Place("a"); Pump();
    puts("--- undock"); a.DockToFrameWindow(CBRS_ALIGN_RIGHT); a.Dump("back"); a.Place("a"); Pump();
    puts("--- hide"); a.ShowPane(FALSE, FALSE, FALSE); a.Dump("hidden"); a.Place("a"); a.ShowPane(TRUE, FALSE, TRUE); a.Dump("shown"); a.Place("a"); Pump();
    puts("--- autohide"); a.SetAutoHideMode(TRUE, CBRS_ALIGN_RIGHT); a.Dump("ah"); a.Tail("ah"); a.Place("ah"); PumpFor(500); a.Dump("ah later"); a.Place("ah");
    puts("--- pin"); a.SetAutoHideMode(FALSE, CBRS_ALIGN_RIGHT); a.Dump("pinned"); a.Tail("pin"); a.Place("pin"); PumpFor(300); a.Dump("later");
    puts("--- destroy"); a.DestroyWindow(); a.Dump("destroyed"); a.Tail("destroyed"); 
    f->RecalcLayout(); Pump(); puts("ok");
    Done();
}
