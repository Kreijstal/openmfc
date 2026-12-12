// Globals — OpenMFC implementation.
// Sources: ole_olectors_exports.cpp

#include "openmfc/afxole.h"
#include "openmfc/afxmfc.h"

#ifdef __GNUC__
  #define MS_ABI __attribute__((ms_abi))
#else
  #define MS_ABI
#endif

























// Symbol: ??0CMFCRibbonContextCaption@@IEAA_XZ
// CMFCRibbonContextCaption::CMFCRibbonContextCaption()
// Symbol: ??0CMFCRibbonContextCaption@@IEAA@XZ
extern "C" void* MS_ABI impl___0CMFCRibbonContextCaption__IEAA_XZ(void* pThis) {
    return new(pThis) CMFCRibbonContextCaption();
}
// Symbol: ??0CMFCRibbonCaptionButton@@IEAA@IPEAUHWND__@@_Z
// CMFCRibbonCaptionButton::CMFCRibbonCaptionButton()
// Symbol: ??0CMFCRibbonCaptionButton@@IEAA@IPEAUHWND__@@@Z
extern "C" void* MS_ABI impl___0CMFCRibbonCaptionButton__IEAA_IPEAUHWND_____Z(
    void* pThis, unsigned int id, HWND child) {
    auto* p = new(pThis) CMFCRibbonCaptionButton();
    p->m_nID = id; p->m_hwndMDIChild = child;
    return p;
}
