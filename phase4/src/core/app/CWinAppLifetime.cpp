// Release Unicode x64 application registration and owned-resource teardown.
#define OPENMFC_APPCORE_IMPL
#include "detail/ModuleThreadStateSupport.h"
#include "detail/RegcoreSupport.h"
#include "detail/AppDocumentManagerState.h"
#include "detail/CWinAppSupport.h"
#include "detail/RecentFileList.h"
#include "detail/CommandLineInfo.h"
#include <cstdlib>
#include <cwchar>

extern "C" void MS_ABI impl__AfxGlobalFree__YAXPEAX_Z(void*);
extern "C" void MS_ABI impl__AfxThrowInvalidArgException__YAXXZ();
namespace {
void dispose(void* object,size_t index) {
    if(object) {
        using Delete=void* (MS_ABI*)(void*,unsigned);
        reinterpret_cast<Delete>((*reinterpret_cast<void***>(object))[index])(object,1);
    }
}
}
// Symbol: ?ReleaseTaskBarRefs@CWinApp@@QEAAXXZ
extern "C" void MS_ABI impl__ReleaseTaskBarRefs_CWinApp__QEAAXXZ(CWinApp* pThis) {
    if (!pThis) return;
    pThis->m_bTaskbarInteractionEnabled = FALSE;
    if (pThis->m_pTaskbarList) pThis->m_pTaskbarList->Release();
    if (pThis->m_pTaskbarList3) pThis->m_pTaskbarList3->Release();
    pThis->m_pTaskbarList = nullptr;
    pThis->m_pTaskbarList3 = nullptr;
}
CWinApp::CWinApp(const wchar_t* name) {
    m_pszAppName=name ? ::_wcsdup(name) : nullptr;
    auto* module=m_pModuleState;
    if(!module)impl__AfxThrowInvalidArgException__YAXXZ();
    openmfc::detail::modulethreadstate::ForModule(module)->m_pCurrentWinThread=this;
    m_hThread=::GetCurrentThread();
    m_nThreadID=::GetCurrentThreadId();
    module->m_pCurrentWinApp=this;
    m_hInstance=nullptr;m_lpCmdLine=nullptr;m_pszAppID=nullptr;
    m_pszRegistryKey=nullptr;m_pDocManager=nullptr;m_bHelpMode=FALSE;
    m_pszExeName=nullptr;m_pszHelpFilePath=nullptr;m_pszProfileName=nullptr;m_eHelpType=0;
    m_hDevMode = m_hDevNames = nullptr;
    m_hLangResourceDLL = nullptr;
    m_nWaitCursorCount = 0;
    m_hcurWaitCursorRestore = nullptr;
    m_pRecentFileList = nullptr;
    m_pDataRecoveryHandler = nullptr;
    m_pCmdInfo = nullptr;
    m_atomApp = m_atomSystemTopic = 0;
    m_nNumPreviewPages = 0;
    m_nSafetyPoolSize = 0x200;
    m_lpfnDaoTerm = nullptr;
    m_dwRestartManagerSupportFlags = 0;
    m_nAutosaveInterval = 300000;
    m_bTaskbarInteractionEnabled = TRUE;
    OSVERSIONINFOW version{};
    version.dwOSVersionInfoSize = sizeof(version);
    ::GetVersionExW(&version);
    m_bIsWindows7 = version.dwMajorVersion > 6 ||
        (version.dwMajorVersion == 6 && version.dwMinorVersion >= 1);
    m_bComInitialized = FALSE;
    m_bTaskBarInterfacesAvailable = TRUE;
    m_pTaskbarList = m_pTaskbarList3 = nullptr;
}
CWinApp::~CWinApp() {
    impl__ReleaseTaskBarRefs_CWinApp__QEAAXXZ(this);
    if (m_bComInitialized) {
        ::CoUninitialize();
        m_bComInitialized = FALSE;
    }
    dispose(m_pDocManager,1);
    delete m_pRecentFileList;
    dispose(m_pDataRecoveryHandler, 1);
    if(!impl__AfxGetModuleState__YAPEAVAFX_MODULE_STATE__XZ()->m_bDLL) {
        using namespace openmfc::detail::docmanager;
        if(staticDocumentManager) {dispose(staticDocumentManager,1);staticDocumentManager=nullptr;}
        if(staticTemplateList) {dispose(staticTemplateList,1);staticTemplateList=nullptr;}
    }
    if (m_hDevMode) impl__AfxGlobalFree__YAXPEAX_Z(m_hDevMode);
    if (m_hDevNames) impl__AfxGlobalFree__YAXPEAX_Z(m_hDevNames);
    if (m_atomApp) ::GlobalDeleteAtom(m_atomApp);
    if (m_atomSystemTopic) ::GlobalDeleteAtom(m_atomSystemTopic);
    delete ActiveCommand(this);
    if(m_pModuleState->m_lpszCurrentAppName==m_pszAppName)m_pModuleState->m_lpszCurrentAppName=nullptr;
    if(m_pModuleState->m_pCurrentWinApp==this)m_pModuleState->m_pCurrentWinApp=nullptr;
    std::free(const_cast<wchar_t*>(m_pszAppName));
    std::free(const_cast<wchar_t*>(m_pszRegistryKey));
    std::free(const_cast<wchar_t*>(m_pszExeName));
    std::free(const_cast<wchar_t*>(m_pszHelpFilePath));
    std::free(const_cast<wchar_t*>(m_pszProfileName));
    // Do not leak profile data into a later app at this address.
    g_appRuntimeStates.erase(this);
    m_hThread=nullptr;
}
// Symbol: ??0CWinApp@@QEAA@PEB_W@Z
extern "C" CWinApp* MS_ABI impl___0CWinApp__QEAA_PEB_W_Z(CWinApp* self,const wchar_t* name) {
    return ::new(self) CWinApp(name);
}
// Symbol: ??1CWinApp@@UEAA@XZ
extern "C" void MS_ABI impl___1CWinApp__UEAA_XZ(CWinApp* self) {self->CWinApp::~CWinApp();}
