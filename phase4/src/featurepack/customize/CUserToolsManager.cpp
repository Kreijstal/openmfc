// CUserToolsManager — ownership, command IDs, toolbar cleanup and persistence.
#define OPENMFC_APPCORE_IMPL

#include "detail/MfccoreSupport.h"
#include "detail/SettingsStore.h"
#include <memory>
#include <unordered_set>
#include "detail/ClassTables.h"
#include "detail/VirtualCall.h"

extern "C" void* impl__afxUserToolsManager__3PEAVCUserToolsManager__EA;
extern "C" void* MS_ABI impl__AfxFindStringResourceHandle__YAPEAUHINSTANCE____I_Z(UINT);
extern "C" int MS_ABI impl__CommandToIndex_CMFCToolBar__QEBAHIH_Z(const CMFCToolBar*, UINT, int);
extern "C" int MS_ABI impl__RemoveButton_CMFCToolBar__UEAAHH_Z(CMFCToolBar*, int);
extern "C" void MS_ABI impl__AdjustLayout_CMFCToolBar__UEAAXXZ(CMFCToolBar*);

static_assert(sizeof(CUserToolsManager) == 0x70);
static_assert(offsetof(CUserToolsManager, m_lstUserTools) == 8);
static_assert(offsetof(CUserToolsManager, m_uiCmdToolsDummy) == 0x40);
static_assert(offsetof(CUserToolsManager, m_pToolRTC) == 0x50);
static_assert(offsetof(CUserToolsManager, m_uiInitialDirMenuID) == 0x6c);

CUserToolsManager::CUserToolsManager() {
    if (impl__afxUserToolsManager__3PEAVCUserToolsManager__EA) AfxThrowInvalidArgException();
    impl__afxUserToolsManager__3PEAVCUserToolsManager__EA = this;
}

CUserToolsManager::CUserToolsManager(UINT entry, UINT first, UINT last, CRuntimeClass* type,
                                     UINT argumentsMenu, UINT directoryMenu)
    : m_uiCmdToolsDummy(entry), m_uiCmdFirst(first), m_uiCmdLast(last), m_pToolRTC(type),
      m_strDefExt(L"exe"), m_uiArgumentsMenuID(argumentsMenu), m_uiInitialDirMenuID(directoryMenu) {
    if (impl__afxUserToolsManager__3PEAVCUserToolsManager__EA || first > last ||
        !type || !type->IsDerivedFrom(RUNTIME_CLASS(CUserTool))) AfxThrowInvalidArgException();
    const auto module = static_cast<HINSTANCE>(impl__AfxFindStringResourceHandle__YAPEAUHINSTANCE____I_Z(0x3e97));
    wchar_t filter[512];
    if (module && ::LoadStringW(module, 0x3e97, filter, _countof(filter))) m_strFilter = filter;
    else m_strFilter = L"Programs (*.exe)|*.exe|All files (*.*)|*.*||";
    impl__afxUserToolsManager__3PEAVCUserToolsManager__EA = this;
}

CUserToolsManager::~CUserToolsManager() {
    ClearTools();
    impl__afxUserToolsManager__3PEAVCUserToolsManager__EA = nullptr;
}

void CUserToolsManager::ClearTools() {
    while (!m_lstUserTools.IsEmpty()) delete m_lstUserTools.RemoveHead();
}

CUserTool* CUserToolsManager::FindTool(UINT id) const {
    if (!IsUserToolCmd(id)) return nullptr;
    for (auto pos = m_lstUserTools.GetHeadPosition(); pos.pNode; ) {
        auto* tool = static_cast<CUserTool*>(m_lstUserTools.GetNext(pos));
        if (tool->GetCommandId() == id) return tool;
    }
    return nullptr;
}

