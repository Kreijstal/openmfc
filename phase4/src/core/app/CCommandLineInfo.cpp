#define OPENMFC_APPCORE_IMPL

#include "detail/CommandLineInfo.h"
#include "detail/CWinAppSupport.h"
#include "detail/RegcoreSupport.h"

namespace {
std::wstring WideToken(LPCSTR token) {
    if (!token) return {};
    const int size = ::MultiByteToWideChar(CP_ACP, 0, token, -1, nullptr, 0);
    if (!size) return {};
    std::wstring result(size, L'\0');
    ::MultiByteToWideChar(CP_ACP, 0, token, -1, result.data(), size);
    result.pop_back();
    return result;
}
}

void CCommandLineInfo::ParseFlag(LPCWSTR flag) {
    if (!flag) return;
    if (!std::wcscmp(flag, L"pt")) {
        m_nShellCommand = FilePrintTo;
    } else if (!std::wcscmp(flag, L"p")) {
        m_nShellCommand = FilePrint;
    } else if (!_wcsicmp(flag, L"Register") || !_wcsicmp(flag, L"RegServer")) {
        m_nShellCommand = AppRegister;
    } else if (!_wcsicmp(flag, L"RegisterPerUser") || !_wcsicmp(flag, L"RegServerPerUser")) {
        m_bRegisterPerUser = TRUE;
        m_nShellCommand = AppRegister;
    } else if (!_wcsicmp(flag, L"Unregister") || !_wcsicmp(flag, L"UnregServer")) {
        m_nShellCommand = AppUnregister;
    } else if (!_wcsicmp(flag, L"UnregisterPerUser") || !_wcsicmp(flag, L"UnregServerPerUser")) {
        m_bRegisterPerUser = TRUE;
        m_nShellCommand = AppUnregister;
    } else if (!_wcsnicmp(flag, L"RestartByRestartManager", 23)) {
        if (std::wcslen(flag) == 60) {
            m_strRestartIdentifier = flag + 24;
            m_nShellCommand = RestartByRestartManager;
        }
    } else {
        if (!std::wcscmp(flag, L"ddenoshow")) {
            m_nShellCommand = FileDDENoShow;
        } else if (!std::wcscmp(flag, L"dde")) {
            m_nShellCommand = FileDDE;
        } else if (!_wcsicmp(flag, L"Embedding")) {
            m_bRunEmbedded = TRUE;
            m_bShowSplash = FALSE;
        } else if (!_wcsicmp(flag, L"Automation")) {
            m_bRunAutomated = TRUE;
            m_bShowSplash = FALSE;
        } else {
            return;
        }
        impl__AfxGetModuleState__YAPEAVAFX_MODULE_STATE__XZ()->m_bUserCtrl = FALSE;
    }
}

void CCommandLineInfo::ParseArgument(LPCWSTR token) {
    if (m_strFileName.IsEmpty()) {
        m_strFileName = token;
    } else if (m_nShellCommand == FilePrintTo) {
        if (m_strPrinterName.IsEmpty()) m_strPrinterName = token;
        else if (m_strDriverName.IsEmpty()) m_strDriverName = token;
        else if (m_strPortName.IsEmpty()) m_strPortName = token;
    }
}

void CCommandLineInfo::ParseLast(BOOL last) {
    if (!last) return;
    if (m_nShellCommand == FileNew && !m_strFileName.IsEmpty()) m_nShellCommand = FileOpen;
    m_bShowSplash = !m_bRunEmbedded && !m_bRunAutomated;
}

void CCommandLineInfo::ParseParam(LPCWSTR token, BOOL flag, BOOL last) {
    if (flag) ParseFlag(token);
    else ParseArgument(token);
    ParseLast(last);
}
void CCommandLineInfo::ParseParam(LPCSTR token, BOOL flag, BOOL last) {
    CCommandLineInfo::ParseParam(WideToken(token).c_str(), flag, last);
}

// Symbol: ??0CCommandLineInfo@@QEAA@XZ
extern "C" void* MS_ABI impl___0CCommandLineInfo__QEAA_XZ(void* pThis) {
    return pThis ? ::new(pThis) CCommandLineInfo : nullptr;
}
// Symbol: ??1CCommandLineInfo@@UEAA@XZ
extern "C" void MS_ABI impl___1CCommandLineInfo__UEAA_XZ(CCommandLineInfo* pThis) {
    if (pThis) pThis->CCommandLineInfo::~CCommandLineInfo();
}
// Symbol: ?ParseParam@CCommandLineInfo@@UEAAXPEB_WHH@Z
extern "C" void MS_ABI impl__ParseParam_CCommandLineInfo__UEAAXPEB_WHH_Z(
    CCommandLineInfo* pThis, const wchar_t* pszParam, int bFlag, int bLast) {
    if (pThis) pThis->CCommandLineInfo::ParseParam(pszParam, bFlag, bLast);
}
// Symbol: ?ParseParam@CCommandLineInfo@@UEAAXPEBDHH@Z
extern "C" void MS_ABI impl__ParseParam_CCommandLineInfo__UEAAXPEBDHH_Z(
    CCommandLineInfo* pThis, const char* pszParam, int bFlag, int bLast) {
    if (pThis) pThis->CCommandLineInfo::ParseParam(pszParam, bFlag, bLast);
}
// Symbol: ?ParseParamFlag@CCommandLineInfo@@IEAAXPEBD@Z
extern "C" void MS_ABI impl__ParseParamFlag_CCommandLineInfo__IEAAXPEBD_Z(CCommandLineInfo* pThis, const char* pszParam) {
    if (pThis) pThis->ParseFlag(WideToken(pszParam).c_str());
}
// Symbol: ?ParseParamNotFlag@CCommandLineInfo@@IEAAXPEB_W@Z
extern "C" void MS_ABI impl__ParseParamNotFlag_CCommandLineInfo__IEAAXPEB_W_Z(CCommandLineInfo* pThis, const wchar_t* pszParam) {
    if (pThis) pThis->ParseArgument(pszParam);
}
// Symbol: ?ParseParamNotFlag@CCommandLineInfo@@IEAAXPEBD@Z
extern "C" void MS_ABI impl__ParseParamNotFlag_CCommandLineInfo__IEAAXPEBD_Z(CCommandLineInfo* pThis, const char* pszParam) {
    if (pThis) pThis->ParseArgument(WideToken(pszParam).c_str());
}
// Symbol: ?ParseLast@CCommandLineInfo@@IEAAXH@Z
extern "C" void MS_ABI impl__ParseLast_CCommandLineInfo__IEAAXH_Z(CCommandLineInfo* pThis, int bLast) {
    if (pThis) pThis->ParseLast(bLast);
}
