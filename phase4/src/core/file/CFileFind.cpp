// CFileFind — OpenMFC implementation.
// Sources: global_ctor_quickwins.cpp, inet_cfilefind_times.cpp, inetcore.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/CFileFindSupport.h"
#include "detail/InetcoreSupport.h"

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















// Symbol: ??0CFileFind@@QEAA@PEAVCAtlTransactionManager@ATL@@@Z
extern "C" void* MS_ABI impl___0CFileFind__QEAA_PEAVCAtlTransactionManager_ATL___Z(void* pThis, void* pTM)
{
    auto* p=new (pThis) CFileFind();
    p->m_pTM=static_cast<ATL::CAtlTransactionManager*>(pTM);
    return p;
}
// ?GetCreationTime@CFileFind@@UEBAHAEAVCTime@ATL@@@Z
// int GetCreationTime(ATL::CTime& refTime) const
// Symbol: ?GetCreationTime@CFileFind@@UEBAHAEAVCTime@ATL@@@Z
extern "C" int MS_ABI impl__GetCreationTime_CFileFind__UEBAHAEAVCTime_ATL___Z(
    const void* pThis, long long* pRefTime)
{
    if (!pThis || !static_cast<const CFileFind*>(pThis)->m_pFoundInfo) return 0;
    return GetTime(pThis, static_cast<const CFileFind*>(pThis)->FoundData().ftCreationTime, pRefTime);
}
// ?GetLastAccessTime@CFileFind@@UEBAHAEAVCTime@ATL@@@Z
// int GetLastAccessTime(ATL::CTime& refTime) const
// Symbol: ?GetLastAccessTime@CFileFind@@UEBAHAEAVCTime@ATL@@@Z
extern "C" int MS_ABI impl__GetLastAccessTime_CFileFind__UEBAHAEAVCTime_ATL___Z(
    const void* pThis, long long* pRefTime)
{
    if (!pThis || !static_cast<const CFileFind*>(pThis)->m_pFoundInfo) return 0;
    return GetTime(pThis, static_cast<const CFileFind*>(pThis)->FoundData().ftLastAccessTime, pRefTime);
}
// ?GetLastWriteTime@CFileFind@@UEBAHAEAVCTime@ATL@@@Z
// int GetLastWriteTime(ATL::CTime& refTime) const
// Symbol: ?GetLastWriteTime@CFileFind@@UEBAHAEAVCTime@ATL@@@Z
extern "C" int MS_ABI impl__GetLastWriteTime_CFileFind__UEBAHAEAVCTime_ATL___Z(
    const void* pThis, long long* pRefTime)
{
    if (!pThis || !static_cast<const CFileFind*>(pThis)->m_pFoundInfo) return 0;
    return GetTime(pThis, static_cast<const CFileFind*>(pThis)->FoundData().ftLastWriteTime, pRefTime);
}
// Symbol: ?CloseContext@CFileFind@@MEAAXXZ
extern "C" void MS_ABI impl__CloseContext_CFileFind__MEAAXXZ(CFileFind* pThis) {
    if (pThis) pThis->CFileFind::CloseContext();
}
// Symbol: ?FindNextFileW@CFileFind@@UEAAHXZ
extern "C" int MS_ABI impl__FindNextFileW_CFileFind__UEAAHXZ(CFileFind* pThis) {
    return pThis ? pThis->CFileFind::FindNextFile() : FALSE;
}
// Symbol: ?GetFileName@CFileFind@@UEBA?AV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@XZ
extern "C" CString* MS_ABI impl__GetFileName_CFileFind__UEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ(
    const CFileFind* pThis, CString* pRet) {
    openmfcConstructString(pRet, pThis ? pThis->CFileFind::GetFileName() : CString());
    return pRet;
}
// Symbol: ?GetFilePath@CFileFind@@UEBA?AV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@XZ
extern "C" CString* MS_ABI impl__GetFilePath_CFileFind__UEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ(
    const CFileFind* pThis, CString* pRet) {
    openmfcConstructString(pRet, pThis ? pThis->CFileFind::GetFilePath() : CString());
    return pRet;
}
// Symbol: ?GetFileTitle@CFileFind@@UEBA?AV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@XZ
extern "C" CString* MS_ABI impl__GetFileTitle_CFileFind__UEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ(
    const CFileFind* pThis, CString* pRet) {
    openmfcConstructString(pRet, pThis ? pThis->CFileFind::GetFileTitle() : CString());
    return pRet;
}
// Symbol: ?GetFileURL@CFileFind@@UEBA?AV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@XZ
extern "C" CString* MS_ABI impl__GetFileURL_CFileFind__UEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ(
    const CFileFind* pThis, CString* pRet) {
    openmfcConstructString(pRet, pThis ? pThis->CFileFind::GetFileURL() : CString());
    return pRet;
}
// Symbol: ?GetRoot@CFileFind@@UEBA?AV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@XZ
extern "C" CString* MS_ABI impl__GetRoot_CFileFind__UEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ(
    const CFileFind* pThis, CString* pRet) {
    openmfcConstructString(pRet, pThis ? pThis->CFileFind::GetRoot() : CString());
    return pRet;
}
// Symbol: ?GetRuntimeClass@CFileFind@@UEBAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetRuntimeClass_CFileFind__UEBAPEAUCRuntimeClass__XZ(const CFileFind* pThis) {
    return pThis ? pThis->CFileFind::GetRuntimeClass() : CFileFind::GetThisClass();
}
// Symbol: ?GetThisClass@CFileFind@@SAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CFileFind__SAPEAUCRuntimeClass__XZ() {
    return CFileFind::GetThisClass();
}
// Retail 0x2291b0: two lazy find-data pointers, null context/TM, backslash separator.
CFileFind::CFileFind() : m_pFoundInfo(nullptr),m_pNextInfo(nullptr),m_hContext(nullptr),
    m_chDirSeparator(L'\\'),m_pTM(nullptr) { OpenMFC_InstallRetailVft_CFileFind(this); }
