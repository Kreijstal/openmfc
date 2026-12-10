#pragma once
// Shared internals of the former global_cmfcbutton.cpp translation unit.
// Definitions live in detail/CMFCButtonSupport.cpp, so file-scope state keeps a
// single instance across the classes this unit was split into.
namespace openmfc { namespace detail { namespace cmfcbutton {} } }
using namespace openmfc::detail::cmfcbutton;
// OpenMFC: CMFCButton exports.
//
// All 26 exports are implemented here, transcribed from the retail mfc140u.dll
// (14.51.36231, x64) by decoding the export table (ordinal -> RVA -> objdump
// of the retail body).
//
// CMFCButton and its six image members use the retail declarations in afxmfc.h.
// The aliases below keep the existing handlers on that same storage.
//
// Conventions (see IMPLEMENTATION_GUIDE.md):
//   * every export is `extern "C"` + `__attribute__((ms_abi))`;
//   * the implicit `this` is the first explicit parameter;
//   * NULL-check pThis everywhere;
//   * struct-returning exports take the hidden return slot in the register the
//     retail body uses, as documented at each definition.
//
// Kept in a global_*.cpp file so the build's AUTO_EXCLUDES pass (the scan of
// `// Symbol:` comments) drops the generated weak stubs for these ordinals.

#include "openmfc/afxwin.h"
#include "openmfc/afxmfc.h"

#include <windows.h>
#include <oaidl.h>

#include <cstddef>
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
extern "C" void* MS_ABI impl__FromHandlePermanent_CWnd__SAPEAV1_PEAUHWND_____Z(HWND hWnd);
extern "C" void MS_ABI impl__InitStyle_CMFCButton__IEAAXK_Z(void* pThis, unsigned long dwStyle);
extern "C" int MS_ABI impl__CheckNextPrevRadioButton_CMFCButton__IEAAHH_Z(void* pThis, int bNext);
extern "C" int MS_ABI impl__ModifyStyle_CWnd__SAHPEAUHWND____KKI_Z(
    HWND p0, unsigned long p1, unsigned long p2, unsigned int p3);
extern "C" void MS_ABI impl__SetImageInternal_CMFCButton__IEAAXPEAUHBITMAP____H0HH0_Z(
    void* pThis, void* hBitmap, int bAutoDestroy, void* hBitmapHot,
    int bAutoDestroyHot, int bChecked, void* hBitmapChecked);
extern "C" void MS_ABI impl__SetImageInternal_CMFCButton__IEAAXPEAUHICON____H0H0H_Z(
    void* pThis, void* hIcon, int bAutoDestroy, void* hIconHot,
    int bChecked, void* hIconChecked, int bAutoDestroyHot);


namespace openmfc { namespace detail { namespace cmfcbutton {
using S_Cmfcbutton = CMFCButton;
} } }


// CDC::m_hDC lives at offset 8 in the CDC object.
namespace openmfc { namespace detail { namespace cmfcbutton {
inline HDC hdc_of_Cmfcbutton(void* pDC) {
    if (pDC == nullptr) return nullptr;
    return *reinterpret_cast<HDC*>(reinterpret_cast<char*>(pDC) + 8);
}
} } }

// First image object's handle slot (m_Images[0] + 0xa0); read back by the
// feature-34 OnGetImage export for wParam == 0.
namespace openmfc { namespace detail { namespace cmfcbutton {
inline void*& ImageHandleSlot(S_Cmfcbutton* s) {
    return *reinterpret_cast<void**>(reinterpret_cast<char*>(s) + 0x1f8);
}
} } }

// CMFCButton::UncheckRadioButtonsInGroup retail (RVA 0x1efb0): walks the
// radio siblings, removes WS_TABSTOP from each check-style sibling and
// unchecks it, then restores WS_TABSTOP on `this`.  This is the same walk as
// the private helper in the feature-34 batch (which is a different TU), so it
// is reimplemented here as an exported symbol.
namespace openmfc { namespace detail { namespace cmfcbutton {
void UncheckRadioButtonsInGroupImpl_Cmfcbutton(S_Cmfcbutton* s);
} } }

// CMFCButton::PreTranslateMessage retail (RVA 0x1e560): resolves the parent
// CWnd and posts a WM_COMMAND notification carrying the button's dialog ID.
namespace openmfc { namespace detail { namespace cmfcbutton {
inline void SendButtonCommandToParent(void* pThis) {
    S_Cmfcbutton* s = reinterpret_cast<S_Cmfcbutton*>(pThis);
    if (s->m_hWnd == nullptr) return;
    HWND hParent = ::GetParent(s->m_hWnd);
    void* pParent = impl__FromHandlePermanent_CWnd__SAPEAV1_PEAUHWND_____Z(hParent);
    if (pParent == nullptr) return;
    HWND hwndParent = *reinterpret_cast<HWND*>(reinterpret_cast<char*>(pParent) + 0x40);
    WORD wId = static_cast<WORD>(::GetDlgCtrlID(s->m_hWnd));
    ::SendMessageW(hwndParent, WM_COMMAND, MAKEWPARAM(wId, 0),
                   reinterpret_cast<LPARAM>(s->m_hWnd));
}
} } }


//=============================================================================
// 1. Message handlers
//=============================================================================











//=============================================================================
// 2. Image setter family
//=============================================================================











//=============================================================================
// 3. Cursor / std image
//=============================================================================




//=============================================================================
// 4. Sizing / radio group / accessibility
//=============================================================================



