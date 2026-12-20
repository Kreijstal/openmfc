#define OPENMFC_APPCORE_IMPL
#include "detail/CMFCColorButtonSupport.h"
#include "detail/MfccoreSupport.h"

CMFCColorPopupMenu::CMFCColorPopupMenu(CMFCColorButton& owner)
    : m_wndColorBar(owner.m_Colors, owner.m_Color, owner.m_strAutoColorText.GetString(),
                    owner.m_strOtherText.GetString(), owner.m_strDocColorsText.GetString(),
                    owner.m_lstDocColors, owner.m_nColumns, 0, 0, owner.m_ColorAutomatic,
                    static_cast<UINT>(::GetDlgCtrlID(owner.GetSafeHwnd())), &owner),
      m_bEnabledInCustomizeMode(owner.m_bEnabledInCustomizeMode) {
    m_bAutoDestroy = FALSE;
    m_wndColorBar.m_bStdColorDlg = !owner.m_bAltColorDlg;
}

CMFCColorPopupMenu::CMFCColorPopupMenu(CMFCColorMenuButton& owner, CMFCColorBar::List& docs)
    : m_wndColorBar(owner.m_Colors, owner.m_Color,
                    owner.m_bIsAutomaticButton ? owner.m_strAutomaticButtonLabel.GetString() : nullptr,
                    owner.m_bIsOtherButton ? owner.m_strOtherButtonLabel.GetString() : nullptr,
                    owner.m_bIsDocumentColors ? owner.m_strDocumentColorsLabel.GetString() : nullptr,
                    docs, owner.m_nColumns, owner.m_nHorzDockRows, owner.m_nVertDockColumns,
                    owner.m_colorAutomatic, owner.m_nID, nullptr) {
    m_bAutoDestroy = FALSE;
    m_wndColorBar.m_bStdColorDlg = owner.m_bStdColorDlg;
    g_popupMenuStates[this].parentButton = &owner;
}

CMFCColorPopupMenu::~CMFCColorPopupMenu() {
    m_bAutoDestroy = FALSE;
    if (m_hWnd) ::DestroyWindow(m_hWnd);
}

BOOL CMFCColorPopupMenu::Open(CWnd& parent, CPoint location) {
    if (m_hWnd) return FALSE;
    if (auto* active = GetActiveMenu()) active->CloseMenu();
    auto& state = g_popupMenuStates[this];
    state.parent = &parent;
    state.parentWindow = parent.GetSafeHwnd();
    state.previousFocus = ::GetFocus();
    state.commandWindow = ::GetParent(state.parentWindow);
    if (!state.commandWindow) state.commandWindow = state.parentWindow;
    m_wndColorBar.m_BoxSize = CSize(17, 17);
    m_wndColorBar.m_nRowHeight = 25;
    auto size = m_wndColorBar.CMFCColorBar::CalcSize(FALSE);
    size.cx += 2;
    size.cy += 2;
    MONITORINFO monitor{sizeof(monitor)};
    if (::GetMonitorInfoW(::MonitorFromPoint(location, MONITOR_DEFAULTTONEAREST), &monitor)) {
        auto work = monitor.rcWork;
        if (location.x + size.cx > work.right) location.x = work.right - size.cx;
        if (location.y + size.cy > work.bottom) {
            CRect bounds;
            ::GetWindowRect(state.parentWindow, bounds);
            location.y = bounds.top - size.cy;
        }
        if (location.x < work.left) location.x = work.left;
        if (location.y < work.top) location.y = work.top;
    }
    if (!CWnd::CreateEx(WS_EX_TOOLWINDOW, L"STATIC", L"", WS_POPUP | WS_BORDER | WS_CLIPCHILDREN,
                        location.x, location.y, size.cx, size.cy, state.parentWindow, nullptr)) return FALSE;
    if (!m_wndColorBar.GetSafeHwnd() && OnCreate(nullptr) < 0) {
        ::DestroyWindow(m_hWnd);
        return FALSE;
    }
    ::ShowWindow(m_hWnd, SW_SHOWNOACTIVATE);
    ActivatePopupMenu(nullptr, this);
    m_bAutoDestroy = TRUE;
    return TRUE;
}

