#pragma once
#include "openmfc/afxmfc.h"

namespace openmfc::ribbon_edit {
// Retail CreateSpinButton (RVA 0xfc2a0) constructs the 0x100-byte base,
// then stores the quick-access flag and owner at +0x100 and +0x108.
struct SpinLayout {
    alignas(8) unsigned char base[0x100];
    BOOL quickAccess;
    CMFCRibbonEdit* owner;
};
static_assert(sizeof(CWnd) == 0xe8);
static_assert(offsetof(CWnd, m_hWnd) == 0x40);
static_assert(offsetof(SpinLayout, quickAccess) == 0x100);
static_assert(offsetof(SpinLayout, owner) == 0x108);
static_assert(sizeof(SpinLayout) == 0x110);
}
