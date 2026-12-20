// CWinAppEx — OpenMFC implementation.
// Sources: mfccore.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/MfccoreSupport.h"
#include "detail/MenuTearOffSupport.h"

extern "C" unsigned int MS_ABI impl__GetViewDblClickCommand_CMouseManager__QEBAIH_Z(
    const void* pThis, int viewId);
extern "C" int MS_ABI impl__InvokeTool_CUserToolsManager__QEAAHI_Z(
    void* pThis, unsigned int commandId);
extern "C" CWinThread* MS_ABI impl__AfxGetThread__YAPEAVCWinThread__XZ();
extern "C" CFrameWnd* MS_ABI impl__GetTopLevelFrame_CWnd__QEBAPEAVCFrameWnd__XZ(
    const CWnd* pThis);
extern "C" void* impl__afxUserToolsManager__3PEAVCUserToolsManager__EA;
extern "C" void* impl__g_pTopLevelFrame__3PEAVCFrameWnd__EA;
extern void* g_pAfxMouseManager;

extern "C" void* impl__afxKeyboardManager__3PEAVCKeyboardManager__EA;
extern "C" void* impl__afxShellManager__3PEAVCShellManager__EA;
extern "C" void* MS_ABI impl__CreateObject_CMouseManager__SAPEAVCObject__XZ();

static_assert(sizeof(CWinAppEx) == 0x1c8);
static_assert(offsetof(CWinAppEx, m_bLoadUserToolbars) == 0x178);
static_assert(offsetof(CWinAppEx, m_strRegSection) == 0x180);
static_assert(offsetof(CWinAppEx, m_bShellManagerAutocreated) == 0x19c);
static_assert(offsetof(CWinAppEx, m_bResourceSmartUpdate) == 0x1bc);
static_assert(offsetof(CWinAppEx, m_iSavedVersionMajor) == 0x1c0);

CContextMenuManager* CWinAppEx::m_pContextMenuManager = nullptr;
CTooltipManager* CWinAppEx::m_pTooltipManager = nullptr;

