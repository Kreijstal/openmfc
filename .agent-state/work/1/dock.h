#pragma once
#include <afxwin.h>
#include <afxcontrolbars.h>
#include <afxdocksite.h>
#include <afxdockingpanesrow.h>
#include <afxdockingmanager.h>
#include <cstdio>
#include <cstdarg>
#include <string>
#include <vector>
#include <map>
#pragma warning(disable:4996)
inline bool g_log = false; inline int g_depth = 0; inline CWnd* g_frame = nullptr;
inline void L(const char* f, ...) { if (!g_log) return; printf("%*s", 2 + g_depth * 2, ""); va_list a; va_start(a, f); vprintf(f, a); va_end(a); puts(""); }
struct In { In() { ++g_depth; } ~In() { --g_depth; } };
inline const char* R(const RECT* r) { static char b[8][64]; static int i; char* p = b[i++ & 7]; if (!r) return "null"; sprintf(p, "(%ld,%ld,%ld,%ld)", r->left, r->top, r->right, r->bottom); return p; }
inline const char* R(const RECT& r) { return R(&r); }
inline std::map<const void*, std::string> g_names;
inline const char* Nm(const void* p) { if (!p) return "0"; auto i = g_names.find(p); return i == g_names.end() ? "?" : i->second.c_str(); }
inline const char* Wn(const CWnd* p) { if (!p) return "0"; if (p == &CWnd::wndTop) return "top"; if (p == &CWnd::wndBottom) return "bottom"; return Nm(p); }

struct RowX : CDockingPanesRow {
    using CDockingPanesRow::m_nRowHeight; using CDockingPanesRow::m_nRowSavedHeight; using CDockingPanesRow::m_nMinHeight; using CDockingPanesRow::m_nRowOffset;
    using CDockingPanesRow::m_nExtraSpace; using CDockingPanesRow::m_nExtraAlignment; using CDockingPanesRow::m_lstControlBars; using CDockingPanesRow::m_dwRowAlignment;
    using CDockingPanesRow::m_pParentDockBar; using CDockingPanesRow::m_bVisible;
    using CDockingPanesRow::CheckPanes; using CDockingPanesRow::FindFirstVisiblePane; using CDockingPanesRow::AdjustPaneToRowArea; using CDockingPanesRow::CalcLastPaneOffset;
    using CDockingPanesRow::BeginTrans; using CDockingPanesRow::CommitTrans; using CDockingPanesRow::GetAvailableLengthRect; using CDockingPanesRow::StretchPaneRect;
    using CDockingPanesRow::ArrangePanesRect; using CDockingPanesRow::ResolveIntersectionRect; using CDockingPanesRow::GetOutOfBoundsOffsetRect; using CDockingPanesRow::ShiftPanesRect; using CDockingPanesRow::MovePaneRect;
    using CDockingPanesRow::OnInsertPane;
};
struct SiteX : CDockSite {
    using CDockSite::RowFromPoint; using CDockSite::RowFromPane; using CDockSite::FindNextVisibleRow; using CDockSite::ResizeDockSiteByOffset; using CDockSite::FindRowByRect;
    using CDockSite::m_lstControlBars; using CDockSite::m_lstDockBarRows; using CDockSite::m_nDockBarID; using CDockSite::CalcWindowRect;
    using CBasePane::m_dwStyle; using CBasePane::m_dwControlBarStyle; using CBasePane::m_bVisible; using CBasePane::m_rectBar; using CBasePane::m_pDockSite;
};
struct PaneX : CPane { using CPane::m_rectVirtual; using CPane::m_rectDragImmediate; using CPane::m_bDragMode; using CBasePane::m_pParentDockBar; using CBasePane::m_pDockBarRow; using CBasePane::m_bVisible; using CBasePane::m_pDockSite; using CPane::m_bExclusiveRow; };
inline RowX* X(CDockingPanesRow* r) { return static_cast<RowX*>(r); }
inline SiteX* X(CDockSite* s) { return static_cast<SiteX*>(s); }
inline PaneX* X(CPane* p) { return static_cast<PaneX*>(p); }

