#define OPENMFC_APPCORE_IMPL
#include "detail/RetailControlDispatch.h"
#include "detail/RetailControlVftables.h"
// Interface order verified with layout.py and retail table 0x31c128.
BOOL CMFCVisualManager::DrawPushButton(CDC * p0, CRect p1, CMFCButton * p2, UINT p3) { return reinterpret_cast<BOOL (*)(const void*, CDC *, CRect, CMFCButton *, UINT)>(g_retailVft_CMFCVisualManager[5])(this, p0, p1, p2, p3); }
BOOL CMFCVisualManager::DrawStatusBarProgress(CDC * p0, CMFCStatusBar * p1, CRect p2, int p3, int p4, COLORREF p5, COLORREF p6, COLORREF p7, BOOL p8) { return reinterpret_cast<BOOL (*)(const void*, CDC *, CMFCStatusBar *, CRect, int, int, COLORREF, COLORREF, COLORREF, BOOL)>(g_retailVft_CMFCVisualManager[6])(this, p0, p1, p2, p3, p4, p5, p6, p7, p8); }
BOOL CMFCVisualManager::DrawComboDropButton(CDC * p0, CRect p1, BOOL p2, BOOL p3, BOOL p4) { return reinterpret_cast<BOOL (*)(const void*, CDC *, CRect, BOOL, BOOL, BOOL)>(g_retailVft_CMFCVisualManager[7])(this, p0, p1, p2, p3, p4); }
BOOL CMFCVisualManager::DrawComboBorder(CDC * p0, CRect p1, BOOL p2, BOOL p3, BOOL p4) { return reinterpret_cast<BOOL (*)(const void*, CDC *, CRect, BOOL, BOOL, BOOL)>(g_retailVft_CMFCVisualManager[8])(this, p0, p1, p2, p3, p4); }
void CMFCVisualManager::FillReBarPane(CDC * p0, CBasePane * p1, CRect p2) { return reinterpret_cast<void (*)(const void*, CDC *, CBasePane *, CRect)>(g_retailVft_CMFCVisualManager[9])(this, p0, p1, p2); }
BOOL CMFCVisualManager::DrawCheckBox(CDC * p0, CRect p1, BOOL p2, int p3, BOOL p4, BOOL p5) { return reinterpret_cast<BOOL (*)(const void*, CDC *, CRect, BOOL, int, BOOL, BOOL)>(g_retailVft_CMFCVisualManager[10])(this, p0, p1, p2, p3, p4, p5); }
BOOL CMFCVisualManager::DrawRadioButton(CDC * p0, CRect p1, BOOL p2, BOOL p3, BOOL p4, BOOL p5) { return reinterpret_cast<BOOL (*)(const void*, CDC *, CRect, BOOL, BOOL, BOOL, BOOL)>(g_retailVft_CMFCVisualManager[11])(this, p0, p1, p2, p3, p4, p5); }
CMFCVisualManager::WinXpTheme CMFCVisualManager::GetStandardWindowsTheme() { return reinterpret_cast<WinXpTheme (*)(const void*)>(g_retailVft_CMFCVisualManager[12])(this); }
BOOL CMFCVisualManager::IsWindowsThemingSupported() const { return reinterpret_cast<BOOL (*)(const void*)>(g_retailVft_CMFCVisualManager[13])(this); }
void CMFCVisualManager::OnUpdateSystemColors() { return reinterpret_cast<void (*)(const void*)>(g_retailVft_CMFCVisualManager[14])(this); }
COLORREF CMFCVisualManager::OnDrawMenuLabel(CDC * p0, CRect p1) { return reinterpret_cast<COLORREF (*)(const void*, CDC *, CRect)>(g_retailVft_CMFCVisualManager[21])(this, p0, p1); }
COLORREF CMFCVisualManager::GetStatusBarPaneTextColor(CMFCStatusBar * p0, CMFCStatusBarPaneInfo * p1) { return reinterpret_cast<COLORREF (*)(const void*, CMFCStatusBar *, CMFCStatusBarPaneInfo *)>(g_retailVft_CMFCVisualManager[26])(this, p0, p1); }
void CMFCVisualManager::OnFillButtonInterior(CDC * p0, CMFCToolBarButton * p1, CRect p2, CMFCVisualManager::AFX_BUTTON_STATE p3) { return reinterpret_cast<void (*)(const void*, CDC *, CMFCToolBarButton *, CRect, CMFCVisualManager::AFX_BUTTON_STATE)>(g_retailVft_CMFCVisualManager[35])(this, p0, p1, p2, p3); }
void CMFCVisualManager::OnHighlightMenuItem(CDC * p0, CMFCToolBarMenuButton * p1, CRect p2, COLORREF & p3) { return reinterpret_cast<void (*)(const void*, CDC *, CMFCToolBarMenuButton *, CRect, COLORREF &)>(g_retailVft_CMFCVisualManager[38])(this, p0, p1, p2, p3); }
COLORREF CMFCVisualManager::GetHighlightedMenuItemTextColor(CMFCToolBarMenuButton * p0) { return reinterpret_cast<COLORREF (*)(const void*, CMFCToolBarMenuButton *)>(g_retailVft_CMFCVisualManager[39])(this, p0); }
BOOL CMFCVisualManager::IsHighlightWholeMenuItem() { return reinterpret_cast<BOOL (*)(const void*)>(g_retailVft_CMFCVisualManager[40])(this); }
COLORREF CMFCVisualManager::GetMenuItemTextColor(CMFCToolBarMenuButton * p0, BOOL p1, BOOL p2) { return reinterpret_cast<COLORREF (*)(const void*, CMFCToolBarMenuButton *, BOOL, BOOL)>(g_retailVft_CMFCVisualManager[41])(this, p0, p1, p2); }
void CMFCVisualManager::OnHighlightRarelyUsedMenuItems(CDC * p0, CRect p1) { return reinterpret_cast<void (*)(const void*, CDC *, CRect)>(g_retailVft_CMFCVisualManager[42])(this, p0, p1); }
void CMFCVisualManager::OnFillMenuImageRect(CDC * p0, CMFCToolBarButton * p1, CRect p2, CMFCVisualManager::AFX_BUTTON_STATE p3) { return reinterpret_cast<void (*)(const void*, CDC *, CMFCToolBarButton *, CRect, CMFCVisualManager::AFX_BUTTON_STATE)>(g_retailVft_CMFCVisualManager[45])(this, p0, p1, p2, p3); }
BOOL CMFCVisualManager::IsOwnerDrawMenuCheck() { return reinterpret_cast<BOOL (*)(const void*)>(g_retailVft_CMFCVisualManager[46])(this); }
COLORREF CMFCVisualManager::GetToolbarButtonTextColor(CMFCToolBarButton * p0, CMFCVisualManager::AFX_BUTTON_STATE p1) { return reinterpret_cast<COLORREF (*)(const void*, CMFCToolBarButton *, CMFCVisualManager::AFX_BUTTON_STATE)>(g_retailVft_CMFCVisualManager[47])(this, p0, p1); }
COLORREF CMFCVisualManager::GetToolbarDisabledColor() const { return reinterpret_cast<COLORREF (*)(const void*)>(g_retailVft_CMFCVisualManager[48])(this); }
BOOL CMFCVisualManager::IsToolbarRoundShape(CMFCToolBar * p0) { return reinterpret_cast<BOOL (*)(const void*, CMFCToolBar *)>(g_retailVft_CMFCVisualManager[49])(this, p0); }
int CMFCVisualManager::GetDockingPaneCaptionExtraHeight() const { return reinterpret_cast<int (*)(const void*)>(g_retailVft_CMFCVisualManager[52])(this); }
COLORREF CMFCVisualManager::GetCaptionBarTextColor(CMFCCaptionBar * p0) { return reinterpret_cast<COLORREF (*)(const void*, CMFCCaptionBar *)>(g_retailVft_CMFCVisualManager[53])(this, p0); }
void CMFCVisualManager::OnDrawCaptionBarInfoArea(CDC * p0, CMFCCaptionBar * p1, CRect p2) { return reinterpret_cast<void (*)(const void*, CDC *, CMFCCaptionBar *, CRect)>(g_retailVft_CMFCVisualManager[54])(this, p0, p1, p2); }
void CMFCVisualManager::OnDrawCaptionBarBorder(CDC * p0, CMFCCaptionBar * p1, CRect p2, COLORREF p3, BOOL p4) { return reinterpret_cast<void (*)(const void*, CDC *, CMFCCaptionBar *, CRect, COLORREF, BOOL)>(g_retailVft_CMFCVisualManager[55])(this, p0, p1, p2, p3, p4); }
COLORREF CMFCVisualManager::OnFillCaptionBarButton(CDC * p0, CMFCCaptionBar * p1, CRect p2, BOOL p3, BOOL p4, BOOL p5, BOOL p6, BOOL p7) { return reinterpret_cast<COLORREF (*)(const void*, CDC *, CMFCCaptionBar *, CRect, BOOL, BOOL, BOOL, BOOL, BOOL)>(g_retailVft_CMFCVisualManager[56])(this, p0, p1, p2, p3, p4, p5, p6, p7); }
void CMFCVisualManager::OnDrawCaptionBarButtonBorder(CDC * p0, CMFCCaptionBar * p1, CRect p2, BOOL p3, BOOL p4, BOOL p5, BOOL p6, BOOL p7) { return reinterpret_cast<void (*)(const void*, CDC *, CMFCCaptionBar *, CRect, BOOL, BOOL, BOOL, BOOL, BOOL)>(g_retailVft_CMFCVisualManager[57])(this, p0, p1, p2, p3, p4, p5, p6, p7); }
void CMFCVisualManager::OnFillOutlookPageButton(CDC * p0, const CRect & p1, BOOL p2, BOOL p3, COLORREF & p4) { return reinterpret_cast<void (*)(const void*, CDC *, const CRect &, BOOL, BOOL, COLORREF &)>(g_retailVft_CMFCVisualManager[58])(this, p0, p1, p2, p3, p4); }
void CMFCVisualManager::OnFillOutlookBarCaption(CDC * p0, CRect p1, COLORREF & p2) { return reinterpret_cast<void (*)(const void*, CDC *, CRect, COLORREF &)>(g_retailVft_CMFCVisualManager[61])(this, p0, p1, p2); }
void CMFCVisualManager::OnEraseTabsArea(CDC * p0, CRect p1, const CMFCBaseTabCtrl * p2) { return reinterpret_cast<void (*)(const void*, CDC *, CRect, const CMFCBaseTabCtrl *)>(g_retailVft_CMFCVisualManager[62])(this, p0, p1, p2); }
void CMFCVisualManager::OnFillTab(CDC * p0, CRect p1, CBrush * p2, int p3, BOOL p4, const CMFCBaseTabCtrl * p5) { return reinterpret_cast<void (*)(const void*, CDC *, CRect, CBrush *, int, BOOL, const CMFCBaseTabCtrl *)>(g_retailVft_CMFCVisualManager[64])(this, p0, p1, p2, p3, p4, p5); }
void CMFCVisualManager::OnEraseTabsButton(CDC * p0, CRect p1, CMFCButton * p2, CMFCBaseTabCtrl * p3) { return reinterpret_cast<void (*)(const void*, CDC *, CRect, CMFCButton *, CMFCBaseTabCtrl *)>(g_retailVft_CMFCVisualManager[67])(this, p0, p1, p2, p3); }
void CMFCVisualManager::GetTabFrameColors(const CMFCBaseTabCtrl * p0, COLORREF & p1, COLORREF & p2, COLORREF & p3, COLORREF & p4, COLORREF & p5, COLORREF & p6, CBrush *& p7, CBrush *& p8) { return reinterpret_cast<void (*)(const void*, const CMFCBaseTabCtrl *, COLORREF &, COLORREF &, COLORREF &, COLORREF &, COLORREF &, COLORREF &, CBrush *&, CBrush *&)>(g_retailVft_CMFCVisualManager[69])(this, p0, p1, p2, p3, p4, p5, p6, p7, p8); }
BOOL CMFCVisualManager::OnEraseTabsFrame(CDC * p0, CRect p1, const CMFCBaseTabCtrl * p2) { return reinterpret_cast<BOOL (*)(const void*, CDC *, CRect, const CMFCBaseTabCtrl *)>(g_retailVft_CMFCVisualManager[70])(this, p0, p1, p2); }
BOOL CMFCVisualManager::IsHighlightOneNoteTabs() const { return reinterpret_cast<BOOL (*)(const void*)>(g_retailVft_CMFCVisualManager[71])(this); }
BOOL CMFCVisualManager::AlwaysHighlight3DTabs() const { return reinterpret_cast<BOOL (*)(const void*)>(g_retailVft_CMFCVisualManager[72])(this); }
COLORREF CMFCVisualManager::GetTabTextColor(const CMFCBaseTabCtrl * p0, int p1, BOOL p2) { return reinterpret_cast<COLORREF (*)(const void*, const CMFCBaseTabCtrl *, int, BOOL)>(g_retailVft_CMFCVisualManager[73])(this, p0, p1, p2); }
int CMFCVisualManager::GetTabHorzMargin(const CMFCBaseTabCtrl * p0) { return reinterpret_cast<int (*)(const void*, const CMFCBaseTabCtrl *)>(g_retailVft_CMFCVisualManager[74])(this, p0); }
void CMFCVisualManager::OnDrawTabResizeBar(CDC * p0, CMFCBaseTabCtrl * p1, BOOL p2, CRect p3, CBrush * p4, CPen * p5) { return reinterpret_cast<void (*)(const void*, CDC *, CMFCBaseTabCtrl *, BOOL, CRect, CBrush *, CPen *)>(g_retailVft_CMFCVisualManager[75])(this, p0, p1, p2, p3, p4, p5); }
void CMFCVisualManager::AdjustTabTextRect(CRect & p0) { return reinterpret_cast<void (*)(const void*, CRect &)>(g_retailVft_CMFCVisualManager[76])(this, p0); }
int CMFCVisualManager::GetMDITabsBordersSize() { return reinterpret_cast<int (*)(const void*)>(g_retailVft_CMFCVisualManager[77])(this); }
int CMFCVisualManager::GetDockingTabsBordersSize() { return reinterpret_cast<int (*)(const void*)>(g_retailVft_CMFCVisualManager[78])(this); }
BOOL CMFCVisualManager::IsDockingTabHasBorder() { return reinterpret_cast<BOOL (*)(const void*)>(g_retailVft_CMFCVisualManager[79])(this); }
COLORREF CMFCVisualManager::OnFillCommandsListBackground(CDC * p0, CRect p1, BOOL p2) { return reinterpret_cast<COLORREF (*)(const void*, CDC *, CRect, BOOL)>(g_retailVft_CMFCVisualManager[80])(this, p0, p1, p2); }
CSize CMFCVisualManager::GetButtonExtraBorder() const { CSize result; reinterpret_cast<CSize* (*)(const void*, CSize*)>(g_retailVft_CMFCVisualManager[82])(this, &result); return result; }
COLORREF CMFCVisualManager::OnFillMiniFrameCaption(CDC * p0, CRect p1, CPaneFrameWnd * p2, BOOL p3) { return reinterpret_cast<COLORREF (*)(const void*, CDC *, CRect, CPaneFrameWnd *, BOOL)>(g_retailVft_CMFCVisualManager[84])(this, p0, p1, p2, p3); }
void CMFCVisualManager::OnFillHeaderCtrlBackground(CMFCHeaderCtrl * p0, CDC * p1, CRect p2) { return reinterpret_cast<void (*)(const void*, CMFCHeaderCtrl *, CDC *, CRect)>(g_retailVft_CMFCVisualManager[87])(this, p0, p1, p2); }
COLORREF CMFCVisualManager::OnDrawPropertySheetListItem(CDC * p0, CMFCPropertySheet * p1, CRect p2, BOOL p3, BOOL p4) { return reinterpret_cast<COLORREF (*)(const void*, CDC *, CMFCPropertySheet *, CRect, BOOL, BOOL)>(g_retailVft_CMFCVisualManager[90])(this, p0, p1, p2, p3, p4); }
void CMFCVisualManager::OnFillTasksPaneBackground(CDC * p0, CRect p1) { return reinterpret_cast<void (*)(const void*, CDC *, CRect)>(g_retailVft_CMFCVisualManager[91])(this, p0, p1); }
void CMFCVisualManager::OnDrawTasksGroupIcon(CDC * p0, CMFCTasksPaneTaskGroup * p1, int p2, BOOL p3, BOOL p4, BOOL p5) { return reinterpret_cast<void (*)(const void*, CDC *, CMFCTasksPaneTaskGroup *, int, BOOL, BOOL, BOOL)>(g_retailVft_CMFCVisualManager[93])(this, p0, p1, p2, p3, p4, p5); }
void CMFCVisualManager::OnFillTasksGroupInterior(CDC * p0, CRect p1, BOOL p2) { return reinterpret_cast<void (*)(const void*, CDC *, CRect, BOOL)>(g_retailVft_CMFCVisualManager[94])(this, p0, p1, p2); }
COLORREF CMFCVisualManager::GetPropertyGridGroupColor(CMFCPropertyGridCtrl * p0) { return reinterpret_cast<COLORREF (*)(const void*, CMFCPropertyGridCtrl *)>(g_retailVft_CMFCVisualManager[101])(this, p0); }
COLORREF CMFCVisualManager::GetPropertyGridGroupTextColor(CMFCPropertyGridCtrl * p0) { return reinterpret_cast<COLORREF (*)(const void*, CMFCPropertyGridCtrl *)>(g_retailVft_CMFCVisualManager[102])(this, p0); }
void CMFCVisualManager::OnDrawSplitterBorder(CDC * p0, CSplitterWndEx * p1, CRect p2) { return reinterpret_cast<void (*)(const void*, CDC *, CSplitterWndEx *, CRect)>(g_retailVft_CMFCVisualManager[103])(this, p0, p1, p2); }
void CMFCVisualManager::OnDrawSplitterBox(CDC * p0, CSplitterWndEx * p1, CRect & p2) { return reinterpret_cast<void (*)(const void*, CDC *, CSplitterWndEx *, CRect &)>(g_retailVft_CMFCVisualManager[104])(this, p0, p1, p2); }
void CMFCVisualManager::OnFillSplitterBackground(CDC * p0, CSplitterWndEx * p1, CRect p2) { return reinterpret_cast<void (*)(const void*, CDC *, CSplitterWndEx *, CRect)>(g_retailVft_CMFCVisualManager[105])(this, p0, p1, p2); }
void CMFCVisualManager::OnDrawCheckBox(CDC * p0, CRect p1, BOOL p2, BOOL p3, BOOL p4) { return reinterpret_cast<void (*)(const void*, CDC *, CRect, BOOL, BOOL, BOOL)>(g_retailVft_CMFCVisualManager[106])(this, p0, p1, p2, p3, p4); }
BOOL CMFCVisualManager::HasOverlappedAutoHideButtons() const { return reinterpret_cast<BOOL (*)(const void*)>(g_retailVft_CMFCVisualManager[109])(this); }
void CMFCVisualManager::OnFillAutoHideButtonBackground(CDC * p0, CRect p1, CMFCAutoHideButton * p2) { return reinterpret_cast<void (*)(const void*, CDC *, CRect, CMFCAutoHideButton *)>(g_retailVft_CMFCVisualManager[110])(this, p0, p1, p2); }
void CMFCVisualManager::OnDrawAutoHideButtonBorder(CDC * p0, CRect p1, CRect p2, CMFCAutoHideButton * p3) { return reinterpret_cast<void (*)(const void*, CDC *, CRect, CRect, CMFCAutoHideButton *)>(g_retailVft_CMFCVisualManager[111])(this, p0, p1, p2, p3); }
COLORREF CMFCVisualManager::GetAutoHideButtonTextColor(CMFCAutoHideButton * p0) { return reinterpret_cast<COLORREF (*)(const void*, CMFCAutoHideButton *)>(g_retailVft_CMFCVisualManager[112])(this, p0); }
BOOL CMFCVisualManager::OnDrawBrowseButton(CDC * p0, CRect p1, CMFCEditBrowseCtrl * p2, CMFCVisualManager::AFX_BUTTON_STATE p3, COLORREF & p4) { return reinterpret_cast<BOOL (*)(const void*, CDC *, CRect, CMFCEditBrowseCtrl *, CMFCVisualManager::AFX_BUTTON_STATE, COLORREF &)>(g_retailVft_CMFCVisualManager[113])(this, p0, p1, p2, p3, p4); }
BOOL CMFCVisualManager::DrawPushButtonWinXP(CDC * p0, CRect p1, CMFCButton * p2, UINT p3) { return reinterpret_cast<BOOL (*)(const void*, CDC *, CRect, CMFCButton *, UINT)>(g_retailVft_CMFCVisualManager[115])(this, p0, p1, p2, p3); }
BOOL CMFCVisualManager::DrawComboDropButtonWinXP(CDC * p0, CRect p1, BOOL p2, BOOL p3, BOOL p4) { return reinterpret_cast<BOOL (*)(const void*, CDC *, CRect, BOOL, BOOL, BOOL)>(g_retailVft_CMFCVisualManager[116])(this, p0, p1, p2, p3, p4); }
BOOL CMFCVisualManager::DrawComboBorderWinXP(CDC * p0, CRect p1, BOOL p2, BOOL p3, BOOL p4) { return reinterpret_cast<BOOL (*)(const void*, CDC *, CRect, BOOL, BOOL, BOOL)>(g_retailVft_CMFCVisualManager[117])(this, p0, p1, p2, p3, p4); }
void CMFCVisualManager::GetSmartDockingBaseGuideColors(COLORREF & p0, COLORREF & p1) { return reinterpret_cast<void (*)(const void*, COLORREF &, COLORREF &)>(g_retailVft_CMFCVisualManager[118])(this, p0, p1); }
COLORREF CMFCVisualManager::GetSmartDockingHighlightToneColor() { return reinterpret_cast<COLORREF (*)(const void*)>(g_retailVft_CMFCVisualManager[119])(this); }
AFX_SMARTDOCK_THEME CMFCVisualManager::GetSmartDockingTheme() { return reinterpret_cast<AFX_SMARTDOCK_THEME (*)(const void*)>(g_retailVft_CMFCVisualManager[120])(this); }
void CMFCVisualManager::OnFillPopupWindowBackground(CDC * p0, CRect p1) { return reinterpret_cast<void (*)(const void*, CDC *, CRect)>(g_retailVft_CMFCVisualManager[121])(this, p0, p1); }
void CMFCVisualManager::OnErasePopupWindowButton(CDC * p0, CRect p1, CMFCDesktopAlertWndButton * p2) { return reinterpret_cast<void (*)(const void*, CDC *, CRect, CMFCDesktopAlertWndButton *)>(g_retailVft_CMFCVisualManager[124])(this, p0, p1, p2); }
BOOL CMFCVisualManager::IsDefaultWinXPPopupButton(CMFCDesktopAlertWndButton * p0) const { return reinterpret_cast<BOOL (*)(const void*, CMFCDesktopAlertWndButton *)>(g_retailVft_CMFCVisualManager[126])(this, p0); }
BOOL CMFCVisualManager::IsOwnerDrawCaption() { return reinterpret_cast<BOOL (*)(const void*)>(g_retailVft_CMFCVisualManager[127])(this); }
BOOL CMFCVisualManager::OnSetWindowRegion(CWnd * p0, CSize p1) { return reinterpret_cast<BOOL (*)(const void*, CWnd *, CSize)>(g_retailVft_CMFCVisualManager[128])(this, p0, p1); }
void CMFCVisualManager::OnActivateApp(CWnd * p0, BOOL p1) { return reinterpret_cast<void (*)(const void*, CWnd *, BOOL)>(g_retailVft_CMFCVisualManager[129])(this, p0, p1); }
BOOL CMFCVisualManager::OnNcPaint(CWnd * p0, const CObList & p1, CRect p2) { return reinterpret_cast<BOOL (*)(const void*, CWnd *, const CObList &, CRect)>(g_retailVft_CMFCVisualManager[130])(this, p0, p1, p2); }
BOOL CMFCVisualManager::OnNcActivate(CWnd * p0, BOOL p1) { return reinterpret_cast<BOOL (*)(const void*, CWnd *, BOOL)>(g_retailVft_CMFCVisualManager[131])(this, p0, p1); }
CSize CMFCVisualManager::GetNcBtnSize(BOOL p0) const { CSize result; reinterpret_cast<CSize* (*)(const void*, CSize*, BOOL)>(g_retailVft_CMFCVisualManager[132])(this, &result, p0); return result; }
void CMFCVisualManager::OnDrawRibbonLaunchButton(CDC * p0, CMFCRibbonLaunchButton * p1, CMFCRibbonPanel * p2) { return reinterpret_cast<void (*)(const void*, CDC *, CMFCRibbonLaunchButton *, CMFCRibbonPanel *)>(g_retailVft_CMFCVisualManager[140])(this, p0, p1, p2); }
void CMFCVisualManager::OnDrawRibbonDefaultPaneButtonIndicator(CDC * p0, CMFCRibbonButton * p1, CRect p2, BOOL p3, BOOL p4) { return reinterpret_cast<void (*)(const void*, CDC *, CMFCRibbonButton *, CRect, BOOL, BOOL)>(g_retailVft_CMFCVisualManager[143])(this, p0, p1, p2, p3, p4); }
COLORREF CMFCVisualManager::OnFillRibbonButton(CDC * p0, CMFCRibbonButton * p1) { return reinterpret_cast<COLORREF (*)(const void*, CDC *, CMFCRibbonButton *)>(g_retailVft_CMFCVisualManager[144])(this, p0, p1); }
void CMFCVisualManager::OnFillRibbonEdit(CDC * p0, CMFCRibbonRichEditCtrl * p1, CRect p2, BOOL p3, BOOL p4, BOOL p5, COLORREF & p6, COLORREF & p7, COLORREF & p8) { return reinterpret_cast<void (*)(const void*, CDC *, CMFCRibbonRichEditCtrl *, CRect, BOOL, BOOL, BOOL, COLORREF &, COLORREF &, COLORREF &)>(g_retailVft_CMFCVisualManager[145])(this, p0, p1, p2, p3, p4, p5, p6, p7, p8); }
void CMFCVisualManager::OnDrawRibbonMenuCheckFrame(CDC * p0, CMFCRibbonButton * p1, CRect p2) { return reinterpret_cast<void (*)(const void*, CDC *, CMFCRibbonButton *, CRect)>(g_retailVft_CMFCVisualManager[147])(this, p0, p1, p2); }
COLORREF CMFCVisualManager::OnFillRibbonMainPanelButton(CDC * p0, CMFCRibbonButton * p1) { return reinterpret_cast<COLORREF (*)(const void*, CDC *, CMFCRibbonButton *)>(g_retailVft_CMFCVisualManager[148])(this, p0, p1); }
int CMFCVisualManager::GetRibbonQuickAccessToolBarChevronOffset() { return reinterpret_cast<int (*)(const void*)>(g_retailVft_CMFCVisualManager[151])(this); }
int CMFCVisualManager::GetRibbonQuickAccessToolBarRightMargin() { return reinterpret_cast<int (*)(const void*)>(g_retailVft_CMFCVisualManager[152])(this); }
COLORREF CMFCVisualManager::GetRibbonQuickAccessToolBarTextColor(BOOL p0) { return reinterpret_cast<COLORREF (*)(const void*, BOOL)>(g_retailVft_CMFCVisualManager[153])(this, p0); }
void CMFCVisualManager::OnDrawDefaultRibbonImage(CDC * p0, CRect p1, BOOL p2, BOOL p3, BOOL p4) { return reinterpret_cast<void (*)(const void*, CDC *, CRect, BOOL, BOOL, BOOL)>(g_retailVft_CMFCVisualManager[156])(this, p0, p1, p2, p3, p4); }
void CMFCVisualManager::OnFillRibbonMenuFrame(CDC * p0, CMFCRibbonMainPanel * p1, CRect p2) { return reinterpret_cast<void (*)(const void*, CDC *, CMFCRibbonMainPanel *, CRect)>(g_retailVft_CMFCVisualManager[158])(this, p0, p1, p2); }
void CMFCVisualManager::OnDrawRibbonRecentFilesFrame(CDC * p0, CMFCRibbonMainPanel * p1, CRect p2) { return reinterpret_cast<void (*)(const void*, CDC *, CMFCRibbonMainPanel *, CRect)>(g_retailVft_CMFCVisualManager[159])(this, p0, p1, p2); }
void CMFCVisualManager::OnDrawRibbonGalleryButton(CDC * p0, CMFCRibbonGalleryIcon * p1) { return reinterpret_cast<void (*)(const void*, CDC *, CMFCRibbonGalleryIcon *)>(g_retailVft_CMFCVisualManager[161])(this, p0, p1); }
COLORREF CMFCVisualManager::RibbonCategoryColorToRGB(AFX_RibbonCategoryColor p0) { return reinterpret_cast<COLORREF (*)(const void*, AFX_RibbonCategoryColor)>(g_retailVft_CMFCVisualManager[163])(this, p0); }
void CMFCVisualManager::GetRibbonSliderColors(CMFCRibbonSlider * p0, BOOL p1, BOOL p2, BOOL p3, COLORREF & p4, COLORREF & p5) { return reinterpret_cast<void (*)(const void*, CMFCRibbonSlider *, BOOL, BOOL, BOOL, COLORREF &, COLORREF &)>(g_retailVft_CMFCVisualManager[166])(this, p0, p1, p2, p3, p4, p5); }
void CMFCVisualManager::OnFillRibbonQuickAccessToolBarPopup(CDC * p0, CMFCRibbonPanelMenuBar * p1, CRect p2) { return reinterpret_cast<void (*)(const void*, CDC *, CMFCRibbonPanelMenuBar *, CRect)>(g_retailVft_CMFCVisualManager[171])(this, p0, p1, p2); }
int CMFCVisualManager::GetRibbonPopupBorderSize(const CMFCRibbonPanelMenu * p0) const { return reinterpret_cast<int (*)(const void*, const CMFCRibbonPanelMenu *)>(g_retailVft_CMFCVisualManager[172])(this, p0); }
BOOL CMFCVisualManager::IsLayeredRibbonKeyTip() const { return reinterpret_cast<BOOL (*)(const void*)>(g_retailVft_CMFCVisualManager[174])(this); }
void CMFCVisualManager::OnDrawRibbonKeyTip(CDC * p0, CMFCRibbonBaseElement * p1, CRect p2, CString p3) { return reinterpret_cast<void (*)(const void*, CDC *, CMFCRibbonBaseElement *, CRect, CString)>(g_retailVft_CMFCVisualManager[175])(this, p0, p1, p2, p3); }
COLORREF CMFCVisualManager::GetRibbonHyperlinkTextColor(CMFCRibbonLinkCtrl * p0) { return reinterpret_cast<COLORREF (*)(const void*, CMFCRibbonLinkCtrl *)>(g_retailVft_CMFCVisualManager[177])(this, p0); }
COLORREF CMFCVisualManager::GetRibbonStatusBarTextColor(CMFCRibbonStatusBar * p0) { return reinterpret_cast<COLORREF (*)(const void*, CMFCRibbonStatusBar *)>(g_retailVft_CMFCVisualManager[178])(this, p0); }
COLORREF CMFCVisualManager::GetRibbonEditBackgroundColor(CMFCRibbonRichEditCtrl * p0, BOOL p1, BOOL p2, BOOL p3) { return reinterpret_cast<COLORREF (*)(const void*, CMFCRibbonRichEditCtrl *, BOOL, BOOL, BOOL)>(g_retailVft_CMFCVisualManager[179])(this, p0, p1, p2, p3); }
void CMFCVisualManager::OnDrawRibbonColorPaletteBox(CDC * p0, CMFCRibbonColorButton * p1, CMFCRibbonGalleryIcon * p2, COLORREF p3, CRect p4, BOOL p5, BOOL p6, BOOL p7, BOOL p8, BOOL p9) { return reinterpret_cast<void (*)(const void*, CDC *, CMFCRibbonColorButton *, CMFCRibbonGalleryIcon *, COLORREF, CRect, BOOL, BOOL, BOOL, BOOL, BOOL)>(g_retailVft_CMFCVisualManager[180])(this, p0, p1, p2, p3, p4, p5, p6, p7, p8, p9); }
BOOL CMFCVisualManager::DrawTextOnGlass(CDC * p0, CString p1, CRect p2, DWORD p3, int p4, COLORREF p5) { return reinterpret_cast<BOOL (*)(const void*, CDC *, CString, CRect, DWORD, int, COLORREF)>(g_retailVft_CMFCVisualManager[181])(this, p0, p1, p2, p3, p4, p5); }
BOOL CMFCVisualManager::OnEraseMDIClientArea(CDC * p0, CRect p1) { return reinterpret_cast<BOOL (*)(const void*, CDC *, CRect)>(g_retailVft_CMFCVisualManager[182])(this, p0, p1); }
BOOL CMFCVisualManager::GetToolTipInfo(CMFCToolTipInfo & p0, UINT p1) { return reinterpret_cast<BOOL (*)(const void*, CMFCToolTipInfo &, UINT)>(g_retailVft_CMFCVisualManager[183])(this, p0, p1); }
void CMFCVisualManager::OnFillToolTip(CDC * p0, CMFCToolTipCtrl * p1, CRect p2, COLORREF & p3, COLORREF & p4) { return reinterpret_cast<void (*)(const void*, CDC *, CMFCToolTipCtrl *, CRect, COLORREF &, COLORREF &)>(g_retailVft_CMFCVisualManager[184])(this, p0, p1, p2, p3, p4); }
int CMFCVisualManager::GetMenuImageMargin() const { return reinterpret_cast<int (*)(const void*)>(g_retailVft_CMFCVisualManager[185])(this); }
int CMFCVisualManager::GetPopupMenuGap() const { return reinterpret_cast<int (*)(const void*)>(g_retailVft_CMFCVisualManager[186])(this); }
CRect CMFCVisualManager::GetMenuImageFrameOffset() const { CRect result; reinterpret_cast<CRect* (*)(const void*, CRect*)>(g_retailVft_CMFCVisualManager[187])(this, &result); return result; }
int CMFCVisualManager::GetToolBarCustomizeButtonMargin() const { return reinterpret_cast<int (*)(const void*)>(g_retailVft_CMFCVisualManager[188])(this); }
BOOL CMFCVisualManager::IsOffsetPressedButton() const { return reinterpret_cast<BOOL (*)(const void*)>(g_retailVft_CMFCVisualManager[189])(this); }
BOOL CMFCVisualManager::IsOfficeXPStyleMenus() const { return reinterpret_cast<BOOL (*)(const void*)>(g_retailVft_CMFCVisualManager[190])(this); }
int CMFCVisualManager::GetPopupMenuBorderSize() const { return reinterpret_cast<int (*)(const void*)>(g_retailVft_CMFCVisualManager[191])(this); }

