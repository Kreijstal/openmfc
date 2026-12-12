#pragma once
#include "openmfc/afxmfc.h"
#include <cstddef>
namespace openmfc::detail {
// Retail afxcustomizemenubutton.h fields; ctor RVA 0x362e0, sizeof 0x148.
struct FrameCustomizeButtonView {
    unsigned char base[0x128]; UINT index; int show, separator, exist, addSeparator, enabled, brothers; int padding;
};
static_assert(offsetof(FrameCustomizeButtonView, index) == 0x128);
static_assert(offsetof(FrameCustomizeButtonView, exist) == 0x134);
static_assert(offsetof(FrameCustomizeButtonView, enabled) == 0x13c);
static_assert(sizeof(FrameCustomizeButtonView) == 0x148);
// Retail afxdropdowntoolbar.h and afxcustomizebutton.h, read at RVAs 0x6501a/0x64a7c.
struct FrameDropDownButtonView { unsigned char base[0x88]; CMFCToolBar* toolbar; };
struct FrameCustomizeParentView { unsigned char base[0x140]; CMFCToolBar* toolbar; };
static_assert(offsetof(FrameDropDownButtonView, toolbar) == sizeof(CMFCToolBarButton));
static_assert(offsetof(FrameCustomizeParentView, toolbar) == 0x140);
// Retail afxtoolbarmenubutton.h; AddDefaultButtons RVA 0x65063.
struct FrameMenuButtonView { unsigned char base[0x88]; CObList commands; unsigned char gap[0x28]; int palette; };
static_assert(offsetof(FrameMenuButtonView, commands) == 0x88);
static_assert(offsetof(FrameMenuButtonView, palette) == 0xe8);
}
void openmfc_ClearCustomizePresentCommands();
void openmfc_AddCustomizePresentCommand(UINT);
