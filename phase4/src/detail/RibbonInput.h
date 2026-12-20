#pragma once

#include "detail/RibbonElementSideState.h"

namespace openmfc::ribbon_side {
void Highlight(CMFCRibbonBaseElement*, BOOL);
void Focus(CMFCRibbonBaseElement*, BOOL);
bool HasMenu(CMFCRibbonBaseElement*);
void ShowMenu(CMFCRibbonBaseElement*);
void DoubleClick(CMFCRibbonBaseElement*, CPoint);
bool RepeatDelay(CMFCRibbonBaseElement*, int& delay);
bool Repeat(CMFCRibbonBaseElement*);
bool ToolTipText(CMFCRibbonBaseElement*, CMFCRibbonBar*, CToolTipCtrl*, HWND, NMHDR*, LRESULT*, bool position);
}
