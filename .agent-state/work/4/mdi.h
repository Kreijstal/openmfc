#pragma once
#define _AFX_NOFORCE_LIBS
#include <afxwin.h>
#include <afxext.h>
#include <afxole.h>
#include <afxcontrolbars.h>
#include <cstdio>
#include <cstdarg>
#include <map>
#include <string>
// access to private functions
template<class Tag> struct Stolen { static typename Tag::type value; };
template<class Tag> typename Tag::type Stolen<Tag>::value;
template<class Tag, typename Tag::type P> struct Rob { struct Fill { Fill() { Stolen<Tag>::value = P; } }; static Fill fill; };
template<class Tag, typename Tag::type P> typename Rob<Tag, P>::Fill Rob<Tag, P>::fill;
#define STEAL(name, ret, args, cls) struct T_##name { typedef ret (cls::*type) args; }; template struct Rob<T_##name, &cls::name>;
#define PRIV(obj, name) ((obj).*Stolen<T_##name>::value)
typedef CMDIClientAreaWnd ACls;
STEAL(GetNextTabWnd, CMFCTabCtrl*, (CMFCTabCtrl*, BOOL), ACls)
STEAL(AdjustMDIChildren, void, (CMFCTabCtrl*), ACls)
STEAL(DrawNewGroupRect, void, (LPCRECT, LPCRECT), ACls)
STEAL(TabWndFromPoint, CMFCTabCtrl*, (CPoint), ACls)
STEAL(CreateNewTabGroup, CMFCTabCtrl*, (CMFCTabCtrl*, CRect, BOOL), ACls)
STEAL(ApplyParams, void, (CMFCTabCtrl*), ACls)
STEAL(SerializeTabGroup, void, (CArchive&, CMFCTabCtrl*, BOOL), ACls)
STEAL(SerializeOpenChildren, void, (CArchive&), ACls)
STEAL(IsKeepClientEdge, BOOL, (), ACls)

struct App : CWinAppEx { App() : CWinAppEx(FALSE) {} BOOL InitInstance() override { return TRUE; } } app;
bool g_log = false;
void L(const char* f, ...) { va_list a; va_start(a, f); vprintf(f, a); va_end(a); putchar('\n'); }
void Pump() { MSG m; for (int i = 0; i < 5; ++i) { while (PeekMessage(&m, 0, 0, 0, PM_REMOVE)) { TranslateMessage(&m); DispatchMessage(&m); } } }

