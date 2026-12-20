// CMFCTasksPaneTaskGroup — OpenMFC implementation.
// Sources: global_cmfctaskspanetaskgroup.cpp, manual_small_stub_implementations.cpp, mfccore.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/CMFCTasksPaneTaskGroupSupport.h"
#include "detail/ManualSmallStubImplementationsSupport.h"
#include "detail/MfccoreSupport.h"

#include <oleacc.h>

// Symbol: ?SetACCData@CMFCTasksPaneTaskGroup@@UEAAHPEAVCWnd@@AEAVCAccessibilityData@@@Z
extern "C" int MS_ABI impl__SetACCData_CMFCTasksPaneTaskGroup__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z(
    void* pThis, void* pWindow, void* pData) {
    if (!pThis || !pData) return FALSE;
    auto* self = static_cast<S_Cmfctaskspanetaskgroup*>(pThis);
    auto& data = *static_cast<CAccessibilityData*>(pData);
    data = CAccessibilityData();
    if (self->m_strName) data.m_strAccName = static_cast<LPCWSTR>(self->m_strName);
    data.m_nAccRole = ROLE_SYSTEM_GROUPING;
    data.m_bAccState = 0;
    data.m_nAccHit = 1;
    RECT rect = self->m_rect;
    if (pWindow) {
        auto* window = static_cast<CWnd*>(pWindow);
        ::MapWindowPoints(window->m_hWnd, nullptr, reinterpret_cast<POINT*>(&rect), 2);
    }
    data.m_rectAccLocation = CRect(rect);
    return TRUE;
}
CMFCTasksPaneTaskGroup::CMFCTasksPaneTaskGroup() { memset(_pad, 0, sizeof(_pad)); }
CMFCTasksPaneTaskGroup::~CMFCTasksPaneTaskGroup() {}

// CMFCTasksPaneTaskGroup's MSVC-layout vtable: defined here, next to the
// implementations it points at.
namespace openmfc { namespace detail { namespace cmfctaskspanetaskgroup {
extern void* const g_CMFCTasksPaneTaskGroup_vtbl[6] = {
    (void*)&vslot_GetRuntimeClass_Cmfctaskspanetaskgroup,   // 0 CObject::GetRuntimeClass
    (void*)&vdtor_Cmfctaskspanetaskgroup,                   // 1 CMFCTasksPaneTaskGroup::{dtor}
    (void*)&vslot_Serialize_Cmfctaskspanetaskgroup,         // 2 CObject::Serialize
    (void*)&vslot_AssertValid_Cmfctaskspanetaskgroup,       // 3 CObject::AssertValid
    (void*)&vslot_Dump_Cmfctaskspanetaskgroup,              // 4 CObject::Dump
    (void*)&impl__SetACCData_CMFCTasksPaneTaskGroup__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z, // 5 SetACCData
};
} } }
