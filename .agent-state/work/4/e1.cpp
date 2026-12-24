#include "mdi.h"
void Tabs(Frame& f) { AreaX* a = AreaOf(f); auto one = [&](CMFCTabCtrl* t) { std::string s; for (int i = 0; i < t->GetTabsNum(); ++i) { s += i == t->GetActiveTab() ? " *" : " "; s += N(t->GetTabWnd(i)); } L("  = tabs%s", s.c_str()); }; if (a->m_bTabIsEnabled) one(&a->m_wndTab); for (POSITION p = a->m_lstTabbedGroups.GetHeadPosition(); p;) one((CMFCTabCtrl*)a->m_lstTabbedGroups.GetNext(p)); }
void Run(int mode, BOOL noredraw) {
    L("######## mode %d disable %d", mode, noredraw); CMDIFrameWndEx::m_bDisableSetRedraw = noredraw;
    Frame f; f.Open(); Watch(f.m_hWndMDIClient, "client"); g_msgs = g_log = true;
    L("# enable"); CMDITabInfo i; if (mode) f.EnableMDITabbedGroups(TRUE, i); else f.EnableMDITabs(TRUE, FALSE); Pump();
    Child* a = new Child("A"); L("# open A"); a->Open(f); Tabs(f); Pump(); Tabs(f);
    L("# A update title"); a->OnUpdateFrameTitle(TRUE); Tabs(f); L("# A UpdateFrameTitle FALSE"); a->OnUpdateFrameTitle(FALSE); Tabs(f);
    Child* b = new Child("B"); L("# open B"); b->Open(f); Tabs(f); Pump(); Tabs(f);
    L("# B text"); b->SetWindowText(L"bb"); Tabs(f);
    Child* c = new Child("C"); L("# open hidden C"); c->Open(f, 0, WS_CHILD | WS_OVERLAPPEDWINDOW); Tabs(f); Pump(); L("# C activateframe"); c->ActivateFrame(); Tabs(f); Pump(); Tabs(f);
    L("# UpdateTabs"); AreaOf(f)->UpdateTabs(FALSE); Tabs(f);
    L("# hide A"); a->ShowWindow(SW_HIDE); Tabs(f); AreaOf(f)->UpdateTabs(FALSE); Tabs(f);
    L("# show A"); a->ShowWindow(SW_SHOW); Tabs(f); AreaOf(f)->UpdateTabs(FALSE); Tabs(f);
    L("# MDIActivate A"); f.MDIActivate(a); Tabs(f);
    L("# MDINEXT msg next"); f.SendMessage(WM_NULL); ::SendMessage(f.m_hWndMDIClient, WM_MDINEXT, 0, 0); Tabs(f);
    L("# MDINEXT msg prev"); ::SendMessage(f.m_hWndMDIClient, WM_MDINEXT, 0, 1); Tabs(f);
    L("# MDINEXT msg from C"); ::SendMessage(f.m_hWndMDIClient, WM_MDINEXT, (WPARAM)c->m_hWnd, 0); Tabs(f);
    L("# SetActiveTab A"); AreaOf(f)->SetActiveTab(a->m_hWnd); Tabs(f); L("active %s", N(f.MDIGetActive()));
    L("# SetActiveTab null"); AreaOf(f)->SetActiveTab(0); Tabs(f);
    L("# tab ctrl SetActiveTab 1"); (mode ? G(f, 0) : &AreaOf(f)->m_wndTab)->SetActiveTab(1); Tabs(f); L("active %s", N(f.MDIGetActive()));
    L("# close C"); c->SendMessage(WM_CLOSE); Tabs(f); Pump(); Tabs(f);
    L("# MDIDestroy A"); a->MDIDestroy(); Tabs(f);
    L("# DestroyWindow B"); b->DestroyWindow(); Tabs(f);
    g_msgs = g_log = false; f.DestroyWindow();
}
START
Run(1, 1); Run(0, 1); Run(1, 0);
FINISH
