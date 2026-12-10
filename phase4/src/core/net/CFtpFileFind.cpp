// CFtpFileFind — OpenMFC implementation.
// Sources: global_ctordtor_param.cpp, inetcore.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/InetcoreSupport.h"

// Real parameterized-constructor export thunks for header-defined, publicly
// constructible MFC classes. Each viewed-as MS_ABI thunk placement-constructs
// the object with the real ctor body (defined in filecore/olecore/dlgcommon/
// inetcore or inline in headers) -- NOT a stub. Completes classes that were one
// export short of full coverage.
#include "openmfc/afx.h"
#include "openmfc/afxwin.h"
#include "openmfc/afxmfc.h"
#include "openmfc/afxole.h"
#include "openmfc/afxdisp.h"
#include "openmfc/afxdb.h"
#include "openmfc/afxinet.h"
#include <new>
#ifdef __GNUC__
  #define MS_ABI __attribute__((ms_abi))
#else
  #define MS_ABI
#endif


















// Symbol: ??0CFtpFileFind@@QEAA@PEAVCFtpConnection@@_K@Z
extern "C" void* MS_ABI impl___0CFtpFileFind__QEAA_PEAVCFtpConnection___K_Z(
        void* p, CFtpConnection* pConn, unsigned long long dwContext) {
    return new (p) CFtpFileFind(pConn, dwContext);
}
// Symbol: ?CloseContext@CFtpFileFind@@MEAAXXZ
extern "C" void MS_ABI impl__CloseContext_CFtpFileFind__MEAAXXZ(CFtpFileFind* pThis) {
    if (pThis) pThis->CFtpFileFind::CloseContext();
}
// Symbol: ?FindNextFileW@CFtpFileFind@@UEAAHXZ
extern "C" int MS_ABI impl__FindNextFileW_CFtpFileFind__UEAAHXZ(CFtpFileFind* pThis) {
    return pThis ? pThis->CFtpFileFind::FindNextFile() : FALSE;
}
// Symbol: ?GetFileURL@CFtpFileFind@@UEBA?AV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@XZ
extern "C" CString* MS_ABI impl__GetFileURL_CFtpFileFind__UEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ(
    const CFtpFileFind* pThis, CString* pRet) {
    openmfcConstructString(pRet, pThis ? pThis->CFtpFileFind::GetFileURL() : CString());
    return pRet;
}
// Symbol: ?GetRuntimeClass@CFtpFileFind@@UEBAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetRuntimeClass_CFtpFileFind__UEBAPEAUCRuntimeClass__XZ(const CFtpFileFind* pThis) {
    return pThis ? pThis->CFtpFileFind::GetRuntimeClass() : CFtpFileFind::GetThisClass();
}
// Symbol: ?GetThisClass@CFtpFileFind@@SAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CFtpFileFind__SAPEAUCRuntimeClass__XZ() {
    return CFtpFileFind::GetThisClass();
}
// Retail 0x230f90 inherits the connection context for the default context value.
CFtpFileFind::CFtpFileFind(CFtpConnection* connection,DWORD_PTR context)
    : CFileFind(),m_pConnection(connection),m_dwContext(context) {
    OpenMFC_InstallRetailVft_CFtpFileFind(this);
    if (!connection) AfxThrowInvalidArgException();
    if (context==1) m_dwContext=connection->m_dwContext;
    m_chDirSeparator=L'/';
}
CFtpFileFind::~CFtpFileFind() { OpenMFC_InstallRetailVft_CFtpFileFind(this); CFileFind::Close(); }
int CFtpFileFind::FindFile(const wchar_t* name,DWORD flags) {
    if (!m_pConnection || (name && wcslen(name)>=MAX_PATH)) return FALSE;
    CFileFind::Close();
    m_pNextInfo=impl___2_YAPEAX_K_Z(sizeof(WIN32_FIND_DATAW));
    if (!name) name=L"*";
    m_hContext=::FtpFindFirstFileW(m_pConnection->m_hConnection,name,static_cast<WIN32_FIND_DATAW*>(m_pNextInfo),flags,m_dwContext);
    if (!m_hContext) { CFileFind::Close(); return FALSE; }
    CString current; m_pConnection->GetCurrentDirectory(current);
    const wchar_t* slash=wcsrchr(name,L'/'); const wchar_t* back=wcsrchr(name,L'\\');
    if (!slash || (back && back>slash)) slash=back;
    if (!slash) {
        if (::FtpSetCurrentDirectoryW(m_pConnection->m_hConnection,name)) {
            m_pConnection->GetCurrentDirectory(m_strRoot);
            ::FtpSetCurrentDirectoryW(m_pConnection->m_hConnection,current);
        } else m_strRoot=current;
    } else m_strRoot=CString(name).Left(slash==name ? 1 : int(slash-name));
    return TRUE;
}
int CFtpFileFind::FindNextFile() {
    if (!m_hContext) return FALSE;
    if (!m_pFoundInfo) m_pFoundInfo=impl___2_YAPEAX_K_Z(sizeof(WIN32_FIND_DATAW));
    void* temp=m_pFoundInfo;m_pFoundInfo=m_pNextInfo;m_pNextInfo=temp;
    return ::InternetFindNextFileW(m_hContext,m_pNextInfo);
}
void CFtpFileFind::CloseContext() {
    // Retail 0x231330 leaves the two invalid sentinels alone.
    if (m_hContext && m_hContext!=INVALID_HANDLE_VALUE) {
        ::InternetCloseHandle(m_hContext);
        m_hContext=nullptr;
    }
}
void CFtpFileFind::Close() { CFileFind::Close(); }
CString CFtpFileFind::GetFileURL() const { if (!m_hContext) return CString(); return L"ftp://"+static_cast<CInternetConnection*>(m_pConnection)->m_strServerName+GetFilePath(); }
