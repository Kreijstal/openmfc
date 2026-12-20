#include "CMFCOutlookBarTabCtrlSupport.h"
#include <cstring>

extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCOutlookBarTabCtrl__SAPEAUCRuntimeClass__XZ();

namespace openmfc::detail::outlook {

ScrollButton::ScrollButton() {
    // The flat style is stored at +0xe8 and the focus rectangle (+0xfc)
    // is disabled. The base constructor clears its other option bytes.
    const int flat = 2;
    std::memcpy(_mfcbutton_padding, &flat, sizeof(flat));
}

OutlookBarTabCtrl::OutlookBarTabCtrl() : m_toolbar(this) {
    m_bActivateOnBtnUp = TRUE;
    m_bEnableTabSwap = FALSE;
}

CRuntimeClass* OutlookBarTabCtrl::GetRuntimeClass() const {
    return impl__GetThisClass_CMFCOutlookBarTabCtrl__SAPEAUCRuntimeClass__XZ();
}

} // namespace openmfc::detail::outlook
