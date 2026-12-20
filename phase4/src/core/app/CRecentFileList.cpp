// Application recent files. SDK clients access m_arrNames and m_nSize inline.
#define OPENMFC_APPCORE_IMPL

#include "detail/AppProfile.h"
#include "detail/CWinAppSupport.h"
#include "detail/RecentFileList.h"
#include "detail/SdkVirtual.h"
#include <shlobj.h>

extern "C" int MS_ABI impl__AfxComparePath__YAHPEB_W0_Z(LPCWSTR, LPCWSTR);
extern "C" void MS_ABI impl__AfxThrowFileException__YAXHJPEB_W_Z(int, long, LPCWSTR);
extern "C" CString* MS_ABI impl__GetProfileStringW_CWinApp__UEAA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__PEB_W00_Z(
    CWinApp*, CString*, LPCWSTR, LPCWSTR, LPCWSTR);

namespace {
bool SupportsAppID() {
    const auto* app = AfxGetApp();
    return app && app->m_bIsWindows7;
}

void AddShellItem(IShellItem* item, LPCWSTR appID) {
    if (!item || !SupportsAppID()) return;
    SHARDAPPIDINFO info{item, appID ? appID : L""};
    ::SHAddToRecentDocs(SHARD_APPIDINFO, &info);
}

// Retain the drive and first directory (or server and share for UNC
// paths) and as many complete trailing directories as fit.
std::wstring Abbreviate(const std::wstring& path, size_t leaf, int limit, BOOL atLeastName) {
    if (limit == -1 || static_cast<int>(path.size()) <= limit) return path;
    const auto name = path.substr(leaf);
    if (limit < static_cast<int>(name.size())) return atLeastName ? name : L"";
    if (leaf <= 3) return name;
    size_t root = 2;
    if (path.compare(0, 2, L"\\\\") == 0) root = path.find(L'\\', root);
    if (root == std::wstring::npos) return name;
    root = path.find(L'\\', root + 1);
    if (root == std::wstring::npos || root + 5 + name.size() > static_cast<size_t>(limit)) return name;
    for (auto tail = path.find(L'\\', root + 1); tail != std::wstring::npos;
            tail = path.find(L'\\', tail + 1)) {
        if (root + 4 + path.size() - tail <= static_cast<size_t>(limit))
            return path.substr(0, root) + L"\\..." + path.substr(tail);
    }
    return name;
}
}

CRecentFileList::CRecentFileList(UINT start, LPCWSTR section, LPCWSTR format, int size, int maxLength)
    : m_nSize(size), m_strSectionName(section), m_strEntryFormat(format),
      m_nStart(start), m_nMaxDisplayLength(maxLength) {
    if (size < 0) AfxThrowInvalidArgException();
    m_arrNames = new CString[size];
}

CRecentFileList::~CRecentFileList() {
    delete[] m_arrNames;
}

void CRecentFileList::Add(LPCWSTR path) {
    if (!path || std::wcslen(path) >= MAX_PATH)
        impl__AfxThrowFileException__YAXHJPEB_W_Z(3, -1, nullptr);
    if (m_nSize <= 0) return;
    wchar_t full[MAX_PATH];
    const DWORD count = ::GetFullPathNameW(path, MAX_PATH, full, nullptr);
    if (!count || count >= MAX_PATH) wcscpy_s(full, path);
    int index = 0;
    while (index < m_nSize - 1 && !impl__AfxComparePath__YAHPEB_W0_Z(m_arrNames[index], full))
        ++index;
    for (; index > 0; --index) m_arrNames[index] = m_arrNames[index - 1];
    m_arrNames[0] = full;
    ::SHAddToRecentDocs(SHARD_PATHW, full);
}

void CRecentFileList::Add(LPCWSTR path, LPCWSTR appID) {
    Add(path);
    if (!SupportsAppID()) return;
    IShellItem* item = nullptr;
    if (FAILED(::SHCreateItemFromParsingName(path, nullptr, IID_PPV_ARGS(&item)))) AfxThrowInvalidArgException();
    if (item) {
        AddShellItem(item, appID);
        item->Release();
    }
}

void CRecentFileList::Remove(int index) {
    if (index < 0 || index >= m_nSize) AfxThrowInvalidArgException();
    for (; index + 1 < m_nSize; ++index) m_arrNames[index] = m_arrNames[index + 1];
    m_arrNames[index].Empty();
}

