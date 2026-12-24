#include "spy.h"
#include <functional>
PROBE_APP
SpyFrame* f;
struct Bar2 : CMFCToolBar { using CMFCToolBar::m_iHighlighted; using CMFCToolBar::m_hwndLastFocus;
  LRESULT WindowProc(UINT m, WPARAM w, LPARAM l) override { LogMessage("toolbar", m, w, l); Nest n; return CMFCToolBar::WindowProc(m, w, l); }
  void Deactivate() override { CALL("toolbar.Deactivate"); CMFCToolBar::Deactivate(); } void RestoreFocus() override { CALL("toolbar.RestoreFocus"); CMFCToolBar::RestoreFocus(); } };
void Case(const char* n, std::function<void(CMFCPopupMenu&)> close, bool sub = false, bool twolevel = false) {
    g_quiet = true; auto* p = new TreePopup("root"); p->Create(f, 100, 100, SampleMenu(1), 0, 0); Pump(50);
    CMFCPopupMenu* t = p; if (sub) { (DYNAMIC_DOWNCAST(CMFCToolBarMenuButton, p->GetMenuBar()->GetButton(5)))->OpenPopupMenu(p->GetMenuBar()); Pump(50); t = SubOf(*p, 5); SpyPopup::of(*t).name = "sub"; }
    g_quiet = false; Section(n); HWND w = p->m_hWnd; close(*t); Log("-- pump"); Pump(50);
    Log("root %d active %d focus %s", IsWindow(w), CMFCPopupMenu::GetActiveMenu() == nullptr ? 0 : CMFCPopupMenu::GetActiveMenu()->m_hWnd == w ? 1 : 2, NameOf(GetFocus()).c_str());
    if (IsWindow(w)) { g_quiet = true; ::SendMessage(w, WM_CLOSE, 0, 0); Pump(20); g_quiet = false; }
}
void Run() {
    f = NewFrame();
    Case("CloseMenu 0", [](CMFCPopupMenu& p) { p.CloseMenu(FALSE); });
    Case("CloseMenu 1", [](CMFCPopupMenu& p) { p.CloseMenu(TRUE); });
    Case("sub CloseMenu 0", [](CMFCPopupMenu& p) { p.CloseMenu(FALSE); }, true);
    Case("sub CloseMenu 1", [](CMFCPopupMenu& p) { p.CloseMenu(TRUE); }, true);
    Case("sub WM_CLOSE", [](CMFCPopupMenu& p) { p.SendMessage(WM_CLOSE); }, true);
    Case("sub DestroyWindow", [](CMFCPopupMenu& p) { p.DestroyWindow(); }, true);
    Case("sub WM_CANCELMODE", [](CMFCPopupMenu& p) { p.SendMessage(WM_CANCELMODE); }, true);
    for (WORD k : {VK_ESCAPE, VK_LEFT, VK_RIGHT, VK_MENU, VK_F10, VK_TAB, VK_DOWN, VK_F1, VK_SPACE, VK_RETURN}) { char b[40]; sprintf(b, "sub key %x", k); Case(b, [k](CMFCPopupMenu& p) { p.SendMessage(WM_KEYDOWN, k); }, true); }
    for (WORD k : {VK_ESCAPE, VK_LEFT, VK_RIGHT}) { char b[40]; sprintf(b, "root key %x", k); Case(b, [k](CMFCPopupMenu& p) { p.SendMessage(WM_KEYDOWN, k); }); }
    Case("real esc", [](CMFCPopupMenu&) { Key(VK_ESCAPE); }, true); Case("real down", [](CMFCPopupMenu&) { Key(VK_DOWN); }, true);
    Case("activateapp 0", [](CMFCPopupMenu& p) { p.SendMessage(WM_ACTIVATEAPP, 0, 0); }, true); Case("activateapp 1", [](CMFCPopupMenu& p) { p.SendMessage(WM_ACTIVATEAPP, 1, 0); }, true);
    Case("click frame", [](CMFCPopupMenu& p) { ::SetCursorPos(500, 400); Pump(20); Click(); }, true);
    Case("click desktop", [](CMFCPopupMenu& p) { ::SetCursorPos(900, 800); Pump(20); Click(); }, true);
    Case("click shadow", [](CMFCPopupMenu& p) { CRect r; p.GetWindowRect(r); ::SetCursorPos(r.right - 2, r.top + 40); Pump(20); Click(); }, true);
    Case("click root item", [](CMFCPopupMenu& p) { CPoint c = ItemPoint(*p.GetParentPopupMenu(), 0); SetCursorPos(c.x, c.y); Pump(20); Click(); }, true);
    Case("click disabled", [](CMFCPopupMenu& p) { CPoint c = ItemPoint(p, 4); SetCursorPos(c.x, c.y); Pump(20); Click(); }, true);
    Case("click separator", [](CMFCPopupMenu& p) { CPoint c = ItemPoint(p, 2); SetCursorPos(c.x, c.y); Pump(20); Click(); }, true);
    Case("ActivatePopupMenu null", [](CMFCPopupMenu& p) { int r = CMFCPopupMenu::ActivatePopupMenu(f, nullptr); Log("= %d", r); }, true);
    Case("ActivatePopupMenu null null", [](CMFCPopupMenu& p) { int r = CMFCPopupMenu::ActivatePopupMenu(nullptr, nullptr); Log("= %d", r); }, true);
    Case("new popup", [](CMFCPopupMenu& p) { auto* q = new TreePopup("second"); q->Create(f, 300, 300, SampleMenu(0), 0, 0); q->SendMessage(WM_CLOSE); }, true);
    Case("frame move", [](CMFCPopupMenu& p) { f->SetWindowPos(0, 60, 60, 0, 0, SWP_NOSIZE | SWP_NOZORDER); }, true);
    Case("frame command", [](CMFCPopupMenu& p) { f->SendMessage(WM_COMMAND, 101); }, true);
    Case("frame destroyed", [](CMFCPopupMenu& p) { f->DestroyWindow(); }, true);
}
PROBE_MAIN()
