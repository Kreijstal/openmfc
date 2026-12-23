// CWinApp — OpenMFC implementation.
// Sources: appcore.cpp

#define OPENMFC_APPCORE_IMPL

extern "C" int impl__AfxOleGetUserCtrl__YAHXZ();
#include "detail/CWinAppSupport.h"
#include "detail/AppProfile.h"
#include "detail/CommandLineInfo.h"
#include "detail/RecentFileList.h"
#include "detail/RecoveryHandler.h"
#include "detail/SdkVirtual.h"
#include "openmfc/afxstat_.h"
#include "detail/RegcoreSupport.h"
#include <cstdlib>
#include <memory>
#include "detail/MessageMapEntries.h"

namespace recovery = openmfc::detail::recovery;
using openmfc::detail::sdk::Callback;

extern "C" DWORD MS_ABI impl__AfxApplicationRecoveryWrapper__YAKPEAX_Z(void*);
extern "C" long MS_ABI impl__RegisterWithRestartManager_CWinApp__UEAAJPEB_WKP6AKPEAX_Z1KK_Z(
    CWinApp*, LPCWSTR, DWORD, APPLICATION_RECOVERY_CALLBACK, LPVOID, DWORD, DWORD);

extern "C" int MS_ABI impl__AfxLoadString__YAHIPEA_WI_Z(UINT, wchar_t*, UINT);

extern "C" int MS_ABI impl__Register_CWinApp__UEAAHXZ(CWinApp*);
extern "C" int MS_ABI impl__Unregister_CWinApp__UEAAHXZ(CWinApp*);
extern "C" int MS_ABI impl__AfxMessageBox__YAHIII_Z(UINT, UINT, UINT);
extern "C" int MS_ABI impl__RestartInstance_CWinApp__UEAAHXZ(CWinApp*);
extern "C" CDocument* MS_ABI impl__OpenDocumentFile_CWinApp__UEAAPEAVCDocument__PEB_W_Z(CWinApp*, LPCWSTR);
extern "C" void MS_ABI impl__OnFileNew_CWinApp__IEAAXXZ(CWinApp*);
extern "C" long MS_ABI impl__RegisterWithRestartManager_CWinApp__UEAAJHAEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
    CWinApp*, BOOL, const CString*);

// Symbol: ?GetThisClass@CWinApp@@SAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CWinApp__SAPEAUCRuntimeClass__XZ() {
    return &CWinApp::classCWinApp;
}
// CWinApp::Run - exported lifecycle implementation
// Symbol: ?Run@CWinApp@@UEAAHXZ
// Ordinal: 12613
extern "C" int MS_ABI impl__Run_CWinApp__UEAAHXZ(CWinApp* pThis) {
    return pThis->CWinApp::Run();
}
// CWinApp::InitInstance - exported lifecycle implementation
// Symbol: ?InitInstance@CWinApp@@UEAAHXZ
// Ordinal: 7726
extern "C" int MS_ABI impl__InitInstance_CWinApp__UEAAHXZ(CWinApp* pThis) {
    return pThis->CWinApp::InitInstance();
}
// CWinApp::ExitInstance - exported lifecycle implementation
// Symbol: ?ExitInstance@CWinApp@@UEAAHXZ
// Ordinal: 4455
extern "C" int MS_ABI impl__ExitInstance_CWinApp__UEAAHXZ(CWinApp* pThis) {
    return pThis->CWinApp::ExitInstance();
}

