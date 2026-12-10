#include "detail/RibbonRetailVtables.h"
// CMFCRibbonTab — OpenMFC implementation.
// Sources: mfccore.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/MfccoreSupport.h"

extern "C" void MS_ABI impl__AfxThrowMemoryException__YAXXZ();
extern "C" void MS_ABI impl__CopyFrom_CMFCRibbonBaseElement__UEAAXAEBV1__Z(
    CMFCRibbonBaseElement* pThis, const CMFCRibbonBaseElement& src);

#include <cstring>

CMFCRibbonTab::CMFCRibbonTab() { OpenMfcInstallRetailVft_CMFCRibbonTab(this); }
CMFCRibbonTab::~CMFCRibbonTab() {}

// Retail mfc140u RVA 0xeca40 checks the output pointer, then writes VT_I4 / 0.
// The coordinates and this pointer do not affect the result.
// Symbol: ?accHitTest@CMFCRibbonTab@@UEAAJJJPEAUtagVARIANT@@@Z
extern "C" long MS_ABI impl__accHitTest_CMFCRibbonTab__UEAAJJJPEAUtagVARIANT___Z(
    CMFCRibbonTab* /*pThis*/, long /*xLeft*/, long /*yTop*/, VARIANT* pvarChild)
{
    if (!pvarChild) return E_INVALIDARG;
    pvarChild->vt = VT_I4;
    pvarChild->lVal = 0;
    return S_OK;
}

// Retail RVA 0xecae0 (mfc140u) validates the four out pointers, requires
// CHILDID_SELF and m_pParent->m_pParentRibbonBar->m_hWnd, then maps m_rect
// with ClientToScreen.
// STUB: OpenMFC categories are clean-room objects without the retail
// m_pParentRibbonBar (+0x760) / m_strName (+0xd0) / m_bIsActive (+0xa4) block and never
// own a CMFCRibbonTab, so the tab's m_pParent (+0xe0) chain cannot be followed.
// Symbol: ?accLocation@CMFCRibbonTab@@UEAAJPEAJ000UtagVARIANT@@@Z
extern "C" long MS_ABI impl__accLocation_CMFCRibbonTab__UEAAJPEAJ000UtagVARIANT___Z(
    CMFCRibbonTab* /*pThis*/, long* /*pxLeft*/, long* /*pyTop*/, long* /*pcxWidth*/,
    long* /*pcyHeight*/, VARIANT /*varChild*/)
{
    return 0;
}

// Retail RVA 0xecc40 (mfc140u) validates VT_I4, then walks the bar's tabs
// group (m_pParent->m_pParentRibbonBar, CMFCRibbonTabsGroup) and returns the
// neighbouring tab's IDispatch.
// STUB: OpenMFC categories are clean-room objects without the retail
// m_pParentRibbonBar (+0x760) / m_strName (+0xd0) / m_bIsActive (+0xa4) block and never
// own a CMFCRibbonTab, so the tab's m_pParent (+0xe0) chain cannot be followed.
// Symbol: ?accNavigate@CMFCRibbonTab@@UEAAJJUtagVARIANT@@PEAU2@@Z
extern "C" long MS_ABI impl__accNavigate_CMFCRibbonTab__UEAAJJUtagVARIANT__PEAU2__Z(
    CMFCRibbonTab* /*pThis*/, long /*navDir*/, VARIANT /*varStart*/, VARIANT* /*pvarEndUpAt*/)
{
    return 0;
}

