// The application icon at the left of the menu bar owns a snapshot of the
// commands. The MDI child retains ownership of its system menu and icon.
#define OPENMFC_APPCORE_IMPL
#include "detail/MfccoreSupport.h"
#include "detail/MenuTearOffSupport.h"

extern "C" CFrameWnd* MS_ABI impl__GetTopLevelFrame_CWnd__QEBAPEAVCFrameWnd__XZ(const CWnd*);
extern "C" CFrameWnd* MS_ABI impl__AFXGetParentFrame__YAPEAVCFrameWnd__PEBVCWnd___Z(const CWnd*);
extern "C" CMDIChildWnd* MS_ABI impl__MDIGetActive_CMDIFrameWnd__QEBAPEAVCMDIChildWnd__PEAH_Z(
    const CMDIFrameWnd*, BOOL*);
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMiniDockFrameWnd__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMDIFrameWnd__SAPEAUCRuntimeClass__XZ();
extern "C" BOOL impl__m_bCustomizeMode_CMFCToolBar__1HA;
extern "C" void* impl__g_pTopLevelFrame__3PEAVCFrameWnd__EA;

IMPLEMENT_SERIAL(CMFCToolBarSystemMenuButton, CMFCToolBarMenuButton, VERSIONABLE_SCHEMA | 1)

namespace {
CMDIChildWnd* ActiveChild(CWnd* frame) {
    if (frame && frame->IsKindOf(impl__GetThisClass_CMiniDockFrameWnd__SAPEAUCRuntimeClass__XZ()))
        frame = CWnd::FromHandle(::GetParent(frame->GetSafeHwnd()));
    if (!frame || !frame->IsKindOf(impl__GetThisClass_CMDIFrameWnd__SAPEAUCRuntimeClass__XZ())) return nullptr;
    return impl__MDIGetActive_CMDIFrameWnd__QEBAPEAVCMDIChildWnd__PEAH_Z(
        static_cast<CMDIFrameWnd*>(frame), nullptr);
}
}

CMFCToolBarSystemMenuButton::CMFCToolBarSystemMenuButton() = default;
CMFCToolBarSystemMenuButton::CMFCToolBarSystemMenuButton(HMENU menu, HICON icon)
    : CMFCToolBarMenuButton(0, menu, -1), m_hSysMenuIcon(icon), m_hSystemMenu(menu) {}
CMFCToolBarSystemMenuButton::~CMFCToolBarSystemMenuButton() = default;

void CMFCToolBarSystemMenuButton::CopyFrom(const CMFCToolBarButton& source) {
    CMFCToolBarMenuButton::CopyFrom(source);
    if (!source.IsKindOf(RUNTIME_CLASS(CMFCToolBarSystemMenuButton))) return;
    auto& button = static_cast<const CMFCToolBarSystemMenuButton&>(source);
    m_hSysMenuIcon = button.m_hSysMenuIcon;
    m_hSystemMenu = button.m_hSystemMenu;
}

void CMFCToolBarSystemMenuButton::CreateFromMenu(HMENU menu) {
    m_hSystemMenu = menu;
}

HMENU CMFCToolBarSystemMenuButton::CreateMenu() const {
    if (!m_hSystemMenu) AfxThrowInvalidArgException();
    openmfc::detail::TearOffMenuHandle menu(CMFCToolBarMenuButton::CreateMenu());
    if (!menu) return nullptr;
    // The enabled and checked states of system commands can change while
    // switching between MDI children or editing the child style.
    const int count = ::GetMenuItemCount(m_hSystemMenu);
    for (int i = 0; i < count; ++i) {
        const UINT state = ::GetMenuState(m_hSystemMenu, i, MF_BYPOSITION);
        const UINT command = ::GetMenuItemID(m_hSystemMenu, i);
        if (state & MF_CHECKED) ::CheckMenuItem(menu.get(), command, MF_CHECKED);
        if (state & MF_DISABLED) ::EnableMenuItem(menu.get(), command, MF_DISABLED);
        if (state & MF_GRAYED) ::EnableMenuItem(menu.get(), command, MF_GRAYED);
    }
    return menu.release();
}

