#include "mdi.h"
struct Bar : CMFCRibbonBar { Bar() : CMFCRibbonBar(TRUE) {} using CMFCRibbonBar::m_bMaximizeMode; using CMFCRibbonBar::m_bIsMaximized; using CMFCRibbonBar::m_rectSysButtons; using CMFCRibbonBar::m_rectCaption; void PostNcDestroy() override {} };
struct Status : CMFCRibbonStatusBar { void PostNcDestroy() override {} };
void S(Frame& f, Bar& b, const char* w) { CRect a, c, r; f.GetWindowRect(a); f.GetClientRect(c); GetWindowRect(f.m_hWndMDIClient, r); f.ScreenToClient(r); CRect q; b.GetWindowRect(q); f.ScreenToClient(q); L("%p %zu"+(getenv("PTR")?0:6), &b, (size_t)((char*)&b.m_bMaximizeMode-(char*)&b)); L("%s: max %d ismax %d sys %d cap %dx%d frame %s client %s mdi %s ribbon %s style %x", w, b.m_bMaximizeMode, b.m_bIsMaximized, !b.m_rectSysButtons.IsRectEmpty(), 0, b.m_rectCaption.Height(), R(a).c_str(), R(c).c_str(), R(r).c_str(), R(q).c_str(), GetWindowLongW(f, GWL_STYLE)); }
int main() {
    Start(); Frame f; Bar b; Status st; app.m_pMainWnd = &f; f.logMessages = false; g_log = false; f.LoadFrame(IDR); g_log = true; 
    L("create ribbon %d", b.Create(&f)); L("same %d menu %d", f.GetRibbonBar() == &b, ::GetMenu(f) != 0); auto* cat = b.AddCategory(L"&Home", 0, 0); auto* p = cat->AddPanel(L"Panel"); p->Add(new CMFCRibbonButton(0x7200, L"&Button")); g_log = false; st.Create(&f); f.EnableDocking(CBRS_ALIGN_ANY); f.RecalcLayout(); g_log = true; S(f, b, "created");
    L("show"); { In i; f.ShowWindow(SW_SHOWNORMAL); g_log = false; Pump(); g_log = true; } S(f, b, "shown"); Child c, d; g_log = false; c.Open(f, L"one"); d.Open(f, L"two"); Pump(); g_log = true; S(f, b, "children");
    g_log = false; f.MDIMaximize(&d); Pump(); g_log = true; S(f, b, "max child"); g_log = false; f.MDIActivate(&c); Pump(); g_log = true; S(f, b, "activate"); g_log = false; f.MDIRestore(&c); Pump(); g_log = true; S(f, b, "restore child"); 
    g_log = false; b.SetMaximizeMode(TRUE, &c); g_log = true; S(f, b, "forced"); f.OnUpdateFrameMenu(nullptr); S(f, b, "menu"); g_log = false; f.MDIMaximize(&d); Pump(); b.SetMaximizeMode(FALSE); g_log = true; f.OnUpdateFrameMenu(nullptr); S(f, b, "menu max");
    g_log = false; f.ShowWindow(SW_MAXIMIZE); Pump(); g_log = true; S(f, b, "frame max"); g_log = false; f.ShowWindow(SW_MINIMIZE); Pump(); g_log = true; S(f, b, "frame min"); g_log = false; f.ShowWindow(SW_RESTORE); f.ShowWindow(SW_RESTORE); Pump(); g_log = true; S(f, b, "frame restored");
    L("full"); g_log = false; f.EnableFullScreenMode(0x7999); f.EnableFullScreenMainMenu(FALSE); f.ShowFullScreen(); Pump(); g_log = true; L("is %d", f.IsFullScreen()); S(f, b, "full"); g_log = false; f.ShowFullScreen(); Pump(); g_log = true; L("is %d", f.IsFullScreen()); S(f, b, "back");
    L("title"); f.SetWindowText(L"xyz"); f.SendMessage(WM_NCACTIVATE, 0, 0); for (int x = 0; x < 300; x += 60) for (int y = 0; y < 60; y += 12) { CRect w; f.GetWindowRect(w); L("hit %d,%d %d", x, y, (int)f.SendMessage(WM_NCHITTEST, 0, MAKELPARAM(w.left + x, w.top + y))); }
    L("destroy"); g_log = false; f.DestroyWindow(); g_log = true; L("ribbon %d", f.GetRibbonBar() != 0);
    Done();
}
