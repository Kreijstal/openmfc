#include "mt.h"
#ifdef MODEL
#define TBASE MTabs
#endif
#ifndef TBASE
#define TBASE Tabs
#endif
struct TTabs : TBASE {
#define B TBASE
    BOOL IsPtInTabArea(CPoint p) const override { T t("IsPtInTabArea"); return B::IsPtInTabArea(p); }
    void GetTabArea(CRect& a, CRect& b) const override { T t("GetTabArea"); B::GetTabArea(a, b); }
    int GetTabsHeight() const override { T t("GetTabsHeight"); return B::GetTabsHeight(); }
    void SetTabsHeight() override { T t("SetTabsHeight"); B::SetTabsHeight(); }
    void RecalcLayout() override { T t("RecalcLayout"); B::RecalcLayout(); }
    int GetVisibleTabsNum() const override { T t("GetVisibleTabsNum"); return B::GetVisibleTabsNum(); }
    int GetTabsNum() const override { return B::GetTabsNum(); }
    CWnd* GetTabWnd(int i) const override { T t("GetTabWnd %d", i); return B::GetTabWnd(i); }
    CWnd* GetTabWndNoWrapper(int i) const override { T t("GetTabWndNoWrapper %d", i); return B::GetTabWndNoWrapper(i); }
    BOOL IsTabDetachable(int i) const override { T t("IsTabDetachable %d", i); return B::IsTabDetachable(i); }
    int GetActiveTab() const override { return B::GetActiveTab(); }
    BOOL SetActiveTab(int i) override { T t("SetActiveTab %d", i); return B::SetActiveTab(i); }
    int GetTabFromPoint(CPoint& p) const override { T t("GetTabFromPoint"); return B::GetTabFromPoint(p); }
    BOOL IsTabVisible(int i) const override { T t("IsTabVisible %d", i); return B::IsTabVisible(i); }
    BOOL ShowTab(int i, BOOL a, BOOL b, BOOL c) override { T t("ShowTab %d %d %d %d", i, a, b, c); return B::ShowTab(i, a, b, c); }
    CWnd* FindTargetWnd(const CPoint& p) override { T t("FindTargetWnd"); return B::FindTargetWnd(p); }
    void OnChangeTabs() override { T t("OnChangeTabs"); B::OnChangeTabs(); }
    void FireChangeActiveTab(int i) override { T t("FireChangeActiveTab %d", i); B::FireChangeActiveTab(i); }
    BOOL FireChangingActiveTab(int i) override { T t("FireChangingActiveTab %d", i); return B::FireChangingActiveTab(i); }
    int GetTabNumberToDetach(int i) const override { T t("GetTabNumberToDetach %d", i); return B::GetTabNumberToDetach(i); }
    BOOL DetachTab(AFX_DOCK_METHOD m, int n, BOOL h) override { T t("DetachTab %d %d %d", m, n, h); return B::DetachTab(m, n, h); }
    BOOL ActivateOnBtnUp() const override { T t("ActivateOnBtnUp"); return B::ActivateOnBtnUp(); }
    void OnShowMorePageButtons() override { T t("OnShowMorePageButtons"); B::OnShowMorePageButtons(); }
    void OnShowFewerPageButtons() override { T t("OnShowFewerPageButtons"); B::OnShowFewerPageButtons(); }
    BOOL CanShowMorePageButtons() const override { T t("CanShowMorePageButtons"); return B::CanShowMorePageButtons(); }
    BOOL CanShowFewerPageButtons() const override { T t("CanShowFewerPageButtons"); return B::CanShowFewerPageButtons(); }
    void OnShowOptions() override { T t("OnShowOptions"); if (options) B::OnShowOptions(); }
    void OnScrollUp() override { T t("OnScrollUp"); B::OnScrollUp(); }
    void OnScrollDown() override { T t("OnScrollDown"); B::OnScrollDown(); }
    int GetTabByID(int i) const override { T t("GetTabByID %d", i); return B::GetTabByID(i); }
    int GetTabFromHwnd(HWND i) const override { T t("GetTabFromHwnd"); return B::GetTabFromHwnd(i); }
    void SwapTabs(int a, int b) override { T t("SwapTabs %d %d", a, b); B::SwapTabs(a, b); }
    void MoveTab(int a, int b) override { T t("MoveTab %d %d", a, b); B::MoveTab(a, b); }
    BOOL IsMDITabX() { return 0; }
    BOOL GetTabLabel(int i, CString& s) const override { T t("GetTabLabel %d", i); return B::GetTabLabel(i, s); }
    BOOL SetTabLabel(int i, const CString& s) override { T t("SetTabLabel %d", i); return B::SetTabLabel(i, s); }
    CWnd* CreateWrapper(CWnd* w, LPCTSTR s, BOOL d) override { T t("CreateWrapper %d", d); return B::CreateWrapper(w, s, d); }
    bool options = false;
#undef B
    LRESULT WindowProc(UINT m, WPARAM w, LPARAM l) override { T t("msg %x", m); return TBASE::WindowProc(m, w, l); }
};
struct BarTabs : Bar { void Swap(CMFCBaseTabCtrl* t) { m_pTabWnd->DestroyWindow(); delete m_pTabWnd; m_pTabWnd = t; m_pTabWnd->m_bEnableWrapping = TRUE; m_pTabWnd->SetDockingBarWrapperRTC(RUNTIME_CLASS(CMFCOutlookBarPaneAdapter)); ((CMFCOutlookBarTabCtrl*)m_pTabWnd)->Create(CRect(0,0,0,0), this, 101) ; } using CWnd::m_hWnd; };
static void Upd(CWnd& w) { CRect r; if (w.GetUpdateRect(r)) P(" dirty %s\n", R(r).c_str()); else P(" clean\n"); w.ValidateRect(0); }
