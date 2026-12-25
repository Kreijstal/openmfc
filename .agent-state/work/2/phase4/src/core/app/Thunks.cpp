// Thunks — OpenMFC implementation.
// Sources: thunks.cpp

#define OPENMFC_APPCORE_IMPL

#ifdef __GNUC__
  #define MS_ABI __attribute__((ms_abi))
#else
  #define MS_ABI
#endif

#include "openmfc/afxwin.h"
#include "openmfc/afxole.h"
#include "openmfc/afxmfc.h"
#include "openmfc/afxdb.h"
#include "openmfc/afxinet.h"
#include "openmfc/afxsock.h"
#include "openmfc/afx.h"

// For memcpy
#include <cstring>

// Symbol: ?InitApplication@CWinApp@@UEAAHXZ
// CWinApp::InitApplication
extern "C" int MS_ABI impl__InitApplication_CWinApp__UEAAHXZ(CWinApp* pThis) {
    return pThis ? pThis->CWinApp::InitApplication() : FALSE;
}
