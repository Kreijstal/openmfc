#include "fx.h"
#include <vector>
struct Bar : CMFCToolBar { void PostNcDestroy() override {} };
struct Dock : CDockingManager { static BOOL Full() { return m_bFullScreenMode; } };
struct Pk : CFullScreenImpl { using CFullScreenImpl::m_strRegSection; using CFullScreenImpl::m_rectFullScreenWindow; using CFullScreenImpl::m_rectFramePrev; using CFullScreenImpl::m_pwndFullScreenBar; using CFullScreenImpl::m_bShowMenu; };
struct Frame : CFrameWndEx { void PostNcDestroy() override {} using CFrameWndEx::m_Impl; CFullScreenImpl& Full() { return m_Impl.*(&ImplPeek::m_FullScreenMgr); }
  BOOL OnShowPanes(BOOL b) override { P(" onshowpanes %d\n", b); return CFrameWndEx::OnShowPanes(b); }
  LRESULT WindowProc(UINT m, WPARAM w, LPARAM l) override { if (m == WM_SETREDRAW) P(" redraw %d\n", (int)w); return CFrameWndEx::WindowProc(m, w, l); } };
void Tree(HKEY root, const std::wstring& p, int d) { HKEY k; if (::RegOpenKeyExW(root, p.c_str(), 0, KEY_READ, &k)) return; wchar_t n[256]; for (DWORD i = 0;; ++i) { DWORD c = 256; if (::RegEnumKeyExW(k, i, n, &c, 0, 0, 0, 0)) break; P("%*s%ls\n", d * 2, "", n); Tree(root, p + L"\\" + n, d + 1); } ::RegCloseKey(k); }
int main() {
    Start(L"S2Test"); ::RegDeleteTreeW(HKEY_CURRENT_USER, L"Software\\S2Test"); Frame f; Bar a, a2; CMFCMenuBar mb; CMFCStatusBar st; CDockablePane p, q, h; theApp.m_pMainWnd = &f; f.Create(nullptr, L"Frame", WS_OVERLAPPEDWINDOW, CRect(50, 60, 650, 460)); f.EnableDocking(CBRS_ALIGN_ANY); f.EnableAutoHidePanes(CBRS_ALIGN_ANY);
    CMenu menu; menu.CreateMenu(); menu.AppendMenuW(MF_STRING, 7, L"File"); f.SetMenu(&menu); menu.Detach(); mb.Create(&f, AFX_DEFAULT_TOOLBAR_STYLE, AFX_IDW_MENUBAR); mb.EnableDocking(CBRS_ALIGN_ANY); f.DockPane(&mb); UINT ind[] = {0}; st.Create(&f); st.SetIndicators(ind, 1);
    UINT ids[] = {100, 101, 102}; a.CreateEx(&f, TBSTYLE_FLAT, WS_CHILD | WS_VISIBLE | CBRS_TOP | CBRS_GRIPPER, CRect(1, 1, 1, 1), 501); a.SetButtons(ids, 3); a.EnableDocking(CBRS_ALIGN_ANY); f.DockPane(&a);
    int id = 601; for (auto* x : {&p, &q, &h}) { x->Create(L"P", &f, CRect(0, 0, 80, 70), TRUE, id++, WS_CHILD | WS_VISIBLE | CBRS_LEFT | CBRS_FLOAT_MULTI); x->EnableDocking(CBRS_ALIGN_ANY); f.DockPane(x); }
    q.FloatPane(CRect(500, 500, 650, 620)); h.SetAutoHideMode(TRUE, CBRS_ALIGN_LEFT); f.ShowWindow(SW_SHOW); f.RecalcLayout(); PumpAll();
    auto show = [&](const char* t) { P("%s full %d static %d menu %d status %d bar %d p %d q %d h %d autohide %d float %d%d%d docked %d%d minis %d reg '%ls' redraw\n", t, f.IsFullScreen(), Dock::Full(), mb.IsWindowVisible(), st.IsWindowVisible(), a.IsWindowVisible(), p.IsWindowVisible(), q.IsWindowVisible(), h.IsWindowVisible(), h.IsAutoHideMode(), p.IsFloating(), q.IsFloating(), a.IsFloating(), p.IsDocked(), a.IsDocked(), (int)f.GetDockingManager()->GetMiniFrames().GetCount(), (f.Full().*(&Pk::m_strRegSection)).GetString());
        R(" win", WB(f)); R(" fs", f.Full().*(&Pk::m_rectFullScreenWindow)); R(" prev", f.Full().*(&Pk::m_rectFramePrev)); R(" menu", PB(mb)); R(" status", PB(st)); R(" a", PB(a)); R(" p", PB(p)); R(" area", f.GetDockingManager()->GetClientAreaBounds()); if (auto* b = f.Full().*(&Pk::m_pwndFullScreenBar)) P(" own bar created %08x ctrl %x style %x wnd %x locked %d\n", b->GetStyle(), b->GetControlBarStyle(), b->GetPaneStyle(), b->GetExStyle(), b->IsLocked()); };
    show("before"); f.EnableFullScreenMode(777); f.ShowFullScreen(); PumpAll(); show("full"); Tree(HKEY_CURRENT_USER, L"Software\\S2Test", 1); f.ShowFullScreen(); PumpAll(); show("after"); Tree(HKEY_CURRENT_USER, L"Software\\S2Test", 1);
    P("no menu\n"); f.EnableFullScreenMainMenu(FALSE); f.ShowFullScreen(); PumpAll(); show("full"); P("close while full\n"); f.SendMessage(WM_CLOSE); P("window %d\n", ::IsWindow(f.GetSafeHwnd())); if (f.GetSafeHwnd()) f.DestroyWindow(); End();
}
