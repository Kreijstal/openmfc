// CMFCOutlookBarPaneAdapter — OpenMFC implementation.

#include "detail/ManualSmallStubImplementationsSupport.h"
#include "detail/ClassTables.h"

extern "C" void* MS_ABI impl___0CDockablePaneAdapter__QEAA_XZ(void* pThis);
extern "C" void MS_ABI impl___1CDockablePaneAdapter__UEAA_XZ(void* pThis);
extern "C" void MS_ABI impl__OnNcDestroy_CPane__IEAAXXZ(CPane* pThis);

// Symbol: ??0CMFCOutlookBarPaneAdapter@@QEAA@XZ
extern "C" void* MS_ABI impl___0CMFCOutlookBarPaneAdapter__QEAA_XZ(void* pThis) {
    const openmfc::detail::tables::InstallOnReturn installTable(pThis, openmfc::detail::tables::of::CMFCOutlookBarPaneAdapter);
    return pThis ? impl___0CDockablePaneAdapter__QEAA_XZ(pThis) : nullptr;
}
// Symbol: ??1CMFCOutlookBarPaneAdapter@@UEAA@XZ
extern "C" void MS_ABI impl___1CMFCOutlookBarPaneAdapter__UEAA_XZ(void* pThis) {
    if (pThis) impl___1CDockablePaneAdapter__UEAA_XZ(pThis);
}
// Symbol: ?CreateObject@CMFCOutlookBarPaneAdapter@@SAPEAVCObject@@XZ
extern "C" void* MS_ABI impl__CreateObject_CMFCOutlookBarPaneAdapter__SAPEAVCObject__XZ() {
    constexpr std::size_t kSize = 1280;   // as in the runtime class
    return impl___0CMFCOutlookBarPaneAdapter__QEAA_XZ(::operator new(kSize));
}
// Symbol: ?OnNcDestroy@CMFCOutlookBarPaneAdapter@@IEAAXXZ
extern "C" void MS_ABI impl__OnNcDestroy_CMFCOutlookBarPaneAdapter__IEAAXXZ(void* pThis) {
    auto* pane = static_cast<CPane*>(pThis);
    if (!pane) return;
    // The tab control creates the adapters, nobody else deletes them.
    impl__OnNcDestroy_CPane__IEAAXXZ(pane);
    delete static_cast<CObject*>(pane);
}
