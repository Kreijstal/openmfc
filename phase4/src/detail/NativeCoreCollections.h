#pragma once
#include "openmfc/afx.h"
#include "detail/CPlexSupport.h"
#include <cstring>
#include <cwchar>
#include <type_traits>

extern "C" void* MS_ABI impl___2_YAPEAX_K_Z(size_t);
extern "C" CPlex* MS_ABI impl__Create_CPlex__SAPEAU1_AEAPEAU1__K1_Z(CPlex**, unsigned __int64, unsigned __int64);

namespace openmfc::detail {
// The associations and their owning fields are the public-header retail types.
// Allocation/free-list flow: retail 0x2333d0 and 0x233470.
template<class Map> struct NativeCoreMap {
    using Assoc = typename Map::CAssoc;
    static constexpr bool stringKey = !std::is_same_v<Map,CMapWordToPtr> && !std::is_same_v<Map,CMapPtrToWord>;
    static Assoc* New(Map& map) {
        if (!map.m_pFreeList) {
            auto* block = impl__Create_CPlex__SAPEAU1_AEAPEAU1__K1_Z(&map.m_pBlocks, map.m_nBlockSize, sizeof(Assoc));
            auto* data = static_cast<Assoc*>(block->data());
            for (INT_PTR i = map.m_nBlockSize; i > 0; --i) {
                data[i-1].pNext = map.m_pFreeList;
                map.m_pFreeList = data+i-1;
            }
        }
        Assoc* assoc = map.m_pFreeList;
        map.m_pFreeList = assoc->pNext;
        ++map.m_nCount;
        if constexpr (stringKey) new (&assoc->key) CString();
        else assoc->key = {}; // retail 0x2341eb / 0x2330f9
        if constexpr (std::is_same_v<Map,CMapStringToString>) new (&assoc->value) CString();
        else assoc->value = {};
        return assoc;
    }
    static void Destroy(Assoc* assoc) {
        // Retail 0x233b20 releases the value before the key.
        if constexpr (std::is_same_v<Map,CMapStringToString>) assoc->value.~CString();
        if constexpr (stringKey) assoc->key.~CString();
    }
    static void RemoveAll(Map& map) {
        if constexpr (stringKey) {
            if (map.m_pHashTable) for (UINT i=0; i<map.m_nHashTableSize; ++i)
                for (Assoc* a=map.m_pHashTable[i]; a; a=a->pNext) Destroy(a);
        }
        free(map.m_pHashTable);
        map.m_pHashTable = nullptr;
        map.m_nCount = 0;
        map.m_pFreeList = nullptr;
        while (map.m_pBlocks) {
            CPlex* next=map.m_pBlocks->pNext;
            free(map.m_pBlocks);
            map.m_pBlocks=next;
        }
    }
    static void Free(Map& map, Assoc* assoc) {
        Destroy(assoc);
        assoc->pNext=map.m_pFreeList;
        map.m_pFreeList=assoc;
        if (!--map.m_nCount) RemoveAll(map);
    }
    static void Init(Map& map, UINT size, BOOL allocate) {
        if (!size) size=17; // retail 0x232bf8: default bucket count
        free(map.m_pHashTable);
        map.m_pHashTable=nullptr;
        if (allocate) {
            map.m_pHashTable=static_cast<Assoc**>(impl___2_YAPEAX_K_Z(size_t(size)*sizeof(Assoc*)));
            memset(map.m_pHashTable,0,size_t(size)*sizeof(Assoc*));
        }
        map.m_nHashTableSize=size;
    }
    template<class Key> static Assoc* Find(const Map& map, Key key, UINT& bucket, UINT& hash) {
        hash=map.HashKey(key); bucket=hash%map.m_nHashTableSize;
        if (map.m_pHashTable) for (Assoc* a=map.m_pHashTable[bucket]; a; a=a->pNext) {
            if constexpr (stringKey) { if (a->nHashValue==hash && !wcscmp(a->key,key)) return a; }
            else if (a->key==key) return a;
        }
        return nullptr;
    }
    template<class Key> static auto& At(Map& map, Key key) {
        UINT bucket,hash;
        Assoc* a=Find(map,key,bucket,hash);
        if (!a) {
            if (!map.m_pHashTable) Init(map,map.m_nHashTableSize,TRUE);
            a=New(map); a->key=key;
            if constexpr (stringKey) a->nHashValue=hash;
            a->pNext=map.m_pHashTable[bucket]; map.m_pHashTable[bucket]=a;
        }
        return a->value;
    }
    template<class Key> static BOOL Remove(Map& map, Key key) {
        if (!map.m_pHashTable) return FALSE;
        UINT hash=map.HashKey(key);
        Assoc** link=map.m_pHashTable+hash%map.m_nHashTableSize;
        while (*link) {
            Assoc* a=*link;
            bool equal;
            if constexpr (stringKey) equal=(a->nHashValue==hash && !wcscmp(a->key,key));
            else equal=(a->key==key);
            if (equal) { *link=a->pNext; Free(map,a); return TRUE; }
            link=&a->pNext;
        }
        return FALSE;
    }
    static Assoc* First(const Map& map) {
        if (map.m_pHashTable) for (UINT b=0;b<map.m_nHashTableSize;++b)
            if (map.m_pHashTable[b]) return map.m_pHashTable[b];
        return nullptr;
    }
    static Assoc* Next(const Map& map, const Assoc* a) {
        if (a->pNext) return a->pNext;
        UINT hash;
        if constexpr (stringKey) hash=a->nHashValue;
        else hash=map.HashKey(a->key);
        for (UINT b=hash%map.m_nHashTableSize+1;b<map.m_nHashTableSize;++b)
            if (map.m_pHashTable[b]) return map.m_pHashTable[b];
        return nullptr;
    }
};
// Retail string hashing at 0x233502 samples every (length/10+1)th UTF-16 code unit.
inline UINT NativeCoreStringHash(const wchar_t* key) {
    if (!key) AfxThrowInvalidArgException();
    UINT hash=0x811c9dc5, length=static_cast<UINT>(wcslen(key));
    for (UINT i=0, step=length/10+1;i<length;i+=step) hash=(hash*0x1000193)^UINT(key[i]);
    return hash;
}
inline UINT NativeCorePointerHash(void* key) {
    int value=static_cast<int>(reinterpret_cast<UINT_PTR>(key));
    int hash=16807*(value%127773)-2836*(value/127773);
    if (hash<0) hash+=0x7fffffff;
    return UINT(hash);
}
}

