// CFullScreenImpl — OpenMFC implementation.
// Sources: global_cfullscreenimpl.cpp

#include "detail/FrameImplSupport.h"
#include "detail/CFullScreenImplSupport.h"
#include "detail/ClassTables.h"

CFullScreenImpl::CFullScreenImpl(CFrameImpl* owner)
    : m_rectFullScreenWindow(0, 0, 0, 0), m_pwndFullScreenBar(nullptr), m_bFullScreen(FALSE), m_bShowMenu(TRUE),
      m_rectFramePrev(0, 0, 0, 0), m_pImpl(owner), m_uiFullScreenID(UINT(-1)), m_bTabsArea(TRUE) {}

CFullScreenImpl::~CFullScreenImpl() {
    if (auto* owner = openmfc::detail::frame::GetOwner(m_pImpl)) g_fullScreenState.erase(owner);
}

// Symbol: ??0CFullScreenImpl@@QEAA@PEAVCFrameImpl@@@Z
extern "C" void* MS_ABI impl___0CFullScreenImpl__QEAA_PEAVCFrameImpl___Z(void* pThis, void* pFrameImpl) {
    const openmfc::detail::tables::InstallOnReturn installTable(pThis, openmfc::detail::tables::of::CFullScreenImpl);
    return ::new (pThis) CFullScreenImpl(static_cast<CFrameImpl*>(pFrameImpl));
}
// Symbol: ??1CFullScreenImpl@@UEAA@XZ
extern "C" void MS_ABI impl___1CFullScreenImpl__UEAA_XZ(void* pThis) {
    if (pThis) static_cast<CFullScreenImpl*>(pThis)->CFullScreenImpl::~CFullScreenImpl();
}
// Symbol: ?OnGetMinMaxInfo@CFullScreenImpl@@QEAAXPEAUtagMINMAXINFO@@@Z
extern "C" void MS_ABI impl__OnGetMinMaxInfo_CFullScreenImpl__QEAAXPEAUtagMINMAXINFO___Z(void* pThis, MINMAXINFO* lpMMI)
{
    CFullScreenImpl* self = reinterpret_cast<CFullScreenImpl*>(pThis);
    if (!lpMMI) return;
    if (self->m_bFullScreen)
    {
        lpMMI->ptMaxSize.x      = self->m_rectFullScreenWindow.Width();
        lpMMI->ptMaxSize.y      = self->m_rectFullScreenWindow.Height();
        lpMMI->ptMaxTrackSize.x = lpMMI->ptMaxSize.x;
        lpMMI->ptMaxTrackSize.y = lpMMI->ptMaxSize.y;
    }
}
// Symbol: ?UndockAndHidePanes@CFullScreenImpl@@IEAAXPEAVCFrameWnd@@@Z
extern "C" void MS_ABI impl__UndockAndHidePanes_CFullScreenImpl__IEAAXPEAVCFrameWnd___Z(void* pThis, void* pFrame)
{
    if (!pFrame) return;

    HWND hWnd = FrameHwnd(pFrame);
    if (!hWnd || !::IsWindow(hWnd)) return;

    auto& st = g_fullScreenState[pFrame];
    if (st.menuStored) {
        return; // already saved/hid for this frame instance
    }

    if (pThis)
    {
        CFullScreenImpl* self = reinterpret_cast<CFullScreenImpl*>(pThis);
        // Preserve and optionally hide the frame menu.
        if (self->m_bShowMenu)
        {
            st.menu = ::GetMenu(hWnd);
            if (st.menu)
            {
                st.menuStored = true;
                ::SetMenu(hWnd, NULL);
                ::DrawMenuBar(hWnd);
                st.menuStored = true;
            }
        }
    }

    HidePanesContext ctx{hWnd, &st};
    ::EnumChildWindows(hWnd, HidePanesEnumProc, reinterpret_cast<LPARAM>(&ctx));

    if (!st.hiddenBars.empty() && !st.menuStored)
    {
        st.menuStored = true; // ensure cleanup path is still symmetric when no menu exists
    }
}
// Symbol: ?ShowFullScreen@CFullScreenImpl@@QEAAXPEAVCFrameWnd@@@Z
extern "C" void MS_ABI impl__ShowFullScreen_CFullScreenImpl__QEAAXPEAVCFrameWnd___Z(void* pThis, void* pFrame)
{
    CFullScreenImpl* self = reinterpret_cast<CFullScreenImpl*>(pThis);
    if (!self || !pFrame || self->m_bFullScreen || self->m_uiFullScreenID == UINT(-1)) return;
    auto* app = AfxGetApp();
    if (!app || !app->IsKindOf(RUNTIME_CLASS(CWinAppEx))) return;
    auto* frame = static_cast<CFrameWnd*>(pFrame);
    if (frame->IsKindOf(RUNTIME_CLASS(CMDIFrameWndEx))) {
        auto* active = static_cast<CMDIFrameWndEx*>(frame)->MDIGetActive();
        if (active && active->IsKindOf(RUNTIME_CLASS(CMDIChildWndEx))) {
            auto* child = static_cast<CMDIChildWndEx*>(active);
            if (!child->GetActiveView() && !child->GetTabbedPane()) return;
        }
    } else if (!frame->IsKindOf(RUNTIME_CLASS(CFrameWndEx))) {
        return;
    }

    HWND hWnd = FrameHwnd(pFrame);
    if (!hWnd || !::IsWindow(hWnd)) return;

    // Remember the current frame rectangle so RestoreState can undo.
    ::GetWindowRect(hWnd, self->m_rectFramePrev);

    // Full-screen area = the monitor the frame currently sits on.
    HMONITOR hMon = ::MonitorFromWindow(hWnd, MONITOR_DEFAULTTONEAREST);
    MONITORINFO mi;
    mi.cbSize = sizeof(mi);
    if (hMon && ::GetMonitorInfo(hMon, &mi))
        self->m_rectFullScreenWindow = mi.rcMonitor;
    else
        ::SetRect(self->m_rectFullScreenWindow, 0, 0,
                  ::GetSystemMetrics(SM_CXSCREEN), ::GetSystemMetrics(SM_CYSCREEN));

    self->m_bFullScreen = TRUE;

    // Undock/hide panes, then stretch the frame across the whole monitor.
    impl__UndockAndHidePanes_CFullScreenImpl__IEAAXPEAVCFrameWnd___Z(pThis, pFrame);

    const CRect& r = self->m_rectFullScreenWindow;
    ::SetWindowPos(hWnd, HWND_TOP, r.left, r.top, r.Width(), r.Height(),
                   SWP_FRAMECHANGED | SWP_NOOWNERZORDER);
}
// Symbol: ?RestoreState@CFullScreenImpl@@QEAAXPEAVCFrameWnd@@@Z
extern "C" void MS_ABI impl__RestoreState_CFullScreenImpl__QEAAXPEAVCFrameWnd___Z(void* pThis, void* pFrame)
{
    CFullScreenImpl* self = reinterpret_cast<CFullScreenImpl*>(pThis);
    if (!self->m_bFullScreen) return;  // not in full screen

    self->m_bFullScreen = FALSE;

    HWND hWnd = FrameHwnd(pFrame);
    if (!hWnd || !::IsWindow(hWnd)) return;

    const CRect& r = self->m_rectFramePrev;
    ::SetWindowPos(hWnd, NULL, r.left, r.top, r.Width(), r.Height(),
                   SWP_NOZORDER | SWP_NOOWNERZORDER | SWP_FRAMECHANGED);

    auto it = g_fullScreenState.find(pFrame);
    if (it != g_fullScreenState.end())
    {
        if (it->second.menuStored && it->second.menu)
        {
            ::SetMenu(hWnd, it->second.menu);
            ::DrawMenuBar(hWnd);
        }

        for (HWND hwnd : it->second.hiddenBars)
        {
            if (hwnd && ::IsWindow(hwnd))
            {
                ::ShowWindow(hwnd, SW_SHOW);
            }
        }
        g_fullScreenState.erase(it);
    }
}
// Symbol: ?ShowFullScreen@CFullScreenImpl@@QEAAXXZ
extern "C" void MS_ABI impl__ShowFullScreen_CFullScreenImpl__QEAAXXZ(void* pThis)
{
    auto* self = static_cast<CFullScreenImpl*>(pThis);
    if (!self) return;
    auto* pFrame = openmfc::detail::frame::GetOwner(self->m_pImpl);
    if (!pFrame) return;
    if (self->m_bFullScreen)
        impl__RestoreState_CFullScreenImpl__QEAAXPEAVCFrameWnd___Z(pThis, pFrame);
    else
        impl__ShowFullScreen_CFullScreenImpl__QEAAXPEAVCFrameWnd___Z(pThis, pFrame);
}

// CFullScreenImpl's MSVC-layout vtable: defined here, next to the
// implementations it points at.
namespace openmfc { namespace detail { namespace cfullscreenimpl {
extern void* const g_CFullScreenImpl_vtbl[1] = { reinterpret_cast<void*>(&vdtor_Cfullscreenimpl) };
} } }
