#define OPENMFC_APPCORE_IMPL

#include "detail/SettingsStore.h"
#include <cwchar>
#include <memory>
#include <new>
#include <vector>

#define MS_ABI __cdecl
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CSettingsStore__SAPEAUCRuntimeClass__XZ();

CSettingsStore::CSettingsStore(BOOL admin, BOOL readOnly)
    : m_hKey(admin ? HKEY_LOCAL_MACHINE : HKEY_CURRENT_USER), m_bReadOnly(readOnly), m_bAdmin(admin) {}
CSettingsStore::~CSettingsStore() { CSettingsStore::Close(); }
CRuntimeClass* CSettingsStore::GetRuntimeClass() const {
    return impl__GetThisClass_CSettingsStore__SAPEAUCRuntimeClass__XZ();
}

BOOL CSettingsStore::Access(LPCWSTR path, bool create) {
    if (!path || (create && (m_bReadOnly || !*path))) return FALSE;
    HKEY next = nullptr;
    const REGSAM access = KEY_READ | (m_bReadOnly ? 0 : KEY_WRITE) | m_samWOW64;
    const LSTATUS status = create
        ? ::RegCreateKeyExW(Root(), path, 0, nullptr, REG_OPTION_NON_VOLATILE, access, nullptr, &next, nullptr)
        : ::RegOpenKeyExW(Root(), path, 0, access, &next);
    if (status != ERROR_SUCCESS) return FALSE;
    CSettingsStore::Close();
    m_hKey = next;
    if (!create) m_strPath = path;
    return TRUE;
}

BOOL CSettingsStore::CreateKey(LPCWSTR path) { return Access(path, true); }
BOOL CSettingsStore::Open(LPCWSTR path) { return Access(path, false); }
void CSettingsStore::Close() {
    if (m_hKey && m_hKey != HKEY_CURRENT_USER && m_hKey != HKEY_LOCAL_MACHINE)
        ::RegCloseKey(m_hKey);
    m_hKey = nullptr;
    m_strPath.Empty();
}

BOOL CSettingsStore::DeleteValue(LPCWSTR name) {
    return !m_bReadOnly && m_hKey && name && ::RegDeleteValueW(m_hKey, name) == ERROR_SUCCESS;
}
BOOL CSettingsStore::DeleteKey(LPCWSTR path, BOOL admin) {
    if (m_bReadOnly || !path || !*path || !path[std::wcsspn(path, L"\\")]) return FALSE;
    return ::RegDeleteTreeW(admin ? HKEY_LOCAL_MACHINE : HKEY_CURRENT_USER, path) == ERROR_SUCCESS;
}

BOOL CSettingsStore::Store(LPCWSTR name, DWORD kind, const void* bytes, DWORD count) {
    if (!name || !m_hKey || m_bReadOnly || (!bytes && count)) return FALSE;
    return ::RegSetValueExW(m_hKey, name, 0, kind, static_cast<const BYTE*>(bytes), count) == ERROR_SUCCESS;
}
BOOL CSettingsStore::Load(LPCWSTR name, DWORD kind, void* bytes, DWORD count) {
    if (!name || !m_hKey) return FALSE;
    DWORD storedType = 0, size = count;
    return ::RegQueryValueExW(m_hKey, name, nullptr, &storedType, static_cast<BYTE*>(bytes), &size) == ERROR_SUCCESS
        && storedType == kind && size == count;
}

BOOL CSettingsStore::Write(LPCWSTR name, DWORD value) {
    return Store(name, REG_DWORD, &value, sizeof(value));
}
BOOL CSettingsStore::Write(LPCWSTR name, int value) {
    return CSettingsStore::Write(name, static_cast<DWORD>(value));
}
BOOL CSettingsStore::Write(LPCWSTR name, LPCWSTR value) {
    if (!value) return FALSE;
    const auto count = std::wcslen(value) + 1;
    return count <= MAXDWORD / sizeof(WCHAR) &&
        Store(name, REG_SZ, value, static_cast<DWORD>(count * sizeof(WCHAR)));
}
BOOL CSettingsStore::Write(LPCWSTR name, const CRect& rect) {
    return Store(name, REG_BINARY, &rect, sizeof(rect));
}
BOOL CSettingsStore::Write(LPCWSTR name, BYTE* bytes, UINT count) {
    return Store(name, REG_BINARY, bytes, count);
}

