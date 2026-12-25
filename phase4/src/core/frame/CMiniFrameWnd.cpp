// CMiniFrameWnd: a frame with a small caption, for tool windows that float above
// their owner.
#define OPENMFC_APPCORE_IMPL

#include "detail/MfccoreSupport.h"

#include "detail/FrameActivation.h"
#include "detail/MessageMapEntries.h"
#include <utility>

extern "C" int MS_ABI impl__PreCreateWindow_CFrameWnd__MEAAHAEAUtagCREATESTRUCTW___Z(CFrameWnd*, CREATESTRUCTW&);
extern "C" const wchar_t* MS_ABI impl__AfxRegisterWndClass__YAPEB_WIPEAUHICON____PEAUHBRUSH____0_Z(
    UINT, HCURSOR, HBRUSH, HICON);

namespace {
using namespace openmfc::detail::frame;

constexpr UINT messageQueryCenterWnd = 0x036b;   // WM_QUERYCENTERWND
constexpr UINT keepMiniActive = 0x0200;          // WF_KEEPMINIACTIVE

// The MFS_ styles.
constexpr DWORD syncActive = 0x0100, thickFrameAround = 0x0200, thickFrame = 0x0400, moveFrame = 0x0800,
                blockSysMenu = 0x1000;
}

CMiniFrameWnd::CMiniFrameWnd() : m_bActive(FALSE) {}

CMiniFrameWnd::~CMiniFrameWnd() {
    // A frame deletes itself with its window, but not a second time.
    const CFrameWnd* const outer = std::exchange(openmfc::detail::frame::inDestructor, this);
    DestroyWindow();
    openmfc::detail::frame::inDestructor = outer;
}

void AFXAPI CMiniFrameWnd::CalcBorders(RECT* rect, DWORD style, DWORD) {
    ::AdjustWindowRectEx(rect, style, FALSE, WS_EX_TOOLWINDOW);
}

BOOL CMiniFrameWnd::Create(const wchar_t* className, const wchar_t* title, DWORD style,
                           const RECT& rect, CWnd* parent, UINT id) {
    return CMiniFrameWnd::CreateEx(0, className, title, style, rect, parent, id);
}

BOOL CMiniFrameWnd::CreateEx(DWORD exStyle, const wchar_t* className, const wchar_t* title,
                             DWORD style, const RECT& rect, CWnd* parent, UINT id) {
    m_strCaption = title;
    if (!className)
        className = impl__AfxRegisterWndClass__YAPEB_WIPEAUHICON____PEAUHBRUSH____0_Z(
            CS_DBLCLKS, ::LoadCursorW(nullptr, IDC_ARROW), nullptr, nullptr);
    return CWnd::CreateEx(exStyle, className, title, style, rect.left, rect.top, rect.right - rect.left,
                          rect.bottom - rect.top, parent ? parent->m_hWnd : nullptr,
                          reinterpret_cast<HMENU>(static_cast<UINT_PTR>(id)), nullptr);
}

BOOL CMiniFrameWnd::PreCreateWindow(CREATESTRUCTW& create) {
    if (create.style & (thickFrame | thickFrameAround)) create.style |= WS_THICKFRAME;
    if (!CFrameWnd::PreCreateWindow(create)) return FALSE;
    create.dwExStyle &= ~WS_EX_CLIENTEDGE;
    if (create.style & WS_CAPTION) create.dwExStyle |= WS_EX_TOOLWINDOW;
    return TRUE;
}

BOOL CMiniFrameWnd::OnNcCreate(CREATESTRUCTW*) {
    if (!Default()) return FALSE;
    // The caption starts in the state of the owner.
    if (GetStyle() & syncActive)
        SendMessage(messageFloatStatus, KeepsFrameActive(GetTopLevelParent(), ::GetForegroundWindow()) ? floatActivate : floatDeactivate);
    return TRUE;
}

BOOL CMiniFrameWnd::OnNcActivate(BOOL) {
    // A window that follows its owner changes its caption in OnFloatStatus only.
    if (GetStyle() & syncActive) return !(m_nFlags & keepMiniActive);
    return static_cast<BOOL>(Default());
}

LRESULT CMiniFrameWnd::OnFloatStatus(WPARAM flags, LPARAM) {
    if (flags & (floatShow | floatHide))
        SetWindowPos(nullptr, 0, 0, 0, 0, SWP_NOZORDER | SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE |
                     (flags & floatShow ? SWP_SHOWWINDOW : SWP_HIDEWINDOW));
    if (flags & (floatEnable | floatDisable)) EnableWindow((flags & floatEnable) != 0);
    if (!(GetStyle() & syncActive)) return FALSE;
    if (flags & (floatActivate | floatDeactivate)) {
        // Without the style OnNcActivate lets Windows draw the caption.
        CWnd::ModifyStyle(m_hWnd, syncActive, 0, 0);
        SendMessage(WM_NCACTIVATE, (flags & floatActivate) != 0);
        CWnd::ModifyStyle(m_hWnd, 0, syncActive, 0);
    }
    return (flags & floatSyncActive) != 0;
}

