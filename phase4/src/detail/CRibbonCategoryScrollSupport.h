#pragma once

#include "detail/RibbonCategoryLayout.h"

extern "C" int MS_ABI impl__OnAutoRepeat_CRibbonCategoryScroll__EEAAHXZ(
    CMFCRibbonCategoryScroll* button);
extern "C" void MS_ABI impl__OnDraw_CRibbonCategoryScroll__EEAAXPEAVCDC___Z(
    CMFCRibbonCategoryScroll* button, CDC* dc);
extern "C" void MS_ABI impl__OnMouseMove_CRibbonCategoryScroll__EEAAXVCPoint___Z(
    CMFCRibbonCategoryScroll* button, CPoint point);

void OpenMfcRibbonScrollChanged(CMFCRibbonCategory* category, const RECT& rect);
int OpenMfcScrollRibbonCategory(CMFCRibbonCategory* category, BOOL left);
