#include "CMirrorFileSupport.h"
#include <openmfc/afxwin.h>

BOOL CMirrorFile::Open(const wchar_t* path, UINT flags, CFileException* error) {
    m_strMirrorName.Empty();
    WIN32_FILE_ATTRIBUTE_DATA old{};
    if ((flags & CFile::modeCreate) && !(flags & CFile::modeNoTruncate) && path &&
        ::GetFileAttributesExW(path, GetFileExInfoStandard, &old) && !(old.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)) {
        wchar_t full[MAX_PATH]{}, mirror[MAX_PATH]{};
        wchar_t* name = nullptr;
        const DWORD length = ::GetFullPathNameW(path, MAX_PATH, full, &name);
        if (length && length < MAX_PATH && name) {
            const CString directory(full, static_cast<int>(name - full));
            const ULONGLONG size = (static_cast<ULONGLONG>(old.nFileSizeHigh) << 32) | old.nFileSizeLow;
            ULARGE_INTEGER free{};
            // The volume must have room for both files.
            if (::GetDiskFreeSpaceExW(directory, &free, nullptr, nullptr) && free.QuadPart / 2 > size &&
                ::GetTempFileNameW(directory, L"MFC", 0, mirror)) {
                if (CFile::Open(mirror, flags, nullptr)) {
                    m_strMirrorName = mirror;
                    m_strFileName = full;
                    return TRUE;
                }
                ::DeleteFileW(mirror);
            }
        }
    }
    return CFile::Open(path, flags, error);
}

void CMirrorFile::Close() {
    const CString name = m_strFileName, mirror = m_strMirrorName;
    CFile::Close();
    if (mirror.IsEmpty()) return;
    m_strMirrorName.Empty();
    // The file keeps its attributes and access rights.
    if (::ReplaceFileW(name, mirror, nullptr, REPLACEFILE_IGNORE_MERGE_ERRORS, nullptr, nullptr)) return;
    const DWORD error = ::GetLastError();
    ::DeleteFileW(mirror);
    AfxThrowFileException(CFileException::OsErrorToException(static_cast<LONG>(error)), static_cast<LONG>(error), name);
}

void CMirrorFile::Abort() {
    const CString mirror = m_strMirrorName;
    m_strMirrorName.Empty();
    CFile::Abort();
    if (!mirror.IsEmpty()) ::DeleteFileW(mirror);
}
