#pragma once
#include "openmfc/afxmfc.h"
#include <cstdlib>
#include <cstring>
extern "C" void* MS_ABI impl___2_YAPEAX_K_Z(std::size_t);
extern "C" void MS_ABI impl___3_YAXPEAX_Z(void*);
extern "C" void MS_ABI impl__FreeDataChain_CPlex__QEAAXXZ(CPlex*);
extern "C" CPlex* MS_ABI impl__Create_CPlex__SAPEAU1_AEAPEAU1__K1_Z(CPlex**, unsigned __int64, unsigned __int64);
extern "C" void MS_ABI impl__AfxThrowInvalidArgException__YAXXZ();
extern "C" void MS_ABI impl__WriteCount_CArchive__QEAAX_K_Z(CArchive*, ULONGLONG);
extern "C" ULONGLONG MS_ABI impl__ReadCount_CArchive__QEAA_KXZ(CArchive*);
extern "C" CRuntimeClass* MS_ABI impl__GetRuntimeClass_CObject__UEBAPEAUCRuntimeClass__XZ(const void*);
namespace {
struct ColAssoc {
    int       key;          // +0x00
    int       value;        // +0x04
    ColAssoc* pNext;        // +0x08
    UINT      nHashValue;   // +0x10
    UINT      pad_14;
};
static_assert(sizeof(ColAssoc) == 0x18, "retail CAssoc<int,int> is 24 bytes");

// The CMap itself (ctor stores at 0x6e218..0x6e24e: vfptr, 0, 17, 0, 0, 0, 10).
struct ColMap {
    void*      vfptr;            // +0x00  retail 0x1802ea3c8 (mfc140u)
    ColAssoc** m_pHashTable;     // +0x08
    UINT       m_nHashTableSize; // +0x10  17
    UINT       pad_14;
    INT_PTR    m_nCount;         // +0x18
    ColAssoc*  m_pFreeList;      // +0x20
    CPlex*     m_pBlocks;        // +0x28
    INT_PTR    m_nBlockSize;     // +0x30  10
};
static_assert(sizeof(ColMap) == 0x38, "retail CMap is 56 bytes");

inline UINT ColHashKey(int key) {
    const std::ldiv_t d = std::ldiv(static_cast<long>(key), 127773L);
    long rem = 16807L * d.rem - 2836L * d.quot;
    if (rem < 0) rem += 2147483647L;
    return static_cast<UINT>(rem);
}

// CMap::GetAssocAt (0x236e0): hash, bucket = hash % m_nHashTableSize, then
// walk the bucket chain comparing nHashValue and key.
inline ColAssoc* ColGetAssocAt(const ColMap& m, int key, UINT& nHash, UINT& nBucket) {
    nHash = ColHashKey(key);
    nBucket = m.m_nHashTableSize ? nHash % m.m_nHashTableSize : 0;   // retail divides unconditionally
    if (m.m_pHashTable == nullptr) return nullptr;
    for (ColAssoc* p = m.m_pHashTable[nBucket]; p != nullptr; p = p->pNext) {
        if (p->nHashValue == nHash && p->key == key) return p;
    }
    return nullptr;
}

// CMap::Lookup (0x2f610): GetAssocAt, then rValue = assoc->value (+4).
inline bool ColLookup(const ColMap& m, int key, int& rValue) {
    UINT nHash, nBucket;
    ColAssoc* p = ColGetAssocAt(m, key, nHash, nBucket);
    if (p == nullptr) return false;
    rValue = p->value;
    return true;
}

// CMap::RemoveAll (0x1ba40, the body the dtor / EnableMultipleSort /
// SetSortColumn / RemoveSortColumn call): free the bucket array
// (IAT 0x1802c74e8 = free), zero it, zero m_nCount / m_pFreeList, free every
// CPlex block (the inlined CPlex::FreeDataChain at 0x1ba7d..0x1ba8c), zero
// m_pBlocks.  Here the bucket array is released through the exported
// operator delete and the blocks through the exported CPlex::FreeDataChain,
// the deallocators matching the allocators ColSetAt uses.
inline void ColRemoveAll(ColMap& m) {
    if (m.m_pHashTable != nullptr) {
        impl___3_YAXPEAX_Z(m.m_pHashTable);
        m.m_pHashTable = nullptr;
    }
    m.m_nCount = 0;
    m.m_pFreeList = nullptr;
    if (m.m_pBlocks != nullptr) impl__FreeDataChain_CPlex__QEAAXXZ(m.m_pBlocks);
    m.m_pBlocks = nullptr;
}

// CMap::SetAt as instantiated at entry 0x2346c: GetAssocAt; if missing,
// InitHashTable(m_nHashTableSize) (operator new of size*8 at 0x234bb, memset
// 0) when there is no table yet, NewAssoc (CPlex::Create(m_pBlocks,
// m_nBlockSize, 0x18) at 0x23502, chained into the free list), memset the
// assoc to 0, m_nCount++, key / nHashValue stored, linked at the bucket head
// (0x23567..0x2357d); then assoc->value = value (0x23586).  Both allocation
// failures reach AfxThrowInvalidArgException (0x23597).
inline void ColSetAt(ColMap& m, int key, int value) {
    UINT nHash, nBucket;
    ColAssoc* p = ColGetAssocAt(m, key, nHash, nBucket);
    if (p == nullptr) {
        if (m.m_pHashTable == nullptr) {
            if (m.m_nHashTableSize == 0) m.m_nHashTableSize = 17;   // guard only; retail assumes the ctor's 17
            const std::size_t bytes = static_cast<std::size_t>(m.m_nHashTableSize) * sizeof(ColAssoc*);
            m.m_pHashTable = static_cast<ColAssoc**>(impl___2_YAPEAX_K_Z(bytes));
            if (m.m_pHashTable == nullptr) { impl__AfxThrowInvalidArgException__YAXXZ(); return; }
            std::memset(m.m_pHashTable, 0, bytes);
            nBucket = nHash % m.m_nHashTableSize;
        }
        if (m.m_pFreeList == nullptr) {
            CPlex* pBlock = impl__Create_CPlex__SAPEAU1_AEAPEAU1__K1_Z(&m.m_pBlocks,
                                                                     static_cast<unsigned __int64>(m.m_nBlockSize),
                                                                     sizeof(ColAssoc));
            if (pBlock == nullptr) { impl__AfxThrowInvalidArgException__YAXXZ(); return; }
            // CPlex::data() == this + 1: the element block follows the 8-byte
            // header (detail/CPlexSupport.h); retail's NewAssoc addresses the
            // last assoc as plex + 8 + 0x18 * (m_nBlockSize - 1) (0x2350b..0x23513).
            ColAssoc* pAssoc = reinterpret_cast<ColAssoc*>(reinterpret_cast<unsigned char*>(pBlock) + 8) + m.m_nBlockSize - 1;
            for (INT_PTR i = m.m_nBlockSize - 1; i >= 0; i--, pAssoc--) {
                pAssoc->pNext = m.m_pFreeList;
                m.m_pFreeList = pAssoc;
            }
        }
        p = m.m_pFreeList;
        if (p == nullptr) { impl__AfxThrowInvalidArgException__YAXXZ(); return; }
        m.m_pFreeList = p->pNext;
        std::memset(static_cast<void*>(p), 0, sizeof(ColAssoc));
        m.m_nCount++;
        p->key = key;
        p->nHashValue = nHash;
        p->pNext = m.m_pHashTable[nBucket];
        m.m_pHashTable[nBucket] = p;
    }
    p->value = value;
}

// CMap::RemoveKey as inlined in RemoveSortColumn (0x6e798..0x6e817): nothing
// to do without a bucket array; otherwise find the assoc in its bucket,
// unlink it, push it on the free list, m_nCount--, and RemoveAll once the map
// is empty.
inline bool ColRemoveKey(ColMap& m, int key) {
    if (m.m_pHashTable == nullptr) return false;
    const UINT nHash = ColHashKey(key);
    ColAssoc** ppPrev = &m.m_pHashTable[nHash % m.m_nHashTableSize];
    for (ColAssoc* p = *ppPrev; p != nullptr; ppPrev = &p->pNext, p = p->pNext) {
        if (p->nHashValue == nHash && p->key == key) {
            *ppPrev = p->pNext;
            p->pNext = m.m_pFreeList;
            m.m_pFreeList = p;
            m.m_nCount--;
            if (m.m_nCount == 0) ColRemoveAll(m);
            return true;
        }
    }
    return false;
}

// Retail CMap<int,int,int,int> vftable 0x2ea3c8 (five slots).
inline void* MS_ABI ControlMapDelete(void* p, unsigned flags) {
    ColRemoveAll(*static_cast<ColMap*>(p));
    if (flags & 1) ::operator delete(p);
    return p;
}
inline void MS_ABI ControlMapEmpty() {} // AssertValid / Dump: retail 0x27d0
// Retail serialization RVA 0x235a0; the int/UINT maps have the same wire format.
inline void MS_ABI ControlMapSerialize(ColMap* map, CArchive* archive) {
    if (archive->IsStoring()) {
        impl__WriteCount_CArchive__QEAAX_K_Z(archive, map->m_nCount);
        if (map->m_pHashTable) for (UINT bucket = 0; bucket < map->m_nHashTableSize; ++bucket)
            for (auto* item = map->m_pHashTable[bucket]; item; item = item->pNext) {
                *archive << item->key << item->value;
            }
    } else {
        ULONGLONG count = impl__ReadCount_CArchive__QEAA_KXZ(archive);
        while (count--) { int key, value; *archive >> key >> value; ColSetAt(*map, key, value); }
    }
}
static void* const ControlIntMapVft[] = {
    reinterpret_cast<void*>(&impl__GetRuntimeClass_CObject__UEBAPEAUCRuntimeClass__XZ),
    reinterpret_cast<void*>(&ControlMapDelete), reinterpret_cast<void*>(&ControlMapSerialize),
    reinterpret_cast<void*>(&ControlMapEmpty), reinterpret_cast<void*>(&ControlMapEmpty)
};
inline ColMap& VsButtonMap(CVSListBoxBase* p) { return *reinterpret_cast<ColMap*>(p->m_mapButtonIDs); }
inline const ColMap& VsButtonMap(const CVSListBoxBase* p) { return *reinterpret_cast<const ColMap*>(p->m_mapButtonIDs); }
} // namespace
