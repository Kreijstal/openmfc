// CMFCToolBarEditCtrl: the edit control of an edit box in a toolbar.

#include "detail/ManualSmallStubImplementationsSupport.h"
#include "detail/ClassTables.h"
#include "ToolBarControlMembers.h"

#include <new>

// The inherited functions.
extern "C" void* MS_ABI impl___0CMFCEditBrowseCtrl__QEAA_XZ(void* control);
extern "C" void MS_ABI impl___1CMFCEditBrowseCtrl__UEAA_XZ(void* control);
extern "C" void MS_ABI impl__OnMouseMove_CMFCEditBrowseCtrl__IEAAXIVCPoint___Z(void* control, unsigned int flags, long long point);
extern "C" int MS_ABI impl__PreTranslateMessage_CMFCEditBrowseCtrl__UEAAHPEAUtagMSG___Z(void* control, MSG* message);
extern "C" __int64 MS_ABI impl__Default_CWnd__IEAA_JXZ(CWnd* window);

extern "C" void MS_ABI impl__SetHotEdit_CMFCToolBarEditBoxButton__IEAAXH_Z(CMFCToolBarEditBoxButton* button, int hot);
extern "C" HINSTANCE MS_ABI impl__AfxFindResourceHandle__YAPEAUHINSTANCE____PEB_W0_Z(const wchar_t* name, const wchar_t* type);
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CWinAppEx__SAPEAUCRuntimeClass__XZ();

namespace {

namespace tables = openmfc::detail::tables;
namespace toolbar = openmfc::detail::toolbar;

class ToolBarEdit {
public:
    explicit ToolBarEdit(CMFCToolBarEditBoxButton& button) : m_buttonEdit(button) {}

    CEdit& Window() { return base_.Window(); }
    HWND Handle() { return Window().GetSafeHwnd(); }
    bool HasFocus() { return Handle() && ::GetFocus() == Handle(); }
    void SetHot(BOOL hot) { impl__SetHotEdit_CMFCToolBarEditBoxButton__IEAAXH_Z(&m_buttonEdit, hot); }
    UINT ContextMenuID() const { return toolbar::MembersOf(m_buttonEdit).m_uiMenuResID; }

    // False if the program destroyed the control in a notification.
    bool Default() {
        const HWND window = Handle();
        impl__Default_CWnd__IEAA_JXZ(&Window());
        return ::IsWindow(window);
    }
    void ShowMenu(CWnd& clicked, const CPoint& point);
    bool HandleKey(UINT key);

private:
    toolbar::ControlPart<toolbar::EditBrowseCtrlMembers,
        impl___0CMFCEditBrowseCtrl__QEAA_XZ, impl___1CMFCEditBrowseCtrl__UEAA_XZ> base_;

public:
    CMFCToolBarEditBoxButton& m_buttonEdit;
    BOOL m_bTracked = FALSE;
};

ToolBarEdit& Own(void* control) { return *static_cast<ToolBarEdit*>(control); }

CPoint PointOf(long long value) { return CPoint(static_cast<int>(value), static_cast<int>(value >> 32)); }

struct WinAppExAccess : CWinAppEx {
    using CWinAppEx::m_pContextMenuManager;
};

// Null if the program has none. CWinAppEx::GetContextMenuManager would create it.
CContextMenuManager* ContextMenuManager() {
    CWinApp* app = AfxGetApp();
    const bool extended = app && app->IsKindOf(impl__GetThisClass_CWinAppEx__SAPEAUCRuntimeClass__XZ());
    return extended ? WinAppExAccess::m_pContextMenuManager : nullptr;
}

void ToolBarEdit::ShowMenu(CWnd& clicked, const CPoint& point) {
    const wchar_t* name = MAKEINTRESOURCEW(ContextMenuID());
    const HMENU menu = ::LoadMenuW(impl__AfxFindResourceHandle__YAPEAUHINSTANCE____PEB_W0_Z(name, RT_MENU), name);
    const HMENU popup = menu ? ::GetSubMenu(menu, 0) : nullptr;
    CWnd* parent = clicked.GetSafeHwnd() ? clicked.GetParent() : nullptr;
    CContextMenuManager* manager = popup ? ContextMenuManager() : nullptr;
    if (manager) {
        // The popup menu window destroys the menu when it closes.
        ::RemoveMenu(menu, 0, MF_BYPOSITION);
        ::DestroyMenu(menu);
        manager->ShowPopupMenu(popup, point.x, point.y, parent, FALSE, TRUE, FALSE);
        return;
    }
    if (popup) ::TrackPopupMenu(popup, TPM_CENTERALIGN | TPM_LEFTBUTTON, point.x, point.y, 0, parent ? parent->GetSafeHwnd() : nullptr, nullptr);
    if (menu) ::DestroyMenu(menu);
}

// The keys that would otherwise be accelerators of the frame.
bool ToolBarEdit::HandleKey(UINT key) {
    switch (key) {
    case VK_ESCAPE: {
        CFrameWnd* frame = Window().GetTopLevelFrame();
        if (!frame) return false;
        frame->SetFocus();
        return true;
    }
    case VK_TAB: {
        const HWND parent = ::GetParent(Handle());
        if (!parent) return false;
        if (const HWND next = ::GetNextDlgTabItem(parent, Handle(), FALSE)) ::SetFocus(next);
        return true;
    }
    }
    if (::GetKeyState(VK_CONTROL) >= 0 || !HasFocus()) return false;
    UINT command;
    switch (key) {
    case 'Z': command = EM_UNDO; break;
    case 'X': command = WM_CUT; break;
    case 'C': command = WM_COPY; break;
    case 'V': command = WM_PASTE; break;
    case VK_DELETE: command = WM_CLEAR; break;
    default: return false;
    }
    ::SendMessageW(Handle(), command, 0, 0);
    return true;
}

}  // namespace

