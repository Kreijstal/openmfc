#pragma once
#include "vmrec.h"
#define ELEMENT_FLAGS(X) X(m_bIsHighlighted) X(m_bIsPressed) X(m_bIsDisabled) X(m_bIsChecked) X(m_bIsDroppedDown) X(m_bIsFocused)
#define ELEMENT_USING(T) using T::m_rect; using T::m_pRibbonBar; using T::m_pParent; using T::m_pParentGroup; using T::m_pParentMenu; using T::m_bIsHighlighted; using T::m_bIsPressed; using T::m_bIsDisabled; using T::m_bIsChecked; using T::m_bIsDroppedDown; using T::m_bIsFocused; using T::m_bCompactMode; using T::m_bIntermediateMode; using T::m_bFloatyMode; using T::m_bQuickAccessMode; using T::m_bShowGroupBorder; using T::m_bIsDefaultMenuLook; using T::m_bIsAlwaysLarge; using T::m_bIsTabElement; using T::m_bIsRadio; using T::m_bIsVisible;
#define BUTTON_USING(T) ELEMENT_USING(T) using T::m_rectMenu; using T::m_rectCommand; using T::m_bIsMenuHighlighted; using T::m_bIsCommandHighlighted; using T::m_bForceDrawBorder; using T::m_bMenuOnBottom; using T::m_bIsDefaultCommand; using T::m_hMenu; using T::m_arSubItems;
struct RBtn : CMFCRibbonButton { RBtn() : CMFCRibbonButton(5, L"Name") {} BUTTON_USING(CMFCRibbonButton) };
struct REdit : CMFCRibbonEdit { REdit() : CMFCRibbonEdit(6, 50, L"E") {} BUTTON_USING(CMFCRibbonEdit) using CMFCRibbonEdit::m_bHasSpinButtons; using CMFCRibbonEdit::m_bHasDropDownList; };
struct RPane : CMFCRibbonStatusBarPane { RPane(BOOL st = FALSE) : CMFCRibbonStatusBarPane(7, L"Pane", st) {} BUTTON_USING(CMFCRibbonStatusBarPane) using CMFCRibbonStatusBarPane::m_bIsExtended; };
struct RCapBtn : CMFCRibbonCaptionButton { RCapBtn(UINT c, HWND h = 0) : CMFCRibbonCaptionButton(c, h) {} BUTTON_USING(CMFCRibbonCaptionButton) };
struct RScroll : CRibbonCategoryScroll { BUTTON_USING(CRibbonCategoryScroll) };
struct RTab : CMFCRibbonTab { ELEMENT_USING(CMFCRibbonTab) using CMFCRibbonTab::m_Color; };
struct RCtx : CMFCRibbonContextCaption { RCtx(AFX_RibbonCategoryColor c) : CMFCRibbonContextCaption(L"Ctx", 3, c) {} BUTTON_USING(CMFCRibbonContextCaption) using CMFCRibbonContextCaption::m_nRightTabX; };
struct RIcon : CMFCRibbonGalleryIcon { RIcon(CMFCRibbonGallery* g = 0) : CMFCRibbonGalleryIcon(g) {} BUTTON_USING(CMFCRibbonGalleryIcon) };
struct RDef : CMFCRibbonDefaultPanelButton { RDef(CMFCRibbonPanel* p) { m_pPanel = p; } BUTTON_USING(CMFCRibbonDefaultPanelButton) };
struct RLaunch : CMFCRibbonLaunchButton { BUTTON_USING(CMFCRibbonLaunchButton) };
struct RPanel : CMFCRibbonPanel { RPanel() : CMFCRibbonPanel(L"Panel") {} using CMFCRibbonPanel::m_bIsHighlighted; using CMFCRibbonPanel::m_bMenuMode; using CMFCRibbonPanel::m_pParentMenuBar; using CMFCRibbonPanel::m_bIsQATPopup; using CMFCRibbonPanel::m_pParent; using CMFCRibbonPanel::m_bFloatyMode; };
struct RCat : CMFCRibbonCategory { RCat(CMFCRibbonBar* b = 0, const wchar_t* n = L"cat") : CMFCRibbonCategory(b, n, 0u, 0u) {} using CMFCRibbonCategory::m_ScrollLeft; using CMFCRibbonCategory::m_ScrollRight; using CMFCRibbonCategory::m_Tab; using CMFCRibbonCategory::m_bIsActive; using CMFCRibbonCategory::m_rect; };
struct RBar : CMFCRibbonBar { using CMFCRibbonBar::m_bIsTransparentCaption; using CMFCRibbonBar::m_rectCaption; using CMFCRibbonBar::m_rectCaptionText; using CMFCRibbonBar::m_dwHideFlags; using CMFCRibbonBar::m_Tabs; using CMFCRibbonBar::m_arCategories; using CMFCRibbonBar::m_nTabTruncateRatio; using CMFCRibbonBar::m_pActiveCategory; };
struct RStatus : CMFCRibbonStatusBar { };
template<class T> void Flags(T& b, int i) { b.m_bIsHighlighted = B(i, 0); b.m_bIsPressed = B(i, 1); b.m_bIsDisabled = B(i, 2); b.m_bIsChecked = B(i, 3); b.m_bIsDroppedDown = B(i, 4); b.m_bIsFocused = B(i, 5); }
inline std::string F(int i) { std::string s; const char* t[] = {"hot", "press", "dis", "chk", "drop", "focus"}; for (int k = 0; k < 6; ++k) s += std::string(k ? " " : "") + t[k] + (B(i, k) ? "1" : "0"); return s; }
