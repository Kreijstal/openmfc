// Common part of the probes: a pane that logs its virtual calls and the changes of its members.
#include <afxwin.h>
#include <afxext.h>
#include <afxcontrolbars.h>
#include <stdio.h>
#include <stdarg.h>
#include <string>
#include <vector>
#include <map>
static int quiet = 0, depth = 0;
static void Log(const char* f, ...) { if (quiet) return; printf("%*s", depth * 2, ""); va_list a; va_start(a, f); vprintf(f, a); va_end(a); puts(""); }
static std::map<const void*, std::string> names;
static std::string N(const void* p) { if (!p) return "null"; auto i = names.find(p); if (i != names.end()) return i->second; return "?"; }
static std::string W(CWnd* w) { if (!w) return "null"; auto i = names.find(w); if (i != names.end()) return i->second; return std::string(CStringA(w->GetRuntimeClass()->m_lpszClassName)); }
static std::string R(const RECT* r) { if (!r) return "norect"; char b[80]; sprintf(b, "(%d,%d %dx%d)", r->left, r->top, r->right - r->left, r->bottom - r->top); return b; }
static std::string R(const RECT& r) { return R(&r); }
struct In { In() { ++depth; } ~In() { --depth; } };
#define LOGV(ret, name, args, call, fmt, ...) ret name args override { Log(#name " " fmt, ##__VA_ARGS__); In in; return CDockablePane::name call; }
#define LOGR(ret, name, args, tail, call, fmt, ...) ret name args tail override { if (!chat) return CDockablePane::name call; Log(#name " " fmt, ##__VA_ARGS__); ++depth; auto r = CDockablePane::name call; --depth; Log("-> %lld", (long long)r); return r; }
class P : public CDockablePane {
public:
    int chat = 0;
    std::map<std::string, std::string> old;
    LOGV(void, OnBeforeChangeParent, (CWnd* w, BOOL d = FALSE), (w, d), "%s %d", W(w).c_str(), d)
    LOGV(void, OnAfterChangeParent, (CWnd* w), (w), "%s", W(w).c_str())
    LOGR(BOOL, LoadState, (LPCTSTR s, int i = -1, UINT u = (UINT)-1), , (s, i, u), "%d %x", i, u)
    LOGR(BOOL, SaveState, (LPCTSTR s, int i = -1, UINT u = (UINT)-1), , (s, i, u), "%d %x", i, u)
    LOGR(BOOL, CanAcceptPane, (const CBasePane* p), const, (p), "%s", N(p).c_str())
    LOGR(BOOL, IsVisible, (), const, (), "")
    LOGR(BOOL, IsDocked, (), const, (), "")
    LOGR(BOOL, CanAutoHide, (), const, (), "")
    LOGR(BOOL, CanFloat, (), const, (), "")
    LOGR(BOOL, CanBeClosed, (), const, (), "")
    LOGR(BOOL, IsTabbed, (), const, (), "")
    LOGR(BOOL, IsInFloatingMultiPaneFrameWnd, (), const, (), "")
    LOGR(int, GetCaptionHeight, (), const, (), "")
    LOGR(int, HitTest, (CPoint p, BOOL b), , (p, b), "%d,%d %d", p.x, p.y, b)
    LOGV(void, Slide, (BOOL a, BOOL b = TRUE), (a, b), "%d %d", a, b)
    LOGV(void, ToggleAutoHide, (), (), "")
    LOGR(AFX_CS_STATUS, GetDockingStatus, (CPoint p, int n), , (p, n), "")
    LOGR(CDockablePane*, AttachToTabWnd, (CDockablePane* p, AFX_DOCK_METHOD m, BOOL a = TRUE, CDockablePane** t = nullptr), , (p, m, a, t), "%s %d %d", N(p).c_str(), m, a)
    LOGR(CTabbedPane*, CreateTabbedPane, (), , (), "")
    LOGV(BOOL, DockToFrameWindow, (DWORD a, LPCRECT r = nullptr, DWORD f = DT_DOCK_LAST, CBasePane* p = nullptr, int i = -1, BOOL o = FALSE), (a, r, f, p, i, o), "%x %s %x %s %d %d", a, R(r).c_str(), f, N(p).c_str(), i, o)
    LOGV(BOOL, DockToWindow, (CDockablePane* p, DWORD a, LPCRECT r = nullptr), (p, a, r), "%s %x %s", N(p).c_str(), a, R(r).c_str())
    LOGV(BOOL, DockPaneContainer, (CPaneContainerManager& m, DWORD a, AFX_DOCK_METHOD d), (m, a, d), "%x %d", a, d)
    LOGV(void, UndockPane, (BOOL b), (b), "%d", b)
    LOGV(void, UnSetAutoHideMode, (CDockablePane* p), (p), "%s", N(p).c_str())
    LOGV(void, ShowPane, (BOOL a, BOOL b, BOOL c), (a, b, c), "%d %d %d", a, b, c)
    LOGV(void, EnableGripper, (BOOL b), (b), "%d", b)
    LOGV(CMFCAutoHideBar*, SetAutoHideMode, (BOOL m, DWORD a, CMFCAutoHideBar* b = nullptr, BOOL t = TRUE), (m, a, b, t), "%d %x %d", m, a, t)
    LOGV(void, CopyState, (CDockablePane* p), (p), "")
    LOGV(BOOL, OnBeforeFloat, (CRect& r, AFX_DOCK_METHOD m), (r, m), "%s %d", R(r).c_str(), m)
    LOGV(void, ConvertToTabbedDocument, (BOOL b), (b), "%d", b)
    LOGV(BOOL, Dock, (CBasePane* p, LPCRECT r, AFX_DOCK_METHOD m), (p, r, m), "%s %s %d", N(p).c_str(), R(r).c_str(), m)

