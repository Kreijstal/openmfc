#include "mdi.h"
struct Bar : CMFCMenuBar { void PostNcDestroy() override {} };
struct F : Frame {
    Bar bar; 
    DECLARE_MESSAGE_MAP()
    int OnCreate(LPCREATESTRUCT s) {
        if (CMDIFrameWndEx::OnCreate(s) == -1) return -1;
        L("create bar"); In in;
        L("bar %d", bar.Create(this)); bar.SetPaneStyle(bar.GetPaneStyle() | CBRS_SIZE_DYNAMIC);
        bar.EnableDocking(CBRS_ALIGN_ANY); L("dock %d", EnableDocking(CBRS_ALIGN_ANY)); DockPane(&bar);
        return 0;
    }
};
BEGIN_MESSAGE_MAP(F, CMDIFrameWndEx) ON_WM_CREATE() END_MESSAGE_MAP()
void Bars(F& f) {
    std::string s; for (int i = 0; i < f.bar.GetCount(); ++i) { auto* b = f.bar.GetButton(i); char t[80]; sprintf(t, "[%u %ls] ", b->m_nID, (LPCWSTR)b->m_strText); s += t; }
    L("bar: %s", s.c_str());
}
void Popup(F& f, int index) {
    auto* b = dynamic_cast<CMFCToolBarMenuButton*>(f.bar.GetButton(index)); if (!b) { L("no button"); return; }
    L("open %d", index); { In in; b->OpenPopupMenu(&f.bar); }
    auto* p = CMFCPopupMenu::GetActiveMenu(); if (!p) { L("no popup"); return; }
    for (int i = 0; i < p->GetMenuItemCount(); ++i) { auto* m = p->GetMenuItem(i); L("  item %x '%ls' style %x popup %d", m->m_nID, (LPCWSTR)m->m_strText, m->m_nStyle & 0xffff, (int)m->IsKindOf(RUNTIME_CLASS(CMFCToolBarMenuButton)) && ((CMFCToolBarMenuButton*)m)->GetCommands().GetCount()); }
    p->SendMessage(WM_CLOSE); Pump();
}
void Menu(HMENU h) { std::string s; for (int i = 0; i < GetMenuItemCount(h); ++i) { char t[80]{}; GetMenuStringA(h, i, t, 80, MF_BYPOSITION); char u[120]; sprintf(u, "[%x %s] ", GetMenuItemID(h, i), t); s += u; } L("hmenu %s", s.c_str()); }
void Dialog(F& f, UINT id, const wchar_t* t, BOOL a) { try { f.EnableWindowsDialog(id, t, a, FALSE); } catch (CException* e) { L("threw %hs", e->GetRuntimeClass()->m_lpszClassName); e->Delete(); } }
int main() {
    Start();
    { F f; app.m_pMainWnd = &f; f.logMessages = false;
    g_log = false; f.LoadFrame(IDR); g_log = true;
    f.ShowWindow(SW_SHOW); Pump();
    L("menubar %d same %d menu %d default %d hwin %d", f.IsMenuBarAvailable(), f.GetMenuBar() == &f.bar, GetMenu(f) != 0, f.bar.GetDefaultMenu() != 0, f.m_hmenuWindow != 0); Bars(f);
    Popup(f, 1); Popup(f, 2);
    L("-- children"); Child c, d; c.Open(f, L"one"); Pump(); d.Open(f, L"two"); Pump(); Bars(f);
    HMENU sub = GetSubMenu(f.bar.GetDefaultMenu(), 2); L("hwin is sub %d", f.m_hmenuWindow == sub);
    Popup(f, 1); Popup(f, 2);
    L("-- windows dialog"); f.EnableWindowsDialog(0x7300, L"My windows...", FALSE, TRUE);
    L("m '%ls' %x %d %d", (LPCWSTR)f.m_strWindowsDlgMenuText, f.m_uiWindowsDlgMenuId, f.m_bShowWindowsDlgAlways, f.m_bShowWindowsDlgHelpButton);
    Popup(f, 2); Popup(f, 0);
    f.EnableWindowsDialog(0x7301, IDR, TRUE, FALSE);
    L("m '%ls' %x %d %d", (LPCWSTR)f.m_strWindowsDlgMenuText, f.m_uiWindowsDlgMenuId, f.m_bShowWindowsDlgAlways, f.m_bShowWindowsDlgHelpButton);
    try { f.EnableWindowsDialog(0x7301, 999, TRUE, FALSE); } catch (CException* e) { L("threw %hs", e->GetRuntimeClass()->m_lpszClassName); e->Delete(); }
    L("m '%ls' %x %d %d", (LPCWSTR)f.m_strWindowsDlgMenuText, f.m_uiWindowsDlgMenuId, f.m_bShowWindowsDlgAlways, f.m_bShowWindowsDlgHelpButton);
    f.EnableWindowsDialog(0x7302, (LPCTSTR)L"&Dialog", TRUE, FALSE);
    L("-- 10 children"); Child e[9]; g_log = false; for (auto& x : e) x.Open(f, L"more"); Pump(); g_log = true;
    Popup(f, 2); f.EnableWindowsDialog(0x7302, L"&Dialog", FALSE, FALSE); Popup(f, 2);
    Menu(f.m_hmenuWindow); L("-- none"); Dialog(f, 0x7302, L"", TRUE); Popup(f, 2); Dialog(f, 0, L"zero", TRUE); Popup(f, 2); Dialog(f, 0x7302, nullptr, TRUE); Popup(f, 2);
    L("-- close them"); for (auto& x : e) x.DestroyWindow(); c.DestroyWindow(); Pump(); 
    f.EnableWindowsDialog(0x7302, L"&Dialog", TRUE, FALSE); Popup(f, 2);
    d.DestroyWindow(); Pump(); f.EnableWindowsDialog(0x7302, L"&Dialog", FALSE, FALSE); Popup(f, 2); f.EnableWindowsDialog(0x7302, L"&Dialog", TRUE, FALSE); Popup(f, 2);
    L("-- maximized"); Child g; g.Open(f, L"g"); f.MDIMaximize(&g); Pump(); Bars(f); Menu(f.m_hmenuWindow); f.MDIRestore(&g); Pump(); Bars(f);
    L("-- setmenu"); L("%d", f.OnSetMenu(nullptr)); L("%d", f.OnSetMenu(sub)); Bars(f); L("%d", f.SetMenu(nullptr)); Bars(f);
    L("get %d", f.GetWindowMenuPopup(nullptr) != 0); L("get %d", f.GetWindowMenuPopup(sub) != 0); HMENU h = f.GetWindowMenuPopup(f.bar.GetDefaultMenu()); L("get %d %d", h != 0, h == sub);
    L("-- pane menu"); f.EnablePaneMenu(TRUE, 0x7400, L"Customize...", 0x7100); L("entry %x", f.GetPaneMenuEntryID()); Popup(f, 0); Popup(f, 1);
    L("-- close"); f.SendMessage(WM_CLOSE); }
    Done();
}
