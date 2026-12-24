#include "mdi.h"
LRESULT g_last = -1; std::string g_l;
LRESULT CALLBACK Cap(HWND h, UINT m, WPARAM w, LPARAM l, UINT_PTR, DWORD_PTR) { LRESULT r = DefSubclassProc(h, m, w, l); if (m == AFX_WM_ON_TABGROUPMOUSEMOVE) { g_last = r; char b[60]; sprintf(b, "%d,%d", (short)LOWORD(l), (short)HIWORD(l)); g_l = b; } return r; }
void Scan(Frame& f, CMFCTabCtrl* t, const char* w, bool alongX, int fixed, int lo, int hi) {
  AreaX* a = AreaOf(f); L("scan %s %s fixed %d", w, alongX ? "x" : "y", fixed); std::string last; int from = lo, v = lo;
  for (v = lo; v <= hi + 1; ++v) { std::string s = "end"; if (v <= hi) { CPoint p = alongX ? CPoint(v, fixed) : CPoint(fixed, v); ::MapWindowPoints(f.m_hWndMDIClient, t->m_hWnd, &p, 1); g_last = -1; Mouse(t, WM_MOUSEMOVE, p); CRect n = a->m_rectNewTabGroup; if (!n.IsRectEmpty()) ::MapWindowPoints(0, f.m_hWndMDIClient, (POINT*)&n, 2); char b[100]; HCURSOR c = ::GetCursor(); sprintf(b, "%d rect " RF " vert %d cur %s cap %d", (int)g_last, RA(n), n.IsRectEmpty() ? 0 : a->m_bNewVericalGroup, c == ::LoadCursor(0, IDC_ARROW) ? "arrow" : c == ::LoadCursor(0, IDC_NO) ? "no" : "other", ::GetCapture() == t->m_hWnd); s = b; }
    if (s != last) { if (last.size()) L("   %d..%d: %s", from, v - 1, last.c_str()); last = s; from = v; } } }
void All(Frame& f, int g, const char* w) { S(f, w); CRect c; ::GetClientRect(f.m_hWndMDIClient, c); CMFCTabCtrl* t = G(f, g); SetWindowSubclass(f.m_hWndMDIClient, Cap, 5, 0); t->EnableTabSwap(FALSE); Mouse(t, WM_LBUTTONDOWN, TabMid(t, t->GetActiveTab()));
  for (int i = 0; i < AreaOf(f)->m_lstTabbedGroups.GetCount(); ++i) { CRect r = RP(G(f, i)->m_hWnd); Scan(f, t, "header row", true, G(f, i)->GetLocation() ? r.top + 10 : r.bottom - 10, -10, c.right + 10); Scan(f, t, "mid row", true, r.CenterPoint().y, -10, c.right + 10); Scan(f, t, "mid column", false, r.CenterPoint().x, -10, c.bottom + 20); } Scan(f, t, "corner x", true, c.bottom - 5, -10, c.right + 10); Scan(f, t, "corner y", false, c.right - 10, -10, c.bottom + 10);
  { CPoint p(100, 100); Mouse(t, WM_MOUSEMOVE, p); L(" tab point 100,100 -> l %s", g_l.c_str()); }
  t->SendMessage(WM_CANCELMODE); RemoveWindowSubclass(f.m_hWndMDIClient, Cap, 5); }
