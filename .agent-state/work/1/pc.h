#include <afxwin.h>
#include <afxext.h>
#include <afxcontrolbars.h>
#include <cstdio>
#include <vector>
#include <map>
#include <string>
inline bool g_log = false; inline int g_ind = 0;
inline std::map<const void*, std::string> g_names;
inline const char* N(const void* p) { if (!p) return "0"; auto i = g_names.find(p); return i == g_names.end() ? "?" : i->second.c_str(); }
#define LOG(...) do { if (g_log) { printf("%*s", g_ind * 2, ""); printf(__VA_ARGS__); printf("\n"); } } while (0)
struct In { In() { ++g_ind; } ~In() { --g_ind; } };
inline bool g_realTabs = false;
inline CFrameWndEx* g_frame;
inline CPoint g_org;
inline std::string R(CRect r) { char b[80]; if (r.IsRectNull()) return "(null)"; r.OffsetRect(-g_org); sprintf(b, "(%d,%d %dx%d)", (int)r.left, (int)r.top, r.Width(), r.Height()); return b; }
inline std::string R0(CRect r) { char b[80]; if (r.IsRectNull()) return "(null)"; sprintf(b, "(%d,%d %dx%d)", (int)r.left, (int)r.top, r.Width(), r.Height()); return b; }

