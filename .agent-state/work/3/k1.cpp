#include "fx.h"
#include "hook.h"
// PreTranslateMessage: keys and accelerators with the focus in different windows
static int depth = 0; 
struct Combo : CMFCToolBarComboBoxButton {};
struct Bar : CMFCToolBar { void PostNcDestroy() override {} BOOL PreTranslateMessage(MSG* m) override { return CMFCToolBar::PreTranslateMessage(m); } };
struct Edit : CEdit { void PostNcDestroy() override {} };
struct View : CWnd { void PostNcDestroy() override {} };
struct Pop : CMFCPopupMenu { int keys = 0; LRESULT WindowProc(UINT m, WPARAM w, LPARAM l) override { if (m == WM_KEYDOWN) P("   popup key %x\n", (int)w); if (m == WM_CLOSE) P("   popup close\n"); return CMFCPopupMenu::WindowProc(m, w, l); } };
struct Frame : CFrameWndEx {
    void PostNcDestroy() override {} HACCEL acc{}; 
    BOOL OnCommand(WPARAM w, LPARAM l) override { P("   command %u code %u\n", LOWORD(w), HIWORD(w)); return CFrameWndEx::OnCommand(w, l); }
    HACCEL GetDefaultAccelerator() override { return acc; }
    void OnContextHelp2() {}
    LRESULT WindowProc(UINT m, WPARAM w, LPARAM l) override { if (m == WM_SYSCOMMAND || m == WM_KEYDOWN || m == WM_SYSKEYDOWN || m == WM_HELP || m == WM_COMMANDHELP) P("   frame msg %x %x\n", m, (int)w); return CFrameWndEx::WindowProc(m, w, l); }
};
Frame* g; 
void Key(HWND h, UINT m, WPARAM w, LPARAM l = 1) { MSG x{}; x.hwnd = h; x.message = m; x.wParam = w; x.lParam = l; P("  msg %x %x\n", m, (int)w); BOOL r = g->PreTranslateMessage(&x); P("  = %d\n", r); PumpAll(); }
void All(const char* t, HWND h) {
    P("%s\n", t); if (h) ::SetFocus(h); P(" focus ok %d\n", ::GetFocus() == h);
    Key(h, WM_KEYDOWN, 'A'); Key(h, WM_KEYDOWN, VK_F5); Key(h, WM_KEYDOWN, VK_F1); Key(h, WM_KEYDOWN, VK_ESCAPE); Key(h, WM_KEYDOWN, VK_TAB); Key(h, WM_KEYDOWN, VK_DELETE); Key(h, WM_KEYUP, VK_F5); Key(h, WM_CHAR, 'a'); Key(h, WM_SYSKEYDOWN, 'Q', 0x20000001); Key(h, WM_SYSKEYDOWN, VK_F5, 0x20000001); Key(h, WM_SYSCHAR, 'q', 0x20000001);
}
int main() {
    Start(L"K1Test"); Frame f; g = &f; theApp.m_pMainWnd = &f; f.Create(nullptr, L"Frame", WS_OVERLAPPEDWINDOW, CRect(50, 60, 650, 460)); f.EnableDocking(CBRS_ALIGN_ANY);
    ACCEL ac[] = {{FVIRTKEY, 'A', 1001}, {FVIRTKEY, VK_F5, 1002}, {FVIRTKEY, VK_DELETE, 1003}, {FVIRTKEY | FALT, 'Q', 1004}, {FVIRTKEY, VK_F1, 1005}, {0, 'a', 1006}, {FVIRTKEY, VK_ESCAPE, 1007}}; f.acc = f.m_hAccelTable = ::CreateAcceleratorTable(ac, 7);
    View v; v.CreateEx(0, AfxRegisterWndClass(0), L"", WS_CHILD | WS_VISIBLE, 0, 0, 100, 100, f, (HMENU)AFX_IDW_PANE_FIRST);
    Bar b; b.CreateEx(&f, TBSTYLE_FLAT, WS_CHILD | WS_VISIBLE | CBRS_TOP | CBRS_GRIPPER, CRect(1, 1, 1, 1), 501); UINT ids[] = {100, 101, 102}; b.SetButtons(ids, 3); b.EnableDocking(CBRS_ALIGN_ANY); f.DockPane(&b);
    Edit e; e.Create(WS_CHILD | WS_VISIBLE, CRect(2, 2, 60, 20), &b, 77); Edit e2; e2.Create(WS_CHILD | WS_VISIBLE, CRect(2, 2, 60, 20), &v, 78); CEdit* e3 = new CEdit; e3->Create(WS_CHILD | WS_VISIBLE, CRect(2, 2, 60, 20), &f, 79);
    f.ShowWindow(SW_SHOW); f.SetForegroundWindow(); PumpAll();
    All("view", v); All("edit in view", e2); All("edit on toolbar", e); All("toolbar", b); All("frame", f);
    for (int k : {0, 1, 2}) { P("popup %d\n", k); HWND h = k == 0 ? v.m_hWnd : k == 1 ? e.m_hWnd : e2.m_hWnd; ::SetFocus(h); 
        for (WPARAM key : {(WPARAM)'A', (WPARAM)VK_F5, (WPARAM)VK_DOWN, (WPARAM)VK_F1, (WPARAM)VK_ESCAPE}) { CMenu m; m.CreatePopupMenu(); m.AppendMenuW(0, 200, L"One"); m.AppendMenuW(0, 201, L"&Two"); auto* p = new Pop; p->Create(&f, 100, 100, m.Detach()); ::SetFocus(h); Key(h, WM_KEYDOWN, key); P("  active %d\n", CMFCPopupMenu::GetSafeActivePopupMenu() != nullptr); if (CMFCPopupMenu::GetSafeActivePopupMenu()) CMFCPopupMenu::GetSafeActivePopupMenu()->SendMessage(WM_CLOSE); PumpAll(); } }
    P("mouse\n"); for (UINT m : {WM_LBUTTONDOWN, WM_LBUTTONUP, WM_RBUTTONDOWN, WM_RBUTTONUP, WM_MBUTTONDOWN, WM_MOUSEMOVE, WM_MOUSEWHEEL, WM_LBUTTONDBLCLK, WM_NCLBUTTONDOWN, WM_NCRBUTTONDOWN, WM_NCRBUTTONUP, WM_XBUTTONDOWN}) for (int where : {0, 1, 2}) {
        CMenu mm; mm.CreatePopupMenu(); mm.AppendMenuW(0, 200, L"One"); mm.AppendMenuW(0, 201, L"&Two"); auto* p = new Pop; p->Create(&f, 200, 200, mm.Detach()); PumpAll(); CRect r = WB(*p); HWND h = where == 1 ? p->m_hWnd : v.m_hWnd; POINT pt = where == 1 ? POINT(r.CenterPoint()) : POINT{r.left - 60, r.top - 60}; if (where == 2) h = b.m_hWnd, pt = WB(b).CenterPoint();
        POINT c = pt; if (m >= WM_MOUSEFIRST && m <= WM_MOUSELAST && m != WM_MOUSEWHEEL) ::ScreenToClient(h, &c); MSG x{}; x.hwnd = h; x.message = m; x.lParam = MAKELPARAM(c.x, c.y); x.pt = pt; P(" %x at %d", m, where); BOOL k = f.PreTranslateMessage(&x); P(" = %d open %d\n", k, CMFCPopupMenu::GetSafeActivePopupMenu() != nullptr); if (CMFCPopupMenu::GetSafeActivePopupMenu()) CMFCPopupMenu::GetSafeActivePopupMenu()->SendMessage(WM_CLOSE); PumpAll(); }
    P("no window\n"); MSG x{}; x.message = WM_USER; P("%d\n", f.PreTranslateMessage(&x)); x.message = WM_TIMER; P("%d\n", f.PreTranslateMessage(&x));
    b.DestroyWindow(); f.DestroyWindow(); End();
}
