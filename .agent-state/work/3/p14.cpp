#include "tt.h"
App app;
struct Acc : CMFCToolBar { using CMFCToolBar::m_ImagesLocked; using CMFCToolBar::m_ColdImagesLocked; using CMFCToolBar::m_LargeImagesLocked; using CMFCToolBar::m_sizeButtonLocked; using CMFCToolBar::m_sizeImageLocked; using CMFCToolBar::m_sizeCurButtonLocked; using CMFCToolBar::m_sizeCurImageLocked; using CMFCToolBar::m_bLocked; using CMFCToolBar::m_bLargeIconsAreEnbaled; };
struct Acc2 : CBasePane { using CBasePane::m_dwStyle; };
static void TBar(TTabs* t) { auto* b = (Acc*)(CMFCToolBar*)&t->m_wndToolBar; auto img = [](CMFCToolBarImages& i) { CSize s = i.GetImageSize(); P(" [n%d %dx%d]", i.GetCount(), (int)s.cx, (int)s.cy); };
    P("  bar"); img(b->m_ImagesLocked); img(b->m_ColdImagesLocked); img(b->m_LargeImagesLocked); P(" btn %d,%d img %d,%d cur %d,%d %d,%d large %d style %lx wstyle %lx cbs %lx visible %d route %d\n", (int)b->m_sizeButtonLocked.cx, (int)b->m_sizeButtonLocked.cy, (int)b->m_sizeImageLocked.cx, (int)b->m_sizeImageLocked.cy, (int)b->m_sizeCurButtonLocked.cx, (int)b->m_sizeCurButtonLocked.cy, (int)b->m_sizeCurImageLocked.cx, (int)b->m_sizeCurImageLocked.cy, b->m_bLargeIconsAreEnbaled, b->GetPaneStyle(), b->GetStyle(), b->GetControlBarStyle(), b->IsVisible(), b->GetRouteCommandsViaFrame()); 
    P("  global images %d\n", CMFCToolBar::GetImages() ? CMFCToolBar::GetImages()->GetCount() : -1); DumpTabs(t); }
static HBITMAP Bmp(int w, int h) { CClientDC dc(0); HBITMAP b = ::CreateCompatibleBitmap(dc, w, h); return b; }
int main() {
    Init(); static Frame f; f.Create(nullptr, L"f", WS_POPUP | WS_VISIBLE, CRect(0, 0, 600, 500)); f.EnableDocking(CBRS_ALIGN_ANY);
    HICON ic = ::LoadIcon(0, IDI_APPLICATION);
    for (int k = 0; k < 6; ++k) for (int cx : {16, 24}) {
        if (cx == 24 && (k == 0 || k == 5)) continue; P("==== kind %d size %d\n", k, cx);
        BarTabs b; b.SetMode2003(TRUE); auto* t = new TTabs; b.Create(L"S", &f, CRect(0, 0, 200, 400), 900, WS_CHILD | WS_VISIBLE); b.Swap(t); b.CWnd::SetWindowPos(0, 0, 0, 220, 420, SWP_NOZORDER | SWP_NOACTIVATE);
        CButton w[4]; for (int i = 0; i < 4; ++i) { wchar_t s[9]; wsprintf(s, L"W%d", i); w[i].Create(s, WS_CHILD, CRect(0,0,10,10), t, 300 + i); t->AddControl(&w[i], s, 3 - i, 1); }
        CImageList il; il.Create(cx, cx, ILC_COLOR24 | ILC_MASK, 4, 1); for (int i = 0; i < 4; ++i) il.Add(CBitmap::FromHandle(Bmp(cx, cx)), RGB(255, 0, 255));
        if (k == 1 || k == 3) P(" set %d\n", t->SetImageList(il.GetSafeHandle())); if (k == 4) for (int i = 0; i < 4; ++i) t->SetTabHicon(i, ::CopyIcon(ic));
        if (k == 2 || k == 3) { t->m_imagesToolbar.Create(&il); t->m_sizeToolbarImage = CSize(cx, cx); }
        t->SetVisiblePageButtons(1); t->RecalcLayout(); TBar(t); t->SetActiveTab(2); TBar(t);
        if (k == 5) { for (int h : {10, 30, 41}) { t->m_nTabsHeight = h; t->RecalcLayout(); P(" height %d\n", h); DumpTabs(t); } t->m_nTabsHeight = 20; for (int bo : {3, 10}) { t->SetBorderSize(bo); DumpTabs(t); } t->SetBorderSize(0); for (int hh : {200, 150, 120, 100, 80, 60, 40}) { t->SetVisiblePageButtons(4); b.CWnd::SetWindowPos(0, 0, 0, 220, hh, SWP_NOZORDER | SWP_NOACTIVATE); P(" bar height %d\n", hh); DumpTabs(t); }  for (int ww : {100, 60, 30}) { t->SetVisiblePageButtons(0); b.CWnd::SetWindowPos(0, 0, 0, ww, 300, SWP_NOZORDER | SWP_NOACTIVATE); P(" bar width %d\n", ww); DumpTabs(t); } }
        b.DestroyWindow(); }
    DONE;
}
