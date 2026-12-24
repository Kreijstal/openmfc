// CDialogImpl: menus of the feature pack (CMFCPopupMenu) in dialogs and property
// pages. A dialog has no frame window that closes an open menu when the user clicks
// elsewhere and that sends the keys to it, so the dialog forwards its messages here.
#define OPENMFC_APPCORE_IMPL
#include "openmfc/afxmfc.h"
#include "detail/ClassTables.h"

#include <cstring>

#ifdef __GNUC__
#define MS_ABI __attribute__((ms_abi))
#else
#define MS_ABI
#endif

extern "C" {
CMFCPopupMenu* MS_ABI impl__GetSafeActivePopupMenu_CMFCPopupMenu__SAPEAV1_XZ();
int MS_ABI impl__CheckArea_CMFCPopupMenu__QEBA_AW4MENUAREA_TYPE_1_AEBVCPoint___Z(const void* menu, const CPoint& point);
CMFCToolBar* MS_ABI impl__FindDestintationToolBar_CMFCPopupMenuBar__QEAAPEAVCMFCToolBar__VCPoint___Z(
    CMFCPopupMenuBar* bar, long long point);
CRuntimeClass* MS_ABI impl__GetThisClass_CMFCPopupMenuBar__SAPEAUCRuntimeClass__XZ();
CRuntimeClass* MS_ABI impl__GetThisClass_CMFCToolBar__SAPEAUCRuntimeClass__XZ();
CRuntimeClass* MS_ABI impl__GetThisClass_CMFCPopupMenu__SAPEAUCRuntimeClass__XZ();
void MS_ABI impl__AddCmd_CMFCCmdUsageCount__QEAAXI_Z(void* counts, unsigned int command);
int MS_ABI impl__InvokeTool_CUserToolsManager__QEAAHI_Z(void* manager, UINT command);

extern int impl__m_bCustomizeMode_CMFCToolBar__1HA;
extern void* impl__m_pActivePopupMenu_CMFCPopupMenu__1PEAV1_EA;
extern void* impl__afxUserToolsManager__3PEAVCUserToolsManager__EA;
extern unsigned char impl__m_UsageCount_CMFCToolBar__1VCMFCCmdUsageCount__A[80];

extern HHOOK impl__m_hookMouse_CDialogImpl__1PEAUHHOOK____EA;
extern void* impl__m_pMenuDlgImpl_CDialogImpl__1PEAV1_EA;

int MS_ABI impl__ProcessMouseClick_CDialogImpl__IEAAHUtagPOINT___Z(void* pThis, long long pt);
int MS_ABI impl__ProcessMouseMove_CDialogImpl__IEAAHUtagPOINT___Z(void* pThis, long long pt);
__int64 MS_ABI impl__DialogMouseHookProc_CDialogImpl__KA_JH_K_J_Z(int nCode, unsigned __int64 wParam, __int64 lParam);
}

