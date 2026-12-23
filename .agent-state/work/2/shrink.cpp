#include "tabs.h"
int main() {
    Start(); auto* f = MakeParent();
    printf("margins %d %d menu %ld %ld\n", CMFCBaseTabCtrl::AFX_TAB_TEXT_MARGIN, CMFCBaseTabCtrl::AFX_TAB_IMAGE_MARGIN, CMenuImages::Size().cx, CMenuImages::Size().cy);
    CImageList big; big.Create(24, 28, ILC_COLOR32, 4, 0); { CBitmap b; b.CreateBitmap(24 * 4, 28, 1, 32, 0); big.Add(&b, (CBitmap*)0); }
    int sets[][6] = {{1, 5, 12, 0}, {3, 3, 3}, {1, 1, 9, 9, 9}, {2, 4, 6, 8, 10, 12}, {12}, {4, 9}};
    int count[] = {3, 3, 5, 6, 1, 2};
    for (int style : {0, 6}) for (int s = 0; s < 6; ++s) for (int variant = 0; variant < 3; ++variant) {
        P t; t.Create((CMFCTabCtrl::Style)style, CRect(0, 0, 100, 150), f, 1, CMFCBaseTabCtrl::LOCATION_TOP);
        if (variant == 1) t.EnableActiveTabCloseButton();
        if (variant == 2) t.SetImageList(big.m_hImageList);
        for (int i = 0; i < count[s]; ++i) t.AddTab(NewPage(t, 10 + i), CString(L'M', sets[s][i]), variant == 2 ? i : -1);
        printf("style%d set%d var%d", style, s, variant); 
        for (int w = 4; w < 330; w += (w < 60 ? 5 : 11)) {
            t.SetWindowPos(0, 0, 0, w, 100, SWP_NOZORDER);
            printf("\n W%d total%d:", w - 4, t.m_nTabsTotalWidth); int x = 2;
            for (int i = 0; i < count[s]; ++i) { CRect r; t.GetTabRect(i, r); if (r.left != x) printf(" +%ld", r.left - x); printf(" %d", r.Width()); if (w < 10) printf("(%d)", t.GetTabFullWidth(i)); x = r.right; }
        }
        puts(""); t.DestroyWindow();
    }
    End();
}
