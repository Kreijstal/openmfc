// CSocketFile — OpenMFC implementation.
// Sources: sockcore.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/SockcoreSupport.h"
extern "C" void MS_ABI impl__AfxThrowNotSupportedException__YAXXZ();
extern "C" void MS_ABI impl__AfxThrowFileException__YAXHJPEB_W_Z(int,long,const wchar_t*);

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
CRuntimeClass CSocketFile::classCSocketFile = {
    "CSocketFile",
    sizeof(CSocketFile),
    0xFFFF,
    nullptr,
    CFile::GetThisClass,
    nullptr,
    nullptr
};
CSocketFile::CSocketFile(CSocket* pSocket, int bArchiveCompatible)
    : CFile(), m_pSocket(pSocket), m_bArchiveCompatible(bArchiveCompatible)
{
    OpenMFC_InstallRetailVft_CSocketFile(this);
    if (!pSocket) AfxThrowInvalidArgException();
}
CSocketFile::~CSocketFile() {
}
UINT CSocketFile::Read(void* buffer,UINT count) {
    // Retail 0x272e20 uses one receive for archive-compatible streams, a fill loop otherwise.
    if (!m_pSocket || !buffer) AfxThrowInvalidArgException();
    if (m_bArchiveCompatible) {
        int result=m_pSocket->Receive(buffer,static_cast<int>(count),0);
        if (result==SOCKET_ERROR) impl__AfxThrowFileException__YAXHJPEB_W_Z(1,::WSAGetLastError(),nullptr);
        return result;
    }
    int left=static_cast<int>(count);auto* data=static_cast<char*>(buffer);
    while (left>0) {
        int result=m_pSocket->Receive(data,left,0);
        if (result==SOCKET_ERROR) impl__AfxThrowFileException__YAXHJPEB_W_Z(1,::WSAGetLastError(),nullptr);
        if (!result) break;
        left-=result;data+=result;
    }
    return count-left;
}
void CSocketFile::Write(const void* buffer,UINT count) {
    if (!m_pSocket || !buffer) AfxThrowInvalidArgException();
    if (m_pSocket->Send(buffer,static_cast<int>(count),0)==SOCKET_ERROR) impl__AfxThrowFileException__YAXHJPEB_W_Z(1,::WSAGetLastError(),nullptr);
}
// Retail 0x242b10 detaches without closing the caller-owned socket.
void CSocketFile::Close() { m_pSocket=nullptr; }
ULONGLONG CSocketFile::Seek(LONGLONG offset,UINT from) { (void)offset;(void)from;return 0; } // retail 0x71e0
void CSocketFile::Flush() {} // retail 0x27d0
// The unsupported operations share retail 0x22b370.
void CSocketFile::Abort() { impl__AfxThrowNotSupportedException__YAXXZ(); }
ULONGLONG CSocketFile::GetLength() const { impl__AfxThrowNotSupportedException__YAXXZ(); return 0; }
ULONGLONG CSocketFile::GetPosition() const { impl__AfxThrowNotSupportedException__YAXXZ(); return 0; }
void CSocketFile::SetLength(ULONGLONG length) { (void)length;impl__AfxThrowNotSupportedException__YAXXZ(); }
CFile* CSocketFile::Duplicate() const { impl__AfxThrowNotSupportedException__YAXXZ(); return nullptr; }
UINT CSocketFile::GetBufferPtr(UINT command,UINT count,void** start,void** end) { (void)command;(void)count;(void)start;(void)end;return CFile::bufferBlocking; } // retail 0xf3790
void CSocketFile::LockRange(ULONGLONG pos,ULONGLONG count) { (void)pos;(void)count;impl__AfxThrowNotSupportedException__YAXXZ(); }
void CSocketFile::UnlockRange(ULONGLONG pos,ULONGLONG count) { (void)pos;(void)count;impl__AfxThrowNotSupportedException__YAXXZ(); }
int CSocketFile::Open(const wchar_t* name,UINT flags,CFileException* error) { (void)name;(void)flags;(void)error;impl__AfxThrowNotSupportedException__YAXXZ(); return FALSE; }