// Symbol: ??0CWinAppEx@@QEAA@H@Z
extern "C" void* MS_ABI impl___0CWinAppEx__QEAA_H_Z(void* pThis, int smart) { return new (pThis) CWinAppEx(smart); }
// Symbol: ??1CWinAppEx@@UEAA@XZ
extern "C" void MS_ABI impl___1CWinAppEx__UEAA_XZ(CWinAppEx* pThis) { if (pThis) pThis->CWinAppEx::~CWinAppEx(); }
// Symbol: ?InitContextMenuManager@CWinAppEx@@QEAAHXZ
extern "C" int MS_ABI impl__InitContextMenuManager_CWinAppEx__QEAAHXZ(CWinAppEx* pThis) { return pThis ? pThis->InitContextMenuManager() : FALSE; }
// Symbol: ?InitKeyboardManager@CWinAppEx@@QEAAHXZ
extern "C" int MS_ABI impl__InitKeyboardManager_CWinAppEx__QEAAHXZ(CWinAppEx* pThis) { return pThis ? pThis->InitKeyboardManager() : FALSE; }
// Symbol: ?InitTooltipManager@CWinAppEx@@QEAAHXZ
extern "C" int MS_ABI impl__InitTooltipManager_CWinAppEx__QEAAHXZ(CWinAppEx* pThis) { return pThis ? pThis->InitTooltipManager() : FALSE; }
// Symbol: ?GetContextMenuManager@CWinAppEx@@QEAAPEAVCContextMenuManager@@XZ
extern "C" CContextMenuManager* MS_ABI impl__GetContextMenuManager_CWinAppEx__QEAAPEAVCContextMenuManager__XZ(CWinAppEx* pThis) { return pThis ? pThis->GetContextMenuManager() : nullptr; }
// Symbol: ?GetKeyboardManager@CWinAppEx@@QEAAPEAVCKeyboardManager@@XZ
extern "C" CKeyboardManager* MS_ABI impl__GetKeyboardManager_CWinAppEx__QEAAPEAVCKeyboardManager__XZ(CWinAppEx* pThis) { return pThis ? pThis->GetKeyboardManager() : nullptr; }
// Symbol: ?GetTooltipManager@CWinAppEx@@QEAAPEAVCTooltipManager@@XZ
extern "C" CTooltipManager* MS_ABI impl__GetTooltipManager_CWinAppEx__QEAAPEAVCTooltipManager__XZ(CWinAppEx* pThis) { return pThis ? pThis->GetTooltipManager() : nullptr; }
// Symbol: ?GetDataVersion@CWinAppEx@@QEBAHXZ
extern "C" int MS_ABI impl__GetDataVersion_CWinAppEx__QEBAHXZ(const CWinAppEx* pThis) { return pThis ? pThis->GetDataVersion() : 0; }
// Symbol: ?SetRegistryBase@CWinAppEx@@QEAAPEB_WPEB_W@Z
extern "C" const wchar_t* MS_ABI impl__SetRegistryBase_CWinAppEx__QEAAPEB_WPEB_W_Z(CWinAppEx* pThis, const wchar_t* section) { return pThis ? pThis->SetRegistryBase(section) : nullptr; }
// Symbol: ?GetRegSectionPath@CWinAppEx@@QEAA?AV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@PEB_W@Z
extern "C" CString* MS_ABI impl__GetRegSectionPath_CWinAppEx__QEAA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__PEB_W_Z(CWinAppEx* pThis, CString* ret, const wchar_t* add) { return new (ret) CString(pThis ? pThis->GetRegSectionPath(add) : CString()); }
// Symbol: ?GetInt@CWinAppEx@@QEAAHPEB_WH@Z
extern "C" int MS_ABI impl__GetInt_CWinAppEx__QEAAHPEB_WH_Z(CWinAppEx* pThis, const wchar_t* entry, int defVal) { return pThis ? pThis->GetInt(entry, defVal) : defVal; }
// Symbol: ?WriteInt@CWinAppEx@@QEAAHPEB_WH@Z
extern "C" int MS_ABI impl__WriteInt_CWinAppEx__QEAAHPEB_WH_Z(CWinAppEx* pThis, const wchar_t* entry, int value) { return pThis ? pThis->WriteInt(entry, value) : FALSE; }
// Symbol: ?GetString@CWinAppEx@@QEAA?AV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@PEB_W0@Z
extern "C" CString* MS_ABI impl__GetString_CWinAppEx__QEAA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__PEB_W0_Z(CWinAppEx* pThis, CString* ret, const wchar_t* entry, const wchar_t* defVal) { return new (ret) CString(pThis ? pThis->GetString(entry, defVal) : CString(defVal ? defVal : L"")); }
// Symbol: ?GetSectionString@CWinAppEx@@QEAA?AV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@PEB_W00@Z
extern "C" CString* MS_ABI impl__GetSectionString_CWinAppEx__QEAA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__PEB_W00_Z(
    CWinAppEx* pThis, CString* ret, const wchar_t* section, const wchar_t* entry, const wchar_t* defVal) {
    if (!pThis) {
        return new (ret) CString(defVal ? defVal : L"");
    }
    auto& state = g_winAppExStates[pThis];
    auto it = state.strings.find(AppEntryKey(section, entry));
    return new (ret) CString(it == state.strings.end() ? CString(defVal ? defVal : L"") : it->second);
}
// Symbol: ?WriteString@CWinAppEx@@QEAAHPEB_W0@Z
extern "C" int MS_ABI impl__WriteString_CWinAppEx__QEAAHPEB_W0_Z(CWinAppEx* pThis, const wchar_t* entry, const wchar_t* value) { return pThis ? pThis->WriteString(entry, value) : FALSE; }
// Symbol: ?LoadState@CWinAppEx@@UEAAHPEB_WPEAVCFrameImpl@@@Z
extern "C" int MS_ABI impl__LoadState_CWinAppEx__UEAAHPEB_WPEAVCFrameImpl___Z(CWinAppEx* pThis, const wchar_t* section, void* frame) { return pThis ? pThis->CWinAppEx::LoadState(section, frame) : FALSE; }
// Symbol: ?SaveState@CWinAppEx@@UEAAHPEB_WPEAVCFrameImpl@@@Z
extern "C" int MS_ABI impl__SaveState_CWinAppEx__UEAAHPEB_WPEAVCFrameImpl___Z(CWinAppEx* pThis, const wchar_t* section, void* frame) { return pThis ? pThis->CWinAppEx::SaveState(section, frame) : FALSE; }
// Symbol: ?CleanState@CWinAppEx@@UEAAHPEB_W@Z
extern "C" int MS_ABI impl__CleanState_CWinAppEx__UEAAHPEB_W_Z(CWinAppEx* pThis, const wchar_t* section) { return pThis ? pThis->CWinAppEx::CleanState(section) : FALSE; }
// Symbol: ?IsStateExists@CWinAppEx@@QEAAHPEB_W@Z
extern "C" int MS_ABI impl__IsStateExists_CWinAppEx__QEAAHPEB_W_Z(CWinAppEx* pThis, const wchar_t* section) { return pThis ? pThis->IsStateExists(section) : FALSE; }
// Symbol: ?ExitInstance@CWinAppEx@@UEAAHXZ
extern "C" int MS_ABI impl__ExitInstance_CWinAppEx__UEAAHXZ(CWinAppEx* pThis) { return pThis ? pThis->CWinAppEx::ExitInstance() : 0; }
// Symbol: ?GetRuntimeClass@CWinAppEx@@UEBAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetRuntimeClass_CWinAppEx__UEBAPEAUCRuntimeClass__XZ(const CWinAppEx*) {
    return &CWinAppEx::classCWinAppEx;
}
// Symbol: ?GetThisClass@CWinAppEx@@SAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CWinAppEx__SAPEAUCRuntimeClass__XZ() {
    return &CWinAppEx::classCWinAppEx;
}
// Symbol: ?GetBinary@CWinAppEx@@QEAAHPEB_WPEAPEAEPEAI@Z
extern "C" int MS_ABI impl__GetBinary_CWinAppEx__QEAAHPEB_WPEAPEAEPEAI_Z(
    CWinAppEx* pThis, const wchar_t* entry, unsigned char** data, unsigned int* bytes) {
    if (data) *data = nullptr;
    if (bytes) *bytes = 0;
    if (!pThis || !entry || !data || !bytes) return FALSE;
    auto& binaries = g_winAppExStates[pThis].binaries;
    const std::wstring section = CurrentAppExSection(pThis);
    auto it = binaries.find(AppEntryKey(section.c_str(), entry));
    if (it == binaries.end()) return FALSE;
    const std::vector<unsigned char>& blob = it->second;
    unsigned char* copy = new (std::nothrow) unsigned char[blob.size()];
    if (!copy && !blob.empty()) return FALSE;
    if (!blob.empty()) std::memcpy(copy, blob.data(), blob.size());
    *data = copy;
    *bytes = static_cast<unsigned int>(blob.size());
    return TRUE;
}
// Symbol: ?WriteBinary@CWinAppEx@@QEAAHPEB_WPEAEI@Z
extern "C" int MS_ABI impl__WriteBinary_CWinAppEx__QEAAHPEB_WPEAEI_Z(
    CWinAppEx* pThis, const wchar_t* entry, unsigned char* data, unsigned int bytes) {
    if (!pThis || !entry) return FALSE;
    std::vector<unsigned char> blob;
    if (data && bytes != 0) blob.assign(data, data + bytes);
    const std::wstring section = CurrentAppExSection(pThis);
    g_winAppExStates[pThis].binaries[AppEntryKey(section.c_str(), entry)] = std::move(blob);
    return TRUE;
}
// Symbol: ?GetObjectW@CWinAppEx@@QEAAHPEB_WAEAVCObject@@@Z
extern "C" int MS_ABI impl__GetObjectW_CWinAppEx__QEAAHPEB_WAEAVCObject___Z(CWinAppEx* pThis, const wchar_t* entry, CObject*) {
    if (!pThis || !entry) return FALSE;
    const std::wstring section = CurrentAppExSection(pThis);
    return g_winAppExStates[pThis].objects.count(AppEntryKey(section.c_str(), entry)) ? TRUE : FALSE;
}
// Symbol: ?WriteObject@CWinAppEx@@QEAAHPEB_WAEAVCObject@@@Z
extern "C" int MS_ABI impl__WriteObject_CWinAppEx__QEAAHPEB_WAEAVCObject___Z(CWinAppEx* pThis, const wchar_t* entry, CObject* object) {
    if (!pThis || !entry || !object) return FALSE;
    const std::wstring section = CurrentAppExSection(pThis);
    g_winAppExStates[pThis].objects.insert(AppEntryKey(section.c_str(), entry));
    return TRUE;
}
// Symbol: ?GetSectionBinary@CWinAppEx@@QEAAHPEB_W0PEAPEAEPEAI@Z
extern "C" int MS_ABI impl__GetSectionBinary_CWinAppEx__QEAAHPEB_W0PEAPEAEPEAI_Z(
    CWinAppEx* pThis, const wchar_t* section, const wchar_t* entry, unsigned char** data, unsigned int* bytes) {
    if (data) *data = nullptr;
    if (bytes) *bytes = 0;
    if (!pThis || !section || !entry || !data || !bytes) return FALSE;
    auto& binaries = g_winAppExStates[pThis].binaries;
    auto it = binaries.find(AppEntryKey(section, entry));
    if (it == binaries.end()) return FALSE;
    const std::vector<unsigned char>& blob = it->second;
    unsigned char* copy = new (std::nothrow) unsigned char[blob.size()];
    if (!copy && !blob.empty()) return FALSE;
    if (!blob.empty()) std::memcpy(copy, blob.data(), blob.size());
    *data = copy;
    *bytes = static_cast<unsigned int>(blob.size());
    return TRUE;
}
// Symbol: ?WriteSectionBinary@CWinAppEx@@QEAAHPEB_W0PEAEI@Z
extern "C" int MS_ABI impl__WriteSectionBinary_CWinAppEx__QEAAHPEB_W0PEAEI_Z(
    CWinAppEx* pThis, const wchar_t* section, const wchar_t* entry, unsigned char* data, unsigned int bytes) {
    if (!pThis || !section || !entry) return FALSE;
    std::vector<unsigned char> blob;
    if (data && bytes != 0) blob.assign(data, data + bytes);
    g_winAppExStates[pThis].binaries[AppEntryKey(section, entry)] = std::move(blob);
    return TRUE;
}
// Symbol: ?GetSectionInt@CWinAppEx@@QEAAHPEB_W0H@Z
extern "C" int MS_ABI impl__GetSectionInt_CWinAppEx__QEAAHPEB_W0H_Z(CWinAppEx* pThis, const wchar_t* section, const wchar_t* entry, int defVal) {
    if (!pThis || !section || !entry) return defVal;
    auto& ints = g_winAppExStates[pThis].ints;
    auto it = ints.find(AppEntryKey(section, entry));
    return it == ints.end() ? defVal : it->second;
}
// Symbol: ?WriteSectionInt@CWinAppEx@@QEAAHPEB_W0H@Z
extern "C" int MS_ABI impl__WriteSectionInt_CWinAppEx__QEAAHPEB_W0H_Z(CWinAppEx* pThis, const wchar_t* section, const wchar_t* entry, int value) {
    if (!pThis || !section || !entry) return FALSE;
    g_winAppExStates[pThis].ints[AppEntryKey(section, entry)] = value;
    return TRUE;
}
// Symbol: ?WriteSectionString@CWinAppEx@@QEAAHPEB_W00@Z
extern "C" int MS_ABI impl__WriteSectionString_CWinAppEx__QEAAHPEB_W00_Z(CWinAppEx* pThis, const wchar_t* section, const wchar_t* entry, const wchar_t* value) {
    if (!pThis || !section || !entry) return FALSE;
    g_winAppExStates[pThis].strings[AppEntryKey(section, entry)] = CString(value ? value : L"");
    return TRUE;
}
// Symbol: ?GetSectionObject@CWinAppEx@@QEAAHPEB_W0AEAVCObject@@@Z
extern "C" int MS_ABI impl__GetSectionObject_CWinAppEx__QEAAHPEB_W0AEAVCObject___Z(CWinAppEx* pThis, const wchar_t* section, const wchar_t* entry, CObject*) {
    if (!pThis || !section || !entry) return FALSE;
    return g_winAppExStates[pThis].objects.count(AppEntryKey(section, entry)) ? TRUE : FALSE;
}
// Symbol: ?WriteSectionObject@CWinAppEx@@QEAAHPEB_W0AEAVCObject@@@Z
extern "C" int MS_ABI impl__WriteSectionObject_CWinAppEx__QEAAHPEB_W0AEAVCObject___Z(CWinAppEx* pThis, const wchar_t* section, const wchar_t* entry, CObject* object) {
    if (!pThis || !section || !entry || !object) return FALSE;
    g_winAppExStates[pThis].objects.insert(AppEntryKey(section, entry));
    return TRUE;
}
// Symbol: ?EnableTearOffMenus@CWinAppEx@@QEAAHPEB_WII@Z
extern "C" int MS_ABI impl__EnableTearOffMenus_CWinAppEx__QEAAHPEB_WII_Z(CWinAppEx* pThis, const wchar_t* key, UINT first, UINT last) {
    if (!openmfc::detail::EnableAppTearOffMenus(pThis, key, first, last)) return FALSE;
    pThis->m_bTearOffManagerAutoCreated = TRUE;
    return TRUE;
}
// Symbol: ?EnableUserTools@CWinAppEx@@QEAAHIIIPEAUCRuntimeClass@@II@Z
extern "C" int MS_ABI impl__EnableUserTools_CWinAppEx__QEAAHIIIPEAUCRuntimeClass__II_Z(
    CWinAppEx* pThis, UINT entry, UINT first, UINT last, CRuntimeClass* type, UINT arguments, UINT directory) {
    if (!pThis || impl__afxUserToolsManager__3PEAVCUserToolsManager__EA) return FALSE;
    impl__afxUserToolsManager__3PEAVCUserToolsManager__EA =
        new CUserToolsManager(entry, first, last, type, arguments, directory);
    pThis->m_bUserToolsManagerAutoCreated = TRUE;
    return TRUE;
}
// Symbol: ?InitMouseManager@CWinAppEx@@QEAAHXZ
extern "C" int MS_ABI impl__InitMouseManager_CWinAppEx__QEAAHXZ(CWinAppEx* pThis) {
    if (!pThis || g_pAfxMouseManager) return FALSE;
    pThis->m_bMouseManagerAutocreated = impl__CreateObject_CMouseManager__SAPEAVCObject__XZ() != nullptr;
    return pThis->m_bMouseManagerAutocreated;
}
// Symbol: ?GetMouseManager@CWinAppEx@@QEAAPEAVCMouseManager@@XZ
extern "C" CMouseManager* MS_ABI impl__GetMouseManager_CWinAppEx__QEAAPEAVCMouseManager__XZ(CWinAppEx* pThis) {
    if (!pThis) return nullptr;
    if (!g_pAfxMouseManager) impl__InitMouseManager_CWinAppEx__QEAAHXZ(pThis);
    return static_cast<CMouseManager*>(g_pAfxMouseManager);
}
// Symbol: ?InitShellManager@CWinAppEx@@QEAAHXZ
extern "C" int MS_ABI impl__InitShellManager_CWinAppEx__QEAAHXZ(CWinAppEx* pThis) {
    return pThis && pThis->InitShellManager();
}
// Symbol: ?GetShellManager@CWinAppEx@@QEAAPEAVCShellManager@@XZ
extern "C" CShellManager* MS_ABI impl__GetShellManager_CWinAppEx__QEAAPEAVCShellManager__XZ(CWinAppEx* pThis) {
    return pThis ? pThis->GetShellManager() : nullptr;
}
// Symbol: ?GetUserToolsManager@CWinAppEx@@QEAAPEAVCUserToolsManager@@XZ
extern "C" CUserToolsManager* MS_ABI impl__GetUserToolsManager_CWinAppEx__QEAAPEAVCUserToolsManager__XZ(CWinAppEx* pThis) {
    return pThis ? pThis->GetUserToolsManager() : nullptr;
}

