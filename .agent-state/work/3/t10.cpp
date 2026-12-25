#include "fx.h"
#include "hook.h"
HRESULT WINAPI NoClass(REFCLSID, LPUNKNOWN, DWORD, REFIID, void** v) { if (v) *v = nullptr; return REGDB_E_CLASSNOTREG; }
struct C : CMDIChildWndEx { void PostNcDestroy() override {} using CMDIChildWndEx::m_tabProxyWnd; using CMDIChildWndEx::m_bTabRegistered; };
struct F : CMDIFrameWndEx { void PostNcDestroy() override {} };
int main() {
    Start(L"T10Test"); ::LoadLibraryW(L"combase"); Hook(L"ole32", "CoCreateInstance", (void*)NoClass); Hook(L"combase", "CoCreateInstance", (void*)NoClass);
    F f; theApp.m_pMainWnd = &f; CMenu bar, win; bar.CreateMenu(); win.CreatePopupMenu(); win.AppendMenuW(0, 1, L"a"); bar.AppendMenuW(MF_POPUP, (UINT_PTR)win.Detach(), L"W");
    f.CreateEx(0, AfxRegisterWndClass(0), L"Main", WS_OVERLAPPEDWINDOW, 0, 0, 800, 600, nullptr, bar.Detach()); f.EnableMDITabs(TRUE); f.ShowWindow(SW_SHOW);
    P("list %d enabled %d\n", theApp.GetITaskbarList3() != nullptr, theApp.EnableTaskbarInteraction(TRUE));
    C a, b; OpenChild(a, L"A", WS_CHILD | WS_VISIBLE | WS_OVERLAPPED | WS_CAPTION | WS_THICKFRAME, CRect(0, 0, 100, 100), f); OpenChild(b, L"B", WS_CHILD | WS_VISIBLE | WS_CAPTION, CRect(0, 0, 100, 100), f); PumpAll();
    for (C* c : {&a, &b}) { P("supported %d registered %d proxy %d count %d inv %d\n", c->IsTaskbarTabsSupportEnabled(), c->IsRegisteredWithTaskbarTabs(), c->m_tabProxyWnd.GetSafeHwnd() != 0, f.GetRegisteredWithTaskBarMDIChildCount(), c->InvalidateIconicBitmaps());
      c->RegisterTaskbarTab(nullptr); P(" after reg %d proxy %d count %d\n", c->IsRegisteredWithTaskbarTabs(), c->m_tabProxyWnd.GetSafeHwnd() != 0, f.GetRegisteredWithTaskBarMDIChildCount());
      c->RegisterTaskbarTab(c == &b ? &a : &b); P(" after reg2 %d proxy %d count %d\n", c->IsRegisteredWithTaskbarTabs(), c->m_tabProxyWnd.GetSafeHwnd() != 0, f.GetRegisteredWithTaskBarMDIChildCount()); }
    { wchar_t n[80]{}; ::GetClassNameW(a.m_tabProxyWnd, n, 80); std::wstring s(n); P("class %ls find %d\n", s.substr(0, 4).c_str(), ::FindWindowW(n, L"A") == a.m_tabProxyWnd.m_hWnd); R("proxy", WB(a.m_tabProxyWnd)); P("%lx %lx vis %d\n", a.m_tabProxyWnd.GetStyle(), a.m_tabProxyWnd.GetExStyle(), a.m_tabProxyWnd.IsWindowVisible()); }
    a.DestroyWindow(); b.DestroyWindow(); f.DestroyWindow(); End();
}
