// CMapStringToPtr — OpenMFC implementation.
// Sources: filecore.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/FilecoreSupport.h"
#include "detail/CPlexSupport.h"
#include <cwchar>

#define OPENMFC_WRAP_CTOR1(fn_name, class_name, arg_type) extern "C" void* MS_ABI fn_name(class_name* pThis, arg_type arg0) { return pThis ? new (pThis) class_name(arg0) : nullptr; }
// Symbol: ??0CMapStringToPtr@@QEAA@_J@Z
OPENMFC_WRAP_CTOR1(impl___0CMapStringToPtr__QEAA__J_Z, CMapStringToPtr, long long)
#undef OPENMFC_WRAP_CTOR1
#define OPENMFC_WRAP_DTOR(fn_name, class_name) extern "C" void MS_ABI fn_name(class_name* pThis) { if (pThis) pThis->class_name::~class_name(); }
// Symbol: ??1CMapStringToPtr@@UEAA@XZ
OPENMFC_WRAP_DTOR(impl___1CMapStringToPtr__UEAA_XZ, CMapStringToPtr)
#undef OPENMFC_WRAP_DTOR
// Symbol: ??ACMapStringToPtr@@QEAAAEAPEAXPEB_W@Z
extern "C" void** MS_ABI impl___ACMapStringToPtr__QEAAAEAPEAXPEB_W_Z(CMapStringToPtr* pThis, const wchar_t* key) { return pThis ? &((*pThis)[key]) : nullptr; }
// Symbol: ?FreeAssoc@CMapStringToPtr@@IEAAXPEAUCAssoc@1@@Z
extern "C" void MS_ABI impl__FreeAssoc_CMapStringToPtr__IEAAXPEAUCAssoc_1___Z(CMapStringToPtr* self, void* assoc) {
    self->FreeAssoc(static_cast<CMapStringToPtr::CAssoc*>(assoc));
}
// Symbol: ?GetAssocAt@CMapStringToPtr@@IEBAPEAUCAssoc@1@PEB_WAEAI1@Z
extern "C" void* MS_ABI impl__GetAssocAt_CMapStringToPtr__IEBAPEAUCAssoc_1_PEB_WAEAI1_Z(
    const CMapStringToPtr* self, const wchar_t* key, UINT& bucket, UINT& hash) {
    return self->GetAssocAt(key, bucket, hash);
}
// Symbol: ?GetNextAssoc@CMapStringToPtr@@QEBAXAEAPEAU__POSITION@@AEAV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@AEAPEAX@Z
extern "C" void MS_ABI impl__GetNextAssoc_CMapStringToPtr__QEBAXAEAPEAU__POSITION__AEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__AEAPEAX_Z(const CMapStringToPtr* pThis, CMapStringToPtr::POSITION& pos, CString& key, void*& value) { if (pThis) pThis->GetNextAssoc(pos, key, value); else { key = L""; value = nullptr; } }
#define OPENMFC_WRAP_GETRUNTIMECLASS(fn_name, class_name) extern "C" CRuntimeClass* MS_ABI fn_name(const class_name* pThis) { return class_name::GetThisClass(); }
// Symbol: ?GetRuntimeClass@CMapStringToPtr@@UEBAPEAUCRuntimeClass@@XZ
OPENMFC_WRAP_GETRUNTIMECLASS(impl__GetRuntimeClass_CMapStringToPtr__UEBAPEAUCRuntimeClass__XZ, CMapStringToPtr)
#undef OPENMFC_WRAP_GETRUNTIMECLASS
#define OPENMFC_WRAP_GETTHISCLASS(fn_name, class_name) extern "C" CRuntimeClass* MS_ABI fn_name() { return class_name::GetThisClass(); }
// Symbol: ?GetThisClass@CMapStringToPtr@@SAPEAUCRuntimeClass@@XZ
OPENMFC_WRAP_GETTHISCLASS(impl__GetThisClass_CMapStringToPtr__SAPEAUCRuntimeClass__XZ, CMapStringToPtr)
#undef OPENMFC_WRAP_GETTHISCLASS
// Symbol: ?InitHashTable@CMapStringToPtr@@QEAAXIH@Z
extern "C" void MS_ABI impl__InitHashTable_CMapStringToPtr__QEAAXIH_Z(CMapStringToPtr* pThis, unsigned int hashSize, int bAllocNow) { if (pThis) pThis->InitHashTable(hashSize, bAllocNow); }
// Symbol: ?Lookup@CMapStringToPtr@@QEBAHPEB_WAEAPEAX@Z
extern "C" int MS_ABI impl__Lookup_CMapStringToPtr__QEBAHPEB_WAEAPEAX_Z(const CMapStringToPtr* pThis, const wchar_t* key, void*& value) { return (pThis && pThis->Lookup(key, value)) ? 1 : 0; }
// Symbol: ?LookupKey@CMapStringToPtr@@QEBAHPEB_WAEAPEB_W@Z
extern "C" int MS_ABI impl__LookupKey_CMapStringToPtr__QEBAHPEB_WAEAPEB_W_Z(const CMapStringToPtr* pThis, const wchar_t* key, const wchar_t*& actualKey) { return (pThis && pThis->LookupKey(key, actualKey)) ? 1 : 0; }
// Symbol: ?NewAssoc@CMapStringToPtr@@IEAAPEAUCAssoc@1@XZ
extern "C" void* MS_ABI impl__NewAssoc_CMapStringToPtr__IEAAPEAUCAssoc_1_XZ(CMapStringToPtr* self) {
    return self->NewAssoc();
}
// Symbol: ?RemoveAll@CMapStringToPtr@@QEAAXXZ
extern "C" void MS_ABI impl__RemoveAll_CMapStringToPtr__QEAAXXZ(CMapStringToPtr* pThis) { if (pThis) pThis->RemoveAll(); }
// Symbol: ?RemoveKey@CMapStringToPtr@@QEAAHPEB_W@Z
extern "C" int MS_ABI impl__RemoveKey_CMapStringToPtr__QEAAHPEB_W_Z(CMapStringToPtr* pThis, const wchar_t* key) { return (pThis && pThis->RemoveKey(key)) ? 1 : 0; }

