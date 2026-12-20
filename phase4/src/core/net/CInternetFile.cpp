// CInternetFile — OpenMFC implementation.
// Sources: inetcore.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/InetcoreSupport.h"

// Symbol: ??0CInternetFile@@IEAA@PEAXPEB_WPEAVCInternetConnection@@H@Z
extern "C" void* MS_ABI impl___0CInternetFile__IEAA_PEAXPEB_WPEAVCInternetConnection__H_Z(
    void* pThis, void* hFile, const wchar_t* pstrFileName, CInternetConnection* pConnection, BOOL readMode) {
    return new (pThis) CInternetFile((HINTERNET)hFile, pstrFileName, pConnection, readMode);
}
// Symbol: ?Abort@CInternetFile@@UEAAXXZ
extern "C" void MS_ABI impl__Abort_CInternetFile__UEAAXXZ(CInternetFile* pThis) {
    pThis->CInternetFile::Abort();
}
// Symbol: ?Close@CInternetFile@@UEAAXXZ
extern "C" void MS_ABI impl__Close_CInternetFile__UEAAXXZ(CInternetFile* pThis) {
    pThis->CInternetFile::Close();
}
// Symbol: ?Duplicate@CInternetFile@@UEBAPEAVCFile@@XZ
extern "C" CFile* MS_ABI impl__Duplicate_CInternetFile__UEBAPEAVCFile__XZ(const CInternetFile* pThis) {
    return pThis->CInternetFile::Duplicate();
}
// Symbol: ?Flush@CInternetFile@@UEAAXXZ
extern "C" void MS_ABI impl__Flush_CInternetFile__UEAAXXZ(CInternetFile* pThis) {
    pThis->CInternetFile::Flush();
}
// Symbol: ?LockRange@CInternetFile@@UEAAX_K0@Z
extern "C" void MS_ABI impl__LockRange_CInternetFile__UEAAX_K0_Z(
    CInternetFile* pThis, unsigned __int64 dwPos, unsigned __int64 dwCount) {
    pThis->CInternetFile::LockRange(dwPos, dwCount);
}
// Symbol: ?UnlockRange@CInternetFile@@UEAAX_K0@Z
extern "C" void MS_ABI impl__UnlockRange_CInternetFile__UEAAX_K0_Z(
    CInternetFile* pThis, unsigned __int64 dwPos, unsigned __int64 dwCount) {
    pThis->CInternetFile::UnlockRange(dwPos, dwCount);
}
// Symbol: ?SetLength@CInternetFile@@UEAAX_K@Z
extern "C" void MS_ABI impl__SetLength_CInternetFile__UEAAX_K_Z(CInternetFile* pThis, unsigned __int64 dwNewLen) {
    pThis->CInternetFile::SetLength(dwNewLen);
}
// Symbol: ?Write@CInternetFile@@UEAAXPEBXI@Z
extern "C" void MS_ABI impl__Write_CInternetFile__UEAAXPEBXI_Z(
    CInternetFile* pThis, const void* lpBuf, unsigned int nCount) {
    pThis->CInternetFile::Write(lpBuf, nCount);
}
// Symbol: ?WriteString@CInternetFile@@UEAAXPEB_W@Z
extern "C" void MS_ABI impl__WriteString_CInternetFile__UEAAXPEB_W_Z(CInternetFile* pThis, const wchar_t* pstr) {
    pThis->CInternetFile::WriteString(pstr);
}
// Symbol: ?ReadString@CInternetFile@@UEAAPEA_WPEA_WI@Z
extern "C" wchar_t* MS_ABI impl__ReadString_CInternetFile__UEAAPEA_WPEA_WI_Z(
    CInternetFile* pThis, wchar_t* pstr, unsigned int nMax) {
    return pThis->CInternetFile::ReadString(pstr, nMax);
}
// Symbol: ?ReadString@CInternetFile@@UEAAHAEAV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@@Z
extern "C" int MS_ABI impl__ReadString_CInternetFile__UEAAHAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
    CInternetFile* pThis, CString& str) {
    return pThis->CInternetFile::ReadString(str);
}
// Symbol: ?SetOption@CInternetFile@@QEAAHKPEAXKK@Z
extern "C" int MS_ABI impl__SetOption_CInternetFile__QEAAHKPEAXKK_Z(
    CInternetFile* pThis, unsigned long dwOption, void* lpBuffer, unsigned long dwBufLen, unsigned long dwReserved) {
    return pThis->SetOption(dwOption, lpBuffer, dwBufLen, dwReserved);
}
// Symbol: ?QueryOption@CInternetFile@@QEBAHKPEAXPEAK@Z
extern "C" int MS_ABI impl__QueryOption_CInternetFile__QEBAHKPEAXPEAK_Z(
    const CInternetFile* pThis, unsigned long dwOption, void* lpBuffer, unsigned long* length) {
    return pThis->QueryOption(dwOption, lpBuffer, length);
}
// Symbol: ?QueryOption@CInternetFile@@QEBAHKAEAK@Z
extern "C" int MS_ABI impl__QueryOption_CInternetFile__QEBAHKAEAK_Z(
    const CInternetFile* pThis, unsigned long dwOption, unsigned long& dwValue) {
    return pThis->QueryOption(dwOption, dwValue);
}
// Symbol: ?GetRuntimeClass@CInternetFile@@UEBAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetRuntimeClass_CInternetFile__UEBAPEAUCRuntimeClass__XZ(
    const CInternetFile* pThis) {
    (void)pThis;
    return &g_classCInternetFile;
}
// Symbol: ?GetThisClass@CInternetFile@@SAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CInternetFile__SAPEAUCRuntimeClass__XZ() {
    return &g_classCInternetFile;
}

