#pragma once
#include "openmfc/afxmfc.h"
#include <cstring>
#include <new>
#include <utility>

namespace openmfc::detail {
// Header shared by the retail CMap specializations used by this family.
// CMap's count and block size are INT_PTR, unlike the old local CMap template.
struct FrameMapHeader {
    void* const* table;
    void** buckets;
    UINT bucketCount;
    UINT alignment;
    INT_PTR count;
    void* freeAssociations;
    void* blocks;
    INT_PTR blockSize;
};
static_assert(sizeof(FrameMapHeader) == 0x38);
static_assert(offsetof(FrameMapHeader, count) == 0x18);
extern void* const g_frameMapVft[5];
extern void* const g_frameListVft[5];
inline void InitEmptyFrameMap(void* storage) {
    auto& header = *static_cast<FrameMapHeader*>(storage);
    header.table = g_frameMapVft;
    header.buckets = nullptr;
    header.bucketCount = 17;
    header.count = 0;
    header.freeAssociations = header.blocks = nullptr;
    header.blockSize = 10;
}
inline void InitFrameList(void* storage) {
    // Native CList: vfptr, head, tail, INT_PTR count, free, blocks, blockSize.
    std::memset(static_cast<unsigned char*>(storage) + 8, 0, 0x28);
    *static_cast<void* const**>(storage) = g_frameListVft;
    *reinterpret_cast<INT_PTR*>(static_cast<unsigned char*>(storage) + 0x30) = 10;
}

template<class Key, class Value> class FrameMap {
    // Retail CAssoc derives from CPair: key/value precede next/hash.
    struct Association { Key key; Value value; Association* next; UINT hash; };
    FrameMapHeader& h;
    static UINT Hash(UINT key) {
        // Retail 0x27e40: signed 32-bit ldiv and Park-Miller reduction.
        const auto value = static_cast<int>(key);
        const int quotient = value / 127773, remainder = value % 127773;
        int hash = remainder * 16807 - quotient * 2836;
        if (hash < 0) hash += 0x7fffffff;
        return static_cast<UINT>(hash);
    }
    static UINT Hash(const CString& key) {
        UINT hash = 0x811c9dc5;
        const UINT length = static_cast<UINT>(key.GetLength());
        const UINT stride = length / 10 + 1; // retail 0x2731e7
        for (UINT i = 0; i < length; i += stride) hash = hash * 0x1000193 ^ static_cast<UINT>(key.GetString()[i]);
        return hash;
    }
public:
    explicit FrameMap(void* storage) : h(*static_cast<FrameMapHeader*>(storage)) {}
    Value* Find(const Key& key) const {
        if (!h.buckets) return nullptr;
        UINT hash = Hash(key);
        for (auto* a = static_cast<Association*>(h.buckets[hash % h.bucketCount]); a; a = a->next)
            if (a->hash == hash && a->key == key) return &a->value;
        return nullptr;
    }
    Value& operator[](const Key& key) {
        if (auto* value = Find(key)) return *value;
        if (!h.buckets) h.buckets = new void*[h.bucketCount]{};
        UINT hash = Hash(key);
        if (!h.freeAssociations) {
            struct Block { Block* next; };
            const std::size_t count = static_cast<std::size_t>(h.blockSize);
            auto* block = static_cast<Block*>(::operator new(sizeof(Block) + count * sizeof(Association)));
            block->next = static_cast<Block*>(h.blocks);
            h.blocks = block;
            auto* entries = reinterpret_cast<Association*>(block + 1);
            for (std::size_t i = 0; i < count; ++i) {
                entries[i].next = static_cast<Association*>(h.freeAssociations);
                h.freeAssociations = &entries[i];
            }
        }
        auto* association = static_cast<Association*>(h.freeAssociations);
        h.freeAssociations = association->next;
        ::new (association) Association{key, Value{}, static_cast<Association*>(h.buckets[hash % h.bucketCount]), hash};
        h.buckets[hash % h.bucketCount] = association;
        ++h.count;
        return association->value;
    }
    bool Remove(const Key& key) {
        if (!h.buckets) return false;
        UINT hash = Hash(key);
        auto** link = reinterpret_cast<Association**>(&h.buckets[hash % h.bucketCount]);
        while (*link) {
            Association* entry = *link;
            if (entry->hash == hash && entry->key == key) {
                *link = entry->next;
                entry->~Association();
                entry->next = static_cast<Association*>(h.freeAssociations);
                h.freeAssociations = entry;
                if (!--h.count) Clear();
                return true;
            }
            link = &entry->next;
        }
        return false;
    }
    template<class F> void Each(F f) const {
        if (h.buckets) for (UINT i = 0; i < h.bucketCount; ++i)
            for (auto* a = static_cast<Association*>(h.buckets[i]); a; a = a->next) f(a->key, a->value);
    }
    void Clear() {
        if (h.buckets) for (UINT i = 0; i < h.bucketCount; ++i) {
            auto* a = static_cast<Association*>(h.buckets[i]);
            while (a) { auto* next = a->next; a->~Association(); a = next; }
        }
        delete[] h.buckets;
        h.buckets = nullptr;
        h.count = 0;
        while (h.blocks) { void* block = h.blocks; h.blocks = *static_cast<void**>(block); ::operator delete(block); }
        h.freeAssociations = nullptr;
    }
    static void Serialize(void* storage, CArchive& ar) {
        FrameMap map(storage);
        if (ar.IsStoring()) {
            ar.WriteCount(map.h.count);
            map.Each([&](const Key& key, const Value& value) {
                SerializeElements(ar, const_cast<Key*>(&key), 1);
                SerializeElements(ar, const_cast<Value*>(&value), 1);
            });
        } else {
            auto count = ar.ReadCount();
            while (count--) {
                Key key{}; Value value{};
                SerializeElements(ar, &key, 1);
                SerializeElements(ar, &value, 1);
                map[key] = value;
            }
        }
    }
    static void* Delete(void* p, unsigned int flags) {
        FrameMap(p).Clear();
        if ((flags & 5) == 1) ::operator delete(p);
        return p;
    }
    static void Initialize(void* storage) {
        InitEmptyFrameMap(storage);
        static void* const table[] = {g_frameMapVft[0], reinterpret_cast<void*>(&Delete), reinterpret_cast<void*>(&Serialize), g_frameMapVft[3], g_frameMapVft[4]};
        static_cast<FrameMapHeader*>(storage)->table = table;
    }
};
template<class Key = UINT, class Value = UINT> inline void InitFrameMap(void* storage) {
    FrameMap<Key, Value>::Initialize(storage);
}
}
