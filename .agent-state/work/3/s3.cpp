#include "fx.h"
// full screen of an MDI frame, tabs area, the button of the tool bar, no active view, m_bSaveState
struct Bar : CMFCToolBar { void PostNcDestroy() override {} };
struct App2 : CWinAppEx { using CWinAppEx::m_bSaveState; };
struct View : CView { void OnDraw(CDC*) override {} };
struct Child : CMDIChildWndEx { BOOL view; Child(BOOL v) : view(v) {} BOOL OnCreateClient(LPCREATESTRUCT, CCreateContext*) override { if (!view) return TRUE; auto* v = new View; return v->Create(nullptr, nullptr, WS_CHILD | WS_VISIBLE, CRect(0, 0, 1, 1), this, AFX_IDW_PANE_FIRST); } };
struct Frame : CMDIFrameWndEx { void PostNcDestroy() override {} using CMDIFrameWndEx::GetDockingManager; using CMDIFrameWndEx::m_Impl; CMDIClientAreaWnd& Area() { return m_wndClientArea; }
  BOOL OnCommand(WPARAM w, LPARAM l) override { if (LOWORD(w) == 777) { P(" command 777\n"); ShowFullScreen(); return TRUE; } return CMDIFrameWndEx::OnCommand(w, l); }
  void Show(const char* t) { P("%s full %d tabs %d", t, IsFullScreen(), Area().GetMDITabs().IsWindowVisible()); R(" win", WB(m_hWnd)); CRect c; GetClientRect(c); R(" client", c); R(" area", PB(m_hWndMDIClient)); P(" minis %d\n", (int)GetDockingManager()->GetMiniFrames().GetCount()); } };
int main() {
    Start(L"S3Test"); ::RegDeleteTreeW(HKEY_CURRENT_USER, L"Software\\S3Test");
    for (int mode = 0; mode < 6; ++mode) {
        P("--- mode %d\n", mode); Frame f; Bar a; theApp.m_pMainWnd = &f; static_cast<App2&>(static_cast<CWinAppEx&>(theApp)).m_bSaveState = mode != 5;
        CMenu menu, win; menu.CreateMenu(); win.CreatePopupMenu(); win.AppendMenuW(0, 1, L"a"); menu.AppendMenuW(MF_POPUP, (UINT_PTR)win.Detach(), L"W");
        f.CreateEx(0, AfxRegisterWndClass(0), L"Frame", WS_OVERLAPPEDWINDOW, 50, 60, 600, 400, nullptr, menu.Detach()); f.EnableDocking(CBRS_ALIGN_ANY);
        a.CreateEx(&f, TBSTYLE_FLAT, WS_CHILD | WS_VISIBLE | CBRS_TOP | CBRS_GRIPPER, CRect(1, 1, 1, 1), 501); UINT ids[] = {100, 101, 102}; a.SetButtons(ids, 3); a.EnableDocking(CBRS_ALIGN_ANY); f.DockPane(&a);
        if (mode != 3) { f.EnableMDITabs(TRUE); }
        f.ShowWindow(SW_SHOW);
        if (mode != 2) for (int i = 0; i < 2; ++i) { auto* c = new Child(mode != 4); P(" open %d\n", OpenChild(*c, L"Doc", WS_CHILD | WS_VISIBLE | WS_OVERLAPPEDWINDOW, CRect(0, 0, 200, 100), f)); if (mode != 4) c->SetActiveView((CView*)c->GetDescendantWindow(AFX_IDW_PANE_FIRST, TRUE)); }
        f.RecalcLayout(); PumpAll(); f.Show("before"); f.EnableFullScreenMode(777); (f.m_Impl.*(&ImplPeek::m_FullScreenMgr)).EnableTabsArea(mode != 1);
        f.ShowFullScreen(); PumpAll(); f.Show("full");
        CMFCToolBar* bar = nullptr; for (POSITION p = f.GetDockingManager()->GetMiniFrames().GetHeadPosition(); p;) { auto* m = (CPaneFrameWnd*)f.GetDockingManager()->GetMiniFrames().GetNext(p); auto* b = (CBasePane*)m->GetPane(); if (b && b->GetDlgCtrlID() == 59392) bar = (CMFCToolBar*)b; }
        if (bar) { CRect r; bar->GetItemRect(0, r); LPARAM at = MAKELPARAM(r.CenterPoint().x, r.CenterPoint().y); CPoint s = r.CenterPoint(); bar->ClientToScreen(&s); ::SetCursorPos(s.x, s.y); HWND h = bar->m_hWnd; bar->SendMessage(WM_MOUSEMOVE, 0, at); ::SendMessageW(h, WM_LBUTTONDOWN, MK_LBUTTON, at); ::SendMessageW(h, WM_LBUTTONUP, 0, at); PumpAll(); P(" bar alive %d\n", ::IsWindow(h)); }
        else f.ShowFullScreen();
        PumpAll(); f.Show("after"); P(" a vis %d docked %d float %d\n", a.IsWindowVisible(), a.IsDocked(), a.IsFloating()); f.DestroyWindow();
    }
    End();
}
