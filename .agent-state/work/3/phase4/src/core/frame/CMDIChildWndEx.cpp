// CMDIChildWndEx: a document window with its own docking manager, which can be
// shown as a tab of the main frame, on the taskbar, or hold a dockable pane.

#define OPENMFC_APPCORE_IMPL

#include "detail/CbarcoreSupport.h"
#include "detail/MfccoreSupport.h"
#include "detail/Frame01MsgmapSupport.h"
#include "detail/FrameImplSupport.h"
#include "detail/FrameLifetimeSupport.h"
#include "detail/MDIClientSupport.h"
#include "detail/PaneContainerLayout.h"
#include "detail/VirtualCall.h"

#include "openmfc/afxwin.h"
#include "openmfc/afxole.h"
#include "openmfc/afxmfc.h"

#include <algorithm>
namespace Gdiplus {     // its headers use them without a namespace
using std::max;
using std::min;
}
#include <dwmapi.h>
#include <gdiplus.h>
#include <shobjidl.h>

#include <new>
#include <optional>
#include <string>
#include <utility>
#include <vector>

// CWnd, CFrameWnd and the MDI classes
extern "C" void MS_ABI impl__SetActiveTab_CMDIClientAreaWnd__QEAAXPEAUHWND_____Z(void*, HWND);
extern "C" __int64 MS_ABI impl__Default_CWnd__IEAA_JXZ(CWnd* pThis);
extern "C" const wchar_t* MS_ABI impl__AfxRegisterWndClass__YAPEB_WIPEAUHICON____PEAUHBRUSH____0_Z(UINT, HCURSOR, HBRUSH, HICON);
extern "C" CFrameWnd* MS_ABI impl__GetTopLevelFrame_CWnd__QEBAPEAVCFrameWnd__XZ(const CWnd* pThis);
extern "C" void MS_ABI impl__OnSysCommand_CFrameWnd__IEAAXI_J_Z(CFrameWnd* pThis, unsigned int nID, __int64 lParam);
extern "C" int MS_ABI impl__OnCreateHelper_CFrameWnd__IEAAHPEAUtagCREATESTRUCTW__PEAUCCreateContext___Z(
    CFrameWnd* pThis, CREATESTRUCTW* pcs, CCreateContext* pContext);
extern "C" void MS_ABI impl__OnDestroy_CFrameWnd__IEAAXXZ(CFrameWnd* pThis);
extern "C" int MS_ABI impl__PreCreateWindow_CMDIChildWnd__UEAAHAEAUtagCREATESTRUCTW___Z(CMDIChildWnd* pThis, CREATESTRUCTW& cs);
extern "C" int MS_ABI impl__PreTranslateMessage_CMDIChildWnd__UEAAHPEAUtagMSG___Z(CMDIChildWnd* pThis, MSG* pMsg);
extern "C" void MS_ABI impl__ActivateFrame_CMDIChildWnd__UEAAXH_Z(CMDIChildWnd* pThis, int nCmdShow);
extern "C" void MS_ABI impl__OnMDIActivate_CMDIChildWnd__IEAAXHPEAVCWnd__0_Z(
    CMDIChildWnd* pThis, int bActivate, CWnd* pActivateWnd, CWnd* pDeactivateWnd);
extern "C" void MS_ABI impl__OnSize_CMDIChildWnd__IEAAXIHH_Z(CMDIChildWnd* pThis, unsigned int nType, int cx, int cy);
extern "C" int MS_ABI impl__UpdateClientEdge_CMDIChildWnd__IEAAHPEAUtagRECT___Z(CMDIChildWnd* pThis, RECT* lpRect);
extern "C" CMDIFrameWnd* MS_ABI impl__GetMDIFrame_CMDIChildWnd__QEAAPEAVCMDIFrameWnd__XZ(CMDIChildWnd* pThis);
extern "C" int impl__m_bDisableSetRedraw_CMDIFrameWndEx__2HA;
extern "C" void MS_ABI impl__ShowPane_CMDIFrameWndEx__QEAAXPEAVCBasePane__HHH_Z(CMDIFrameWndEx*, CBasePane*, int, int, int);
extern "C" int MS_ABI impl__GetRegisteredWithTaskBarMDIChildCount_CMDIFrameWndEx__QEAAHXZ(CMDIFrameWndEx*);
extern "C" void MS_ABI impl__UpdateTabs_CMDIClientAreaWnd__QEAAXH_Z(void*, int);
extern "C" void* MS_ABI impl__FindNextRegisteredWithTaskbarMDIChild_CMDIClientAreaWnd__QEAAPEAVCMDIChildWndEx__PEAV2__Z(void*, void*);

// CFrameImpl
extern "C" void MS_ABI impl__AddFrame_CFrameImpl__SAXPEAVCFrameWnd___Z(CFrameWnd* pFrame);
extern "C" void MS_ABI impl__RemoveFrame_CFrameImpl__SAXPEAVCFrameWnd___Z(CFrameWnd* pFrame);
extern "C" void MS_ABI impl__OnChangeVisualManager_CFrameImpl__QEAAXXZ(void* pThis);
extern "C" void MS_ABI impl__OnLButtonDown_CFrameImpl__IEAAXVCPoint___Z(void*, long long);
extern "C" void MS_ABI impl__OnLButtonUp_CFrameImpl__IEAAXVCPoint___Z(void*, long long);
extern "C" void MS_ABI impl__OnMouseMove_CFrameImpl__IEAAXVCPoint___Z(void*, long long);
extern "C" int MS_ABI impl__OnNcActivate_CFrameImpl__IEAAHH_Z(void*, int);
extern "C" UINT MS_ABI impl__OnNcHitTest_CFrameImpl__IEAAIVCPoint___Z(void*, long long);
extern "C" void MS_ABI impl__OnNcMouseMove_CFrameImpl__IEAAXIVCPoint___Z(void*, UINT, long long);
extern "C" int MS_ABI impl__OnNcPaint_CFrameImpl__IEAAHXZ(void*);
extern "C" void MS_ABI impl__OnSetText_CFrameImpl__IEAAXPEB_W_Z(void*, const wchar_t*);

// CDockingManager and its panes
extern "C" int MS_ABI impl__Create_CDockingManager__QEAAHPEAVCFrameWnd___Z(CDockingManager*, CFrameWnd*);
extern "C" int MS_ABI impl__AddPane_CDockingManager__QEAAHPEAVCBasePane__HHH_Z(
    CDockingManager* pThis, CBasePane* pPane, int bTail, int bAutoHide, int bInsertForOuterEdge);
extern "C" int MS_ABI impl__InsertPane_CDockingManager__QEAAHPEAVCBasePane__0H_Z(
    CDockingManager* pThis, CBasePane* pControlBar, CBasePane* pTarget, int bAfter);
extern "C" int MS_ABI impl__DockPaneLeftOf_CDockingManager__QEAAHPEAVCPane__0_Z(CDockingManager* pThis, CPane* pBarToDock, CPane* pBar);
extern "C" int MS_ABI impl__SendMessageToMiniFrames_CDockingManager__QEAAHI_K_J_Z(CDockingManager*, UINT, WPARAM, LPARAM);
extern "C" void MS_ABI impl__RemovePaneFromDockManager_CDockingManager__QEAAXPEAVCBasePane__HHH0_Z(
    CDockingManager* pThis, CBasePane* pPane, int bDestroy, int bAdjustLayout, int bAutoHide, CBasePane* pBarReplacement);
extern "C" void MS_ABI impl__SetPrintPreviewMode_CDockingManager__QEAAXHPEAUCPrintPreviewState___Z(CDockingManager*, int, CPrintPreviewState*);
extern "C" void MS_ABI impl__AddHiddenMDITabbedBar_CDockingManager__QEAAXPEAVCDockablePane___Z(CDockingManager*, CDockablePane*);
extern "C" void MS_ABI impl__RemoveHiddenMDITabbedBar_CDockingManager__QEAAXPEAVCDockablePane___Z(CDockingManager*, CDockablePane*);
extern "C" void* MS_ABI impl__GetParentTabbedPane_CBasePane__QEBAPEAVCBaseTabbedPane__XZ(const CBasePane*);
extern "C" void* MS_ABI impl__GetDefaultPaneDivider_CDockablePane__QEBAPEAVCPaneDivider__XZ(const CDockablePane*);
extern "C" void MS_ABI impl__SetDefaultPaneDivider_CDockablePane__QEAAXPEAUHWND_____Z(CDockablePane*, HWND);
extern "C" void MS_ABI impl__EnableGripper_CDockablePane__UEAAXH_Z(CDockablePane*, int);
extern "C" void MS_ABI impl__OnBeforeChangeParent_CPane__UEAAXPEAVCWnd__H_Z(CPane*, CWnd*, int);
extern "C" int MS_ABI impl__OnShowControlBarMenu_CPane__UEAAHVCPoint___Z(CPane*, long long);

extern "C" int impl__m_bEnableFloatingBars_CMDIChildWndEx__2HA;

// Taskbar
extern "C" unsigned int impl__AFX_WM_AFTER_TASKBAR_ACTIVATE__3IA;
extern "C" unsigned int impl__AFX_WM_CHANGEVISUALMANAGER__3IA;
extern "C" std::uint32_t impl__m_dwDefaultTaskbarTabPropertyFlags_CMDIChildWndEx__2KA;
extern "C" void* MS_ABI impl__GetITaskbarList3_CWinApp__QEAAPEAUITaskbarList3__XZ(void* app);

// Exports of this file that are used before their definition
extern "C" int MS_ABI impl__IsTaskbarTabsSupportEnabled_CMDIChildWndEx__QEAAHXZ(CMDIChildWndEx* pThis);
extern "C" int MS_ABI impl__InvalidateIconicBitmaps_CMDIChildWndEx__QEAAHXZ(CMDIChildWndEx* pThis);
extern "C" void MS_ABI impl__UnregisterTaskbarTab_CMDIChildWndEx__QEAAXH_Z(CMDIChildWndEx* child, int checkRegistered);
extern "C" void MS_ABI impl__SetTaskbarTabActive_CMDIChildWndEx__QEAAXXZ(CMDIChildWndEx* child);
extern "C" void MS_ABI impl__SetTaskbarTabProperties_CMDIChildWndEx__QEAAXK_Z(CMDIChildWndEx* child, DWORD flags);
extern "C" void MS_ABI impl__AdjustClientArea_CMDIChildWndEx__IEAAXXZ(CMDIChildWndEx* pThis);

