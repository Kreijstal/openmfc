// CMenuHash — OpenMFC implementation.
// Sources: mfccore.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/MfccoreSupport.h"
#include "detail/CPlexSupport.h"

extern "C" CPlex* MS_ABI impl__Create_CPlex__SAPEAU1_AEAPEAU1__K1_Z(CPlex**, size_t, size_t);
extern "C" void MS_ABI impl__FreeDataChain_CPlex__QEAAXXZ(CPlex*);
extern "C" UINT MS_ABI impl____HashKey_PEB_W__YAIPEB_W_Z(const wchar_t* key);

namespace openmfc::detail {
static UINT Hash(UINT id) { return MapIndexHash(static_cast<int>(id)); }
static UINT Hash(HMENU menu) { return Hash(static_cast<UINT>(reinterpret_cast<UINT_PTR>(menu))); }
static UINT Hash(const CString& name) { return impl____HashKey_PEB_W__YAIPEB_W_Z(name); }

template<class Key, class Value>
MenuMap<Key, Value>::~MenuMap() { Clear(); }

template<class Key, class Value>
Value MenuMap<Key, Value>::Lookup(const Key& key) const {
    if (!buckets) return nullptr;
    const auto hash = Hash(key);
    for (auto* item = buckets[hash % capacity]; item; item = item->next)
        if (item->hash == hash && item->key == key) return item->value;
    return nullptr;
}

template<class Key, class Value>
void MenuMap<Key, Value>::SetAt(const Key& key, Value value) {
    if (!buckets) buckets = new Entry*[capacity]{};
    const auto hash = Hash(key);
    auto& head = buckets[hash % capacity];
    for (auto* item = head; item; item = item->next) {
        if (item->hash == hash && item->key == key) {
            item->value = value;
            return;
        }
    }
    if (!freeList) {
        auto* block = impl__Create_CPlex__SAPEAU1_AEAPEAU1__K1_Z(&blocks, blockSize, sizeof(Entry));
        auto* rows = static_cast<Entry*>(block->data());
        for (INT_PTR i = blockSize; i > 0; --i) {
            auto* item = new (&rows[i - 1]) Entry;
            item->next = freeList;
            freeList = item;
        }
    }
    auto* item = freeList;
    new (&item->key) Key(key);
    freeList = item->next;
    item->value = value;
    item->hash = hash;
    item->next = head;
    head = item;
    ++count;
}

template<class Key, class Value>
Value MenuMap<Key, Value>::Remove(const Key& key) {
    if (!buckets) return nullptr;
    auto** link = &buckets[Hash(key) % capacity];
    while (*link && !((*link)->key == key)) link = &(*link)->next;
    if (!*link) return nullptr;
    auto* item = *link;
    auto value = item->value;
    *link = item->next;
    item->key.~Key();
    item->next = freeList;
    freeList = item;
    if (--count == 0) Clear();
    return value;
}

template<class Key, class Value>
void MenuMap<Key, Value>::Clear() {
    ForEach([](Key& key, Value) { key.~Key(); });
    delete[] buckets;
    if (blocks) impl__FreeDataChain_CPlex__QEAAXXZ(blocks);
    buckets = nullptr;
    blocks = nullptr;
    freeList = nullptr;
    count = 0;
}

template class MenuMap<UINT, HMENU>;
template class MenuMap<CString, HMENU>;
template class MenuMap<UINT, CObList*>;
template class MenuMap<HMENU, HANDLE>;
} // namespace openmfc::detail