static_assert(sizeof(CInternetFile) == 0x80);
static_assert(offsetof(CInternetFile, m_hFile) == 0x30);
static_assert(offsetof(CInternetFile, m_dwContext) == 0x40);
static_assert(offsetof(CInternetFile, m_pbReadBuffer) == 0x70);

// Symbol: ??0CInternetFile@@IEAA@PEAX0PEB_W1_KH@Z
extern "C" void* MS_ABI impl___0CInternetFile__IEAA_PEAX0PEB_W1_KH_Z(
    void* self, HINTERNET file, HINTERNET session, const wchar_t* name,
    const wchar_t* server, DWORD_PTR context, BOOL readMode) {
    return new (self) CInternetFile(file, session, name, server, context, readMode);
}

CInternetFile::CInternetFile()
    : CInternetFile(nullptr, nullptr, nullptr, nullptr, 0, TRUE) {}

CInternetFile::CInternetFile(HINTERNET file, const wchar_t* name,
                             CInternetConnection* connection, BOOL readMode)
    : CInternetFile(file, connection && connection->m_pSession
                              ? connection->m_pSession->GetHandle() : nullptr,
                    name, connection ? connection->GetServerName().GetString() : nullptr,
                    connection ? connection->m_dwContext : 0, readMode) {
    if (connection) m_hConnection = connection->GetHandle();
}

CInternetFile::CInternetFile(HINTERNET file, HINTERNET session, const wchar_t* name,
                             const wchar_t* server, DWORD_PTR context, BOOL readMode)
    : m_hFile(file), m_bReadMode(readMode), m_dwContext(context),
      m_hConnection(session), m_strServerName(server ? server : L"") {
    if (name) m_strFileName = name;
}

CRuntimeClass* CInternetFile::GetRuntimeClass() const {
    return &g_classCInternetFile;
}

CInternetFile::~CInternetFile() {
    Abort();
}

ULONGLONG CInternetFile::GetLength() const {
    DWORD available = 0;
    return m_hFile && InternetQueryDataAvailable(m_hFile, &available, 0, 0) ? available : 0;
}

