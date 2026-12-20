#include "detail/CFileFindSupport.h"
#include <utility>

static_assert(sizeof(CFileFind) == 56);

CFileFind::CFileFind() = default;
// Symbol: ??0CFileFind@@QEAA@PEAVCAtlTransactionManager@ATL@@@Z
CFileFind::CFileFind(ATL::CAtlTransactionManager* manager) : m_pTM(manager) {}
CFileFind::~CFileFind() { Close(); }

void CFileFind::AllocateRecords(size_t bytes) {
    m_pNextInfo = new BYTE[bytes]();
    try {
        m_pFoundInfo = new BYTE[bytes]();
    } catch (...) {
        delete[] static_cast<BYTE*>(m_pNextInfo);
        m_pNextInfo = nullptr;
        throw;
    }
}

BOOL CFileFind::FindFile(const wchar_t* name, DWORD) {
    Close();
    if (!name) name = L"*.*";
    wchar_t path[MAX_PATH];
    wchar_t* leaf = nullptr;
    DWORD length = ::GetFullPathNameW(name, _countof(path), path, &leaf);
    if (!length || !leaf || length >= _countof(path)) {
        if (length >= _countof(path)) ::SetLastError(ERROR_FILENAME_EXCED_RANGE);
        return FALSE;
    }
    m_strRoot.SetString(path, static_cast<int>(leaf - path));
    if (m_strRoot.GetLength() > 3 && leaf[-1] == L'\\')
        m_strRoot.Truncate(m_strRoot.GetLength() - 1);
    AllocateRecords(sizeof(WIN32_FIND_DATAW));
    m_hContext = openmfc::detail::filefind::FirstFile(
        name, static_cast<WIN32_FIND_DATAW*>(m_pNextInfo), m_pTM);
    if (m_hContext != INVALID_HANDLE_VALUE) return TRUE;
    DWORD error = ::GetLastError();
    m_hContext = nullptr;
    Close();
    ::SetLastError(error);
    return FALSE;
}

// The return value describes the lookahead record. Even a FALSE return can
// present a valid final file in the current record.
// Symbol: ?FindNextFileW@CFileFind@@UEAAHXZ
BOOL CFileFind::FindNextFile() {
    if (!m_hContext || !m_pNextInfo) return FALSE;
    std::swap(m_pFoundInfo, m_pNextInfo);
    return ::FindNextFileW(m_hContext, static_cast<WIN32_FIND_DATAW*>(m_pNextInfo));
}

void CFileFind::Close() {
    if (m_hContext) CloseContext();
    m_hContext = nullptr;
    delete[] static_cast<BYTE*>(m_pFoundInfo);
    delete[] static_cast<BYTE*>(m_pNextInfo);
    m_pFoundInfo = m_pNextInfo = nullptr;
    m_strRoot.Empty();
}

// Symbol: ?CloseContext@CFileFind@@MEAAXXZ
void CFileFind::CloseContext() {
    if (m_hContext) ::FindClose(m_hContext);
    m_hContext = nullptr;
}

BOOL CFileFind::IsDots() const {
    if (!IsDirectory()) return FALSE;
    const auto* name = Current()->cFileName;
    return name[0] == L'.' && (!name[1] || (name[1] == L'.' && !name[2]));
}
BOOL CFileFind::MatchesMask(DWORD mask) const {
    return Current() && (Current()->dwFileAttributes & mask) != 0;
}
ULONGLONG CFileFind::GetLength() const {
    const auto* info = Current();
    return info ? (ULONGLONG(info->nFileSizeHigh) << 32) | info->nFileSizeLow : 0;
}

// Symbol: ?GetFileName@CFileFind@@UEBA?AV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@XZ
CString CFileFind::GetFileName() const { return Current() ? Current()->cFileName : L""; }
// Symbol: ?GetFilePath@CFileFind@@UEBA?AV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@XZ
CString CFileFind::GetFilePath() const {
    CString path = GetRoot();
    if (!path.IsEmpty() && path.GetString()[path.GetLength() - 1] != m_chDirSeparator)
        path += m_chDirSeparator;
    path += GetFileName();
    return path;
}
// Symbol: ?GetFileTitle@CFileFind@@UEBA?AV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@XZ
CString CFileFind::GetFileTitle() const {
    CString name = GetFileName();
    int dot = name.ReverseFind(L'.');
    return dot < 0 ? name : name.Left(dot);
}
// Symbol: ?GetFileURL@CFileFind@@UEBA?AV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@XZ
CString CFileFind::GetFileURL() const { return L"file://" + GetFilePath(); }
// Symbol: ?GetRoot@CFileFind@@UEBA?AV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@XZ
CString CFileFind::GetRoot() const { return m_strRoot; }

BOOL CFileFind::GetLastWriteTime(FILETIME* time) const {
    if (!Current() || !time) return FALSE;
    *time = Current()->ftLastWriteTime;
    return TRUE;
}
BOOL CFileFind::GetLastAccessTime(FILETIME* time) const {
    if (!Current() || !time) return FALSE;
    *time = Current()->ftLastAccessTime;
    return TRUE;
}
BOOL CFileFind::GetCreationTime(FILETIME* time) const {
    if (!Current() || !time) return FALSE;
    *time = Current()->ftCreationTime;
    return TRUE;
}
// Symbol: ?GetLastWriteTime@CFileFind@@UEBAHAEAVCTime@ATL@@@Z
BOOL CFileFind::GetLastWriteTime(ATL::CTime& time) const {
    FILETIME ft;
    return GetLastWriteTime(&ft) && openmfcFileTimeToCTimeStorage(ft, &time);
}
// Symbol: ?GetLastAccessTime@CFileFind@@UEBAHAEAVCTime@ATL@@@Z
BOOL CFileFind::GetLastAccessTime(ATL::CTime& time) const {
    FILETIME ft;
    return GetLastAccessTime(&ft) && openmfcFileTimeToCTimeStorage(ft, &time);
}
// Symbol: ?GetCreationTime@CFileFind@@UEBAHAEAVCTime@ATL@@@Z
BOOL CFileFind::GetCreationTime(ATL::CTime& time) const {
    FILETIME ft;
    return GetCreationTime(&ft) && openmfcFileTimeToCTimeStorage(ft, &time);
}

extern "C" CRuntimeClass* MS_ABI impl__GetRuntimeClass_CFileFind__UEBAPEAUCRuntimeClass__XZ(const CFileFind*) {
    return CFileFind::GetThisClass();
}
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CFileFind__SAPEAUCRuntimeClass__XZ() {
    return CFileFind::GetThisClass();
}