BOOL CRecentFileList::GetDisplayName(CString& name, int index, LPCWSTR directory,
                                      int directoryLength, BOOL atLeastName) const {
    if (index < 0 || index >= m_nSize) AfxThrowInvalidArgException();
    if (!directory || m_arrNames[index].IsEmpty()) return FALSE;
    std::wstring path = m_arrNames[index].GetString();
    const auto leaf = static_cast<size_t>(FindFileNamePart(path.c_str()) - path.c_str());
    const bool local = directoryLength == leaf &&
        impl__AfxComparePath__YAHPEB_W0_Z(directory, path.substr(0, leaf).c_str());
    if (local || m_nMaxDisplayLength != -1) {
        wchar_t title[MAX_PATH];
        if (!::GetFileTitleW(path.c_str() + leaf, title, MAX_PATH)) path.replace(leaf, path.size() - leaf, title);
    }
    name = local ? path.c_str() + leaf : Abbreviate(path, leaf, m_nMaxDisplayLength, atLeastName).c_str();
    return TRUE;
}

void CRecentFileList::ReadList() {
    auto* app = AfxGetApp();
    if (!app) return;
    const auto read = openmfc::detail::sdk::Callback(app, 0x118,
        impl__GetProfileStringW_CWinApp__UEAA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__PEB_W00_Z);
    for (int i = 0; i < m_nSize; ++i) {
        CString key;
        key.Format(m_strEntryFormat, i + 1);
        alignas(CString) BYTE buffer[sizeof(CString)];
        CString* value = read(app, reinterpret_cast<CString*>(buffer), m_strSectionName, key, nullptr);
        m_arrNames[i] = *value;
        value->~CString();
    }
}

void CRecentFileList::WriteList() {
    auto* app = AfxGetApp();
    if (!app) return;
    const auto write = openmfc::detail::sdk::Callback(app, 0x120, impl__WriteProfileStringW_CWinApp__UEAAHPEB_W00_Z);
    write(app, m_strSectionName, nullptr, nullptr);
    for (int i = 0; i < m_nSize; ++i) {
        if (m_arrNames[i].IsEmpty()) continue;
        CString key;
        key.Format(m_strEntryFormat, i + 1);
        write(app, m_strSectionName, key, m_arrNames[i]);
    }
}

void CRecentFileList::UpdateMenu(CCmdUI* ui) {
    if (!ui) AfxThrowInvalidArgException();
    const HMENU menu = ui->m_pMenu ? ui->m_pMenu->GetSafeHmenu() : nullptr;
    if (menu && m_strOriginal.IsEmpty()) {
        const int length = ::GetMenuStringW(menu, ui->m_nID, nullptr, 0, MF_BYCOMMAND);
        std::vector<wchar_t> title(length + 1);
        ::GetMenuStringW(menu, ui->m_nID, title.data(), length + 1, MF_BYCOMMAND);
        m_strOriginal = title.data();
    }
    if (!m_nSize || m_arrNames[0].IsEmpty()) {
        if (!m_strOriginal.IsEmpty()) ui->SetText(m_strOriginal);
        ui->Enable(FALSE);
        return;
    }
    if (!menu) return;
    for (int i = 0; i < m_nSize; ++i) ::DeleteMenu(menu, ui->m_nID + i, MF_BYCOMMAND);
    wchar_t directory[MAX_PATH + 1]{};
    DWORD length = ::GetCurrentDirectoryW(MAX_PATH, directory);
    if (length >= MAX_PATH) length = 0;
    directory[length++] = L'\\';
    directory[length] = 0;
    for (int i = 0; i < m_nSize; ++i) {
        CString name;
        if (!GetDisplayName(name, i, directory, length, TRUE)) break;
        const unsigned number = ((i + m_nStart) & 15) + 1;
        std::wstring label = std::to_wstring(number);
        if (number <= 10) label.insert(label.size() - 1, 1, L'&');
        label += L' ';
        for (auto* p = name.GetString(); *p; ++p) {
            if (*p == L'&') label += L'&';
            label += *p;
        }
        ::InsertMenuW(menu, ui->m_nIndex++, MF_BYPOSITION | MF_STRING, ui->m_nID++, label.c_str());
    }
    --ui->m_nIndex;
    ui->m_nIndexMax = ::GetMenuItemCount(menu);
    ui->m_bEnableChanged = TRUE;
}