// Symbol: ??0CMenuHash@@QEAA@XZ
extern "C" void* MS_ABI impl___0CMenuHash__QEAA_XZ(void* pThis) { return new (pThis) CMenuHash(); }
// Symbol: ??1CMenuHash@@UEAA@XZ
extern "C" void MS_ABI impl___1CMenuHash__UEAA_XZ(CMenuHash* pThis) { if (pThis) pThis->CMenuHash::~CMenuHash(); }
// Symbol: ?LoadMenuBar@CMenuHash@@QEAAHPEAUHMENU__@@PEAVCMFCToolBar@@@Z
extern "C" int MS_ABI impl__LoadMenuBar_CMenuHash__QEAAHPEAUHMENU____PEAVCMFCToolBar___Z(CMenuHash* pThis, HMENU menu, CMFCToolBar* bar) { return pThis ? pThis->LoadMenuBar(menu, bar) : FALSE; }
// Symbol: ?SaveMenuBar@CMenuHash@@QEAAHPEAUHMENU__@@PEAVCMFCToolBar@@@Z
extern "C" int MS_ABI impl__SaveMenuBar_CMenuHash__QEAAHPEAUHMENU____PEAVCMFCToolBar___Z(CMenuHash* pThis, HMENU menu, CMFCToolBar* bar) { return pThis ? pThis->SaveMenuBar(menu, bar) : FALSE; }
// Symbol: ?RemoveMenu@CMenuHash@@QEAAHPEAUHMENU__@@@Z
extern "C" int MS_ABI impl__RemoveMenu_CMenuHash__QEAAHPEAUHMENU_____Z(CMenuHash* pThis, HMENU menu) { return pThis ? pThis->RemoveMenu(menu) : FALSE; }
// Symbol: ?CleanUp@CMenuHash@@QEAAXXZ
extern "C" void MS_ABI impl__CleanUp_CMenuHash__QEAAXXZ(CMenuHash* pThis) { if (pThis) pThis->CleanUp(); }

CMenuHash::CMenuHash() = default;
CMenuHash::~CMenuHash() { CleanUp(); }

namespace {
class ActiveArchive {
    BOOL& flag;
    BOOL saved;
public:
    explicit ActiveArchive(BOOL& value) : flag(value), saved(value) { flag = TRUE; }
    ~ActiveArchive() { flag = saved; }
};
}

// mfc140u 0x8ee80 and 0x8eb40 serialize the toolbar to a temporary file.
// CFile(HANDLE) borrows its handle, so the hash can rewind it for each load.
BOOL CMenuHash::LoadMenuBar(HMENU menu, CMFCToolBar* toolbar) {
    if (!menu || !toolbar) AfxThrowInvalidArgException();
    const auto handle = m_StoredMenues.Lookup(menu);
    if (!handle || ::SetFilePointer(handle, 0, nullptr, FILE_BEGIN) == INVALID_SET_FILE_POINTER)
        return FALSE;
    CFile file(handle);
    CArchive archive(&file, CArchive::load);
    ActiveArchive active(m_bIsActive);
    toolbar->Serialize(archive);
    return TRUE;
}

BOOL CMenuHash::SaveMenuBar(HMENU menu, CMFCToolBar* toolbar) {
    if (!toolbar || !toolbar->GetCount()) return FALSE;
    wchar_t directory[MAX_PATH + 1], path[MAX_PATH + 1];
    const DWORD length = ::GetTempPathW(_countof(directory), directory);
    if (!length || length >= _countof(directory) || !::GetTempFileNameW(directory, L"mfc", 0, path))
        return FALSE;
    auto handle = ::CreateFileW(path, GENERIC_READ | GENERIC_WRITE, 0, nullptr, OPEN_EXISTING,
                                FILE_ATTRIBUTE_TEMPORARY | FILE_FLAG_DELETE_ON_CLOSE, nullptr);
    if (handle == INVALID_HANDLE_VALUE) {
        ::DeleteFileW(path);
        return FALSE;
    }
    std::unique_ptr<void, decltype(&::CloseHandle)> pending(handle, ::CloseHandle);
    {
        CFile file(handle);
        CArchive archive(&file, CArchive::store);
        ActiveArchive active(m_bIsActive);
        toolbar->Serialize(archive);
        archive.Flush();
    }
    auto old = m_StoredMenues.Lookup(menu);
    m_StoredMenues.SetAt(menu, handle);
    pending.release();
    if (old) ::CloseHandle(old);
    return TRUE;
}

BOOL CMenuHash::RemoveMenu(HMENU menu) {
    auto handle = m_StoredMenues.Remove(menu);
    if (!handle) return FALSE;
    ::CloseHandle(handle);
    return TRUE;
}

void CMenuHash::CleanUp() {
    m_StoredMenues.ForEach([](HMENU, HANDLE handle) { ::CloseHandle(handle); });
    m_StoredMenues.Clear();
}
