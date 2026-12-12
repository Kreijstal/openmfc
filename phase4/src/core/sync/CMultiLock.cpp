// CMultiLock — OpenMFC implementation.
// Sources: synccore.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/SynccoreSupport.h"
#include <cstdlib>
extern "C" void* MS_ABI impl___2_YAPEAX_K_Z(size_t);

// Symbol: ??0CMultiLock@@QEAA@QEAPEAVCSyncObject@@KH@Z
extern "C" void* MS_ABI
impl___0CMultiLock__QEAA_QEAPEAVCSyncObject__KH_Z(
    void* pThis, CSyncObject** p0, unsigned long p1, int p2) {
    if (!pThis) {
        return nullptr;
    }
    return new(pThis) CMultiLock(p0, p1, p2);
}
// Retail 0x2349f0 retains the caller's object array; <=8 handles use inline storage.
CMultiLock::CMultiLock(CSyncObject* ppObjects[], DWORD dwCount, BOOL bInitialLock)
    : m_ppObjectArray(ppObjects), m_dwCount(dwCount) {
    if (!ppObjects) AfxThrowInvalidArgException();
    if (dwCount>8) {
        m_pHandleArray=static_cast<HANDLE*>(impl___2_YAPEAX_K_Z(size_t(dwCount)*sizeof(HANDLE)));
        try { m_bLockedArray=static_cast<BOOL*>(impl___2_YAPEAX_K_Z(size_t(dwCount)*sizeof(BOOL))); }
        catch (...) { free(m_pHandleArray); throw; }
    } else { m_pHandleArray=m_hPreallocated; m_bLockedArray=m_bPreallocated; }
    for (DWORD i=0;i<dwCount;++i) {
        if (!ppObjects[i]) AfxThrowInvalidArgException();
        m_pHandleArray[i]=ppObjects[i]->m_hObject;
        m_bLockedArray[i]=FALSE;
    }
    if (bInitialLock) Lock();
}
CMultiLock::~CMultiLock() {
    Unlock();
    if (m_pHandleArray!=m_hPreallocated) { free(m_bLockedArray); free(m_pHandleArray); }
}
DWORD CMultiLock::Lock(DWORD timeout, BOOL all, DWORD wake) {
    // Retail 0x234b20 marks only WAIT_OBJECT_0 results as acquired.
    DWORD result=wake ? ::MsgWaitForMultipleObjectsEx(m_dwCount,m_pHandleArray,timeout,wake,all ? MWMO_WAITALL : MWMO_INPUTAVAILABLE)
                      : ::WaitForMultipleObjects(m_dwCount,m_pHandleArray,all,timeout);
    if (result<m_dwCount) {
        if (all) for (DWORD i=0;i<m_dwCount;++i) m_bLockedArray[i]=TRUE;
        else m_bLockedArray[result]=TRUE;
    }
    return result;
}
BOOL CMultiLock::Unlock() {
    // Retail 0x234bb0 leaves a failed unlock marked as acquired.
    for (DWORD i=0;i<m_dwCount;++i) if (m_bLockedArray[i]) m_bLockedArray[i]=!m_ppObjectArray[i]->Unlock();
    return TRUE;
}
BOOL CMultiLock::Unlock(LONG count,LPLONG previous) {
    BOOL attempted=FALSE;
    for (DWORD i=0;i<m_dwCount;++i) if (m_bLockedArray[i] && m_ppObjectArray[i]) {
        attempted=TRUE; m_bLockedArray[i]=!m_ppObjectArray[i]->Unlock(count,previous);
    }
    return attempted;
}
BOOL CMultiLock::IsLocked(DWORD item) const { return m_bLockedArray[item]; }
