// Globals — OpenMFC implementation.
// Sources: sockcore.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/SockcoreSupport.h"

// Symbol: ?AfxSocketTerm@@YAXXZ
extern "C" void MS_ABI impl__AfxSocketTerm__YAXXZ() {
    AfxSocketTerm();
}
// Symbol: ?_AfxSocketInit@@YAHPEAUWSAData@@@Z
extern "C" int MS_ABI impl___AfxSocketInit__YAHPEAUWSAData___Z(WSADATA* lpwsaData) {
    return AfxSocketInit(lpwsaData);
}
