#pragma once
#include "sb.h"
static bool vmlog = true;
struct VM : CMFCVisualManager { DECLARE_DYNCREATE(VM)
    static int Id(CMFCStatusBar* b, UINT id) { return b ? b->CommandToIndex(id) : -9; }
    static void State(CDC* dc) { if (dc && dc->m_hDC) { CRect c; int k = dc->GetClipBox(c); P(" {bk=%d tc=%lx font=%d clip %d %d %d %d %d}", dc->GetBkMode(), dc->GetTextColor(), dc->GetCurrentFont()->GetSafeHandle() == afxGlobalData.fontRegular.GetSafeHandle(), k, c.left, c.top, c.right, c.bottom); } P("\n"); }
    void OnDrawStatusBarPaneBorder(CDC* dc, CMFCStatusBar* b, CRect r, UINT id, UINT st) override { if (vmlog) { P(" <border bar=%d (%d %d %d %d) id=%x st=%x", b != 0, r.left, r.top, r.right, r.bottom, id, st); State(dc); } CMFCVisualManager::OnDrawStatusBarPaneBorder(dc, b, r, id, st); }
    COLORREF GetStatusBarPaneTextColor(CMFCStatusBar* b, CMFCStatusBarPaneInfo* p) override { COLORREF c = CMFCVisualManager::GetStatusBarPaneTextColor(b, p); if (vmlog) P(" <textcolor bar=%d id=%x = %lx\n", b != 0, p->nID, c); return c; }
    void OnDrawStatusBarProgress(CDC* dc, CMFCStatusBar* b, CRect r, int t, int c, COLORREF c1, COLORREF c2, COLORREF c3, BOOL x) override { if (vmlog) { P(" <progress bar=%d (%d %d %d %d) %d/%d %lx %lx %lx %d", b != 0, r.left, r.top, r.right, r.bottom, c, t, c1, c2, c3, x); State(dc); } CMFCVisualManager::OnDrawStatusBarProgress(dc, b, r, t, c, c1, c2, c3, x); }
    void OnDrawStatusBarSizeBox(CDC* dc, CMFCStatusBar* b, CRect r) override { if (vmlog) { P(" <sizebox bar=%d (%d %d %d %d)", b != 0, r.left, r.top, r.right, r.bottom); State(dc); } CMFCVisualManager::OnDrawStatusBarSizeBox(dc, b, r); }
    void OnFillBarBackground(CDC* dc, CBasePane* b, CRect r, CRect c, BOOL n) override { if (vmlog) { P(" <fill bar=%d (%d %d %d %d) clip (%d %d %d %d) nc=%d", b != 0, r.left, r.top, r.right, r.bottom, c.left, c.top, c.right, c.bottom, n); State(dc); } CMFCVisualManager::OnFillBarBackground(dc, b, r, c, n); }
    void OnDrawBarGripper(CDC* dc, CRect r, BOOL h, CBasePane* b) override { if (vmlog) P(" <gripper\n"); CMFCVisualManager::OnDrawBarGripper(dc, r, h, b); }
    void OnDrawPaneBorder(CDC* dc, CBasePane* b, CRect& r) override { if (vmlog) P(" <paneborder\n"); CMFCVisualManager::OnDrawPaneBorder(dc, b, r); }
    BOOL OnEraseMDIClientArea(CDC* a, CRect r) override { return FALSE; }
};
IMPLEMENT_DYNCREATE(VM, CMFCVisualManager)
static int CALLBACK Rec(HDC, HANDLETABLE*, const ENHMETARECORD* r, int, LPARAM) { P("  %lu/%lu:", r->iType, r->nSize); if (r->iType != 1 && r->iType != 14) for (DWORD i = 0; i < (r->nSize - 8) / 4 && i < 40; ++i) { if (r->iType == EMR_EXTCREATEFONTINDIRECTW && i > 9) break; P(" %ld", (long)r->dParm[i]); } P("\n"); return 1; }
template<class F> static void Meta(F f) { CDC d; HDC s = CreateEnhMetaFile(0, 0, 0, 0); d.Attach(s); f(&d); HENHMETAFILE m = CloseEnhMetaFile(d.Detach()); EnumEnhMetaFile(0, m, (ENHMFENUMPROC)Rec, 0, 0); DeleteEnhMetaFile(m); }
template<class F> static unsigned Hash(int w, int h, F f) { CWindowDC s(0); CDC d; d.CreateCompatibleDC(&s); BITMAPINFO bi = {{sizeof(BITMAPINFOHEADER), w, -h, 1, 32}}; DWORD* px; HBITMAP b = CreateDIBSection(d, &bi, 0, (void**)&px, 0, 0); HGDIOBJ o = SelectObject(d, b); PatBlt(d, 0, 0, w, h, WHITENESS); f(&d); GdiFlush(); unsigned x = 2166136261u; for (int i = 0; i < w * h; ++i) x = (x ^ (px[i] & 0xffffff)) * 16777619u; SelectObject(d, o); DeleteObject(b); return x; }
