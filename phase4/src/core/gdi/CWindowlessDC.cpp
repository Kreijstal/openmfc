// CWindowlessDC: the exported functions of the class in detail/WindowlessDC.h.

#define OPENMFC_APPCORE_IMPL

#include "detail/WindowlessDC.h"
#include <new>

#ifndef MS_ABI
#define MS_ABI AFXAPI
#endif

using openmfc::detail::WindowlessDC;

// Symbol: ?Detach@CWindowlessDC@@QEAAPEAUHDC__@@XZ
extern "C" HDC MS_ABI impl__Detach_CWindowlessDC__QEAAPEAUHDC____XZ(void* pThis) {
    return static_cast<WindowlessDC*>(pThis)->Detach();
}
// Symbol: ??0CWindowlessDC@@QEAA@PEAUHDC__@@AEAVCPoint@@@Z
extern "C" void* MS_ABI impl___0CWindowlessDC__QEAA_PEAUHDC____AEAVCPoint___Z(
    void* pThis, HDC hDC, CPoint* pPoint) {
    return new (pThis) WindowlessDC(hDC, *pPoint);
}