extern "C" void impl__OnHighlightQuickCustomizeMenuButton_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCToolBarMenuButton__VCRect___Z();
void CMFCVisualManagerOfficeXP::OnHighlightQuickCustomizeMenuButton(CDC * p0, CMFCToolBarMenuButton * p1, CRect p2) { return reinterpret_cast<void (*)(const void*, CDC *, CMFCToolBarMenuButton *, CRect)>(&impl__OnHighlightQuickCustomizeMenuButton_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCToolBarMenuButton__VCRect___Z)(this, p0, p1, p2); }

extern "C" void impl__OnDrawCaptionButtonIcon_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCCaptionButton__W4IMAGES_IDS_CMenuImages__HHVCPoint___Z();
void CMFCVisualManagerOfficeXP::OnDrawCaptionButtonIcon(CDC * p0, CMFCCaptionButton * p1, CMenuImages::IMAGES_IDS p2, BOOL p3, BOOL p4, CPoint p5) { return reinterpret_cast<void (*)(const void*, CDC *, CMFCCaptionButton *, CMenuImages::IMAGES_IDS, BOOL, BOOL, CPoint)>(&impl__OnDrawCaptionButtonIcon_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCCaptionButton__W4IMAGES_IDS_CMenuImages__HHVCPoint___Z)(this, p0, p1, p2, p3, p4, p5); }

