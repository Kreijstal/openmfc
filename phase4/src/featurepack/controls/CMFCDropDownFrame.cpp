// The popup borrows the source toolbar's buttons and image strips.
#define OPENMFC_APPCORE_IMPL
#include "detail/CMFCDropDownSupport.h"
#include <algorithm>
#include <new>

extern "C" const wchar_t* MS_ABI impl__AfxRegisterWndClass__YAPEB_WIPEAUHICON____PEAUHBRUSH____0_Z(
    UINT, HCURSOR, HBRUSH, HICON);
extern "C" void MS_ABI impl__CopyTemp_CMFCToolBarImages__IEAAXAEAV1__Z(CMFCToolBarImages*, CMFCToolBarImages*);
extern "C" void MS_ABI impl__OnSize_CFrameWnd__IEAAXIHH_Z(CFrameWnd*, UINT, int, int);
extern "C" void MS_ABI impl__OnDestroy_CFrameWnd__IEAAXXZ(CFrameWnd*);
extern "C" CSize* MS_ABI impl__CalcSize_CMFCToolBar__UEAA_AVCSize__H_Z(CMFCToolBar*, CSize*, BOOL);
extern "C" void MS_ABI impl__AdjustLocations_CMFCToolBar__MEAAXXZ(CMFCToolBar*);
extern "C" BOOL impl__m_bCustomizeMode_CMFCToolBar__1HA;
extern CRuntimeClass classCMFCMenuBar;
extern CRuntimeClass classCMFCPopupMenuBar;
extern CRuntimeClass classCMFCToolBar;

// Symbol: ?m_strClassName@CMFCDropDownFrame@@1V?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@A
extern "C" CString impl__m_strClassName_CMFCDropDownFrame__1V__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__A{};
namespace {
CString& frameClass = impl__m_strClassName_CMFCDropDownFrame__1V__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__A;
CMFCToolBar* ParentToolbar(const CMFCDropDownFrame& frame) {
    auto* parent = frame.m_pParentBtn ? frame.m_pParentBtn->m_pWndParent : nullptr;
    if (parent && (parent->IsKindOf(&classCMFCToolBar) || parent->IsKindOf(CMFCToolBar::GetThisClass())))
        return static_cast<CMFCToolBar*>(parent);
    return nullptr;
}
}

BEGIN_MESSAGE_MAP(CMFCDropDownFrame, CMiniFrameWnd)
    ON_WM_CREATE()
    ON_WM_DESTROY()
    ON_WM_PAINT()
    ON_WM_ERASEBKGND()
    ON_WM_SIZE()
    ON_MESSAGE(WM_MOUSEACTIVATE, &CMFCDropDownFrame::OnMouseActivate)
    ON_MESSAGE(WM_ACTIVATEAPP, &CMFCDropDownFrame::OnActivateApp)
END_MESSAGE_MAP()

CMFCDropDownFrame::~CMFCDropDownFrame() {
    m_wndToolBar.m_Buttons.RemoveAll();
    if (m_bAutoDestroy && m_wndToolBar.m_hWnd) m_wndToolBar.DestroyWindow();
}

BOOL CMFCDropDownFrame::Create(CWnd* parent, int x, int y, CMFCDropDownToolBar* source) {
    if (!parent || !source || !parent->m_hWnd || m_hWnd) return FALSE;
    if (frameClass.IsEmpty()) {
        const wchar_t* name = impl__AfxRegisterWndClass__YAPEB_WIPEAUHICON____PEAUHBRUSH____0_Z(
            CS_SAVEBITS, ::LoadCursorW(nullptr, IDC_ARROW), reinterpret_cast<HBRUSH>(COLOR_BTNFACE + 1), nullptr);
        if (!name) return FALSE;
        frameClass = name;
    }
    m_pWndOriginToolbar = source;
    POINT pos{x, y};
    if (x == -1 && y == -1) {
        pos = {5, 5};
        ::ClientToScreen(parent->m_hWnd, &pos);
    }
    m_x = pos.x;
    m_y = pos.y;
    const DWORD rtl = ::GetWindowLongW(parent->m_hWnd, GWL_EXSTYLE) & WS_EX_LAYOUTRTL;
    const RECT initial{x, y, x, y};
    HWND owner = parent->m_hWndOwner ? parent->m_hWndOwner : ::GetParent(parent->m_hWnd);
    if (!CMiniFrameWnd::CreateEx(rtl, frameClass.GetString(), m_strCaption.GetString(), WS_POPUP,
                                 initial, owner ? CWnd::FromHandle(owner) : parent, 0)) return FALSE;
    ::ShowWindow(m_hWnd, SW_SHOWNOACTIVATE);
    return TRUE;
}

