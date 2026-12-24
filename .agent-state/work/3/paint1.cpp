#include "spy.h"
#include <afxvisualmanagerofficexp.h>
#include <afxvisualmanageroffice2003.h>
#include <functional>
PROBE_APP
struct VmDefault : SpyManagerT<CMFCVisualManager> { DECLARE_DYNCREATE(VmDefault) }; IMPLEMENT_DYNCREATE(VmDefault, CMFCVisualManager)
struct Vm2003 : SpyManagerT<CMFCVisualManagerOffice2003> { DECLARE_DYNCREATE(Vm2003) }; IMPLEMENT_DYNCREATE(Vm2003, CMFCVisualManagerOffice2003)
SpyFrame* f;
struct PP : SpyPopup { PP() : SpyPopup("p") {} void DoPaint(CDC* dc) override { DcState{dc}.Print(); SpyPopup::DoPaint(dc); } };
void Case(const char* n, std::function<void(SpyPopup&)> pre, HMENU m = SampleMenu(0), int y = 100) {
    g_quiet = true; auto* p = new PP; if (pre) pre(*p); p->Create(f, 100, y, m); g_quiet = false; Section(n); ::UpdateWindow(p->m_hWnd); Pump(30); Geo(n, *p); Log("-- again"); p->RedrawWindow(0, 0, RDW_INVALIDATE | RDW_UPDATENOW); 
    CRect w; ::GetWindowRect(p->m_hWnd, w); static const char* const areas[] = {"M", "R", "B", "L", "o", "T"}; std::string s; int last = -2; for (int x = w.left - 1; x <= w.right; ++x) { int a = p->CheckArea(CPoint(x, w.top + 40)); if (a != last) { char b[30]; sprintf(b, " %d:%s", x - w.left, areas[a]); s += b; last = a; } } s += " |"; last = -2;
    for (int y2 = w.top - 1; y2 <= w.bottom; ++y2) { int a = p->CheckArea(CPoint(w.left + 40, y2)); if (a != last) { char b[30]; sprintf(b, " %d:%s", y2 - w.top, areas[a]); s += b; last = a; } } s += " |"; last = -2;
    for (int k = -1; k <= 12; ++k) { int a = p->CheckArea(CPoint(w.right - k, w.bottom - k)); if (a != last) { char b[30]; sprintf(b, " -%d:%s", k, areas[a]); s += b; last = a; } }
    s += " |"; for (CPoint c : {CPoint(w.right - 2, w.top + 2), CPoint(w.right - 2, w.top + 8), CPoint(w.left + 2, w.bottom - 2), CPoint(w.left + 8, w.bottom - 2), CPoint(w.right - 7, w.bottom - 2), CPoint(w.right - 2, w.bottom - 7)}) { s += " "; s += areas[p->CheckArea(c)]; }
    Log("areas%s", s.c_str());
    for (CPoint c : {CPoint(5, 5), CPoint(5, w.Height() - 10), CPoint(w.Width() - 10, w.Height() - 10), CPoint(w.Width() - 3, 30), CPoint(w.Width() / 2, w.Height() - 10), CPoint(1, 1)}) { CPoint q = c + w.TopLeft(); printf("hit(%d,%d)=%d ", c.x, c.y, (int)p->SendMessage(WM_NCHITTEST, 0, MAKELPARAM(q.x, q.y))); } puts("");
    g_quiet = true; p->SendMessage(WM_CLOSE); Pump(20); g_quiet = false;
}
void Run() {
    printf("statics: anim %d nosys %d speed %u sound %u tools %d select %d force %d shadow %d focus %d min %d\n", CMFCPopupMenu::GetAnimationType(), CMFCPopupMenu::GetAnimationType(TRUE), CMFCPopupMenu::GetAnimationSpeed(), CMFCPopupMenu::IsMenuSound(), CMFCPopupMenu::IsAlwaysShowEmptyToolsEntry(), CMFCPopupMenu::IsSendMenuSelectMsg(), CMFCPopupMenu::GetForceShadow(), CMFCMenuBar::IsMenuShadows(), CMFCPopupMenu::GetForceMenuFocus(), SpyPopup::m_nMinWidth);
    for (UINT s : {0u, 1u, 200u, 201u, 5000u}) { CMFCPopupMenu::SetAnimationSpeed(s); printf("speed %u -> %u\n", s, CMFCPopupMenu::GetAnimationSpeed()); }
    f = NewFrame();
    for (int vm = 0; vm < 2; ++vm) {
        CMFCVisualManager::SetDefaultManager(vm ? RUNTIME_CLASS(Vm2003) : RUNTIME_CLASS(VmDefault)); printf("##### manager %d\n", vm);
        Case("plain", {}); if (vm) { Case("logo top", [](SpyPopup& p) { p.EnableMenuLogo(20, CMFCPopupMenu::MENU_LOGO_TOP); }); continue; }
        for (int o = 0; o < 4; ++o) Case("logo", [o](SpyPopup& p) { p.EnableMenuLogo(20, (CMFCPopupMenu::LOGO_LOCATION)o); });
        Case("long", {}, LongMenu(80)); Case("resize", [](SpyPopup& p) { p.EnableResize(CSize(20, 20)); }); Case("vresize", [](SpyPopup& p) { p.EnableVertResize(20); }); Case("resize top", [](SpyPopup& p) { p.EnableResize(CSize(20, 20)); }, SampleMenu(0), 1000);
        Case("resize + logo bottom", [](SpyPopup& p) { p.EnableResize(CSize(20, 20)); p.EnableMenuLogo(20, CMFCPopupMenu::MENU_LOGO_BOTTOM); }); Case("resize top + logo top", [](SpyPopup& p) { p.EnableResize(CSize(20, 20)); p.EnableMenuLogo(20, CMFCPopupMenu::MENU_LOGO_TOP); }, SampleMenu(0), 1000);
        Case("noforce", [](SpyPopup& p) { CMFCPopupMenu::SetForceShadow(FALSE); }); CMFCPopupMenu::SetForceShadow(TRUE); CMFCMenuBar::EnableMenuShadows(FALSE); Case("noshadow", {}); CMFCMenuBar::EnableMenuShadows(TRUE);
    }
}
PROBE_MAIN()
