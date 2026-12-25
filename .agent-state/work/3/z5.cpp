#include "fx.h"
#include <afxpriv.h>
// maximised documents and the buttons of the menu bar and the ribbon
inline UINT skip = 0; struct C : CMDIChildWndEx { LRESULT WindowProc(UINT m, WPARAM w, LPARAM l) override { if (m == skip) return Default(); return CMDIChildWndEx::WindowProc(m, w, l); } void PostNcDestroy() override {} };
struct RP : CMFCRibbonBar { using CMFCRibbonBar::m_nSystemButtonsNum; using CMFCRibbonBar::m_bMaximizeMode; };
struct F : CMDIFrameWndEx { void PostNcDestroy() override {} };
CMFCMenuBar* gb; HWND gf, gc, ga, gB; int last = -1; int dep = 0; bool lg = false;
const char* Nm(HWND h) { return h == gf ? "frame" : h == gc ? "client" : h == ga ? "a" : h == gB ? "b" : gb && h == gb->m_hWnd ? "menubar" : "?"; }
void Chk(const char* s, HWND h, UINT m) { if (!lg) return; int n = gb->GetSystemButtonsCount(); P("%*s%s %s %x%s\n", dep, "", s, Nm(h), m, n != last ? "  <<<< count changed" : ""); last = n; }
LRESULT CALLBACK H1(int c, WPARAM w, LPARAM l) { auto* x = (CWPSTRUCT*)l; Chk("+", x->hwnd, x->message); ++dep; return CallNextHookEx(0, c, w, l); }
LRESULT CALLBACK H2(int c, WPARAM w, LPARAM l) { auto* x = (CWPRETSTRUCT*)l; --dep; Chk("-", x->hwnd, x->message); return CallNextHookEx(0, c, w, l); }
int main() {
    Start(L"Z3Test");
    for (UINT s : {0u}) { int mode = 0; skip = s; P("skip %x ", s); bool ribbon = mode & 1; int tabs = mode / 2; P("ribbon %d tabs %d\n", ribbon, tabs);
        F f; CMFCRibbonBar r; CMFCMenuBar mb; theApp.m_pMainWnd = &f; CMenu bar, win; bar.CreateMenu(); win.CreatePopupMenu(); win.AppendMenuW(0, 1, L"a"); bar.AppendMenuW(MF_POPUP, (UINT_PTR)win.Detach(), L"W");
        f.CreateEx(0, AfxRegisterWndClass(0), L"Main", WS_OVERLAPPEDWINDOW, 0, 0, 800, 600, nullptr, bar.Detach()); f.EnableDocking(CBRS_ALIGN_ANY);
        CMDITabInfo info; if (tabs == 1) f.EnableMDITabs(TRUE); if (tabs == 2) f.EnableMDITabbedGroups(TRUE, info);
        if (ribbon) { r.Create(&f); r.AddCategory(L"A", 0, 0); } else { mb.Create(&f, AFX_DEFAULT_TOOLBAR_STYLE, AFX_IDW_MENUBAR); f.DockPane(&mb); mb.CreateFromMenu(f.GetMenu() ? f.GetMenu()->m_hMenu : ::CreateMenu(), TRUE); }
        f.ShowWindow(SW_SHOW); f.RecalcLayout(); PumpAll();
        auto show = [&](const char* s, C& a, C& b) { P(" %-14s zoom %d%d active %s", s, ::IsZoomed(a), ::IsZoomed(b), f.MDIGetActive() == &a ? "a" : f.MDIGetActive() == &b ? "b" : "-"); if (ribbon) { P(" n %d max %d", r.*(&RP::m_nSystemButtonsNum), r.*(&RP::m_bMaximizeMode)); } else { P(" n %d sys %d:", mb.GetCount(), mb.GetSystemButtonsCount()); P(" %d%d%d", mb.GetSystemButton(SC_CLOSE) != 0, mb.GetSystemButton(SC_RESTORE) != 0, mb.GetSystemButton(SC_MINIMIZE) != 0); } P("\n"); };
        C a, b; OpenChild(a, L"A", WS_CHILD | WS_VISIBLE | WS_OVERLAPPEDWINDOW, CRect(0, 0, 100, 100), f); OpenChild(b, L"B", WS_CHILD | WS_VISIBLE | WS_OVERLAPPEDWINDOW, CRect(0, 0, 100, 100), f); PumpAll(); show("open", a, b);
        gb = &mb; gf = f; gc = f.m_hWndMDIClient; ga = a; gB = b; SetWindowsHookExW(WH_CALLWNDPROC, H1, 0, GetCurrentThreadId()); SetWindowsHookExW(WH_CALLWNDPROCRET, H2, 0, GetCurrentThreadId()); last = 0; lg = true; b.ShowWindow(SW_MAXIMIZE); P("pump\n"); PumpAll(); lg = false; show("maximize", a, b); f.MDIActivate(&a); PumpAll(); show("activate a", a, b); a.ShowWindow(SW_RESTORE); PumpAll(); show("restore", a, b); a.SendMessage(WM_SYSCOMMAND, SC_MAXIMIZE); PumpAll(); show("sys maximize", a, b); f.MDIMaximize(&b); PumpAll(); show("mdi maximize", a, b);
        b.DestroyWindow(); PumpAll(); show("destroy b", a, b); a.ShowWindow(SW_MINIMIZE); PumpAll(); show("minimize", a, b); a.DestroyWindow(); PumpAll(); show("none", a, b); f.DestroyWindow(); }
    End();
}
