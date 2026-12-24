#include "dp.h"
static void All(const char* t, std::vector<P*> v) { std::string s; for (P* p : v) if (p->m_hWnd) s += N(p) + "=" + W(p->GetParent()) + R(p->Bounds()) + (p->IsWindowVisible() ? "" : "-") + " cap" + std::to_string(p->GetCaptionHeight()) + "  "; Log("%s: %s", t, s.c_str()); }
int main() { F* f = Start(); f->EnableDocking(CBRS_ALIGN_ANY); f->EnableAutoHidePanes(CBRS_ALIGN_ANY); f->ShowWindow(SW_SHOWNOACTIVATE); ++quiet; P a, b, c, d; int i = 0; std::vector<P*> v{&a, &b, &c, &d};
    for (P* p : v) { char n[2] = {char('a' + i), 0}; names[p] = n; p->Create(CString(n), f, CSize(100 + 10 * i, 90), TRUE, 200 + i, WS_CHILD | WS_VISIBLE | CBRS_LEFT | CBRS_FLOAT_MULTI); p->EnableDocking(CBRS_ALIGN_ANY); ++i; }
    auto say = [&](const char* t) { Pump(); --quiet; All(t, v); ++quiet; };
    f->DockPane(&a); b.DockToWindow(&a, CBRS_ALIGN_BOTTOM); c.DockToFrameWindow(CBRS_ALIGN_RIGHT); d.DockToWindow(&c, CBRS_ALIGN_TOP); say("docked");
    a.FloatPane(CRect(300, 300, 500, 450)); say("float a"); a.DockToRecentPos(); say("recent a");
    b.FloatPane(CRect(300, 300, 500, 450)); say("float b"); b.DockToFrameWindow(CBRS_ALIGN_TOP); say("b top");
    a.ShowPane(FALSE, FALSE, FALSE); say("a hidden"); a.ShowPane(TRUE, FALSE, TRUE); say("a shown");
    d.SetAutoHideMode(TRUE, CBRS_ALIGN_RIGHT); PumpFor(400); say("d ah"); d.Slide(TRUE); PumpFor(300); say("d out"); d.ToggleAutoHide(); PumpFor(100); say("d pinned");
    CDockablePane* t = nullptr; d.AttachToTabWnd(&c, DM_SHOW, TRUE, &t); names[t] = "tabs"; say("tabbed"); --quiet; Log("tabs %s cap %d", R(((P*)t)->Bounds()).c_str(), t->GetCaptionHeight()); ++quiet; d.FloatPane(CRect(300, 300, 500, 450)); say("float d"); c.DockToWindow(&d, CBRS_ALIGN_BOTTOM); say("c to d");  d.DockToFrameWindow(CBRS_ALIGN_BOTTOM); say("d bottom");
    b.DestroyWindow(); say("b gone"); f->SetWindowPos(0, 0, 0, 700, 500, SWP_NOMOVE); say("size"); a.RemoveFromDefaultPaneDivider(); f->RecalcLayout(); say("a removed");
    CPaneDivider* dv = d.GetDefaultPaneDivider(); HWND h = dv->m_hWnd; d.DestroyWindow(); f->RecalcLayout(); say("d gone"); --quiet; Log("divider alive %d", ::IsWindow(h) && ::IsWindowVisible(h)); Done(); }
