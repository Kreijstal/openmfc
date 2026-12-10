// CInternetSession — OpenMFC implementation.
// Sources: inetcore.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/InetcoreSupport.h"

// Symbol: ?GetRuntimeClass@CInternetSession@@UEBAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetRuntimeClass_CInternetSession__UEBAPEAUCRuntimeClass__XZ(
    const CInternetSession* pThis) {
    return CInternetSession::GetThisClass();
}
// Symbol: ?GetThisClass@CInternetSession@@SAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CInternetSession__SAPEAUCRuntimeClass__XZ() {
    return CInternetSession::GetThisClass();
}
// Symbol: ?OnStatusCallback@CInternetSession@@UEAAX_KKPEAXK@Z
extern "C" void MS_ABI impl__OnStatusCallback_CInternetSession__UEAAX_KKPEAXK_Z(
    CInternetSession* pThis, unsigned __int64 dwContext, unsigned long dwInternetStatus,
    void* lpvStatusInformation, unsigned long dwStatusInformationLength) {
    pThis->CInternetSession::OnStatusCallback((DWORD_PTR)dwContext, dwInternetStatus, lpvStatusInformation, dwStatusInformationLength);
}
// Symbol: ?GetCookieLength@CInternetSession@@SAKPEB_W0@Z
extern "C" unsigned long MS_ABI impl__GetCookieLength_CInternetSession__SAKPEB_W0_Z(
    const wchar_t* pstrUrl, const wchar_t* pstrCookieName) {
    return CInternetSession::GetCookieLength(pstrUrl, pstrCookieName);
}
// Symbol: ?GetCookie@CInternetSession@@SAHPEB_W0PEA_WK@Z
extern "C" int MS_ABI impl__GetCookie_CInternetSession__SAHPEB_W0PEA_WK_Z(
    const wchar_t* pstrUrl, const wchar_t* pstrCookieName, wchar_t* pstrCookieData, unsigned long dwLen) {
    return CInternetSession::GetCookie(pstrUrl, pstrCookieName, pstrCookieData, dwLen);
}
// Symbol: ?GetCookie@CInternetSession@@SAHPEB_W0AEAV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@@Z
extern "C" int MS_ABI impl__GetCookie_CInternetSession__SAHPEB_W0AEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
    const wchar_t* pstrUrl, const wchar_t* pstrCookieName, CString& strCookieData) {
    return CInternetSession::GetCookie(pstrUrl, pstrCookieName, strCookieData);
}
// Symbol: ?SetCookie@CInternetSession@@SAHPEB_W00@Z
extern "C" int MS_ABI impl__SetCookie_CInternetSession__SAHPEB_W00_Z(
    const wchar_t* pstrUrl, const wchar_t* pstrCookieName, const wchar_t* pstrCookieData) {
    return CInternetSession::SetCookie(pstrUrl, pstrCookieName, pstrCookieData);
}
CInternetSession::CInternetSession(const wchar_t* pstrAgent,
                                    DWORD_PTR dwContext,
                                    DWORD dwAccessType,
                                    const wchar_t* pstrProxyName,
                                    const wchar_t* pstrProxyBypass,
                                    DWORD dwFlags)
    : m_dwContext(dwContext), m_hSession(nullptr), m_pOldCallback(nullptr), m_bCallbackEnabled(FALSE)
{
    OpenMFC_InstallRetailVft_CInternetSession(this);
    // Retail 0x22dba5 takes the default agent from module state (+0x20).
    if (!pstrAgent) pstrAgent=*reinterpret_cast<const wchar_t**>(reinterpret_cast<BYTE*>(impl__AfxGetModuleState__YAPEAVAFX_MODULE_STATE__XZ())+0x20);

    m_hSession = InternetOpenW(pstrAgent,
                                dwAccessType,
                                pstrProxyName,
                                pstrProxyBypass,
                                dwFlags);
    if (m_hSession) {
        RegisterInternetHandle(m_hSession,this);
    } else impl__AfxThrowInternetException__YAX_KK_Z(m_dwContext,0);
}
CInternetSession::~CInternetSession() {
    Close();
}
void CInternetSession::Close() {
    if (m_bCallbackEnabled) EnableStatusCallback(FALSE);
    if (m_hSession) {
        UnregisterInternetHandle(m_hSession);
        InternetCloseHandle(m_hSession);
        m_hSession = nullptr;
    }
}
CHttpConnection* CInternetSession::GetHttpConnection(const wchar_t* pstrServer,
                                                       INTERNET_PORT nPort,
                                                       const wchar_t* pstrUserName,
                                                       const wchar_t* pstrPassword) {
    return new CHttpConnection(this, pstrServer, nPort, m_dwContext);
}
CHttpConnection* CInternetSession::GetHttpConnection(const wchar_t* pstrServer,
                                                       DWORD dwFlags,
                                                       INTERNET_PORT nPort,
                                                       const wchar_t* pstrUserName,
                                                       const wchar_t* pstrPassword) {
    return new CHttpConnection(this, pstrServer, dwFlags, nPort, m_dwContext);
}
CFtpConnection* CInternetSession::GetFtpConnection(const wchar_t* pstrServer,
                                                     const wchar_t* pstrUserName,
                                                     const wchar_t* pstrPassword,
                                                     INTERNET_PORT nPort,
                                                     int bPassive) {
    return new CFtpConnection(this, pstrServer, pstrUserName, pstrPassword,
                               m_dwContext, nPort, bPassive);
}
int CInternetSession::QueryOption(DWORD dwOption, void* lpBuffer, DWORD* pdwBufLen) const {
    if (!m_hSession) return FALSE;
    return InternetQueryOptionW(m_hSession, dwOption, lpBuffer, pdwBufLen);
}
int CInternetSession::SetOption(DWORD dwOption, void* lpBuffer, DWORD dwBufLen) {
    if (!m_hSession) return FALSE;
    return InternetSetOptionW(m_hSession, dwOption, lpBuffer, dwBufLen);
}
int CInternetSession::EnableStatusCallback(int enable) {
    // Retail 0x22e2d0 saves the previous callback once, disables with NULL.
    if (!m_hSession) return FALSE;
    if (enable && !m_bCallbackEnabled) {
        auto previous=::InternetSetStatusCallbackW(m_hSession,&WinInetStatusCallback);
        if (previous==INTERNET_INVALID_STATUS_CALLBACK) impl__AfxThrowInternetException__YAX_KK_Z(m_dwContext,0);
        m_pOldCallback=previous; m_bCallbackEnabled=TRUE;
    } else if (!enable && m_bCallbackEnabled) {
        ::InternetSetStatusCallbackW(m_hSession,nullptr); m_bCallbackEnabled=FALSE;
    }
    return TRUE;
}
CStdioFile* CInternetSession::OpenURL(const wchar_t* pstrURL, DWORD_PTR dwContext,
                                       DWORD dwFlags, const wchar_t* pstrHeaders,
                                       DWORD dwHeadersLength) {
    HINTERNET hUrl = ::InternetOpenUrlW(m_hSession, pstrURL, pstrHeaders,
                                         dwHeadersLength, dwFlags, (DWORD_PTR)dwContext);
    if (!hUrl) return nullptr;
    CHttpFile* pFile = new CHttpFile(hUrl, nullptr, L"GET", pstrURL, nullptr);
    return pFile;
}
DWORD CInternetSession::GetServiceType() const {
    DWORD bytes=0;
    ::InternetQueryOptionW(m_hSession,INTERNET_OPTION_PROXY,nullptr,&bytes);
    if (bytes<sizeof(INTERNET_PROXY_INFO)) return 0;
    std::vector<BYTE> storage(bytes);
    return ::InternetQueryOptionW(m_hSession,INTERNET_OPTION_PROXY,storage.data(),&bytes)
        ? reinterpret_cast<INTERNET_PROXY_INFO*>(storage.data())->dwAccessType : 0;
}
int CInternetSession::GetServiceTypeFromHandle(HINTERNET hConnect) {
    if (!hConnect) return 0;
    DWORD handleType = 0;
    DWORD cb = sizeof(handleType);
    if (!::InternetQueryOptionW(hConnect, INTERNET_OPTION_HANDLE_TYPE, &handleType, &cb)) {
        return 0;
    }
    switch (handleType) {
    case INTERNET_HANDLE_TYPE_CONNECT_HTTP:
    case INTERNET_HANDLE_TYPE_HTTP_REQUEST:
        return INTERNET_SERVICE_HTTP;
    case INTERNET_HANDLE_TYPE_CONNECT_FTP:
    case INTERNET_HANDLE_TYPE_FTP_FILE:
    case INTERNET_HANDLE_TYPE_FTP_FIND:
        return INTERNET_SERVICE_FTP;
    case INTERNET_HANDLE_TYPE_CONNECT_GOPHER:
        return INTERNET_SERVICE_GOPHER;
    default:
        return 0;
    }
}
int CInternetSession::GetFtpConnection(const wchar_t* pstrServer, 
                                        const wchar_t* pstrUserName,
                                        const wchar_t* pstrPassword,
                                        INTERNET_PORT nPort, int bPassive,
                                        CFtpConnection*& refConnection) {
    CInternetSession* pSession = SessionForStaticHelpers();
    refConnection = nullptr;
    if (!pSession) return 0;
    CFtpConnection* pConnection = pSession->GetFtpConnection(
        pstrServer, pstrUserName, pstrPassword, nPort, bPassive);
    if (!pConnection || !pConnection->m_hConnection) {
        delete pConnection;
        return 0;
    }
    refConnection = pConnection;
    return 1;
}
int CInternetSession::GetHttpConnection(const wchar_t* pstrServer, INTERNET_PORT nPort,
                                         const wchar_t* pstrUserName, const wchar_t* pstrPassword,
                                         CHttpConnection*& refConnection) {
    CInternetSession* pSession = SessionForStaticHelpers();
    refConnection = nullptr;
    if (!pSession) return 0;
    CHttpConnection* pConnection = pSession->GetHttpConnection(
        pstrServer, nPort, pstrUserName, pstrPassword);
    if (!pConnection || !pConnection->m_hConnection) {
        delete pConnection;
        return 0;
    }
    refConnection = pConnection;
    return 1;
}
int CInternetSession::GetHttpConnection(const wchar_t* pstrServer, DWORD dwFlags,
                                         INTERNET_PORT nPort,
                                         const wchar_t* pstrUserName, const wchar_t* pstrPassword,
                                         CHttpConnection*& refConnection) {
    CInternetSession* pSession = SessionForStaticHelpers();
    refConnection = nullptr;
    if (!pSession) return 0;
    CHttpConnection* pConnection = pSession->GetHttpConnection(
        pstrServer, dwFlags, nPort, pstrUserName, pstrPassword);
    if (!pConnection || !pConnection->m_hConnection) {
        delete pConnection;
        return 0;
    }
    refConnection = pConnection;
    return 1;
}
DWORD CInternetSession::GetCookieLength(const wchar_t* pstrUrl, const wchar_t* pstrCookieName) {
    DWORD dwLen = 0;
    InternetGetCookieW(pstrUrl, pstrCookieName, nullptr, &dwLen);
    return dwLen;
}
int CInternetSession::GetCookie(const wchar_t* pstrUrl, const wchar_t* pstrCookieName,
                                 wchar_t* pstrCookieData, DWORD dwLen) {
    DWORD actual = dwLen;
    return InternetGetCookieW(pstrUrl, pstrCookieName, pstrCookieData, &actual) ? TRUE : FALSE;
}
int CInternetSession::GetCookie(const wchar_t* pstrUrl, const wchar_t* pstrCookieName,
                                 CString& strCookieData) {
    DWORD dwLen = GetCookieLength(pstrUrl, pstrCookieName);
    if (dwLen == 0) {
        strCookieData.Empty();
        return FALSE;
    }
    std::vector<wchar_t> buf(dwLen, L'\0');
    int ok = GetCookie(pstrUrl, pstrCookieName, buf.data(), dwLen);
    if (ok) {
        strCookieData = buf.data();
    } else {
        strCookieData.Empty();
    }
    return ok;
}
int CInternetSession::SetCookie(const wchar_t* pstrUrl, const wchar_t* pstrCookieName,
                                 const wchar_t* pstrCookieData) {
    return InternetSetCookieW(pstrUrl, pstrCookieName, pstrCookieData) ? TRUE : FALSE;
}
void CInternetSession::OnStatusCallback(DWORD_PTR dwContext, DWORD dwInternetStatus,
                                        void* lpvStatusInformation, DWORD dwStatusInformationLength) {
    if (m_pOldCallback) m_pOldCallback(m_hSession,dwContext,dwInternetStatus,lpvStatusInformation,dwStatusInformationLength);
}
CGopherConnection* CInternetSession::GetGopherConnection(const wchar_t* pstrServer,
                                                          const wchar_t* pstrUserName,
                                                          const wchar_t* pstrPassword,
                                                          INTERNET_PORT nPort) {
    return new CGopherConnection(this, pstrServer, pstrUserName, pstrPassword, m_dwContext, nPort);
}

