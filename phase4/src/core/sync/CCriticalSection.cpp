// CCriticalSection — OpenMFC implementation.
// Sources: synccore.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/SynccoreSupport.h"

// Symbol: ?GetRuntimeClass@CCriticalSection@@UEBAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI
impl__GetRuntimeClass_CCriticalSection__UEBAPEAUCRuntimeClass__XZ(
    const CCriticalSection* pThis) {
    return &CCriticalSection::classCCriticalSection;
}
// Symbol: ?GetThisClass@CCriticalSection@@SAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI
impl__GetThisClass_CCriticalSection__SAPEAUCRuntimeClass__XZ() {
    return &CCriticalSection::classCCriticalSection;
}
CCriticalSection::CCriticalSection() : CSyncObject(nullptr) {
    OpenMFC_InstallRetailVft_CCriticalSection(this);
    if (!::InitializeCriticalSectionAndSpinCount(&m_sect,0)) impl__AfxThrowResourceException__YAXXZ();
}
CCriticalSection::~CCriticalSection() {
    ::DeleteCriticalSection(&m_sect);
}
BOOL CCriticalSection::Lock() {
    ::EnterCriticalSection(&m_sect);
    return TRUE;
}
BOOL CCriticalSection::Lock(DWORD dwTimeout) {
    // Retail afxmt.inl ignores the timeout after its debug assertion.
    (void)dwTimeout;
    return CCriticalSection::Lock();
}
BOOL CCriticalSection::Unlock() {
    ::LeaveCriticalSection(&m_sect);
    return TRUE;
}