// Retail RVA 0xec2f0 (mfc140u):
//     CMFCRibbonBaseElement::CopyFrom(src);                       // 0x10350
//     m_Color = src.m_Color;                                      // +0x180
//     m_nFullWidth = src.m_nFullWidth;                            // +0x188
// (offsets from the retail afxribbonbar.h CMFCRibbonTab record: m_Color
// +0x180, m_bIsTruncated +0x184, m_nFullWidth +0x188; sizeof 0x190.)
// Symbol: ?CopyFrom@CMFCRibbonTab@@UEAAXAEBVCMFCRibbonBaseElement@@@Z
extern "C" void MS_ABI impl__CopyFrom_CMFCRibbonTab__UEAAXAEBVCMFCRibbonBaseElement___Z(
    CMFCRibbonTab* pThis, const CMFCRibbonBaseElement& src)
{
    impl__CopyFrom_CMFCRibbonBaseElement__UEAAXAEBV1__Z(pThis, src);
    std::memcpy(reinterpret_cast<char*>(pThis) + 0x180, reinterpret_cast<const char*>(&src) + 0x180, sizeof(int));
    std::memcpy(reinterpret_cast<char*>(pThis) + 0x188, reinterpret_cast<const char*>(&src) + 0x188, sizeof(int));
}

// Retail RVA 0xecbc0 (mfc140u) accepts only VT_I4/CHILDID_SELF (otherwise
// S_FALSE), allocates the literal "Switch" with OLEAUT32 #4 (SysAllocStringLen),
// and throws the MFC memory exception if allocation fails.
// IAT slot 0x1802c6b50 (mfc140u) resolves to OLEAUT32 #4 via iatu.py.
// Symbol: ?get_accDefaultAction@CMFCRibbonTab@@UEAAJUtagVARIANT@@PEAPEA_W@Z
extern "C" long MS_ABI impl__get_accDefaultAction_CMFCRibbonTab__UEAAJUtagVARIANT__PEAPEA_W_Z(
    CMFCRibbonTab* /*pThis*/, VARIANT varChild, wchar_t** pszDefaultAction)
{
    if (varChild.vt != VT_I4 || varChild.lVal != CHILDID_SELF) return S_FALSE;
    BSTR action = ::SysAllocStringLen(L"Switch", 6);
    if (action == nullptr) impl__AfxThrowMemoryException__YAXXZ();
    *pszDefaultAction = action;
    return S_OK;
}

// Retail RVA 0xeca60 (mfc140u): E_INVALIDARG unless m_pParent,
// m_pParent->m_pParentRibbonBar and its m_hWnd exist; then hands back the
// bar's embedded m_Tabs (+0x1a58) IDispatch (ExternalAddRef + GetInterface).
// STUB: OpenMFC categories are clean-room objects without the retail
// m_pParentRibbonBar (+0x760) / m_strName (+0xd0) / m_bIsActive (+0xa4) block and never
// own a CMFCRibbonTab, so the tab's m_pParent (+0xe0) chain cannot be followed.
// Symbol: ?get_accParent@CMFCRibbonTab@@UEAAJPEAPEAUIDispatch@@@Z
extern "C" long MS_ABI impl__get_accParent_CMFCRibbonTab__UEAAJPEAPEAUIDispatch___Z(
    CMFCRibbonTab* /*pThis*/, IDispatch** /*ppdispParent*/)
{
    return 0;
}

// Retail RVA 0xec4c0 (mfc140u) sizes the key tip (vtable GetKeyTipSize) and
// places it under m_rect using the parent category's state (m_pParent +0xe0).
// STUB: OpenMFC categories are clean-room objects without the retail
// m_pParentRibbonBar (+0x760) / m_strName (+0xd0) / m_bIsActive (+0xa4) block and never
// own a CMFCRibbonTab, so the tab's m_pParent (+0xe0) chain cannot be followed.
// Symbol: ?GetKeyTipRect@CMFCRibbonTab@@UEAA?AVCRect@@PEAVCDC@@H@Z
extern "C" CRect* MS_ABI impl__GetKeyTipRect_CMFCRibbonTab__UEAA_AVCRect__PEAVCDC__H_Z(
    CMFCRibbonTab* /*pThis*/, CRect* /*pRet*/, CDC* /*pDC*/, int /*bIsMenu*/)
{
    return nullptr;
}