// Symbol: ?ParseCommandLine@CWinApp@@QEAAXAEAVCCommandLineInfo@@@Z
extern "C" void MS_ABI impl__ParseCommandLine_CWinApp__QEAAXAEAVCCommandLineInfo___Z(
    CWinApp* pThis, CCommandLineInfo* pInfo) {
    if (!pThis || !pInfo) return;
    auto parse = [pInfo](int count, wchar_t** args) {
        for (int i = 1; i < count; ++i) {
            LPCWSTR token = args[i];
            const BOOL flag = token[0] == L'/' || token[0] == L'-';
            pInfo->ParseParam(flag ? token + 1 : token, flag, i + 1 == count);
        }
    };
    if (__wargv) {
        parse(__argc, __wargv);
    } else {
        // Narrow CRT entry points do not always populate __wargv.
        int count = 0;
        std::unique_ptr<LPWSTR, decltype(&::LocalFree)> args(
            ::CommandLineToArgvW(::GetCommandLineW(), &count), &::LocalFree);
        if (args) parse(count, args.get());
    }
}
// Symbol: ?ProcessShellCommand@CWinApp@@QEAAHAEAVCCommandLineInfo@@@Z
extern "C" int MS_ABI impl__ProcessShellCommand_CWinApp__QEAAHAEAVCCommandLineInfo___Z(
    CWinApp* pThis, CCommandLineInfo* pInfo) {
    if (!pThis || !pInfo) return FALSE;
    switch (pInfo->m_nShellCommand) {
    case CCommandLineInfo::RestartByRestartManager: {
        const auto recover = Callback(pThis, 0x1c8,
            +[](CWinApp* app) -> BOOL { return app->m_dwRestartManagerSupportFlags & 2; });
        const auto registration = Callback(pThis, 0x1b0,
            impl__RegisterWithRestartManager_CWinApp__UEAAJHAEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z);
        registration(pThis, recover(pThis), &pInfo->m_strRestartIdentifier);
        if (Callback(pThis, 0x218, impl__RestartInstance_CWinApp__UEAAHXZ)(pThis)) return TRUE;
        [[fallthrough]];
    }
    case CCommandLineInfo::FileNew:
        if (!pThis->OnCmdMsg(0xe100, 0, nullptr, nullptr)) impl__OnFileNew_CWinApp__IEAAXXZ(pThis);
        return pThis->m_pMainWnd != nullptr;
    case CCommandLineInfo::FileOpen:
        return Callback(pThis, 0x158, impl__OpenDocumentFile_CWinApp__UEAAPEAVCDocument__PEB_W_Z)(
            pThis, pInfo->m_strFileName) != nullptr;
    case CCommandLineInfo::FilePrint:
    case CCommandLineInfo::FilePrintTo:
        pThis->m_nCmdShow = SW_HIDE;
        if (Callback(pThis, 0x158, impl__OpenDocumentFile_CWinApp__UEAAPEAVCDocument__PEB_W_Z)(
                pThis, pInfo->m_strFileName)) {
            if (!pThis->m_pMainWnd) AfxThrowInvalidArgException();
            pThis->m_pCmdInfo = pInfo;
            ::SendMessageW(pThis->m_pMainWnd->GetSafeHwnd(), WM_COMMAND, 0xe108, 0);
            pThis->m_pCmdInfo = nullptr;
        }
        return FALSE;
    case CCommandLineInfo::FileDDENoShow:
        pThis->m_pCmdInfo = reinterpret_cast<CCommandLineInfo*>(static_cast<INT_PTR>(pThis->m_nCmdShow));
        pThis->m_nCmdShow = SW_HIDE;
        return TRUE;
    case CCommandLineInfo::AppRegister:
    case CCommandLineInfo::AppUnregister:
        if (pInfo->m_nShellCommand == CCommandLineInfo::AppRegister) {
            Callback(pThis, 0x140, impl__Register_CWinApp__UEAAHXZ)(pThis);
        } else {
            const BOOL ok = Callback(pThis, 0x148, impl__Unregister_CWinApp__UEAAHXZ)(pThis);
            if (!pInfo->m_bRunEmbedded) impl__AfxMessageBox__YAHIII_Z(ok ? 0xf10b : 0xf10c, MB_OK, UINT(-1));
        }
        if (!pThis->m_pCmdInfo) {
            pThis->m_pCmdInfo = new CCommandLineInfo;
            pThis->m_pCmdInfo->m_nShellCommand = CCommandLineInfo::AppUnregister;
        }
        return FALSE;
    default:
        return TRUE;
    }
}
// Symbol: ?LoadStdProfileSettings@CWinApp@@IEAAXI@Z
extern "C" void MS_ABI impl__LoadStdProfileSettings_CWinApp__IEAAXI_Z(CWinApp* pThis, unsigned int nMaxMRU) {
    if (!pThis) return;
    if (nMaxMRU && !(pThis->m_dwPolicies & 0x20)) {
        auto* list = new CRecentFileList(0, L"Recent File List", L"File%d", nMaxMRU, 30);
        delete pThis->m_pRecentFileList;
        pThis->m_pRecentFileList = list;
        list->ReadList();
    }
    const auto read = openmfc::detail::sdk::Callback(pThis, 0x108, impl__GetProfileIntW_CWinApp__UEAAIPEB_W0H_Z);
    pThis->m_nNumPreviewPages = read(pThis, L"Settings", L"PreviewPages", 0);
}
// Symbol: ?AddToRecentFileList@CWinApp@@UEAAXPEB_W@Z
extern "C" void MS_ABI impl__AddToRecentFileList_CWinApp__UEAAXPEB_W_Z(CWinApp* pThis, const wchar_t* pathName) {
    if (!pathName) AfxThrowInvalidArgException();
    if (pThis && pThis->m_pRecentFileList)
        pThis->m_pRecentFileList->Add(pathName, pThis->m_pszAppID);
}
// Symbol: ?DelRegTree@CWinApp@@QEAAJPEAUHKEY__@@AEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@PEAVCAtlTransactionManager@4@@Z
extern "C" long MS_ABI impl__DelRegTree_CWinApp__QEAAJPEAUHKEY____AEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__PEAVCAtlTransactionManager_4__Z(
    CWinApp* pThis, HKEY hParentKey, const CString* keyName, void*) {
    (void)pThis;
    if (!hParentKey || !keyName) return ERROR_INVALID_PARAMETER;
    return ::RegDeleteTreeW(hParentKey, static_cast<const wchar_t*>(*keyName));
}
extern "C" int MS_ABI impl__DoPromptFileName_CDocManager__UEAAHAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__IKHPEAVCDocTemplate___Z(
    CDocManager*, CString*, unsigned int, unsigned long, int, CDocTemplate*);
