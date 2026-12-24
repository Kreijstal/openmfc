#include "spy.h"
struct App : SpyApp { void SetRegistryKeyBase2() { SetRegistryKey(L"ProbeAg3"); InitContextMenuManager(); InitKeyboardManager(); InitTooltipManager(); } } theApp;
void Run() {
    CMFCPopupMenu::SetAnimationType(CMFCPopupMenu::NO_ANIMATION);
    ::SetCursorPos(700, 500);
    auto* f = new SpyFrame; g_quiet = true;
    f->Create(nullptr, L"Frame", WS_OVERLAPPEDWINDOW, CRect(50, 50, 550, 450)); Names()[f->m_hWnd] = "frame"; theApp.m_pMainWnd = f;
    f->ShowWindow(SW_SHOW); f->UpdateWindow(); f->SetForegroundWindow(); Pump(200); g_quiet = false;
    for (int own = 0; own < 2; ++own) {
        Section(own ? "own bar" : "plain");
        HMENU m = SampleMenu();
        auto* p = new SpyPopup("popup", own); p->Members("constructed");
        BOOL ok; { CALL("Create"); ok = p->Create(f, 100, 100, m); } Log("= %d", ok);
        p->Members("created"); p->Windows("created");
        Log("focus %s", NameOf(::GetFocus()).c_str());
        Section("pump"); Pump(300);
        p->Members("pumped"); p->Windows("pumped");
        Section("close"); p->SendMessage(WM_CLOSE); Log("active %d focus %s", CMFCPopupMenu::GetActiveMenu() != 0, NameOf(::GetFocus()).c_str()); Pump(50);
    }
}
PROBE_MAIN()