// Retail RVA 0x88e0 (mfc140u, identical-code-folded with
// CMFCVisualManager::GetNcBtnSize): stores CSize(0, 0) in the hidden return
// buffer (RDX, after `this`) and returns it.
// Symbol: ?GetRegularSize@CMFCRibbonTab@@UEAA?AVCSize@@PEAVCDC@@@Z
extern "C" CSize* MS_ABI impl__GetRegularSize_CMFCRibbonTab__UEAA_AVCSize__PEAVCDC___Z(
    CMFCRibbonTab* /*pThis*/, CSize* pRet, CDC* /*pDC*/)
{
    pRet->cx = 0;
    pRet->cy = 0;
    return pRet;
}

// Retail RVA 0xec250 (mfc140u): if (!m_bIsTruncated) return _T("");
// otherwise returns m_pParent->m_strName with every '&' removed.
// STUB: OpenMFC categories are clean-room objects without the retail
// m_pParentRibbonBar (+0x760) / m_strName (+0xd0) / m_bIsActive (+0xa4) block and never
// own a CMFCRibbonTab, so the tab's m_pParent (+0xe0) chain cannot be followed.
// Symbol: ?GetToolTipText@CMFCRibbonTab@@UEBA?AV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@XZ
extern "C" CString* MS_ABI impl__GetToolTipText_CMFCRibbonTab__UEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ(
    const CMFCRibbonTab* /*pThis*/, CString* /*pRet*/)
{
    return nullptr;
}

// Retail RVA 0xdef0 (mfc140u): `mov 0x140(%rcx),%eax; ret` -- returns the
// base element's m_bIsFocused (+0x140 in the retail CMFCRibbonBaseElement record).
// Symbol: ?IsSelected@CMFCRibbonTab@@QEBAHXZ
extern "C" int MS_ABI impl__IsSelected_CMFCRibbonTab__QEBAHXZ(
    const CMFCRibbonTab* pThis)
{
    int v;
    std::memcpy(&v, reinterpret_cast<const char*>(pThis) + 0x140, sizeof v);
    return v;
}

// Retail RVA 0xec8c0 (mfc140u): with m_pParent->m_pParentRibbonBar->m_hWnd,
// either replays the bar's OnLButtonDown/OnLButtonUp at m_rect.TopLeft()
// (minimized bar, no keyboard navigation) or calls
// pBar->SetActiveCategory(m_pParent, FALSE) (bar vtable +0x668).
// STUB: OpenMFC categories are clean-room objects without the retail
// m_pParentRibbonBar (+0x760) / m_strName (+0xd0) / m_bIsActive (+0xa4) block and never
// own a CMFCRibbonTab, so the tab's m_pParent (+0xe0) chain cannot be followed.
// Symbol: ?OnAccDefaultAction@CMFCRibbonTab@@UEAAXXZ
extern "C" void MS_ABI impl__OnAccDefaultAction_CMFCRibbonTab__UEAAXXZ(
    CMFCRibbonTab* /*pThis*/)
{
}

// Retail RVA 0xec330 (mfc140u): unless m_rect is empty, draws the tab via
// VM->OnDrawRibbonCategoryTab(pDC, this, m_pParent->m_bIsActive || GetDroppedDown())
// (VM +0x440) and draws m_pParent->m_strName (+0xd0) in m_rect.
// STUB: OpenMFC categories are clean-room objects without the retail
// m_pParentRibbonBar (+0x760) / m_strName (+0xd0) / m_bIsActive (+0xa4) block and never
// own a CMFCRibbonTab, so the tab's m_pParent (+0xe0) chain cannot be followed.
// Symbol: ?OnDraw@CMFCRibbonTab@@UEAAXPEAVCDC@@@Z
extern "C" void MS_ABI impl__OnDraw_CMFCRibbonTab__UEAAXPEAVCDC___Z(
    CMFCRibbonTab* /*pThis*/, CDC* /*pDC*/)
{
}

