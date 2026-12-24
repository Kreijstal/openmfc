#include "dp.h"
class Q : public P { public: LRESULT OnClosing(WPARAM w, LPARAM l) { Log("press close notification wp %lld lp %s", (long long)w, l == (LPARAM)me ? "pane" : "?"); return veto; } static inline CWnd* me = nullptr; static inline int veto = 0; };
class F2 : public CFrameWndEx { public: using CFrameWndEx::m_dockManager;
    LRESULT WindowProc(UINT m, WPARAM w, LPARAM l) override { if (m == AFX_WM_ON_PRESS_CLOSE_BUTTON) { Log("frame: close button wp %lld lp %s", (long long)w, N((void*)l).c_str()); return Q::veto; } if (m == WM_CONTEXTMENU) Log("frame: contextmenu"); if (m == WM_COMMAND) Log("frame: command %llx", (long long)w); return CFrameWndEx::WindowProc(m, w, l); } };
static LRESULT Msg(P& a, const char* t, UINT m, WPARAM w, LPARAM l) { Log("* %s", t); LRESULT r = a.SendMessage(m, w, l); Log(" result %lld", (long long)r); a.Dump(t); CWnd* c = CWnd::GetCapture(); if (c) Log(" capture %s", W(c).c_str()); return r; }
int main() {
    F* f = (F*)Start(); f->DestroyWindow(); F2* f2 = new F2; f2->Create(nullptr, L"dp", WS_OVERLAPPEDWINDOW, CRect(50, 50, 850, 650)); names[f2] = "frame"; app.m_pMainWnd = f2; f = (F*)(CFrameWndEx*)f2;
    f->EnableDocking(CBRS_ALIGN_ANY); f->EnableAutoHidePanes(CBRS_ALIGN_ANY); f->ShowWindow(SW_SHOWNOACTIVATE); ::SetCursorPos(1000, 700); ++quiet;
    P a, b; names[&a] = "a"; names[&b] = "b"; a.Create(L"a", f, CSize(103, 97), TRUE, 200, WS_CHILD | WS_VISIBLE | CBRS_LEFT | CBRS_FLOAT_MULTI); b.Create(L"b", f, CSize(100, 90), TRUE, 201, WS_CHILD | WS_VISIBLE | CBRS_BOTTOM);
    for (P* p : {&a, &b}) { p->EnableDocking(CBRS_ALIGN_ANY); f->DockPane(p); } a.Dump(""); --quiet;
    CRect w; a.GetWindowRect(w); a.chat = 0;
    Q::veto = 1; a.OnPressCloseButton(); Q::veto = 0; a.OnPressCloseButton(); a.Dump("pressed"); a.Place("closed"); a.ShowPane(TRUE, FALSE, TRUE); a.Dump("");
    a.SetControlBarStyle(AFX_CBRS_FLOAT); a.OnPressCloseButton(); a.Place("not closable"); a.SetControlBarStyle(AFX_DEFAULT_DOCKING_PANE_STYLE); a.ShowPane(TRUE, FALSE, TRUE);
    Msg(a, "context", WM_CONTEXTMENU, (WPARAM)a.m_hWnd, MAKELPARAM(w.left + 20, w.top + 10)); Msg(a, "context client", WM_CONTEXTMENU, (WPARAM)a.m_hWnd, MAKELPARAM(w.left + 20, w.top + 60)); Msg(a, "context key", WM_CONTEXTMENU, (WPARAM)a.m_hWnd, -1); 
    Msg(a, "rbutton", WM_RBUTTONDOWN, 0, MAKELPARAM(20, 30)); Log("focus %s", W(CWnd::GetFocus()).c_str());
    Msg(a, "setfocus", WM_SETFOCUS, 0, 0); a.m_bActive = 0; a.SetFocus(); a.Dump("SetFocus"); Log("focus %s", W(CWnd::GetFocus()).c_str()); f->SetFocus(); a.Dump("lost");
    a.msgs = 0; Msg(a, "settext", WM_SETTEXT, 0, (LPARAM)L"new"); CString s; a.GetWindowText(s); Log("%ls", (LPCWSTR)s); 
    Msg(a, "settingchange", WM_SETTINGCHANGE, SPI_SETNONCLIENTMETRICS, 0); Msg(a, "settingchange2", WM_SETTINGCHANGE, SPI_SETWORKAREA, 0); Msg(a, "settingchange3", WM_SETTINGCHANGE, 0, (LPARAM)L"x");
    for (int mode : {DT_STANDARD, DT_IMMEDIATE, DT_SMART}) { a.SetDockingMode((AFX_DOCK_TYPE)mode); Log("- docking mode %d", mode);
        ::SetCursorPos(w.left + 20, w.top + 10);
        Msg(a, "ldown caption", WM_LBUTTONDOWN, MK_LBUTTON, MAKELPARAM(20, -10)); Msg(a, "lup", WM_LBUTTONUP, 0, MAKELPARAM(20, -10)); 
        Msg(a, "ldown client", WM_LBUTTONDOWN, MK_LBUTTON, MAKELPARAM(20, 30)); Msg(a, "lup", WM_LBUTTONUP, 0, MAKELPARAM(20, 30));
        Msg(a, "ldown close", WM_LBUTTONDOWN, MK_LBUTTON, MAKELPARAM(90, -10)); Msg(a, "cancel", WM_CANCELMODE, 0, 0);
        Msg(a, "ncldown", WM_NCLBUTTONDOWN, HTCAPTION, MAKELPARAM(w.left + 20, w.top + 10)); Msg(a, "cancel", WM_CANCELMODE, 0, 0);
        Msg(a, "ldown caption", WM_LBUTTONDOWN, MK_LBUTTON, MAKELPARAM(20, -10)); a.SendMessage(WM_MOUSEMOVE, MK_LBUTTON, MAKELPARAM(21, -10)); a.Dump("moved"); Msg(a, "cancel", WM_CANCELMODE, 0, 0); if (a.GetParentMiniFrame()) { a.DockToFrameWindow(CBRS_ALIGN_LEFT); a.Dump("dock back"); } }
    a.SetDockingMode(DT_STANDARD); a.SetControlBarStyle(0); Msg(a, "ldown no float", WM_LBUTTONDOWN, MK_LBUTTON, MAKELPARAM(20, -10)); Msg(a, "cancel", WM_CANCELMODE, 0, 0); a.SetControlBarStyle(AFX_DEFAULT_DOCKING_PANE_STYLE);
    ++quiet; a.FloatPane(CRect(200, 200, 400, 300)); a.Dump(""); --quiet; puts("-- floating"); Msg(a, "ldown floating", WM_LBUTTONDOWN, MK_LBUTTON, MAKELPARAM(20, 10)); Msg(a, "up", WM_LBUTTONUP, 0, MAKELPARAM(20, 10)); a.OnPressCloseButton(); a.Place("closed"); a.ShowPane(TRUE, FALSE, TRUE); Msg(a, "context", WM_CONTEXTMENU, (WPARAM)a.m_hWnd, MAKELPARAM(w.left + 20, w.top + 10));
    ++quiet; a.DockToFrameWindow(CBRS_ALIGN_LEFT); a.Dump(""); --quiet;
    puts("-- drag mode"); a.EnterDragMode(FALSE); a.Dump("enter"); Log("drag %d", a.IsDragMode()); a.SendMessage(WM_CANCELMODE); a.Dump("cancel"); a.EnterDragMode(TRUE); a.Dump("enter"); a.SendMessage(WM_CANCELMODE); a.Dump("cancel");
    puts("-- slide"); ++quiet; a.SetAutoHideMode(TRUE, CBRS_ALIGN_LEFT); PumpFor(300); --quiet; a.m_rectRestored = CRect(0, 0, 37, 41); a.m_nSlideStep = 9; a.Dump(""); a.Slide(TRUE); a.Dump("out"); while (a.m_nSlideTimer) { a.SendMessage(WM_TIMER, 0xEC02); a.Dump("tick"); a.Tail(""); } a.Slide(FALSE); a.Dump("in"); while (a.m_nSlideTimer) { a.SendMessage(WM_TIMER, 0xEC01); a.Dump("tick"); }
    a.Slide(TRUE); while (a.m_nSlideTimer) a.SendMessage(WM_TIMER, 0xEC02); a.Dump("out"); a.Slide(FALSE); a.SendMessage(WM_TIMER, 0xEC02); a.Dump("wrong timer"); while (a.m_nSlideTimer) a.SendMessage(WM_TIMER, 0xEC01); puts("autohide messages"); a.Dump(""); Msg(a, "ldown", WM_LBUTTONDOWN, MK_LBUTTON, MAKELPARAM(20, -10)); a.OnPressCloseButton(); a.Dump("close"); a.Place("x");
    puts("-- close"); P c, d; ++quiet; c.Create(L"c", f, CSize(103, 97), TRUE, 300, WS_CHILD | WS_VISIBLE | CBRS_LEFT | CBRS_FLOAT_MULTI); c.FloatPane(CRect(200, 200, 400, 300)); d.Create(L"d", f, CSize(103, 97), TRUE, 301, WS_CHILD | WS_VISIBLE | CBRS_LEFT); CDockablePane* tw = nullptr; b.EnableDocking(CBRS_ALIGN_ANY); d.AttachToTabWnd(&b, DM_SHOW, TRUE, &tw); --quiet; c.SendMessage(WM_CLOSE); Log("floating window %d", c.m_hWnd != nullptr); d.SendMessage(WM_CLOSE); Log("tabbed window %d", d.m_hWnd != nullptr); a.SendMessage(WM_CLOSE); Log("autohide window %d", a.m_hWnd != nullptr);
    Done();
}
