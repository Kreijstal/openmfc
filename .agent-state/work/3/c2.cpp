#include "fx.h"
// PreCreateWindow, show maximised in groups, text, icon, name, min/max, background
struct Child : CMDIChildWndEx {
    void PostNcDestroy() override {}
    using CMDIChildWndEx::PreCreateWindow; using CMDIChildWndEx::m_nWindow; using CMDIChildWndEx::m_strTitle; using CMDIChildWndEx::OnEraseBkgnd; using CMDIChildWndEx::OnGetMinMaxInfo; using CMDIChildWndEx::OnIdleUpdateCmdUI; using CMDIChildWndEx::m_bToBeDestroyed; using CMDIChildWndEx::m_pTabbedControlBar; using CMDIChildWndEx::m_rectOriginal;
    void Show(const char* t) { P("%s: style %08x ex %08x zoom %d icon %d vis %d", t, GetStyle(), GetExStyle(), IsZoomed(), IsIconic(), IsWindowVisible()); R("", PB(m_hWnd)); CRect c; GetClientRect(c); R("   client", c); R("  orig", m_rectOriginal); }
};
struct Frame : CMDIFrameWndEx { void PostNcDestroy() override {} BOOL PreCreateWindow(CREATESTRUCT& c) override { return CMDIFrameWnd::PreCreateWindow(c); } };
int main() {
    Start(L"C2Test"); P("exclude %08x float %d\n", CMDIChildWndEx::m_dwExcludeStyle, CMDIChildWndEx::m_bEnableFloatingBars);
    for (int mode : {0, 1, 2}) {
        P("#### mode %d\n", mode); Frame f; theApp.m_pMainWnd = &f; CMenu bar, win; bar.CreateMenu(); win.CreatePopupMenu(); win.AppendMenuW(0, 1, L"a"); bar.AppendMenuW(MF_POPUP, (UINT_PTR)win.Detach(), L"W");
        f.CreateEx(0, AfxRegisterWndClass(0), L"Main", WS_OVERLAPPEDWINDOW, 0, 0, 800, 600, nullptr, bar.Detach()); f.ShowWindow(SW_SHOW);
        CMDITabInfo info; info.m_bTabIcons = FALSE; if (mode == 1) f.EnableMDITabs(TRUE, FALSE); if (mode == 2) f.EnableMDITabbedGroups(TRUE, info);
        DWORD st[] = {WS_OVERLAPPEDWINDOW, WS_OVERLAPPEDWINDOW | FWS_ADDTOTITLE, WS_CAPTION, WS_SYSMENU | WS_THICKFRAME, 0, WS_MAXIMIZE, WS_OVERLAPPEDWINDOW | WS_MAXIMIZE, WS_MINIMIZE | WS_OVERLAPPEDWINDOW, WS_VISIBLE};
        for (HWND parent : {(HWND)0, f.m_hWnd, f.m_hWndMDIClient}) for (DWORD s : st) for (DWORD ex : {0ul, (DWORD)WS_EX_CLIENTEDGE}) { Child c; CREATESTRUCT cs{}; cs.style = WS_CHILD | s; cs.dwExStyle = ex; cs.hwndParent = parent; cs.x = 1; cs.y = 2; cs.cx = 3; cs.cy = 4; BOOL r = c.PreCreateWindow(cs); P("pre p%d %08x/%x -> %d %08x/%x cls %d %d,%d,%d,%d\n", parent == f.m_hWnd ? 1 : parent ? 2 : 0, s, ex, r, cs.style, cs.dwExStyle, cs.lpszClass != 0, cs.x, cs.y, cs.cx, cs.cy); if (parent != f.m_hWnd) if (ex == 0 && s == st[4]) break; }
        for (DWORD s : {(DWORD)WS_OVERLAPPEDWINDOW, (DWORD)0, (DWORD)WS_MAXIMIZE, (DWORD)(WS_OVERLAPPEDWINDOW | WS_MAXIMIZE), (DWORD)(WS_CAPTION | WS_THICKFRAME)}) for (int cmd : {-2, SW_SHOWMAXIMIZED, SW_SHOWNORMAL, SW_SHOWMINIMIZED}) {
            Child a; a.Create(nullptr, L"Alpha", WS_CHILD | (cmd == -2 ? WS_VISIBLE : 0) | s, CRect(10, 10, 310, 250), &f); P("-- style %08x cmd %d\n", s, cmd); if (cmd != -2) a.ShowWindow(cmd); a.Show("shown"); PumpAll(); a.Show("pumped"); a.ShowWindow(SW_SHOWMAXIMIZED); PumpAll(); a.Show("max"); a.ShowWindow(SW_RESTORE); PumpAll(); a.Show("rest"); f.MDIMaximize(&a); PumpAll(); a.Show("mdimax"); a.DestroyWindow(); PumpAll(); }
        Child a; a.Create(nullptr, L"Alpha", WS_CHILD | WS_VISIBLE | WS_OVERLAPPEDWINDOW | FWS_ADDTOTITLE, CRect(10, 10, 310, 250), &f); PumpAll();
        P("text '%ls' icon %d name %d canmdi %d tabbed %d\n", a.GetFrameText().GetString(), a.GetFrameIcon() != 0, a.GetDocumentName(nullptr) != 0, a.CanShowOnMDITabs(), a.IsTabbedMDIChild());
        a.m_nWindow = 3; a.m_strTitle = L"T"; P("text '%ls'\n", a.GetFrameText().GetString()); a.SetWindowText(L"");  P("text '%ls'\n", a.GetFrameText().GetString());
        HICON small_ = ::LoadIcon(nullptr, IDI_ERROR), big = ::LoadIcon(nullptr, IDI_QUESTION);
        ::SetClassLongPtr(a, GCLP_HICONSM, 0); ::SetClassLongPtr(a, GCLP_HICON, 0); P("cls0 icon %d\n", a.GetFrameIcon() != 0); ::SetClassLongPtr(a, GCLP_HICON, (LONG_PTR)big); P("cls big %d\n", a.GetFrameIcon() == big); ::SetClassLongPtr(a, GCLP_HICONSM, (LONG_PTR)small_); P("cls small %d\n", a.GetFrameIcon() == small_);
        a.SetIcon(big, TRUE); P("big %d small %d\n", a.GetFrameIcon() == big, a.GetFrameIcon() == small_); ::SetClassLongPtr(a, GCLP_HICONSM, 0); ::SetClassLongPtr(a, GCLP_HICON, 0); P("big only %d %d\n", a.GetFrameIcon() == big, a.GetFrameIcon() == small_); a.SetIcon(small_, FALSE); P("small %d\n", a.GetFrameIcon() == small_); a.SetIcon(nullptr, TRUE); a.SetIcon(nullptr, FALSE); P("none %d\n", a.GetFrameIcon() != 0);
        for (DWORD s : {(DWORD)WS_VISIBLE, (DWORD)0}) { a.ModifyStyle(WS_VISIBLE, s); a.m_bToBeDestroyed = 0; P("can vis %d: %d", s != 0, a.CanShowOnMDITabs()); a.m_bToBeDestroyed = 1; P(" destroyed %d", a.CanShowOnMDITabs()); a.m_bToBeDestroyed = 0; P("\n"); } a.ModifyStyle(0, WS_VISIBLE);
        MINMAXINFO m{}; m.ptMaxPosition = {1, 2}; m.ptMaxSize = {3, 4}; m.ptMinTrackSize = {5, 6}; m.ptMaxTrackSize = {7, 8}; a.SendMessage(WM_GETMINMAXINFO, 0, (LPARAM)&m); P("mm %d,%d %d,%d %d,%d %d,%d\n", m.ptMaxPosition.x, m.ptMaxPosition.y, m.ptMaxSize.x, m.ptMaxSize.y, m.ptMinTrackSize.x, m.ptMinTrackSize.y, m.ptMaxTrackSize.x, m.ptMaxTrackSize.y);
        CClientDC dc(&a); dc.SetPixel(20, 20, 0x112233); P("erase %d", a.OnEraseBkgnd(&dc)); P(" pixel kept %d\n", dc.GetPixel(20, 20) == 0x112233); dc.SetPixel(20, 20, 0x112233); P("msg erase %d kept %d\n", (int)a.SendMessage(WM_ERASEBKGND, (WPARAM)dc.m_hDC), dc.GetPixel(20, 20) == 0x112233);
        P("idle %d\n", (int)a.SendMessage(0x363, 0, 0)); a.DestroyWindow(); f.DestroyWindow(); theApp.m_pMainWnd = nullptr;
    }
    End();
}