CUserToolsManager* CWinAppEx::GetUserToolsManager() {
    return static_cast<CUserToolsManager*>(impl__afxUserToolsManager__3PEAVCUserToolsManager__EA);
}
// Symbol: ?LoadWindowPlacement@CWinAppEx@@MEAAHAEAVCRect@@AEAH1@Z
extern "C" int MS_ABI impl__LoadWindowPlacement_CWinAppEx__MEAAHAEAVCRect__AEAH1_Z(CWinAppEx* pThis, CRect* rect, int* showCmd, int* flags) {
    if (!pThis || !rect || !showCmd || !flags) return FALSE;
    WinAppExState& state = g_winAppExStates[pThis];
    *rect = state.windowRect;
    *showCmd = state.windowShowCmd;
    *flags = state.windowFlags;
    return TRUE;
}
// Symbol: ?StoreWindowPlacement@CWinAppEx@@MEAAHAEBVCRect@@HH@Z
extern "C" int MS_ABI impl__StoreWindowPlacement_CWinAppEx__MEAAHAEBVCRect__HH_Z(CWinAppEx* pThis, const CRect* rect, int showCmd, int flags) {
    if (!pThis || !rect) return FALSE;
    WinAppExState& state = g_winAppExStates[pThis];
    state.windowRect = *rect;
    state.windowShowCmd = showCmd;
    state.windowFlags = flags;
    return TRUE;
}
// Symbol: ?LoadState@CWinAppEx@@QEAAHPEAVCFrameWndEx@@PEB_W@Z
extern "C" int MS_ABI impl__LoadState_CWinAppEx__QEAAHPEAVCFrameWndEx__PEB_W_Z(CWinAppEx* pThis, CFrameWndEx* frame, const wchar_t* section) {
    return pThis ? pThis->LoadState(section, openmfc::detail::FindTearOffFrameImpl(frame)) : FALSE;
}
// Symbol: ?SaveState@CWinAppEx@@QEAAHPEAVCFrameWndEx@@PEB_W@Z
extern "C" int MS_ABI impl__SaveState_CWinAppEx__QEAAHPEAVCFrameWndEx__PEB_W_Z(CWinAppEx* pThis, CFrameWndEx* frame, const wchar_t* section) {
    return pThis ? pThis->SaveState(section, openmfc::detail::FindTearOffFrameImpl(frame)) : FALSE;
}
// Symbol: ?LoadState@CWinAppEx@@QEAAHPEAVCMDIFrameWndEx@@PEB_W@Z
extern "C" int MS_ABI impl__LoadState_CWinAppEx__QEAAHPEAVCMDIFrameWndEx__PEB_W_Z(CWinAppEx* pThis, CMDIFrameWndEx* frame, const wchar_t* section) {
    return pThis ? pThis->LoadState(section, openmfc::detail::FindTearOffFrameImpl(frame)) : FALSE;
}
// Symbol: ?SaveState@CWinAppEx@@QEAAHPEAVCMDIFrameWndEx@@PEB_W@Z
extern "C" int MS_ABI impl__SaveState_CWinAppEx__QEAAHPEAVCMDIFrameWndEx__PEB_W_Z(CWinAppEx* pThis, CMDIFrameWndEx* frame, const wchar_t* section) {
    return pThis ? pThis->SaveState(section, openmfc::detail::FindTearOffFrameImpl(frame)) : FALSE;
}
// Symbol: ?LoadState@CWinAppEx@@QEAAHPEAVCOleIPFrameWndEx@@PEB_W@Z
extern "C" int MS_ABI impl__LoadState_CWinAppEx__QEAAHPEAVCOleIPFrameWndEx__PEB_W_Z(CWinAppEx* pThis, void* frame, const wchar_t* section) {
    return pThis ? pThis->LoadState(section,
        openmfc::detail::FindTearOffFrameImpl(static_cast<CFrameWnd*>(frame))) : FALSE;
}
// Symbol: ?SaveState@CWinAppEx@@QEAAHPEAVCOleIPFrameWndEx@@PEB_W@Z
extern "C" int MS_ABI impl__SaveState_CWinAppEx__QEAAHPEAVCOleIPFrameWndEx__PEB_W_Z(CWinAppEx* pThis, void* frame, const wchar_t* section) {
    return pThis ? pThis->SaveState(section,
        openmfc::detail::FindTearOffFrameImpl(static_cast<CFrameWnd*>(frame))) : FALSE;
}
// Symbol: ?ReloadWindowPlacement@CWinAppEx@@MEAAHPEAVCFrameWnd@@@Z
extern "C" int MS_ABI impl__ReloadWindowPlacement_CWinAppEx__MEAAHPEAVCFrameWnd___Z(CWinAppEx* pThis, CFrameWnd* frame) {
    if (!pThis || !frame) return FALSE;
    WinAppExState& state = g_winAppExStates[pThis];
    HWND hwnd = frame->GetSafeHwnd();
    if (!hwnd) return TRUE;
    if (!state.windowRect.IsRectNull()) {
        ::MoveWindow(hwnd, state.windowRect.left, state.windowRect.top, state.windowRect.Width(), state.windowRect.Height(), TRUE);
    }
    ::ShowWindow(hwnd, state.windowShowCmd);
    return TRUE;
}
// Symbol: ?OnAppContextHelp@CWinAppEx@@UEAAXPEAVCWnd@@QEBK@Z
// Retail mfc140u RVA 0x1c9620 returns for a null control; otherwise it
// dispatches CWnd vtable slot 0x118 / 8 (WinHelpInternal) with command 10.
extern "C" void MS_ABI impl__OnAppContextHelp_CWinAppEx__UEAAXPEAVCWnd__QEBK_Z(
    CWinAppEx*, CWnd* pWndControl, const unsigned long* pHelpIDArray) {
    if (pWndControl) {
        pWndControl->WinHelpInternal(reinterpret_cast<ULONG_PTR>(pHelpIDArray), 10);
    }
}
// Symbol: ?OnClosingMainFrame@CWinAppEx@@MEAAXPEAVCFrameImpl@@@Z
extern "C" void MS_ABI impl__OnClosingMainFrame_CWinAppEx__MEAAXPEAVCFrameImpl___Z(CWinAppEx* app, void* frame) {
    if (app) app->SaveState(nullptr, frame);
}
// Symbol: ?OnViewDoubleClick@CWinAppEx@@UEAAHPEAVCWnd@@H@Z
// The mfc140u symbol map has no entry, but the ANSI twin resolves this export at
// RVA 0x1c6b80 (mfc140); its body is byte-identical to mfc140u. Retail returns
// FALSE if afxMouseManager is null; it gets the view's command and beeps with
// UINT(-1) before returning FALSE for command 0 or UINT(-1). It returns TRUE if
// the user-tools manager handles the command; otherwise it sends WM_COMMAND to
// g_pTopLevelFrame / the control's top-level frame, or CWinThread::GetMainWnd()
// when pWndControl is null, then returns TRUE. A null selected frame is guarded
// here; retail dereferences it on the pWndControl path.
extern "C" int MS_ABI impl__OnViewDoubleClick_CWinAppEx__UEAAHPEAVCWnd__H_Z(
    CWinAppEx*, CWnd* pWndControl, int viewId) {
    if (!g_pAfxMouseManager) return FALSE;

    const unsigned int commandId =
        impl__GetViewDblClickCommand_CMouseManager__QEBAIH_Z(g_pAfxMouseManager, viewId);
    if (commandId == 0 || commandId == static_cast<unsigned int>(-1)) {
        ::MessageBeep(static_cast<UINT>(-1));
        return FALSE;
    }

    if (impl__afxUserToolsManager__3PEAVCUserToolsManager__EA &&
        impl__InvokeTool_CUserToolsManager__QEAAHI_Z(
            impl__afxUserToolsManager__3PEAVCUserToolsManager__EA, commandId)) {
        return TRUE;
    }

    CWnd* pFrame = nullptr;
    if (pWndControl) {
        pFrame = static_cast<CWnd*>(impl__g_pTopLevelFrame__3PEAVCFrameWnd__EA);
        if (!pFrame) {
            pFrame = impl__GetTopLevelFrame_CWnd__QEBAPEAVCFrameWnd__XZ(pWndControl);
        }
    } else if (CWinThread* pThread = impl__AfxGetThread__YAPEAVCWinThread__XZ()) {
        pFrame = pThread->GetMainWnd();
    }
    if (!pFrame) return FALSE;

    ::SendMessage(pFrame->GetSafeHwnd(), WM_COMMAND, commandId, 0);
    return TRUE;
}
// Symbol: ?ShowPopupMenu@CWinAppEx@@UEAAHIAEBVCPoint@@PEAVCWnd@@@Z
extern "C" int MS_ABI impl__ShowPopupMenu_CWinAppEx__UEAAHIAEBVCPoint__PEAVCWnd___Z(CWinAppEx*, unsigned int menuId, const CPoint* point, CWnd* owner) {
    HMENU menu = ::LoadMenuW(AfxGetResourceHandle(), MAKEINTRESOURCEW(menuId));
    if (!menu) return FALSE;
    HMENU popup = ::GetSubMenu(menu, 0);
    BOOL shown = FALSE;
    if (popup && point) {
        shown = ::TrackPopupMenu(popup, TPM_LEFTALIGN | TPM_TOPALIGN, point->x, point->y, 0, owner ? owner->GetSafeHwnd() : nullptr, nullptr);
    }
    ::DestroyMenu(menu);
    return shown ? TRUE : FALSE;
}
CWinAppEx::CWinAppEx(BOOL smartUpdate)
    : CWinApp(nullptr), m_strRegSection(L"Workspace"), m_bResourceSmartUpdate(smartUpdate) {
    InitShellManager();
}

