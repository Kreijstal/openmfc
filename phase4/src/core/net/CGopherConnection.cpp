// CGopherConnection — OpenMFC implementation.
// Sources: inetcore.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/InetcoreSupport.h"

extern "C" void MS_ABI impl__AfxThrowInternetException__YAX_KK_Z(
    DWORD_PTR dwContext, DWORD dwError);

// Symbol: ?GetAttribute@CGopherConnection@@QEAAHAEAVCGopherLocator@@V?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@AEAV34@@Z
extern "C" int MS_ABI impl__GetAttribute_CGopherConnection__QEAAHAEAVCGopherLocator__V__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__AEAV34__Z(
    CGopherConnection* pThis, CGopherLocator* pLocator, CString* pAttributeName, CString* pValue) {
    if (!pThis || !pLocator || !pValue) return FALSE;
    DWORD length = 0;
    std::vector<wchar_t> text(1024);
    for (;;) {
        if (GopherGetAttributeW(pThis->m_hConnection, *pLocator,
                pAttributeName ? pAttributeName->GetString() : nullptr,
                reinterpret_cast<LPBYTE>(text.data()), static_cast<DWORD>(text.size()),
                &length, nullptr, pThis->m_dwContext)) {
            pValue->SetString(text.data(), static_cast<int>(wcsnlen(text.data(), text.size())));
            return TRUE;
        }
        if (GetLastError() != ERROR_INSUFFICIENT_BUFFER || length >= INT_MAX ||
            length < text.size()) return FALSE;
        text.resize(static_cast<size_t>(length) + 1);
    }
}
// Symbol: ?GetRuntimeClass@CGopherConnection@@UEBAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetRuntimeClass_CGopherConnection__UEBAPEAUCRuntimeClass__XZ(const CGopherConnection* pThis) {
    return pThis ? pThis->CGopherConnection::GetRuntimeClass() : CGopherConnection::GetThisClass();
}
// Symbol: ?GetThisClass@CGopherConnection@@SAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CGopherConnection__SAPEAUCRuntimeClass__XZ() {
    return CGopherConnection::GetThisClass();
}
// Symbol: ??0CGopherConnection@@QEAA@PEAVCInternetSession@@PEAXPEB_W_K@Z
extern "C" void* MS_ABI impl___0CGopherConnection__QEAA_PEAVCInternetSession__PEAXPEB_W_K_Z(
    void* pThis, CInternetSession* p0, void* p1, const wchar_t* p2, unsigned __int64 p3) {
    return new(pThis) CGopherConnection(p0, p1, p2, p3);
}
// Symbol: ??0CGopherConnection@@QEAA@PEAVCInternetSession@@PEB_W11_KG@Z
extern "C" void* MS_ABI impl___0CGopherConnection__QEAA_PEAVCInternetSession__PEB_W11_KG_Z(
    void* pThis, CInternetSession* p0, const wchar_t* p1, const wchar_t* p2,
    const wchar_t* p3, unsigned __int64 p4, unsigned short p5) {
    return new(pThis) CGopherConnection(p0, p1, p2, p3, p4, p5);
}
CGopherConnection::CGopherConnection(CInternetSession* pSession, HINTERNET hConnected,
                                      const wchar_t* pstrServer, DWORD_PTR dwContext)
    : CInternetConnection(pSession, pstrServer, INTERNET_DEFAULT_GOPHER_PORT, dwContext) {
    m_hConnection = hConnected;
    if (!m_hConnection && m_pSession && m_pSession->GetHandle()) {
        m_hConnection = InternetConnectW(
            m_pSession->GetHandle(),
            pstrServer,
            INTERNET_DEFAULT_GOPHER_PORT,
            nullptr,
            nullptr,
            INTERNET_SERVICE_GOPHER,
            0,
            dwContext
        );
    }
}
CGopherConnection::CGopherConnection(CInternetSession* pSession, const wchar_t* pstrServer,
                                      const wchar_t* pstrUserName, const wchar_t* pstrPassword,
                                      DWORD_PTR dwContext, INTERNET_PORT nPort)
    : CInternetConnection(pSession, pstrServer, nPort, dwContext) {
    if (!m_hConnection && m_pSession && m_pSession->GetHandle()) {
        m_hConnection = InternetConnectW(
            m_pSession->GetHandle(),
            pstrServer,
            nPort,
            pstrUserName,
            pstrPassword,
            INTERNET_SERVICE_GOPHER,
            0,
            dwContext
        );
    }
}
CGopherConnection::~CGopherConnection() {}
CGopherFile* CGopherConnection::OpenFile(GOPHER_FIND_DATAW* pFindData,
                                          const wchar_t* pstrLocator,
                                          DWORD_PTR dwContext) {
    const wchar_t* locator = pstrLocator;
    if (!locator && pFindData && pFindData->Locator[0]) locator = pFindData->Locator;
    if (!m_hConnection || !locator) return nullptr;

    HINTERNET hFile = GopherOpenFileW(m_hConnection, locator, nullptr, 0, dwContext);
    if (!hFile) return nullptr;

    CGopherLocator locatorValue;
    FillLocator_Inetcore(&locatorValue, CString(locator));
    return new CGopherFile(hFile, locatorValue, this);
}
CGopherLocator CGopherConnection::CreateLocator(const wchar_t* display, const wchar_t* selector,
                                                 DWORD type) {
    return CreateLocator(m_strServerName, display, selector, type, m_nPort);
}

CGopherLocator CGopherConnection::CreateLocator(const wchar_t* locator) {
    return CGopherLocator(locator, locator ? static_cast<DWORD>(wcslen(locator)) : 0);
}

CGopherLocator CGopherConnection::CreateLocator(const wchar_t* host, const wchar_t* display,
                                                 const wchar_t* selector, DWORD type,
                                                 INTERNET_PORT port) {
    CString value;
    if (!BuildGopherLocator(value, host, port, display, selector, type))
        AfxThrowInternetException(0);
    return CGopherLocator(value, static_cast<DWORD>(value.GetLength()));
}

CString CGopherConnection::GetLocatorType(const CGopherLocator& refLocator) {
    CString type = LocatorTypeFromApi(refLocator);
    if (!type.IsEmpty()) return type;
    CString locator = LocatorToString(&refLocator);
    if (!locator.IsEmpty()) return locator.Left(1);
    return CString();
}
CFtpFileFind* CGopherConnection::CreateFileFind(CGopherLocator* pLocator) {
    auto* pFind = new GopherFileFind(reinterpret_cast<CFtpConnection*>(this), m_dwContext);
    if (pFind && pLocator) pFind->m_strRoot = LocatorToString(pLocator);
    return pFind;
}

// Symbol: ?OpenFile@CGopherConnection@@QEAAPEAVCGopherFile@@AEAVCGopherLocator@@KPEB_W_K@Z
extern "C" CGopherFile* MS_ABI impl__OpenFile_CGopherConnection__QEAAPEAVCGopherFile__AEAVCGopherLocator__KPEB_W_K_Z(
    CGopherConnection* pThis, CGopherLocator* pLocator, DWORD dwFlags,
    const wchar_t* pstrView, DWORD_PTR dwContext) {
    if (dwContext == 1) dwContext = pThis->m_dwContext;

    HINTERNET hFile = GopherOpenFileW(
        pThis->m_hConnection,
        pLocator->m_Locator.GetString(),
        pstrView,
        dwFlags,
        dwContext);
    if (!hFile) {
        impl__AfxThrowInternetException__YAX_KK_Z(dwContext, 0);
        return nullptr;
    }

    return new CGopherFile(hFile, *pLocator, pThis);
}

