#define MODE 2
#include "fx.h"
// calls and messages of a document window
static int depth = 0, on = 1;
#define L(...) do { if (on) { P("%*s", depth * 2 + 1, ""); P(__VA_ARGS__); } } while (0)
struct D { D() { ++depth; } ~D() { --depth; } };
const char* M(UINT m) { switch (m) { 
#define X(m) case m: return #m;
X(WM_SIZE) X(WM_MOVE) X(WM_SIZING) X(WM_WINDOWPOSCHANGED) X(WM_NCCALCSIZE) X(WM_SHOWWINDOW) X(WM_MDIACTIVATE) X(WM_NCACTIVATE) X(WM_SETREDRAW) X(WM_CLOSE) X(WM_DESTROY) X(WM_STYLECHANGED) X(WM_SETTEXT) X(WM_SETICON) X(WM_SYSCOMMAND) X(WM_ACTIVATE) X(WM_SETFOCUS) X(WM_CREATE) } return nullptr; }
#undef X
struct View : CView { 
    void OnDraw(CDC*) override {} void PostNcDestroy() override {}
    BOOL Make(CWnd* p, CRect r = CRect(0, 0, 50, 50)) { return Create(nullptr, L"v", WS_CHILD | WS_VISIBLE, r, p, AFX_IDW_PANE_FIRST); }
    void OnActivateView(BOOL a, CView*, CView*) override { L("view activate %d\n", a); }
};
struct Child : CMDIChildWndEx {
    void PostNcDestroy() override {}
    using CMDIChildWndEx::AdjustClientArea; using CMDIChildWndEx::m_bWasMaximized; using CMDIChildWndEx::m_bIsMinimized; using CMDIChildWndEx::m_bActivating; using CMDIChildWndEx::m_bInOnCreate; using CMDIChildWndEx::m_rectOriginal; using CMDIChildWndEx::PreCreateWindow; using CMDIChildWndEx::m_nWindow; using CMDIChildWndEx::m_strTitle;
    using CMDIChildWndEx::OnMDIActivate; using CMDIChildWndEx::OnEraseBkgnd; using CMDIChildWndEx::OnGetMinMaxInfo; using CMDIChildWndEx::OnIdleUpdateCmdUI;
    const char* n = "?";
    void AdjustDockingLayout(HDWP h) override { L("%s.AdjustDockingLayout %d\n", n, h != 0); D d; CMDIChildWndEx::AdjustDockingLayout(h); }
    void RecalcLayout(BOOL b) override { L("%s.RecalcLayout %d act %d\n", n, b, m_bActivating); D d; CMDIChildWndEx::RecalcLayout(b); }
    void ActivateFrame(int c) override { L("%s.ActivateFrame %d\n", n, c); D d; CMDIChildWndEx::ActivateFrame(c); }
    void OnUpdateFrameTitle(BOOL b) override { L("%s.Title %d\n", n, b); D d; CMDIChildWndEx::OnUpdateFrameTitle(b); }
    BOOL IsTabbedMDIChild() override { BOOL r = CMDIChildWndEx::IsTabbedMDIChild(); return r; }
    void OnUpdateFrameMenu(BOOL a, CWnd* w, HMENU m) override { L("%s.UpdateMenu %d %d %d\n", n, a, w != 0, m != 0); CMDIChildWndEx::OnUpdateFrameMenu(a, w, m); }
    LRESULT WindowProc(UINT m, WPARAM w, LPARAM l) override {
        const char* s = M(m); if (s) { if (m == WM_WINDOWPOSCHANGED) { auto* p = (WINDOWPOS*)l; L("%s.%s %d,%d %dx%d flags %x\n", n, s, p->x, p->y, p->cx, p->cy, p->flags & 0xfff); } else if (m == WM_SIZE) L("%s.%s %d %dx%d\n", n, s, (int)w, LOWORD(l), HIWORD(l)); else if (m == WM_STYLECHANGED) L("%s.%s %d %08x>%08x\n", n, s, (int)w, ((STYLESTRUCT*)l)->styleOld, ((STYLESTRUCT*)l)->styleNew); else L("%s.%s\n", n, s); }
        if (!s) return CMDIChildWndEx::WindowProc(m, w, l);
        D d; LRESULT r = CMDIChildWndEx::WindowProc(m, w, l); return r; }
    void Show(const char* t) { P("%s: style %08x ex %08x zoom %d icon %d vis %d wasmax %d ismin %d act %d", t, GetStyle(), GetExStyle(), IsZoomed(), IsIconic(), IsWindowVisible(), m_bWasMaximized, m_bIsMinimized, m_bActivating); R("", PB(m_hWnd)); CRect c; GetClientRect(c); R("   client", c); R("   dock", GetDockingManager()->GetClientAreaBounds()); }
};
struct Frame : CMDIFrameWndEx {
    void PostNcDestroy() override {}
    BOOL PreCreateWindow(CREATESTRUCT& c) override { return CMDIFrameWnd::PreCreateWindow(c); }
    void RecalcLayout(BOOL b) override { L("frame.RecalcLayout %d\n", b); D d; CMDIFrameWndEx::RecalcLayout(b); }
    void AdjustDockingLayout(HDWP h) override { L("frame.AdjustDockingLayout\n"); D d; CMDIFrameWndEx::AdjustDockingLayout(h); }
    void OnUpdateFrameTitle(BOOL b) override { L("frame.Title %d\n", b); D d; CMDIFrameWndEx::OnUpdateFrameTitle(b); }
};
void Run(int mode, DWORD style) {
    P("######## mode %d style %08x\n", mode, style);
    Frame f; theApp.m_pMainWnd = &f; CMenu bar, win; bar.CreateMenu(); win.CreatePopupMenu(); win.AppendMenuW(0, 1, L"a"); bar.AppendMenuW(MF_POPUP, (UINT_PTR)win.Detach(), L"W");
    on = 0; f.CreateEx(0, AfxRegisterWndClass(0), L"Main", WS_OVERLAPPEDWINDOW, 0, 0, 800, 600, nullptr, bar.Detach()); f.ShowWindow(SW_SHOW);
    CMDITabInfo info; info.m_bTabIcons = FALSE; if (mode == 1) f.EnableMDITabs(TRUE, FALSE); if (mode == 2) f.EnableMDITabbedGroups(TRUE, info); PumpAll(); on = 1;
    Child a, b; a.n = "a"; b.n = "b"; View va, vb; P("== create\n"); a.Create(nullptr, L"Alpha", style, CRect(10, 10, 310, 250), &f); a.Show("a"); va.Make(&a); P("== pump\n"); PumpAll(); a.Show("a");
    P("== view\n"); a.SetActiveView(&va); a.RecalcLayout(TRUE); R("view", PB(va)); a.Show("a");
    P("== second\n"); b.Create(nullptr, L"Beta", style, CRect(30, 30, 330, 270), &f); vb.Make(&b); b.SetActiveView(&vb); PumpAll(); a.Show("a"); b.Show("b");
    P("== activate\n"); f.MDIActivate(&a); a.Show("a"); P("== pump\n"); PumpAll(); a.Show("a");
    P("== size\n"); a.SetWindowPos(nullptr, 0, 0, 280, 200, SWP_NOZORDER | SWP_NOMOVE); a.Show("a"); R("view", PB(va));
    P("== max\n"); a.ShowWindow(SW_MAXIMIZE); a.Show("a"); P("== activate b\n"); f.MDIActivate(&b); b.Show("b"); a.Show("a"); P("== restore\n"); b.ShowWindow(SW_RESTORE); b.Show("b"); a.Show("a");
    P("== min\n"); b.ShowWindow(SW_MINIMIZE); b.Show("b"); P("== restore\n"); b.ShowWindow(SW_RESTORE); b.Show("b");
    P("== activateframe\n"); a.ActivateFrame(SW_SHOWNORMAL); a.Show("a"); a.ActivateFrame(-1); a.Show("a");
    P("== mdimax\n"); f.MDIMaximize(&a); a.Show("a"); f.MDIRestore(&a); a.Show("a");
    P("== hide\n"); b.ShowWindow(SW_HIDE); a.Show("a"); b.Show("b"); b.ShowWindow(SW_SHOW); b.Show("b");
    P("== destroy\n"); b.DestroyWindow(); a.Show("a"); a.DestroyWindow(); on = 0; f.DestroyWindow(); theApp.m_pMainWnd = nullptr;
}
int main(int c, char** v) {
    Start(L"C1Test"); 
    const DWORD full = WS_CHILD | WS_VISIBLE | WS_OVERLAPPEDWINDOW;
#ifndef MODE
#define MODE 0
#endif
    Run(MODE, MODE == 3 ? WS_CHILD | WS_VISIBLE | WS_MAXIMIZE : full);
    End();
}
