// Shared parts of the probes: popup menus whose overridable functions, messages and members are logged.
#pragma once
#include <afxwin.h>
#include <afxext.h>
#include <afxole.h>
#include <afxpriv.h>
#include <afxcontrolbars.h>
#include <afxshowallbutton.h>
#include <cstdio>
#include <cstdarg>
#include <string>
#include <map>
#include <set>

inline int g_depth = 0;
inline bool g_quiet = false, g_messages = true, g_barSpy = true;
inline void Log(const char* f, ...) {
    if (g_quiet) return;
    printf("%*s", g_depth * 2, "");
    va_list a; va_start(a, f); vprintf(f, a); va_end(a); puts("");
}
struct Nest { Nest() { ++g_depth; } ~Nest() { --g_depth; } };
#define CALL(...) Log(__VA_ARGS__); Nest nest

inline const char* MsgName(UINT m) {
    static char b[40];
    switch (m) {
#define N(x) case x: return #x;
    N(WM_CREATE) N(WM_NCCREATE) N(WM_DESTROY) N(WM_NCDESTROY) N(WM_SIZE) N(WM_MOVE) N(WM_SHOWWINDOW) N(WM_PAINT) N(WM_ERASEBKGND)
    N(WM_ACTIVATE) N(WM_NCACTIVATE) N(WM_ACTIVATEAPP) N(WM_SETFOCUS) N(WM_KILLFOCUS) N(WM_CLOSE) N(WM_TIMER) N(WM_KEYDOWN) N(WM_KEYUP) N(WM_SYSKEYDOWN) N(WM_CHAR)
    N(WM_COMMAND) N(WM_NOTIFY) N(WM_LBUTTONDOWN) N(WM_LBUTTONUP) N(WM_MOUSEMOVE) N(WM_CAPTURECHANGED) N(WM_CANCELMODE) N(WM_MOUSEACTIVATE) N(WM_SETCURSOR)
    N(WM_NCHITTEST) N(WM_WINDOWPOSCHANGING) N(WM_WINDOWPOSCHANGED) N(WM_NCCALCSIZE) N(WM_NCPAINT) N(WM_GETMINMAXINFO) N(WM_IDLEUPDATECMDUI) N(WM_INITMENUPOPUP) N(WM_MENUSELECT)
    N(WM_SETMESSAGESTRING) N(WM_POPMESSAGESTRING) N(WM_STYLECHANGING) N(WM_STYLECHANGED) N(WM_VSCROLL) N(WM_MOUSEWHEEL) N(WM_RBUTTONDOWN) N(WM_RBUTTONUP) N(WM_SYSCOMMAND)
    N(WM_NCLBUTTONDOWN) N(WM_KICKIDLE) N(WM_ENTERIDLE) N(WM_PARENTNOTIFY) N(WM_SETTEXT) N(WM_GETOBJECT) N(WM_ENTERMENULOOP) N(WM_EXITMENULOOP) N(WM_SETFONT) N(WM_GETFONT) N(WM_INITIALUPDATE) N(WM_SIZEPARENT)
#undef N
    }
    sprintf(b, "msg_%04x", m); return b;
}
inline bool Skip(UINT m) {
    static const std::set<UINT> skip{WM_NCHITTEST, WM_SETCURSOR, WM_GETICON, WM_GETTEXT, WM_GETTEXTLENGTH, WM_WINDOWPOSCHANGING, WM_NCCALCSIZE, WM_NCPAINT, WM_ERASEBKGND,
        WM_GETMINMAXINFO, WM_NCCREATE, WM_MOVE, WM_QUERYNEWPALETTE, WM_SYNCPAINT, WM_PAINT, WM_MOUSEMOVE, WM_IDLEUPDATECMDUI, WM_KICKIDLE, WM_WINDOWPOSCHANGED, WM_GETOBJECT, WM_FLOATSTATUS, WM_NCACTIVATE, WM_QUERYAFXWNDPROC, WM_NCMOUSEMOVE, WM_PARENTNOTIFY,
        WM_STYLECHANGING, WM_IME_SETCONTEXT, WM_IME_NOTIFY, WM_SIZEPARENT, WM_IME_REQUEST};
    return skip.count(m) || m >= 0xc000;
}
inline std::map<HWND, std::string>& Names() { static std::map<HWND, std::string> n; return n; }
inline std::string NameOf(HWND w) { if (!w) return "null"; auto i = Names().find(w); if (i != Names().end()) return i->second; wchar_t c[60] = L""; GetClassNameW(w, c, 60); if (!wcsncmp(c, L"Afx:", 4)) wcscpy(c, L"Afx"); char b[80]; sprintf(b, "<%ls>", c); return b; }
inline void LogMessage(const char* who, UINT m, WPARAM w, LPARAM l) {
    if (!g_messages || Skip(m)) return;
    if (m == WM_KILLFOCUS || m == WM_SETFOCUS) Log("%s %s other=%s", who, MsgName(m), NameOf((HWND)w).c_str());
    else if (m == WM_CREATE || m == WM_SETFONT || m == WM_SETTEXT || m == WM_NOTIFY || m == WM_INITMENUPOPUP || m == WM_CAPTURECHANGED || m == WM_GETOBJECT) Log("%s %s", who, MsgName(m));
    else if (m == WM_ACTIVATE) Log("%s %s %d", who, MsgName(m), (int)LOWORD(w));
    else Log("%s %s %llx %llx", who, MsgName(m), (unsigned long long)w, (unsigned long long)(m == WM_ACTIVATEAPP ? 0 : l));
}

