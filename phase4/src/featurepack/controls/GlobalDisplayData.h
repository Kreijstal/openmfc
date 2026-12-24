#pragma once
// AFX_GLOBAL_DATA with the members that describe the display.

#include "../toolbar/ToolBarGlobals.h"

namespace openmfc::detail::controls {

// The members of afxglobals.h that follow the font of vertical toolbars.
struct DisplayData : toolbar::GlobalData {
    CFont fontVertCaption, fontSmall, fontMarlett;
    CRect virtualScreen;
    BOOL windows7, remoteSession;
    BOOL blackHighContrast, whiteHighContrast;
    BOOL useBuiltIn32BitIcons;
    BOOL menuAnimation, menuFadeEffect;
    BOOL rtl, accessibility;
    BOOL underlineKeyboardShortcuts, systemUnderlinesKeyboardShortcuts;
    BOOL refreshAutohideBars;
    int bitsPerPixel;
    int dragFrameThicknessFloat, dragFrameThicknessDock;
    int autoHideToolBarSpacing, autoHideToolBarMargin;
    int coveredMainWindowPercent;
    int maxToolTipWidth;
    int shellAutohideBars;
    int textHeightHorz, textHeightVert, textWidthHorz, textWidthVert;
    double ribbonImageScale;
    BOOL scaleRibbonImages;
    BOOL bufferedPaintReady;
    HINSTANCE dwmLibrary;

    double RibbonImageScale() const { return scaleRibbonImages ? ribbonImageScale : 1.0; }
    bool Is32BitIcons() const {
        return useBuiltIn32BitIcons && bitsPerPixel >= 16 && !blackHighContrast && !whiteHighContrast;
    }
};
static_assert(sizeof(DisplayData) == sizeof(impl__afxGlobalData__3UAFX_GLOBAL_DATA__A));

inline DisplayData& Display() { return static_cast<DisplayData&>(toolbar::Global()); }

}  // namespace openmfc::detail::controls
