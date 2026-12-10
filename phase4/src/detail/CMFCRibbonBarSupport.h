#pragma once
// Shared internals of the former global_mfc-feature-6_impl.cpp translation unit.
// Definitions live in detail/CMFCRibbonBarSupport.cpp, so file-scope state keeps a
// single instance across the classes this unit was split into.
namespace openmfc { namespace detail { namespace cmfcribbonbar {} } }
using namespace openmfc::detail::cmfcribbonbar;
// Ribbon-bar state uses the retail members in afxmfc.h. Native CArrays own
// captions, categories and key tips; RibbonContainerSupport constructs the
// raw-storage group and caption-button members with their retail tables.

#include "openmfc/afxwin.h"
#include "openmfc/afxmfc.h"
#include "detail/RibbonState.h"

#include <mutex>
#include <vector>

#ifdef __GNUC__
  #define MS_ABI __attribute__((ms_abi))
#else
  #define MS_ABI
#endif

using openmfc::ribbon_state::RibbonMutex;

// CKeyboardManager::TranslateCharToUpper(unsigned int) -- defined in
// mfccore.cpp; used by CMFCRibbonBar::OnBeforeProcessKey.
extern "C" unsigned int MS_ABI impl__TranslateCharToUpper_CKeyboardManager__SAII_Z(unsigned int ch);

//=============================================================================
// Category lookup
//=============================================================================




//=============================================================================
// Element collection
//=============================================================================





//=============================================================================
// Context captions
//=============================================================================






//=============================================================================
// Layout
//=============================================================================



//=============================================================================
// Hit testing / keyboard navigation
//=============================================================================









//=============================================================================
// Context categories
//=============================================================================


//=============================================================================
// Resource / state loading
//=============================================================================





//=============================================================================
// Misc window behaviour
//=============================================================================



