#pragma once
#define _CRT_SECURE_NO_WARNINGS
#define _AFX_ALL_WARNINGS
#include <afxwin.h>
#include <afxext.h>
#include <afxcontrolbars.h>
#include <afxpriv.h>
#include <cstdio>
#include <string>
#include <vector>
#include <map>
#define P(...) printf(__VA_ARGS__)
extern std::map<const CObject*, std::string> g_names;
inline std::map<const CObject*, std::string> g_names;
inline int g_log = 0;
inline CWnd* g_site = nullptr;
inline const char* N(const CObject* p) { if (!p) return "-"; auto i = g_names.find(p); return i == g_names.end() ? "?" : i->second.c_str(); }
inline std::string R(const CRect& r) { char b[80]; sprintf(b, "(%d,%d,%d,%d)", r.left, r.top, r.right, r.bottom); return b; }
inline std::string WR(const CWnd* w) {
    if (!w || !::IsWindow(w->m_hWnd)) return "nowin"; CRect r; ::GetWindowRect(w->m_hWnd, r);
    if (HWND p = ::GetAncestor(w->m_hWnd, GA_PARENT)) if (p != ::GetDesktopWindow()) ::MapWindowPoints(nullptr, p, (POINT*)&r, 2);
    return R(r) + ((::GetWindowLong(w->m_hWnd, GWL_STYLE) & WS_VISIBLE) ? "" : "h");
}
struct Pane : CDockablePane {
    DECLARE_DYNCREATE(Pane)
public:
    CSize min{0,0}; bool useMin = false;
    void GetMinSize(CSize& s) const override { if (g_log > 2) P("   [%s.GetMinSize]\n", N(this)); if (useMin) s = min; else CDockablePane::GetMinSize(s); }
    void OnAfterChangeParent(CWnd* w) override { if (g_log) P("   [%s.OnAfterChangeParent]\n", N(this)); CDockablePane::OnAfterChangeParent(w); }
    void OnBeforeChangeParent(CWnd* w, BOOL b) override { if (g_log) P("   [%s.OnBeforeChangeParent %s %d]\n", N(this), N(w), b); CDockablePane::OnBeforeChangeParent(w, b); }
    HDWP MoveWindow(const CRect& r, BOOL b, HDWP h) override { if (g_log) P("   [%s.MoveWindow %s %d %d]\n", N(this), R(r).c_str(), b, h != 0); return CDockablePane::MoveWindow(r, b, h); }
    HDWP SetWindowPos(const CWnd* w, int x, int y, int cx, int cy, UINT f, HDWP h) override { if (g_log) P("   [%s.SetWindowPos %d %d %d %d %x %d]\n", N(this), x, y, cx, cy, f, h != 0); return CDockablePane::SetWindowPos(w, x, y, cx, cy, f, h); }
    void ShowPane(BOOL a, BOOL b, BOOL c) override { if (g_log) P("   [%s.ShowPane %d %d %d]\n", N(this), a, b, c); CDockablePane::ShowPane(a, b, c); }
    void EnableGripper(BOOL b) override { if (g_log) P("   [%s.EnableGripper %d]\n", N(this), b); CDockablePane::EnableGripper(b); }
    void StoreRecentDockSiteInfo() override { if (g_log) P("   [%s.StoreRecentDockSiteInfo]\n", N(this)); CDockablePane::StoreRecentDockSiteInfo(); }
    void AdjustPaneToPaneContainer(CPaneDivider* s) override { if (g_log) P("   [%s.AdjustPaneToPaneContainer %s]\n", N(this), N(s)); CDockablePane::AdjustPaneToPaneContainer(s); }
    BOOL canFloat = 9, dyn = 9, att = 9; int hit = 99;
#define PL(...) if (g_log > 3) { P("   [%s.", N(this)); P(__VA_ARGS__); P("]\n"); }
    BOOL CanFloat() const override { PL("CanFloat"); return canFloat != 9 ? canFloat : CDockablePane::CanFloat(); }
    BOOL DoesAllowDynInsertBefore() const override { PL("DoesAllowDyn"); return dyn != 9 ? dyn : CDockablePane::DoesAllowDynInsertBefore(); }
    BOOL CanBeAttached() const override { PL("CanBeAttached"); return att != 9 ? att : CDockablePane::CanBeAttached(); }
    BOOL IsVisible() const override { PL("IsVisible"); return CDockablePane::IsVisible(); }
    BOOL IsResizable() const override { PL("IsResizable"); return CDockablePane::IsResizable(); }
    BOOL IsDocked() const override { PL("IsDocked"); return CDockablePane::IsDocked(); }
    BOOL IsTabbed() const override { PL("IsTabbed"); return CDockablePane::IsTabbed(); }
    BOOL IsFloating() const override { PL("IsFloating"); return CDockablePane::IsFloating(); }
    int GetCaptionHeight() const override { PL("GetCaptionHeight"); return CDockablePane::GetCaptionHeight(); }
    int HitTest(CPoint p, BOOL b) override { PL("HitTest %d", b); return hit != 99 ? hit : CDockablePane::HitTest(p, b); }
    int GetResizeStep() const override { PL("GetResizeStep"); return CDockablePane::GetResizeStep(); }
    void GetTabArea(CRect& a, CRect& b) const override { PL("GetTabArea"); CDockablePane::GetTabArea(a, b); }
    BOOL CanAcceptPane(const CBasePane* p) const override { PL("CanAcceptPane"); return CDockablePane::CanAcceptPane(p); }
    CDockablePane* AttachToTabWnd(CDockablePane* t, AFX_DOCK_METHOD m, BOOL act, CDockablePane** pp) override { if (g_log) P("   [%s.AttachToTabWnd %s %d %d %d %s]\n", N(this), N(t), m, act, pp != 0, pp ? N(*pp) : ""); auto r = CDockablePane::AttachToTabWnd(t, m, act, pp); if (g_log) P("   [-> %s %s]\n", N(r), pp ? N(*pp) : ""); return r; }
    using CDockablePane::m_bIsResizing;
    using CBasePane::m_rectBar;
    BOOL HasGripper() const { return m_bHasGripper; }
    CPaneDivider* Def() const { return GetDefaultPaneDivider(); }
    int Percent() const { return m_nLastPercent; }
    using CDockablePane::m_recentDockInfo;
};
inline IMPLEMENT_DYNCREATE(Pane, CDockablePane)
struct Div : CPaneDivider {
    DECLARE_DYNCREATE(Div)
public:
    Div() {}
    Div(BOOL d, CWnd* p) : CPaneDivider(d, p) {}
    void NotifyAboutRelease() override { if (g_log > 1) P("   [%s.NotifyAboutRelease]\n", N(this)); CPaneDivider::NotifyAboutRelease(); }
    BOOL CreateEx(DWORD x, DWORD s, const RECT& r, CWnd* p, UINT id, CCreateContext* c) override { if (g_log > 1) P("   [%s.CreateEx %x %x %s %s %d]\n", N(this), x, s, R(r).c_str(), N(p), id); return CPaneDivider::CreateEx(x, s, r, p, id, c); }
    BOOL Create(DWORD s, const RECT& r, CWnd* p, UINT id, CCreateContext* c = nullptr) override { if (g_log > 1) P("   [%s.Create %x %s %s %d]\n", N(this), s, R(r).c_str(), N(p), id); return CPaneDivider::Create(s, r, p, id, c); }
    BOOL CheckVisibility() override { if (g_log > 1) P("   [%s.CheckVisibility]\n", N(this)); return CPaneDivider::CheckVisibility(); }
    HDWP MoveWindow(const CRect& r, BOOL b, HDWP h) override { if (g_log > 1) P("   [%s.MoveWindow %s %d %d]\n", N(this), R(r).c_str(), b, h != 0); return CPaneDivider::MoveWindow(r, b, h); }
    HDWP SetWindowPos(const CWnd* w, int x, int y, int cx, int cy, UINT f, HDWP h) override { if (g_log > 1) P("   [%s.SetWindowPos %d %d %d %d %x %d]\n", N(this), x, y, cx, cy, f, h != 0); return CPaneDivider::SetWindowPos(w, x, y, cx, cy, f, h); }
    BOOL DestroyWindow() override { if (g_log > 1) P("   [%s.DestroyWindow]\n", N(this)); return CPaneDivider::DestroyWindow(); }
    ~Div() { if (g_log > 1) P("   [%s.dtor]\n", N(this)); }
    using CPaneDivider::m_pContainerManager; using CPaneDivider::m_nID; using CPaneDivider::m_dwDividerStyle; using CPaneDivider::m_nWidth;
};
inline IMPLEMENT_DYNCREATE(Div, CPaneDivider)
struct Cont : CPaneContainer {
    using CPaneContainer::m_pBarLeftTop; using CPaneContainer::m_pBarRightBottom; using CPaneContainer::m_pSlider;
    using CPaneContainer::m_pLeftContainer; using CPaneContainer::m_pRightContainer; using CPaneContainer::m_pParentContainer;
    using CPaneContainer::m_pContainerManager; using CPaneContainer::m_nRecentPercent; using CPaneContainer::m_dwRefCount; using CPaneContainer::m_bDisposed;
    using CPaneContainer::m_nSavedLeftBarID; using CPaneContainer::m_nSavedRightBarID; using CPaneContainer::m_nSavedSliderID;
    using CPaneContainer::m_bIsRecentSliderHorz; using CPaneContainer::m_bSavedSliderVisibility; using CPaneContainer::m_dwRecentSliderStyle;
    using CPaneContainer::m_rectRecentSlider; using CPaneContainer::m_rectSavedSliderRect; using CPaneContainer::m_lstSavedSiblingBarIDsLeft; using CPaneContainer::m_lstSavedSiblingBarIDsRight;
    using CPaneContainer::CleanUp; using CPaneContainer::SaveTabbedPane; using CPaneContainer::LoadTabbedPane; using CPaneContainer::SetPaneContainerManager; using CPaneContainer::FreeReleasedPaneContainer;
};
struct Man : CPaneContainerManager {
    DECLARE_DYNCREATE(Man)
public:
    using CPaneContainerManager::m_lstControlBars; using CPaneContainerManager::m_lstSliders; using CPaneContainerManager::m_pRootContainer;
    using CPaneContainerManager::m_pContainerRTC; using CPaneContainerManager::m_pDefaultSlider; using CPaneContainerManager::m_bDestroyRootContainer; using CPaneContainerManager::m_pDockSite;
    using CPaneContainerManager::CreatePaneDivider; using CPaneContainerManager::FindPane; using CPaneContainerManager::AddPaneAndPaneDivider; using CPaneContainerManager::AddPaneAndPaneContainer;
};
inline IMPLEMENT_DYNCREATE(Man, CPaneContainerManager)
inline std::string Ids(CList<UINT, UINT>& l) { std::string s; for (POSITION p = l.GetHeadPosition(); p;) { char b[20]; sprintf(b, "%d,", l.GetNext(p)); s += b; } return s; }
inline void Leaf(CDockablePane* p, int d) {
    P("%*s%s %s", d * 2, "", N(p), WR(p).c_str());
    if (auto t = DYNAMIC_DOWNCAST(CTabbedPane, p)) { P(" tabs:"); for (int i = 0; i < t->GetTabsNum(); i++) P(" %s", N(t->GetUnderlyingWindow()->GetTabWnd(i))); }
    P("\n");
}
inline void Node(CPaneContainer* c0, int d, int extra = 0) {
    Cont* c = (Cont*)c0; if (!c) return;
    P("%*s[%s ref=%d pct=%d disp=%d mgr=%d par=%d", d * 2, "", c->m_pSlider ? (((Div*)c->m_pSlider)->m_dwDividerStyle & 1 ? "horz" : "vert") : "-", (int)c->m_dwRefCount, c->m_nRecentPercent, c->m_bDisposed, c->m_pContainerManager != 0, c->m_pParentContainer != 0);
    if (c->m_pSlider) P(" s=%s id=%d", WR(c->m_pSlider).c_str(), (int)((Div*)c->m_pSlider)->m_nID);
    if (extra) P(" rs%d,%x,%s", c->m_bIsRecentSliderHorz, c->m_dwRecentSliderStyle, R(c->m_rectRecentSlider).c_str());
    if (extra) P(" sv%d,%d,%d,%d %s [%s][%s]", c->m_nSavedLeftBarID, c->m_nSavedRightBarID, c->m_nSavedSliderID, c->m_bSavedSliderVisibility, R(c->m_rectSavedSliderRect).c_str(), Ids(c->m_lstSavedSiblingBarIDsLeft).c_str(), Ids(c->m_lstSavedSiblingBarIDsRight).c_str());
    P("\n");
    if (c->m_pBarLeftTop) { P("%*sL ", d * 2, ""); Leaf(c->m_pBarLeftTop, 0); }
    if (c->m_pLeftContainer) { P("%*sL{\n", d * 2, ""); Node(c->m_pLeftContainer, d + 1, extra); }
    if (c->m_pBarRightBottom) { P("%*sR ", d * 2, ""); Leaf(c->m_pBarRightBottom, 0); }
    if (c->m_pRightContainer) { P("%*sR{\n", d * 2, ""); Node(c->m_pRightContainer, d + 1, extra); }
}
inline void Tree(const char* t, CPaneContainerManager* m0, int extra = 0) {
    Man* m = (Man*)m0; P("-- %s: destroyRoot=%d list:", t, m->m_bDestroyRootContainer);
    for (POSITION p = m->m_lstControlBars.GetHeadPosition(); p;) P(" %s", N(m->m_lstControlBars.GetNext(p)));
    P(" | sliders %d:", (int)m->m_lstSliders.GetCount());
    for (POSITION p = m->m_lstSliders.GetHeadPosition(); p;) { auto s = (Div*)m->m_lstSliders.GetNext(p); P(" %s/%d", WR(s).c_str(), (int)s->m_nID); }
    P("\n"); Node(m->m_pRootContainer, 1, extra);
}
struct Frame : CFrameWndEx {
    Frame(int w = 900, int h = 700) { CFrameWndEx::Create(nullptr, L"probe", WS_OVERLAPPEDWINDOW, CRect(0, 0, w, h)); g_names[this] = "frame"; }
    void PostNcDestroy() override {}
};
inline Pane* Mk(const char* name, CWnd* parent, int id, CRect r, DWORD style = 0, BOOL grip = TRUE) {
    auto p = new Pane; g_names[p] = name; CString s(name);
    if (!p->Create(s, parent, r, grip, id, WS_CHILD | WS_VISIBLE | WS_CLIPSIBLINGS | WS_CLIPCHILDREN | CBRS_LEFT | CBRS_FLOAT_MULTI | style)) P("create %s failed\n", name);
    return p;
}
struct App : CWinAppEx { BOOL InitInstance() override { return TRUE; } using CWinApp::SetRegistryKey; };
inline App g_app;
void Run();
int wmain() {
    setvbuf(stdout, nullptr, _IONBF, 0);
    AfxWinInit(::GetModuleHandle(nullptr), nullptr, ::GetCommandLine(), 0); P("oleinit %d\n", AfxOleInit());

    g_app.SetRegistryKey(L"OpenMFCProbe"); try { Run(); } catch (CException* e) { TCHAR t[200]; e->GetErrorMessage(t, 200); P("EXC %ls\n", t); }
    P("done\n"); ::TerminateProcess(::GetCurrentProcess(), 0);
}
inline void Flush() { MSG m; while (::PeekMessage(&m, 0, 0, 0, PM_REMOVE)) { ::TranslateMessage(&m); ::DispatchMessage(&m); } }
#define TR(...) try { __VA_ARGS__; } catch (CException* e_) { P("threw %s\n", e_->GetRuntimeClass()->m_lpszClassName); e_->Delete(); }
