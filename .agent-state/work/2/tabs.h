#include <initializer_list>
#include <afxwin.h>
#include <afxext.h>
#include <afxcontrolbars.h>
#include <afxvisualmanagervs2005.h>
#include <oleacc.h>
#include <cstdio>
#include <cstdlib>
struct App : CWinAppEx {};
inline bool quiet = true;
#define LOG(...) do { if (!quiet) printf(__VA_ARGS__); } while (0)
struct Page : CWnd { };
struct P : CMFCTabCtrl {
#define U(x) using CMFCTabCtrl::x
    U(m_bFlat);U(m_bIsOneNoteStyle);U(m_bIsVS2005Style);U(m_bLeftRightRounded);U(m_bSharedScroll);U(m_bScroll);U(m_bCloseBtn);U(m_bTrackSplitter);U(m_bFlatFrame);U(m_bAutoSizeWindow);U(m_bTransparent);U(m_bTopEdge);U(m_bDrawFrame);U(m_bHideNoTabs);U(m_bIsActiveTabBold);U(m_bActiveTabCloseButton);U(m_bTabDocumentsMenu);U(m_bHiddenDocuments);U(m_bIsActiveInMDITabGroup);U(m_bResize);
    U(m_nScrollBarRight);U(m_nTabsHorzOffset);U(m_nTabsHorzOffsetMax);U(m_nTabsTotalWidth);U(m_nFirstVisibleTab);U(m_nHorzScrollWidth);U(m_nTabMaxWidth);
    U(m_rectTabSplitter);U(m_rectCurrClip);U(m_rectTabsArea);U(m_rectWndArea);U(m_rectResize);U(m_rectResizeDrag);U(m_rectResizeBounds);
    U(m_wndScrollWnd);U(m_btnScrollLeft);U(m_btnScrollRight);U(m_btnScrollFirst);U(m_btnScrollLast);U(m_btnClose);U(m_ResizeMode);U(m_lstButtons);
    U(m_location);U(m_arTabs);U(m_arTabIndices);U(m_iTabsNum);U(m_iActiveTab);U(m_iTabBeforeDrag);U(m_sizeImage);U(m_pToolTip);U(m_pToolTipClose);U(m_iCurTab);U(m_nNextTabID);U(m_nTabBorderSize);U(m_nTabsHeight);U(m_iHighlighted);U(m_iPressed);U(m_bAutoDestroyWindow);U(m_bHideInactiveWnd);U(m_bActivateOnBtnUp);U(m_bEnableTabSwap);U(m_bHideSingleTab);U(m_bLabelNoPrefix);U(m_bIsDlgControl);U(m_bIsMDITab);U(m_clrActiveTabBk);U(m_clrActiveTabFg);U(m_iEditedTab);U(m_pInPlaceEdit);U(m_bIsInPlaceEdit);U(m_bReadyToDetach);U(m_ptHot);U(m_nOffsetFromTabLeft);U(m_nRestoredActiveTabID);U(m_pDockingBarWrapperRTC);U(m_arAutoColors);U(m_bIsAutoColor);U(m_bIsDefaultAutoColor);U(m_iLastActiveTab);U(m_bActivateLastActiveTab);U(m_bSetActiveTabFired);U(m_bSetActiveTabByMouseClick);U(m_bWindowPosChanged);U(m_bTabCloseButtonHighlighted);U(m_bTabCloseButtonPressed);U(m_rectCloseButton);
    U(ReposButtons);U(UpdateScrollButtonsState);U(SetScrollButtons);U(accNavigate);U(get_accChildCount);U(get_accName);U(get_accRole);U(get_accState);U(get_accValue);U(get_accDefaultAction);U(accDoDefaultAction);U(accHitTest);U(accLocation);U(get_accChild);
#undef U
    using CMFCTabCtrl::FindTargetWnd;
    void AdjustTabs() override { LOG("  AdjustTabs\n"); CMFCTabCtrl::AdjustTabs(); }
    void AdjustTabsScroll() override { LOG("  AdjustTabsScroll\n"); CMFCTabCtrl::AdjustTabsScroll(); }
    void AdjustWndScroll() override { LOG("  AdjustWndScroll\n"); CMFCTabCtrl::AdjustWndScroll(); }
    void RecalcLayout() override { LOG("  RecalcLayout\n"); CMFCTabCtrl::RecalcLayout(); }
    BOOL SetActiveTab(int i) override { LOG("  SetActiveTab %d\n", i); return CMFCTabCtrl::SetActiveTab(i); }
    BOOL EnsureVisible(int i) override { LOG("  EnsureVisible %d\n", i); return CMFCTabCtrl::EnsureVisible(i); }
    void OnChangeTabs() override { LOG("  OnChangeTabs\n"); CMFCTabCtrl::OnChangeTabs(); }
    void FireChangeActiveTab(int i) override { LOG("  FireChangeActiveTab %d\n", i); CMFCTabCtrl::FireChangeActiveTab(i); }
    BOOL FireChangingActiveTab(int i) override { LOG("  FireChangingActiveTab %d\n", i); return CMFCTabCtrl::FireChangingActiveTab(i); }
    void SwapTabs(int a, int b) override { LOG("  SwapTabs %d %d\n", a, b); CMFCTabCtrl::SwapTabs(a, b); }
    void MoveTab(int a, int b) override { LOG("  MoveTab %d %d\n", a, b); CMFCTabCtrl::MoveTab(a, b); }
    BOOL ShowTab(int a, BOOL b = TRUE, BOOL c = TRUE, BOOL d = FALSE) override { LOG("  ShowTab %d %d %d %d\n", a, b, c, d); return CMFCTabCtrl::ShowTab(a, b, c, d); }
    BOOL RemoveTab(int a, BOOL b = TRUE) override { LOG("  RemoveTab %d %d\n", a, b); return CMFCTabCtrl::RemoveTab(a, b); }
    void InsertTab(CWnd* w, LPCTSTR s, int a, UINT i, BOOL d) override { LOG("  InsertTab %ls %d %d %d\n", s ? s : L"(null)", a, (int)i, d); CMFCTabCtrl::InsertTab(w, s, a, i, d); }
    void Draw3DTab(CDC* d, CMFCTabInfo* t, BOOL a) override { LOG("  Draw3DTab cur%d %d\n", m_iCurTab, a); CMFCTabCtrl::Draw3DTab(d, t, a); }
    void DrawFlatTab(CDC* d, CMFCTabInfo* t, BOOL a) override { LOG("  DrawFlatTab cur%d %d\n", m_iCurTab, a); CMFCTabCtrl::DrawFlatTab(d, t, a); }
    void ApplyRestoredTabInfo(BOOL b) override { LOG("  ApplyRestoredTabInfo %d\n", b); CMFCTabCtrl::ApplyRestoredTabInfo(b); }
    void InitAutoColors() override { LOG("  InitAutoColors\n"); CMFCTabCtrl::InitAutoColors(); }
};
inline const char* R(const CRect& r) { static char b[16][64]; static int i; i = (i + 1) % 16; sprintf(b[i], "%ld,%ld,%ld,%ld", r.left, r.top, r.right, r.bottom); return b[i]; }
inline CRect Child(CWnd& w) { CRect r(-1, -1, -1, -1); if (w.m_hWnd) { w.GetWindowRect(r); ::MapWindowPoints(0, ::GetParent(w.m_hWnd), (POINT*)&r, 2); } return r; }
inline void Dump(P& t) {
    printf(" n%d act%d last%d h%d/%d border%d/%d vis%d area %s wnd %s split %s clip %s off%d max%d total%d first%d hsw%d sbr%d hid%d grip %s close %s\n", t.m_iTabsNum, t.m_iActiveTab, t.m_iLastActiveTab, t.m_nTabsHeight, t.GetTabsHeight(), t.m_nTabBorderSize, t.GetTabBorderSize(), t.GetVisibleTabsNum(),
        R(t.m_rectTabsArea), R(t.m_rectWndArea), R(t.m_rectTabSplitter), R(t.m_rectCurrClip), t.m_nTabsHorzOffset, t.m_nTabsHorzOffsetMax, t.m_nTabsTotalWidth, t.m_nFirstVisibleTab, t.m_nHorzScrollWidth, t.m_nScrollBarRight, t.m_bHiddenDocuments, R(t.m_rectResize), R(t.m_rectCloseButton));
    printf("  tabs"); for (int i = 0; i < t.GetTabsNum(); ++i) { CRect r; BOOL v = t.GetTabRect(i, r); printf(" [%s%s w%d]", v ? "" : "hidden ", R(r), t.GetTabFullWidth(i)); } puts("");
    CMFCTabButton* b[] = {&t.m_btnScrollLeft, &t.m_btnScrollRight, &t.m_btnScrollFirst, &t.m_btnScrollLast, &t.m_btnClose};
    printf("  btn"); for (auto* x : b) if (x->m_hWnd) printf(" [%s v%d e%d]", R(Child(*x)), (x->GetStyle() & WS_VISIBLE) != 0, x->IsWindowEnabled()); else printf(" -"); 
    if (t.m_wndScrollWnd.m_hWnd) printf(" sb [%s v%d]", R(Child(t.m_wndScrollWnd)), (t.m_wndScrollWnd.GetStyle() & WS_VISIBLE) != 0);
    puts("");
    if (t.GetTabsNum()) { printf("  pages"); for (int i = 0; i < t.GetTabsNum(); ++i) if (CWnd* w = t.GetTabWnd(i)) if (w->m_hWnd) printf(" [%s v%d]", R(Child(*w)), (w->GetStyle() & WS_VISIBLE) != 0); puts(""); }
}
inline CWnd* NewPage(CWnd& parent, int id, const wchar_t* text = L"page") { auto* s = new CStatic; s->Create(text, WS_CHILD | WS_VISIBLE, CRect(0, 0, 20, 10), &parent, id); return s; }
struct Parent : CFrameWnd {
    LRESULT WindowProc(UINT m, WPARAM w, LPARAM l) override {
        if (m == AFX_WM_CHANGING_ACTIVE_TAB) LOG("  msg CHANGING %d\n", (int)w);
        if (m == AFX_WM_CHANGE_ACTIVE_TAB) LOG("  msg CHANGE %d\n", (int)w);
        if (m == AFX_WM_ON_MOVE_TAB) LOG("  msg MOVE %d %d\n", (int)w, (int)l);
        return CFrameWnd::WindowProc(m, w, l);
    }
};
inline Parent* MakeParent(int w = 500, int h = 400) { auto* f = new Parent; f->Create(nullptr, L"parent", WS_POPUP | WS_VISIBLE, CRect(0, 0, w, h)); return f; }
inline void Start() { setvbuf(stdout, nullptr, _IONBF, 0); static App app; AfxWinInit(::GetModuleHandle(nullptr), nullptr, ::GetCommandLine(), 0); AfxOleInit(); }
inline void End() { ::TerminateProcess(::GetCurrentProcess(), 0); }
