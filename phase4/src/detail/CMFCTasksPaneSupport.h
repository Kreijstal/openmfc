#pragma once
// Shared internals of the former global_mfc-feature-20_impl.cpp translation unit.
// Definitions live in detail/CMFCTasksPaneSupport.cpp, so file-scope state keeps a
// single instance across the classes this unit was split into.
namespace openmfc { namespace detail { namespace cmfctaskspane {} } }
using namespace openmfc::detail::cmfctaskspane;
// OpenMFC: real implementation of the CMFCTasksPane handlers exported as the
// wave1_mfc-feature-20 batch.
//
// The retail layout is declared and asserted in afxmfc.h.

#include "openmfc/afxwin.h"
#include "openmfc/afxmfc.h"

#include <cstddef>

#ifdef __GNUC__
  #define MS_ABI __attribute__((ms_abi))
#else
  #define MS_ABI
#endif


// Existing handlers share the public retail member declaration.
namespace openmfc { namespace detail { namespace cmfctaskspane {
using S_MfcFeature20Impl = CMFCTasksPane;
} } }


// Refresh idiom used by the faithful bodies below: the retail handlers call
// internal layout helpers (0x148990 / 0x148200) that are not exported, then
// either the virtual RecalcLayout (vtable slot 0x7d0) or a redraw with
// RDW_INVALIDATE|RDW_ERASE|RDW_UPDATENOW (0x105). RedrawWindow on the whole
// pane is the safe equivalent partial behaviour (see feature-6 house style).
namespace openmfc { namespace detail { namespace cmfctaskspane {
void RefreshPane(CMFCTasksPane* pThis);
} } }


// CMFCTasksPane::OnPressHomeButton -- forward-declared so OnHome (which
// tail-calls the virtual slot 0x760 that points at it) can dispatch to it.
extern "C" void MS_ABI impl__OnPressHomeButton_CMFCTasksPane__UEAAXXZ(CMFCTasksPane* pThis);

//=============================================================================
// Navigation buttons
//=============================================================================









//=============================================================================
// Font / text / accessibility
//=============================================================================






//=============================================================================
// Mouse / cursor
//=============================================================================







//=============================================================================
// Drawing
//=============================================================================




//=============================================================================
// Window lifecycle / misc messages
//=============================================================================








