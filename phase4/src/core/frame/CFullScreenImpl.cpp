// CFullScreenImpl: the full screen mode of the extended frames. The client area
// covers the monitor, the bars and panes are hidden, and a small floating
// toolbar offers the way back.

#define OPENMFC_APPCORE_IMPL

#include "detail/ClassTables.h"
#include "detail/FrameImplSupport.h"
#include "detail/MfccoreSupport.h"
#include "openmfc/afxmfc.h"

#include <algorithm>
#include <new>
#include <utility>
#include <vector>

extern "C" int MS_ABI impl__RemoveMiniFrame_CDockingManager__UEAAHPEAVCPaneFrameWnd___Z(CDockingManager*, void*);
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CDockSite__SAPEAUCRuntimeClass__XZ();
extern "C" void MS_ABI impl__GetPaneList_CDockingManager__QEAAXAEAVCObList__HPEAUCRuntimeClass__H_Z(
    CDockingManager*, CObList*, int, CRuntimeClass*, int);
extern "C" void MS_ABI impl__RemovePaneFromDockManager_CDockingManager__QEAAXPEAVCBasePane__HHH0_Z(
    CDockingManager*, CBasePane*, int, int, int, CBasePane*);

namespace {
constexpr auto DM_SHOW = static_cast<AFX_DOCK_METHOD>(3);
constexpr UINT closeText = 17025;      // IDS_AFXBARRES_FULLSCREEN_CLOSE
constexpr UINT barTitle = 17026;       // IDS_AFXBARRES_FULLSCREEN
constexpr UINT removeBar = WM_APP + 1;

// The command that ends the mode comes from a click on this toolbar, so the
// toolbar has to outlive it.
class FullScreenBar : public CMFCToolBar {
public:
    static FullScreenBar* Open(CFrameWnd& frame, UINT command) {
        auto* bar = new FullScreenBar;
        if (!bar->Create(&frame)) {
            delete bar;
            return nullptr;
        }
        CString text;
        text.LoadStringW(barTitle);
        bar->SetWindowTextW(text);
        text.LoadStringW(closeText);
        CMFCToolBarButton button(command, -1, text);
        button.m_bText = TRUE;
        button.m_bImage = FALSE;
        bar->InsertButton(button, -1);
        bar->EnableDocking(0);
        bar->AdjustSizeImmediate(TRUE);
        bar->FloatPane(CRect(100, 100, 101, 101), AFX_DOCK_METHOD(0), true);
        return bar;
    }
    void Close() {
        if (auto* mini = GetParentMiniFrame(TRUE)) ::ShowWindow(mini->m_hWnd, SW_HIDE);
        if (auto* manager = openmfc::detail::mfccore::DockingManagerForFrame(GetTopLevelFrame()))
            impl__RemoveMiniFrame_CDockingManager__UEAAHPEAVCPaneFrameWnd___Z(manager, GetParentMiniFrame(TRUE));
        ::PostMessageW(m_hWnd, removeBar, 0, 0);
    }

private:
    LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam) override {
        if (message != removeBar) return CMFCToolBar::WindowProc(message, wParam, lParam);
        auto* mini = GetParentMiniFrame(TRUE);
        auto* manager = mini ? openmfc::detail::mfccore::DockingManagerForFrame(GetTopLevelFrame()) : nullptr;
        if (mini) mini->RemovePane(this, FALSE, FALSE);
        if (manager) impl__RemovePaneFromDockManager_CDockingManager__QEAAXPEAVCBasePane__HHH0_Z(manager, this, FALSE, FALSE, FALSE, nullptr);
        DestroyWindow();
        return 0;
    }
    void PostNcDestroy() override { delete this; }
};

struct PaneState {
    HWND window;
    bool visible;
    bool docked;
};

// How the panes were before.
struct HiddenBars {
    const CFullScreenImpl* mode = nullptr;
    bool stateSaved = false;
    std::vector<PaneState> panes;
};
std::vector<HiddenBars>& Hidden() {
    static thread_local std::vector<HiddenBars> bars;
    return bars;
}

HiddenBars TakeHidden(const CFullScreenImpl* mode) {
    auto& all = Hidden();
    for (auto entry = all.begin(); entry != all.end(); ++entry) {
        if (entry->mode != mode) continue;
        auto bars = std::move(*entry);
        all.erase(entry);
        return bars;
    }
    return {};
}

