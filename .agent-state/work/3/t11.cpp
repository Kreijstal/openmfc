#include "fx.h"
#include "hook.h"
HRESULT res; HRESULT WINAPI Inv(HWND h) { P("  dwm inval %d\n", h != 0); return res; }
HRESULT WINAPI NoClass(REFCLSID, LPUNKNOWN, DWORD, REFIID, void** v) { if (v) *v = nullptr; return REGDB_E_CLASSNOTREG; }
struct C : CMDIChildWndEx { void PostNcDestroy() override {} using CMDIChildWndEx::m_tabProxyWnd; using CMDIChildWndEx::m_bTabRegistered; };
struct F : CMDIFrameWndEx { void PostNcDestroy() override {} };
int main() {
    Start(L"T10Test"); Hook(L"dwmapi.dll", "DwmInvalidateIconicBitmaps", (void*)Inv); ::LoadLibraryW(L"combase"); Hook(L"ole32", "CoCreateInstance", (void*)NoClass); Hook(L"combase", "CoCreateInstance", (void*)NoClass);
    F f; theApp.m_pMainWnd = &f; CMenu bar, win; bar.CreateMenu(); win.CreatePopupMenu(); win.AppendMenuW(0, 1, L"a"); bar.AppendMenuW(MF_POPUP, (UINT_PTR)win.Detach(), L"W");
    f.CreateEx(0, AfxRegisterWndClass(0), L"Main", WS_OVERLAPPEDWINDOW, 0, 0, 800, 600, nullptr, bar.Detach()); f.EnableMDITabs(TRUE); f.ShowWindow(SW_SHOW);
    P("list %d enabled %d\n", theApp.GetITaskbarList3() != nullptr, theApp.EnableTaskbarInteraction(TRUE));
    C a, b; OpenChild(a, L"A", WS_CHILD | WS_VISIBLE | WS_OVERLAPPED | WS_CAPTION | WS_THICKFRAME, CRect(0, 0, 100, 100), f); OpenChild(b, L"B", WS_CHILD | WS_VISIBLE | WS_CAPTION, CRect(0, 0, 100, 100), f); PumpAll();
    for (C* c : {&a, &b}) { P("supported %d registered %d proxy %d count %d inv %d\n", c->IsTaskbarTabsSupportEnabled(), c->IsRegisteredWithTaskbarTabs(), c->m_tabProxyWnd.GetSafeHwnd() != 0, f.GetRegisteredWithTaskBarMDIChildCount(), c->InvalidateIconicBitmaps());
      c->RegisterTaskbarTab(nullptr); P(" after reg %d proxy %d count %d\n", c->IsRegisteredWithTaskbarTabs(), c->m_tabProxyWnd.GetSafeHwnd() != 0, f.GetRegisteredWithTaskBarMDIChildCount());
      c->RegisterTaskbarTab(c == &b ? &a : &b); P(" after reg2 %d proxy %d count %d\n", c->IsRegisteredWithTaskbarTabs(), c->m_tabProxyWnd.GetSafeHwnd() != 0, f.GetRegisteredWithTaskBarMDIChildCount()); }
    res = E_FAIL; P("fail %d\n", a.InvalidateIconicBitmaps()); res = S_FALSE; P("false %d\n", a.InvalidateIconicBitmaps());
    a.DestroyWindow(); b.DestroyWindow(); f.DestroyWindow(); End();
}
