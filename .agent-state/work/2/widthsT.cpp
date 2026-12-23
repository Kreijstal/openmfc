#include "tabs.h"
#ifndef FROM
#define FROM 3
#define TO 5
#endif
#include <functional>
static void Short(P& t) { printf("h%d/%d b%d area %s wnd %s split %s off%d max%d total%d first%d sbr%d hsw%d hid%d grip %s close %s |", t.m_nTabsHeight, t.GetTabsHeight(), t.m_nTabBorderSize, R(t.m_rectTabsArea), R(t.m_rectWndArea), R(t.m_rectTabSplitter), t.m_nTabsHorzOffset, t.m_nTabsHorzOffsetMax, t.m_nTabsTotalWidth, t.m_nFirstVisibleTab, t.m_nScrollBarRight, t.m_nHorzScrollWidth, t.m_bHiddenDocuments, R(t.m_rectResize), R(t.m_rectCloseButton));
    for (int i = 0; i < t.GetTabsNum(); ++i) { CRect r; BOOL v = t.GetTabRect(i, r); printf(" [%s%s w%d]", v ? "" : "hidden ", R(r), t.GetTabFullWidth(i)); }
    CMFCTabButton* b[] = {&t.m_btnScrollLeft, &t.m_btnScrollRight, &t.m_btnScrollFirst, &t.m_btnScrollLast, &t.m_btnClose};
    printf(" btn"); for (auto* x : b) if (x->m_hWnd) printf(" [%s v%d e%d]", R(Child(*x)), (x->GetStyle() & WS_VISIBLE) != 0, x->IsWindowEnabled()); else printf(" -");
    if (t.m_wndScrollWnd.m_hWnd) printf(" sb [%s v%d]", R(Child(t.m_wndScrollWnd)), (t.m_wndScrollWnd.GetStyle() & WS_VISIBLE) != 0);
    if (t.GetTabsNum()) printf(" page %s", R(Child(*t.GetTabWnd(0))));
    puts(""); }
