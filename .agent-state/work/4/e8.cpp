#include "mdi.h"
struct ChX : CMDIChildWndEx { using CMDIChildWndEx::m_rectOriginal; };
void D(Frame& f, const char* w) { S(f, w); AreaX* a = AreaOf(f); L("   tabs in m_wndTab %d; client ex %x", a ? a->m_wndTab.GetTabsNum() : 0, GetWindowLong(f.m_hWndMDIClient, GWL_EXSTYLE)); for (HWND h = ::GetWindow(f.m_hWndMDIClient, GW_CHILD); h; h = ::GetWindow(h, GW_HWNDNEXT)) { CWnd* x = CWnd::FromHandlePermanent(h); if (names.count(x)) { WINDOWPLACEMENT p{ sizeof(p) }; ::GetWindowPlacement(h, &p); CMDIChildWndEx* c = (CMDIChildWndEx*)x; L("   %s style %x ex %x show %d normal " RF " rel %s", N(x), GetWindowLong(h, GWL_STYLE), GetWindowLong(h, GWL_EXSTYLE), p.showCmd, RA(p.rcNormalPosition), c->GetRelatedTabGroup() ? "set" : "null"); } } 
  std::string z; for (HWND h = ::GetWindow(f, GW_CHILD); h; h = ::GetWindow(h, GW_HWNDNEXT)) { z += h == f.m_hWndMDIClient ? " client" : a && h == a->m_wndTab.m_hWnd ? " tab" : " ?"; if (!::IsWindowVisible(h)) z += "-"; } L("   frame z:%s", z.c_str()); }
START
for (int v = 0; v < 3; ++v) { L("#### %d", v); Frame f; f.Open(TRUE, 1000, 700); CMDITabInfo i; Child* c[5]; const char* n[] = { "A","B","C","D" }; for (int k = 0; k < 3; ++k) { c[k] = new Child(n[k]); c[k]->Open(f, 0, k == 1 ? (WS_CHILD | WS_VISIBLE | WS_OVERLAPPEDWINDOW) & ~WS_SYSMENU : WS_CHILD | WS_VISIBLE | WS_OVERLAPPEDWINDOW, CRect(10 + 20 * k, 10 + 10 * k, 300, 200 + 10 * k)); } c[0]->SetWindowPos(0, 77, 66, 333, 222, SWP_NOZORDER);
  if (v == 1) f.MDIMaximize(c[2]); if (v == 2) c[0]->ShowWindow(SW_MINIMIZE); Pump(); D(f, "before");
  f.EnableMDITabbedGroups(TRUE, i); Pump(); D(f, "groups"); Upd(f); if (v == 0) { AreaOf(f)->MDITabNewGroup(); Pump(); } c[3] = new Child("D"); c[3]->Open(f, 0, WS_CHILD | WS_VISIBLE | WS_OVERLAPPEDWINDOW, CRect(5, 6, 200, 201)); Upd(f); D(f, "D"); f.MDIActivate(c[1]); Pump();
  f.EnableMDITabbedGroups(FALSE, i); Pump(); D(f, "off");
  f.EnableMDITabs(TRUE, FALSE, CMFCTabCtrl::LOCATION_TOP); Pump(); D(f, "tabs"); f.EnableMDITabs(FALSE); Pump(); D(f, "tabs off"); f.EnableMDITabs(TRUE, FALSE, CMFCTabCtrl::LOCATION_TOP); f.EnableMDITabbedGroups(TRUE, i); Pump(); D(f, "tabs, groups"); f.DestroyWindow(); }
FINISH
