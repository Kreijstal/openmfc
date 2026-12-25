// CPen — OpenMFC implementation.
// Sources: gdicore.cpp, global_ctor_quickwins.cpp, manual_small_stub_implementations.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/GdicoreSupport.h"
#include "detail/ManualSmallStubImplementationsSupport.h"

// Hand-written real implementations for header-defined classes that were one
// export short of complete. Constructors placement-new into the caller-provided
// storage so the openmfc C++ constructor establishes the validated member
// layout. Kept in a global_*.cpp file so the build's AUTO_EXCLUDES pass (scan of
// `// Symbol:` comments) removes the weak/typed stubs for these ordinals
// automatically.

#include "openmfc/afxwin.h"
#include "openmfc/afxinet.h"
#include "openmfc/afxdisp.h"
#include "openmfc/afxole.h"

#include <cstdio>
#include <new>
#include <cstdlib>
#include <cstring>

#ifdef __GNUC__
  #define MS_ABI __attribute__((ms_abi))
#else
  #define MS_ABI
#endif

// Runtime-class descriptors used by COleException::Process, defined alongside
// the exception RTTI tables (ole_oleexception_rtti.cpp,
// global_simple_exceptions_rtti.cpp).
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_COleException__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMemoryException__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CNotSupportedException__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CInvalidArgException__SAPEAUCRuntimeClass__XZ();

extern "C" void MS_ABI impl__CommonInit_CFile__IEAAXPEB_WIPEAVCAtlTransactionManager_ATL___Z(
    void* pThis, const wchar_t* lpszFileName, unsigned int nOpenFlags, void* pTM);
extern "C" void MS_ABI impl__CommonBaseInit_CStdioFile__IEAAXPEAU_iobuf__PEAVCAtlTransactionManager_ATL___Z(
    void* pThis, FILE* pStream, void* pTM);
extern "C" void MS_ABI impl__CommonInit_CStdioFile__IEAAXPEB_WIPEAVCAtlTransactionManager_ATL___Z(
    void* pThis, const wchar_t* lpszFileName, unsigned int nOpenFlags, void* pTM);















// CPen constructor with parameters
// Symbol: ??0CPen@@QEAA@HHK@Z
extern "C" CPen* MS_ABI impl___0CPen__QEAA_HHK_Z(CPen* pThis, int nPenStyle, int nWidth, unsigned long crColor) {
    if (!pThis) return nullptr;
    CPen* pen = new (pThis) CPen();
    if (!pen->Attach(::CreatePen(nPenStyle, nWidth, crColor))) AfxThrowResourceException();
    return pen;
}
// CPen::CPen(int nPenStyle, int nWidth, const LOGBRUSH*, int nStyleCount,
//            const DWORD* lpStyle) — the geometric/cosmetic ExtCreatePen form.
// Symbol: ??0CPen@@QEAA@HHPEBUtagLOGBRUSH@@HPEBK@Z
extern "C" CPen* MS_ABI impl___0CPen__QEAA_HHPEBUtagLOGBRUSH__HPEBK_Z(
    CPen* pThis, int nPenStyle, int nWidth, const LOGBRUSH* pLogBrush,
    int nStyleCount, const DWORD* lpStyle)
{
    if (!pThis) return nullptr;
    CPen* pen = new (pThis) CPen();
    if (!pen->Attach(::ExtCreatePen(static_cast<DWORD>(nPenStyle), static_cast<DWORD>(nWidth), pLogBrush,
                                    static_cast<DWORD>(nStyleCount), lpStyle)))
        AfxThrowResourceException();
    return pen;
}
// Symbol: ?GetRuntimeClass@CPen@@UEBAPEAUCRuntimeClass@@XZ
extern "C" void* MS_ABI impl__GetRuntimeClass_CPen__UEBAPEAUCRuntimeClass__XZ(
    void* pThis) {
    (void)pThis;
    return &CPen::classCPen;
}
// Symbol: ?GetThisClass@CPen@@SAPEAUCRuntimeClass@@XZ
extern "C" void* MS_ABI impl__GetThisClass_CPen__SAPEAUCRuntimeClass__XZ() {
    return &CPen::classCPen;
}
