#include "spy.h"
#include <functional>
PROBE_APP
SpyFrame* f;
struct Bar : CMFCToolBar { using CMFCToolBar::m_iHighlighted; const char* n = "toolbar"; 
  LRESULT WindowProc(UINT m, WPARAM w, LPARAM l) override { LogMessage(n, m, w, l); Nest x; return CMFCToolBar::WindowProc(m, w, l); }
  void Deactivate() override { CALL("%s.Deactivate", n); CMFCToolBar::Deactivate(); } void RestoreFocus() override { CALL("%s.RestoreFocus", n); CMFCToolBar::RestoreFocus(); }
  void OnChangeHot(int i) override { Log("%s.OnChangeHot %d", n, i); CMFCToolBar::OnChangeHot(i); }
  void ShowCommandMessageString(UINT i) override { Log("%s.Show %d", n, (int)i); } };
struct MBar : CMFCMenuBar { using CMFCToolBar::m_iHighlighted; 
  LRESULT WindowProc(UINT m, WPARAM w, LPARAM l) override { LogMessage("menubar", m, w, l); Nest x; return CMFCMenuBar::WindowProc(m, w, l); }
  void Deactivate() override { CALL("menubar.Deactivate"); CMFCMenuBar::Deactivate(); } void RestoreFocus() override { CALL("menubar.RestoreFocus"); CMFCMenuBar::RestoreFocus(); }
  void OnChangeHot(int i) override { Log("menubar.OnChangeHot %d", i); CMFCMenuBar::OnChangeHot(i); } };
