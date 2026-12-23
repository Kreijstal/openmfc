#include "p5.h"
static const char* Cls(CWnd* w) { return w ? w->GetRuntimeClass()->m_lpszClassName : "-"; }
static std::string Chain(HWND h) { std::string s; if (!::IsWindow(h)) return "gone"; for (; h; h = ::GetAncestor(h, GA_PARENT)) { if (h == ::GetDesktopWindow()) break; CWnd* p = CWnd::FromHandlePermanent(h); s += std::string(p ? Cls(p) : "?") + "<"; } return s; }
int main() {
    Start();
    for (int m = 0; m < 2; ++m) for (int cb : {m ? 4 : 0xf}) for (int n : {0, 1, 2}) for (int method : {(int)DM_MOUSE, (int)DM_DBL_CLICK, (int)DM_SHOW}) for (int vis : {1, 0}) {
        if (n < 2 && !vis) continue;
        P("---- mode %d cbs %x n %d method %d vis %d\n", m, cb, n, method, vis); Bar* b = Make(m); b->SetControlBarStyle(cb); auto* t = (Tabs*)b->m_pTabWnd;
        CButton w[2]; for (int i = 0; i < n; ++i) { w[i].Create(L"W", WS_CHILD, CRect(0,0,10,10), t, 300 + i); t->AddControl(&w[i], L"W", 0, 1); } if (!vis) t->ShowTab(1, FALSE);
        struct Pn : CDockablePane { void PostNcDestroy() override {} }; auto* d = new Pn; if (!n) d->Create(L"dock", fr, CRect(0, 0, 100, 100), TRUE, 950, WS_CHILD | WS_VISIBLE | CBRS_LEFT); CWnd* who = n ? t->GetTabWnd(0) : d; HWND h = who->m_hWnd, bh = b->m_hWnd; if (method == DM_MOUSE) ::SetCursorPos(300, 300);
        TR(P("=%d\n", b->FloatTab(who, 0, (AFX_DOCK_METHOD)method, 0))); ::ReleaseCapture();
        P(" %s bar %s\n", Chain(h).c_str(), Chain(bh).c_str()); if (::IsWindow(bh)) { P(" tabs %d bar vis %d\n", t->GetTabsNum(), b->IsVisible()); }
        if (::GetAncestor(h, GA_ROOT) != fr->m_hWnd && ::GetAncestor(h, GA_ROOT) != ::GetAncestor(bh, GA_ROOT)) ::DestroyWindow(::GetAncestor(h, GA_ROOT)); if (::IsWindow(bh)) { if (::GetAncestor(bh, GA_ROOT) != fr->m_hWnd) ::DestroyWindow(::GetAncestor(bh, GA_ROOT)); else b->DestroyWindow(); } }
    DONE;
}