struct Pane : CDockablePane {
    CSize mn{-1, -1}; int step = -99; int vis = -1;
    CSize avail{-1, -1};
    void GetMinSize(CSize& s) const override { if (mn.cx >= 0) s = mn; else CDockablePane::GetMinSize(s); LOG("%s.GetMinSize -> %d,%d", N(this), (int)s.cx, (int)s.cy); }
    int GetResizeStep() const override { int n = step != -99 ? step : CDockablePane::GetResizeStep(); LOG("%s.GetResizeStep -> %d", N(this), n); return n; }
    BOOL IsVisible() const override { BOOL b = vis >= 0 ? vis : CDockablePane::IsVisible(); LOG("%s.IsVisible -> %d", N(this), b); return b; }
    CSize CalcAvailableSize(CRect r) override { CSize s = avail.cx >= 0 ? avail : CDockablePane::CalcAvailableSize(r); LOG("%s.CalcAvailableSize%s -> %d,%d", N(this), R(r).c_str(), (int)s.cx, (int)s.cy); return s; }
    CSize MovePane(CRect r, BOOL f, HDWP& h) override { LOG("%s.MovePane%s %d h%d", N(this), R0(r).c_str(), f, h ? (::GetLastError(), 1) : 0); In i; return CDockablePane::MovePane(r, f, h); }
    HDWP MoveWindow(const CRect& r, BOOL b, HDWP h) override { LOG("%s.MoveWindow%s %d h%d", N(this), R0(r).c_str(), b, h != 0); In i; return CDockablePane::MoveWindow(r, b, h); }
    HDWP SetWindowPos(const CWnd* a, int x, int y, int cx, int cy, UINT f, HDWP h) override { LOG("%s.SetWindowPos %s %d,%d %dx%d %x h%d", N(this), a ? "after" : "0", x, y, cx, cy, f, h != 0); In i; return CDockablePane::SetWindowPos(a, x, y, cx, cy, f, h); }
    void StoreRecentDockSiteInfo() override { LOG("%s.StoreRecentDockSiteInfo", N(this)); In i; CDockablePane::StoreRecentDockSiteInfo(); }
    int StretchPaneDeferWndPos(int n, HDWP& h) override { LOG("%s.StretchPaneDeferWndPos %d", N(this), n); In i; return CDockablePane::StretchPaneDeferWndPos(n, h); }
    CSize StretchPane(int n, BOOL b) override { LOG("%s.StretchPane %d %d", N(this), n, b); In i; return CDockablePane::StretchPane(n, b); }
    BOOL IsTabbed() const override { BOOL b = CDockablePane::IsTabbed(); LOG("%s.IsTabbed -> %d", N(this), b); return b; }
    BOOL IsFloating() const override { BOOL b = CDockablePane::IsFloating(); LOG("%s.IsFloating -> %d", N(this), b); return b; }
    BOOL IsResizable() const override { LOG("%s.IsResizable", N(this)); return CDockablePane::IsResizable(); }
    BOOL IsAutoHideMode() const override { LOG("%s.IsAutoHideMode", N(this)); return CDockablePane::IsAutoHideMode(); }
    void OnBeforeStretch(int& n) override { LOG("%s.OnBeforeStretch %d", N(this), n); }
    void OnAfterStretch(int n) override { LOG("%s.OnAfterStretch %d", N(this), n); }
    int GetAvailableExpandSize() const override { LOG("%s.GetAvailableExpandSize", N(this)); return CDockablePane::GetAvailableExpandSize(); }
    int GetAvailableStretchSize() const override { LOG("%s.GetAvailableStretchSize", N(this)); return CDockablePane::GetAvailableStretchSize(); }
    CPaneFrameWnd* GetParentMiniFrame(BOOL b = FALSE) const override { CPaneFrameWnd* p = CDockablePane::GetParentMiniFrame(b); LOG("%s.GetParentMiniFrame %d -> %d", N(this), b, p != 0); return p; }
    CDockablePane* AttachToTabWnd(CDockablePane* p, AFX_DOCK_METHOD m, BOOL s = TRUE, CDockablePane** pp = NULL) override { LOG("%s.AttachToTabWnd %s %d %d %d", N(this), N(p), m, s, pp != 0); if (fakeAttach) return fakeAttach; if (!g_realTabs) return 0; In i; return CDockablePane::AttachToTabWnd(p, m, s, pp); }
    CDockablePane* fakeAttach = 0;
    BOOL PreTranslateMessage(MSG* m) override { return CDockablePane::PreTranslateMessage(m); }
    int Percent() const { return m_nLastPercent; }
    using CDockablePane::m_nLastPercent; using CDockablePane::m_recentDockInfo; using CDockablePane::m_hDefaultSlider;
    LRESULT WindowProc(UINT m, WPARAM w, LPARAM l) override {
        if (m == WM_SIZE || m == WM_MOVE || m == WM_SHOWWINDOW) LOG("%s message %x %d", N(this), m, (int)w);
        return CDockablePane::WindowProc(m, w, l); }
};
struct Div : CPaneDivider {
    void Move(CPoint& p, BOOL b) override { LOG("%s.Move %d,%d %d", N(this), (int)p.x, (int)p.y, b); In i; CPaneDivider::Move(p, b); }
    HDWP MoveWindow(const CRect& r, BOOL b, HDWP h) override { LOG("%s.MoveWindow%s %d h%d", N(this), R0(r).c_str(), b, h != 0); In i; return CPaneDivider::MoveWindow(r, b, h); }
    HDWP SetWindowPos(const CWnd* a, int x, int y, int cx, int cy, UINT f, HDWP h) override { LOG("%s.SetWindowPos %s %d,%d %dx%d %x h%d", N(this), a ? "after" : "0", x, y, cx, cy, f, h != 0); In i; return CPaneDivider::SetWindowPos(a, x, y, cx, cy, f, h); }
    BOOL CheckVisibility() override { LOG("%s.CheckVisibility", N(this)); return CPaneDivider::CheckVisibility(); }
    BOOL IsVisible() const override { BOOL b = CPaneDivider::IsVisible(); LOG("%s.IsVisible -> %d", N(this), b); return b; }
    BOOL IsHorizontal() const { return CPaneDivider::IsHorizontal(); }
    void NotifyAboutRelease() override { LOG("%s.NotifyAboutRelease", N(this)); CPaneDivider::NotifyAboutRelease(); }
    void OnShowPane(CDockablePane* p, BOOL b) override { LOG("%s.OnShowPane %s %d", N(this), N(p), b); CPaneDivider::OnShowPane(p, b); }
    void RemovePane(CDockablePane* p) override { LOG("%s.RemovePane %s", N(this), N(p)); CPaneDivider::RemovePane(p); }
    LRESULT WindowProc(UINT m, WPARAM w, LPARAM l) override {
        if (m == WM_SIZE || m == WM_MOVE || m == WM_SHOWWINDOW) LOG("%s message %x %d", N(this), m, (int)w);
        return CPaneDivider::WindowProc(m, w, l); }
    using CPaneDivider::m_dwDividerStyle; using CPaneDivider::m_nWidth;
    ~Div() { LOG("~%s", N(this)); }
};
struct Mgr : CPaneContainerManager {
    using CPaneContainerManager::m_pRootContainer; using CPaneContainerManager::m_lstControlBars; using CPaneContainerManager::m_lstSliders;
    using CPaneContainerManager::m_pDefaultSlider; using CPaneContainerManager::m_pDockSite; using CPaneContainerManager::m_pContainerRTC;
    using CPaneContainerManager::m_bDestroyRootContainer; using CPaneContainerManager::CreatePaneDivider;
    void RemovePaneDivider(CPaneDivider* p) override { LOG("%s.RemovePaneDivider %s", N(this), N(p)); In i; CPaneContainerManager::RemovePaneDivider(p); }
    void StoreRecentDockSiteInfo(CDockablePane* p) override { LOG("%s.StoreRecentDockSiteInfo %s", N(this), N(p)); In i; CPaneContainerManager::StoreRecentDockSiteInfo(p); }
    BOOL RemovePaneFromPaneContainer(CDockablePane* p) override { LOG("%s.RemovePaneFromPaneContainer %s", N(this), N(p)); In i; return CPaneContainerManager::RemovePaneFromPaneContainer(p); }
    CWnd* GetDockSiteFrameWnd() override { LOG("%s.GetDockSiteFrameWnd", N(this)); return CPaneContainerManager::GetDockSiteFrameWnd(); }
    BOOL IsRootPaneContainerVisible() const override { LOG("%s.IsRootPaneContainerVisible", N(this)); return CPaneContainerManager::IsRootPaneContainerVisible(); }
    BOOL OnShowPane(CDockablePane* p, BOOL b) override { LOG("%s.OnShowPane %s %d", N(this), N(p), b); In i; return CPaneContainerManager::OnShowPane(p, b); }
};
struct Cont : CPaneContainer {
    DECLARE_DYNCREATE(Cont)
public:
    Cont(CPaneContainerManager* m = 0, CDockablePane* a = 0, CDockablePane* b = 0, CPaneDivider* d = 0) : CPaneContainer(m, a, b, d) {}
    ~Cont() { LOG("~%s", N(this)); }
    void GetWindowRect(CRect& r, BOOL b = FALSE) const override { LOG("%s.GetWindowRect %d", N(this), b); { In i; CPaneContainer::GetWindowRect(r, b); } LOG("  -> %s", R(r).c_str()); }
    void GetMinSize(CSize& s) const override { LOG("%s.GetMinSize", N(this)); In i; CPaneContainer::GetMinSize(s); LOG("-> %d,%d", (int)s.cx, (int)s.cy); }
    void GetMinSizeLeft(CSize& s) const override { LOG("%s.GetMinSizeLeft", N(this)); In i; CPaneContainer::GetMinSizeLeft(s); LOG("-> %d,%d", (int)s.cx, (int)s.cy); }
    void GetMinSizeRight(CSize& s) const override { LOG("%s.GetMinSizeRight", N(this)); In i; CPaneContainer::GetMinSizeRight(s); LOG("-> %d,%d", (int)s.cx, (int)s.cy); }
    int GetResizeStep() const override { LOG("%s.GetResizeStep", N(this)); In i; return CPaneContainer::GetResizeStep(); }
    void OnShowPane(CDockablePane* p, BOOL b) override { LOG("%s.OnShowPane %s %d", N(this), N(p), b); In i; CPaneContainer::OnShowPane(p, b); }
    void RemovePane(CDockablePane* p) override { LOG("%s.RemovePane %s", N(this), N(p)); In i; CPaneContainer::RemovePane(p); }
    void DeletePane(CDockablePane* p, BC_FIND_CRITERIA c) override { LOG("%s.DeletePane %s %d", N(this), N(p), c); In i; CPaneContainer::DeletePane(p, c); }
    void StoreRecentDockSiteInfo(CDockablePane* p) override { LOG("%s.StoreRecentDockSiteInfo %s", N(this), N(p)); In i; CPaneContainer::StoreRecentDockSiteInfo(p); }
    void Move(CPoint p) override { LOG("%s.Move %d,%d", N(this), (int)(p.x - g_org.x), (int)(p.y - g_org.y)); In i; CPaneContainer::Move(p); }
    int StretchPaneContainer(int n, BOOL h, BOOL l, BOOL m, HDWP& d) override { LOG("%s.StretchPaneContainer %d %d %d %d", N(this), n, h, l, m); int r; { In i; r = CPaneContainer::StretchPaneContainer(n, h, l, m, d); } LOG("  -> %d", r); return r; }
    int OnMoveInternalPaneDivider(int n, HDWP& d) override { LOG("%s.OnMoveInternalPaneDivider %d", N(this), n); int r; { In i; r = CPaneContainer::OnMoveInternalPaneDivider(n, d); } LOG("  -> %d", r); return r; }
    void ResizePane(int n, CPane* p, CPaneContainer* c, BOOL h, BOOL l, HDWP& d) override { LOG("%s.ResizePane %d %s %s %d %d", N(this), n, N(p), N(c), h, l); In i; CPaneContainer::ResizePane(n, p, c, h, l, d); }
    int CalcAvailablePaneSpace(int n, CPane* p, CPaneContainer* c, BOOL l) override { LOG("%s.CalcAvailablePaneSpace %d %s %s %d", N(this), n, N(p), N(c), l); int r; { In i; r = CPaneContainer::CalcAvailablePaneSpace(n, p, c, l); } LOG("  -> %d", r); return r; }
    CSize CalcAvailableSpace(CSize s, BOOL l) override { LOG("%s.CalcAvailableSpace %d,%d %d", N(this), (int)s.cx, (int)s.cy, l); CSize r; { In i; r = CPaneContainer::CalcAvailableSpace(s, l); } LOG("  -> %d,%d", (int)r.cx, (int)r.cy); return r; }
    void Resize(CRect r, HDWP& h, BOOL b = FALSE) override { LOG("%s.Resize%s h%d %d", N(this), R(r).c_str(), h != 0, b); In i; CPaneContainer::Resize(r, h, b); }
    void ResizePartOfPaneContainer(int n, BOOL l, HDWP& d) override { LOG("%s.ResizePartOfPaneContainer %d %d", N(this), n, l); In i; CPaneContainer::ResizePartOfPaneContainer(n, l, d); }
    CPaneContainer* Copy(CPaneContainer* p) override { LOG("%s.Copy %s", N(this), N(p)); In i; return CPaneContainer::Copy(p); }
    using CPaneContainer::m_pBarLeftTop; using CPaneContainer::m_pBarRightBottom; using CPaneContainer::m_pSlider; using CPaneContainer::m_pLeftContainer;
    using CPaneContainer::m_pRightContainer; using CPaneContainer::m_pParentContainer; using CPaneContainer::m_pContainerManager; using CPaneContainer::m_nRecentPercent;
    using CPaneContainer::m_nSavedLeftBarID; using CPaneContainer::m_nSavedRightBarID; using CPaneContainer::m_nSavedSliderID; using CPaneContainer::m_dwRefCount;
    using CPaneContainer::m_bIsRecentSliderHorz; using CPaneContainer::m_bSavedSliderVisibility; using CPaneContainer::m_bDisposed; using CPaneContainer::m_dwRecentSliderStyle;
    using CPaneContainer::m_rectRecentSlider; using CPaneContainer::m_rectSavedSliderRect; using CPaneContainer::m_lstSavedSiblingBarIDsLeft; using CPaneContainer::m_lstSavedSiblingBarIDsRight;
    using CPaneContainer::AddNode; using CPaneContainer::CleanUp; using CPaneContainer::SetPaneContainerManager; using CPaneContainer::MoveWnd;
    using CPaneContainer::SaveTabbedPane; using CPaneContainer::LoadTabbedPane; using CPaneContainer::IsPaneDividerHorz; using CPaneContainer::FreeReleasedPaneContainer;
};
IMPLEMENT_DYNCREATE(Cont, CPaneContainer)
inline Cont* X(const CPaneContainer* p) { return (Cont*)p; }
inline CRect WR(const CWnd* w) { CRect r(0, 0, 0, 0); if (w && w->m_hWnd) ::GetWindowRect(w->m_hWnd, r); return r; }
inline void Tree(const CPaneContainer* p, int d = 0, const char* tag = "root") {
    bool l = g_log; g_log = false;
    Cont* c = X(p);
    if (!c) { printf("%*s%s: 0\n", d * 2, "", tag); return; }
    printf("%*s%s %s: pct %d par %s mgr %s ref %d disp %d s %d,%d,%d v %d h %d st %x%s%s", d * 2, "", tag, N(c), c->m_nRecentPercent, N(c->m_pParentContainer), N(c->m_pContainerManager), (int)c->m_dwRefCount, c->m_bDisposed,
        (int)c->m_nSavedLeftBarID, (int)c->m_nSavedRightBarID, (int)c->m_nSavedSliderID, c->m_bSavedSliderVisibility, c->m_bIsRecentSliderHorz, (int)c->m_dwRecentSliderStyle, c->m_rectRecentSlider.IsRectNull() ? "" : (" rcS " + R(c->m_rectRecentSlider)).c_str(), c->m_rectSavedSliderRect.IsRectNull() ? "" : (" rcSS " + R(c->m_rectSavedSliderRect)).c_str());
    printf(" ids"); for (POSITION q = c->m_lstSavedSiblingBarIDsLeft.GetHeadPosition(); q;) printf(" %u", c->m_lstSavedSiblingBarIDsLeft.GetNext(q));
    printf("|"); for (POSITION q = c->m_lstSavedSiblingBarIDsRight.GetHeadPosition(); q;) printf(" %u", c->m_lstSavedSiblingBarIDsRight.GetNext(q)); printf("\n");
    auto pane = [&](const char* t, CDockablePane* b) { if (b) printf("%*s%s %s %s style %d pct %d min %d,%d\n", d * 2 + 2, "", t, N(b), R(WR(b)).c_str(), b->m_hWnd ? (b->GetStyle() & WS_VISIBLE) != 0 : -1, ((Pane*)b)->m_nLastPercent, (int)((Pane*)b)->mn.cx, (int)((Pane*)b)->mn.cy); };
    pane("L", c->m_pBarLeftTop); pane("R", c->m_pBarRightBottom);
    if (c->m_pSlider) printf("%*sS %s %s horz %d style %d\n", d * 2 + 2, "", N(c->m_pSlider), R(WR(c->m_pSlider)).c_str(), c->m_pSlider->IsHorizontal() != 0, c->m_pSlider->m_hWnd ? (c->m_pSlider->GetStyle() & WS_VISIBLE) != 0 : -1);
    if (c->m_pLeftContainer) Tree(c->m_pLeftContainer, d + 1, "LC"); if (c->m_pRightContainer) Tree(c->m_pRightContainer, d + 1, "RC");
    g_log = l;
}
struct Frame : CFrameWndEx { DECLARE_DYNCREATE(Frame) public: };
IMPLEMENT_DYNCREATE(Frame, CFrameWndEx)
struct App : CWinAppEx {
    BOOL InitInstance() override {
        CWinAppEx::InitInstance(); InitContextMenuManager(); InitKeyboardManager(); InitTooltipManager(); SetRegistryKey(L"OpenMfcProbe");
        g_frame = new Frame; g_frame->Create(NULL, L"frame", WS_POPUP | WS_CLIPCHILDREN, CRect(50, 50, 950, 750)); m_pMainWnd = g_frame;
        g_frame->EnableDocking(CBRS_ALIGN_ANY); g_frame->ShowWindow(SW_SHOWNA); g_frame->UpdateWindow();
        g_org = CPoint(0, 0); g_frame->ClientToScreen(&g_org);
        return TRUE; }
    void Main();
};
inline App theApp;
inline Pane* MakePane(const char* name, UINT id, CRect rc, bool visible = true) {
    Pane* p = new Pane; g_names[p] = name; CStringW w(name);
    if (!p->Create(w, g_frame, rc, TRUE, id, (visible ? WS_VISIBLE : 0) | WS_CHILD | WS_CLIPSIBLINGS | WS_CLIPCHILDREN | CBRS_LEFT | CBRS_FLOAT_MULTI)) printf("create failed\n");
    ::SetWindowPos(p->m_hWnd, 0, rc.left, rc.top, rc.Width(), rc.Height(), SWP_NOZORDER | SWP_NOACTIVATE);
    return p; }