CBasePane* PaneOf(HWND window) {
    auto* object = static_cast<CWnd*>(CWnd::FromHandlePermanent(window));
    return object && object->IsKindOf(RUNTIME_CLASS(CBasePane)) ? static_cast<CBasePane*>(object) : nullptr;
}

bool HasVisibleStyle(HWND window) { return (::GetWindowLongPtrW(window, GWL_STYLE) & WS_VISIBLE) != 0; }

bool IsShown(CBasePane* pane) {
    auto* mini = pane->GetParentMiniFrame(FALSE);
    return HasVisibleStyle(pane->m_hWnd) && (!mini || HasVisibleStyle(mini->m_hWnd));
}

bool IsAutoHidden(CBasePane* pane) {
    return pane->IsKindOf(RUNTIME_CLASS(CDockablePane)) && static_cast<CDockablePane*>(pane)->IsAutoHideMode();
}

// The panes of the docking manager, and bars that the frame places itself.
std::vector<HWND> Panes(CFrameWnd& frame, bool withMenu) {
    std::vector<HWND> panes;
    const auto add = [&](CBasePane* pane) {
        const HWND window = pane ? pane->m_hWnd : nullptr;
        if (!window || pane->IsKindOf(impl__GetThisClass_CDockSite__SAPEAUCRuntimeClass__XZ()) || pane->IsKindOf(RUNTIME_CLASS(CPaneDivider)) ||
            (!withMenu && pane->IsKindOf(RUNTIME_CLASS(CMFCMenuBar))) ||
            std::find(panes.begin(), panes.end(), window) != panes.end()) return;
        panes.push_back(window);
    };
    if (auto* manager = openmfc::detail::mfccore::DockingManagerForFrame(&frame)) {
        CObList list;
        impl__GetPaneList_CDockingManager__QEAAXAEAVCObList__HPEAUCRuntimeClass__H_Z(manager, &list, TRUE, nullptr, FALSE);
        for (auto position = list.GetHeadPosition(); position != nullptr;) add(static_cast<CBasePane*>(list.GetNext(position)));
    }
    for (HWND child = ::GetTopWindow(frame.m_hWnd); child; child = ::GetWindow(child, GW_HWNDNEXT)) add(PaneOf(child));
    return panes;
}

void SetRedraw(HWND window, bool redraw) {
    ::SendMessageW(window, WM_SETREDRAW, redraw, 0);
    if (redraw) ::RedrawWindow(window, nullptr, nullptr, RDW_INVALIDATE | RDW_ERASE | RDW_FRAME | RDW_ALLCHILDREN | RDW_UPDATENOW);
}

void Float(CBasePane& pane) {
    if (IsAutoHidden(&pane)) static_cast<CDockablePane&>(pane).SetAutoHideMode(FALSE, CBRS_ALIGN_ANY, nullptr, FALSE);
    if (!pane.IsKindOf(RUNTIME_CLASS(CPane)) || pane.IsKindOf(RUNTIME_CLASS(CMFCStatusBar)) ||
        pane.IsFloating() || !pane.CanFloat()) return;
    pane.FloatPane(CRect(300, 200, 500, 500), DM_SHOW, false);
}

void DockAgain(CBasePane* pane) {
    if (!pane || !pane->IsFloating()) return;
    if (pane->IsKindOf(RUNTIME_CLASS(CDockablePane))) static_cast<CDockablePane*>(pane)->DockToRecentPos();
    else if (pane->IsKindOf(RUNTIME_CLASS(CPane))) static_cast<CPane*>(pane)->DockToRecentPosition();
}

// The window rectangle whose client area covers the monitor of the frame.
CRect FullScreenRect(HWND frame) {
    MONITORINFO monitor{sizeof(monitor)};
    ::GetMonitorInfoW(::MonitorFromWindow(frame, MONITOR_DEFAULTTONEAREST), &monitor);
    RECT window{}, client{};
    ::GetWindowRect(frame, &window);
    ::GetClientRect(frame, &client);
    ::MapWindowPoints(frame, nullptr, reinterpret_cast<POINT*>(&client), 2);
    const RECT& screen = monitor.rcMonitor;
    return CRect(screen.left - (client.left - window.left), screen.top - (client.top - window.top),
                 screen.right + (window.right - client.right), screen.bottom + (window.bottom - client.bottom));
}