extern "C" void MS_ABI impl__AfxThrowInvalidArgException__YAXXZ();
extern "C" CPlex* MS_ABI impl__Create_CPlex__SAPEAU1_AEAPEAU1__K1_Z(CPlex**, size_t, size_t);
extern "C" void MS_ABI impl__FreeDataChain_CPlex__QEAAXXZ(CPlex*);

CMapStringToPtr::CMapStringToPtr(INT_PTR block) : m_nBlockSize(block > 0 ? block : 10) {}
CMapStringToPtr::~CMapStringToPtr() { RemoveAll(); }

UINT CMapStringToPtr::HashKey(const wchar_t* key) const {
    if (!key) impl__AfxThrowInvalidArgException__YAXXZ();
    const auto length = std::wcslen(key);
    // MFC samples the UTF-16 key at intervals of length / 10 + 1.
    UINT hash = 0x811c9dc5;
    for (size_t i = 0; i < length; i += length / 10 + 1)
        hash = hash * 0x1000193u ^ key[i];
    return hash;
}

CMapStringToPtr::CAssoc* CMapStringToPtr::GetAssocAt(const wchar_t* key, UINT& bucket, UINT& hash) const {
    hash = HashKey(key);
    bucket = hash % m_nHashTableSize;
    if (m_pHashTable) {
        for (auto* assoc = m_pHashTable[bucket]; assoc; assoc = assoc->pNext)
            if (assoc->nHashValue == hash && assoc->key == key) return assoc;
    }
    return nullptr;
}

BOOL CMapStringToPtr::Lookup(const wchar_t* key, void*& value) const {
    UINT bucket, hash;
    auto* entry = GetAssocAt(key, bucket, hash);
    if (!entry) return FALSE;
    value = entry->value;
    return TRUE;
}

BOOL CMapStringToPtr::LookupKey(const wchar_t* key, const wchar_t*& actual) const {
    UINT bucket, hash;
    auto* entry = GetAssocAt(key, bucket, hash);
    if (!entry) return FALSE;
    actual = entry->key.GetString();
    return TRUE;
}