inline Div* MakeDiv(const char* name, UINT id, CRect rc, DWORD style, bool visible = true) {
    Div* p = new Div; g_names[p] = name;
    if (!p->CreateEx(0, (visible ? WS_VISIBLE : 0) | WS_CHILD | style, rc, g_frame, id, NULL)) printf("create div failed\n");
    ::SetWindowPos(p->m_hWnd, 0, rc.left, rc.top, rc.Width(), rc.Height(), SWP_NOZORDER | SWP_NOACTIVATE);
    return p; }
inline Cont* MakeCont(const char* name, CPaneContainerManager* m, CDockablePane* a, CDockablePane* b, CPaneDivider* d) { Cont* c = new Cont(m, a, b, d); g_names[c] = name; return c; }
int wmain() {
    setvbuf(stdout, nullptr, _IONBF, 0);
    if (!AfxWinInit(::GetModuleHandle(NULL), NULL, ::GetCommandLine(), 0)) return 1;
    AfxOleInit(); theApp.InitInstance(); theApp.Main(); ::TerminateProcess(::GetCurrentProcess(), 0);
}
template <class F> void Call(F&& f) { f(); }
template <class F> __declspec(noinline) void Try(const char* n, F&& f) { printf("[%s]\n", n); int i = g_ind; DWORD c = 0; __try { Call(f); } __except (c = GetExceptionCode(), 1) { printf(c == 0xE06D7363 ? "THROW\n" : "CRASH\n"); g_ind = i; } }
#define TRY(...) Try(#__VA_ARGS__, [&] { __VA_ARGS__; })
struct Set { Mgr* m; Div* s; Pane *a, *b, *e, *f; Div *s1, *s2, *s3; };
inline Mgr* MakeMgr(const char* n) { Mgr* m = new Mgr; g_names[m] = n; m->Create(g_frame, 0, RUNTIME_CLASS(Cont)); return m; }
#define SETUP g_names[g_frame] = "FRAME"; Mgr& m = *MakeMgr("M"); Mgr& m2 = *MakeMgr("M2"); \
    Pane* a = MakePane("A", 101, CRect(10, 10, 110, 210)); Pane* b = MakePane("B", 102, CRect(114, 10, 314, 210)); Pane* e = MakePane("E", 103, CRect(320, 10, 420, 100)); Pane* f = MakePane("F", 104, CRect(320, 104, 420, 210)); \
    Div* s = MakeDiv("S", 201, CRect(110, 10, 114, 210), CPaneDivider::SS_VERT); Div* s2 = MakeDiv("S2", 202, CRect(320, 100, 420, 104), CPaneDivider::SS_HORZ); Div* s3 = MakeDiv("S3", 203, CRect(314, 10, 320, 210), CPaneDivider::SS_VERT); \
    auto Place = [&] { auto P = [](CWnd* w, CRect r) { if (::IsWindow(w->m_hWnd)) ::SetWindowPos(w->m_hWnd, 0, r.left, r.top, r.Width(), r.Height(), SWP_NOZORDER | SWP_NOACTIVATE | SWP_SHOWWINDOW); }; bool l = g_log; g_log = false; \
        P(a, CRect(10, 10, 110, 210)); P(b, CRect(114, 10, 314, 210)); P(e, CRect(320, 10, 420, 100)); P(f, CRect(320, 104, 420, 210)); P(s, CRect(110, 10, 114, 210)); P(s2, CRect(320, 100, 420, 104)); P(s3, CRect(314, 10, 320, 210)); g_log = l; }; \
    auto Full = [&](Cont*& l, Cont*& r) { Place(); l = MakeCont("LC", &m, a, b, s); r = MakeCont("RC", &m, e, f, s2); Cont* x = MakeCont("ROOT", &m, 0, 0, s3); x->SetPaneContainer(l, TRUE); x->SetPaneContainer(r, FALSE); return x; }; \
    Cont *l = 0, *r = 0, *x = 0; g_log = true;
