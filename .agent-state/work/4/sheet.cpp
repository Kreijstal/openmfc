#include "sheet_common.h"
int main() {
    Start(); INITCOMMONCONTROLSEX ic{sizeof ic, 0xffff}; InitCommonControlsEx(&ic); CWnd own; own.CreateEx(0, AfxRegisterWndClass(0), L"o", WS_OVERLAPPEDWINDOW | WS_VISIBLE, 0, 0, 500, 400, 0, 0);
    for (int k = 0; k < 14; ++k) for (DWORD style : {(DWORD)-1, (DWORD)(WS_POPUP | WS_CAPTION | WS_SYSMENU | WS_VISIBLE | WS_THICKFRAME | DS_SETFONT)}) { if (style != (DWORD)-1 && k > 0) continue; P a("a", L"A"), b("b", L"B"); S s; s.AddPage(&a); s.AddPage(&b); if (k >= 12) s.SetWizardMode(); printf("modeless %d:", k); BOOL c = s.Create(&own, style); printf(" = %d\n", c); on = false; Pump(40); on = true; mmi(s); printf("  ");
        HWND h = s.m_hWnd; auto pm = [&](UINT m, WPARAM w, LPARAM l = 0) { ::PostMessage(h, m, w, l); };
        switch (k) { case 0: pm(WM_CLOSE, 0); break; case 1: pm(WM_SYSCOMMAND, SC_CLOSE); break; case 2: pm(WM_KEYDOWN, VK_ESCAPE); break; case 3: s.DestroyWindow(); break; case 4: pm(WM_KEYDOWN, VK_RETURN); break; case 5: s.EndDialog(9); break; case 6: s.PressButton(PSBTN_OK); break; case 7: s.PressButton(PSBTN_CANCEL); break; case 8: s.SetActivePage(1); break; case 9: ::PostMessage(a.m_hWnd, WM_CLOSE, 0, 0); break; case 10: pm(WM_COMMAND, IDCANCEL); break; case 11: a.killOk = false; s.PressButton(PSBTN_OK); break; case 12: s.PressButton(PSBTN_FINISH); break; case 13: s.PressButton(PSBTN_NEXT); break; }
        Pump(100); printf(" / "); if (::IsWindow(h)) ::PostMessage(h, WM_NULL, 0, 0); Pump(50); printf(" | exists %d hwnd %d act %d\n", ::IsWindow(h), s.m_hWnd != 0, GetActiveWindow() == own); on = false; if (s.m_hWnd) s.DestroyWindow(); on = true; }
    Stop();
}