// Symbol: ?DoPromptFileName@CWinApp@@QEAAHAEAV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@IKHPEAVCDocTemplate@@@Z
extern "C" int MS_ABI impl__DoPromptFileName_CWinApp__QEAAHAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__IKHPEAVCDocTemplate___Z(
    CWinApp* pThis, CString* fileName, unsigned int idTitle, unsigned long flags, int bOpenFileDialog, CDocTemplate* pTemplate) {
    if (!pThis || !fileName) return FALSE;
    auto* manager = static_cast<CDocManager*>(pThis->m_pDocManager);
    constexpr unsigned kPromptOffset = 15 * sizeof(void*);
    const auto prompt = manager ? openmfc::detail::sdk::Callback(manager, kPromptOffset, &impl__DoPromptFileName_CDocManager__UEAAHAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__IKHPEAVCDocTemplate___Z)
                                : &impl__DoPromptFileName_CDocManager__UEAAHAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__IKHPEAVCDocTemplate___Z;
    return prompt(manager, fileName, idTitle, flags, bOpenFileDialog, pTemplate);
}
// Symbol: ?RegisterWithRestartManager@CWinApp@@UEAAJHAEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@@Z
extern "C" long MS_ABI impl__RegisterWithRestartManager_CWinApp__UEAAJHAEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
    CWinApp* pThis, int bRegisterRecoveryCallback, const CString* restartIdentifier) {
    if (!pThis) return E_INVALIDARG;
    CString identifier(restartIdentifier ? restartIdentifier->GetString() : L"");
    if (identifier.IsEmpty()) {
        GUID guid{};
        const auto hr = ::CoCreateGuid(&guid);
        if (FAILED(hr)) return hr;
        identifier.Format(L"%08lX-%04X-%04x-%02X%02X-%02X%02X%02X%02X%02X%02X",
            guid.Data1, guid.Data2, guid.Data3, guid.Data4[0], guid.Data4[1],
            guid.Data4[2], guid.Data4[3], guid.Data4[4], guid.Data4[5], guid.Data4[6], guid.Data4[7]);
    }
    std::wstring command = pThis->m_lpCmdLine ? pThis->m_lpCmdLine : L"";
    std::wstring restart = std::wstring(L"RestartByRestartManager:") + identifier.GetString();
    if (command.find(restart) == std::wstring::npos) command += L" /" + restart;
    if (auto* handler = recovery::Current(pThis)) recovery::SetRestartIdentifier(handler, identifier);

    DWORD interval = 0;
    void* context = nullptr;
    APPLICATION_RECOVERY_CALLBACK callback = nullptr;
    if (bRegisterRecoveryCallback) {
        callback = impl__AfxApplicationRecoveryWrapper__YAKPEAX_Z;
        interval = Callback(pThis, 0x200, +[](CWinApp*) -> DWORD { return RECOVERY_DEFAULT_PING_INTERVAL; })(pThis);
        context = Callback(pThis, 0x1f8, +[](CWinApp*) -> void* { return nullptr; })(pThis);
    }
    const DWORD flags = Callback(pThis, 0x1f0, +[](CWinApp*) -> DWORD { return 0; })(pThis);
    const auto registration = Callback(pThis, 0x1a8,
        impl__RegisterWithRestartManager_CWinApp__UEAAJPEB_WKP6AKPEAX_Z1KK_Z);
    return registration(pThis, command.c_str(), flags, callback, context, interval, 0);
}
// Symbol: ?AddDocTemplate@CWinApp@@UEAAXPEAVCDocTemplate@@@Z
extern "C" void MS_ABI impl__AddDocTemplate_CWinApp__UEAAXPEAVCDocTemplate___Z(CWinApp* pThis, CDocTemplate* pTemplate) {
    if (!pThis || !pTemplate) return;
    auto& templates = g_appRuntimeStates[pThis].templates;
    if (std::find(templates.begin(), templates.end(), pTemplate) == templates.end()) {
        pTemplate->LoadTemplate();
        templates.push_back(pTemplate);
    }
}
// Symbol: ?GetFirstDocTemplatePosition@CWinApp@@QEBAPEAU__POSITION@@XZ
extern "C" void* MS_ABI impl__GetFirstDocTemplatePosition_CWinApp__QEBAPEAU__POSITION__XZ(const CWinApp* pThis) {
    if (!pThis) return nullptr;
    const auto& templates = g_appRuntimeStates[pThis].templates;
    return templates.empty() ? nullptr : reinterpret_cast<void*>(static_cast<uintptr_t>(1));
}
// Symbol: ?GetNextDocTemplate@CWinApp@@QEBAPEAVCDocTemplate@@AEAPEAU__POSITION@@@Z
extern "C" CDocTemplate* MS_ABI impl__GetNextDocTemplate_CWinApp__QEBAPEAVCDocTemplate__AEAPEAU__POSITION___Z(
    const CWinApp* pThis, void** pos) {
    if (!pThis || !pos || !*pos) return nullptr;
    const auto& templates = g_appRuntimeStates[pThis].templates;
    const uintptr_t index = reinterpret_cast<uintptr_t>(*pos) - 1;
    if (index >= templates.size()) {
        *pos = nullptr;
        return nullptr;
    }
    *pos = (index + 1 < templates.size()) ? reinterpret_cast<void*>(index + 2) : nullptr;
    return templates[index];
}
// Symbol: ?GetOpenDocumentCount@CWinApp@@QEAAHXZ
extern "C" int MS_ABI impl__GetOpenDocumentCount_CWinApp__QEAAHXZ(CWinApp* pThis) {
    if (!pThis) return 0;
    int total = 0;
    for (CDocTemplate* tpl : g_appRuntimeStates[pThis].templates) {
        total += CountTemplateDocuments(tpl);
    }
    return total;
}
// Symbol: ?OpenDocumentFile@CWinApp@@UEAAPEAVCDocument@@PEB_W@Z
extern "C" CDocument* MS_ABI impl__OpenDocumentFile_CWinApp__UEAAPEAVCDocument__PEB_W_Z(CWinApp* pThis, const wchar_t* pathName) {
    if (!pThis) return nullptr;
    return OpenWithTemplates(g_appRuntimeStates[pThis].templates, pathName, TRUE);
}
// Symbol: ?OpenDocumentFile@CWinApp@@UEAAPEAVCDocument@@PEB_WH@Z
extern "C" CDocument* MS_ABI impl__OpenDocumentFile_CWinApp__UEAAPEAVCDocument__PEB_WH_Z(
    CWinApp* pThis, const wchar_t* pathName, int bMakeVisible) {
    if (!pThis) return nullptr;
    return OpenWithTemplates(g_appRuntimeStates[pThis].templates, pathName, bMakeVisible);
}
// Symbol: ?OnFileNew@CWinApp@@IEAAXXZ
extern "C" void MS_ABI impl__OnFileNew_CWinApp__IEAAXXZ(CWinApp* pThis) {
    if (!pThis) return;
    (void)OpenWithTemplates(g_appRuntimeStates[pThis].templates, nullptr, TRUE);
}
// Symbol: ?OnFileOpen@CWinApp@@IEAAXXZ
extern "C" void MS_ABI impl__OnFileOpen_CWinApp__IEAAXXZ(CWinApp* pThis) {
    if (!pThis || !pThis->m_lpCmdLine || pThis->m_lpCmdLine[0] == L'\0') return;
    (void)OpenWithTemplates(g_appRuntimeStates[pThis].templates, pThis->m_lpCmdLine, TRUE);
}
// Symbol: ?OnOpenRecentFile@CWinApp@@IEAAHI@Z
extern "C" int MS_ABI impl__OnOpenRecentFile_CWinApp__IEAAHI_Z(CWinApp* pThis, unsigned int index) {
    const UINT item = index - kDefaultRecentFileMenuFirstId;
    auto* list = pThis ? pThis->m_pRecentFileList : nullptr;
    if (!list || item >= static_cast<UINT>(list->m_nSize)) AfxThrowInvalidArgException();
    const auto open = openmfc::detail::sdk::Callback(
        pThis, 0x158, impl__OpenDocumentFile_CWinApp__UEAAPEAVCDocument__PEB_W_Z);
    CString path = list->m_arrNames[item];
    if (!open(pThis, path.GetString())) list->Remove(item);
    return TRUE;
}
// Symbol: ?OnUpdateRecentFileMenu@CWinApp@@IEAAXPEAVCCmdUI@@@Z
extern "C" void MS_ABI impl__OnUpdateRecentFileMenu_CWinApp__IEAAXPEAVCCmdUI___Z(CWinApp* pThis, CCmdUI* pCmdUI) {
    if (!pCmdUI) AfxThrowInvalidArgException();
    if (pThis && pThis->m_pRecentFileList) pThis->m_pRecentFileList->UpdateMenu(pCmdUI);
    else pCmdUI->Enable(FALSE);
}
// Symbol: ?GetRuntimeClass@CWinApp@@UEBAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetRuntimeClass_CWinApp__UEBAPEAUCRuntimeClass__XZ(const CWinApp*) {
    return &CWinApp::classCWinApp;
}
extern "C" const AFX_MSGMAP* MS_ABI impl__GetThisMessageMap_CCmdTarget__KAPEBUAFX_MSGMAP__XZ();
namespace {
const AFX_MSGMAP messageMapCWinApp = {
    impl__GetThisMessageMap_CCmdTarget__KAPEBUAFX_MSGMAP__XZ, openmfc::message_maps::Entries(openmfc::message_maps::CWinApp)
};
}
// Symbol: ?GetThisMessageMap@CWinApp@@KAPEBUAFX_MSGMAP@@XZ
extern "C" const AFX_MSGMAP* MS_ABI impl__GetThisMessageMap_CWinApp__KAPEBUAFX_MSGMAP__XZ() {
    return &messageMapCWinApp;
}
// Symbol: ?GetMessageMap@CWinApp@@MEBAPEBUAFX_MSGMAP@@XZ
extern "C" const AFX_MSGMAP* MS_ABI impl__GetMessageMap_CWinApp__MEBAPEBUAFX_MSGMAP__XZ(const CWinApp*) {
    return &messageMapCWinApp;
}
// Symbol: ?AddDocTemplate@CWinApp@@QEAAXPEAVCDocTemplate@@@Z
extern "C" void MS_ABI impl__AddDocTemplate_CWinApp__QEAAXPEAVCDocTemplate___Z(CWinApp* pThis, CDocTemplate* pTemplate) {
    impl__AddDocTemplate_CWinApp__UEAAXPEAVCDocTemplate___Z(pThis, pTemplate);
}
// Symbol: ?CloseAllDocuments@CWinApp@@QEAAXH@Z
extern "C" void MS_ABI impl__CloseAllDocuments_CWinApp__QEAAXH_Z(CWinApp* pThis, int endSession) {
    if (!pThis) return;
    for (CDocTemplate* tpl : g_appRuntimeStates[pThis].templates) tpl->CloseAllDocuments(endSession);
}
// Symbol: ?SaveAllModified@CWinApp@@UEAAHXZ
extern "C" int MS_ABI impl__SaveAllModified_CWinApp__UEAAHXZ(CWinApp* pThis) {
    if (!pThis) return FALSE;
    for (CDocTemplate* tpl : g_appRuntimeStates[pThis].templates) {
        if (!tpl->SaveAllModified()) return FALSE;
    }
    return TRUE;
}
// Symbol: ?GetOpenDocumentCount@CWinApp@@QEAAHXZ
extern "C" int MS_ABI impl__GetOpenDocumentCount_CWinApp__QEAAHXZ(CWinApp* pThis);
// Symbol: ?CreatePrinterDC@CWinApp@@QEAAHAEAVCDC@@@Z
extern "C" int MS_ABI impl__CreatePrinterDC_CWinApp__QEAAHAEAVCDC___Z(CWinApp* pThis, CDC* dc) {
    if (!pThis || !dc) return FALSE;
    AppRuntimeState& state = g_appRuntimeStates[pThis];
    HDC hdc = ::CreateDCW(L"WINSPOOL", nullptr, nullptr, nullptr);
    if (!hdc) return FALSE;
    dc->m_hDC = hdc;
    dc->m_hAttribDC = hdc;
    (void)state;
    return TRUE;
}
// Symbol: ?DevModeChange@CWinApp@@QEAAXPEA_W@Z
extern "C" void MS_ABI impl__DevModeChange_CWinApp__QEAAXPEA_W_Z(CWinApp* pThis, wchar_t* lpDeviceName) {
    if (!pThis) return;
    if (!lpDeviceName || *lpDeviceName == L'\0') return;
    auto& state = g_appRuntimeStates[pThis];
    state.selectedPrinter = 0;
    if (state.printerDevMode) {
        ::GlobalFree(state.printerDevMode);
        state.printerDevMode = nullptr;
    }
    if (state.printerDevNames) {
        ::GlobalFree(state.printerDevNames);
        state.printerDevNames = nullptr;
    }
}
// Symbol: ?ShowAppMessageBox@CWinApp@@SAHPEAV1@PEB_WII@Z
extern "C" int MS_ABI impl__ShowAppMessageBox_CWinApp__SAHPEAV1_PEB_WII_Z(
    CWinApp* app, const wchar_t* prompt, unsigned int type, unsigned int) {
    return ::MessageBoxW(GetAppMainHwnd(app), prompt ? prompt : L"", GetAppName(app).c_str(), type);
}
// Symbol: ?DoMessageBox@CWinApp@@UEAAHPEB_WII@Z
extern "C" int MS_ABI impl__DoMessageBox_CWinApp__UEAAHPEB_WII_Z(
    CWinApp* pThis, const wchar_t* prompt, unsigned int type, unsigned int idPrompt) {
    return impl__ShowAppMessageBox_CWinApp__SAHPEAV1_PEB_WII_Z(pThis, prompt, type, idPrompt);
}
// Symbol: ?DoPrintDialog@CWinApp@@QEAA_JPEAVCPrintDialog@@@Z
extern "C" intptr_t MS_ABI impl__DoPrintDialog_CWinApp__QEAA_JPEAVCPrintDialog___Z(CWinApp*, CPrintDialog* dialog) {
    return dialog ? dialog->DoModal() : IDCANCEL;
}
// Symbol: ?DoWaitCursor@CWinApp@@UEAAXH@Z
extern "C" void MS_ABI impl__DoWaitCursor_CWinApp__UEAAXH_Z(CWinApp*, int code) {
    // 1 begins a wait, -1 ends one, 0 shows the cursor of the current state again.
    static int waits = 0;
    static HCURSOR previous = nullptr;
    waits += code;
    if (waits > 0) {
        const HCURSOR cursor = ::SetCursor(GetWaitCursorHandle());
        if (code > 0 && waits == 1) previous = cursor;
    } else {
        waits = 0;
        ::SetCursor(previous ? previous : GetArrowCursorHandle());
    }
}
// Symbol: ?EnableD2DSupport@CWinApp@@QEAAHW4D2D1_FACTORY_TYPE@@W4DWRITE_FACTORY_TYPE@@@Z
extern "C" int MS_ABI impl__EnableD2DSupport_CWinApp__QEAAHW4D2D1_FACTORY_TYPE__W4DWRITE_FACTORY_TYPE___Z(CWinApp* pThis, int, int) {
    if (!pThis) return FALSE;
    g_appRuntimeStates[pThis].d2dEnabled = true;
    return TRUE;
}
// Symbol: ?EnableShellOpen@CWinApp@@IEAAXXZ
extern "C" void MS_ABI impl__EnableShellOpen_CWinApp__IEAAXXZ(CWinApp* pThis) {
    if (pThis) g_appRuntimeStates[pThis].shellOpenEnabled = true;
}
// Symbol: ?EnableTaskbarInteraction@CWinApp@@QEAAHH@Z
extern "C" int MS_ABI impl__EnableTaskbarInteraction_CWinApp__QEAAHH_Z(CWinApp* pThis, int enable) {
    if (!pThis || AfxGetMainWnd()) return FALSE;
    pThis->m_bTaskbarInteractionEnabled = enable;
    return TRUE;
}
// Symbol: ?GetDataRecoveryHandler@CWinApp@@UEAAPEAVCDataRecoveryHandler@@XZ
extern "C" CDataRecoveryHandler* MS_ABI impl__GetDataRecoveryHandler_CWinApp__UEAAPEAVCDataRecoveryHandler__XZ(CWinApp* pThis) {
    if (!pThis) return nullptr;
    // The restart policy is sampled once, including a disabled policy.
    if (pThis->m_pDataRecoveryHandler) return pThis->m_pDataRecoveryHandler;
    const auto supportsRestart = Callback(pThis, 0x1c0,
        +[](CWinApp* app) -> BOOL { return app->m_dwRestartManagerSupportFlags & 1; });
    const auto supportsRecovery = Callback(pThis, 0x1c8,
        +[](CWinApp* app) -> BOOL { return app->m_dwRestartManagerSupportFlags & 2; });
    if (!supportsRestart(pThis) && !supportsRecovery(pThis)) return nullptr;
    pThis->m_pDataRecoveryHandler = recovery::Create(pThis->m_dwRestartManagerSupportFlags, pThis->m_nAutosaveInterval);
    return pThis->m_pDataRecoveryHandler;
}
CDataRecoveryHandler* recovery::Current(CWinApp* app) {
    return app ? Callback(app, 0x208, impl__GetDataRecoveryHandler_CWinApp__UEAAPEAVCDataRecoveryHandler__XZ)(app)
               : nullptr;
}

