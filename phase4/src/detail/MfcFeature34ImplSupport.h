#pragma once
// Shared internals of the former global_mfc-feature-34_impl.cpp translation unit.
// Definitions live in detail/MfcFeature34ImplSupport.cpp, so file-scope state keeps a
// single instance across the classes this unit was split into.
namespace openmfc { namespace detail { namespace mfcfeature34impl {} } }
using namespace openmfc::detail::mfcfeature34impl;
// OpenMFC: CMFCButton (afxbutton.h) remaining exports, wave1.
//
// All 30 symbols in this file were transcribed from the retail
// mfc140u.dll (14.51.36231, x64).  CMFCButton is a CWnd-derived owner-drawn
// button (size 0xB20 = 2848 bytes); the retail bodies address its members by
// raw byte offsets, asserted on the public class declaration below.
//
// Where a retail body is too deep to model faithfully (image-object internals,
// visual-manager globals, the global C++ "singleton" state at 0x1803c1620,
// CWnd message-dispatch tail calls at 0x18028ac80) the implementation is a
// conservative, type-correct approximation marked "TODO(clean-room)".

#include "openmfc/afxmfc.h"
#include <windows.h>
#include <cstddef>
#include <cstdint>
#include <cstring>

#ifdef __GNUC__
  #define MS_ABI __attribute__((ms_abi))
#else
  #define MS_ABI
#endif

// Class statics defined in feature_static_data.cpp (CMFCButton::m_bWinXPTheme).
extern "C" std::int32_t impl__m_bWinXPTheme_CMFCButton__1HA;
extern "C" std::int32_t impl__m_bWinXPThemeWasChecked_CMFCButton__1HA;

//=============================================================================
// CMFCButton layout (harvested from ??0CMFCButton@@QEAA@XZ and members).
// CMFCButton is 0xB20 (2848) bytes; the alias uses its declared retail members.
//=============================================================================
extern "C" void* MS_ABI impl__FromHandlePermanent_CWnd__SAPEAV1_PEAUHWND_____Z(HWND hWnd);


namespace openmfc { namespace detail { namespace mfcfeature34impl {
using S_MfcFeature34Impl = CMFCButton;
} } }


// CDC::m_hDC lives at offset 8 in the CDC object.
namespace openmfc { namespace detail { namespace mfcfeature34impl {
inline HDC hdc_of_MfcFeature34Impl(void* pDC) {
    if (pDC == nullptr) return nullptr;
    return *reinterpret_cast<HDC*>(reinterpret_cast<char*>(pDC) + 8);
}
} } }

// CMFCButton::UncheckRadioButtonsInGroup retail (RVA 0x1efb0, internal):
// walks the WS_GROUP radio siblings, removes WS_TABSTOP from each check-style
// sibling and unchecks it, then restores WS_TABSTOP on `this`.  Modeled here
// as a private helper (that symbol is not part of this wave's export list).
namespace openmfc { namespace detail { namespace mfcfeature34impl {
void UncheckRadioButtonsInGroupImpl_MfcFeature34Impl(S_MfcFeature34Impl* s);
} } }


//=============================================================================
// Forward declarations of sibling exports used by DrawItem/OnDraw below.
//=============================================================================
extern "C" void MS_ABI impl__OnDraw_CMFCButton__MEAAXPEAVCDC__AEBVCRect__I_Z(
    void* pThis, void* pDC, const RECT* rect, unsigned int uiState);
extern "C" void MS_ABI impl__OnDrawBorder_CMFCButton__MEAAXPEAVCDC__AEAVCRect__I_Z(
    void* pThis, void* pDC, RECT* rect, unsigned int uiState);
extern "C" void MS_ABI impl__OnFillBackground_CMFCButton__MEAAXPEAVCDC__AEBVCRect___Z(
    void* pThis, void* pDC, const RECT* rectClient);
extern "C" void MS_ABI impl__OnDrawFocusRect_CMFCButton__MEAAXPEAVCDC__AEBVCRect___Z(
    void* pThis, void* pDC, const RECT* rect);

//=============================================================================
// 1. Trivial accessors / static flag
//=============================================================================







//=============================================================================
// 2. State mutators
//=============================================================================







//=============================================================================
// 3. Mouse / focus handlers
//=============================================================================









//=============================================================================
// 4. Drawing virtuals
//=============================================================================








//=============================================================================
// 5. Owner-draw / control lifecycle
//=============================================================================



