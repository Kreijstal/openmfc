#include "fx.h"
#include "hook.h"
using PK = BOOL (*)(CFrameImpl*, int, BOOL*);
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
    P("%s\n", t); if (h) ::SetFocus(h);
    { struct X : CFrameImpl { using CFrameImpl::ProcessKeyboard; }; struct I : Frame { using CFrameWndEx::m_Impl; }; BOOL a = 7; BOOL r = ((g->*(&I::m_Impl)).*(&X::ProcessKeyboard))('A', &a); P(" ProcessKeyboard %d accel %d\n", r, a); } P(" focus ok %d\n", ::GetFocus() == h);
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
    CMFCToolBarEditBoxButton eb(300, 0, ES_AUTOHSCROLL, 80); CMFCToolBarComboBoxButton cb(301, 0, CBS_DROPDOWN, 80), cl(302, 0, CBS_DROPDOWNLIST, 80); cb.AddItem(L"x"); cl.AddItem(L"y"); b.InsertButton(eb); b.InsertButton(cb); b.InsertButton(cl); b.AdjustSizeImmediate(); f.RecalcLayout(); PumpAll();
    for (int i = 3; i < b.GetCount(); ++i) { auto* x = b.GetButton(i); P("button %d %s hwnd %d\n", i, x->GetRuntimeClass()->m_lpszClassName, x->GetHwnd() != 0); HWND h = x->GetHwnd(); if (auto* c = DYNAMIC_DOWNCAST(CMFCToolBarComboBoxButton, x)) { if (c->GetEditCtrl()) h = c->GetEditCtrl()->m_hWnd; } P("parent toolbar %d class %s\n", ::GetParent(h) == b.m_hWnd, CWnd::FromHandlePermanent(h) ? CWnd::FromHandlePermanent(h)->GetRuntimeClass()->m_lpszClassName : "-"); All("control", h); }
    b.DestroyWindow(); f.DestroyWindow(); End();
}
