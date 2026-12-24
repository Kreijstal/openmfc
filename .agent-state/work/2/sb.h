#pragma once
#include <afxwin.h>
#include <afxext.h>
#include <afxcontrolbars.h>
#include <afxvisualmanagerofficexp.h>
#include <afxvisualmanageroffice2003.h>
#include <afxvisualmanageroffice2007.h>
#include <afxvisualmanagerwindows.h>
#include <afxpriv.h>
#include <cstdio>
#include <cstdarg>
#include <random>
static bool quiet;
static void P(const char* f, ...) { if (quiet) return; va_list a; va_start(a, f); vprintf(f, a); va_end(a); }
struct Bar : CMFCStatusBar {
    using P0 = CMFCStatusBar;
    using P0::m_hFont; using P0::m_cxSizeBox; using P0::m_rectSizeBox; using P0::m_bPaneDoubleClick; using P0::m_bDrawExtendedArea;
    using P0::m_nCount; using P0::m_pData; using P0::m_cxLeftBorder; using P0::m_cxRightBorder; using P0::m_cyTopBorder; using P0::m_cyBottomBorder; using P0::m_cxDefaultGap;
    using P0::m_dwStyle; using P0::m_dwControlBarStyle; using P0::HitTest; using P0::GetCurrentFont; using P0::m_bIsDlgControl;
    bool log = false, stop = false;
    void OnDrawPane(CDC* dc, CMFCStatusBarPaneInfo* p) override { if (log) P(" [OnDrawPane %d dc=%d]\n", (int)(p - Data()), dc != 0); if (!stop) P0::OnDrawPane(dc, p); }
    void RecalcLayout() override { if (log) P(" [RecalcLayout]\n"); if (!stop) P0::RecalcLayout(); }
    void DoPaint(CDC* dc) override { if (log) P(" [DoPaint]\n"); P0::DoPaint(dc); }
    void OnUpdateCmdUI(CFrameWnd* f, BOOL b) override { if (log) P(" [OnUpdateCmdUI %d %d]\n", f != 0, b); P0::OnUpdateCmdUI(f, b); }
    INT_PTR OnToolHitTest(CPoint pt, TOOLINFO* t) const override { return P0::OnToolHitTest(pt, t); }
    BOOL SetPaneText(int n, LPCTSTR s, BOOL b = TRUE) override { if (log) P(" [SetPaneText %d %ls %d]\n", n, s ? s : L"(null)", b); return P0::SetPaneText(n, s, b); }
    BOOL GetExtendedArea(CRect& r) const override { if (log) P(" [GetExtendedArea]\n"); return P0::GetExtendedArea(r); }
    CSize CalcFixedLayout(BOOL a, BOOL b) override { CSize s = P0::CalcFixedLayout(a, b); if (log) P(" [CalcFixedLayout %d %d = %d %d]\n", a, b, s.cx, s.cy); return s; }
    BOOL PreCreateWindow(CREATESTRUCT& c) override { BOOL r = P0::PreCreateWindow(c); if (log) P(" [PreCreateWindow %d style %lx ex %lx cls %ls]\n", r, c.style, c.dwExStyle, c.lpszClass && !IS_INTRESOURCE(c.lpszClass) ? L"named" : L"-"); return r; }
    BOOL SetIndicatorsX(const UINT* p, int n) { return SetIndicators(p, n); }
    LRESULT WindowProc(UINT m, WPARAM w, LPARAM l) override { LRESULT r = P0::WindowProc(m, w, l); return r; }
    void Mv(int x, int y, int w, int h) { CWnd::MoveWindow(x, y, w, h); }
    CMFCStatusBarPaneInfo* Data() const { return (CMFCStatusBarPaneInfo*)m_pData; }
    // Prints only what changed since the last call.
    void Dump(const char* t) const {
        static CString last[70]; int k = 0; bool any = false; P("%s:", t);
        auto line = [&](const CString& s) { if (last[k] != s) { last[k] = s; P(" %ls\n", s.GetString()); any = true; } ++k; };
        CString s; s.Format(L"n=%d data=%d box=%d (%d %d %d %d) dbl=%d ext=%d font=%d", m_nCount, m_pData != 0, m_cxSizeBox, m_rectSizeBox.left, m_rectSizeBox.top, m_rectSizeBox.right, m_rectSizeBox.bottom, m_bPaneDoubleClick, m_bDrawExtendedArea, m_hFont != 0); line(s);
        if (m_pData) for (int i = 0; i < m_nCount && i < 60; ++i) { auto& p = Data()[i];
            auto c = [](COLORREF c) { CString s; s.Format(c == CLR_NONE ? L"-" : L"%lx", c); return s; };
            s.Format(L"%d: (%d %d %d %d) id=%x st=%x tx=%d ic=%dx%d c=%s b=%s img=%d f=%d/%d pr=%ld/%ld t%d %s %s %s", i, p.rect.left, p.rect.top, p.rect.right, p.rect.bottom, p.nID, p.nStyle, p.cxText, p.cxIcon, p.cyIcon, c(p.clrText).GetString(), c(p.clrBackground).GetString(), p.hImage != 0, p.nCurrFrame, p.nFrameCount, p.nProgressCurr, p.nProgressTotal, p.bProgressText, c(p.clrProgressBar).GetString(), c(p.clrProgressBarDest).GetString(), c(p.clrProgressText).GetString());
            s += CString(L" \"") + (p.lpszText ? p.lpszText : L"(null)") + L"\" tip \"" + (p.lpszToolTip ? p.lpszToolTip : L"(null)") + L"\""; line(s); }
        if (!any) P(" =\n");
    }
};
template<class F> static void Seh(const char* t, F& f) { __try { f(); } __except (1) { P("%s: SEH %lx\n", t, GetExceptionCode()); } }
template<class F> static void Try(const char* t, F f) { auto g = [&] { try { f(); } catch (CException* e) { P("%s: throws %ls\n", t, CString(e->GetRuntimeClass()->m_lpszClassName).GetString()); e->Delete(); } }; Seh(t, g); }
static CRect Dirty(CWnd& w) { CRect r(0, 0, 0, 0); GetUpdateRect(w, &r, FALSE); BOOL er = FALSE; (void)er; ValidateRect(w, 0); return r; }
#define PR(t, r) P("%s (%d %d %d %d)\n", t, (r).left, (r).top, (r).right, (r).bottom)
