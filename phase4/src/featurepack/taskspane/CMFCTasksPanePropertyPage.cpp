// CMFCTasksPanePropertyPage — OpenMFC implementation.
// Sources: global_cmfctaskspanepropertypage.cpp, manual_small_stub_implementations.cpp

#include "detail/CMFCTasksPanePropertyPageSupport.h"
#include "detail/ManualSmallStubImplementationsSupport.h"

// Symbol: ?SetACCData@CMFCTasksPanePropertyPage@@UEAAHPEAVCWnd@@AEAVCAccessibilityData@@@Z
extern "C" int MS_ABI impl__SetACCData_CMFCTasksPanePropertyPage__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z(
    void* pThis, void* pWindow, void* pData) {
    if (pThis == nullptr || pData == nullptr) {
        return 0;
    }

    auto* self = static_cast<CMFCTasksPanePropertyPage*>(pThis);
    auto& data = *static_cast<CAccessibilityData*>(pData);
    // Retail 0x143310 clears all accessibility data; the parent is unused.
    (void)pWindow;
    data = CAccessibilityData();
    data.m_strAccName = self->m_strName;
    data.m_nAccRole = 0x25;
    data.m_bAccState = 0x100;
    data.m_nAccHit = 1;

    return 1;
}

namespace {
void PageEmpty() {}
void* PageDelete(void* p, unsigned flags) {
    static_cast<CMFCTasksPanePropertyPage*>(p)->CMFCTasksPanePropertyPage::~CMFCTasksPanePropertyPage();
    if (flags & 1) ::operator delete(p);
    return p;
}
extern "C" CRuntimeClass* MS_ABI impl__GetRuntimeClass_CObject__UEBAPEAUCRuntimeClass__XZ(const void*);
void* const pageVft[] = {reinterpret_cast<void*>(&impl__GetRuntimeClass_CObject__UEBAPEAUCRuntimeClass__XZ),
    reinterpret_cast<void*>(&PageDelete), reinterpret_cast<void*>(&PageEmpty), reinterpret_cast<void*>(&PageEmpty),
    reinterpret_cast<void*>(&PageEmpty), reinterpret_cast<void*>(&impl__SetACCData_CMFCTasksPanePropertyPage__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z)};
}
CMFCTasksPanePropertyPage::CMFCTasksPanePropertyPage(const wchar_t* name, CMFCTasksPane* pane)
    : m_strName(name), m_pTaskPane(pane) { *reinterpret_cast<void* const**>(this) = pageVft; }
CMFCTasksPanePropertyPage::~CMFCTasksPanePropertyPage() { *reinterpret_cast<void* const**>(this) = pageVft; m_pTaskPane = nullptr; }
BOOL CMFCTasksPanePropertyPage::SetACCData(CWnd* parent, CAccessibilityData& data) {
    return impl__SetACCData_CMFCTasksPanePropertyPage__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z(this, parent, &data);
}
