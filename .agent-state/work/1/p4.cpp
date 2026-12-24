#include "dock.h"
App app;
int main() { Start(); auto* f = MakeFrame(); auto* s = new LogSite; g_names[s] = "S"; s->Create(CBRS_ALIGN_TOP | WS_VISIBLE | WS_CHILD, CRect(0, 0, 600, 0), f, 0, 0);
  Bar b[4]; for (int i = 0; i < 4; ++i) b[i].Make(f, 100 + i, 80 + i * 10, 20 + i * 2);
  DO(b[0].SetVirtualRect(CRect(1,2,3,4),0)); printf("%s\n", R(X(&b[0])->m_rectVirtual));
  DO(b[0].PrepareToDock(s, DM_MOUSE));
  CRect r(10,20,300,60); HDWP h = 0; DO(b[1].MovePane(r, TRUE, h)); DO(b[2].MoveByAlignment(CBRS_ALIGN_TOP, 4)); DO(b[2].StretchPaneDeferWndPos(40, h));
  DO(b[2].OnBeforeChangeParent(s, 0)); DO(b[2].OnAfterChangeParent(f)); DO(b[2].UpdateVirtualRect()); DO(b[3].SaveState(L"x", 3)); DO(b[0].RecalcLayout()); DO(b[0].DockPane(s, 0, DM_STANDARD));
  DONE; }
