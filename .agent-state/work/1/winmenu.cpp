#include "mdi.h"
#include <initializer_list>
struct Bar : CMFCMenuBar { void PostNcDestroy() override {} };
struct F : Frame { Bar bar; BOOL show = TRUE, clientShow = TRUE; int shows = 0;
  BOOL OnShowPopupMenu(CMFCPopupMenu* p) override { ++shows; if (!clientShow) return FALSE; return CMDIFrameWndEx::OnShowPopupMenu(p); } };
void Items(CMFCPopupMenu* p) { std::string s; for (int i = 0; i < p->GetMenuItemCount(); ++i) { auto* m = p->GetMenuItem(i); char t[160]; sprintf(t, "[%x %ls%s img %d usr %d] ", m->m_nID, (LPCWSTR)m->m_strText, m->m_nStyle & TBBS_SEPARATOR ? "---" : "", m->GetImage(), m->m_bUserButton); s += t; } L("   %s", s.c_str()); }
struct P : CMFCPopupMenu { using CMFCPopupMenu::m_hMenu; };
void Try(F& f, const char* what, std::initializer_list<UINT> ids, bool isWindow) {
    HMENU h = CreatePopupMenu(); for (UINT id : ids) if (id) AppendMenuW(h, MF_STRING, id, L"x"); else AppendMenuW(h, MF_SEPARATOR, 0, 0);
    HMENU keep = f.m_hmenuWindow; if (isWindow) f.m_hmenuWindow = h;
    g_log = false; auto* p = new CMFCPopupMenu; p->SetAutoDestroy(FALSE); int n = f.shows;
    BOOL ok = p->Create(&f, 100, 100, h, FALSE, TRUE); g_log = true;
    L("%s: window %d always %d created %d shows %d idx", what, isWindow, f.m_bShowWindowsDlgAlways, ok, f.shows - n);
    if (ok && p->m_hWnd) { Items(p); g_log = false; BOOL r = f.ShowPopupMenu(p); g_log = true; L("  again %d", r); Items(p); g_log = false; p->SendMessage(WM_CLOSE); g_log = true; } 
    Pump(); f.m_hmenuWindow = keep;
}
int main() {
    Start(); F f; app.m_pMainWnd = &f; f.logMessages = false; g_log = false; f.LoadFrame(IDR);
    f.bar.Create(&f); f.EnableDocking(CBRS_ALIGN_ANY); f.DockPane(&f.bar); f.ShowWindow(SW_SHOW); Pump(); 
    g_log = true; f.EnableWindowsDialog(0x7300, L"Dlg", FALSE, FALSE); Child k;
    for (int kid = 0; kid < 2; ++kid) { if (kid) { g_log = false; k.Open(f, L"kid"); Pump(); g_log = true; } L("children %d", kid);
    for (int m = 0; m < 14; ++m) { HMENU any = CreatePopupMenu(); if (m == 1) AppendMenuW(any, 0, 0xff09, L"q"); if (m == 2) AppendMenuW(any, 0, 0xff08, L"q"); if (m == 3) { AppendMenuW(any, 0, 0xff09, L"q"); AppendMenuW(any, 0, 7, L"q"); } if (m == 4) AppendMenuW(any, 0, 0xff0a, L"q"); if (m == 5) for (int j = 0; j < 9; ++j) AppendMenuW(any, 0, 0xff00 + j, L"q"); if (m == 6) for (int j = 0; j < 12; ++j) AppendMenuW(any, 0, 20 + j, L"q"); if (m == 7) AppendMenuW(any, 0, 0xff00, L"q"); if (m == 8) AppendMenuW(any, 0, 0xe130, L"q"); if (m == 9) AppendMenuW(any, 0, 0xffff, L"q");
     if (m == 10) { AppendMenuW(any, 0, 7, L"q"); AppendMenuW(any, 0, 0xff09, L"q"); } if (m == 11) AppendMenuW(any, MF_POPUP, (UINT_PTR)CreatePopupMenu(), L"q");
     f.m_hmenuWindow = any; char n[9]; sprintf(n, "m%d", m); Try(f, n, {1, 0xe130}, 0); Try(f, n, {1, 2}, 0); } }
    g_log = false; Done();
}
