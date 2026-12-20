#pragma once
// Shared internals of the former global_mfc-feature-9_impl.cpp translation unit.
// Definitions live in detail/CMFCToolBarImagesSupport.cpp, so file-scope state keeps a
// single instance across the classes this unit was split into.
namespace openmfc { namespace detail { namespace cmfctoolbarimages {} } }
using namespace openmfc::detail::cmfctoolbarimages;
#include "openmfc/afxmfc.h"

#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <vector>

#ifdef __GNUC__
  #define MS_ABI __attribute__((ms_abi))
#else
  #define MS_ABI
#endif

// ---------------------------------------------------------------------------
// Protected-member access through the documented retail offsets (afxmfc.h).
// ---------------------------------------------------------------------------
#define TI_OFF_INT(p, off)  (*reinterpret_cast<int*>(reinterpret_cast<char*>(p) + (off)))
#define TI_OFF_ULONG(p, off)(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(p) + (off)))
#define TI_OFF_BOOL(p, off) (*reinterpret_cast<BOOL*>(reinterpret_cast<char*>(p) + (off)))
#define TI_OFF_PTR(p, off)  (*reinterpret_cast<void**>(reinterpret_cast<char*>(p) + (off)))
#define TI_OFF_8(p, off)    (*reinterpret_cast<unsigned long long*>(reinterpret_cast<char*>(p) + (off)))
#define TI_OFF_DBL(p, off)  (*reinterpret_cast<double*>(reinterpret_cast<char*>(p) + (off)))

// ---------------------------------------------------------------------------
// Cross-file impl_ helpers and statics.
// ---------------------------------------------------------------------------

// Static data, defined in feature_static_data.cpp (exported as
// ?m_bIsRTL@CMFCToolBarImages@@1HA).
extern "C" std::int32_t impl__m_bIsRTL_CMFCToolBarImages__1HA;

// Sibling impl_ exports defined elsewhere in phase4/src/.
// CDC::DeleteDC / CGdiObject::DeleteObject — impls in gdicore.cpp
// (mangled: ?DeleteDC@CDC@@QEAAHXZ / ?DeleteObject@CGdiObject@@QEAAHXZ)
extern "C" int MS_ABI impl__DeleteDC_CDC__QEAAHXZ(CDC* pThis);
extern "C" int MS_ABI impl__DeleteObject_CGdiObject__QEAAHXZ(CGdiObject* pThis);

// Retail AFXDrawState (tagAFXDrawState) filled by PrepareDrawImage and passed
// back to EndDrawImage (afxtoolbarimages.h: hbmMono, hbmMonoOld, hbmOldGlyphs).
struct tagAFXDrawState {
    HBITMAP hbmMono;        // 0x00 -- the (cx+2)x(cy+2) 1bpp bitmap, when m_bCreateMonoDC
    HGDIOBJ hbmMonoOld;     // 0x08 -- what it displaced in the global mono DC
    HGDIOBJ hbmOldGlyphs;   // 0x10 -- what the image well displaced in the global glyph DC
};

//=============================================================================
// Static helpers: EnableRTL / Is32BitTransparencySupported
//=============================================================================



//=============================================================================
// Color mapping: MapToSysColor / MapToSysColorAlpha / MapFromSysColor
//=============================================================================




//=============================================================================
// CopyTemp / CopyTo / Copy
//=============================================================================




//=============================================================================
// Draw / DrawEx / EndDrawImage / FillDitheredRect / CopyImageToClipboard
//=============================================================================






//=============================================================================
// DeleteImage / ExtractIconW / CreateFromImageList
//=============================================================================




//=============================================================================
// MirrorBitmap / MirrorBitmapVert / Mirror / MirrorVert
//=============================================================================





//=============================================================================
// MapTo3dColors / MapBmpTo3dColors
//=============================================================================

// Forward declaration: defined below.
extern "C" int MS_ABI impl__MapBmpTo3dColors_CMFCToolBarImages__KAHAEAPEAUHBITMAP____HKK_Z(
    HBITMAP* pHBitmap, int bAutoCheckPremlt, unsigned long clrSrc, unsigned long clrDest);



//=============================================================================
// PreMultiplyAlpha
//=============================================================================


//=============================================================================
// GrayImages / OnSysColorChange
//=============================================================================



//=============================================================================
// Mask / region helpers (conservative)
//=============================================================================




//=============================================================================
// AdaptColors / ConvertTo32Bits
//=============================================================================


