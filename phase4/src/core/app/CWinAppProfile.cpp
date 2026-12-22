#define OPENMFC_APPCORE_IMPL
#include "detail/CWinAppSupport.h"
#include "detail/AppProfile.h"
#include <memory>
#include <cwchar>

namespace openmfc::detail::cwinapp {
std::unordered_map<const CWinApp*, AppRuntimeState> g_appRuntimeStates;
}

namespace {
struct KeyCloser {
    void operator()(HKEY key) const { ::RegCloseKey(key); }
};
using ProfileKey = std::unique_ptr<std::remove_pointer_t<HKEY>, KeyCloser>;

ProfileKey OpenProfileKey(CWinApp* app, LPCWSTR section = nullptr) {
    if (!app || !app->m_pszRegistryKey || !app->m_pszProfileName) return {};
    std::wstring path = L"Software\\";
    path += app->m_pszRegistryKey;
    path += L"\\";
    path += app->m_pszProfileName;
    if (section) {
        path += L"\\";
        path += section;
    }
    HKEY key = nullptr;
    if (::RegCreateKeyExW(HKEY_CURRENT_USER, path.c_str(), 0, nullptr, 0,
            KEY_READ | KEY_WRITE, nullptr, &key, nullptr) != ERROR_SUCCESS) return {};
    return ProfileKey(key);
}

bool WriteRegistryEntry(CWinApp* app, LPCWSTR section, LPCWSTR entry, DWORD type,
                        const void* value, DWORD size) {
    auto key = OpenProfileKey(app, section);
    return key && ::RegSetValueExW(key.get(), entry, 0, type,
        static_cast<const BYTE*>(value), size) == ERROR_SUCCESS;
}

// Callers that have not yet initialized a registry key or an INI filename
// can use a profile for the lifetime of the app without touching WIN.INI.
std::wstring MakeProfileKey(const wchar_t* section, const wchar_t* entry) {
    std::wstring key = section ? section : L"";
    key.push_back(L'\x1f');
    key.append(entry ? entry : L"");
    return key;
}

template<class Map>
void EraseProfileSection(Map& entries, const std::wstring& prefix) {
    for (auto it = entries.begin(); it != entries.end();) {
        if (it->first.compare(0, prefix.size(), prefix) == 0)
            it = entries.erase(it);
        else
            ++it;
    }
}
}