struct SpyBar : CMFCPopupMenuBar {
    // Only used to reach protected members of other bars.
    using CMFCPopupMenuBar::m_iHighlighted; using CMFCPopupMenuBar::m_iHot; using CMFCPopupMenuBar::m_bFirstClick;
    using CMFCPopupMenuBar::m_iOffset; using CMFCPopupMenuBar::m_iMaxWidth; using CMFCPopupMenuBar::m_iMinWidth; using CMFCPopupMenuBar::m_bTrackMode; using CMFCPopupMenuBar::m_bInCommand;
    using CMFCPopupMenuBar::m_bPaletteMode; using CMFCPopupMenuBar::m_bPaletteRows; using CMFCPopupMenuBar::m_bResizeTracking; using CMFCPopupMenuBar::m_bInScrollMode; using CMFCPopupMenuBar::m_bDropDownListMode; using CMFCPopupMenuBar::m_nDropDownPageSize;
    using CMFCPopupMenuBar::m_pRelatedToolbar; using CMFCPopupMenuBar::m_bDisableSideBarInXPMode; using CMFCPopupMenuBar::m_uiDefaultMenuCmdId; using CMFCPopupMenuBar::m_bMenuMode; using CMFCPopupMenuBar::m_bLocked; using CMFCPopupMenuBar::m_bAreAllCommandsShown;
    using CMFCPopupMenuBar::m_bFirstMove; using CMFCPopupMenuBar::m_ptCursor;
    static SpyBar& of(CMFCPopupMenuBar& b) { return static_cast<SpyBar&>(b); }
};

struct LogBar : CMFCPopupMenuBar {
    CSize CalcSize(BOOL v) override { CSize s; { CALL("bar.CalcSize(%d)", v); s = CMFCPopupMenuBar::CalcSize(v); } Log("bar.CalcSize = %d x %d", s.cx, s.cy); return s; }
    void AdjustLayout() override { CALL("bar.AdjustLayout"); CMFCPopupMenuBar::AdjustLayout(); }
    void AdjustLocations() override { CALL("bar.AdjustLocations"); CMFCPopupMenuBar::AdjustLocations(); }
    BOOL ImportFromMenu(HMENU m, BOOL a) override { CALL("bar.ImportFromMenu(%d)", a); return CMFCPopupMenuBar::ImportFromMenu(m, a); }
    HMENU ExportToMenu() const override { CALL("bar.ExportToMenu"); return CMFCPopupMenuBar::ExportToMenu(); }
    void CloseDelayedSubMenu() override { CALL("bar.CloseDelayedSubMenu"); CMFCPopupMenuBar::CloseDelayedSubMenu(); }
    void RestoreDelayedSubMenu() override { CALL("bar.RestoreDelayedSubMenu"); CMFCPopupMenuBar::RestoreDelayedSubMenu(); }
    void OnChangeHot(int h) override { CALL("bar.OnChangeHot(%d)", h); CMFCPopupMenuBar::OnChangeHot(h); }
    BOOL OnSendCommand(const CMFCToolBarButton* b) override { CALL("bar.OnSendCommand(%d)", b ? (int)b->m_nID : -99); return CMFCPopupMenuBar::OnSendCommand(b); }
    BOOL OnKey(UINT k) override { BOOL r; { CALL("bar.OnKey(%x)", k); r = CMFCPopupMenuBar::OnKey(k); } Log("bar.OnKey = %d", r); return r; }
    void OnFillBackground(CDC* dc) override { CMFCPopupMenuBar::OnFillBackground(dc); }
    void Deactivate() override { CALL("bar.Deactivate"); CMFCPopupMenuBar::Deactivate(); }
    void RestoreFocus() override { CALL("bar.RestoreFocus"); CMFCPopupMenuBar::RestoreFocus(); }
    void SetButtonStyle(int i, UINT s) override { CMFCPopupMenuBar::SetButtonStyle(i, s); }
    void ShowCommandMessageString(UINT i) override { CALL("bar.ShowCommandMessageString(%d)", i); CMFCPopupMenuBar::ShowCommandMessageString(i); }
    void AccNotifyObjectFocusEvent(int i) override { CALL("bar.AccFocus(%d)", i); CMFCPopupMenuBar::AccNotifyObjectFocusEvent(i); }
    BOOL PreCreateWindow(CREATESTRUCT& cs) override { BOOL r = CMFCPopupMenuBar::PreCreateWindow(cs); Log("bar.PreCreate style %x ex %x id %d", cs.style, cs.dwExStyle, (int)(INT_PTR)cs.hMenu); return r; }
    LRESULT WindowProc(UINT m, WPARAM w, LPARAM l) override { LogMessage("bar", m, w, l); Nest nest; return CMFCPopupMenuBar::WindowProc(m, w, l); }
    ~LogBar() { Log("~bar"); }
};

