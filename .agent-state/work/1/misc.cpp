#include "mdi.h"
struct Item : COleClientItem { Item(COleDocument* d) : COleClientItem(d) {} int deact = 0; void OnDeactivate() override { L("item OnDeactivate"); ++deact; } using COleClientItem::m_nItemState; };
struct Doc : COleDocument { COleClientItem* item = nullptr; COleClientItem* GetInPlaceActiveItem(CWnd* w) override { L("doc GetInPlaceActiveItem wnd %d", w ? (int)w->GetDlgCtrlID() : -1); return item; } };
struct View : CView { void OnDraw(CDC*) override {} void PostNcDestroy() override {} using CView::m_pDocument; void OnActivateView(BOOL b, CView* a, CView* d) override { CView::OnActivateView(b, a, d); } };
struct Tool : CMFCToolBar { void PostNcDestroy() override {} void OnPaneContextMenu(CWnd* p, CPoint pt) override { L("tool context %d,%d", pt.x, pt.y); } };
struct F : Frame {
    typedef CMDIFrameWndEx B;
    using B::OnToolbarCreateNew; using B::OnToolbarDelete; using B::OnToolbarContextMenu; using B::OnContextHelp; using B::OnClose; using B::OnPostPreviewFrame; using B::OnPowerBroadcast; using B::OnMenuChar; using B::OnExitSizeMove; using B::OnWindowNew; using B::OnAfterTaskbarActivate; using B::OnSetText; using B::OnIdleUpdateCmdUI; using B::OnContextMenu; using B::OnUpdatePaneMenu; using B::OnActivateApp; using B::InitUserToolbars; using B::OnChangeVisualManager; using B::OnCompositionChanged; using B::OnSysColorChange;
    int closes = 0;
    LRESULT DefWindowProc(UINT m, WPARAM w, LPARAM l) override { if (g_log && !Quiet(m)) L("def %s", MsgName(m)); return B::DefWindowProc(m, w, l); }
    BOOL OnCmdMsg(UINT id, int c, void* e, AFX_CMDHANDLERINFO* h) override { return B::OnCmdMsg(id, c, e, h); }
};
struct Preview : CFrameWnd { void PostNcDestroy() override {} LRESULT WindowProc(UINT m, WPARAM w, LPARAM l) override { if (m == WM_COMMAND || m == WM_CLOSE) { L("preview %s %x %x", MsgName(m), (UINT)w, (UINT)l); return 0; } return CFrameWnd::WindowProc(m, w, l); } };
BOOL CALLBACK Each(HWND h, LPARAM) { DWORD pid; GetWindowThreadProcessId(h, &pid); if (pid == GetCurrentProcessId() && IsWindowVisible(h)) { wchar_t n[99]; GetClassNameW(h, n, 99); CWnd* w = CWnd::FromHandlePermanent(h); L("  top %ls %hs", w ? L"" : n, w ? w->GetRuntimeClass()->m_lpszClassName : "-"); } return TRUE; }
void Tops() { EnumWindows(Each, 0); }
int main() {
    Start();
    F f; app.m_pMainWnd = &f; g_log = false; f.LoadFrame(IDR); f.EnableDocking(CBRS_ALIGN_ANY); f.ShowWindow(SW_SHOW); Pump();
    Child c; c.Open(f, L"one"); Pump(); f.logMessages = false; g_log = true;
    L("---- in place");
    { View v; CRect r(0, 0, 50, 50); v.Create(nullptr, L"v", WS_CHILD | WS_VISIBLE, r, &c, 55); View fv; fv.Create(nullptr, L"v", WS_CHILD, r, &f, 56); Doc d; Item it(&d); d.m_bAutoDelete = FALSE;
      L("%d", f.GetInPlaceActiveItem() != 0); v.m_pDocument = &d; L("%d", f.GetInPlaceActiveItem() != 0); 
      c.SetActiveView(&v, FALSE); L("active"); L("%d", f.GetInPlaceActiveItem() != 0); d.item = &it; L("%d", f.GetInPlaceActiveItem() == &it);
      f.SetActiveView(&fv, FALSE); L("frame view"); L("%d", f.GetInPlaceActiveItem() == &it); fv.m_pDocument = &d; L("frame doc"); L("%d", f.GetInPlaceActiveItem() == &it); 
      c.SetActiveView(nullptr, FALSE); L("only frame"); L("%d", f.GetInPlaceActiveItem() == &it); c.ShowWindow(SW_HIDE); L("hidden child"); L("%d", f.GetInPlaceActiveItem() == &it); c.ShowWindow(SW_SHOW);
      c.SetActiveView(&v, FALSE); f.SetActiveView(nullptr, FALSE);
      L("recalc"); g_depth = 0; f.RecalcLayout(TRUE); L("recalc 0"); f.RecalcLayout(FALSE); L("update menu"); f.OnUpdateFrameMenu(nullptr);
      L("ActiveItemRecalcLayout"); f.ActiveItemRecalcLayout(); d.item = nullptr; L("ActiveItemRecalcLayout none"); f.ActiveItemRecalcLayout();
      c.SetActiveView(nullptr, FALSE); v.m_pDocument = nullptr; fv.m_pDocument = nullptr; v.DestroyWindow(); fv.DestroyWindow(); }
    L("---- negotiate"); for (UINT i = 0; i < 6; ++i) { CRect r(1, 2, 300, 200); BOOL b = f.NegotiateBorderSpace(i, &r); L("%u: %d %s", i, b, R(r).c_str()); }
    for (UINT i : {0u, 2u, 3u, 4u}) { BOOL b = f.NegotiateBorderSpace(i, nullptr); L("null %u: %d", i, b); } try { L("null 1: %d", f.NegotiateBorderSpace(1, nullptr)); } catch (CException* e) { L("threw %hs", e->GetRuntimeClass()->m_lpszClassName); e->Delete(); }
    L("---- help");
    L("ctx help"); f.m_bContextHelp = 0;
    L("---- pane check"); L("%d", f.OnPaneCheck(0xe800)); Tool t; t.CreateEx(&f, TBSTYLE_FLAT, WS_CHILD | WS_VISIBLE | CBRS_TOP | CBRS_GRIPPER | CBRS_SIZE_DYNAMIC, CRect(1,1,1,1), 0xe800); t.EnableDocking(CBRS_ALIGN_ANY); f.DockPane(&t);
    L("found %d", f.GetPane(0xe800) == &t); L("%d vis %d", f.OnPaneCheck(0xe800), t.IsVisible()); L("%d vis %d", f.OnPaneCheck(0xe800), t.IsVisible()); L("%d", f.OnPaneCheck(0));
    { CMenu m; m.CreatePopupMenu(); m.AppendMenu(0, 0xe800, L"q"); m.AppendMenu(0, 0xe801, L"q"); for (int i = 0; i < 2; ++i) { CCmdUI ui; ui.m_nIndexMax = 2; ui.m_nIndex = i; ui.m_nID = 0xe800 + i; ui.m_pMenu = &m; f.OnUpdatePaneMenu(&ui); L("state %x cont %d", m.GetMenuState(i, MF_BYPOSITION), ui.m_bContinueRouting); } }
    L("---- toolbars"); try { L("%d", (int)f.OnToolbarCreateNew(0, 0) != 0); } catch (CException* e) { L("threw %hs", e->GetRuntimeClass()->m_lpszClassName); e->Delete(); } 
    c.DestroyWindow(); { View fv; CRect r(0,0,9,9); fv.Create(nullptr, L"v", WS_CHILD, r, &f, 56); Doc d; d.m_bAutoDelete = FALSE; fv.m_pDocument = &d; f.SetActiveView(&fv, FALSE); L("frame view only"); L("%d", f.GetInPlaceActiveItem() != 0); f.SetActiveView(nullptr, FALSE); fv.m_pDocument = nullptr; } c.Open(f, L"one"); f.InitUserToolbars(nullptr, 0x9000, 0x9001); LRESULT n = 0; try { n = f.OnToolbarCreateNew(0, (LPARAM)L"mine"); } catch (CException* e) { L("threw"); e->Delete(); } L("new %d perm %d", n != 0, n && ((CWnd*)n)->GetDlgCtrlID());
    L("ctx %d", (int)f.OnToolbarContextMenu((WPARAM)t.m_hWnd, MAKELPARAM(5, 6))); 
    L("ctx on"); f.EnablePaneMenu(TRUE, 0x7400, L"Customize", 0x7100); g_log = false; L("%d", (int)f.OnToolbarContextMenu((WPARAM)t.m_hWnd, MAKELPARAM(5, 6))); g_log = true; { auto* p = CMFCPopupMenu::GetActiveMenu(); L("popup %d", p != 0); if (p) { for (int i = 0; i < p->GetMenuItemCount(); ++i) L("  %ls", (LPCWSTR)p->GetMenuItem(i)->m_strText); p->SendMessage(WM_CLOSE); } } Pump();
    Tops(); L("ctx 0"); L("%d", (int)f.OnToolbarContextMenu(0, MAKELPARAM(-5, 6))); { auto* p = CMFCPopupMenu::GetActiveMenu(); L("popup %d", p != 0); if (p) { CRect r; p->GetWindowRect(r); L("  at %d,%d", r.left, r.top); p->SendMessage(WM_CLOSE); } } Pump();
    L("ctx child"); L("%d", (int)f.OnToolbarContextMenu((WPARAM)c.m_hWnd, MAKELPARAM(5, 6))); { auto* p = CMFCPopupMenu::GetActiveMenu(); L("popup %d", p != 0); if (p) p->SendMessage(WM_CLOSE); } Pump();
    L("del %d", n ? (int)f.OnToolbarDelete(0, n) : -1); try { L("del %d", (int)f.OnToolbarDelete(0, 0)); } catch (CException* e) { L("threw %hs", e->GetRuntimeClass()->m_lpszClassName); e->Delete(); } L("del %d", (int)f.OnToolbarDelete(0, (LPARAM)&t));
    L("---- various"); f.logMessages = true;
    L("post %d", (int)f.OnPostPreviewFrame(0, 0)); L("post %d", (int)f.OnPostPreviewFrame(1, 0)); for (UINT e : {0u, 4u, 5u, 6u, 7u, 9u, 10u, 11u, 18u, 0x8013u}) L("power %x %u", e, f.OnPowerBroadcast(e, 0));
    L("exit size"); f.OnExitSizeMove();  L("taskbar %d", (int)f.OnAfterTaskbarActivate(0, 0)); L("taskbar %d", (int)f.OnAfterTaskbarActivate(0, (LPARAM)c.m_hWnd)); L("taskbar bad %d", (int)f.OnAfterTaskbarActivate(0, 0x12345));
    L("set text %d", f.OnSetText(L"hello")); { L("send"); f.SendMessage(WM_SETTEXT, 0, (LPARAM)L"abc"); CString s; f.GetWindowText(s); L("%ls", (LPCWSTR)s); }
    L("idle %d", (int)f.OnIdleUpdateCmdUI(1, 0)); L("vm %d", (int)f.OnChangeVisualManager(0, 0)); L("comp"); f.OnCompositionChanged(); L("syscolor"); f.OnSysColorChange();
    L("activate app"); f.OnActivateApp(TRUE, 0); f.OnActivateApp(FALSE, 0);
    L("menuchar"); for (UINT ch : {'x', '-', 'f', ' '}) L("%c %llx", ch, (long long)f.OnMenuChar(ch, 0, nullptr)); L("ctx"); f.OnContextMenu(&f, CPoint(3, 3));
    L("showpanes"); f.logMessages = false; f.OnShowPanes(FALSE); f.OnShowPanes(FALSE); f.OnShowPanes(TRUE); f.OnShowPanes(TRUE);
    L("---- close with preview"); Preview p; p.Create(nullptr, L"prev", WS_OVERLAPPEDWINDOW); f.SetPrintPreviewFrame(&p); f.OnClose(); L("prev %d closing %d window %d", f.m_pPrintPreviewFrame != 0, f.m_bClosing, f.m_hWnd != 0);
    p.DestroyWindow(); { Doc d; Item it(&d); d.m_bAutoDelete = FALSE; d.item = &it; View v; CRect r(0,0,9,9); v.Create(nullptr, L"v", WS_CHILD, r, &c, 55); v.m_pDocument = &d; c.SetActiveView(&v, FALSE); L("close in place"); f.OnClose(); L("closing %d window %d", f.m_bClosing, f.m_hWnd != 0); v.m_pDocument = nullptr; }
    Done();
}