// === Moved from ManualThunks.cpp ===
// Symbol: ?QueryOption@CInternetSession@@QEBAHKAEAK@Z
// The mfc140.dll (ANSI twin) entry at RVA 0x22c8e0 initializes a four-byte
// length and queries through the session handle at retail this+0x10. --u did
// not resolve this symbol. Use OpenMFC's named member because its handle is at
// a different offset.
extern "C" int MS_ABI impl__QueryOption_CInternetSession__QEBAHKAEAK_Z(
    const CInternetSession* pThis, unsigned long dwOption, unsigned long& dwValue) {
    unsigned long dwLength = sizeof(dwValue);
    return InternetQueryOptionW(pThis->m_hSession, dwOption, &dwValue, &dwLength);
}

// Symbol: ?SetOption@CInternetSession@@QEAAHKPEAXKK@Z
// The mfc140.dll (ANSI twin) entry at RVA 0x22c8a0 rejects nonzero flags,
// passes 87 to an indirect helper, and returns FALSE; with zero flags it calls
// through another function pointer using the handle at retail this+0x10. --u
// did not resolve this symbol. The nonzero-flags helper was not identified, so
// use the corresponding Win32 invalid-parameter error while preserving the
// observed FALSE result; use OpenMFC's named member for its differently placed
// handle.
extern "C" int MS_ABI impl__SetOption_CInternetSession__QEAAHKPEAXKK_Z(
    CInternetSession* pThis, unsigned long dwOption, void* lpBuffer,
    unsigned long dwBufferLength, unsigned long dwFlags) {
    if (dwFlags != 0) {
        ::SetLastError(ERROR_INVALID_PARAMETER);
        return FALSE;
    }
    return InternetSetOptionW(pThis->m_hSession, dwOption, lpBuffer, dwBufferLength);
}

