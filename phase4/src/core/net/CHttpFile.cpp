// CHttpFile — OpenMFC implementation.
// Sources: inetcore.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/InetcoreSupport.h"

// Symbol: ??0CHttpFile@@IEAA@PEAXPEB_W1PEAVCHttpConnection@@@Z
extern "C" void* MS_ABI impl___0CHttpFile__IEAA_PEAXPEB_W1PEAVCHttpConnection___Z(
    void* pThis, void* hFile, const wchar_t* pstrVerb, const wchar_t* pstrObjectName, CHttpConnection* pConnection) {
    return new (pThis) CHttpFile((HINTERNET)hFile, pstrVerb, pstrObjectName, pConnection);
}
// Symbol: ?AddRequestHeaders@CHttpFile@@QEAAHAEAV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@K@Z
extern "C" int MS_ABI impl__AddRequestHeaders_CHttpFile__QEAAHAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__K_Z(
    CHttpFile* pThis, CString& strHeaders, unsigned long dwFlags) {
    return pThis->AddRequestHeaders(strHeaders, dwFlags);
}
// Symbol: ?ErrorDlg@CHttpFile@@QEAAKPEAVCWnd@@KKPEAPEAX@Z
extern "C" unsigned long MS_ABI impl__ErrorDlg_CHttpFile__QEAAKPEAVCWnd__KKPEAPEAX_Z(
    CHttpFile* pThis, CWnd* pParentWnd, unsigned long dwError, unsigned long dwFlags, void** ppvData) {
    return pThis->ErrorDlg(pParentWnd, dwError, dwFlags, ppvData);
}
// Symbol: ?GetObjectW@CHttpFile@@QEBA?AV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@XZ
extern "C" CString* MS_ABI impl__GetObjectW_CHttpFile__QEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ(
    const CHttpFile* pThis, CString* pRet) {
    return new (pRet) CString(pThis->GetObjectW());
}
// Symbol: ?GetVerb@CHttpFile@@QEBA?AV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@XZ
extern "C" CString* MS_ABI impl__GetVerb_CHttpFile__QEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ(
    const CHttpFile* pThis, CString* pRet) {
    return new (pRet) CString(pThis->GetVerb());
}
// Symbol: ?GetFileURL@CHttpFile@@UEBA?AV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@XZ
extern "C" CString* MS_ABI impl__GetFileURL_CHttpFile__UEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ(
    const CHttpFile* pThis, CString* pRet) {
    return new (pRet) CString(pThis->CHttpFile::GetFileURL());
}
// Symbol: ?GetRuntimeClass@CHttpFile@@UEBAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetRuntimeClass_CHttpFile__UEBAPEAUCRuntimeClass__XZ(
    const CHttpFile* pThis) {
    (void)pThis;
    return &g_classCHttpFile;
}
// Symbol: ?GetThisClass@CHttpFile@@SAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CHttpFile__SAPEAUCRuntimeClass__XZ() {
    return &g_classCHttpFile;
}
CHttpFile::CHttpFile(HINTERNET hFile, const wchar_t* pstrVerb, const wchar_t* pstrObjectName,
                     CHttpConnection* pConnection)
    : CHttpFile(hFile, pConnection ? pConnection->GetHandle() : nullptr,
                pstrVerb, pstrObjectName, pConnection) {
}
CHttpFile::CHttpFile(HINTERNET hFile, HINTERNET hConnect,
                     const wchar_t* pstrVerb, const wchar_t* pstrObjectName,
                     CHttpConnection* pConnection)
    : CInternetFile(hFile, pstrObjectName, pConnection, TRUE),
      m_strObject(pstrObjectName ? pstrObjectName : L""),
      m_strVerb(pstrVerb ? pstrVerb : L"") {
    m_hConnection = hConnect;
}