extern "C" void impl__CreateGripperBrush_CMFCVisualManagerOfficeXP__MEAAXXZ();
void CMFCVisualManagerOfficeXP::CreateGripperBrush() { return reinterpret_cast<void (*)(const void*)>(&impl__CreateGripperBrush_CMFCVisualManagerOfficeXP__MEAAXXZ)(this); }

extern "C" void impl__ExtendMenuButton_CMFCVisualManagerOfficeXP__MEAAXPEAVCMFCToolBarMenuButton__AEAVCRect___Z();
void CMFCVisualManagerOfficeXP::ExtendMenuButton(CMFCToolBarMenuButton * p0, CRect & p1) { return reinterpret_cast<void (*)(const void*, CMFCToolBarMenuButton *, CRect &)>(&impl__ExtendMenuButton_CMFCVisualManagerOfficeXP__MEAAXPEAVCMFCToolBarMenuButton__AEAVCRect___Z)(this, p0, p1); }

extern "C" void impl__GetWindowColor_CMFCVisualManagerOfficeXP__MEBAKXZ();
COLORREF CMFCVisualManagerOfficeXP::GetWindowColor() const { return reinterpret_cast<COLORREF (*)(const void*)>(&impl__GetWindowColor_CMFCVisualManagerOfficeXP__MEBAKXZ)(this); }

