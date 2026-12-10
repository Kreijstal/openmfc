// CShellManager — OpenMFC implementation.
// Sources: cbarcore.cpp, mfccore.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/CbarcoreSupport.h"
#include "detail/MfccoreSupport.h"

extern "C" void MS_ABI impl__AfxThrowInvalidArgException__YAXXZ();
static void* ShellAllocate(CShellManager* self, UINT bytes) {
    if (!self->m_pMalloc) { impl__AfxThrowInvalidArgException__YAXXZ(); return nullptr; }
    void* memory = self->m_pMalloc->Alloc(bytes);
    if (memory) memset(memory, 0, bytes);
    return memory;
}
// Symbol: ?BrowseCallbackProc@CShellManager@@KAHPEAUHWND__@@I_J1@Z
extern "C" int MS_ABI impl__BrowseCallbackProc_CShellManager__KAHPEAUHWND____I_J1_Z(
    HWND hwnd, UINT msg, intptr_t, intptr_t data) {
    if (msg == BFFM_INITIALIZED && hwnd && data) {
        const wchar_t* path = reinterpret_cast<CShellManager*>(data)->m_lpszInitialPath;
        if (path) ::SendMessageW(hwnd, BFFM_SETSELECTIONW, TRUE, reinterpret_cast<LPARAM>(path));
    }
    return 0;
}
// Symbol: ?GetItemSize@CShellManager@@QEAAIPEFBU_ITEMIDLIST@@@Z
extern "C" UINT MS_ABI impl__GetItemSize_CShellManager__QEAAIPEFBU_ITEMIDLIST___Z(void*, const ITEMIDLIST* pidl) {
    if (!pidl) return 0;
    UINT size = sizeof(USHORT);
    const ITEMIDLIST* current = pidl;
    while (current->mkid.cb != 0) {
        size += current->mkid.cb;
        current = reinterpret_cast<const ITEMIDLIST*>(
            reinterpret_cast<const BYTE*>(current) + current->mkid.cb);
    }
    return size;
}
// Symbol: ?GetItemCount@CShellManager@@QEAAIPEFBU_ITEMIDLIST@@@Z
extern "C" UINT MS_ABI impl__GetItemCount_CShellManager__QEAAIPEFBU_ITEMIDLIST___Z(void*, const ITEMIDLIST* pidl) {
    UINT count = 0;
    for (const ITEMIDLIST* current = pidl; current && current->mkid.cb != 0;
         current = reinterpret_cast<const ITEMIDLIST*>(reinterpret_cast<const BYTE*>(current) + current->mkid.cb)) {
        ++count;
    }
    return count;
}
// Symbol: ?CreateItem@CShellManager@@QEAAPEFAU_ITEMIDLIST@@I@Z
extern "C" ITEMIDLIST* MS_ABI impl__CreateItem_CShellManager__QEAAPEFAU_ITEMIDLIST__I_Z(void* self, UINT bytes) {
    return static_cast<ITEMIDLIST*>(ShellAllocate(static_cast<CShellManager*>(self), bytes));
}
// Symbol: ?CopyItem@CShellManager@@QEAAPEFAU_ITEMIDLIST@@PEFBU2@@Z
extern "C" ITEMIDLIST* MS_ABI impl__CopyItem_CShellManager__QEAAPEFAU_ITEMIDLIST__PEFBU2__Z(void* pThis, const ITEMIDLIST* pidl) {
    UINT size = impl__GetItemSize_CShellManager__QEAAIPEFBU_ITEMIDLIST___Z(pThis, pidl);
    if (size == 0) return nullptr;
    auto* copy = static_cast<ITEMIDLIST*>(ShellAllocate(static_cast<CShellManager*>(pThis), size));
    if (copy) memcpy(copy, pidl, size);
    return copy;
}
// Symbol: ?ConcatenateItem@CShellManager@@QEAAPEFAU_ITEMIDLIST@@PEFBU2@0@Z
extern "C" ITEMIDLIST* MS_ABI impl__ConcatenateItem_CShellManager__QEAAPEFAU_ITEMIDLIST__PEFBU2_0_Z(
    void* pThis, const ITEMIDLIST* left, const ITEMIDLIST* right) {
    const UINT leftSize = impl__GetItemSize_CShellManager__QEAAIPEFBU_ITEMIDLIST___Z(pThis, left);
    const UINT rightSize = impl__GetItemSize_CShellManager__QEAAIPEFBU_ITEMIDLIST___Z(pThis, right);
    if (leftSize == 0) return impl__CopyItem_CShellManager__QEAAPEFAU_ITEMIDLIST__PEFBU2__Z(pThis, right);
    if (rightSize == 0) return impl__CopyItem_CShellManager__QEAAPEFAU_ITEMIDLIST__PEFBU2__Z(pThis, left);
    auto* combined = static_cast<ITEMIDLIST*>(ShellAllocate(static_cast<CShellManager*>(pThis), leftSize + rightSize - sizeof(USHORT)));
    if (!combined) return nullptr;
    memcpy(combined, left, leftSize - sizeof(USHORT));
    memcpy(reinterpret_cast<BYTE*>(combined) + leftSize - sizeof(USHORT), right, rightSize);
    return combined;
}
// Symbol: ?FreeItem@CShellManager@@QEAAXPEFAU_ITEMIDLIST@@@Z
extern "C" void MS_ABI impl__FreeItem_CShellManager__QEAAXPEFAU_ITEMIDLIST___Z(void* self, ITEMIDLIST* pidl) {
    static_cast<CShellManager*>(self)->FreeItem(pidl);
}
// Symbol: ?GetNextItem@CShellManager@@QEAAPEFAU_ITEMIDLIST@@PEFBU2@@Z
extern "C" ITEMIDLIST* MS_ABI impl__GetNextItem_CShellManager__QEAAPEFAU_ITEMIDLIST__PEFBU2__Z(void*, const ITEMIDLIST* pidl) {
    if (!pidl || pidl->mkid.cb == 0) return nullptr;
    auto* next = reinterpret_cast<ITEMIDLIST*>(const_cast<BYTE*>(reinterpret_cast<const BYTE*>(pidl)) + pidl->mkid.cb);
    return next;
}
// Symbol: ?GetParentItem@CShellManager@@QEAAHPEFBU_ITEMIDLIST@@AEAPEFAU2@@Z
extern "C" int MS_ABI impl__GetParentItem_CShellManager__QEAAHPEFBU_ITEMIDLIST__AEAPEFAU2__Z(
    void* pThis, const ITEMIDLIST* pidl, ITEMIDLIST** parent) {
    // Retail 0x12cf30 returns the parent's depth, or -1 for no item.
    if (!pidl || !pidl->mkid.cb) return -1;
    UINT count = impl__GetItemCount_CShellManager__QEAAIPEFBU_ITEMIDLIST___Z(pThis, pidl);
    if (count == 1) {
        if (FAILED(::SHGetSpecialFolderLocation(nullptr, CSIDL_DESKTOP, parent))) impl__AfxThrowInvalidArgException__YAXXZ();
        return 0;
    }
    USHORT bytes = 0;
    const ITEMIDLIST* current = pidl;
    for (UINT i = 0; i != count - 1; ++i) {
        bytes = USHORT(bytes + current->mkid.cb);
        current = reinterpret_cast<const ITEMIDLIST*>(reinterpret_cast<const BYTE*>(current) + current->mkid.cb);
    }
    *parent = static_cast<ITEMIDLIST*>(ShellAllocate(static_cast<CShellManager*>(pThis), UINT(bytes) + 2));
    memcpy(*parent, pidl, bytes);
    return static_cast<int>(count) - 1;
}
// Symbol: ?ItemFromPath@CShellManager@@QEAAJPEB_WAEAPEFAU_ITEMIDLIST@@@Z
extern "C" HRESULT MS_ABI impl__ItemFromPath_CShellManager__QEAAJPEB_WAEAPEFAU_ITEMIDLIST___Z(
    void*, const wchar_t* path, ITEMIDLIST** pidl) {
    if (pidl) *pidl = nullptr;
    if (!path || !pidl) return E_INVALIDARG;
    SFGAOF attributes = 0;
    return ::SHParseDisplayName(path, nullptr, reinterpret_cast<PIDLIST_ABSOLUTE*>(pidl), 0, &attributes);
}
// Symbol: ?BrowseForFolder@CShellManager@@QEAAHAEAV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@PEAVCWnd@@PEB_W2IPEAH@Z
extern "C" int MS_ABI impl__BrowseForFolder_CShellManager__QEAAHAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__PEAVCWnd__PEB_W2IPEAH_Z(
    void* pThis, CString* outFolder, CWnd* parent, const wchar_t* initialFolder, const wchar_t* title, UINT flags, int* image) {
    wchar_t displayName[MAX_PATH] = {};
    BROWSEINFOW bi = {};
    bi.hwndOwner = parent ? parent->GetSafeHwnd() : nullptr;
    bi.pszDisplayName = displayName;
    bi.lpszTitle = title;
    bi.ulFlags = flags;
    bi.lpfn = reinterpret_cast<BFFCALLBACK>(impl__BrowseCallbackProc_CShellManager__KAHPEAUHWND____I_J1_Z);
    static_cast<CShellManager*>(pThis)->m_lpszInitialPath = initialFolder;
    bi.lParam = reinterpret_cast<LPARAM>(pThis);
    bi.iImage = -1;
    PIDLIST_ABSOLUTE pidl = ::SHBrowseForFolderW(&bi);
    if (!pidl) { static_cast<CShellManager*>(pThis)->m_lpszInitialPath = nullptr; return FALSE; }
    wchar_t path[MAX_PATH] = {};
    BOOL ok = ::SHGetPathFromIDListW(pidl, path);
    if (ok && outFolder) *outFolder = path;
    if (ok && image) *image = bi.iImage;
    static_cast<CShellManager*>(pThis)->FreeItem(pidl);
    static_cast<CShellManager*>(pThis)->m_lpszInitialPath = nullptr;
    return ok;
}
// Symbol: ??0CShellManager@@QEAA@XZ
extern "C" void* MS_ABI impl___0CShellManager__QEAA_XZ(CShellManager* pThis) {
    return pThis ? new(pThis) CShellManager() : nullptr;
}
// Symbol: ??1CShellManager@@UEAA@XZ
extern "C" void MS_ABI impl___1CShellManager__UEAA_XZ(CShellManager* pThis) {
    if (pThis) pThis->CShellManager::~CShellManager();
}
// Implemented in cbarcore.cpp; this unit had a second, unlinked copy.
// Symbol: ?BrowseCallbackProc@CShellManager@@KAHPEAUHWND__@@I_J1@Z
// Implemented in cbarcore.cpp; this unit had a second, unlinked copy.
// Symbol: ?BrowseForFolder@CShellManager@@QEAAHAEAV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@PEAVCWnd@@PEB_W2IPEAH@Z
// Implemented in cbarcore.cpp; this unit had a second, unlinked copy.
// Symbol: ?ConcatenateItem@CShellManager@@QEAAPEFAU_ITEMIDLIST@@PEFBU2@0@Z
// Implemented in cbarcore.cpp; this unit had a second, unlinked copy.
// Symbol: ?CopyItem@CShellManager@@QEAAPEFAU_ITEMIDLIST@@PEFBU2@@Z
// Implemented in cbarcore.cpp; this unit had a second, unlinked copy.
// Symbol: ?CreateItem@CShellManager@@QEAAPEFAU_ITEMIDLIST@@I@Z
// Implemented in cbarcore.cpp; this unit had a second, unlinked copy.
// Symbol: ?FreeItem@CShellManager@@QEAAXPEFAU_ITEMIDLIST@@@Z
// Implemented in cbarcore.cpp; this unit had a second, unlinked copy.
// Symbol: ?GetItemCount@CShellManager@@QEAAIPEFBU_ITEMIDLIST@@@Z
// Implemented in cbarcore.cpp; this unit had a second, unlinked copy.
// Symbol: ?GetItemSize@CShellManager@@QEAAIPEFBU_ITEMIDLIST@@@Z
// Implemented in cbarcore.cpp; this unit had a second, unlinked copy.
// Symbol: ?GetNextItem@CShellManager@@QEAAPEFAU_ITEMIDLIST@@PEFBU2@@Z
// Implemented in cbarcore.cpp; this unit had a second, unlinked copy.
// Symbol: ?GetParentItem@CShellManager@@QEAAHPEFBU_ITEMIDLIST@@AEAPEFAU2@@Z
// Implemented in cbarcore.cpp; this unit had a second, unlinked copy.
// Symbol: ?ItemFromPath@CShellManager@@QEAAJPEB_WAEAPEFAU_ITEMIDLIST@@@Z
int CALLBACK CShellManager::BrowseCallbackProc(HWND hwnd, UINT uMsg, LPARAM, LPARAM lpData) {
    if (uMsg == BFFM_INITIALIZED && lpData != 0) {
        const wchar_t* path = reinterpret_cast<CShellManager*>(lpData)->m_lpszInitialPath;
        if (path) ::SendMessageW(hwnd, BFFM_SETSELECTIONW, TRUE, reinterpret_cast<LPARAM>(path));
    }
    return 0;
}
BOOL CShellManager::BrowseForFolder(CString& strOutFolder, CWnd* pWndParent, const wchar_t* lpszInitialFolder,
                                    const wchar_t* lpszTitle, UINT ulFlags, int* piFolderImage) {
    using SHBrowseForFolderWFn = LPITEMIDLIST (WINAPI*)(LPBROWSEINFOW);
    using SHGetPathFromIDListWFn = BOOL (WINAPI*)(LPCITEMIDLIST, LPWSTR);

    auto browseForFolder = LoadShell32Function<SHBrowseForFolderWFn>("SHBrowseForFolderW");
    auto getPathFromIDList = LoadShell32Function<SHGetPathFromIDListWFn>("SHGetPathFromIDListW");
    if (!browseForFolder || !getPathFromIDList) { m_lpszInitialPath = nullptr; return FALSE; }

    wchar_t displayName[MAX_PATH] = {};
    BROWSEINFOW browseInfo = {};
    browseInfo.hwndOwner = pWndParent ? pWndParent->GetSafeHwnd() : nullptr;
    browseInfo.pszDisplayName = displayName;
    browseInfo.lpszTitle = lpszTitle;
    browseInfo.ulFlags = ulFlags;
    browseInfo.lpfn = &CShellManager::BrowseCallbackProc;
    m_lpszInitialPath = lpszInitialFolder;
    browseInfo.lParam = reinterpret_cast<LPARAM>(this);
    browseInfo.iImage = -1;

    LPITEMIDLIST selected = browseForFolder(&browseInfo);
    if (!selected) { m_lpszInitialPath = nullptr; return FALSE; }

    wchar_t path[MAX_PATH] = {};
    BOOL ok = getPathFromIDList(selected, path);
    if (ok) strOutFolder = path;
    if (ok && piFolderImage) *piFolderImage = browseInfo.iImage;
    FreeItem(selected);
    m_lpszInitialPath = nullptr;
    return ok;
}
LPITEMIDLIST CShellManager::CreateItem(UINT bytes) { return static_cast<LPITEMIDLIST>(ShellAllocate(this, bytes)); }
void CShellManager::FreeItem(LPITEMIDLIST pidl) {
    if (!m_pMalloc) { impl__AfxThrowInvalidArgException__YAXXZ(); return; }
    if (pidl) m_pMalloc->Free(pidl);
}
UINT CShellManager::GetItemSize(LPCITEMIDLIST pidl) {
    if (!pidl) return 0;
    UINT total = 0;
    const BYTE* cursor = reinterpret_cast<const BYTE*>(pidl);
    for (;;) {
        const auto* item = reinterpret_cast<LPCITEMIDLIST>(cursor);
        total += sizeof(USHORT);
        if (item->mkid.cb == 0) break;
        total += item->mkid.cb - sizeof(USHORT);
        cursor += item->mkid.cb;
    }
    return total;
}
UINT CShellManager::GetItemCount(LPCITEMIDLIST pidl) {
    if (!pidl) return 0;
    UINT count = 0;
    const BYTE* cursor = reinterpret_cast<const BYTE*>(pidl);
    for (;;) {
        const auto* item = reinterpret_cast<LPCITEMIDLIST>(cursor);
        if (item->mkid.cb == 0) break;
        ++count;
        cursor += item->mkid.cb;
    }
    return count;
}
LPITEMIDLIST CShellManager::GetNextItem(LPCITEMIDLIST pidl) {
    if (!pidl || pidl->mkid.cb == 0) return nullptr;
    return reinterpret_cast<LPITEMIDLIST>(const_cast<BYTE*>(reinterpret_cast<const BYTE*>(pidl)) + pidl->mkid.cb);
}
LPITEMIDLIST CShellManager::CopyItem(LPCITEMIDLIST pidl) {
    UINT bytes = GetItemSize(pidl);
    if (bytes == 0) return nullptr;
    LPITEMIDLIST copy = CreateItem(bytes);
    if (copy) std::memcpy(copy, pidl, bytes);
    return copy;
}
LPITEMIDLIST CShellManager::ConcatenateItem(LPCITEMIDLIST pidl1, LPCITEMIDLIST pidl2) {
    if (!pidl1) return CopyItem(pidl2);
    if (!pidl2) return CopyItem(pidl1);

    UINT size1 = GetItemSize(pidl1);
    UINT size2 = GetItemSize(pidl2);
    if (size1 == 0 || size2 == 0) return nullptr;

    UINT payload1 = size1 - sizeof(USHORT);
    LPITEMIDLIST combined = CreateItem(payload1 + size2);
    if (!combined) return nullptr;

    std::memcpy(combined, pidl1, payload1);
    std::memcpy(reinterpret_cast<BYTE*>(combined) + payload1, pidl2, size2);
    return combined;
}
BOOL CShellManager::GetParentItem(LPCITEMIDLIST pidl, LPITEMIDLIST& pidlParent) {
    return impl__GetParentItem_CShellManager__QEAAHPEFBU_ITEMIDLIST__AEAPEFAU2__Z(this, pidl, &pidlParent);
}
HRESULT CShellManager::ItemFromPath(const wchar_t* lpszPath, LPITEMIDLIST& pidl) {
    pidl = nullptr;
    if (!lpszPath || *lpszPath == L'\0') return E_INVALIDARG;

    using SHParseDisplayNameFn = HRESULT (WINAPI*)(PCWSTR, IBindCtx*, PIDLIST_ABSOLUTE*, SFGAOF, SFGAOF*);
    auto parseDisplayName = LoadShell32Function<SHParseDisplayNameFn>("SHParseDisplayName");
    if (parseDisplayName) {
        PIDLIST_ABSOLUTE absolute = nullptr;
        HRESULT hr = parseDisplayName(lpszPath, nullptr, &absolute, 0, nullptr);
        if (SUCCEEDED(hr)) pidl = absolute;
        return hr;
    }

    PIDLIST_ABSOLUTE absolute = nullptr;
    IShellFolder* desktop = nullptr;
    HRESULT hr = ::SHGetDesktopFolder(&desktop);
    if (FAILED(hr)) return hr;

    SFGAOF attributes = 0;
    ULONG chEaten = 0;
    hr = desktop->ParseDisplayName(nullptr, nullptr, const_cast<LPWSTR>(lpszPath), &chEaten, &absolute, &attributes);
    desktop->Release();
    if (SUCCEEDED(hr)) pidl = absolute;
    return hr;
}

extern "C" void* impl__afxShellManager__3PEAVCShellManager__EA;
CShellManager::CShellManager() {
    // Retail 0x12c9c0.
    if (impl__afxShellManager__3PEAVCShellManager__EA) AfxThrowInvalidArgException();
    impl__afxShellManager__3PEAVCShellManager__EA = this;
    m_lpszInitialPath = nullptr;
    if (FAILED(::SHGetMalloc(&m_pMalloc))) AfxThrowInvalidArgException();
}
CShellManager::~CShellManager() {
    // Retail 0x12ca60.
    impl__afxShellManager__3PEAVCShellManager__EA = nullptr;
    if (m_pMalloc) { m_pMalloc->Release(); m_pMalloc = nullptr; }
}
