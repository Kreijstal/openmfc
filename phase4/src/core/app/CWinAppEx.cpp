// CWinAppEx — OpenMFC implementation.
// Sources: mfccore.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/MfccoreSupport.h"
#include "detail/MenuTearOffSupport.h"
#include "detail/FrameImplSupport.h"
#include "detail/SettingsStore.h"
#include "detail/WinAppExSupport.h"
#include "detail/CWinAppSupport.h"
#include <memory>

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

extern "C" void* MS_ABI impl__GetCmdMgr__YAPEAVCCommandManager__XZ();
extern "C" int MS_ABI impl__LoadState_CCommandManager__QEAAHPEB_W_Z(void*, LPCWSTR);
extern "C" int MS_ABI impl__SaveState_CCommandManager__QEAAHPEB_W_Z(void*, LPCWSTR);
extern "C" int MS_ABI impl__LoadState_CMouseManager__QEAAHPEB_W_Z(void*, LPCWSTR);
extern "C" int MS_ABI impl__SaveState_CMouseManager__QEAAHPEB_W_Z(void*, LPCWSTR);
extern "C" int MS_ABI impl__LoadParameters_CMFCToolBar__SAHPEB_W_Z(LPCWSTR);
extern "C" int MS_ABI impl__SaveParameters_CMFCToolBar__SAHPEB_W_Z(LPCWSTR);
extern "C" int MS_ABI impl__LoadState_CMFCToolBar__UEAAHPEB_WHI_Z(CMFCToolBar*, LPCWSTR, int, UINT);
extern "C" int MS_ABI impl__SaveState_CMFCToolBar__UEAAHPEB_WHI_Z(CMFCToolBar*, LPCWSTR, int, UINT);
extern "C" void MS_ABI impl__ResetImages_CMFCToolBar__UEAAXXZ(CMFCToolBar*);
extern "C" const CObList* MS_ABI impl__GetAllToolbars_CMFCToolBar__SAAEBVCObList__XZ();
extern "C" void MS_ABI impl__LoadDockState_CFrameImpl__IEAAXPEB_W_Z(void*, LPCWSTR);
extern "C" void MS_ABI impl__SaveDockState_CFrameImpl__IEAAXPEB_W_Z(void*, LPCWSTR);
extern "C" void MS_ABI impl__LoadUserToolbars_CFrameImpl__IEAAXXZ(void*);
extern "C" void MS_ABI impl__SaveUserToolbars_CFrameImpl__IEAAXH_Z(void*, int);
extern "C" void MS_ABI impl__LoadTearOffMenus_CFrameImpl__IEAAXXZ(void*);
extern "C" void MS_ABI impl__SaveTearOffMenus_CFrameImpl__IEAAXH_Z(void*, int);
extern "C" void MS_ABI impl__StoreWindowPlacement_CFrameImpl__IEAAXXZ(void*);
extern "C" void MS_ABI impl__LoadState_CMFCReBarState__SAXAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__PEAVCFrameWnd___Z(void*, void*);
extern "C" void MS_ABI impl__SaveState_CMFCReBarState__SAXAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__PEAVCFrameWnd___Z(void*, void*);
extern "C" std::int32_t impl__m_bDisableRecalcLayout_CDockingManager__2HA;
extern "C" std::int32_t impl__m_bUpdateImages_CMFCToolBarButton__2HA;

using openmfc::detail::appex::Callback;

static_assert(sizeof(CWinAppEx) == 0x1c8);
static_assert(offsetof(CWinAppEx, m_bLoadUserToolbars) == 0x178);
static_assert(offsetof(CWinAppEx, m_strRegSection) == 0x180);
static_assert(offsetof(CWinAppEx, m_bShellManagerAutocreated) == 0x19c);
static_assert(offsetof(CWinAppEx, m_bResourceSmartUpdate) == 0x1bc);
static_assert(offsetof(CWinAppEx, m_iSavedVersionMajor) == 0x1c0);

CContextMenuManager* CWinAppEx::m_pContextMenuManager = nullptr;
CTooltipManager* CWinAppEx::m_pTooltipManager = nullptr;

extern "C" void* MS_ABI impl__Create_CSettingsStoreSP__QEAAAEAVCSettingsStore__HH_Z(void*, int, int);

