#pragma once

#include "openmfc/afxmfc.h"

extern "C" IMAGE_DOS_HEADER __ImageBase;

namespace openmfc::detail::sdk {
// Client-derived MFC classes use the SDK virtual table. Internal classes
// sometimes have shorter tables, so call their named method directly.
template<class Function, class Object>
Function Callback(Object* self, unsigned offset, Function base) {
    auto* table = *reinterpret_cast<void* const* const*>(self);
    const auto* image = reinterpret_cast<const BYTE*>(&__ImageBase);
    const auto* header = reinterpret_cast<const IMAGE_NT_HEADERS*>(image + __ImageBase.e_lfanew);
    const auto* address = reinterpret_cast<const BYTE*>(table);
    if (address >= image && address < image + header->OptionalHeader.SizeOfImage) return base;
    return reinterpret_cast<Function>(table[offset / sizeof(void*)]);
}
}