// Symbol: ??0CMFCToolBarEditCtrl@@QEAA@AEAVCMFCToolBarEditBoxButton@@@Z
extern "C" void* MS_ABI impl___0CMFCToolBarEditCtrl__QEAA_AEAVCMFCToolBarEditBoxButton___Z(void* pThis, void* pButton) {
    const tables::InstallOnReturn installTable(pThis, tables::of::CMFCToolBarEditCtrl);
    return ::new (pThis) ToolBarEdit(*static_cast<CMFCToolBarEditBoxButton*>(pButton));
}

CEdit* openmfc::detail::toolbar::NewToolBarEditCtrl(CMFCToolBarEditBoxButton& button) {
    auto* edit = new ToolBarEdit(button);
    const tables::InstallOnReturn installTable(edit, tables::of::CMFCToolBarEditCtrl);
    return &edit->Window();
}

// Symbol: ??1CMFCToolBarEditCtrl@@UEAA@XZ
extern "C" void MS_ABI impl___1CMFCToolBarEditCtrl__UEAA_XZ(void* pThis) {
    if (pThis) Own(pThis).~ToolBarEdit();
}

// Symbol: ?OnContextMenu@CMFCToolBarEditCtrl@@IEAAXPEAVCWnd@@VCPoint@@@Z
extern "C" void MS_ABI impl__OnContextMenu_CMFCToolBarEditCtrl__IEAAXPEAVCWnd__VCPoint___Z(void* pThis, CWnd* pWnd, long long point) {
    ToolBarEdit& edit = Own(pThis);
    if (edit.ContextMenuID()) edit.ShowMenu(pWnd ? *pWnd : edit.Window(), PointOf(point));
    else edit.Default();
}

// Symbol: ?OnKillFocus@CMFCToolBarEditCtrl@@IEAAXPEAVCWnd@@@Z
extern "C" void MS_ABI impl__OnKillFocus_CMFCToolBarEditCtrl__IEAAXPEAVCWnd___Z(void* pThis, CWnd* /*pNewWnd*/) {
    ToolBarEdit& edit = Own(pThis);
    if (edit.Default()) edit.SetHot(FALSE);
}

// Symbol: ?OnMouseLeave@CMFCToolBarEditCtrl@@IEAAXXZ
extern "C" void MS_ABI impl__OnMouseLeave_CMFCToolBarEditCtrl__IEAAXXZ(void* pThis) {
    ToolBarEdit& edit = Own(pThis);
    edit.m_bTracked = FALSE;
    if (!edit.HasFocus()) edit.SetHot(FALSE);
}

// Symbol: ?OnMouseMove@CMFCToolBarEditCtrl@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnMouseMove_CMFCToolBarEditCtrl__IEAAXIVCPoint___Z(void* pThis, unsigned int nFlags, long long point) {
    ToolBarEdit& edit = Own(pThis);
    if (!edit.m_bTracked) {
        edit.m_bTracked = TRUE;
        TRACKMOUSEEVENT track{sizeof(track), TME_LEAVE, edit.Handle(), 0};
        ::TrackMouseEvent(&track);
    }
    edit.SetHot(TRUE);
    impl__OnMouseMove_CMFCEditBrowseCtrl__IEAAXIVCPoint___Z(pThis, nFlags, point);
}

// Symbol: ?OnSetFocus@CMFCToolBarEditCtrl@@IEAAXPEAVCWnd@@@Z
extern "C" void MS_ABI impl__OnSetFocus_CMFCToolBarEditCtrl__IEAAXPEAVCWnd___Z(void* pThis, CWnd* /*pOldWnd*/) {
    ToolBarEdit& edit = Own(pThis);
    if (edit.Default()) edit.SetHot(TRUE);
}

// Symbol: ?PreTranslateMessage@CMFCToolBarEditCtrl@@UEAAHPEAUtagMSG@@@Z
extern "C" int MS_ABI impl__PreTranslateMessage_CMFCToolBarEditCtrl__UEAAHPEAUtagMSG___Z(void* pThis, MSG* pMsg) {
    if (pMsg->message == WM_KEYDOWN && Own(pThis).HandleKey(static_cast<UINT>(pMsg->wParam))) return TRUE;
    return impl__PreTranslateMessage_CMFCEditBrowseCtrl__UEAAHPEAUtagMSG___Z(pThis, pMsg);
}
