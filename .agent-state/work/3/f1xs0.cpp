#define SKIN 0
#include "fx.h"
// calls and messages of an SDI frame
static int depth = 0, on = 1;
#define L(...) do { if (on) { P("%*s", depth * 2 + 1, ""); P(__VA_ARGS__); } } while (0)
struct D { D() { ++depth; } ~D() { --depth; } };
struct Skin : CMFCVisualManager { DECLARE_DYNCREATE(Skin) public: static BOOL own; BOOL IsOwnerDrawCaption() override { return own; }
    BOOL OnSetWindowRegion(CWnd* w, CSize s) override { L("skin region %dx%d\n", s.cx, s.cy); return FALSE; } BOOL OnNcPaint(CWnd*, const CObList& b, CRect r) override { L("skin ncpaint %d empty %d\n", (int)b.GetCount(), r.IsRectEmpty()); return TRUE; } BOOL OnNcActivate(CWnd*, BOOL a) override { L("skin ncactivate %d\n", a); return FALSE; } void OnActivateApp(CWnd*, BOOL a) override { L("skin app %d\n", a); } };
IMPLEMENT_DYNCREATE(Skin, CMFCVisualManager) BOOL Skin::own = FALSE;
const char* M(UINT m) { switch (m) { 
#define X(m) case m: return #m;
X(WM_SIZE) X(WM_MOVE) X(WM_SIZING) X(WM_WINDOWPOSCHANGED) X(WM_NCCALCSIZE) X(WM_SHOWWINDOW) X(WM_NCACTIVATE) X(WM_SETREDRAW) X(WM_CLOSE) X(WM_DESTROY) X(WM_STYLECHANGED) X(WM_SETTEXT) X(WM_SETICON) X(WM_SYSCOMMAND) X(WM_ACTIVATE) X(WM_CREATE) X(WM_EXITSIZEMOVE) X(WM_ACTIVATEAPP) X(WM_NCPAINT) } return nullptr; }
#undef X
struct View : CView { void OnDraw(CDC*) override {} void PostNcDestroy() override {} BOOL Make(CWnd* p) { return Create(nullptr, L"v", WS_CHILD | WS_VISIBLE, CRect(0, 0, 50, 50), p, AFX_IDW_PANE_FIRST); } };
struct Bar : CMFCToolBar { void PostNcDestroy() override {} };
struct Frame : CFrameWndEx {
    void PostNcDestroy() override {}
    using CFrameWndEx::m_Impl; using CFrameWndEx::m_bWasMaximized; using CFrameWndEx::m_bIsMinimized;
    void AdjustDockingLayout(HDWP h) override { L("AdjustDockingLayout %d\n", h != 0); D d; CFrameWndEx::AdjustDockingLayout(h); }
    void AdjustClientArea() override { L("AdjustClientArea\n"); D d; CFrameWndEx::AdjustClientArea(); }
    void RecalcLayout(BOOL b) override { L("RecalcLayout %d\n", b); D d; CFrameWndEx::RecalcLayout(b); }
    void ActivateFrame(int c) override { L("ActivateFrame %d\n", c); D d; CFrameWndEx::ActivateFrame(c); }
    void OnUpdateFrameTitle(BOOL b) override { L("Title %d\n", b); D d; CFrameWndEx::OnUpdateFrameTitle(b); }
    void OnUpdateFrameMenu(HMENU m) override { L("UpdateMenu %d\n", m != 0); CFrameWndEx::OnUpdateFrameMenu(m); }
    void DelayUpdateFrameMenu(HMENU m) override { L("DelayMenu %d\n", m != 0); CFrameWndEx::DelayUpdateFrameMenu(m); }
    BOOL NegotiateBorderSpace(UINT n, LPRECT r) override { L("Negotiate %u\n", n); D d; BOOL k = CFrameWndEx::NegotiateBorderSpace(n, r); return k; }
    BOOL OnShowPanes(BOOL b) override { L("ShowPanes %d\n", b); D d; BOOL r = CFrameWndEx::OnShowPanes(b); L("= %d\n", r); return r; }
    COleClientItem* GetInPlaceActiveItem() override { return CFrameWndEx::GetInPlaceActiveItem(); }
    LRESULT WindowProc(UINT m, WPARAM w, LPARAM l) override {
        const char* s = M(m); if (!s) return CFrameWndEx::WindowProc(m, w, l);
        if (m == WM_WINDOWPOSCHANGED) { auto* p = (WINDOWPOS*)l; L("%s %d,%d %dx%d flags %x\n", s, p->x, p->y, p->cx, p->cy, p->flags & 0xfff); } else if (m == WM_SIZE) L("%s %d %dx%d\n", s, (int)w, LOWORD(l), HIWORD(l)); else if (m != WM_NCPAINT) L("%s\n", s);
        D d; return CFrameWndEx::WindowProc(m, w, l); }
    void Show(const char* t) { P("%s: style %08x ex %08x zoom %d icon %d vis %d wasmax %d ismin %d", t, GetStyle(), GetExStyle(), IsZoomed(), IsIconic(), IsWindowVisible(), m_bWasMaximized, m_bIsMinimized); R("", WB(m_hWnd)); CRect c; GetClientRect(c); R("   client", c); R("   dock", GetDockingManager()->GetClientAreaBounds()); }
};
int main() {
    Start(L"F1Test");
#ifdef SKIN
    Skin::own = SKIN; CMFCVisualManager::SetDefaultManager(RUNTIME_CLASS(Skin));
#endif
    Frame f; theApp.m_pMainWnd = &f; Bar b; View v;
    P("== create\n"); f.Create(nullptr, L"Frame", WS_OVERLAPPEDWINDOW, CRect(50, 60, 650, 460)); f.Show("f"); v.Make(&f);
    P("== recalc\n"); f.RecalcLayout(TRUE); R("view", PB(v));
    P("== docking\n"); f.EnableDocking(CBRS_ALIGN_ANY); b.CreateEx(&f, TBSTYLE_FLAT, WS_CHILD | WS_VISIBLE | CBRS_TOP | CBRS_GRIPPER, CRect(1, 1, 1, 1), 501); UINT ids[] = {100, 101, 102}; b.SetButtons(ids, 3); b.EnableDocking(CBRS_ALIGN_ANY); P("== dock\n"); f.DockPane(&b); f.RecalcLayout(TRUE); R("view", PB(v)); R("bar", PB(b));
    P("== show\n"); f.ShowWindow(SW_SHOW); P("== pump\n"); PumpAll(); f.Show("f");
    P("== size\n"); f.SetWindowPos(nullptr, 0, 0, 500, 350, SWP_NOZORDER | SWP_NOMOVE); f.Show("f"); R("view", PB(v));
    P("== move\n"); f.SetWindowPos(nullptr, 100, 100, 0, 0, SWP_NOZORDER | SWP_NOSIZE); 
    P("== max\n"); f.ShowWindow(SW_MAXIMIZE); f.Show("f"); P("== restore\n"); f.ShowWindow(SW_RESTORE); f.Show("f");
    P("== min\n"); f.ShowWindow(SW_MINIMIZE); f.Show("f"); P("== restore\n"); f.ShowWindow(SW_RESTORE); f.Show("f");
    P("== sizing\n"); CRect r = WB(f); f.SendMessage(WM_SIZING, WMSZ_RIGHT, (LPARAM)(RECT*)r); r.OffsetRect(5, 5); f.SendMessage(WM_SIZING, WMSZ_RIGHT, (LPARAM)(RECT*)r); P("bigger\n"); r.right += 10; f.SendMessage(WM_SIZING, WMSZ_RIGHT, (LPARAM)(RECT*)r); P("exit\n"); f.SendMessage(WM_EXITSIZEMOVE);
    P("== activeitem\n"); f.ActiveItemRecalcLayout(); P("== adjust\n"); f.AdjustDockingLayout(nullptr);
    P("== hide\n"); f.ShowWindow(SW_HIDE); f.SetWindowPos(nullptr, 0, 0, 480, 330, SWP_NOZORDER | SWP_NOMOVE); f.ShowWindow(SW_SHOW); PumpAll();
    P("== panecheck %d\n", f.OnPaneCheck(501)); f.Show("f"); P("bar %d\n", b.IsWindowVisible()); P("== again %d\n", f.OnPaneCheck(501)); P("bar %d none %d\n", b.IsWindowVisible(), f.OnPaneCheck(9999));
    P("== panes\n"); f.OnShowPanes(FALSE); P("bar %d\n", b.IsWindowVisible()); f.OnShowPanes(FALSE); f.OnShowPanes(TRUE); P("bar %d\n", b.IsWindowVisible()); f.OnShowPanes(TRUE);
    P("== showpane\n"); f.ShowPane(&b, FALSE, FALSE, FALSE); P("bar %d\n", b.IsWindowVisible()); f.ShowPane(&b, TRUE, TRUE, FALSE); P("bar %d\n", b.IsWindowVisible()); f.ShowPane(&b, FALSE, FALSE, FALSE); f.ShowPane(&b, TRUE, FALSE, TRUE); P("bar %d\n", b.IsWindowVisible());
    P("== setmenu %d\n", (int)f.SendMessage(WM_MDISETMENU, 0, 0)); P("power %d %d %d\n", (int)f.SendMessage(WM_POWERBROADCAST, PBT_APMSUSPEND), (int)f.SendMessage(WM_POWERBROADCAST, PBT_APMRESUMESUSPEND), (int)f.SendMessage(WM_POWERBROADCAST, PBT_APMRESUMECRITICAL));
    P("== toolbar menu %d idle %d\n", (int)f.SendMessage(AFX_WM_TOOLBARMENU, 0, 0), (int)f.SendMessage(0x363)); P("== visual %d\n", (int)f.SendMessage(AFX_WM_CHANGEVISUALMANAGER)); P("== composition\n"); f.SendMessage(WM_DWMCOMPOSITIONCHANGED); P("== syscolor\n"); f.SendMessage(WM_SYSCOLORCHANGE);
    P("== postpreview %d %d\n", (int)f.SendMessage(AFX_WM_POSTSETPREVIEWFRAME, 1), (int)f.SendMessage(AFX_WM_POSTSETPREVIEWFRAME, 0)); f.Show("f");
    P("== preview\n"); CPrintPreviewState st; f.OnSetPreviewMode(TRUE, &st); f.Show("f"); P("pp %d frame %d\n", f.IsPrintPreview(), 0); R("view", PB(v)); P("== end preview\n"); f.OnSetPreviewMode(FALSE, &st); f.Show("f"); P("pp %d bar %d\n", f.IsPrintPreview(), b.IsWindowVisible());
    P("== text\n"); f.SetWindowText(L"New"); f.OnUpdateFrameTitle(TRUE);
    P("== destroy\n"); f.DestroyWindow(); End();
}