namespace {
template<class Interface>
Interface* AcquireTaskbarList(CWinApp& app, IUnknown*& cache) {
    if (!app.m_bIsWindows7 || !app.m_bTaskbarInteractionEnabled) return nullptr;
    if (!cache) {
        if (!app.m_bComInitialized) {
            if (FAILED(::CoInitialize(nullptr))) return nullptr;
            app.m_bComInitialized = TRUE;
        }
        ::CoCreateInstance(CLSID_TaskbarList, nullptr, CLSCTX_INPROC_SERVER, __uuidof(Interface),
                           reinterpret_cast<void**>(&cache));
    }
    return static_cast<Interface*>(cache);
}
}

// Symbol: ?GetITaskbarList@CWinApp@@QEAAPEAUITaskbarList@@XZ
extern "C" ITaskbarList* MS_ABI impl__GetITaskbarList_CWinApp__QEAAPEAUITaskbarList__XZ(CWinApp* pThis) {
    return pThis ? AcquireTaskbarList<ITaskbarList>(*pThis, pThis->m_pTaskbarList) : nullptr;
}
// Symbol: ?GetITaskbarList3@CWinApp@@QEAAPEAUITaskbarList3@@XZ
extern "C" ITaskbarList3* MS_ABI impl__GetITaskbarList3_CWinApp__QEAAPEAUITaskbarList3__XZ(CWinApp* pThis) {
    return pThis ? AcquireTaskbarList<ITaskbarList3>(*pThis, pThis->m_pTaskbarList3) : nullptr;
}
// Symbol: ?GetPrinterDeviceDefaults@CWinApp@@QEAAHPEAUtagPDW@@@Z
extern "C" int MS_ABI impl__GetPrinterDeviceDefaults_CWinApp__QEAAHPEAUtagPDW___Z(CWinApp* pThis, PRINTDLGW* pd) {
    if (!pThis || !pd) return FALSE;
    AppRuntimeState& state = g_appRuntimeStates[pThis];
    pd->hDevMode = state.printerDevMode;
    pd->hDevNames = state.printerDevNames;
    return TRUE;
}
// Symbol: ?GetSysPolicyValue@CWinApp@@QEAAHKPEAH@Z
extern "C" int MS_ABI impl__GetSysPolicyValue_CWinApp__QEAAHKPEAH_Z(CWinApp* pThis, unsigned long uiPolicy, int* value) {
    if (!value) return FALSE;
    const std::wstring appName = GetAppName(pThis);
    return ReadPolicyValueFromRegistry(appName, uiPolicy, value) ? TRUE : FALSE;
}
// Symbol: ?HideApplication@CWinApp@@QEAAXXZ
extern "C" void MS_ABI impl__HideApplication_CWinApp__QEAAXXZ(CWinApp* pThis) {
    HWND hwnd = GetAppMainHwnd(pThis);
    if (hwnd) ::ShowWindow(hwnd, SW_HIDE);
}
// Symbol: ?HtmlHelpW@CWinApp@@UEAAX_KI@Z
extern "C" void MS_ABI impl__HtmlHelpW_CWinApp__UEAAX_KI_Z(
    CWinApp* pThis, unsigned long long data, unsigned int command) {
    if (!pThis || !pThis->m_pszHelpFilePath) return;
    HWND hwnd = GetAppMainHwnd(pThis);
    using HtmlHelpFn = HWND(WINAPI*)(HWND, LPCWSTR, UINT, ULONG_PTR);
    HMODULE hhModule = ::GetModuleHandleW(L"hhctrl.ocx");
    bool owned = false;
    if (!hhModule) {
        hhModule = ::LoadLibraryW(L"hhctrl.ocx");
        owned = hhModule != nullptr;
    }
    if (!hhModule) {
        hhModule = ::LoadLibraryW(L"hhctrl.dll");
        owned = hhModule != nullptr;
    }
    if (hhModule) {
        HtmlHelpFn htmlHelp = reinterpret_cast<HtmlHelpFn>(::GetProcAddress(hhModule, "HtmlHelpW"));
        if (htmlHelp) {
            htmlHelp(hwnd, pThis->m_pszHelpFilePath, command, data);
        } else {
            pThis->WinHelpInternal(data, command);
        }
        if (owned) ::FreeLibrary(hhModule);
        return;
    }
    pThis->WinHelpInternal(data, command);
}
// Symbol: ?InitLibId@CWinApp@@UEAAXXZ
extern "C" void MS_ABI impl__InitLibId_CWinApp__UEAAXXZ(CWinApp* pThis) {
    if (!pThis) return;
    auto& state = g_appRuntimeStates[pThis];
    state.appId = GetAppName(pThis);
}
// Symbol: ?IsTaskbarInteractionEnabled@CWinApp@@UEAAHXZ
extern "C" int MS_ABI impl__IsTaskbarInteractionEnabled_CWinApp__UEAAHXZ(CWinApp* pThis) {
    return pThis && pThis->m_bIsWindows7 && pThis->m_bTaskbarInteractionEnabled;
}
// Symbol: ?IsWindows7@CWinApp@@QEAAHXZ
extern "C" int MS_ABI impl__IsWindows7_CWinApp__QEAAHXZ(CWinApp* pThis) {
    return pThis && pThis->m_bIsWindows7;
}
// Symbol: ?LoadAppLangResourceDLL@CWinApp@@UEAAPEAUHINSTANCE__@@XZ
extern "C" HINSTANCE MS_ABI impl__LoadAppLangResourceDLL_CWinApp__UEAAPEAUHINSTANCE____XZ(CWinApp*) {
    return AfxGetResourceHandle();
}
// Symbol: ?LoadSysPolicies@CWinApp@@UEAAHXZ
extern "C" int MS_ABI impl__LoadSysPolicies_CWinApp__UEAAHXZ(CWinApp* pThis) {
    if (!pThis) return FALSE;
    int policyValue = 0;
    bool hasPolicy = false;
    const std::wstring appName = GetAppName(pThis);
    for (unsigned long policy = 1; policy <= 4; ++policy) {
        if (ReadPolicyValueFromRegistry(appName, policy, &policyValue)) {
            hasPolicy = true;
        }
    }
    return hasPolicy ? TRUE : FALSE;
}
// Symbol: ?OnAppExit@CWinApp@@IEAAXXZ
extern "C" void MS_ABI impl__OnAppExit_CWinApp__IEAAXXZ(CWinApp* pThis) {
    // The same as closing the main window, so documents can be saved first.
    if (pThis && pThis->m_pMainWnd) pThis->m_pMainWnd->SendMessage(WM_CLOSE);
}
// Symbol: ?OnContextHelp@CWinApp@@IEAAXXZ
extern "C" void MS_ABI impl__OnContextHelp_CWinApp__IEAAXXZ(CWinApp* pThis) {
    if (!pThis) return;
    impl__OnHelp_CWinApp__IEAAXXZ(pThis);
}
// Symbol: ?OnDDECommand@CWinApp@@UEAAHPEA_W@Z
extern "C" int MS_ABI impl__OnDDECommand_CWinApp__UEAAHPEA_W_Z(CWinApp* pThis, wchar_t* command) {
    if (!pThis || !command) return FALSE;
    auto& state = g_appRuntimeStates[pThis];
    if (!state.shellOpenEnabled) return FALSE;
    return command[0] != L'\0' ? TRUE : FALSE;
}
// Symbol: ?OnFilePrintSetup@CWinApp@@IEAAXXZ
extern "C" void MS_ABI impl__OnFilePrintSetup_CWinApp__IEAAXXZ(CWinApp* pThis) {
    CPrintDialog dialog(TRUE);
    (void)impl__DoPrintDialog_CWinApp__QEAA_JPEAVCPrintDialog___Z(pThis, &dialog);
}
// Symbol: ?OnHelp@CWinApp@@IEAAXXZ
extern "C" void MS_ABI impl__OnHelp_CWinApp__IEAAXXZ(CWinApp* pThis) {
    if (pThis && pThis->m_pszHelpFilePath) ::ShellExecuteW(GetAppMainHwnd(pThis), L"open", pThis->m_pszHelpFilePath, nullptr, nullptr, SW_SHOWNORMAL);
}
// Symbol: ?OnHelpFinder@CWinApp@@IEAAXXZ
extern "C" void MS_ABI impl__OnHelpFinder_CWinApp__IEAAXXZ(CWinApp* pThis) {
    impl__OnHelp_CWinApp__IEAAXXZ(pThis);
}
// Symbol: ?OnHelpIndex@CWinApp@@IEAAXXZ
extern "C" void MS_ABI impl__OnHelpIndex_CWinApp__IEAAXXZ(CWinApp* pThis) {
    impl__OnHelp_CWinApp__IEAAXXZ(pThis);
}
// Symbol: ?OnHelpUsing@CWinApp@@IEAAXXZ
extern "C" void MS_ABI impl__OnHelpUsing_CWinApp__IEAAXXZ(CWinApp* pThis) {
    impl__OnHelp_CWinApp__IEAAXXZ(pThis);
}
// Symbol: ?OnIdle@CWinApp@@UEAAHJ@Z
extern "C" int MS_ABI impl__OnIdle_CWinApp__UEAAHJ_Z(CWinApp* pThis, long count) {
    if (!pThis) return FALSE;
    if (count <= 1) pThis->CWinThread::OnIdle(count);
    if (count <= 0) {
        auto* position = impl__GetFirstDocTemplatePosition_CWinApp__QEBAPEAU__POSITION__XZ(pThis);
        while (position) {
            auto* docTemplate = impl__GetNextDocTemplate_CWinApp__QEBAPEAVCDocTemplate__AEAPEAU__POSITION___Z(
                pThis, &position);
            if (docTemplate) docTemplate->OnIdle();
        }
        if (auto* handler = recovery::Current(pThis)) recovery::SetSaveOnIdle(handler, FALSE);
    }
    return count < 1;
}
// Symbol: ?ProcessWndProcException@CWinApp@@UEAA_JPEAVCException@@PEBUtagMSG@@@Z
extern "C" intptr_t MS_ABI impl__ProcessWndProcException_CWinApp__UEAA_JPEAVCException__PEBUtagMSG___Z(
    CWinApp*, CException* exception, const MSG*) {
    if (exception) {
        wchar_t buffer[512] = {};
        exception->GetErrorMessage(buffer, 512, nullptr);
        if (buffer[0] != L'\0') ::MessageBoxW(nullptr, buffer, L"OpenMFC", MB_OK | MB_ICONERROR);
    }
    return 0;
}
// Symbol: ?Register@CWinApp@@UEAAHXZ
extern "C" int MS_ABI impl__Register_CWinApp__UEAAHXZ(CWinApp* pThis) {
    // The base registration hook (mfc140u RVA 0x3a60) succeeds unconditionally.
    return TRUE;
}
// Symbol: ?RegisterShellFileTypes@CWinApp@@IEAAXH@Z
extern "C" void MS_ABI impl__RegisterShellFileTypes_CWinApp__IEAAXH_Z(CWinApp* pThis, int) {
    if (pThis) g_appRuntimeStates[pThis].shellOpenEnabled = true;
}
// Symbol: ?RegisterWithRestartManager@CWinApp@@UEAAJPEB_WKP6AKPEAX@Z1KK@Z
extern "C" long MS_ABI impl__RegisterWithRestartManager_CWinApp__UEAAJPEB_WKP6AKPEAX_Z1KK_Z(
    CWinApp*, LPCWSTR command, DWORD flags, APPLICATION_RECOVERY_CALLBACK callback,
    LPVOID context, DWORD interval, DWORD callbackFlags) {
    const auto hr = ::RegisterApplicationRestart(command, flags);
    if (hr != S_OK || !callback) return hr;
    return ::RegisterApplicationRecoveryCallback(callback, context, interval, callbackFlags);
}
// Symbol: ?RestartInstance@CWinApp@@UEAAHXZ
extern "C" int MS_ABI impl__RestartInstance_CWinApp__UEAAHXZ(CWinApp* pThis) {
    auto* handler = recovery::Current(pThis);
    return handler && recovery::Restart(handler);
}
namespace {
BOOL ConsumeOleSwitch(CWinApp* app, LPCWSTR option) {
    if (!app || !app->m_lpCmdLine) return FALSE;
    const auto length = std::wcslen(option);
    for (auto* p = app->m_lpCmdLine; *p; ++p) {
        if ((*p != L'/' && *p != L'-') || std::wcsncmp(p + 1, option, length)) continue;
        const auto* rest = p + length + 1;
        std::wmemmove(p, rest, std::wcslen(rest) + 1);
        impl__AfxGetModuleState__YAPEAVAFX_MODULE_STATE__XZ()->m_bUserCtrl = FALSE;
        return TRUE;
    }
    return FALSE;
}
}