struct Row : RowX {};
struct LogRow : CDockingPanesRow {
    int m_no; static int& No() { static int n = 0; return n; }
    LogRow(CDockSite* s, int o, int h) : CDockingPanesRow(s, o, h), m_no(++No()) { char b[16]; sprintf(b, "r%d", m_no); g_names[this] = b; L("%s row(%s,%d,%d)", Nm(this), Nm(s), o, h); }
    ~LogRow() { L("%s ~row", Nm(this)); g_names.erase(this); }
    BOOL Create() override { L("%s Create", Nm(this)); return CDockingPanesRow::Create(); }
    void GetAvailableSpace(CRect& r) override { L("%s GetAvailableSpace", Nm(this)); In i; CDockingPanesRow::GetAvailableSpace(r); L("-> %s", R(r)); }
    int GetVisibleCount() override { int r; { In i; r = CDockingPanesRow::GetVisibleCount(); } L("%s GetVisibleCount %d", Nm(this), r); return r; }
    CSize CalcFixedLayout(BOOL a, BOOL b) override { L("%s CalcFixedLayout %d %d", Nm(this), a, b); In i; CSize s = CDockingPanesRow::CalcFixedLayout(a, b); L("-> %d %d", s.cx, s.cy); return s; }
    void AddPane(CPane* p, AFX_DOCK_METHOD m, LPCRECT r, BOOL l) override { L("%s AddPane %s %d %s %d", Nm(this), Nm(p), m, R(r), l); In i; CDockingPanesRow::AddPane(p, m, r, l); }
    void AddPaneFromRow(CPane* p, AFX_DOCK_METHOD m) override { L("%s AddPaneFromRow %s %d", Nm(this), Nm(p), m); In i; CDockingPanesRow::AddPaneFromRow(p, m); }
    void RemovePane(CPane* p) override { L("%s RemovePane %s", Nm(this), Nm(p)); In i; CDockingPanesRow::RemovePane(p); }
    void ArrangePanes(int a, int b) override { L("%s ArrangePanes %d %d", Nm(this), a, b); In i; CDockingPanesRow::ArrangePanes(a, b); }
    int ResizeByPaneDivider(int o) override { L("%s ResizeByPaneDivider %d", Nm(this), o); return CDockingPanesRow::ResizeByPaneDivider(o); }
    int Resize(int o) override { L("%s Resize %d", Nm(this), o); In i; int r = CDockingPanesRow::Resize(o); L("-> %d", r); return r; }
    void Move(int o) override { L("%s Move %d", Nm(this), o); In i; CDockingPanesRow::Move(o); }
    void ArrangePanes(CPane* p) override { L("%s ArrangePanes %s", Nm(this), Nm(p)); In i; CDockingPanesRow::ArrangePanes(p); }
    void RepositionPanes(CRect& r, UINT s, BOOL e, int o) override { L("%s RepositionPanes %s %d %d %d", Nm(this), R(r), (int)s, e, o); In i; CDockingPanesRow::RepositionPanes(r, s, e, o); L("-> %s", R(r)); }
    BOOL IsEmpty() const override { L("%s IsEmpty", Nm(this)); return CDockingPanesRow::IsEmpty(); }
    void UpdateVisibleState(BOOL d) override { L("%s UpdateVisibleState %d", Nm(this), d); In i; CDockingPanesRow::UpdateVisibleState(d); }
    void ShowDockSiteRow(BOOL s, BOOL d) override { L("%s ShowDockSiteRow %d %d", Nm(this), s, d); In i; CDockingPanesRow::ShowDockSiteRow(s, d); }
    BOOL ReplacePane(CPane* a, CPane* b) override { L("%s ReplacePane %s %s", Nm(this), Nm(a), Nm(b)); In i; BOOL r = CDockingPanesRow::ReplacePane(a, b); L("-> %d", r); return r; }
    BOOL ShowPane(CPane* p, BOOL s, BOOL d) override { L("%s ShowPane %s %d %d", Nm(this), Nm(p), s, d); In i; BOOL r = CDockingPanesRow::ShowPane(p, s, d); L("-> %d", r); return r; }
    void OnResizePane(CBasePane* p) override { L("%s OnResizePane %s", Nm(this), Nm(p)); In i; CDockingPanesRow::OnResizePane(p); }
    BOOL IsVisible() const override { L("%s IsVisible", Nm(this)); return CDockingPanesRow::IsVisible(); }
    int GetAvailableLength(BOOL v) const override { L("%s GetAvailableLength %d", Nm(this), v); In i; int r = CDockingPanesRow::GetAvailableLength(v); L("-> %d", r); return r; }
    BOOL IsExclusiveRow() const override { L("%s IsExclusiveRow", Nm(this)); In i; BOOL r = CDockingPanesRow::IsExclusiveRow(); L("-> %d", r); return r; }
    void OnInsertPane(CPane* p) override { L("%s OnInsertPane %s", Nm(this), Nm(p)); In i; CDockingPanesRow::OnInsertPane(p); }
};

