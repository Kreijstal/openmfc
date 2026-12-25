#include "mdi.h"
struct Rib : CMFCRibbonBar { Rib(BOOL c) : CMFCRibbonBar(c) {} void PostNcDestroy() override {} void RecalcLayout() override { L("ribbon recalc"); CMFCRibbonBar::RecalcLayout(); } };
Frame* fr; Rib* ri; bool on = false;
const char* W(HWND h) { return h == fr->m_hWnd ? "frame" : h == ri->m_hWnd ? "ribbon" : h == fr->m_hWndMDIClient ? "client" : "other"; }
LRESULT CALLBACK Sent(int c, WPARAM w, LPARAM l) { auto* m = (CWPSTRUCT*)l; if (on && c >= 0) L("sent %s %s %llx", W(m->hwnd), MsgName(m->message), m->message == WM_ACTIVATE || m->message == WM_NCACTIVATE ? (long long)m->wParam : 0); return CallNextHookEx(0, c, w, l); }
int main() {
    Start(); SetWindowsHookExW(WH_CALLWNDPROC, Sent, nullptr, GetCurrentThreadId());
    for (int cap = 0; cap < 2; ++cap) { g_log = false; Frame f; Rib r(cap); fr = &f; ri = &r; app.m_pMainWnd = &f; f.logMessages = false; f.LoadFrame(IDR); r.Create(&f); f.ShowWindow(SW_SHOW); Pump(); g_log = true; L("== caption %d", cap); 
     for (int v = 1; v >= 0; --v) { L("- %d", v); on = true; f.SendMessage(AFX_WM_POSTSETPREVIEWFRAME, v, 0); on = false; CRect u; L("update ribbon %d frame %d", ::GetUpdateRect(r, u, FALSE), ::GetUpdateRect(f, u, FALSE)); g_log = false; Pump(); g_log = true; }
     g_log = false; f.DestroyWindow(); g_log = true; }
    g_log = false; Done(); }
