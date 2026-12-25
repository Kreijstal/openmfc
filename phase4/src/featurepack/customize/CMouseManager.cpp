// CMouseManager — the commands of double clicks in the views of a program.
#include "detail/MouseManager.h"
#include "detail/SettingsStore.h"

#include <memory>
#include <new>

extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMouseManager__SAPEAUCRuntimeClass__XZ();
extern "C" CString* MS_ABI impl__AFXGetRegPath__YA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__PEB_W0_Z(
    CString* result, const wchar_t* postfix, const wchar_t* profileName);
extern "C" void* MS_ABI impl__Create_CSettingsStoreSP__QEAAAEAVCSettingsStore__HH_Z(void* holder, int admin, int readOnly);

void* g_pAfxMouseManager = nullptr;   // CWinAppEx.cpp uses it, too

namespace {
constexpr LPCWSTR kSection = L"MouseManager";
constexpr LPCWSTR kEntry = L"Mouse";

// CSettingsStoreSP of the public header.
struct StorePointer {
    CSettingsStore* store = nullptr;
    DWORD_PTR userData = 0;
    CSettingsStore& Create(BOOL readOnly) {
        return *static_cast<CSettingsStore*>(
            impl__Create_CSettingsStoreSP__QEAAAEAVCSettingsStore__HH_Z(this, FALSE, readOnly));
    }
    ~StorePointer() { delete store; }
};

class RegistryPath {
public:
    explicit RegistryPath(LPCWSTR profileName) {
        impl__AFXGetRegPath__YA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__PEB_W0_Z(
            &Text(), kSection, profileName);
    }
    ~RegistryPath() { Text().~CString(); }
    RegistryPath(const RegistryPath&) = delete;
    RegistryPath& operator=(const RegistryPath&) = delete;
    operator LPCWSTR() { return Text().GetString(); }

private:
    CString& Text() { return *std::launder(reinterpret_cast<CString*>(storage_)); }
    alignas(CString) BYTE storage_[sizeof(CString)];   // the function constructs the string
};

CMouseManager* Self(void* object) {
    if (!object) AfxThrowInvalidArgException();
    return static_cast<CMouseManager*>(object);
}
const CMouseManager* Self(const void* object) { return Self(const_cast<void*>(object)); }
}

CMouseManager* AfxMouseManager() { return static_cast<CMouseManager*>(g_pAfxMouseManager); }
extern "C" void* OpenMfcGetAfxMouseManager() { return g_pAfxMouseManager; }

CMouseManager::CMouseManager() {
    if (g_pAfxMouseManager) AfxThrowInvalidArgException();
    g_pAfxMouseManager = this;
}
CMouseManager::~CMouseManager() {
    if (g_pAfxMouseManager == this) g_pAfxMouseManager = nullptr;
}
CRuntimeClass* CMouseManager::GetRuntimeClass() const {
    return impl__GetThisClass_CMouseManager__SAPEAUCRuntimeClass__XZ();
}

BOOL CMouseManager::AddView(int id, UINT nameId, UINT iconId) {
    CString name;
    if (!name.LoadString(nameId)) AfxThrowInvalidArgException();
    return AddView(id, name.GetString(), iconId);
}

// One view can have several names, but a name belongs to one view.
BOOL CMouseManager::AddView(int id, LPCWSTR name, UINT iconId) {
    if (!name) AfxThrowInvalidArgException();
    if (m_ViewsNames.Find(name)) return FALSE;
    m_ViewsNames.SetAt(name, id);
    if (iconId) m_ViewsToIcons.SetAt(id, iconId);
    return TRUE;
}

UINT CMouseManager::GetViewDblClickCommand(int id) const {
    const auto* item = m_ViewsToCommands.Find(id);
    return item ? item->value : 0;
}
UINT CMouseManager::GetViewIconId(int id) const {
    const auto* item = m_ViewsToIcons.Find(id);
    return item ? item->value : 0;
}
int CMouseManager::GetViewIdByName(LPCWSTR name) const {
    if (!name) AfxThrowInvalidArgException();
    const auto* item = m_ViewsNames.Find(name);
    return item ? item->value : -1;
}
void CMouseManager::GetViewNames(CStringList& names) const {
    names.RemoveAll();
    m_ViewsNames.ForEach([&names](const CString& name, int) { names.AddTail(name); });
}
void CMouseManager::SetCommandForDblClk(int id, UINT command) {
    if (command) m_ViewsToCommands.SetAt(id, command);
    else m_ViewsToCommands.RemoveKey(id);
}

void CMouseManager::Serialize(CArchive& ar) {
    if (ar.IsStoring()) {
        ar << static_cast<int>(m_ViewsToCommands.GetCount());
        m_ViewsToCommands.ForEach([&ar](int id, UINT command) { ar << id << command; });
        return;
    }
    m_ViewsToCommands.RemoveAll();
    int count = 0;
    ar >> count;
    for (int i = 0; i < count; ++i) {
        int id = 0;
        UINT command = 0;
        ar >> id >> command;
        m_ViewsToCommands.SetAt(id, command);
    }
}

