#include "mdi.h"
struct Pane : CDockablePane { using CDockablePane::m_bIsMDITabbed; void PostNcDestroy() override {} const char* n; Pane(const char* x) : n(x) {}
  void ShowPane(BOOL a, BOOL b, BOOL c) override { V("%s ShowPane %d %d %d", n, a, b, c); CDockablePane::ShowPane(a, b, c); }
  void OnBeforeChangeParent(CWnd* w, BOOL d) override { V("%s OnBeforeChangeParent %hs %d", n, w ? w->GetRuntimeClass()->m_lpszClassName : "-", d); CDockablePane::OnBeforeChangeParent(w, d); }
  void OnAfterChangeParent(CWnd* w) override { V("%s OnAfterChangeParent", n); CDockablePane::OnAfterChangeParent(w); }
  void EnableGripper(BOOL b) override { V("%s EnableGripper %d", n, b); CDockablePane::EnableGripper(b); }
  LRESULT WindowProc(UINT m, WPARAM w, LPARAM l) override { if (m == WM_SETFOCUS || m == WM_CLOSE) L("%s %s", n, MsgName(m)); return CDockablePane::WindowProc(m, w, l); }
  void State() { CWnd* p = GetParent(); CString t; if (p) p->GetWindowText(t); CRect r; GetWindowRect(r); L("%s: parent %hs '%ls' style %x vis %d mditabbed %d %s", n, p ? p->GetRuntimeClass()->m_lpszClassName : "-", (LPCWSTR)t, GetWindowLongW(m_hWnd, GWL_STYLE), IsVisible(), m_bIsMDITabbed, R(r).c_str()); } };
void Children(Frame& f) { for (HWND h = GetTopWindow(f.m_hWndMDIClient); h; h = GetNextWindow(h, GW_HWNDNEXT)) { CWnd* w = CWnd::FromHandlePermanent(h); CString t; CWnd::FromHandle(h)->GetWindowText(t); CRect r; GetWindowRect(h, r); L("  child %hs '%ls' style %x ex %x icon %d zoomed %d %s id %x", w ? w->GetRuntimeClass()->m_lpszClassName : "-", (LPCWSTR)t, GetWindowLongW(h, GWL_STYLE), GetWindowLongW(h, GWL_EXSTYLE), SendMessage(h, WM_GETICON, 0, 0) != 0, IsZoomed(h), R(r).c_str(), GetDlgCtrlID(h)); if (auto* c = DYNAMIC_DOWNCAST(CMDIChildWndEx, w)) L("   tabbed pane %d view %d doc %d canfloat %d", c->GetTabbedPane() != 0, c->GetActiveView() != 0, c->GetActiveDocument() != 0, c->IsTabbedPane()); } }
int main() {
    Start(); Frame f; app.m_pMainWnd = &f; g_log = false; f.LoadFrame(IDR); f.ShowWindow(SW_SHOWNORMAL); f.EnableDocking(CBRS_ALIGN_ANY); f.logMessages = false; Pump(); 
    Pane a("a"), b("b"), n("n"); const DWORD st = WS_CHILD | WS_VISIBLE | WS_CLIPSIBLINGS | WS_CLIPCHILDREN | CBRS_LEFT | CBRS_FLOAT_MULTI;
    a.Create(L"Pane A", &f, CRect(0, 0, 150, 150), TRUE, 701, st); b.Create(L"Pane B", &f, CRect(0, 0, 150, 150), TRUE, 702, st); a.EnableDocking(CBRS_ALIGN_ANY); b.EnableDocking(CBRS_ALIGN_ANY); a.SetIcon(LoadIconW(0, MAKEINTRESOURCEW(32512)), FALSE);
    f.DockPane(&a); f.DockPane(&b); Pump(); g_log = true;
    L("can %d", f.CanConvertControlBarToMDIChild());
    a.State(); b.State();
    for (int round = 0; round < 3; ++round) {
        L("== round %d", round); if (round == 1) { f.m_bCanConvertControlBarToMDIChild = TRUE; } if (round == 2) { g_log = false; f.EnableMDITabs(TRUE, TRUE); b.FloatPane(CRect(300, 300, 500, 500)); Pump(); g_log = true; b.State(); }
        L("-- a"); CMDIChildWndEx* c = f.ControlBarToTabbedDocument(&a); L("c %d", c != 0); a.State(); Children(f); 
        L("-- pump"); Pump(); L("-- b"); CMDIChildWndEx* d = f.ControlBarToTabbedDocument(&b); L("d %d", d != 0); b.State(); Children(f); L("-- pump"); Pump(); Children(f);
        L("-- again"); CMDIChildWndEx* e = f.ControlBarToTabbedDocument(&a); L("e %d", e != 0); 
        L("-- back"); if (c) L("r %d", f.TabbedDocumentToControlBar(c)); a.State(); Children(f); L("-- pump"); Pump(); a.State();
        L("-- back b"); if (d) L("r %d", f.TabbedDocumentToControlBar(d)); b.State(); Children(f); L("-- pump"); Pump(); b.State(); Children(f);
    }
    L("== plain"); Child k; k.Open(f, L"plain"); L("r %d", f.TabbedDocumentToControlBar(&k));
    L("doc %d", f.CreateDocumentWindow(L"x", nullptr) != 0); L("new"); try { L("new %d", f.CreateNewWindow(nullptr, nullptr) != 0); } catch (CException* e) { L("threw"); e->Delete(); } 
    Done();
}