ULONGLONG CInternetFile::Seek(LONGLONG offset, UINT origin) {
    if (!m_bReadMode || m_pbReadBuffer)
        AfxThrowInternetException(m_dwContext, ERROR_INVALID_HANDLE);
    if (origin > CFile::end || offset < LONG_MIN || offset > LONG_MAX)
        AfxThrowInternetException(m_dwContext, ERROR_INVALID_PARAMETER);
    DWORD result = InternetSetFilePointer(m_hFile, static_cast<LONG>(offset), nullptr, origin, 0);
    if (result == INVALID_SET_FILE_POINTER) AfxThrowInternetException(m_dwContext);
    return result;
}

UINT CInternetFile::Read(void* data, UINT count) {
    if (!count) return 0;
    if (!m_bReadMode) AfxThrowInternetException(m_dwContext, ERROR_INVALID_HANDLE);
    if (!data) AfxThrowInvalidArgException();
    BYTE* output = static_cast<BYTE*>(data);
    UINT copied = 0;
    if (m_nReadBufferBytes > m_nReadBufferPos) {
        UINT available = m_nReadBufferBytes - m_nReadBufferPos;
        copied = count < available ? count : available;
        memcpy(output, m_pbReadBuffer + m_nReadBufferPos, copied);
        m_nReadBufferPos += copied;
        if (copied == count) return copied;
    }
    DWORD received = 0;
    UINT remaining = count - copied;
    // Bypass the buffer for large reads. A short WinINet read need not be EOF.
    if (remaining >= m_nReadBufferSize) {
        if (!InternetReadFile(m_hFile, output + copied, remaining, &received))
            AfxThrowInternetException(m_dwContext);
        return copied + received;
    }
    if (!InternetReadFile(m_hFile, m_pbReadBuffer, m_nReadBufferSize, &received))
        AfxThrowInternetException(m_dwContext);
    m_nReadBufferBytes = received;
    m_nReadBufferPos = received < remaining ? received : remaining;
    memcpy(output + copied, m_pbReadBuffer, m_nReadBufferPos);
    return copied + m_nReadBufferPos;
}

void CInternetFile::WriteAll(const BYTE* data, UINT count) {
    while (count) {
        DWORD written = 0;
        if (!InternetWriteFile(m_hFile, data, count, &written))
            AfxThrowInternetException(m_dwContext);
        if (!written) AfxThrowInternetException(m_dwContext, ERROR_WRITE_FAULT);
        data += written;
        count -= written;
    }
}

void CInternetFile::Write(const void* data, UINT count) {
    if (m_bReadMode) AfxThrowInternetException(m_dwContext, ERROR_INVALID_HANDLE);
    if (!count) return;
    if (!data) AfxThrowInvalidArgException();
    if (count > m_nWriteBufferSize - m_nWriteBufferPos) Flush();
    if (count > m_nWriteBufferSize) {
        WriteAll(static_cast<const BYTE*>(data), count);
        return;
    }
    memcpy(m_pbWriteBuffer + m_nWriteBufferPos, data, count);
    m_nWriteBufferPos += count;
}

void CInternetFile::SetLength(ULONGLONG) { AfxThrowNotSupportedException(); }
CFile* CInternetFile::Duplicate() const {
    AfxThrowNotSupportedException();
    return nullptr;
}
void CInternetFile::LockRange(ULONGLONG, ULONGLONG) { AfxThrowNotSupportedException(); }
void CInternetFile::UnlockRange(ULONGLONG, ULONGLONG) { AfxThrowNotSupportedException(); }

void CInternetFile::Flush() {
    if (m_nWriteBufferPos) {
        WriteAll(m_pbWriteBuffer, m_nWriteBufferPos);
        m_nWriteBufferPos = 0;
    }
}

