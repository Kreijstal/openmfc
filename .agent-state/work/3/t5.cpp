#include "tb.h"
struct View : CWnd { void PostNcDestroy() override {} };
struct Child : CMDIChildWndEx {
    void PostNcDestroy() override {}
    BOOL can = TRUE; int log = 1;
    void RegisterTaskbarTab(CMDIChildWndEx* b = nullptr) override { if (log) P("  %s: Register before %d\n", N(m_hWnd), b != 0); CMDIChildWndEx::RegisterTaskbarTab(b); }
    void SetTaskbarTabText(LPCTSTR t) override { if (log) P("  %s: TabText '%ls'\n", N(m_hWnd), t); CMDIChildWndEx::SetTaskbarTabText(t); Show(); }
    void UpdateTaskbarTabIcon(HICON h) override { if (log) P("  %s: TabIcon %d\n", N(m_hWnd), h != 0); CMDIChildWndEx::UpdateTaskbarTabIcon(h); }
    BOOL CanShowOnTaskBarTabs() override { if (log) P("  %s: CanShow\n", N(m_hWnd)); return can; }
    CRect GetTaskbarThumbnailClipRect() const override { CRect r = CMDIChildWndEx::GetTaskbarThumbnailClipRect(); CRect w = WB(m_hWnd); if (log) P("  %s: GetClip rel %d,%d %dx%d\n", N(m_hWnd), r.left - w.left, r.top - w.top, r.Width(), r.Height()); return r; }
    BOOL SetTaskbarThumbnailClipRect(CRect r) override { if (log) P("  %s: SetClip empty %d %dx%d\n", N(m_hWnd), r.IsRectEmpty(), r.Width(), r.Height()); BOOL k = CMDIChildWndEx::SetTaskbarThumbnailClipRect(r); if (log) P("  = %d\n", k); return k; }
    CWnd* GetTaskbarPreviewWnd() override { if (log) P("  %s: PreviewWnd\n", N(m_hWnd)); return CMDIChildWndEx::GetTaskbarPreviewWnd(); }
    void ActivateTopLevelFrame() override { P("  %s: ActivateTop\n", N(m_hWnd)); CMDIChildWndEx::ActivateTopLevelFrame(); }
    LPCTSTR GetDocumentName(CObject** o) override { return CMDIChildWndEx::GetDocumentName(o); }
    HICON GetFrameIcon() const override { HICON h = CMDIChildWndEx::GetFrameIcon(); if (log > 1) P("  %s: FrameIcon %d\n", N(m_hWnd), h != 0); return h; }
    void Show() { HWND h = GetTabProxyWnd()->GetSafeHwnd(); wchar_t x[99]{}; if (h) ::GetWindowTextW(h, x, 98); P("  %s: registered %d proxy %d '%ls' icon %d/%d\n", N(m_hWnd), IsRegisteredWithTaskbarTabs(), h != 0, x, h ? ::SendMessageW(h, WM_GETICON, 0, 0) != 0 : 0, h ? ::SendMessageW(h, WM_GETICON, 1, 0) != 0 : 0); }
};
struct Frame : CMDIFrameWndEx {
    void PostNcDestroy() override {}
    BOOL PreCreateWindow(CREATESTRUCT& c) override { return CMDIFrameWnd::PreCreateWindow(c); }
};
void Run(int mode) {
    P("====== mode %d\n", mode);
    names.clear(); TaskList::count = 0;
    Frame f; theApp.m_pMainWnd = &f;
    CMenu bar, win; bar.CreateMenu(); win.CreatePopupMenu(); win.AppendMenuW(0, 1, L"a"); bar.AppendMenuW(MF_POPUP, (UINT_PTR)win.GetSafeHmenu(), L"W"); win.Detach();
    f.CreateEx(0, AfxRegisterWndClass(0), L"Main", WS_OVERLAPPEDWINDOW | (mode & 1 ? FWS_ADDTOTITLE : 0) | (mode & 2 ? FWS_PREFIXTITLE : 0), 0, 0, 800, 600, nullptr, bar.Detach()); names[f] = "frame"; f.ShowWindow(SW_SHOW);
    CMDITabInfo info; info.m_bTabIcons = FALSE;
    if (mode == 1) f.EnableMDITabs(TRUE, FALSE); if (mode == 2) f.EnableMDITabbedGroups(TRUE, info);
    Child a, b, c; View v; if (mode == 3) c.can = FALSE;
    auto open = [&](Child& x, const wchar_t* t, const char* n) { P("open %s\n", n); x.Create(nullptr, t, WS_CHILD | WS_VISIBLE | WS_OVERLAPPEDWINDOW, CRect(10, 10, 310, 250), &f); names[x] = n; x.Show(); PumpAll(); P(" pumped\n"); x.Show(); };
    open(a, L"Alpha", "a"); v.CreateEx(0, AfxRegisterWndClass(0), L"", WS_CHILD | WS_VISIBLE, 0, 0, 200, 150, a, (HMENU)AFX_IDW_PANE_FIRST); names[v] = "view"; a.RecalcLayout(); open(b, L"Beta", "b"); open(c, L"Gamma", "c");
    auto reg = [&](Child& x, Child* before, const char* s) { quiet = false; P("%s\n", s); x.CMDIChildWndEx::RegisterTaskbarTab(before); x.Show(); };
    a.log = b.log = c.log = 0;
    auto* area = (CMDIClientAreaWnd*)CWnd::FromHandlePermanent(f.m_hWndMDIClient); for (Child* x : {&a, &b, &c}) P("next of %s: %s\n", N(*x), area->FindNextRegisteredWithTaskbarMDIChild(x) ? "some" : "none"); f.ShowWindow(SW_SHOW); a.CMDIChildWndEx::RegisterTaskbarTab(&b); for (Child* x : {&a, &b, &c}) { auto* n = area->FindNextRegisteredWithTaskbarMDIChild(x); P("next of %s: %s\n", N(*x), n ? N(*n) : "none"); } c.CMDIChildWndEx::RegisterTaskbarTab(&b); for (Child* x : {&a, &b, &c}) { auto* n = area->FindNextRegisteredWithTaskbarMDIChild(x); P("next of %s: %s\n", N(*x), n ? N(*n) : "none"); } End(); /* reg(b, nullptr, "b null"); reg(c, nullptr, "c null"); reg(c, &a, "c a"); reg(b, nullptr, "b null"); reg(b, &b, "b b");
    P("count %d\n", f.GetRegisteredWithTaskBarMDIChildCount());
    a.UnregisterTaskbarTab(); reg(a, nullptr, "a null again"); reg(a, &a, "a a");
    P("activate a\n"); f.MDIActivate(&a); PumpAll(); P("activate b\n"); f.MDIActivate(&b); PumpAll(); P("all\n"); f.RegisterAllMDIChildrenWithTaskbar(FALSE); P("on\n"); f.RegisterAllMDIChildrenWithTaskbar(TRUE); a.Show(); */
    P("destroy b\n"); b.DestroyWindow(); PumpAll(); P("destroy c\n"); c.DestroyWindow(); P("destroy a\n"); a.DestroyWindow(); PumpAll(); P("frame\n"); f.DestroyWindow(); PumpAll(); theApp.m_pMainWnd = nullptr;
}
int main() { Start(L"T2Test"); LogTaskbar(); for (int m : {2}) Run(m); End(); }
