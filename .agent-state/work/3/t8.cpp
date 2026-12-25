#include "tb.h"
struct Child : CMDIChildWndEx { void PostNcDestroy() override {} using CMDIChildWndEx::ActivateTopLevelFrame; using CMDIChildWndEx::m_bWasMaximized; using CMDIChildWndEx::m_bIsMinimized;
  LRESULT WindowProc(UINT m, WPARAM w, LPARAM l) override { if (m == WM_CLOSE) { P("close in send %d\n", ::InSendMessage()); return 0; } return CMDIChildWndEx::WindowProc(m, w, l); } };
struct Frame : CMDIFrameWndEx { void PostNcDestroy() override {} BOOL PreCreateWindow(CREATESTRUCT& c) override { return CMDIFrameWnd::PreCreateWindow(c); }
  LRESULT WindowProc(UINT m, WPARAM w, LPARAM l) override { if (m == WM_ACTIVATE || m == WM_SYSCOMMAND || m == AFX_WM_AFTER_TASKBAR_ACTIVATE || m == WM_SHOWWINDOW || m == WM_NCACTIVATE || m == WM_ACTIVATEAPP || m == WM_SIZE) P("  frame %x %d\n", m > 0xc000 ? 0xc000 : m, (int)w); return CMDIFrameWndEx::WindowProc(m, w, l); } };
int main() {
    Start(L"T8Test"); Frame f; theApp.m_pMainWnd = &f; CMenu bar, win; bar.CreateMenu(); win.CreatePopupMenu(); win.AppendMenuW(0, 1, L"a"); bar.AppendMenuW(MF_POPUP, (UINT_PTR)win.Detach(), L"W");
    f.CreateEx(0, AfxRegisterWndClass(0), L"Main", WS_OVERLAPPEDWINDOW, 0, 0, 800, 600, nullptr, bar.Detach()); f.ShowWindow(SW_SHOW); Child a, b; for (Child* c : {&a, &b}) c->Create(nullptr, L"D", WS_CHILD | WS_VISIBLE | WS_OVERLAPPEDWINDOW, CRect(10, 10, 200, 200), &f); PumpAll();
    P("== max/min child\n"); b.ShowWindow(SW_MAXIMIZE); P("%d %d\n", b.m_bWasMaximized, b.m_bIsMinimized); b.ShowWindow(SW_MINIMIZE); P("%d %d\n", b.m_bWasMaximized, b.m_bIsMinimized); b.ShowWindow(SW_RESTORE); P("%d %d\n", b.m_bWasMaximized, b.m_bIsMinimized); b.ShowWindow(SW_RESTORE);
    P("== minimize\n"); f.ShowWindow(SW_MINIMIZE); PumpAll(); P("== top\n"); a.ActivateTopLevelFrame(); P("after call iconic %d active a %d\n", f.IsIconic(), f.MDIGetActive() == &a); PumpAll(); P("after pump iconic %d fg %d\n", f.IsIconic(), ::GetForegroundWindow() == f.m_hWnd);
    CWnd other; other.CreateEx(0, AfxRegisterWndClass(0), L"other", WS_OVERLAPPEDWINDOW | WS_VISIBLE, 0, 0, 100, 100, nullptr, nullptr); ::SetForegroundWindow(other); PumpAll(); P("== top\n"); b.ActivateTopLevelFrame(); P("after call fg %d active %d\n", ::GetForegroundWindow() == f.m_hWnd, ::GetActiveWindow() == f.m_hWnd); PumpAll(); P("after pump fg %d active %d\n", ::GetForegroundWindow() == f.m_hWnd, ::GetActiveWindow() == f.m_hWnd);
    P("== direct after\n"); f.ShowWindow(SW_MINIMIZE); PumpAll(); P("post\n"); f.SendMessage(AFX_WM_AFTER_TASKBAR_ACTIVATE, 0, (LPARAM)a.m_hWnd); P("iconic %d\n", f.IsIconic()); f.SendMessage(AFX_WM_AFTER_TASKBAR_ACTIVATE, 1, (LPARAM)a.m_hWnd); P("iconic %d\n", f.IsIconic());
    P("== close\n"); a.OnPressTaskbarThmbnailCloseButton(); P("returned\n"); PumpAll();
    other.DestroyWindow(); f.DestroyWindow(); End(); }
