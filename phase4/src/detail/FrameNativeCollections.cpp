#include "detail/FrameNativeCollections.h"
namespace openmfc::detail {
namespace {
// CObject's retail hooks are empty at RVA 0x27d0; these template collections
// inherit them and report CObject's runtime class in the retail headers.
CRuntimeClass* CollectionRuntimeClass(const void*) { return CObject::GetThisClass(); }
// Retail 0x4f0b0 / 0x4f4d0: SaveInfo uses generic raw-element serialization.
// This includes its embedded list header; retail does not recursively archive it.
struct SaveInfo {
    UINT id = UINT(-1); DWORD alignment = 0; BOOL visible = FALSE; CRect bounds;
    CList<UINT, UINT&> siblings;
    BOOL first = TRUE, last = TRUE, active = TRUE;
    CDockablePane* saved = nullptr;
    SaveInfo() = default;
    SaveInfo(const SaveInfo& source) { *this = source; }
    SaveInfo& operator=(const SaveInfo& source) {
        siblings.RemoveAll();
        id = source.id; alignment = source.alignment; visible = source.visible; bounds = source.bounds;
        auto pos = source.siblings.GetHeadPosition();
        while (pos != decltype(pos)(nullptr)) { UINT value = source.siblings.GetNext(pos); siblings.AddTail(value); }
        first = source.first; last = source.last; active = source.active;
        return *this;
    }
};
static_assert(sizeof(SaveInfo) == 0x70);
static_assert(offsetof(SaveInfo, siblings) == 0x20);
void SaveInfoListSerialize(void* p, CArchive& ar) {
    reinterpret_cast<CList<SaveInfo, const SaveInfo&>*>(p)->CList<SaveInfo, const SaveInfo&>::Serialize(ar);
}
void EmptyMapSerialize(void* p, CArchive& ar) { FrameMap<UINT, UINT>::Serialize(p, ar); }
void CollectionAssert(const void*) {}
void CollectionDump(const void*, void*) {}
void* SaveInfoListDelete(void* p, unsigned int flags) {
    reinterpret_cast<CList<SaveInfo, const SaveInfo&>*>(p)->RemoveAll();
    if ((flags & 5) == 1) ::operator delete(p);
    return p;
}
void* EmptyCollectionDelete(void* p, unsigned int flags) {
    // These are the non-owning CList member specializations: their destructor
    // releases CPlex blocks, never the objects stored as elements.
    auto* bytes = static_cast<unsigned char*>(p);
    void*& blocks = *reinterpret_cast<void**>(bytes + 0x28);
    while (blocks) { void* block = blocks; blocks = *static_cast<void**>(block); ::operator delete(block); }
    std::memset(bytes + 8, 0, 0x28);
    if ((flags & 5) == 1) ::operator delete(p);
    return p;
}
}
void* const g_frameMapVft[5] = {
    reinterpret_cast<void*>(&CollectionRuntimeClass), reinterpret_cast<void*>(&EmptyCollectionDelete),
    reinterpret_cast<void*>(&EmptyMapSerialize), reinterpret_cast<void*>(&CollectionAssert), reinterpret_cast<void*>(&CollectionDump)
};
void* const g_frameListVft[5] = {
    reinterpret_cast<void*>(&CollectionRuntimeClass), reinterpret_cast<void*>(&SaveInfoListDelete),
    reinterpret_cast<void*>(&SaveInfoListSerialize), reinterpret_cast<void*>(&CollectionAssert), reinterpret_cast<void*>(&CollectionDump)
};
}
