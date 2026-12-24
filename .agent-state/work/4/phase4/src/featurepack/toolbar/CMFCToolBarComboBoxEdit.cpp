// CMFCToolBarComboBoxEdit - the edit control of a flat combo box in a toolbar.

#include "detail/ManualSmallStubImplementationsSupport.h"
#include "detail/ClassTables.h"
#include "detail/ToolBarComboSupport.h"
#include "ToolBarGlobals.h"

#include <new>

extern "C" void MS_ABI impl__SetHotEdit_CMFCToolBarComboBoxButton__IEAAXH_Z(CMFCToolBarComboBoxButton* button, int hot);
extern "C" __int64 MS_ABI impl__Default_CWnd__IEAA_JXZ(CWnd* window);
extern "C" CWnd* MS_ABI impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(HWND window);
extern "C" CFrameWnd* MS_ABI impl__GetTopLevelFrame_CWnd__QEBAPEAVCFrameWnd__XZ(const CWnd* window);
extern "C" void MS_ABI impl__GetWindowTextW_CWnd__QEBAXAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
    const CWnd* window, CString* text);
extern "C" int MS_ABI impl__PreTranslateMessage_CWnd__UEAAHPEAUtagMSG___Z(CWnd* window, MSG* message);
extern "C" HINSTANCE MS_ABI impl__AfxFindResourceHandle__YAPEAUHINSTANCE____PEB_W0_Z(const wchar_t* name, const wchar_t* type);

using openmfc::detail::toolbar::ComboButtonMembers;
using openmfc::detail::toolbar::Global;
using openmfc::detail::toolbar::Members;

namespace {
class ComboEdit : public CEdit {
public:
    explicit ComboEdit(CMFCToolBarComboBoxButton& combo) : m_combo(combo) {}

    void OnSetFocus();
    void OnKillFocus();
    void OnChange() { m_combo.NotifyCommand(CBN_EDITCHANGE); }
    void OnContextMenu(CWnd* window, POINT point);
    void OnMouseMove();
    void OnMouseLeave();
    void OnPaint();
    BOOL TranslateKey(MSG& message);

private:
    HWND ComboWindow() const { return Members(m_combo).m_pWndCombo->GetSafeHwnd(); }
    BOOL IsDroppedDown() const { return static_cast<BOOL>(::SendMessageW(ComboWindow(), CB_GETDROPPEDSTATE, 0, 0)); }
    void SetHot(BOOL hot) { impl__SetHotEdit_CMFCToolBarComboBoxButton__IEAAXH_Z(&m_combo, hot); }
    void ForwardToCombo(const MSG& message) { ::SendMessageW(ComboWindow(), message.message, message.wParam, message.lParam); }
    void AcceptText();
    void LeaveToolBar();
    void FocusNextControl();

