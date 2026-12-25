#include "mdi.h"
struct D : CMDIFrameWnd { void PostNcDestroy() override {} }; struct DC_ : CMDIChildWnd { void PostNcDestroy() override {} };
void T(CWnd& f, CWnd& c, const char* w) { CString a, b; f.GetWindowText(a); c.GetWindowText(b); L("%s: frame '%ls' child '%ls'", w, (LPCWSTR)a, (LPCWSTR)b); }
int main() { Start(); g_log = false; const DWORD st = WS_CHILD | WS_VISIBLE | WS_OVERLAPPEDWINDOW;
 { Frame f; app.m_pMainWnd = &f; f.LoadFrame(IDR); f.ShowWindow(SW_SHOW); Child a, b; a.Create(nullptr, L"plain", st, CRect(0,0,99,99), &f); Pump(); g_log = true; T(f, a, "plain"); g_log = false; b.Create(nullptr, L"added", st | FWS_ADDTOTITLE | FWS_PREFIXTITLE, CRect(0,0,99,99), &f); Pump(); g_log = true; T(f, b, "added"); b.OnUpdateFrameTitle(TRUE); T(f, b, "update"); f.OnUpdateFrameTitle(TRUE); T(f, b, "update frame"); g_log = false; f.MDIMaximize(&b); Pump(); g_log = true; T(f, b, "max"); L("title '%ls'", (LPCWSTR)b.GetTitle()); g_log = false; }
 { D f; app.m_pMainWnd = &f; f.LoadFrame(IDR); f.ShowWindow(SW_SHOW); DC_ b; b.Create(nullptr, L"classic", st | FWS_ADDTOTITLE, CRect(0,0,99,99), &f); Pump(); g_log = true; T(f, b, "classic"); g_log = false; }
 Done(); }
