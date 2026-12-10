#pragma once
#include "openmfc/afxmfc.h"
// MSVC's nontrivial member returns put this in RCX and the result in RDX.
// A free C++ function returning CString has a different hidden-argument order.
template<class R, class... A> R RetailControlCall(const void* object, size_t slot, A... args) {
    auto table = *reinterpret_cast<void* const* const*>(object);
#if defined(__GNUC__)
    using Function = R (__attribute__((ms_abi)) *)(const void*, A...);
#else
    using Function = R (*)(const void*, A...);
#endif
    return reinterpret_cast<Function>(table[slot])(object, args...);
}
inline CString RetailControlString(const void* object, size_t slot) {
    alignas(CString) unsigned char storage[sizeof(CString)];
    auto* value = reinterpret_cast<CString*>(storage);
    RetailControlCall<CString*>(object, slot, value);
    CString result(*value);
    value->~CString();
    return result;
}
