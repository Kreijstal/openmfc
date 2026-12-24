#include "dp.h"
static void Scan(P& p, const char* t) {   // runs of equal results along lines through the pane
    CRect r; p.GetWindowRect(r); Log("%s: %s caption %d", t, R(CRect(CPoint(0, 0), r.Size())).c_str(), p.GetCaptionHeight());
    for (int cap = 0; cap < 2; ++cap) for (int line : {0, 1, 2, 3, 5, 10, 18, 19, 20, 21, 40}) {
        std::string s; int last = -99; int y = r.top + line;
        for (int x = r.left - 3; x < r.right + 3; ++x) { int h = p.Hit(CPoint(x, y), cap); if (h != last) { char b[30]; sprintf(b, "%d:%d ", x - r.left, h); s += b; last = h; } }
        Log(" cap%d y%d %s", cap, line, s.c_str());
    }
    std::string s; int last = -99; for (int y = r.top - 3; y < r.bottom + 3; ++y) { int h = p.Hit(CPoint(r.left + 60, y), TRUE); if (h != last) { char b[30]; sprintf(b, "%d:%d ", y - r.top, h); s += b; last = h; } } Log(" vertical %s", s.c_str());
    s.clear(); last = -99; for (int y = r.top - 3; y < r.bottom + 3; ++y) { int h = (int)p.SendMessage(WM_NCHITTEST, 0, MAKELPARAM(r.left + 60, y)); if (h != last) { char b[30]; sprintf(b, "%d:%d ", y - r.top, h); s += b; last = h; } } Log(" nchittest %s", s.c_str());
    s.clear(); last = -99; for (int x = r.left - 3; x < r.right + 3; ++x) { int h = (int)p.SendMessage(WM_NCHITTEST, 0, MAKELPARAM(x, r.top + 10)); if (h != last) { char b[30]; sprintf(b, "%d:%d ", x - r.left, h); s += b; last = h; } } Log(" nchittest x %s", s.c_str());
}
static void Status(P& p, const char* t) {
    CRect r; p.GetWindowRect(r); Log("status %s %s", t, R(CRect(CPoint(0, 0), r.Size())).c_str());
    for (int sens : {0, 15, 40}) for (int k = 0; k < 4; ++k) {
        std::string s; int last = -99; bool hz = k < 2; int len = hz ? r.Width() : r.Height();
        for (int i = -60; i < len + 60; ++i) {
            CPoint q = hz ? CPoint(r.left + i, r.top + (k ? r.Height() / 2 : 5)) : CPoint(r.left + (k == 3 ? r.Width() / 2 : 5), r.top + i);
            int h = p.CDockablePane::GetDockingStatus(q, sens); if (h != last) { char b[30]; sprintf(b, "%d:%d ", i, h); s += b; last = h; } }
        Log(" sens%d line%d %s", sens, k, s.c_str());
    }
}
int main() {
    F* f = Start(); f->EnableDocking(CBRS_ALIGN_ANY); f->EnableAutoHidePanes(CBRS_ALIGN_ANY); f->ShowWindow(SW_SHOWNOACTIVATE);
    P a, b, c, d; names[&a] = "a"; names[&b] = "b"; names[&c] = "c"; ++quiet;
    a.Create(L"Pane a", f, CSize(200, 150), TRUE, 100, WS_CHILD | WS_VISIBLE | CBRS_LEFT);
    b.Create(L"Pane b", f, CSize(200, 150), FALSE, 101, WS_CHILD | WS_VISIBLE | CBRS_LEFT);
    c.Create(L"Pane c", f, CSize(200, 150), TRUE, 102, WS_CHILD | WS_VISIBLE | CBRS_LEFT);
    d.Create(L"Pane d", f, CSize(10, 10), TRUE, 103, WS_CHILD | WS_VISIBLE | CBRS_LEFT);
    --quiet; a.m_nBorderSize = 3; a.EnableGripper(TRUE); Scan(a, "a border 3"); Status(a, "border"); a.m_nBorderSize = 0; a.EnableGripper(TRUE);
    ++quiet; for (P* p : {&a, &b, &c}) p->EnableDocking(CBRS_ALIGN_ANY); f->DockPane(&a); --quiet;
    ++quiet; a.FloatPane(CRect(300, 300, 500, 450)); --quiet; Log("canminiframe %d null %d", b.CanAcceptMiniFrame(a.GetParentMiniFrame()), 0);
    ++quiet; c.FloatPane(CRect(500, 300, 700, 450)); --quiet;  Log("canminiframe a<-c %d c<-a %d a<-a %d b<-c %d b<-a %d, docked a %d c %d infl %d %d", a.CanAcceptMiniFrame(c.GetParentMiniFrame()), c.CanAcceptMiniFrame(a.GetParentMiniFrame()), a.CanAcceptMiniFrame(a.GetParentMiniFrame()), b.CanAcceptMiniFrame(c.GetParentMiniFrame()), b.CanAcceptMiniFrame(a.GetParentMiniFrame()), a.IsDocked(), c.IsDocked(), a.IsInFloatingMultiPaneFrameWnd(), b.IsInFloatingMultiPaneFrameWnd());
    a.SetControlBarStyle(AFX_CBRS_CLOSE);  Log("canminiframe a nofloat %d", b.CanAcceptMiniFrame(a.GetParentMiniFrame())); a.SetControlBarStyle(AFX_DEFAULT_DOCKING_PANE_STYLE);
    ++quiet; CDockablePane* t = nullptr; c.AttachToTabWnd(&a, DM_SHOW, TRUE, &t); --quiet; Log("%s cap a %d c %d tabs %d infl %d vis a %d c %d", W(t).c_str(), a.GetCaptionHeight(), c.GetCaptionHeight(), t->GetCaptionHeight(), a.IsInFloatingMultiPaneFrameWnd(), a.IsVisible(), c.IsVisible());
    Log("docked a %d c %d tab %d", a.IsDocked(), c.IsDocked(), t->IsDocked());
    a.EnableGripper(TRUE); a.Dump("gripper in tab");  Log("cap %d", a.GetCaptionHeight()); Scan(c, "tabbed c");
    ++quiet; b.Create(L"q", f, CSize(20, 20), TRUE, 77); --quiet; Log("b vis %d", b.IsVisible());
    b.ShowWindow(SW_HIDE); Log("b hidden vis %d", b.IsVisible()); f->ShowWindow(SW_HIDE); a.ShowWindow(SW_SHOW); Log("frame hidden a vis %d c vis %d", a.IsVisible(), c.IsVisible());
    P x; Log("no window: vis %d docked %d infl %d cap %d divider %p can %d", x.IsVisible(), x.IsDocked(), x.IsInFloatingMultiPaneFrameWnd(), x.GetCaptionHeight(), x.GetDefaultPaneDivider(), x.CanAutoHide());
    Done();
}