namespace {
using openmfc::detail::Virtual;
constexpr UINT idleUpdateCmdUI = 0x0363;    // WM_IDLEUPDATECMDUI (afxpriv.h)

template<class Window>
Window* PermanentWindow(HWND window) {
    auto* object = static_cast<CWnd*>(CWnd::FromHandlePermanent(window));
    return object && object->IsKindOf(Window::GetThisClass()) ? static_cast<Window*>(object) : nullptr;
}

CPoint PointOf(unsigned long long packed) {
    return CPoint(static_cast<int>(packed), static_cast<int>(packed >> 32));
}

bool ReparentTabbedPane(HWND pane, HWND parent) {
    ::SetLastError(ERROR_SUCCESS);
    return ::SetParent(pane, parent) || ::GetLastError() == ERROR_SUCCESS;
}

bool InTabbedGroups(const CMDIChildWndEx* child) {
    return child->m_pMDIFrame && child->m_pMDIFrame->IsMDITabbedGroup();
}

// Documents in tabbed groups have no caption that a visual manager could draw.
bool OwnsCaption(const CMDIChildWndEx* child) {
    return !InTabbedGroups(child) && !::IsZoomed(child->m_hWnd) &&
        CMFCVisualManager::GetInstance()->IsOwnerDrawCaption();
}

void UpdateOwnerTabs(const CMDIChildWndEx* child) {
    if (auto* area = openmfc::detail::mdi::ExistingClientArea(child->m_pMDIFrame))
        impl__UpdateTabs_CMDIClientAreaWnd__QEAAXH_Z(area, FALSE);
}

ITaskbarList3* GetShellTaskbar() {
    auto* app = AfxGetApp();
    return app ? static_cast<ITaskbarList3*>(impl__GetITaskbarList3_CWinApp__QEAAPEAUITaskbarList3__XZ(app)) : nullptr;
}

CMDIFrameWndEx* TaskbarFrame(const CMDIChildWndEx* child) {
    auto* frame = impl__GetTopLevelFrame_CWnd__QEBAPEAVCFrameWnd__XZ(child);
    return frame && frame->IsKindOf(CMDIFrameWndEx::GetThisClass()) ? static_cast<CMDIFrameWndEx*>(frame) : nullptr;
}

HWND TaskbarWindow(const CMDIChildWndEx* child) { return child ? child->m_tabProxyWnd.m_hWnd : nullptr; }

// Windows asks for the pictures of a document instead of taking them from the hidden window.
void UseIconicBitmaps(HWND window) {
    using SetAttribute = HRESULT (WINAPI*)(HWND, DWORD, const void*, DWORD);
    static const HMODULE library = ::LoadLibraryExW(L"dwmapi.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    const auto set = library ? reinterpret_cast<SetAttribute>(::GetProcAddress(library, "DwmSetWindowAttribute")) : nullptr;
    if (!set) return;
    const BOOL enable = TRUE;
    set(window, DWMWA_HAS_ICONIC_BITMAP, &enable, sizeof(enable));
    set(window, DWMWA_FORCE_ICONIC_REPRESENTATION, &enable, sizeof(enable));
}

CString TextOf(const CWnd& window) {
    CString text;
    const int length = ::GetWindowTextLengthW(window.m_hWnd);
    ::GetWindowTextW(window.m_hWnd, text.GetBuffer(length + 1), length + 1);
    text.ReleaseBuffer();
    return text;
}

RECT ParentBounds(HWND window) {
    RECT bounds{};
    ::GetWindowRect(window, &bounds);
    ::MapWindowPoints(HWND_DESKTOP, ::GetParent(window), reinterpret_cast<POINT*>(&bounds), 2);
    return bounds;
}

// Place the document so that its borders and caption fall outside the MDI
// client and its own client area covers it.
void CoverClientArea(CMDIChildWndEx& child) {
    const HWND window = child.m_hWnd;
    RECT target{}, bounds{}, client{};
    if (!::GetClientRect(::GetParent(window), &target) || !::GetWindowRect(window, &bounds) ||
        !::GetClientRect(window, &client)) return;
    ::MapWindowPoints(window, HWND_DESKTOP, reinterpret_cast<POINT*>(&client), 2);
    target.left -= client.left - bounds.left;
    target.top -= client.top - bounds.top;
    target.right += bounds.right - client.right;
    target.bottom += bounds.bottom - client.bottom;
    // Without WM_WINDOWPOSCHANGING, which would give the client its edge back.
    ::SetWindowPos(window, nullptr, target.left, target.top, target.right - target.left,
        target.bottom - target.top, SWP_NOZORDER | SWP_NOACTIVATE | SWP_NOSENDCHANGING);
}

void SetClientEdge(HWND window, bool edge) {
    const LONG_PTR style = ::GetWindowLongPtrW(window, GWL_EXSTYLE);
    const LONG_PTR wanted = edge ? style | WS_EX_CLIENTEDGE : style & ~static_cast<LONG_PTR>(WS_EX_CLIENTEDGE);
    if (style == wanted) return;
    ::SetWindowLongPtrW(window, GWL_EXSTYLE, wanted);
    ::SetWindowPos(window, nullptr, 0, 0, 0, 0,
        SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_FRAMECHANGED);
}

// Creating or destroying a document ends the frame's print preview first.
void EndFramePrintPreview(CMDIFrameWndEx* frame) {
    if (!frame) return;
    const auto* docking = openmfc::detail::mfccore::FindDockingState(
        openmfc::detail::mfccore::DockingManagerForMdiFrame(frame));
    if (docking && docking->printPreviewMode) ::SendMessageW(frame->m_hWnd, WM_CLOSE, 0, 0);
}
// GDI+ scales with a better filter than StretchBlt and keeps the alpha values.
bool StretchSmoothly(HBITMAP target, const CRect& bounds, HBITMAP source) {
    BITMAP picture{};
    if (::GetObjectW(source, sizeof(picture), &picture) != sizeof(picture) || !picture.bmBits || picture.bmBitsPixel != 32) return false;
    ULONG_PTR token = 0;
    Gdiplus::GdiplusStartupInput input;
    if (Gdiplus::GdiplusStartup(&token, &input, nullptr) != Gdiplus::Ok) return false;
    const HDC dc = ::CreateCompatibleDC(nullptr);
    const HGDIOBJ previous = ::SelectObject(dc, target);
    bool done = false;
    {
        Gdiplus::Graphics graphics(dc);
        Gdiplus::Bitmap bitmap(picture.bmWidth, picture.bmHeight, -picture.bmWidthBytes, PixelFormat32bppARGB,
            static_cast<BYTE*>(picture.bmBits) + size_t(picture.bmHeight - 1) * picture.bmWidthBytes);
        graphics.SetInterpolationMode(Gdiplus::InterpolationModeHighQualityBicubic);
        done = graphics.DrawImage(&bitmap, INT(bounds.left), INT(bounds.top), bounds.Width(), bounds.Height()) == Gdiplus::Ok;
    }
    ::SelectObject(dc, previous);
    ::DeleteDC(dc);
    Gdiplus::GdiplusShutdown(token);
    return done;
}
}

CMDIChildWndEx::CMDIChildWndEx() : m_Impl(this), m_dockManager(this) {}
CMDIChildWndEx::~CMDIChildWndEx() {
    impl__UnregisterTaskbarTab_CMDIChildWndEx__QEAAXH_Z(this, FALSE);
}

CDockingManager* openmfc::detail::mfccore::DockingManagerForMdiChild(CMDIChildWndEx* frame) {
    return frame ? &frame->m_dockManager : nullptr;
}

// Symbol: ?CreateObject@CMDIChildWndEx@@SAPEAVCObject@@XZ
extern "C" CObject* MS_ABI impl__CreateObject_CMDIChildWndEx__SAPEAVCObject__XZ() {
    return new CMDIChildWndEx;
}
// Symbol: ?GetThisClass@CMDIChildWndEx@@SAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMDIChildWndEx__SAPEAUCRuntimeClass__XZ() {
    return &CMDIChildWndEx::classCMDIChildWndEx;
}
// Symbol: ?GetRuntimeClass@CMDIChildWndEx@@UEBAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetRuntimeClass_CMDIChildWndEx__UEBAPEAUCRuntimeClass__XZ(CMDIChildWndEx* pThis) {
    return pThis ? &CMDIChildWndEx::classCMDIChildWndEx : nullptr;
}

const AFX_MSGMAP* CMDIChildWndEx::GetThisMessageMap() {
    return &openmfc::detail::frame01msgmap::classCMDIChildWndEx_msgmap;
}
const AFX_MSGMAP* CMDIChildWndEx::GetMessageMap() const { return GetThisMessageMap(); }

// ---------------------------------------------------------------------------
// Docking
// ---------------------------------------------------------------------------

// The sides are chosen with EnableDocking.
// Symbol: ?AddDockSite@CMDIChildWndEx@@QEAAXXZ
extern "C" void MS_ABI impl__AddDockSite_CMDIChildWndEx__QEAAXXZ(
    CMDIChildWndEx* pThis) {}

// Symbol: ?EnableDocking@CMDIChildWndEx@@QEAAHK@Z
extern "C" int MS_ABI impl__EnableDocking_CMDIChildWndEx__QEAAHK_Z(CMDIChildWndEx* pThis, DWORD dwDockStyle) {
    return pThis && pThis->m_dockManager.EnableDocking(dwDockStyle);
}

// Symbol: ?EnableAutoHidePanes@CMDIChildWndEx@@QEAAHK@Z
extern "C" int MS_ABI impl__EnableAutoHidePanes_CMDIChildWndEx__QEAAHK_Z(
    CMDIChildWndEx* pThis, unsigned long dwDockStyle) {
    return pThis && impl__EnableAutoHidePanes_CDockingManager__QEAAHK_Z(&pThis->m_dockManager, dwDockStyle);
}

// Symbol: ?AddPane@CMDIChildWndEx@@QEAAHPEAVCBasePane@@H@Z
extern "C" int MS_ABI impl__AddPane_CMDIChildWndEx__QEAAHPEAVCBasePane__H_Z(
    CMDIChildWndEx* pThis, CBasePane* pControlBar, int bTail) {
    return pThis && pControlBar && impl__AddPane_CDockingManager__QEAAHPEAVCBasePane__HHH_Z(
        &pThis->m_dockManager, pControlBar, bTail, FALSE, FALSE);
}

