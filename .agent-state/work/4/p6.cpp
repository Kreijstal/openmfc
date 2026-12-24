#include "dp.h"
class V : public CMFCVisualManager { DECLARE_DYNCREATE(V) public:
    void OnFillBarBackground(CDC* d, CBasePane* p, CRect r, CRect c, BOOL n) override { Log("vm fill bar %s %s %s nc %d", N(p).c_str(), R(r).c_str(), R(c).c_str(), n); CMFCVisualManager::OnFillBarBackground(d, p, r, c, n); }
    void OnDrawPaneBorder(CDC* d, CBasePane* p, CRect& r) override { Log("vm pane border %s %s", N(p).c_str(), R(r).c_str()); }
    void OnDrawPaneDivider(CDC* d, CPaneDivider* p, CRect r, BOOL a) override {}
    COLORREF OnDrawPaneCaption(CDC* d, CDockablePane* p, BOOL a, CRect c, CRect b) override { CRect q; d->GetClipBox(q); Log("vm caption %s active %d %s %s clip %s", N(p).c_str(), a, R(c).c_str(), R(b).c_str(), R(q).c_str()); return CMFCVisualManager::OnDrawPaneCaption(d, p, a, c, b); }
    void OnDrawCaptionButton(CDC* d, CMFCCaptionButton* b, BOOL a, BOOL h, BOOL m, BOOL dis, int img) override { Log("vm button hit %d active %d horz %d max %d dis %d img %d %s", b->GetHit(), a, h, m, dis, img, R(b->GetRect()).c_str()); }
    void OnErasePopupWindowButton(CDC*, CRect, CMFCDesktopAlertWndButton*) override {}
};
IMPLEMENT_DYNCREATE(V, CMFCVisualManager)
struct UI : CCmdUI {};
class PC : public P { public: void OnPaintDummy() {} int cmds = 0; BOOL OnCmdMsg(UINT id, int c, void* e, AFX_CMDHANDLERINFO* h) override { if (c == CN_UPDATE_COMMAND_UI) Log("update ui %d", id); return P::OnCmdMsg(id, c, e, h); } };
static void Tip(P& p, const char* t) { if (!p.m_pToolTip) return; Log("tips %s: count %d", t, p.m_pToolTip->GetToolCount()); for (int i = 0; i < p.m_pToolTip->GetToolCount(); ++i) { TOOLINFO ti = {sizeof ti}; wchar_t b[200] = L""; ti.lpszText = b; p.m_pToolTip->SendMessage(TTM_ENUMTOOLSW, i, (LPARAM)&ti); Log(" flags %x id %lld own %d rect %s text %ls", ti.uFlags, (long long)ti.uId, ti.hwnd == p.m_hWnd, R(ti.rect).c_str(), ti.lpszText == LPSTR_TEXTCALLBACKW ? L"callback" : ti.lpszText); } }
int main() {
    F* f = Start(); CMFCVisualManager::SetDefaultManager(RUNTIME_CLASS(V)); f->EnableDocking(CBRS_ALIGN_ANY); f->EnableAutoHidePanes(CBRS_ALIGN_ANY); f->ShowWindow(SW_SHOWNOACTIVATE); ::SetCursorPos(1000, 700); ++quiet;
    PC a; P b; names[&a] = "a"; names[&b] = "b"; a.Create(L"Pane a", f, CSize(103, 97), TRUE, 200, WS_CHILD | WS_VISIBLE | CBRS_LEFT | CBRS_FLOAT_MULTI); b.Create(L"b", f, CSize(100, 90), TRUE, 201, WS_CHILD | WS_VISIBLE | CBRS_BOTTOM);
    for (P* p : {(P*)&a, &b}) { p->EnableDocking(CBRS_ALIGN_ANY); f->DockPane(p); } a.Dump(""); Pump(); --quiet;
    puts("- paint"); a.RedrawWindow(nullptr, nullptr, RDW_INVALIDATE | RDW_ERASE | RDW_FRAME | RDW_UPDATENOW); a.m_bActive = TRUE; a.RedrawWindow(nullptr, nullptr, RDW_INVALIDATE | RDW_FRAME | RDW_UPDATENOW); a.m_bActive = FALSE;
    { CClientDC dc(&a); Log("erase %d", (int)a.SendMessage(WM_ERASEBKGND, (WPARAM)dc.m_hDC)); dc.FillSolidRect(0, 0, 50, 50, RGB(1, 2, 3)); a.Invalidate(FALSE); a.UpdateWindow(); Log("pixel is face %d", dc.GetPixel(10, 10) == ::GetSysColor(COLOR_BTNFACE)); }
    a.m_nBorderSize = 2; a.RedrawWindow(nullptr, nullptr, RDW_INVALIDATE | RDW_FRAME | RDW_UPDATENOW); a.m_nBorderSize = 0;
    puts("- caption buttons"); CRect w; a.GetWindowRect(w); a.RedrawButton(a.FindButtonByHit(HTCLOSE)); a.SendMessage(WM_NCMOUSEMOVE, HTCLOSE, MAKELPARAM(w.right - 8, w.top + 8)); a.Dump("hot"); a.Tail("hot"); a.SendMessage(WM_CANCELMODE); a.Tail("stop");
    puts("- tooltips"); Tip(a, "docked"); a.UpdateTooltips(); Tip(a, "again"); a.EnableGripper(FALSE); Tip(a, "no gripper"); a.EnableGripper(TRUE); 
    for (UINT id : {HTCLOSE, 9, 8, 77, 0}) { NMTTDISPINFOW n = {}; n.hdr.hwndFrom = a.m_pToolTip ? a.m_pToolTip->m_hWnd : nullptr; n.hdr.idFrom = id; n.hdr.code = TTN_NEEDTEXTW; n.lpszText = n.szText; LRESULT r = a.SendMessage(WM_NOTIFY, id, (LPARAM)&n); Log(" need %d -> %lld '%ls'", id, (long long)r, n.lpszText ? n.lpszText : L"null"); }
    for (WPARAM t : {1, 2, 0xffff, 0}) { CToolTipCtrl* o = a.m_pToolTip; Log(" update tips %llx -> %lld", (long long)t, (long long)a.SendMessage(AFX_WM_UPDATETOOLTIPS, t, 0)); a.Tail("u"); }
    f->SendMessage(WM_SETTINGCHANGE, 0, 0); a.Tail("s");
    puts("- cmdui"); CButton bt; bt.Create(L"x", WS_CHILD | WS_VISIBLE, CRect(5, 5, 50, 20), &a, 55); a.OnUpdateCmdUI(f, TRUE); Log("button enabled %d", bt.IsWindowEnabled()); a.OnUpdateCmdUI(f, FALSE); ++quiet; a.ShowPane(FALSE, FALSE, FALSE); --quiet; a.OnUpdateCmdUI(f, TRUE); ++quiet; a.ShowPane(TRUE, FALSE, FALSE); --quiet;
    a.SetFocus(); CWnd* fo = CWnd::GetFocus(); Log("focus %s", fo == &bt ? "child" : W(fo).c_str()); a.Dump("focus"); f->SetFocus(); a.SendMessage(WM_SETFOCUS); fo = CWnd::GetFocus(); Log("focus %s", fo == &bt ? "child" : W(fo).c_str()); 
    a.SendMessage(WM_RBUTTONDOWN, 0, MAKELPARAM(5, 5)); fo = CWnd::GetFocus(); Log("rb focus %s", fo == &bt ? "child" : W(fo).c_str()); a.Dump("rb");
    puts("- active"); f->ActivateFrame(); a.SendMessage(WM_MOUSEACTIVATE, (WPARAM)f->m_hWnd, MAKELPARAM(HTCLIENT, WM_LBUTTONDOWN)); a.Dump("mouseactivate"); 
    MSG m = {bt.m_hWnd, WM_KEYDOWN, VK_TAB, 1}; Log("pretranslate tab %d", a.PreTranslateMessage(&m)); m = {bt.m_hWnd, WM_KEYDOWN, VK_ESCAPE, 1}; Log("pretranslate esc %d", a.PreTranslateMessage(&m)); m = {bt.m_hWnd, WM_KEYDOWN, 'A', 1}; Log("pretranslate a %d", a.PreTranslateMessage(&m)); m = {bt.m_hWnd, WM_LBUTTONDOWN, 0, 1}; Log("pretranslate ld %d", a.PreTranslateMessage(&m)); m = {a.m_hWnd, WM_MOUSEMOVE, 0, 1}; Log("pretranslate mm %d", a.PreTranslateMessage(&m)); m = {a.m_hWnd, WM_NCMOUSEMOVE, 0, 1}; Log("pretranslate ncmm %d", a.PreTranslateMessage(&m)); a.Dump("pt"); a.Tail("pt");
    puts("- grips"); ++quiet; a.Dump(""); --quiet; a.EnableGripper(FALSE); a.Dump("off"); a.SendMessage(WM_SETTINGCHANGE); a.Dump("setting"); a.EnableGripper(TRUE); a.Dump("on"); a.EnableGripper(5); a.Dump("5"); a.EnableGripper(TRUE);
    CRect r0; HDC sc = ::GetDC(nullptr); CRect o1(100, 100, 200, 200), o2(0, 0, 0, 0); COLORREF before[4]; for (int i = 0; i < 4; ++i) before[i] = ::GetPixel(sc, 101 + i * 3, 150); a.OnDrawDragRect(o1, o2); std::string s; for (int i = -5; i < 12; ++i) { char bb[20]; sprintf(bb, "%x ", ::GetPixel(sc, 100 + i, 150)); s += bb; } Log("dragrect %s", s.c_str()); a.OnDrawDragRect(o2, o1); s.clear(); for (int i = -5; i < 12; ++i) { char bb[20]; sprintf(bb, "%x ", ::GetPixel(sc, 100 + i, 150)); s += bb; } Log("erased %s", s.c_str());
    Done();
}
