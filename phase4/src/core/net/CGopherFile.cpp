// CGopherFile — OpenMFC implementation.
// Sources: global_ctor_quickwins.cpp, inetcore.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/InetcoreSupport.h"
extern "C" void MS_ABI impl__AfxThrowNotSupportedException__YAXXZ();

// Hand-written ABI thunks for header-defined classes whose exports need
// implementations. Implemented constructor thunks placement-new into
// caller-provided storage to establish the OpenMFC-declared layout; constructors
// whose retail layout is not modeled remain documented stubs. The exact
// `// Symbol:` markers let the build exclude matching weak/typed stubs.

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















// Symbol: ??0CGopherFile@@IEAA@PEAXAEAVCGopherLocator@@PEAVCGopherConnection@@@Z
extern "C" void* MS_ABI impl___0CGopherFile__IEAA_PEAXAEAVCGopherLocator__PEAVCGopherConnection___Z(
    void* pThis,void* file,CGopherLocator* locator,CGopherConnection* connection) {
    return new(pThis) CGopherFile(file,*locator,connection);
}
// Retail 0x22b370 rejects writes on gopher files.
// Symbol: ?Write@CGopherFile@@UEAAXPEBXI@Z
extern "C" void MS_ABI impl__Write_CGopherFile__UEAAXPEBXI_Z(CGopherFile* pThis,const void* buffer,unsigned int count) {
    (void)pThis;(void)buffer;(void)count;impl__AfxThrowNotSupportedException__YAXXZ();
}
// Symbol: ?WriteString@CGopherFile@@UEAAXPEB_W@Z
extern "C" void MS_ABI impl__WriteString_CGopherFile__UEAAXPEB_W_Z(CGopherFile* pThis,const wchar_t* text) {
    (void)pThis;(void)text;impl__AfxThrowNotSupportedException__YAXXZ();
}
// Retail 0x230e10 copies the embedded locator and uses an empty filename.
CGopherFile::CGopherFile(HINTERNET file,CGopherLocator& locator,CGopherConnection* connection)
    : CInternetFile(file,L"",connection,TRUE),m_Locator(locator) { OpenMFC_InstallRetailVft_CGopherFile(this); }
CGopherFile::CGopherFile(HINTERNET file,HINTERNET session,const wchar_t* locator,DWORD length,DWORD_PTR context)
    : CInternetFile(file,session,L"",L"",context,TRUE),m_Locator(locator,length) { OpenMFC_InstallRetailVft_CGopherFile(this); }
CGopherFile::~CGopherFile() {}

// Symbol: ??0CGopherFile@@IEAA@PEAX0PEB_WK_K@Z
extern "C" void* MS_ABI impl___0CGopherFile__IEAA_PEAX0PEB_WK_K_Z(
    void* pThis, void* hFile, void* hSession, const wchar_t* pstrLocator,
    unsigned long dwLocLen, unsigned __int64 dwContext) {
    return new(pThis) CGopherFile(hFile,hSession,pstrLocator,dwLocLen,dwContext);
}

