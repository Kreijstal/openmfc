#include "fx.h"
// full screen: what is hidden, the tool bar, restore, registry
struct Bar : CMFCToolBar { void PostNcDestroy() override {} };
struct Frame : CFrameWndEx {
    void PostNcDestroy() override {}
    using CFrameWndEx::m_Impl;
    void Children(const char* t) {
        P("%s full %d style %08x ex %08x zoom %d vis %d menu %d\n", t, IsFullScreen(), GetStyle(), GetExStyle(), IsZoomed(), IsWindowVisible(), ::GetMenu(m_hWnd) != 0);
        R(" frame", WB(m_hWnd)); CRect c; GetClientRect(c); R(" client", c);
        for (HWND h = ::GetTopWindow(m_hWnd); h; h = ::GetWindow(h, GW_HWNDNEXT)) { CWnd* w = CWnd::FromHandlePermanent(h); P("  %u %s vis %d", ::GetDlgCtrlID(h), w ? w->GetRuntimeClass()->m_lpszClassName : "-", ::IsWindowVisible(h)); R("", PB(h)); }
        for (POSITION p = GetDockingManager()->GetMiniFrames().GetHeadPosition(); p;) { auto* m = (CPaneFrameWnd*)GetDockingManager()->GetMiniFrames().GetNext(p); CString s; m->GetWindowText(s); auto* b = (CBasePane*)m->GetPane(); P("  mini %s '%ls' vis %d pane %s id %d", m->GetRuntimeClass()->m_lpszClassName, s.GetString(), m->IsWindowVisible(), b ? b->GetRuntimeClass()->m_lpszClassName : "-", b ? b->GetDlgCtrlID() : -1);
            if (b && b->IsKindOf(RUNTIME_CLASS(CMFCToolBar))) { auto* tb = (CMFCToolBar*)b; CString n; tb->GetWindowText(n); P(" '%ls' n %d", n.GetString(), tb->GetCount()); for (int i = 0; i < tb->GetCount(); ++i) P(" [%u '%ls' img %d txt %d style %x %s]", tb->GetButton(i)->m_nID, tb->GetButton(i)->m_strText.GetString(), tb->GetButton(i)->m_bImage, tb->GetButton(i)->m_bText, tb->GetButton(i)->m_nStyle, tb->GetButton(i)->GetRuntimeClass()->m_lpszClassName); P(" pstyle %x align %x", tb->GetPaneStyle(), tb->GetEnabledAlignment()); }
            R("", WB(*m)); }
    }
};
int main() {
    Start(L"S1Test"); ::RegDeleteTreeW(HKEY_CURRENT_USER, L"Software\\S1Test");
    for (int mode = 0; mode < 4; ++mode) {
        P("--- mode %d\n", mode);
        Frame f; Bar a, b; CMFCMenuBar mb; CDockablePane pane; 
        CMenu menu, sub; menu.CreateMenu(); sub.CreatePopupMenu(); sub.AppendMenuW(0, 100, L"x"); menu.AppendMenuW(MF_POPUP, (UINT_PTR)sub.Detach(), L"File");
        f.Create(nullptr, L"Frame", WS_OVERLAPPEDWINDOW, CRect(50, 60, 650, 460));
        if (mode & 1) f.SetMenu(&menu);
        menu.Detach();
        f.EnableDocking(CBRS_ALIGN_ANY);
        if (mode == 3) { mb.Create(&f, AFX_DEFAULT_TOOLBAR_STYLE, AFX_IDW_MENUBAR); f.AddPane(&mb); f.DockPane(&mb); }
        a.CreateEx(&f, TBSTYLE_FLAT, WS_CHILD | WS_VISIBLE | CBRS_TOP | CBRS_GRIPPER, CRect(1, 1, 1, 1), 501); b.CreateEx(&f, TBSTYLE_FLAT, WS_CHILD | CBRS_TOP | CBRS_GRIPPER, CRect(1, 1, 1, 1), 502);
        UINT ids[] = {100, 101, 102}; a.SetButtons(ids, 3); b.SetButtons(ids, 3);
        a.EnableDocking(CBRS_ALIGN_ANY); b.EnableDocking(CBRS_ALIGN_ANY); f.DockPane(&a); f.DockPane(&b);
        pane.Create(L"Pane", &f, CRect(0, 0, 150, 100), TRUE, 503, WS_CHILD | WS_VISIBLE | WS_CLIPCHILDREN | WS_CLIPSIBLINGS | CBRS_LEFT | CBRS_FLOAT_MULTI);
        pane.EnableDocking(CBRS_ALIGN_ANY); f.DockPane(&pane);
        if (mode == 2) f.ShowWindow(SW_MAXIMIZE); else f.ShowWindow(SW_SHOW);
        f.RecalcLayout(); PumpAll();
        f.Children("before");
        f.ShowFullScreen(); PumpAll(); f.Children("no id");
        f.EnableFullScreenMode(777); if (mode & 1) f.EnableFullScreenMainMenu(mode == 3);
        f.ShowFullScreen(); PumpAll(); f.Children("full");
        MINMAXINFO mm{}; f.SendMessage(WM_GETMINMAXINFO, 0, (LPARAM)&mm); P("mm %d,%d %d,%d %d,%d %d,%d\n", mm.ptMaxPosition.x, mm.ptMaxPosition.y, mm.ptMaxSize.x, mm.ptMaxSize.y, mm.ptMaxTrackSize.x, mm.ptMaxTrackSize.y, mm.ptMinTrackSize.x, mm.ptMinTrackSize.y);
        f.ShowPane(&b, TRUE, FALSE, FALSE); PumpAll(); f.Children("shown in full");
        f.ShowFullScreen(); PumpAll(); f.Children("after");
        CMFCPopupMenu::GetSafeActivePopupMenu();
        f.DestroyWindow();
    }
    End();
}