SpyButton* B(CMFCToolBar& b, int i) { return (SpyButton*)b.GetButton(i); }
void Open(const char* n, CMFCToolBar& b, int i) {
    Section(n); g_quiet = true; BOOL ok = B(b, i)->OpenPopupMenu(&b); Pump(50); g_quiet = false; auto* p = B(b, i)->GetPopupMenu();
    CRect r = b.GetButton(i)->Rect(); b.ClientToScreen(&r); Log("open %d button %d,%d,%d,%d focus %s", ok, r.left, r.top, r.right, r.bottom, NameOf(GetFocus()).c_str()); if (!p) return;
    Geo(n, *p); SpyPopup::of(*p).Members(n); Log("again %d", (g_logButtons = false, B(b, i)->OpenPopupMenu(&b))); g_logButtons = true; Log("parent toolbar %d parent popup %d", p->GetParentToolBar() == &b, p->GetParentPopupMenu() != 0);
    CRect a; g_quiet = true; CWnd* w = p->GetParentArea(a); g_quiet = false; Log("area %s %d,%d,%d,%d", w ? NameOf(w->m_hWnd).c_str() : "null", a.left, a.top, a.right, a.bottom);
    { CALL("CloseMenu(TRUE)"); p->CloseMenu(TRUE); } Log("focus %s popup %d", NameOf(GetFocus()).c_str(), B(b, i)->GetPopupMenu() != 0); Pump(20);
}
void Fill(CMFCToolBar& b) { b.RemoveAllButtons(); for (auto t : {L"&File", L"&Edit"}) { HMENU m = SampleMenu(1); b.InsertButton(SpyButton(-1, m, -1, t)); DestroyMenu(m); } HMENU m = SampleMenu(0); b.InsertButton(SpyButton(120, m, -1, L"Drop")); b.InsertButton(SpyButton(0, nullptr, -1, L"None")); b.InsertButton(SpyButton(-1, nullptr, -1, L"NoneM")); b.InsertButton(SpyButton(121, nullptr, -1, L"Cmd")); for (int i = 0; i < b.GetCount(); ++i) b.GetButton(i)->m_bText = TRUE; }
void Run() {
    f = NewFrame(); g_quiet = true; g_messages = true;
    static Bar h, v; static MBar mb;
    h.Create(f, WS_CHILD | WS_VISIBLE | CBRS_TOP | CBRS_TOOLTIPS, 1001); Fill(h); v.n = "vert"; v.Create(f, WS_CHILD | WS_VISIBLE | CBRS_LEFT, 1002); Fill(v);
    f->EnableDocking(CBRS_ALIGN_ANY); mb.Create(f, WS_CHILD | WS_VISIBLE | CBRS_TOP, 1003); Fill(mb); Names()[h.m_hWnd] = "toolbar"; Names()[v.m_hWnd] = "vert"; Names()[mb.m_hWnd] = "menubar";
    h.EnableDocking(CBRS_ALIGN_ANY); v.EnableDocking(CBRS_ALIGN_ANY); mb.EnableDocking(CBRS_ALIGN_TOP); f->DockPane(&mb); f->DockPane(&h); f->DockPane(&v, AFX_IDW_DOCKBAR_LEFT); f->RecalcLayout(); Pump(300); g_quiet = false;
    Log("vert style %x horz %d", v.GetPaneStyle(), v.IsHorizontal());
    Open("toolbar 0", h, 0); Open("toolbar 2", h, 2); Open("toolbar 3 none", h, 3); Open("toolbar 4 none", h, 4); Open("toolbar 5 cmd", h, 5); SpyButton::empty = TRUE; Open("toolbar 3 empty allowed", h, 3); Open("toolbar 5 empty allowed", h, 5); SpyButton::empty = FALSE; Open("menubar 1", mb, 1); Open("vert 1", v, 1);
    for (CPoint o : {CPoint(1180, 100), CPoint(100, 900), CPoint(-60, 100)}) { f->SetWindowPos(0, o.x, o.y, 0, 0, SWP_NOSIZE | SWP_NOZORDER); char b[60]; sprintf(b, "moved %d,%d", o.x, o.y); Open(b, h, 0); Open(b, v, 1); }
    f->SetWindowPos(0, 50, 50, 0, 0, SWP_NOSIZE | SWP_NOZORDER);
    Section("click"); CRect r = B(h, 0)->Rect(); CPoint c = r.CenterPoint(); h.ClientToScreen(&c); SetCursorPos(c.x, c.y); Pump(30); Click(); Pump(100); Log("popup %d", B(h, 0)->GetPopupMenu() != 0);
    Section("move over next"); r = B(h, 1)->Rect(); c = r.CenterPoint(); h.ClientToScreen(&c); SetCursorPos(c.x, c.y); Pump(600); Log("popups %d %d", B(h, 0)->GetPopupMenu() != 0, B(h, 1)->GetPopupMenu() != 0);
    Section("click again"); r = B(h, 0)->Rect(); c = r.CenterPoint(); h.ClientToScreen(&c); SetCursorPos(c.x, c.y); Pump(30); Click(); Pump(100); Log("popup %d", B(h, 0)->GetPopupMenu() != 0);
    if (auto* p = CMFCPopupMenu::GetActiveMenu()) p->CloseMenu();
    Section("menubar click"); r = B(mb, 0)->Rect(); c = r.CenterPoint(); mb.ClientToScreen(&c); SetCursorPos(c.x, c.y); Pump(30); Click(); Pump(100); Log("popup %d", B(mb, 0)->GetPopupMenu() != 0);
    Section("menubar next"); r = B(mb, 1)->Rect(); c = r.CenterPoint(); mb.ClientToScreen(&c); SetCursorPos(c.x, c.y); Pump(600); Log("popups %d %d", B(mb, 0)->GetPopupMenu() != 0, B(mb, 1)->GetPopupMenu() != 0);
    Section("menubar key left"); Key(VK_LEFT); Pump(100); Log("popups %d %d", B(mb, 0)->GetPopupMenu() != 0, B(mb, 1)->GetPopupMenu() != 0);
    Section("menubar key esc"); Key(VK_ESCAPE); Pump(100); Log("popups %d %d focus %s hi %d", B(mb, 0)->GetPopupMenu() != 0, B(mb, 1)->GetPopupMenu() != 0, NameOf(GetFocus()).c_str(), mb.m_iHighlighted);
}
PROBE_MAIN()