CWinAppEx::~CWinAppEx() {
    ReleaseManagers();
    g_winAppExStates.erase(this);
}

void CWinAppEx::ReleaseManagers() {
    if (m_bTearOffManagerAutoCreated) {
        openmfc::detail::DisableAppTearOffMenus(this);
        m_bTearOffManagerAutoCreated = FALSE;
    }
    if (m_bContextMenuManagerAutocreated) {
        delete m_pContextMenuManager;
        m_pContextMenuManager = nullptr;
        m_bContextMenuManagerAutocreated = FALSE;
    }
    if (m_bKeyboardManagerAutocreated) {
        delete static_cast<CKeyboardManager*>(impl__afxKeyboardManager__3PEAVCKeyboardManager__EA);
        impl__afxKeyboardManager__3PEAVCKeyboardManager__EA = nullptr;
        m_bKeyboardManagerAutocreated = FALSE;
    }
    if (m_bMouseManagerAutocreated) {
        delete static_cast<CObject*>(g_pAfxMouseManager);
        m_bMouseManagerAutocreated = FALSE;
    }
    if (m_bUserToolsManagerAutoCreated) {
        delete GetUserToolsManager();
        m_bUserToolsManagerAutoCreated = FALSE;
    }
    if (m_bShellManagerAutocreated) {
        delete static_cast<CShellManager*>(impl__afxShellManager__3PEAVCShellManager__EA);
        impl__afxShellManager__3PEAVCShellManager__EA = nullptr;
        m_bShellManagerAutocreated = FALSE;
    }
    if (m_bTooltipManagerAutocreated) {
        delete m_pTooltipManager;
        m_pTooltipManager = nullptr;
        m_bTooltipManagerAutocreated = FALSE;
    }
}

