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
    if (mode == 1 || mode >= 5) f.EnableMDITabs(TRUE, FALSE); if (mode == 2) f.EnableMDITabbedGroups(TRUE, info);
    Child a, b, c; View v; if (mode == 3) c.can = FALSE;
    auto open = [&](Child& x, const wchar_t* t, const char* n) { P("open %s\n", n); x.Create(nullptr, t, (mode == 5 || mode == 4 ? WS_CHILD | WS_VISIBLE | WS_MAXIMIZE : mode == 6 ? WS_CHILD | WS_VISIBLE | WS_CAPTION | WS_THICKFRAME : WS_CHILD | WS_VISIBLE | WS_OVERLAPPEDWINDOW), CRect(10, 10, 310, 250), &f); names[x] = n; x.Show(); PumpAll(); P(" pumped\n"); x.Show(); };
    open(a, L"Alpha", "a"); v.CreateEx(0, AfxRegisterWndClass(0), L"", WS_CHILD | WS_VISIBLE, 0, 0, 200, 150, a, (HMENU)AFX_IDW_PANE_FIRST); names[v] = "view"; a.RecalcLayout(); open(b, L"Beta", "b"); open(c, L"Gamma", "c");
    P("count %d\n", f.GetRegisteredWithTaskBarMDIChildCount());
    P("activate a\n"); f.MDIActivate(&a); PumpAll();
    P("text a\n"); a.SetWindowText(L"New"); PumpAll();
    P("title a\n"); a.OnUpdateFrameTitle(TRUE); PumpAll();
    P("icon a\n"); a.SetIcon(::LoadIcon(nullptr, IDI_ERROR), FALSE); a.Show(); a.SetIcon(::LoadIcon(nullptr, IDI_ERROR), TRUE); PumpAll(); a.Show();
    P("tab icon\n"); a.UpdateTaskbarTabIcon(::LoadIcon(nullptr, IDI_ERROR)); a.Show();
    P("size a\n"); a.SetWindowPos(nullptr, 0, 0, 250, 200, SWP_NOMOVE | SWP_NOZORDER); PumpAll();
    P("maximize a\n"); a.ShowWindow(SW_MAXIMIZE); PumpAll(); P("restore a\n"); a.ShowWindow(SW_RESTORE); PumpAll();
    P("ncactivate\n"); a.SendMessage(WM_NCACTIVATE, 0); a.SendMessage(WM_NCACTIVATE, 1);
    P("order\n"); a.SetTaskbarTabOrder(&b); a.SetTaskbarTabOrder(nullptr); a.SetTaskbarTabOrder(&a);
    P("active\n"); a.SetTaskbarTabActive(); P("props\n"); a.SetTaskbarTabProperties(3);
    P("invalidate %d\n", a.InvalidateIconicBitmaps()); 
    P("support %d\n", a.IsTaskbarTabsSupportEnabled());
    P("clip\n"); a.EnableTaskbarThumbnailClipRect(FALSE); P(" now %d\n", a.IsTaskbarThumbnailClipRectEnabled()); a.EnableTaskbarThumbnailClipRect(TRUE); P(" now %d\n", a.IsTaskbarThumbnailClipRectEnabled()); P(" b\n"); b.EnableTaskbarThumbnailClipRect(FALSE); b.EnableTaskbarThumbnailClipRect(TRUE);
    P("unregister\n"); a.UnregisterTaskbarTab(); a.Show(); P("again\n"); a.UnregisterTaskbarTab(FALSE); P("register\n"); a.RegisterTaskbarTab(&b); a.Show(); P("twice\n"); a.RegisterTaskbarTab(); a.Show();
    P("invalidate unreg "); a.UnregisterTaskbarTab(); P("%d\n", a.InvalidateIconicBitmaps()); a.RegisterTaskbarTab();
    P("style\n"); a.ModifyStyle(WS_MINIMIZEBOX, 0); PumpAll(); a.can = FALSE; P("style cannot\n"); a.ModifyStyle(0, WS_MINIMIZEBOX); a.Show(); a.can = TRUE; P("style can\n"); a.ModifyStyle(WS_MINIMIZEBOX, 0); a.Show();
    P("hide b\n"); b.ShowWindow(SW_HIDE); PumpAll(); b.Show();
    P("minimize frame\n"); f.ShowWindow(SW_MINIMIZE); PumpAll(); P("restore\n"); f.ShowWindow(SW_RESTORE); PumpAll();
    P("top\n"); a.SendMessage(WM_MDIACTIVATE); b.ShowWindow(SW_SHOW); f.MDIActivate(&b); PumpAll();
    P("destroy b\n"); b.DestroyWindow(); PumpAll(); P("destroy c\n"); c.DestroyWindow(); P("destroy a\n"); a.DestroyWindow(); PumpAll(); P("frame\n"); f.DestroyWindow(); PumpAll(); theApp.m_pMainWnd = nullptr;
}
int main() { Start(L"T2Test"); LogTaskbar(); for (int m : {4, 5, 6}) Run(m); End(); }
