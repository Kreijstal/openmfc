// CSocketFile — OpenMFC implementation.
// Sources: sockcore.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/SockcoreSupport.h"

// Symbol: ??0CSocketFile@@QEAA@PEAVCSocket@@H@Z
extern "C" void* MS_ABI impl___0CSocketFile__QEAA_PEAVCSocket__H_Z(
        CSocketFile* pThis, CSocket* pSocket, int bArchiveCompatible) {
    new(pThis) CSocketFile(pSocket, bArchiveCompatible);
    return pThis;
}
// Symbol: ?Flush@CSocketFile@@UEAAXXZ
extern "C" void MS_ABI impl__Flush_CSocketFile__UEAAXXZ(CSocketFile* pThis) {
    pThis->CSocketFile::Flush();
}
// Symbol: ?Abort@CSocketFile@@UEAAXXZ
extern "C" void MS_ABI impl__Abort_CSocketFile__UEAAXXZ(CSocketFile* pThis) {
    pThis->CSocketFile::Abort();
}
// Symbol: ?GetLength@CSocketFile@@UEBA_KXZ
extern "C" unsigned long long MS_ABI impl__GetLength_CSocketFile__UEBA_KXZ(
        const CSocketFile* pThis) {
    return pThis->CSocketFile::GetLength();
}
// Symbol: ?GetPosition@CSocketFile@@UEBA_KXZ
extern "C" unsigned long long MS_ABI impl__GetPosition_CSocketFile__UEBA_KXZ(
        const CSocketFile* pThis) {
    return pThis->CSocketFile::GetPosition();
}
// Symbol: ?SetLength@CSocketFile@@UEAAX_K@Z
extern "C" void MS_ABI impl__SetLength_CSocketFile__UEAAX_K_Z(
        CSocketFile* pThis, unsigned long long dwNewLen) {
    pThis->CSocketFile::SetLength(dwNewLen);
}
// Symbol: ?Duplicate@CSocketFile@@UEBAPEAVCFile@@XZ
extern "C" CFile* MS_ABI impl__Duplicate_CSocketFile__UEBAPEAVCFile__XZ(
        const CSocketFile* pThis) {
    return pThis->CSocketFile::Duplicate();
}
// Symbol: ?GetBufferPtr@CSocketFile@@UEAAIIIPEAPEAX0@Z
extern "C" unsigned int MS_ABI impl__GetBufferPtr_CSocketFile__UEAAIIIPEAPEAX0_Z(
        CSocketFile* pThis, unsigned int nCommand, unsigned int nCount,
        void** ppBufStart, void** ppBufMax) {
    return pThis->CSocketFile::GetBufferPtr(nCommand, nCount, ppBufStart, ppBufMax);
}
// Symbol: ?LockRange@CSocketFile@@UEAAX_K0@Z
extern "C" void MS_ABI impl__LockRange_CSocketFile__UEAAX_K0_Z(
        CSocketFile* pThis, unsigned long long dwPos, unsigned long long dwCount) {
    pThis->CSocketFile::LockRange(dwPos, dwCount);
}
// Symbol: ?UnlockRange@CSocketFile@@UEAAX_K0@Z
extern "C" void MS_ABI impl__UnlockRange_CSocketFile__UEAAX_K0_Z(
        CSocketFile* pThis, unsigned long long dwPos, unsigned long long dwCount) {
    pThis->CSocketFile::UnlockRange(dwPos, dwCount);
}
// Symbol: ?Open@CSocketFile@@UEAAHPEB_WIPEAVCFileException@@@Z
extern "C" int MS_ABI impl__Open_CSocketFile__UEAAHPEB_WIPEAVCFileException___Z(
        CSocketFile* pThis, const wchar_t* lpszFileName,
        unsigned int nOpenFlags, CFileException* pError) {
    return pThis->CSocketFile::Open(lpszFileName, nOpenFlags, pError);
}
// Symbol: ?GetRuntimeClass@CSocketFile@@UEBAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetRuntimeClass_CSocketFile__UEBAPEAUCRuntimeClass__XZ(
        const CSocketFile* pThis) {
    if (!pThis) return &CSocketFile::classCSocketFile;
    return CSocketFile::GetThisClass();
}
// Symbol: ?GetThisClass@CSocketFile@@SAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CSocketFile__SAPEAUCRuntimeClass__XZ() {
    return CSocketFile::GetThisClass();
}
static_assert(sizeof(CSocketFile) == 56 && offsetof(CSocketFile, m_pSocket) == 40);
CRuntimeClass CSocketFile::classCSocketFile = {
    "CSocketFile", sizeof(CSocketFile), 0xFFFF, nullptr,
    &CFile::GetThisClass, nullptr, nullptr
};
CSocketFile::CSocketFile(CSocket* socket, int archiveCompatible)
    : m_pSocket(socket), m_bArchiveCompatible(archiveCompatible) {}
CSocketFile::~CSocketFile() = default;

UINT CSocketFile::Read(void* data, UINT count) {
    if (!m_pSocket || !data) AfxThrowInvalidArgException();
    UINT total = 0;
    while (total < count) {
        UINT remaining = count - total;
        int n = m_pSocket->Receive(static_cast<char*>(data) + total,
            remaining > INT_MAX ? INT_MAX : static_cast<int>(remaining));
        if (n == SOCKET_ERROR) AfxThrowFileException(CFileException::genericException, WSAGetLastError());
        if (!n) break;
        total += n;
        if (m_bArchiveCompatible) break;
    }
    return total;
}

void CSocketFile::Write(const void* data, UINT count) {
    if (!m_pSocket || !data) AfxThrowInvalidArgException();
    UINT total = 0;
    while (total < count) {
        UINT remaining = count - total;
        int n = m_pSocket->Send(static_cast<const char*>(data) + total,
            remaining > INT_MAX ? INT_MAX : static_cast<int>(remaining));
        if (n <= 0) AfxThrowFileException(CFileException::genericException,
                                         n ? WSAGetLastError() : WSAECONNRESET);
        total += n;
    }
}

// The socket belongs to the caller. CSocketFile maintains no flushable buffer.
void CSocketFile::Close() { m_pSocket = nullptr; }
void CSocketFile::Flush() {}
UINT CSocketFile::GetBufferPtr(UINT, UINT, void**, void**) { return CFile::bufferBlocking; }
ULONGLONG CSocketFile::Seek(LONGLONG, UINT) { return 0; }

void CSocketFile::Abort() { AfxThrowNotSupportedException(); }
void CSocketFile::SetLength(ULONGLONG) { AfxThrowNotSupportedException(); }
void CSocketFile::LockRange(ULONGLONG, ULONGLONG) { AfxThrowNotSupportedException(); }
void CSocketFile::UnlockRange(ULONGLONG, ULONGLONG) { AfxThrowNotSupportedException(); }
ULONGLONG CSocketFile::GetLength() const { AfxThrowNotSupportedException(); return 0; }
ULONGLONG CSocketFile::GetPosition() const { AfxThrowNotSupportedException(); return 0; }
CFile* CSocketFile::Duplicate() const { AfxThrowNotSupportedException(); return nullptr; }
int CSocketFile::Open(const wchar_t*, UINT, CFileException*) { AfxThrowNotSupportedException(); return FALSE; }