LRESULT CMiniFrameWnd::OnNcHitTest(CPoint point) {
    const LRESULT hit = Default();
    const DWORD style = GetStyle();
    if (hit == HTSYSMENU) return style & blockSysMenu ? HTCAPTION : hit;
    const bool border = hit == HTSIZE || (hit >= HTLEFT && hit <= HTBOTTOMRIGHT);
    if (!border) return hit;
    if (style & moveFrame) return HTCAPTION;
    if (!(style & thickFrameAround)) return hit;
    // The corners belong to the edges, so the window is sized in one direction.
    RECT window;
    ::GetWindowRect(m_hWnd, &window);
    const int edge = ::GetSystemMetrics(SM_CYFRAME);
    switch (hit) {
    case HTTOPLEFT: return point.y < window.top + edge ? HTTOP : HTLEFT;
    case HTTOPRIGHT: return point.y < window.top + edge ? HTTOP : HTRIGHT;
    case HTBOTTOMLEFT: return point.y > window.bottom - edge ? HTBOTTOM : HTLEFT;
    case HTSIZE:
    case HTBOTTOMRIGHT: return point.y > window.bottom - edge ? HTBOTTOM : HTRIGHT;
    default: return hit;
    }
}

void CMiniFrameWnd::OnGetMinMaxInfo(MINMAXINFO* info) {
    RECT rect{};
    CalcBorders(&rect, GetStyle(), GetExStyle());
    info->ptMinTrackSize.x = rect.right - rect.left;
    info->ptMinTrackSize.y = rect.bottom - rect.top;
}

LRESULT CMiniFrameWnd::OnQueryCenterWnd(WPARAM, LPARAM) {
    // Dialogs are centered in the owner, which may name another window in turn.
    const HWND parent = ::GetParent(m_hWnd);
    const LRESULT window = parent ? ::SendMessageW(parent, messageQueryCenterWnd, 0, 0) : 0;
    return window ? window : reinterpret_cast<LRESULT>(parent);
}

void CMiniFrameWnd::OnSysCommand(UINT command, LPARAM lParam) {
    const UINT type = command & 0xfff0;
    // A key for the menu goes to the owner; without one it would come back here.
    const bool own = type == SC_CLOSE || (type == SC_KEYMENU && lParam && GetTopLevelParent() == this);
    if (own || !HandleFloatingSysCommand(command, lParam)) Default();
}

// Symbol: ?CalcBorders@CMiniFrameWnd@@SAXPEAUtagRECT@@KK@Z
extern "C" void MS_ABI impl__CalcBorders_CMiniFrameWnd__SAXPEAUtagRECT__KK_Z(
    RECT* lpClientRect, unsigned long dwStyle, unsigned long dwExStyle) {
    CMiniFrameWnd::CalcBorders(lpClientRect, dwStyle, dwExStyle);
}

// Symbol: ?Create@CMiniFrameWnd@@UEAAHPEB_W0KAEBUtagRECT@@PEAVCWnd@@I@Z
extern "C" int MS_ABI impl__Create_CMiniFrameWnd__UEAAHPEB_W0KAEBUtagRECT__PEAVCWnd__I_Z(
    CMiniFrameWnd* pThis, const wchar_t* lpClassName, const wchar_t* lpWindowName,
    unsigned long dwStyle, const RECT& rect, CWnd* pParentWnd, unsigned int nID) {
    return pThis->CMiniFrameWnd::Create(lpClassName, lpWindowName, dwStyle, rect, pParentWnd, nID);
}

// Symbol: ?CreateEx@CMiniFrameWnd@@UEAAHKPEB_W0KAEBUtagRECT@@PEAVCWnd@@I@Z
extern "C" int MS_ABI impl__CreateEx_CMiniFrameWnd__UEAAHKPEB_W0KAEBUtagRECT__PEAVCWnd__I_Z(
    CMiniFrameWnd* pThis, DWORD dwExStyle, const wchar_t* lpClassName, const wchar_t* lpWindowName,
    DWORD dwStyle, const RECT& rect, CWnd* pParentWnd, UINT nID) {
    return pThis->CMiniFrameWnd::CreateEx(dwExStyle, lpClassName, lpWindowName, dwStyle, rect, pParentWnd, nID);
}

// Symbol: ?CreateObject@CMiniFrameWnd@@SAPEAVCObject@@XZ
extern "C" CObject* MS_ABI impl__CreateObject_CMiniFrameWnd__SAPEAVCObject__XZ() { return new CMiniFrameWnd; }

