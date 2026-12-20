// CMFCRibbonSeparator — OpenMFC implementation.
// Sources: global_mfc-feature-23_impl.cpp, mfccore.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/MfcFeature23ImplSupport.h"
#include "detail/MfccoreSupport.h"
#include "detail/RibbonDrawSupport.h"

// Symbol: ?AddToListBox@CMFCRibbonSeparator@@UEAAHPEAVCMFCRibbonCommandsListBox@@H@Z
extern "C" int MS_ABI impl__AddToListBox_CMFCRibbonSeparator__UEAAHPEAVCMFCRibbonCommandsListBox__H_Z(
    CMFCRibbonSeparator* pThis, void* pListBox, int /*deep*/) {
    return OpenMfcAddRibbonCommand(pListBox, pThis);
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
// Symbol: ?GetRegularSize@CMFCRibbonSeparator@@MEAA?AVCSize@@PEAVCDC@@@Z
extern "C" CSize* MS_ABI impl__GetRegularSize_CMFCRibbonSeparator__MEAA_AVCSize__PEAVCDC___Z(
    CMFCRibbonSeparator*, CSize* result, CDC*) {
    if (result) *result = CSize(4, 4);
    return result;
}
// Symbol: ?OnDraw@CMFCRibbonSeparator@@MEAAXPEAVCDC@@@Z
extern "C" void MS_ABI impl__OnDraw_CMFCRibbonSeparator__MEAAXPEAVCDC___Z(
    CMFCRibbonSeparator* pThis, CDC* pDC) {
    if (!pThis || !pDC || !pDC->GetSafeHdc()) return;
    auto area = openmfc::ribbon_side::Rect(pThis);
    if (::IsRectEmpty(&area)) return;
    const bool vertical = area.bottom - area.top > area.right - area.left;
    ::DrawEdge(pDC->GetSafeHdc(), &area, EDGE_ETCHED, vertical ? BF_LEFT : BF_TOP);
}
// Symbol: ?OnDrawOnList@CMFCRibbonSeparator@@MEAAXPEAVCDC@@V?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@HVCRect@@HH@Z
extern "C" void MS_ABI impl__OnDrawOnList_CMFCRibbonSeparator__MEAAXPEAVCDC__V__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__HVCRect__HH_Z(
    CMFCRibbonSeparator* pThis, CDC* pDC, CString strText, int nTextOffset,
    CRect rect, int bIsHighlighted, int bIsDisabled) {
    if (strText.IsEmpty()) strText = L"<Separator>";
    openmfc::ribbon_side::DrawListItem(pThis, pDC, &strText, nTextOffset, &rect, bIsHighlighted, !bIsDisabled);
}
CMFCRibbonSeparator::CMFCRibbonSeparator() { memset(_pad, 0, sizeof(_pad)); }
CMFCRibbonSeparator::~CMFCRibbonSeparator() {}
