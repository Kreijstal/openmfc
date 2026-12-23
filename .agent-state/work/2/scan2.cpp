#include "tabs.h"
int main() {
    Start(); auto* f = MakeParent(500, 400);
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