BOOL CSettingsStore::Read(LPCWSTR name, DWORD& value) {
    DWORD result;
    if (!Load(name, REG_DWORD, &result, sizeof(result))) return FALSE;
    value = result;
    return TRUE;
}
BOOL CSettingsStore::Read(LPCWSTR name, int& value) {
    DWORD result;
    if (!CSettingsStore::Read(name, result)) return FALSE;
    value = static_cast<int>(result);
    return TRUE;
}
BOOL CSettingsStore::Read(LPCWSTR name, CString& value) {
    DWORD type = 0, count = 0;
    if (!name || !m_hKey || ::RegQueryValueExW(m_hKey, name, nullptr, &type, nullptr, &count) != ERROR_SUCCESS ||
        type != REG_SZ || count % sizeof(WCHAR)) return FALSE;
    std::vector<WCHAR> text(count / sizeof(WCHAR) + 1, 0);
    if (!Load(name, type, text.data(), count)) return FALSE;
    value = text.data();
    return TRUE;
}
BOOL CSettingsStore::Read(LPCWSTR name, CRect& rect) {
    CRect result;
    if (!Load(name, REG_BINARY, &result, sizeof(result))) return FALSE;
    rect = result;
    return TRUE;
}
BOOL CSettingsStore::Read(LPCWSTR name, BYTE** bytes, UINT* count) {
    if (!bytes || !count) return FALSE;
    *bytes = nullptr;
    *count = 0;
    DWORD type = 0, size = 0;
    if (!name || !m_hKey || ::RegQueryValueExW(m_hKey, name, nullptr, &type, nullptr, &size) != ERROR_SUCCESS)
        return FALSE;
    *count = size;
    if (type != REG_BINARY || !size) return FALSE;
    auto buffer = std::make_unique<BYTE[]>(size);
    if (!Load(name, type, buffer.get(), size)) return FALSE;
    *bytes = buffer.release();
    return TRUE;
}

// Pointer values carry the runtime-class record. A reference archives the
// existing object's fields so that classes without a factory work as well.
BOOL CSettingsStore::SaveObject(LPCWSTR name, CObject* object, bool withClass) {
    if (m_bReadOnly || !m_hKey || !name) return FALSE;
    try {
        CMemFile file;
        CArchive archive(&file, CArchive::store);
        if (withClass) archive.WriteObject(object);
        else object->Serialize(archive);
        archive.Close();
        auto length = file.GetLength();
        if (length > MAXDWORD) return FALSE;
        std::vector<BYTE> bytes(static_cast<UINT>(length));
        file.Seek(0, CFile::begin);
        if (file.Read(bytes.data(), static_cast<UINT>(length)) != length) return FALSE;
        return Write(name, bytes.data(), static_cast<UINT>(length));
    } catch (CException* error) {
        error->Delete();
        return FALSE;
    }
}
BOOL CSettingsStore::LoadObject(LPCWSTR name, CObject*& object, bool withClass) {
    BYTE* raw = nullptr;
    UINT count = 0;
    if (!Read(name, &raw, &count)) return FALSE;
    std::unique_ptr<BYTE[]> bytes(raw);
    try {
        CMemFile file(bytes.get(), count);
        CArchive archive(&file, CArchive::load);
        if (withClass) object = archive.ReadObject(nullptr);
        else object->Serialize(archive);
        archive.Close();
        return TRUE;
    } catch (CException* error) {
        error->Delete();
        return FALSE;
    }
}
BOOL CSettingsStore::Write(LPCWSTR name, CObject* object) { return SaveObject(name, object, true); }
BOOL CSettingsStore::Write(LPCWSTR name, CObject& object) { return SaveObject(name, &object, false); }
BOOL CSettingsStore::Read(LPCWSTR name, CObject*& object) { return LoadObject(name, object, true); }
BOOL CSettingsStore::Read(LPCWSTR name, CObject& object) {
    auto* existing = &object;
    return LoadObject(name, existing, false);
}

