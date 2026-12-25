#include "fx.h"
struct Frame : CFrameWndEx { void PostNcDestroy() override {} };
int main() {
    Start(); P("key %d profile %d\n", theApp.m_pszRegistryKey != 0, theApp.m_pszProfileName != 0);
    Frame f; theApp.m_pMainWnd = &f; f.Create(nullptr, L"Frame", WS_OVERLAPPEDWINDOW, CRect(50, 60, 650, 460)); f.EnableDocking(CBRS_ALIGN_ANY); f.ShowWindow(SW_SHOW); f.EnableFullScreenMode(777);
    for (int i = 0; i < 2; ++i) { try { f.ShowFullScreen(); P("ok\n"); } catch (CException* e) { P("threw %s\n", e->GetRuntimeClass()->m_lpszClassName); e->Delete(); } P("full %d\n", f.IsFullScreen()); R("win", WB(f)); }
    f.DestroyWindow(); End();
}
