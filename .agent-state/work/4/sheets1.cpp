#include "sheet_common.h"
int main() {
    Start(); INITCOMMONCONTROLSEX ic{sizeof ic, 0xffff}; InitCommonControlsEx(&ic); on = false;
    for (int k = 0; k < 6; ++k) { P a("a", L"A"), b("b", L"B"); S s; if (k == 1) a.t = Tpl(WS_CHILD | DS_SETFONT, 0, 0, 150, 80, L"A", L"MS Shell Dlg", 8), b.t = a.t; if (k == 2) a.t = Tpl(WS_CHILD | DS_SETFONT, 0, 0, 250, 180, L"A", L"MS Shell Dlg", 8), b.t = a.t; if (k == 3) a.t = Tpl(WS_CHILD, 0, 0, 150, 80, L"A"), b.t = a.t; if (k == 4) a.t = Tpl(WS_CHILD | DS_SETFONT, 0, 0, 150, 80, L"A", L"Arial", 14), b.t = a.t; a.m_psp.pResource = a.t.get(); b.m_psp.pResource = b.t.get(); s.AddPage(&a); s.AddPage(&b);
      auto rep = [&] { CRect r, c, w; s.GetWindowRect(w); auto pr = [&](const char* n, HWND w) { CRect q; ::GetWindowRect(w, q); s.ScreenToClient(q); printf(" %s %d,%d %dx%d", n, q.left, q.top, q.Width(), q.Height()); }; printf("%d: sheet %dx%d", k, w.Width(), w.Height()); pr("tab", s.GetTabControl()->GetSafeHwnd()); pr("page", a.m_hWnd); pr("ok", ::GetDlgItem(s, 1)); LOGFONT l{}; GetObject((HFONT)s.SendMessage(WM_GETFONT), sizeof l, &l); printf(" font %ls %d style %x/%x ex %x psh %x tab %x psp %x size %d %d %x\n", l.lfFaceName, l.lfHeight, s.GetStyle(), a.GetStyle(), s.GetExStyle(), s.m_psh.dwFlags, s.GetTabControl()->GetStyle(), a.m_psp.dwFlags, s.m_psh.dwSize, a.m_psp.dwSize, s.m_psh.ppsp ? s.m_psh.ppsp->dwFlags : 0); };
      if (k == 5) { s.idle = [&] { rep(); s.EndDialog(1); }; s.DoModal(); } else { s.Create(nullptr); rep(); s.DestroyWindow(); } }
    Stop();
}