struct AreaX : CMDIClientAreaWnd {
    using CMDIClientAreaWnd::m_wndTab; using CMDIClientAreaWnd::m_bTabIsVisible; using CMDIClientAreaWnd::m_bTabIsEnabled;
    using CMDIClientAreaWnd::m_bLastActiveTab; using CMDIClientAreaWnd::m_TabIcons; using CMDIClientAreaWnd::m_mapIcons;
    using CMDIClientAreaWnd::m_mdiTabParams; using CMDIClientAreaWnd::m_lstTabbedGroups; using CMDIClientAreaWnd::m_mapTabIcons;
    using CMDIClientAreaWnd::m_bIsMDITabbedGroup; using CMDIClientAreaWnd::m_bNewVericalGroup; using CMDIClientAreaWnd::m_bDisableUpdateTabs;
    using CMDIClientAreaWnd::m_lstRemovedTabbedGroups; using CMDIClientAreaWnd::m_nResizeMargin; using CMDIClientAreaWnd::m_nNewGroupMargin;
    using CMDIClientAreaWnd::m_nTotalResizeRest; using CMDIClientAreaWnd::m_rectNewTabGroup; using CMDIClientAreaWnd::m_lstLoadedTabDocuments;
    using CMDIClientAreaWnd::m_groupAlignment; using CMDIClientAreaWnd::m_bInsideDragComplete;
};
struct TabX : CMFCTabCtrl {
    using CMFCTabCtrl::m_bAutoSizeWindow; using CMFCTabCtrl::m_bTransparent; using CMFCTabCtrl::m_bTopEdge; using CMFCTabCtrl::m_bIsActiveTabBold;
    using CMFCTabCtrl::m_bHideInactiveWnd; using CMFCTabCtrl::m_bAutoDestroyWindow; using CMFCTabCtrl::m_bActivateTabOnRightClick;
    using CMFCTabCtrl::m_bActivateLastVisibleTab; using CMFCTabCtrl::m_bLabelNoPrefix; using CMFCTabCtrl::m_bCloseBtn; using CMFCTabCtrl::m_bFlatFrame;
    using CMFCTabCtrl::m_nTabBorderSize; using CMFCTabCtrl::m_bHideNoTabs; using CMFCTabCtrl::m_bDrawFrame; using CMFCTabCtrl::m_bActivateLastActiveTab;
    using CMFCTabCtrl::m_iLastActiveTab; using CMFCTabCtrl::m_bScroll; using CMFCTabCtrl::m_bFlat; using CMFCTabCtrl::m_bIsMDITab; using CMFCTabCtrl::m_bHighLightTabs;
    using CMFCTabCtrl::m_rectResize; using CMFCTabCtrl::m_bIsInPlaceEdit; using CMFCTabCtrl::m_bActivateOnBtnUp; using CMFCTabCtrl::m_bHideSingleTab;
    using CMFCTabCtrl::m_rectWndArea; using CMFCTabCtrl::m_rectTabsArea;
};
std::map<const void*, std::string> names;
const char* N(const void* p) { if (!p) return "null"; auto i = names.find(p); return i == names.end() ? "?" : i->second.c_str(); }
const char* NH(HWND h) { if (!h) return "null"; CWnd* w = CWnd::FromHandlePermanent(h); if (w && names.count(w)) return N(w); static char c[6][64]; static int k; k = (k + 1) % 6; wchar_t cl[60]; GetClassNameW(h, cl, 60); sprintf(c[k], "<%ls>", w ? L"mfc" : cl); return c[k]; }
CRect RP(HWND h) { CRect r; GetWindowRect(h, r); MapWindowPoints(0, GetParent(h), (POINT*)&r, 2); return r; }
#define RF "(%d,%d,%d,%d)"
#define RA(r) (int)(r).left, (int)(r).top, (int)(r).right, (int)(r).bottom
AreaX* AreaOf(CMDIFrameWnd& f) { CWnd* w = CWnd::FromHandlePermanent(f.m_hWndMDIClient); return w && w->IsKindOf(RUNTIME_CLASS(CMDIClientAreaWnd)) ? (AreaX*)w : nullptr; }