namespace {

// From afxwin.h and afxpriv.h.
constexpr UINT WF_STAYACTIVE = 0x0020;
constexpr UINT WM_FLOATSTATUS = 0x036D;
constexpr WPARAM FS_SYNCACTIVE = 0x40;

struct DialogImpl {
    void** table;
    CWnd* dialog;
};
static_assert(sizeof(DialogImpl) == 16, "layout of CDialogImpl");

CWnd& Dialog(void* impl) {
    return *static_cast<DialogImpl*>(impl)->dialog;
}

// The hook of the thread, and the dialog whose menu is open.
HHOOK& mouseHook = impl__m_hookMouse_CDialogImpl__1PEAUHHOOK____EA;
void*& menuOwner = impl__m_pMenuDlgImpl_CDialogImpl__1PEAV1_EA;

enum class Area { Menu, ShadowRight, ShadowBottom, Logo, Outside, TearOffCaption };   // CMFCPopupMenu::MENUAREA_TYPE

Area AreaOf(const CMFCPopupMenu& menu, POINT point) {
    return static_cast<Area>(impl__CheckArea_CMFCPopupMenu__QEBA_AW4MENUAREA_TYPE_1_AEBVCPoint___Z(
        &menu, CPoint(point.x, point.y)));
}

bool IsShadow(Area area) {
    return area == Area::ShadowRight || area == Area::ShadowBottom;
}

// A POINT that is passed by value.
POINT Unpack(long long packed) {
    POINT point;
    static_assert(sizeof(point) == sizeof(packed), "POINT fits a register");
    std::memcpy(&point, &packed, sizeof(point));
    return point;
}

long long Pack(POINT point) {
    long long packed;
    std::memcpy(&packed, &point, sizeof(packed));
    return packed;
}

CMFCPopupMenu* OpenMenu() {
    return impl__GetSafeActivePopupMenu_CMFCPopupMenu__SAPEAV1_XZ();
}

void Close(const CMFCPopupMenu& menu) {
    ::SendMessageW(menu.m_hWnd, WM_CLOSE, 0, 0);
}

bool ToolBarHasFocus() {
    auto* focus = static_cast<CWnd*>(CWnd::FromHandlePermanent(::GetFocus()));
    return focus && focus->IsKindOf(impl__GetThisClass_CMFCToolBar__SAPEAUCRuntimeClass__XZ());
}

void PressKey(const CMFCPopupMenu& menu, WPARAM key) {
    ::SendMessageW(menu.m_hWnd, WM_KEYDOWN, key, 0);
}

bool Contains(const CMFCToolBarButton& button, CWnd& bar, POINT point) {
    ::ScreenToClient(bar.m_hWnd, &point);
    const auto& area = button.m_rect;
    return point.x >= area.left && point.x < area.right && point.y >= area.top && point.y < area.bottom;
}

bool IsButtonPress(UINT message) {
    switch (message) {
    case WM_LBUTTONDOWN: case WM_RBUTTONDOWN: case WM_MBUTTONDOWN:
    case WM_NCLBUTTONDOWN: case WM_NCRBUTTONDOWN: case WM_NCMBUTTONDOWN:
        return true;
    }
    return false;
}

} // namespace

// Symbol: ??0CDialogImpl@@IEAA@AEAVCWnd@@@Z
extern "C" void* MS_ABI impl___0CDialogImpl__IEAA_AEAVCWnd___Z(void* pThis, void* pWnd) {
    openmfc::detail::tables::InstallOnReturn table(pThis, openmfc::detail::tables::of::CDialogImpl);
    static_cast<DialogImpl*>(pThis)->dialog = static_cast<CWnd*>(pWnd);
    return pThis;
}

// Symbol: ??1CDialogImpl@@MEAA@XZ
extern "C" void MS_ABI impl___1CDialogImpl__MEAA_XZ(void* pThis) {
    // The hook may outlive the dialog.
    if (menuOwner == pThis) menuOwner = nullptr;
}

// Symbol: ?DialogMouseHookProc@CDialogImpl@@KA_JH_K_J@Z
extern "C" __int64 MS_ABI impl__DialogMouseHookProc_CDialogImpl__KA_JH_K_J_Z(int nCode, unsigned __int64 wParam,
                                                                              __int64 lParam) {
    // Clicks into the dialog arrive in PreTranslateMessage. Here are those into other windows.
    if (menuOwner && !impl__m_bCustomizeMode_CMFCToolBar__1HA && IsButtonPress(static_cast<UINT>(wParam))) {
        POINT point;
        RECT bounds;
        ::GetCursorPos(&point);
        ::GetWindowRect(Dialog(menuOwner).m_hWnd, &bounds);
        if (!::PtInRect(&bounds, point)) impl__ProcessMouseClick_CDialogImpl__IEAAHUtagPOINT___Z(menuOwner, Pack(point));
    }
    return ::CallNextHookEx(mouseHook, nCode, static_cast<WPARAM>(wParam), static_cast<LPARAM>(lParam));
}

// Symbol: ?OnActivate@CDialogImpl@@IEAAXIPEAVCWnd@@@Z
extern "C" void MS_ABI impl__OnActivate_CDialogImpl__IEAAXIPEAVCWnd___Z(void* pThis, unsigned int nState,
                                                                          CWnd* pWndOther) {
    // The caption stays active while a window that belongs to the dialog has the activation.
    auto& dialog = Dialog(pThis);
    const CWnd* active = nState == WA_INACTIVE ? pWndOther : &dialog;
    const bool stay = active == &dialog ||
                      (active && ::SendMessageW(active->m_hWnd, WM_FLOATSTATUS, FS_SYNCACTIVE, 0) != 0);
    if (stay) {
        dialog.m_nFlags |= WF_STAYACTIVE;
        return;
    }
    dialog.m_nFlags &= ~WF_STAYACTIVE;
    ::SendMessageW(dialog.m_hWnd, WM_NCPAINT, 1, 0);
}

