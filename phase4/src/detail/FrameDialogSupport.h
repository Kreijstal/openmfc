#pragma once
#include "detail/CPtrListSupport.h"
#include <cstddef>

namespace openmfc::detail {
// CMFCWindowsManagerDialog: ctor 0x1c98a0 and inlined dtor 0x88c70.
struct FrameWindowsDialogView {
    alignas(8) unsigned char base[0x130];
    unsigned char listBox[0xf8];
    OpenMFC_CPtrList selectedWindows;
    OpenMFC_CPtrList windows;
};
static_assert(offsetof(FrameWindowsDialogView, listBox) == 0x130);
static_assert(offsetof(FrameWindowsDialogView, selectedWindows) == 0x228);
static_assert(offsetof(FrameWindowsDialogView, windows) == 0x260);
static_assert(sizeof(FrameWindowsDialogView) == 0x298);
}
