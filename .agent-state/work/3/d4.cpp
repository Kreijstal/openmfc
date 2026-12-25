#include "fx.h"
struct Bar : CMFCToolBar { void PostNcDestroy() override {} };
struct Pane : CDockablePane { void PostNcDestroy() override {} };
struct SBar : CMFCStatusBar { void PostNcDestroy() override {} };
struct Child : CMDIChildWndEx { void PostNcDestroy() override {} };
struct SF : CFrameWndEx { void PostNcDestroy() override {} };
struct MF : CMDIFrameWndEx { void PostNcDestroy() override {} BOOL PreCreateWindow(CREATESTRUCT& c) override { return CMDIFrameWnd::PreCreateWindow(c); } };
void S(const char* t, CBasePane& p) { P("  %s: vis %d dock %d float %d canfloat %d enabled %x control %x style %x align %x", t, p.IsWindowVisible(), p.IsDocked(), p.IsFloating(), p.CanFloat(), p.GetEnabledAlignment(), p.GetControlBarStyle(), p.GetPaneStyle() & 0xffff, p.GetCurrentAlignment()); R("", PB(p)); }
template<class F> void One(F& c, int kind, DWORD s) { 
        Bar a, b, d; Pane p; SBar st; UINT ids[] = {100, 101, 102}; UINT ind[] = {0, ID_INDICATOR_CAPS}; c.EnableDocking(CBRS_ALIGN_ANY);
        P("kind %d side %x\n", kind, s); 
        a.CreateEx(&c, TBSTYLE_FLAT, WS_CHILD | WS_VISIBLE | s | CBRS_GRIPPER, CRect(1, 1, 1, 1), 501); a.SetButtons(ids, 3); b.CreateEx(&c, TBSTYLE_FLAT, WS_CHILD | WS_VISIBLE | CBRS_TOP, CRect(1, 1, 1, 1), 502); b.SetButtons(ids, 2); if (kind & 1) a.EnableDocking(CBRS_ALIGN_ANY);
        d.CreateEx(&c, TBSTYLE_FLAT, WS_CHILD | WS_VISIBLE | s, CRect(1, 1, 1, 1), 503); d.SetButtons(ids, 1);
        p.Create(L"P", &c, CRect(0, 0, 80, 70), TRUE, 601, WS_CHILD | WS_VISIBLE | s | CBRS_FLOAT_MULTI); if (kind & 1) p.EnableDocking(CBRS_ALIGN_ANY); if (kind & 4) st.Create(&c);
        if (kind & 2) { c.DockPane(&a); c.DockPane(&b); c.DockPane(&p); c.DockPane(&d); } else { P(" %d %d %d %d\n", c.AddPane(&a), c.AddPane(&b), c.AddPane(&p), c.AddPane(&d)); P("%d\n", c.AddPane(&a)); }
        c.RecalcLayout(); S("a", a); S("b", b); S("d", d); S("p", p); if (kind & 4) S("s", st); R(" area", c.GetDockingManager()->GetClientAreaBounds()); 
        b.ShowPane(FALSE, FALSE, FALSE); S("b hidden", b); S("a", a); S("p", p); b.ShowPane(TRUE, FALSE, FALSE); S("b shown", b); a.DestroyWindow(); b.DestroyWindow(); p.DestroyWindow(); d.DestroyWindow(); if (kind & 4) st.DestroyWindow(); }
const DWORD sides[] = {CBRS_TOP, CBRS_LEFT, CBRS_BOTTOM, CBRS_RIGHT};
int main() {
    Start(L"D4Test"); P("## SDI\n"); for (int k : {0, 2, 5}) for (DWORD s : {CBRS_TOP, CBRS_LEFT}) { SF f; f.Create(nullptr, L"F", WS_OVERLAPPEDWINDOW, CRect(30, 30, 530, 430)); f.ShowWindow(SW_SHOW); One(f, k, s); f.DestroyWindow(); }
    MF m; theApp.m_pMainWnd = &m; CMenu bar, win; bar.CreateMenu(); win.CreatePopupMenu(); win.AppendMenuW(0, 1, L"a"); bar.AppendMenuW(MF_POPUP, (UINT_PTR)win.Detach(), L"W"); m.CreateEx(0, AfxRegisterWndClass(0), L"Main", WS_OVERLAPPEDWINDOW, 0, 0, 800, 600, nullptr, bar.Detach()); m.ShowWindow(SW_SHOW);
    P("## child\n"); for (int k : {0, 3}) for (DWORD s : {CBRS_TOP, CBRS_RIGHT}) { Child c; OpenChild(c, L"Alpha", WS_CHILD | WS_VISIBLE | WS_OVERLAPPEDWINDOW, CRect(10, 10, 510, 410), m); PumpAll(); One(c, k, s); c.DestroyWindow(); } m.DestroyWindow(); End();
}
