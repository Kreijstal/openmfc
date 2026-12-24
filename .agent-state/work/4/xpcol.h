#pragma once
#include "looks.h"
struct XC : CMFCVisualManagerOfficeXP { void Colors() { int i=0;
#define C(n) n=RGB(210-i*7,2+i*9,51+i*6); Names()[n]=#n; ++i;
#define Q(n) n.DeleteObject(); n.CreateSolidBrush(RGB(211-i*7,1+i*9,61+i*6)); Names()[RGB(211-i*7,1+i*9,61+i*6)]=#n; ++i;
#define P(n) n.DeleteObject(); n.CreatePen(PS_SOLID,1,RGB(211-i*7,1+i*9,61+i*6)); Names()[RGB(211-i*7,1+i*9,61+i*6)]=#n; ++i;
 C(m_clrBarBkgnd) C(m_clrMenuRarelyUsed) C(m_clrMenuLight) C(m_clrInactiveTabText) C(m_clrHighlight) C(m_clrHighlightDn) C(m_clrHighlightChecked) C(m_clrPressedButtonBorder) C(m_clrGripper) C(m_clrSeparator) C(m_clrPaneBorder) C(m_clrMenuBorder) C(m_clrMenuItemBorder) Q(m_brBarBkgnd) Q(m_brMenuRarelyUsed) Q(m_brMenuLight) Q(m_brTabBack) Q(m_brHighlight) Q(m_brHighlightDn) Q(m_brHighlightChecked) Q(m_brFloatToolBarBorder) P(m_penSeparator) P(m_penMenuItemBorder)
 } };
