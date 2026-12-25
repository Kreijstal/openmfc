#include "fx.h"
struct Child : CMDIChildWndEx {
    void PostNcDestroy() override {}
    BOOL PreCreateWindow(CREATESTRUCT& c) override { P("  pre %08x/%x parent %d", c.style, c.dwExStyle, c.hwndParent == theApp.m_pMainWnd->GetSafeHwnd()); BOOL r = CMDIChildWndEx::PreCreateWindow(c); P(" -> %08x/%x params %d\n", c.style, c.dwExStyle, c.lpCreateParams != 0); return r; }
};
struct Frame : CMDIFrameWndEx { void PostNcDestroy() override {} BOOL PreCreateWindow(CREATESTRUCT& c) override { return CMDIFrameWnd::PreCreateWindow(c); } };
int main() {
    Start(L"C3Test");
    for (int mode : {0, 1, 2}) {
        P("#### mode %d\n", mode); Frame f; theApp.m_pMainWnd = &f; CMenu bar, win; bar.CreateMenu(); win.CreatePopupMenu(); win.AppendMenuW(0, 1, L"a"); bar.AppendMenuW(MF_POPUP, (UINT_PTR)win.Detach(), L"W");
        f.CreateEx(0, AfxRegisterWndClass(0), L"Main", WS_OVERLAPPEDWINDOW, 0, 0, 800, 600, nullptr, bar.Detach()); f.ShowWindow(SW_SHOW);
        CMDITabInfo info; info.m_bTabIcons = FALSE; if (mode == 1) f.EnableMDITabs(TRUE, FALSE); if (mode == 2) f.EnableMDITabbedGroups(TRUE, info);
        for (DWORD ex : {0xc40000ul, 0x080000ul}) { CMDIChildWndEx::m_dwExcludeStyle = ex; for (DWORD s : {WS_OVERLAPPEDWINDOW | WS_VISIBLE, (LONG)WS_OVERLAPPEDWINDOW, WS_VISIBLE | WS_SYSMENU | WS_CAPTION}) { Child a; a.Create(nullptr, L"Alpha", WS_CHILD | s, CRect(10, 10, 310, 250), &f); P("%x created %08x/%x\n", ex, a.GetStyle(), a.GetExStyle()); a.DestroyWindow();
          Child b; CREATESTRUCT cs{}; cs.style = WS_CHILD | s; cs.hwndParent = f.m_hWndMDIClient; b.PreCreateWindow(cs); cs.style = WS_CHILD | s; cs.hwndParent = f.m_hWnd; b.PreCreateWindow(cs); cs.hwndParent = 0; b.PreCreateWindow(cs); } }
        CMDIChildWndEx::m_dwExcludeStyle = 0xc40000; f.DestroyWindow(); theApp.m_pMainWnd = nullptr;
    }
    End();
}