// Symbol: ??0CRecentFileList@@QEAA@IPEB_W0HH@Z
extern "C" void* MS_ABI impl___0CRecentFileList__QEAA_IPEB_W0HH_Z(
    void* pThis, unsigned int start, const wchar_t* section, const wchar_t* entryFormat, int size, int maxDispLen) {
    return pThis ? new (pThis) CRecentFileList(start, section, entryFormat, size, maxDispLen) : nullptr;
}
// Symbol: ??1CRecentFileList@@UEAA@XZ
extern "C" void MS_ABI impl___1CRecentFileList__UEAA_XZ(CRecentFileList* pThis) {
    if (pThis) pThis->CRecentFileList::~CRecentFileList();
}
// Symbol: ?Add@CRecentFileList@@UEAAXPEB_W@Z
extern "C" void MS_ABI impl__Add_CRecentFileList__UEAAXPEB_W_Z(CRecentFileList* pThis, const wchar_t* pathName) {
    if (pThis) pThis->CRecentFileList::Add(pathName);
}
// Symbol: ?Add@CRecentFileList@@UEAAXPEB_W0@Z
extern "C" void MS_ABI impl__Add_CRecentFileList__UEAAXPEB_W0_Z(CRecentFileList* pThis, const wchar_t* pathName, const wchar_t* appID) {
    if (pThis) pThis->CRecentFileList::Add(pathName, appID);
}
// Symbol: ?Add@CRecentFileList@@QEAAXPEAUIShellItem@@PEB_W@Z
extern "C" void MS_ABI impl__Add_CRecentFileList__QEAAXPEAUIShellItem__PEB_W_Z(CRecentFileList* pThis, IShellItem* pItem, const wchar_t* appID) {
    AddShellItem(pItem, appID);
}
// Symbol: ?Add@CRecentFileList@@QEAAXPEAUIShellLinkW@@PEB_W@Z
extern "C" void MS_ABI impl__Add_CRecentFileList__QEAAXPEAUIShellLinkW__PEB_W_Z(CRecentFileList* pThis, IShellLinkW* pLink, const wchar_t* appID) {
    if (!pLink || !SupportsAppID()) return;
    if (!appID || !*appID) {
        ::SHAddToRecentDocs(SHARD_LINK, pLink);
    } else {
        SHARDAPPIDINFOLINK info{pLink, appID};
        ::SHAddToRecentDocs(SHARD_APPIDINFOLINK, &info);
    }
}
// Symbol: ?Add@CRecentFileList@@QEAAXPEFAU_ITEMIDLIST@@PEB_W@Z
extern "C" void MS_ABI impl__Add_CRecentFileList__QEAAXPEFAU_ITEMIDLIST__PEB_W_Z(
    CRecentFileList* pThis, const ITEMIDLIST* pidl, const wchar_t* appID) {
    if (!pidl || !SupportsAppID()) return;
    SHARDAPPIDINFOIDLIST info{reinterpret_cast<PCIDLIST_ABSOLUTE>(pidl), appID ? appID : L""};
    ::SHAddToRecentDocs(SHARD_APPIDINFOIDLIST, &info);
}
// Symbol: ?Remove@CRecentFileList@@UEAAXH@Z
extern "C" void MS_ABI impl__Remove_CRecentFileList__UEAAXH_Z(CRecentFileList* pThis, int index) {
    if (pThis) pThis->CRecentFileList::Remove(index);
}
// Symbol: ?ReadList@CRecentFileList@@UEAAXXZ
extern "C" void MS_ABI impl__ReadList_CRecentFileList__UEAAXXZ(CRecentFileList* pThis) {
    if (pThis) pThis->CRecentFileList::ReadList();
}
// Symbol: ?WriteList@CRecentFileList@@UEAAXXZ
extern "C" void MS_ABI impl__WriteList_CRecentFileList__UEAAXXZ(CRecentFileList* pThis) {
    if (pThis) pThis->CRecentFileList::WriteList();
}
// Symbol: ?UpdateMenu@CRecentFileList@@UEAAXPEAVCCmdUI@@@Z
extern "C" void MS_ABI impl__UpdateMenu_CRecentFileList__UEAAXPEAVCCmdUI___Z(CRecentFileList* pThis, CCmdUI* pCmdUI) {
    if (pThis) pThis->CRecentFileList::UpdateMenu(pCmdUI);
}
// Symbol: ?GetDisplayName@CRecentFileList@@UEBAHAEAV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@HPEB_WHH@Z
extern "C" int MS_ABI impl__GetDisplayName_CRecentFileList__UEBAHAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__HPEB_WHH_Z(
    const CRecentFileList* pThis, CString* stringOut, int index, const wchar_t* curDir, int nCurDir, int atLeastName) {
    return pThis && stringOut && pThis->CRecentFileList::GetDisplayName(*stringOut, index, curDir, nCurDir, atLeastName);
}