CWinAppEx* StateApp() {
    auto* app = AfxGetApp();
    return app && app->IsKindOf(RUNTIME_CLASS(CWinAppEx)) ? static_cast<CWinAppEx*>(app) : nullptr;
}

// A document without a view has nothing to show in full screen.
bool HasContents(CFrameWnd* frame) {
    if (!frame->IsKindOf(RUNTIME_CLASS(CMDIFrameWndEx))) return frame->IsKindOf(RUNTIME_CLASS(CFrameWndEx));
    auto* active = static_cast<CMDIFrameWndEx*>(frame)->MDIGetActive();
    if (!active || !active->IsKindOf(RUNTIME_CLASS(CMDIChildWndEx))) return true;
    return static_cast<CMDIChildWndEx*>(active)->GetActiveView() || static_cast<CMDIChildWndEx*>(active)->GetTabbedPane();
}
}

CFullScreenImpl::CFullScreenImpl(CFrameImpl* owner)
    : m_rectFullScreenWindow(0, 0, 0, 0), m_pwndFullScreenBar(nullptr), m_bFullScreen(FALSE), m_bShowMenu(TRUE),
      m_rectFramePrev(0, 0, 0, 0), m_pImpl(owner), m_uiFullScreenID(UINT(-1)), m_bTabsArea(TRUE) {}

CFullScreenImpl::~CFullScreenImpl() { TakeHidden(this); }

