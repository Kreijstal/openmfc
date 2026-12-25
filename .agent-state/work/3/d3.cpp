#include "fx.h"
struct Bar : CMFCToolBar { void PostNcDestroy() override {} };
struct Pane : CDockablePane { void PostNcDestroy() override {} };
struct Child : CMDIChildWndEx { void PostNcDestroy() override {} };
struct MF : CMDIFrameWndEx { void PostNcDestroy() override {} BOOL PreCreateWindow(CREATESTRUCT& c) override { return CMDIFrameWnd::PreCreateWindow(c); } };
const char* K(CWnd* w) { return w ? w->GetRuntimeClass()->m_lpszClassName : "-"; }
void S(const char* t, CBasePane& p) { P("  %s: parent %s vis %d dock %d float %d canfloat %d sheet %x align %x", t, K(CWnd::FromHandlePermanent(::GetParent(p))), p.IsWindowVisible(), p.IsDocked(), p.IsFloating(), p.CanFloat(), p.GetPaneStyle() & 0xffff, p.GetCurrentAlignment()); R("", PB(p)); }
int main() {
    Start(L"D3Test"); MF m; theApp.m_pMainWnd = &m; CMenu bar, win; bar.CreateMenu(); win.CreatePopupMenu(); win.AppendMenuW(0, 1, L"a"); bar.AppendMenuW(MF_POPUP, (UINT_PTR)win.Detach(), L"W"); m.CreateEx(0, AfxRegisterWndClass(0), L"Main", WS_OVERLAPPEDWINDOW, 0, 0, 800, 600, nullptr, bar.Detach()); m.ShowWindow(SW_SHOW);
    for (int fl : {0, 1}) for (int how : {0, 1, 2}) for (int ed : {0, 1}) {
        CMDIChildWndEx::m_bEnableFloatingBars = fl; P("---- floating %d how %d enable %d\n", fl, how, ed); Child c; OpenChild(c, L"Alpha", WS_CHILD | WS_VISIBLE | WS_OVERLAPPEDWINDOW, CRect(10, 10, 510, 410), m); PumpAll(); c.EnableDocking(CBRS_ALIGN_ANY); Bar a; Pane p; UINT ids[] = {100, 101, 102};
        a.CreateEx(&c, TBSTYLE_FLAT, WS_CHILD | WS_VISIBLE | CBRS_LEFT | CBRS_GRIPPER, CRect(1, 1, 1, 1), 501); a.SetButtons(ids, 3); if (ed) a.EnableDocking(CBRS_ALIGN_ANY);
        p.Create(L"P", &c, CRect(0, 0, 80, 70), TRUE, 601, WS_CHILD | WS_VISIBLE | CBRS_RIGHT | CBRS_FLOAT_MULTI); if (ed) p.EnableDocking(CBRS_ALIGN_ANY);
        if (how == 0) { P(" add %d %d\n", c.AddPane(&a), c.AddPane(&p)); } else if (how == 1) { c.DockPane(&a); c.DockPane(&p); } else { c.DockPane(&a, AFX_IDW_DOCKBAR_BOTTOM); c.DockPane(&p, AFX_IDW_DOCKBAR_BOTTOM); }
        c.RecalcLayout(); S("a", a); S("p", p); P(" float a %d", a.FloatPane(CRect(300, 300, 400, 400))); P(" p %d\n", p.FloatPane(CRect(300, 300, 450, 420))); S("a", a); S("p", p);
        c.RecalcLayout(); S("a", a); S("p", p); a.DestroyWindow(); p.DestroyWindow(); c.DestroyWindow(); }
    CMDIChildWndEx::m_bEnableFloatingBars = 0; m.DestroyWindow(); End();
}
