#pragma once
// Shared internals of the former global_cmfcacceleratorkeyassignctrl.cpp translation unit.
// Definitions live in detail/CMFCAcceleratorKeyAssignCtrlSupport.cpp, so file-scope state keeps a
// single instance across the classes this unit was split into.
namespace openmfc { namespace detail { namespace cmfcacceleratorkeyassignctrl {} } }
using namespace openmfc::detail::cmfcacceleratorkeyassignctrl;
// Member layout for CMFCAcceleratorKeyAssignCtrl, which has no declaration in
// the OpenMFC headers. SDK clients allocate the object, so `this` is taken as
// void* and the members are reached through the struct below.

#include "openmfc/afx.h"
#include "openmfc/afxwin.h"
#include "openmfc/afxmfc.h"

#include <windows.h>

#include <cstdint>
#include <cstring>

#ifdef __GNUC__
  #define MS_ABI __attribute__((ms_abi))
#else
  #define MS_ABI
#endif

//---------------------------------------------------------------------------
// Cross-file impl helpers, plus forward declarations of exports defined
// further down in this file.
//---------------------------------------------------------------------------
extern "C" __int64 MS_ABI impl__Default_CWnd__IEAA_JXZ(CWnd* pThis);
extern "C" int MS_ABI impl__PreTranslateMessage_CWnd__UEAAHPEAUtagMSG___Z(
    CWnd* pThis, MSG* pMsg);


namespace openmfc { namespace detail { namespace cmfcacceleratorkeyassignctrl {
struct CAccelKeyAssignCtrl {
    char          _pad000[0x40];
    HWND          m_hWnd;          // 0x040: CWnd::m_hWnd
    char          _pad048[0xe8 - 0x48];
    int           m_bAccelFlags;   // 0x0e8: enable flags (ResetKey clears)
    unsigned char m_flags;         // 0x0ec: tracked modifier/key flags
    char          _pad0ed[0x108 - 0xed];
    int           m_bKillFocus;    // 0x108: kill-focus marker (OnKillFocus)
};
} } }



//-----------------------------------------------------------------------------
// CMFCAcceleratorKeyAssignCtrl::OnKillFocus
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
// CMFCAcceleratorKeyAssignCtrl::PreTranslateMessage
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
// CMFCAcceleratorKeyAssignCtrl::ResetKey
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
// CMFCAcceleratorKeyAssignCtrl::SetAccelFlag
//-----------------------------------------------------------------------------