CHttpFile::CHttpFile(HINTERNET file, HINTERNET session, const wchar_t* object,
                     const wchar_t* server, const wchar_t* verb, DWORD_PTR context)
    : CInternetFile(file, session, object, server, context, TRUE),
      m_strObject(object ? object : L""), m_strVerb(verb ? verb : L"") {
    m_hConnection = file;
}

static_assert(sizeof(CHttpFile) == 0x90 && offsetof(CHttpFile, m_strObject) == 0x80);
CHttpFile::~CHttpFile() = default;
CRuntimeClass* CHttpFile::GetRuntimeClass() const { return &g_classCHttpFile; }

int CHttpFile::AddRequestHeaders(const wchar_t* pstrHeaders, DWORD dwFlags) {
    if (!m_hFile) return FALSE;
    return HttpAddRequestHeadersW(m_hFile, pstrHeaders, (DWORD)-1, dwFlags);
}
int CHttpFile::AddRequestHeaders(CString& str, DWORD dwFlags) {
    return AddRequestHeaders((const wchar_t*)str, dwFlags);
}
int CHttpFile::SendRequest(const wchar_t* pstrHeaders, DWORD dwHeadersLen,
                            void* lpOptional, DWORD dwOptionalLen) {
    if (!HttpSendRequestW(m_hFile, pstrHeaders, dwHeadersLen, lpOptional, dwOptionalLen))
        AfxThrowInternetException(m_dwContext);
    return TRUE;
}
int CHttpFile::SendRequest(CString& strHeaders, DWORD dwHeadersLen,
                            void* lpOptional, DWORD dwOptionalLen) {
    return SendRequest((const wchar_t*)strHeaders, dwHeadersLen, lpOptional, dwOptionalLen);
}
int CHttpFile::SendRequestEx(DWORD dwTotalLen, DWORD dwFlags, DWORD_PTR dwContext) {
    if (!m_hFile) return FALSE;
    INTERNET_BUFFERS buffer = {};
    buffer.dwStructSize = sizeof(buffer);
    buffer.dwBufferTotal = dwTotalLen;
    return HttpSendRequestExW(m_hFile, &buffer, nullptr, dwFlags, dwContext);
}
int CHttpFile::EndRequest(DWORD dwFlags, LPINTERNET_BUFFERS lpBuffIn, DWORD_PTR dwContext) {
    if (!m_hFile) return FALSE;
    return HttpEndRequestW(m_hFile, lpBuffIn, dwFlags, dwContext);
}
int CHttpFile::QueryInfo(DWORD dwInfoLevel, void* lpBuffer, DWORD* pdwBufferLength,
                          DWORD* pdwIndex) {
    if (!m_hFile) return FALSE;
    return HttpQueryInfoW(m_hFile, dwInfoLevel, lpBuffer, pdwBufferLength, pdwIndex);
}
int CHttpFile::QueryInfoStatusCode(DWORD& dwStatusCode) const {
    if (!m_hFile) return FALSE;
    DWORD dwSize = sizeof(dwStatusCode);
    return HttpQueryInfoW(m_hFile, HTTP_QUERY_STATUS_CODE | HTTP_QUERY_FLAG_NUMBER,
                           &dwStatusCode, &dwSize, nullptr);
}
CString CHttpFile::GetVerb() const {
    return m_strVerb;
}
CString CHttpFile::GetObject() const {
    return m_strObject;
}
CString CHttpFile::GetObjectW() const {
    return m_strObject;
}
CString CHttpFile::GetFileURL() const {
    CString url = L"http://";
    if (m_hConnection) {
        url += m_strServerName;
        if (m_strObject.IsEmpty() || m_strObject.GetString()[0] != L'/') url += L"/";
        url += m_strObject;
    }
    return url;
}
DWORD CHttpFile::ErrorDlg(CWnd* pParentWnd, DWORD dwError, DWORD dwFlags, void** ppvData) {
    HWND hWnd = nullptr;
    if (pParentWnd) {
        hWnd = pParentWnd->GetSafeHwnd();
    }
    return InternetErrorDlg(hWnd, m_hFile, dwError, dwFlags,
                            ppvData ? (LPVOID*)ppvData : nullptr);
}
int CHttpFile::QueryInfo(DWORD dwInfoLevel, CString& str, DWORD* pdwIndex) {
    if (!m_hFile) {
        str.Empty();
        return FALSE;
    }
    DWORD chars = 0;
    if (::HttpQueryInfoW(m_hFile, dwInfoLevel, nullptr, &chars, pdwIndex)) {
        str.Empty();
        return TRUE;
    }
    if (::GetLastError() != ERROR_INSUFFICIENT_BUFFER || chars == 0) {
        str.Empty();
        return FALSE;
    }
    std::vector<wchar_t> buffer((size_t)chars + 1, L'\0');
    if (!::HttpQueryInfoW(m_hFile, dwInfoLevel, buffer.data(), &chars, pdwIndex)) {
        str.Empty();
        return FALSE;
    }
    str = buffer.data();
    return TRUE;
}
int CHttpFile::QueryInfo(DWORD dwInfoLevel, SYSTEMTIME* pSysTime, DWORD* pdwIndex) {
    if (!m_hFile || !pSysTime) return FALSE;
    DWORD cb = sizeof(SYSTEMTIME);
    memset(pSysTime, 0, sizeof(SYSTEMTIME));
    return ::HttpQueryInfoW(m_hFile, dwInfoLevel | HTTP_QUERY_FLAG_SYSTEMTIME, pSysTime, &cb, pdwIndex);
}
int CHttpFile::QueryInfoStatusCode(DWORD_PTR& dwStatusCode) const {
    dwStatusCode = 0;
    if (!m_hFile) return 0;
    DWORD dwCode = 0;
    DWORD dwSize = sizeof(DWORD);
    if (::HttpQueryInfoW(m_hFile, HTTP_QUERY_STATUS_CODE | HTTP_QUERY_FLAG_NUMBER,
                          &dwCode, &dwSize, nullptr)) {
        dwStatusCode = dwCode;
        return 1;
    }
    return 0;
}
int CHttpFile::SendRequestEx(LPINTERNET_BUFFERS lpBuffIn, LPINTERNET_BUFFERS lpBuffOut,
                              DWORD dwFlags, DWORD_PTR dwContext) {
    if (!m_hFile) return FALSE;
    return ::HttpSendRequestExW(m_hFile, lpBuffIn, lpBuffOut, dwFlags, dwContext);
}

