#include "fx.h"
inline UINT skip = 0; bool trace = false;
struct C : CMDIChildWndEx { const char* n; C(const char* s) : n(s) {} void PostNcDestroy() override {} LRESULT WindowProc(UINT m, WPARAM w, LPARAM l) override { if (skip == m) return m == WM_MDIACTIVATE ? 0 : Default(); return CMDIChildWndEx::WindowProc(m, w, l); } void ActivateFrame(int s) override { P("  %s ActivateFrame %d\n", n, s); CMDIChildWndEx::ActivateFrame(s); } };
struct F : CMDIFrameWndEx { void PostNcDestroy() override {} CMDIClientAreaWnd& Area() { return m_wndClientArea; } };
int main() {
    Start(L"X2Test"); F f; theApp.m_pMainWnd = &f; CMenu bar, win; bar.CreateMenu(); win.CreatePopupMenu(); win.AppendMenuW(0, 1, L"a"); bar.AppendMenuW(MF_POPUP, (UINT_PTR)win.Detach(), L"W");
    f.CreateEx(0, AfxRegisterWndClass(0), L"Main", WS_OVERLAPPEDWINDOW, 0, 0, 800, 600, nullptr, bar.Detach()); f.EnableMDITabs(TRUE); f.ShowWindow(SW_SHOW);
    C a("a"), b("b"), c("c"); for (C* x : {&a, &b, &c}) { x->Create(nullptr, L"doc", WS_CHILD | WS_VISIBLE | WS_OVERLAPPEDWINDOW, CFrameWnd::rectDefault, &f); }
    PumpAll(); CMFCTabCtrl& t = f.Area().GetMDITabs();
    auto show = [&](const char* s) { CWnd* w = t.GetTabWnd(t.GetActiveTab()); CWnd* m = f.MDIGetActive(); P("%s tab %s active %s n %d\n", s, w == &a ? "a" : w == &b ? "b" : w == &c ? "c" : "?", m == &a ? "a" : m == &b ? "b" : m == &c ? "c" : "?", t.GetTabsNum()); };
    for (UINT m : {0u, (UINT)WM_MDIACTIVATE, (UINT)WM_NCACTIVATE, (UINT)WM_SETFOCUS}) { skip = 0; f.MDIActivate(&c); PumpAll(); f.Area().UpdateTabs(); f.Area().SetActiveTab(c); skip = m; P("skip %x\n", m); f.MDIActivate(&a); show("activated"); PumpAll(); show("pumped"); f.Area().UpdateTabs(); show("updated"); } skip = 0;
    a.DestroyWindow(); b.DestroyWindow(); c.DestroyWindow(); f.DestroyWindow(); End();
}
