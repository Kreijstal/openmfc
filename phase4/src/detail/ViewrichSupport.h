#pragma once
// Shared internals of the former viewrich.cpp translation unit.
// Definitions live in detail/ViewrichSupport.cpp, so file-scope state keeps a
// single instance across the classes this unit was split into.
namespace openmfc { namespace detail { namespace viewrich {} } }
using namespace openmfc::detail::viewrich;
// CRichEditView & CRichEditCtrl Implementation
// Rich Edit 2.0 view with formatting and printing support
//
// All exports use MSVC ABI via extern "C" + .def aliasing.

#define OPENMFC_APPCORE_IMPL
#include "openmfc/afxwin.h"
#include <richedit.h>
#include <commctrl.h>
#include <cstring>
#include <cwchar>
#include <cstdio>
#include <mshtml.h>
#include "openmfc/afxole.h"

#ifdef __GNUC__
  #define MS_ABI __attribute__((ms_abi))
#else
  #define MS_ABI
#endif

// CCmdUI export helpers (defined in olecore.cpp).
extern "C" void MS_ABI impl__Enable_CCmdUI__UEAAXH_Z(CCmdUI* pThis, int enable);
extern "C" void MS_ABI impl__SetCheck_CCmdUI__UEAAXH_Z(CCmdUI* pThis, int nCheck);

// MinGW compat: rich edit 2.0 class name may be missing
#ifndef MSFTEDIT_CLASS
#define MSFTEDIT_CLASS L"RICHEDIT50W"
#endif

#ifndef RICHEDIT_CLASS
#define RICHEDIT_CLASS L"RichEdit20W"
#endif

// Rich edit 2.0 class (prefer 4.1 if available)
static const wchar_t* g_pszRichEditClass = RICHEDIT_CLASS;

namespace openmfc { namespace detail { namespace viewrich {
wchar_t* CoTaskMemDuplicateW(const wchar_t* pszText);
} } }

//=============================================================================
// CRichEditCtrl
//=============================================================================

















































//=============================================================================
// CRichEditView
//=============================================================================

namespace openmfc { namespace detail { namespace viewrich {
struct CDHtmlDialogAccess : CDHtmlDialog {
    using CDHtmlDialog::FindSinkForObject;
    using CDHtmlDialog::OnDDXError;
    using CDHtmlDialog::OnDestroy;
    using CDHtmlDialog::Select_FindString;
    using CDHtmlDialog::SetFocusToElement;
};
} } }

namespace openmfc { namespace detail { namespace viewrich {
struct DHtmlDataExchange {
    int m_bSaveAndValidate;
};
} } }

namespace openmfc { namespace detail { namespace viewrich {
void DDXDHtmlText(CDHtmlDialog* pThis, const wchar_t* lpszId, CString* pValue, int bSaveAndValidate);
} } }

namespace openmfc { namespace detail { namespace viewrich {
int DHtmlSaveAndValidate(void* pDX);
} } }

// ---------------------------------------------------------------------------
// CHtmlView wrappers
// ---------------------------------------------------------------------------





















































// ---------------------------------------------------------------------------
// CDHtmlDialog wrappers
// ---------------------------------------------------------------------------






























































//=============================================================================
// CRichEditView OnUpdate* command-UI handlers
//=============================================================================


















//=============================================================================
// CHtmlView OnUpdate* command-UI handlers
//=============================================================================




//=============================================================================
// CPreviewView / CPreviewViewEx OnUpdate* handlers (no header class yet)
//=============================================================================






