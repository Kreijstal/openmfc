#pragma once
#include "detail/InetcoreSupport.h"

namespace openmfc::detail::filefind {
HANDLE FirstFile(const wchar_t* pattern, WIN32_FIND_DATAW* info,
                 ATL::CAtlTransactionManager* manager);
}
