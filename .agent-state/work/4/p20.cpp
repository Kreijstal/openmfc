#include "dp.h"
struct Mini : CMultiPaneFrameWnd { DECLARE_DYNCREATE(Mini) HWND Last() { return m_hWndLastFocused; }
    void OnShowPane(CDockablePane* p, BOOL s) override { Log("mini OnShowPane %s %d", N(p).c_str(), s); In in; CMultiPaneFrameWnd::OnShowPane(p, s); }
    void OnPaneRecalcLayout() override { Log("mini OnPaneRecalcLayout"); In in; CMultiPaneFrameWnd::OnPaneRecalcLayout(); }
    void AdjustLayout() override { Log("mini AdjustLayout"); In in; CMultiPaneFrameWnd::AdjustLayout(); }
    void AdjustPaneFrames() override { Log("mini AdjustPaneFrames"); In in; CMultiPaneFrameWnd::AdjustPaneFrames(); }
    void RemovePane(CBasePane* p, BOOL d, BOOL n) override { Log("mini RemovePane %s %d %d", N(p).c_str(), d, n); In in; CMultiPaneFrameWnd::RemovePane(p, d, n); }
    void ReplacePane(CBasePane* p, CBasePane* q) override { Log("mini ReplacePane %s %s", N(p).c_str(), N(q).c_str()); In in; CMultiPaneFrameWnd::ReplacePane(p, q); }
    void StoreRecentDockSiteInfo(CPane* p) override { Log("mini StoreRecentDockSiteInfo %s", N(p).c_str()); CMultiPaneFrameWnd::StoreRecentDockSiteInfo(p); }
    void StoreRecentTabRelatedInfo(CDockablePane* p, CDockablePane* q) override { Log("mini StoreRecentTabRelatedInfo"); CMultiPaneFrameWnd::StoreRecentTabRelatedInfo(p, q); }
    void CheckGripperVisibility() override { Log("mini CheckGripperVisibility"); CMultiPaneFrameWnd::CheckGripperVisibility(); }
};
IMPLEMENT_DYNCREATE(Mini, CMultiPaneFrameWnd)
struct FR : CFrameWndEx { void RecalcLayout(BOOL b) override { Log("frame RecalcLayout"); CFrameWndEx::RecalcLayout(b); } };
static void St(const char* t, P& p, HWND m) { Log("[%s] pane shown %d mini alive %d shown %d", t, p.IsWindowVisible(), ::IsWindow(m), ::IsWindowVisible(m)); }
int main() { F* f0 = Start(); f0->DestroyWindow(); FR* f = new FR; f->Create(0, L"x", WS_OVERLAPPEDWINDOW, CRect(50, 50, 850, 650)); names[f] = "frame"; app.m_pMainWnd = f; f->EnableDocking(CBRS_ALIGN_ANY); f->ShowWindow(SW_SHOWNOACTIVATE); ++quiet; P a, b, c, d; int i = 0; for (P* p : {&a, &b, &c, &d}) { char n[2] = {char('a' + i), 0}; names[p] = n; p->Create(CString(n), f, CRect(0, 0, 200, 150), TRUE, 50 + i++, WS_CHILD | WS_VISIBLE | CBRS_LEFT | CBRS_FLOAT_MULTI); p->EnableDocking(CBRS_ALIGN_ANY); p->SetMiniFrameRTC(RUNTIME_CLASS(Mini)); }
  f->DockPane(&a); a.FloatPane(CRect(300, 300, 500, 450)); Pump(); auto* m = (Mini*)a.GetParentMiniFrame(); HWND h = m->m_hWnd; --quiet;
  Log("last focused %d", m->Last() != 0); a.ShowPane(FALSE, FALSE, FALSE); St("hidden", a, h); a.ShowPane(TRUE, FALSE, FALSE); St("shown", a, h); a.ShowPane(FALSE, TRUE, FALSE); St("hidden delay", a, h); a.ShowPane(TRUE, TRUE, TRUE); St("shown delay", a, h); f->RecalcLayout(TRUE); St("recalc", a, h);
  m->SendMessage(WM_CLOSE); Pump(); St("closed", a, h); a.ShowPane(TRUE, FALSE, TRUE); St("shown again", a, h);
  puts("- focus"); a.SetFocus(); Log("last %s", P::S(m->Last()).c_str()); f->SetFocus(); Log("last %s", P::S(m->Last()).c_str()); a.SendMessage(WM_SETFOCUS); Log("last %s", P::S(m->Last()).c_str()); a.SendMessage(WM_LBUTTONDOWN, 0, MAKELPARAM(5, 5)); Log("last %s", P::S(m->Last()).c_str()); a.SendMessage(WM_CANCELMODE); if (CWnd* k = CWnd::GetCapture()) k->SendMessage(WM_CANCELMODE);
  puts("- attach"); ++quiet; b.FloatPane(CRect(500, 300, 700, 450)); HWND h2 = b.GetParentMiniFrame()->m_hWnd; f->DockPane(&c); Pump(); --quiet; b.AttachToTabWnd(&c, DM_SHOW, TRUE); St("source", b, h2); Pump(); St("source later", b, h2);
  puts("- attach floating target"); d.AttachToTabWnd(&a, DM_SHOW, TRUE); St("target", a, h);
  puts("- recent"); ++quiet; P e; names[&e] = "e"; e.Create(L"e", f, CRect(0, 0, 200, 150), TRUE, 77, WS_CHILD | WS_VISIBLE | CBRS_TOP | CBRS_FLOAT_MULTI); e.EnableDocking(CBRS_ALIGN_ANY); e.SetMiniFrameRTC(RUNTIME_CLASS(Mini)); f->DockPane(&e); e.FloatPane(CRect(300, 300, 500, 450)); --quiet; e.DockToRecentPos(); e.Place("e"); c.Place("c"); Done(); }