// === Moved from ManualThunks.cpp ===
//
namespace {
inline HINTERNET HttpFileHandle(const void* pThis) {
    return static_cast<const CHttpFile*>(pThis)->m_hFile;
}
} // namespace

extern "C" int MS_ABI impl__SendRequest_CHttpFile__QEAAHPEB_WKPEAXK_Z(
    CHttpFile* pThis, const wchar_t* pstrHeaders, unsigned long dwHeadersLen,
    void* lpOptional, unsigned long dwOptionalLen);

// Symbol: ??0CHttpFile@@IEAA@PEAX0PEB_W11_K@Z
extern "C" void* MS_ABI impl___0CHttpFile__IEAA_PEAX0PEB_W11_K_Z(
    void* pThis, void* hFile, void* hSession, const wchar_t* pstrObject,
    const wchar_t* pstrServer, const wchar_t* pstrVerb, unsigned long long dwContext) {
    return new (pThis) CHttpFile(hFile, hSession, pstrObject, pstrServer, pstrVerb, dwContext);
}

// Symbol: ?AddRequestHeaders@CHttpFile@@QEAAHPEB_WKH@Z
extern "C" int MS_ABI impl__AddRequestHeaders_CHttpFile__QEAAHPEB_WKH_Z(
    void* pThis, const wchar_t* pstrHeaders, unsigned long dwFlags, int dwHeadersLen) {
    return ::HttpAddRequestHeadersW(HttpFileHandle(pThis), pstrHeaders, static_cast<DWORD>(dwHeadersLen), dwFlags);
}