// Symbol: ?InsertPane@CMDIChildWndEx@@QEAAHPEAVCBasePane@@0H@Z
extern "C" int MS_ABI impl__InsertPane_CMDIChildWndEx__QEAAHPEAVCBasePane__0H_Z(
    CMDIChildWndEx* pThis, CBasePane* pControlBar, CBasePane* pTarget, int bAfter) {
    return pThis && pControlBar && impl__InsertPane_CDockingManager__QEAAHPEAVCBasePane__0H_Z(
        &pThis->m_dockManager, pControlBar, pTarget, bAfter);
}

// Symbol: ?RemovePaneFromDockManager@CMDIChildWndEx@@QEAAXPEAVCBasePane@@HHH0@Z
extern "C" void MS_ABI impl__RemovePaneFromDockManager_CMDIChildWndEx__QEAAXPEAVCBasePane__HHH0_Z(
    CMDIChildWndEx* pThis, CBasePane* pControlBar, int bDestroy,
    int bAdjustLayout, int bAutoHide, CBasePane* pBarReplacement) {
    if (pThis && pControlBar)
        impl__RemovePaneFromDockManager_CDockingManager__QEAAXPEAVCBasePane__HHH0_Z(
            &pThis->m_dockManager, pControlBar, bDestroy, bAdjustLayout, bAutoHide, pBarReplacement);
}

// Symbol: ?DockPane@CMDIChildWndEx@@QEAAXPEAVCBasePane@@IPEBUtagRECT@@@Z
extern "C" void MS_ABI impl__DockPane_CMDIChildWndEx__QEAAXPEAVCBasePane__IPEBUtagRECT___Z(
    CMDIChildWndEx* pThis, CBasePane* pBar, unsigned int dwAlignment, const RECT* lpRect) {
    if (!pThis || !pBar) return;
    constexpr DWORD canFloat = 1;    // AFX_CBRS_FLOAT
    if (!impl__m_bEnableFloatingBars_CMDIChildWndEx__2HA) pBar->m_dwControlBarStyle &= ~canFloat;
    pThis->m_dockManager.DockPane(pBar, dwAlignment, lpRect);
}

// Symbol: ?DockPaneLeftOf@CMDIChildWndEx@@QEAAHPEAVCPane@@0@Z
extern "C" int MS_ABI impl__DockPaneLeftOf_CMDIChildWndEx__QEAAHPEAVCPane__0_Z(
    CMDIChildWndEx* pThis, CPane* pBar, CPane* pLeftOf) {
    return pThis && impl__DockPaneLeftOf_CDockingManager__QEAAHPEAVCPane__0_Z(&pThis->m_dockManager, pBar, pLeftOf);
}

// Symbol: ?PaneFromPoint@CMDIChildWndEx@@QEBAPEAVCBasePane@@VCPoint@@HAEAKPEAUCRuntimeClass@@@Z
extern "C" CBasePane* MS_ABI impl__PaneFromPoint_CMDIChildWndEx__QEBAPEAVCBasePane__VCPoint__HAEAKPEAUCRuntimeClass___Z(
    const CMDIChildWndEx* pThis, unsigned long long pt, int nSensitivity,
    unsigned long* dwAlignment, CRuntimeClass* pRTCBarType) {
    DWORD unused = 0;
    return pThis ? pThis->m_dockManager.PaneFromPoint(
        PointOf(pt), nSensitivity, dwAlignment ? *dwAlignment : unused, pRTCBarType, nullptr) : nullptr;
}
// Symbol: ?PaneFromPoint@CMDIChildWndEx@@QEBAPEAVCBasePane@@VCPoint@@H_NPEAUCRuntimeClass@@@Z
extern "C" CBasePane* MS_ABI impl__PaneFromPoint_CMDIChildWndEx__QEBAPEAVCBasePane__VCPoint__H_NPEAUCRuntimeClass___Z(
    const CMDIChildWndEx* pThis, unsigned long long pt, int nSensitivity,
    bool bExactBar, CRuntimeClass* pRTCBarType) {
    return pThis ? pThis->m_dockManager.PaneFromPoint(
        PointOf(pt), nSensitivity, bExactBar, pRTCBarType, FALSE, nullptr) : nullptr;
}

// Symbol: ?IsPointNearDockSite@CMDIChildWndEx@@QEBAHVCPoint@@AEAKAEAH@Z
extern "C" BOOL MS_ABI impl__IsPointNearDockSite_CMDIChildWndEx__QEBAHVCPoint__AEAKAEAH_Z(
    const CMDIChildWndEx* frame, CPoint point, DWORD* alignment, BOOL* outerEdge) {
    return frame && impl__IsPointNearDockSite_CDockingManager__QEBAHVCPoint__AEAKAEAH_Z(
        &frame->m_dockManager, point, alignment, outerEdge);
}

// Symbol: ?GetPane@CMDIChildWndEx@@QEAAPEAVCBasePane@@I@Z
extern "C" CBasePane* MS_ABI impl__GetPane_CMDIChildWndEx__QEAAPEAVCBasePane__I_Z(
    CMDIChildWndEx* pThis, unsigned int nID) {
    return pThis ? pThis->m_dockManager.FindPaneByID(nID, TRUE) : nullptr;
}

// Symbol: ?ShowPane@CMDIChildWndEx@@QEAAXPEAVCBasePane@@HHH@Z
extern "C" void MS_ABI impl__ShowPane_CMDIChildWndEx__QEAAXPEAVCBasePane__HHH_Z(
    CMDIChildWndEx* pThis, CBasePane* pBar, int bShow, int bDelay, int bActivate) {
    if (!pThis || !pBar) return;
    if (pThis->m_pMDIFrame)
        impl__ShowPane_CMDIFrameWndEx__QEAAXPEAVCBasePane__HHH_Z(pThis->m_pMDIFrame, pBar, bShow, bDelay, bActivate);
    else
        pBar->ShowPane(bShow, bDelay, bActivate);
}

// Symbol: ?OnMoveMiniFrame@CMDIChildWndEx@@UEAAHPEAVCWnd@@@Z
extern "C" int MS_ABI impl__OnMoveMiniFrame_CMDIChildWndEx__UEAAHPEAVCWnd___Z(
    CMDIChildWndEx* pThis, CWnd* pFrame) {
    return pThis && pThis->m_dockManager.OnMoveMiniFrame(pFrame);
}

// ---------------------------------------------------------------------------
// Layout
// ---------------------------------------------------------------------------

// Symbol: ?AdjustDockingLayout@CMDIChildWndEx@@UEAAXPEAX@Z
extern "C" void MS_ABI impl__AdjustDockingLayout_CMDIChildWndEx__UEAAXPEAX_Z(
    CMDIChildWndEx* pThis, void* pLayout) {
    if (!pThis) return;
    pThis->m_dockManager.AdjustDockingLayout(static_cast<HDWP>(pLayout));
    impl__AdjustClientArea_CMDIChildWndEx__IEAAXXZ(pThis);
}

// The view or the hosted pane takes what the docked panes leave over.
// Symbol: ?AdjustClientArea@CMDIChildWndEx@@IEAAXXZ
extern "C" void MS_ABI impl__AdjustClientArea_CMDIChildWndEx__IEAAXXZ(
    CMDIChildWndEx* pThis) {
    if (!pThis) return;
    auto* pane = pThis->GetTabbedPane();
    if (!pane) {
        openmfc::detail::mfccore::AdjustDockedFrameClient(&pThis->m_dockManager);
        return;
    }
    const CRect bounds = openmfc::detail::mfccore::EnsureDockingState(&pThis->m_dockManager).clientAreaBounds;
    ::SetWindowPos(pane->m_hWnd, HWND_BOTTOM, bounds.left, bounds.top, bounds.Width(), bounds.Height(), SWP_NOACTIVATE);
}

// Symbol: ?RecalcLayout@CMDIChildWndEx@@UEAAXH@Z
extern "C" void MS_ABI impl__RecalcLayout_CMDIChildWndEx__UEAAXH_Z(
    CMDIChildWndEx* pThis, int bNotify) {
    if (!pThis || !pThis->m_hWnd) return;
    pThis->CFrameWnd::RecalcLayout(bNotify);
    pThis->m_dockManager.RecalcLayout(bNotify);
    impl__AdjustClientArea_CMDIChildWndEx__IEAAXXZ(pThis);
}

// Symbol: ?OnSize@CMDIChildWndEx@@IEAAXIHH@Z
extern "C" void MS_ABI impl__OnSize_CMDIChildWndEx__IEAAXIHH_Z(
    CMDIChildWndEx* pThis, unsigned int nType, int cx, int cy) {
    if (!pThis) return;
    impl__OnSize_CMDIChildWnd__IEAAXIHH_Z(pThis, nType, cx, cy);
    pThis->m_bIsMinimized = nType == SIZE_MINIMIZED;
    // The borders are different in a maximized window.
    const bool wasMaximized = pThis->m_bWasMaximized != FALSE;
    pThis->m_bWasMaximized = nType == SIZE_MAXIMIZED;
    if (pThis->m_bIsMinimized) {
        // Behind tabs, nothing could restore a document without a system menu.
        const HWND window = pThis->m_hWnd;
        if (pThis->IsTabbedMDIChild() && !InTabbedGroups(pThis) && !(pThis->GetStyle() & WS_SYSMENU) && ::IsIconic(window)) {
            ::SendMessageW(::GetParent(window), WM_MDIRESTORE, reinterpret_cast<WPARAM>(window), 0);
            if (CWnd::FromHandlePermanent(window) == pThis) CoverClientArea(*pThis);
        }
        return;
    }
    if (pThis->m_bWasMaximized || wasMaximized) pThis->RecalcLayout(TRUE);
    else pThis->AdjustDockingLayout(nullptr);
}

// Docked panes are laid out again while the proposed size differs from the
// current one. A move alone leaves them where they are.
// Symbol: ?OnSizing@CMDIChildWndEx@@IEAAXIPEAUtagRECT@@@Z
extern "C" void MS_ABI impl__OnSizing_CMDIChildWndEx__IEAAXIPEAUtagRECT___Z(
    CMDIChildWndEx* pThis, unsigned int, RECT* pRect) {
    if (!pThis) return;
    impl__Default_CWnd__IEAA_JXZ(pThis);
    CRect bounds;
    if (!pRect || !::GetWindowRect(pThis->m_hWnd, bounds)) return;
    if (bounds.Width() != pRect->right - pRect->left || bounds.Height() != pRect->bottom - pRect->top)
        pThis->AdjustDockingLayout(nullptr);
}

