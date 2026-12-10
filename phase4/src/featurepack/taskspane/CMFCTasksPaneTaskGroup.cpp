// CMFCTasksPaneTaskGroup — OpenMFC implementation.
// Sources: global_cmfctaskspanetaskgroup.cpp, manual_small_stub_implementations.cpp, mfccore.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/CMFCTasksPaneTaskGroupSupport.h"
#include "detail/RetailControlVftables.h"
#include "detail/ManualSmallStubImplementationsSupport.h"
#include "detail/MfccoreSupport.h"

// Symbol: ?SetACCData@CMFCTasksPaneTaskGroup@@UEAAHPEAVCWnd@@AEAVCAccessibilityData@@@Z
extern "C" int MS_ABI impl__SetACCData_CMFCTasksPaneTaskGroup__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z(
    void* pThis, void* pWindow, void* pData) {
    if (!pThis || !pData) return FALSE;
    auto* self = static_cast<CMFCTasksPaneTaskGroup*>(pThis);
    auto& data = *static_cast<CAccessibilityData*>(pData);
    // Retail 0x1433b0: Clear, populate the strings/role, then convert the cached rectangle.
    data = CAccessibilityData();
    data.m_strAccName = self->m_strName;
    data.m_nAccRole = 20;
    data.m_nAccHit = 1;
    data.m_rectAccLocation = self->m_rect;
    if (pWindow) {
        HWND parent = static_cast<CWnd*>(pWindow)->m_hWnd;
        ::ClientToScreen(parent, reinterpret_cast<POINT*>(&data.m_rectAccLocation.left));
        ::ClientToScreen(parent, reinterpret_cast<POINT*>(&data.m_rectAccLocation.right));
    }
    return TRUE;
}
CMFCTasksPaneTaskGroup::CMFCTasksPaneTaskGroup()
    : m_pPage(nullptr), m_bIsBottom(FALSE), m_bIsSpecial(FALSE), m_bIsCollapsed(FALSE),
      m_rect(0, 0, 0, 0), m_rectGroup(0, 0, 0, 0), m_sizeIcon(0, 0), m_hIcon(nullptr),
      m_clrText(COLORREF(-1)), m_clrTextHot(COLORREF(-1)) {
    InstallControlVft(this, g_retailVft_CMFCTasksPaneTaskGroup);
}
CMFCTasksPaneTaskGroup::~CMFCTasksPaneTaskGroup() {
    InstallControlVft(this, g_retailVft_CMFCTasksPaneTaskGroup);
    while (!m_lstTasks.IsEmpty()) {
        CObject* task = m_lstTasks.RemoveHead();
        if (task) reinterpret_cast<void* (MS_ABI*)(void*, unsigned)>((*reinterpret_cast<void***>(task))[1])(task, 1);
    }
    m_pPage = nullptr;
}
extern "C" void MS_ABI openmfcDestroy_CMFCTasksPaneTaskGroup(void* p) { static_cast<CMFCTasksPaneTaskGroup*>(p)->CMFCTasksPaneTaskGroup::~CMFCTasksPaneTaskGroup(); }
