#include "ip.h"
int main() { realDelete = true; Init(); auto quit = [](const char* w) { MSG m; int n = 0; while (::PeekMessage(&m, 0, WM_QUIT, WM_QUIT, PM_REMOVE)) ++n; printf("%s quit %d canexit %d\n", w, n, AfxOleCanExitApp()); };
 for (int item : {0, 1}) { Setup s(0); s.doc->m_bAutoDelete = TRUE; if (!item) { s.srv.site.Release(); delete s.item; } mainFrame->SendMessage(WM_CLOSE); quit(item ? "with item" : "no item"); app.m_pMainWnd = 0; } Done(); }
