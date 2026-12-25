#include "tb.h"
struct Child : CMDIChildWndEx { void PostNcDestroy() override {} BOOL CanShowOnTaskBarTabs() override { P("can "); return can; } BOOL can = 1; };
struct Frame : CMDIFrameWndEx { void PostNcDestroy() override {} BOOL PreCreateWindow(CREATESTRUCT& c) override { return CMDIFrameWnd::PreCreateWindow(c); } };
int main() {
    Start(L"T7Test"); LogTaskbar();
    Frame f; theApp.m_pMainWnd = &f; CMenu bar, win; bar.CreateMenu(); win.CreatePopupMenu(); win.AppendMenuW(0, 1, L"a"); bar.AppendMenuW(MF_POPUP, (UINT_PTR)win.Detach(), L"W");
    f.CreateEx(0, AfxRegisterWndClass(0), L"Main", WS_OVERLAPPEDWINDOW, 0, 0, 800, 600, nullptr, bar.Detach()); f.ShowWindow(SW_SHOW); names[f] = "frame";
    DWORD st[] = {WS_CAPTION, WS_SYSMENU, WS_CAPTION | WS_SYSMENU, WS_THICKFRAME, WS_DLGFRAME, WS_BORDER, WS_MAXIMIZE, 0, WS_CAPTION | WS_SYSMENU | WS_MAXIMIZE, WS_MINIMIZE, WS_CAPTION | WS_MINIMIZEBOX | WS_MAXIMIZEBOX};
    Child none; P("no window %d\n", none.IsTaskbarTabsSupportEnabled());
    for (DWORD s : st) for (int v : {1, 0}) { Child c; quiet = true; c.Create(nullptr, L"D", WS_CHILD | (v ? WS_VISIBLE : 0) | s, CRect(10, 10, 200, 200), &f); PumpAll(); P("\n"); quiet = false; int r = c.IsTaskbarTabsSupportEnabled(); P("style %08lx -> %08lx vis %d: %d", s, c.GetStyle(), v, r); c.can = 0; P(" cannot %d\n", c.IsTaskbarTabsSupportEnabled()); quiet = true; c.DestroyWindow(); }
    quiet = false; theApp.EnableTaskbarInteraction(FALSE); { Child c; c.Create(nullptr, L"D", WS_CHILD | WS_VISIBLE, CRect(10, 10, 200, 200), &f); P("disabled %d\n", c.IsTaskbarTabsSupportEnabled()); c.DestroyWindow(); }
    f.DestroyWindow(); End();
}