CUserTool* CUserToolsManager::CreateNewTool() {
    if (!m_pToolRTC || m_lstUserTools.GetCount() > m_uiCmdLast - m_uiCmdFirst) return nullptr;
    UINT id = m_uiCmdFirst;
    while (FindTool(id)) {
        if (id == m_uiCmdLast) return nullptr;
        ++id;
    }
    std::unique_ptr<CUserTool> tool(static_cast<CUserTool*>(m_pToolRTC->CreateObject()));
    if (!tool) return nullptr;
    tool->m_uiCmdId = id;
    m_lstUserTools.AddTail(tool.get());
    return tool.release();
}

BOOL CUserToolsManager::InvokeTool(UINT id) {
    auto* tool = FindTool(id);
    return tool && tool->Invoke();
}

BOOL CUserToolsManager::MoveToolUp(CUserTool* tool) {
    auto pos = m_lstUserTools.Find(tool);
    if (!pos.pNode) return FALSE;
    auto previous = pos;
    m_lstUserTools.GetPrev(previous);
    if (!previous.pNode) return FALSE;
    m_lstUserTools.RemoveAt(pos);
    m_lstUserTools.InsertBefore(previous, tool);
    return TRUE;
}

BOOL CUserToolsManager::MoveToolDown(CUserTool* tool) {
    auto pos = m_lstUserTools.Find(tool);
    if (!pos.pNode) return FALSE;
    auto next = pos;
    m_lstUserTools.GetNext(next);
    if (!next.pNode) return FALSE;
    m_lstUserTools.RemoveAt(pos);
    m_lstUserTools.InsertAfter(next, tool);
    return TRUE;
}

BOOL CUserToolsManager::RemoveTool(CUserTool* tool) {
    auto pos = m_lstUserTools.Find(tool);
    if (!pos.pNode) return FALSE;
    const auto command = tool->GetCommandId();
    m_lstUserTools.RemoveAt(pos);
    delete tool;

    // Removing buttons can dispatch messages and invalidate a toolbar iterator.
    std::vector<CMFCToolBar*> bars;
    for (const auto& entry : g_toolBarStates)
        bars.push_back(const_cast<CMFCToolBar*>(entry.first));
    for (auto* bar : bars) {
        bool changed = false;
        while (g_toolBarStates.count(bar)) {
            const auto index = impl__CommandToIndex_CMFCToolBar__QEBAHIH_Z(bar, command, 0);
            if (index < 0 || !openmfc::detail::Virtual<213>(impl__RemoveButton_CMFCToolBar__UEAAHH_Z)(bar, index)) break;
            changed = true;
        }
        if (changed && g_toolBarStates.count(bar)) openmfc::detail::Virtual<133>(impl__AdjustLayout_CMFCToolBar__UEAAXXZ)(bar);
    }
    return TRUE;
}

BOOL CUserToolsManager::SaveState(const wchar_t* profile) {
    CSettingsStore store;
    const CString path = SettingsPath(L"UserToolsManager", profile);
    return store.CreateKey(path.GetString()) && store.Write(L"Tools", m_lstUserTools);
}

BOOL CUserToolsManager::LoadState(const wchar_t* profile) {
    ClearTools();
    CSettingsStore store(FALSE, TRUE);
    const CString path = SettingsPath(L"UserToolsManager", profile);
    CObList loaded;
    if (!store.Open(path.GetString())) return FALSE;
    bool valid = store.Read(L"Tools", loaded) != FALSE;
    // The archive can contain aliases or objects of another class. A manager
    // owns each tool exactly once and only routes IDs from its assigned range.
    std::unordered_set<CObject*> objects;
    std::unordered_set<UINT> commands;
    for (auto pos = loaded.GetHeadPosition(); pos.pNode; ) {
        auto* object = loaded.GetNext(pos);
        if (!objects.insert(object).second || !object || !object->IsKindOf(RUNTIME_CLASS(CUserTool))) {
            valid = false;
            continue;
        }
        auto id = static_cast<CUserTool*>(object)->GetCommandId();
        if (!IsUserToolCmd(id) || !commands.insert(id).second) valid = false;
    }
    if (!valid) {
        for (auto* object : objects) delete object;
        return FALSE;
    }
    m_lstUserTools.AddTail(&loaded);
    return TRUE;
}

