// CMFCTasksPaneTask — OpenMFC implementation.
// Sources: global_cmfctaskspanetask.cpp, manual_small_stub_implementations.cpp, mfccore.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/CMFCTasksPaneTaskSupport.h"
#include "detail/RetailControlVftables.h"
#include "detail/ManualSmallStubImplementationsSupport.h"
#include "detail/MfccoreSupport.h"

// Symbol: ?SetACCData@CMFCTasksPaneTask@@UEAAHPEAVCWnd@@AEAVCAccessibilityData@@@Z
extern "C" int MS_ABI impl__SetACCData_CMFCTasksPaneTask__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z(
    void* pThis, void* pWindow, void* pData) {
    if (!pThis || !pData) return FALSE;
    auto* self = static_cast<CMFCTasksPaneTask*>(pThis);
    auto& data = *static_cast<CAccessibilityData*>(pData);
    // Retail 0x143460: Clear, populate the strings/role, then convert the cached rectangle.
    data = CAccessibilityData();
    data.m_strAccName = self->m_strName;
    data.m_nAccRole = 30;
    data.m_nAccHit = 1;
    data.m_strAccValue = self->m_strName;
    data.m_bAccState = self->m_bEnabled ? 0x100000 : 0x100001;
    data.m_strAccDefAction = L"Press";
    data.m_rectAccLocation = self->m_rect;
    if (pWindow) {
        HWND parent = static_cast<CWnd*>(pWindow)->m_hWnd;
        ::ClientToScreen(parent, reinterpret_cast<POINT*>(&data.m_rectAccLocation.left));
        ::ClientToScreen(parent, reinterpret_cast<POINT*>(&data.m_rectAccLocation.right));
    }
    return TRUE;
}
CMFCTasksPaneTask::CMFCTasksPaneTask(UINT id, const wchar_t* label, int icon, BOOL separator)
    : m_pGroup(nullptr), m_strName(label ? label : L""), m_rect(0, 0, 0, 0),
      m_nIcon(icon), m_nWindowHeight(0), m_uiCommandID(id), m_dwUserData(0),
      m_hwndTask(nullptr), m_bAutoDestroyWindow(FALSE), m_bVisible(TRUE), m_bEnabled(TRUE),
      m_bIsSeparator(separator), m_bIsBold(FALSE), m_clrText(COLORREF(-1)), m_clrTextHot(COLORREF(-1)) {
    InstallControlVft(this, g_retailVft_CMFCTasksPaneTask);
}
extern "C" CWnd* MS_ABI impl__FromHandlePermanent_CWnd__SAPEAV1_PEAUHWND_____Z(HWND);
CMFCTasksPaneTask::~CMFCTasksPaneTask() {
    InstallControlVft(this, g_retailVft_CMFCTasksPaneTask);
    if (m_hwndTask && m_bAutoDestroyWindow) {
        CWnd* window = impl__FromHandlePermanent_CWnd__SAPEAV1_PEAUHWND_____Z(m_hwndTask);
        if (window) {
            using Destroy = BOOL (MS_ABI*)(void*);
            using Delete = void* (MS_ABI*)(void*, unsigned);
            reinterpret_cast<Destroy>((*reinterpret_cast<void***>(window))[26])(window);
            reinterpret_cast<Delete>((*reinterpret_cast<void***>(window))[1])(window, 1);
        } else ::DestroyWindow(m_hwndTask);
    }
    m_pGroup = nullptr;
}
extern "C" void MS_ABI openmfcDestroy_CMFCTasksPaneTask(void* p) { static_cast<CMFCTasksPaneTask*>(p)->CMFCTasksPaneTask::~CMFCTasksPaneTask(); }