int CMFCDropDownFrame::OnCreate(CREATESTRUCTW* create) {
    auto* source = m_pWndOriginToolbar;
    if (!source || !OnCreateHelper(create, nullptr)) return -1;
    auto* bar = ParentToolbar(*this);
    const bool vertical = !bar || (bar->m_dwStyle & 0xa000);
    const DWORD style = WS_CHILD | WS_VISIBLE | (vertical ? 0x5000 : 0xa000);
    if (!m_wndToolBar.CMFCToolBar::CreateEx(this, TBSTYLE_FLAT, style, CRect(), 0xe827)) return -1;

    auto& popup = m_wndToolBar;
    for (auto member : {&CMFCToolBar::m_ImagesLocked, &CMFCToolBar::m_ColdImagesLocked,
                        &CMFCToolBar::m_DisabledImagesLocked, &CMFCToolBar::m_LargeImagesLocked,
                        &CMFCToolBar::m_LargeColdImagesLocked, &CMFCToolBar::m_LargeDisabledImagesLocked})
        impl__CopyTemp_CMFCToolBarImages__IEAAXAEAV1__Z(&(source->*member), &(popup.*member));
    popup.m_sizeButtonLocked = source->m_sizeButtonLocked;
    popup.m_sizeImageLocked = source->m_sizeImageLocked;
    popup.m_sizeCurButtonLocked = source->m_sizeCurButtonLocked;
    popup.m_sizeCurImageLocked = source->m_sizeCurImageLocked;
    popup.m_dwStyle &= ~0x00400000u;
    popup.m_hWndOwner = source->m_hWndOwner ? source->m_hWndOwner : ::GetParent(source->m_hWnd);
    popup.m_bRouteCommandsViaFrame = source->m_bRouteCommandsViaFrame;
    auto& state = g_toolBarStates[&popup];
    state.buttonSize = source->GetButtonSize();
    state.imageSize = source->m_sizeCurImageLocked;
    for (int i = 0; i < source->GetCount(); ++i) {
        CMFCToolBarButton* button = source->GetButton(i);
        popup.m_Buttons.AddTail(button);
        state.buttons.push_back(button);
    }
    RecalcLayout();
    ::SetCapture(popup.m_hWnd);
    return 0;
}

void CMFCDropDownFrame::RecalcLayout(BOOL) {
    if (!m_hWnd || !m_wndToolBar.m_hWnd) return;
    auto* parent = ParentToolbar(*this);
    const BOOL vertical = !parent || (parent->m_dwStyle & 0xa000);
    CSize size;
    impl__CalcSize_CMFCToolBar__UEAA_AVCSize__H_Z(&m_wndToolBar, &size, vertical);
    size.cx += 6;
    size.cy += 6;
    MONITORINFO info{sizeof(info)};
    if (!::GetMonitorInfoW(::MonitorFromPoint({m_x, m_y}, MONITOR_DEFAULTTONEAREST), &info))
        ::SystemParametersInfoW(SPI_GETWORKAREA, 0, &info.rcWork, 0);
    if (m_x + size.cx > info.rcWork.right) {
        RECT bounds{};
        if (!vertical && ::GetWindowRect(parent->m_hWnd, &bounds)) m_x = bounds.left - size.cx;
        else m_x = info.rcWork.right - size.cx - 1;
    }
    if (m_y + size.cy > info.rcWork.bottom) {
        m_y -= size.cy;
        if (m_pParentBtn) m_y -= m_pParentBtn->m_rect.Height() + 4;
        else m_y = (std::max)(m_y, static_cast<int>(info.rcWork.top));
    }
    ::SetWindowPos(m_hWnd, nullptr, m_x, m_y, size.cx, size.cy, SWP_NOZORDER | SWP_NOACTIVATE);
}

void CMFCDropDownFrame::OnSize(UINT type, int width, int height) {
    impl__OnSize_CFrameWnd__IEAAXIHH_Z(this, type, width, height);
    if (m_wndToolBar.m_hWnd) {
        ::SetWindowPos(m_wndToolBar.m_hWnd, nullptr, 2, 2, width - 4, height - 4, SWP_NOZORDER | SWP_NOACTIVATE);
        impl__AdjustLocations_CMFCToolBar__MEAAXXZ(&m_wndToolBar);
    }
}