void CMFCToolBarSystemMenuButton::OnAfterCreatePopupMenu() {
    auto* popup = GetOpenPopup();
    if (!popup) return;
    auto* frame = static_cast<CFrameWnd*>(impl__g_pTopLevelFrame__3PEAVCFrameWnd__EA);
    if (!frame) frame = impl__GetTopLevelFrame_CWnd__QEBAPEAVCFrameWnd__XZ(popup);
    if (auto* child = ActiveChild(frame)) {
        popup->m_pMessageWnd = child;
        auto found = g_popupMenuStates.find(popup);
        if (found != g_popupMenuStates.end()) found->second.commandWindow = child->GetSafeHwnd();
    }
}

SIZE CMFCToolBarSystemMenuButton::OnCalculateSize(CDC*, const CSize& size, BOOL) {
    return {::GetSystemMetrics(SM_CXMENUSIZE), size.cy};
}

void CMFCToolBarSystemMenuButton::OnCancelMode() {
    if (auto* popup = GetOpenPopup()) {
        if (popup->m_wndMenuBar.m_bInCommand) return;
        popup->m_bAutoDestroyParent = FALSE;
        popup->CloseMenu(FALSE);
    }
    m_pPopupMenu = nullptr;
    m_bToBeClosed = FALSE;
}

void CMFCToolBarSystemMenuButton::OnDblClk(CWnd* wnd) {
    if (impl__m_bCustomizeMode_CMFCToolBar__1HA) return;
    if (!wnd) AfxThrowInvalidArgException();
    OnCancelMode();
    auto* child = ActiveChild(impl__AFXGetParentFrame__YAPEAVCFrameWnd__PEBVCWnd___Z(wnd));
    if (!child) return;
    HWND hwnd = child->GetSafeHwnd();
    MENUITEMINFOW info{sizeof(info), MIIM_STATE};
    if (::GetMenuItemInfoW(::GetSystemMenu(hwnd, FALSE), SC_CLOSE, FALSE, &info) &&
        (info.fState & MFS_DISABLED)) return;
    ::SendMessageW(hwnd, WM_SYSCOMMAND, SC_CLOSE, 0);
}

void CMFCToolBarSystemMenuButton::OnDraw(CDC* dc, const CRect& bounds, CMFCToolBarImages*,
                                        BOOL, BOOL, BOOL, BOOL, BOOL) {
    if (!m_hSysMenuIcon || !dc || !dc->GetSafeHdc()) return;
    const int cx = (std::min)(::GetSystemMetrics(SM_CXSMICON), ::GetSystemMetrics(SM_CXMENUSIZE));
    const int cy = (std::min)(::GetSystemMetrics(SM_CYSMICON), ::GetSystemMetrics(SM_CYMENUSIZE));
    ::DrawIconEx(dc->GetSafeHdc(), bounds.left, bounds.top + (bounds.Height() - cy) / 2,
                 m_hSysMenuIcon, cx, cy, 0, nullptr, DI_NORMAL);
}