void CInternetFile::Close() {
    if (m_hFile) {
        Flush();
        InternetCloseHandle(m_hFile);
        m_hFile = nullptr;
    }
    delete[] m_pbWriteBuffer;
    delete[] m_pbReadBuffer;
    m_pbWriteBuffer = m_pbReadBuffer = nullptr;
    m_nWriteBufferSize = m_nWriteBufferPos = 0;
    m_nReadBufferSize = m_nReadBufferPos = m_nReadBufferBytes = 0;
}

void CInternetFile::Abort() {
    try {
        Close();
        return;
    } catch (CException* error) {
        error->Delete();
    }
    // A failed flush must not leave the handle open or throw during destruction.
    m_nWriteBufferPos = 0;
    if (m_hFile) InternetCloseHandle(m_hFile);
    m_hFile = nullptr;
    CInternetFile::Close();
}

int CInternetFile::QueryOption(DWORD option, void* data, DWORD* length) const {
    return InternetQueryOptionW(m_hFile, option, data, length);
}
int CInternetFile::QueryOption(DWORD option, DWORD& value) const {
    DWORD size = sizeof(value);
    return QueryOption(option, &value, &size);
}
int CInternetFile::SetOption(DWORD option, void* data, DWORD length, DWORD flags) {
    return flags ? InternetSetOptionExW(m_hFile, option, data, length, flags)
                 : InternetSetOptionW(m_hFile, option, data, length);
}

wchar_t* CInternetFile::ReadString(wchar_t* output, UINT maxChars) {
    if (!output || !maxChars) return nullptr;
    if (!m_nReadBufferSize) SetReadBufferSize(4096);
    UINT length = 0;
    while (length + 1 < maxChars) {
        BYTE ch = 0;
        if (!Read(&ch, 1)) break;
        if (ch == '\r') continue;
        output[length++] = static_cast<wchar_t>(ch);
        if (ch == '\n') break;
    }
    output[length] = 0;
    return length ? output : nullptr;
}

int CInternetFile::ReadString(CString& value) {
    value.Empty();
    wchar_t buffer[128];
    while (ReadString(buffer, _countof(buffer))) {
        size_t length = wcslen(buffer);
        if (!length) break;
        bool complete = buffer[length - 1] == L'\n';
        if (complete) buffer[--length] = 0;
        value += buffer;
        if (complete || length + 1 < _countof(buffer)) return TRUE;
    }
    return !value.IsEmpty();
}

void CInternetFile::WriteString(const wchar_t* string) {
    if (m_bReadMode) AfxThrowInternetException(m_dwContext, ERROR_INVALID_HANDLE);
    if (string) Write(string, static_cast<UINT>(wcslen(string) * sizeof(*string)));
}

int CInternetFile::SetReadBufferSize(UINT size) {
    if (size == UINT_MAX || m_nReadBufferSize == size) return TRUE;
    if (size < m_nReadBufferPos) return FALSE;
    const UINT unread = m_nReadBufferBytes > m_nReadBufferPos
        ? m_nReadBufferBytes - m_nReadBufferPos : 0;
    if (unread > size) return FALSE;
    BYTE* buffer = size ? new BYTE[size] : nullptr;
    if (unread) memcpy(buffer, m_pbReadBuffer + m_nReadBufferPos, unread);
    delete[] m_pbReadBuffer;
    m_pbReadBuffer = buffer;
    m_nReadBufferPos = m_nReadBufferSize ? 0 : size;
    m_nReadBufferSize = size;
    m_nReadBufferBytes = unread;
    return TRUE;
}

int CInternetFile::SetWriteBufferSize(UINT size) {
    if (size == m_nWriteBufferSize) return TRUE;
    if (m_nWriteBufferPos > size) Flush();
    BYTE* buffer = size ? new BYTE[size] : nullptr;
    if (m_nWriteBufferPos) memcpy(buffer, m_pbWriteBuffer, m_nWriteBufferPos);
    delete[] m_pbWriteBuffer;
    m_pbWriteBuffer = buffer;
    m_nWriteBufferSize = size;
    return TRUE;
}
