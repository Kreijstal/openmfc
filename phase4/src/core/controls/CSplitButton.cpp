// CSplitButton — OpenMFC implementation.
// Sources: ctrlcore.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/CtrlcoreSupport.h"

extern "C" HINSTANCE impl__AfxFindResourceHandle__YAPEAUHINSTANCE____PEB_W0_Z(LPCWSTR, LPCWSTR);

// Symbol: ?Create@CSplitButton@@UEAAHPEB_WKAEBUtagRECT@@PEAVCWnd@@I@Z
extern "C" int MS_ABI impl__Create_CSplitButton__UEAAHPEB_WKAEBUtagRECT__PEAVCWnd__I_Z(
    CSplitButton* pThis, const wchar_t* lpszCaption, DWORD dwStyle, const RECT* pRect, CWnd* pParentWnd, UINT nID) {
    return (pThis && pRect) ? pThis->CSplitButton::Create(lpszCaption, dwStyle, *pRect, pParentWnd, nID) : FALSE;
}
// Symbol: ?SetDropDownMenu@CSplitButton@@QEAAXII@Z
extern "C" void MS_ABI impl__SetDropDownMenu_CSplitButton__QEAAXII_Z(CSplitButton* pThis, unsigned int nMenuId, unsigned int nSubMenu) {
    if (pThis) pThis->SetDropDownMenu(nMenuId, nSubMenu);
}
// Symbol: ?SetDropDownMenu@CSplitButton@@QEAAXPEAVCMenu@@@Z
extern "C" void MS_ABI impl__SetDropDownMenu_CSplitButton__QEAAXPEAVCMenu___Z(CSplitButton* pThis, CMenu* pMenu) {
    if (pThis) pThis->SetDropDownMenu(pMenu);
}
// CSplitButton::OnDropDown — BCN_DROPDOWN reflection handler. Drops the menu
// registered by SetDropDownMenu() below the button, left-aligned with its lower
// left corner, which is MFC's behaviour for the split-button arrow.
// Symbol: ?OnDropDown@CSplitButton@@IEAAXPEAUtagNMHDR@@PEA_J@Z
extern "C" void MS_ABI impl__OnDropDown_CSplitButton__IEAAXPEAUtagNMHDR__PEA_J_Z(
    CSplitButton* pThis, NMHDR* /*pNMHDR*/, LRESULT* pResult) {
    if (pResult) *pResult = 0;
    if (!pThis) return;

    if (!pThis->m_hWnd) return;
    // The menu is loaded for each use unless the application owns it.
    HMENU loaded = nullptr, popup = pThis->m_pMenu ? pThis->m_pMenu->m_hMenu : nullptr;
    if (!popup && pThis->m_nMenuId != 0xffffffff) {
        const auto* name = MAKEINTRESOURCEW(pThis->m_nMenuId);
        loaded = ::LoadMenuW(impl__AfxFindResourceHandle__YAPEAUHINSTANCE____PEB_W0_Z(name, RT_MENU), name);
        popup = ::GetSubMenu(loaded, static_cast<int>(pThis->m_nSubMenuId));
    }
    if (popup) {
        RECT rc{};
        ::GetWindowRect(pThis->m_hWnd, &rc);
        ::TrackPopupMenu(popup, TPM_LEFTALIGN | TPM_LEFTBUTTON, rc.left, rc.bottom, 0, ::GetParent(pThis->m_hWnd), nullptr);
    }
    if (loaded) ::DestroyMenu(loaded);
}
// Symbol: ?Cleanup@CSplitButton@@IEAAXXZ
extern "C" void MS_ABI impl__Cleanup_CSplitButton__IEAAXXZ(CSplitButton* pThis) {
    if (!pThis) return;
    pThis->m_pMenu = nullptr;
    pThis->m_nMenuId = pThis->m_nSubMenuId = 0xffffffff;
}
// Symbol: ??1CSplitButton@@UEAA@XZ
extern "C" void MS_ABI impl___1CSplitButton__UEAA_XZ(CSplitButton* pThis) {
    if (pThis) pThis->CSplitButton::~CSplitButton();
}
int CSplitButton::Create(const wchar_t* lpszCaption, DWORD dwStyle, const RECT& rect, CWnd* pParentWnd, unsigned int nID) {
    return CButton::Create(lpszCaption, dwStyle | BS_SPLITBUTTON, rect, pParentWnd, nID);
}
CSplitButton::~CSplitButton() = default;
void CSplitButton::SetDropDownMenu(unsigned int nMenuId, unsigned int nSubMenu) {
    m_pMenu = nullptr;
    m_nMenuId = nMenuId;
    m_nSubMenuId = nSubMenu;
}
void CSplitButton::SetDropDownMenu(CMenu* pMenu) {
    m_pMenu = pMenu;
    m_nMenuId = m_nSubMenuId = 0xffffffff;
}
