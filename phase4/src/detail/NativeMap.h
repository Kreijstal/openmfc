#pragma once
// The CMap template of afxtempl.h, for members of exported classes. A program
// that derives from such a class works on the same objects with its own copy of
// the template, so the members and associations have the order of that header.
#include "openmfc/afx.h"
#include "detail/CPlexSupport.h"
#include <cstdlib>
#include <cstring>
#include <new>

extern "C" CPlex* MS_ABI impl__Create_CPlex__SAPEAU1_AEAPEAU1__K1_Z(CPlex**, unsigned __int64, unsigned __int64);
extern "C" void MS_ABI impl__FreeDataChain_CPlex__QEAAXXZ(CPlex*);
extern "C" unsigned int MS_ABI impl____HashKey_PEB_W__YAIPEB_W_Z(const wchar_t*);

namespace openmfc::detail {

inline UINT HashMapKey(int key) {
    const auto parts = std::ldiv(key, 127773);
    const long hash = 16807 * parts.rem - 2836 * parts.quot;
    return static_cast<UINT>(hash < 0 ? hash + 2147483647 : hash);
}
inline UINT HashMapKey(LPCWSTR key) { return impl____HashKey_PEB_W__YAIPEB_W_Z(key); }
inline bool SameMapKey(int stored, int key) { return stored == key; }
inline bool SameMapKey(const CString& stored, LPCWSTR key) { return std::wcscmp(stored.GetString(), key) == 0; }

template<class Key, class KeyArgument, class Value>
class NativeMap : public CObject {
public:
    struct Association {
        Key key;
        Value value;
        Association* pNext;
        UINT nHashValue;
    };

    NativeMap() = default;
    ~NativeMap() override { RemoveAll(); }
    NativeMap(const NativeMap&) = delete;
    NativeMap& operator=(const NativeMap&) = delete;

    INT_PTR GetCount() const { return m_nCount; }

    const Association* Find(KeyArgument key) const {
        if (!m_pHashTable) return nullptr;
        const UINT hash = HashMapKey(key);
        for (auto* item = m_pHashTable[hash % m_nHashTableSize]; item; item = item->pNext)
            if (item->nHashValue == hash && SameMapKey(item->key, key)) return item;
        return nullptr;
    }

    void SetAt(KeyArgument key, const Value& value) {
        if (auto* item = const_cast<Association*>(Find(key))) {
            item->value = value;
            return;
        }
        if (!m_pHashTable) m_pHashTable = new Association*[m_nHashTableSize]{};
        if (!m_pFreeList) AddBlock();
        auto* item = m_pFreeList;
        auto* rest = item->pNext;
        const UINT hash = HashMapKey(key);
        auto*& bucket = m_pHashTable[hash % m_nHashTableSize];
        ::new (static_cast<void*>(item)) Association{Key(key), value, bucket, hash};
        m_pFreeList = rest;
        bucket = item;
        ++m_nCount;
    }

    BOOL RemoveKey(KeyArgument key) {
        if (!m_pHashTable) return FALSE;
        const UINT hash = HashMapKey(key);
        for (auto** link = &m_pHashTable[hash % m_nHashTableSize]; *link; link = &(*link)->pNext) {
            auto* item = *link;
            if (item->nHashValue != hash || !SameMapKey(item->key, key)) continue;
            *link = item->pNext;
            item->~Association();
            item->pNext = m_pFreeList;
            m_pFreeList = item;
            if (!--m_nCount) RemoveAll();
            return TRUE;
        }
        return FALSE;
    }

    void RemoveAll() {
        if (m_pHashTable) {
            for (UINT i = 0; i < m_nHashTableSize; ++i)
                for (auto* item = m_pHashTable[i]; item;) {
                    auto* next = item->pNext;
                    item->~Association();
                    item = next;
                }
            delete[] m_pHashTable;
            m_pHashTable = nullptr;
        }
        m_nCount = 0;
        m_pFreeList = nullptr;
        if (m_pBlocks) impl__FreeDataChain_CPlex__QEAAXXZ(m_pBlocks);
        m_pBlocks = nullptr;
    }

    // In the order of GetNextAssoc. The function must not change the map.
    template<class Function>
    void ForEach(Function&& function) const {
        if (!m_pHashTable) return;
        for (UINT i = 0; i < m_nHashTableSize; ++i)
            for (const auto* item = m_pHashTable[i]; item; item = item->pNext) function(item->key, item->value);
    }

private:
    void AddBlock() {
        auto* block = impl__Create_CPlex__SAPEAU1_AEAPEAU1__K1_Z(&m_pBlocks, m_nBlockSize, sizeof(Association));
        auto* items = static_cast<Association*>(block->data());
        for (INT_PTR i = m_nBlockSize - 1; i >= 0; --i) {
            items[i].pNext = m_pFreeList;
            m_pFreeList = &items[i];
        }
    }

    Association** m_pHashTable = nullptr;
    UINT m_nHashTableSize = 17;
    INT_PTR m_nCount = 0;
    Association* m_pFreeList = nullptr;
    CPlex* m_pBlocks = nullptr;
    INT_PTR m_nBlockSize = 10;
};

}
