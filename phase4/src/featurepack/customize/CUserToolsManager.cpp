#include "detail/FrameVirtualCall.h"
#include "detail/FrameFamilyVtables.h"
// CUserToolsManager — OpenMFC implementation.
// Sources: cbarcore.cpp, mfccore.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/CbarcoreSupport.h"
#include "detail/MfccoreSupport.h"


// Implementations this unit calls that are defined with their own class.
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CUserTool__SAPEAUCRuntimeClass__XZ();
extern "C" int MS_ABI impl__Invoke_CUserTool__UEAAHXZ(void* pThis);

extern "C" CString* MS_ABI impl__AFXGetRegPath__YA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__PEB_W0_Z(CString*, const wchar_t*, const wchar_t*);
extern "C" void* MS_ABI impl__Create_CSettingsStoreSP__QEAAAEAVCSettingsStore__HH_Z(void*, int, int);
extern "C" int MS_ABI impl__Open_CSettingsStore__UEAAHPEB_W_Z(void*, const wchar_t*);
extern "C" int MS_ABI impl__CreateKey_CSettingsStore__UEAAHPEB_W_Z(void*, const wchar_t*);
extern "C" int MS_ABI impl__Read_CSettingsStore__UEAAHPEB_WAEAVCObject___Z(void*, const wchar_t*, CObject*);
extern "C" int MS_ABI impl__Write_CSettingsStore__UEAAHPEB_WAEAVCObject___Z(void*, const wchar_t*, CObject*);
extern "C" const CObList* MS_ABI impl__GetAllToolbars_CMFCToolBar__SAAEBVCObList__XZ();
extern "C" int MS_ABI impl__CommandToIndex_CMFCToolBar__QEBAHIH_Z(const CMFCToolBar*, UINT, int);
extern "C" int MS_ABI impl__RemoveButton_CMFCToolBar__UEAAHH_Z(CMFCToolBar*, int);
namespace {
struct UserToolAccess : CUserTool {
    static UINT& Command(CUserTool* tool) { return tool->*(&UserToolAccess::m_uiCmdId); }
};
void DeleteTool(CObject* tool) {
    if (tool) reinterpret_cast<void*(*)(void*, unsigned int)>((*reinterpret_cast<void***>(tool))[1])(tool, 1);
}
struct ToolsSettingsStore {
    void* slots[2]{};
    void* Create() { return impl__Create_CSettingsStoreSP__QEAAAEAVCSettingsStore__HH_Z(slots, FALSE, FALSE); }
    ~ToolsSettingsStore() { if (slots[0]) DeleteTool(static_cast<CObject*>(slots[0])); }
};
template<std::size_t Slot, class Function, class... Args>
int ToolsStoreCall(void* store, Function stock, Args... args) {
    // The existing stock store is a CObject shim with thunk implementations;
    // a client-selected store has the retail table and must honor overrides.
    if (openmfc::detail::FrameUsesRetailSlots(store))
        stock = reinterpret_cast<Function>((*static_cast<void***>(store))[Slot / 8]);
    return stock(store, args...);
}

}
// Symbol: ?CreateNewTool@CUserToolsManager@@QEAAPEAVCUserTool@@XZ
extern "C" void* MS_ABI impl__CreateNewTool_CUserToolsManager__QEAAPEAVCUserTool__XZ(void* pThis) {
    // Retail 0x183c80: find the first unused command in the inclusive range.
    auto& manager = *static_cast<CUserToolsManager*>(pThis);
    if (!manager.m_pToolRTC || manager.m_uiCmdFirst > manager.m_uiCmdLast ||
        manager.m_lstUserTools.GetCount() >= static_cast<INT_PTR>(static_cast<int>(manager.m_uiCmdLast - manager.m_uiCmdFirst + 1))) return nullptr;
    for (UINT id = manager.m_uiCmdFirst;; ++id) {
        bool used = false;
        auto pos = manager.m_lstUserTools.GetHeadPosition();
        while (pos != CObList::POSITION(nullptr))
            if (UserToolAccess::Command(static_cast<CUserTool*>(manager.m_lstUserTools.GetNext(pos))) == id) { used = true; break; }
        if (!used) {
            auto* tool = static_cast<CUserTool*>(manager.m_pToolRTC->CreateObject());
            if (!tool) return nullptr;
            UserToolAccess::Command(tool) = id;
            manager.m_lstUserTools.AddTail(tool);
            return tool;
        }
        if (id == manager.m_uiCmdLast) return nullptr;
    }
}
// Symbol: ?FindTool@CUserToolsManager@@QEBAPEAVCUserTool@@I@Z
extern "C" void* MS_ABI impl__FindTool_CUserToolsManager__QEBAPEAVCUserTool__I_Z(const void* pThis, UINT id) {
    // Retail 0x183f20 searches by command, not by list index.
    auto& manager = *static_cast<const CUserToolsManager*>(pThis);
    if (id < manager.m_uiCmdFirst || id > manager.m_uiCmdLast) return nullptr;
    auto position = manager.m_lstUserTools.GetHeadPosition();
    while (position != CObList::POSITION(nullptr)) {
        auto* tool = static_cast<CUserTool*>(manager.m_lstUserTools.GetNext(position));
        if (UserToolAccess::Command(tool) == id) return tool;
    }
    return nullptr;
}
// Symbol: ?InvokeTool@CUserToolsManager@@QEAAHI@Z
extern "C" int MS_ABI impl__InvokeTool_CUserToolsManager__QEAAHI_Z(void* pThis, UINT id) {
    auto* tool = impl__FindTool_CUserToolsManager__QEBAPEAVCUserTool__I_Z(pThis, id);
    // Retail InvokeTool calls CUserTool::Invoke through slot 5.
    return tool ? reinterpret_cast<int(*)(void*)>((*static_cast<void***>(tool))[5])(tool) : FALSE;
}
// Retail 0x183a90 clears owned tools and delegates object loading to the
// settings store. Its stock CObject read/write thunks still store pointers;
// archived-object persistence depends on that separate implementation.
// Symbol: ?LoadState@CUserToolsManager@@QEAAHPEB_W@Z
extern "C" int MS_ABI impl__LoadState_CUserToolsManager__QEAAHPEB_W_Z(void* pThis, const wchar_t* profile) {
    auto& tools = static_cast<CUserToolsManager*>(pThis)->m_lstUserTools;
    CString path;
    impl__AFXGetRegPath__YA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__PEB_W0_Z(&path, L"UserToolsManager", profile);
    while (!tools.IsEmpty()) DeleteTool(tools.RemoveHead());
    ToolsSettingsStore owner;
    void* store = owner.Create();
    if (!store || !ToolsStoreCall<0x30>(store, &impl__Open_CSettingsStore__UEAAHPEB_W_Z, path.GetString())) return FALSE;
    if (ToolsStoreCall<0x90>(store, &impl__Read_CSettingsStore__UEAAHPEB_WAEAVCObject___Z, L"Tools", static_cast<CObject*>(&tools))) return TRUE;
    tools.RemoveAll();
    return FALSE;
}
// Symbol: ?MoveToolDown@CUserToolsManager@@QEAAHPEAVCUserTool@@@Z
extern "C" int MS_ABI impl__MoveToolDown_CUserToolsManager__QEAAHPEAVCUserTool___Z(void* pThis, void* tool) {
    auto& list = static_cast<CUserToolsManager*>(pThis)->m_lstUserTools;
    auto position = list.Find(static_cast<CObject*>(tool));
    if (position == CObList::POSITION(nullptr)) return FALSE;
    auto next = position;
    list.GetNext(next);
    if (next == CObList::POSITION(nullptr)) return FALSE;
    list.RemoveAt(position);
    list.InsertAfter(next, static_cast<CObject*>(tool));
    return TRUE;
}
// Symbol: ?MoveToolUp@CUserToolsManager@@QEAAHPEAVCUserTool@@@Z
extern "C" int MS_ABI impl__MoveToolUp_CUserToolsManager__QEAAHPEAVCUserTool___Z(void* pThis, void* tool) {
    auto& list = static_cast<CUserToolsManager*>(pThis)->m_lstUserTools;
    auto position = list.Find(static_cast<CObject*>(tool));
    if (position == CObList::POSITION(nullptr)) return FALSE;
    auto previous = position;
    list.GetPrev(previous);
    if (previous == CObList::POSITION(nullptr)) return FALSE;
    list.RemoveAt(position);
    list.InsertBefore(previous, static_cast<CObject*>(tool));
    return TRUE;
}
// Symbol: ?RemoveTool@CUserToolsManager@@QEAAHPEAVCUserTool@@@Z
extern "C" int MS_ABI impl__RemoveTool_CUserToolsManager__QEAAHPEAVCUserTool___Z(void* pThis, void* tool) {
    auto& list = static_cast<CUserToolsManager*>(pThis)->m_lstUserTools;
    auto position = list.Find(static_cast<CObject*>(tool));
    if (position == CObList::POSITION(nullptr)) return FALSE;
    const UINT command = UserToolAccess::Command(static_cast<CUserTool*>(tool));
    list.RemoveAt(position);
    DeleteTool(static_cast<CObject*>(tool));
    const auto* bars = impl__GetAllToolbars_CMFCToolBar__SAAEBVCObList__XZ();
    auto pos = bars->GetHeadPosition();
    while (pos != CObList::POSITION(nullptr)) {
        auto* bar = static_cast<CMFCToolBar*>(bars->GetNext(pos));
        int index = impl__CommandToIndex_CMFCToolBar__QEBAHIH_Z(bar, command, FALSE);
        if (index < 0) continue;
        do {
            if (openmfc::detail::FrameUsesRetailSlots(bar)) openmfc::detail::FrameSlotCall<0x6a8, BOOL>(bar, index);
            else impl__RemoveButton_CMFCToolBar__UEAAHH_Z(bar, index);
            index = impl__CommandToIndex_CMFCToolBar__QEBAHIH_Z(bar, command, FALSE);
        } while (index >= 0);
        openmfc::detail::FrameCompatibleVirtualCall<0x428>(bar, &CMFCToolBar::AdjustLayout);
    }
    return TRUE;
}
// Retail 0x183bb0 creates the profile key and delegates the native list.
// Symbol: ?SaveState@CUserToolsManager@@QEAAHPEB_W@Z
extern "C" int MS_ABI impl__SaveState_CUserToolsManager__QEAAHPEB_W_Z(void* pThis, const wchar_t* profile) {
    CString path;
    impl__AFXGetRegPath__YA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__PEB_W0_Z(&path, L"UserToolsManager", profile);
    ToolsSettingsStore owner;
    void* store = owner.Create();
    if (!store || !ToolsStoreCall<0x28>(store, &impl__CreateKey_CSettingsStore__UEAAHPEB_W_Z, path.GetString())) return FALSE;
    return ToolsStoreCall<0x58>(store, &impl__Write_CSettingsStore__UEAAHPEB_WAEAVCObject___Z, L"Tools", static_cast<CObject*>(&static_cast<CUserToolsManager*>(pThis)->m_lstUserTools));
}
// Symbol: ??0CUserToolsManager@@QEAA@IIIPEAUCRuntimeClass@@II@Z
extern "C" void* MS_ABI impl___0CUserToolsManager__QEAA_IIIPEAUCRuntimeClass__II_Z(
    void* pThis, int p0, int p1, int p2, CRuntimeClass* p3,
    int p4, int p5) {
    return new (pThis) CUserToolsManager(p0, p1, p2, p3, p4, p5);
}
// Symbol: ??0CUserToolsManager@@QEAA@XZ
extern "C" void* MS_ABI impl___0CUserToolsManager__QEAA_XZ(void* pThis) { return new (pThis) CUserToolsManager(); }
// Symbol: ??1CUserToolsManager@@UEAA@XZ
extern "C" void MS_ABI impl___1CUserToolsManager__UEAA_XZ(CUserToolsManager* pThis) { if (pThis) pThis->CUserToolsManager::~CUserToolsManager(); }
extern "C" void* impl__afxUserToolsManager__3PEAVCUserToolsManager__EA;
CUserToolsManager::CUserToolsManager()
    : m_uiCmdToolsDummy(0), m_uiCmdFirst(0), m_uiCmdLast(0), m_uiArgumentsMenuID(0), m_uiInitialDirMenuID(0) {
    // Retail 0x183760.
    m_pToolRTC = nullptr;
    if (impl__afxUserToolsManager__3PEAVCUserToolsManager__EA) AfxThrowInvalidArgException();
    impl__afxUserToolsManager__3PEAVCUserToolsManager__EA = this;
    openmfc::detail::InstallRetailVft(this, g_retailVft_CUserToolsManager);
}
CUserToolsManager::CUserToolsManager(int dummy, int first, int last, CRuntimeClass* runtime, int arguments, int initialDirectory)
    : m_uiCmdToolsDummy(dummy), m_uiCmdFirst(first), m_uiCmdLast(last), m_pToolRTC(runtime),
      m_uiArgumentsMenuID(arguments), m_uiInitialDirMenuID(initialDirectory) {
    // Retail 0x183870.
    if (impl__afxUserToolsManager__3PEAVCUserToolsManager__EA) AfxThrowInvalidArgException();
    impl__afxUserToolsManager__3PEAVCUserToolsManager__EA = this;
    if (!runtime || !runtime->IsDerivedFrom(impl__GetThisClass_CUserTool__SAPEAUCRuntimeClass__XZ()) || m_uiCmdFirst > m_uiCmdLast) AfxThrowInvalidArgException();
    // String-table resource 0x3e97, language 0x409 in retail mfc140u.dll.
    if (!m_strFilter.LoadString(0x3e97)) m_strFilter = L"Executable (*.exe)|*.exe|Command (*.com)|*.com|Information (*.pdf)|*.pdf|Batch (*.bat)|*.bat|All Files (*.*)|*.*||";
    m_strDefExt = L"exe";
    openmfc::detail::InstallRetailVft(this, g_retailVft_CUserToolsManager);
}
CUserToolsManager::~CUserToolsManager() {
    openmfc::detail::InstallRetailVft(this, g_retailVft_CUserToolsManager);
    // Retail 0x1839d0 owns every CUserTool in the native list.
    while (!m_lstUserTools.IsEmpty()) DeleteTool(m_lstUserTools.RemoveHead());
    impl__afxUserToolsManager__3PEAVCUserToolsManager__EA = nullptr;
}
