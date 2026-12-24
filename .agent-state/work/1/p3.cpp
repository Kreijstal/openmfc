#include "dock.h"
App app; Frame* f; int sn = 0, bn = 100;
LogSite* NewSite(DWORD al) { auto* s = new LogSite; char b[8]; sprintf(b, "S%d", ++sn); g_names[s] = b; s->Create(al | WS_VISIBLE | WS_CHILD, CRect(0, 0, 0, 0), f, 0, 0); return s; }
Bar* NewBar(int cx, int cy, CRect at = CRect(0, 0, 0, 0)) { auto* b = new Bar; b->Make(f, bn++, cx, cy); b->m_quiet = true; if (!at.IsRectNull()) b->SetWindowPos(0, at.left, at.top, at.Width(), at.Height(), SWP_NOZORDER, 0); b->m_quiet = false; return b; }
#define ON(t, x) (printf("# %s\n", t), g_log = true, (void)(x), g_log = false)
int main() { Start(); f = MakeFrame();
  for (DWORD al : {CBRS_ALIGN_TOP, CBRS_ALIGN_LEFT}) { auto* s = NewSite(al); bool v = al == CBRS_ALIGN_LEFT;
    CRect a(300, 200, 370, 226);
    Bar* b0 = NewBar(70, 26, a); ON("std", s->DockPane(b0, DM_STANDARD, 0));
    CRect g(150, 5, 250, 50); f->ClientToScreen(g); Bar* b1 = NewBar(60, 20, CRect(250, 200, 310, 220)); ON("rect at 150,5", s->DockPane(b1, DM_RECT, g)); Dump(s, "a");
    g = CRect(40, 150, 140, 170); f->ClientToScreen(g); Bar* b2 = NewBar(50, 20, CRect(250, 200, 300, 220)); ON("rect 40,150 outside", s->DockPane(b2, DM_RECT, g)); Dump(s, "b");
    g = CRect(-40, -30, 140, -10); f->ClientToScreen(g); Bar* b3 = NewBar(55, 20, CRect(250, 200, 300, 220)); ON("rect before", s->DockPane(b3, DM_RECT, g)); Dump(s, "c");
    g = v ? CRect(5, 200, 60, 220) : CRect(200, 5, 255, 25); f->ClientToScreen(g); Bar* b4 = NewBar(55, 20, CRect(250, 200, 300, 220)); ON("mouse", s->DockPane(b4, DM_MOUSE, g)); Dump(s, "d");
    CPoint c = v ? CPoint(5, 250) : CPoint(250, 5); f->ClientToScreen(&c); ::SetCursorPos(c.x, c.y); Bar* b5 = NewBar(55, 20, CRect(250, 200, 300, 220)); ON("mouse with cursor", s->DockPane(b5, DM_MOUSE, 0)); Dump(s, "e");
    Bar* b6 = NewBar(55, 20, CRect(250, 200, 300, 220)); X(b6)->m_rectDragImmediate = g; ON("mouse, drag rect", s->DockPane(b6, DM_MOUSE, 0)); Dump(s, "f");
    Bar* b7 = NewBar(55, 20, CRect(250, 200, 300, 220)); ON("recent", s->DockPane(b7, DM_RECT, 0)); Dump(s, "g");
    Bar* b8 = NewBar(55, 20, CRect(250, 200, 300, 220)); ON("dbl", s->DockPane(b8, DM_DBL_CLICK, 0)); Dump(s, "h");
    Bar* b9 = NewBar(55, 20, CRect(250, 200, 300, 220)); ON("unk rect", s->DockPane(b9, DM_UNKNOWN, g)); Dump(s, "i");
    Bar* b10 = NewBar(55, 20, CRect(250, 200, 300, 220)); ON("std rect", s->DockPane(b10, DM_STANDARD, g)); Dump(s, "i");
    ON("left", s->DockPaneLeftOf(b10, b0)); Dump(s, "l");
    ON("left same row", s->DockPaneLeftOf(b0, b10)); Dump(s, "m");
    Bar* b11 = NewBar(55, 20, CRect(250, 200, 300, 220)); ON("left of undocked", s->DockPaneLeftOf(b10, b11)); Dump(s, "n");
  }
  DONE; }
