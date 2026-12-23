#include "tabs.h"
int main() {
    Start(); auto* f = MakeParent(500, 400);
    for (int close = 0; close < 2; ++close) for (int border : {0, 2, 5}) {
        P t; t.Create(CMFCTabCtrl::STYLE_FLAT_SHARED_HORZ_SCROLL, CRect(0, 0, 100, 150), f, 1, CMFCBaseTabCtrl::LOCATION_TOP, close); t.SetTabBorderSize(border);
        t.AddTab(NewPage(t, 10), L"M"); t.AddTab(NewPage(t, 11), L"MMMMM");
        printf("close%d border%d\n", close, border); int off = border ? border + 1 : 1, last = -99;
        for (int w = 90; w < 175; ++w) { t.SetWindowPos(0, 0, 0, w, 100, SWP_NOZORDER); int full = w - 66 - 2 * off, k = t.m_nHorzScrollWidth == full ? 1 : t.m_nHorzScrollWidth == full / 2 ? 2 : t.m_nHorzScrollWidth == 0 ? 0 : 9; if (k != last) printf(" w%d full%d kind%d hsw%d area %s\n", w, full, k, t.m_nHorzScrollWidth, R(t.m_rectTabsArea)); last = k; }
        t.DestroyWindow();
    }
    for (int style : {1, 2, 0}) for (int loc = 0; loc < 2; ++loc) for (int border : {0, 2, 5}) {
        P t; t.Create((CMFCTabCtrl::Style)style, CRect(0, 0, 300, 150), f, 1, (CMFCBaseTabCtrl::Location)loc); t.SetTabBorderSize(border); t.AddTab(NewPage(t, 10), L"M"); printf("style%d loc%d b%d\n", style, loc, border);
        for (int h = 0; h < 40; h += 2) { t.SetWindowPos(0, 0, 0, 300, h, SWP_NOZORDER); printf(" h%d area %s wnd %s btn %s sb %s split %s\n", h, R(t.m_rectTabsArea), R(t.m_rectWndArea), R(Child(t.m_btnScrollFirst)), R(Child(t.m_wndScrollWnd)), R(t.m_rectTabSplitter)); }
        t.DestroyWindow();
    }
    End();
}
