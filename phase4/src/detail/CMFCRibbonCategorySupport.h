#pragma once
// Shared internals of the former global_mfc-feature-17_impl.cpp translation unit.
// Definitions live in detail/CMFCRibbonCategorySupport.cpp, so file-scope state keeps a
// single instance across the classes this unit was split into.
namespace openmfc { namespace detail { namespace cmfcribboncategory {} } }
using namespace openmfc::detail::cmfcribboncategory;
// CMFCRibbonCategory / CMFCRibbonGallery exports implemented for the
// wave2_mfc-feature-17 batch (30 symbols).
//
// Panels and elements are kept in detail/RibbonState.h, which the category
// and gallery functions share with the ribbon bar.
//
// Kept in a global_*.cpp file so the build's AUTO_EXCLUDES pass (scan of
// `// Symbol:` comments) drops the generated stubs for these ordinals.

#include "openmfc/afxwin.h"
#include "openmfc/afxmfc.h"
#include "detail/RibbonState.h"

#include <algorithm>
#include <cstdint>
#include <mutex>
#include <vector>

#ifdef __GNUC__
  #define MS_ABI __attribute__((ms_abi))
#else
  #define MS_ABI
#endif

using openmfc::ribbon_state::RibbonMutex;
using openmfc::ribbon_state::RibbonCategoryStates;
using openmfc::ribbon_state::RibbonPanelStates;

//=============================================================================
// Static data export
//=============================================================================
// CMFCRibbonGallery::m_mapSelectedItems is a CMap<UINT,UINT,int,int> static.
// The retail object is 56 bytes (same template as CMFCToolBar::m_DefaultImages
// in global_mfc-feature-5_impl.cpp, which documents the harvested size), while
// the clean-room CMap template in afx.h is only 40 bytes, so the export uses
// an opaque 56-byte blob to keep the exported object at retail size.
struct alignas(8) CMap_IIHH_56Bytes {
    unsigned char data[56];
};


//=============================================================================
// CMFCRibbonGallery
//=============================================================================
// All eight gallery functions touch member blocks the clean-room class does
// not declare (items at +0x480, groups at +0x2a0, the image list at +0x2e8,
// the notify-parent id at +0x4d0, the "built" flag at +0x4e0 ...).  Nothing
// can be transcribed against declared members, so each body is a type-correct
// no-op that neither reads nor corrupts state.








//=============================================================================
// CMFCRibbonCategory
//=============================================================================
// The category keeps its panel list in ribbon_state.h (see AddPanel in
// cbarcore.cpp / mfccore.cpp), so the search/collection methods below are
// implemented against that side table.  The retail hidden-element CArray
// (+0xb00) is not modeled, so hidden elements never participate.






















