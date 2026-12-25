#include "mdi.h"
struct Tool : CMFCToolBar { void PostNcDestroy() override {} };
struct Pane : CDockablePane { void PostNcDestroy() override {} };
struct F : Frame { typedef CMDIFrameWndEx B; using B::OnToolbarContextMenu; using B::OnContextMenu; };
void Popup(const char* w) { auto* p = CMFCPopupMenu::GetActiveMenu(); L("%s: popup %d", w, p != 0); if (p) { std::string s; for (int i = 0; i < p->GetMenuItemCount(); ++i) { char t[80]; sprintf(t, "[%x %ls] ", p->GetMenuItem(i)->m_nID, (LPCWSTR)p->GetMenuItem(i)->m_strText); s += t; } CRect r; p->GetWindowRect(r); L("  at %d,%d %s", r.left, r.top, s.c_str()); g_log = false; p->SendMessage(WM_CLOSE); Pump(); g_log = true; } }
int main() {
    Start(); F f; app.m_pMainWnd = &f; f.logMessages = false; g_log = false; f.LoadFrame(IDR); f.EnableDocking(CBRS_ALIGN_ANY); f.ShowWindow(SW_SHOW);
    Tool t, u; t.CreateEx(&f, TBSTYLE_FLAT, WS_CHILD | WS_VISIBLE | CBRS_TOP | CBRS_GRIPPER | CBRS_SIZE_DYNAMIC, CRect(1,1,1,1), 0xe800); t.SetWindowText(L"Tools"); t.EnableDocking(CBRS_ALIGN_ANY); f.DockPane(&t); u.CreateEx(&f, TBSTYLE_FLAT, WS_CHILD | WS_VISIBLE | CBRS_TOP | CBRS_GRIPPER | CBRS_SIZE_DYNAMIC, CRect(1,1,1,1), 0xe811); u.SetWindowText(L"Second"); u.EnableDocking(CBRS_ALIGN_ANY); f.DockPane(&u);
    Pane p; p.Create(L"Pane", &f, CRect(0, 0, 100, 100), TRUE, 701, WS_CHILD | WS_VISIBLE | CBRS_LEFT | CBRS_FLOAT_MULTI); p.EnableDocking(CBRS_ALIGN_ANY); f.DockPane(&p); Pump(); g_log = true;
    LPARAM at = MAKELPARAM(200, 150);
    L("disabled %d", (int)f.OnToolbarContextMenu((WPARAM)t.m_hWnd, at)); Popup("a");
    f.EnablePaneMenu(TRUE, 0x7400, L"Customize", 0x7100); L("%d", (int)f.OnToolbarContextMenu((WPARAM)t.m_hWnd, at)); Popup("toolbar"); L("%d", (int)f.OnToolbarContextMenu(0, at)); Popup("zero"); L("%d", (int)f.OnToolbarContextMenu((WPARAM)p.m_hWnd, at)); Popup("pane"); L("%d", (int)f.OnToolbarContextMenu((WPARAM)f.m_hWnd, at)); Popup("frame"); L("%d", (int)f.OnToolbarContextMenu(1, at)); Popup("one"); L("%d", (int)f.OnToolbarContextMenu((WPARAM)&t, at)); Popup("ptr");
    f.EnablePaneMenu(TRUE, 0x7400, L"Customize", 0x7100, TRUE); L("%d", (int)f.OnToolbarContextMenu((WPARAM)t.m_hWnd, at)); Popup("toolbars only"); f.EnablePaneMenu(TRUE, 0, L"", 0); L("%d", (int)f.OnToolbarContextMenu((WPARAM)t.m_hWnd, at)); Popup("no customize");
    f.EnablePaneMenu(TRUE, 0x7400, L"Customize", 0x7100);
    L("message"); t.SendMessage(WM_CONTEXTMENU, (WPARAM)t.m_hWnd, at); Popup("wm toolbar"); p.SendMessage(WM_CONTEXTMENU, (WPARAM)p.m_hWnd, at); Popup("wm pane");
    CWnd* site = t.GetParent(); L("site %hs", site->GetRuntimeClass()->m_lpszClassName); site->SendMessage(WM_CONTEXTMENU, (WPARAM)site->m_hWnd, at); Popup("wm site"); f.SendMessage(WM_CONTEXTMENU, (WPARAM)f.m_hWnd, at); Popup("wm frame"); f.OnContextMenu(site, CPoint(200, 150)); Popup("frame, site"); f.OnContextMenu(&t, CPoint(200, 150)); Popup("frame, tool"); f.OnContextMenu(CWnd::FromHandle(f.m_hWndMDIClient), CPoint(200, 150)); Popup("frame, client");
    f.SendMessage(WM_CONTEXTMENU, (WPARAM)f.m_hWnd, MAKELPARAM(-1, -1)); Popup("keyboard");
    g_log = false; Done();
}
