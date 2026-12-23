#include "detail/ClassTables.h"

#include <windows.h>
#include <cstdint>
#include <cstring>
#include <typeinfo>

extern "C" IMAGE_DOS_HEADER __ImageBase;

namespace openmfc::detail::tables {
namespace {
// Type information of the x64 C++ ABI. The numbers are offsets in the image.
struct TypeDescriptor {
    const void* functions;
    void* undecorated;
    char name[1];
};
struct BaseClass {
    std::uint32_t type;
    std::uint32_t containedBases;
    std::int32_t memberDisplacement, tableDisplacement, displacementInTable;
    std::uint32_t attributes;
    std::uint32_t hierarchy;
};
struct Hierarchy {
    std::uint32_t signature;
    std::uint32_t attributes;
    std::uint32_t baseCount;
    std::uint32_t bases;
};
struct Locator {
    std::uint32_t signature;
    std::uint32_t offset;
    std::uint32_t constructorDisplacement;
    std::uint32_t type;
    std::uint32_t hierarchy;
    std::uint32_t self;
};
constexpr std::uint32_t kHasHierarchy = 0x40;

// Type information has to lie in the image of the library.
alignas(16) unsigned char storage[320 * 1024];
std::size_t used;
SRWLOCK lock = SRWLOCK_INIT;

template<class T>
T* Allocate(std::size_t bytes) {
    bytes = (bytes + 15) & ~std::size_t{15};
    if (used + bytes > sizeof(storage)) __fastfail(FAST_FAIL_FATAL_APP_EXIT);
    void* result = storage + used;
    used += bytes;
    return static_cast<T*>(result);
}

std::uint32_t Offset(const void* address) {
    return static_cast<std::uint32_t>(static_cast<const unsigned char*>(address) -
                                      reinterpret_cast<const unsigned char*>(&__ImageBase));
}
template<class T>
const T* At(std::uint32_t offset) {
    return reinterpret_cast<const T*>(reinterpret_cast<const unsigned char*>(&__ImageBase) + offset);
}

Locator* DescribeType(const Class& type, void* const* baseTable) {
    const Hierarchy* base = nullptr;
    if (baseTable) base = At<Hierarchy>(static_cast<const Locator*>(baseTable[-1])->hierarchy);
    const std::uint32_t inherited = base ? base->baseCount : 0;

    auto* descriptor = Allocate<TypeDescriptor>(sizeof(TypeDescriptor) + std::strlen(type.name));
    descriptor->functions = *reinterpret_cast<const void* const*>(&typeid(int));
    std::strcpy(descriptor->name, type.name);

    auto* self = Allocate<BaseClass>(sizeof(BaseClass));
    auto* bases = Allocate<std::uint32_t>((inherited + 2) * sizeof(std::uint32_t));
    auto* hierarchy = Allocate<Hierarchy>(sizeof(Hierarchy));
    bases[0] = Offset(self);
    if (base) std::memcpy(bases + 1, At<std::uint32_t>(base->bases), inherited * sizeof(std::uint32_t));
    *hierarchy = {0, base ? base->attributes : 0, inherited + 1, Offset(bases)};
    *self = {Offset(descriptor), inherited, 0, -1, 0, kHasHierarchy, Offset(hierarchy)};

    auto* locator = Allocate<Locator>(sizeof(Locator));
    *locator = {1, 0, 0, Offset(descriptor), Offset(hierarchy), Offset(locator)};
    return locator;
}

void** Build(const Class& type) {
    if (type.table) return type.table;
    void* const* base = type.baseClass ? Build(*type.baseClass) : type.baseTable;
    Locator* locator = DescribeType(type, base);
    auto** table = Allocate<void*>((type.slots + 1) * sizeof(void*)) + 1;
    table[-1] = locator;
    if (base) std::memcpy(table, base, type.baseSlots * sizeof(void*));
    for (unsigned i = 0; i < type.overrideCount; ++i)
        table[type.overrides[i].slot] = reinterpret_cast<void*>(type.overrides[i].function);
    if (type.destructor) table[type.destructorSlot] = reinterpret_cast<void*>(type.destructor);
    InterlockedExchangePointer(reinterpret_cast<void* volatile*>(&type.table), table);
    return table;
}
}

void** Table(const Class& type) {
    if (type.table) return type.table;
    AcquireSRWLockExclusive(&lock);
    void** table = Build(type);
    ReleaseSRWLockExclusive(&lock);
    return table;
}
}