// Symbol: ?GetAppRegistryKey@CWinApp@@QEAAPEAUHKEY__@@PEAVCAtlTransactionManager@ATL@@@Z
extern "C" HKEY MS_ABI impl__GetAppRegistryKey_CWinApp__QEAAPEAUHKEY____PEAVCAtlTransactionManager_ATL___Z(CWinApp* app, void*) {
    return OpenProfileKey(app).release();
}
// Symbol: ?GetSectionKey@CWinApp@@QEAAPEAUHKEY__@@PEB_WPEAVCAtlTransactionManager@ATL@@@Z
extern "C" HKEY MS_ABI impl__GetSectionKey_CWinApp__QEAAPEAUHKEY____PEB_WPEAVCAtlTransactionManager_ATL___Z(CWinApp* app, const wchar_t* section, void*) {
    return section ? OpenProfileKey(app, section).release() : nullptr;
}
// Symbol: ?GetProfileIntW@CWinApp@@UEAAIPEB_W0H@Z
extern "C" unsigned int MS_ABI impl__GetProfileIntW_CWinApp__UEAAIPEB_W0H_Z(
    CWinApp* pThis, const wchar_t* section, const wchar_t* entry, int defaultValue) {
    if (!pThis) return static_cast<unsigned int>(defaultValue);
    if (pThis->m_pszRegistryKey) {
        auto key = OpenProfileKey(pThis, section);
        DWORD value, type, bytes = sizeof(value);
        if (key && ::RegQueryValueExW(key.get(), entry, nullptr, &type,
            reinterpret_cast<BYTE*>(&value), &bytes) == ERROR_SUCCESS &&
            type == REG_DWORD && bytes == sizeof(value)) return value;
        return static_cast<UINT>(defaultValue);
    }
    if (pThis->m_pszProfileName)
        return ::GetPrivateProfileIntW(section, entry, defaultValue, pThis->m_pszProfileName);
    const auto& map = g_appRuntimeStates[pThis].profileInts;
    const auto it = map.find(MakeProfileKey(section, entry));
    return it == map.end() ? static_cast<unsigned int>(defaultValue) : it->second;
}
// Symbol: ?GetProfileStringW@CWinApp@@UEAA?AV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@PEB_W00@Z
extern "C" CString* MS_ABI impl__GetProfileStringW_CWinApp__UEAA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__PEB_W00_Z(
    CWinApp* pThis, CString* ret, const wchar_t* section, const wchar_t* entry, const wchar_t* defaultValue) {
    if (!ret) return nullptr;
    const auto* fallback = defaultValue ? defaultValue : L"";
    if (!pThis) return new (ret) CString(fallback);
    if (pThis->m_pszRegistryKey) {
        auto key = OpenProfileKey(pThis, section);
        DWORD type, bytes;
        if (key && ::RegQueryValueExW(key.get(), entry, nullptr, &type, nullptr, &bytes) == ERROR_SUCCESS &&
                type == REG_SZ && bytes % sizeof(wchar_t) == 0) {
            std::vector<wchar_t> text(bytes / sizeof(wchar_t) + 1);
            if (::RegQueryValueExW(key.get(), entry, nullptr, &type,
                reinterpret_cast<BYTE*>(text.data()), &bytes) == ERROR_SUCCESS && type == REG_SZ)
                return new (ret) CString(text.data());
        }
        return new (ret) CString(fallback);
    }
    if (pThis->m_pszProfileName) {
        wchar_t text[4096];
        ::GetPrivateProfileStringW(section, entry, fallback, text, 4096, pThis->m_pszProfileName);
        return new (ret) CString(text);
    }
    const auto& map = g_appRuntimeStates[pThis].profileStrings;
    const auto it = map.find(MakeProfileKey(section, entry));
    return new (ret) CString(it == map.end() ? fallback : it->second.c_str());
}
// Symbol: ?GetProfileBinary@CWinApp@@UEAAHPEB_W0PEAPEAEPEAI@Z
extern "C" int MS_ABI impl__GetProfileBinary_CWinApp__UEAAHPEB_W0PEAPEAEPEAI_Z(
    CWinApp* pThis, const wchar_t* section, const wchar_t* entry, unsigned char** ppData, unsigned int* pBytes) {
    if (ppData) *ppData = nullptr;
    if (pBytes) *pBytes = 0;
    if (!pThis || !ppData || !pBytes) return FALSE;

    if (pThis->m_pszRegistryKey) {
        auto key = OpenProfileKey(pThis, section);
        DWORD type, size;
        if (!key || ::RegQueryValueExW(key.get(), entry, nullptr, &type, nullptr, &size) != ERROR_SUCCESS ||
                type != REG_BINARY) return FALSE;
        auto buffer = std::make_unique<BYTE[]>(size);
        if (::RegQueryValueExW(key.get(), entry, nullptr, &type, buffer.get(), &size) != ERROR_SUCCESS ||
                type != REG_BINARY) return FALSE;
        *ppData = buffer.release();
        *pBytes = size;
        return TRUE;
    }
    if (pThis->m_pszProfileName) {
        wchar_t text[4096];
        DWORD chars = ::GetPrivateProfileStringW(section, entry, L"", text, 4096, pThis->m_pszProfileName);
        if (!chars || chars % 2 != 0) return FALSE;
        auto buffer = std::make_unique<BYTE[]>(chars / 2);
        // MFC's INI representation stores the low nibble first as A..P.
        for (DWORD i = 0; i < chars; i += 2)
            buffer[i / 2] = static_cast<BYTE>((text[i] - L'A') + 16 * (text[i + 1] - L'A'));
        *ppData = buffer.release();
        *pBytes = chars / 2;
        return TRUE;
    }
    const auto& map = g_appRuntimeStates[pThis].profileBinary;
    const auto it = map.find(MakeProfileKey(section, entry));
    if (it == map.end()) return FALSE;

    const std::vector<unsigned char>& data = it->second;
    if (data.empty()) return FALSE;

    unsigned char* copy = new (std::nothrow) unsigned char[data.size()];
    if (!copy) return FALSE;
    std::memcpy(copy, data.data(), data.size());
    *ppData = copy;
    *pBytes = static_cast<unsigned int>(data.size());
    return TRUE;
}
// Symbol: ?WriteProfileInt@CWinApp@@UEAAHPEB_W0H@Z
extern "C" int MS_ABI impl__WriteProfileInt_CWinApp__UEAAHPEB_W0H_Z(
    CWinApp* pThis, const wchar_t* section, const wchar_t* entry, int value) {
    if (!pThis || !section || !entry) return FALSE;
    if (pThis->m_pszRegistryKey)
        return WriteRegistryEntry(pThis, section, entry, REG_DWORD, &value, sizeof(value));
    if (pThis->m_pszProfileName)
        return ::WritePrivateProfileStringW(section, entry, std::to_wstring(value).c_str(), pThis->m_pszProfileName);
    g_appRuntimeStates[pThis].profileInts[MakeProfileKey(section, entry)] = static_cast<unsigned int>(value);
    return TRUE;
}
// Symbol: ?WriteProfileStringW@CWinApp@@UEAAHPEB_W00@Z
extern "C" int MS_ABI impl__WriteProfileStringW_CWinApp__UEAAHPEB_W00_Z(
    CWinApp* pThis, const wchar_t* section, const wchar_t* entry, const wchar_t* value) {
    if (!pThis || !section) return FALSE;
    if (pThis->m_pszRegistryKey) {
        if (!entry || !value) {
            auto key = OpenProfileKey(pThis, entry ? section : nullptr);
            if (!key) return FALSE;
            const auto code = entry ? ::RegDeleteValueW(key.get(), entry) : ::RegDeleteKeyW(key.get(), section);
            return code == ERROR_SUCCESS;
        }
        const size_t count = std::wcslen(value) + 1;
        return count <= MAXDWORD / sizeof(wchar_t) && WriteRegistryEntry(
            pThis, section, entry, REG_SZ, value, static_cast<DWORD>(count * sizeof(wchar_t)));
    }
    if (pThis->m_pszProfileName)
        return ::WritePrivateProfileStringW(section, entry, value, pThis->m_pszProfileName);
    auto& state = g_appRuntimeStates[pThis];
    const std::wstring key = MakeProfileKey(section, entry);
    if (!entry) {
        EraseProfileSection(state.profileInts, key);
        EraseProfileSection(state.profileStrings, key);
        EraseProfileSection(state.profileBinary, key);
    } else if (!value) {
        state.profileInts.erase(key);
        state.profileStrings.erase(key);
        state.profileBinary.erase(key);
    } else {
        state.profileStrings[key] = value;
    }
    return TRUE;
}
// Symbol: ?WriteProfileBinary@CWinApp@@UEAAHPEB_W0PEAEI@Z
extern "C" int MS_ABI impl__WriteProfileBinary_CWinApp__UEAAHPEB_W0PEAEI_Z(
    CWinApp* pThis, const wchar_t* section, const wchar_t* entry, unsigned char* data, unsigned int bytes) {
    if (!pThis || !section || !entry) return FALSE;
    if (bytes && !data) return FALSE;
    if (pThis->m_pszRegistryKey)
        return WriteRegistryEntry(pThis, section, entry, REG_BINARY, data, bytes);
    if (pThis->m_pszProfileName) {
        std::wstring text;
        text.reserve(static_cast<size_t>(bytes) * 2);
        for (UINT i = 0; i != bytes; ++i) {
            text += static_cast<wchar_t>(L'A' + (data[i] & 15));
            text += static_cast<wchar_t>(L'A' + (data[i] >> 4));
        }
        return ::WritePrivateProfileStringW(section, entry, text.c_str(), pThis->m_pszProfileName);
    }
    std::vector<unsigned char> blob;
    if (data && bytes != 0) blob.assign(data, data + bytes);
    g_appRuntimeStates[pThis].profileBinary[MakeProfileKey(section, entry)] = std::move(blob);
    return TRUE;
}