// Symbol: ?OnCommand@CDialogImpl@@IEAAH_K_J@Z
extern "C" int MS_ABI impl__OnCommand_CDialogImpl__IEAAH_K_J_Z(void* pThis, unsigned __int64 wParam, __int64 lParam) {
    (void)pThis;
    (void)lParam;
    if (HIWORD(wParam) != 1) return FALSE;      // only commands of accelerator keys
    const UINT command = LOWORD(wParam);
    if (!impl__m_bCustomizeMode_CMFCToolBar__1HA)
        impl__AddCmd_CMFCCmdUsageCount__QEAAXI_Z(impl__m_UsageCount_CMFCToolBar__1VCMFCCmdUsageCount__A, command);
    if (auto* menu = OpenMenu()) {
        PressKey(*menu, VK_ESCAPE);
        return TRUE;
    }
    void* tools = impl__afxUserToolsManager__3PEAVCUserToolsManager__EA;
    return tools && impl__InvokeTool_CUserToolsManager__QEAAHI_Z(tools, command);
}

// Symbol: ?OnDestroy@CDialogImpl@@IEAAXXZ
extern "C" void MS_ABI impl__OnDestroy_CDialogImpl__IEAAXXZ(void* pThis) {
    if (menuOwner == pThis) menuOwner = nullptr;
}

// Symbol: ?OnNcActivate@CDialogImpl@@IEAAXAEAH@Z
extern "C" void MS_ABI impl__OnNcActivate_CDialogImpl__IEAAXAEAH_Z(void* pThis, int* pbActive) {
    auto& dialog = Dialog(pThis);
    if (dialog.m_nFlags & WF_STAYACTIVE) *pbActive = TRUE;
    if (!::IsWindowEnabled(dialog.m_hWnd)) *pbActive = FALSE;
}

// Symbol: ?PreTranslateMessage@CDialogImpl@@IEAAHPEAUtagMSG@@@Z
extern "C" int MS_ABI impl__PreTranslateMessage_CDialogImpl__IEAAHPEAUtagMSG___Z(void* pThis, MSG* pMsg) {
    auto* menu = OpenMenu();
    if (!menu) return FALSE;
    const bool customizing = impl__m_bCustomizeMode_CMFCToolBar__1HA != FALSE;
    POINT point{static_cast<short>(LOWORD(pMsg->lParam)), static_cast<short>(HIWORD(pMsg->lParam))};

    switch (pMsg->message) {
    case WM_KEYDOWN:
        PressKey(*menu, pMsg->wParam);
        return TRUE;

    case WM_SYSKEYDOWN:
        if (pMsg->wParam != VK_MENU) return FALSE;
        Close(*menu);
        return TRUE;

    case WM_SYSKEYUP:       // would activate the system menu
        return TRUE;

    case WM_MOUSEWHEEL:
        if (menu->m_bScrollable) ::SendMessageW(menu->m_hWnd, WM_MOUSEWHEEL, pMsg->wParam, pMsg->lParam);
        return FALSE;

    case WM_LBUTTONDOWN: case WM_RBUTTONDOWN: case WM_MBUTTONDOWN:
    case WM_RBUTTONUP: case WM_MBUTTONUP:
        if (customizing) return FALSE;
        ::ClientToScreen(pMsg->hwnd, &point);
        // A click that closed the menu it was meant for has no receiver any more.
        return impl__ProcessMouseClick_CDialogImpl__IEAAHUtagPOINT___Z(pThis, Pack(point)) || !::IsWindow(pMsg->hwnd);

    case WM_NCLBUTTONDOWN: case WM_NCRBUTTONDOWN: case WM_NCMBUTTONDOWN:
    case WM_NCLBUTTONUP: case WM_NCRBUTTONUP: case WM_NCMBUTTONUP:
        if (customizing) return FALSE;
        return impl__ProcessMouseClick_CDialogImpl__IEAAHUtagPOINT___Z(pThis, Pack(point));

    case WM_MOUSEMOVE:
        if (customizing) return FALSE;
        ::ClientToScreen(pMsg->hwnd, &point);
        return impl__ProcessMouseMove_CDialogImpl__IEAAHUtagPOINT___Z(pThis, Pack(point));
    }
    return FALSE;
}

