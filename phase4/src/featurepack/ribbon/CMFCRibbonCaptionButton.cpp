#include "detail/RibbonRetailVtables.h"
// CMFCRibbonCaptionButton — OpenMFC implementation.
// Sources: mfccore.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/MfccoreSupport.h"
#include "detail/RibbonElementSideState.h"
extern "C" CWnd* MS_ABI impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(HWND);

extern "C" void MS_ABI impl__OnDrawRibbonCaptionButton_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonCaptionButton___Z(
    CMFCVisualManager* pThis, CDC* pDC, CMFCRibbonCaptionButton* pButton);

CMFCRibbonCaptionButton::CMFCRibbonCaptionButton() { OpenMfcInstallRetailVft_CMFCRibbonCaptionButton(this); }
CMFCRibbonCaptionButton::~CMFCRibbonCaptionButton() {}

// Retail mfc140u RVA 0xd7be0.
// Symbol: ?CreateObject@CMFCRibbonCaptionButton@@SAPEAVCObject@@XZ
extern "C" CObject* MS_ABI impl__CreateObject_CMFCRibbonCaptionButton__SAPEAVCObject__XZ() {
    return new CMFCRibbonCaptionButton();
}

// Retail RVA 0xd7db0 (mfc140u) calls USER32!GetSystemMetrics with 0x37 then
// 0x36, stores the latter in cx and the former in cy in the CSize return buffer.
// mfc140u IAT slot VA 0x1802c6bd8 resolves to USER32!GetSystemMetrics.
// Symbol: ?GetRegularSize@CMFCRibbonCaptionButton@@MEAA?AVCSize@@PEAVCDC@@@Z
extern "C" CSize* MS_ABI impl__GetRegularSize_CMFCRibbonCaptionButton__MEAA_AVCSize__PEAVCDC___Z(
    CMFCRibbonCaptionButton* /*pThis*/, CSize* pRet, CDC* /*pDC*/) {
    const int cy = ::GetSystemMetrics(0x37);
    const int cx = ::GetSystemMetrics(0x36);
    pRet->cx = cx;
    pRet->cy = cy;
    return pRet;
}

// Retail RVA 0xd7ce0 (mfc140u) obtains the visual manager and dispatches its
// vtable slot +0x4d0 with (pDC, this). The project's C++ GetInstance method has no
// impl__ thunk, so use the published pointer; unlike retail's internal accessor
// (RVA 0x9774, mfc140u), this does not create a manager when that pointer is null.
// Symbol: ?OnDraw@CMFCRibbonCaptionButton@@MEAAXPEAVCDC@@@Z
extern "C" void MS_ABI impl__OnDraw_CMFCRibbonCaptionButton__MEAAXPEAVCDC___Z(
    CMFCRibbonCaptionButton* pThis, CDC* pDC) {
    CMFCVisualManager* manager = static_cast<CMFCVisualManager*>(
        impl__m_pVisManager_CMFCVisualManager__1PEAV1_EA);
    if (!manager) return;
    impl__OnDrawRibbonCaptionButton_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonCaptionButton___Z(
        manager, pDC, pThis);
}

// Retail mfc140u RVA 0xd7d20.
// Symbol: ?OnLButtonUp@CMFCRibbonCaptionButton@@MEAAXVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonUp_CMFCRibbonCaptionButton__MEAAXVCPoint___Z(
    CMFCRibbonCaptionButton* pThis, long long point) {

    (void)point;
    using Flag=BOOL (MS_ABI*)(void*);
    if (!openmfc::ribbon_side::VSlot<Flag>(pThis,0x1c0)(pThis) ||
        !openmfc::ribbon_side::VSlot<Flag>(pThis,0x1b0)(pThis)) return;
    HWND target=pThis->m_hwndMDIChild;
    if (!target) target=impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(::GetParent(pThis->m_pRibbonBar->m_hWnd))->m_hWnd;
    ::PostMessageW(target,WM_SYSCOMMAND,pThis->m_nID,0);
    pThis->m_bIsHighlighted=FALSE;

}