// Symbol: ?QueryInfo@CHttpFile@@QEBAHKAEAKPEAK@Z
extern "C" int MS_ABI impl__QueryInfo_CHttpFile__QEBAHKAEAKPEAK_Z(
    const void* pThis, unsigned long dwInfoLevel, unsigned long* pdwResult, unsigned long* lpdwIndex) {
    DWORD size = sizeof(*pdwResult);
    return ::HttpQueryInfoW(HttpFileHandle(pThis), dwInfoLevel | HTTP_QUERY_FLAG_NUMBER, pdwResult, &size, lpdwIndex);
}


// Symbol: ?QueryInfo@CHttpFile@@QEBAHKAEAV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@PEAK@Z
extern "C" int MS_ABI impl__QueryInfo_CHttpFile__QEBAHKAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__PEAK_Z(
    const void* pThis, unsigned long dwInfoLevel, CString* pStr, unsigned long* lpdwIndex) {
    // An index counts up with every query, so the size query works on a copy.
    DWORD bytes = 0;
    DWORD index = lpdwIndex ? *lpdwIndex : 0;
    const HINTERNET request = HttpFileHandle(pThis);
    if (!::HttpQueryInfoW(request, dwInfoLevel, nullptr, &bytes, lpdwIndex ? &index : nullptr) &&
        ::GetLastError() != ERROR_INSUFFICIENT_BUFFER) return FALSE;
    std::vector<wchar_t> text(bytes / sizeof(wchar_t) + 1);
    bytes = static_cast<DWORD>(text.size() * sizeof(wchar_t));
    if (!::HttpQueryInfoW(request, dwInfoLevel, text.data(), &bytes, lpdwIndex)) return FALSE;
    text.back() = L'\0';
    *pStr = text.data();
    return TRUE;
}


// Symbol: ?QueryInfo@CHttpFile@@QEBAHKPEAU_SYSTEMTIME@@PEAK@Z
extern "C" int MS_ABI impl__QueryInfo_CHttpFile__QEBAHKPEAU_SYSTEMTIME__PEAK_Z(
    const void* pThis, unsigned long dwInfoLevel, SYSTEMTIME* pSysTime, unsigned long* lpdwIndex) {
    DWORD size = sizeof(*pSysTime);
    return ::HttpQueryInfoW(HttpFileHandle(pThis), dwInfoLevel | HTTP_QUERY_FLAG_SYSTEMTIME, pSysTime, &size, lpdwIndex);
}


// Symbol: ?QueryInfo@CHttpFile@@QEBAHKPEAXPEAK1@Z
extern "C" int MS_ABI impl__QueryInfo_CHttpFile__QEBAHKPEAXPEAK1_Z(
    const void* pThis, unsigned long dwInfoLevel, void* lpvBuffer,
    unsigned long* lpdwBufferLength, unsigned long* lpdwIndex) {
    return ::HttpQueryInfoW(HttpFileHandle(pThis), dwInfoLevel, lpvBuffer, lpdwBufferLength, lpdwIndex);
}


// Symbol: ?SendRequest@CHttpFile@@QEAAHAEAV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@PEAXK@Z
extern "C" int MS_ABI impl__SendRequest_CHttpFile__QEAAHAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__PEAXK_Z(
    void* pThis, CString* pStrHeaders, void* lpOptional, unsigned long dwOptionalLen) {
    return impl__SendRequest_CHttpFile__QEAAHPEB_WKPEAXK_Z(static_cast<CHttpFile*>(pThis), pStrHeaders->GetString(),
        static_cast<DWORD>(pStrHeaders->GetLength()), lpOptional, dwOptionalLen);
}