struct SpyPopup : CMFCPopupMenu {
    using CMFCPopupMenu::m_AnimSize; using CMFCPopupMenu::m_AnimationSpeed; using CMFCPopupMenu::m_AnimationType; using CMFCPopupMenu::m_DropDirection; using CMFCPopupMenu::m_FinalSize; using CMFCPopupMenu::m_QuickType; using CMFCPopupMenu::m_bAlwaysShowEmptyToolsEntry; using CMFCPopupMenu::m_bAnimationIsDone; using CMFCPopupMenu::m_bAutoDestroy; using CMFCPopupMenu::m_bDisableAnimation; using CMFCPopupMenu::m_bEscClose; using CMFCPopupMenu::m_bForceMenuFocus; using CMFCPopupMenu::m_bForceShadow; using CMFCPopupMenu::m_bHasBeenResized; using CMFCPopupMenu::m_bIsAnimDown; using CMFCPopupMenu::m_bIsAnimRight; using CMFCPopupMenu::m_bIsResizable; using CMFCPopupMenu::m_bIsResizeBarOnTop; using CMFCPopupMenu::m_bIsTearOffCaptionActive; using CMFCPopupMenu::m_bMenuSound; using CMFCPopupMenu::m_bQuickCusomize; using CMFCPopupMenu::m_bResizeTracking; using CMFCPopupMenu::m_bRightAlign; using CMFCPopupMenu::m_bScrollable; using CMFCPopupMenu::m_bSendMenuSelectMsg; using CMFCPopupMenu::m_bShowScrollBar; using CMFCPopupMenu::m_bShown; using CMFCPopupMenu::m_bTearOffTracking; using CMFCPopupMenu::m_bTobeDstroyed; using CMFCPopupMenu::m_bTrackMode; using CMFCPopupMenu::m_bWasResized; using CMFCPopupMenu::m_bmpScreenDst; using CMFCPopupMenu::m_bmpScreenSrc; using CMFCPopupMenu::m_bmpScreenTmp; using CMFCPopupMenu::m_bmpShadowBottom; using CMFCPopupMenu::m_bmpShadowRight; using CMFCPopupMenu::m_cFadeDstBits; using CMFCPopupMenu::m_cFadeSrcBits; using CMFCPopupMenu::m_cFadeTmpBits; using CMFCPopupMenu::m_hMenu; using CMFCPopupMenu::m_hwndConnectedFloaty; using CMFCPopupMenu::m_iFadePercent; using CMFCPopupMenu::m_iLogoWidth; using CMFCPopupMenu::m_iMaxWidth; using CMFCPopupMenu::m_iScrollBtnHeight; using CMFCPopupMenu::m_iScrollMode; using CMFCPopupMenu::m_iShadowSize; using CMFCPopupMenu::m_nLastCommandID; using CMFCPopupMenu::m_nLogoLocation; using CMFCPopupMenu::m_nMaxHeight; using CMFCPopupMenu::m_nMenuBarHeight; using CMFCPopupMenu::m_nMinWidth; using CMFCPopupMenu::m_pActivePopupMenu; using CMFCPopupMenu::m_pMenuCustomizationPage; using CMFCPopupMenu::m_pMessageWnd; using CMFCPopupMenu::m_pParentBtn; using CMFCPopupMenu::m_pParentRibbonElement; using CMFCPopupMenu::m_pWndShadow; using CMFCPopupMenu::m_ptLocation; using CMFCPopupMenu::m_ptLocationInitial; using CMFCPopupMenu::m_rectResize; using CMFCPopupMenu::m_rectScrollDn; using CMFCPopupMenu::m_rectScrollUp; using CMFCPopupMenu::m_rectTearOffCaption; using CMFCPopupMenu::m_sizeCurrent; using CMFCPopupMenu::m_sizeMinResize; using CMFCPopupMenu::m_strCaption; using CMFCPopupMenu::m_wndMenuBar; using CMFCPopupMenu::m_wndScrollBarVert; using CMFCPopupMenu::m_wndToolTip; using CMFCPopupMenu::CollapseSubmenus; using CMFCPopupMenu::UpdateBottomWindows; using CMFCPopupMenu::AdjustScroll; using CMFCPopupMenu::SetScrollBar; using CMFCPopupMenu::NotifyParentDlg; using CMFCPopupMenu::StartResize; using CMFCPopupMenu::FindMenuWithConnectedFloaty; using CMFCPopupMenu::Initialize; using CMFCPopupMenu::OnActivateApp; using CMFCPopupMenu::OnMouseMove; using CMFCPopupMenu::OnLButtonDown; using CMFCPopupMenu::OnLButtonUp; using CMFCPopupMenu::OnKeyDown; using CMFCPopupMenu::OnTimer; using CMFCPopupMenu::OnMouseWheel; using CMFCPopupMenu::OnVScroll; using CMFCPopupMenu::OnNcHitTest; using CMFCPopupMenu::OnNcLButtonDown; using CMFCPopupMenu::OnSetCursor; using CMFCPopupMenu::OnMouseActivate; using CMFCPopupMenu::OnShowWindow; using CMFCPopupMenu::OnEraseBkgnd; using CMFCPopupMenu::OnSize; using CMFCPopupMenu::OnDestroy; using CMFCPopupMenu::get_accName; using CMFCPopupMenu::get_accParent; using CMFCPopupMenu::get_accChildCount; using CMFCPopupMenu::get_accChild; using CMFCPopupMenu::get_accRole; using CMFCPopupMenu::get_accState;
    std::string name; LogBar own; bool useOwn; bool chatty = true;
    SpyPopup(const char* n = "popup", bool ownBar = false) : name(n), useOwn(ownBar) {}
    ~SpyPopup() { Log("~%s hwnd=%d", name.c_str(), m_hWnd != nullptr); }
#define P(f, ...) CALL("%s." f, name.c_str(), ##__VA_ARGS__)
    CMFCPopupMenuBar* GetMenuBar() override { return useOwn ? &own : CMFCPopupMenu::GetMenuBar(); }
    BOOL InCommand() override { return CMFCPopupMenu::InCommand(); }
    CWnd* GetParentArea(CRect& r) override { CWnd* w; { P("GetParentArea"); w = CMFCPopupMenu::GetParentArea(r); } Log("%s.GetParentArea = %s %d,%d,%d,%d", name.c_str(), w ? NameOf(w->GetSafeHwnd()).c_str() : "null", r.left, r.top, r.right, r.bottom); return w; }
    BOOL IsAlwaysClose() const override { P("IsAlwaysClose"); return CMFCPopupMenu::IsAlwaysClose(); }
    BOOL DefaultMouseClickOnClose() const override { P("DefaultMouseClickOnClose"); return CMFCPopupMenu::DefaultMouseClickOnClose(); }
    void SaveState() override { P("SaveState"); CMFCPopupMenu::SaveState(); }
    BOOL IsScrollUpAvailable() override { BOOL r = CMFCPopupMenu::IsScrollUpAvailable(); Log("%s.IsScrollUpAvailable = %d", name.c_str(), r); return r; }
    BOOL IsScrollDnAvailable() override { BOOL r = CMFCPopupMenu::IsScrollDnAvailable(); Log("%s.IsScrollDnAvailable = %d", name.c_str(), r); return r; }
    void DoPaint(CDC* dc) override { P("DoPaint"); CMFCPopupMenu::DoPaint(dc); }
    void DrawFade(CDC* dc) override { P("DrawFade"); CMFCPopupMenu::DrawFade(dc); }
    BOOL InitMenuBar() override { BOOL r; { P("InitMenuBar"); r = CMFCPopupMenu::InitMenuBar(); } Log("%s.InitMenuBar = %d", name.c_str(), r); return r; }
    BOOL TearOff(CPoint p) override { P("TearOff(%d,%d)", p.x, p.y); return CMFCPopupMenu::TearOff(p); }
    CPane* CreateTearOffBar(CFrameWnd* f, UINT i, LPCTSTR n) override { P("CreateTearOffBar(%u,%ls)", i, n); return CMFCPopupMenu::CreateTearOffBar(f, i, n); }
    void OnChooseItem(UINT i) override { P("OnChooseItem(%d)", i); }
    void OnChangeHot(int i) override { P("OnChangeHot(%d)", i); }
    int GetBorderSize() const override { int r = CMFCPopupMenu::GetBorderSize(); return r; }
    void RecalcLayout(BOOL n) override { P("RecalcLayout(%d)", n); CMFCPopupMenu::RecalcLayout(n); }
    BOOL OnCmdMsg(UINT i, int c, void* e, AFX_CMDHANDLERINFO* h) override { BOOL r = CMFCPopupMenu::OnCmdMsg(i, c, e, h); return r; }
    BOOL PreTranslateMessage(MSG* m) override { return CMFCPopupMenu::PreTranslateMessage(m); }
    BOOL OnNotify(WPARAM w, LPARAM l, LRESULT* r) override { return CMFCPopupMenu::OnNotify(w, l, r); }
    void PostNcDestroy() override { P("PostNcDestroy"); CMFCPopupMenu::PostNcDestroy(); }
    BOOL DestroyWindow() override { P("DestroyWindow"); return CMFCPopupMenu::DestroyWindow(); }
    BOOL PreCreateWindow(CREATESTRUCT& cs) override { BOOL r = CMFCPopupMenu::PreCreateWindow(cs); Log("%s.PreCreate style %x ex %x", name.c_str(), cs.style, cs.dwExStyle); return r; }
    LRESULT WindowProc(UINT m, WPARAM w, LPARAM l) override { if (m == WM_CREATE) Names()[m_hWnd] = name; LogMessage(name.c_str(), m, w, l); Nest nest; return CMFCPopupMenu::WindowProc(m, w, l); }
#undef P
    // Reach protected members of any popup.
    static SpyPopup& of(CMFCPopupMenu& p) { return static_cast<SpyPopup&>(p); }
    BOOL Up() { return CMFCPopupMenu::IsScrollUpAvailable(); } BOOL Dn() { return CMFCPopupMenu::IsScrollDnAvailable(); }
    void Members(const char* what) {
        CMFCPopupMenu& s = *this;
        Log("[%s] autoDestroyParent %d msgwnd %d loc %d,%d initial %d,%d final %dx%d parentBtn %d drop %d menu %d", what, m_bAutoDestroyParent, m_pMessageWnd != 0, m_ptLocation.x, m_ptLocation.y, m_ptLocationInitial.x, m_ptLocationInitial.y,
            m_FinalSize.cx, m_FinalSize.cy, m_pParentBtn != 0, m_DropDirection, m_hMenu != 0);
        Log("  autoDestroy %d track %d resized %d right %d shown %d tobe %d barHeight %d maxW %d logo %d/%d last %d", m_bAutoDestroy, m_bTrackMode, m_bHasBeenResized, m_bRightAlign, m_bShown, m_bTobeDstroyed, m_nMenuBarHeight, m_iMaxWidth, m_iLogoWidth, m_nLogoLocation, m_nLastCommandID);
        Log("  anim %dx%d right %d down %d done %d disable %d fade %d", m_AnimSize.cx, m_AnimSize.cy, m_bIsAnimRight, m_bIsAnimDown, m_bAnimationIsDone, m_bDisableAnimation, m_iFadePercent);
        Log("  scrollable %d showbar %d up %d,%d,%d,%d dn %d,%d,%d,%d mode %d btn %d maxH %d sb %d", m_bScrollable, m_bShowScrollBar, m_rectScrollUp.left, m_rectScrollUp.top, m_rectScrollUp.right, m_rectScrollUp.bottom, m_rectScrollDn.left, m_rectScrollDn.top, m_rectScrollDn.right, m_rectScrollDn.bottom, m_iScrollMode, m_iScrollBtnHeight, m_nMaxHeight, m_wndScrollBarVert.m_hWnd != 0);
        Log("  shadow %d wnd %d bmp %d %d force %d", m_iShadowSize, m_pWndShadow != 0, m_bmpShadowRight.m_hObject != 0, m_bmpShadowBottom.m_hObject != 0, m_bForceShadow);
        Log("  tear %d active %d rc %d,%d,%d,%d tip %d", m_bTearOffTracking, m_bIsTearOffCaptionActive, m_rectTearOffCaption.left, m_rectTearOffCaption.top, m_rectTearOffCaption.right, m_rectTearOffCaption.bottom, m_wndToolTip.m_hWnd != 0);
        Log("  resize %d was %d top %d resizable %d min %dx%d cur %dx%d rc %d,%d,%d,%d", m_bResizeTracking, m_bWasResized, m_bIsResizeBarOnTop, m_bIsResizable, m_sizeMinResize.cx, m_sizeMinResize.cy, m_sizeCurrent.cx, m_sizeCurrent.cy, m_rectResize.left, m_rectResize.top, m_rectResize.right, m_rectResize.bottom);
        Log("  quick %d type %d esc %d ribbon %d floaty %d", m_bQuickCusomize, m_QuickType, m_bEscClose, m_pParentRibbonElement != 0, m_hwndConnectedFloaty != 0);
        (void)s;
    }
    void Windows(const char* what) {
        if (!m_hWnd) { Log("[%s] no window", what); return; }
        CRect w, c; ::GetWindowRect(m_hWnd, w); ::GetClientRect(m_hWnd, c); wchar_t cls[80] = L"", text[80] = L""; ::GetClassNameW(m_hWnd, cls, 80); ::GetWindowTextW(m_hWnd, text, 80);
        WNDCLASSW wc{}; GetClassInfoW(AfxGetInstanceHandle(), cls, &wc);
        Log("[%s] rect %d,%d,%d,%d client %dx%d style %x ex %x class %.4ls(style %x bg %d cursor %d) text '%ls' owner %s visible %d active %d", what, w.left, w.top, w.right, w.bottom, c.right, c.bottom, GetStyle(), GetExStyle(), cls, wc.style, wc.hbrBackground != 0, wc.hCursor != 0, text, NameOf(::GetWindow(m_hWnd, GW_OWNER)).c_str(), ::IsWindowVisible(m_hWnd), CMFCPopupMenu::GetActiveMenu() == this);
        for (HWND h = ::GetWindow(m_hWnd, GW_CHILD); h; h = ::GetWindow(h, GW_HWNDNEXT)) { CRect r; ::GetWindowRect(h, r); ::MapWindowPoints(0, m_hWnd, (POINT*)&r, 2); Log("  child %ls id %d rect %d,%d,%d,%d style %x ex %x", L"", ::GetDlgCtrlID(h), r.left, r.top, r.right, r.bottom, ::GetWindowLong(h, GWL_STYLE), ::GetWindowLong(h, GWL_EXSTYLE)); }
        auto& bar = SpyBar::of(*GetMenuBar());
        Log("  bar: offset %d maxw %d minw %d track %d incmd %d palette %d rows %d drop %d page %d firstclick %d firstmove %d hot %d highlighted %d sidebar %d locked %d default %d related %d scrollmode %d allshown %d owner %s", bar.m_iOffset, bar.m_iMaxWidth, bar.m_iMinWidth, bar.m_bTrackMode, bar.m_bInCommand, bar.m_bPaletteMode, bar.m_bPaletteRows, bar.m_bDropDownListMode, bar.m_nDropDownPageSize, bar.m_bFirstClick, bar.m_bFirstMove, bar.m_iHot, bar.m_iHighlighted, bar.m_bDisableSideBarInXPMode, bar.m_bLocked, bar.m_uiDefaultMenuCmdId, bar.m_pRelatedToolbar != 0, bar.m_bInScrollMode, bar.m_bAreAllCommandsShown, bar.GetOwner() ? NameOf(bar.GetOwner()->GetSafeHwnd()).c_str() : "none");
        for (int i = 0; i < bar.GetCount(); ++i) { auto* b = bar.GetButton(i); CRect r = b->Rect(); Log("   item %d id %d '%ls' style %x %d,%d,%d,%d", i, (int)b->m_nID, (LPCWSTR)b->m_strText, b->m_nStyle, r.left, r.top, r.right, r.bottom); }
    }
};

