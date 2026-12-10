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

// Retail 0x229ca8 and its calendar constructor at 0x2042f0.
#include <ctime>
extern "C" void MS_ABI impl__AfxThrowOleException__YAXJ_Z(LONG);
namespace openmfc { namespace detail { namespace cfilefind {
inline CTimeValue FileTimeToCTime(const FILETIME& ft) {
    SYSTEMTIME utc, local;
    if (!::FileTimeToSystemTime(&ft,&utc) || !::SystemTimeToTzSpecificLocalTime(nullptr,&utc,&local)) {
        impl__AfxThrowOleException__YAXJ_Z(E_INVALIDARG);
    }
    if (local.wYear<1900) return 0;
    if ((local.wYear<1970 && !(local.wYear==1969 && local.wMonth==12 && local.wDay==31)) ||
        local.wMonth<1 || local.wMonth>12 || local.wDay<1 || local.wDay>31 ||
        local.wHour>23 || local.wMinute>59 || local.wSecond>59)
        impl__AfxThrowOleException__YAXJ_Z(E_FAIL);
    tm calendar={};
    calendar.tm_year=local.wYear-1900;
    calendar.tm_mon=local.wMonth-1;
    calendar.tm_mday=local.wDay;
    calendar.tm_hour=local.wHour;
    calendar.tm_min=local.wMinute;
    calendar.tm_sec=local.wSecond;
    calendar.tm_isdst=-1;
    const CTimeValue result=::_mktime64(&calendar);
    if (result==-1) impl__AfxThrowOleException__YAXJ_Z(E_INVALIDARG);
    return result;
}
inline int GetTime(const void* pThis, const FILETIME& ft, CTimeValue* pOut) {
    if (!pThis || !pOut || !static_cast<const CFileFind*>(pThis)->m_pFoundInfo) return FALSE;
    // Retail 0x229771 first validates the local FILETIME, zeroing failed conversions.
    FILETIME local; SYSTEMTIME system;
    if (!::FileTimeToLocalFileTime(&ft,&local) || !::FileTimeToSystemTime(&local,&system)) *pOut=0;
    else *pOut=FileTimeToCTime(ft);
    return TRUE;
}
} } }
