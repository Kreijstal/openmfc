#pragma once
#include "openmfc/afx.h"
#include <cstdlib>
#include <cstdint>

namespace openmfc::detail::imagecollections {
using ResourceIds=CList<UINT,UINT>;
using ResourceInstances=CList<HINSTANCE,HINSTANCE>;

// afxtempl.h CMap<UINT,UINT,int,int>, as constructed at retail 0x16b1f7.
// This specialization keeps its associations in the declared image member.
class ResourceOffsets : public CObject {
    struct Assoc { UINT key; int value; Assoc* next; UINT hash; };
    struct Block { Block* next; };
    Assoc** buckets=nullptr;
    UINT bucketCount=17;
    INT_PTR count=0;
    Assoc* freeList=nullptr;
    Block* blocks=nullptr;
    INT_PTR blockSize=10;
    static UINT Hash(UINT key) {
        const auto value=static_cast<std::int32_t>(key);
        UINT hash=static_cast<UINT>(value%127773)*16807u-static_cast<UINT>(value/127773)*2836u;
        if (hash&0x80000000u) hash+=0x7fffffffu;
        return hash;
    }
public:
    ResourceOffsets()=default;
    ~ResourceOffsets() override { RemoveAll(); }
    void RemoveAll() {
        std::free(buckets); buckets=nullptr; count=0; freeList=nullptr;
        while (blocks) { auto* next=blocks->next; std::free(blocks); blocks=next; }
    }
    int Get(UINT key) const {
        const UINT hash=Hash(key);
        for (auto* p=buckets?buckets[hash%bucketCount]:nullptr;p;p=p->next)
            if (p->hash==hash && p->key==key) return p->value;
        return -1;
    }
    void Set(UINT key,int value) {
        const UINT hash=Hash(key),bucket=hash%bucketCount;
        if (!buckets) {
            buckets=static_cast<Assoc**>(std::calloc(bucketCount,sizeof(Assoc*)));
            if (!buckets) AfxThrowMemoryException();
        }
        for (auto* p=buckets[bucket];p;p=p->next) if (p->hash==hash && p->key==key) { p->value=value; return; }
        if (!freeList) {
            auto* block=static_cast<Block*>(std::malloc(sizeof(Block)+blockSize*sizeof(Assoc)));
            if (!block) AfxThrowMemoryException();
            block->next=blocks; blocks=block;
            auto* nodes=reinterpret_cast<Assoc*>(block+1);
            for (INT_PTR i=blockSize;i>0;--i) { nodes[i-1].next=freeList; freeList=&nodes[i-1]; }
        }
        auto* p=freeList; freeList=p->next; ++count;
        p->key=key; p->value=value; p->hash=hash; p->next=buckets[bucket]; buckets[bucket]=p;
    }
    template<class F> void ForEach(F visit) const {
        if (buckets) for (UINT b=0;b<bucketCount;++b) for (auto* p=buckets[b];p;p=p->next) visit(p->key,p->value);
    }
    void Serialize(CArchive& ar) override {
        // Retail image-map table 0x2e2e88, slot 2 -> 0x235a0.
        if (ar.IsStoring()) {
            ar.WriteCount(count);
            ForEach([&](UINT key,int value) { SerializeElements(ar,&key,1); SerializeElements(ar,&value,1); });
        } else {
            ULONGLONG left=ar.ReadCount();
            while (left--) { UINT key; int value; SerializeElements(ar,&key,1); SerializeElements(ar,&value,1); Set(key,value); }
        }
    }
};
static_assert(sizeof(ResourceOffsets)==0x38,"retail resource-offset map");
static_assert(sizeof(ResourceIds)==0x38 && sizeof(ResourceInstances)==0x38,"retail resource lists");
}
