#pragma once
// Shared internals of the former global_mfc-feature-22_impl.cpp translation unit.
// Definitions live in detail/CMFCRibbonBaseElementSupport.cpp, so file-scope state keeps a
// single instance across the classes this unit was split into.
namespace openmfc { namespace detail { namespace cmfcribbonbaseelement {} } }
using namespace openmfc::detail::cmfcribbonbaseelement;
// Shared declarations for CMFCRibbonBaseElement and CMFCRibbonButton. Both
// classes are declared natively in openmfc/afxmfc.h; geometry, menu items and
// other state without a declared member live in detail/RibbonElementSideState.h.

#include "openmfc/afxwin.h"
#include "openmfc/afxmfc.h"

#include <cstdint>

#ifdef __GNUC__
  #define MS_ABI __attribute__((ms_abi))
#else
  #define MS_ABI
#endif

// Classes referenced by the exported signatures but not declared in the
// clean-room headers.  Only pointers/array references are used, so a forward
// declaration is sufficient.
class CMFCRibbonKeyTip;
class CMFCRibbonCommandsListBox_MfcFeature22Impl;

// Defined in cbarcore.cpp (the ribbon_state side-table implementation of
// CMFCRibbonBaseElement::SetDescription); called by the button override below.
extern "C" void MS_ABI impl__SetDescription_CMFCRibbonBaseElement__UEAAXPEB_W_Z(
    CMFCRibbonBaseElement* pThis, const wchar_t* lpszText);

//=============================================================================
// CMFCRibbonButton
//=============================================================================
// The button's retail members (sub-item CArray, menu handle/flags, parent
// links, geometry rects and mode flags) are not modeled by the clean-room
// declaration, so these bodies are conservative NULL-checked no-ops.  They
// keep the exports present and ABI-correct without corrupting state.














//=============================================================================
// CMFCRibbonBaseElement
//=============================================================================
// The base element's only modeled state is the command ID (GetID/SetID), so
// the ID-based queries below are transcribed faithfully; everything else is a
// type-correct conservative default.

















