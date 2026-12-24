#include "dock.h"
App app;
int main() { Start(); auto* f = MakeFrame();  auto* s = new LogSite; g_names[s] = "S";
  printf("id %u\n", X(s)->m_nDockBarID);
  DO(s->Create(CBRS_ALIGN_TOP | WS_VISIBLE | WS_CHILD, CRect(0, 0, 600, 0), f, 0, 0));
  printf("ctl %d class? style %x ex %x m_dwStyle %x cbs %x vis %d docksite %s\n", s->GetDlgCtrlID(), s->GetStyle(), s->GetExStyle(), X(s)->m_dwStyle, X(s)->m_dwControlBarStyle, X(s)->m_bVisible, Nm(X(s)->m_pDockSite));
  Dump(s, "created");
  Bar b[4]; for (int i = 0; i < 4; ++i) b[i].Make(f, 100 + i, 80 + i * 10, 20 + i * 2);
  DO(s->DockPane(&b[0], DM_UNKNOWN, 0)); Dump(s, "0");
  DO(s->DockPane(&b[1], DM_STANDARD, 0)); Dump(s, "1");
  CRect r(200, 3, 290, 25); f->ClientToScreen(r);
  DO(s->DockPane(&b[2], DM_RECT, r)); Dump(s, "2");
  DO(s->DockPaneLeftOf(&b[3], &b[0])); Dump(s, "3");
  DONE; }
