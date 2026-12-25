#include "fx.h"
// full screen of an SDI frame: the button of the tool bar, saving switched off, no CWinAppEx registry use
struct Bar : CMFCToolBar { void PostNcDestroy() override {} };
struct App2 : CWinAppEx { using CWinAppEx::m_bSaveState; };
struct Frame : CFrameWndEx { void PostNcDestroy() override {}
  void On777() { P(" command 777\n"); ShowFullScreen(); }
  void Show(const char* t) { P("%s full %d", t, IsFullScreen()); R(" win", WB(m_hWnd)); CRect c; GetClientRect(c); R(" client", c); P(" minis %d\n", (int)GetDockingManager()->GetMiniFrames().GetCount()); } DECLARE_MESSAGE_MAP() };
BEGIN_MESSAGE_MAP(Frame, CFrameWndEx) ON_COMMAND(777, &Frame::On777) END_MESSAGE_MAP()
int main() {
    Start(L"S4Test"); ::RegDeleteTreeW(HKEY_CURRENT_USER, L"Software\\S4Test");
    for (int mode = 0; mode < 3; ++mode) {
        P("--- mode %d\n", mode); Frame f; Bar a; CDockablePane p; theApp.m_pMainWnd = &f; static_cast<App2&>(static_cast<CWinAppEx&>(theApp)).m_bSaveState = mode != 1;
        f.Create(nullptr, L"Frame", WS_OVERLAPPEDWINDOW, CRect(50, 60, 650, 460)); f.EnableDocking(CBRS_ALIGN_ANY);
        a.CreateEx(&f, TBSTYLE_FLAT, WS_CHILD | WS_VISIBLE | CBRS_TOP | CBRS_GRIPPER, CRect(1, 1, 1, 1), 501); UINT ids[] = {100, 101, 102}; a.SetButtons(ids, 3); a.EnableDocking(CBRS_ALIGN_ANY); f.DockPane(&a);
        p.Create(L"P", &f, CRect(0, 0, 80, 70), TRUE, 601, WS_CHILD | WS_VISIBLE | CBRS_LEFT | CBRS_FLOAT_MULTI); p.EnableDocking(CBRS_ALIGN_ANY); f.DockPane(&p);
        f.ShowWindow(SW_SHOW); f.RecalcLayout(); PumpAll(); f.Show("before"); f.EnableFullScreenMode(777); f.ShowFullScreen(); PumpAll(); f.Show("full");
        CMFCToolBar* bar = nullptr; for (POSITION q = f.GetDockingManager()->GetMiniFrames().GetHeadPosition(); q;) { auto* m = (CPaneFrameWnd*)f.GetDockingManager()->GetMiniFrames().GetNext(q); auto* b = (CBasePane*)m->GetPane(); if (b && b->GetDlgCtrlID() == 59392) bar = (CMFCToolBar*)b; }
        P(" bar %d focus %d active %d\n", bar != nullptr, ::GetFocus() == f.m_hWnd, ::GetActiveWindow() == f.m_hWnd);
        if (bar) { bar->OnUpdateCmdUI(&f, TRUE); CRect r; bar->GetItemRect(0, r); LPARAM at = MAKELPARAM(r.CenterPoint().x, r.CenterPoint().y); CPoint s = r.CenterPoint(); bar->ClientToScreen(&s); ::SetCursorPos(s.x, s.y); HWND h = bar->m_hWnd; bar->SendMessage(WM_MOUSEMOVE, 0, at); ::SendMessageW(h, WM_LBUTTONDOWN, MK_LBUTTON, at); ::SendMessageW(h, WM_LBUTTONUP, 0, at); PumpAll(); P(" bar alive %d\n", ::IsWindow(h)); }
        f.Show("after"); P(" a vis %d docked %d float %d p vis %d docked %d\n", a.IsWindowVisible(), a.IsDocked(), a.IsFloating(), p.IsWindowVisible(), p.IsDocked()); R(" p", PB(p));
        if (mode == 2) { f.ShowFullScreen(); PumpAll(); f.Show("again"); f.ShowFullScreen(); f.ShowFullScreen(); f.ShowFullScreen(); PumpAll(); f.Show("thrice"); }
        f.DestroyWindow();
    }
    End();
}
