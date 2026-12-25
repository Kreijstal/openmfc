// CFixedAlloc — an allocator for blocks of one size that several threads can use.
#define OPENMFC_APPCORE_IMPL
#include "detail/CFixedAllocSupport.h"
#include "openmfc/afxwin.h"

namespace {
class Lock {
public:
    explicit Lock(CFixedAllocSynchronizedState& allocator) : section_(allocator.m_lock) { ::EnterCriticalSection(&section_); }
    ~Lock() { ::LeaveCriticalSection(&section_); }
    Lock(const Lock&) = delete;
    Lock& operator=(const Lock&) = delete;

private:
    CRITICAL_SECTION& section_;
};
}

// Symbol: ??0CFixedAlloc@@QEAA@II@Z
extern "C" CFixedAllocSynchronizedState* MS_ABI impl___0CFixedAlloc__QEAA_II_Z(CFixedAllocSynchronizedState* self,unsigned int size,unsigned int count) {
    fa_construct(self, size, count);
    ::InitializeCriticalSection(&self->m_lock);
    return self;
}
// Symbol: ??1CFixedAlloc@@QEAA@XZ
extern "C" void MS_ABI impl___1CFixedAlloc__QEAA_XZ(CFixedAllocSynchronizedState* self) {
    fa_free_all(self);
    ::DeleteCriticalSection(&self->m_lock);
}
// Symbol: ?Alloc@CFixedAlloc@@QEAAPEAXXZ
extern "C" void* MS_ABI impl__Alloc_CFixedAlloc__QEAAPEAXXZ(CFixedAllocSynchronizedState* self) {
    const Lock lock(*self);
    return fa_alloc(self);
}
// Symbol: ?Free@CFixedAlloc@@QEAAXPEAX@Z
extern "C" void MS_ABI impl__Free_CFixedAlloc__QEAAXPEAX_Z(CFixedAllocSynchronizedState* self,void* memory) {
    if (!memory) return;
    const Lock lock(*self);
    fa_free(self, memory);
}
// Symbol: ?FreeAll@CFixedAlloc@@QEAAXXZ
extern "C" void MS_ABI impl__FreeAll_CFixedAlloc__QEAAXXZ(CFixedAllocSynchronizedState* self) {
    const Lock lock(*self);
    fa_free_all(self);
}
