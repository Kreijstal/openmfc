#pragma once
#include "openmfc/afxmfc.h"
#include <cstddef>
namespace openmfc::detail {
// Retail CMDIClientAreaWnd::m_wndTab, used by OnContextMenu at RVA 0x89cae.
struct FrameMDIClientTabView { unsigned char base[0xe8]; CWnd tab; };
static_assert(offsetof(FrameMDIClientTabView, tab) == 0xe8);
// Retail ProcessKeyboard RVA 0x63822: ribbon popup focus window.
struct InputRibbonFocusView { unsigned char base[0x19e0]; CWnd* focusWindow; };
static_assert(offsetof(InputRibbonFocusView, focusWindow) == 0x19e0);
}
