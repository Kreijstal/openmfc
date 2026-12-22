#include "detail/InetcoreSupport.h"
#include <utility>

static_assert(sizeof(CGopherFileFind) == 72);
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CGopherFileFind__SAPEAUCRuntimeClass__XZ();

// Symbol: ??0CGopherFileFind@@QEAA@PEAVCGopherConnection@@_K@Z
CGopherFileFind::CGopherFileFind(CGopherConnection* connection, DWORD_PTR context)
    : m_pConnection(connection), m_dwContext(context == 1 && connection
          ? connection->m_dwContext : context) {
    m_chDirSeparator = L'/';
}
// Symbol: ??1CGopherFileFind@@UEAA@XZ
CGopherFileFind::~CGopherFileFind() { Close(); }

CRuntimeClass* CGopherFileFind::GetRuntimeClass() const {
    return impl__GetThisClass_CGopherFileFind__SAPEAUCRuntimeClass__XZ();
}

// Symbol: ?FindFile@CGopherFileFind@@UEAAHAEAVCGopherLocator@@PEB_WK@Z
BOOL CGopherFileFind::FindFile(CGopherLocator& locator, const wchar_t* query, DWORD flags) {
    return Find(locator, query, flags);
}

// Symbol: ?FindFile@CGopherFileFind@@UEAAHPEB_WK@Z
BOOL CGopherFileFind::FindFile(const wchar_t* query, DWORD flags) {
    return Find(nullptr, query, flags);
}

BOOL CGopherFileFind::Find(const wchar_t* locator, const wchar_t* query, DWORD flags) {
    Close();
    if (!m_pConnection || !m_pConnection->GetHandle()) {
        SetLastError(ERROR_INVALID_HANDLE);
        return FALSE;
    }
    AllocateRecords(sizeof(GOPHER_FIND_DATAW));
    m_hContext = ::GopherFindFirstFileW(m_pConnection->GetHandle(), locator, query,
        static_cast<GOPHER_FIND_DATAW*>(m_pNextInfo), flags, m_dwContext);
    if (m_hContext) return TRUE;
    DWORD error = GetLastError();
    Close();
    SetLastError(error);
    return FALSE;
}

// Symbol: ?FindNextFileW@CGopherFileFind@@UEAAHXZ
BOOL CGopherFileFind::FindNextFile() {
    if (!m_hContext || !m_pNextInfo) return FALSE;
    std::swap(m_pFoundInfo, m_pNextInfo);
    return ::InternetFindNextFileW(m_hContext, m_pNextInfo);
}

// Symbol: ?CloseContext@CGopherFileFind@@MEAAXXZ
void CGopherFileFind::CloseContext() {
    if (m_hContext) ::InternetCloseHandle(m_hContext);
    m_hContext = nullptr;
}

// Symbol: ?GetLocator@CGopherFileFind@@QEBA?AVCGopherLocator@@XZ
CGopherLocator CGopherFileFind::GetLocator() const {
    return CGopherConnection::CreateLocator(CurrentGopher() ? CurrentGopher()->Locator : L"");
}
// Symbol: ?GetScreenName@CGopherFileFind@@QEBA?AV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@XZ
CString CGopherFileFind::GetScreenName() const {
    return CurrentGopher() ? CurrentGopher()->DisplayString : L"";
}
// Symbol: ?GetLength@CGopherFileFind@@UEBA_KXZ
ULONGLONG CGopherFileFind::GetLength() const {
    const auto* info = CurrentGopher();
    return info ? (ULONGLONG(info->SizeHigh) << 32) | info->SizeLow : 0;
}
// Symbol: ?IsDots@CGopherFileFind@@UEBAHXZ
BOOL CGopherFileFind::IsDots() const {
    // The Gopher protocol has no filesystem dot entries.
    return FALSE;
}

// Symbol: ?GetLastWriteTime@CGopherFileFind@@UEBAHPEAU_FILETIME@@@Z
BOOL CGopherFileFind::GetLastWriteTime(FILETIME* time) const {
    if (!CurrentGopher() || !time) return FALSE;
    *time = CurrentGopher()->LastModificationTime;
    return TRUE;
}
// Symbol: ?GetLastWriteTime@CGopherFileFind@@UEBAHAEAVCTime@ATL@@@Z
BOOL CGopherFileFind::GetLastWriteTime(ATL::CTime& time) const {
    FILETIME ft;
    return GetLastWriteTime(&ft) && openmfcFileTimeToCTimeStorage(ft, &time);
}
// Gopher has a single modification time for each record.
// Symbol: ?GetCreationTime@CGopherFileFind@@UEBAHPEAU_FILETIME@@@Z
BOOL CGopherFileFind::GetCreationTime(FILETIME* time) const { return GetLastWriteTime(time); }
// Symbol: ?GetCreationTime@CGopherFileFind@@UEBAHAEAVCTime@ATL@@@Z
BOOL CGopherFileFind::GetCreationTime(ATL::CTime& time) const { return GetLastWriteTime(time); }
// Symbol: ?GetLastAccessTime@CGopherFileFind@@UEBAHPEAU_FILETIME@@@Z
BOOL CGopherFileFind::GetLastAccessTime(FILETIME* time) const { return GetLastWriteTime(time); }
// Symbol: ?GetLastAccessTime@CGopherFileFind@@UEBAHAEAVCTime@ATL@@@Z
BOOL CGopherFileFind::GetLastAccessTime(ATL::CTime& time) const { return GetLastWriteTime(time); }

namespace {
CString UnsupportedPath() {
    AfxThrowNotSupportedException();
    return CString();
}
}

// Symbol: ?GetFileName@CGopherFileFind@@UEBA?AV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@XZ
CString CGopherFileFind::GetFileName() const { return UnsupportedPath(); }
// Symbol: ?GetFilePath@CGopherFileFind@@UEBA?AV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@XZ
CString CGopherFileFind::GetFilePath() const { return UnsupportedPath(); }
// Symbol: ?GetFileTitle@CGopherFileFind@@UEBA?AV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@XZ
CString CGopherFileFind::GetFileTitle() const { return UnsupportedPath(); }
// Symbol: ?GetFileURL@CGopherFileFind@@UEBA?AV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@XZ
CString CGopherFileFind::GetFileURL() const { return UnsupportedPath(); }
// Symbol: ?GetRoot@CGopherFileFind@@UEBA?AV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@XZ
CString CGopherFileFind::GetRoot() const { return UnsupportedPath(); }
