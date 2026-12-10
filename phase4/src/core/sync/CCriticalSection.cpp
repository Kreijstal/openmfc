// CCriticalSection — OpenMFC implementation.
// Sources: synccore.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/SynccoreSupport.h"
extern "C" void MS_ABI impl__AfxThrowOleException__YAXJ_Z(LONG);
extern "C" void MS_ABI impl__AfxThrowMemoryException__YAXXZ();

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
    // Retail inline initialization at 0x2380, AtlThrow helper at 0x333c.
    if (!::InitializeCriticalSectionAndSpinCount(&m_sect,0)) {
        const HRESULT result=HRESULT_FROM_WIN32(::GetLastError());
        if (FAILED(result)) {
            if (result==E_OUTOFMEMORY) impl__AfxThrowMemoryException__YAXXZ();
            else impl__AfxThrowOleException__YAXJ_Z(result);
        }
    }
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