static_assert(sizeof(CStringList::CNode)==24 && offsetof(CStringList::CNode,pNext)==0 && offsetof(CStringList::CNode,pPrev)==8 && offsetof(CStringList::CNode,data)==16, "retail string list nodes");
static_assert(sizeof(CMapWordToPtr::CAssoc)==24 && offsetof(CMapWordToPtr::CAssoc,pNext)==0 && offsetof(CMapWordToPtr::CAssoc,value)==8 && offsetof(CMapWordToPtr::CAssoc,key)==16, "retail word/pointer associations");
static_assert(sizeof(CMapPtrToWord::CAssoc)==24 && offsetof(CMapPtrToWord::CAssoc,pNext)==0 && offsetof(CMapPtrToWord::CAssoc,key)==8 && offsetof(CMapPtrToWord::CAssoc,value)==16, "retail pointer/word associations");
static_assert(sizeof(CMapStringToPtr::CAssoc)==32 && offsetof(CMapStringToPtr::CAssoc,pNext)==0 && offsetof(CMapStringToPtr::CAssoc,nHashValue)==8 && offsetof(CMapStringToPtr::CAssoc,key)==16 && offsetof(CMapStringToPtr::CAssoc,value)==24, "retail string/pointer associations");
static_assert(sizeof(CMapStringToOb::CAssoc)==32 && offsetof(CMapStringToOb::CAssoc,pNext)==0 && offsetof(CMapStringToOb::CAssoc,nHashValue)==8 && offsetof(CMapStringToOb::CAssoc,key)==16 && offsetof(CMapStringToOb::CAssoc,value)==24, "retail string/object associations");
static_assert(sizeof(CMapStringToString::CPair)==16 && sizeof(CMapStringToString::CAssoc)==32 && offsetof(CMapStringToString::CAssoc,key)==0 && offsetof(CMapStringToString::CAssoc,value)==8 && offsetof(CMapStringToString::CAssoc,pNext)==16 && offsetof(CMapStringToString::CAssoc,nHashValue)==24, "retail string/string associations");
