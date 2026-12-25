#include "fx.h"
#include "hook.h"
HRESULT WINAPI Thumb(HWND h, HBITMAP b, DWORD f) { BITMAP m{}; ::GetObject(b, sizeof m, &m); P("  thumb %d %dx%d flags %x\n", h != 0, (int)m.bmWidth, (int)m.bmHeight, f); return 0; }
HRESULT WINAPI Live(HWND h, HBITMAP b, POINT* p, DWORD f) { BITMAP m{}; ::GetObject(b, sizeof m, &m); P("  live %d %dx%d at %d,%d flags %x\n", h != 0, (int)m.bmWidth, (int)m.bmHeight, p ? p->x : -1, p ? p->y : -1, f); return 0; }
struct C : CMDIChildWndEx { void PostNcDestroy() override {} using CMDIChildWndEx::m_tabProxyWnd; bool on = false; LRESULT WindowProc(UINT m, WPARAM w, LPARAM l) override { if (on && (m == WM_PRINT || m == WM_PRINTCLIENT || m == WM_PAINT || m == WM_ERASEBKGND)) P("  msg %x %llx\n", m, m == WM_PRINT || m == WM_PRINTCLIENT ? (ULONGLONG)l : 0); return CMDIChildWndEx::WindowProc(m, w, l); } };
HRESULT WINAPI NoClass(REFCLSID, LPUNKNOWN, DWORD, REFIID, void** v) { if (v) *v = nullptr; return REGDB_E_CLASSNOTREG; }
struct F : CMDIFrameWndEx { void PostNcDestroy() override {} };
int main() {
    Start(L"T12Test"); ::LoadLibraryW(L"combase"); Hook(L"ole32", "CoCreateInstance", (void*)NoClass); Hook(L"combase", "CoCreateInstance", (void*)NoClass); Hook(L"dwmapi.dll", "DwmSetIconicThumbnail", (void*)Thumb); Hook(L"dwmapi.dll", "DwmSetIconicLivePreviewBitmap", (void*)Live);
    HMODULE d = ::GetModuleHandleW(L"openmfc.dll"); if (!d) d = ::GetModuleHandleW(L"mfc140u.dll");
    F f; theApp.m_pMainWnd = &f; CMenu bar, win; bar.CreateMenu(); win.CreatePopupMenu(); win.AppendMenuW(0, 1, L"a"); bar.AppendMenuW(MF_POPUP, (UINT_PTR)win.Detach(), L"W");
    f.CreateEx(0, AfxRegisterWndClass(0), L"Main", WS_OVERLAPPEDWINDOW, 0, 0, 800, 600, nullptr, bar.Detach()); theApp.EnableTaskbarInteraction(TRUE); f.EnableMDITabs(TRUE); f.ShowWindow(SW_SHOW);
    C a; OpenChild(a, L"A", WS_CHILD | WS_VISIBLE | WS_CAPTION, CRect(0, 0, 100, 100), f); PumpAll(); a.on = true;
    a.RegisterTaskbarTab(&a); P("proxy %d\n", a.m_tabProxyWnd.m_hWnd != 0);
    typedef void (*Fn)(void*, WPARAM, LPARAM); auto live = (Fn)::GetProcAddress(d, (LPCSTR)11006); auto thumb = (Fn)::GetProcAddress(d, (LPCSTR)11008);
    P("exports %d %d\n", live != 0, thumb != 0);
    P("via proxy\n"); a.m_tabProxyWnd.SendMessage(0x323, 0, MAKELONG(60, 100)); a.m_tabProxyWnd.SendMessage(0x326);
    struct G : CMDIChildWndEx { using CMDIChildWndEx::GetTaskbarPreviewWnd; }; CWnd* w = (a.*(&G::GetTaskbarPreviewWnd))(); P("preview wnd %s\n", w == &a ? "child" : w ? "other" : "null"); { CWnd v; v.Create(L"STATIC", L"v", WS_CHILD | WS_VISIBLE, CRect(0, 0, 50, 40), &a, AFX_IDW_PANE_FIRST); w = (a.*(&G::GetTaskbarPreviewWnd))(); P("preview wnd %s\n", w == &a ? "child" : w == &v ? "pane" : w ? "other" : "null"); a.m_tabProxyWnd.SendMessage(0x323, 0, MAKELONG(60, 100)); a.m_tabProxyWnd.SendMessage(0x326); v.DestroyWindow(); }
    fflush(stdout);
    for (LPARAM l : {(LPARAM)0, (LPARAM)MAKELONG(60, 100), (LPARAM)MAKELONG(200, 0)}) { P("live %llx\n", (ULONGLONG)l); if (live) live(&a, 0, l); P("thumb\n"); if (thumb) thumb(&a, 0, l); }
    a.DestroyWindow(); f.DestroyWindow(); End();
}
