#include "detail/FrameNativeCollections.h"
namespace openmfc::detail {
namespace {
// CObject's retail hooks are empty at RVA 0x27d0; these template collections
// inherit them and report CObject's runtime class in the retail headers.
CRuntimeClass* CollectionRuntimeClass(const void*) { return CObject::GetThisClass(); }
void CollectionSerialize(void*, CArchive&) {}
void CollectionAssert(const void*) {}
void CollectionDump(const void*, void*) {}
void* EmptyCollectionDelete(void* p, unsigned int flags) {
    // These are the non-owning CList member specializations: their destructor
    // releases CPlex blocks, never the objects stored as elements.
    auto* bytes = static_cast<unsigned char*>(p);
    void*& blocks = *reinterpret_cast<void**>(bytes + 0x28);
    while (blocks) { void* block = blocks; blocks = *static_cast<void**>(block); ::operator delete(block); }
    std::memset(bytes + 8, 0, 0x28);
    if (flags & 1) ::operator delete(p);
    return p;
}
}
void* const g_frameMapVft[5] = {
    reinterpret_cast<void*>(&CollectionRuntimeClass), reinterpret_cast<void*>(&EmptyCollectionDelete),
    reinterpret_cast<void*>(&CollectionSerialize), reinterpret_cast<void*>(&CollectionAssert), reinterpret_cast<void*>(&CollectionDump)
};
void* const g_frameListVft[5] = {
    reinterpret_cast<void*>(&CollectionRuntimeClass), reinterpret_cast<void*>(&EmptyCollectionDelete),
    reinterpret_cast<void*>(&CollectionSerialize), reinterpret_cast<void*>(&CollectionAssert), reinterpret_cast<void*>(&CollectionDump)
};
}
