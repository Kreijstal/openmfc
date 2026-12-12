#include "detail/FrameVirtualCall.h"
#include "detail/RibbonElementSideState.h"
extern double OpenMfcRibbonImageScale();
extern "C" unsigned char impl__afxGlobalData__3UAFX_GLOBAL_DATA__A[720];
extern "C" void MS_ABI impl__OnCalcTextSize_CMFCRibbonButton__UEAAXPEAVCDC___Z(CMFCRibbonButton*,CDC*);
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

// Retail mfc140u RVA 0x10e990: multiline width search, or base measurement with the menu font.
// Symbol: ?OnCalcTextSize@CMFCRibbonLabel@@MEAAXPEAVCDC@@@Z
extern "C" void MS_ABI impl__OnCalcTextSize_CMFCRibbonLabel__MEAAXPEAVCDC___Z(
    CMFCRibbonLabel* pThis, CDC* pDC) {
    using openmfc::ribbon_side::VSlot;
    if (!impl__IsMenuMode_CMFCRibbonBaseElement__QEBAHXZ(pThis) && pThis->m_bIsAlwaysLarge) {
        CSize image=pThis->m_pParent->m_LargeImages.GetImageSize();
        if (image.cx==0 && image.cy==0) return;
        CString text=pThis->m_strText;
        CSize measured;
        for (int width=10; ; width+=10) {
            CRect bounds(0,0,width,10000);
            int height=VSlot<int (MS_ABI*)(void*,const wchar_t*,int,CRect*,UINT)>(pDC,0xe0)(pDC,text,text.GetLength(),&bounds,0x410);
            measured=CSize(bounds.Width(),height);
            if ((height<=2*image.cy && bounds.Width()>=height) || width>=190) break;
        }
        pThis->m_sizeTextRight=measured;
        return;
    }
    void* old=nullptr;
    if (impl__IsMenuMode_CMFCRibbonBaseElement__QEBAHXZ(pThis)) {
        OpenMfcRibbonImageScale();
        old=VSlot<void* (MS_ABI*)(void*,void*)>(pDC,0x60)(pDC,impl__afxGlobalData__3UAFX_GLOBAL_DATA__A+0x1c8);
    }
    impl__OnCalcTextSize_CMFCRibbonButton__UEAAXPEAVCDC___Z(pThis,pDC);
    if (old) VSlot<void* (MS_ABI*)(void*,void*)>(pDC,0x60)(pDC,old);
}

// Retail mfc140u RVA 0x10e770: background, menu font/color, aligned ribbon text, then restore DC state.
// Symbol: ?OnDraw@CMFCRibbonLabel@@MEAAXPEAVCDC@@@Z
extern "C" void MS_ABI impl__OnDraw_CMFCRibbonLabel__MEAAXPEAVCDC___Z(
    CMFCRibbonLabel* pThis, CDC* pDC) {
    using openmfc::ribbon_side::VSlot;
    using openmfc::detail::FrameCompatibleVirtualCall;
    if (::IsRectEmpty(reinterpret_cast<const RECT*>(&pThis->m_rect))) return;
    CRect text=pThis->m_rect;
    text.DeflateRect(pThis->m_szMargin.cx,0);
    COLORREF oldColor=CLR_INVALID;
    if (impl__IsMenuMode_CMFCRibbonBaseElement__QEBAHXZ(pThis)) {
        text.bottom-=2;
        COLORREF color=FrameCompatibleVirtualCall<0xa8>(CMFCVisualManager::GetInstance(),&CMFCVisualManager::OnDrawMenuLabel,pDC,pThis->m_rect);
        if (color!=CLR_INVALID) oldColor=VSlot<COLORREF (MS_ABI*)(void*,COLORREF)>(pDC,0x70)(pDC,color);
    } else FrameCompatibleVirtualCall<0x500>(CMFCVisualManager::GetInstance(),&CMFCVisualManager::OnDrawRibbonLabel,pDC,pThis,pThis->m_rect);
    void* oldFont=nullptr;
    if (impl__IsMenuMode_CMFCRibbonBaseElement__QEBAHXZ(pThis)) {
        OpenMfcRibbonImageScale();
        oldFont=VSlot<void* (MS_ABI*)(void*,void*)>(pDC,0x60)(pDC,impl__afxGlobalData__3UAFX_GLOBAL_DATA__A+0x1c8);
    }
    UINT flags=(!impl__IsMenuMode_CMFCRibbonBaseElement__QEBAHXZ(pThis) && pThis->m_bIsAlwaysLarge) ? 0x810 : 0x824;
    if (!impl__IsMenuMode_CMFCRibbonBaseElement__QEBAHXZ(pThis) && pThis->m_bIsAlwaysLarge)
        text.DeflateRect(0,(std::max)(0,int(text.Height()-pThis->m_sizeTextRight.cy)/2));
    VSlot<int (MS_ABI*)(void*,CDC*,const CString&,const CRect*,UINT,COLORREF)>(pThis,0x4d0)(pThis,pDC,pThis->m_strText,&text,flags,CLR_INVALID);
    if (oldFont) VSlot<void* (MS_ABI*)(void*,void*)>(pDC,0x60)(pDC,oldFont);
    if (oldColor!=CLR_INVALID) VSlot<COLORREF (MS_ABI*)(void*,COLORREF)>(pDC,0x70)(pDC,oldColor);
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
