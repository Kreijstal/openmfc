#pragma once
#include "openmfc/afxmfc.h"
#include <cstddef>
namespace openmfc::detail {
// Retail CMDIClientAreaWnd::m_wndTab, used by OnContextMenu at RVA 0x89cae.
struct FrameMDIClientTabView { unsigned char base[0xe8]; CWnd tab; };
static_assert(offsetof(FrameMDIClientTabView, tab) == 0xe8);
// Retail ProcessKeyboard RVA 0x63822: CMFCDropDownListBox::m_pEditCtrl.
struct InputDropDownListFocusView { unsigned char base[0x19e0]; CWnd* editCtrl; };
static_assert(offsetof(InputDropDownListFocusView, editCtrl) == 0x19e0);
}
