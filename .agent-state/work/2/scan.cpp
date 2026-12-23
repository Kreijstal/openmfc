#include "tabs.h"
int main() {
    Start(); auto* f = MakeParent(500, 400);
    for (int style : {1, 2}) for (int close = 0; close < 2; ++close) for (int border : {0, 2, 5}) {
        P t; t.Create((CMFCTabCtrl::Style)style, CRect(0, 0, 100, 150), f, 1, CMFCBaseTabCtrl::LOCATION_TOP, close); t.SetTabBorderSize(border);
        t.AddTab(NewPage(t, 10), L"M"); t.AddTab(NewPage(t, 11), L"MMMMM");
        printf("style%d close%d border%d\n", style, close, border);
        CString last;
        for (int w = 0; w < 460; w += (w < 330 ? 1 : 30)) {
            t.SetWindowPos(0, 0, 0, w, 100, SWP_NOZORDER);
            CString s; s.Format(L" area %d..W%+d,%d,%d split %d,W%+d sb %d,W%+d v%d,h%d btn %d,%d %d", t.m_rectTabsArea.left, t.m_rectTabsArea.right - w, t.m_rectTabsArea.top, t.m_rectTabsArea.bottom, t.m_rectTabSplitter.left > 0 ? 1 : 0, t.m_rectTabSplitter.right - w, 0, 0, t.m_wndScrollWnd.m_hWnd ? t.m_wndScrollWnd.IsWindowVisible() : -1, 0, Child(t.m_btnScrollFirst).left, Child(t.m_btnScrollFirst).Height(), Child(t.m_btnClose).left);
            if (style == 1) { if (s != last) printf(" w%d%ls\n", w, (LPCWSTR)s); last = s; }
            else if (w < 20 || w % 7 == 0 || w > 330) printf(" w%d area %s split %s sb %s hsw%d sbr%d\n", w, R(t.m_rectTabsArea), R(t.m_rectTabSplitter), R(Child(t.m_wndScrollWnd)), t.m_nHorzScrollWidth, t.m_nScrollBarRight);
        }
        t.DestroyWindow();
    }
    for (int style = 0; style < 8; ++style) for (int ih : {0, 12, 13, 14, 16, 20, 28, 40}) for (int loc = 0; loc < 2; ++loc) {
        P t; t.Create((CMFCTabCtrl::Style)style, CRect(0, 0, 300, 150), f, 1, (CMFCBaseTabCtrl::Location)loc); 
        CImageList big; if (ih) { big.Create(10, ih, ILC_COLOR32, 4, 0); CBitmap b; b.CreateBitmap(40, ih, 1, 32, 0); big.Add(&b, (CBitmap*)0); t.SetImageList(big.m_hImageList); }
        t.AddTab(NewPage(t, 10), L"M", 0); t.AddTab(NewPage(t, 11), L"MMMMM", 1); int w0 = t.GetTabFullWidth(0); t.EnableActiveTabCloseButton(); CRect r; t.GetTabRect(0, r);
        printf("close style%d ih%d loc%d h%d w%d->%d tab %s close %s btn %s\n", style, ih, loc, t.m_nTabsHeight, w0, t.GetTabFullWidth(0), R(r), R(t.m_rectCloseButton), R(Child(t.m_btnScrollLeft)));
        t.DestroyWindow();
    }
    for (int style : {0, 1, 2, 4}) for (int loc = 0; loc < 2; ++loc) for (int border : {0, 1, 2, 5}) for (int rm = 0; rm < 3; ++rm) for (int hide = 0; hide < 2; ++hide) {
        P t; t.Create((CMFCTabCtrl::Style)style, CRect(0, 0, 300, 150), f, 1, (CMFCBaseTabCtrl::Location)loc); t.SetTabBorderSize(border); t.SetResizeMode((CMFCTabCtrl::ResizeMode)rm); t.HideSingleTab(hide); t.AddTab(NewPage(t, 10), L"M", 0); t.RecalcLayout();
        printf("page style%d loc%d b%d rm%d hide%d area %s wnd %s grip %s split %s\n", style, loc, border, rm, hide, R(t.m_rectTabsArea), R(t.m_rectWndArea), R(t.m_rectResize), R(t.m_rectTabSplitter));
        t.DestroyWindow();
    }
    End();
}
