#define LOGL 0
#include "logged.h"
void Fill(Fx& x) { int l = g_log; g_log = 0; x.m->AddPane(x.a); x.m->InsertPane(x.b, x.a, CBRS_ALIGN_LEFT); x.m->InsertPane(x.c, x.a, CBRS_ALIGN_BOTTOM); int i = 0; for (POSITION p = x.m->m_lstSliders.GetHeadPosition(); p;) { auto s = x.m->m_lstSliders.GetNext(p); g_names[s] = i++ ? "s2" : "s1"; } g_log = l; }
void Map(Man* m, CPoint o, int sens, int ex, CRect area, CSize step) {
    P("map s%d e%d\n", sens, ex); for (int y = area.top; y < area.bottom; y += step.cy) { std::string s; for (int x = area.left; x < area.right; x += step.cx) { BOOL t = 0, c = 0; auto r = m->PaneFromPoint(o + CPoint(x, y), sens, ex, t, c); char ch = r ? N(r)[0] : '.'; if (c) ch = toupper(ch); if (t) ch = '#'; s += ch; } P("%4d %s\n", y, s.c_str()); }
}
void Run() {
    F = new Frame; F->ShowWindow(SW_SHOW); CPaneDivider::m_pSliderRTC = RUNTIME_CLASS(Div);
    { Fx x = New("always null?", false), y = New("y", true, F, "n"); Fill(x); for (Pane* p : {x.a, x.b, x.c}) P("%s ", N(p->Def())); x.m->SetDefaultPaneDividerForPanes(y.def); for (Pane* p : {x.a, x.b, x.c}) P("%s ", N(p->Def())); x.a->SetDefaultPaneDivider(y.def->m_hWnd);  for (Pane* p : {x.a, x.b, x.c}) P("%s ", N(p->Def())); x.m->SetDefaultPaneDividerForPanes(y.def); for (Pane* p : {x.a, x.b, x.c}) P("%s ", N(p->Def())); P("m def %s\n", N(x.m->m_pDefaultSlider)); }
    { Fx x = New("points", true); Fill(x); x.m->InsertPane(x.d, x.c, CBRS_ALIGN_RIGHT); CRect o; F->GetClientRect(o); F->ClientToScreen(o); P("cap %d\n", x.a->GetCaptionHeight());
      for (int s : {0, 5, 30, -5}) for (int e = 0; e < 2; e++) Map(x.m, o.TopLeft(), s, e, CRect(-44, -42, 250, 350), CSize(8, 12));
      int n = 0; std::map<UINT, int> r; for (int yy = -50; yy < 800; yy += 6) for (int xx = -50; xx < 1000; xx += 6) { CPane* p = nullptr; POSITION pos = 0; r[x.m->FindPane(CPoint(xx, yy), &p, pos)]++; if (p || pos) n++; r[x.m->FindPane(CRect(xx, yy, xx + 40, yy + 90), &p, pos)]++; if (p || pos) n++; } for (auto& i : r) P("%x:%d ", i.first, i.second); P("set %d\n", n);
      { CPane* p = nullptr; POSITION pos = 0; P("bar rect %s\n", R(x.a->m_rectBar).c_str()); } }
}
