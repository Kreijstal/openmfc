// The archive library contains a few classes only. This gives CDockState its
// virtual functions without the rest of ClassTableData.cpp. The test of dock
// contexts adds that class.
#include "detail/ClassTables.h"

#include <new>

extern "C" {
void impl__GetRuntimeClass_CDockState__UEBAPEAUCRuntimeClass__XZ();
void impl__Serialize_CDockState__UEAAXAEAVCArchive___Z();
void impl___1CDockState__UEAA_XZ(void*);
}

namespace {
void* Destroy(void* object, unsigned flags) {
    impl___1CDockState__UEAA_XZ(object);
    if (flags & 1) ::operator delete(object);
    return object;
}
void Nothing() {}

void* functions[] = {
    reinterpret_cast<void*>(&impl__GetRuntimeClass_CDockState__UEBAPEAUCRuntimeClass__XZ),
    reinterpret_cast<void*>(&Destroy),
    reinterpret_cast<void*>(&impl__Serialize_CDockState__UEAAXAEAVCArchive___Z),
    reinterpret_cast<void*>(&Nothing),
    reinterpret_cast<void*>(&Nothing),
};
}

namespace openmfc::detail::tables {
namespace of {
const Class CDockState{nullptr, nullptr, nullptr, 0, 0, nullptr, 0, 0, nullptr, functions};
}

void** Table(const Class& type) { return type.table; }
}