// Symbol: ??0CSettingsStore@@IEAA@XZ
extern "C" void* MS_ABI impl___0CSettingsStore__IEAA_XZ(void* self) {
    return self ? new (self) CSettingsStore() : nullptr;
}

// Symbol: ??0CSettingsStore@@QEAA@HH@Z
extern "C" void* MS_ABI impl___0CSettingsStore__QEAA_HH_Z(void* self, int admin, int readOnly) {
    return self ? new (self) CSettingsStore(admin, readOnly) : nullptr;
}

// Symbol: ??1CSettingsStore@@UEAA@XZ
extern "C" void MS_ABI impl___1CSettingsStore__UEAA_XZ(void* self) {
    if (self) static_cast<CSettingsStore*>(self)->CSettingsStore::~CSettingsStore();
}

// Symbol: ?Open@CSettingsStore@@UEAAHPEB_W@Z
extern "C" int MS_ABI impl__Open_CSettingsStore__UEAAHPEB_W_Z(void* self, const wchar_t* path) {
    return self && static_cast<CSettingsStore*>(self)->CSettingsStore::Open(path);
}

// Symbol: ?CreateKey@CSettingsStore@@UEAAHPEB_W@Z
extern "C" int MS_ABI impl__CreateKey_CSettingsStore__UEAAHPEB_W_Z(void* self, const wchar_t* key) {
    return self && static_cast<CSettingsStore*>(self)->CSettingsStore::CreateKey(key);
}

// Symbol: ?Close@CSettingsStore@@UEAAXXZ
extern "C" void MS_ABI impl__Close_CSettingsStore__UEAAXXZ(void* self) {
    if (self) static_cast<CSettingsStore*>(self)->CSettingsStore::Close();
}

// Symbol: ?DeleteKey@CSettingsStore@@UEAAHPEB_WH@Z
extern "C" int MS_ABI impl__DeleteKey_CSettingsStore__UEAAHPEB_WH_Z(void* self, const wchar_t* key, int admin) {
    return self && static_cast<CSettingsStore*>(self)->CSettingsStore::DeleteKey(key, admin);
}

// Symbol: ?DeleteValue@CSettingsStore@@UEAAHPEB_W@Z
extern "C" int MS_ABI impl__DeleteValue_CSettingsStore__UEAAHPEB_W_Z(void* self, const wchar_t* name) {
    return self && static_cast<CSettingsStore*>(self)->CSettingsStore::DeleteValue(name);
}

// Symbol: ?Write@CSettingsStore@@UEAAHPEB_W0@Z
extern "C" int MS_ABI impl__Write_CSettingsStore__UEAAHPEB_W0_Z(void* self, const wchar_t* name, const wchar_t* value) {
    return self && static_cast<CSettingsStore*>(self)->CSettingsStore::Write(name, value);
}

// Symbol: ?Write@CSettingsStore@@UEAAHPEB_WH@Z
extern "C" int MS_ABI impl__Write_CSettingsStore__UEAAHPEB_WH_Z(void* self, const wchar_t* name, int value) {
    return self && static_cast<CSettingsStore*>(self)->CSettingsStore::Write(name, value);
}

// Symbol: ?Write@CSettingsStore@@UEAAHPEB_WK@Z
extern "C" int MS_ABI impl__Write_CSettingsStore__UEAAHPEB_WK_Z(void* self, const wchar_t* name, unsigned long value) {
    return self && static_cast<CSettingsStore*>(self)->CSettingsStore::Write(name, value);
}

// Symbol: ?Write@CSettingsStore@@UEAAHPEB_WPEAEI@Z
extern "C" int MS_ABI impl__Write_CSettingsStore__UEAAHPEB_WPEAEI_Z(void* self, const wchar_t* name, const unsigned char* data, unsigned int size) {
    return self && static_cast<CSettingsStore*>(self)->CSettingsStore::Write(name, const_cast<BYTE*>(data), size);
}