// Symbol: ?RunAutomated@CWinApp@@QEAAHXZ
extern "C" int MS_ABI impl__RunAutomated_CWinApp__QEAAHXZ(CWinApp* pThis) {
    return ConsumeOleSwitch(pThis, L"Automation");
}
// Symbol: ?RunEmbedded@CWinApp@@QEAAHXZ
extern "C" int MS_ABI impl__RunEmbedded_CWinApp__QEAAHXZ(CWinApp* pThis) {
    return ConsumeOleSwitch(pThis, L"Embedding");
}
// Symbol: ?SaveStdProfileSettings@CWinApp@@IEAAXXZ
extern "C" void MS_ABI impl__SaveStdProfileSettings_CWinApp__IEAAXXZ(CWinApp* pThis) {
    if (!pThis) return;
    if (pThis->m_pRecentFileList) pThis->m_pRecentFileList->WriteList();
    if (pThis->m_nNumPreviewPages) {
        const auto write = openmfc::detail::sdk::Callback(pThis, 0x110, impl__WriteProfileInt_CWinApp__UEAAHPEB_W0H_Z);
        write(pThis, L"Settings", L"PreviewPages", pThis->m_nNumPreviewPages);
    }
}
// Symbol: ?SelectPrinter@CWinApp@@QEAAXPEAX0H@Z
extern "C" void MS_ABI impl__SelectPrinter_CWinApp__QEAAXPEAX0H_Z(CWinApp* pThis, void* devNames, void* devMode, int) {
    if (!pThis) return;
    AppRuntimeState& state = g_appRuntimeStates[pThis];
    state.printerDevNames = static_cast<HGLOBAL>(devNames);
    state.printerDevMode = static_cast<HGLOBAL>(devMode);
}
extern "C" const wchar_t* OpenMfcCurrentAppID() {
    auto* app = AfxGetApp();
    return app ? app->m_pszAppID : nullptr;
}
// Symbol: ?SetAppID@CWinApp@@IEAAXPEB_W@Z
extern "C" void MS_ABI impl__SetAppID_CWinApp__IEAAXPEB_W_Z(CWinApp* pThis, const wchar_t* appId) {
    if (!pThis) return;
    if (auto* shell = ::GetModuleHandleW(L"shell32.dll")) {
        using SetID = HRESULT (WINAPI*)(PCWSTR);
        auto set = reinterpret_cast<SetID>(::GetProcAddress(shell, "SetCurrentProcessExplicitAppUserModelID"));
        if (set) {
            pThis->m_pszAppID = appId;
            set(appId);
        }
    }
}
namespace {
wchar_t* DuplicateAppName(LPCWSTR value) {
    auto* copy = ::_wcsdup(value);
    if (!copy) AfxThrowMemoryException();
    return copy;
}
}