CFileFind::~CFileFind() { OpenMFC_InstallRetailVft_CFileFind(this); CFileFind::Close(); }
int CFileFind::FindFile(const wchar_t* name,DWORD unused) {
    (void)unused;
    CFileFind::Close();
    if (!name) name=L"*.*";
    if (wcslen(name)>=MAX_PATH) { ::SetLastError(ERROR_BAD_ARGUMENTS); return FALSE; }
    m_pNextInfo=impl___2_YAPEAX_K_Z(sizeof(WIN32_FIND_DATAW));
    // Retail 0x229340 uses the transaction manager when it owns a transaction.
    if (m_pTM) {
        struct TransactionPrefix { HANDLE transaction; BOOL fallback; };
        auto* tm=reinterpret_cast<TransactionPrefix*>(m_pTM);
        if (tm->transaction) m_hContext=::FindFirstFileTransactedW(name,FindExInfoStandard,m_pNextInfo,FindExSearchNameMatch,nullptr,0,tm->transaction);
        else if (!tm->fallback) m_hContext=INVALID_HANDLE_VALUE;
        else m_hContext=::FindFirstFileW(name,static_cast<WIN32_FIND_DATAW*>(m_pNextInfo));
    } else m_hContext=::FindFirstFileW(name,static_cast<WIN32_FIND_DATAW*>(m_pNextInfo));
    if (m_hContext==INVALID_HANDLE_VALUE) { DWORD error=::GetLastError(); Close(); ::SetLastError(error); return FALSE; }
    wchar_t full[MAX_PATH],drive[3],dir[256];
    if (!::_wfullpath(full,name,MAX_PATH)) { m_strRoot.Empty(); Close(); ::SetLastError(ERROR_INVALID_NAME); return FALSE; }
    if (::_wsplitpath_s(full,drive,3,dir,256,nullptr,0,nullptr,0)) AfxThrowInvalidArgException();
    if (::_wmakepath_s(full,MAX_PATH,drive,dir,nullptr,nullptr)) AfxThrowInvalidArgException();
    m_strRoot=full;
    return TRUE;
}
int CFileFind::FindNextFile() {
    // Retail 0x2298f0 swaps current/lookahead before fetching; last item is valid on FALSE.
    if (!m_hContext) return FALSE;
    if (!m_pFoundInfo) m_pFoundInfo=impl___2_YAPEAX_K_Z(sizeof(WIN32_FIND_DATAW));
    void* temp=m_pFoundInfo; m_pFoundInfo=m_pNextInfo; m_pNextInfo=temp;
    int result=::FindNextFileW(m_hContext,static_cast<WIN32_FIND_DATAW*>(m_pNextInfo));
    g_lastFileName=FoundData().cFileName;
    return result;
}
void CFileFind::CloseContext() { ::FindClose(m_hContext); }
void CFileFind::Close() {
    // Retail 0x2292c0 frees both buffers before dispatching CloseContext (+0xa0).
    free(m_pFoundInfo);m_pFoundInfo=nullptr;
    free(m_pNextInfo);m_pNextInfo=nullptr;
    if (m_hContext) {
        if (m_hContext!=INVALID_HANDLE_VALUE) OpenMFC_RetailCoreCall<void>(this,20);
        m_hContext=nullptr;
    }
}
int CFileFind::IsDirectory() const { return MatchesMask(FILE_ATTRIBUTE_DIRECTORY); }
int CFileFind::IsDots() const { return m_pFoundInfo && IsDirectory() && (!wcscmp(FoundData().cFileName,L".") || !wcscmp(FoundData().cFileName,L"..")); }
int CFileFind::IsArchived() const { return MatchesMask(FILE_ATTRIBUTE_ARCHIVE); }
int CFileFind::IsCompressed() const { return MatchesMask(FILE_ATTRIBUTE_COMPRESSED); }
int CFileFind::IsHidden() const { return MatchesMask(FILE_ATTRIBUTE_HIDDEN); }
int CFileFind::IsNormal() const { return MatchesMask(FILE_ATTRIBUTE_NORMAL); }
int CFileFind::IsReadOnly() const { return MatchesMask(FILE_ATTRIBUTE_READONLY); }
int CFileFind::IsSystem() const { return MatchesMask(FILE_ATTRIBUTE_SYSTEM); }
int CFileFind::IsTemporary() const { return MatchesMask(FILE_ATTRIBUTE_TEMPORARY); }
int CFileFind::MatchesMask(DWORD mask) const { return m_pFoundInfo && (FoundData().dwFileAttributes&mask)!=0; }
ULONGLONG CFileFind::GetLength() const { return m_pFoundInfo ? (ULONGLONG(FoundData().nFileSizeHigh)<<32)|FoundData().nFileSizeLow : 0; }
CString CFileFind::GetFileName() const { return m_pFoundInfo ? CString(FoundData().cFileName) : CString(); }
CString CFileFind::GetFilePath() const { CString path=m_strRoot; if (path.IsEmpty()) AfxThrowInvalidArgException(); if (path[path.GetLength()-1]!=L'\\' && path[path.GetLength()-1]!=L'/') path+=m_chDirSeparator; return path+GetFileName(); }
CString CFileFind::GetFileTitle() const { CString name=GetFileName(); int pos=name.ReverseFind(L'.'); return pos<0 ? name : name.Left(pos); }
CString CFileFind::GetFileURL() const { return L"file://"+GetFilePath(); }
CString CFileFind::GetRoot() const { return m_strRoot; }
int CFileFind::GetLastWriteTime(FILETIME* time) const { if (!m_pFoundInfo || !time) return FALSE; *time=FoundData().ftLastWriteTime; return TRUE; }
int CFileFind::GetLastAccessTime(FILETIME* time) const { if (!m_pFoundInfo || !time) return FALSE; *time=FoundData().ftLastAccessTime; return TRUE; }
int CFileFind::GetCreationTime(FILETIME* time) const { if (!m_pFoundInfo || !time) return FALSE; *time=FoundData().ftCreationTime; return TRUE; }
int CFileFind::GetLastWriteTime(long long& time) const { FILETIME ft; return GetLastWriteTime(&ft) ? GetTime(this,ft,&time) : FALSE; }
int CFileFind::GetLastAccessTime(long long& time) const { FILETIME ft; return GetLastAccessTime(&ft) ? GetTime(this,ft,&time) : FALSE; }
int CFileFind::GetCreationTime(long long& time) const { FILETIME ft; return GetCreationTime(&ft) ? GetTime(this,ft,&time) : FALSE; }
int CFileFind::GetFileName(CString& name) { name=g_lastFileName; return !name.IsEmpty(); }
