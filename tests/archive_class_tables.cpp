// The archive library contains a few classes only. This gives CDockState its
// virtual functions without the rest of ClassTableData.cpp.
#include "detail/ClassTables.h"

extern "C" {
void impl__GetRuntimeClass_CDockState__UEBAPEAUCRuntimeClass__XZ();
void impl__Serialize_CDockState__UEAAXAEAVCArchive___Z();
}

namespace openmfc::detail::tables {
namespace of {
const Class CDockState{};
}

void** Table(const Class&) {
    static void* functions[] = {
        reinterpret_cast<void*>(&impl__GetRuntimeClass_CDockState__UEBAPEAUCRuntimeClass__XZ),
        nullptr,
        reinterpret_cast<void*>(&impl__Serialize_CDockState__UEAAXAEAVCArchive___Z),
        nullptr,
        nullptr,
    };
    return functions;
}
}
