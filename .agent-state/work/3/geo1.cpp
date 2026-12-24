#include "spy.h"
#include <functional>
PROBE_APP
SpyFrame* f;
void Case(const char* n, int x, int y, HMENU m, std::function<void(SpyPopup&)> pre = {}, CWnd* parent = (CWnd*)1, bool pump = false) {
    g_quiet = true; auto* p = new SpyPopup; if (pre) pre(*p);
    BOOL ok = 0; try { ok = p->Create(parent == (CWnd*)1 ? f : parent, x, y, m); } catch (CException* e2) { g_quiet = false; Log("%s: exception %s", n, e2->GetRuntimeClass()->m_lpszClassName); e2->Delete(); g_quiet = true; } if (pump) Pump(100); g_quiet = false;
    if (!ok) { Log("%s: Create failed hwnd %d", n, p->m_hWnd != 0); }
    Geo(n, *p); g_quiet = true; if (p->m_hWnd) p->SendMessage(WM_CLOSE); g_quiet = false; Pump();
}
void Run() {
    f = NewFrame(); printf("screen %dx%d\n", GetSystemMetrics(0), GetSystemMetrics(1)); int W = GetSystemMetrics(0), H = GetSystemMetrics(1);
    
#define s SampleMenu(0)
#define l LongMenu(80)
#define e CreatePopupMenu()

    Case("plain", 100, 100, s);
    Case("neg", -50, -70, s); Case("zero", 0, 0, s); Case("-1,-1", -1, -1, s);
    Case("right", W - 60, 100, s); Case("bottom", 100, H - 60, s); Case("corner", W - 60, H - 60, s); Case("beyond", W + 100, H + 100, s);
    Case("right exact", W - 142, 100, s); Case("right exact-6", W - 136, 100, s); Case("bottom exact", 100, H - 130, s); Case("bottom exact-6", 100, H - 124, s);
    Case("ralign", 400, 100, s, [](SpyPopup& p) { p.SetRightAlign(); }); Case("ralign left", 50, 100, s, [](SpyPopup& p) { p.SetRightAlign(); });
    Case("ralign corner", 50, H - 20, s, [](SpyPopup& p) { p.SetRightAlign(); });
    Case("empty", 100, 100, e); Case("null", 100, 100, nullptr); Case("bad", 100, 100, (HMENU)0x1234); Case("null-1", -1, -1, nullptr);
    Case("long", 100, 100, l); Case("long0", 100, 0, l); Case("long bottom", 100, H - 100, l); Case("long pumped", 100, 100, l, {}, (CWnd*)1, true);
     Case("no parent", 100, 100, s, {}, nullptr); 
    Case("child parent", 100, 100, s, {}, CWnd::FromHandle(GetDesktopWindow()));
    for (int w : {-5, 0, 1, 40, 80, 131, 132, 133, 300}) { char b[30]; sprintf(b, "maxw %d", w); Case(b, 100, 100, s, [w](SpyPopup& p) { p.SetMaxWidth(w); }); }
    for (int o = 0; o < 4; ++o) for (int w : {20, 200}) { char b[30]; sprintf(b, "logo %d/%d", w, o); Case(b, 100, 100, s, [=](SpyPopup& p) { p.EnableMenuLogo(w, (CMFCPopupMenu::LOGO_LOCATION)o); }); }
    Case("logo long", 100, 100, l, [](SpyPopup& p) { p.EnableMenuLogo(20, CMFCPopupMenu::MENU_LOGO_TOP); });
    Case("logo 0", 100, 100, s, [](SpyPopup& p) { p.EnableMenuLogo(0); }); Case("logo -5", 100, 100, s, [](SpyPopup& p) { p.EnableMenuLogo(-5); });
    for (CSize z : {CSize(0, 0), CSize(10, 10), CSize(200, 50), CSize(50, 200), CSize(300, 300), CSize(0, 20), CSize(200, 0)}) { char b[40]; sprintf(b, "resize %dx%d", z.cx, z.cy); Case(b, 100, 100, s, [=](SpyPopup& p) { p.EnableResize(z); }); }
    for (int z : {0, 1, 50, 200}) { char b[40]; sprintf(b, "vresize %d", z); Case(b, 100, 100, s, [=](SpyPopup& p) { p.EnableVertResize(z); }); }
    Case("resize long", 100, 100, l, [=](SpyPopup& p) { p.EnableResize(CSize(50, 50)); }); Case("resize bottom", 100, H - 60, s, [=](SpyPopup& p) { p.EnableResize(CSize(50, 50)); });
    Case("noforce", 100, 100, s, [](SpyPopup&) { CMFCPopupMenu::SetForceShadow(FALSE); }); CMFCPopupMenu::SetForceShadow(TRUE);
    CMFCMenuBar::EnableMenuShadows(FALSE); Case("noshadows", 100, 100, s); Case("noshadows right", W - 136, 100, s); CMFCMenuBar::EnableMenuShadows(TRUE);
}
PROBE_MAIN()