// Symbol: ?OnGetMinMaxInfo@CMDIChildWndEx@@IEAAXPEAUtagMINMAXINFO@@@Z
extern "C" void MS_ABI impl__OnGetMinMaxInfo_CMDIChildWndEx__IEAAXPEAUtagMINMAXINFO___Z(
    CMDIChildWndEx* pThis, MINMAXINFO* lpMMI) {
    if (pThis) impl__Default_CWnd__IEAA_JXZ(pThis);
}

// The view covers the window.
// Symbol: ?OnEraseBkgnd@CMDIChildWndEx@@IEAAHPEAVCDC@@@Z
extern "C" int MS_ABI impl__OnEraseBkgnd_CMDIChildWndEx__IEAAHPEAVCDC___Z(
    CMDIChildWndEx* pThis, CDC* pDC) {
    return TRUE;
}

// A document without a system menu covers the MDI client, whose edge is
// dropped. Its previous placement comes back together with the menu. Tabbed
// groups place their documents themselves.
// Symbol: ?OnStyleChanged@CMDIChildWndEx@@IEAAXHPEAUtagSTYLESTRUCT@@@Z
extern "C" void MS_ABI impl__OnStyleChanged_CMDIChildWndEx__IEAAXHPEAUtagSTYLESTRUCT___Z(
    CMDIChildWndEx* pThis, int, void* lpStyleStruct) {
    if (!pThis) return;
    impl__Default_CWnd__IEAA_JXZ(pThis);
    if (impl__IsTaskbarTabsSupportEnabled_CMDIChildWndEx__QEAAHXZ(pThis)) pThis->RegisterTaskbarTab(nullptr);
    else impl__UnregisterTaskbarTab_CMDIChildWndEx__QEAAXH_Z(pThis, TRUE);

    const auto* styles = static_cast<const STYLESTRUCT*>(lpStyleStruct);
    if (!styles || !((styles->styleOld ^ styles->styleNew) & WS_SYSMENU) ||
        !pThis->m_pMDIFrame || InTabbedGroups(pThis)) return;
    const HWND window = pThis->m_hWnd;
    if (styles->styleNew & WS_SYSMENU) {
        SetClientEdge(::GetParent(window), true);
        const CRect bounds = pThis->m_rectOriginal;
        if (!bounds.IsRectEmpty())
            ::SetWindowPos(window, nullptr, bounds.left, bounds.top, bounds.Width(), bounds.Height(), SWP_NOZORDER | SWP_NOACTIVATE);
    } else {
        pThis->m_rectOriginal = ParentBounds(window);
        SetClientEdge(::GetParent(window), false);
        CoverClientArea(*pThis);
    }
}

// ---------------------------------------------------------------------------
// Creation, activation and messages of the frame
// ---------------------------------------------------------------------------

// A tabbed group takes the caption away when it adopts the document.
// Symbol: ?PreCreateWindow@CMDIChildWndEx@@MEAAHAEAUtagCREATESTRUCTW@@@Z
extern "C" int MS_ABI impl__PreCreateWindow_CMDIChildWndEx__MEAAHAEAUtagCREATESTRUCTW___Z(
    CMDIChildWndEx* pThis, CREATESTRUCTW& cs) {
    return pThis && impl__PreCreateWindow_CMDIChildWnd__UEAAHAEAUtagCREATESTRUCTW___Z(pThis, cs);
}

// A document created without a system menu starts out covering the MDI client.
// The requested placement is kept for the time the menu is added.
// Symbol: ?OnCreate@CMDIChildWndEx@@IEAAHPEAUtagCREATESTRUCTW@@@Z
extern "C" int MS_ABI impl__OnCreate_CMDIChildWndEx__IEAAHPEAUtagCREATESTRUCTW___Z(
    CMDIChildWndEx* pThis, CREATESTRUCTW* create) {
    if (!pThis || !create) return -1;
    impl__Create_CDockingManager__QEAAHPEAVCFrameWnd___Z(&pThis->m_dockManager, pThis);
    auto* owner = impl__GetMDIFrame_CMDIChildWnd__QEAAPEAVCMDIFrameWnd__XZ(pThis);
    auto* frame = owner && owner->IsKindOf(CMDIFrameWndEx::GetThisClass()) ? static_cast<CMDIFrameWndEx*>(owner) : nullptr;
    pThis->m_pMDIFrame = frame;
    pThis->m_Impl.m_bHasBorder = (create->style & WS_BORDER) != 0;

    if (!(pThis->GetStyle() & WS_SYSMENU)) {
        pThis->m_rectOriginal = ParentBounds(pThis->m_hWnd);
        if (frame && !frame->IsMDITabbedGroup()) {
            const HWND parent = ::GetParent(pThis->m_hWnd);
            ::SendMessageW(parent, WM_SETREDRAW, FALSE, 0);
            CoverClientArea(*pThis);
            ::SendMessageW(parent, WM_SETREDRAW, TRUE, 0);
        }
    }

    // An MDI child receives its create context in the lParam of the MDI structure.
    const auto* mdi = static_cast<const MDICREATESTRUCTW*>(create->lpCreateParams);
    auto* context = mdi ? reinterpret_cast<CCreateContext*>(mdi->lParam) : nullptr;
    pThis->m_bInOnCreate = TRUE;
    const int result = impl__OnCreateHelper_CFrameWnd__IEAAHPEAUtagCREATESTRUCTW__PEAUCCreateContext___Z(pThis, create, context);
    pThis->m_bInOnCreate = FALSE;
    if (result == -1) return -1;
    EndFramePrintPreview(frame);
    impl__AddFrame_CFrameImpl__SAXPEAVCFrameWnd___Z(pThis);
    pThis->RegisterTaskbarTab(nullptr);
    ::PostMessageW(pThis->m_hWnd, impl__AFX_WM_CHANGEVISUALMANAGER__3IA, 0, 0);
    return 0;
}

// Mini-frames that belong to this document's docking manager are owned by the
// top-level window, so they are destroyed here together with the children.
// Symbol: ?OnDestroy@CMDIChildWndEx@@IEAAXXZ
extern "C" void MS_ABI impl__OnDestroy_CMDIChildWndEx__IEAAXXZ(CMDIChildWndEx* pThis) {
    if (!pThis) return;
    impl__UnregisterTaskbarTab_CMDIChildWndEx__QEAAXH_Z(pThis, TRUE);
    EndFramePrintPreview(pThis->m_pMDIFrame);
    pThis->RestoreTabbedPane(FALSE);
    impl__RemoveFrame_CFrameImpl__SAXPEAVCFrameWnd___Z(pThis);

    std::vector<HWND> windows;
    if (const auto* docking = openmfc::detail::mfccore::FindDockingState(&pThis->m_dockManager)) {
        for (auto* entry : docking->miniFrames) {
            auto* mini = static_cast<CWnd*>(entry);
            if (mini && mini->IsKindOf(RUNTIME_CLASS(CPaneFrameWnd))) windows.push_back(mini->m_hWnd);
        }
    }
    const HWND window = pThis->m_hWnd;
    for (HWND mini : windows)
        if (::IsWindow(mini)) ::DestroyWindow(mini);
    windows.clear();
    for (HWND child = window ? ::GetTopWindow(window) : nullptr; child; child = ::GetWindow(child, GW_HWNDNEXT))
        windows.push_back(child);
    for (HWND child : windows)
        if (::IsWindow(child) && ::GetParent(child) == window) ::DestroyWindow(child);
    pThis->m_pRelatedTabGroup = nullptr;
    impl__UpdateClientEdge_CMDIChildWnd__IEAAHPEAUtagRECT___Z(pThis, nullptr);
    impl__OnDestroy_CFrameWnd__IEAAXXZ(pThis);
}

int CMDIChildWndEx::OnCreate(CREATESTRUCTW* create) {
    return impl__OnCreate_CMDIChildWndEx__IEAAHPEAUtagCREATESTRUCTW___Z(this, create);
}
void CMDIChildWndEx::OnDestroy() { impl__OnDestroy_CMDIChildWndEx__IEAAXXZ(this); }
void CMDIChildWndEx::OnSize(UINT type, int width, int height) {
    impl__OnSize_CMDIChildWndEx__IEAAXIHH_Z(this, type, width, height);
}

// Free documents without a system menu are always maximized. A document in a
// tabbed group keeps the bounds of its tab page.
// Symbol: ?ActivateFrame@CMDIChildWndEx@@UEAAXH@Z
extern "C" void MS_ABI impl__ActivateFrame_CMDIChildWndEx__UEAAXH_Z(
    CMDIChildWndEx* pThis, int nCmdShow) {
    if (!pThis) return;
    const HWND parent = ::GetParent(pThis->m_hWnd);
    if (!impl__m_bDisableSetRedraw_CMDIFrameWndEx__2HA && parent) {
        ::SendMessageW(parent, WM_SETREDRAW, FALSE, 0);
        impl__ActivateFrame_CMDIChildWnd__UEAAXH_Z(pThis, nCmdShow);
        ::SendMessageW(parent, WM_SETREDRAW, TRUE, 0);
        ::RedrawWindow(parent, nullptr, nullptr, RDW_INVALIDATE | RDW_ERASE | RDW_UPDATENOW | RDW_NOCHILDREN);
        return;
    }
    if (InTabbedGroups(pThis)) nCmdShow = SW_SHOWNORMAL;
    else if (!(pThis->GetStyle() & WS_SYSMENU)) nCmdShow = SW_SHOWMAXIMIZED;
    impl__ActivateFrame_CMDIChildWnd__UEAAXH_Z(pThis, nCmdShow);
}