    CMFCToolBarComboBoxButton& m_combo;
    BOOL m_bTracked = FALSE;
};

ComboEdit* Self(void* edit) { return static_cast<ComboEdit*>(edit); }

POINT PointFrom(long long packed) {
    return {static_cast<LONG>(packed), static_cast<LONG>(packed >> 32)};
}

void ComboEdit::OnSetFocus() {
    impl__Default_CWnd__IEAA_JXZ(this);
    Members(m_combo).m_bIsHotEdit = TRUE;
    m_combo.NotifyCommand(CBN_SETFOCUS);
}

void ComboEdit::OnKillFocus() {
    impl__Default_CWnd__IEAA_JXZ(this);
    SetHot(FALSE);
    m_combo.NotifyCommand(CBN_KILLFOCUS);
}

void ComboEdit::OnMouseMove() {
    impl__Default_CWnd__IEAA_JXZ(this);
    if (m_bTracked) return;
    m_bTracked = TRUE;
    TRACKMOUSEEVENT track{sizeof track, TME_LEAVE, m_hWnd, 0};
    ::TrackMouseEvent(&track);
    SetHot(TRUE);
}

void ComboEdit::OnMouseLeave() {
    m_bTracked = FALSE;
    if (::GetFocus() != m_hWnd) SetHot(FALSE);
}

void ComboEdit::OnContextMenu(CWnd* window, POINT point) {
    HMENU menu = nullptr;
    if (const UINT id = Members(m_combo).m_uiMenuResID) {
        const wchar_t* const name = MAKEINTRESOURCEW(id);
        menu = ::LoadMenuW(impl__AfxFindResourceHandle__YAPEAUHINSTANCE____PEB_W0_Z(name, RT_MENU), name);
    }
    if (!menu) {
        impl__Default_CWnd__IEAA_JXZ(this);
        return;
    }

    const HMENU popup = ::GetSubMenu(menu, 0);
    const HWND owner = window ? ::GetParent(window->m_hWnd) : nullptr;
    if (CContextMenuManager* const manager = CWinAppEx::m_pContextMenuManager) {
        manager->ShowPopupMenu(popup, point.x, point.y, impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(owner), FALSE, TRUE);
        // The popup menu now owns the submenu.
        ::RemoveMenu(menu, 0, MF_BYPOSITION);
    } else {
        ::TrackPopupMenu(popup, TPM_CENTERALIGN | TPM_LEFTBUTTON, point.x, point.y, 0, owner, nullptr);
    }
    ::DestroyMenu(menu);
}

// An empty edit without the focus shows the prompt of its button.
void ComboEdit::OnPaint() {
    CString text;
    impl__GetWindowTextW_CWnd__QEBAXAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(this, &text);
    if (!text.IsEmpty() || m_combo.GetPrompt().IsEmpty() || ::GetFocus() == m_hWnd) {
        impl__Default_CWnd__IEAA_JXZ(this);
        return;
    }

    PAINTSTRUCT paint;
    const HDC dc = ::BeginPaint(m_hWnd, &paint);
    if (!dc) return;
    RECT client;
    ::GetClientRect(m_hWnd, &client);
    auto& global = Global();
    ::FillRect(dc, &client, static_cast<HBRUSH>(global.brWindow.m_hObject));
    const HGDIOBJ oldFont = ::SelectObject(dc, global.fontRegular.m_hObject);
    ::SetBkMode(dc, TRANSPARENT);
    ::SetTextColor(dc, global.clrGrayedText);
    const CString prompt = m_combo.GetPrompt();
    ::InflateRect(&client, -1, -1);
    ::DrawTextW(dc, prompt, -1, &client, DT_SINGLELINE | DT_VCENTER | DT_NOPREFIX);
    ::SelectObject(dc, oldFont);
    ::EndPaint(m_hWnd, &paint);
}

void ComboEdit::AcceptText() {
    auto& members = Members(m_combo);
    impl__GetWindowTextW_CWnd__QEBAXAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(this, &members.m_strEdit);
    const HWND combo = ComboWindow();
    if (!combo) return;
    const HWND owner = members.m_pWndCombo->m_hWndOwner;
    ::PostMessageW(owner ? owner : ::GetParent(combo), WM_COMMAND, m_combo.m_nID, reinterpret_cast<LPARAM>(combo));
}

void ComboEdit::LeaveToolBar() {
    if (IsDroppedDown()) ::SendMessageW(ComboWindow(), CB_SHOWDROPDOWN, FALSE, 0);
    if (CFrameWnd* const frame = impl__GetTopLevelFrame_CWnd__QEBAPEAVCFrameWnd__XZ(this)) ::SetFocus(frame->m_hWnd);
}

void ComboEdit::FocusNextControl() {
    const HWND next = ::GetNextDlgTabItem(::GetParent(m_hWnd), m_hWnd, FALSE);
    if (next) ::SetFocus(next);
}

BOOL ComboEdit::TranslateKey(MSG& message) {
    if (message.message != WM_KEYDOWN) return FALSE;
    switch (message.wParam) {
    case VK_ESCAPE:
        LeaveToolBar();
        return TRUE;
    case VK_TAB:
        FocusNextControl();
        return TRUE;
    }

    if (::GetKeyState(VK_CONTROL) < 0 || ::GetKeyState(VK_MENU) < 0) return FALSE;
    const BOOL dropped = IsDroppedDown();
    switch (message.wParam) {
    case VK_RETURN:
        if (dropped) ForwardToCombo(message);
        else AcceptText();
        return TRUE;
    case VK_UP:
    case VK_DOWN:
        if (dropped) ForwardToCombo(message);
        else ::SendMessageW(ComboWindow(), CB_SHOWDROPDOWN, TRUE, 0);
        return TRUE;
    case VK_PRIOR:
    case VK_NEXT:
    case VK_HOME:
    case VK_END:
        if (!dropped) return FALSE;
        ForwardToCombo(message);
        return TRUE;
    }
    return FALSE;
}
}  // namespace