extern "C" void impl__OnFillHighlightedArea_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__VCRect__PEAVCBrush__PEAVCMFCToolBarButton___Z();
void CMFCVisualManagerOfficeXP::OnFillHighlightedArea(CDC * p0, CRect p1, CBrush * p2, CMFCToolBarButton * p3) { return reinterpret_cast<void (*)(const void*, CDC *, CRect, CBrush *, CMFCToolBarButton *)>(&impl__OnFillHighlightedArea_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__VCRect__PEAVCBrush__PEAVCMFCToolBarButton___Z)(this, p0, p1, p2, p3); }

extern "C" void impl__OnHighlightQuickCustomizeMenuButton_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__PEAVCMFCToolBarMenuButton__VCRect___Z();
void CMFCVisualManagerOffice2003::OnHighlightQuickCustomizeMenuButton(CDC * p0, CMFCToolBarMenuButton * p1, CRect p2) { return reinterpret_cast<void (*)(const void*, CDC *, CMFCToolBarMenuButton *, CRect)>(&impl__OnHighlightQuickCustomizeMenuButton_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__PEAVCMFCToolBarMenuButton__VCRect___Z)(this, p0, p1, p2); }

extern "C" void impl__OnDrawCaptionButtonIcon_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCCaptionButton__W4IMAGES_IDS_CMenuImages__HHVCPoint___Z();
void CMFCVisualManagerOffice2003::OnDrawCaptionButtonIcon(CDC * p0, CMFCCaptionButton * p1, CMenuImages::IMAGES_IDS p2, BOOL p3, BOOL p4, CPoint p5) { return reinterpret_cast<void (*)(const void*, CDC *, CMFCCaptionButton *, CMenuImages::IMAGES_IDS, BOOL, BOOL, CPoint)>(&impl__OnDrawCaptionButtonIcon_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCCaptionButton__W4IMAGES_IDS_CMenuImages__HHVCPoint___Z)(this, p0, p1, p2, p3, p4, p5); }