namespace {
// Keep the CSettingsStoreSP factory in the path so application-supplied
// stores receive the same reads and writes as the default registry store.
std::unique_ptr<CSettingsStore> OpenStore(BOOL readOnly) {
    struct {
        CObject* registry = nullptr;
        DWORD_PTR userData = 0;
    } settings;
    auto* store = impl__Create_CSettingsStoreSP__QEAAAEAVCSettingsStore__HH_Z(&settings, FALSE, readOnly);
    return std::unique_ptr<CSettingsStore>(static_cast<CSettingsStore*>(store));
}

template<class... Args>
BOOL ReadEntry(CWinAppEx* app, LPCWSTR section, LPCWSTR name, Args&&... args) {
    if (!app) return FALSE;
    if (!section || !name) AfxThrowInvalidArgException();
    const auto path = app->GetRegSectionPath(section);
    auto store = OpenStore(TRUE);
    return store && store->Open(path) && store->Read(name, std::forward<Args>(args)...);
}

template<class... Args>
BOOL WriteEntry(CWinAppEx* app, LPCWSTR section, LPCWSTR name, Args&&... args) {
    if (!app) return FALSE;
    if (!section || !name) AfxThrowInvalidArgException();
    const auto path = app->GetRegSectionPath(section);
    auto store = OpenStore(FALSE);
    return store && store->CreateKey(path) && store->Write(name, std::forward<Args>(args)...);
}

CString ReadString(CWinAppEx* app, LPCWSTR section, LPCWSTR entry, LPCWSTR fallback) {
    if (!fallback) AfxThrowInvalidArgException();
    CString text;
    return ReadEntry(app, section, entry, text) ? text : CString(fallback);
}
}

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
    return new (ret) CString(ReadString(pThis, section, entry, defVal));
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
    if (!data) AfxThrowInvalidArgException();
    return ReadEntry(pThis, L"", entry, data, bytes);
}
// Symbol: ?WriteBinary@CWinAppEx@@QEAAHPEB_WPEAEI@Z
extern "C" int MS_ABI impl__WriteBinary_CWinAppEx__QEAAHPEB_WPEAEI_Z(
    CWinAppEx* pThis, const wchar_t* entry, unsigned char* data, unsigned int bytes) {
    if (!data) AfxThrowInvalidArgException();
    return WriteEntry(pThis, L"", entry, data, bytes);
}
// Symbol: ?GetObjectW@CWinAppEx@@QEAAHPEB_WAEAVCObject@@@Z
extern "C" int MS_ABI impl__GetObjectW_CWinAppEx__QEAAHPEB_WAEAVCObject___Z(CWinAppEx* pThis, const wchar_t* entry, CObject* object) {
    return object && ReadEntry(pThis, L"", entry, *object);
}
// Symbol: ?WriteObject@CWinAppEx@@QEAAHPEB_WAEAVCObject@@@Z
extern "C" int MS_ABI impl__WriteObject_CWinAppEx__QEAAHPEB_WAEAVCObject___Z(CWinAppEx* pThis, const wchar_t* entry, CObject* object) {
    return object && WriteEntry(pThis, L"", entry, *object);
}
// Symbol: ?GetSectionBinary@CWinAppEx@@QEAAHPEB_W0PEAPEAEPEAI@Z
extern "C" int MS_ABI impl__GetSectionBinary_CWinAppEx__QEAAHPEB_W0PEAPEAEPEAI_Z(
    CWinAppEx* pThis, const wchar_t* section, const wchar_t* entry, unsigned char** data, unsigned int* bytes) {
    if (!data) AfxThrowInvalidArgException();
    return ReadEntry(pThis, section, entry, data, bytes);
}
// Symbol: ?WriteSectionBinary@CWinAppEx@@QEAAHPEB_W0PEAEI@Z
extern "C" int MS_ABI impl__WriteSectionBinary_CWinAppEx__QEAAHPEB_W0PEAEI_Z(
    CWinAppEx* pThis, const wchar_t* section, const wchar_t* entry, unsigned char* data, unsigned int bytes) {
    if (!data) AfxThrowInvalidArgException();
    return WriteEntry(pThis, section, entry, data, bytes);
}
// Symbol: ?GetSectionInt@CWinAppEx@@QEAAHPEB_W0H@Z
extern "C" int MS_ABI impl__GetSectionInt_CWinAppEx__QEAAHPEB_W0H_Z(CWinAppEx* pThis, const wchar_t* section, const wchar_t* entry, int defVal) {
    int value;
    return ReadEntry(pThis, section, entry, value) ? value : defVal;
}
// Symbol: ?WriteSectionInt@CWinAppEx@@QEAAHPEB_W0H@Z
extern "C" int MS_ABI impl__WriteSectionInt_CWinAppEx__QEAAHPEB_W0H_Z(CWinAppEx* pThis, const wchar_t* section, const wchar_t* entry, int value) {
    return WriteEntry(pThis, section, entry, value);
}
// Symbol: ?WriteSectionString@CWinAppEx@@QEAAHPEB_W00@Z
extern "C" int MS_ABI impl__WriteSectionString_CWinAppEx__QEAAHPEB_W00_Z(CWinAppEx* pThis, const wchar_t* section, const wchar_t* entry, const wchar_t* value) {
    if (!value) AfxThrowInvalidArgException();
    return WriteEntry(pThis, section, entry, value);
}
// Symbol: ?GetSectionObject@CWinAppEx@@QEAAHPEB_W0AEAVCObject@@@Z
extern "C" int MS_ABI impl__GetSectionObject_CWinAppEx__QEAAHPEB_W0AEAVCObject___Z(CWinAppEx* pThis, const wchar_t* section, const wchar_t* entry, CObject* object) {
    return object && ReadEntry(pThis, section, entry, *object);
}
// Symbol: ?WriteSectionObject@CWinAppEx@@QEAAHPEB_W0AEAVCObject@@@Z
extern "C" int MS_ABI impl__WriteSectionObject_CWinAppEx__QEAAHPEB_W0AEAVCObject___Z(CWinAppEx* pThis, const wchar_t* section, const wchar_t* entry, CObject* object) {
    return object && WriteEntry(pThis, section, entry, *object);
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
extern "C" int MS_ABI impl__LoadWindowPlacement_CWinAppEx__MEAAHAEAVCRect__AEAH1_Z(CWinAppEx* pThis, CRect* rect, int* flags, int* showCmd) {
    if (!pThis || !rect || !flags || !showCmd) return FALSE;
    auto store = OpenStore(TRUE);
    return store && store->Open(pThis->GetRegSectionPath(L"WindowPlacement")) &&
           store->Read(L"MainWindowRect", *rect) && store->Read(L"Flags", *flags) &&
           store->Read(L"ShowCmd", *showCmd);
}
// Symbol: ?StoreWindowPlacement@CWinAppEx@@MEAAHAEBVCRect@@HH@Z
extern "C" int MS_ABI impl__StoreWindowPlacement_CWinAppEx__MEAAHAEBVCRect__HH_Z(CWinAppEx* pThis, const CRect* rect, int flags, int showCmd) {
    if (!pThis || !rect) return FALSE;
    auto store = OpenStore(FALSE);
    return store && store->CreateKey(pThis->GetRegSectionPath(L"WindowPlacement")) &&
           store->Write(L"MainWindowRect", *rect) && store->Write(L"Flags", flags) &&
           store->Write(L"ShowCmd", showCmd);
}
// Symbol: ?LoadState@CWinAppEx@@QEAAHPEAVCFrameWndEx@@PEB_W@Z
extern "C" int MS_ABI impl__LoadState_CWinAppEx__QEAAHPEAVCFrameWndEx__PEB_W_Z(CWinAppEx* pThis, CFrameWndEx* frame, const wchar_t* section) {
    return pThis ? Callback(pThis, 0x230, impl__LoadState_CWinAppEx__UEAAHPEB_WPEAVCFrameImpl___Z)(pThis, section, openmfc::detail::FindTearOffFrameImpl(frame)) : FALSE;
}
// Symbol: ?SaveState@CWinAppEx@@QEAAHPEAVCFrameWndEx@@PEB_W@Z
extern "C" int MS_ABI impl__SaveState_CWinAppEx__QEAAHPEAVCFrameWndEx__PEB_W_Z(CWinAppEx* pThis, CFrameWndEx* frame, const wchar_t* section) {
    return pThis ? Callback(pThis, 0x240, impl__SaveState_CWinAppEx__UEAAHPEB_WPEAVCFrameImpl___Z)(pThis, section, openmfc::detail::FindTearOffFrameImpl(frame)) : FALSE;
}
// Symbol: ?LoadState@CWinAppEx@@QEAAHPEAVCMDIFrameWndEx@@PEB_W@Z
extern "C" int MS_ABI impl__LoadState_CWinAppEx__QEAAHPEAVCMDIFrameWndEx__PEB_W_Z(CWinAppEx* pThis, CMDIFrameWndEx* frame, const wchar_t* section) {
    return pThis ? Callback(pThis, 0x230, impl__LoadState_CWinAppEx__UEAAHPEB_WPEAVCFrameImpl___Z)(pThis, section, openmfc::detail::FindTearOffFrameImpl(frame)) : FALSE;
}
// Symbol: ?SaveState@CWinAppEx@@QEAAHPEAVCMDIFrameWndEx@@PEB_W@Z
extern "C" int MS_ABI impl__SaveState_CWinAppEx__QEAAHPEAVCMDIFrameWndEx__PEB_W_Z(CWinAppEx* pThis, CMDIFrameWndEx* frame, const wchar_t* section) {
    return pThis ? Callback(pThis, 0x240, impl__SaveState_CWinAppEx__UEAAHPEB_WPEAVCFrameImpl___Z)(pThis, section, openmfc::detail::FindTearOffFrameImpl(frame)) : FALSE;
}
// Symbol: ?LoadState@CWinAppEx@@QEAAHPEAVCOleIPFrameWndEx@@PEB_W@Z
extern "C" int MS_ABI impl__LoadState_CWinAppEx__QEAAHPEAVCOleIPFrameWndEx__PEB_W_Z(CWinAppEx* pThis, void* frame, const wchar_t* section) {
    return pThis ? Callback(pThis, 0x230, impl__LoadState_CWinAppEx__UEAAHPEB_WPEAVCFrameImpl___Z)(pThis, section,
        openmfc::detail::FindTearOffFrameImpl(static_cast<CFrameWnd*>(frame))) : FALSE;
}
// Symbol: ?SaveState@CWinAppEx@@QEAAHPEAVCOleIPFrameWndEx@@PEB_W@Z
extern "C" int MS_ABI impl__SaveState_CWinAppEx__QEAAHPEAVCOleIPFrameWndEx__PEB_W_Z(CWinAppEx* pThis, void* frame, const wchar_t* section) {
    return pThis ? Callback(pThis, 0x240, impl__SaveState_CWinAppEx__UEAAHPEB_WPEAVCFrameImpl___Z)(pThis, section,
        openmfc::detail::FindTearOffFrameImpl(static_cast<CFrameWnd*>(frame))) : FALSE;
}
// Symbol: ?ReloadWindowPlacement@CWinAppEx@@MEAAHPEAVCFrameWnd@@@Z
extern "C" int MS_ABI impl__ReloadWindowPlacement_CWinAppEx__MEAAHPEAVCFrameWnd___Z(CWinAppEx* pThis, CFrameWnd* frame) {
    if (!pThis || !frame) return FALSE;
    static bool firstPlacement = true;
    const bool defer = firstPlacement && pThis->m_bDeferShowOnFirstWindowPlacementLoad;
    firstPlacement = false;
    for (const auto& token : TokenizeCommandLine(pThis->m_lpCmdLine)) {
        if (token.empty() || (token[0] != L'/' && token[0] != L'-')) continue;
        const auto flag = LowerWide(token.substr(1));
        if (flag == L"embedding" || flag == L"automation") return FALSE;
    }
    int flags = 0, show = SW_SHOWNORMAL;
    CRect normal;
    WINDOWPLACEMENT wp{sizeof(wp)};
    const HWND window = frame->GetSafeHwnd();
    const auto load = Callback(pThis, 0x290, impl__LoadWindowPlacement_CWinAppEx__MEAAHAEAVCRect__AEAH1_Z);
    BOOL loaded = FALSE;
    if (load(pThis, &normal, &flags, &show) && ::GetWindowPlacement(window, &wp)) {
        wp.rcNormalPosition = {normal.left, normal.top, normal.right, normal.bottom};
        wp.showCmd = defer ? SW_HIDE : show;
        if (defer) pThis->m_nCmdShow = show;
        RECT work{};
        ::SystemParametersInfoW(SPI_GETWORKAREA, 0, &work, 0);
        ::OffsetRect(&wp.rcNormalPosition, -work.left, -work.top);
        loaded = ::SetWindowPlacement(window, &wp);
    }
    if (auto* manager = DockingManagerForFrame(frame)) manager->RecalcLayout();
    return loaded;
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
    if (app) Callback(app, 0x240, impl__SaveState_CWinAppEx__UEAAHPEB_WPEAVCFrameImpl___Z)(app, nullptr, frame);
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

const wchar_t* CWinAppEx::SetRegistryBase(const wchar_t* section) {
    m_strRegSection = section ? section : L"";
    return m_strRegSection;
}

CString CWinAppEx::GetRegSectionPath(const wchar_t* subkey) {
    auto path = SettingsPath(m_strRegSection.GetString(), nullptr);
    if (subkey && *subkey) {
        path += subkey;
        path += L"\\";
    }
    return path;
}

int CWinAppEx::GetInt(const wchar_t* entry, int fallback) {
    int value;
    return ReadEntry(this, L"", entry, value) ? value : fallback;
}

BOOL CWinAppEx::WriteInt(const wchar_t* entry, int value) {
    return WriteEntry(this, L"", entry, value);
}

CString CWinAppEx::GetString(const wchar_t* entry, const wchar_t* fallback) {
    return ReadString(this, L"", entry, fallback);
}

BOOL CWinAppEx::WriteString(const wchar_t* entry, const wchar_t* value) {
    if (!value) AfxThrowInvalidArgException();
    return WriteEntry(this, L"", entry, value);
}

namespace {
// Version written to ControlBarVersion by the 14.51 feature pack.
constexpr int currentMajor = 14;
constexpr int currentMinor = 51;

void AppHook(CWinAppEx* app, unsigned offset) {
    using Hook = void (MS_ABI*)(CWinAppEx*);
    if (auto hook = Callback<Hook>(app, offset, nullptr)) hook(app);
}

template<class Action>
void ForEachToolbar(CFrameWnd* owner, Action action) {
    auto* bars = impl__GetAllToolbars_CMFCToolBar__SAAEBVCObList__XZ();
    if (!bars) return;
    std::vector<HWND> windows;
    for (auto pos = bars->GetHeadPosition(); pos.pNode; ) {
        auto* bar = static_cast<CMFCToolBar*>(bars->GetNext(pos));
        if (bar && bar->GetSafeHwnd()) windows.push_back(bar->GetSafeHwnd());
    }
    for (const auto window : windows) {
        auto* wnd = static_cast<CWnd*>(CWnd::FromHandlePermanent(window));
        if (!wnd || !wnd->IsKindOf(RUNTIME_CLASS(CMFCToolBar))) continue;
        if (owner && impl__GetTopLevelFrame_CWnd__QEBAPEAVCFrameWnd__XZ(wnd) != owner) continue;
        action(static_cast<CMFCToolBar*>(wnd));
    }
}

struct LayoutLock {
    std::int32_t saved = impl__m_bDisableRecalcLayout_CDockingManager__2HA;
    LayoutLock() { impl__m_bDisableRecalcLayout_CDockingManager__2HA = TRUE; }
    ~LayoutLock() { impl__m_bDisableRecalcLayout_CDockingManager__2HA = saved; }
};
}

BOOL CWinAppEx::LoadState(const wchar_t* section, void* impl) {
    if (section) SetRegistryBase(section);
    auto path = GetRegSectionPath();
    AppHook(this, 0x270); // PreLoadState
    if (auto store = OpenStore(TRUE); store && store->Open(GetRegSectionPath(L"ControlBarVersion"))) {
        store->Read(L"Major", m_iSavedVersionMajor);
        store->Read(L"Minor", m_iSavedVersionMinor);
    }
    impl__LoadParameters_CMFCToolBar__SAHPEB_W_Z(path);
    impl__LoadState_CCommandManager__QEAAHPEB_W_Z(impl__GetCmdMgr__YAPEAVCCommandManager__XZ(), path);
    if (m_bResourceSmartUpdate) impl__m_bUpdateImages_CMFCToolBarButton__2HA = FALSE;
    auto* frame = openmfc::detail::frame::GetOwner(impl);
    if (frame) {
        impl__LoadState_CMFCReBarState__SAXAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__PEAVCFrameWnd___Z(&path, frame);
        {
            LayoutLock pause;
            ForEachToolbar(m_bLoadSaveFrameBarsOnly ? frame : nullptr, [&](CMFCToolBar* bar) {
                impl__LoadState_CMFCToolBar__UEAAHPEB_WHI_Z(bar, path, -1, UINT(-1));
            });
            if (m_bLoadUserToolbars) impl__LoadUserToolbars_CFrameImpl__IEAAXXZ(impl);
            impl__LoadTearOffMenus_CFrameImpl__IEAAXXZ(impl);
        }
        CString classic = m_strRegSection;
        classic += L"\\ControlBars";
        frame->LoadBarState(classic);
        if (m_iSavedVersionMajor != -1 && m_iSavedVersionMinor != -1) {
            impl__LoadDockState_CFrameImpl__IEAAXPEB_W_Z(impl, path);
            if (auto* manager = DockingManagerForFrame(frame)) manager->SetDockState();
        }
        if (m_bLoadWindowPlacement)
            Callback(this, 0x2a0, impl__ReloadWindowPlacement_CWinAppEx__MEAAHPEAVCFrameWnd___Z)(this, frame);
    }
    if (g_pAfxMouseManager) impl__LoadState_CMouseManager__QEAAHPEB_W_Z(g_pAfxMouseManager, path);
    if (m_pContextMenuManager) m_pContextMenuManager->LoadState(path);
    if (auto* keys = static_cast<CKeyboardManager*>(impl__afxKeyboardManager__3PEAVCKeyboardManager__EA))
        keys->LoadState(path, frame);
    if (auto* tools = GetUserToolsManager()) tools->LoadState(path);
    if (m_bResourceSmartUpdate) impl__m_bUpdateImages_CMFCToolBarButton__2HA = TRUE;
    if (m_bForceImageReset) ForEachToolbar(nullptr, impl__ResetImages_CMFCToolBar__UEAAXXZ);

    AppHook(this, 0x278); // LoadCustomState sees the saved version
    m_iSavedVersionMajor = currentMajor;
    m_iSavedVersionMinor = currentMinor;
    return TRUE;
}

BOOL CWinAppEx::SaveState(const wchar_t* section, void* impl) {
    if (!m_bSaveState) return FALSE;
    if (section) SetRegistryBase(section);
    auto path = GetRegSectionPath();
    AppHook(this, 0x280); // PreSaveState
    if (auto store = OpenStore(FALSE); store && store->CreateKey(GetRegSectionPath(L"ControlBarVersion"))) {
        store->Write(L"Major", currentMajor);
        store->Write(L"Minor", currentMinor);
    }
    impl__SaveParameters_CMFCToolBar__SAHPEB_W_Z(path);
    impl__SaveState_CCommandManager__QEAAHPEB_W_Z(impl__GetCmdMgr__YAPEAVCCommandManager__XZ(), path);
    auto* frame = openmfc::detail::frame::GetOwner(impl);
    if (frame) {
        CString classic = m_strRegSection;
        classic += L"\\ControlBars";
        frame->SaveBarState(classic);
        impl__SaveDockState_CFrameImpl__IEAAXPEB_W_Z(impl, path);
        ForEachToolbar(m_bLoadSaveFrameBarsOnly ? frame : nullptr, [&](CMFCToolBar* bar) {
            impl__SaveState_CMFCToolBar__UEAAHPEB_WHI_Z(bar, path, -1, UINT(-1));
        });
        impl__SaveUserToolbars_CFrameImpl__IEAAXH_Z(impl, m_bLoadSaveFrameBarsOnly);
        impl__SaveTearOffMenus_CFrameImpl__IEAAXH_Z(impl, m_bLoadSaveFrameBarsOnly);
        impl__SaveState_CMFCReBarState__SAXAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__PEAVCFrameWnd___Z(&path, frame);
        impl__StoreWindowPlacement_CFrameImpl__IEAAXXZ(impl);
    }
    if (g_pAfxMouseManager) impl__SaveState_CMouseManager__QEAAHPEB_W_Z(g_pAfxMouseManager, path);
    if (m_pContextMenuManager) m_pContextMenuManager->SaveState(path);
    if (auto* keys = static_cast<CKeyboardManager*>(impl__afxKeyboardManager__3PEAVCKeyboardManager__EA))
        keys->SaveState(path, frame);
    if (auto* tools = GetUserToolsManager()) tools->SaveState(path);
    AppHook(this, 0x288); // SaveCustomState
    return TRUE;
}

BOOL CWinAppEx::CleanState(const wchar_t* section) {
    if (section) SetRegistryBase(section);
    // Never delete a parent hive when the application hasn't initialized its profile.
    if (!m_pszRegistryKey || !*m_pszRegistryKey || !m_pszProfileName || !*m_pszProfileName) return FALSE;
    auto store = OpenStore(FALSE);
    return store && store->DeleteKey(GetRegSectionPath());
}

BOOL CWinAppEx::IsStateExists(const wchar_t* section) {
    if (section) SetRegistryBase(section);
    auto store = OpenStore(TRUE);
    return store && store->Open(GetRegSectionPath(L"ControlBarVersion"));
}

int CWinAppEx::ExitInstance() {
    return CWinApp::ExitInstance();
}
