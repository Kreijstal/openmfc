// CShellManager — shell item lists and the folder browser.
#define OPENMFC_APPCORE_IMPL

#include "detail/CbarcoreSupport.h"
#include "detail/MfccoreSupport.h"

extern "C" void* impl__afxShellManager__3PEAVCShellManager__EA;

static_assert(sizeof(CShellManager) == 0x18);

CShellManager::CShellManager() {
    if (impl__afxShellManager__3PEAVCShellManager__EA || FAILED(::SHGetMalloc(&m_pMalloc)))
        AfxThrowInvalidArgException();
    impl__afxShellManager__3PEAVCShellManager__EA = this;
}

CShellManager::~CShellManager() {
    impl__afxShellManager__3PEAVCShellManager__EA = nullptr;
    if (m_pMalloc) m_pMalloc->Release();
}

int CALLBACK CShellManager::BrowseCallbackProc(HWND hwnd, UINT msg, LPARAM, LPARAM data) {
    auto* manager = reinterpret_cast<CShellManager*>(data);
    if (msg == BFFM_INITIALIZED && manager && manager->m_lpszInitialPath)
        ::SendMessageW(hwnd, BFFM_SETSELECTIONW, TRUE, reinterpret_cast<LPARAM>(manager->m_lpszInitialPath));
    return 0;
}

BOOL CShellManager::BrowseForFolder(CString& folder, CWnd* parent, const wchar_t* initial,
                                    const wchar_t* title, UINT flags, int* image) {
    wchar_t name[MAX_PATH]{};
    BROWSEINFOW info{};
    info.hwndOwner = parent ? parent->GetSafeHwnd() : nullptr;
    info.pszDisplayName = name;
    info.lpszTitle = title ? title : L"";
    info.ulFlags = flags;
    info.lpfn = &CShellManager::BrowseCallbackProc;
    info.lParam = reinterpret_cast<LPARAM>(this);
    info.iImage = -1;
    m_lpszInitialPath = initial;
    auto* selected = ::SHBrowseForFolderW(&info);
    m_lpszInitialPath = nullptr;
    if (!selected) return FALSE;
    wchar_t path[MAX_PATH]{};
    const BOOL resolved = ::SHGetPathFromIDListW(selected, path);
    FreeItem(selected);
    if (resolved) {
        folder = path;
        if (image) *image = info.iImage;
    }
    return resolved;
}

LPITEMIDLIST CShellManager::CreateItem(UINT bytes) {
    if (!m_pMalloc) AfxThrowInvalidArgException();
    auto* pidl = static_cast<LPITEMIDLIST>(m_pMalloc->Alloc(bytes));
    if (pidl) memset(pidl, 0, bytes);
    return pidl;
}

void CShellManager::FreeItem(LPITEMIDLIST pidl) {
    if (!m_pMalloc) AfxThrowInvalidArgException();
    m_pMalloc->Free(pidl);
}

LPITEMIDLIST CShellManager::GetNextItem(LPCITEMIDLIST pidl) {
    if (!pidl) return nullptr;
    auto* next = reinterpret_cast<const BYTE*>(pidl) + pidl->mkid.cb;
    return reinterpret_cast<LPITEMIDLIST>(const_cast<BYTE*>(next));
}

UINT CShellManager::GetItemSize(LPCITEMIDLIST pidl) {
    if (!pidl) return 0;
    UINT bytes = sizeof(USHORT); // Include the terminator.
    for (; pidl->mkid.cb; pidl = GetNextItem(pidl)) bytes += pidl->mkid.cb;
    return bytes;
}

UINT CShellManager::GetItemCount(LPCITEMIDLIST pidl) {
    UINT count = 0;
    for (; pidl && pidl->mkid.cb; pidl = GetNextItem(pidl)) ++count;
    return count;
}

LPITEMIDLIST CShellManager::CopyItem(LPCITEMIDLIST pidl) {
    if (!pidl) return nullptr;
    const UINT bytes = GetItemSize(pidl);
    auto* copy = CreateItem(bytes);
    if (copy) memcpy(copy, pidl, bytes);
    return copy;
}

LPITEMIDLIST CShellManager::ConcatenateItem(LPCITEMIDLIST left, LPCITEMIDLIST right) {
    const UINT prefix = left ? GetItemSize(left) - sizeof(USHORT) : 0;
    const UINT suffix = right ? GetItemSize(right) : sizeof(USHORT);
    if (prefix > UINT_MAX - suffix) AfxThrowInvalidArgException();
    auto* joined = CreateItem(prefix + suffix);
    if (!joined) return nullptr;
    if (prefix) memcpy(joined, left, prefix);
    if (right) memcpy(reinterpret_cast<BYTE*>(joined) + prefix, right, suffix);
    return joined;
}

// The return value is the depth of the parent. A top-level item has
// the desktop as its parent, and the desktop itself has no parent.
int CShellManager::GetParentItem(LPCITEMIDLIST pidl, LPITEMIDLIST& parent) {
    const auto count = GetItemCount(pidl);
    if (!count) return -1;
    if (count == 1) {
        if (FAILED(::SHGetSpecialFolderLocation(nullptr, CSIDL_DESKTOP, &parent)))
            AfxThrowInvalidArgException();
        return 0;
    }
    auto* last = pidl;
    for (UINT i = 1; i < count; ++i) last = GetNextItem(last);
    const auto bytes = reinterpret_cast<const BYTE*>(last) - reinterpret_cast<const BYTE*>(pidl);
    parent = CreateItem(static_cast<UINT>(bytes + sizeof(USHORT)));
    if (!parent) return -1;
    memcpy(parent, pidl, bytes);
    return static_cast<int>(count - 1);
}