extern "C" void impl__CreateGripperBrush_CMFCVisualManagerOfficeXP__MEAAXXZ();
void CMFCVisualManagerOffice2003::CreateGripperBrush() { return reinterpret_cast<void (*)(const void*)>(&impl__CreateGripperBrush_CMFCVisualManagerOfficeXP__MEAAXXZ)(this); }

extern "C" void impl__ExtendMenuButton_CMFCVisualManagerOfficeXP__MEAAXPEAVCMFCToolBarMenuButton__AEAVCRect___Z();
void CMFCVisualManagerOffice2003::ExtendMenuButton(CMFCToolBarMenuButton * p0, CRect & p1) { return reinterpret_cast<void (*)(const void*, CMFCToolBarMenuButton *, CRect &)>(&impl__ExtendMenuButton_CMFCVisualManagerOfficeXP__MEAAXPEAVCMFCToolBarMenuButton__AEAVCRect___Z)(this, p0, p1); }

extern "C" void impl__GetWindowColor_CMFCVisualManagerOffice2003__MEBAKXZ();
COLORREF CMFCVisualManagerOffice2003::GetWindowColor() const { return reinterpret_cast<COLORREF (*)(const void*)>(&impl__GetWindowColor_CMFCVisualManagerOffice2003__MEBAKXZ)(this); }

