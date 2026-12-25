#define MODE0 5
#include "fx.h"
struct TB : CMFCToolBar { void PostNcDestroy() override {} };
struct Frame : CFrameWndEx { void PostNcDestroy() override {} TB a, b; CDockablePane p, q, h; CMFCMenuBar mb; CMFCStatusBar st;
  bool Open() { if (!Create(nullptr, L"F", WS_OVERLAPPEDWINDOW, CRect(50, 60, 650, 460))) return false; EnableDocking(CBRS_ALIGN_ANY); EnableAutoHidePanes(CBRS_ALIGN_ANY);
    mb.Create(this, AFX_DEFAULT_TOOLBAR_STYLE, AFX_IDW_MENUBAR); mb.EnableDocking(CBRS_ALIGN_ANY); CMenu m; m.CreateMenu(); m.AppendMenuW(0, 5, L"File"); mb.CreateFromMenu(m, TRUE); DockPane(&mb); UINT ind[] = {0}; st.Create(this); st.SetIndicators(ind, 1);
    int id = 501; UINT ids[] = {100, 101, 102}; for (auto* t : {&a, &b}) { t->CreateEx(this, TBSTYLE_FLAT, WS_CHILD | WS_VISIBLE | CBRS_TOP | CBRS_GRIPPER, CRect(1, 1, 1, 1), id++); t->SetButtons(ids, 3); t->EnableDocking(CBRS_ALIGN_ANY); DockPane(t); }
    id = 601; for (auto* x : {&p, &q, &h}) { x->Create(L"P", this, CRect(0, 0, 100, 90), TRUE, id++, WS_CHILD | WS_VISIBLE | CBRS_LEFT | CBRS_FLOAT_MULTI); x->EnableDocking(CBRS_ALIGN_ANY); DockPane(x); } return true; }
  void Show(const char* t) { P("%s zoom %d icon %d vis %d cmdshow %d\n", t, IsZoomed(), IsIconic(), IsWindowVisible(), theApp.m_nCmdShow); WINDOWPLACEMENT w{sizeof w}; GetWindowPlacement(&w); R(" win", WB(m_hWnd)); P(" pl show %d flags %x", w.showCmd, w.flags); R("", CRect(w.rcNormalPosition));
    struct { const char* n; CBasePane* b; } all[] = {{"menu", &mb}, {"status", &st}, {"a", &a}, {"b", &b}, {"p", &p}, {"q", &q}, {"h", &h}}; for (auto& x : all) { P(" %s vis %d float %d dock %d ah %d", x.n, x.b->IsVisible(), x.b->IsFloating(), x.b->IsDocked(), x.b->IsKindOf(RUNTIME_CLASS(CDockablePane)) && ((CDockablePane*)x.b)->IsAutoHideMode()); R("", x.b->IsFloating() ? WB(x.b->GetParentMiniFrame()->m_hWnd) : PB(x.b->m_hWnd)); } R(" area", GetDockingManager()->GetClientAreaBounds()); } };
int main() {
    Start(L"L1Test");
    for (int mode = MODE0; mode < MODE0 + 1; ++mode) { ::RegDeleteTreeW(HKEY_CURRENT_USER, L"Software\\L1Test"); P("######## %d\n", mode); theApp.m_nCmdShow = SW_SHOW;
        { Frame f; theApp.m_pMainWnd = &f; f.Open(); f.ShowWindow(SW_SHOW); f.RecalcLayout(TRUE); PumpAll(); f.DockPane(&f.b, AFX_IDW_DOCKBAR_BOTTOM); f.q.FloatPane(CRect(500, 400, 640, 520)); f.h.SetAutoHideMode(TRUE, CBRS_ALIGN_LEFT); if (mode == 1) f.a.FloatPane(CRect(300, 300, 400, 340), DM_SHOW); if (mode == 2) { f.ShowPane(&f.a, FALSE, FALSE, FALSE); f.ShowPane(&f.p, FALSE, FALSE, FALSE); f.ShowPane(&f.st, FALSE, FALSE, FALSE); }
          f.SetWindowPos(nullptr, mode == 5 ? 5000 : 80, mode == 5 ? 4000 : 90, 700, 500, SWP_NOZORDER); if (mode == 3) f.ShowWindow(SW_MAXIMIZE); if (mode == 4) f.ShowWindow(SW_MINIMIZE); if (mode == 6) { f.EnableFullScreenMode(777); f.ShowFullScreen(); }
          f.RecalcLayout(TRUE); PumpAll(); f.Show("closing"); f.SendMessage(WM_CLOSE); P("alive %d\n", ::IsWindow(f.GetSafeHwnd())); if (f.GetSafeHwnd()) f.DestroyWindow(); }
        { Frame f; theApp.m_pMainWnd = &f; f.Open(); R("created", WB(f)); P("load %d\n", theApp.LoadState(&f)); f.ShowWindow(theApp.m_nCmdShow); f.RecalcLayout(TRUE); PumpAll(); f.Show("loaded"); f.SendMessage(WM_CLOSE); if (f.GetSafeHwnd()) f.DestroyWindow(); }
        { Frame f; theApp.m_pMainWnd = &f; f.Open(); theApp.LoadState(&f); f.ShowWindow(theApp.m_nCmdShow); PumpAll(); f.Show("again"); f.DestroyWindow(); } }
    End();
}
