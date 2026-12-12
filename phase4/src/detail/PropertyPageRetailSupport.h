#pragma once
#include "openmfc/afxwin.h"
#include <cstddef>

namespace openmfc { namespace detail {
// Retail afxdlgs.h and AllocPSP (0x2158b0)/MapWizardResult (0x216610).
// The public OpenMFC page/sheet declarations still use different members in
// these regions. Exported helpers must address the client's retail layout.
struct PropertyPageRetail {
    BYTE dialog[0x130];
    PROPSHEETPAGEW* psp;
};
struct PropertySheetRetail {
    BYTE window[0xe8];
    PROPSHEETHEADERW header;
    void* pagesVptr;
    CPropertyPage** pages;
    INT_PTR count;
};
static_assert(sizeof(CDialog) == 0x130);
static_assert(offsetof(PropertyPageRetail, psp) == 0x130);
static_assert(offsetof(PropertySheetRetail, header) + offsetof(PROPSHEETHEADERW, ppsp) == 0x120);
static_assert(offsetof(PropertySheetRetail, pages) == 0x150);
static_assert(offsetof(PropertySheetRetail, count) == 0x158);
inline PropertyPageRetail* RetailPage(CPropertyPage* page) {
    return reinterpret_cast<PropertyPageRetail*>(page);
}
} }