LRESULT CMFCDropDownFrame::OnActivateApp(WPARAM active, LPARAM) {
    if (!active && !impl__m_bCustomizeMode_CMFCToolBar__1HA) ::SendMessageW(m_hWnd, WM_CLOSE, 0, 0);
    return 0;
}

BOOL CMFCDropDownFrame::OnEraseBkgnd(CDC* dc) {
    RECT bounds{};
    ::GetClientRect(m_hWnd, &bounds);
    ::FillRect(dc->GetSafeHdc(), &bounds, ::GetSysColorBrush(COLOR_BTNFACE));
    return TRUE;
}

void CMFCDropDownFrame::OnPaint() {
    PAINTSTRUCT paint{};
    HDC dc = ::BeginPaint(m_hWnd, &paint);
    RECT bounds{};
    ::GetClientRect(m_hWnd, &bounds);
    ::DrawEdge(dc, &bounds, EDGE_RAISED, BF_RECT);
    ::EndPaint(m_hWnd, &paint);
}

void CMFCDropDownFrame::OnDestroy() {
    if (m_pParentBtn) {
        m_pParentBtn->m_pPopupMenu = nullptr;
        m_pParentBtn->m_nStyle &= ~0x20000u;
        if (auto* parent = ParentToolbar(*this)) {
            POINT point{};
            ::GetCursorPos(&point);
            ::ScreenToClient(parent->m_hWnd, &point);
            ::SendMessageW(parent->m_hWnd, WM_LBUTTONUP, 0, MAKELPARAM(point.x, point.y));
        }
    }
    impl__OnDestroy_CFrameWnd__IEAAXXZ(this);
}

void CMFCDropDownFrame::PostNcDestroy() {
    if (m_pParentBtn) m_pParentBtn->OnCancelMode();
    delete this;
}

CMFCMenuBar* CMFCDropDownFrame::GetParentMenuBar() const {
    auto* bar = m_pParentBtn ? m_pParentBtn->m_pWndParent : nullptr;
    return bar && (bar->IsKindOf(&classCMFCMenuBar) || bar->IsKindOf(CMFCMenuBar::GetThisClass()))
        ? static_cast<CMFCMenuBar*>(bar) : nullptr;
}

CMFCDropDownFrame* CMFCDropDownFrame::GetParentPopupMenu() const {
    auto* bar = m_pParentBtn ? m_pParentBtn->m_pWndParent : nullptr;
    if (!bar || (!bar->IsKindOf(&classCMFCPopupMenuBar) && !bar->IsKindOf(CMFCPopupMenuBar::GetThisClass())))
        return nullptr;
    auto* frame = bar->GetParent();
    return frame && frame->IsKindOf(&classCMFCDropDownFrame) ? static_cast<CMFCDropDownFrame*>(frame) : nullptr;
}

