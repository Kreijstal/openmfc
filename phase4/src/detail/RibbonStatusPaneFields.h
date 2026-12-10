#pragma once
#include "openmfc/afxmfc.h"
inline CMFCRibbonStatusBarPane& RibbonPane(const void* p) {
    return *const_cast<CMFCRibbonStatusBarPane*>(static_cast<const CMFCRibbonStatusBarPane*>(p));
}
