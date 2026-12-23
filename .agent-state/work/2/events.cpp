#include "tabs.h"
static void St(P& t) {
    printf("   => n%d act%d last%d drag%d hl%d pr%d fired%d click%d user%d off%d first%d next%d [", t.m_iTabsNum, t.m_iActiveTab, t.m_iLastActiveTab, t.m_iTabBeforeDrag, t.m_iHighlighted, t.m_iPressed, t.m_bSetActiveTabFired, t.m_bSetActiveTabByMouseClick, t.m_bUserSelectedTab, t.m_nTabsHorzOffset, t.m_nFirstVisibleTab, t.m_nNextTabID);
    for (int i = 0; i < t.GetTabsNum(); ++i) { CString s; t.GetTabLabel(i, s); CRect r; t.GetTabRect(i, r); CWnd* w = t.GetTabWnd(i); printf(" %ls#%d@%ld%s%s", (LPCWSTR)s, t.GetTabID(i), r.left, t.IsTabVisible(i) ? "" : "-", w && w->m_hWnd && (w->GetStyle() & WS_VISIBLE) ? "*" : ""); }
    printf(" ] idx["); for (int i = 0; i < t.m_arTabIndices.GetSize(); ++i) printf(" %d", t.m_arTabIndices[i]); puts(" ]");
}
#define DO(x) do { printf("%s\n", #x); try { x; } catch (CException* e) { printf("  threw %hs\n", e->GetRuntimeClass()->m_lpszClassName); } St(t); } while (0)
#define SAY(x) do { printf("%s", #x); int r_ = -99; try { r_ = (int)(x); } catch (CException* e) { printf("  threw %hs\n", e->GetRuntimeClass()->m_lpszClassName); } printf(" -> %d\n", r_); St(t); } while (0)
int main() {
    Start(); auto* f = MakeParent(); quiet = false;
    for (int style : {0, 1, 4}) for (int mode = 0; mode < 3; ++mode) {
        P t; printf("==== style%d mode%d\n", style, mode);
        SAY(t.Create((CMFCTabCtrl::Style)style, CRect(0, 0, 200, 150), f, 1, CMFCBaseTabCtrl::LOCATION_TOP));
        t.m_bIsMDITab = mode == 1; if (mode == 2) t.EnableActivateLastActive();
        if (mode == 0) printf("defaults auto%d hide%d up%d swap%d single%d noprefix%d dlg%d act%d wrap%d lastvis%d hl%d rc%d autocolor%d def%d editing%d flatframe%d autosize%d transp%d topedge%d frame%d noTabs%d bold%d closeact%d docs%d actmdi%d bk%x fg%x border%d enableact%d\n", t.m_bAutoDestroyWindow, t.m_bHideInactiveWnd, t.m_bActivateOnBtnUp, t.m_bEnableTabSwap, t.m_bHideSingleTab, t.m_bLabelNoPrefix, t.m_bIsDlgControl, t.m_bActivateLastActiveTab, t.m_bEnableWrapping, t.m_bActivateLastVisibleTab, t.m_bHighLightTabs, t.m_bActivateTabOnRightClick, t.m_bIsAutoColor, t.m_bIsDefaultAutoColor, t.m_bIsInPlaceEdit, t.m_bFlatFrame, t.m_bAutoSizeWindow, t.m_bTransparent, t.m_bTopEdge, t.m_bDrawFrame, t.m_bHideNoTabs, t.m_bIsActiveTabBold, t.m_bActiveTabCloseButton, t.m_bTabDocumentsMenu, t.m_bIsActiveInMDITabGroup, t.m_clrActiveTabBk, t.m_clrActiveTabFg, t.m_nTabBorderSize, P::m_bEnableActivate);
        DO(t.AddTab(NewPage(t, 10), L"A")); DO(t.AddTab(NewPage(t, 11), L"B")); DO(t.AddTab(NewPage(t, 12), L"C"));
        DO(t.InsertTab(NewPage(t, 13), L"D", 0, 5, TRUE)); DO(t.InsertTab(NewPage(t, 14), L"E", 99, 5, FALSE)); DO(t.InsertTab(NewPage(t, 15), L"F", -1, 5, TRUE)); DO(t.InsertTab(NewPage(t, 16), L"G", 2, 5, TRUE));
        SAY(t.SetActiveTab(3)); SAY(t.SetActiveTab(3)); SAY(t.SetActiveTab(5)); SAY(t.SetActiveTab(-1)); SAY(t.SetActiveTab(77)); SAY(t.SetActiveTab(1));
        SAY(t.ShowTab(1, FALSE)); SAY(t.ShowTab(1, FALSE)); SAY(t.ShowTab(1, TRUE)); SAY(t.ShowTab(2, FALSE, FALSE)); SAY(t.ShowTab(2, TRUE, TRUE, TRUE)); SAY(t.ShowTab(99, TRUE)); SAY(t.ShowTab(0, FALSE, TRUE, TRUE)); SAY(t.SetActiveTab(0)); SAY(t.ShowTab(0, TRUE));
        DO(t.MoveTab(0, 3)); DO(t.MoveTab(3, 0)); DO(t.MoveTab(1, -1)); DO(t.MoveTab(9, 1)); DO(t.MoveTab(2, 2)); DO(t.MoveTab(1, 4));
        if (mode != 1) DO(t.SwapTabs(1, 2)); SAY(t.GetActiveTab());
        SAY(t.EnsureVisible(0)); SAY(t.EnsureVisible(6)); SAY(t.EnsureVisible(3)); SAY(t.EnsureVisible(-1)); SAY(t.EnsureVisible(50));
        SAY(t.RemoveTab(1)); SAY(t.SetActiveTab(3)); SAY(t.RemoveTab(3)); SAY(t.RemoveTab(0, FALSE)); SAY(t.RemoveTab(-1)); SAY(t.RemoveTab(20)); SAY(t.SetActiveTab(t.GetTabsNum() - 1)); SAY(t.RemoveTab(t.GetTabsNum() - 1)); SAY(t.SetActiveTab(0)); SAY(t.RemoveTab(0));
        int i = -7; CWnd* w = t.GetFirstVisibleTab(i); printf("first %d %d\n", i, w != 0);
        DO(t.RemoveAllTabs()); DO(t.RemoveAllTabs());
        t.DestroyWindow();
    }
    End();
}
