// CMFCTasksPanePropertyPage — OpenMFC implementation.
// Sources: global_cmfctaskspanepropertypage.cpp, manual_small_stub_implementations.cpp

#include "detail/CMFCTasksPanePropertyPageSupport.h"
#include "detail/ManualSmallStubImplementationsSupport.h"

#include <oleacc.h>

// Symbol: ?SetACCData@CMFCTasksPanePropertyPage@@UEAAHPEAVCWnd@@AEAVCAccessibilityData@@@Z
extern "C" int MS_ABI impl__SetACCData_CMFCTasksPanePropertyPage__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z(
    void* pThis, void* pWindow, void* pData) {
    if (!pThis || !pData) return FALSE;
    auto* self = static_cast<S_Cmfctaskspanepropertypage*>(pThis);
    auto& data = *static_cast<CAccessibilityData*>(pData);
    data = CAccessibilityData();
    if (self->m_strName) data.m_strAccName = static_cast<LPCWSTR>(self->m_strName);
    data.m_nAccRole = ROLE_SYSTEM_PAGETAB;
    data.m_bAccState = STATE_SYSTEM_SELECTED;
    data.m_nAccHit = 1;
    return TRUE;
}