void CMapStringToPtr::InitHashTable(UINT size, BOOL allocate) {
    if (!size) impl__AfxThrowInvalidArgException__YAXXZ();
    auto** table = (allocate || m_nCount) ? new CAssoc*[size]{} : nullptr;
    if (m_pHashTable) {
        for (UINT i = 0; i < m_nHashTableSize; ++i) {
            auto* entry = m_pHashTable[i];
            while (entry) {
                auto* next = entry->pNext;
                const UINT bucket = entry->nHashValue % size;
                entry->pNext = table[bucket];
                table[bucket] = entry;
                entry = next;
            }
        }
        delete[] m_pHashTable;
    }
    m_pHashTable = table;
    m_nHashTableSize = size;
}

CMapStringToPtr::CAssoc* CMapStringToPtr::NewAssoc() {
    if (!m_pFreeList) {
        auto* block = impl__Create_CPlex__SAPEAU1_AEAPEAU1__K1_Z(&m_pBlocks, m_nBlockSize, sizeof(CAssoc));
        auto* entries = static_cast<CAssoc*>(block->data());
        for (INT_PTR i = m_nBlockSize; i > 0; --i) {
            entries[i - 1].pNext = m_pFreeList;
            m_pFreeList = &entries[i - 1];
        }
    }
    auto* assoc = m_pFreeList;
    m_pFreeList = assoc->pNext;
    new (assoc) CAssoc{};
    ++m_nCount;
    return assoc;
}

void CMapStringToPtr::FreeAssoc(CAssoc* assoc) {
    if (!assoc) impl__AfxThrowInvalidArgException__YAXXZ();
    assoc->~CAssoc();
    assoc->pNext = m_pFreeList;
    m_pFreeList = assoc;
    if (--m_nCount == 0) RemoveAll();
}

void*& CMapStringToPtr::operator[](const wchar_t* key) {
    UINT bucket, hash;
    auto* assoc = GetAssocAt(key, bucket, hash);
    if (!assoc) {
        if (!m_pHashTable) InitHashTable(m_nHashTableSize);
        CString copy(key);
        assoc = NewAssoc();
        assoc->key = copy;
        assoc->nHashValue = hash;
        assoc->pNext = m_pHashTable[bucket];
        m_pHashTable[bucket] = assoc;
    }
    return assoc->value;
}

BOOL CMapStringToPtr::RemoveKey(const wchar_t* key) {
    if (!m_pHashTable) return FALSE;
    const UINT hash = HashKey(key);
    auto** slot = &m_pHashTable[hash % m_nHashTableSize];
    while (auto* entry = *slot) {
        if (entry->nHashValue == hash && entry->key == key) {
            *slot = entry->pNext;
            FreeAssoc(entry);
            return TRUE;
        }
        slot = &entry->pNext;
    }
    return FALSE;
}

void CMapStringToPtr::RemoveAll() {
    if (m_pHashTable) {
        for (UINT i = 0; i < m_nHashTableSize; ++i) {
            auto* entry = m_pHashTable[i];
            while (entry) {
                auto* next = entry->pNext;
                entry->~CAssoc();
                entry = next;
            }
        }
        delete[] m_pHashTable;
        m_pHashTable = nullptr;
    }
    if (m_pBlocks) impl__FreeDataChain_CPlex__QEAAXXZ(m_pBlocks);
    m_pBlocks = nullptr;
    m_pFreeList = nullptr;
    m_nCount = 0;
}

void CMapStringToPtr::GetNextAssoc(POSITION& pos, CString& key, void*& value) const {
    auto first = [&](UINT bucket) -> CAssoc* {
        while (m_pHashTable && bucket < m_nHashTableSize) {
            if (auto* entry = m_pHashTable[bucket++]) return entry;
        }
        return nullptr;
    };
    auto* entry = pos == reinterpret_cast<POSITION>(INT_PTR(-1)) ? first(0) : reinterpret_cast<CAssoc*>(pos);
    if (!entry) impl__AfxThrowInvalidArgException__YAXXZ();
    auto* next = entry->pNext ? entry->pNext : first(entry->nHashValue % m_nHashTableSize + 1);
    pos = reinterpret_cast<POSITION>(next);
    key = entry->key;
    value = entry->value;
}