// Symbol: ?ProcessMouseClick@CDialogImpl@@IEAAHUtagPOINT@@@Z
extern "C" int MS_ABI impl__ProcessMouseClick_CDialogImpl__IEAAHUtagPOINT___Z(void* pThis, long long ptPacked) {
    auto* menu = OpenMenu();
    if (!menu) return FALSE;
    const HWND dialog = Dialog(pThis).m_hWnd;
    const POINT point = Unpack(ptPacked);
    const Area area = AreaOf(*menu, point);
    if (IsShadow(area)) {
        Close(*menu);
        ::SetFocus(dialog);
        return TRUE;
    }
    if (area != Area::Outside) return FALSE;

    bool onParentButton = false;
    if (auto* button = static_cast<CMFCToolBarButton*>(menu->m_pParentBtn)) {
        if (CWnd* bar = button->m_pWndParent) {
            if (bar->IsKindOf(impl__GetThisClass_CMFCPopupMenuBar__SAPEAUCRuntimeClass__XZ())) {
                static_cast<CMFCPopupMenuBar*>(bar)->CloseDelayedSubMenu();
                auto* owner = static_cast<CWnd*>(CWnd::FromHandlePermanent(::GetParent(bar->m_hWnd)));
                if (owner && owner->IsKindOf(impl__GetThisClass_CMFCPopupMenu__SAPEAUCRuntimeClass__XZ())) {
                    const auto& parent = *static_cast<CMFCPopupMenu*>(owner);
                    const Area parentArea = AreaOf(parent, point);
                    if (IsShadow(parentArea)) {
                        Close(parent);
                        ::SetFocus(dialog);
                        return TRUE;
                    }
                    if (parentArea != Area::Outside) return FALSE;
                }
            }
            onParentButton = Contains(*button, *bar, point);
        }
    }
    // The click on the button that opened the menu closes it and must not open it again.
    if (!menu->InCommand()) {
        Close(*menu);
        if (!onParentButton && ToolBarHasFocus() && ::IsWindowEnabled(dialog)) ::SetFocus(dialog);
    }
    return onParentButton;
}

// Symbol: ?ProcessMouseMove@CDialogImpl@@IEAAHUtagPOINT@@@Z
extern "C" int MS_ABI impl__ProcessMouseMove_CDialogImpl__IEAAHUtagPOINT___Z(void* pThis, long long ptPacked) {
    // Nothing but the menu and the bars it was opened from reacts to the mouse.
    (void)pThis;
    auto* menu = OpenMenu();
    if (!menu || AreaOf(*menu, Unpack(ptPacked)) != Area::Outside) return FALSE;
    auto* bar = menu->GetMenuBar();
    return !bar || !impl__FindDestintationToolBar_CMFCPopupMenuBar__QEAAPEAVCMFCToolBar__VCPoint___Z(bar, ptPacked);
}

// Symbol: ?SetActiveMenu@CDialogImpl@@IEAAXPEAVCMFCPopupMenu@@@Z
extern "C" void MS_ABI impl__SetActiveMenu_CDialogImpl__IEAAXPEAVCMFCPopupMenu___Z(void* pThis, CMFCPopupMenu* pMenu) {
    impl__m_pActivePopupMenu_CMFCPopupMenu__1PEAV1_EA = pMenu;
    if (pMenu) {
        if (!mouseHook)
            mouseHook = ::SetWindowsHookExW(
                WH_MOUSE, reinterpret_cast<HOOKPROC>(&impl__DialogMouseHookProc_CDialogImpl__KA_JH_K_J_Z), nullptr,
                ::GetCurrentThreadId());
        menuOwner = pThis;
    } else {
        if (mouseHook) ::UnhookWindowsHookEx(mouseHook);
        mouseHook = nullptr;
        menuOwner = nullptr;
    }
}

// Symbol: ?m_hookMouse@CDialogImpl@@1PEAUHHOOK__@@EA
extern "C" HHOOK impl__m_hookMouse_CDialogImpl__1PEAUHHOOK____EA = nullptr;

// Symbol: ?m_pMenuDlgImpl@CDialogImpl@@1PEAV1@EA
extern "C" void* impl__m_pMenuDlgImpl_CDialogImpl__1PEAV1_EA = nullptr;