int main() {
    Start(); auto* f = MakeParent();
    { CClientDC dc(f); dc.SelectObject(&GetGlobalData()->fontRegular); for (auto* s : {L"One", L"A longer label", L"X", L"Fo&ur", L"M"}) { CSize z = dc.GetTextExtent(s, wcslen(s)); printf("text %ls %ld %ld;", s, z.cx, z.cy); } 
      dc.SelectObject(&GetGlobalData()->fontBold); CSize z = dc.GetTextExtent(L"One", 3); printf("bold %ld %ld textheight %d %d\n", z.cx, z.cy, GetGlobalData()->GetTextHeight(), GetGlobalData()->GetTextHeight(FALSE)); }
    CImageList big, small16; big.Create(24, 28, ILC_COLOR32, 4, 0); small16.Create(16, 16, ILC_COLOR32, 4, 0); { CBitmap b; b.CreateBitmap(24 * 4, 28, 1, 32, 0); big.Add(&b, (CBitmap*)0); CBitmap c; c.CreateBitmap(16 * 4, 16, 1, 32, 0); small16.Add(&c, (CBitmap*)0); }
    HICON ico = ::LoadIcon(0, IDI_APPLICATION);
    struct Case { const char* name; std::function<void(P&)> fn; };
    Case cases[] = {
        {"plain", [](P&) {}}, {"border0", [](P& t) { t.SetTabBorderSize(0); }}, {"border5", [](P& t) { t.SetTabBorderSize(5); }},
        {"noframe", [](P& t) { t.SetDrawFrame(FALSE); t.RecalcLayout(); }}, {"flatframe", [](P& t) { t.SetFlatFrame(!t.IsFlatFrame()); t.RecalcLayout(); }},
        {"max50", [](P& t) { t.SetTabMaxWidth(50); }}, {"max10", [](P& t) { t.SetTabMaxWidth(10); }}, {"bold", [](P& t) { t.SetActiveTabBoldFont(); }}, {"icononly", [](P& t) { t.SetTabIconOnly(0); }},
        {"images16", [&](P& t) { t.SetImageList(small16.m_hImageList); }}, {"images24", [&](P& t) { t.SetImageList(big.m_hImageList); }}, {"images24x", [&](P& t) { t.SetTabIcon(0, 9); t.SetImageList(big.m_hImageList); }},
        {"img+only", [&](P& t) { t.SetImageList(small16.m_hImageList); t.SetTabIconOnly(0); }},
        {"hicon", [&](P& t) { t.SetTabHicon(1, ::CopyIcon(ico)); }}, {"hidden0", [](P& t) { t.ShowTab(0, FALSE); }}, {"hidden1", [](P& t) { t.ShowTab(1, FALSE); }}, {"allhidden", [](P& t) { for (int i = 0; i < t.GetTabsNum(); ++i) t.ShowTab(i, FALSE); }},
        {"closebtn", [](P& t) { t.EnableActiveTabCloseButton(); }}, {"close+act1", [](P& t) { t.EnableActiveTabCloseButton(); t.SetActiveTab(1); }}, {"docs", [](P& t) { t.EnableTabDocumentsMenu(); }}, {"docs+act", [](P& t) { t.EnableTabDocumentsMenu(); t.SetActiveTab(t.GetTabsNum() - 1); }},
        {"resizev", [](P& t) { t.SetResizeMode(CMFCTabCtrl::RESIZE_VERT); }}, {"resizeh", [](P& t) { t.SetResizeMode(CMFCTabCtrl::RESIZE_HORIZ); }},
        {"hidesingle", [](P& t) { t.HideSingleTab(); while (t.GetTabsNum() > 1) t.RemoveTab(1); }}, {"hideno", [](P& t) { t.HideNoTabs(); t.RemoveAllTabs(); }}, {"hideno1", [](P& t) { t.HideNoTabs(); }},
        {"small", [](P& t) { t.SetWindowPos(0, 0, 0, 60, 40, SWP_NOZORDER); }}, {"tiny", [](P& t) { t.SetWindowPos(0, 0, 0, 20, 12, SWP_NOZORDER); }}, {"zero", [](P& t) { t.SetWindowPos(0, 0, 0, 0, 0, SWP_NOZORDER); }}, {"wide", [](P& t) { t.SetWindowPos(0, 0, 0, 480, 100, SWP_NOZORDER); }},
        {"loc", [](P& t) { t.SetLocation(t.GetLocation() == CMFCBaseTabCtrl::LOCATION_TOP ? CMFCBaseTabCtrl::LOCATION_BOTTOM : CMFCBaseTabCtrl::LOCATION_TOP); t.RecalcLayout(); }},
        {"noautosize", [](P& t) { t.AutoSizeWindow(FALSE); t.SetWindowPos(0, 0, 0, 200, 100, SWP_NOZORDER); }}, {"mdi", [](P& t) { t.m_bIsMDITab = TRUE; t.MoveTab(0, 2); }},
        {"dlg", [](P& t) { t.m_bIsDlgControl = TRUE; t.RecalcLayout(); }}, {"topedge", [](P& t) { t.m_bTopEdge = TRUE; t.RecalcLayout(); }}, {"transparent", [](P& t) { t.m_bTransparent = TRUE; t.RecalcLayout(); }},
        {"mod3d", [](P& t) { t.ModifyTabStyle(CMFCTabCtrl::STYLE_3D); t.RecalcLayout(); }}, {"modflat", [](P& t) { t.ModifyTabStyle(CMFCTabCtrl::STYLE_FLAT); t.RecalcLayout(); }}, {"modshared", [](P& t) { t.ModifyTabStyle(CMFCTabCtrl::STYLE_FLAT_SHARED_HORZ_SCROLL); t.RecalcLayout(); }}, {"modscroll", [](P& t) { t.ModifyTabStyle(CMFCTabCtrl::STYLE_3D_SCROLLED); t.RecalcLayout(); }}, {"modnote", [](P& t) { t.ModifyTabStyle(CMFCTabCtrl::STYLE_3D_ONENOTE); t.RecalcLayout(); }}, {"modvs", [](P& t) { t.ModifyTabStyle(CMFCTabCtrl::STYLE_3D_VS2005); t.RecalcLayout(); }}, {"modround", [](P& t) { t.ModifyTabStyle(CMFCTabCtrl::STYLE_3D_ROUNDED); t.RecalcLayout(); }}, {"modrscroll", [](P& t) { t.ModifyTabStyle(CMFCTabCtrl::STYLE_3D_ROUNDED_SCROLL); t.RecalcLayout(); }},
    };
    const wchar_t* names[] = {L"One", L"A longer label", L"X", L"Fo&ur"};
    for (int style = FROM; style < TO; ++style) for (int n : {3, 4}) for (auto& c : cases) {
        P t; printf("%d/%d %s: ", style, n, c.name);
        t.Create((CMFCTabCtrl::Style)style, CRect(0, 0, n == 3 ? 260 : 130, 150), f, 1, n == 3 ? CMFCBaseTabCtrl::LOCATION_BOTTOM : CMFCBaseTabCtrl::LOCATION_TOP, n == 4);
        for (int i = 0; i < n; ++i) t.AddTab(NewPage(t, 10 + i), names[i], i);
        c.fn(t); t.RecalcLayout(); Short(t);
        { static DWORD last = GetTickCount(); DWORD now = GetTickCount(); printf("T%lu\n", now - last); last = now; } t.DestroyWindow();
    }
    End();
}
