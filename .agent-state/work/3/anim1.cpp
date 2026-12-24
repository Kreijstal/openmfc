#include "spy.h"
#include <functional>
PROBE_APP
struct VmDefault : SpyManagerT<CMFCVisualManager> { DECLARE_DYNCREATE(VmDefault) }; IMPLEMENT_DYNCREATE(VmDefault, CMFCVisualManager)
SpyFrame* f;
struct AP : SpyPopup { AP() : SpyPopup("p") {} int n = 0; 
  void St(const char* w) { Log("%s anim %dx%d right %d down %d done %d fade %d shown %d bits %d%d%d bmp %d%d%d size %dx%d shadow %d", w, m_AnimSize.cx, m_AnimSize.cy, m_bIsAnimRight, m_bIsAnimDown, m_bAnimationIsDone, m_iFadePercent, m_bShown, m_cFadeSrcBits != 0, m_cFadeDstBits != 0, m_cFadeTmpBits != 0, m_bmpScreenSrc.m_hObject != 0, m_bmpScreenDst.m_hObject != 0, m_bmpScreenTmp.m_hObject != 0, [&]{ CRect r; ::GetWindowRect(m_hWnd, r); return r.Width(); }(), [&]{ CRect r; ::GetWindowRect(m_hWnd, r); return r.Height(); }(), m_iShadowSize); }
  LRESULT WindowProc(UINT m, WPARAM w, LPARAM l) override { if (m == WM_TIMER) { Log("timer %d", (int)w); auto r = SpyPopup::WindowProc(m, w, l); St("  after"); return r; } if (m == WM_SHOWWINDOW || m == WM_PAINT) { Log("%s", MsgName(m)); Nest q; auto r = SpyPopup::WindowProc(m, w, l); St("after"); return r; } return SpyPopup::WindowProc(m, w, l); } };
void Case(const char* n, int type, int x = 100, int y = 100, std::function<void(SpyPopup&)> pre = {}) {
    Section(n); CMFCPopupMenu::SetAnimationType((CMFCPopupMenu::ANIMATION_TYPE)type); auto* p = new AP; if (pre) pre(*p); g_messages = false; { CALL("Create"); p->Create(f, x, y, SampleMenu(0)); } p->St("created"); Log("bar visible %d", p->GetMenuBar()->IsWindowVisible());
    Pump(400); p->St("done"); Log("bar visible %d idle %d", p->GetMenuBar()->IsWindowVisible(), p->IsIdle()); p->RedrawWindow(0, 0, RDW_INVALIDATE | RDW_UPDATENOW); p->SendMessage(WM_CLOSE); Pump(20); }
void Run() {
    printf("sys anim %d fade %d type %d\n", GetGlobalData()->m_bMenuAnimation, GetGlobalData()->m_bMenuFadeEffect, 0);
    f = NewFrame(); CMFCVisualManager::SetDefaultManager(RUNTIME_CLASS(VmDefault)); CMFCPopupMenu::SetAnimationSpeed(30);
    Case("unfold", 1); Case("slide", 2); Case("fade", 3); SpyManagerT<CMFCVisualManager>::on = false; Case("system", 999); Case("slide up", 2, 100, 1000); Case("slide logo", 2, 100, 100, [](SpyPopup& p) { p.EnableMenuLogo(20, CMFCPopupMenu::MENU_LOGO_LEFT); });
    Case("fade key", 3); Case("disabled", 3, 100, 100, [](SpyPopup& p) { p.m_bDisableAnimation = TRUE; }); CMFCMenuBar::EnableMenuShadows(FALSE); Case("fade noshadow", 3); Case("unfold noshadow", 1);
}
PROBE_MAIN()
