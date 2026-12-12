// CSplitButton — OpenMFC implementation.
// Sources: ctrlcore.cpp

#define OPENMFC_APPCORE_IMPL
#include "detail/RetailControlVftables.h"

#include "detail/CtrlcoreSupport.h"
extern "C" HINSTANCE MS_ABI impl__AfxFindResourceHandle__YAPEAUHINSTANCE____PEB_W0_Z(const wchar_t*, const wchar_t*);

// Retail Cleanup RVA 0x293d20: the supplied CMenu wrapper is owned.
static void SplitCleanup(CSplitButton* p) {
    if (p->m_pMenu) reinterpret_cast<void* (MS_ABI*)(void*, unsigned)>((*reinterpret_cast<void***>(p->m_pMenu))[1])(p->m_pMenu, 1);
    p->m_pMenu = nullptr;
    p->m_nMenuId = p->m_nSubMenuId = UINT(-1);
}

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

    HMENU loaded = nullptr;
    HMENU menu = pThis->m_pMenu ? pThis->m_pMenu->m_hMenu : nullptr;
    if (!menu && pThis->m_nMenuId != UINT(-1) && pThis->m_nSubMenuId != UINT(-1)) {
        HINSTANCE module = impl__AfxFindResourceHandle__YAPEAUHINSTANCE____PEB_W0_Z(MAKEINTRESOURCEW(pThis->m_nMenuId), RT_MENU);
        loaded = ::LoadMenuW(module, MAKEINTRESOURCEW(pThis->m_nMenuId));
        menu = ::GetSubMenu(loaded, pThis->m_nSubMenuId);
    }
    if (menu) {
        RECT rect{};
        ::GetWindowRect(pThis->m_hWnd, &rect);
        TPMPARAMS params{sizeof(params), rect};
        ::TrackPopupMenuEx(menu, 0, rect.left, rect.bottom, ::GetParent(pThis->m_hWnd), &params);
    }
    if (loaded) ::DestroyMenu(loaded);
}
// Symbol: ?Cleanup@CSplitButton@@IEAAXXZ
extern "C" void MS_ABI impl__Cleanup_CSplitButton__IEAAXXZ(CSplitButton* pThis) {
    if (!pThis) return;
    SplitCleanup(pThis);
}
// Symbol: ??1CSplitButton@@UEAA@XZ
extern "C" void MS_ABI impl___1CSplitButton__UEAA_XZ(CSplitButton* pThis) {
    if (pThis) pThis->CSplitButton::~CSplitButton();
}
int CSplitButton::Create(const wchar_t* lpszCaption, DWORD dwStyle, const RECT& rect, CWnd* pParentWnd, unsigned int nID) {
    return CButton::Create(lpszCaption, dwStyle | BS_SPLITBUTTON, rect, pParentWnd, nID);
}
CSplitButton::~CSplitButton() {
    InstallControlVft(this, g_retailVft_CSplitButton);
    SplitCleanup(this);
}
void CSplitButton::SetDropDownMenu(unsigned int menu, unsigned int subMenu) {
    SplitCleanup(this);
    m_nMenuId = menu;
    m_nSubMenuId = subMenu;
}
void CSplitButton::SetDropDownMenu(CMenu* menu) {
    SplitCleanup(this);
    m_pMenu = menu;
}
