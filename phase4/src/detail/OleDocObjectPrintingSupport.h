#pragma once
#include <cstddef>
#include <windows.h>
#include <commdlg.h>

namespace openmfc { namespace detail { namespace oledocobjectprinting {
// Retail CPrintDialog::m_pd is a reference at +0x130 (constructor 0x218e40).
// This view also accepts caller-owned PRINTDLGs, as the protected ctor does.
struct PrintDialogView {
    unsigned char prefix[0x130];
    PRINTDLGW* pd;
};
static_assert(offsetof(PrintDialogView, pd) == 0x130, "retail PRINTDLG reference");
static_assert(offsetof(PRINTDLGW, hDevMode) == 0x10, "retail device mode");
static_assert(offsetof(PRINTDLGW, hDevNames) == 0x18, "retail device names");
static_assert(offsetof(PRINTDLGW, Flags) == 0x28, "retail print flags");
static_assert(offsetof(PRINTDLGW, nFromPage) == 0x2c, "retail first page");
static_assert(offsetof(PRINTDLGW, nToPage) == 0x2e, "retail last page");
struct PrintInfoView {
    PrintDialogView* dialog;
    BOOL docObject;
    BOOL preview;
    BOOL direct;
    BOOL continuePrinting;
    UINT currentPage;
};
static_assert(offsetof(PrintInfoView, currentPage) == 0x18, "retail current page");

} } }
