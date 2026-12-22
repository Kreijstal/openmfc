// Ribbon edit spin controls reflect UDN_DELTAPOS from the parent window.
#define OPENMFC_APPCORE_IMPL
#include "detail/MfccoreSupport.h"
#include <commctrl.h>

extern "C" int MS_ABI impl__NotifyCommand_CMFCRibbonBaseElement__QEAAHH_Z(CMFCRibbonBaseElement*, int);
extern "C" void MS_ABI impl__SetEditText_CMFCRibbonEdit__QEAAXV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
    void*, const CString*);

namespace {
struct RibbonSpinButton final : CSpinButtonCtrl {
    BYTE inherited[0x108 - sizeof(CSpinButtonCtrl)]{};
    CMFCRibbonEdit* owner;

    explicit RibbonSpinButton(CMFCRibbonEdit* edit) : owner(edit) {}
    ~RibbonSpinButton() override {
        if (m_hWnd) ::DestroyWindow(m_hWnd);
    }
};
static_assert(offsetof(RibbonSpinButton, owner) == 0x108);
static_assert(sizeof(RibbonSpinButton) == 0x110);
}

// Symbol: ?OnDeltapos@CMFCRibbonSpinButtonCtrl@@AEAAXPEAUtagNMHDR@@PEA_J@Z
extern "C" void MS_ABI impl__OnDeltapos_CMFCRibbonSpinButtonCtrl__AEAAXPEAUtagNMHDR__PEA_J_Z(
    void* pThis, NMHDR*, LRESULT* result) {
    if (result) *result = 0;
    auto* spin = static_cast<RibbonSpinButton*>(pThis);
    if (!spin || !spin->owner || !spin->GetSafeHwnd()) return;
    HWND buddy = reinterpret_cast<HWND>(::SendMessageW(spin->GetSafeHwnd(), UDM_GETBUDDY, 0, 0));
    if (!::IsWindow(buddy)) return;

    // The control applies the delta after the notification. First commit any
    // pending typed value, then queue the command for delivery after the edit.
    std::vector<wchar_t> text(static_cast<size_t>(::GetWindowTextLengthW(buddy)) + 1);
    ::GetWindowTextW(buddy, text.data(), static_cast<int>(text.size()));
    const CString value(text.data());
    auto* owner = spin->owner;
    ::SetFocus(buddy);
    impl__SetEditText_CMFCRibbonEdit__QEAAXV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
        owner, &value);
    impl__NotifyCommand_CMFCRibbonBaseElement__QEAAHH_Z(owner, TRUE);
}

namespace {
LRESULT CALLBACK SpinParent(HWND window, UINT message, WPARAM wp, LPARAM lp, UINT_PTR id, DWORD_PTR) {
    auto* spin = reinterpret_cast<RibbonSpinButton*>(id);
    if (message == WM_NCDESTROY) {
        ::RemoveWindowSubclass(window, SpinParent, id);
    } else if (message == WM_NOTIFY && lp) {
        auto* header = reinterpret_cast<NMHDR*>(lp);
        if (header->hwndFrom == spin->GetSafeHwnd() && header->code == UDN_DELTAPOS) {
            LRESULT result{};
            impl__OnDeltapos_CMFCRibbonSpinButtonCtrl__AEAAXPEAUtagNMHDR__PEA_J_Z(spin, header, &result);
            return result;
        }
    }
    return ::DefSubclassProc(window, message, wp, lp);
}

LRESULT CALLBACK SpinWindow(HWND window, UINT message, WPARAM wp, LPARAM lp, UINT_PTR id, DWORD_PTR parent) {
    if (message == WM_NCDESTROY) {
        ::RemoveWindowSubclass(reinterpret_cast<HWND>(parent), SpinParent, id);
        ::RemoveWindowSubclass(window, SpinWindow, id);
        reinterpret_cast<RibbonSpinButton*>(id)->m_hWnd = nullptr;
    }
    return ::DefSubclassProc(window, message, wp, lp);
}
}

CWnd* OpenMfcCreateRibbonSpinButton(CMFCRibbonEdit* owner, CWnd* buddy, CWnd* parent, int minimum, int maximum) {
    if (!owner || !buddy || !buddy->GetSafeHwnd() || !parent || !parent->GetSafeHwnd()) return nullptr;
    auto spin = std::make_unique<RibbonSpinButton>(owner);
    HWND window = parent->GetSafeHwnd();
    spin->m_hWnd = ::CreateWindowExW(0, UPDOWN_CLASSW, nullptr,
        WS_CHILD | WS_VISIBLE | UDS_ALIGNRIGHT | UDS_SETBUDDYINT | UDS_ARROWKEYS,
        0, 0, 0, 0, window, reinterpret_cast<HMENU>(static_cast<UINT_PTR>(owner->GetID())), nullptr, nullptr);
    if (!spin->m_hWnd) return nullptr;

    const UINT_PTR id = reinterpret_cast<UINT_PTR>(spin.get());
    if (!::SetWindowSubclass(spin->m_hWnd, SpinWindow, id, reinterpret_cast<DWORD_PTR>(window)) ||
        !::SetWindowSubclass(window, SpinParent, id, 0)) return nullptr;
    ::SendMessageW(spin->m_hWnd, UDM_SETBUDDY, reinterpret_cast<WPARAM>(buddy->GetSafeHwnd()), 0);
    ::SendMessageW(spin->m_hWnd, UDM_SETRANGE32, minimum, maximum);
    return spin.release();
}
