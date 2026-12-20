#include "CMFCOutlookBarTabCtrlSupport.h"
#include <cstring>

extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCOutlookBarTabCtrl__SAPEAUCRuntimeClass__XZ();

namespace openmfc::detail::outlook {

ScrollButton::ScrollButton() {
    m_nFlatStyle = 2;
    m_bDrawFocus = FALSE;
    m_nAutoRepeatTimeDelay = 100;
}

OutlookBarTabCtrl::OutlookBarTabCtrl() : m_toolbar(this) {
    m_bActivateOnBtnUp = TRUE;
    m_bEnableTabSwap = FALSE;
}

CRuntimeClass* OutlookBarTabCtrl::GetRuntimeClass() const {
    return impl__GetThisClass_CMFCOutlookBarTabCtrl__SAPEAUCRuntimeClass__XZ();
}

} // namespace openmfc::detail::outlook
