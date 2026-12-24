#define LOGL 0
#include "logged.h"
void Fill(Fx& x) { int l = g_log; g_log = 0; x.m->AddPane(x.a); x.m->InsertPane(x.b, x.a, CBRS_ALIGN_LEFT); x.m->InsertPane(x.c, x.a, CBRS_ALIGN_BOTTOM); int i = 0; for (POSITION p = x.m->m_lstSliders.GetHeadPosition(); p;) { auto s = x.m->m_lstSliders.GetNext(p); g_names[s] = i++ ? "s2" : "s1"; } g_log = l; }
struct WM_ : LM { void GetWindowRect(CRect& r) const override { P("gwr %s\n", R(r).c_str()); r = CRect(10, 20, 110, 220); } };
unsigned g_s = 7; int rnd(int a, int b) { g_s = g_s * 1103515245 + 12345; return a + (int)((g_s >> 8) % (unsigned)(b - a + 1)); }
void Run() {
    F = new Frame; F->ShowWindow(SW_SHOW); CPaneDivider::m_pSliderRTC = RUNTIME_CLASS(Div);
    { WM_ w; w.Create(F, nullptr); CRect r(1, 2, 3, 4); w.GetAvailableSpace(r); P("avail %s\n", R(r).c_str()); Div* d = new Div(TRUE, F); w.m_pDefaultSlider = d; for (int s = 1; s < 3; s++) { d->m_dwDividerStyle = s; r = CRect(1, 2, 3, 4); w.GetAvailableSpace(r); P("avail %s\n", R(r).c_str()); } }
    { WM_ w; w.Create(F, nullptr); CRect o; F->GetClientRect(o); F->ClientToScreen(o); struct G : WM_ { CRect g; void GetWindowRect(CRect& r) const override { r = g; } }; G g; g.Create(F, nullptr); 
      auto one = [&](const char* t, CRect whole, std::initializer_list<CRect> panes, bool hide = false) { g.m_lstControlBars.RemoveAll(); int i = 0; static int n = 5000; whole.OffsetRect(o.TopLeft()); g.g = whole; std::vector<Pane*> v; for (CRect q : panes) { int l = g_log; g_log = 0; Pane* p = Mk("z", F, n++, q); if (hide) p->CWnd::ShowWindow(SW_HIDE); g.AddPaneToList(p); v.push_back(p); g_log = l; } CRect r; g.GetAvailableSpace(r); if (!r.IsRectNull()) F->ScreenToClient(r); P("space %s: %s\n", t, R(r).c_str()); for (auto p : v) p->DestroyWindow(); };
      CRect W(10, 10, 210, 310); CRect Le(10, 10, 60, 310), T(10, 10, 210, 60), M(50, 50, 100, 100), M2(120, 120, 150, 150), RR(160, 10, 210, 310), C(10, 10, 100, 100), O(300, 10, 400, 100);
      one("L", W, {Le}); one("L M", W, {Le, M}); one("M L", W, {M, Le}); one("M M2", W, {M, M2}); one("L RR", W, {Le, RR}); one("L T", W, {Le, T}); one("T L", W, {T, Le}); one("O O", W, {O, O}); one("M O", W, {M, O}); one("L O", W, {Le, O}); one("O L", W, {O, Le}); one("L L", W, {Le, Le}); one("M M M", W, {M, M, M}); one("L T(cut)", W, {Le, CRect(60, 10, 210, 60)}); one("M L T", W, {M, Le, T}); one("C C", W, {C, C}); one("L RR T", W, {Le, RR, T}); }
}
