#include "openmfc/afxwin.h"

#ifdef __GNUC__
  #define MS_ABI __attribute__((ms_abi))
#else
  #define MS_ABI
#endif

// Symbol: ?AfxPostQuitMessage@@YAXH@Z
extern "C" void MS_ABI impl__AfxPostQuitMessage__YAXH_Z(int code) {
    ::PostQuitMessage(code);
}
