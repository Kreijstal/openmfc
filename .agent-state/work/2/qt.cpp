#include "ip.h"
int main() { Init(); auto quit = [](const char* w) { MSG m; int n = 0; while (::PeekMessage(&m, 0, WM_QUIT, WM_QUIT, PM_REMOVE)) ++n; printf("%s quit %d canexit %d\n", w, n, AfxOleCanExitApp()); };
 for (int lock : {0, 1}) { if (lock) AfxOleLockApp(); CFrameWnd* f = new CFrameWnd; f->Create(0, L"x"); app.m_pMainWnd = f; f->DestroyWindow(); quit("destroy"); f = new CFrameWnd; f->Create(0, L"x"); app.m_pMainWnd = f; f->SendMessage(WM_CLOSE); quit("close"); app.m_pMainWnd = 0; } Done(); }
