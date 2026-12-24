#include "spy.h"
PROBE_APP
SpyFrame* f;
struct B : CMFCPopupMenuBar { using CMFCPopupMenuBar::ImportFromMenu; };
void Run() {
    f = NewFrame(); g_messages = false; CClientDC dc(f); dc.SelectObject(&GetGlobalData()->fontRegular);
    auto w = [&](const wchar_t* t) { CRect r; dc.DrawText(t, r, DT_CALCRECT | DT_SINGLELINE); return r.Width(); };
    ACCEL a[] = {{FVIRTKEY | FCONTROL, 'O', 101}, {FVIRTKEY | FALT | FSHIFT, VK_F4, 102}, {FVIRTKEY | FCONTROL, 'S', 103}, {FVIRTKEY | FCONTROL, 'D', 103}}; HACCEL h = CreateAcceleratorTable(a, 4); struct F : CFrameWnd { using CFrameWnd::m_hAccelTable; }; ((F*)f)->m_hAccelTable = h;
    HMENU m = SampleMenu(1); AppendMenuW(m, MF_STRING, 106, L"With\tShift+X"); AppendMenuW(m, MF_STRING, 101, L"");
    auto dump = [](const char* n, CMFCToolBar& b) { for (int i = 0; i < b.GetCount(); ++i) printf("%s %d '%ls' text %d image %d\n", n, i, (LPCWSTR)b.GetButton(i)->m_strText, b.GetButton(i)->m_bText, b.GetButton(i)->m_bImage); };
    { B b; g_quiet = true; b.ImportFromMenu(m); g_quiet = false; dump("no window", b); }
    CMFCPopupMenuBar pb; static CMFCToolBar tb;
    for (auto t : {L"&File", L"&File\tCtrl+O", L"&File\t", L"&File\tShift+Alt+F4", L"\tCtrl+O", L"A\tB\tC"}) for (int id : {101, 555, -1}) for (int par = 0; par < 3; ++par) { SpyButton q(id, nullptr, -1, t); q.m_bText = TRUE; if (par) q.OnChangeParentWnd(par == 1 ? (CWnd*)&pb : &tb); q.m_bMenuMode = TRUE; SIZE s = q.OnCalculateSize(&dc, CSize(18, 17), TRUE); printf("'%ls' id %d par %d: %dx%d (%d) after '%ls'\n", t, id, par, s.cx, s.cy, w(t), (LPCWSTR)q.m_strText); }
    printf("w File %d CtrlO %d SAF4 %d ControlO %d\n", w(L"File"), w(L"Ctrl+O"), w(L"Shift+Alt+F4"), w(L"Control+O"));
    g_quiet = true; auto* p = new SpyPopup("p"); p->Create(f, 100, 100, m); g_quiet = false; dump("popup", *p->GetMenuBar()); g_quiet = true; p->InsertItem(CMFCToolBarMenuButton(102, 0, -1, L"Added")); p->InsertItem(CMFCToolBarMenuButton(102, 0, -1, L"Added\tFoo")); g_quiet = false; dump("inserted", *p->GetMenuBar()); p->RecalcLayout(TRUE); dump("recalc", *p->GetMenuBar());
    // SaveBarState, FindSub, expanded state
    struct Tree { }; g_quiet = true; auto* t = new TreePopup("t"); t->Create(f, 300, 100, SampleMenu(2), 0, 0); auto* sb = (SpyButton*)t->GetMenuBar()->GetButton(5); sb->OpenPopupMenu(t->GetMenuBar()); Pump(20); g_quiet = false; auto* ss = sb->GetPopupMenu(); Section("SaveBarState"); ((SpyButton*)ss->GetMenuBar()->GetButton(0))->CMFCToolBarMenuButton::SaveBarState(); printf("--\n"); sb->CMFCToolBarMenuButton::SaveBarState(); printf("--\n"); { SpyButton q(1, 0, -1, L"q"); q.CMFCToolBarMenuButton::SaveBarState(); }
    CAccessibilityData d; sb->SetACCData(t->GetMenuBar(), d); printf("open sub state %x role %d act %ls\n", d.m_bAccState, d.m_nAccRole, (LPCWSTR)d.m_strAccDefAction);
    SpyButton dis(-1, m, -1, L"dis"); dis.m_nStyle = TBBS_DISABLED; dis.OnChangeParentWnd(&tb); g_quiet = true; tb.Create(f, WS_CHILD | WS_VISIBLE | CBRS_TOP, 1001); BOOL r = dis.OnClick(&tb, FALSE); printf("disabled click %d open %d\n", r, dis.GetPopupMenu() != 0); if (dis.GetPopupMenu()) dis.GetPopupMenu()->CloseMenu();
}
PROBE_MAIN()
