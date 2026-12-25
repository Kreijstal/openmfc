#include "fx.h"
struct Peek2 : CFrameImpl { using CFrameImpl::m_listUserDefinedToolbars; };
struct Child : CMDIChildWndEx { void PostNcDestroy() override {} };
struct Frame : CFrameWndEx { void PostNcDestroy() override {} using CFrameWndEx::m_Impl; using CFrameWndEx::InitUserToolbars; CObList& Bars() { return m_Impl.*(&Peek2::m_listUserDefinedToolbars); }
  void Show(const char* t) { P("%s: n %d minis %d\n", t, (int)Bars().GetCount(), (int)GetDockingManager()->GetMiniFrames().GetCount()); for (POSITION p = Bars().GetHeadPosition(); p;) { auto* b = (CMFCToolBar*)Bars().GetNext(p); CString s; b->GetWindowText(s); P("  id %d '%ls' n %d float %d dock %d vis %d class %s found %d", b->GetDlgCtrlID(), s.GetString(), b->GetCount(), b->IsFloating(), b->IsDocked(), b->IsVisible(), b->GetRuntimeClass()->m_lpszClassName, GetPane(b->GetDlgCtrlID()) == b); R("", WB(*b)); } } };
LRESULT CALLBACK Box(int c, WPARAM w, LPARAM l) { if (c == HCBT_ACTIVATE) { wchar_t n[40]{}, x[300]{}; ::GetClassNameW((HWND)w, n, 40); if (!wcscmp(n, L"#32770")) { HWND s = ::GetDlgItem((HWND)w, 0xffff); ::GetWindowTextW(s, x, 300); P("  box '%ls'\n", x); ::PostMessageW((HWND)w, WM_COMMAND, IDOK, 0); } } return ::CallNextHookEx(0, c, w, l); }
int main() { ::SetWindowsHookExW(WH_CBT, Box, 0, ::GetCurrentThreadId());
    Start(L"U1Test"); ::RegDeleteTreeW(HKEY_CURRENT_USER, L"Software\\U1Test");
    { Frame f; theApp.m_pMainWnd = &f; f.Create(nullptr, L"F", WS_OVERLAPPEDWINDOW, CRect(50, 60, 650, 460)); f.EnableDocking(CBRS_ALIGN_ANY); f.ShowWindow(SW_SHOW); PumpAll();
      P("uninit %lld\n", (long long)f.SendMessage(AFX_WM_CREATETOOLBAR, 0, (LPARAM)L"none")); f.Show("uninit");
      f.InitUserToolbars(nullptr, 700, 702); LRESULT b[5]; for (int i = 0; i < 5; ++i) { b[i] = f.SendMessage(AFX_WM_CREATETOOLBAR, 0, (LPARAM)(i == 1 ? L"" : L"Mine")); P("create %d\n", b[i] != 0); } PumpAll(); f.Show("created");
      f.DockPane((CMFCToolBar*)b[0]); f.RecalcLayout(TRUE); f.Show("docked"); P("delete null %lld\n", 0LL); P("delete %lld\n", (long long)f.SendMessage(AFX_WM_DELETETOOLBAR, 0, b[1])); PumpAll(); f.Show("deleted"); CMFCToolBar other; other.Create(&f); P("delete other %lld win %d\n", (long long)f.SendMessage(AFX_WM_DELETETOOLBAR, 0, (LPARAM)&other), ::IsWindow(other.GetSafeHwnd())); if (other.GetSafeHwnd()) other.DestroyWindow();
      f.SendMessage(WM_CLOSE); if (f.GetSafeHwnd()) f.DestroyWindow(); }
    { Frame f; theApp.m_pMainWnd = &f; f.Create(nullptr, L"F", WS_OVERLAPPEDWINDOW, CRect(50, 60, 650, 460)); f.EnableDocking(CBRS_ALIGN_ANY); f.InitUserToolbars(nullptr, 700, 702); P("load %d\n", theApp.LoadState(&f)); f.ShowWindow(SW_SHOW); f.RecalcLayout(TRUE); PumpAll(); f.Show("loaded"); f.DestroyWindow(); }
    End();
}