extern "C" void impl__OnFillHighlightedArea_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect__PEAVCBrush__PEAVCMFCToolBarButton___Z();
void CMFCVisualManagerOffice2003::OnFillHighlightedArea(CDC * p0, CRect p1, CBrush * p2, CMFCToolBarButton * p3) { return reinterpret_cast<void (*)(const void*, CDC *, CRect, CBrush *, CMFCToolBarButton *)>(&impl__OnFillHighlightedArea_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect__PEAVCBrush__PEAVCMFCToolBarButton___Z)(this, p0, p1, p2, p3); }

extern "C" void impl__GetBaseThemeColor_CMFCVisualManagerOffice2003__UEAAKXZ();
COLORREF CMFCVisualManagerOffice2003::GetBaseThemeColor() { return reinterpret_cast<COLORREF (*)(const void*)>(&impl__GetBaseThemeColor_CMFCVisualManagerOffice2003__UEAAKXZ)(this); }

extern "C" void impl__DrawCustomizeButton_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect__HW4AFX_BUTTON_STATE_CMFCVisualManager__HH_Z();
void CMFCVisualManagerOffice2003::DrawCustomizeButton(CDC * p0, CRect p1, BOOL p2, CMFCVisualManager::AFX_BUTTON_STATE p3, BOOL p4, BOOL p5) { return reinterpret_cast<void (*)(const void*, CDC *, CRect, BOOL, CMFCVisualManager::AFX_BUTTON_STATE, BOOL, BOOL)>(&impl__DrawCustomizeButton_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect__HW4AFX_BUTTON_STATE_CMFCVisualManager__HH_Z)(this, p0, p1, p2, p3, p4, p5); }

extern "C" void OpenMFCOffice2003HighlightMenuColor();
COLORREF CMFCVisualManagerOffice2003::GetHighlightMenuItemColor() const { return reinterpret_cast<COLORREF (*)(const void*)>(&OpenMFCOffice2003HighlightMenuColor)(this); }

extern "C" void impl__ModifyGlobalColors_CMFCVisualManagerOffice2003__MEAAXXZ();
void CMFCVisualManagerOffice2003::ModifyGlobalColors() { return reinterpret_cast<void (*)(const void*)>(&impl__ModifyGlobalColors_CMFCVisualManagerOffice2003__MEAAXXZ)(this); }

extern "C" void impl__OnHighlightQuickCustomizeMenuButton_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__PEAVCMFCToolBarMenuButton__VCRect___Z();
void CMFCVisualManagerOffice2007::OnHighlightQuickCustomizeMenuButton(CDC * p0, CMFCToolBarMenuButton * p1, CRect p2) { return reinterpret_cast<void (*)(const void*, CDC *, CMFCToolBarMenuButton *, CRect)>(&impl__OnHighlightQuickCustomizeMenuButton_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__PEAVCMFCToolBarMenuButton__VCRect___Z)(this, p0, p1, p2); }

extern "C" void impl__OnDrawCaptionButtonIcon_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCCaptionButton__W4IMAGES_IDS_CMenuImages__HHVCPoint___Z();
void CMFCVisualManagerOffice2007::OnDrawCaptionButtonIcon(CDC * p0, CMFCCaptionButton * p1, CMenuImages::IMAGES_IDS p2, BOOL p3, BOOL p4, CPoint p5) { return reinterpret_cast<void (*)(const void*, CDC *, CMFCCaptionButton *, CMenuImages::IMAGES_IDS, BOOL, BOOL, CPoint)>(&impl__OnDrawCaptionButtonIcon_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCCaptionButton__W4IMAGES_IDS_CMenuImages__HHVCPoint___Z)(this, p0, p1, p2, p3, p4, p5); }

extern "C" void impl__CreateGripperBrush_CMFCVisualManagerOfficeXP__MEAAXXZ();
void CMFCVisualManagerOffice2007::CreateGripperBrush() { return reinterpret_cast<void (*)(const void*)>(&impl__CreateGripperBrush_CMFCVisualManagerOfficeXP__MEAAXXZ)(this); }

extern "C" void impl__ExtendMenuButton_CMFCVisualManagerOfficeXP__MEAAXPEAVCMFCToolBarMenuButton__AEAVCRect___Z();
void CMFCVisualManagerOffice2007::ExtendMenuButton(CMFCToolBarMenuButton * p0, CRect & p1) { return reinterpret_cast<void (*)(const void*, CMFCToolBarMenuButton *, CRect &)>(&impl__ExtendMenuButton_CMFCVisualManagerOfficeXP__MEAAXPEAVCMFCToolBarMenuButton__AEAVCRect___Z)(this, p0, p1); }

extern "C" void impl__GetWindowColor_CMFCVisualManagerOffice2003__MEBAKXZ();
COLORREF CMFCVisualManagerOffice2007::GetWindowColor() const { return reinterpret_cast<COLORREF (*)(const void*)>(&impl__GetWindowColor_CMFCVisualManagerOffice2003__MEBAKXZ)(this); }

extern "C" void impl__OnFillHighlightedArea_CMFCVisualManagerOffice2007__UEAAXPEAVCDC__VCRect__PEAVCBrush__PEAVCMFCToolBarButton___Z();
void CMFCVisualManagerOffice2007::OnFillHighlightedArea(CDC * p0, CRect p1, CBrush * p2, CMFCToolBarButton * p3) { return reinterpret_cast<void (*)(const void*, CDC *, CRect, CBrush *, CMFCToolBarButton *)>(&impl__OnFillHighlightedArea_CMFCVisualManagerOffice2007__UEAAXPEAVCDC__VCRect__PEAVCBrush__PEAVCMFCToolBarButton___Z)(this, p0, p1, p2, p3); }

extern "C" void impl__GetBaseThemeColor_CMFCVisualManagerOffice2003__UEAAKXZ();
COLORREF CMFCVisualManagerOffice2007::GetBaseThemeColor() { return reinterpret_cast<COLORREF (*)(const void*)>(&impl__GetBaseThemeColor_CMFCVisualManagerOffice2003__UEAAKXZ)(this); }

extern "C" void impl__DrawCustomizeButton_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect__HW4AFX_BUTTON_STATE_CMFCVisualManager__HH_Z();
void CMFCVisualManagerOffice2007::DrawCustomizeButton(CDC * p0, CRect p1, BOOL p2, CMFCVisualManager::AFX_BUTTON_STATE p3, BOOL p4, BOOL p5) { return reinterpret_cast<void (*)(const void*, CDC *, CRect, BOOL, CMFCVisualManager::AFX_BUTTON_STATE, BOOL, BOOL)>(&impl__DrawCustomizeButton_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect__HW4AFX_BUTTON_STATE_CMFCVisualManager__HH_Z)(this, p0, p1, p2, p3, p4, p5); }
COLORREF CMFCVisualManagerOffice2007::GetHighlightMenuItemColor() const { return reinterpret_cast<COLORREF (*)(const void*)>(&OpenMFCOffice2003HighlightMenuColor)(this); }