// Symbol: ?OnMDIActivate@CMDIChildWndEx@@IEAAXHPEAVCWnd@@0@Z
extern "C" void MS_ABI impl__OnMDIActivate_CMDIChildWndEx__IEAAXHPEAVCWnd__0_Z(
    CMDIChildWndEx* pThis, int bActivate, CWnd* pActivateWnd, CWnd* pDeactivateWnd) {
    if (!pThis) return;
    pThis->m_bActivating = bActivate;
    impl__OnMDIActivate_CMDIChildWnd__IEAAXHPEAVCWnd__0_Z(pThis, bActivate, pActivateWnd, pDeactivateWnd);
    if (bActivate && pThis->m_pMDIFrame)
        impl__SetActiveTab_CMDIClientAreaWnd__QEAAXPEAUHWND_____Z(openmfc::detail::mdi::ExistingClientArea(pThis->m_pMDIFrame), pThis->m_hWnd);
    if (bActivate && pThis->m_bTabRegistered) impl__SetTaskbarTabActive_CMDIChildWndEx__QEAAXXZ(pThis);
    if (!impl__InvalidateIconicBitmaps_CMDIChildWndEx__QEAAHXZ(pThis))
        pThis->SetTaskbarThumbnailClipRect(CRect(0, 0, 0, 0));
}

// Symbol: ?PreTranslateMessage@CMDIChildWndEx@@UEAAHPEAUtagMSG@@@Z
extern "C" int MS_ABI impl__PreTranslateMessage_CMDIChildWndEx__UEAAHPEAUtagMSG___Z(
    CMDIChildWndEx* pThis, MSG* pMsg) {
    return pThis && impl__PreTranslateMessage_CMDIChildWnd__UEAAHPEAUtagMSG___Z(pThis, pMsg);
}

// Symbol: ?OnIdleUpdateCmdUI@CMDIChildWndEx@@IEAA_J_K_J@Z
extern "C" __int64 MS_ABI impl__OnIdleUpdateCmdUI_CMDIChildWndEx__IEAA_J_K_J_Z(
    CMDIChildWndEx* pThis, unsigned __int64 wParam, __int64 lParam) {
    if (pThis) impl__SendMessageToMiniFrames_CDockingManager__QEAAHI_K_J_Z(&pThis->m_dockManager, idleUpdateCmdUI, wParam, lParam);
    return 0;
}

// Closing a tabbed document through its system command works like closing any
// other document.
// Symbol: ?OnSysCommand@CMDIChildWndEx@@IEAAXI_J@Z
extern "C" void MS_ABI impl__OnSysCommand_CMDIChildWndEx__IEAAXI_J_Z(
    CMDIChildWndEx* pThis, unsigned int nID, __int64 lParam) {
    if (pThis) impl__OnSysCommand_CFrameWnd__IEAAXI_J_Z(pThis, nID, lParam);
}

// Symbol: ?OnSetPreviewMode@CMDIChildWndEx@@UEAAXHPEAUCPrintPreviewState@@@Z
extern "C" void MS_ABI impl__OnSetPreviewMode_CMDIChildWndEx__UEAAXHPEAUCPrintPreviewState___Z(
    CMDIChildWndEx* pThis, int bPreview, CPrintPreviewState* pState) {
    if (pThis) pThis->CMDIChildWndEx::OnSetPreviewMode(bPreview, pState);
}

void CMDIChildWndEx::OnSetPreviewMode(BOOL preview, CPrintPreviewState* state) {
    impl__SetPrintPreviewMode_CDockingManager__QEAAXHPEAUCPrintPreviewState___Z(&m_dockManager, preview, state);
    CFrameWnd::OnSetPreviewMode(preview, state);
    AdjustDockingLayout(nullptr);
    RecalcLayout(TRUE);
}

// ---------------------------------------------------------------------------
// Caption
// ---------------------------------------------------------------------------

// Symbol: ?OnLButtonDown@CMDIChildWndEx@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonDown_CMDIChildWndEx__IEAAXIVCPoint___Z(
    CMDIChildWndEx* pThis, unsigned int nFlags, unsigned long long point) {
    if (!pThis) return;
    impl__OnLButtonDown_CFrameImpl__IEAAXVCPoint___Z(&pThis->m_Impl, static_cast<long long>(point));
    impl__Default_CWnd__IEAA_JXZ(pThis);
}

// Symbol: ?OnLButtonUp@CMDIChildWndEx@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonUp_CMDIChildWndEx__IEAAXIVCPoint___Z(
    CMDIChildWndEx* pThis, unsigned int nFlags, unsigned long long point) {
    if (!pThis) return;
    impl__OnLButtonUp_CFrameImpl__IEAAXVCPoint___Z(&pThis->m_Impl, static_cast<long long>(point));
    impl__Default_CWnd__IEAA_JXZ(pThis);
}

// Symbol: ?OnMouseMove@CMDIChildWndEx@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnMouseMove_CMDIChildWndEx__IEAAXIVCPoint___Z(
    CMDIChildWndEx* pThis, unsigned int nFlags, unsigned long long point) {
    if (!pThis) return;
    impl__OnMouseMove_CFrameImpl__IEAAXVCPoint___Z(&pThis->m_Impl, static_cast<long long>(point));
    impl__Default_CWnd__IEAA_JXZ(pThis);
}

// Symbol: ?OnNcActivate@CMDIChildWndEx@@IEAAHH@Z
extern "C" int MS_ABI impl__OnNcActivate_CMDIChildWndEx__IEAAHH_Z(
    CMDIChildWndEx* pThis, int bActive) {
    if (!pThis) return FALSE;
    const BOOL repaint = impl__OnNcActivate_CFrameImpl__IEAAHH_Z(&pThis->m_Impl, bActive);
    const HWND hwnd = pThis->m_hWnd;
    if (repaint) ::SendMessageW(hwnd, WM_SETREDRAW, FALSE, 0);
    const int result = static_cast<int>(impl__Default_CWnd__IEAA_JXZ(pThis));
    if (repaint) {
        ::SendMessageW(hwnd, WM_SETREDRAW, TRUE, 0);
        ::RedrawWindow(hwnd, nullptr, nullptr, RDW_INVALIDATE | RDW_ERASE | RDW_UPDATENOW | RDW_NOCHILDREN | RDW_FRAME);
    }
    impl__InvalidateIconicBitmaps_CMDIChildWndEx__QEAAHXZ(pThis);
    return result;
}

// Symbol: ?OnNcCalcSize@CMDIChildWndEx@@IEAAXHPEAUtagNCCALCSIZE_PARAMS@@@Z
extern "C" void MS_ABI impl__OnNcCalcSize_CMDIChildWndEx__IEAAXHPEAUtagNCCALCSIZE_PARAMS___Z(
    CMDIChildWndEx* pThis, int bCalcValidRects, NCCALCSIZE_PARAMS* lpncsp) {
    if (!pThis) return;
    if (lpncsp && OwnsCaption(pThis) && !(pThis->GetStyle() & WS_BORDER))
        lpncsp->rgrc[0].top += ::GetSystemMetrics(SM_CYCAPTION);
    impl__Default_CWnd__IEAA_JXZ(pThis);
}

// Symbol: ?OnNcHitTest@CMDIChildWndEx@@IEAA_JVCPoint@@@Z
extern "C" __int64 MS_ABI impl__OnNcHitTest_CMDIChildWndEx__IEAA_JVCPoint___Z(
    CMDIChildWndEx* pThis, long long point) {
    if (!pThis) return 0;
    const UINT hit = impl__OnNcHitTest_CFrameImpl__IEAAIVCPoint___Z(&pThis->m_Impl, point);
    return hit ? static_cast<LRESULT>(hit) : impl__Default_CWnd__IEAA_JXZ(pThis);
}

// Symbol: ?OnNcMouseMove@CMDIChildWndEx@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnNcMouseMove_CMDIChildWndEx__IEAAXIVCPoint___Z(
    CMDIChildWndEx* pThis, unsigned int nHitTest, long long point) {
    if (!pThis) return;
    impl__OnNcMouseMove_CFrameImpl__IEAAXIVCPoint___Z(&pThis->m_Impl, nHitTest, point);
    impl__Default_CWnd__IEAA_JXZ(pThis);
}

// Symbol: ?OnNcPaint@CMDIChildWndEx@@IEAAXXZ
extern "C" void MS_ABI impl__OnNcPaint_CMDIChildWndEx__IEAAXXZ(CMDIChildWndEx* pThis) {
    if (!pThis || (OwnsCaption(pThis) && impl__OnNcPaint_CFrameImpl__IEAAHXZ(&pThis->m_Impl))) return;
    impl__Default_CWnd__IEAA_JXZ(pThis);
}

// A right click on the caption of a document that hosts a pane opens the pane's menu.
// Symbol: ?OnNcRButtonUp@CMDIChildWndEx@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnNcRButtonUp_CMDIChildWndEx__IEAAXIVCPoint___Z(
    CMDIChildWndEx* pThis, unsigned int nHitTest, long long point) {
    if (!pThis) return;
    auto* pane = nHitTest == HTCAPTION && !::IsZoomed(pThis->m_hWnd) ? pThis->GetTabbedPane() : nullptr;
    if (pane) Virtual<187>(impl__OnShowControlBarMenu_CPane__UEAAHVCPoint___Z)(pane, point);
    else impl__Default_CWnd__IEAA_JXZ(pThis);
}

// Documents in tabbed groups have no caption to restyle.
// Symbol: ?OnChangeVisualManager@CMDIChildWndEx@@IEAA_J_K_J@Z
extern "C" __int64 MS_ABI impl__OnChangeVisualManager_CMDIChildWndEx__IEAA_J_K_J_Z(
    CMDIChildWndEx* pThis, unsigned __int64, __int64) {
    if (pThis && pThis->m_pMDIFrame && !InTabbedGroups(pThis))
        impl__OnChangeVisualManager_CFrameImpl__QEAAXXZ(&pThis->m_Impl);
    return 0;
}

// A frame change may alter the shape that an owner-drawing visual manager
// gives to a free document.
// Symbol: ?OnWindowPosChanged@CMDIChildWndEx@@IEAAXPEAUtagWINDOWPOS@@@Z
extern "C" void MS_ABI impl__OnWindowPosChanged_CMDIChildWndEx__IEAAXPEAUtagWINDOWPOS___Z(
    CMDIChildWndEx* pThis, WINDOWPOS* lpWndPos) {
    if (!pThis) return;
    impl__Default_CWnd__IEAA_JXZ(pThis);
    // Setting a region changes the frame again. That nested change is ours.
    if (!lpWndPos || !(lpWndPos->flags & SWP_FRAMECHANGED) || pThis->m_Impl.m_bWindowPosChanging ||
        !pThis->m_pMDIFrame || InTabbedGroups(pThis)) return;
    auto* manager = CMFCVisualManager::GetInstance();
    if (!manager->IsOwnerDrawCaption()) return;
    CRect bounds;
    if (!::GetWindowRect(pThis->m_hWnd, bounds)) return;
    pThis->m_Impl.m_bWindowPosChanging = TRUE;
    pThis->m_Impl.m_bIsWindowRgn = manager->OnSetWindowRegion(pThis, bounds.Size());
    pThis->m_Impl.m_bWindowPosChanging = FALSE;
}