// Symbol: ?SetCurrentHandles@CWinApp@@QEAAXXZ
extern "C" void MS_ABI impl__SetCurrentHandles_CWinApp__QEAAXXZ(CWinApp* pThis) {
    if (!pThis) return;
    auto* module = pThis->m_pModuleState;
    if (!module) AfxThrowInvalidArgException();
    module->m_hCurrentInstanceHandle = pThis->m_hInstance;
    module->m_hCurrentResourceHandle = pThis->m_hInstance;

    wchar_t file[MAX_PATH];
    const DWORD n = ::GetModuleFileNameW(pThis->m_hInstance, file, MAX_PATH);
    if (!n || n == MAX_PATH) AfxThrowInvalidArgException();
    auto* leaf = std::wcsrchr(file, L'\\');
    leaf = leaf ? leaf + 1 : file;
    if (auto* extension = std::wcsrchr(leaf, L'.')) *extension = 0;
    if (!pThis->m_pszExeName) pThis->m_pszExeName = DuplicateAppName(leaf);

    wchar_t text[256];
    if (!pThis->m_pszAppName) {
        const auto* name = impl__AfxLoadString__YAHIPEA_WI_Z(0xe000, text, 256) ? text : pThis->m_pszExeName;
        pThis->m_pszAppName = DuplicateAppName(name);
    }
    if (!pThis->m_pszAppID) {
        auto& id = g_appRuntimeStates[pThis].appId;
        if (impl__AfxLoadString__YAHIPEA_WI_Z(0xe006, text, 256)) id = text;
        pThis->m_pszAppID = id.c_str();
    }
    module->m_lpszCurrentAppName = pThis->m_pszAppName;
    if (!pThis->m_pszHelpFilePath) {
        const auto path = std::wstring(file) + (pThis->m_eHelpType == 1 ? L".CHM" : L".HLP");
        pThis->m_pszHelpFilePath = DuplicateAppName(path.c_str());
    }
    if (!pThis->m_pszProfileName) {
        const auto path = std::wstring(leaf) + L".INI";
        pThis->m_pszProfileName = DuplicateAppName(path.c_str());
    }
}
// Symbol: ?SetRegistryKey@CWinApp@@IEAAXPEB_W@Z
extern "C" void MS_ABI impl__SetRegistryKey_CWinApp__IEAAXPEB_W_Z(CWinApp* pThis, const wchar_t* key) {
    if (!pThis) return;
    if (!key) AfxThrowInvalidArgException();
    if (!pThis->m_pszAppName) impl__SetCurrentHandles_CWinApp__QEAAXXZ(pThis);
    auto* registry = DuplicateAppName(key);
    auto* profile = ::_wcsdup(pThis->m_pszAppName);
    if (!profile) {
        std::free(registry);
        AfxThrowMemoryException();
    }
    std::free(const_cast<wchar_t*>(pThis->m_pszRegistryKey));
    std::free(const_cast<wchar_t*>(pThis->m_pszProfileName));
    pThis->m_pszRegistryKey = registry;
    pThis->m_pszProfileName = profile;
}
// Symbol: ?SetRegistryKey@CWinApp@@IEAAXI@Z
extern "C" void MS_ABI impl__SetRegistryKey_CWinApp__IEAAXI_Z(CWinApp* pThis, unsigned int id) {
    wchar_t name[256]{};
    impl__AfxLoadString__YAHIPEA_WI_Z(id, name, 256);
    impl__SetRegistryKey_CWinApp__IEAAXPEB_W_Z(pThis, name);
}
// Symbol: ?Unregister@CWinApp@@UEAAHXZ
extern "C" int MS_ABI impl__Unregister_CWinApp__UEAAHXZ(CWinApp* pThis) {
    if (!pThis) return FALSE;
    auto& state = g_appRuntimeStates[pThis];
    state.shellOpenEnabled = false;
    state.selectedPrinter = 0;
    if (state.printerDevMode) {
        ::GlobalFree(state.printerDevMode);
        state.printerDevMode = nullptr;
    }
    if (state.printerDevNames) {
        ::GlobalFree(state.printerDevNames);
        state.printerDevNames = nullptr;
    }
    impl__UnregisterShellFileTypes_CWinApp__IEAAXXZ(pThis);
    impl__ReleaseTaskBarRefs_CWinApp__QEAAXXZ(pThis);
    return TRUE;
}
// Symbol: ?UnregisterShellFileTypes@CWinApp@@IEAAXXZ
extern "C" void MS_ABI impl__UnregisterShellFileTypes_CWinApp__IEAAXXZ(CWinApp* pThis) {
    if (pThis) g_appRuntimeStates[pThis].shellOpenEnabled = false;
}
// Symbol: ?UpdatePrinterSelection@CWinApp@@IEAAXH@Z
extern "C" void MS_ABI impl__UpdatePrinterSelection_CWinApp__IEAAXH_Z(CWinApp* pThis, int nMode) {
    if (!pThis) return;
    auto& state = g_appRuntimeStates[pThis];
    state.selectedPrinter = nMode;
    if (nMode == 0) {
        if (state.printerDevMode) {
            ::GlobalFree(state.printerDevMode);
            state.printerDevMode = nullptr;
        }
        if (state.printerDevNames) {
            ::GlobalFree(state.printerDevNames);
            state.printerDevNames = nullptr;
        }
    }
}
// Symbol: ?WinHelpInternal@CWinApp@@UEAAX_KI@Z
extern "C" void MS_ABI impl__WinHelpInternal_CWinApp__UEAAX_KI_Z(CWinApp* pThis, unsigned long long data, unsigned int command) {
    if (pThis && pThis->m_pszHelpFilePath) ::WinHelpW(GetAppMainHwnd(pThis), pThis->m_pszHelpFilePath, command, static_cast<ULONG_PTR>(data));
}
// Symbol: ?WinHelpW@CWinApp@@UEAAX_KI@Z
extern "C" void MS_ABI impl__WinHelpW_CWinApp__UEAAX_KI_Z(CWinApp* pThis, unsigned long long data, unsigned int command) {
    pThis->WinHelpInternal(data, command);
}
// Symbol: ?ApplicationRecoveryCallback@CWinApp@@UEAAKPEAX@Z
extern "C" unsigned long MS_ABI impl__ApplicationRecoveryCallback_CWinApp__UEAAKPEAX_Z(CWinApp* pThis, void* pContext) {
    BOOL cancelled = FALSE;
    if (SUCCEEDED(::ApplicationRecoveryInProgress(&cancelled)) && !cancelled) {
        auto* handler = recovery::Current(pThis);
        ::ApplicationRecoveryFinished(!handler || recovery::SaveDocuments(handler));
    }
    return 0;
}

BOOL CWinApp::OnIdle(LONG count) {
    return impl__OnIdle_CWinApp__UEAAHJ_Z(this, count);
}

int CWinApp::InitApplication() {
    LoadSysPolicies();
    return TRUE;
}
BOOL CWinApp::InitInstance() {
    return TRUE;
}
int CWinApp::ExitInstance() {
    const auto* info = ActiveCommand(this);
    if (!m_pModuleState->m_bDLL && (!info || (info->m_nShellCommand != CCommandLineInfo::AppRegister &&
            info->m_nShellCommand != CCommandLineInfo::AppUnregister)))
        impl__SaveStdProfileSettings_CWinApp__IEAAXXZ(this);
    if (m_lpfnDaoTerm) m_lpfnDaoTerm();
    if (m_hLangResourceDLL) {
        ::FreeLibrary(m_hLangResourceDLL);
        m_hLangResourceDLL = nullptr;
    }
    return CWinThread::ExitInstance();
}
int CWinApp::Run() {
    // Without a main window, or under an OLE client that keeps the
    // application alive, there is nothing to run for.
    if (!m_pMainWnd && impl__AfxOleGetUserCtrl__YAHXZ()) ::PostQuitMessage(0);
    return CWinThread::Run();
}
