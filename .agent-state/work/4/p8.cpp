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
static std::string Px(int y = 150) { HDC sc = ::GetDC(nullptr); std::string s; for (int i = -5; i < 12; ++i) { char bb[20]; sprintf(bb, "%x ", ::GetPixel(sc, 100 + i, y)); s += bb; } ::ReleaseDC(nullptr, sc); return s; }
class PF : public P { public: int Cap() { return GetCaptionHeight(); } };
struct D : P { BOOL drawn = 0; void OnDrawDragRect(LPCRECT a, LPCRECT b) override { Log("OnDrawDragRect %s %s", R(a).c_str(), R(b).c_str()); Log(" before %s", Px().c_str()); CDockablePane::OnDrawDragRect(a, b); Log(" after %s", Px().c_str()); } };
int main() {
    F* f = Start(); f->EnableDocking(CBRS_ALIGN_ANY); f->EnableAutoHidePanes(CBRS_ALIGN_ANY); f->ShowWindow(SW_SHOWNOACTIVATE); ::SetCursorPos(1000, 700); ++quiet;
    D a; names[&a] = "a"; a.Create(L"Pane a", f, CSize(103, 97), TRUE, 200, WS_CHILD | WS_VISIBLE | CBRS_LEFT | CBRS_FLOAT_MULTI); a.EnableDocking(CBRS_ALIGN_ANY); f->DockPane(&a); Pump(); --quiet;
    { CClientDC dc(&a); dc.FillSolidRect(0, 0, 90, 90, RGB(1, 2, 3)); a.SendMessage(WM_NCPAINT, 1, 0); Log("ncpaint: client pixel %x", dc.GetPixel(10, 10)); CWindowDC w(&a); Log("bottom caption lines"); for (int y : {0, 1, 17, 18, 19, 20}) Log(" y%d %x", y, w.GetPixel(60, y)); }
    Log("- drag"); for (int mode : {DT_STANDARD, DT_SMART}) { a.SetDockingMode((AFX_DOCK_TYPE)mode); CRect w; a.GetWindowRect(w); ::SetCursorPos(w.left + 20, w.top + 5); a.SendMessage(WM_LBUTTONDOWN, MK_LBUTTON, MAKELPARAM(20, -15)); a.Dump("down");
        for (int i = 1; i < 5; ++i) { ::SetCursorPos(w.left + 20 + i * 60, w.top + 5 + i * 60); a.SendMessage(WM_MOUSEMOVE, MK_LBUTTON, MAKELPARAM(20 + i * 60, -15 + i * 60)); a.Dump("move"); CWnd* c = CWnd::GetCapture(); Log("capture %s parent %s", W(c).c_str(), W(a.GetParent()).c_str()); }
        Log("up"); CWnd* c = CWnd::GetCapture(); if (c) { CPoint p; ::GetCursorPos(&p); c->ScreenToClient(&p); c->SendMessage(WM_LBUTTONUP, 0, MAKELPARAM(p.x, p.y)); } a.Dump("up"); a.Place("up"); ++quiet; a.DockToFrameWindow(CBRS_ALIGN_LEFT); a.Dump(""); --quiet; }
    CWnd* desk = CWnd::GetDesktopWindow(); { CWindowDC dc(desk); dc.FillSolidRect(80, 80, 300, 300, RGB(10, 200, 30)); } a.m_bDragMode = TRUE; a.OnDrawDragRect(CRect(100, 100, 200, 200), CRect(100, 100, 200, 200)); a.OnDrawDragRect(CRect(100, 100, 200, 200), nullptr); a.OnDrawDragRect(CRect(100, 100, 200, 200), CRect(120, 120, 200, 200)); a.m_bDragMode = FALSE;
    puts("- metrics"); auto show = [&](const char* t) { a.EnableGripper(TRUE); Log("%s: cy %d text %d btn %d", t, a.m_cyGripper, afxGlobalData.GetTextHeight(), CMFCCaptionButton::GetSize().cy); }; ++quiet; --quiet;
    NONCLIENTMETRICS nm = {sizeof nm}; ::SystemParametersInfo(SPI_GETNONCLIENTMETRICS, sizeof nm, &nm, 0); auto n0 = nm; auto apply = [&](const char* t) { ::SystemParametersInfo(SPI_SETNONCLIENTMETRICS, sizeof nm, &nm, 0); show("before update"); afxGlobalData.UpdateFonts(); afxGlobalData.UpdateSysColors(); show(t); afxGlobalData.OnSettingChange(); show("onsettingchange"); f->SendMessage(WM_SETTINGCHANGE); show("wm_settingchange"); nm = n0; };
    show("start"); nm.iSmCaptionHeight = 40; apply("small caption 40"); nm.iMenuHeight = 44; apply("menu 44"); nm.lfMenuFont.lfHeight = -30; apply("menu font 30"); nm.lfSmCaptionFont.lfHeight = -28; apply("caption font 28"); nm.lfMenuFont.lfHeight = -8; apply("menu font 8"); nm = n0; apply("restored");
    Done();
}
