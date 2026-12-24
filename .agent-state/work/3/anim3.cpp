#include "spy.h"
PROBE_APP
struct AP : SpyPopup { int n = 0; LRESULT WindowProc(UINT m, WPARAM w, LPARAM l) override { auto r = SpyPopup::WindowProc(m, w, l); if (m == WM_TIMER && w == 0xec15) { ++n; if (m_bAnimationIsDone) printf("done after %d: %dx%d\n", n, m_AnimSize.cx, m_AnimSize.cy); } return r; } };
void Run() { auto* f = NewFrame(); CMFCPopupMenu::SetAnimationSpeed(10); for (int n : {1, 3, 10, 40}) for (int t : {1, 2, 3}) for (int y : {100, 1000}) { CMFCPopupMenu::SetAnimationType((CMFCPopupMenu::ANIMATION_TYPE)t); g_quiet = true; auto* p = new AP; p->Create(f, 100, y, LongMenu(n)); printf("n %d type %d y %d ", n, t, y); Pump(700); p->SendMessage(WM_CLOSE); Pump(5); }
  // the pictures of the animation: rows and columns that already show the menu
  for (int t : {1, 2}) for (int y : {100, 1000}) { CMFCPopupMenu::SetAnimationSpeed(200); CMFCPopupMenu::SetAnimationType((CMFCPopupMenu::ANIMATION_TYPE)t); auto* p = new AP; p->Create(f, 100, y, LongMenu(8)); p->UpdateWindow(); Pump(480); CClientDC dc(p); printf("type %d y %d anim %dx%d column 20:", t, y, p->m_AnimSize.cx, p->m_AnimSize.cy); CRect c; p->GetClientRect(c); int last = -1; for (int i = 0; i < c.bottom; ++i) { int k = dc.GetPixel(1, i); if (k != last) { printf(" %d=%06x", i, k); last = k; } } printf(" row 40:"); last = -1; for (int i = 0; i < c.right; ++i) { int k = dc.GetPixel(i, y == 100 ? 15 : c.bottom - 15); if (k != last) { printf(" %d=%06x", i, k); last = k; } } puts(""); p->SendMessage(WM_CLOSE); Pump(5); }
}
PROBE_MAIN()