inline bool g_logButtons = true;
struct SpyButton : CMFCToolBarMenuButton {
    DECLARE_SERIAL(SpyButton)
    using CMFCToolBarMenuButton::m_pPopupMenu; using CMFCToolBarMenuButton::m_bMenuMode; using CMFCToolBarMenuButton::m_bToBeClosed; using CMFCToolBarMenuButton::m_bClickedOnMenu; using CMFCToolBarMenuButton::m_rectArrow; using CMFCToolBarMenuButton::m_rectButton; using CMFCToolBarMenuButton::m_listCommands; using CMFCToolBarMenuButton::m_bDrawDownArrow; using CMFCToolBarMenuButton::m_bShowAtRightSide; using CMFCToolBarMenuButton::m_bMenuOnly; using CMFCToolBarMenuButton::m_pWndMessage; using CMFCToolBarMenuButton::m_bHorz; using CMFCToolBarMenuButton::GetTextHorzOffsets; using CMFCToolBarMenuButton::DrawMenuItem; using CMFCToolBarMenuButton::DrawDocumentIcon; using CMFCToolBarMenuButton::m_uiTearOffBarID; using CMFCToolBarMenuButton::m_bIsRadio;
    using CMFCToolBarButton::m_pWndParent;
    SpyButton() {} SpyButton(UINT i, HMENU m, int img, LPCTSTR t) : CMFCToolBarMenuButton(i, m, img, t) {}
    std::string N() const { char b[80]; sprintf(b, "btn '%ls'", (LPCWSTR)m_strText); return b; }
    BOOL OpenPopupMenu(CWnd* w) override { if (!g_logButtons) return CMFCToolBarMenuButton::OpenPopupMenu(w); BOOL r; { CALL("%s.OpenPopupMenu(%s)", N().c_str(), w ? NameOf(w->m_hWnd).c_str() : "null"); r = CMFCToolBarMenuButton::OpenPopupMenu(w); } Log("%s.OpenPopupMenu = %d", N().c_str(), r); return r; }
    BOOL OnClick(CWnd* w, BOOL d) override { BOOL r; { CALL("%s.OnClick(%s,%d)", N().c_str(), w ? NameOf(w->m_hWnd).c_str() : "null", d); r = CMFCToolBarMenuButton::OnClick(w, d); } Log("%s.OnClick = %d", N().c_str(), r); return r; }
    void OnCancelMode() override { CALL("%s.OnCancelMode popup %d", N().c_str(), m_pPopupMenu != 0); CMFCToolBarMenuButton::OnCancelMode(); }
    CMFCPopupMenu* CreatePopupMenu() override;
    void OnAfterCreatePopupMenu() override { Log("%s.OnAfterCreatePopupMenu popup %d hwnd %d", N().c_str(), m_pPopupMenu != 0, m_pPopupMenu && m_pPopupMenu->m_hWnd); }
    BOOL IsEmptyMenuAllowed() const override { Log("%s.IsEmptyMenuAllowed", N().c_str()); return empty; }
    HMENU CreateMenu() const override { CALL("%s.CreateMenu", N().c_str()); return CMFCToolBarMenuButton::CreateMenu(); }
    void SaveBarState() override { CALL("%s.SaveBarState", N().c_str()); CMFCToolBarMenuButton::SaveBarState(); }
    void CreateFromMenu(HMENU m) override { if (g_logFrom) Log("%s.CreateFromMenu", N().c_str()); CMFCToolBarMenuButton::CreateFromMenu(m); }
    void OnChangeParentWnd(CWnd* w) override { CMFCToolBarMenuButton::OnChangeParentWnd(w); }
    static inline bool g_logFrom = false; static inline BOOL empty = FALSE;
};
IMPLEMENT_SERIAL(SpyButton, CMFCToolBarMenuButton, 1)
// A popup whose submenus are spies as well.
inline int g_level = 0;
struct TreePopup : SpyPopup {
    explicit TreePopup(const char* n) : SpyPopup(n) {}
    BOOL Create(CWnd* w, int x, int y, HMENU m, BOOL lock, BOOL own) override { BOOL r; { CALL("%s.Create(%s,%d,%d,menu %d,%d,%d)", name.c_str(), w ? NameOf(w->m_hWnd).c_str() : "null", x, y, m != 0, lock, own); r = SpyPopup::Create(w, x, y, m, lock, own); } Log("%s.Create = %d", name.c_str(), r); return r; }
    BOOL InitMenuBar() override {
        BOOL r = SpyPopup::InitMenuBar(); auto& bar = *CMFCPopupMenu::GetMenuBar();
        const bool quiet = g_quiet; g_quiet = true; for (int i = 0; i < bar.GetCount(); ++i) if (auto* b = DYNAMIC_DOWNCAST(CMFCToolBarMenuButton, bar.GetButton(i)); b && !b->IsKindOf(RUNTIME_CLASS(SpyButton)) && !(b->m_nStyle & TBBS_SEPARATOR)) { SpyButton c; c.CopyFrom(*b); bar.RemoveButton(i); bar.InsertButton(c, i); }
        struct A : CMFCPopupMenuBar { using CMFCPopupMenuBar::AdjustLocations; }; static_cast<A&>(bar).AdjustLocations(); g_quiet = quiet; Names()[bar.m_hWnd] = name + ".bar"; return r;
    }
};
inline CMFCPopupMenu* SpyButton::CreatePopupMenu() { Log("%s.CreatePopupMenu", N().c_str()); char b[80]; sprintf(b, "sub(%ls)", (LPCWSTR)m_strText); return new TreePopup(b); }
struct SpyApp : CWinAppEx {
    BOOL InitInstance() override { return TRUE; }
};
template<class Base = CFrameWndEx> struct SpyFrameT : Base {
    CMFCMenuBar menuBar; BOOL allow = TRUE;
    BOOL OnShowPopupMenu(CMFCPopupMenu* p) override { CALL("frame.OnShowPopupMenu(%d) hwnd %d visible %d active %d count %d", p != 0, p && p->m_hWnd, p && p->IsWindowVisible(), p && CMFCPopupMenu::GetActiveMenu() == p, p ? p->GetMenuItemCount() : -1); return allow && Base::OnShowPopupMenu(p); }
    void OnClosePopupMenu(CMFCPopupMenu* p) override { CALL("frame.OnClosePopupMenu hwnd %d active %d", p && p->m_hWnd != 0, CMFCPopupMenu::GetActiveMenu() == p); Base::OnClosePopupMenu(p); }
    BOOL OnTearOffMenu(CMFCPopupMenu* p, CPane* b) override { CALL("frame.OnTearOffMenu"); return Base::OnTearOffMenu(p, b); }
    BOOL OnShowCustomizePane(CMFCPopupMenu* p, UINT i) override { CALL("frame.OnShowCustomizePane(%u)", i); return Base::OnShowCustomizePane(p, i); }
    BOOL OnDrawMenuImage(CDC* d, const CMFCToolBarMenuButton* b, const CRect& r) override { return Base::OnDrawMenuImage(d, b, r); }
    void OnDrawMenuLogo(CDC* d, CMFCPopupMenu* p, const CRect& r) override { Log("frame.OnDrawMenuLogo %d,%d,%d,%d", r.left, r.top, r.right, r.bottom); Base::OnDrawMenuLogo(d, p, r); }
    LRESULT WindowProc(UINT m, WPARAM w, LPARAM l) override { LogMessage("frame", m, w, l); Nest nest; return Base::WindowProc(m, w, l); }
    BOOL OnCmdMsg(UINT id, int code, void* extra, AFX_CMDHANDLERINFO* h) override {
        if (id > 100 && id < 200) { if (code == CN_UPDATE_COMMAND_UI) { ((CCmdUI*)extra)->Enable(id != 104); if (id == 103) ((CCmdUI*)extra)->SetCheck(1); return TRUE; } if (code == CN_COMMAND) { if (!h) Log("frame command %u", id); return TRUE; } }
        return Base::OnCmdMsg(id, code, extra, h);
    }
};
using SpyFrame = SpyFrameT<>;
inline void Pump(DWORD ms = 0) {
    const DWORD end = GetTickCount() + ms; MSG m;
    do {
        while (::PeekMessage(&m, 0, 0, 0, PM_NOREMOVE)) { if (m.message == WM_QUIT) return; AfxGetThread()->PumpMessage(); }
        AfxGetThread()->OnIdle(0); AfxGetThread()->OnIdle(1);
        if (ms) ::MsgWaitForMultipleObjects(0, 0, FALSE, 10, QS_ALLINPUT);
    } while (GetTickCount() < end);
}
inline HMENU SampleMenu(int depth = 2) {
    HMENU m = ::CreatePopupMenu();
    AppendMenuW(m, MF_STRING, 101, L"&One\tCtrl+O"); AppendMenuW(m, MF_STRING, 102, L"&Two longer text"); AppendMenuW(m, MF_SEPARATOR, 0, 0);
    AppendMenuW(m, MF_STRING, 103, L"T&hree"); AppendMenuW(m, MF_STRING, 104, L"&Disabled");
    if (depth > 0) AppendMenuW(m, MF_POPUP, (UINT_PTR)SampleMenu(depth - 1), L"&Sub");
    AppendMenuW(m, MF_STRING, 105, L"L&ast");
    return m;
}
inline void Section(const char* t) { g_depth = 0; printf("### %s\n", t); }
#define PROBE_MAIN() int main() { setvbuf(stdout, nullptr, _IONBF, 0); AfxWinInit(GetModuleHandle(0), 0, GetCommandLine(), 0); AfxOleInit(); theApp.SetRegistryKeyBase2(); Run(); fflush(stdout); ::TerminateProcess(::GetCurrentProcess(), 0); }
#define PROBE_APP struct App : SpyApp { void SetRegistryKeyBase2() { SetRegistryKey(L"ProbeAg3"); InitContextMenuManager(); InitKeyboardManager(); InitTooltipManager(); } } theApp;
inline SpyFrame* NewFrame(DWORD ex = 0) {
    CMFCPopupMenu::SetForceMenuFocus(TRUE);
    CMFCPopupMenu::SetAnimationType(CMFCPopupMenu::NO_ANIMATION); ::SetCursorPos(900, 700);
    auto* f = new SpyFrame; g_quiet = true; f->Create(nullptr, L"Frame", WS_OVERLAPPEDWINDOW, CRect(50, 50, 550, 450), nullptr, nullptr, ex); Names()[f->m_hWnd] = "frame"; AfxGetApp()->m_pMainWnd = f;
    f->ShowWindow(SW_SHOW); f->UpdateWindow(); f->SetForegroundWindow(); Pump(200); g_quiet = false; return f;
}
inline HMENU LongMenu(int n) { HMENU m = ::CreatePopupMenu(); for (int i = 0; i < n; ++i) { CString s; s.Format(L"Item %d", i); AppendMenuW(m, MF_STRING, 110 + i, s); } return m; }
inline void Geo(const char* what, CMFCPopupMenu& popup) {
    auto& p = SpyPopup::of(popup); if (!p.m_hWnd) { Log("%s: no window", what); return; }
    CRect w, c, b; ::GetWindowRect(p.m_hWnd, w); ::GetClientRect(p.m_hWnd, c); auto* bar = p.CMFCPopupMenu::GetMenuBar(); ::GetWindowRect(bar->m_hWnd, b); ::MapWindowPoints(0, p.m_hWnd, (POINT*)&b, 2);
    Log("%s: %d,%d,%d,%d cl %dx%d bar %d,%d,%d,%d loc %d,%d fin %dx%d drop %d shadow %d right %d%d h %d btn %d scroll %d sb %d up %d,%d,%d,%d dn %d,%d,%d,%d off %d", what, w.left, w.top, w.right, w.bottom, c.right, c.bottom, b.left, b.top, b.right, b.bottom, p.m_ptLocation.x, p.m_ptLocation.y, p.m_FinalSize.cx, p.m_FinalSize.cy, p.m_DropDirection, p.m_iShadowSize, p.m_bIsAnimRight, p.m_bIsAnimDown, p.m_nMenuBarHeight, p.m_iScrollBtnHeight, p.m_bScrollable, p.m_wndScrollBarVert.m_hWnd != 0,
        p.m_rectScrollUp.left, p.m_rectScrollUp.top, p.m_rectScrollUp.right, p.m_rectScrollUp.bottom, p.m_rectScrollDn.left, p.m_rectScrollDn.top, p.m_rectScrollDn.right, p.m_rectScrollDn.bottom, SpyBar::of(*bar).m_iOffset);
    if (p.m_bIsResizable) Log("   resize top %d min %dx%d cur %dx%d rc %d,%d,%d,%d", p.m_bIsResizeBarOnTop, p.m_sizeMinResize.cx, p.m_sizeMinResize.cy, p.m_sizeCurrent.cx, p.m_sizeCurrent.cy, p.m_rectResize.left, p.m_rectResize.top, p.m_rectResize.right, p.m_rectResize.bottom);
}
inline CPoint ItemPoint(CMFCPopupMenu& p, int i) { auto* b = p.GetMenuBar()->GetButton(i); CPoint c = b->Rect().CenterPoint(); p.GetMenuBar()->ClientToScreen(&c); return c; }
inline void Hover(CMFCPopupMenu& p, int i, int ms = 100) { CPoint c = ItemPoint(p, i); ::SetCursorPos(c.x - 3, c.y); Pump(30); ::SetCursorPos(c.x, c.y); Pump(ms); }
inline void Mouse(DWORD flags) { INPUT in{}; in.type = INPUT_MOUSE; in.mi.dwFlags = flags; ::SendInput(1, &in, sizeof in); Pump(30); }
inline void Click() { Mouse(MOUSEEVENTF_LEFTDOWN); Mouse(MOUSEEVENTF_LEFTUP); }
inline void Key(WORD k) { INPUT in[2]{}; in[0].type = in[1].type = INPUT_KEYBOARD; in[0].ki.wVk = in[1].ki.wVk = k; in[1].ki.dwFlags = KEYEVENTF_KEYUP; ::SendInput(2, in, sizeof *in); Pump(30); }
inline CMFCPopupMenu* SubOf(CMFCPopupMenu& p, int i) { return (DYNAMIC_DOWNCAST(CMFCToolBarMenuButton, p.GetMenuBar()->GetButton(i)))->GetPopupMenu(); }
#define R4(r) (int)(r).left, (int)(r).top, (int)(r).right, (int)(r).bottom
template<class Base> struct SpyManagerT : Base {
    static inline bool on = true;
#define V(...) if (on) Log(__VA_ARGS__)
    void OnDrawMenuBorder(CDC* d, CMFCPopupMenu* p, CRect r) override { V("vm.OnDrawMenuBorder %d,%d,%d,%d", R4(r)); Base::OnDrawMenuBorder(d, p, r); }
    void OnDrawMenuShadow(CDC* d, const CRect& r, const CRect& x, int n, int a, int b, CBitmap* c, CBitmap* e, BOOL k) override { V("vm.OnDrawMenuShadow client %d,%d,%d,%d exclude %d,%d,%d,%d depth %d min %d max %d %d%d rtl %d", R4(r), R4(x), n, a, b, c && c->m_hObject, e && e->m_hObject, k); Base::OnDrawMenuShadow(d, r, x, n, a, b, c, e, k); }
    void OnDrawTearOffCaption(CDC* d, CRect r, BOOL a) override { V("vm.OnDrawTearOffCaption %d,%d,%d,%d active %d", R4(r), a); Base::OnDrawTearOffCaption(d, r, a); }
    void OnDrawMenuResizeBar(CDC* d, CRect r, int f) override { V("vm.OnDrawMenuResizeBar %d,%d,%d,%d flags %d", R4(r), f); Base::OnDrawMenuResizeBar(d, r, f); }
    void OnDrawMenuScrollButton(CDC* d, CRect r, BOOL dn, BOOL h, BOOL p, BOOL x) override { V("vm.OnDrawMenuScrollButton %d,%d,%d,%d down %d hi %d pressed %d disabled %d", R4(r), dn, h, p, x); Base::OnDrawMenuScrollButton(d, r, dn, h, p, x); }
    void OnFillBarBackground(CDC* d, CBasePane* b, CRect r, CRect c, BOOL n) override { V("vm.OnFillBarBackground %s %d,%d,%d,%d clip %d,%d,%d,%d nc %d", b ? b->GetRuntimeClass()->m_lpszClassName : "null", R4(r), R4(c), n); Base::OnFillBarBackground(d, b, r, c, n); }
    int GetPopupMenuBorderSize() const override { int r = Base::GetPopupMenuBorderSize(); return r; }
    void OnHighlightRarelyUsedMenuItems(CDC* d, CRect r) override { V("vm.OnHighlightRarelyUsedMenuItems %d,%d,%d,%d", R4(r)); Base::OnHighlightRarelyUsedMenuItems(d, r); }
#undef V
};
struct DcState { CDC* dc; void Print() { CRect c; int k = dc->GetClipBox(c); CPoint o = dc->GetViewportOrg(); Log("dc clip %d %d,%d,%d,%d org %d,%d type %d", k, R4(c), o.x, o.y, ::GetObjectType(dc->m_hDC)); } };
