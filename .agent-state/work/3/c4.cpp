#include "fx.h"
struct Child : CMDIChildWndEx { void PostNcDestroy() override {} using CMDIChildWndEx::PreCreateWindow; BOOL Base(CREATESTRUCT& c) { return CMDIChildWnd::PreCreateWindow(c); } using CMDIChildWndEx::m_pMDIFrame; };
struct Frame : CMDIFrameWndEx { void PostNcDestroy() override {} BOOL PreCreateWindow(CREATESTRUCT& c) override { return CMDIFrameWnd::PreCreateWindow(c); } };
int main() {
    Start(L"C4Test"); int n = 0;
    for (int mode : {0, 1, 2}) {
        Frame f; theApp.m_pMainWnd = &f; CMenu bar, win; bar.CreateMenu(); win.CreatePopupMenu(); win.AppendMenuW(0, 1, L"a"); bar.AppendMenuW(MF_POPUP, (UINT_PTR)win.Detach(), L"W");
        f.CreateEx(0, AfxRegisterWndClass(0), L"Main", WS_OVERLAPPEDWINDOW, 0, 0, 800, 600, nullptr, bar.Detach()); f.ShowWindow(SW_SHOW);
        CMDITabInfo info; info.m_bTabIcons = FALSE; if (mode == 1) f.EnableMDITabs(TRUE, FALSE); if (mode == 2) f.EnableMDITabbedGroups(TRUE, info);
        Child a, b, c; a.Create(nullptr, L"Alpha", WS_CHILD | WS_VISIBLE | WS_OVERLAPPEDWINDOW, CRect(10, 10, 310, 250), &f); PumpAll(); c.m_pMDIFrame = &f;
        P("mode %d\n", mode); srand(3);
        for (int i = 0; i < 3000; ++i) for (Child* k : {&a, &b, &c}) { CREATESTRUCT s{}; s.style = (rand() << 17) ^ (rand() << 8) ^ rand(); s.dwExStyle = (rand() << 8) ^ rand(); int p = rand() % 4; s.hwndParent = p == 0 ? f.m_hWnd : p == 1 ? f.m_hWndMDIClient : p == 2 ? a.m_hWnd : 0; s.cx = rand() % 3 ? 100 : CW_USEDEFAULT; s.lpszName = rand() % 2 ? L"x" : nullptr; s.lpszClass = rand() % 2 ? L"x" : nullptr;
            CREATESTRUCT t = s, u = s; BOOL r1 = k->PreCreateWindow(t), r2 = k->Base(u); bool cls = (t.lpszClass != nullptr) == (u.lpszClass != nullptr); u.lpszClass = t.lpszClass; if (r1 != r2 || !cls || memcmp(&t, &u, sizeof t)) if (n++ < 30) P("child %d parent %d in %08x/%x ex %d %08x/%x base %d %08x/%x\n", (int)(k == &a ? 0 : k == &b ? 1 : 2), p, s.style, s.dwExStyle, r1, t.style, t.dwExStyle, r2, u.style, u.dwExStyle); }
        P("differences %d\n", n); a.DestroyWindow(); f.DestroyWindow(); theApp.m_pMainWnd = nullptr;
    }
    End();
}