// Symbol: ?Write@CSettingsStore@@UEAAHPEB_WAEBVCRect@@@Z
extern "C" int MS_ABI impl__Write_CSettingsStore__UEAAHPEB_WAEBVCRect___Z(void* self, const wchar_t* name, const CRect* rect) {
    return self && rect && static_cast<CSettingsStore*>(self)->CSettingsStore::Write(name, *rect);
}

// Symbol: ?Write@CSettingsStore@@UEAAHPEB_WPEAVCObject@@@Z
extern "C" int MS_ABI impl__Write_CSettingsStore__UEAAHPEB_WPEAVCObject___Z(void* self, const wchar_t* name, CObject* object) {
    return self && static_cast<CSettingsStore*>(self)->CSettingsStore::Write(name, object);
}

// Symbol: ?Write@CSettingsStore@@UEAAHPEB_WAEAVCObject@@@Z
extern "C" int MS_ABI impl__Write_CSettingsStore__UEAAHPEB_WAEAVCObject___Z(void* self, const wchar_t* name, CObject* object) {
    return self && object && static_cast<CSettingsStore*>(self)->CSettingsStore::Write(name, *object);
}

// Symbol: ?Read@CSettingsStore@@UEAAHPEB_WAEAV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@@Z
extern "C" int MS_ABI impl__Read_CSettingsStore__UEAAHPEB_WAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(void* self, const wchar_t* name, CString* value) {
    return self && value && static_cast<CSettingsStore*>(self)->CSettingsStore::Read(name, *value);
}

// Symbol: ?Read@CSettingsStore@@UEAAHPEB_WAEAH@Z
extern "C" int MS_ABI impl__Read_CSettingsStore__UEAAHPEB_WAEAH_Z(void* self, const wchar_t* name, int* value) {
    return self && value && static_cast<CSettingsStore*>(self)->CSettingsStore::Read(name, *value);
}

// Symbol: ?Read@CSettingsStore@@UEAAHPEB_WAEAK@Z
extern "C" int MS_ABI impl__Read_CSettingsStore__UEAAHPEB_WAEAK_Z(void* self, const wchar_t* name, unsigned long* value) {
    return self && value && static_cast<CSettingsStore*>(self)->CSettingsStore::Read(name, *value);
}

// Symbol: ?Read@CSettingsStore@@UEAAHPEB_WPEAPEAEPEAI@Z
extern "C" int MS_ABI impl__Read_CSettingsStore__UEAAHPEB_WPEAPEAEPEAI_Z(void* self, const wchar_t* name, unsigned char** data, unsigned int* size) {
    return self && static_cast<CSettingsStore*>(self)->CSettingsStore::Read(name, data, size);
}

// Symbol: ?Read@CSettingsStore@@UEAAHPEB_WAEAVCRect@@@Z
extern "C" int MS_ABI impl__Read_CSettingsStore__UEAAHPEB_WAEAVCRect___Z(void* self, const wchar_t* name, CRect* rect) {
    return self && rect && static_cast<CSettingsStore*>(self)->CSettingsStore::Read(name, *rect);
}

// Symbol: ?Read@CSettingsStore@@UEAAHPEB_WAEAPEAVCObject@@@Z
extern "C" int MS_ABI impl__Read_CSettingsStore__UEAAHPEB_WAEAPEAVCObject___Z(void* self, const wchar_t* name, CObject** object) {
    return self && object && static_cast<CSettingsStore*>(self)->CSettingsStore::Read(name, *object);
}

// Symbol: ?Read@CSettingsStore@@UEAAHPEB_WAEAVCObject@@@Z
extern "C" int MS_ABI impl__Read_CSettingsStore__UEAAHPEB_WAEAVCObject___Z(void* self, const wchar_t* name, CObject* object) {
    return self && object && static_cast<CSettingsStore*>(self)->CSettingsStore::Read(name, *object);
}
