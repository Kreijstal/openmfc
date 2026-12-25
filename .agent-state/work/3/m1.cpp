#include "fx.h"
// a pane as document, close, icons, preview window, in all modes; child's PreTranslateMessage and minis
struct View : CView { void OnDraw(CDC*) override {} void PostNcDestroy() override {} BOOL Make(CWnd* p) { return Create(nullptr, L"v", WS_CHILD | WS_VISIBLE, CRect(0, 0, 50, 50), p, AFX_IDW_PANE_FIRST); } };
struct Pane : CDockablePane { void PostNcDestroy() override {} };
struct Child : CMDIChildWndEx { void PostNcDestroy() override {} using CMDIChildWndEx::m_pTabbedControlBar; using CMDIChildWndEx::m_bInOnCreate; int seen = -1;
   BOOL OnCreateClient(LPCREATESTRUCT, CCreateContext*) override { seen = m_bInOnCreate; P("  in create %d dock parent %d mdiframe %d border?\n", seen, GetDockingManager()->GetDockSiteFrameWnd() == this, GetMDIFrameWndEx() != 0); return TRUE; } };
struct MF : CMDIFrameWndEx { void PostNcDestroy() override {} BOOL PreCreateWindow(CREATESTRUCT& c) override { return CMDIFrameWnd::PreCreateWindow(c); } };
const char* K(CWnd* w) { return w ? w->GetRuntimeClass()->m_lpszClassName : "-"; }
int main() {
    Start(L"M1Test"); for (int mode : {0, 1, 2}) { P("### mode %d\n", mode);
    MF m; theApp.m_pMainWnd = &m; CMenu bar, win; bar.CreateMenu(); win.CreatePopupMenu(); win.AppendMenuW(0, 1, L"a"); bar.AppendMenuW(MF_POPUP, (UINT_PTR)win.Detach(), L"W"); m.CreateEx(0, AfxRegisterWndClass(0), L"Main", WS_OVERLAPPEDWINDOW, 0, 0, 800, 600, nullptr, bar.Detach()); m.EnableDocking(CBRS_ALIGN_ANY); m.ShowWindow(SW_SHOW);
    CMDITabInfo info; info.m_bTabIcons = FALSE; if (mode == 1) m.EnableMDITabs(TRUE, FALSE); if (mode == 2) m.EnableMDITabbedGroups(TRUE, info);
    Child c; OpenChild(c, L"Doc", WS_CHILD | WS_VISIBLE | WS_OVERLAPPEDWINDOW, CRect(10, 10, 410, 310), m); PumpAll();
    Pane p; p.Create(L"Pane", &m, CRect(0, 0, 80, 70), TRUE, 601, WS_CHILD | WS_VISIBLE | CBRS_LEFT | CBRS_FLOAT_MULTI); p.EnableDocking(CBRS_ALIGN_ANY); m.DockPane(&p); HICON ic = ::LoadIcon(nullptr, IDI_ERROR); p.SetIcon(ic, FALSE);
    P("preview %s\n", K(c.GetTaskbarPreviewWnd())); View v; v.Make(&c); P("preview %s\n", K(c.GetTaskbarPreviewWnd()));
    v.DestroyWindow();
    c.AddTabbedPane(&p); PumpAll(); P("tabbed %d pane %d parent %s text '%ls' icon pane %d preview %s name %d\n", c.IsTabbedPane(), c.GetTabbedPane() == &p, K(CWnd::FromHandlePermanent(::GetParent(p))), c.GetFrameText().GetString(), c.GetFrameIcon() == ic, K(c.GetTaskbarPreviewWnd()), c.GetDocumentName(nullptr) != 0); R("pane", PB(p)); CRect r; c.GetClientRect(r); R("client", r); P("id %d vis %d state %d\n", p.GetDlgCtrlID(), p.IsWindowVisible(), p.IsMDITabbed());
    c.SetWindowPos(nullptr, 0, 0, 300, 200, SWP_NOMOVE | SWP_NOZORDER); R("pane", PB(p)); c.GetClientRect(r); R("client", r); c.RecalcLayout(); R("pane", PB(p));
    p.SetWindowText(L"Renamed"); PumpAll(); P("text '%ls'\n", c.GetFrameText().GetString()); 
    P("close: "); c.SendMessage(WM_CLOSE); PumpAll(); P("child %d pane %d", ::IsWindow(c.GetSafeHwnd()), ::IsWindow(p.GetSafeHwnd())); if (p.GetSafeHwnd()) P(" vis %d parent %s tabbed %d", p.IsWindowVisible(), K(CWnd::FromHandlePermanent(::GetParent(p))), p.IsMDITabbed()); P("\n");
    if (c.GetSafeHwnd()) c.DestroyWindow(); 
    Child d; OpenChild(d, L"Doc2", WS_CHILD | WS_VISIBLE | WS_OVERLAPPEDWINDOW, CRect(10, 10, 410, 310), m); if (!p.GetSafeHwnd()) { p.Create(L"Pane", &m, CRect(0, 0, 80, 70), TRUE, 601, WS_CHILD | WS_VISIBLE | CBRS_LEFT | CBRS_FLOAT_MULTI); m.DockPane(&p); }
    d.AddTabbedPane(&p); P("again %d\n", d.IsTabbedPane()); p.DestroyWindow(); P("pane gone: tabbed %d\n", d.IsTabbedPane()); d.RecalcLayout(); d.DestroyWindow(); PumpAll(); m.DestroyWindow(); theApp.m_pMainWnd = nullptr; }
    End();
}