int CMFCColorPopupMenu::OnCreate(CREATESTRUCTW*) {
    return m_wndColorBar.Create(this, WS_CHILD | WS_VISIBLE, 1) ? 0 : -1;
}

CPane* CMFCColorPopupMenu::CreateTearOffBar(CFrameWnd* frame, UINT id, const wchar_t* name) {
    if (!frame) return nullptr;
    auto bar = std::make_unique<CMFCColorBar>(m_wndColorBar, id);
    if (!bar->Create(frame, WS_CHILD | WS_VISIBLE, id)) return nullptr;
    if (name) ::SetWindowTextW(bar->GetSafeHwnd(), name);
    return bar.release();
}

void CMFCColorPopupMenu::Close() {
    if (!m_hWnd || m_bTobeDstroyed) return;
    m_bTobeDstroyed = TRUE;
    CloseMenu();
}

LRESULT CMFCColorPopupMenu::WindowProc(UINT message, WPARAM wp, LPARAM lp) {
    if (message == WM_CREATE) return OnCreate(reinterpret_cast<CREATESTRUCTW*>(lp));
    if (message == WM_CLOSE || message == WM_CANCELMODE) {
        Close();
        return 0;
    }
    if (message == WM_KEYDOWN && m_wndColorBar.OnKey(static_cast<UINT>(wp))) return 0;
    if (message == WM_ACTIVATE && LOWORD(wp) == WA_INACTIVE && !m_bTobeDstroyed) ::PostMessageW(m_hWnd, WM_CLOSE, 0, 0);
    return CWnd::WindowProc(message, wp, lp);
}

void CMFCColorPopupMenu::PostNcDestroy() {
    if (GetActiveMenu() == this) ActivatePopupMenu(nullptr, nullptr);
    if (auto* button = m_wndColorBar.m_pParentBtn) {
        button->m_pPopup = nullptr;
        button->m_bPushed = button->m_bHighlighted = FALSE;
        openmfc::detail::colors::Invalidate(button);
    }
    auto it = g_popupMenuStates.find(this);
    if (it != g_popupMenuStates.end() && it->second.parentButton)
        it->second.parentButton->OnPopupClosed(this, it->second.parentWindow);
    if (m_bAutoDestroy) delete this;
}

// SDK export adapters
// Symbol: ??1CMFCColorPopupMenu@@UEAA@XZ
extern "C" void MS_ABI impl___1CMFCColorPopupMenu__UEAA_XZ(CMFCColorPopupMenu* self) {
    self->CMFCColorPopupMenu::~CMFCColorPopupMenu();
}
// Symbol: ?CreateTearOffBar@CMFCColorPopupMenu@@UEAAPEAVCPane@@PEAVCFrameWnd@@IPEB_W@Z
extern "C" CPane* MS_ABI impl__CreateTearOffBar_CMFCColorPopupMenu__UEAAPEAVCPane__PEAVCFrameWnd__IPEB_W_Z(
    CMFCColorPopupMenu* self, CFrameWnd* frame, UINT id, const wchar_t* name) {
    return self->CMFCColorPopupMenu::CreateTearOffBar(frame, id, name);
}
// Symbol: ?OnCreate@CMFCColorPopupMenu@@IEAAHPEAUtagCREATESTRUCTW@@@Z
extern "C" int MS_ABI impl__OnCreate_CMFCColorPopupMenu__IEAAHPEAUtagCREATESTRUCTW___Z(
    CMFCColorPopupMenu* self, CREATESTRUCTW* create) {
    return self->CMFCColorPopupMenu::OnCreate(create);
}
