#include "fx.h"
bool on = false; int depth = 0; void L(const char* f, ...) { if (!on) return; std::printf("%*s", 2 + depth * 2, ""); va_list a; va_start(a, f); std::vprintf(f, a); va_end(a); } struct D { D() { ++depth; } ~D() { --depth; } };
struct Frame : CFrameWndEx { void PostNcDestroy() override {} void RecalcLayout(BOOL b) override { L("Recalc %d\n", b); D d; CFrameWndEx::RecalcLayout(b); } void AdjustDockingLayout(HDWP h) override { L("Adjust\n"); D d; CFrameWndEx::AdjustDockingLayout(h); } void AdjustClientArea() override { L("Client\n"); CFrameWndEx::AdjustClientArea(); } };
struct TB : CMFCToolBar { void PostNcDestroy() override {} };
int main() {
    Start(L"Z6Test"); Frame f; theApp.m_pMainWnd = &f; f.Create(nullptr, L"F", WS_OVERLAPPEDWINDOW, CRect(50, 60, 450, 360)); f.EnableDocking(CBRS_ALIGN_ANY); CWnd v; v.Create(L"STATIC", L"v", WS_CHILD | WS_VISIBLE, CRect(0, 0, 50, 40), &f, AFX_IDW_PANE_FIRST); f.ShowWindow(SW_SHOW);
    CMFCCaptionBar cap; cap.Create(WS_CHILD | WS_VISIBLE | WS_CLIPSIBLINGS, &f, 780); CMFCStatusBar st; UINT ind[] = {0}; st.Create(&f); st.SetIndicators(ind, 1); TB tb; tb.CreateEx(&f, TBSTYLE_FLAT, WS_CHILD | WS_VISIBLE | CBRS_TOP); UINT ids[] = {100, 101}; tb.SetButtons(ids, 2); tb.EnableDocking(CBRS_ALIGN_ANY); f.DockPane(&tb);
    CDockablePane p; p.Create(L"P", &f, CRect(0, 0, 80, 70), TRUE, 601, WS_CHILD | WS_VISIBLE | CBRS_LEFT | CBRS_FLOAT_MULTI); p.EnableDocking(CBRS_ALIGN_ANY); f.DockPane(&p); CMFCMenuBar mb; mb.Create(&f, AFX_DEFAULT_TOOLBAR_STYLE, AFX_IDW_MENUBAR); f.DockPane(&mb);
    f.RecalcLayout(TRUE); PumpAll(); on = true; struct { const char* n; CBasePane* b; } all[] = {{"caption", &cap}, {"status", &st}, {"toolbar", &tb}, {"pane", &p}, {"menubar", &mb}};
    for (auto& a : all) P("%s docksite %d managed %d\n", a.n, a.b->GetDockSiteFrameWnd() == &f, f.GetPane(a.b->GetDlgCtrlID()) == a.b);
    for (auto& a : all) for (int via = 0; via < 2; ++via) for (int delay = 0; delay < 2; ++delay) for (int show = 0; show < 3; ++show) { bool s = show != 0; P("%s via %d delay %d show %d\n", a.n, via, delay, s); if (via) f.ShowPane(a.b, s, delay, FALSE); else a.b->ShowPane(s, delay, FALSE); R("  view", PB(v)); if (delay) { f.RecalcLayout(TRUE); R("  view after", PB(v)); } }
    on = false; f.DestroyWindow(); End();
}
