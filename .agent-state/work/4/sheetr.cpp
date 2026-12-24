#include "sheet_common.h"
int main() {
    Start(); INITCOMMONCONTROLSEX ic{sizeof ic, 0xffff}; InitCommonControlsEx(&ic); on = false;
    for (int k = 0; k < 4; ++k) { P a("a", L"A"), b("b", L"B"), c("c", L"C"); S s; s.AddPage(&a); s.AddPage(&b); s.AddPage(&c); if (k == 1) s.SetWizardMode(); if (k == 2) s.m_psh.dwFlags |= PSH_WIZARD97 | PSH_HEADER; s.EnableDynamicLayout(TRUE); if (k == 3) b.EnableDynamicLayout(TRUE); s.Create(nullptr); 
        auto rep = [&](const char* n) { Pump(20); printf(" %d %s style %x:\n", k, n, s.GetStyle()); std::vector<std::string> v; for (HWND w = ::GetTopWindow(s); w; w = ::GetWindow(w, GW_HWNDNEXT)) { CRect q; ::GetWindowRect(w, q); s.ScreenToClient(q); char t[99], cl[40]; GetClassNameA(w, cl, 40); sprintf(t, "%s %x vis %d %d,%d %dx%d", cl, GetDlgCtrlID(w), ::IsWindowVisible(w), q.left, q.top, q.Width(), q.Height()); if (::IsWindowVisible(w)) printf("   %s\n", t); } };
        rep("start"); CRect r; s.GetWindowRect(r); auto grow = [&](int x, int y) { s.SetWindowPos(0, 0, 0, r.Width() + x, r.Height() + y, SWP_NOMOVE); }; grow(60, 40); rep("grow"); s.SetActivePage(1); rep("second"); grow(100, 90); rep("more"); s.SetActivePage(0); rep("first"); grow(0, 0); rep("back"); s.SetActivePage(2); rep("third"); s.DestroyWindow(); }
    { CDialog d; Tpl t(WS_POPUP | WS_CAPTION | WS_SYSMENU | DS_MODALFRAME, 0, 0, 90, 80); struct E : CDialog { int k = 0; BOOL OnInitDialog() override { EnableDynamicLayout(TRUE); if (k) InitDynamicLayout(); return CDialog::OnInitDialog(); } } e; e.CreateIndirect(t.get()); printf("dlg style %x\n", e.GetStyle()); e.DestroyWindow(); e.k = 1; e.CreateIndirect(t.get()); printf("dlg style %x\n", e.GetStyle()); e.DestroyWindow(); }
    Stop();
}
