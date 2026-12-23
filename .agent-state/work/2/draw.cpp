#include "tabs.h"
static bool vlogging(); static void M(CDC* d, char c) { if (!vlogging()) ::GdiComment(d->m_hDC, 1, (BYTE*)&c); }
static bool vlog = false, passthru = false;
static bool vlogging() { return vlog; }
static const char* C(COLORREF c) { static char b[8][16]; static int i; i = (i + 1) % 8; static const int sys[] = {COLOR_BTNFACE, COLOR_BTNSHADOW, COLOR_3DDKSHADOW, COLOR_WINDOW, COLOR_WINDOWTEXT, COLOR_BTNTEXT, COLOR_BTNHIGHLIGHT, COLOR_GRAYTEXT, COLOR_HIGHLIGHT}; if ((c & 0xffff) >= 1 && (c & 0xffff) <= 8) { static const char* v[] = {"", "vDark", "vBlack", "vHilite", "vFace", "vDkShadow", "vLight", "brFace", "brBlack"}; return v[c & 0xffff]; } static const char* n[] = {"face", "shadow", "dark", "window", "wtext", "btext", "hilite", "gray", "sel"}; for (int k = 0; k < 9; ++k) if (c == GetSysColor(sys[k])) { strcpy(b[i], n[k]); return b[i]; } sprintf(b[i], "%06lx", c); return b[i]; }
static CString Font(CDC* d) { LOGFONT f{}; if (CFont* p = d->GetCurrentFont()) p->GetLogFont(&f); LOGFONT r{}, b{}; GetGlobalData()->fontRegular.GetLogFont(&r); GetGlobalData()->fontBold.GetLogFont(&b); CString s; s.Format(L"font%s bk%d tc%hs", f.lfWeight == b.lfWeight && f.lfHeight == b.lfHeight ? L"B" : f.lfWeight == r.lfWeight && f.lfHeight == r.lfHeight ? L"R" : L"?", d->GetBkMode(), C(d->GetTextColor())); return s; }
struct V : CMFCVisualManager { DECLARE_DYNCREATE(V)
    void L(CDC* d) { CRect c; d->GetClipBox(c); printf(" {%ls clip %s}", (LPCWSTR)Font(d), R(c)); }
    void OnEraseTabsArea(CDC* d, CRect r, const CMFCBaseTabCtrl* t) override { M(d, 'A'); if (vlog) { printf("  EraseArea %s", R(r)); L(d); puts(""); } if (passthru) CMFCVisualManager::OnEraseTabsArea(d, r, t); }
    void OnDrawTab(CDC* d, CRect r, int i, BOOL a, const CMFCBaseTabCtrl* t) override { M(d, 'T'); if (vlog) { printf("  DrawTab %s #%d a%d", R(r), i, a); L(d); puts(""); } if (passthru) CMFCVisualManager::OnDrawTab(d, r, i, a, t); }
    void OnFillTab(CDC* d, CRect r, CBrush* b, int i, BOOL a, const CMFCBaseTabCtrl* t) override { M(d, 'L'); LOGBRUSH l{}; if (b) b->GetLogBrush(&l); if (vlog) printf("  FillTab %s br%s #%d a%d\n", R(r), b ? C(l.lbColor) : "-", i, a); }
    void OnDrawTabContent(CDC* d, CRect r, int i, BOOL a, const CMFCBaseTabCtrl* t, COLORREF c) override { if (vlog) { printf("  Content %s #%d a%d c%s", R(r), i, a, C(c)); L(d); puts(""); } }
    void OnDrawTabCloseButton(CDC* d, CRect r, const CMFCBaseTabCtrl* t, BOOL h, BOOL p, BOOL x) override { M(d, 'X'); if (vlog) printf("  CloseBtn %s %d %d %d\n", R(r), h, p, x); }
    void OnEraseTabsButton(CDC* d, CRect r, CMFCButton* b, CMFCBaseTabCtrl* t) override { if (vlog) printf("  EraseBtn %s\n", R(r)); }
    void OnDrawTabsButtonBorder(CDC* d, CRect& r, CMFCButton* b, UINT s, CMFCBaseTabCtrl* t) override { if (vlog) printf("  BtnBorder %s %u\n", R(r), s); }
    void GetTabFrameColors(const CMFCBaseTabCtrl* t, COLORREF& a, COLORREF& b, COLORREF& c, COLORREF& d, COLORREF& e, COLORREF& h, CBrush*& f, CBrush*& g) override { if (vlog) puts("  FrameColors"); a = 0xda0001; b = 0xb10002; c = 0x810003; d = 0xfa0004; e = 0xd50005; h = 0x110006; static CBrush bf(0xfb0007), bb(0xbb0008); f = &bf; g = &bb; }
    BOOL OnEraseTabsFrame(CDC* d, CRect r, const CMFCBaseTabCtrl* t) override { M(d, 'F'); if (vlog) { printf("  EraseFrame %s", R(r)); L(d); puts(""); } return FALSE; }
    void OnDrawTabResizeBar(CDC* d, CMFCBaseTabCtrl* t, BOOL v, CRect r, CBrush* b, CPen* p) override { M(d, 'R'); LOGPEN l{}; if (p) p->GetLogPen(&l); LOGBRUSH q{}; if (b) b->GetLogBrush(&q); if (vlog) printf("  ResizeBar v%d %s br%s pen%s\n", v, R(r), b ? C(q.lbColor) : "-", p ? C(l.lopnColor) : "-"); }
    COLORREF GetTabTextColor(const CMFCBaseTabCtrl* t, int i, BOOL a) override { if (vlog) printf("  TextColor #%d a%d\n", i, a); return (COLORREF)-1; }
    BOOL AlwaysHighlight3DTabs() const override { return FALSE; }
    void AdjustTabTextRect(CRect& r) override { if (vlog) printf("  AdjustText %s\n", R(r)); }
    int GetTabHorzMargin(const CMFCBaseTabCtrl*) override { if (vlog) printf("  HorzMargin\n"); return 0; }
};
IMPLEMENT_DYNCREATE(V, CMFCVisualManager)
static int CALLBACK Rec(HDC, HANDLETABLE*, const ENHMETARECORD* r, int, LPARAM) { if (r->iType == EMR_HEADER || r->iType == EMR_EOF) return 1; if (r->iType == EMR_GDICOMMENT) { printf("   <%c>\n", ((char*)((EMRGDICOMMENT*)r)->Data)[0]); return 1; } printf("   %lu:", r->iType); if (r->iType == EMR_CREATEBRUSHINDIRECT) printf(" brush %s", C(((EMRCREATEBRUSHINDIRECT*)r)->lb.lbColor)); else if (r->iType == EMR_CREATEPEN) printf(" pen %s w%ld", C(((EMRCREATEPEN*)r)->lopn.lopnColor), ((EMRCREATEPEN*)r)->lopn.lopnWidth.x); else if (r->iType == EMR_EXTTEXTOUTW) { auto* e = (EMREXTTEXTOUTW*)r; printf(" fill %ld,%ld,%ld,%ld opt%lx n%lu", e->emrtext.rcl.left, e->emrtext.rcl.top, e->emrtext.rcl.right, e->emrtext.rcl.bottom, e->emrtext.fOptions, e->emrtext.nChars); } else if (r->iType == EMR_BITBLT) { auto* e = (EMRBITBLT*)r; printf(" pat %ld,%ld,%ld,%ld rop%lx", e->xDest, e->yDest, e->xDest + e->cxDest, e->yDest + e->cyDest, e->dwRop); } else if (r->iType == EMR_SETBKCOLOR || r->iType == EMR_SETTEXTCOLOR) printf(" %s", C(((EMRSETBKCOLOR*)r)->crColor)); else if (r->iType == EMR_EXTCREATEFONTINDIRECTW) printf(" font"); else for (DWORD i = 0; i < (r->nSize - 8) / 4 && i < 9; ++i) printf(" %ld", (long)r->dParm[i]); puts(""); return 1; }
static void Meta(P& t, std::initializer_list<int> none = {}) { CDC d; d.Attach(CreateEnhMetaFile(0, 0, 0, 0)); d.SetAttribDC(::CreateCompatibleDC(0)); vlog = false; t.OnDraw(&d); d.ReleaseAttribDC(); HENHMETAFILE f = CloseEnhMetaFile(d.Detach()); EnumEnhMetaFile(0, f, (ENHMFENUMPROC)Rec, 0, 0); }
static void Draw(P& t) { CWindowDC w(&t); CDC d; d.CreateCompatibleDC(&w); CBitmap b; b.CreateCompatibleBitmap(&w, 500, 400); d.SelectObject(&b); vlog = true; quiet = false; t.OnDraw(&d); vlog = false; quiet = true; }
int main(int argc, char** argv) {
    Start(); auto* f = MakeParent(); CMFCVisualManager::SetDefaultManager(RUNTIME_CLASS(V));
    const wchar_t* names[] = {L"One", L"A longer label", L"X", L"Fo&ur"};
    for (int style = 0; style < 8; ++style) for (int k = 0; k < 13; ++k) { if (k > 1 && style > 2 && style != 4) continue;
        P& t = *new P; t.Create((CMFCTabCtrl::Style)style, CRect(0, 0, 200, 100), f, 1, k == 1 ? CMFCBaseTabCtrl::LOCATION_TOP : CMFCBaseTabCtrl::LOCATION_BOTTOM);
        for (int i = 0; i < 3; ++i) t.AddTab(NewPage(t, 10 + i), names[i]);
        const char* what = "plain"; if (k == 1) what = "top"; if (k == 2) { what = "act1+close"; t.EnableActiveTabCloseButton(); t.SetActiveTab(1); } if (k == 3) { what = "noframe"; t.SetDrawFrame(FALSE); } if (k == 4) { what = "3dframe"; t.SetFlatFrame(FALSE); } if (k == 5) { what = "border0"; t.SetTabBorderSize(0); }
        if (k == 6) { what = "border5"; t.SetTabBorderSize(5); } if (k == 7) { what = "resize"; t.SetResizeMode(CMFCTabCtrl::RESIZE_VERT); } if (k == 8) { what = "resizeh"; t.SetResizeMode(CMFCTabCtrl::RESIZE_HORIZ); } if (k == 9) { what = "colored bold"; t.SetTabBkColor(0, RGB(21, 2, 3)); t.SetTabTextColor(1, RGB(4, 5, 6)); t.SetActiveTabColor(RGB(17, 8, 9)); t.SetActiveTabTextColor(RGB(9, 9, 9)); t.SetActiveTabBoldFont(); }
        if (k == 10) { what = "transparent"; t.m_bTransparent = TRUE; } if (k == 11) { what = "topedge"; t.m_bTopEdge = TRUE; } if (k == 12) { what = "hidden all"; t.HideSingleTab(); t.ShowTab(1, FALSE); t.ShowTab(2, FALSE); }
        printf("== style%d %s\n", style, what); Draw(t); Meta(t); t.DestroyWindow(); }
    End();
}