// SDK export adapters
// Symbol: ?GetMessageMap@CMFCDropDownFrame@@MEBAPEBUAFX_MSGMAP@@XZ
extern "C" const AFX_MSGMAP* MS_ABI impl__GetMessageMap_CMFCDropDownFrame__MEBAPEBUAFX_MSGMAP__XZ(const void*) {
    return CMFCDropDownFrame::GetThisMessageMap();
}
// Symbol: ?GetThisMessageMap@CMFCDropDownFrame@@KAPEBUAFX_MSGMAP@@XZ
extern "C" const AFX_MSGMAP* MS_ABI impl__GetThisMessageMap_CMFCDropDownFrame__KAPEBUAFX_MSGMAP__XZ() {
    return CMFCDropDownFrame::GetThisMessageMap();
}
// Symbol: ??0CMFCDropDownFrame@@QEAA@XZ
extern "C" CMFCDropDownFrame* MS_ABI impl___0CMFCDropDownFrame__QEAA_XZ(CMFCDropDownFrame* self) {
    return new (self) CMFCDropDownFrame();
}
// Symbol: ??1CMFCDropDownFrame@@UEAA@XZ
extern "C" void MS_ABI impl___1CMFCDropDownFrame__UEAA_XZ(CMFCDropDownFrame* self) {
    self->CMFCDropDownFrame::~CMFCDropDownFrame();
}
// Symbol: ?CreateObject@CMFCDropDownFrame@@SAPEAVCObject@@XZ
extern "C" CObject* MS_ABI impl__CreateObject_CMFCDropDownFrame__SAPEAVCObject__XZ() {
    return new CMFCDropDownFrame();
}
// Symbol: ?Create@CMFCDropDownFrame@@UEAAHPEAVCWnd@@HHPEAVCMFCDropDownToolBar@@@Z
extern "C" BOOL MS_ABI impl__Create_CMFCDropDownFrame__UEAAHPEAVCWnd__HHPEAVCMFCDropDownToolBar___Z(
    CMFCDropDownFrame* self, CWnd* parent, int x, int y, CMFCDropDownToolBar* source) {
    return self->CMFCDropDownFrame::Create(parent, x, y, source);
}
// Symbol: ?GetParentMenuBar@CMFCDropDownFrame@@QEBAPEAVCMFCMenuBar@@XZ
extern "C" CMFCMenuBar* MS_ABI impl__GetParentMenuBar_CMFCDropDownFrame__QEBAPEAVCMFCMenuBar__XZ(
    const CMFCDropDownFrame* self) {
    return self->CMFCDropDownFrame::GetParentMenuBar();
}
// Symbol: ?GetParentPopupMenu@CMFCDropDownFrame@@QEBAPEAV1@XZ
extern "C" CMFCDropDownFrame* MS_ABI impl__GetParentPopupMenu_CMFCDropDownFrame__QEBAPEAV1_XZ(
    const CMFCDropDownFrame* self) {
    return self->CMFCDropDownFrame::GetParentPopupMenu();
}
// Symbol: ?OnCreate@CMFCDropDownFrame@@IEAAHPEAUtagCREATESTRUCTW@@@Z
extern "C" int MS_ABI impl__OnCreate_CMFCDropDownFrame__IEAAHPEAUtagCREATESTRUCTW___Z(
    CMFCDropDownFrame* self, CREATESTRUCTW* create) {
    return self->CMFCDropDownFrame::OnCreate(create);
}
// Symbol: ?OnActivateApp@CMFCDropDownFrame@@IEAAXHK@Z
extern "C" void MS_ABI impl__OnActivateApp_CMFCDropDownFrame__IEAAXHK_Z(
    CMFCDropDownFrame* self, BOOL active, DWORD thread) {
    self->CMFCDropDownFrame::OnActivateApp(active, thread);
}
// Symbol: ?OnDestroy@CMFCDropDownFrame@@IEAAXXZ
extern "C" void MS_ABI impl__OnDestroy_CMFCDropDownFrame__IEAAXXZ(CMFCDropDownFrame* self) {
    self->CMFCDropDownFrame::OnDestroy();
}
// Symbol: ?OnPaint@CMFCDropDownFrame@@IEAAXXZ
extern "C" void MS_ABI impl__OnPaint_CMFCDropDownFrame__IEAAXXZ(CMFCDropDownFrame* self) {
    self->CMFCDropDownFrame::OnPaint();
}
// Symbol: ?OnEraseBkgnd@CMFCDropDownFrame@@IEAAHPEAVCDC@@@Z
extern "C" BOOL MS_ABI impl__OnEraseBkgnd_CMFCDropDownFrame__IEAAHPEAVCDC___Z(
    CMFCDropDownFrame* self, CDC* dc) {
    return self->CMFCDropDownFrame::OnEraseBkgnd(dc);
}
// Symbol: ?OnMouseActivate@CMFCDropDownFrame@@IEAAHPEAVCWnd@@II@Z
extern "C" int MS_ABI impl__OnMouseActivate_CMFCDropDownFrame__IEAAHPEAVCWnd__II_Z(
    CMFCDropDownFrame* self, CWnd*, UINT, UINT) {
    return static_cast<int>(self->OnMouseActivate(0, 0));
}
// Symbol: ?OnSize@CMFCDropDownFrame@@IEAAXIHH@Z
extern "C" void MS_ABI impl__OnSize_CMFCDropDownFrame__IEAAXIHH_Z(
    CMFCDropDownFrame* self, UINT type, int width, int height) {
    self->CMFCDropDownFrame::OnSize(type, width, height);
}
// Symbol: ?PostNcDestroy@CMFCDropDownFrame@@MEAAXXZ
extern "C" void MS_ABI impl__PostNcDestroy_CMFCDropDownFrame__MEAAXXZ(CMFCDropDownFrame* self) {
    self->CMFCDropDownFrame::PostNcDestroy();
}
// Symbol: ?RecalcLayout@CMFCDropDownFrame@@UEAAXH@Z
extern "C" void MS_ABI impl__RecalcLayout_CMFCDropDownFrame__UEAAXH_Z(CMFCDropDownFrame* self, BOOL notify) {
    self->CMFCDropDownFrame::RecalcLayout(notify);
}