// Retail RVA 0xec600 (mfc140u): unless IsDisabled(), returns TRUE when
// m_pParent->m_pParentMenuBar (+0x768) is set, else SetActiveCategory(m_pParent)
// on m_pParent->m_pParentRibbonBar and, if not minimized, sets the keyboard
// navigation level; returns FALSE.
// STUB: OpenMFC categories are clean-room objects without the retail
// m_pParentRibbonBar (+0x760) / m_strName (+0xd0) / m_bIsActive (+0xa4) block and never
// own a CMFCRibbonTab, so the tab's m_pParent (+0xe0) chain cannot be followed.
// Symbol: ?OnKey@CMFCRibbonTab@@UEAAHH@Z
extern "C" int MS_ABI impl__OnKey_CMFCRibbonTab__UEAAHH_Z(
    CMFCRibbonTab* /*pThis*/, int /*bIsMenuKey*/)
{
    return 0;
}

// Retail RVA 0xec950 (mfc140u): if m_pParent->m_bIsActive (+0xa4) and the
// click falls within GetDoubleClickTime() of the activation clock() (+0x7c8),
// toggles the bar's minimized state (ShowElements, frame RecalcLayout) and
// redraws m_pParent->m_pParentRibbonBar.
// STUB: OpenMFC categories are clean-room objects without the retail
// m_pParentRibbonBar (+0x760) / m_strName (+0xd0) / m_bIsActive (+0xa4) block and never
// own a CMFCRibbonTab, so the tab's m_pParent (+0xe0) chain cannot be followed.
// Symbol: ?OnLButtonDblClk@CMFCRibbonTab@@UEAAXVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonDblClk_CMFCRibbonTab__UEAAXVCPoint___Z(
    CMFCRibbonTab* /*pThis*/, long long /*point*/)
{
}

// Retail RVA 0xec890 (mfc140u): tail-calls
// m_pParent->m_pParentRibbonBar->SetActiveCategory(m_pParent, FALSE) (bar vtable +0x668).
// STUB: OpenMFC categories are clean-room objects without the retail
// m_pParentRibbonBar (+0x760) / m_strName (+0xd0) / m_bIsActive (+0xa4) block and never
// own a CMFCRibbonTab, so the tab's m_pParent (+0xe0) chain cannot be followed.
// Symbol: ?OnLButtonDown@CMFCRibbonTab@@UEAAXVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonDown_CMFCRibbonTab__UEAAXVCPoint___Z(
    CMFCRibbonTab* /*pThis*/, long long /*point*/)
{
}

// Retail RVA 0xec800 (mfc140u): unless m_rect is empty, RedrawWindow on
// m_pParent->m_pParentRibbonBar->m_hWnd with m_rect inflated by (10, 10) and
// RDW_INVALIDATE | RDW_ERASE | RDW_FRAME.
// STUB: OpenMFC categories are clean-room objects without the retail
// m_pParentRibbonBar (+0x760) / m_strName (+0xd0) / m_bIsActive (+0xa4) block and never
// own a CMFCRibbonTab, so the tab's m_pParent (+0xe0) chain cannot be followed.
// Symbol: ?Redraw@CMFCRibbonTab@@UEAAXXZ
extern "C" void MS_ABI impl__Redraw_CMFCRibbonTab__UEAAXXZ(
    CMFCRibbonTab* /*pThis*/)
{
}

// Retail RVA 0xec690 (mfc140u): FALSE unless m_pParent->m_pParentRibbonBar->
// m_hWnd exists and the base SetACCData succeeds; then fills state/default
// action from the bar's m_dwHideFlags and m_pParent->m_bIsActive, the name
// from m_pParent->m_strName, role ROLE_SYSTEM_PAGETAB (0x25) and the keys.
// STUB: OpenMFC categories are clean-room objects without the retail
// m_pParentRibbonBar (+0x760) / m_strName (+0xd0) / m_bIsActive (+0xa4) block and never
// own a CMFCRibbonTab, so the tab's m_pParent (+0xe0) chain cannot be followed.
// Symbol: ?SetACCData@CMFCRibbonTab@@UEAAHPEAVCWnd@@AEAVCAccessibilityData@@@Z
extern "C" int MS_ABI impl__SetACCData_CMFCRibbonTab__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z(
    CMFCRibbonTab* /*pThis*/, CWnd* /*pParentWnd*/, CAccessibilityData& /*data*/)
{
    return 0;
}
