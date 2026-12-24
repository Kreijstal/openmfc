#include "spy.h"
#include <functional>
PROBE_APP
struct VmDefault : SpyManagerT<CMFCVisualManager> { DECLARE_DYNCREATE(VmDefault) }; IMPLEMENT_DYNCREATE(VmDefault, CMFCVisualManager)
SpyFrame* f;
void S(const char* n, SpyPopup* p) { Log("%s: mode %d off %d up %d dn %d hi %d upr %d-%d dnr %d-%d bar %d idle %d", n, p->m_iScrollMode, SpyBar::of(*p->GetMenuBar()).m_iOffset, p->Up(), p->Dn(), SpyBar::of(*p->GetMenuBar()).m_iHighlighted, p->m_rectScrollUp.top, p->m_rectScrollUp.bottom, p->m_rectScrollDn.top, p->m_rectScrollDn.bottom, [&] { CRect r; p->GetMenuBar()->GetWindowRect(r); p->ScreenToClient(r); return r.top * 10000 + r.bottom; }(), p->IsIdle()); }
struct SP : SpyPopup { SP() : SpyPopup("p") {} int timers = 0; LRESULT WindowProc(UINT m, WPARAM w, LPARAM l) override { if (m == WM_TIMER) { ++timers; static WPARAM id = 0; if (id != w) Log("timer id %d", (int)w); id = w; bool q = g_quiet; g_quiet = true; auto r = SpyPopup::WindowProc(m, w, l); g_quiet = q; return r; } if (m == WM_VSCROLL) Log("VSCROLL %x", (int)w); return SpyPopup::WindowProc(m, w, l); } };
SP* Open(std::function<void(SpyPopup&)> pre = {}, int n = 80, int y = 100) { g_quiet = true; auto* p = new SP; if (pre) pre(*p); p->Create(f, 100, y, LongMenu(n)); Pump(50); g_quiet = false; return p; }
void Close(SpyPopup* p) { g_quiet = true; p->SendMessage(WM_CLOSE); Pump(20); g_quiet = false; }
void To(SpyPopup* p, CPoint c) { p->ClientToScreen(&c); SetCursorPos(c.x, c.y); }
void Run() {
    f = NewFrame(); CMFCVisualManager::SetDefaultManager(RUNTIME_CLASS(VmDefault)); SpyManagerT<CMFCVisualManager>::on = false;
    auto* p = Open(); S("start", p);
    Section("wheel"); for (int d : {-120, -120, 120, -60, -240, 1200, -12000, 12000}) { p->SendMessage(WM_MOUSEWHEEL, MAKEWPARAM(0, d), MAKELPARAM(150, 500)); char b[30]; sprintf(b, "wheel %d", d); g_quiet = true; Pump(20); g_quiet = false; S(b, p); }
    Section("keys"); for (WORD k : {VK_UP, VK_DOWN, VK_END, VK_UP, VK_HOME, VK_NEXT, VK_PRIOR, VK_DOWN}) { p->SendMessage(WM_KEYDOWN, k); g_quiet = true; Pump(20); g_quiet = false; char b[30]; sprintf(b, "key %x", k); S(b, p); }
    for (int i = 0; i < 45; ++i) p->SendMessage(WM_KEYDOWN, VK_DOWN); g_quiet = true; Pump(30); g_quiet = false; S("45 down", p);
    Section("vscroll"); for (int c : {SB_LINEDOWN, SB_LINEDOWN, SB_LINEUP, SB_PAGEDOWN, SB_PAGEUP, SB_BOTTOM, SB_TOP, SB_THUMBPOSITION, SB_THUMBTRACK, SB_ENDSCROLL}) { p->SendMessage(WM_VSCROLL, MAKEWPARAM(c, 7), 0); char b[30]; sprintf(b, "code %d", c); S(b, p); }
    Section("paint up+down"); SpyManagerT<CMFCVisualManager>::on = true; p->RedrawWindow(0, 0, RDW_INVALIDATE | RDW_UPDATENOW); 
    Section("hover down"); p->timers = 0; CRect r = p->m_rectScrollDn; To(p, r.CenterPoint() + CPoint(1, 0)); Pump(20); To(p, r.CenterPoint()); Pump(20); S("hover", p); SpyManagerT<CMFCVisualManager>::on = false; g_quiet = true; Pump(500); g_quiet = false; S("later", p); Log("timers about %d", (p->timers + 1) / 3);
    { bool x = false; To(p, CPoint(20, 300)); g_quiet = true; Pump(100); g_quiet = false; S("moved off", p); p->timers = 0; g_quiet = true; Pump(200); g_quiet = false; Log("timers %d", p->timers); }
    Section("click down arrow"); To(p, r.CenterPoint()); Pump(20); g_quiet = false; int o = SpyBar::of(*p->GetMenuBar()).m_iOffset; Mouse(MOUSEEVENTF_LEFTDOWN); Mouse(MOUSEEVENTF_LEFTUP); Log("open %d", ::IsWindow(p->m_hWnd)); To(p, CPoint(20, 300)); g_quiet = true; Pump(100); g_quiet = false;
    p->SendMessage(WM_VSCROLL, SB_BOTTOM, 0); S("bottom", p); g_quiet = true; for (int i = 0; i < 60; ++i) p->SendMessage(WM_MOUSEWHEEL, MAKEWPARAM(0, -120), 0); g_quiet = false; S("wheeled down", p); To(p, CPoint(50, 8)); Pump(20); To(p, CPoint(51, 8)); Pump(20); S("hover up", p); g_quiet = true; Pump(500); g_quiet = false; S("up", p);
    Close(p);
    Section("scrollbar"); p = Open([](SpyPopup& q) { q.m_bShowScrollBar = TRUE; }); Geo("sb", *p); { SCROLLINFO si{sizeof si, SIF_ALL}; ::GetScrollInfo(p->m_wndScrollBarVert.m_hWnd, SB_CTL, &si); Log("range %d..%d page %d pos %d style %x id %d", si.nMin, si.nMax, si.nPage, si.nPos, p->m_wndScrollBarVert.GetStyle(), p->m_wndScrollBarVert.GetDlgCtrlID()); CRect q; p->m_wndScrollBarVert.GetWindowRect(q); p->ScreenToClient(q); Log("sb rect %d,%d,%d,%d", R4(q)); 
      for (int c : {SB_LINEDOWN, SB_PAGEDOWN, SB_PAGEUP, SB_LINEUP, SB_BOTTOM, SB_LINEDOWN, SB_TOP, SB_THUMBPOSITION, SB_THUMBTRACK, SB_ENDSCROLL}) { p->SendMessage(WM_VSCROLL, MAKEWPARAM(c, 9), (LPARAM)p->m_wndScrollBarVert.m_hWnd); char b[30]; sprintf(b, "code %d", c); S(b, p); Log("pos %d", p->m_wndScrollBarVert.GetScrollPos()); }
      p->SendMessage(WM_MOUSEWHEEL, MAKEWPARAM(0, -120), 0); S("wheel", p); p->SendMessage(WM_KEYDOWN, VK_END); S("end", p); }
    Close(p); Section("scrollbar not needed"); p = Open([](SpyPopup& q) { q.m_bShowScrollBar = TRUE; }, 5); Geo("sb", *p); Close(p);
    Section("maxheight"); p = Open([](SpyPopup& q) { q.m_nMaxHeight = 100; }, 20); Geo("mh", *p); S("mh", p); Close(p); p = Open([](SpyPopup& q) { q.m_nMaxHeight = 100; q.m_bShowScrollBar = TRUE; }, 20); Geo("mh sb", *p); Close(p); p = Open([](SpyPopup& q) { q.m_nMaxHeight = 100; q.m_bShowScrollBar = TRUE; }, 20, 990); Geo("mh sb bottom", *p); Close(p); p = Open([](SpyPopup& q) { q.m_nMaxHeight = 500; }, 20); Geo("mh500", *p); Close(p);
    p = Open([](SpyPopup& q) { q.EnableVertResize(40); q.m_nMaxHeight = 100; q.m_bShowScrollBar = TRUE; }, 20); Geo("mh sb vresize", *p); Close(p);
}
PROBE_MAIN()
