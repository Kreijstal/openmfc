#include "tt.h"
App app;
static HWND dlg; static std::vector<std::wstring> script; static size_t at; static bool first;
static BOOL CALLBACK Find(HWND h, LPARAM) { DWORD p; ::GetWindowThreadProcessId(h, &p); wchar_t c[40]; ::GetClassNameW(h, c, 40); if (p == ::GetCurrentProcessId() && !wcscmp(c, L"#32770") && ::IsWindowVisible(h)) { dlg = h; return FALSE; } return TRUE; }
static void State() {
    HWND l = ::GetDlgItem(dlg, 16923); int n = (int)::SendMessage(l, LB_GETCOUNT, 0, 0); auto* box = (CMFCToolBarsListCheckBox*)CWnd::FromHandlePermanent(l);
    P("   sel %d up %d down %d reset %d focus %d:", (int)::SendMessage(l, LB_GETCURSEL, 0, 0), ::IsWindowEnabled(::GetDlgItem(dlg, 17025)), ::IsWindowEnabled(::GetDlgItem(dlg, 17026)), ::IsWindowEnabled(::GetDlgItem(dlg, 16613)), ::GetDlgCtrlID(::GetFocus()));
    for (int i = 0; i < n; ++i) { wchar_t t[99]; ::SendMessageW(l, LB_GETTEXT, i, (LPARAM)t); P(" [%S d%d c%d]", t, (int)::SendMessage(l, LB_GETITEMDATA, i, 0) , box ? box->GetCheck(i) : -1); } P("\n");
}
static BOOL CALLBACK Kid(HWND h, LPARAM) { wchar_t t[80], c[40]; ::GetWindowTextW(h, t, 80); ::GetClassNameW(h, c, 40); CRect r; ::GetWindowRect(h, r); ::MapWindowPoints(0, dlg, (POINT*)&r, 2); CWnd* w = CWnd::FromHandlePermanent(h); P("   %d %S '%S' style %lx ex %lx %s mfc %s\n", ::GetDlgCtrlID(h) & 0xffff, c, t, ::GetWindowLong(h, GWL_STYLE), ::GetWindowLong(h, GWL_EXSTYLE), R(r).c_str(), w ? w->GetRuntimeClass()->m_lpszClassName : "-"); return TRUE; }
static void CALLBACK Tick(HWND, UINT, UINT_PTR, DWORD) {
    ::EnumWindows(Find, 0); if (!dlg) return; HWND l = ::GetDlgItem(dlg, 16923);
    if (first) { first = false; wchar_t t[80]; ::GetWindowTextW(dlg, t, 80); P("  dialog '%S' style %lx ex %lx\n", t, ::GetWindowLong(dlg, GWL_STYLE), ::GetWindowLong(dlg, GWL_EXSTYLE)); ::EnumChildWindows(dlg, Kid, 0); State(); }
    if (at >= script.size()) return; std::wstring s = script[at++]; P("  - %S\n", s.c_str()); int n = _wtoi(s.c_str() + 1);
    switch (s[0]) {
    case 's': ::SendMessage(l, LB_SETCURSEL, n, 0); ::SendMessage(dlg, WM_COMMAND, MAKEWPARAM(16923, LBN_SELCHANGE), (LPARAM)l); break;
    case 'd': ::SendMessage(l, LB_SETCURSEL, n, 0); ::SendMessage(dlg, WM_COMMAND, MAKEWPARAM(16923, LBN_DBLCLK), (LPARAM)l); break;
    case 'c': { auto* b = (CMFCToolBarsListCheckBox*)CWnd::FromHandlePermanent(l); b->SetCheck(n, !b->GetCheck(n)); break; }
    case 'u': ::SendMessage(dlg, WM_COMMAND, 17025, (LPARAM)::GetDlgItem(dlg, 17025)); break; case 'n': ::SendMessage(dlg, WM_COMMAND, 17026, (LPARAM)::GetDlgItem(dlg, 17026)); break;
    case 'r': ::SendMessage(dlg, WM_COMMAND, 16613, (LPARAM)::GetDlgItem(dlg, 16613)); break;
    case 'o': { HWND d = dlg; dlg = 0; ::SendMessage(d, WM_COMMAND, IDOK, 0); return; } case 'x': { HWND d = dlg; dlg = 0; ::SendMessage(d, WM_COMMAND, IDCANCEL, 0); return; } }
    State();
}
static void Run(TTabs* t, std::vector<std::wstring> s) { P("==== run\n"); script = s; at = 0; first = true; dlg = 0; t->options = true; UINT_PTR id = ::SetTimer(0, 0, 30, Tick); trace = true; t->OnShowOptions(); trace = false; ::KillTimer(0, id); DumpTabs(t); }
int main() {
    Init(); Watch(30000); static Frame f; f.Create(nullptr, L"f", WS_POPUP | WS_VISIBLE, CRect(0, 0, 600, 500)); f.EnableDocking(CBRS_ALIGN_ANY);
    BarTabs b; b.SetMode2003(TRUE); auto* t = new TTabs; b.Create(L"S", &f, CRect(0, 0, 200, 400), 900, WS_CHILD | WS_VISIBLE); b.Swap(t); b.CWnd::SetWindowPos(0, 0, 0, 220, 420, SWP_NOZORDER | SWP_NOACTIVATE);
    CButton w[4]; for (int i = 0; i < 4; ++i) { wchar_t s[9]; wsprintf(s, L"W%d", i); w[i].Create(s, WS_CHILD, CRect(0,0,10,10), t, 300 + i); t->AddControl(&w[i], s, i, 1); }
#ifdef PART3
    b.GetDefaultTabsOrder(); t->RemoveTab(1); Run(t, {L"r", L"o"}); CButton x; x.Create(L"X", WS_CHILD, CRect(0,0,10,10), t, 310); t->AddControl(&x, L"X", 4, 1); Run(t, {L"r", L"x"}); Run(t, {L"r", L"s2", L"u", L"o"}); Run(t, {L"o"});
    { CWnd* o; b.m_pTabWnd = t; }
#elif defined(PART4)
    P("rtl tabs\n"); t->ModifyStyleEx(0, WS_EX_LAYOUTRTL); Run(t, {L"x"}); t->ModifyStyleEx(WS_EX_LAYOUTRTL, 0); P("rtl main\n"); app.m_pMainWnd = &f; f.ModifyStyleEx(0, WS_EX_LAYOUTRTL); Run(t, {L"x"}); P("rtl main, not main window\n"); app.m_pMainWnd = nullptr; Run(t, {L"x"}); f.ModifyStyleEx(WS_EX_LAYOUTRTL, 0); { CWnd o; o.CreateEx(WS_EX_LAYOUTRTL, AfxRegisterWndClass(0), L"o", WS_POPUP, CRect(0,0,50,50), nullptr, 0); app.m_pMainWnd = &o; P("other main rtl\n"); Run(t, {L"x"}); app.m_pMainWnd = &f; f.ModifyStyleEx(0, WS_EX_LAYOUTRTL); o.ModifyStyleEx(WS_EX_LAYOUTRTL, 0); app.m_pMainWnd = &o; P("owner rtl, main ltr\n"); Run(t, {L"x"}); f.ModifyStyleEx(WS_EX_LAYOUTRTL, 0); app.m_pMainWnd = &f; } P("rtl bar\n"); b.ModifyStyleEx(0, WS_EX_LAYOUTRTL); Run(t, {L"x"});
#elif !defined(PART2)
    Run(t, {L"s0", L"n", L"n", L"u", L"c3", L"x"});
    Run(t, {L"s0", L"n", L"n", L"u", L"c3", L"d1", L"d2", L"o"});
    Run(t, {L"s3", L"u", L"u", L"u", L"r", L"o"});
    Run(t, {L"r", L"o"});
    Run(t, {L"c0", L"c1", L"c2", L"c3", L"o"});
    Run(t, {L"r", L"c0", L"o"});
#else
    P("empty\n"); b.m_arDefaultTabsOrder.RemoveAll(); while (t->GetTabsNum()) t->RemoveTab(0); Run(t, {L"r", L"s0", L"d0", L"o"});
    { CWnd pw; pw.Create(AfxRegisterWndClass(0), L"p", WS_CHILD | WS_VISIBLE, CRect(0, 0, 200, 300), &f, 44); auto* q = new TTabs; q->Create(CRect(0, 0, 200, 300), &pw, 5); CButton z[3]; for (int i = 0; i < 3; ++i) { z[i].Create(L"z", WS_CHILD, CRect(0,0,10,10), q, 400 + i); q->AddControl(&z[i], i ? L"zz" : L"aa", i, 1); } P("plain parent\n"); q->ShowTab(1, FALSE, TRUE, FALSE); Run(q, {L"s1", L"n", L"r", L"o"}); q->DestroyWindow(); }
#endif
    DONE;
}
