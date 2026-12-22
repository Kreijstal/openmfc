#pragma once
#include "detail/CPlexSupport.h"
#include "openmfc/afx.h"
#include <cwchar>
#include <new>
#include <utility>

extern "C" void impl__AfxThrowInvalidArgException__YAXXZ();
extern "C" CPlex* impl__Create_CPlex__SAPEAU1_AEAPEAU1__K1_Z(CPlex**, size_t, size_t);
extern "C" void impl__FreeDataChain_CPlex__QEAAXXZ(CPlex*);

namespace openmfc::detail {
// The hash table of the maps with a string key. Its fields are part of the
// public class layout, because the inline functions of the headers read them.
template<class Map>
struct StringMap {
    using Assoc = typename Map::CAssoc;
    using Position = typename Map::POSITION;

    static UINT Hash(const wchar_t* key) {
        if (!key) impl__AfxThrowInvalidArgException__YAXXZ();
        const auto length = std::wcslen(key);
        // MFC samples the UTF-16 key at intervals of length / 10 + 1.
        UINT hash = 0x811c9dc5;
        for (size_t i = 0; i < length; i += length / 10 + 1) hash = hash * 0x1000193u ^ key[i];
        return hash;
    }
    static Assoc* Find(const Map& map, const wchar_t* key, UINT& bucket, UINT& hash) {
        hash = Hash(key);
        bucket = hash % map.m_nHashTableSize;
        for (auto* entry = map.m_pHashTable ? map.m_pHashTable[bucket] : nullptr; entry; entry = entry->pNext)
            if (entry->nHashValue == hash && entry->key == key) return entry;
        return nullptr;
    }
    static void Init(Map& map, UINT size, BOOL allocate) {
        if (!size) impl__AfxThrowInvalidArgException__YAXXZ();
        auto** table = allocate || map.m_nCount ? new Assoc*[size]{} : nullptr;
        for (UINT i = 0; map.m_pHashTable && i < map.m_nHashTableSize; ++i) {
            for (auto* entry = map.m_pHashTable[i]; entry;) {
                auto* next = entry->pNext;
                entry->pNext = std::exchange(table[entry->nHashValue % size], entry);
                entry = next;
            }
        }
        delete[] map.m_pHashTable;
        map.m_pHashTable = table;
        map.m_nHashTableSize = size;
    }
    static Assoc* New(Map& map) {
        if (!map.m_pFreeList) {
            auto* block = impl__Create_CPlex__SAPEAU1_AEAPEAU1__K1_Z(&map.m_pBlocks, map.m_nBlockSize, sizeof(Assoc));
            auto* entries = static_cast<Assoc*>(block->data());
            for (INT_PTR i = map.m_nBlockSize; i > 0; --i)
                entries[i - 1].pNext = std::exchange(map.m_pFreeList, &entries[i - 1]);
        }
        auto* entry = map.m_pFreeList;
        map.m_pFreeList = entry->pNext;
        ::new (entry) Assoc{};
        ++map.m_nCount;
        return entry;
    }
    static void Free(Map& map, Assoc* entry) {
        if (!entry) impl__AfxThrowInvalidArgException__YAXXZ();
        entry->~Assoc();
        entry->pNext = std::exchange(map.m_pFreeList, entry);
        if (--map.m_nCount == 0) RemoveAll(map);
    }
    static Assoc* FindOrAdd(Map& map, const wchar_t* key) {
        UINT bucket, hash;
        if (auto* entry = Find(map, key, bucket, hash)) return entry;
        if (!map.m_pHashTable) Init(map, map.m_nHashTableSize, TRUE);
        CString copy(key);
        auto* entry = New(map);
        entry->key = copy;
        entry->nHashValue = hash;
        entry->pNext = std::exchange(map.m_pHashTable[bucket], entry);
        return entry;
    }
    static BOOL Remove(Map& map, const wchar_t* key) {
        if (!map.m_pHashTable) return FALSE;
        const UINT hash = Hash(key);
        for (auto** slot = &map.m_pHashTable[hash % map.m_nHashTableSize]; auto* entry = *slot; slot = &entry->pNext) {
            if (entry->nHashValue != hash || entry->key != key) continue;
            *slot = entry->pNext;
            Free(map, entry);
            return TRUE;
        }
        return FALSE;
    }
    static void RemoveAll(Map& map) {
        for (UINT i = 0; map.m_pHashTable && i < map.m_nHashTableSize; ++i) {
            for (auto* entry = map.m_pHashTable[i]; entry;) std::exchange(entry, entry->pNext)->~Assoc();
        }
        delete[] std::exchange(map.m_pHashTable, nullptr);
        if (map.m_pBlocks) impl__FreeDataChain_CPlex__QEAAXXZ(map.m_pBlocks);
        map.m_pBlocks = nullptr;
        map.m_pFreeList = nullptr;
        map.m_nCount = 0;
    }
    static Assoc* First(const Map& map, UINT bucket = 0) {
        for (; map.m_pHashTable && bucket < map.m_nHashTableSize; ++bucket)
            if (auto* entry = map.m_pHashTable[bucket]) return entry;
        return nullptr;
    }
    static Assoc* Next(const Map& map, const Assoc* entry) {
        return entry->pNext ? entry->pNext : First(map, entry->nHashValue % map.m_nHashTableSize + 1);
    }
    // Moves the position on and returns the entry it stood at.
    static Assoc* Advance(const Map& map, Position& position) {
        auto* entry = position == reinterpret_cast<Position>(INT_PTR(-1)) ? First(map) : reinterpret_cast<Assoc*>(position);
        if (!entry) impl__AfxThrowInvalidArgException__YAXXZ();
        position = reinterpret_cast<Position>(Next(map, entry));
        return entry;
    }
};
}
