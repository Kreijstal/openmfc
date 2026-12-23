#include "p5.h"
static const char* Cls(CWnd* w) { return w ? w->GetRuntimeClass()->m_lpszClassName : "-"; }
static std::string Chain(HWND h) { std::string s; if (!::IsWindow(h)) return "gone"; for (; h; h = ::GetAncestor(h, GA_PARENT)) { if (h == ::GetDesktopWindow()) break; CWnd* p = CWnd::FromHandlePermanent(h); s += std::string(p ? Cls(p) : "?") + "<"; } return s; }
struct Pn : CDockablePane { void PostNcDestroy() override {} };
int main() {
    Start();
    for (int m = 0; m < 2; ++m) for (int cb : {m ? 0xf : 4}) for (int method : {(int)DM_MOUSE, (int)DM_DBL_CLICK}) for (int hide : {method == DM_MOUSE}) for (int which = 0; which < 6; ++which) {
        P("---- mode %d cbs %x method %d hide %d which %d\n", m, cb, method, hide, which); Bar* b = Make(m); b->SetControlBarStyle(cb); auto* t = (Tabs*)b->m_pTabWnd;
        CButton w[2]; for (int i = 0; i < 2; ++i) { w[i].Create(L"W", WS_CHILD, CRect(0,0,10,10), t, 300 + i); t->AddControl(&w[i], L"W", 0, i == 0); }
        CMFCOutlookBarPane* pg = m ? nullptr : b->CreateCustomPage(L"page"); Pn d; if (which == 5) { d.Create(L"dock", fr, CRect(0, 0, 100, 100), TRUE, 950, WS_CHILD | WS_VISIBLE | CBRS_LEFT); }
        CWnd* who = which == 0 ? t->GetTabWnd(0) : which == 1 ? t->GetTabWnd(1) : which == 2 ? (CWnd*)&w[0] : which == 3 ? t->GetTabWnd(2) : which == 4 ? (CWnd*)pg : &d; int idx = which == 2 ? 0 : which == 4 ? 2 : which == 5 ? 0 : which;
        if (which == 3) idx = 2; if (!who) { P("none\n"); Kill(b); continue; }
        HWND h = who->m_hWnd; if (method == DM_MOUSE) ::SetCursorPos(300, 300);
        TR(P("=%d\n", b->FloatTab(who, idx, (AFX_DOCK_METHOD)method, hide))); ::ReleaseCapture();
        CRect r; ::GetWindowRect(h, r); P(" %s tabs %d vis %d act %d rect %s drag %d\n", Chain(h).c_str(), t->GetTabsNum(), (::GetWindowLong(h, GWL_STYLE) & WS_VISIBLE) != 0, t->GetActiveTab(), R(r).c_str(), who->IsKindOf(RUNTIME_CLASS(CPane)) ? ((CPane*)who)->IsDragMode() : -1);
        if (CWnd* f = CWnd::FromHandlePermanent(::GetAncestor(h, GA_ROOT))) { CRect q; f->GetWindowRect(q); P(" root %s %s\n", Cls(f), R(q).c_str()); }
        if (::GetAncestor(h, GA_ROOT) != fr->m_hWnd) ::DestroyWindow(::GetAncestor(h, GA_ROOT)); if (d.m_hWnd) d.DestroyWindow(); Kill(b); }
    DONE;
}
