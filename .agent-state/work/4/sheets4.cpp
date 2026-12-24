#include "sheet_common.h"
int main() { Start(); INITCOMMONCONTROLSEX ic{sizeof ic, 0xffff}; InitCommonControlsEx(&ic); on = false;
    for (DWORD wz : {0ul, (DWORD)PSH_WIZARD, (DWORD)PSH_WIZARD97, (DWORD)PSH_WIZARD_LITE}) for (int m = 0; m < 4; ++m) { P a("a", L"A"); S s; s.AddPage(&a); s.m_psh.dwFlags |= wz; auto rep = [&] { printf("wz %x mode %d style %x ex %x flags %x\n", wz, m, s.GetStyle(), s.GetExStyle(), s.m_psh.dwFlags); }; if (m == 0) { s.idle = [&] { rep(); s.EndDialog(1); }; s.DoModal(); } else { s.Create(nullptr, m == 1 ? (DWORD)-1 : m == 2 ? WS_POPUP | WS_CAPTION | WS_SYSMENU | WS_VISIBLE : WS_POPUP | WS_CAPTION | WS_VISIBLE, m == 3 ? WS_EX_TOPMOST : 0); rep(); s.DestroyWindow(); } }
    Stop(); }
