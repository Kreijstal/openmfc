#pragma once
#include "detail/RetailControlDispatch.h"
extern "C" void* MS_ABI impl___0CMemDC__QEAA_AEAVCDC__PEAVCWnd___Z(void*, void*, void*);
extern "C" void MS_ABI impl___1CMemDC__UEAA_XZ(void*);
// Retail CMemDC: original DC +8, buffering flag +0x10, memory CDC +0x20.
class RetailControlPaintBuffer {
    alignas(void*) unsigned char storage[0x68];
public:
    RetailControlPaintBuffer(CDC* dc, CWnd* owner) { impl___0CMemDC__QEAA_AEAVCDC__PEAVCWnd___Z(storage, dc, owner); }
    ~RetailControlPaintBuffer() { impl___1CMemDC__UEAA_XZ(storage); }
    CDC* GetDC() { return *reinterpret_cast<BOOL*>(storage + 0x10) ? reinterpret_cast<CDC*>(storage + 0x20) : *reinterpret_cast<CDC**>(storage + 8); }
};