// Symbol: ?OnFloatStatus@CMiniFrameWnd@@QEAA_J_K_J@Z
extern "C" __int64 MS_ABI impl__OnFloatStatus_CMiniFrameWnd__QEAA_J_K_J_Z(
    CMiniFrameWnd* pThis, unsigned __int64 wParam, __int64 lParam) {
    return pThis->OnFloatStatus(wParam, lParam);
}

// Symbol: ?OnGetMinMaxInfo@CMiniFrameWnd@@QEAAXPEAUtagMINMAXINFO@@@Z
extern "C" void MS_ABI impl__OnGetMinMaxInfo_CMiniFrameWnd__QEAAXPEAUtagMINMAXINFO___Z(
    CMiniFrameWnd* pThis, MINMAXINFO* pMMI) {
    pThis->OnGetMinMaxInfo(pMMI);
}

// Symbol: ?OnNcActivate@CMiniFrameWnd@@QEAAHH@Z
extern "C" int MS_ABI impl__OnNcActivate_CMiniFrameWnd__QEAAHH_Z(CMiniFrameWnd* pThis, int bActive) {
    return pThis->OnNcActivate(bActive);
}

// Symbol: ?OnNcCreate@CMiniFrameWnd@@QEAAHPEAUtagCREATESTRUCTW@@@Z
extern "C" int MS_ABI impl__OnNcCreate_CMiniFrameWnd__QEAAHPEAUtagCREATESTRUCTW___Z(
    CMiniFrameWnd* pThis, CREATESTRUCTW* lpcs) {
    return pThis->OnNcCreate(lpcs);
}

// Symbol: ?OnNcHitTest@CMiniFrameWnd@@QEAA_JVCPoint@@@Z
extern "C" __int64 MS_ABI impl__OnNcHitTest_CMiniFrameWnd__QEAA_JVCPoint___Z(
    CMiniFrameWnd* pThis, long long point) {
    return pThis->OnNcHitTest(CPoint(static_cast<LONG>(point), static_cast<LONG>(point >> 32)));
}

// Symbol: ?OnQueryCenterWnd@CMiniFrameWnd@@QEAA_J_K_J@Z
extern "C" __int64 MS_ABI impl__OnQueryCenterWnd_CMiniFrameWnd__QEAA_J_K_J_Z(
    CMiniFrameWnd* pThis, unsigned __int64 wParam, __int64 lParam) {
    return pThis->OnQueryCenterWnd(wParam, lParam);
}

// Symbol: ?OnSysCommand@CMiniFrameWnd@@QEAAXI_J@Z
extern "C" void MS_ABI impl__OnSysCommand_CMiniFrameWnd__QEAAXI_J_Z(
    CMiniFrameWnd* pThis, unsigned int nID, __int64 lParam) {
    pThis->OnSysCommand(nID, lParam);
}

// Symbol: ?PreCreateWindow@CMiniFrameWnd@@MEAAHAEAUtagCREATESTRUCTW@@@Z
extern "C" int MS_ABI impl__PreCreateWindow_CMiniFrameWnd__MEAAHAEAUtagCREATESTRUCTW___Z(
    CMiniFrameWnd* pThis, CREATESTRUCTW& cs) {
    struct Access : CMiniFrameWnd { using CMiniFrameWnd::PreCreateWindow; };
    return static_cast<Access*>(pThis)->Access::PreCreateWindow(cs);
}

OPENMFC_BEGIN_MESSAGE_MAP(CMiniFrameWnd, CFrameWnd)
    OPENMFC_MAP_ENTRY(WM_NCACTIVATE, 0, 0, 0, AfxSig_b_b_v, &ThisClass::OnNcActivate)
    ON_WM_NCHITTEST()
    OPENMFC_MAP_ENTRY(WM_SYSCOMMAND, 0, 0, 0, AfxSig_v_w_l, &ThisClass::OnSysCommand)
    ON_WM_GETMINMAXINFO()
    OPENMFC_MAP_ENTRY(WM_NCCREATE, 0, 0, 0, AfxSig_i_v_s, &ThisClass::OnNcCreate)
    ON_MESSAGE(messageFloatStatus, &ThisClass::OnFloatStatus)
    ON_MESSAGE(messageQueryCenterWnd, &ThisClass::OnQueryCenterWnd)
END_MESSAGE_MAP()

// Symbol: ?GetMessageMap@CMiniFrameWnd@@MEBAPEBUAFX_MSGMAP@@XZ
extern "C" const AFX_MSGMAP* impl__GetMessageMap_CMiniFrameWnd__MEBAPEBUAFX_MSGMAP__XZ(const void*) {
    return CMiniFrameWnd::GetThisMessageMap();
}

// Symbol: ?GetThisMessageMap@CMiniFrameWnd@@KAPEBUAFX_MSGMAP@@XZ
extern "C" const AFX_MSGMAP* impl__GetThisMessageMap_CMiniFrameWnd__KAPEBUAFX_MSGMAP__XZ() {
    return CMiniFrameWnd::GetThisMessageMap();
}
