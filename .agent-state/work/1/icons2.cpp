#include "mdi.h"
struct Pane : CDockablePane { void PostNcDestroy() override {} LRESULT WindowProc(UINT m, WPARAM w, LPARAM l) override { if (g_log) L("pane %s", MsgName(m)); return CDockablePane::WindowProc(m, w, l); } };
struct CX : Child { HICON GetFrameIcon() const override { L("GetFrameIcon"); return CMDIChildWndEx::GetFrameIcon(); } void UpdateTaskbarTabIcon(HICON i) override { L("UpdateTaskbarTabIcon %d", i != 0); CMDIChildWndEx::UpdateTaskbarTabIcon(i); } CString GetFrameText() const override { L("GetFrameText"); return CMDIChildWndEx::GetFrameText(); } BOOL IsTabbedMDIChild() override { L("IsTabbedMDIChild"); return CMDIChildWndEx::IsTabbedMDIChild(); }
 LRESULT WindowProc(UINT m, WPARAM w, LPARAM l) override { if (g_log) L("child %s", MsgName(m)); return CMDIChildWndEx::WindowProc(m, w, l); } };
int main() { Start(); 
 for (int mode = 0; mode < 3; ++mode) { g_log = false; Frame f; app.m_pMainWnd = &f; f.logMessages = false; f.LoadFrame(IDR); f.EnableDocking(CBRS_ALIGN_ANY); f.ShowWindow(SW_SHOW); if (mode == 0) f.EnableMDITabs(); if (mode == 1) { CMDITabInfo i; i.m_bTabIcons = TRUE; f.EnableMDITabbedGroups(TRUE, i); } CX c, e; c.Open(f, L"plain"); e.Open(f, L"holder"); e.SetIcon(LoadIconW(0, MAKEINTRESOURCEW(32515)), FALSE);
  Pane p; p.Create(L"P", &f, CRect(0, 0, 90, 90), TRUE, 701, WS_CHILD | WS_VISIBLE | CBRS_LEFT | CBRS_FLOAT_MULTI); p.EnableDocking(CBRS_ALIGN_ANY); p.SetIcon(LoadIconW(0, MAKEINTRESOURCEW(32513)), FALSE); f.DockPane(&p); e.AddTabbedPane(&p); Pump(); g_log = true; L("== mode %d", mode);
  f.UpdateMDITabbedBarsIcons(); L("same icon %d %d", e.GetIcon(FALSE) == p.GetIcon(FALSE), c.GetIcon(FALSE) != 0); 
  g_log = false; f.TabbedDocumentToControlBar(&e); p.DestroyWindow(); c.DestroyWindow(); f.DestroyWindow(); g_log = true; }
 Done(); }