// ---------------------------------------------------------------------------
// Title, icon and tab
// ---------------------------------------------------------------------------

// Symbol: ?CanShowOnMDITabs@CMDIChildWndEx@@UEAAHXZ
extern "C" int MS_ABI impl__CanShowOnMDITabs_CMDIChildWndEx__UEAAHXZ(CMDIChildWndEx* pThis) {
    return pThis && (pThis->GetStyle() & WS_VISIBLE);
}

// Symbol: ?IsTabbedMDIChild@CMDIChildWndEx@@UEAAHXZ
extern "C" int MS_ABI impl__IsTabbedMDIChild_CMDIChildWndEx__UEAAHXZ(CMDIChildWndEx* child) {
    return child && child->m_pMDIFrame && child->m_pMDIFrame->AreMDITabs();
}

// Symbol: ?GetFrameIcon@CMDIChildWndEx@@UEBAPEAUHICON__@@XZ
extern "C" HICON MS_ABI impl__GetFrameIcon_CMDIChildWndEx__UEBAPEAUHICON____XZ(
    const CMDIChildWndEx* pThis) {
    if (!pThis || !pThis->m_hWnd) return nullptr;
    const auto icon = reinterpret_cast<HICON>(::SendMessageW(pThis->m_hWnd, WM_GETICON, ICON_SMALL, 0));
    return icon ? icon : reinterpret_cast<HICON>(::GetClassLongPtrW(pThis->m_hWnd, GCLP_HICONSM));
}

// Symbol: ?GetFrameText@CMDIChildWndEx@@UEBA?AV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@XZ
extern "C" CString* MS_ABI impl__GetFrameText_CMDIChildWndEx__UEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ(
    const CMDIChildWndEx* pThis, CString* pRet) {
    return ::new (pRet) CString(pThis ? TextOf(*pThis) : CString());
}

const wchar_t* CMDIChildWndEx::GetDocumentName(CObject**) {
    auto* document = GetActiveDocument();
    return document ? document->GetPathName() : nullptr;
}

// Symbol: ?GetDocumentName@CMDIChildWndEx@@UEAAPEB_WPEAPEAVCObject@@@Z
extern "C" const wchar_t* MS_ABI impl__GetDocumentName_CMDIChildWndEx__UEAAPEB_WPEAPEAVCObject___Z(
    CMDIChildWndEx* pThis, CObject** state) {
    return pThis ? pThis->CMDIChildWndEx::GetDocumentName(state) : nullptr;
}

// The document's tab and its taskbar tab follow the window text.
// Symbol: ?OnSetText@CMDIChildWndEx@@IEAAHPEB_W@Z
extern "C" int MS_ABI impl__OnSetText_CMDIChildWndEx__IEAAHPEB_W_Z(
    CMDIChildWndEx* pThis, const wchar_t* lpszText) {
    if (!pThis) return 0;
    const int result = static_cast<int>(impl__Default_CWnd__IEAA_JXZ(pThis));
    UpdateOwnerTabs(pThis);
    impl__OnSetText_CFrameImpl__IEAAXPEB_W_Z(&pThis->m_Impl, lpszText);
    pThis->SetTaskbarTabText(lpszText);
    return result;
}

// Symbol: ?OnSetIcon@CMDIChildWndEx@@IEAAPEAUHICON__@@HPEAU2@@Z
extern "C" HICON MS_ABI impl__OnSetIcon_CMDIChildWndEx__IEAAPEAUHICON____HPEAU2__Z(
    CMDIChildWndEx* pThis, int, HICON) {
    if (!pThis) return nullptr;
    const auto previous = impl__Default_CWnd__IEAA_JXZ(pThis);
    UpdateOwnerTabs(pThis);
    return reinterpret_cast<HICON>(previous);
}

// The frame shows the active document in its own title. The document window
// takes the document's name, and its number among several windows, only when it
// has the FWS_ADDTOTITLE style. The tabs show the result.
// Symbol: ?OnUpdateFrameTitle@CMDIChildWndEx@@UEAAXH@Z
extern "C" void MS_ABI impl__OnUpdateFrameTitle_CMDIChildWndEx__UEAAXH_Z(
    CMDIChildWndEx* pThis, int bAddToTitle) {
    if (!pThis) return;
    if (auto* frame = impl__GetMDIFrame_CMDIChildWnd__QEAAPEAVCMDIFrameWnd__XZ(pThis)) frame->OnUpdateFrameTitle(bAddToTitle);
    if (bAddToTitle && (pThis->GetStyle() & FWS_ADDTOTITLE)) {
        auto* document = pThis->GetActiveDocument();
        CString text = document ? CString(document->GetTitle()) : openmfc::detail::frame::Title(pThis);
        if (const int number = pThis->m_retailPrefix.m_nWindow; number > 0) text += (L":" + std::to_wstring(number)).c_str();
        if (text != TextOf(*pThis)) ::SetWindowTextW(pThis->m_hWnd, text);
    }
    UpdateOwnerTabs(pThis);
}

// ---------------------------------------------------------------------------
// A dockable pane as document
// ---------------------------------------------------------------------------

// The pane may have been destroyed or moved to another window in the meantime.
CDockablePane* CMDIChildWndEx::GetTabbedPane() const {
    for (HWND child = m_pTabbedControlBar && m_hWnd ? ::GetTopWindow(m_hWnd) : nullptr; child; child = ::GetWindow(child, GW_HWNDNEXT))
        if (CWnd::FromHandlePermanent(child) == m_pTabbedControlBar) return m_pTabbedControlBar;
    return nullptr;
}

BOOL CMDIChildWndEx::AttachTabbedPane(CDockablePane& pane) {
    auto* owner = PermanentWindow<CMDIFrameWndEx>(::GetParent(::GetParent(m_hWnd)));
    if (!owner || GetTabbedPane() || !::IsWindow(pane.m_hWnd) || pane.IsAutoHideMode()) return FALSE;
    if (pane.m_pDockSite && reinterpret_cast<CWnd*>(pane.m_pDockSite) != owner) return FALSE;

    const HWND paneWindow = pane.m_hWnd;
    const HWND previousParent = ::GetParent(paneWindow);
    if (PermanentWindow<CMDIChildWndEx>(previousParent)) return FALSE;
    auto* manager = openmfc::detail::mfccore::DockingManagerForMdiFrame(owner);
    if (!manager) return FALSE;

    const bool reopening = pane.m_bIsMDITabbed && previousParent == owner->m_hWnd;
    auto* group = static_cast<CBaseTabbedPane*>(
        impl__GetParentTabbedPane_CBasePane__QEBAPEAVCBaseTabbedPane__XZ(&pane));
    auto* mini = PermanentWindow<CPaneFrameWnd>(previousParent);
    auto* divider = static_cast<CPaneDivider*>(impl__GetDefaultPaneDivider_CDockablePane__QEBAPEAVCPaneDivider__XZ(&pane));
    openmfc::docking_state::PaneFloatRestore docked;
    if (!reopening && !mini) {
        docked.owner = owner->m_hWnd;
        docked.parent = previousParent;
        docked.style = pane.m_dwStyle;
        ::GetWindowRect(paneWindow, &docked.bounds);
        if (group && group->GetTabs()) {
            auto* tabs = group->GetTabs();
            docked.tabGroup = group->m_hWnd;
            for (int index = 0; index < tabs->GetTabsCount(); ++index) {
                if (tabs->GetTabWnd(index) == &pane) {
                    docked.tabIndex = index;
                    docked.detachable = tabs->IsTabDetachable(index) != FALSE;
                    break;
                }
            }
        }
        ::MapWindowPoints(nullptr, group ? owner->m_hWnd : previousParent,
            reinterpret_cast<POINT*>(&docked.bounds), 2);
    }
    RECT floatingBounds{};
    if (mini) ::GetWindowRect(previousParent, &floatingBounds);
    if (!ReparentTabbedPane(paneWindow, m_hWnd)) return FALSE;

    m_pTabbedControlBar = &pane;
    if (group) group->RemovePane(&pane);
    else if (mini) mini->RemovePane(&pane);
    else if (!reopening) {
        Virtual<137>(impl__OnBeforeChangeParent_CPane__UEAAXPEAVCWnd__H_Z)(&pane, this, FALSE);
        if (divider) {
            docked.divider = divider->m_hWnd;
            docked.reservedDivider = openmfc::detail::ReserveDividerPane(*divider, pane, docked.bounds);
            impl__SetDefaultPaneDivider_CDockablePane__QEAAXPEAUHWND_____Z(&pane, nullptr);
            if (!divider->GetFirstPane()) ::ShowWindow(divider->m_hWnd, SW_HIDE);
        }
    }
    {
        std::lock_guard<std::mutex> lock(g_paneCoreStateMutex_Mfccore);
        auto& state = g_paneCoreState_Mfccore[&pane];
        state.parent = this;
        state.visible = TRUE;
        state.floatingFrame = nullptr;
        state.tabbed = FALSE;
        state.tabWindow = nullptr;
        if (!reopening && !mini) state.floatRestore = docked;
    }
    if (!reopening) pane.m_bWasFloatingBeforeTabbed = mini != nullptr;
    auto& recent = pane.m_recentDockInfo.m_layout;
    if (mini) recent.m_rectRecentFloatingRect = floatingBounds;
    recent.m_hRecentMiniFrame = nullptr;
    pane.m_bRecentFloatingState = FALSE;
    pane.m_pDockSite = reinterpret_cast<CDockSite*>(owner);
    pane.m_dwStyle &= ~CBRS_FLOATING;
    pane.m_bIsMDITabbed = TRUE;
    Virtual<126>(impl__EnableGripper_CDockablePane__UEAAXH_Z)(&pane, FALSE);
    impl__RemoveHiddenMDITabbedBar_CDockingManager__QEAAXPEAVCDockablePane___Z(manager, &pane);
    ::ShowWindow(paneWindow, SW_SHOW);
    impl__AdjustClientArea_CMDIChildWndEx__IEAAXXZ(this);
    manager->RecalcLayout();
    return TRUE;
}