struct RecI : CRecentDockSiteInfo { using CRecentDockSiteInfo::m_recentMiniFrameInfo; using CRecentDockSiteInfo::m_recentSliderInfo; };
struct RecQ : CRecentPaneContainerInfo { using CRecentPaneContainerInfo::m_rectDockedRect; using CRecentPaneContainerInfo::m_nRecentPercent; using CRecentPaneContainerInfo::m_bIsRecentLeftBar; using CRecentPaneContainerInfo::m_pRecentBarContainer; using CRecentPaneContainerInfo::m_pRecentContainerOfTabWnd; using CRecentPaneContainerInfo::m_lstRecentListOfBars; };
inline void Rec(Pane* p) { RecI& i = (RecI&)p->m_recentDockInfo; RecQ* q = (RecQ*)&i.m_recentSliderInfo; for (int k = 0; k < 2; ++k, q = (RecQ*)&i.m_recentMiniFrameInfo) printf("%s recent%d %s pct %d left %d cont %s tab %s list %d\n", N(p), k, R(q->m_rectDockedRect).c_str(), q->m_nRecentPercent, q->m_bIsRecentLeftBar, N(q->m_pRecentBarContainer), N(q->m_pRecentContainerOfTabWnd), (int)q->m_lstRecentListOfBars.GetCount()); }
