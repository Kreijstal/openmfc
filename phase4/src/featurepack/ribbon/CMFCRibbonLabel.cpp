#include "detail/RibbonRetailVtables.h"
// CMFCRibbonLabel — OpenMFC implementation.
// Sources: mfccore.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/MfccoreSupport.h"
#include "detail/RibbonElementSideState.h"
extern "C" int MS_ABI impl__IsMenuMode_CMFCRibbonBaseElement__QEBAHXZ(const CMFCRibbonBaseElement*);

extern "C" int MS_ABI impl__SetACCData_CMFCRibbonBaseElement__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z(
    CMFCRibbonBaseElement* pThis, CWnd* pParentWnd, CAccessibilityData& data);

CMFCRibbonLabel::CMFCRibbonLabel() { OpenMfcInstallRetailVft_CMFCRibbonLabel(this); }
CMFCRibbonLabel::~CMFCRibbonLabel() {}
// Retail mfc140u RVA 0x10eb30.
// Symbol: ?GetIntermediateSize@CMFCRibbonLabel@@MEAA?AVCSize@@PEAVCDC@@@Z
extern "C" CSize* MS_ABI impl__GetIntermediateSize_CMFCRibbonLabel__MEAA_AVCSize__PEAVCDC___Z(
    CMFCRibbonLabel* pThis, CSize* pRet, CDC* pDC) {

    const BOOL menu=impl__IsMenuMode_CMFCRibbonBaseElement__QEBAHXZ(pThis);
    pThis->m_szMargin=CSize(menu ? 3 : 2,menu ? 3 : 4);
    openmfc::ribbon_side::VSlot<void (MS_ABI*)(void*,CDC*)>(pThis,0x310)(pThis,pDC);
    *pRet=CSize(pThis->m_sizeTextRight.cx+2*pThis->m_szMargin.cx,pThis->m_sizeTextRight.cy+2*pThis->m_szMargin.cy);
    return pRet;

}

// Retail mfc140u RVA 0x10a80 (folded with the base implementation).
// Symbol: ?OnAfterChangeRect@CMFCRibbonLabel@@MEAAXPEAVCDC@@@Z
extern "C" void MS_ABI impl__OnAfterChangeRect_CMFCRibbonLabel__MEAAXPEAVCDC___Z(
    CMFCRibbonLabel* pThis, CDC* pDC) {

    (void)pDC;
    if (pThis->m_strToolTip.IsEmpty()) openmfc::ribbon_side::VSlot<void (MS_ABI*)(void*)>(pThis,0x368)(pThis);

}

// Retail mfc140u RVA 0x10e990 reads unmodeled base/button state (including
// +0x164, +0xe0, and +0x180/+0x184) and performs CDC text measurement using a
// temporary string buffer. The clean-room label/button layout is unavailable.
// Symbol: ?OnCalcTextSize@CMFCRibbonLabel@@MEAAXPEAVCDC@@@Z
extern "C" void MS_ABI impl__OnCalcTextSize_CMFCRibbonLabel__MEAAXPEAVCDC___Z(
    CMFCRibbonLabel* pThis, CDC* pDC) {
    (void)pThis;
    (void)pDC;
}

// Retail mfc140u RVA 0x10e770 reads the label rectangle at +0xc8 and other
// unmodeled button fields, then performs a multi-path CDC drawing operation.
// The class declaration does not provide the retail layout needed to do this
// without out-of-bounds accesses.
// Symbol: ?OnDraw@CMFCRibbonLabel@@MEAAXPEAVCDC@@@Z
extern "C" void MS_ABI impl__OnDraw_CMFCRibbonLabel__MEAAXPEAVCDC___Z(
    CMFCRibbonLabel* pThis, CDC* pDC) {
    (void)pThis;
    (void)pDC;
}

// The mfc140u ordinal map contains this export, although --u does not resolve
// its RVA. The ANSI-twin body at RVA 0x10f4f0 (mfc140) calls the base method,
// writes role 0x29 and state 0, empties the default-action string, and returns
// TRUE. Bodies are byte-identical across the two images. The base thunk here is
// still a stub, so only the label-specific post-base updates are reproduced.
// Symbol: ?SetACCData@CMFCRibbonLabel@@UEAAHPEAVCWnd@@AEAVCAccessibilityData@@@Z
extern "C" int MS_ABI impl__SetACCData_CMFCRibbonLabel__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z(
    CMFCRibbonLabel* pThis, CWnd* pParentWnd, CAccessibilityData& data) {
    impl__SetACCData_CMFCRibbonBaseElement__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z(
        pThis, pParentWnd, data);
    data.m_nAccRole = 0x29;
    data.m_bAccState = 0;
    data.m_strAccDefAction.Empty();
    return TRUE;
}


CMFCRibbonLabel::CMFCRibbonLabel(const wchar_t* text, int multiline) : CMFCRibbonLabel() { m_strText = text; m_bIsAlwaysLarge = multiline; }
