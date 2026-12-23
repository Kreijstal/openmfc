#include "tt.h"
App app;
struct Acc : CMFCToolBar { void Base(BOOL b) { CMFCToolBar::OnCustomizeMode(b); } using CMFCToolBar::OnCustomizeMode; using CMFCToolBar::m_iHighlighted; using CMFCToolBar::m_iHot; using CMFCToolBar::m_iSelected; using CMFCToolBar::m_ptLastMouse; using CMFCToolBar::m_bTracked; using CMFCToolBar::m_pDragButton; };
#ifdef MODEL_TB
#define CUSTOMIZE(k) do { tb->Base(k); tb->EnableWindow(!(k)); } while (0)
#else
#define CUSTOMIZE(k) tb->OnCustomizeMode(k)
#endif
static const char* Cur() { HCURSOR c = ::GetCursor(); return c == ::LoadCursor(0, IDC_WAIT) ? "same" : c == ::LoadCursor(0, IDC_ARROW) ? "arrow" : c == ::LoadCursor(0, IDC_SIZENS) ? "sizens" : c == ::LoadCursor(0, IDC_SIZEWE) ? "sizewe" : c == ::LoadCursor(0, IDC_HAND) ? "hand" : c ? "other" : "null"; }
int main() {
    Init(); static Frame f; f.Create(nullptr, L"f", WS_POPUP | WS_VISIBLE, CRect(0, 0, 600, 500)); f.EnableDocking(CBRS_ALIGN_ANY);
    BarTabs b; b.SetMode2003(TRUE); auto* t = new TTabs; b.Create(L"S", &f, CRect(0, 0, 200, 400), 900, WS_CHILD | WS_VISIBLE); b.Swap(t); b.CWnd::SetWindowPos(0, 0, 0, 220, 420, SWP_NOZORDER | SWP_NOACTIVATE);
    CButton w[4]; for (int i = 0; i < 4; ++i) { wchar_t s[9]; wsprintf(s, L"W%d", i); w[i].Create(s, WS_CHILD, CRect(0,0,10,10), t, 300 + i); t->AddControl(&w[i], s, i, 1); }
    t->SetVisiblePageButtons(1); t->RecalcLayout(); f.UpdateWindow(); DumpTabs(t);
    auto* tb = (Acc*)(CMFCToolBar*)&t->m_wndToolBar;
    auto st = [&] { P(" enabled %d customize %d hot %d hi %d sel %d count %d focus %d\n", tb->IsWindowEnabled(), CMFCToolBar::IsCustomizeMode(), tb->m_iHot, tb->m_iHighlighted, tb->m_iSelected, tb->GetCount(), ::GetFocus() == tb->m_hWnd); };
    st(); for (int k : {1, 1, 0, 0, 5, 0}) { P("customize %d\n", k); TH(CUSTOMIZE(k)); st(); }
    P("customize app wide\n"); CMFCToolBar::SetCustomizeMode(TRUE); st(); CMFCToolBar::SetCustomizeMode(FALSE); st();
    CMFCToolBar plain; plain.Create(&f); P("plain customize\n"); auto* pl = (Acc*)&plain; TH(pl->OnCustomizeMode(TRUE)); P(" enabled %d\n", plain.IsWindowEnabled()); TH(pl->OnCustomizeMode(FALSE));
    for (int cust = 0; cust < 2; ++cust) { CMFCToolBar::SetCustomizeMode(cust); if (cust) tb->EnableWindow(TRUE); for (int i = -1; i < tb->GetCount() + 2; ++i) for (int en = 0; en < 2; ++en) { CRect r; CPoint p(2, 2); if (i >= 0 && i < tb->GetCount()) { r = tb->GetButton(i)->Rect(); p = r.CenterPoint(); if (en) tb->SetButtonStyle(i, TBBS_DISABLED); } else if (i > 0) p = CPoint(-20, 5); P("cust %d button %d dis %d at %d,%d hit %d\n", cust, i, en, (int)p.x, (int)p.y, tb->HitTest(p)); CPoint q(p); tb->ClientToScreen(&q); ::SetCursorPos(q.x, q.y);
        for (UINT h : {HTCLIENT, HTBORDER}) for (UINT msg : {0u, (UINT)WM_MOUSEMOVE, (UINT)WM_LBUTTONDOWN}) { ::SetCursor(::LoadCursor(0, IDC_WAIT)); int r0 = tb->SendMessage(WM_SETCURSOR, (WPARAM)tb->m_hWnd, MAKELPARAM(h, msg)); P("  %d %s", r0, Cur()); } P("\n"); if (i >= 0 && i < tb->GetCount()) tb->SetButtonStyle(i, 0); } }
    CMFCToolBar::SetCustomizeMode(FALSE); b.DestroyWindow();
    // standalone toolbar with no parent bar
    DONE;
}
