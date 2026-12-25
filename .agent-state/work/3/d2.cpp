#define SDI
#include "fx.h"
// panes and toolbars docked in a document window and in an SDI frame
struct Bar : CMFCToolBar { void PostNcDestroy() override {} };
struct Pane : CDockablePane { void PostNcDestroy() override {} };
struct View : CView { void OnDraw(CDC*) override {} void PostNcDestroy() override {} BOOL Make(CWnd* p) { return Create(nullptr, L"v", WS_CHILD | WS_VISIBLE, CRect(0, 0, 50, 50), p, AFX_IDW_PANE_FIRST); } };
struct Child : CMDIChildWndEx { void PostNcDestroy() override {} BOOL OnMoveMiniFrame(CWnd* w) override { P(" child move mini\n"); return CMDIChildWndEx::OnMoveMiniFrame(w); } };
struct MF : CMDIFrameWndEx { void PostNcDestroy() override {} BOOL PreCreateWindow(CREATESTRUCT& c) override { return CMDIFrameWnd::PreCreateWindow(c); } };
struct SF : CFrameWndEx { void PostNcDestroy() override {} };
const char* K(CWnd* w) { return w ? w->GetRuntimeClass()->m_lpszClassName : "-"; }
const char* W(CBasePane* p) { if (!p) return "-"; static char b[60]; sprintf(b, "%s %d", K(p), p->GetDlgCtrlID() ); return b; }
template<class F> void Dump(const char* t, F& f) {
    P("%s\n", t); CRect c; f.GetClientRect(c); R(" client", c); R(" area", f.GetDockingManager()->GetClientAreaBounds()); R(" outer", f.GetDockingManager()->GetOuterEdgeBounds());
    for (int id : {AFX_IDW_PANE_FIRST, 501, 502, 601, 602, 603}) { CWnd* w = f.GetDescendantWindow(id, TRUE); if (!w) { P("  %d none\n", id); continue; } auto* p = DYNAMIC_DOWNCAST(CBasePane, w); P("  %d %s parent %s vis %d", id, K(w), K(CWnd::FromHandlePermanent(::GetParent(*w))), w->IsWindowVisible()); if (p) P(" docked %d float %d align %x mini %d", p->IsDocked(), p->IsFloating(), p->GetCurrentAlignment(), p->GetParentMiniFrame() != 0); R("", PB(*w)); }
    P("  minis %d", (int)f.GetDockingManager()->GetMiniFrames().GetCount()); CObList l; f.GetDockingManager()->GetPaneList(l, TRUE, nullptr, TRUE); P(" list %d", (int)l.GetCount()); for (POSITION p = l.GetHeadPosition(); p;) P(" %d", ((CWnd*)l.GetNext(p))->GetDlgCtrlID()); P("\n");
}
template<class F> void Run(F& f, CWnd& top) {
    View v; v.Make(&f); Bar a, b; Pane p, q, r;
    P("docking %d %d\n", f.EnableDocking(CBRS_ALIGN_ANY), f.EnableDocking(CBRS_ALIGN_ANY)); f.RecalcLayout(); Dump("empty", f);
    UINT ids[] = {100, 101, 102}; a.CreateEx(&f, TBSTYLE_FLAT, WS_CHILD | WS_VISIBLE | CBRS_TOP | CBRS_GRIPPER, CRect(1, 1, 1, 1), 501); b.CreateEx(&f, TBSTYLE_FLAT, WS_CHILD | WS_VISIBLE | CBRS_LEFT | CBRS_GRIPPER, CRect(1, 1, 1, 1), 502); a.SetButtons(ids, 3); b.SetButtons(ids, 3); a.EnableDocking(CBRS_ALIGN_ANY); b.EnableDocking(CBRS_ALIGN_ANY);
    f.DockPane(&a); Dump("bar a", f); f.DockPane(&b); f.RecalcLayout(); Dump("bar b", f); P("leftof %d\n", f.DockPaneLeftOf(&b, &a)); f.RecalcLayout(); Dump("left of", f);
    p.Create(L"P", &f, CRect(0, 0, 80, 70), TRUE, 601, WS_CHILD | WS_VISIBLE | CBRS_LEFT | CBRS_FLOAT_MULTI); p.EnableDocking(CBRS_ALIGN_ANY); f.DockPane(&p); Dump("pane left", f);
    q.Create(L"Q", &f, CRect(0, 0, 80, 70), TRUE, 602, WS_CHILD | WS_VISIBLE | CBRS_BOTTOM | CBRS_FLOAT_MULTI); q.EnableDocking(CBRS_ALIGN_ANY); f.DockPane(&q); Dump("pane bottom", f);
    r.Create(L"R", &f, CRect(0, 0, 80, 70), TRUE, 603, WS_CHILD | WS_VISIBLE | CBRS_RIGHT | CBRS_FLOAT_MULTI); r.EnableDocking(CBRS_ALIGN_ANY); f.DockPane(&r); Dump("pane right", f);
    P("getpane %s", W(f.GetPane(601))); P(" %s", W(f.GetPane(501))); P(" %s\n", W(f.GetPane(9)));
    CRect w = WB(p); P("point %s", W(f.PaneFromPoint(w.CenterPoint(), 5, false, nullptr))); P(" exact %s", W(f.PaneFromPoint(w.CenterPoint(), 5, true, nullptr))); P(" class %s", W(f.PaneFromPoint(w.CenterPoint(), 5, false, RUNTIME_CLASS(CMFCToolBar)))); DWORD al = 0; P(" align %s", W(f.PaneFromPoint(CPoint(w.left + 2, w.CenterPoint().y), 10, al, nullptr))); P(" %x", al); P(" far %s\n", W(f.PaneFromPoint(CPoint(-500, -500), 5, false, nullptr)));
    CRect o = WB(f); BOOL outer = 7; al = 0; int n = f.IsPointNearDockSite(CPoint(o.left + 9, o.CenterPoint().y), al, outer); P("near %d %x %d\n", n, al, outer); al = 0; outer = 7; n = f.IsPointNearDockSite(o.CenterPoint(), al, outer); P("near %d %x %d\n", n, al, outer);
    f.ShowPane(&p, FALSE, FALSE, FALSE); Dump("hide p", f); f.ShowPane(&p, TRUE, FALSE, FALSE); Dump("show p", f); f.ShowPane(&a, FALSE, FALSE, FALSE); Dump("hide a", f); f.ShowPane(&a, TRUE, FALSE, FALSE); Dump("show a", f);
    p.FloatPane(CRect(300, 300, 450, 420)); Dump("float p", f); f.ShowPane(&p, FALSE, FALSE, FALSE); Dump("hide floating", f); f.ShowPane(&p, TRUE, FALSE, TRUE); Dump("show floating", f); f.DockPane(&p); Dump("dock again", f);
    f.RemovePaneFromDockManager(&r, FALSE, TRUE, FALSE, nullptr); Dump("removed r", f); P("autohide %d\n", f.EnableAutoHidePanes(CBRS_ALIGN_ANY)); q.SetAutoHideMode(TRUE, CBRS_ALIGN_BOTTOM); f.RecalcLayout(); Dump("autohide q", f); q.SetAutoHideMode(FALSE, CBRS_ALIGN_BOTTOM); f.RecalcLayout(); Dump("pinned", f);
    f.SetWindowPos(nullptr, 0, 0, 460, 360, SWP_NOMOVE | SWP_NOZORDER); Dump("size", f); f.ShowWindow(SW_MAXIMIZE); Dump("max", f); f.ShowWindow(SW_RESTORE); Dump("restore", f);
    P("destroy\n"); f.DestroyWindow(); for (CWnd* x : {(CWnd*)&a, (CWnd*)&b, (CWnd*)&p, (CWnd*)&q, (CWnd*)&r}) { P(" %d", ::IsWindow(x->GetSafeHwnd())); if (x->GetSafeHwnd()) x->DestroyWindow(); } P("\n");
}
int main() {
    Start(L"D1Test");
#ifdef SDI
    SF f; theApp.m_pMainWnd = &f; f.Create(nullptr, L"F", WS_OVERLAPPEDWINDOW, CRect(30, 30, 530, 430)); f.ShowWindow(SW_SHOW); PumpAll(); Run(f, f);
#else
    MF m; theApp.m_pMainWnd = &m; CMenu bar, win; bar.CreateMenu(); win.CreatePopupMenu(); win.AppendMenuW(0, 1, L"a"); bar.AppendMenuW(MF_POPUP, (UINT_PTR)win.Detach(), L"W"); m.CreateEx(0, AfxRegisterWndClass(0), L"Main", WS_OVERLAPPEDWINDOW, 0, 0, 800, 600, nullptr, bar.Detach()); m.ShowWindow(SW_SHOW);
    Child c; OpenChild(c, L"Alpha", WS_CHILD | WS_VISIBLE | WS_OVERLAPPEDWINDOW, CRect(10, 10, 510, 410), m); PumpAll(); Run(c, m); m.DestroyWindow();
#endif
    End();
}
