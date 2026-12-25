#include "mdi.h"
struct Pane : CDockablePane { void PostNcDestroy() override {} };
struct CX : Child { };
int main() { Start(); 
 for (int mode = 0; mode < 3; ++mode) { g_log = false; Frame f; app.m_pMainWnd = &f; f.logMessages = false; f.LoadFrame(IDR); f.EnableDocking(CBRS_ALIGN_ANY); f.ShowWindow(SW_SHOW); if (mode == 0) f.EnableMDITabs(); if (mode == 1) { CMDITabInfo i; i.m_bTabIcons = TRUE; f.EnableMDITabbedGroups(TRUE, i); } Child c; c.Open(f, L"plain"); 
  Pane p, q; p.Create(L"P", &f, CRect(0, 0, 90, 90), TRUE, 701, WS_CHILD | WS_VISIBLE | CBRS_LEFT | CBRS_FLOAT_MULTI); p.EnableDocking(CBRS_ALIGN_ANY); p.SetIcon(LoadIconW(0, MAKEINTRESOURCEW(32513)), FALSE); f.DockPane(&p); CMDIChildWndEx* d = f.ControlBarToTabbedDocument(&p); Pump(); g_log = true; L("== mode %d", mode);
  auto ic = [&](const char* w) { CMFCTabCtrl* t = mode == 1 ? (f.GetMDITabGroups().IsEmpty() ? nullptr : (CMFCTabCtrl*)f.GetMDITabGroups().GetHead()) : &f.GetMDITabs(); int i = t && t->m_hWnd ? t->GetTabFromHwnd(d->m_hWnd) : -1; L("%s: tab %d icon %d child small %d big %d pane %d", w, i, i >= 0 ? (int)t->GetTabIcon(i) : -9, d->SendMessage(WM_GETICON, 0, 0) != 0, d->SendMessage(WM_GETICON, 1, 0) != 0, p.GetIcon(FALSE) != 0); };
  ic("first"); p.SetIcon(LoadIconW(0, MAKEINTRESOURCEW(32514)), FALSE); ic("changed"); g_log = false; f.UpdateMDITabbedBarsIcons(); g_log = true; ic("update"); g_log = false; Pump(); g_log = true; ic("pumped"); p.SetIcon(LoadIconW(0, MAKEINTRESOURCEW(32515)), TRUE); g_log = false; f.UpdateMDITabbedBarsIcons(); f.m_wndClientArea.UpdateTabs(); g_log = true; ic("big");
  L("frameicon same %d", d->GetFrameIcon() == p.GetIcon(FALSE)); g_log = false; f.TabbedDocumentToControlBar(d); p.DestroyWindow(); c.DestroyWindow(); f.DestroyWindow(); g_log = true; }
 Done(); }