// The class handles its input itself, so there is nothing to attach to a created editor.
bool openmfc::detail::AttachToolBarComboEditor(CEdit& edit) {
    return ::IsWindow(edit.GetSafeHwnd()) != FALSE;
}

// Symbol: ??0CMFCToolBarComboBoxEdit@@QEAA@AEAVCMFCToolBarComboBoxButton@@@Z
extern "C" void* MS_ABI impl___0CMFCToolBarComboBoxEdit__QEAA_AEAVCMFCToolBarComboBoxButton___Z(void* pThis, void* pButton) {
    const openmfc::detail::tables::InstallOnReturn installTable(pThis, openmfc::detail::tables::of::CMFCToolBarComboBoxEdit);
    return new (pThis) ComboEdit(*static_cast<CMFCToolBarComboBoxButton*>(pButton));
}

// Symbol: ??1CMFCToolBarComboBoxEdit@@UEAA@XZ
extern "C" void MS_ABI impl___1CMFCToolBarComboBoxEdit__UEAA_XZ(void* pThis) {
    Self(pThis)->ComboEdit::~ComboEdit();
}

// Symbol: ?OnChange@CMFCToolBarComboBoxEdit@@IEAAXXZ
extern "C" void MS_ABI impl__OnChange_CMFCToolBarComboBoxEdit__IEAAXXZ(void* pThis) {
    Self(pThis)->OnChange();
}

// Symbol: ?OnContextMenu@CMFCToolBarComboBoxEdit@@IEAAXPEAVCWnd@@VCPoint@@@Z
extern "C" void MS_ABI impl__OnContextMenu_CMFCToolBarComboBoxEdit__IEAAXPEAVCWnd__VCPoint___Z(void* pThis, CWnd* pWnd, long long point) {
    Self(pThis)->OnContextMenu(pWnd, PointFrom(point));
}

// Symbol: ?OnKillFocus@CMFCToolBarComboBoxEdit@@IEAAXPEAVCWnd@@@Z
extern "C" void MS_ABI impl__OnKillFocus_CMFCToolBarComboBoxEdit__IEAAXPEAVCWnd___Z(void* pThis, CWnd*) {
    Self(pThis)->OnKillFocus();
}

// Symbol: ?OnMouseLeave@CMFCToolBarComboBoxEdit@@IEAAXXZ
extern "C" void MS_ABI impl__OnMouseLeave_CMFCToolBarComboBoxEdit__IEAAXXZ(void* pThis) {
    Self(pThis)->OnMouseLeave();
}

// Symbol: ?OnMouseMove@CMFCToolBarComboBoxEdit@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnMouseMove_CMFCToolBarComboBoxEdit__IEAAXIVCPoint___Z(void* pThis, unsigned int, long long) {
    Self(pThis)->OnMouseMove();
}

// Symbol: ?OnPaint@CMFCToolBarComboBoxEdit@@IEAAXXZ
extern "C" void MS_ABI impl__OnPaint_CMFCToolBarComboBoxEdit__IEAAXXZ(void* pThis) {
    Self(pThis)->OnPaint();
}

// Symbol: ?OnSetFocus@CMFCToolBarComboBoxEdit@@IEAAXPEAVCWnd@@@Z
extern "C" void MS_ABI impl__OnSetFocus_CMFCToolBarComboBoxEdit__IEAAXPEAVCWnd___Z(void* pThis, CWnd*) {
    Self(pThis)->OnSetFocus();
}

// Symbol: ?PreTranslateMessage@CMFCToolBarComboBoxEdit@@UEAAHPEAUtagMSG@@@Z
extern "C" int MS_ABI impl__PreTranslateMessage_CMFCToolBarComboBoxEdit__UEAAHPEAUtagMSG___Z(void* edit, MSG* message) {
    return Self(edit)->TranslateKey(*message) || impl__PreTranslateMessage_CWnd__UEAAHPEAUtagMSG___Z(Self(edit), message);
}