HRESULT CShellManager::ItemFromPath(const wchar_t* path, LPITEMIDLIST& pidl) {
    if (!path) AfxThrowInvalidArgException();
    std::wstring name(path);
    IShellFolder* desktop = nullptr;
    HRESULT result = ::SHGetDesktopFolder(&desktop);
    if (FAILED(result)) return result;
    result = desktop->ParseDisplayName(nullptr, nullptr, name.data(), nullptr, &pidl, nullptr);
    desktop->Release();
    return result;
}

// Symbol: ?BrowseCallbackProc@CShellManager@@KAHPEAUHWND__@@I_J1@Z
extern "C" int MS_ABI impl__BrowseCallbackProc_CShellManager__KAHPEAUHWND____I_J1_Z(
    HWND hwnd, UINT msg, intptr_t param, intptr_t data) {
    return CShellManager::BrowseCallbackProc(hwnd, msg, param, data);
}
// Symbol: ?GetItemSize@CShellManager@@QEAAIPEFBU_ITEMIDLIST@@@Z
extern "C" UINT MS_ABI impl__GetItemSize_CShellManager__QEAAIPEFBU_ITEMIDLIST___Z(
    CShellManager* self, const ITEMIDLIST* pidl) {
    return self->GetItemSize(pidl);
}
// Symbol: ?GetItemCount@CShellManager@@QEAAIPEFBU_ITEMIDLIST@@@Z
extern "C" UINT MS_ABI impl__GetItemCount_CShellManager__QEAAIPEFBU_ITEMIDLIST___Z(
    CShellManager* self, const ITEMIDLIST* pidl) {
    return self->GetItemCount(pidl);
}
// Symbol: ?CreateItem@CShellManager@@QEAAPEFAU_ITEMIDLIST@@I@Z
extern "C" ITEMIDLIST* MS_ABI impl__CreateItem_CShellManager__QEAAPEFAU_ITEMIDLIST__I_Z(CShellManager* self, UINT bytes) {
    return self->CreateItem(bytes);
}
// Symbol: ?CopyItem@CShellManager@@QEAAPEFAU_ITEMIDLIST@@PEFBU2@@Z
extern "C" ITEMIDLIST* MS_ABI impl__CopyItem_CShellManager__QEAAPEFAU_ITEMIDLIST__PEFBU2__Z(
    CShellManager* self, const ITEMIDLIST* pidl) {
    return self->CopyItem(pidl);
}
// Symbol: ?ConcatenateItem@CShellManager@@QEAAPEFAU_ITEMIDLIST@@PEFBU2@0@Z
extern "C" ITEMIDLIST* MS_ABI impl__ConcatenateItem_CShellManager__QEAAPEFAU_ITEMIDLIST__PEFBU2_0_Z(
    CShellManager* self, const ITEMIDLIST* left, const ITEMIDLIST* right) {
    return self->ConcatenateItem(left, right);
}
// Symbol: ?FreeItem@CShellManager@@QEAAXPEFAU_ITEMIDLIST@@@Z
extern "C" void MS_ABI impl__FreeItem_CShellManager__QEAAXPEFAU_ITEMIDLIST___Z(CShellManager* self, ITEMIDLIST* pidl) {
    self->FreeItem(pidl);
}
// Symbol: ?GetNextItem@CShellManager@@QEAAPEFAU_ITEMIDLIST@@PEFBU2@@Z
extern "C" ITEMIDLIST* MS_ABI impl__GetNextItem_CShellManager__QEAAPEFAU_ITEMIDLIST__PEFBU2__Z(
    CShellManager* self, const ITEMIDLIST* pidl) {
    return self->GetNextItem(pidl);
}
// Symbol: ?GetParentItem@CShellManager@@QEAAHPEFBU_ITEMIDLIST@@AEAPEFAU2@@Z
extern "C" int MS_ABI impl__GetParentItem_CShellManager__QEAAHPEFBU_ITEMIDLIST__AEAPEFAU2__Z(
    CShellManager* self, const ITEMIDLIST* pidl, ITEMIDLIST** parent) {
    return parent ? self->GetParentItem(pidl, *parent) : -1;
}
// Symbol: ?ItemFromPath@CShellManager@@QEAAJPEB_WAEAPEFAU_ITEMIDLIST@@@Z
extern "C" HRESULT MS_ABI impl__ItemFromPath_CShellManager__QEAAJPEB_WAEAPEFAU_ITEMIDLIST___Z(
    CShellManager* self, const wchar_t* path, ITEMIDLIST** pidl) {
    return pidl ? self->ItemFromPath(path, *pidl) : E_POINTER;
}
// Symbol: ?BrowseForFolder@CShellManager@@QEAAHAEAV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@PEAVCWnd@@PEB_W2IPEAH@Z
extern "C" int MS_ABI impl__BrowseForFolder_CShellManager__QEAAHAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__PEAVCWnd__PEB_W2IPEAH_Z(
    CShellManager* self, CString* folder, CWnd* parent, const wchar_t* initial, const wchar_t* title, UINT flags, int* image) {
    return folder && self->BrowseForFolder(*folder, parent, initial, title, flags, image);
}
// Symbol: ??0CShellManager@@QEAA@XZ
extern "C" void* MS_ABI impl___0CShellManager__QEAA_XZ(CShellManager* pThis) {
    return pThis ? new(pThis) CShellManager() : nullptr;
}
// Symbol: ??1CShellManager@@UEAA@XZ
extern "C" void MS_ABI impl___1CShellManager__UEAA_XZ(CShellManager* pThis) {
    if (pThis) pThis->CShellManager::~CShellManager();
}