    LOGV(void, OnAfterDock, (CBasePane* p, LPCRECT r, AFX_DOCK_METHOD m), (p, r, m), "%s %s %d", N(p).c_str(), R(r).c_str(), m)
    LOGV(void, EnterDragMode, (BOOL b), (b), "%d", b)
    LOGV(void, StoreRecentDockSiteInfo, (), (), "")
    LOGV(void, StoreRecentTabRelatedInfo, (), (), "")
    LOGV(void, OnPressCloseButton, (), (), "")
    LOGV(void, OnPressButtons, (UINT h), (h), "%d", h)
    LOGV(void, AdjustPaneToPaneContainer, (CPaneDivider* d), (d), "")
    LOGV(void, OnTrackCaptionButtons, (CPoint p), (p), "")
    LOGV(void, StopCaptionButtonsTracking, (), (), "")
    LOGV(void, SetCaptionButtons, (), (), "")
    LOGR(BOOL, CheckAutoHideCondition, (), , (), "")
    LOGR(BOOL, CheckStopSlideCondition, (BOOL b), , (b), "%d", b)
    LOGV(void, OnSlide, (BOOL b), (b), "%d", b)
    LOGV(void, RecalcLayout, (), (), "")
    LOGV(void, AdjustLayout, (), (), "")
    LOGV(void, AdjustDockingLayout, (HDWP h), (h), "%d", h != nullptr)
    LOGV(void, OnUpdateCmdUI, (CFrameWnd* f, BOOL b), (f, b), "%s %d", W(f).c_str(), b)
    LOGV(void, OnPaneContextMenu, (CWnd* w, CPoint p), (w, p), "%s %d,%d", W(w).c_str(), p.x, p.y)
    LOGV(void, SetDragMode, (BOOL b), (b), "%d", b)
    LOGV(void, OnProcessDblClk, (), (), "")
    LOGV(void, OnAfterFloat, (), (), "")
    LOGV(BOOL, FloatPane, (CRect r, AFX_DOCK_METHOD m = DM_UNKNOWN, bool s = true), (r, m, s), "%s %d %d", R(r).c_str(), m, s)
    LOGV(void, RemoveFromMiniframe, (CWnd* w, AFX_DOCK_METHOD m), (w, m), "%s %d", W(w).c_str(), m)
    LOGV(void, SetPaneAlignment, (DWORD a), (a), "%x", a)
    LOGV(void, SetPaneStyle, (DWORD a), (a), "%x", a)
    LOGV(void, SetControlBarStyle, (DWORD a), (a), "%x", a)
    LOGV(BOOL, OnShowControlBarMenu, (CPoint p), (p), "")
    BOOL OnBeforeShowPaneMenu(CMenu& m) override { Log("OnBeforeShowPaneMenu %d", m.GetMenuItemCount()); return FALSE; }
    HDWP SetWindowPos(const CWnd* a, int x, int y, int cx, int cy, UINT f, HDWP h) override { Log("SetWindowPos %d %d %d %d %x", x, y, cx, cy, f); In in; return CDockablePane::SetWindowPos(a, x, y, cx, cy, f, h); }
    LOGV(void, CalcWindowRect, (LPRECT r, UINT n), (r, n), "")
    LOGV(void, OnRTLChanged, (BOOL b), (b), "%d", b)
    int msgs = 0;
    LRESULT WindowProc(UINT m, WPARAM w, LPARAM l) override {
        if (!msgs) return CDockablePane::WindowProc(m, w, l);
        Log("msg %x %llx", m, (m == WM_NCCALCSIZE || m == WM_WINDOWPOSCHANGED || m == WM_SHOWWINDOW || m < 0x400 && m != WM_CTLCOLORBTN && m != WM_SETCURSOR && m != WM_KILLFOCUS && m != WM_SETFOCUS && m != WM_NCPAINT) ? (long long)w : 0LL); In in;
        LRESULT r = CDockablePane::WindowProc(m, w, l); return r;
    }
#define M(x) { std::string v = S(x); if (old[#x] != v) { if (!out.empty()) out += " "; out += std::string(#x "=") + v; old[#x] = v; } }
    static std::string S(const RECT& r) { return R(r); }
    static std::string S(const CRect& r) { return R(r); }
    static std::string S(const CSize& r) { char b[40]; sprintf(b, "%dx%d", r.cx, r.cy); return b; }
    static std::string S(const CPoint& r) { char b[40]; sprintf(b, "%d,%d", r.x, r.y); return b; }
    template<class T> static std::string S(T v) { char b[40]; long long x = (long long)v; sprintf(b, (x > 4095 || x < -9) ? "0x%x" : "%d", (int)x); return b; }
    static std::string S(HWND h) { return h ? W(CWnd::FromHandlePermanent(h)) : "null"; }
    static std::string S(const void* p) { return p ? "set" : "null"; }
    static std::string S(CRuntimeClass* c) { return c ? c->m_lpszClassName : "null"; }
    static std::string S(CWnd* w) { return W(w); }
    static std::string S(CDockSite* w) { return W(w); }
    void Dump(const char* title) {
        std::string out;
        M(m_bVisible) M(m_bRecentVisibleState) M(m_bIsRestoredFromRegistry) M(m_bIsMDITabbed) M(m_bEnableIDChecking) M(m_dwEnabledAlignment) M(m_dwStyle) M(m_dwControlBarStyle)
        M((const void*)m_pDockSite) M(m_rectBar) M(m_pParentDockBar) M((const void*)m_pDockBarRow) M(m_dockMode) M(m_sizeDialog)
        M(m_bDisableMove) M(m_nMRUWidth) M(m_rectVirtual) M(m_rectDragImmediate) M(m_sizeMin) M(m_ptClientHotSpot) M(m_bCaptured) M(m_bDisableChangeHot) M(m_bDblClick) M(m_bDragMode) M(m_bExclusiveRow)
        M(CPane::m_bPinState) M(m_nID) M(m_hwndMiniFrameToBeClosed) M(m_pMiniFrameRTC) M(m_rectSavedDockedRect) M(m_bRecentFloatingState) M(m_bWasFloatingBeforeMove) M(m_bWasFloatingBeforeTabbed)
        M(m_recentDockInfo.m_nRecentRowIndex) M(m_recentDockInfo.m_dwRecentAlignmentToFrame) M(m_recentDockInfo.m_rectRecentFloatingRect) 
        M(m_recentDockInfo.m_nRecentTabNumber) M(m_recentDockInfo.m_hRecentMiniFrame) M(m_recentDockInfo.m_recentSliderInfo.m_rectDockedRect)
        M(m_rectCloseButton) M(m_bPrepareToFloat) M(m_bReadyToFloat) M(m_cyGripper) M(m_nLastPercent) M(m_nBorderSize) M(m_bHasGripper) M(m_bActive) M(m_bEnableAutoHideAll) M(m_dwSCBStyle) M(m_rectRedraw)
        M(m_bPinState) M(m_nAutoHideConditionTimerID) M(m_nSlideTimer) M(m_nSlideStep) M(m_nSlideDelta) M(m_rectRestored) M(m_bIsSliding) M(m_bIsResizing) M(m_bIsHiding) M(m_ahSlideMode)
        Log("[%s] %s", title, out.c_str());
    }
    void Tail(const char* title) { if (::GetModuleHandleW(L"openmfc.dll")) return;
        std::string out;
        M((const void*)m_pAutoHideButton) M((const void*)m_pAutoHideBar) M(m_pTabbedControlBarRTC) M((const void*)m_pToolTip) M(m_hDefaultSlider) M(m_hRestoredDefaultSlider) M(m_nHot) M(m_nHit) M(m_bCaptionButtonsCaptured)
        Log("[tail %s] %s buttons %d", title, out.c_str(), (int)m_arrButtons.GetSize());
    }
    CRect Bounds() { CRect r; GetWindowRect(r); ::MapWindowPoints(nullptr, ::GetParent(m_hWnd), (POINT*)&r, 2); return r; }
    void Place(const char* t) { Log("%s: parent %s bounds %s shown %d divider %s", t, W(GetParent()).c_str(), R(Bounds()).c_str(), IsWindowVisible(), GetDefaultPaneDivider() ? "yes" : "no"); }
#define PUB(x) using CDockablePane::x;
    void OnDrawDragRect(LPCRECT a, LPCRECT b) override { CDockablePane::OnDrawDragRect(a, b); }
    PUB(m_cyGripper) PUB(m_bHasGripper) PUB(m_nBorderSize) PUB(m_bActive) PUB(m_bPinState) PUB(m_nSlideTimer) PUB(m_nAutoHideConditionTimerID) PUB(m_bIsSliding) PUB(m_bIsHiding) PUB(m_bIsResizing) PUB(m_nSlideStep) PUB(m_nSlideDelta) PUB(m_rectRestored) PUB(m_ahSlideMode) PUB(m_dwSCBStyle)
    PUB(CalcRectForSliding) PUB(OffsetRectForSliding) PUB(CalcCorrectOffset) PUB(UpdateTooltips) PUB(m_bPrepareToFloat) PUB(m_bReadyToFloat) PUB(m_rectRedraw) PUB(FindButton) PUB(FindButtonByHit) PUB(EnableButton) PUB(IsButtonEnabled) PUB(RemoveCaptionButtons) PUB(RedrawButton)
    PUB(m_bCaptured) PUB(m_bDragMode) PUB(m_bEnableAutoHideAll) PUB(m_nID)
    PUB(m_pAutoHideButton) PUB(m_pAutoHideBar) PUB(m_pTabbedControlBarRTC) PUB(m_pToolTip) PUB(m_hDefaultSlider) PUB(m_hRestoredDefaultSlider) PUB(m_nHot) PUB(m_nHit) PUB(m_bCaptionButtonsCaptured) PUB(m_arrButtons)
    PUB(m_dwEnabledAlignment) PUB(m_dwStyle) PUB(m_pDockSite) PUB(m_rectBar) PUB(m_bIsMDITabbed) PUB(m_ptClientHotSpot) PUB(OnNcHitTest)
    // Without the log of the override
    int Hit(CPoint p, BOOL b) { return CDockablePane::HitTest(p, b); }
};
class F : public CFrameWndEx { public: using CFrameWndEx::m_dockManager; };
class AppX : public CWinAppEx { public: BOOL InitInstance() override { CWinAppEx::InitInstance(); SetRegistryKey(L"OpenMfcDP"); InitContextMenuManager(); InitTooltipManager(); return TRUE; } } app;
static void Pump() { MSG m; while (::PeekMessage(&m, 0, 0, 0, PM_REMOVE)) { ::TranslateMessage(&m); ::DispatchMessage(&m); } }
static void PumpFor(int ms) { DWORD e = GetTickCount() + ms; while ((int)(e - GetTickCount()) > 0) { Pump(); Sleep(5); } }
static F* Start() {
    setvbuf(stdout, nullptr, _IONBF, 0);
    AfxWinInit(::GetModuleHandle(nullptr), nullptr, L"", 0); AfxOleInit(); app.InitInstance();
    F* f = new F; f->Create(nullptr, L"dp", WS_OVERLAPPEDWINDOW, CRect(50, 50, 850, 650)); names[f] = "frame"; app.m_pMainWnd = f;
    return f;
}
static void Done() { ::TerminateProcess(::GetCurrentProcess(), 0); }
template<class Fn> static void Try(const char* n, Fn f) { try { f(); } catch (CException* e) { Log("%s threw %s", n, e->GetRuntimeClass()->m_lpszClassName); e->Delete(); } }
