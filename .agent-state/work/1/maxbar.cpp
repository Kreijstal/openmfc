#include "mdi.h"
struct Bar : CMFCMenuBar { void PostNcDestroy() override {} };
int main() {
    Start(); Frame f; app.m_pMainWnd = &f; f.logMessages = false; g_log = false; f.LoadFrame(IDR); Bar b; b.Create(&f); b.EnableDocking(CBRS_ALIGN_ANY); f.EnableDocking(CBRS_ALIGN_ANY); f.DockPane(&b); f.ShowWindow(SW_SHOWNORMAL); 
    Child c, d; c.Open(f, L"one"); d.Open(f, L"two"); Pump(); f.MDIMaximize(&d); g_log = true; L("after maximize %d", b.GetCount()); Pump(); L("pumped %d", b.GetCount());
    auto reset = [&] { g_log = false; b.SetMaximizeMode(FALSE); Pump(); g_log = true; };
    auto say = [&](const char* w) { L("%s: %d", w, b.GetCount()); reset(); }; reset(); L("reset %d", b.GetCount());
    g_log = false; f.SendMessageToDescendants(0); f.RecalcLayout(); g_log = true; say("recalc"); g_log = false; f.SendMessage(0x363, TRUE, 0); g_log = true; say("idle"); g_log = false; ::SendMessage(f.m_hWndMDIClient, WM_MDIREFRESHMENU, 0, 0); g_log = true; say("refresh");
    g_log = false; d.SendMessage(WM_SIZE, SIZE_MAXIMIZED, 0); g_log = true; say("child size"); g_log = false; f.OnUpdateFrameMenu(nullptr); g_log = true; say("frame menu"); g_log = false; d.OnUpdateFrameTitle(TRUE); f.OnUpdateFrameTitle(TRUE); g_log = true; say("title"); g_log = false; f.MDIActivate(&c); Pump(); g_log = true; say("activate"); g_log = false; f.OnSetMenu(nullptr); g_log = true; say("setmenu"); g_log = false; ::SendMessage(f.m_hWndMDIClient, WM_MDISETMENU, 0, 0); g_log = true; say("mdisetmenu");
    g_log = false; Done();
}
