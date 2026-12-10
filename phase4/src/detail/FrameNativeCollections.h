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
    static UINT Hash(UINT key) { return key >> 4; }
    static UINT Hash(const CString& key) {
        UINT hash = 0;
        for (const wchar_t* c = key; *c; ++c) hash = (hash << 5) + hash + *c;
        return hash;
    }
public:
    explicit FrameMap(void* storage) : h(*static_cast<FrameMapHeader*>(storage)) {}
    Value* Find(const Key& key) const {
        if (!h.buckets) return nullptr;
        UINT hash = Hash(key) % h.bucketCount;
        for (auto* a = static_cast<Association*>(h.buckets[hash]); a; a = a->next)
            if (a->key == key) return &a->value;
        return nullptr;
    }
    Value& operator[](const Key& key) {
        if (auto* value = Find(key)) return *value;
        if (!h.buckets) h.buckets = new void*[h.bucketCount]{};
        UINT hash = Hash(key) % h.bucketCount;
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
        ::new (association) Association{key, Value{}, static_cast<Association*>(h.buckets[hash]), hash};
        h.buckets[hash] = association;
        ++h.count;
        return association->value;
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
    static void* Delete(void* p, unsigned int flags) {
        FrameMap(p).Clear();
        if (flags & 1) ::operator delete(p);
        return p;
    }
    static void Initialize(void* storage) {
        InitEmptyFrameMap(storage);
        static void* const table[] = {g_frameMapVft[0], reinterpret_cast<void*>(&Delete), g_frameMapVft[2], g_frameMapVft[3], g_frameMapVft[4]};
        static_cast<FrameMapHeader*>(storage)->table = table;
    }
};
template<class Key = UINT, class Value = UINT> inline void InitFrameMap(void* storage) {
    FrameMap<Key, Value>::Initialize(storage);
}
}