// Symbol: ??0CFullScreenImpl@@QEAA@PEAVCFrameImpl@@@Z
extern "C" void* MS_ABI impl___0CFullScreenImpl__QEAA_PEAVCFrameImpl___Z(void* pThis, void* pFrameImpl)
{
    const openmfc::detail::tables::InstallOnReturn installTable(pThis, openmfc::detail::tables::of::CFullScreenImpl);
    return ::new (pThis) CFullScreenImpl(static_cast<CFrameImpl*>(pFrameImpl));
}
// Symbol: ??1CFullScreenImpl@@UEAA@XZ
extern "C" void MS_ABI impl___1CFullScreenImpl__UEAA_XZ(void* pThis)
{
    if (pThis) static_cast<CFullScreenImpl*>(pThis)->CFullScreenImpl::~CFullScreenImpl();
}
// Symbol: ?OnGetMinMaxInfo@CFullScreenImpl@@QEAAXPEAUtagMINMAXINFO@@@Z
extern "C" void MS_ABI impl__OnGetMinMaxInfo_CFullScreenImpl__QEAAXPEAUtagMINMAXINFO___Z(void* pThis, MINMAXINFO* lpMMI)
{
    const auto& self = *static_cast<CFullScreenImpl*>(pThis);
    if (!lpMMI || !self.m_bFullScreen) return;
    const POINT size{self.m_rectFullScreenWindow.Width(), self.m_rectFullScreenWindow.Height()};
    lpMMI->ptMaxSize = lpMMI->ptMaxTrackSize = size;
}
// Symbol: ?UndockAndHidePanes@CFullScreenImpl@@IEAAXPEAVCFrameWnd@@@Z
extern "C" void MS_ABI impl__UndockAndHidePanes_CFullScreenImpl__IEAAXPEAVCFrameWnd___Z(void* pThis, void* pFrame)
{
    auto* frame = static_cast<CFrameWnd*>(pFrame);
    if (!frame || !frame->m_hWnd) return;
    const bool withMenu = !static_cast<CFullScreenImpl*>(pThis)->m_bShowMenu;
    // Floating and hiding calls the application, so windows are looked up again each time.
    for (HWND window : Panes(*frame, withMenu)) {
        if (auto* pane = PaneOf(window)) Float(*pane);
        if (auto* pane = PaneOf(window)) pane->ShowPane(FALSE, FALSE, FALSE);
    }
}
// Symbol: ?ShowFullScreen@CFullScreenImpl@@QEAAXPEAVCFrameWnd@@@Z
extern "C" void MS_ABI impl__ShowFullScreen_CFullScreenImpl__QEAAXPEAVCFrameWnd___Z(void* pThis, void* pFrame)
{
    auto* self = static_cast<CFullScreenImpl*>(pThis);
    auto* frame = static_cast<CFrameWnd*>(pFrame);
    auto* app = StateApp();
    if (!self || !frame || !app || self->m_uiFullScreenID == UINT(-1) || !HasContents(frame)) return;
    const HWND window = frame->m_hWnd;
    if (!::IsWindow(window)) return;

    SetRedraw(window, false);
    ::GetWindowRect(window, self->m_rectFramePrev);
    self->m_strRegSection = app->GetRegistryBase();
    const bool hasRegistry = app->m_pszRegistryKey && app->m_pszProfileName;
    HiddenBars hidden{self, hasRegistry && app->SaveState(self->m_strRegSection, self->m_pImpl), {}};
    for (HWND pane : Panes(*frame, !self->m_bShowMenu))
        hidden.panes.push_back({pane, IsShown(PaneOf(pane)), PaneOf(pane)->IsDocked() != FALSE});
    Hidden().push_back(std::move(hidden));
    impl__UndockAndHidePanes_CFullScreenImpl__IEAAXPEAVCFrameWnd___Z(self, frame);

    self->m_rectFullScreenWindow = FullScreenRect(window);
    self->m_bFullScreen = TRUE;
    const CRect& bounds = self->m_rectFullScreenWindow;
    ::SetWindowPos(window, nullptr, bounds.left, bounds.top, bounds.Width(), bounds.Height(), SWP_NOZORDER);
    self->m_pwndFullScreenBar = FullScreenBar::Open(*frame, self->m_uiFullScreenID);
    SetRedraw(window, true);
    frame->SetFocus();
}
// Symbol: ?RestoreState@CFullScreenImpl@@QEAAXPEAVCFrameWnd@@@Z
extern "C" void MS_ABI impl__RestoreState_CFullScreenImpl__QEAAXPEAVCFrameWnd___Z(void* pThis, void* pFrame)
{
    auto* self = static_cast<CFullScreenImpl*>(pThis);
    auto* frame = static_cast<CFrameWnd*>(pFrame);
    if (!frame || !self->m_bFullScreen) return;
    const HWND window = frame->m_hWnd;
    if (!::IsWindow(window)) return;

    SetRedraw(window, false);
    if (auto* bar = std::exchange(self->m_pwndFullScreenBar, nullptr)) static_cast<FullScreenBar*>(bar)->Close();
    self->m_bFullScreen = FALSE;
    const CRect previous = self->m_rectFramePrev;
    ::SetWindowPos(window, nullptr, previous.left, previous.top, previous.Width(), previous.Height(), SWP_NOZORDER);

    const auto hidden = TakeHidden(self);
    for (const auto& state : hidden.panes) if (state.docked) DockAgain(PaneOf(state.window));
    // The registry has the rest. An application can switch saving off.
    auto* app = StateApp();
    if (app && hidden.stateSaved) app->LoadState(self->m_strRegSection, self->m_pImpl);
    for (const auto& state : hidden.panes) {
        auto* pane = PaneOf(state.window);
        if (pane && !IsAutoHidden(pane) && IsShown(pane) != state.visible) pane->ShowPane(state.visible, FALSE, FALSE);
    }
    // Loading the state also places the frame.
    ::SetWindowPos(window, nullptr, previous.left, previous.top, previous.Width(), previous.Height(), SWP_NOZORDER);
    frame->RecalcLayout();
    SetRedraw(window, true);
}
// Symbol: ?ShowFullScreen@CFullScreenImpl@@QEAAXXZ
extern "C" void MS_ABI impl__ShowFullScreen_CFullScreenImpl__QEAAXXZ(void* pThis)
{
    auto* self = static_cast<CFullScreenImpl*>(pThis);
    auto* frame = self ? openmfc::detail::frame::GetOwner(self->m_pImpl) : nullptr;
    if (!frame) return;
    if (self->m_bFullScreen)
        impl__RestoreState_CFullScreenImpl__QEAAXPEAVCFrameWnd___Z(self, frame);
    else
        impl__ShowFullScreen_CFullScreenImpl__QEAAXPEAVCFrameWnd___Z(self, frame);
}