inline int g_exp = 0;
struct Bar : CPane {
    int m_cx = 100, m_cy = 24, m_expand = 0; bool m_resizable = false; bool m_msgs = false; bool m_quiet = false;
    BOOL Make(CWnd* parent, int id, int cx, int cy, DWORD style = WS_CHILD | WS_VISIBLE | CBRS_TOP, DWORD bar = AFX_DEFAULT_PANE_STYLE) {
        m_cx = cx; m_cy = cy; char b[16]; sprintf(b, "b%d", id); g_names[this] = b; m_quiet = true;
        BOOL r = CPane::Create(AfxRegisterWndClass(0), style, CRect(0, 0, cx, cy), parent, id, bar); m_quiet = false; EnableDocking(CBRS_ALIGN_ANY); return r; }
    int Id() const { return m_nID; }
#define BL if (!m_quiet) L
    CSize CalcFixedLayout(BOOL s, BOOL h) override { CSize r = h ? CSize(m_cx, m_cy) : CSize(m_cy, m_cx); BL("%s CalcFixedLayout %d %d", Nm(this), s, h); return r; }
    HDWP SetWindowPos(const CWnd* a, int x, int y, int cx, int cy, UINT f, HDWP h) override { BL("%s SetWindowPos %s %d %d %d %d %x %d", Nm(this), Wn(a), x, y, cx, cy, f, h != 0); In i; return CPane::SetWindowPos(a, x, y, cx, cy, f, h); }
    HDWP MoveWindow(const CRect& r, BOOL p, HDWP h) override { BL("%s MoveWindow %s %d %d", Nm(this), R(r), p, h != 0); In i; return CPane::MoveWindow(r, p, h); }
    CSize MovePane(CRect r, BOOL f, HDWP& h) override { BL("%s MovePane %s %d %d", Nm(this), R(r), f, h != 0); In i; CSize s = CPane::MovePane(r, f, h); L("-> %d %d", s.cx, s.cy); return s; }
    int StretchPaneDeferWndPos(int n, HDWP& h) override { BL("%s Stretch %d %d", Nm(this), n, h != 0); In i; int r = CPane::StretchPaneDeferWndPos(n, h); L("-> %d", r); return r; }
    int GetAvailableExpandSize() const override { int r = CPane::GetAvailableExpandSize(); if (m_expand) r = m_expand; BL("%s GetAvailableExpandSize %d", Nm(this), r); return r; }
    int GetAvailableStretchSize() const override { int r = CPane::GetAvailableStretchSize(); BL("%s GetAvailableStretchSize %d", Nm(this), r); return r; }
    void GetMinSize(CSize& s) const override { CPane::GetMinSize(s); BL("%s GetMinSize %d %d", Nm(this), s.cx, s.cy); }
    BOOL DoesAllowSiblingBars() const override { BL("%s DoesAllowSiblingBars", Nm(this)); return CPane::DoesAllowSiblingBars(); }
    BOOL GetExclusiveRowMode() const override { BL("%s GetExclusiveRowMode", Nm(this)); return CPane::GetExclusiveRowMode(); }
    BOOL IsResizable() const override { BL("%s IsResizable", Nm(this)); return m_resizable; }
    BOOL IsVisible() const override { BL("%s IsVisible", Nm(this)); return CPane::IsVisible(); }
    BOOL IsHorizontal() const override { BL("%s IsHorizontal", Nm(this)); return CPane::IsHorizontal(); }
    BOOL IsDragMode() const override { BL("%s IsDragMode", Nm(this)); return CPane::IsDragMode(); }
    int GetResizeStep() const override { BL("%s GetResizeStep", Nm(this)); return CPane::GetResizeStep(); }
    void PrepareToDock(CDockSite* s, AFX_DOCK_METHOD m) override { BL("%s PrepareToDock %s %d", Nm(this), Nm(s), m); In i; CPane::PrepareToDock(s, m); }
    AFX_CS_STATUS IsChangeState(int o, CBasePane** t) const override { BL("%s IsChangeState %d", Nm(this), o); In i; auto r = CPane::IsChangeState(o, t); L("-> %d %s", r, t ? Nm(*t) : "-"); return r; }
    void OnBeforeChangeParent(CWnd* p, BOOL d) override { BL("%s OnBeforeChangeParent %s %d", Nm(this), Nm(p), d); In i; CPane::OnBeforeChangeParent(p, d); }
    void OnAfterChangeParent(CWnd* p) override { BL("%s OnAfterChangeParent %s", Nm(this), Nm(p)); In i; CPane::OnAfterChangeParent(p); }
    BOOL FloatPane(CRect r, AFX_DOCK_METHOD m, bool s) override { BL("%s FloatPane %s %d %d", Nm(this), R(r), m, s); In i; return CPane::FloatPane(r, m, s); }
    void OnBeforeStretch(int& n) override { BL("%s OnBeforeStretch %d", Nm(this), n); }
    void OnAfterStretch(int n) override { BL("%s OnAfterStretch %d", Nm(this), n); }
    void RecalcLayout() override { BL("%s RecalcLayout", Nm(this)); In i; CPane::RecalcLayout(); }
    void AdjustLayout() override { BL("%s AdjustLayout", Nm(this)); In i; CPane::AdjustLayout(); }
    void AdjustDockingLayout(HDWP h) override { BL("%s AdjustDockingLayout", Nm(this)); In i; CPane::AdjustDockingLayout(h); }
    void AdjustSizeImmediate(BOOL r) override { BL("%s AdjustSizeImmediate %d", Nm(this), r); In i; CPane::AdjustSizeImmediate(r); }
    void ShowPane(BOOL s, BOOL d, BOOL a) override { BL("%s ShowPane %d %d %d", Nm(this), s, d, a); In i; CPane::ShowPane(s, d, a); }
    void UndockPane(BOOL d) override { BL("%s UndockPane %d", Nm(this), d); In i; CPane::UndockPane(d); }
    void SetPaneAlignment(DWORD d) override { BL("%s SetPaneAlignment %x", Nm(this), d); CPane::SetPaneAlignment(d); }
    void SetPaneStyle(DWORD d) override { BL("%s SetPaneStyle %x", Nm(this), d); CPane::SetPaneStyle(d); }
    DWORD GetCurrentAlignment() const override { BL("%s GetCurrentAlignment", Nm(this)); return CPane::GetCurrentAlignment(); }
    BOOL CanBeDocked(CBasePane* p) const override { BL("%s CanBeDocked %s", Nm(this), Nm(p)); return CPane::CanBeDocked(p); }
    BOOL CanFloat() const override { BL("%s CanFloat", Nm(this)); return CPane::CanFloat(); }
    void SetDragMode(BOOL b) override { BL("%s SetDragMode %d", Nm(this), b); CPane::SetDragMode(b); }
    BOOL OnBeforeDock(CBasePane** p, LPCRECT r, AFX_DOCK_METHOD m) override { BL("%s OnBeforeDock %s %s %d", Nm(this), p ? Nm(*p) : "-", R(r), m); In i; return CPane::OnBeforeDock(p, r, m); }
    void OnAfterDock(CBasePane* p, LPCRECT r, AFX_DOCK_METHOD m) override { BL("%s OnAfterDock %s %s %d", Nm(this), Nm(p), R(r), m); In i; CPane::OnAfterDock(p, r, m); }
    BOOL Dock(CBasePane* p, LPCRECT r, AFX_DOCK_METHOD m) override { BL("%s Dock %s %s %d", Nm(this), Nm(p), R(r), m); In i; return CPane::Dock(p, r, m); }
    void EnterDragMode(BOOL b) override { BL("%s EnterDragMode %d", Nm(this), b); In i; CPane::EnterDragMode(b); }
    void StoreRecentDockSiteInfo() override { BL("%s StoreRecentDockSiteInfo", Nm(this)); In i; CPane::StoreRecentDockSiteInfo(); }
    LRESULT WindowProc(UINT m, WPARAM w, LPARAM l) override { if (m_msgs) { if (m == WM_WINDOWPOSCHANGING) { auto* p = (WINDOWPOS*)l; BL("%s changing %d %d %d %d %x", Nm(this), p->x, p->y, p->cx, p->cy, p->flags); } else BL("%s msg %x", Nm(this), m); } return CPane::WindowProc(m, w, l); }
};