BOOL CMouseManager::LoadState(LPCWSTR profileName) {
    RegistryPath path(profileName);
    StorePointer pointer;
    auto& store = pointer.Create(TRUE);
    if (!store.Open(path)) return FALSE;
    BYTE* bytes = nullptr;
    UINT count = 0;
    const BOOL found = store.Read(kEntry, &bytes, &count);
    const std::unique_ptr<BYTE[]> data(bytes);
    if (!found) return FALSE;
    try {
        CMemFile file(data.get(), count);
        CArchive ar(&file, CArchive::load);
        Serialize(ar);
        return TRUE;
    } catch (CMemoryException* error) {
        error->Delete();
    } catch (CArchiveException* error) {
        error->Delete();
    }
    return FALSE;
}

// Other exceptions than a full memory or a bad archive leave these functions.
BOOL CMouseManager::SaveState(LPCWSTR profileName) {
    RegistryPath path(profileName);
    try {
        CMemFile file;
        {
            CArchive ar(&file, CArchive::store);
            Serialize(ar);
            ar.Flush();
        }
        const auto count = static_cast<UINT>(file.GetLength());
        const std::unique_ptr<BYTE, decltype(&std::free)> data(file.Detach(), &std::free);
        StorePointer pointer;
        auto& store = pointer.Create(FALSE);
        return data && store.CreateKey(path) && store.Write(kEntry, data.get(), count);
    } catch (CMemoryException* error) {
        error->Delete();
    } catch (CArchiveException* error) {
        error->Delete();
    }
    return FALSE;
}

// Symbol: ??0CMouseManager@@QEAA@XZ
extern "C" void* MS_ABI impl___0CMouseManager__QEAA_XZ(void* pThis) {
    return pThis ? ::new (pThis) CMouseManager : nullptr;
}

// Symbol: ??1CMouseManager@@UEAA@XZ
extern "C" void MS_ABI impl___1CMouseManager__UEAA_XZ(void* pThis) {
    if (pThis) Self(pThis)->CMouseManager::~CMouseManager();
}

// Symbol: ?AddView@CMouseManager@@QEAAHHII@Z
extern "C" int MS_ABI impl__AddView_CMouseManager__QEAAHHII_Z(void* pThis, int iViewId, unsigned int uiViewNameResId, unsigned int uiIconId) {
    return Self(pThis)->AddView(iViewId, uiViewNameResId, uiIconId);
}

// Symbol: ?AddView@CMouseManager@@QEAAHHPEB_WI@Z
extern "C" int MS_ABI impl__AddView_CMouseManager__QEAAHHPEB_WI_Z(void* pThis, int iId, const wchar_t* lpszViewName, unsigned int uiIconId) {
    return Self(pThis)->AddView(iId, lpszViewName, uiIconId);
}

// Symbol: ?CreateObject@CMouseManager@@SAPEAVCObject@@XZ
extern "C" void* MS_ABI impl__CreateObject_CMouseManager__SAPEAVCObject__XZ() {
    return static_cast<CObject*>(new CMouseManager);
}

// Symbol: ?GetViewDblClickCommand@CMouseManager@@QEBAIH@Z
extern "C" unsigned int MS_ABI impl__GetViewDblClickCommand_CMouseManager__QEBAIH_Z(const void* pThis, int iId) {
    return Self(pThis)->GetViewDblClickCommand(iId);
}

// Symbol: ?GetViewIconId@CMouseManager@@QEBAIH@Z
extern "C" unsigned int MS_ABI impl__GetViewIconId_CMouseManager__QEBAIH_Z(const void* pThis, int iViewId) {
    return Self(pThis)->GetViewIconId(iViewId);
}

// Symbol: ?GetViewIdByName@CMouseManager@@QEBAHPEB_W@Z
extern "C" int MS_ABI impl__GetViewIdByName_CMouseManager__QEBAHPEB_W_Z(const void* pThis, const wchar_t* lpszName) {
    return Self(pThis)->GetViewIdByName(lpszName);
}

// Symbol: ?GetViewNames@CMouseManager@@QEBAXAEAVCStringList@@@Z
extern "C" void MS_ABI impl__GetViewNames_CMouseManager__QEBAXAEAVCStringList___Z(const void* pThis, CStringList* listOfNames) {
    if (!listOfNames) AfxThrowInvalidArgException();
    Self(pThis)->GetViewNames(*listOfNames);
}

// Symbol: ?LoadState@CMouseManager@@QEAAHPEB_W@Z
extern "C" int MS_ABI impl__LoadState_CMouseManager__QEAAHPEB_W_Z(void* pThis, const wchar_t* lpszProfileName) {
    return Self(pThis)->LoadState(lpszProfileName);
}

// Symbol: ?SaveState@CMouseManager@@QEAAHPEB_W@Z
extern "C" int MS_ABI impl__SaveState_CMouseManager__QEAAHPEB_W_Z(void* pThis, const wchar_t* lpszProfileName) {
    return Self(pThis)->SaveState(lpszProfileName);
}

// Symbol: ?Serialize@CMouseManager@@MEAAXAEAVCArchive@@@Z
extern "C" void MS_ABI impl__Serialize_CMouseManager__MEAAXAEAVCArchive___Z(void* pThis, CArchive* ar) {
    if (!ar) AfxThrowInvalidArgException();
    Self(pThis)->CMouseManager::Serialize(*ar);
}

// Symbol: ?SetCommandForDblClk@CMouseManager@@QEAAXHI@Z
extern "C" void MS_ABI impl__SetCommandForDblClk_CMouseManager__QEAAXHI_Z(void* pThis, int iViewId, unsigned int uiCmd) {
    Self(pThis)->SetCommandForDblClk(iViewId, uiCmd);
}
