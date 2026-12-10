#pragma once
// Shared internals of the former inet_cfilefind_times.cpp translation unit.
// Definitions live in detail/CFileFindSupport.cpp, so file-scope state keeps a
// single instance across the classes this unit was split into.
namespace openmfc { namespace detail { namespace cfilefind {} } }
using namespace openmfc::detail::cfilefind;
#include "openmfc/afxinet.h"
#include <windows.h>
#include <cstddef>
#ifndef MS_ABI
#define MS_ABI
#endif

// ATL::CTime is a single __time64_t.
namespace openmfc { namespace detail { namespace cfilefind {
typedef long long CTimeValue;
} } }

// FILETIME (100ns ticks since 1601-01-01) -> __time64_t (seconds since 1970).
// 11644473600 = seconds between 1601 and 1970.
namespace openmfc { namespace detail { namespace cfilefind {
inline CTimeValue FileTimeToCTime(const FILETIME& ft) {
    ULARGE_INTEGER u;
    u.LowPart = ft.dwLowDateTime;
    u.HighPart = ft.dwHighDateTime;
    return (CTimeValue)(u.QuadPart / 10000000ULL) - 11644473600LL;
}
} } }

namespace openmfc { namespace detail { namespace cfilefind {
inline int GetTime(const void* pThis, const FILETIME& ft, CTimeValue* pOut) {
    if (!pThis || !pOut) return 0;
    const CFileFind* p = static_cast<const CFileFind*>(pThis);
    if (!p->m_pFoundInfo) return 0;
    *pOut = FileTimeToCTime(ft);
    return 1;
}
} } }




