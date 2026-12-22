// CMFCTasksPaneTask — OpenMFC implementation.
// Sources: global_cmfctaskspanetask.cpp, manual_small_stub_implementations.cpp, mfccore.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/CMFCTasksPaneTaskSupport.h"
#include "detail/ManualSmallStubImplementationsSupport.h"
#include "detail/MfccoreSupport.h"

#include <oleacc.h>

// Symbol: ?SetACCData@CMFCTasksPaneTask@@UEAAHPEAVCWnd@@AEAVCAccessibilityData@@@Z
extern "C" int MS_ABI impl__SetACCData_CMFCTasksPaneTask__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z(
    void* pThis, void* pWindow, void* pData) {
    if (!pThis || !pData) return FALSE;
    auto* self = static_cast<S_Cmfctaskspanetask*>(pThis);
    auto& data = *static_cast<CAccessibilityData*>(pData);
    data = CAccessibilityData();
    if (self->m_strName) data.m_strAccName = static_cast<LPCWSTR>(self->m_strName);
    data.m_strAccValue = data.m_strAccName;
    data.m_strAccDefAction = L"Press";
    data.m_nAccRole = ROLE_SYSTEM_LINK;
    data.m_bAccState = STATE_SYSTEM_FOCUSABLE | (self->m_bEnabled ? 0 : STATE_SYSTEM_UNAVAILABLE);
    data.m_nAccHit = 1;
    RECT rect = self->m_rect;
    if (pWindow) {
        auto* window = static_cast<CWnd*>(pWindow);
        ::MapWindowPoints(window->m_hWnd, nullptr, reinterpret_cast<POINT*>(&rect), 2);
    }
    data.m_rectAccLocation = CRect(rect);
    return TRUE;
}
CMFCTasksPaneTask::CMFCTasksPaneTask(UINT nID, const wchar_t* lpszLabel, int nIcon, BOOL bIsSeparator) {
    memset(_taskspanetask_padding, 0, sizeof(_taskspanetask_padding));
    auto& state = EnsureTasksPaneTaskState(this);
    state.id = nID;
    state.label = lpszLabel ? lpszLabel : L"";
    state.icon = nIcon;
    state.isSeparator = bIsSeparator ? TRUE : FALSE;
}
CMFCTasksPaneTask::~CMFCTasksPaneTask() { g_tasksPaneTaskStates.erase(this); }