extern "C" void impl__ModifyGlobalColors_CMFCVisualManagerOffice2003__MEAAXXZ();
void CMFCVisualManagerOffice2007::ModifyGlobalColors() { return reinterpret_cast<void (*)(const void*)>(&impl__ModifyGlobalColors_CMFCVisualManagerOffice2003__MEAAXXZ)(this); }

extern "C" void impl__CleanUp_CMFCVisualManagerOffice2007__MEAAXXZ();
void CMFCVisualManagerOffice2007::CleanUp() { return reinterpret_cast<void (*)(const void*)>(&impl__CleanUp_CMFCVisualManagerOffice2007__MEAAXXZ)(this); }

extern "C" void impl__OnHighlightQuickCustomizeMenuButton_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__PEAVCMFCToolBarMenuButton__VCRect___Z();
void CMFCVisualManagerVS2005::OnHighlightQuickCustomizeMenuButton(CDC * p0, CMFCToolBarMenuButton * p1, CRect p2) { return reinterpret_cast<void (*)(const void*, CDC *, CMFCToolBarMenuButton *, CRect)>(&impl__OnHighlightQuickCustomizeMenuButton_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__PEAVCMFCToolBarMenuButton__VCRect___Z)(this, p0, p1, p2); }

extern "C" void impl__OnDrawCaptionButtonIcon_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCCaptionButton__W4IMAGES_IDS_CMenuImages__HHVCPoint___Z();
void CMFCVisualManagerVS2005::OnDrawCaptionButtonIcon(CDC * p0, CMFCCaptionButton * p1, CMenuImages::IMAGES_IDS p2, BOOL p3, BOOL p4, CPoint p5) { return reinterpret_cast<void (*)(const void*, CDC *, CMFCCaptionButton *, CMenuImages::IMAGES_IDS, BOOL, BOOL, CPoint)>(&impl__OnDrawCaptionButtonIcon_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCCaptionButton__W4IMAGES_IDS_CMenuImages__HHVCPoint___Z)(this, p0, p1, p2, p3, p4, p5); }

extern "C" void impl__CreateGripperBrush_CMFCVisualManagerOfficeXP__MEAAXXZ();
void CMFCVisualManagerVS2005::CreateGripperBrush() { return reinterpret_cast<void (*)(const void*)>(&impl__CreateGripperBrush_CMFCVisualManagerOfficeXP__MEAAXXZ)(this); }

extern "C" void impl__ExtendMenuButton_CMFCVisualManagerOfficeXP__MEAAXPEAVCMFCToolBarMenuButton__AEAVCRect___Z();
void CMFCVisualManagerVS2005::ExtendMenuButton(CMFCToolBarMenuButton * p0, CRect & p1) { return reinterpret_cast<void (*)(const void*, CMFCToolBarMenuButton *, CRect &)>(&impl__ExtendMenuButton_CMFCVisualManagerOfficeXP__MEAAXPEAVCMFCToolBarMenuButton__AEAVCRect___Z)(this, p0, p1); }

extern "C" void impl__GetWindowColor_CMFCVisualManagerOffice2003__MEBAKXZ();
COLORREF CMFCVisualManagerVS2005::GetWindowColor() const { return reinterpret_cast<COLORREF (*)(const void*)>(&impl__GetWindowColor_CMFCVisualManagerOffice2003__MEBAKXZ)(this); }

extern "C" void impl__OnFillHighlightedArea_CMFCVisualManagerVS2005__UEAAXPEAVCDC__VCRect__PEAVCBrush__PEAVCMFCToolBarButton___Z();
void CMFCVisualManagerVS2005::OnFillHighlightedArea(CDC * p0, CRect p1, CBrush * p2, CMFCToolBarButton * p3) { return reinterpret_cast<void (*)(const void*, CDC *, CRect, CBrush *, CMFCToolBarButton *)>(&impl__OnFillHighlightedArea_CMFCVisualManagerVS2005__UEAAXPEAVCDC__VCRect__PEAVCBrush__PEAVCMFCToolBarButton___Z)(this, p0, p1, p2, p3); }

extern "C" void impl__GetBaseThemeColor_CMFCVisualManagerOffice2003__UEAAKXZ();
COLORREF CMFCVisualManagerVS2005::GetBaseThemeColor() { return reinterpret_cast<COLORREF (*)(const void*)>(&impl__GetBaseThemeColor_CMFCVisualManagerOffice2003__UEAAKXZ)(this); }

extern "C" void impl__DrawCustomizeButton_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect__HW4AFX_BUTTON_STATE_CMFCVisualManager__HH_Z();
void CMFCVisualManagerVS2005::DrawCustomizeButton(CDC * p0, CRect p1, BOOL p2, CMFCVisualManager::AFX_BUTTON_STATE p3, BOOL p4, BOOL p5) { return reinterpret_cast<void (*)(const void*, CDC *, CRect, BOOL, CMFCVisualManager::AFX_BUTTON_STATE, BOOL, BOOL)>(&impl__DrawCustomizeButton_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect__HW4AFX_BUTTON_STATE_CMFCVisualManager__HH_Z)(this, p0, p1, p2, p3, p4, p5); }
COLORREF CMFCVisualManagerVS2005::GetHighlightMenuItemColor() const { return reinterpret_cast<COLORREF (*)(const void*)>(&OpenMFCOffice2003HighlightMenuColor)(this); }

extern "C" void impl__ModifyGlobalColors_CMFCVisualManagerOffice2003__MEAAXXZ();
void CMFCVisualManagerVS2005::ModifyGlobalColors() { return reinterpret_cast<void (*)(const void*)>(&impl__ModifyGlobalColors_CMFCVisualManagerOffice2003__MEAAXXZ)(this); }

extern "C" void impl__OnHighlightQuickCustomizeMenuButton_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCToolBarMenuButton__VCRect___Z();
void CMFCVisualManagerWindows::OnHighlightQuickCustomizeMenuButton(CDC * p0, CMFCToolBarMenuButton * p1, CRect p2) { return reinterpret_cast<void (*)(const void*, CDC *, CMFCToolBarMenuButton *, CRect)>(&impl__OnHighlightQuickCustomizeMenuButton_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCToolBarMenuButton__VCRect___Z)(this, p0, p1, p2); }

extern "C" void impl__OnDrawCaptionButtonIcon_CMFCVisualManagerWindows__UEAAXPEAVCDC__PEAVCMFCCaptionButton__W4IMAGES_IDS_CMenuImages__HHVCPoint___Z();
void CMFCVisualManagerWindows::OnDrawCaptionButtonIcon(CDC * p0, CMFCCaptionButton * p1, CMenuImages::IMAGES_IDS p2, BOOL p3, BOOL p4, CPoint p5) { return reinterpret_cast<void (*)(const void*, CDC *, CMFCCaptionButton *, CMenuImages::IMAGES_IDS, BOOL, BOOL, CPoint)>(&impl__OnDrawCaptionButtonIcon_CMFCVisualManagerWindows__UEAAXPEAVCDC__PEAVCMFCCaptionButton__W4IMAGES_IDS_CMenuImages__HHVCPoint___Z)(this, p0, p1, p2, p3, p4, p5); }

extern "C" void impl__CreateGripperBrush_CMFCVisualManagerOfficeXP__MEAAXXZ();
void CMFCVisualManagerWindows::CreateGripperBrush() { return reinterpret_cast<void (*)(const void*)>(&impl__CreateGripperBrush_CMFCVisualManagerOfficeXP__MEAAXXZ)(this); }