BOOL CWinAppEx::InitContextMenuManager() {
    if (m_pContextMenuManager) return FALSE;
    m_pContextMenuManager = new CContextMenuManager;
    m_bContextMenuManagerAutocreated = TRUE;
    return TRUE;
}

BOOL CWinAppEx::InitKeyboardManager() {
    if (impl__afxKeyboardManager__3PEAVCKeyboardManager__EA) return FALSE;
    impl__afxKeyboardManager__3PEAVCKeyboardManager__EA = new CKeyboardManager;
    m_bKeyboardManagerAutocreated = TRUE;
    return TRUE;
}

BOOL CWinAppEx::InitShellManager() {
    if (impl__afxShellManager__3PEAVCShellManager__EA) return TRUE;
    impl__afxShellManager__3PEAVCShellManager__EA = new CShellManager;
    m_bShellManagerAutocreated = TRUE;
    return TRUE;
}

BOOL CWinAppEx::InitTooltipManager() {
    if (m_pTooltipManager) return FALSE;
    m_pTooltipManager = new CTooltipManager;
    m_bTooltipManagerAutocreated = TRUE;
    return TRUE;
}

CContextMenuManager* CWinAppEx::GetContextMenuManager() {
    if (!m_pContextMenuManager) InitContextMenuManager();
    return m_pContextMenuManager;
}

