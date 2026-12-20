// CMFCRibbonCaptionButton — OpenMFC implementation.
// Sources: mfccore.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/MfccoreSupport.h"
#include "detail/RibbonBarElements.h"

using openmfc::ribbon_bar::CaptionButton;


CMFCRibbonCaptionButton::CMFCRibbonCaptionButton() { memset(_pad, 0, sizeof(_pad)); }
CMFCRibbonCaptionButton::~CMFCRibbonCaptionButton() {}
// Symbol: ?CreateObject@CMFCRibbonCaptionButton@@SAPEAVCObject@@XZ
extern "C" CObject* MS_ABI impl__CreateObject_CMFCRibbonCaptionButton__SAPEAVCObject__XZ() {
    return new CaptionButton;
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

// Symbol: ?OnDraw@CMFCRibbonCaptionButton@@MEAAXPEAVCDC@@@Z
extern "C" void MS_ABI impl__OnDraw_CMFCRibbonCaptionButton__MEAAXPEAVCDC___Z(
    CMFCRibbonCaptionButton* pThis, CDC* pDC) {
    if (!pThis || !pDC) return;
    auto* manager = CMFCVisualManager::GetInstance();
    if (!manager) return;
    if (openmfc::ribbon_side::IsOwnObject(manager)) manager->OnDrawRibbonCaptionButton(pDC, pThis);
    else {
        using Draw = void (*)(void*, CDC*, CMFCRibbonCaptionButton*);
        openmfc::ribbon_side::VSlot<Draw>(manager, 0x4d0)(manager, pDC, pThis);
    }
}

void CaptionButton::Click() {
    auto& state = openmfc::ribbon_side::State(this);
    if (!state.bIsHighlighted || !state.bIsPressed || state.bIsDisabled) return;
    state.bIsPressed = FALSE;
    HWND window = target;
    if (!window) {
        auto* bar = GetTopLevelRibbonBar();
        if (bar && bar->GetSafeHwnd()) window = ::GetParent(bar->GetSafeHwnd());
    }
    if (window) ::PostMessageW(window, WM_SYSCOMMAND, GetID(), 0);
}

// Symbol: ?OnLButtonUp@CMFCRibbonCaptionButton@@MEAAXVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonUp_CMFCRibbonCaptionButton__MEAAXVCPoint___Z(
    CaptionButton* pThis, CPoint /*point*/) {
    if (pThis) pThis->Click();
}