struct Child : CMDIChildWndEx {
    const char* nm; BOOL can = TRUE; CString path; CObject* obj = nullptr; bool heap;
    Child(const char* n, bool h = true) : nm(n), heap(h) { names[this] = n; }
    ~Child() { if (g_log) L("  ~%s", nm); names.erase(this); }
    BOOL Open(CMDIFrameWnd& f, LPCWSTR t = 0, DWORD st = WS_CHILD | WS_VISIBLE | WS_OVERLAPPEDWINDOW, CRect r = CRect(10, 10, 210, 160)) { CString s(t ? CString(t) : CString(nm)); return Create(nullptr, s, st, r, &f); }
    void PostNcDestroy() override { if (heap) delete this; }
    BOOL CanShowOnMDITabs() override { return can && CMDIChildWndEx::CanShowOnMDITabs(); }
    LPCTSTR GetDocumentName(CObject** p) override { if (p) *p = obj; return path; }
    LRESULT WindowProc(UINT m, WPARAM w, LPARAM l) override {
        if (g_log) switch (m) {
            case WM_MDIACTIVATE: L("  %s MDIACTIVATE %s %s", nm, NH((HWND)w), NH((HWND)l)); break;
            case WM_CLOSE: L("  %s CLOSE", nm); break;
        }
        return CMDIChildWndEx::WindowProc(m, w, l);
    }
};
struct Frame : CMDIFrameWndEx {
    using CMDIFrameWndEx::m_Impl; using CMDIFrameWndEx::m_dockManager;
    BOOL PreCreateWindow(CREATESTRUCT& c) override { return CMDIFrameWnd::PreCreateWindow(c); }
    void PostNcDestroy() override {}
    CMenu bar, win;
    virtual void Setup() {}
    BOOL Open(BOOL edge = TRUE, int w = 800, int h = 600) {
        names[this] = "frame"; bar.CreateMenu(); win.CreatePopupMenu(); win.AppendMenu(MF_STRING, 101, L"Tile"); bar.AppendMenu(MF_POPUP, (UINT_PTR)win.GetSafeHmenu(), L"Window");
        app.m_pMainWnd = this;
        BOOL ok = CWnd::CreateEx(0, AfxRegisterWndClass(0), L"Frame", WS_OVERLAPPEDWINDOW | FWS_ADDTOTITLE | FWS_PREFIXTITLE, 0, 0, w, h, nullptr, bar.GetSafeHmenu());
        EnableDocking(CBRS_ALIGN_ANY); ShowWindow(SW_SHOW); RecalcLayout(); Pump(); return ok;
    }
    BOOL OnShowMDITabContextMenu(CPoint p, DWORD a, BOOL d) override { L("  OnShowMDITabContextMenu items %x drop %d", a, d); return ctx; }
    BOOL ctx = TRUE;
    CMDIChildWndEx* CreateDocumentWindow(LPCTSTR n, CObject* o) override { L("  CreateDocumentWindow '%ls' %s", n, o ? "obj" : "null"); return CMDIFrameWndEx::CreateDocumentWindow(n, o); }
    CMDIChildWndEx* CreateNewWindow(LPCTSTR n, CObject* o) override { L("  CreateNewWindow '%ls' %s", n, o ? "obj" : "null"); return CMDIFrameWndEx::CreateNewWindow(n, o); }
    BOOL OnEraseMDIClientBackground(CDC* d) override { return FALSE; }
    void OnSizeMDIClient(const CRect& a, const CRect& b) override { if (g_log) L("  OnSizeMDIClient " RF " " RF, RA(a), RA(b)); }
    void OnUpdateFrameTitle(BOOL b) override { if (g_log) L("  frame OnUpdateFrameTitle %d", b); CMDIFrameWndEx::OnUpdateFrameTitle(b); }
    DECLARE_MESSAGE_MAP()
};
BEGIN_MESSAGE_MAP(Frame, CMDIFrameWndEx)
END_MESSAGE_MAP()
void DumpTab(CMFCTabCtrl* t, HWND client, bool flags = false) {
    TabX& x = *(TabX*)t;
    if (!t->GetSafeHwnd()) { L("   tabctrl without window"); return; }
    CRect r = RP(t->m_hWnd); CString l; std::string s;
    CRect ta(0, 0, 0, 0), wa = x.m_rectWndArea;
    for (int i = 0; i < t->GetTabsNum(); ++i) { char b[200]; t->GetTabLabel(i, l); sprintf(b, " %s%s'%ls'i%d", i == t->GetActiveTab() ? "*" : "", N(t->GetTabWnd(i)), (LPCWSTR)l, (int)t->GetTabIcon(i)); s += b; if (t->GetTabHicon(i)) s += "H"; if (!t->IsTabVisible(i)) s += "(hidden)"; }
    L("   tab parent %s vis %d rect " RF " h %d mode %d inmdi %d id %d loc %d:%s", NH(::GetParent(t->m_hWnd)), (int)!!(t->GetStyle() & WS_VISIBLE), RA(r), t->GetTabsHeight(), t->GetResizeMode(), t->IsActiveInMDITabGroup(), t->GetDlgCtrlID(), t->GetLocation(), s.c_str());
    if (flags) L("      style %x ex %x autosize %d transp %d topedge %d bold %d hideinact %d autodestroy %d rclick %d lastvis %d noprefix %d close %d flatframe %d border %d hideno %d drawframe %d lastactive %d scroll %d flat %d mditab %d hl %d swap %d docmenu %d autocolor %d actclose %d btnup %d single %d on %d 05 %d rnd %d imgs %d", t->GetStyle(), t->GetExStyle(),
        x.m_bAutoSizeWindow, x.m_bTransparent, x.m_bTopEdge, x.m_bIsActiveTabBold, x.m_bHideInactiveWnd, x.m_bAutoDestroyWindow, x.m_bActivateTabOnRightClick, x.m_bActivateLastVisibleTab, x.m_bLabelNoPrefix, x.m_bCloseBtn, x.m_bFlatFrame, x.m_nTabBorderSize, x.m_bHideNoTabs, x.m_bDrawFrame, x.m_bActivateLastActiveTab, x.m_bScroll, x.m_bFlat, x.m_bIsMDITab, x.m_bHighLightTabs, t->IsTabSwapEnabled(), t->IsTabDocumentsMenu(), t->IsAutoColor(), t->IsActiveTabCloseButton(), x.m_bActivateOnBtnUp, x.m_bHideSingleTab, t->IsOneNoteStyle(), t->IsVS2005Style(), t->IsLeftRightRounded(), t->GetImageList() ? t->GetImageList()->GetImageCount() : -1);
}
void Dump(CMDIFrameWnd& f, const char* what, bool flags = false) {
    L("== %s", what);
    AreaX* a = AreaOf(f); HWND c = f.m_hWndMDIClient; CRect cr, r = RP(c); GetClientRect(c, cr); BOOL mx = 0; CMDIChildWnd* act = f.MDIGetActive(&mx);
    L("  client " RF " inner " RF " style %x ex %x active %s max %d", RA(r), RA(cr), GetWindowLong(c, GWL_STYLE), GetWindowLong(c, GWL_EXSTYLE), N(act), mx);
    if (a) {
        L("  tabvis %d tabena %d last %d grp %d dis %d groups %d removed %d align %d inside %d icons %d mapicons %d mapTabIcons %d", a->m_bTabIsVisible, a->m_bTabIsEnabled, a->m_bLastActiveTab, a->m_bIsMDITabbedGroup, a->m_bDisableUpdateTabs, (int)a->m_lstTabbedGroups.GetCount(), (int)a->m_lstRemovedTabbedGroups.GetCount(), a->m_groupAlignment, a->m_bInsideDragComplete, a->m_TabIcons.GetSafeHandle() ? a->m_TabIcons.GetImageCount() : -1, (int)a->m_mapIcons.GetCount(), (int)a->m_mapTabIcons.GetCount());
        if (a->m_wndTab.GetSafeHwnd()) DumpTab(&a->m_wndTab, c, flags);
        for (POSITION p = a->m_lstTabbedGroups.GetHeadPosition(); p;) DumpTab((CMFCTabCtrl*)a->m_lstTabbedGroups.GetNext(p), c, flags);
    } else L("  no area object");
    for (HWND h = ::GetWindow(c, GW_CHILD); h; h = ::GetWindow(h, GW_HWNDNEXT)) { CWnd* w = CWnd::FromHandlePermanent(h); CRect q = RP(h); if (w && w->IsKindOf(RUNTIME_CLASS(CMFCTabCtrl))) { L("   z tabs"); continue; }
        CMDIChildWndEx* e = (CMDIChildWndEx*)w; L("   z %s " RF " style %x ex %x rel %s", NH(h), RA(q), GetWindowLong(h, GWL_STYLE), GetWindowLong(h, GWL_EXSTYLE), e && a && a->m_bIsMDITabbedGroup ? (e->GetRelatedTabGroup() ? "set" : "null") : "-"); }
}
LONG CALLBACK Veh(EXCEPTION_POINTERS* e) { DWORD c = e->ExceptionRecord->ExceptionCode; if (c == 0xC0000005 || c == 0xC0000409 || c == 0xC00000FD) { HMODULE m = 0; GetModuleHandleExW(6, (LPCWSTR)e->ExceptionRecord->ExceptionAddress, &m); wchar_t n[300] = L""; GetModuleFileNameW(m, n, 300); printf("CRASH %x %ls+%llx\n", c, wcsrchr(n, L'\\') ? wcsrchr(n, L'\\') + 1 : n, (unsigned long long)((char*)e->ExceptionRecord->ExceptionAddress - (char*)m)); } return EXCEPTION_CONTINUE_SEARCH; }
#define START int main() { AddVectoredExceptionHandler(1, Veh); setvbuf(stdout, nullptr, _IONBF, 0); AfxOleInit(); AfxWinInit(GetModuleHandle(nullptr), nullptr, GetCommandLine(), SW_SHOW); CMDIFrameWndEx::m_bDisableSetRedraw = TRUE;
#define FINISH L("done"); ::TerminateProcess(::GetCurrentProcess(), 0); return 0; }
// compact state
void S(CMDIFrameWnd& f, const char* what) {
    AreaX* a = AreaOf(f); HWND c = f.m_hWndMDIClient; BOOL mx = 0; CMDIChildWnd* act = f.MDIGetActive(&mx);
    std::string z; for (HWND h = ::GetWindow(c, GW_CHILD); h; h = ::GetWindow(h, GW_HWNDNEXT)) { CWnd* w = CWnd::FromHandlePermanent(h); if (!names.count(w)) { z += (w && w->IsKindOf(RUNTIME_CLASS(CMFCTabCtrl))) ? " [t]" : " ?"; continue; } char b[100]; CRect q = RP(h); sprintf(b, " %s" RF "%s%s", N(w), RA(q), ::IsWindowVisible(h) ? "" : "hid", ::IsZoomed(h) ? "max" : ::IsIconic(h) ? "min" : ""); z += b; }
    L("-- %s: client " RF " active %s%s;%s", what, RA(RP(c)), N(act), mx ? " MAX" : "", z.c_str());
    if (!a) { L("   ena 0 grp 0 align 0 new 0 dis 0 removed 0 micons 0 items 0 %s", ::GetFocus() ? NH(::GetFocus()) : "nofocus"); return; }
    L("   ena %d grp %d align %d new %d dis %d removed %d micons %d items %x %s", a->m_bTabIsEnabled, a->m_bIsMDITabbedGroup, a->m_groupAlignment, a->m_lstTabbedGroups.GetCount() > 1 ? a->m_bNewVericalGroup : 0, a->m_bDisableUpdateTabs, (int)a->m_lstRemovedTabbedGroups.GetCount(), (int)a->m_mapTabIcons.GetCount(), a->GetMDITabsContextMenuAllowedItems(), ::GetFocus() ? NH(::GetFocus()) : "nofocus");
    if (a->m_bTabIsEnabled) DumpTab(&a->m_wndTab, c);
    for (POSITION p = a->m_lstTabbedGroups.GetHeadPosition(); p;) DumpTab((CMFCTabCtrl*)a->m_lstTabbedGroups.GetNext(p), c);
}
void Upd(CMDIFrameWnd& f) { if (AreaX* a = AreaOf(f)) a->UpdateTabs(FALSE); Pump(); }
CMFCTabCtrl* G(CMDIFrameWnd& f, int i) { AreaX* a = AreaOf(f); POSITION p = a->m_lstTabbedGroups.FindIndex(i); return p ? (CMFCTabCtrl*)a->m_lstTabbedGroups.GetAt(p) : nullptr; }
#include <commctrl.h>
struct MsgName { UINT* id; const char* n; };
bool g_msgs = false;
LRESULT CALLBACK Spy(HWND h, UINT m, WPARAM w, LPARAM l, UINT_PTR id, DWORD_PTR who) {
    static MsgName mn[] = { {&AFX_WM_GETDRAGBOUNDS,"GETDRAGBOUNDS"},{&AFX_WM_ON_DRAGCOMPLETE,"ON_DRAGCOMPLETE"},{&AFX_WM_ON_TABGROUPMOUSEMOVE,"ON_TABGROUPMOUSEMOVE"},{&AFX_WM_ON_CANCELTABMOVE,"ON_CANCELTABMOVE"},{&AFX_WM_ON_MOVETABCOMPLETE,"ON_MOVETABCOMPLETE"},{&AFX_WM_ON_MOVETOTABGROUP,"ON_MOVETOTABGROUP"},{&AFX_WM_CHANGE_ACTIVE_TAB,"CHANGE_ACTIVE_TAB"},{&AFX_WM_CHANGING_ACTIVE_TAB,"CHANGING_ACTIVE_TAB"},{&AFX_WM_ON_MOVE_TAB,"ON_MOVE_TAB"} };
    const char* s = nullptr; for (auto& e : mn) if (*e.id == m) s = e.n;
    char b[60]; if (!s) switch (m) { case WM_MDIACTIVATE: s = "WM_MDIACTIVATE"; break; case WM_MDIREFRESHMENU: s = "WM_MDIREFRESHMENU"; break; case WM_MDINEXT: s = "WM_MDINEXT"; break; case WM_MDIDESTROY: s = "WM_MDIDESTROY"; break; case WM_MDISETMENU: s = "WM_MDISETMENU"; break; case WM_SETREDRAW: s = "WM_SETREDRAW"; break; case WM_MDIMAXIMIZE: s = "WM_MDIMAXIMIZE"; break; case WM_MDIRESTORE: s = "WM_MDIRESTORE"; break; case WM_MDICREATE: s = "WM_MDICREATE"; break; case WM_CAPTURECHANGED: s = "WM_CAPTURECHANGED"; break; case WM_CANCELMODE: s = "WM_CANCELMODE"; break; default: if (m >= 0xc000 && g_msgs) { wchar_t t[50] = L""; GetClipboardFormatNameW(m, t, 50); sprintf(b, "'%ls'", t); s = b; } }
    char pre[200] = ""; bool on = s && g_msgs;
    if (on) {
        if (m == WM_MDIACTIVATE || m == WM_MDIDESTROY || m == WM_MDINEXT || m == WM_MDIMAXIMIZE || m == WM_MDIRESTORE) sprintf(pre, "%s", NH((HWND)w));
        else if (m == AFX_WM_ON_TABGROUPMOUSEMOVE || m == AFX_WM_ON_MOVETABCOMPLETE || m == AFX_WM_ON_CANCELTABMOVE) sprintf(pre, "w %d l %d,%d", (int)w, (int)(short)LOWORD(l), (int)(short)HIWORD(l));
        else if (m == AFX_WM_ON_DRAGCOMPLETE) { CRect r = l ? *(RECT*)l : CRect(0, 0, 0, 0); sprintf(pre, "%s " RF, N((void*)w), RA(r)); }
        else if (m == AFX_WM_CHANGE_ACTIVE_TAB || m == AFX_WM_CHANGING_ACTIVE_TAB) sprintf(pre, "w %d", (int)w);
        else if (m == AFX_WM_ON_MOVETOTABGROUP) sprintf(pre, "w %s l %s", N((void*)w), N((void*)l));
        L("  > %s %s %s", (const char*)who, s, pre);
    }
    LRESULT r = DefSubclassProc(h, m, w, l);
    if (on) { L("  < %s %s = %d", (const char*)who, s, (int)r); if (m == AFX_WM_GETDRAGBOUNDS && l) { CRect q = *(RECT*)l; L("    bounds " RF, RA(q)); } }
    return r;
}
void Watch(HWND h, const char* n) { SetWindowSubclass(h, Spy, 77, (DWORD_PTR)n); }
void Mouse(CWnd* t, UINT m, CPoint p, WPARAM w = MK_LBUTTON) { CPoint s = p; t->ClientToScreen(&s); ::SetCursorPos(s.x, s.y); t->SendMessage(m, w, MAKELPARAM(p.x, p.y)); }
CPoint TabMid(CMFCTabCtrl* t, int i) { CRect r; t->GetTabRect(i, r); return r.CenterPoint(); }
