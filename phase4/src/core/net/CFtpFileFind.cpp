#include "detail/InetcoreSupport.h"
#include <utility>

static_assert(sizeof(CFtpFileFind) == 72);

// Symbol: ??0CFtpFileFind@@QEAA@PEAVCFtpConnection@@_K@Z
CFtpFileFind::CFtpFileFind(CFtpConnection* connection, DWORD_PTR context)
    : m_pConnection(connection), m_dwContext(context == 1 && connection
          ? connection->m_dwContext : context) {
    m_chDirSeparator = L'/';
}
CFtpFileFind::~CFtpFileFind() { Close(); }

BOOL CFtpFileFind::FindFile(const wchar_t* name, DWORD flags) {
    Close();
    if (!m_pConnection || !m_pConnection->GetHandle()) {
        SetLastError(ERROR_INVALID_HANDLE);
        return FALSE;
    }
    m_pConnection->GetCurrentDirectory(m_strRoot);
    AllocateRecords(sizeof(WIN32_FIND_DATAW));
    m_hContext = ::FtpFindFirstFileW(m_pConnection->GetHandle(), name,
        static_cast<WIN32_FIND_DATAW*>(m_pNextInfo), flags, m_dwContext);
    if (m_hContext) return TRUE;
    DWORD error = GetLastError();
    Close();
    SetLastError(error);
    return FALSE;
}

// Symbol: ?FindNextFileW@CFtpFileFind@@UEAAHXZ
BOOL CFtpFileFind::FindNextFile() {
    if (!m_hContext || !m_pNextInfo) return FALSE;
    std::swap(m_pFoundInfo, m_pNextInfo);
    return ::InternetFindNextFileW(m_hContext, m_pNextInfo);
}

// Symbol: ?CloseContext@CFtpFileFind@@MEAAXXZ
void CFtpFileFind::CloseContext() {
    if (m_hContext) ::InternetCloseHandle(m_hContext);
    m_hContext = nullptr;
}

// Symbol: ?GetFileURL@CFtpFileFind@@UEBA?AV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@XZ
CString CFtpFileFind::GetFileURL() const {
    CString url = L"ftp://";
    if (m_pConnection) url += m_pConnection->GetServerName();
    CString path = GetFilePath();
    if (path.IsEmpty() || path.GetString()[0] != L'/') url += L'/';
    url += path;
    return url;
}

extern "C" CRuntimeClass* MS_ABI impl__GetRuntimeClass_CFtpFileFind__UEBAPEAUCRuntimeClass__XZ(const CFtpFileFind*) {
    return CFtpFileFind::GetThisClass();
}
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CFtpFileFind__SAPEAUCRuntimeClass__XZ() {
    return CFtpFileFind::GetThisClass();
}
