#include "spy.h"
#include <functional>
PROBE_APP
struct VmDefault : SpyManagerT<CMFCVisualManager> { DECLARE_DYNCREATE(VmDefault) }; IMPLEMENT_DYNCREATE(VmDefault, CMFCVisualManager)
SpyFrame* f;
struct TB : SpyButton { std::function<void(SpyPopup&)> pre; CMFCPopupMenu* CreatePopupMenu() override { auto* p = new SpyPopup("t"); if (pre) pre(*p); return p; } };
void Run() { f = NewFrame(); g_messages = false; CMFCVisualManager::SetDefaultManager(RUNTIME_CLASS(VmDefault)); g_quiet = true; static CMFCToolBar h; h.Create(f, WS_CHILD | WS_VISIBLE | CBRS_TOP, 1001); f->EnableDocking(CBRS_ALIGN_ANY); h.EnableDocking(CBRS_ALIGN_ANY); f->DockPane(&h); f->RecalcLayout(); Pump(100); g_quiet = false;
  for (int k = 0; k < 6; ++k) { TB b; b.m_nID = -1; b.m_strText = L"T"; HMENU m = SampleMenu(1); b.CreateFromMenu(m); b.m_pWndParent = &h; b.SetRect(CRect(10, 0, 250, 20)); if (k == 1) b.m_bShowAtRightSide = TRUE; if (k == 2) f->SetWindowPos(0, 50, 900, 0, 0, SWP_NOSIZE | SWP_NOZORDER); if (k == 3) f->SetWindowPos(0, 1150, 50, 0, 0, SWP_NOSIZE | SWP_NOZORDER); if (k == 4) { f->SetWindowPos(0, 50, 50, 0, 0, SWP_NOSIZE | SWP_NOZORDER); b.pre = [](SpyPopup& p) { p.SetRightAlign(); }; } g_quiet = true; b.OpenPopupMenu(&h); Pump(30); g_quiet = false; auto* p = b.GetPopupMenu(); Section(k == 0 ? "drop" : k == 1 ? "right side" : k == 2 ? "up" : k == 3 ? "moved left" : k == 4 ? "right aligned" : "sub"); p->RedrawWindow(0, 0, RDW_INVALIDATE | RDW_UPDATENOW);
    if (k == 5) { g_quiet = true; (DYNAMIC_DOWNCAST(CMFCToolBarMenuButton, p->GetMenuBar()->GetButton(5)))->OpenPopupMenu(p->GetMenuBar()); Pump(30); g_quiet = false; Log("sub"); SubOf(*p, 5)->RedrawWindow(0, 0, RDW_INVALIDATE | RDW_UPDATENOW); } g_quiet = true; p->CloseMenu(); Pump(10); g_quiet = false; } }
PROBE_MAIN()