extern "C" void impl__ExtendMenuButton_CMFCVisualManagerOfficeXP__MEAAXPEAVCMFCToolBarMenuButton__AEAVCRect___Z();
void CMFCVisualManagerWindows::ExtendMenuButton(CMFCToolBarMenuButton * p0, CRect & p1) { return reinterpret_cast<void (*)(const void*, CMFCToolBarMenuButton *, CRect &)>(&impl__ExtendMenuButton_CMFCVisualManagerOfficeXP__MEAAXPEAVCMFCToolBarMenuButton__AEAVCRect___Z)(this, p0, p1); }

extern "C" void impl__GetWindowColor_CMFCVisualManagerOfficeXP__MEBAKXZ();
COLORREF CMFCVisualManagerWindows::GetWindowColor() const { return reinterpret_cast<COLORREF (*)(const void*)>(&impl__GetWindowColor_CMFCVisualManagerOfficeXP__MEBAKXZ)(this); }

extern "C" void impl__OnFillHighlightedArea_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__VCRect__PEAVCBrush__PEAVCMFCToolBarButton___Z();
void CMFCVisualManagerWindows::OnFillHighlightedArea(CDC * p0, CRect p1, CBrush * p2, CMFCToolBarButton * p3) { return reinterpret_cast<void (*)(const void*, CDC *, CRect, CBrush *, CMFCToolBarButton *)>(&impl__OnFillHighlightedArea_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__VCRect__PEAVCBrush__PEAVCMFCToolBarButton___Z)(this, p0, p1, p2, p3); }

extern "C" void impl__OnHighlightQuickCustomizeMenuButton_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCToolBarMenuButton__VCRect___Z();
void CMFCVisualManagerWindows7::OnHighlightQuickCustomizeMenuButton(CDC * p0, CMFCToolBarMenuButton * p1, CRect p2) { return reinterpret_cast<void (*)(const void*, CDC *, CMFCToolBarMenuButton *, CRect)>(&impl__OnHighlightQuickCustomizeMenuButton_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCToolBarMenuButton__VCRect___Z)(this, p0, p1, p2); }

extern "C" void impl__OnDrawCaptionButtonIcon_CMFCVisualManagerWindows__UEAAXPEAVCDC__PEAVCMFCCaptionButton__W4IMAGES_IDS_CMenuImages__HHVCPoint___Z();
void CMFCVisualManagerWindows7::OnDrawCaptionButtonIcon(CDC * p0, CMFCCaptionButton * p1, CMenuImages::IMAGES_IDS p2, BOOL p3, BOOL p4, CPoint p5) { return reinterpret_cast<void (*)(const void*, CDC *, CMFCCaptionButton *, CMenuImages::IMAGES_IDS, BOOL, BOOL, CPoint)>(&impl__OnDrawCaptionButtonIcon_CMFCVisualManagerWindows__UEAAXPEAVCDC__PEAVCMFCCaptionButton__W4IMAGES_IDS_CMenuImages__HHVCPoint___Z)(this, p0, p1, p2, p3, p4, p5); }

extern "C" void impl__CreateGripperBrush_CMFCVisualManagerOfficeXP__MEAAXXZ();
void CMFCVisualManagerWindows7::CreateGripperBrush() { return reinterpret_cast<void (*)(const void*)>(&impl__CreateGripperBrush_CMFCVisualManagerOfficeXP__MEAAXXZ)(this); }

extern "C" void impl__ExtendMenuButton_CMFCVisualManagerOfficeXP__MEAAXPEAVCMFCToolBarMenuButton__AEAVCRect___Z();
void CMFCVisualManagerWindows7::ExtendMenuButton(CMFCToolBarMenuButton * p0, CRect & p1) { return reinterpret_cast<void (*)(const void*, CMFCToolBarMenuButton *, CRect &)>(&impl__ExtendMenuButton_CMFCVisualManagerOfficeXP__MEAAXPEAVCMFCToolBarMenuButton__AEAVCRect___Z)(this, p0, p1); }

extern "C" void impl__GetWindowColor_CMFCVisualManagerOfficeXP__MEBAKXZ();
COLORREF CMFCVisualManagerWindows7::GetWindowColor() const { return reinterpret_cast<COLORREF (*)(const void*)>(&impl__GetWindowColor_CMFCVisualManagerOfficeXP__MEBAKXZ)(this); }

extern "C" void impl__OnFillHighlightedArea_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__VCRect__PEAVCBrush__PEAVCMFCToolBarButton___Z();
void CMFCVisualManagerWindows7::OnFillHighlightedArea(CDC * p0, CRect p1, CBrush * p2, CMFCToolBarButton * p3) { return reinterpret_cast<void (*)(const void*, CDC *, CRect, CBrush *, CMFCToolBarButton *)>(&impl__OnFillHighlightedArea_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__VCRect__PEAVCBrush__PEAVCMFCToolBarButton___Z)(this, p0, p1, p2, p3); }

extern "C" void impl__DrawSeparator_CMFCVisualManagerWindows7__UEAAXPEAVCDC__AEBVCRect__AEAVCPen__2H_Z();
void CMFCVisualManagerWindows7::DrawSeparator(CDC * p0, const CRect & p1, CPen & p2, CPen & p3, BOOL p4) { return reinterpret_cast<void (*)(const void*, CDC *, const CRect &, CPen &, CPen &, BOOL)>(&impl__DrawSeparator_CMFCVisualManagerWindows7__UEAAXPEAVCDC__AEBVCRect__AEAVCPen__2H_Z)(this, p0, p1, p2, p3, p4); }

extern "C" void impl__DrawNcBtn_CMFCVisualManagerWindows7__UEAAXPEAVCDC__AEBVCRect__IW4AFX_BUTTON_STATE_CMFCVisualManager__HHH_Z();
void CMFCVisualManagerWindows7::DrawNcBtn(CDC * p0, const CRect & p1, UINT p2, AFX_BUTTON_STATE p3, BOOL p4, BOOL p5, BOOL p6) { return reinterpret_cast<void (*)(const void*, CDC *, const CRect &, UINT, AFX_BUTTON_STATE, BOOL, BOOL, BOOL)>(&impl__DrawNcBtn_CMFCVisualManagerWindows7__UEAAXPEAVCDC__AEBVCRect__IW4AFX_BUTTON_STATE_CMFCVisualManager__HHH_Z)(this, p0, p1, p2, p3, p4, p5, p6); }

extern "C" void impl__DrawNcText_CMFCVisualManagerWindows7__UEAAXPEAVCDC__AEAVCRect__AEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__HHHHHK_Z();
void CMFCVisualManagerWindows7::DrawNcText(CDC * p0, CRect & p1, const CString & p2, BOOL p3, BOOL p4, BOOL p5, BOOL p6, int p7, COLORREF p8) { return reinterpret_cast<void (*)(const void*, CDC *, CRect &, const CString &, BOOL, BOOL, BOOL, BOOL, int, COLORREF)>(&impl__DrawNcText_CMFCVisualManagerWindows7__UEAAXPEAVCDC__AEAVCRect__AEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__HHHHHK_Z)(this, p0, p1, p2, p3, p4, p5, p6, p7, p8); }

extern "C" void impl__CleanUp_CMFCVisualManagerWindows7__UEAAXXZ();
void CMFCVisualManagerWindows7::CleanUp() { return reinterpret_cast<void (*)(const void*)>(&impl__CleanUp_CMFCVisualManagerWindows7__UEAAXXZ)(this); }

extern "C" void impl__OnDrawRadioButton_CMFCVisualManagerWindows7__UEAAXPEAVCDC__VCRect__HHHH_Z();
void CMFCVisualManagerWindows7::OnDrawRadioButton(CDC * p0, CRect p1, BOOL p2, BOOL p3, BOOL p4, BOOL p5) { return reinterpret_cast<void (*)(const void*, CDC *, CRect, BOOL, BOOL, BOOL, BOOL)>(&impl__OnDrawRadioButton_CMFCVisualManagerWindows7__UEAAXPEAVCDC__VCRect__HHHH_Z)(this, p0, p1, p2, p3, p4, p5); }