struct LogSite : CDockSite {
    DECLARE_DYNCREATE(LogSite)
    bool m_msgs = false;
    CDockingPanesRow* CreateRow(CDockSite* s, int o, int h) override { L("%s CreateRow %s %d %d", Nm(this), Nm(s), o, h); In i; return new LogRow(s, o, h); }
    BOOL CanAcceptPane(const CBasePane* p) const override { L("%s CanAcceptPane %s", Nm(this), Nm(p)); BOOL r = CDockSite::CanAcceptPane(p); L("-> %d", r); return r; }
    BOOL IsDragMode() const override { L("%s IsDragMode", Nm(this)); return CDockSite::IsDragMode(); }
    void DockPane(CPane* p, AFX_DOCK_METHOD m, LPCRECT r) override { L("%s DockPane %s %d %s", Nm(this), Nm(p), m, R(r)); In i; CDockSite::DockPane(p, m, r); }
    BOOL DockPaneLeftOf(CPane* p, CPane* t) override { L("%s DockPaneLeftOf %s %s", Nm(this), Nm(p), Nm(t)); In i; BOOL r = CDockSite::DockPaneLeftOf(p, t); L("-> %d", r); return r; }
    void RemovePane(CPane* p, AFX_DOCK_METHOD m) override { L("%s RemovePane %s %d", Nm(this), Nm(p), m); In i; CDockSite::RemovePane(p, m); }
    BOOL MovePane(CPane* p, UINT f, CPoint o) override { L("%s MovePane %s %x %d,%d", Nm(this), Nm(p), f, o.x, o.y); In i; BOOL r = CDockSite::MovePane(p, f, o); L("-> %d", r); return r; }
    int Ix(POSITION p) { int i = 0; for (POSITION q = m_lstDockBarRows.GetHeadPosition(); q; m_lstDockBarRows.GetNext(q), ++i) if (q == p) return i; return -1; }
    void OnInsertRow(POSITION p) override { L("%s OnInsertRow %d", Nm(this), Ix(p)); In i; CDockSite::OnInsertRow(p); }
    void OnRemoveRow(POSITION p, BOOL b) override { L("%s OnRemoveRow %d %d", Nm(this), Ix(p), b); In i; CDockSite::OnRemoveRow(p, b); }
    int OnResizeRow(CDockingPanesRow* r, int o) override { L("%s OnResizeRow %s %d", Nm(this), Nm(r), o); In i; int n = CDockSite::OnResizeRow(r, o); L("-> %d", n); return n; }
    void OnShowRow(POSITION p, BOOL b) override { L("%s OnShowRow %d %d", Nm(this), Ix(p), b); In i; CDockSite::OnShowRow(p, b); }
    void OnSizeParent(CRect& r, UINT s, BOOL e, int o) override { L("%s OnSizeParent %s %d %d %d", Nm(this), R(r), s, e, o); CDockSite::OnSizeParent(r, s, e, o); }
    void RepositionPanes(CRect& r) override { L("%s RepositionPanes %s", Nm(this), R(r)); In i; CDockSite::RepositionPanes(r); L("-> %s", R(r)); }
    CSize CalcFixedLayout(BOOL a, BOOL b) override { L("%s CalcFixedLayout %d %d", Nm(this), a, b); In i; CSize s = CDockSite::CalcFixedLayout(a, b); L("-> %d %d", s.cx, s.cy); return s; }
    void FixupVirtualRects() override { L("%s FixupVirtualRects", Nm(this)); In i; CDockSite::FixupVirtualRects(); }
    BOOL ShowPane(CBasePane* p, BOOL s, BOOL d, BOOL a) override { L("%s ShowPane %s %d %d %d", Nm(this), Nm(p), s, d, a); In i; BOOL r = CDockSite::ShowPane(p, s, d, a); L("-> %d", r); return r; }
    CPane* PaneFromPoint(CPoint p) override { L("%s PaneFromPoint %d,%d", Nm(this), p.x, p.y); In i; CPane* r = CDockSite::PaneFromPoint(p); L("-> %s", Nm(r)); return r; }
    void AdjustLayout() override { L("%s AdjustLayout", Nm(this)); In i; CDockSite::AdjustLayout(); }
    void AdjustDockingLayout() override { L("%s AdjustDockingLayout", Nm(this)); In i; CDockSite::AdjustDockingLayout(); }
    UINT GetDockSiteID() const override { L("%s GetDockSiteID", Nm(this)); return CDockSite::GetDockSiteID(); }
    BOOL OnSetWindowPos(const CWnd* a, const CRect& r, UINT f) override { L("%s OnSetWindowPos %s %s %x", Nm(this), Wn(a), R(r), f); In i; BOOL b = CDockSite::OnSetWindowPos(a, r, f); L("-> %d", b); return b; }
    BOOL Create(DWORD s, const RECT& r, CWnd* p, DWORD c, CCreateContext* x) override { L("Create %x %s %s %x", s, R(r), Nm(p), c); In i; return CDockSite::Create(s, r, p, c, x); }
    BOOL CreateEx(DWORD e, DWORD s, const RECT& r, CWnd* p, DWORD c, CCreateContext* x) override { L("CreateEx %x %x %s %s %x", e, s, R(r), Nm(p), c); In i; return CDockSite::CreateEx(e, s, r, p, c, x); }
    void CalcWindowRect(LPRECT r, UINT a) override { L("%s CalcWindowRect %s %d", Nm(this), R(r), a); In i; CDockSite::CalcWindowRect(r, a); L("-> %s", R(r)); }
    HDWP MoveWindow(const CRect& r, BOOL p, HDWP h) override { L("%s MoveWindow %s %d %d", Nm(this), R(r), p, h != 0); In i; return CDockSite::MoveWindow(r, p, h); }
    HDWP SetWindowPos(const CWnd* a, int x, int y, int cx, int cy, UINT f, HDWP h) override { L("%s SetWindowPos %s %d %d %d %d %x %d", Nm(this), Wn(a), x, y, cx, cy, f, h != 0); In i; return CDockSite::SetWindowPos(a, x, y, cx, cy, f, h); }
    DWORD GetCurrentAlignment() const override { L("%s GetCurrentAlignment", Nm(this)); return CDockSite::GetCurrentAlignment(); }
    BOOL IsHorizontal() const override { L("%s IsHorizontal", Nm(this)); return CDockSite::IsHorizontal(); }
    BOOL IsVisible() const override { L("%s IsVisible", Nm(this)); return CDockSite::IsVisible(); }
    void RecalcLayout() override { L("%s RecalcLayout", Nm(this)); In i; CDockSite::RecalcLayout(); }
    void SetPaneAlignment(DWORD d) override { L("%s SetPaneAlignment %x", Nm(this), d); CDockSite::SetPaneAlignment(d); }
    void SetPaneStyle(DWORD d) override { L("%s SetPaneStyle %x", Nm(this), d); CDockSite::SetPaneStyle(d); }
    void OnPaneContextMenu(CWnd* w, CPoint p) override { L("%s OnPaneContextMenu %s %d,%d", Nm(this), Nm(w), p.x, p.y); }
    void AdjustDockingLayout(HDWP h) override { L("%s AdjustDockingLayout(hdwp)", Nm(this)); In i; CDockSite::CBasePane::AdjustDockingLayout(h); }
    void PostNcDestroy() override { L("%s PostNcDestroy", Nm(this)); CDockSite::PostNcDestroy(); }
    LRESULT WindowProc(UINT m, WPARAM w, LPARAM l) override { if (m_msgs) { if (m == WM_WINDOWPOSCHANGING) { auto* p = (WINDOWPOS*)l; L("%s changing %d %d %d %d %x", Nm(this), p->x, p->y, p->cx, p->cy, p->flags); } else L("%s msg %x", Nm(this), m); } return CDockSite::WindowProc(m, w, l); }
};
IMPLEMENT_DYNCREATE(LogSite, CDockSite)