BOOL CMDIChildWndEx::RestoreTabbedPane(BOOL restoreDocking) {
    auto* pane = GetTabbedPane();
    auto* owner = PermanentWindow<CMDIFrameWndEx>(::GetParent(::GetParent(m_hWnd)));
    if (!pane || !owner || !ReparentTabbedPane(pane->m_hWnd, owner->m_hWnd)) return FALSE;
    m_pTabbedControlBar = nullptr;
    auto* manager = openmfc::detail::mfccore::DockingManagerForMdiFrame(owner);
    ::ShowWindow(pane->m_hWnd, SW_HIDE);

    std::optional<openmfc::docking_state::PaneFloatRestore> docked;
    {
        std::lock_guard<std::mutex> lock(g_paneCoreStateMutex_Mfccore);
        auto& state = g_paneCoreState_Mfccore[pane];
        state.parent = owner;
        state.visible = FALSE;
        docked = state.floatRestore;
    }
    if (!restoreDocking) {
        impl__AddHiddenMDITabbedBar_CDockingManager__QEAAXPEAVCDockablePane___Z(manager, pane);
        return TRUE;
    }

    pane->m_bIsMDITabbed = FALSE;
    Virtual<126>(impl__EnableGripper_CDockablePane__UEAAXH_Z)(pane, TRUE);
    if (pane->m_bWasFloatingBeforeTabbed) {
        const auto& bounds = pane->m_recentDockInfo.m_layout.m_rectRecentFloatingRect;
        if (pane->FloatPaneWindow(bounds, 2, true, manager)) {
            if (docked) {
                auto& recent = pane->m_recentDockInfo.m_layout;
                pane->m_rectSavedDockedRect = docked->bounds;
                recent.m_dwRecentAlignmentToFrame = docked->style & CBRS_ALIGN_ANY;
                recent.m_hRecentDefaultSlider = docked->divider;
                recent.m_nRecentTabNumber = docked->tabIndex;
                std::lock_guard<std::mutex> lock(g_paneCoreStateMutex_Mfccore);
                g_paneCoreState_Mfccore[pane].floatRestore = docked;
            }
            return TRUE;
        }
    }

    bool inGroup = false;
    if (docked) {
        pane->m_dwStyle = docked->style;
        auto* group = PermanentWindow<CBaseTabbedPane>(docked->tabGroup);
        if (group && group->GetTabs()) {
            const int index = (std::min)(docked->tabIndex, group->GetTabs()->GetTabsCount());
            inGroup = index >= 0 && group->InsertTab(pane, index, FALSE, FALSE, docked->detachable);
        }
        if (!inGroup) {
            HWND parent = owner->m_hWnd;
            if (!docked->tabGroup && ::IsWindow(docked->parent) && ReparentTabbedPane(pane->m_hWnd, docked->parent))
                parent = docked->parent;
            auto bounds = docked->bounds;
            if (!docked->tabGroup && parent != docked->parent && ::IsWindow(docked->parent))
                ::MapWindowPoints(docked->parent, parent, reinterpret_cast<POINT*>(&bounds), 2);
            ::SetWindowPos(pane->m_hWnd, nullptr, bounds.left, bounds.top, bounds.right - bounds.left,
                bounds.bottom - bounds.top, SWP_NOACTIVATE | SWP_NOZORDER);
            auto* divider = docked->reservedDivider ? openmfc::detail::ReservedPaneDivider(*pane) :
                PermanentWindow<CPaneDivider>(docked->divider);
            if (divider) divider->AddPane(pane);
        }
    }
    openmfc::detail::ForgetDividerPane(*pane);
    pane->m_bWasFloatingBeforeTabbed = FALSE;
    {
        std::lock_guard<std::mutex> lock(g_paneCoreStateMutex_Mfccore);
        auto& state = g_paneCoreState_Mfccore[pane];
        state.parent = static_cast<CWnd*>(CWnd::FromHandlePermanent(::GetParent(pane->m_hWnd)));
        state.floatRestore.reset();
    }
    if (manager) {
        if (!inGroup) manager->HidePane(pane);
        manager->RecalcLayout();
    }
    return TRUE;
}

void CMDIChildWndEx::AddTabbedPane(CDockablePane* pane) {
    if (pane) AttachTabbedPane(*pane);
}

// Symbol: ?AddTabbedPane@CMDIChildWndEx@@QEAAXPEAVCDockablePane@@@Z
extern "C" void MS_ABI impl__AddTabbedPane_CMDIChildWndEx__QEAAXPEAVCDockablePane___Z(
    CMDIChildWndEx* pThis, CDockablePane* pPane) {
    if (pThis) pThis->AddTabbedPane(pPane);
}

// ---------------------------------------------------------------------------
// Taskbar
// ---------------------------------------------------------------------------

// Symbol: ?IsTaskbarTabsSupportEnabled@CMDIChildWndEx@@QEAAHXZ
extern "C" int MS_ABI impl__IsTaskbarTabsSupportEnabled_CMDIChildWndEx__QEAAHXZ(
    CMDIChildWndEx* pThis) {
    auto* app = AfxGetApp();
    return pThis && pThis->m_hWnd && app && app->IsTaskbarInteractionEnabled() &&
        pThis->CanShowOnTaskBarTabs() && !(pThis->GetStyle() & WS_SYSMENU);
}

// Symbol: ?IsRegisteredWithTaskbarTabs@CMDIChildWndEx@@QEAAHXZ
extern "C" int MS_ABI impl__IsRegisteredWithTaskbarTabs_CMDIChildWndEx__QEAAHXZ(
    CMDIChildWndEx* pThis) {
    return pThis && pThis->m_bTabRegistered;
}

// Symbol: ?RegisterTaskbarTab@CMDIChildWndEx@@UEAAXPEAV1@@Z
extern "C" void MS_ABI impl__RegisterTaskbarTab_CMDIChildWndEx__UEAAXPEAV1__Z(
    CMDIChildWndEx* child, CMDIChildWndEx* before) {
    if (!impl__IsTaskbarTabsSupportEnabled_CMDIChildWndEx__QEAAHXZ(child) || child->m_bTabRegistered) return;
    auto* frame = TaskbarFrame(child);
    auto* shell = GetShellTaskbar();
    if (!frame) return;
    auto& tab = child->m_tabProxyWnd;
    if (!tab.m_hWnd) {
        constexpr int offScreen = -32000;
        const CString text = child->GetFrameText();
        if (!tab.CreateEx(WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE, 
                impl__AfxRegisterWndClass__YAPEB_WIPEAUHICON____PEAUHBRUSH____0_Z(0, nullptr, nullptr, nullptr), text,
                WS_POPUP | WS_OVERLAPPEDWINDOW, offScreen, offScreen, 10, 10, nullptr, nullptr)) return;
    }
    tab.SetRelatedMDIChildFrame(child);
    // Without a taskbar the proxy window works all the same.
    child->m_bTabRegistered = !shell || SUCCEEDED(shell->RegisterTab(tab.m_hWnd, frame->m_hWnd));

    // Without a neighbour that is already on the taskbar the tab is given up again.
    if (shell && !before)
        before = static_cast<CMDIChildWndEx*>(impl__FindNextRegisteredWithTaskbarMDIChild_CMDIClientAreaWnd__QEAAPEAVCMDIChildWndEx__PEAV2__Z(
            openmfc::detail::mdi::ExistingClientArea(frame), child));
    if (!child->m_bTabRegistered || (shell && (!before || FAILED(shell->SetTabOrder(tab.m_hWnd, TaskbarWindow(before)))))) {
        impl__UnregisterTaskbarTab_CMDIChildWndEx__QEAAXH_Z(child, TRUE);
        return;
    }
    if (frame->MDIGetActive() == child) impl__SetTaskbarTabActive_CMDIChildWndEx__QEAAXXZ(child);
    UseIconicBitmaps(tab.m_hWnd);
    impl__SetTaskbarTabProperties_CMDIChildWndEx__QEAAXK_Z(child, impl__m_dwDefaultTaskbarTabPropertyFlags_CMDIChildWndEx__2KA);
    child->SetTaskbarTabText(child->GetFrameText());
    impl__InvalidateIconicBitmaps_CMDIChildWndEx__QEAAHXZ(child);
}

// Symbol: ?UnregisterTaskbarTab@CMDIChildWndEx@@QEAAXH@Z
extern "C" void MS_ABI impl__UnregisterTaskbarTab_CMDIChildWndEx__QEAAXH_Z(
    CMDIChildWndEx* child, int checkRegistered) {
    const HWND tab = TaskbarWindow(child);
    if (!tab) return;
    child->m_bTabRegistered = FALSE;
    if (auto* shell = GetShellTaskbar()) shell->UnregisterTab(tab);
    if (TaskbarWindow(child) == tab) ::DestroyWindow(tab);
    if (!checkRegistered) return;
    auto* frame = TaskbarFrame(child);
    if (frame && !impl__GetRegisteredWithTaskBarMDIChildCount_CMDIFrameWndEx__QEAAHXZ(frame))
        if (auto* shell = GetShellTaskbar()) shell->SetThumbnailClip(frame->m_hWnd, nullptr);
}

// Symbol: ?SetTaskbarTabActive@CMDIChildWndEx@@QEAAXXZ
extern "C" void MS_ABI impl__SetTaskbarTabActive_CMDIChildWndEx__QEAAXXZ(CMDIChildWndEx* child) {
    if (!impl__IsTaskbarTabsSupportEnabled_CMDIChildWndEx__QEAAHXZ(child)) return;
    if (auto* shell = GetShellTaskbar()) {
        auto* frame = TaskbarFrame(child);
        shell->SetTabActive(TaskbarWindow(child), frame ? frame->m_hWnd : nullptr, 0);
    }
}

// Symbol: ?SetTaskbarTabOrder@CMDIChildWndEx@@QEAAXPEAV1@@Z
extern "C" void MS_ABI impl__SetTaskbarTabOrder_CMDIChildWndEx__QEAAXPEAV1__Z(
    CMDIChildWndEx* child, CMDIChildWndEx* before) {
    if (!impl__IsTaskbarTabsSupportEnabled_CMDIChildWndEx__QEAAHXZ(child) || !TaskbarWindow(child)) return;
    if (auto* shell = GetShellTaskbar()) shell->SetTabOrder(TaskbarWindow(child), TaskbarWindow(before));
}

