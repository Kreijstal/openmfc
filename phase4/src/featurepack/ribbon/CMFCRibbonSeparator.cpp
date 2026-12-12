#include "detail/FrameVirtualCall.h"
#include "detail/RibbonElementSideState.h"
#include "detail/RibbonContainerSupport.h"
extern "C" CMFCRibbonBar* MS_ABI impl__GetTopLevelRibbonBar_CMFCRibbonBaseElement__QEBAPEAVCMFCRibbonBar__XZ(const CMFCRibbonBaseElement*);
#include "detail/RibbonRetailVtables.h"
// CMFCRibbonSeparator — OpenMFC implementation.
// Sources: global_mfc-feature-23_impl.cpp, mfccore.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/MfcFeature23ImplSupport.h"
#include "detail/MfccoreSupport.h"

// Retail mfc140u RVA 0xf950: add the localized separator label and attach this element as item data.
// Symbol: ?AddToListBox@CMFCRibbonSeparator@@UEAAHPEAVCMFCRibbonCommandsListBox@@H@Z
extern "C" int MS_ABI impl__AddToListBox_CMFCRibbonSeparator__UEAAHPEAVCMFCRibbonCommandsListBox__H_Z(
    CMFCRibbonSeparator* pThis, CMFCRibbonCommandsListBox_MfcFeature23Impl* pListBox, int) {
    if (!pListBox) AfxThrowInvalidArgException();
    HWND window=reinterpret_cast<CWnd*>(pListBox)->m_hWnd;
    if (!window) AfxThrowInvalidArgException();
    CString text;
    if (!text.LoadString(0x42c7)) AfxThrowInvalidArgException();
    text=L" "+text;
    int index=static_cast<int>(::SendMessageW(window,LB_ADDSTRING,0,reinterpret_cast<LPARAM>(static_cast<LPCWSTR>(text))));
    ::SendMessageW(window,LB_SETITEMDATA,index,reinterpret_cast<LPARAM>(pThis));
    return index;
}
// CMFCRibbonSeparator::CopyFrom(const CMFCRibbonBaseElement&) -- retail
// delegates to CMFCRibbonBaseElement::CopyFrom (0x180010350) and then copies
// the +0x180 flag.  The base copy is implemented over the modeled ID (see
// global_mfc-feature-22_impl.cpp) and is forwarded here; the flag is not
// modeled.
// TODO(clean-room): transcribed partially -- the +0x180 separator flag is not
// modeled.
// Symbol: ?CopyFrom@CMFCRibbonSeparator@@MEAAXAEBVCMFCRibbonBaseElement@@@Z
extern "C" void MS_ABI impl__CopyFrom_CMFCRibbonSeparator__MEAAXAEBVCMFCRibbonBaseElement___Z(
    CMFCRibbonSeparator* pThis, const CMFCRibbonBaseElement& src)
{
    if (!pThis) return;
    impl__CopyFrom_CMFCRibbonBaseElement__UEAAXAEBV1__Z(pThis, src);
}
// CMFCRibbonSeparator::GetRegularSize(CDC*) -- retail writes CSize(4, 4) into
// the hidden return slot and returns it, ignoring the element and the DC.
// Transcribed faithfully (4px x 4px is the retail separator size).
// Symbol: ?GetRegularSize@CMFCRibbonSeparator@@MEAA?AVCSize@@PEAVCDC@@@Z
extern "C" CSize* MS_ABI impl__GetRegularSize_CMFCRibbonSeparator__MEAA_AVCSize__PEAVCDC___Z(CMFCRibbonSeparator*,CSize* pRet,CDC*) {
    // Retail 0xf750.
    pRet->cx=pRet->cy=4;return pRet;
}
// Retail mfc140u RVA 0xf780: quick-access or pane separator geometry and visual-manager dispatch.
// Symbol: ?OnDraw@CMFCRibbonSeparator@@MEAAXPEAVCDC@@@Z
extern "C" void MS_ABI impl__OnDraw_CMFCRibbonSeparator__MEAAXPEAVCDC___Z(
    CMFCRibbonSeparator* pThis, CDC* pDC) {
    using openmfc::detail::FrameCompatibleVirtualCall;
    if (::IsRectEmpty(reinterpret_cast<const RECT*>(&pThis->m_rect))) return;
    CRect bounds=pThis->m_rect;
    if (pThis->m_bQuickAccessMode) {
        bounds.left=(bounds.left+bounds.right)/2-1; bounds.right=bounds.left+2;
        bounds.DeflateRect(0,3);
        FrameCompatibleVirtualCall<0x568>(CMFCVisualManager::GetInstance(),&CMFCVisualManager::OnDrawRibbonQuickAccessToolBarSeparator,pDC,pThis,bounds);
        return;
    }
    if (pThis->m_bIsHoriz) { bounds.top=(bounds.top+bounds.bottom)/2; bounds.bottom=bounds.top+1; }
    else { bounds.left=(bounds.left+bounds.right)/2; bounds.right=bounds.left+1; bounds.DeflateRect(0,5); }
    auto* menu=pThis->m_pParentMenu;
    auto* parent=menu ? reinterpret_cast<CWnd*>(menu) : reinterpret_cast<CWnd*>(impl__GetTopLevelRibbonBar_CMFCRibbonBaseElement__QEBAPEAVCMFCRibbonBar__XZ(pThis));
    if (!parent) return;
    int saved=0;
    if (pThis->m_bIsDefaultMenuLook && menu) {
        saved=menu->m_bDisableSideBarInXPMode;
        bounds.left+=2+2*FrameCompatibleVirtualCall<0x5c8>(CMFCVisualManager::GetInstance(),&CMFCVisualManager::GetMenuImageMargin);
        menu->m_bDisableSideBarInXPMode=0;
    }
    FrameCompatibleVirtualCall<0xa0>(CMFCVisualManager::GetInstance(),&CMFCVisualManager::OnDrawSeparator,pDC,reinterpret_cast<CBasePane*>(parent),bounds,BOOL(!pThis->m_bIsHoriz));
    if (pThis->m_pParentMenu) pThis->m_pParentMenu->m_bDisableSideBarInXPMode=saved;
}
// Retail mfc140u RVA 0xfa80: draw the list text with the disabled flag temporarily cleared.
// Symbol: ?OnDrawOnList@CMFCRibbonSeparator@@MEAAXPEAVCDC@@V?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@HVCRect@@HH@Z
extern "C" void MS_ABI impl__OnDrawOnList_CMFCRibbonSeparator__MEAAXPEAVCDC__V__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__HVCRect__HH_Z(
    CMFCRibbonSeparator* pThis, CDC* pDC, CString text, int offset, CRect bounds, int, int) {
    BOOL saved=pThis->m_bIsDisabled; pThis->m_bIsDisabled=FALSE;
    bounds.DeflateRect(3,0); bounds.left+=offset;
    openmfc::ribbon_side::VSlot<int (MS_ABI*)(void*,const wchar_t*,int,CRect*,UINT)>(pDC,0xe0)(pDC,text,text.GetLength(),&bounds,0x824);
    pThis->m_bIsDisabled=saved;
}
CMFCRibbonSeparator::CMFCRibbonSeparator() { OpenMfcInstallRetailVft_CMFCRibbonSeparator(this); }
CMFCRibbonSeparator::~CMFCRibbonSeparator() {}

CMFCRibbonSeparator::CMFCRibbonSeparator(int horiz) : CMFCRibbonSeparator() { m_bIsHoriz = horiz; }
