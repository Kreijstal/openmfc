#include "mdi.h"
struct F : Frame { BOOL CreateClient(LPCREATESTRUCT s, CMenu* m) override { HMENU h = m ? m->m_hMenu : 0; CWnd* w = this; HMENU bar = ::GetMenu(m_hWnd); L("CreateClient menu %d handle %d items %d sub2 %d sub1 %d perm %d bar %d", m != nullptr, h != 0, GetMenuItemCount(h), h == GetSubMenu(bar, 2), h == GetSubMenu(bar, 1), CMenu::FromHandlePermanent(h) != 0, bar != 0); BOOL r = CMDIFrameWndEx::CreateClient(s, m); L("hwin %d", m_hmenuWindow == GetSubMenu(bar, 2)); return r; } };
void Z(Frame& f) { for (HWND h = GetTopWindow(f); h; h = GetNextWindow(h, GW_HWNDNEXT)) { char n[64]; GetClassNameA(h, n, 64); CRect r; GetWindowRect(h, r); f.ScreenToClient(r); L("  z %s id %x vis %d st %x ex %x %s", strncmp(n, "Afx", 3) ? n : "Afx", GetDlgCtrlID(h) & 0xffff, IsWindowVisible(h), GetWindowLongW(h, GWL_STYLE), GetWindowLongW(h, GWL_EXSTYLE), R(r).c_str()); } }
struct Pane : CDockablePane { void PostNcDestroy() override {} };
int main() {
    Start(); F f; app.m_pMainWnd = &f; f.logMessages = false; f.LoadFrame(IDR); g_log = false; f.ShowWindow(SW_SHOWNORMAL); f.SetWindowPos(0, 100, 60, 500, 400, SWP_NOZORDER); Pump(); g_log = true; Z(f);
    g_log = false; f.EnableDocking(CBRS_ALIGN_ANY); Pane p; p.Create(L"P", &f, CRect(0, 0, 100, 100), TRUE, 701, WS_CHILD | WS_VISIBLE | CBRS_LEFT | CBRS_FLOAT_MULTI); p.EnableDocking(CBRS_ALIGN_ANY); f.DockPane(&p); Pump(); g_log = true; Z(f);
    ::SetWindowPos(f.m_hWndMDIClient, HWND_TOP, 0, 0, 10, 10, 0); g_log = false; f.RecalcLayout(); g_log = true; Z(f); g_log = false;
    f.AdjustClientArea(); f.ModifyStyle(0, 0); ::SetWindowLongW(f.m_hWndMDIClient, GWL_STYLE, WS_CHILD | WS_VISIBLE); f.AdjustClientArea(); g_log = true; Z(f);
    CStatusBar sb; sb.Create(&f); g_log = false; f.RecalcLayout(); g_log = true; L("classic bar"); Z(f);
    g_log = false; Done();
}
