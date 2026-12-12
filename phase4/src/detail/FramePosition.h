#pragma once
#include "openmfc/afx.h"
#include <cstring>
namespace openmfc::detail {
// Retail POSITION is an opaque pointer. The local CList wrapper has a small
// class instead, whose MSVC return convention differs; convert only inside
// the DLL, after crossing the export boundary with a pointer return.
inline CObList::POSITION FramePosition(void* pointer) {
    CObList::POSITION result;
    static_assert(sizeof(result) == sizeof(pointer));
    std::memcpy(&result, &pointer, sizeof(result));
    return result;
}
inline CStringList::POSITION FrameStringPosition(void* pointer) {
    CStringList::POSITION result;
    std::memcpy(&result, &pointer, sizeof(result));
    return result;
}
}