struct App : CWinAppEx { using CWinAppEx::SetRegistryKey;  BOOL InitInstance() override { return TRUE; } };
struct Frame : CFrameWndEx { using CFrameWndEx::m_Impl; };
inline CRect Local(CWnd* w, CWnd* to) { CRect r; w->GetWindowRect(r); to->ScreenToClient(r); return r; }
inline void DumpRow(CDockingPanesRow* r0, CWnd* rel) {
    RowX* r = X(r0); printf("   row %s off %d h %d saved %d min %d vis %d extra %d/%d al %x:", Nm(r), r->m_nRowOffset, r->m_nRowHeight, r->m_nRowSavedHeight, r->m_nMinHeight, r->m_bVisible, r->m_nExtraSpace, r->m_nExtraAlignment, r->m_dwRowAlignment);
    for (POSITION p = r->m_lstControlBars.GetHeadPosition(); p;) { auto* b = (CPane*)r->m_lstControlBars.GetNext(p); CRect v; b->GetVirtualRect(v); printf(" [%d %s%s v%s]", b->GetDlgCtrlID(), R(Local(b, rel)), (b->GetStyle() & WS_VISIBLE) ? "" : " hid", R(X(b)->m_rectVirtual)); if (X(b)->m_pDockBarRow != r0) printf("!row"); if (X(b)->m_pParentDockBar != r->m_pParentDockBar) printf("!site"); }
    puts("");
}
inline void Dump(CDockSite* s0, const char* t) {
    bool l = g_log; g_log = false; SiteX* s = X(s0); printf("  %s: %s %s bars", t, R(Local(s, g_frame)), (s->GetStyle() & WS_VISIBLE) ? "vis" : "hid");
    for (POSITION p = s->m_lstControlBars.GetHeadPosition(); p;) printf(" %d", ((CPane*)s->m_lstControlBars.GetNext(p))->GetDlgCtrlID()); puts("");
    for (POSITION p = s->m_lstDockBarRows.GetHeadPosition(); p;) DumpRow((CDockingPanesRow*)s->m_lstDockBarRows.GetNext(p), s); g_log = l;
}
inline Frame* MakeFrame(int cx = 616, int cy = 439) {
    auto* f = new Frame; g_frame = f; g_names[f] = "frame"; f->Create(NULL, L"t", WS_POPUP | WS_VISIBLE | WS_CLIPCHILDREN, CRect(0, 0, 600, 400)); return f; }
#define DO(x) (puts("# " #x), g_log = true, (void)(x), g_log = false)
#define SHOW(x) printf("# %s = %d\n", #x, (int)(x))
extern App app;
inline void Start() { setvbuf(stdout, 0, _IONBF, 0); AfxWinInit(GetModuleHandle(0), 0, GetCommandLine(), 0); AfxOleInit(); INITCOMMONCONTROLSEX c{sizeof c, ICC_WIN95_CLASSES}; InitCommonControlsEx(&c); app.SetRegistryKey(L"OpenMFC dock probes"); }
#define DONE ::TerminateProcess(::GetCurrentProcess(), 0)