// Symbol: ??0CUserToolsManager@@QEAA@IIIPEAUCRuntimeClass@@II@Z
extern "C" void* MS_ABI impl___0CUserToolsManager__QEAA_IIIPEAUCRuntimeClass__II_Z(
    void* self, UINT entry, UINT first, UINT last, CRuntimeClass* type, UINT arguments, UINT directory) {
    const openmfc::detail::tables::InstallOnReturn installTable(self, openmfc::detail::tables::of::CUserToolsManager);
    return new (self) CUserToolsManager(entry, first, last, type, arguments, directory);
}
// Symbol: ??0CUserToolsManager@@QEAA@XZ
extern "C" void* MS_ABI impl___0CUserToolsManager__QEAA_XZ(void* self) {
    const openmfc::detail::tables::InstallOnReturn installTable(self, openmfc::detail::tables::of::CUserToolsManager);
    return new (self) CUserToolsManager; }
// Symbol: ??1CUserToolsManager@@UEAA@XZ
extern "C" void MS_ABI impl___1CUserToolsManager__UEAA_XZ(CUserToolsManager* self) {
    if (self) self->CUserToolsManager::~CUserToolsManager();
}
// Symbol: ?CreateNewTool@CUserToolsManager@@QEAAPEAVCUserTool@@XZ
extern "C" CUserTool* MS_ABI impl__CreateNewTool_CUserToolsManager__QEAAPEAVCUserTool__XZ(CUserToolsManager* self) {
    return self ? self->CreateNewTool() : nullptr;
}
// Symbol: ?FindTool@CUserToolsManager@@QEBAPEAVCUserTool@@I@Z
extern "C" CUserTool* MS_ABI impl__FindTool_CUserToolsManager__QEBAPEAVCUserTool__I_Z(const CUserToolsManager* self, UINT id) {
    return self ? self->FindTool(id) : nullptr;
}
// Symbol: ?InvokeTool@CUserToolsManager@@QEAAHI@Z
extern "C" int MS_ABI impl__InvokeTool_CUserToolsManager__QEAAHI_Z(CUserToolsManager* self, UINT id) {
    return self && self->InvokeTool(id);
}
// Symbol: ?MoveToolDown@CUserToolsManager@@QEAAHPEAVCUserTool@@@Z
extern "C" int MS_ABI impl__MoveToolDown_CUserToolsManager__QEAAHPEAVCUserTool___Z(CUserToolsManager* self, CUserTool* tool) {
    return self && self->MoveToolDown(tool);
}
// Symbol: ?MoveToolUp@CUserToolsManager@@QEAAHPEAVCUserTool@@@Z
extern "C" int MS_ABI impl__MoveToolUp_CUserToolsManager__QEAAHPEAVCUserTool___Z(CUserToolsManager* self, CUserTool* tool) {
    return self && self->MoveToolUp(tool);
}
// Symbol: ?RemoveTool@CUserToolsManager@@QEAAHPEAVCUserTool@@@Z
extern "C" int MS_ABI impl__RemoveTool_CUserToolsManager__QEAAHPEAVCUserTool___Z(CUserToolsManager* self, CUserTool* tool) {
    return self && self->RemoveTool(tool);
}
// Symbol: ?LoadState@CUserToolsManager@@QEAAHPEB_W@Z
extern "C" int MS_ABI impl__LoadState_CUserToolsManager__QEAAHPEB_W_Z(CUserToolsManager* self, const wchar_t* profile) {
    return self && self->LoadState(profile);
}
// Symbol: ?SaveState@CUserToolsManager@@QEAAHPEB_W@Z
extern "C" int MS_ABI impl__SaveState_CUserToolsManager__QEAAHPEB_W_Z(CUserToolsManager* self, const wchar_t* profile) {
    return self && self->SaveState(profile);
}