// SDK export adapters
// Symbol: ??0CMFCToolBarSystemMenuButton@@QEAA@XZ
extern "C" CMFCToolBarSystemMenuButton* MS_ABI impl___0CMFCToolBarSystemMenuButton__QEAA_XZ(CMFCToolBarSystemMenuButton* self) {
    return new (self) CMFCToolBarSystemMenuButton();
}
// Symbol: ??1CMFCToolBarSystemMenuButton@@UEAA@XZ
extern "C" void MS_ABI impl___1CMFCToolBarSystemMenuButton__UEAA_XZ(CMFCToolBarSystemMenuButton* self) {
    self->CMFCToolBarSystemMenuButton::~CMFCToolBarSystemMenuButton();
}
// Symbol: ?CreateObject@CMFCToolBarSystemMenuButton@@SAPEAVCObject@@XZ
extern "C" CObject* MS_ABI impl__CreateObject_CMFCToolBarSystemMenuButton__SAPEAVCObject__XZ() {
    return new CMFCToolBarSystemMenuButton();
}
// Symbol: ??0CMFCToolBarSystemMenuButton@@QEAA@PEAUHMENU__@@PEAUHICON__@@@Z
extern "C" CMFCToolBarSystemMenuButton* MS_ABI impl___0CMFCToolBarSystemMenuButton__QEAA_PEAUHMENU____PEAUHICON_____Z(
    CMFCToolBarSystemMenuButton* self, HMENU menu, HICON icon) {
    return new (self) CMFCToolBarSystemMenuButton(menu, icon);
}
// Symbol: ?CreateFromMenu@CMFCToolBarSystemMenuButton@@UEAAXPEAUHMENU__@@@Z
extern "C" void MS_ABI impl__CreateFromMenu_CMFCToolBarSystemMenuButton__UEAAXPEAUHMENU_____Z(
    CMFCToolBarSystemMenuButton* self, HMENU menu) {
    self->CMFCToolBarSystemMenuButton::CreateFromMenu(menu);
}
// Symbol: ?CreateMenu@CMFCToolBarSystemMenuButton@@UEBAPEAUHMENU__@@XZ
extern "C" HMENU MS_ABI impl__CreateMenu_CMFCToolBarSystemMenuButton__UEBAPEAUHMENU____XZ(
    const CMFCToolBarSystemMenuButton* self) {
    return self->CMFCToolBarSystemMenuButton::CreateMenu();
}
// Symbol: ?OnAfterCreatePopupMenu@CMFCToolBarSystemMenuButton@@UEAAXXZ
extern "C" void MS_ABI impl__OnAfterCreatePopupMenu_CMFCToolBarSystemMenuButton__UEAAXXZ(
    CMFCToolBarSystemMenuButton* self) {
    self->CMFCToolBarSystemMenuButton::OnAfterCreatePopupMenu();
}
// Symbol: ?OnCancelMode@CMFCToolBarSystemMenuButton@@UEAAXXZ
extern "C" void MS_ABI impl__OnCancelMode_CMFCToolBarSystemMenuButton__UEAAXXZ(
    CMFCToolBarSystemMenuButton* self) {
    self->CMFCToolBarSystemMenuButton::OnCancelMode();
}
// Symbol: ?OnDblClk@CMFCToolBarSystemMenuButton@@UEAAXPEAVCWnd@@@Z
extern "C" void MS_ABI impl__OnDblClk_CMFCToolBarSystemMenuButton__UEAAXPEAVCWnd___Z(
    CMFCToolBarSystemMenuButton* self, CWnd* wnd) {
    self->CMFCToolBarSystemMenuButton::OnDblClk(wnd);
}
// Symbol: ?CopyFrom@CMFCToolBarSystemMenuButton@@UEAAXAEBVCMFCToolBarButton@@@Z
extern "C" void MS_ABI impl__CopyFrom_CMFCToolBarSystemMenuButton__UEAAXAEBVCMFCToolBarButton___Z(
    CMFCToolBarSystemMenuButton* self, const CMFCToolBarButton& source) {
    self->CMFCToolBarSystemMenuButton::CopyFrom(source);
}
// Symbol: ?OnDraw@CMFCToolBarSystemMenuButton@@UEAAXPEAVCDC@@AEBVCRect@@PEAVCMFCToolBarImages@@HHHHH@Z
extern "C" void MS_ABI impl__OnDraw_CMFCToolBarSystemMenuButton__UEAAXPEAVCDC__AEBVCRect__PEAVCMFCToolBarImages__HHHHH_Z(
    CMFCToolBarSystemMenuButton* self, CDC* dc, const CRect& bounds, CMFCToolBarImages* images,
    BOOL horizontal, BOOL customize, BOOL hot, BOOL border, BOOL gray) {
    self->CMFCToolBarSystemMenuButton::OnDraw(dc, bounds, images, horizontal, customize, hot, border, gray);
}
// Symbol: ?OnCalculateSize@CMFCToolBarSystemMenuButton@@UEAA?AUtagSIZE@@PEAVCDC@@AEBVCSize@@H@Z
extern "C" SIZE* MS_ABI impl__OnCalculateSize_CMFCToolBarSystemMenuButton__UEAA_AUtagSIZE__PEAVCDC__AEBVCSize__H_Z(
    CMFCToolBarSystemMenuButton* self, SIZE* out, CDC* dc, const CSize& size, BOOL horizontal) {
    *out = self->CMFCToolBarSystemMenuButton::OnCalculateSize(dc, size, horizontal);
    return out;
}
