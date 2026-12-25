#include "mdi.h"
struct Bar : CMFCMenuBar { void PostNcDestroy() override {} };
void Where(Frame& f, const char* w) { int t = -1; BOOL a = f.AreMDITabs(&t); CRect c; GetWindowRect(f.m_hWndMDIClient, c); f.ScreenToClient(c); CRect q(0, 0, 0, 0); if (f.GetMDITabs().m_hWnd) { f.GetMDITabs().GetWindowRect(q); f.ScreenToClient(q); }
  BOOL z = 0; CMDIChildWnd* ac = f.MDIGetActive(&z); CString s; if (ac) ac->GetWindowText(s);
  L("%s: tabs %d type %d group %d groups %d | client %s ex %x | tab win %d vis %d %s num %d active %d | active '%ls' zoomed %d allowed %lx", w, a, t, f.IsMDITabbedGroup(), (int)f.GetMDITabGroups().GetCount(), R(c).c_str(), GetWindowLongW(f.m_hWndMDIClient, GWL_EXSTYLE), f.GetMDITabs().m_hWnd != 0, IsWindowVisible(f.GetMDITabs()), R(q).c_str(), f.GetMDITabs().GetTabsNum(), f.GetMDITabs().GetActiveTab(), (LPCWSTR)s, z, f.GetMDITabsContextMenuAllowedItems());
  if (ac) L("   member %d", f.IsMemberOfMDITabGroup(ac));
  for (POSITION p = f.GetMDITabGroups().GetHeadPosition(); p;) { auto* g = (CMFCTabCtrl*)f.GetMDITabGroups().GetNext(p); CRect r; g->GetWindowRect(r); f.ScreenToClient(r); L("   group %s num %d active %d", R(r).c_str(), g->GetTabsNum(), g->GetActiveTab()); } }
struct Quiet_ { Quiet_() { g_log = false; } ~Quiet_() { Pump(); g_log = true; } };
int main() {
    Start(); 
    for (int mode = 0; mode < 3; ++mode) {
        L("######## mode %d", mode); g_log = false; Frame f; Bar b; app.m_pMainWnd = &f; f.logMessages = false; f.LoadFrame(IDR); f.EnableDocking(CBRS_ALIGN_ANY); b.Create(&f); b.EnableDocking(CBRS_ALIGN_ANY); f.DockPane(&b); f.ShowWindow(SW_SHOWNORMAL); f.SetWindowPos(0, 50, 40, 700, 500, SWP_NOZORDER); Pump(); g_log = true;
        Where(f, "start"); CMDITabInfo info; info.m_bTabCloseButton = TRUE;
        { Quiet_ q; if (mode == 0) f.EnableMDITabs(TRUE, TRUE, CMFCTabCtrl::LOCATION_TOP, TRUE); if (mode == 1) f.EnableMDITabs(TRUE, FALSE, CMFCTabCtrl::LOCATION_BOTTOM); if (mode == 2) f.EnableMDITabbedGroups(TRUE, info); } Where(f, "enabled");
        Child c[4]; const wchar_t* n[] = {L"One", L"Two", L"Three", L"Four"}; { Quiet_ q; c[0].Open(f, n[0]); } Where(f, "one"); { Quiet_ q; for (int i = 1; i < 4; ++i) c[i].Open(f, n[i]); } Where(f, "four"); L("bar %d", b.GetCount());
        { Quiet_ q; f.MDIActivate(&c[1]); } Where(f, "activate 2"); { Quiet_ q; f.MDINext(); } Where(f, "next"); { Quiet_ q; f.MDIPrev(); } Where(f, "prev"); { Quiet_ q; f.GetMDITabs().SetActiveTab(0); } Where(f, "set tab 0");
        L("new group"); { Quiet_ q; f.MDITabNewGroup(TRUE); } Where(f, "new group"); { Quiet_ q; f.MDITabMoveToNextGroup(FALSE); } Where(f, "move prev"); { Quiet_ q; f.MDITabNewGroup(FALSE); } Where(f, "new group h"); { Quiet_ q; f.MDITabMoveToNextGroup(TRUE); } Where(f, "move next");
        { Quiet_ q; f.MDIMaximize(&c[2]); } Where(f, "maximize"); { Quiet_ q; f.MDIRestore(&c[2]); } Where(f, "restore"); { Quiet_ q; c[2].SendMessage(WM_CLOSE); } Where(f, "close 3");
        { Quiet_ q; f.SetWindowPos(0, 0, 0, 600, 420, SWP_NOZORDER | SWP_NOMOVE); } Where(f, "resize"); { Quiet_ q; if (mode < 2) f.EnableMDITabs(FALSE); else f.EnableMDITabbedGroups(FALSE, info); } Where(f, "disabled"); { Quiet_ q; if (mode == 0) f.EnableMDITabbedGroups(TRUE, info); else f.EnableMDITabs(TRUE); } Where(f, "other mode");
        g_log = false; f.DestroyWindow(); g_log = true;
    }
    g_log = false; Done();
}
