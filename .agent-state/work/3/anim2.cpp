#include "spy.h"
PROBE_APP
SpyFrame* f;
void Run() {
    f = NewFrame(); CMFCPopupMenu::SetAnimationSpeed(200); CMFCPopupMenu::SetAnimationType(CMFCPopupMenu::UNFOLD);
    for (int n : {1, 2, 3, 5, 9, 14, 20, 30, 60}) for (int t : {1, 2}) { CMFCPopupMenu::SetAnimationType((CMFCPopupMenu::ANIMATION_TYPE)t); g_quiet = true; auto* p = new SpyPopup; p->Create(f, 100, 100, LongMenu(n)); p->GetAnimationType(); g_quiet = false; CRect r; p->GetWindowRect(r); Log("n %d type %d size %dx%d step %dx%d right %d down %d row", n, t, r.Width(), r.Height(), p->m_AnimSize.cx, p->m_AnimSize.cy, p->m_bIsAnimRight, p->m_bIsAnimDown); g_quiet = true; p->SendMessage(WM_CLOSE); Pump(5); g_quiet = false; }
    // animation of a scrolled and a second level menu, key during the animation, mouse during it
    CMFCPopupMenu::SetAnimationType(CMFCPopupMenu::FADE); auto* p = new TreePopup("root"); g_quiet = true; p->Create(f, 100, 100, SampleMenu(2), 0, 0); Pump(100); g_quiet = false; Log("done %d fade %d", p->m_bAnimationIsDone, p->m_iFadePercent); Section("key while animating"); p->SendMessage(WM_KEYDOWN, VK_DOWN); Log("done %d fade %d barvis %d", p->m_bAnimationIsDone, p->m_iFadePercent, p->GetMenuBar()->IsWindowVisible()); 
    Section("sub while animating"); (DYNAMIC_DOWNCAST(CMFCToolBarMenuButton, p->GetMenuBar()->GetButton(5)))->OpenPopupMenu(p->GetMenuBar()); auto* s = SubOf(*p, 5); if (s) SpyPopup::of(*s).Members("sub"); Section("paint"); if (s) { Pump(3000); SpyPopup::of(*s).Members("sub"); }
    Section("close while animating"); auto* q = new TreePopup("q"); q->Create(f, 300, 300, SampleMenu(0), 0, 0); Pump(50); q->SendMessage(WM_CLOSE); Pump(50); if (IsWindow(p->m_hWnd)) { p->ShowWindow(SW_HIDE); p->ShowWindow(SW_SHOW); Log("reshown done %d", p->m_bAnimationIsDone); }
}
PROBE_MAIN()
