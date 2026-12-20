#pragma once
#include "openmfc/afxwin.h"
#include <cstring>

namespace openmfc::detail::docview {
// The x64 message dispatcher calls a member entry with the target in RCX.
template<class Function>
AFX_PMSG ViewHandler(Function fn) {
    static_assert(sizeof(fn) == sizeof(AFX_PMSG));
    AFX_PMSG value;
    std::memcpy(&value, &fn, sizeof(value));
    return value;
}
}
