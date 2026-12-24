#include "spy.h"
#include <functional>
PROBE_APP
SpyFrame* f;
struct TB : SpyButton { std::function<void(SpyPopup&)> pre; CMFCPopupMenu* CreatePopupMenu() override { auto* p = new SpyPopup("t"); if (pre) pre(*p); return p; } };
SpyPopup* New(int x, int y, HMENU m, std::function<void(SpyPopup&)> pre = {}) { g_quiet = true; auto* p = new SpyPopup("p"); if (pre) pre(*p); p->Create(f, x, y, m); Pump(20); g_quiet = false; return p; }
void End(SpyPopup* p) { g_quiet = true; if (p->m_hWnd) p->SendMessage(WM_CLOSE); Pump(10); g_quiet = false; }
void Drop(const char* t, CMFCToolBar& h, HMENU m, std::function<void(TB&)> set = {}) { TB b; b.m_nID = -1; b.m_strText = L"T"; b.CreateFromMenu(m); b.m_pWndParent = &h; b.SetRect(CRect(10, 0, 50, 20)); if (set) set(b); g_quiet = true; b.OpenPopupMenu(&h); Pump(20); g_quiet = false; auto* p = b.GetPopupMenu(); if (!p) { Log("%s none", t); return; } CRect r(b.Rect()); h.ClientToScreen(&r); Log("button %d,%d,%d,%d", R4(r)); Geo(t, *p); g_quiet = true; p->CloseMenu(); Pump(10); g_quiet = false; }
void Run() {
    f = NewFrame(); g_messages = false; g_quiet = true; static CMFCToolBar h, v; static CMFCMenuBar mv; h.Create(f, WS_CHILD | WS_VISIBLE | CBRS_TOP, 1001); mv.Create(f, WS_CHILD | WS_VISIBLE | CBRS_LEFT, 1002); f->EnableDocking(CBRS_ALIGN_ANY); h.EnableDocking(CBRS_ALIGN_ANY); mv.EnableDocking(CBRS_ALIGN_ANY); f->DockPane(&h); f->DockPane(&mv, AFX_IDW_DOCKBAR_LEFT); f->RecalcLayout(); Pump(100); g_quiet = false; Log("mv horz %d", mv.IsHorizontal());
    for (int y : {300, 500, 700}) { f->SetWindowPos(0, 50, y, 0, 0, SWP_NOSIZE | SWP_NOZORDER); for (int n : {20, 28, 36, 44, 46, 50}) { char b[40]; sprintf(b, "y%d n%d", y, n); Drop(b, h, LongMenu(n)); } }
    for (int y : {300, 500, 700}) for (int n : {20, 28, 36, 44, 46, 50}) { auto* p = New(100, y, LongMenu(n)); char b[40]; sprintf(b, "root y%d n%d", y, n); Geo(b, *p); End(p); }
    f->SetWindowPos(0, 50, 50, 0, 0, SWP_NOSIZE | SWP_NOZORDER);
    Drop("vertical menubar", mv, SampleMenu(0)); Drop("right side", h, SampleMenu(0), [](TB& b) { b.m_bShowAtRightSide = TRUE; }); Drop("menu mode", h, SampleMenu(0), [](TB& b) { b.m_bMenuMode = TRUE; }); Drop("vert flag", h, SampleMenu(0), [](TB& b) { b.m_bHorz = FALSE; });
    f->SetWindowPos(0, 1200, 50, 0, 0, SWP_NOSIZE | SWP_NOZORDER); Drop("vertical menubar", mv, SampleMenu(0)); Drop("right side", h, SampleMenu(0), [](TB& b) { b.m_bShowAtRightSide = TRUE; }); Drop("wide", h, LongMenu(3), [](TB& b) { b.pre = [](SpyPopup& p) { p.EnableMenuLogo(1300); }; });
    f->SetWindowPos(0, 100, 850, 0, 0, SWP_NOSIZE | SWP_NOZORDER); Drop("right side low", h, SampleMenu(0), [](TB& b) { b.m_bShowAtRightSide = TRUE; }); Drop("right align", h, SampleMenu(0), [](TB& b) { b.pre = [](SpyPopup& p) { p.SetRightAlign(); }; });
    { auto* p = New(100, 750, SampleMenu(1)); g_quiet = true; auto* q = (DYNAMIC_DOWNCAST(CMFCToolBarMenuButton, p->GetMenuBar()->GetButton(5))); q->OpenPopupMenu(p->GetMenuBar()); Pump(20); g_quiet = false; Geo("sub", *SubOf(*p, 5)); End(p); }
    for (int n : {38, 42, 46}) { HMENU m = SampleMenu(0); AppendMenuW(m, MF_POPUP, (UINT_PTR)LongMenu(n), L"Long"); auto* p = New(100, 500, m); g_quiet = true; (DYNAMIC_DOWNCAST(CMFCToolBarMenuButton, p->GetMenuBar()->GetButton(6)))->OpenPopupMenu(p->GetMenuBar()); Pump(30); g_quiet = false; Geo("sub mid", *SubOf(*p, 6)); End(p); }
    { auto* p = New(100, 100, SampleMenu(0), [](SpyPopup& q) { q.EnableMenuLogo(1400); }); Geo("too wide", *p); End(p); }
    Section("rtl toolbar"); g_quiet = true; auto* r = NewFrame(WS_EX_LAYOUTRTL); static CMFCToolBar hr; g_quiet = true; hr.Create(r, WS_CHILD | WS_VISIBLE | CBRS_TOP, 1003); r->EnableDocking(CBRS_ALIGN_ANY); hr.EnableDocking(CBRS_ALIGN_ANY); r->DockPane(&hr); r->RecalcLayout(); Pump(100); g_quiet = false; Drop("rtl", hr, SampleMenu(0)); r->SetWindowPos(0, -450, 50, 0, 0, SWP_NOSIZE | SWP_NOZORDER); Drop("rtl left", hr, SampleMenu(0)); r->SetWindowPos(0, 850, 50, 0, 0, SWP_NOSIZE | SWP_NOZORDER); Drop("rtl right", hr, SampleMenu(0));
}
PROBE_MAIN()
