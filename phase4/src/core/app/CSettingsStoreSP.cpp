// CSettingsStoreSP — OpenMFC implementation.
// Creates the settings store object that the program or the library chose.

#define OPENMFC_APPCORE_IMPL
#include "detail/SettingsStore.h"

#ifdef __GNUC__
  #define MS_ABI __attribute__((ms_abi))
#else
  #define MS_ABI
#endif

extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CSettingsStore__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* impl__m_pRTIDefault_CSettingsStoreSP__1PEAUCRuntimeClass__EA;

namespace {
// The class is defined in the public header, so programs construct and destroy it.
struct SettingsStoreHolder {
    CSettingsStore* m_pRegistry;
    DWORD_PTR m_dwUserData;
};
}

// Symbol: ?SetRuntimeClass@CSettingsStoreSP@@SAHPEAUCRuntimeClass@@@Z
extern "C" int MS_ABI impl__SetRuntimeClass_CSettingsStoreSP__SAHPEAUCRuntimeClass___Z(
    CRuntimeClass* pRTI) {
    CRuntimeClass* pDefault = impl__GetThisClass_CSettingsStore__SAPEAUCRuntimeClass__XZ();
    if (pRTI != nullptr && !pRTI->IsDerivedFrom(pDefault))
        return 0;

    impl__m_pRTIDefault_CSettingsStoreSP__1PEAUCRuntimeClass__EA =
        pRTI != nullptr ? pRTI : pDefault;
    return 1;
}
// Symbol: ?Create@CSettingsStoreSP@@QEAAAEAVCSettingsStore@@HH@Z
extern "C" void* MS_ABI impl__Create_CSettingsStoreSP__QEAAAEAVCSettingsStore__HH_Z(
    void* pThis, int bAdmin, int bReadOnly) {
    if (!pThis) AfxThrowInvalidArgException();
    auto& holder = *static_cast<SettingsStoreHolder*>(pThis);
    // A second call returns the first store, whatever it asks for.
    if (holder.m_pRegistry) return holder.m_pRegistry;

    const CRuntimeClass* type = impl__m_pRTIDefault_CSettingsStoreSP__1PEAUCRuntimeClass__EA;
    CObject* object = type ? type->CreateObject() : nullptr;
    auto* store = object ? static_cast<CSettingsStore*>(object) : new CSettingsStore;
    store->m_bAdmin = bAdmin;
    store->m_bReadOnly = bReadOnly;
    store->m_dwUserData = holder.m_dwUserData;
    holder.m_pRegistry = store;
    return store;
}