// Symbol: ?SetTaskbarTabProperties@CMDIChildWndEx@@QEAAXK@Z
extern "C" void MS_ABI impl__SetTaskbarTabProperties_CMDIChildWndEx__QEAAXK_Z(CMDIChildWndEx* child, DWORD flags) {
    if (!impl__IsTaskbarTabsSupportEnabled_CMDIChildWndEx__QEAAHXZ(child) || !TaskbarWindow(child)) return;
    auto* shell = GetShellTaskbar();
    ITaskbarList4* extended = nullptr;
    if (shell && SUCCEEDED(shell->QueryInterface(IID_PPV_ARGS(&extended)))) {
        extended->SetTabProperties(TaskbarWindow(child), static_cast<STPFLAG>(flags));
        extended->Release();
    }
}

// Symbol: ?SetTaskbarTabText@CMDIChildWndEx@@MEAAXPEB_W@Z
extern "C" void MS_ABI impl__SetTaskbarTabText_CMDIChildWndEx__MEAAXPEB_W_Z(CMDIChildWndEx* pThis, const wchar_t* lpszTabText) {
    if (!lpszTabText || !impl__IsTaskbarTabsSupportEnabled_CMDIChildWndEx__QEAAHXZ(pThis)) return;
    const HWND tab = TaskbarWindow(pThis);
    auto* frame = TaskbarFrame(pThis);
    if (!tab || !frame) return;
    CString caption(lpszTabText);
    const DWORD style = frame->GetStyle();
    if (style & FWS_ADDTOTITLE) {
        const CString title = openmfc::detail::frame::Title(frame);
        caption = style & FWS_PREFIXTITLE ? caption + L" - " + title : title + L" - " + caption;
    }
    ::SetWindowTextW(tab, caption);
}

// Symbol: ?UpdateTaskbarTabIcon@CMDIChildWndEx@@UEAAXPEAUHICON__@@@Z
extern "C" void MS_ABI impl__UpdateTaskbarTabIcon_CMDIChildWndEx__UEAAXPEAUHICON_____Z(
    CMDIChildWndEx* pThis, HICON hIcon) {
    if (const HWND tab = TaskbarWindow(pThis)) ::SendMessageW(tab, WM_SETICON, ICON_SMALL, reinterpret_cast<LPARAM>(hIcon));
}

// Symbol: ?InvalidateIconicBitmaps@CMDIChildWndEx@@QEAAHXZ
extern "C" int MS_ABI impl__InvalidateIconicBitmaps_CMDIChildWndEx__QEAAHXZ(
    CMDIChildWndEx* pThis) {
    using Invalidate = HRESULT (WINAPI*)(HWND);
    if (!impl__IsTaskbarTabsSupportEnabled_CMDIChildWndEx__QEAAHXZ(pThis) || !pThis->m_bTabRegistered) return FALSE;
    if (pThis->m_bEnableTaskbarThumbnailClip) pThis->SetTaskbarThumbnailClipRect(pThis->GetTaskbarThumbnailClipRect());
    static const HMODULE library = ::LoadLibraryExW(L"dwmapi.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    const auto invalidate = library ? reinterpret_cast<Invalidate>(::GetProcAddress(library, "DwmInvalidateIconicBitmaps")) : nullptr;
    if (invalidate) invalidate(pThis->m_tabProxyWnd.m_hWnd);
    return TRUE;    // whether or not there is a thumbnail to refresh
}

// Symbol: ?EnableTaskbarThumbnailClipRect@CMDIChildWndEx@@QEAAXH@Z
extern "C" void MS_ABI impl__EnableTaskbarThumbnailClipRect_CMDIChildWndEx__QEAAXH_Z(
    CMDIChildWndEx* pThis, int bEnable) {
    if (!pThis) return;
    pThis->m_bEnableTaskbarThumbnailClip = bEnable;
    pThis->SetTaskbarThumbnailClipRect(bEnable ? pThis->GetTaskbarThumbnailClipRect() : CRect(0, 0, 0, 0));
}

// In screen coordinates.
// Symbol: ?GetTaskbarThumbnailClipRect@CMDIChildWndEx@@UEBA?AVCRect@@XZ
extern "C" CRect* MS_ABI impl__GetTaskbarThumbnailClipRect_CMDIChildWndEx__UEBA_AVCRect__XZ(
    const CMDIChildWndEx* pThis, CRect* pRet) {
    ::new (pRet) CRect(0, 0, 0, 0);
    if (pThis && pThis->m_hWnd) ::GetWindowRect(pThis->m_hWnd, *pRet);
    return pRet;
}

// The thumbnail of the main window shows its active document.
// Symbol: ?SetTaskbarThumbnailClipRect@CMDIChildWndEx@@MEAAHVCRect@@@Z
extern "C" int MS_ABI impl__SetTaskbarThumbnailClipRect_CMDIChildWndEx__MEAAHVCRect___Z(CMDIChildWndEx* pThis, const CRect& rectClip) {
    auto* frame = pThis ? TaskbarFrame(pThis) : nullptr;
    if (!frame || frame->MDIGetActive() != pThis) return FALSE;
    auto* shell = GetShellTaskbar();
    if (!shell) return FALSE;
    CRect clip = rectClip;
    if (clip.IsRectEmpty()) return SUCCEEDED(shell->SetThumbnailClip(frame->m_hWnd, nullptr));
    ::MapWindowPoints(nullptr, frame->m_hWnd, reinterpret_cast<POINT*>(static_cast<RECT*>(clip)), 2);
    return SUCCEEDED(shell->SetThumbnailClip(frame->m_hWnd, clip));
}

// Symbol: ?GetTaskbarPreviewWnd@CMDIChildWndEx@@UEAAPEAVCWnd@@XZ
extern "C" CWnd* MS_ABI impl__GetTaskbarPreviewWnd_CMDIChildWndEx__UEAAPEAVCWnd__XZ(
    CMDIChildWndEx* pThis) {
    if (!pThis || !pThis->m_hWnd) return nullptr;
    if (auto* pane = pThis->GetTabbedPane()) return pane;
    return pThis->GetDlgItem(AFX_IDW_PANE_FIRST);
}

// Symbol: ?OnTaskbarTabThumbnailStretch@CMDIChildWndEx@@UEAAHPEAUHBITMAP__@@AEBVCRect@@01@Z
extern "C" int MS_ABI impl__OnTaskbarTabThumbnailStretch_CMDIChildWndEx__UEAAHPEAUHBITMAP____AEBVCRect__01_Z(
    CMDIChildWndEx* pThis, HBITMAP hBmpDst, const CRect& rectDst, HBITMAP hBmpSrc, const CRect& rectSrc) {
    return hBmpDst && hBmpSrc && StretchSmoothly(hBmpDst, rectDst, hBmpSrc);
}

// Activation without a click brings the document and its frame forward. A click
// is reported through OnTaskbarTabThumbnailMouseActivate.
// Symbol: ?OnTaskbarTabThumbnailActivate@CMDIChildWndEx@@UEAAXIPEAVCWnd@@H@Z
extern "C" void MS_ABI impl__OnTaskbarTabThumbnailActivate_CMDIChildWndEx__UEAAXIPEAVCWnd__H_Z(
    CMDIChildWndEx* pThis, unsigned int nState, CWnd*, int) {
    if (pThis && nState == WA_ACTIVE) pThis->ActivateTopLevelFrame();
}
// Symbol: ?OnTaskbarTabThumbnailMouseActivate@CMDIChildWndEx@@UEAAHPEAVCWnd@@II@Z
extern "C" int MS_ABI impl__OnTaskbarTabThumbnailMouseActivate_CMDIChildWndEx__UEAAHPEAVCWnd__II_Z(
    CMDIChildWndEx* pThis, CWnd*, unsigned int, unsigned int message) {
    if (!pThis) return FALSE;
    if (message == WM_LBUTTONUP) pThis->ActivateTopLevelFrame();
    return TRUE;
}

// The main window finishes its activation after the taskbar has done its part.
// Symbol: ?ActivateTopLevelFrame@CMDIChildWndEx@@MEAAXXZ
extern "C" void MS_ABI impl__ActivateTopLevelFrame_CMDIChildWndEx__MEAAXXZ(
    CMDIChildWndEx* pThis) {
    auto* frame = pThis ? TaskbarFrame(pThis) : nullptr;
    if (!frame) return;
    const HWND window = frame->m_hWnd, document = pThis->m_hWnd;
    if (frame->MDIGetActive() != pThis) frame->MDIActivate(pThis);
    const BOOL minimized = ::IsIconic(window);
    if (minimized) ::ShowWindow(window, SW_RESTORE);
    else ::SetForegroundWindow(window);
    ::PostMessageW(window, impl__AFX_WM_AFTER_TASKBAR_ACTIVATE__3IA, minimized, reinterpret_cast<LPARAM>(document));
}

// Symbol: ?OnPressTaskbarThmbnailCloseButton@CMDIChildWndEx@@UEAAXXZ
extern "C" void MS_ABI impl__OnPressTaskbarThmbnailCloseButton_CMDIChildWndEx__UEAAXXZ(
    CMDIChildWndEx* pThis) {
    if (pThis && pThis->m_hWnd) ::PostMessageW(pThis->m_hWnd, WM_CLOSE, 0, 0);
}

// Only the window on the taskbar is asked for pictures.
// Symbol: ?OnSendIconicLivePreviewBitmap@CMDIChildWndEx@@IEAAX_K_J@Z
extern "C" void MS_ABI impl__OnSendIconicLivePreviewBitmap_CMDIChildWndEx__IEAAX_K_J_Z(
    CMDIChildWndEx* child, WPARAM, LPARAM) {
    if (child) child->m_tabProxyWnd.OnSendIconicLivePreviewBitmap();
}

// Symbol: ?OnSendIconicThumbnail@CMDIChildWndEx@@IEAAX_K_J@Z
extern "C" void MS_ABI impl__OnSendIconicThumbnail_CMDIChildWndEx__IEAAX_K_J_Z(
    CMDIChildWndEx* child, WPARAM, LPARAM size) {
    if (child) child->m_tabProxyWnd.OnSendIconicThumbnail(HIWORD(size), LOWORD(size));
}