CKeyboardManager* CWinAppEx::GetKeyboardManager() {
    if (!impl__afxKeyboardManager__3PEAVCKeyboardManager__EA) InitKeyboardManager();
    return static_cast<CKeyboardManager*>(impl__afxKeyboardManager__3PEAVCKeyboardManager__EA);
}

CShellManager* CWinAppEx::GetShellManager() {
    if (!impl__afxShellManager__3PEAVCShellManager__EA) InitShellManager();
    return static_cast<CShellManager*>(impl__afxShellManager__3PEAVCShellManager__EA);
}

CTooltipManager* CWinAppEx::GetTooltipManager() {
    if (!m_pTooltipManager) InitTooltipManager();
    return m_pTooltipManager;
}

int CWinAppEx::GetDataVersion() const {
    if (m_iSavedVersionMajor == -1 || m_iSavedVersionMinor == -1) return -1;
    const auto major = static_cast<UINT>(m_iSavedVersionMajor) << 16;
    const auto tens = static_cast<UINT>(m_iSavedVersionMinor / 10) << 8;
    const auto units = m_iSavedVersionMinor % 10;
    return static_cast<int>(major + tens + units * (static_cast<int>(tens) >= 10 ? 0x10 : 0x100));
}

const wchar_t* CWinAppEx::SetRegistryBase(const wchar_t* lpszSectionName) { m_strRegSection = lpszSectionName ? lpszSectionName : L""; return static_cast<const wchar_t*>(m_strRegSection); }
CString CWinAppEx::GetRegSectionPath(const wchar_t* lpszSectionAdd) { CString path = m_strRegSection; if (lpszSectionAdd && *lpszSectionAdd) { if (static_cast<const wchar_t*>(path)[0] != 0) path += L"\\"; path += lpszSectionAdd; } return path; }
int CWinAppEx::GetInt(const wchar_t* lpszEntry, int nDefault) { auto& state = g_winAppExStates[this]; auto it = state.ints.find(AppEntryKey(static_cast<const wchar_t*>(m_strRegSection), lpszEntry)); return it == state.ints.end() ? nDefault : it->second; }
BOOL CWinAppEx::WriteInt(const wchar_t* lpszEntry, int nValue) { g_winAppExStates[this].ints[AppEntryKey(static_cast<const wchar_t*>(m_strRegSection), lpszEntry)] = nValue; return TRUE; }
CString CWinAppEx::GetString(const wchar_t* lpszEntry, const wchar_t* lpszDefault) { auto& state = g_winAppExStates[this]; auto it = state.strings.find(AppEntryKey(static_cast<const wchar_t*>(m_strRegSection), lpszEntry)); return it == state.strings.end() ? CString(lpszDefault ? lpszDefault : L"") : it->second; }
BOOL CWinAppEx::WriteString(const wchar_t* lpszEntry, const wchar_t* lpszValue) { g_winAppExStates[this].strings[AppEntryKey(static_cast<const wchar_t*>(m_strRegSection), lpszEntry)] = CString(lpszValue ? lpszValue : L""); return TRUE; }
namespace {
void* AppTearOffFrame(CWnd* mainWindow, void* impl) {
    if (impl) return impl;
    if (mainWindow && mainWindow->IsKindOf(RUNTIME_CLASS(CFrameWnd)))
        return openmfc::detail::FindTearOffFrameImpl(static_cast<CFrameWnd*>(mainWindow));
    return nullptr;
}
}

BOOL CWinAppEx::LoadState(const wchar_t* section, void* impl) {
    auto* frame = AppTearOffFrame(m_pMainWnd, impl);
    if (frame && !openmfc::detail::LoadTearOffProfile(*this, frame, section)) return FALSE;
    g_winAppExStates[this].states.insert(WideKey(section));
    return TRUE;
}
BOOL CWinAppEx::SaveState(const wchar_t* section, void* impl) {
    auto* frame = AppTearOffFrame(m_pMainWnd, impl);
    if (frame && !openmfc::detail::SaveTearOffProfile(*this, frame, section, true)) return FALSE;
    g_winAppExStates[this].states.insert(WideKey(section));
    return TRUE;
}
BOOL CWinAppEx::CleanState(const wchar_t* section) {
    const bool cached = g_winAppExStates[this].states.erase(WideKey(section)) != 0;
    return openmfc::detail::RemoveTearOffProfile(*this, section) || cached;
}
BOOL CWinAppEx::IsStateExists(const wchar_t* section) {
    return openmfc::detail::HasTearOffProfile(*this, section) ||
        g_winAppExStates[this].states.count(WideKey(section)) != 0;
}
int CWinAppEx::ExitInstance() {
    return CWinApp::ExitInstance();
}
