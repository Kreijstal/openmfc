#include "mdi.h"
struct AreaS : CMDIClientAreaWnd { using CMDIClientAreaWnd::OnStyleChanging; using CMDIClientAreaWnd::CalcWindowRect; using CMDIClientAreaWnd::OnGetDragBounds; using CMDIClientAreaWnd::OnDragComplete; };
void Z(Frame& f, const char* w) { AreaX* a = AreaOf(f); std::string s; for (int i = 0; i < a->m_lstTabbedGroups.GetCount(); ++i) { CRect r = RP(G(f, i)->m_hWnd); char b[60]; sprintf(b, " " RF, RA(r)); s += b; } CMDIChildWnd* c = f.MDIGetActive(); L("%-24s%s rest %d active %s " RF, w, s.c_str(), a->m_nTotalResizeRest, N(c), RA(RP(c->m_hWnd))); }
void Bounds(Frame& f, int g) { CRect r(7, 7, 7, 7); LRESULT k = ::SendMessage(f.m_hWndMDIClient, AFX_WM_GETDRAGBOUNDS, (WPARAM)G(f, g), (LPARAM)&r); f.ScreenToClient(&r); L(" drag bounds of %d: %d " RF, g, (int)k, RA(r)); }
void Complete(Frame& f, int g, CRect r) { CRect s = r; ::MapWindowPoints(f.m_hWndMDIClient, 0, (POINT*)&s, 2); LRESULT k = ::SendMessage(f.m_hWndMDIClient, AFX_WM_ON_DRAGCOMPLETE, (WPARAM)G(f, g), (LPARAM)&s); char b[60]; sprintf(b, "complete %d " RF " %d", g, RA(r), (int)k); Z(f, b); }
START
for (int vert = 1; vert >= 0; --vert) { L("#### vert %d", vert); Frame f; f.Open(TRUE, 1000, 700); CMDITabInfo i; 
    L("off"); { CRect r(1, 2, 3, 4); L(" null bounds %d", (int)::SendMessage(f.m_hWndMDIClient, AFX_WM_GETDRAGBOUNDS, 0, (LPARAM)&r)); }
    f.EnableMDITabbedGroups(TRUE, i);
    Child* c[8]; const char* n[] = { "A","B","C","D","E","F" }; for (int k = 0; k < 6; ++k) { c[k] = new Child(n[k]); c[k]->Open(f); } Upd(f); AreaX* a = AreaOf(f);
    Bounds(f, 0); a->MDITabNewGroup(vert); Bounds(f, 0); Bounds(f, 1); a->SetActiveTab(c[0]->m_hWnd); f.MDIActivate(c[0]); a->MDITabNewGroup(vert); for (int g = 0; g < 3; ++g) Bounds(f, g);
    CRect r = RP(G(f, 0)->m_hWnd); Z(f, "start"); if (vert) r.right += 57; else r.bottom += 57; Complete(f, 0, r); Bounds(f, 0); Bounds(f, 1); r = RP(G(f, 1)->m_hWnd); if (vert) r.right -= 33; else r.bottom -= 33; Complete(f, 1, r); r = RP(G(f, 1)->m_hWnd); if (vert) r.right = r.left + 3; else r.bottom = r.top + 3; Complete(f, 1, r); r = RP(G(f, 0)->m_hWnd); if (vert) r.right = 5000; else r.bottom = 5000; Complete(f, 0, r); r = RP(G(f, 2)->m_hWnd); r.right -= 10; r.bottom -= 10; Complete(f, 2, r); f.RecalcLayout(); Z(f, "recalc"); f.SetWindowPos(0, 0, 0, 1000, 700, SWP_NOZORDER); Z(f, "same size"); a->UpdateMDITabbedGroups(TRUE); Z(f, "upd"); f.SetWindowPos(0, 0, 0, 900, 600, SWP_NOZORDER); Z(f, "smaller"); f.SetWindowPos(0, 0, 0, 1000, 700, SWP_NOZORDER); Z(f, "back");
    CRect g0 = RP(G(f, 0)->m_hWnd), g1 = RP(G(f, 1)->m_hWnd); a->CalcWindowRectForMDITabbedGroups(&(r = CRect(10, 20, 510, 420)), 0); Z(f, "calc groups"); L("  out " RF, RA(r)); r = CRect(10, 20, 510, 420); ((AreaS*)a)->CalcWindowRect(&r, 0); Z(f, "calc"); L("  out " RF, RA(r)); r = CRect(10, 20, 510, 420); ((AreaS*)a)->CalcWindowRect(&r, 1); L("  outside " RF, RA(r));
    f.DestroyWindow(); }
for (int mode = 0; mode < 3; ++mode) { L("#### styles mode %d", mode); Frame f; f.Open(TRUE, 1000, 700); CMDITabInfo i; if (mode == 1) f.EnableMDITabs(TRUE, FALSE, CMFCTabCtrl::LOCATION_TOP); if (mode == 2) f.EnableMDITabbedGroups(TRUE, i); auto* a = (AreaS*)AreaOf(f);
    for (int s = 0; s < 3; ++s) { if (s == 1) { (new Child("A"))->Open(f); Upd(f); } if (s == 2) f.MDIMaximize(f.MDIGetActive());
      for (int t : { GWL_STYLE, GWL_EXSTYLE }) { STYLESTRUCT y{ 0x56000001 | WS_BORDER, 0x56000001 | WS_BORDER | WS_EX_CLIENTEDGE }; a->SendMessage(WM_STYLECHANGING, t, (LPARAM)&y); L(" state %d changing %d: %x -> %x keep %d ex %x", s, t, y.styleOld, y.styleNew, PRIV(*a, IsKeepClientEdge)(), a->GetExStyle()); } 
      a->ModifyStyleEx(0, WS_EX_CLIENTEDGE, SWP_FRAMECHANGED); L("  after add %x", a->GetExStyle()); a->ModifyStyleEx(WS_EX_CLIENTEDGE, 0, SWP_FRAMECHANGED); L("  after remove %x", a->GetExStyle());
      CRect r(10, 20, 510, 420); a->CalcWindowRect(&r, 0); L("  calc " RF, RA(r)); a->CalcWindowRect(&(r = CRect(10, 20, 510, 420)), 1); L("  calc 1 " RF, RA(r)); f.RecalcLayout(); }
    f.DestroyWindow(); }
FINISH
