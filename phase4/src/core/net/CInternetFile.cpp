// CInternetFile — OpenMFC implementation.
// Sources: inetcore.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/InetcoreSupport.h"
extern "C" void MS_ABI impl__AfxThrowNotSupportedException__YAXXZ();
extern "C" void MS_ABI impl__AfxThrowOleException__YAXJ_Z(LONG);

// Symbol: ??0CInternetFile@@IEAA@PEAXPEB_WPEAVCInternetConnection@@H@Z
extern "C" void* MS_ABI impl___0CInternetFile__IEAA_PEAXPEB_WPEAVCInternetConnection__H_Z(
    void* pThis, void* hFile, const wchar_t* pstrFileName, CInternetConnection* pConnection, int nErrorCode) {
    return new (pThis) CInternetFile((HINTERNET)hFile, pstrFileName, pConnection, nErrorCode);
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
    const CInternetFile* pThis, unsigned long dwOption, void* lpBuffer, const unsigned long* pdwLenIn) {
    if (!pdwLenIn) return FALSE;
    unsigned long dwLen = *pdwLenIn;
    return pThis->QueryOption(dwOption, lpBuffer, &dwLen);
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
CInternetFile::CInternetFile()
    : CInternetFile(nullptr,nullptr,L"",L"",0,TRUE) { m_hConnection=nullptr; }
// Retail 0x22e480 leaves m_hConnection untouched; derived constructors own it.
CInternetFile::CInternetFile(HINTERNET file,HINTERNET session,const wchar_t* name,
    const wchar_t* server,DWORD_PTR context,BOOL read)
    : CStdioFile(),m_hFile(file),m_bReadMode(read),m_dwContext(context),m_strServerName(server),
      m_nWriteBufferSize(0),m_nWriteBufferPos(0),m_pbWriteBuffer(nullptr),
      m_nReadBufferSize(0),m_nReadBufferPos(0),m_pbReadBuffer(nullptr),m_nReadBufferBytes(0) {
    (void)session; m_strFileName=name; OpenMFC_InstallRetailVft_CInternetFile(this);
}
// Retail 0x22e5b0 obtains context and server name from the base connection.
CInternetFile::CInternetFile(HINTERNET file,const wchar_t* name,CInternetConnection* connection,int read)
    : CInternetFile(file,nullptr,name,connection->m_strServerName,connection->m_dwContext,read) {
    if (auto* session=connection->m_pSession) RegisterInternetHandle(file,session);
}
CInternetFile::~CInternetFile() {
    OpenMFC_InstallRetailVft_CInternetFile(this);
    if (m_hFile) CInternetFile::Close();
    free(m_pbReadBuffer); free(m_pbWriteBuffer);
}
ULONGLONG CInternetFile::GetLength() const {
    // Retail 0x22f330 reports the bytes currently available from WinInet.
    DWORD bytes=0;
    if (!m_hFile || !::InternetQueryDataAvailable(m_hFile,&bytes,0,0)) return 0;
    return bytes;
}
ULONGLONG CInternetFile::Seek(LONGLONG offset,UINT from) {
    // Retail 0x22e950 allows unbuffered reads and a signed 32-bit displacement.
    if (!m_bReadMode || m_pbReadBuffer) impl__AfxThrowInternetException__YAX_KK_Z(m_dwContext,ERROR_INVALID_HANDLE);
    if (from>2 || offset<INT_MIN || offset>INT_MAX) impl__AfxThrowInternetException__YAX_KK_Z(m_dwContext,ERROR_INVALID_PARAMETER);
    DWORD result=::InternetSetFilePointer(m_hFile,static_cast<LONG>(offset),nullptr,from,0);
    if (result==INVALID_SET_FILE_POINTER) impl__AfxThrowInternetException__YAX_KK_Z(m_dwContext,0);
    return static_cast<LONGLONG>(static_cast<LONG>(result));
}
UINT CInternetFile::Read(void* buffer,UINT count) {
    // Retail 0x22ebc0 drains existing bytes, then bypasses or refills the read buffer.
    if (!m_bReadMode || !m_hFile) impl__AfxThrowInternetException__YAX_KK_Z(m_dwContext,ERROR_INVALID_HANDLE);
    DWORD got=0;
    if (!m_pbReadBuffer) {
        if (!::InternetReadFile(m_hFile,buffer,count,&got)) impl__AfxThrowInternetException__YAX_KK_Z(m_dwContext,0);
        return got;
    }
    UINT available=m_nReadBufferBytes>m_nReadBufferPos ? m_nReadBufferBytes-m_nReadBufferPos : 0;
    if (count<m_nReadBufferSize && count+m_nReadBufferPos<m_nReadBufferBytes) {
        if (count) memcpy(buffer,m_pbReadBuffer+m_nReadBufferPos,count);
        m_nReadBufferPos+=count;return count;
    }
    if (available>count) return 0;
    if (available) memcpy(buffer,m_pbReadBuffer+m_nReadBufferPos,available);
    auto* out=static_cast<BYTE*>(buffer)+available;
    if (count>=m_nReadBufferSize) {
        m_nReadBufferPos=m_nReadBufferSize;
        if (!::InternetReadFile(m_hFile,out,count-available,&got)) impl__AfxThrowInternetException__YAX_KK_Z(m_dwContext,0);
        return available+got;
    }
    if (!::InternetReadFile(m_hFile,m_pbReadBuffer,m_nReadBufferSize,&got)) impl__AfxThrowInternetException__YAX_KK_Z(m_dwContext,0);
    m_nReadBufferBytes=got;
    UINT take=count-available<got ? count-available : got;
    if (take) memcpy(out,m_pbReadBuffer,take);
    m_nReadBufferPos=take;return available+take;
}
void CInternetFile::Write(const void* buffer,UINT count) {
    // Retail 0x22ee90 flushes a full buffer and bypasses it for large writes.
    if (m_bReadMode==TRUE || !m_hFile) impl__AfxThrowInternetException__YAX_KK_Z(m_dwContext,ERROR_INVALID_HANDLE);
    DWORD written=0;
    if (!m_pbWriteBuffer) {
        if (!::InternetWriteFile(m_hFile,buffer,count,&written) || written!=count) impl__AfxThrowInternetException__YAX_KK_Z(m_dwContext,0);
        return;
    }
    if (count+m_nWriteBufferPos>=m_nWriteBufferSize) {
        if (!::InternetWriteFile(m_hFile,m_pbWriteBuffer,m_nWriteBufferPos,&written)) impl__AfxThrowInternetException__YAX_KK_Z(m_dwContext,0);
        m_nWriteBufferPos=0;
    }
    if (count>=m_nWriteBufferSize) {
        if (!::InternetWriteFile(m_hFile,buffer,count,&written)) impl__AfxThrowInternetException__YAX_KK_Z(m_dwContext,0);
    } else if (count+m_nWriteBufferPos<=m_nWriteBufferSize) {
        if (count) memcpy(m_pbWriteBuffer+m_nWriteBufferPos,buffer,count);
        m_nWriteBufferPos+=count;
    }
}
void CInternetFile::SetLength(ULONGLONG length) { (void)length; impl__AfxThrowNotSupportedException__YAXXZ(); }
void CInternetFile::Flush() {
    // Retail 0x22eab0 preserves pending bytes if WinInet fails or writes short.
    if (m_pbWriteBuffer && m_nWriteBufferPos) {
        DWORD written=0;
        if (!::InternetWriteFile(m_hFile,m_pbWriteBuffer,m_nWriteBufferPos,&written) || written!=m_nWriteBufferPos) impl__AfxThrowInternetException__YAX_KK_Z(m_dwContext,0);
        m_nWriteBufferPos=0;
    }
}
void CInternetFile::Close() {
    if (!m_hFile) return;
    OpenMFC_RetailCoreCall<void>(this,21);
    ::InternetCloseHandle(m_hFile);UnregisterInternetHandle(m_hFile);m_hFile=nullptr;
    free(m_pbWriteBuffer);m_pbWriteBuffer=nullptr;
    free(m_pbReadBuffer);m_pbReadBuffer=nullptr;
}
CFile* CInternetFile::Duplicate() const { impl__AfxThrowNotSupportedException__YAXXZ(); return nullptr; }
void CInternetFile::LockRange(ULONGLONG pos,ULONGLONG count) { (void)pos;(void)count;impl__AfxThrowNotSupportedException__YAXXZ(); }
void CInternetFile::UnlockRange(ULONGLONG pos,ULONGLONG count) { (void)pos;(void)count;impl__AfxThrowNotSupportedException__YAXXZ(); }
void CInternetFile::Abort() { if (m_hFile) OpenMFC_RetailCoreCall<void>(this,22);m_strFileName.Empty(); }
int CInternetFile::QueryOption(DWORD dwOption, void* lpBuffer, DWORD* pdwBufLen) const {
    if (!m_hFile) return FALSE;
    return InternetQueryOptionW(m_hFile, dwOption, lpBuffer, pdwBufLen);
}
int CInternetFile::QueryOption(DWORD dwOption, DWORD& dwValue) const {
    DWORD dwSize = sizeof(dwValue);
    return QueryOption(dwOption, &dwValue, &dwSize);
}
int CInternetFile::SetOption(DWORD dwOption, void* lpBuffer, DWORD dwBufLen, DWORD dwReserved) {
    (void)dwReserved;
    if (!m_hFile) return FALSE;
    return InternetSetOptionW(m_hFile, dwOption, lpBuffer, dwBufLen);
}
wchar_t* CInternetFile::ReadString(wchar_t* text,UINT limit) {
    // Retail 0x22f070 copies bytes without an ACP conversion, filtering CR bytes.
    if (!m_pbReadBuffer) {
        if (!SetReadBufferSize(0x1000)) return nullptr;
        DWORD read;
        if (!::InternetReadFile(m_hFile,m_pbReadBuffer,m_nReadBufferSize,&read))
            impl__AfxThrowInternetException__YAX_KK_Z(m_dwContext,0);
        m_nReadBufferBytes=read;m_nReadBufferPos=0;
    }
    UINT remaining=2*limit-2;
    auto* out=reinterpret_cast<BYTE*>(text);
    while (remaining) {
        if (m_nReadBufferPos>=m_nReadBufferBytes) {
            DWORD read;
            if (!::InternetReadFile(m_hFile,m_pbReadBuffer,m_nReadBufferSize,&read))
                impl__AfxThrowInternetException__YAX_KK_Z(m_dwContext,0);
            m_nReadBufferBytes=read;
            if (!read) {
                // Retail 0x22f15b pads an odd byte count before the wide terminator.
                memset(out,0,(remaining&1)+2);
                return out==reinterpret_cast<BYTE*>(text) ? nullptr : text;
            }
            m_nReadBufferPos=0;
        }
        const BYTE ch=m_pbReadBuffer[m_nReadBufferPos++];
        if (ch!='\r') { *out++=ch;--remaining; }
        if (ch=='\n') break;
    }
    memset(out,0,(remaining&1)+2);
    return text;
}
int CInternetFile::ReadString(CString& text) {
    // Retail 0x22f1a0 reads 127-character chunks through the buffer overload
    // at +0xd0, accumulates long lines, then removes only the final LF.
    text=L"";
    wchar_t* chunk=text.GetBuffer(128);
    wchar_t* result;
    for (;;) {
        result=OpenMFC_RetailCoreCall<wchar_t*>(this,26,chunk,UINT(128));
        text.ReleaseBuffer();
        if (!result || !chunk) break;
        const size_t length=wcslen(chunk);
        if (length<127 || chunk[length-1]==L'\n') break;
        const int offset=text.GetLength();
        if (offset>INT_MAX-128) impl__AfxThrowOleException__YAXJ_Z(E_INVALIDARG);
        chunk=text.GetBuffer(offset+128)+offset;
    }
    const int length=text.GetLength();
    wchar_t* data=text.GetBuffer(0);
    if (length && data[length-1]==L'\n') data[length-1]=0;
    text.ReleaseBuffer();
    return result || length;
}
void CInternetFile::WriteString(const wchar_t* text) {
    // Retail 0x22f000 dispatches Write (+0x88) with the original UTF-16 bytes.
    if (m_bReadMode==TRUE) impl__AfxThrowInternetException__YAX_KK_Z(m_dwContext,ERROR_INVALID_HANDLE); // retail 0x22f05e: 6
    const UINT bytes=text ? static_cast<UINT>(wcslen(text)*sizeof(wchar_t)) : 0;
    OpenMFC_RetailCoreCall<void>(this,17,text,bytes);
}
int CInternetFile::SetReadBufferSize(UINT size) {
    // Retail 0x22e750, including its UINT_MAX query/no-change case.
    if (size==UINT_MAX || size==m_nReadBufferSize) return TRUE;
    if (m_nReadBufferPos>size) return FALSE;
    if (!size) { free(m_pbReadBuffer);m_pbReadBuffer=nullptr; }
    else if (!m_pbReadBuffer) { m_pbReadBuffer=static_cast<BYTE*>(impl___2_YAPEAX_K_Z(size));m_nReadBufferPos=size; }
    else {
        UINT remaining=m_nReadBufferSize-m_nReadBufferPos;
        BYTE* old=m_pbReadBuffer;
        BYTE* data=static_cast<BYTE*>(impl___2_YAPEAX_K_Z(size));
        if (remaining && remaining<=size) { memcpy(data,old+m_nReadBufferPos,remaining);m_nReadBufferPos=0; }
        else { remaining=0;m_nReadBufferPos=size; }
        m_pbReadBuffer=data;m_nReadBufferBytes=remaining;free(old);
    }
    m_nReadBufferSize=size;return TRUE;
}
int CInternetFile::SetWriteBufferSize(UINT size) {
    // Retail 0x22e880 dispatches Flush at +0xa8 before shrinking below pending bytes.
    if (size==m_nWriteBufferSize) return TRUE;
    if (m_nWriteBufferPos>size) OpenMFC_RetailCoreCall<void>(this,21);
    BYTE* old=m_pbWriteBuffer;
    if (!size) m_pbWriteBuffer=nullptr;
    else {
        auto* data=static_cast<BYTE*>(impl___2_YAPEAX_K_Z(size));
        if (!old) m_nWriteBufferPos=0;
        else if (m_nWriteBufferPos && m_nWriteBufferPos<=size) memcpy(data,old,m_nWriteBufferPos);
        m_pbWriteBuffer=data;
    }
    free(old);m_nWriteBufferSize=size;return TRUE;
}

// === Moved from ManualThunks.cpp ===
// Symbol: ??0CInternetFile@@IEAA@PEAX0PEB_W1_KH@Z
// Retail 0x22e480: construct the full base and buffer state.
extern "C" void* MS_ABI impl___0CInternetFile__IEAA_PEAX0PEB_W1_KH_Z(
    void* pThis, HINTERNET hFile, void* p1, const wchar_t* pstrFileName,
    const wchar_t* pstrServer, DWORD_PTR dwContext, BOOL bReadMode) {
    return new(pThis) CInternetFile(hFile,p1,pstrFileName,pstrServer,dwContext,bReadMode);
}
