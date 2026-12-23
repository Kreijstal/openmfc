#include <afxwin.h>
#include <afxregpath.h>
#include <afxcontrolbars.h>
#include <afxole.h>
#include <afxoutlookbarpaneadapter.h>
#include <cstdio>
#include <map>
#include <string>
#include <vector>
#define P printf
static int depth_ = 0; static bool trace = false;
struct T { T(const char* f, ...) { if (trace) { va_list a; va_start(a, f); P("%*s", depth_ * 2 + 2, ""); vprintf(f, a); puts(""); va_end(a); } ++depth_; } ~T() { --depth_; } };
static std::string R(const CRect& r) { char b[80]; sprintf(b, "(%d,%d,%d,%d)", (int)r.left, (int)r.top, (int)r.right, (int)r.bottom); return b; }
struct App : CWinAppEx { App() : CWinAppEx(TRUE) {} using CWinAppEx::SetRegistryKey; BOOL InitInstance() override { return TRUE; } };
struct Frame : CFrameWndEx { void PostNcDestroy() override {} };
struct Tabs : CMFCOutlookBarTabCtrl {
#define U(x) using CMFCOutlookBarTabCtrl::x;
    U(m_nBorderSize) U(m_nVisiblePageButtons) U(m_nMaxVisiblePageButtons) U(m_bIsTracking) U(m_bDontAdjustLayout) U(m_bScrollButtons)
    U(m_nPageButtonTextAlign) U(m_rectWndArea) U(m_rectCaption) U(m_rectSplitter) U(m_sizeToolbarImage) U(m_imagesToolbar) U(m_wndToolBar) U(m_btnUp) U(m_btnDown)
    U(m_bEnableAnimation) U(m_iTabsNum) U(m_iActiveTab) U(m_iPressed) U(m_iHighlighted) U(m_nTabsHeight) U(m_bHighLightTabs) U(m_bHideSingleTab) U(m_bAutoDestroyWindow)
    U(m_bLabelNoPrefix) U(m_pDockingBarWrapperRTC) U(m_bReadyToDetach) U(m_ptHot) U(m_location) U(m_nTabBorderSize) U(m_bActivateOnBtnUp) U(m_bEnableTabSwap) U(m_bIsInPlaceEdit)
    U(m_bIsDlgControl) U(m_bActivateLastActiveTab) U(m_bUserSelectedTab) U(m_bSetActiveTabByMouseClick) U(m_iTabBeforeDrag)
    U(GetTabNumberToDetach) U(RebuildToolBar) U(OnToolbarCommand) U(OnCancelMode) U(OnLButtonDown) U(OnLButtonUp) U(OnMouseMove) U(OnSetCursor) U(OnEraseBkgnd) U(DrawTabButton)
};
struct TB : CMFCToolBar { using CMFCToolBar::m_pCustomizeBtn; using CMFCToolBar::m_bLocked; };
static void DumpTabs(CMFCBaseTabCtrl* b) {
    if (!b) { P(" no tabs\n"); return; }
    auto* t = (Tabs*)b; CRect r; t->GetWindowRect(r); 
    P(" tabs n=%d vis=%d act=%d vpb=%d max=%d track=%d dont=%d scroll=%d h=%d border=%d wnd%s cap%s split%s size%s\n", t->GetTabsNum(), t->GetVisibleTabsNum(), t->GetActiveTab(),
      t->m_nVisiblePageButtons, t->m_nMaxVisiblePageButtons, t->m_bIsTracking, t->m_bDontAdjustLayout, t->m_bScrollButtons, t->m_nTabsHeight, t->m_nBorderSize,
      R(t->m_rectWndArea).c_str(), R(t->m_rectCaption).c_str(), R(t->m_rectSplitter).c_str(), R(CRect(CPoint(0,0),r.Size())).c_str());
    for (int i = 0; i < t->GetTabsNum(); ++i) { CRect q; t->GetTabRect(i, q); CString s; t->GetTabLabel(i, s); CWnd* w = t->GetTabWnd(i); CWnd* n = t->GetTabWndNoWrapper(i); CRect c; if (w->GetSafeHwnd()) { w->GetWindowRect(c); t->ScreenToClient(c);} 
        P("  tab %d '%S' id=%d icon=%d vis=%d det=%d %s wnd=%s nw=%s ctl=%d child%s shown=%d\n", i, (LPCWSTR)s, t->GetTabID(i), t->GetTabIcon(i), t->IsTabVisible(i), t->IsTabDetachable(i), R(q).c_str(), w ? w->GetRuntimeClass()->m_lpszClassName : "-", n ? n->GetRuntimeClass()->m_lpszClassName : "-", w ? w->GetDlgCtrlID() : 0, R(c).c_str(), w && w->m_hWnd ? (w->GetStyle() & WS_VISIBLE) != 0 : -1); }
    auto* tb = (TB*)(CMFCToolBar*)&t->m_wndToolBar; if (tb->m_hWnd) { CRect c; tb->GetWindowRect(c); t->ScreenToClient(c); P("  toolbar shown=%d %s count=%d cust=%d locked=%d\n", (tb->GetStyle() & WS_VISIBLE) != 0, R(c).c_str(), tb->GetCount(), tb->m_pCustomizeBtn != 0, tb->m_bLocked);
        for (int i = 0; i < tb->GetCount(); ++i) { auto* x = tb->GetButton(i); P("   btn %d %s id=%x img=%d style=%x '%S' %s text=%d bimg=%d user=%d\n", i, x->GetRuntimeClass()->m_lpszClassName, x->m_nID, x->GetImage(), x->m_nStyle, (LPCWSTR)x->m_strText, R(x->Rect()).c_str(), x->m_bText, x->m_bImage, x->m_bUserButton); } }
}
#ifdef MODEL_BAR
#include "mb.h"
#define BARBASE MBar
#else
#define BARBASE CMFCOutlookBar
#endif
struct Bar : BARBASE {
#define V(x) using BARBASE::x;
    V(m_lstCustomPages) V(m_bMode2003) V(m_pFontButtons) V(m_strBarName) V(m_pTabWnd) V(m_bAutoDestroy) V(m_bSetCaptionTextToTabName) V(m_dwEnabledAlignment) V(m_dwStyle) V(m_dwControlBarStyle) V(FindAvailablePageID) V(m_nID) V(m_pMiniFrameRTC) V(m_arDefaultTabsOrder) V(m_pTabbedControlBarRTC) V(m_pDockSite) V(m_dwSCBStyle) V(m_bHasGripper) V(m_nBorderSize) V(m_cyGripper) V(OnCreate)
#ifdef MSGS
    LRESULT WindowProc(UINT m, WPARAM w, LPARAM l) override { T t("msg %x %x", m, (int)(m == WM_WINDOWPOSCHANGING || m == WM_WINDOWPOSCHANGED ? ((WINDOWPOS*)l)->flags : m == WM_SIZE ? l : 0)); return BARBASE::WindowProc(m, w, l); }
#endif
    void PostNcDestroy() override { T t("PostNcDestroy"); BARBASE::PostNcDestroy(); }
    void EnableDocking(DWORD d) override { T t("EnableDocking %lx", d); BARBASE::EnableDocking(d); }
    CMFCBaseTabCtrl* GetUnderlyingWindow() override { T t("GetUnderlyingWindow"); return BARBASE::GetUnderlyingWindow(); }
    BOOL AddTab(CWnd* w, BOOL a, BOOL b, BOOL c) override { T t("AddTab %d %d %d", a, b, c); return BARBASE::AddTab(w, a, b, c); }
    BOOL ShowTab(CWnd* w, BOOL a, BOOL b, BOOL c) override { T t("ShowTab %d %d %d", a, b, c); return BARBASE::ShowTab(w, a, b, c); }
    BOOL RemovePane(CWnd* w) override { T t("RemovePane"); return BARBASE::RemovePane(w); }
    BOOL DetachPane(CWnd* w, BOOL h) override { T t("DetachPane"); return BARBASE::DetachPane(w, h); }
    BOOL FloatTab(CWnd* w, int n, AFX_DOCK_METHOD m, BOOL h) override { T t("FloatTab %d %d %d", n, m, h); BOOL r = BARBASE::FloatTab(w, n, m, h); return r; }
    CWnd* FindPaneByID(UINT id) override { T t("FindPaneByID %x", id); return BARBASE::FindPaneByID(id); }
    CWnd* FindBarByTabNumber(int n, BOOL b) override { T t("FindBarByTabNumber %d %d", n, b); return BARBASE::FindBarByTabNumber(n, b); }
    CWnd* GetFirstVisibleTab(int& n) override { T t("GetFirstVisibleTab"); return BARBASE::GetFirstVisibleTab(n); }
    int GetTabsNum() const override { T t("GetTabsNum"); return BARBASE::GetTabsNum(); }
    int GetVisibleTabsNum() const override { T t("GetVisibleTabsNum"); return BARBASE::GetVisibleTabsNum(); }
    BOOL IsHideSingleTab() const override { T t("IsHideSingleTab"); return BARBASE::IsHideSingleTab(); }
    int force = -1; BOOL CanFloat() const override { T t("CanFloat"); return force >= 0 ? force : BARBASE::CanFloat(); }
    BOOL IsDocked() const override { T t("IsDocked"); return BARBASE::IsDocked(); }
    BOOL IsFloating() const override { T t("IsFloating"); return BARBASE::IsFloating(); }
    BOOL IsTabbed() const override { T t("IsTabbed"); return BARBASE::IsTabbed(); }
    BOOL IsInFloatingMultiPaneFrameWnd() const override { T t("IsInFloatingMultiPaneFrameWnd"); return BARBASE::IsInFloatingMultiPaneFrameWnd(); }
    BOOL CanSetCaptionTextToTabName() const override { T t("CanSetCaptionTextToTabName"); return BARBASE::CanSetCaptionTextToTabName(); }
    void EnableSetCaptionTextToTabName(BOOL b) override { T t("EnableSetCaptionTextToTabName %d", b); BARBASE::EnableSetCaptionTextToTabName(b); }
    BOOL CanAcceptPane(const CBasePane* p) const override { T t("CanAcceptPane"); return BARBASE::CanAcceptPane(p); }
    int forceHit = -99; int HitTest(CPoint p, BOOL b) override { T t("HitTest %d", b); if (forceHit != -99) return forceHit; return BARBASE::HitTest(p, b); }
    int GetCaptionHeight() const override { T t("GetCaptionHeight"); return BARBASE::GetCaptionHeight(); }
    void GetTabArea(CRect& a, CRect& b) const override { T t("GetTabArea"); BARBASE::GetTabArea(a, b); }
    AFX_CS_STATUS GetDockingStatus(CPoint p, int n) override { T t("GetDockingStatus"); return BARBASE::GetDockingStatus(p, n); }
    void RecalcLayout() override { T t("RecalcLayout"); BARBASE::RecalcLayout(); }
    void AdjustLayout() override { T t("AdjustLayout"); BARBASE::AdjustLayout(); }
    void SetPaneStyle(DWORD d) override { T t("SetPaneStyle %lx", d); BARBASE::SetPaneStyle(d); }
    void SetControlBarStyle(DWORD d) override { T t("SetControlBarStyle %lx", d); BARBASE::SetControlBarStyle(d); }
    void EnableGripper(BOOL b) override { T t("EnableGripper %d", b); BARBASE::EnableGripper(b); }
    void GetPaneName(CString& s) const override { T t("GetPaneName"); BARBASE::GetPaneName(s); }
    BOOL AllowDestroyEmptyTabbedPane() const override { T t("AllowDestroyEmptyTabbedPane"); return BARBASE::AllowDestroyEmptyTabbedPane(); }
    void ApplyRestoredTabInfo(BOOL b) override { T t("ApplyRestoredTabInfo %d", b); BARBASE::ApplyRestoredTabInfo(b); }
    BOOL LoadState(LPCTSTR p, int n, UINT u) override { T t("LoadState '%S' %d %d", p ? p : L"(null)", n, u); return BARBASE::LoadState(p, n, u); }
    BOOL SaveState(LPCTSTR p, int n, UINT u) override { T t("SaveState '%S' %d %d", p ? p : L"(null)", n, u); return BARBASE::SaveState(p, n, u); }
    void ShowPane(BOOL a, BOOL b, BOOL c) override { T t("ShowPane %d %d %d", a, b, c); BARBASE::ShowPane(a, b, c); }
    void OnActivateTab(int n) override { T t("OnActivateTab %d", n); BARBASE::OnActivateTab(n); }
    void Serialize(CArchive& a) override { T t("Serialize"); BARBASE::Serialize(a); }
    BOOL Create(LPCTSTR a, CWnd* p, const RECT& r, BOOL g, UINT id, DWORD s, DWORD ts, DWORD cs, CCreateContext* c) override { T t("Dockable::Create '%S' grip=%d id=%u style=%lx tabbed=%lx cbs=%lx %s ctx=%d", a, g, id, s, ts, cs, R(r).c_str(), c != 0); return CBaseTabbedPane::Create(a, p, r, g, id, s, ts, cs, c); }
    BOOL CreateEx(DWORD e, LPCTSTR a, CWnd* p, const RECT& r, BOOL g, UINT id, DWORD s, DWORD ts, DWORD cs, CCreateContext* c) override { T t("Dockable::CreateEx %lx '%S' grip=%d id=%u style=%lx tabbed=%lx cbs=%lx", e, a, g, id, s, ts, cs); return CBaseTabbedPane::CreateEx(e, a, p, r, g, id, s, ts, cs, c); }
    BOOL Create(LPCTSTR a, CWnd* p, const RECT& r, UINT id, DWORD s, DWORD cs = AFX_CBRS_RESIZE, CCreateContext* c = NULL) override { T t("Create"); return BARBASE::Create(a, p, r, id, s, cs, c); }
};
static void DumpBar(Bar& b) {
    CString s, n; if (b.m_hWnd) b.GetWindowText(s); n = b.m_strBarName; int cp = 0;
    P(" bar 2003=%d font=%d name='%S' title='%S' autod=%d cap=%d align=%lx style=%lx cbs=%lx nid=%u ctl=%d wstyle=%lx pages=%d mini=%s tabbed=%s\n", b.m_bMode2003, b.m_pFontButtons != 0, (LPCWSTR)n, (LPCWSTR)s, b.m_bAutoDestroy, b.m_bSetCaptionTextToTabName, b.m_dwEnabledAlignment, b.m_dwStyle, b.m_dwControlBarStyle, b.m_nID, b.m_hWnd ? b.GetDlgCtrlID() : 0, b.m_hWnd ? b.GetStyle() : 0, (int)b.m_lstCustomPages.GetCount(), b.m_pMiniFrameRTC ? b.m_pMiniFrameRTC->m_lpszClassName : "-", b.m_pTabbedControlBarRTC ? b.m_pTabbedControlBarRTC->m_lpszClassName : "-");
}
static BOOL CALLBACK EnW(HWND h, LPARAM) { wchar_t t[300]{}, c[60]; ::SendMessageTimeoutW(h, WM_GETTEXT, 300, (LPARAM)t, SMTO_ABORTIFHUNG, 300, 0); ::GetClassNameW(h, c, 60); P("  !! %S '%S' vis %d\n", c, t, ::IsWindowVisible(h)); return TRUE; }
static DWORD WINAPI WatchProc(void* ms) { ::Sleep((DWORD)(UINT_PTR)ms); P("!! still running\n"); ::EnumWindows([](HWND h, LPARAM l) -> BOOL { DWORD p; ::GetWindowThreadProcessId(h, &p); if (p == ::GetCurrentProcessId() && ::IsWindowVisible(h)) { EnW(h, 0); ::EnumChildWindows(h, EnW, 0); } return TRUE; }, 0); ::TerminateProcess(::GetCurrentProcess(), 0); return 0; }
static void Watch(int ms) { ::CloseHandle(::CreateThread(0, 0, WatchProc, (void*)(UINT_PTR)ms, 0, 0)); }
static bool hooking = false; static const char* Who(HWND h) { static char b[80]; CWnd* w = CWnd::FromHandlePermanent(h); wchar_t c[64]; ::GetClassNameW(h, c, 64); sprintf(b, "%s/%d", w ? w->GetRuntimeClass()->m_lpszClassName : wcsncmp(c, L"Afx", 3) ? "other" : "afx", ::GetDlgCtrlID(h) & 0xffff); return b; }
static LRESULT CALLBACK HookProc(int c, WPARAM w, LPARAM l) { if (c == HC_ACTION && hooking) { auto* m = (CWPSTRUCT*)l; if (m->message < 0x400) P("%*s~%x %s\n", depth_ * 2 + 2, "", m->message, Who(m->hwnd)); } return ::CallNextHookEx(0, c, w, l); }
#define TH(e) do { P("> %s\n", #e); static HHOOK hk = ::SetWindowsHookEx(WH_CALLWNDPROC, HookProc, 0, ::GetCurrentThreadId()); trace = hooking = true; e; trace = hooking = false; } while (0)
#define DONE do { fflush(stdout); ::TerminateProcess(::GetCurrentProcess(), 0); } while (0)
static void Init() { setvbuf(stdout, nullptr, _IONBF, 0); AfxWinInit(::GetModuleHandle(0), 0, ::GetCommandLine(), SW_SHOW); AfxOleInit(); auto* a = (App*)AfxGetApp(); a->SetRegistryKey(L"OpenMFC outlook bar probe"); a->InitContextMenuManager(); }
#define TR(e) do { P("> %s\n", #e); trace = true; e; trace = false; } while (0)
