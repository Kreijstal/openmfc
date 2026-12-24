#pragma once
#include "tree.h"
inline int g_depth = 0;
struct In { In() { ++g_depth; } ~In() { --g_depth; } };
#define L(...) if (g_log > 1) { P("%*s   <", g_depth * 2, ""); P(__VA_ARGS__); P(">\n"); } In in_
inline const char* MN(const CObject* m) { return N(m); }
// container named by its leaves
inline std::string CN(const CPaneContainer* c0) {
    auto c = (const Cont*)c0; if (!c) return "-"; std::string s = "{";
    if (c->m_pBarLeftTop) s += N(c->m_pBarLeftTop); else if (c->m_pLeftContainer) s += CN(c->m_pLeftContainer);
    s += "|"; if (c->m_pBarRightBottom) s += N(c->m_pBarRightBottom); else if (c->m_pRightContainer) s += CN(c->m_pRightContainer);
    return s + "}";
}
struct LC : CPaneContainer {
    DECLARE_DYNCREATE(LC)
public:
    typedef CPaneContainer B;
    LC() { if (g_log > 1) P("   <LC ctor>\n"); }
    ~LC() { if (g_log > 1) P("   <LC dtor %s>\n", CN(this).c_str()); }
    std::string I() const { return CN(this); }
#define S I().c_str()
    void GetWindowRect(CRect& r, BOOL b) const override { L("C%s.GetWindowRect %d", S, b); B::GetWindowRect(r, b); }
    void GetMinSize(CSize& z) const override { L("C%s.GetMinSize", S); B::GetMinSize(z); }
    void GetMinSizeLeft(CSize& z) const override { L("C%s.GetMinSizeLeft", S); B::GetMinSizeLeft(z); }
    void GetMinSizeRight(CSize& z) const override { L("C%s.GetMinSizeRight", S); B::GetMinSizeRight(z); }
    int GetResizeStep() const override { L("C%s.GetResizeStep", S); return B::GetResizeStep(); }
    void OnShowPane(CDockablePane* p, BOOL b) override { L("C%s.OnShowPane %s %d", S, N(p), b); B::OnShowPane(p, b); }
    void RemovePane(CDockablePane* p) override { L("C%s.RemovePane %s", S, N(p)); B::RemovePane(p); }
    void DeletePane(CDockablePane* p, BC_FIND_CRITERIA k) override { L("C%s.DeletePane %s %d", S, N(p), k); B::DeletePane(p, k); }
    void StoreRecentDockSiteInfo(CDockablePane* p) override { L("C%s.StoreRecentDockSiteInfo %s", S, N(p)); B::StoreRecentDockSiteInfo(p); }
    void Move(CPoint p) override { L("C%s.Move %d %d", S, p.x, p.y); B::Move(p); }
    int StretchPaneContainer(int o, BOOL a, BOOL b, BOOL c, HDWP& h) override { L("C%s.StretchPaneContainer %d %d %d %d", S, o, a, b, c); int r = B::StretchPaneContainer(o, a, b, c, h); return r; }
    int OnMoveInternalPaneDivider(int o, HDWP& h) override { L("C%s.OnMoveInternalPaneDivider %d", S, o); return B::OnMoveInternalPaneDivider(o, h); }
    void ResizePane(int o, CPane* p, CPaneContainer* c, BOOL a, BOOL b, HDWP& h) override { L("C%s.ResizePane %d %s %s %d %d", S, o, N(p), CN(c).c_str(), a, b); B::ResizePane(o, p, c, a, b, h); }
    int CalcAvailablePaneSpace(int o, CPane* p, CPaneContainer* c, BOOL b) override { L("C%s.CalcAvailablePaneSpace %d %s %s %d", S, o, N(p), CN(c).c_str(), b); return B::CalcAvailablePaneSpace(o, p, c, b); }
    CSize CalcAvailableSpace(CSize z, BOOL b) override { L("C%s.CalcAvailableSpace %d,%d %d", S, z.cx, z.cy, b); return B::CalcAvailableSpace(z, b); }
    void Resize(CRect r, HDWP& h, BOOL b) override { L("C%s.Resize %s h%d %d", S, R(r).c_str(), h != 0, b); B::Resize(r, h, b); }
    void ResizePartOfPaneContainer(int o, BOOL b, HDWP& h) override { L("C%s.ResizePartOfPaneContainer %d %d", S, o, b); B::ResizePartOfPaneContainer(o, b, h); }
    CPaneContainer* Copy(CPaneContainer* p) override { L("C%s.Copy %s", S, CN(p).c_str()); return B::Copy(p); }
#undef S
};
inline IMPLEMENT_DYNCREATE(LC, CPaneContainer)
struct LM : Man {
    DECLARE_DYNCREATE(LM)
public:
    typedef Man B;
#define S N(this)
    BOOL Create(CWnd* p, CPaneDivider* d, CRuntimeClass* c = nullptr) override { L("M%s.Create %s %s %s", S, N(p), N(d), c ? c->m_lpszClassName : "-"); return B::Create(p, d, c); }
    BOOL AddPaneContainerManager(CPaneContainerManager& m, BOOL o) override { L("M%s.AddPCM %s %d", S, N(&m), o); return B::AddPaneContainerManager(m, o); }
    BOOL AddPaneContainerManager(CDockablePane* t, DWORD a, CPaneContainerManager& m, BOOL c) override { L("M%s.AddPCM %s %x %s %d", S, N(t), a, N(&m), c); return B::AddPaneContainerManager(t, a, m, c); }
    BOOL AddPaneContainerManagerToDockablePane(CDockablePane* t, CPaneContainerManager& m) override { L("M%s.AddPCMToDP %s %s", S, N(t), N(&m)); return B::AddPaneContainerManagerToDockablePane(t, m); }
    void AddPane(CDockablePane* p) override { L("M%s.AddPane %s", S, N(p)); B::AddPane(p); }
    CDockablePane* AddPaneToRecentPaneContainer(CDockablePane* p, CPaneContainer* c) override { L("M%s.AddPaneToRecent %s %s", S, N(p), CN(c).c_str()); return B::AddPaneToRecentPaneContainer(p, c); }
    BOOL InsertPane(CDockablePane* p, CDockablePane* t, DWORD a, LPCRECT r = nullptr, AFX_DOCK_METHOD m = DM_UNKNOWN) override { L("M%s.InsertPane %s %s %x %s %d", S, N(p), N(t), a, r ? R(*r).c_str() : "-", m); return B::InsertPane(p, t, a, r, m); }
    int OnPaneDividerMove(CPaneDivider* d, UINT f, int o, HDWP& h) override { L("M%s.OnPaneDividerMove %x %d", S, f, o); return B::OnPaneDividerMove(d, f, o, h); }
    void GetWindowRect(CRect& r) const override { L("M%s.GetWindowRect", S); B::GetWindowRect(r); }
    void GetAvailableSpace(CRect& r) const override { L("M%s.GetAvailableSpace", S); B::GetAvailableSpace(r); }
    BOOL RemovePaneFromPaneContainer(CDockablePane* p) override { L("M%s.RemovePaneFromPC %s", S, N(p)); return B::RemovePaneFromPaneContainer(p); }
    void ResizePaneContainers(UINT n, BOOL e, int o, HDWP& h) override { L("M%s.ResizePaneContainers %x %d %d", S, n, e, o); B::ResizePaneContainers(n, e, o, h); }
    void ResizePaneContainers(CRect r, HDWP& h) override { L("M%s.ResizePaneContainers %s h%d", S, R(r).c_str(), h != 0); B::ResizePaneContainers(r, h); }
    BOOL ReplacePane(CDockablePane* o, CDockablePane* n) override { L("M%s.ReplacePane %s %s", S, N(o), N(n)); return B::ReplacePane(o, n); }
    void GetMinMaxOffset(CPaneDivider* d, int& a, int& b, int& c) override { L("M%s.GetMinMaxOffset", S); B::GetMinMaxOffset(d, a, b, c); }
    BOOL OnShowPane(CDockablePane* p, BOOL b) override { L("M%s.OnShowPane %s %d", S, N(p), b); return B::OnShowPane(p, b); }
    BOOL IsRootPaneContainerVisible() const override { L("M%s.IsRootVisible", S); return B::IsRootPaneContainerVisible(); }
    void GetMinSize(CSize& z) override { L("M%s.GetMinSize", S); B::GetMinSize(z); }
    int GetVisiblePaneCount() const override { L("M%s.GetVisiblePaneCount", S); return B::GetVisiblePaneCount(); }
    void EnableGrippers(BOOL b) override { L("M%s.EnableGrippers %d", S, b); B::EnableGrippers(b); }
    void HideAll() override { L("M%s.HideAll", S); B::HideAll(); }
    BOOL DoesContainFloatingPane() override { L("M%s.DoesContainFloatingPane", S); return B::DoesContainFloatingPane(); }
    BOOL DoesAllowDynInsertBefore() const override { L("M%s.DoesAllowDyn", S); return B::DoesAllowDynInsertBefore(); }
    CDockablePane* PaneFromPoint(CPoint p, int s, BOOL e, BOOL& t, BOOL& c) override { L("M%s.PaneFromPoint %d %d", S, s, e); return B::PaneFromPoint(p, s, e, t, c); }
    BOOL CheckForMiniFrameAndCaption(CPoint p, CDockablePane** pp) override { L("M%s.CheckForMini", S); return B::CheckForMiniFrameAndCaption(p, pp); }
    CBasePane* GetFirstPane() const override { L("M%s.GetFirstPane", S); return B::GetFirstPane(); }
    CWnd* GetFirstVisiblePane() const override { L("M%s.GetFirstVisiblePane", S); return B::GetFirstVisiblePane(); }
    BOOL CanBeAttached() const override { L("M%s.CanBeAttached", S); return B::CanBeAttached(); }
    void SetResizeMode(BOOL b) override { L("M%s.SetResizeMode %d", S, b); B::SetResizeMode(b); }
    void RemovePaneDivider(CPaneDivider* d) override { L("M%s.RemovePaneDivider", S); B::RemovePaneDivider(d); }
    void StoreRecentDockSiteInfo(CDockablePane* p) override { L("M%s.StoreRecentDockSiteInfo %s", S, N(p)); B::StoreRecentDockSiteInfo(p); }
    CPaneContainer* FindPaneContainer(CDockablePane* p, BOOL& b) override { L("M%s.FindPaneContainer %s", S, N(p)); return B::FindPaneContainer(p, b); }
#undef S
};
inline IMPLEMENT_DYNCREATE(LM, Man)
struct Fx { LM* m; Div* def; Pane *a, *b, *c, *d, *e; };
#ifndef LOGL
#define LOGL 3
#endif
inline Frame* F;
inline Fx New(const char* t, bool withDef = false, CWnd* site = nullptr, const char* mn = "m") {
    static int n = 0; n++; int l = g_log; g_log = 0; P("######## %s\n", t);
    Fx x; x.def = 0; x.m = new LM; g_names[x.m] = mn;
    if (withDef) { x.def = new Div(TRUE, site ? site : F); g_names[x.def] = "def"; x.def->Create(WS_CHILD | WS_VISIBLE | 2, CRect(400, 0, 404, 300), site ? site : F, 900 + n); }
    x.m->Create(site ? site : F, x.def, RUNTIME_CLASS(LC));
    x.a = Mk(*mn == 'm' ? "a" : "aa", site ? site : F, 101 + 10 * n, CRect(0, 0, 200, 300)); x.b = Mk(*mn == 'm' ? "b" : "bb", site ? site : F, 102 + 10 * n, CRect(10, 20, 160, 220)); x.c = Mk(*mn == 'm' ? "c" : "cc", site ? site : F, 103 + 10 * n, CRect(0, 0, 100, 100)); x.d = Mk(*mn == 'm' ? "d" : "dd", site ? site : F, 104 + 10 * n, CRect(0, 0, 80, 90)); x.e = Mk(*mn == 'm' ? "e" : "ee", site ? site : F, 105 + 10 * n, CRect(0, 0, 80, 90));
    g_log = LOGL; return x;
}
inline void Defs(Fx& x) { if (x.def) P("defs %s %s %s %s\n", N(x.a->Def()), N(x.b->Def()), N(x.c->Def()), N(x.d->Def())); }
