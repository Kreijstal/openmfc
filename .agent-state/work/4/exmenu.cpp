#include "dlg.h"
#include <afxpopupmenu.h>
struct WApp : App {};
App theApp;
struct D : CDialogEx { int cmds = 0; BOOL OnCommand(WPARAM w, LPARAM l) override { printf(" cmd(%llx)", (long long)w); return CDialogEx::OnCommand(w, l); } void OnCancel() override { printf(" cancel"); } void OnOK() override { printf(" ok"); } };
struct M : CMFCPopupMenu { ~M() { } void PostNcDestroy() override { printf(" menu-destroyed"); CMFCPopupMenu::PostNcDestroy(); } };
int main() {
    Start(); CoInitialize(0); Tpl t(WS_POPUP | WS_CAPTION | WS_VISIBLE | DS_SETFONT, 20, 20, 250, 150, L"T", L"MS Shell Dlg", 8); t.item(L"BUTTON", L"b", WS_TABSTOP, 101, 5, 5, 40, 12).item(L"EDIT", L"e", WS_TABSTOP, 102, 5, 25, 40, 12);
    for (int k = 0; k < 11; ++k) { D d; d.CreateIndirect(t.get()); d.GetDlgItem(102)->SetFocus(); Pump(30); HMENU h = CreatePopupMenu(); AppendMenu(h, MF_STRING, 500, L"One"); AppendMenu(h, MF_STRING, 501, L"Two");
        CRect r; d.GetWindowRect(r); auto* m = new M; BOOL c = m->Create(&d, r.left + 200, r.top + 60, h, FALSE, TRUE); Pump(60); printf("%d: create %d active %d focus %d:", k, c, CMFCPopupMenu::GetActiveMenu() == m, GetDlgCtrlID(::GetFocus())); HWND mw = m->m_hWnd;
        CRect mr; ::GetWindowRect(mw, mr); auto mouse = [&](HWND w, UINT msg, POINT p) { ::SetCursorPos(p.x, p.y); ::ScreenToClient(w, &p); ::PostMessage(w, msg, 0, MAKELPARAM(p.x, p.y)); };
        switch (k) { case 0: mouse(d, WM_LBUTTONDOWN, CPoint(r.left + 20, r.bottom - 20)); break; case 1: mouse(::GetDlgItem(d, 101), WM_LBUTTONDOWN, CPoint(r.left + 20, r.top + 50)); break; case 2: ::PostMessage(d, WM_KEYDOWN, VK_ESCAPE, 0); break; case 3: ::PostMessage(d, WM_KEYDOWN, VK_DOWN, 0); ::PostMessage(d, WM_KEYDOWN, VK_RETURN, 0); break; case 4: d.SendMessage(WM_COMMAND, MAKELONG(500, 1)); break; case 5: ::PostMessage(d, WM_SYSKEYDOWN, VK_MENU, 0); break; case 6: ::PostMessage(d, WM_NCLBUTTONDOWN, HTCLIENT, MAKELPARAM(r.left + 50, r.top + 5)); break; case 7: mouse(d, WM_RBUTTONDOWN, CPoint(r.left + 20, r.bottom - 20)); break; case 8: d.DestroyWindow(); break; case 9: for (int z = 0; z < 3; ++z) { ::SendMessage(mw, WM_KEYDOWN, VK_DOWN, 0); auto* b = m->GetSelItem(); printf(" sel %d %x", b ? b->m_nID : -1, b ? b->m_nStyle : 0); } ::SendMessage(mw, WM_KEYDOWN, VK_RETURN, 0); break; case 10: ::PostMessage(d, WM_KEYDOWN, VK_DOWN, 0); Pump(40); { auto* b = m->GetSelItem(); printf(" sel %d %x", b ? b->m_nID : -1, b ? b->m_nStyle : 0); } ::PostMessage(d, WM_KEYDOWN, VK_RETURN, 0); break; }
        Pump(150); printf(" menu %d active %d focus %d\n", ::IsWindow(mw), CMFCPopupMenu::GetActiveMenu() != nullptr, GetDlgCtrlID(::GetFocus())); if (::IsWindow(mw)) ::SendMessage(mw, WM_CLOSE, 0, 0); Pump(30); if (d.m_hWnd) d.DestroyWindow(); printf("\n"); }
    Stop();
}
