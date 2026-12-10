// Complete retail primary vftables. Generated with vtgen.py; inline bodies
// below are decoded from the noted retail RVAs and afxvisualmanager*.h.
#include "openmfc/afxmfc.h"
#include <new>
#include <windows.h>
#include <uxtheme.h>
#include <dwmapi.h>
#include <cstring>
#ifndef MS_ABI
#define MS_ABI
#endif
extern "C" unsigned char impl__afxGlobalData__3UAFX_GLOBAL_DATA__A[720];
extern "C" void MS_ABI impl__Initialize_AFX_GLOBAL_DATA__QEAAXXZ(void*);
namespace {
template<class F> F slot(void* p, unsigned n) { return reinterpret_cast<F>((*static_cast<void***>(p))[n]); }
static void MS_ABI vm27d0() {} // 0x27d0: ret
static int MS_ABI vm71e0() { return 0; }
static int MS_ABI vm3a60() { return 1; }
static int MS_ABI vm5da20() { return 3; }
static int MS_ABI vmf3790() { return 2; }
static int MS_ABI vm1b6a30() { return 4; }
static int MS_ABI vm1bc260() { return 13; }
static int MS_ABI vm88a0() { return -1; }
static CSize* MS_ABI vm88e0(void*, CSize* r) { *r = CSize(0,0); return r; }
static void MS_ABI vm183f50(void* p, CDC* dc, void* button, CRect r, int state) {
    slot<void (MS_ABI*)(void*,CDC*,void*,CRect,int)>(p,35)(p,dc,button,r,state);
}
static COLORREF MS_ABI vm183f90(void* p, BOOL disabled) {
    return disabled ? slot<COLORREF (MS_ABI*)(void*)>(p,51)(p) : (COLORREF)-1;
}
static int MS_ABI vm183fb0(CMFCVisualManager* p) { return p->m_nMenuBorderSize; }
static CRect* MS_ABI vm183fc0(void*, CRect* r) { *r=CRect(2,1,0,2); return r; }
static int MS_ABI vm183fe0(CMFCVisualManager* p) { return p->m_bOfficeXPStyleMenus; }
static int MS_ABI vm190600(CMFCVisualManager* p) { return p->m_hThemeWindow != nullptr; }
static COLORREF MS_ABI vm190610(CMFCVisualManagerOffice2003* p) { return p->m_clrToolbarDisabled; }
static int MS_ABI vm190620(void* p, CDC* dc, CRect r, void* b, UINT state) {
    return slot<int (MS_ABI*)(void*,CDC*,CRect,void*,UINT)>(p,5)(p,dc,r,b,state);
}
static int MS_ABI vm190650(void* p, CDC* dc, CRect r, BOOL disabled, BOOL dropped, BOOL hi) {
    return slot<int (MS_ABI*)(void*,CDC*,CRect,BOOL,BOOL,BOOL)>(p,7)(p,dc,r,disabled,dropped,hi);
}
static int MS_ABI vm190690(void* p, CDC* dc, CRect r, BOOL disabled, BOOL dropped, BOOL hi) {
    return slot<int (MS_ABI*)(void*,CDC*,CRect,BOOL,BOOL,BOOL)>(p,8)(p,dc,r,disabled,dropped,hi);
}
static COLORREF MS_ABI vm1906d0(CMFCVisualManagerOffice2003* p) { return p->m_clrHighlightMenuItem; }
static COLORREF MS_ABI vme190(CMFCVisualManagerOfficeXP* p) { return p->m_clrHighlight; }
static BOOL vm2007Valid(CMFCVisualManagerOffice2007* p) {
    // Retail internal predicate RVA 0x198ce8.
    auto* data=impl__afxGlobalData__3UAFX_GLOBAL_DATA__A;
    if (!*reinterpret_cast<int*>(data)) { impl__Initialize_AFX_GLOBAL_DATA__QEAAXXZ(data); *reinterpret_cast<int*>(data)=1; }
    return *reinterpret_cast<int*>(data+0x288)>8 && !*reinterpret_cast<int*>(data+0x264) &&
           !*reinterpret_cast<int*>(data+0x260) && p->m_bLoaded;
}
static int MS_ABI vm198c40(CMFCVisualManagerOffice2007* p) { return vm2007Valid(p); }
static int MS_ABI vm198ce0(CMFCVisualManagerOffice2007* p) { return vm2007Valid(p); }
static int MS_ABI vm198bf0(CMFCVisualManagerOffice2007* p) { if (!vm2007Valid(p)) return FALSE; BOOL enabled=FALSE; ::DwmIsCompositionEnabled(&enabled); return !enabled; }
static void MS_ABI vm198c60(void*, CRect* r) { ::OffsetRect(reinterpret_cast<RECT*>(r),-3,0); }
static COLORREF MS_ABI vm198c80(CMFCVisualManagerOffice2007* p) {
    return vm2007Valid(p) ? p->m_clrToolBarBtnTextDisabled : ::GetSysColor(COLOR_GRAYTEXT);
}
static int MS_ABI vm198cb0(CMFCVisualManagerOffice2007* p) { return p->m_nType == 10 ? 0 : 13; }
static COLORREF MS_ABI vm198cd0(CMFCVisualManagerOffice2007* p, BOOL disabled) {
    return disabled ? p->m_clrRibbonCategoryTextDisabled : p->m_clrRibbonCategoryText;
}
static CRect* MS_ABI vm1b6a10(void*, CRect* r) { *r=CRect(4,2,0,2); return r; }
static int MS_ABI vm1b8950(CMFCVisualManagerWindows* p) { return !p->m_bOfficeStyleMenus; }
static int MS_ABI vm1b8960(CMFCVisualManagerWindows* p) { return p->m_bOfficeStyleMenus || p->m_hThemeMenu; }
static int MS_ABI vm1b8980(CMFCVisualManager* p) { return p->m_hThemeTab != nullptr; }
static int MS_ABI vm1b8990(CMFCVisualManagerWindows* p) { return p->m_bOfficeStyleMenus; }
}
extern "C" int impl__m_bRoundedAutohideButtons_CMFCVisualManagerVS2005__2HA;
static int MS_ABI vm1b4c10() { return impl__m_bRoundedAutohideButtons_CMFCVisualManagerVS2005__2HA; }

// Retail vftable of CMFCBaseVisualManager: mfc140u RVA 0x31c0b8, 13 slots.
extern "C" void impl__DrawCheckBox_CMFCBaseVisualManager__UEAAHPEAVCDC__VCRect__HHHH_Z();
extern "C" void impl__DrawComboBorder_CMFCBaseVisualManager__UEAAHPEAVCDC__VCRect__HHH_Z();
extern "C" void impl__DrawComboDropButton_CMFCBaseVisualManager__UEAAHPEAVCDC__VCRect__HHH_Z();
extern "C" void impl__DrawPushButton_CMFCBaseVisualManager__UEAAHPEAVCDC__VCRect__PEAVCMFCButton__I_Z();
extern "C" void impl__DrawRadioButton_CMFCBaseVisualManager__UEAAHPEAVCDC__VCRect__HHHH_Z();
extern "C" void impl__DrawStatusBarProgress_CMFCBaseVisualManager__UEAAHPEAVCDC__PEAVCMFCStatusBar__VCRect__HHKKKH_Z();
extern "C" void impl__FillReBarPane_CMFCBaseVisualManager__UEAAXPEAVCDC__PEAVCBasePane__VCRect___Z();
extern "C" void impl__GetRuntimeClass_CObject__UEBAPEAUCRuntimeClass__XZ();
extern "C" void impl__GetStandardWindowsTheme_CMFCBaseVisualManager__UEAA_AW4WinXpTheme_1_XZ();
extern "C" void MS_ABI impl___1CMFCBaseVisualManager__UEAA_XZ(void*);
static void* MS_ABI CMFCBaseVisualManager_DeletingDtor(void* p, unsigned int flags) { impl___1CMFCBaseVisualManager__UEAA_XZ(p); if (flags & 1) ::operator delete(p); return p; }
extern void* const g_retailVft_CMFCBaseVisualManager[13] = {
    (void*)&impl__GetRuntimeClass_CObject__UEBAPEAUCRuntimeClass__XZ,   // 0 +0x0 0x37a0
    (void*)&CMFCBaseVisualManager_DeletingDtor,   // 1 +0x8 CMFCBaseVisualManager::~CMFCBaseVisualManager() [vector deleting]
    (void*)&vm27d0,   // 2 +0x10 inline RVA 0x27d0 void CObject::Serialize(CArchive &)
    (void*)&vm27d0,   // 3 +0x18 inline RVA 0x27d0 void CObject::AssertValid() const
    (void*)&vm27d0,   // 4 +0x20 inline RVA 0x27d0 void CObject::Dump(CDumpContext &) const
    (void*)&impl__DrawPushButton_CMFCBaseVisualManager__UEAAHPEAVCDC__VCRect__PEAVCMFCButton__I_Z,   // 5 +0x28 0x18fa40
    (void*)&impl__DrawStatusBarProgress_CMFCBaseVisualManager__UEAAHPEAVCDC__PEAVCMFCStatusBar__VCRect__HHKKKH_Z,   // 6 +0x30 0x18fb40
    (void*)&impl__DrawComboDropButton_CMFCBaseVisualManager__UEAAHPEAVCDC__VCRect__HHH_Z,   // 7 +0x38 0x18fd20
    (void*)&impl__DrawComboBorder_CMFCBaseVisualManager__UEAAHPEAVCDC__VCRect__HHH_Z,   // 8 +0x40 0x18fd90
    (void*)&impl__FillReBarPane_CMFCBaseVisualManager__UEAAXPEAVCDC__PEAVCBasePane__VCRect___Z,   // 9 +0x48 0x18fe40
    (void*)&impl__DrawCheckBox_CMFCBaseVisualManager__UEAAHPEAVCDC__VCRect__HHHH_Z,   // 10 +0x50 0x190010
    (void*)&impl__DrawRadioButton_CMFCBaseVisualManager__UEAAHPEAVCDC__VCRect__HHHH_Z,   // 11 +0x58 0x1900e0
    (void*)&impl__GetStandardWindowsTheme_CMFCBaseVisualManager__UEAA_AW4WinXpTheme_1_XZ,   // 12 +0x60 0x190180
};

// Retail vftable of CMFCVisualManager: mfc140u RVA 0x31c128, 194 slots.
extern "C" void impl__DrawCheckBox_CMFCBaseVisualManager__UEAAHPEAVCDC__VCRect__HHHH_Z();
extern "C" void impl__DrawComboBorder_CMFCBaseVisualManager__UEAAHPEAVCDC__VCRect__HHH_Z();
extern "C" void impl__DrawComboDropButton_CMFCBaseVisualManager__UEAAHPEAVCDC__VCRect__HHH_Z();
extern "C" void impl__DrawPushButton_CMFCBaseVisualManager__UEAAHPEAVCDC__VCRect__PEAVCMFCButton__I_Z();
extern "C" void impl__DrawRadioButton_CMFCBaseVisualManager__UEAAHPEAVCDC__VCRect__HHHH_Z();
extern "C" void impl__DrawStatusBarProgress_CMFCBaseVisualManager__UEAAHPEAVCDC__PEAVCMFCStatusBar__VCRect__HHKKKH_Z();
extern "C" void impl__DrawTextOnGlass_CMFCVisualManager__UEAAHPEAVCDC__V__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__VCRect__KHK_Z();
extern "C" void impl__FillReBarPane_CMFCBaseVisualManager__UEAAXPEAVCDC__PEAVCBasePane__VCRect___Z();
extern "C" void impl__GetAutoHideButtonTextColor_CMFCVisualManager__UEAAKPEAVCMFCAutoHideButton___Z();
extern "C" void impl__GetCaptionBarTextColor_CMFCVisualManager__UEAAKPEAVCMFCCaptionBar___Z();
extern "C" void impl__GetHighlightedMenuItemTextColor_CMFCVisualManager__UEAAKPEAVCMFCToolBarMenuButton___Z();
extern "C" void impl__GetMenuItemTextColor_CMFCVisualManager__UEAAKPEAVCMFCToolBarMenuButton__HH_Z();
extern "C" void impl__GetNcBtnSize_CMFCVisualManager__UEBA_AVCSize__H_Z();
extern "C" void impl__GetPropertyGridGroupColor_CMFCVisualManager__UEAAKPEAVCMFCPropertyGridCtrl___Z();
extern "C" void impl__GetPropertyGridGroupTextColor_CMFCVisualManager__UEAAKPEAVCMFCPropertyGridCtrl___Z();
extern "C" void impl__GetRibbonEditBackgroundColor_CMFCVisualManager__UEAAKPEAVCMFCRibbonRichEditCtrl__HHH_Z();
extern "C" void impl__GetRibbonHyperlinkTextColor_CMFCVisualManager__UEAAKPEAVCMFCRibbonLinkCtrl___Z();
extern "C" void impl__GetRibbonSliderColors_CMFCVisualManager__UEAAXPEAVCMFCRibbonSlider__HHHAEAK1_Z();
extern "C" void impl__GetRibbonStatusBarTextColor_CMFCVisualManager__UEAAKPEAVCMFCRibbonStatusBar___Z();
extern "C" void impl__GetRuntimeClass_CMFCVisualManager__UEBAPEAUCRuntimeClass__XZ();
extern "C" void impl__GetShowAllMenuItemsHeight_CMFCVisualManager__UEAAHPEAVCDC__AEBVCSize___Z();
extern "C" void impl__GetSmartDockingBaseGuideColors_CMFCVisualManager__UEAAXAEAK0_Z();
extern "C" void impl__GetSmartDockingHighlightToneColor_CMFCVisualManager__UEAAKXZ();
extern "C" void impl__GetStandardWindowsTheme_CMFCBaseVisualManager__UEAA_AW4WinXpTheme_1_XZ();
extern "C" void impl__GetStatusBarPaneTextColor_CMFCVisualManager__UEAAKPEAVCMFCStatusBar__PEAVCMFCStatusBarPaneInfo___Z();
extern "C" void impl__GetTabFrameColors_CMFCVisualManager__UEAAXPEBVCMFCBaseTabCtrl__AEAK11111AEAPEAVCBrush__2_Z();
extern "C" void impl__GetToolTipInfo_CMFCVisualManager__UEAAHAEAVCMFCToolTipInfo__I_Z();
extern "C" void impl__GetToolbarButtonTextColor_CMFCVisualManager__UEAAKPEAVCMFCToolBarButton__W4AFX_BUTTON_STATE_1__Z();
extern "C" void impl__GetToolbarDisabledTextColor_CMFCVisualManager__UEAAKXZ();
extern "C" void impl__GetToolbarHighlightColor_CMFCVisualManager__UEAAKXZ();
extern "C" void impl__OnActivateApp_CMFCVisualManager__UEAAXPEAVCWnd__H_Z();
extern "C" void impl__OnDrawAutoHideButtonBorder_CMFCVisualManager__UEAAXPEAVCDC__VCRect__1PEAVCMFCAutoHideButton___Z();
extern "C" void impl__OnDrawBarGripper_CMFCVisualManager__UEAAXPEAVCDC__VCRect__HPEAVCBasePane___Z();
extern "C" void impl__OnDrawBrowseButton_CMFCVisualManager__UEAAHPEAVCDC__VCRect__PEAVCMFCEditBrowseCtrl__W4AFX_BUTTON_STATE_1_AEAK_Z();
extern "C" void impl__OnDrawButtonBorder_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCToolBarButton__VCRect__W4AFX_BUTTON_STATE_1__Z();
extern "C" void impl__OnDrawButtonSeparator_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCToolBarButton__VCRect__W4AFX_BUTTON_STATE_1_H_Z();
extern "C" void impl__OnDrawCaptionBarBorder_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCCaptionBar__VCRect__KH_Z();
extern "C" void impl__OnDrawCaptionBarButtonBorder_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCCaptionBar__VCRect__HHHHH_Z();
extern "C" void impl__OnDrawCaptionBarInfoArea_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCCaptionBar__VCRect___Z();
extern "C" void impl__OnDrawCaptionButton_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCCaptionButton__HHHHH_Z();
extern "C" void impl__OnDrawCheckBoxEx_CMFCVisualManager__UEAAXPEAVCDC__VCRect__HHHH_Z();
extern "C" void impl__OnDrawCheckBox_CMFCVisualManager__UEAAXPEAVCDC__VCRect__HHH_Z();
extern "C" void impl__OnDrawComboBorder_CMFCVisualManager__UEAAXPEAVCDC__VCRect__HHHPEAVCMFCToolBarComboBoxButton___Z();
extern "C" void impl__OnDrawComboDropButton_CMFCVisualManager__UEAAXPEAVCDC__VCRect__HHHPEAVCMFCToolBarComboBoxButton___Z();
extern "C" void impl__OnDrawControlBorder_CMFCVisualManager__UEAAXPEAVCWnd___Z();
extern "C" void impl__OnDrawDefaultRibbonImage_CMFCVisualManager__UEAAXPEAVCDC__VCRect__HHH_Z();
extern "C" void impl__OnDrawEditBorder_CMFCVisualManager__UEAAXPEAVCDC__VCRect__HHPEAVCMFCToolBarEditBoxButton___Z();
extern "C" void impl__OnDrawExpandingBox_CMFCVisualManager__UEAAXPEAVCDC__VCRect__HK_Z();
extern "C" void impl__OnDrawFloatingToolbarBorder_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCBaseToolBar__VCRect__2_Z();
extern "C" void impl__OnDrawHeaderCtrlBorder_CMFCVisualManager__UEAAXPEAVCMFCHeaderCtrl__PEAVCDC__AEAVCRect__HH_Z();
extern "C" void impl__OnDrawHeaderCtrlSortArrow_CMFCVisualManager__UEAAXPEAVCMFCHeaderCtrl__PEAVCDC__AEAVCRect__H_Z();
extern "C" void impl__OnDrawMenuArrowOnCustomizeList_CMFCVisualManager__UEAAXPEAVCDC__VCRect__H_Z();
extern "C" void impl__OnDrawMenuBorder_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCPopupMenu__VCRect___Z();
extern "C" void impl__OnDrawMenuCheck_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCToolBarMenuButton__VCRect__HH_Z();
extern "C" void impl__OnDrawMenuItemButton_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCToolBarMenuButton__VCRect__HH_Z();
extern "C" void impl__OnDrawMenuLabel_CMFCVisualManager__UEAAKPEAVCDC__VCRect___Z();
extern "C" void impl__OnDrawMenuResizeBar_CMFCVisualManager__UEAAXPEAVCDC__VCRect__H_Z();
extern "C" void impl__OnDrawMenuScrollButton_CMFCVisualManager__UEAAXPEAVCDC__VCRect__HHHH_Z();
extern "C" void impl__OnDrawMenuShadow_CMFCVisualManager__UEAAXPEAVCDC__AEBVCRect__1HHHPEAVCBitmap__2H_Z();
extern "C" void impl__OnDrawMenuSystemButton_CMFCVisualManager__UEAAXPEAVCDC__VCRect__IIH_Z();
extern "C" void impl__OnDrawMiniFrameBorder_CMFCVisualManager__UEAAXPEAVCDC__PEAVCPaneFrameWnd__VCRect__2_Z();
extern "C" void impl__OnDrawOutlookBarSplitter_CMFCVisualManager__UEAAXPEAVCDC__VCRect___Z();
extern "C" void impl__OnDrawOutlookPageButtonBorder_CMFCVisualManager__UEAAXPEAVCDC__AEAVCRect__HH_Z();
extern "C" void impl__OnDrawPaneBorder_CMFCVisualManager__UEAAXPEAVCDC__PEAVCBasePane__AEAVCRect___Z();
extern "C" void impl__OnDrawPaneCaption_CMFCVisualManager__UEAAKPEAVCDC__PEAVCDockablePane__HVCRect__2_Z();
extern "C" void impl__OnDrawPaneDivider_CMFCVisualManager__UEAAXPEAVCDC__PEAVCPaneDivider__VCRect__H_Z();
extern "C" void impl__OnDrawPopupWindowBorder_CMFCVisualManager__UEAAXPEAVCDC__VCRect___Z();
extern "C" void impl__OnDrawPopupWindowButtonBorder_CMFCVisualManager__UEAAXPEAVCDC__VCRect__PEAVCMFCDesktopAlertWndButton___Z();
extern "C" void impl__OnDrawPopupWindowCaption_CMFCVisualManager__UEAAKPEAVCDC__VCRect__PEAVCMFCDesktopAlertWnd___Z();
extern "C" void impl__OnDrawPropertySheetListItem_CMFCVisualManager__UEAAKPEAVCDC__PEAVCMFCPropertySheet__VCRect__HH_Z();
extern "C" void impl__OnDrawRibbonApplicationButton_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonButton___Z();
extern "C" void impl__OnDrawRibbonButtonBorder_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonButton___Z();
extern "C" void impl__OnDrawRibbonButtonsGroup_CMFCVisualManager__UEAAKPEAVCDC__PEAVCMFCRibbonButtonsGroup__VCRect___Z();
extern "C" void impl__OnDrawRibbonCaptionButton_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonCaptionButton___Z();
extern "C" void impl__OnDrawRibbonCaption_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonBar__VCRect__2_Z();
extern "C" void impl__OnDrawRibbonCategoryCaption_CMFCVisualManager__UEAAKPEAVCDC__PEAVCMFCRibbonContextCaption___Z();
extern "C" void impl__OnDrawRibbonCategoryScroll_CMFCVisualManager__UEAAXPEAVCDC__PEAVCRibbonCategoryScroll___Z();
extern "C" void impl__OnDrawRibbonCategoryTab_CMFCVisualManager__UEAAKPEAVCDC__PEAVCMFCRibbonTab__H_Z();
extern "C" void impl__OnDrawRibbonCategory_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonCategory__VCRect___Z();
extern "C" void impl__OnDrawRibbonCheckBoxOnList_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonCheckBox__VCRect__HH_Z();
extern "C" void impl__OnDrawRibbonColorPaletteBox_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonColorButton__PEAVCMFCRibbonGalleryIcon__KVCRect__HHHHH_Z();
extern "C" void impl__OnDrawRibbonDefaultPaneButtonContext_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonButton___Z();
extern "C" void impl__OnDrawRibbonDefaultPaneButtonIndicator_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonButton__VCRect__HH_Z();
extern "C" void impl__OnDrawRibbonDefaultPaneButton_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonButton___Z();
extern "C" void impl__OnDrawRibbonGalleryBorder_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonGallery__VCRect___Z();
extern "C" void impl__OnDrawRibbonGalleryButton_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonGalleryIcon___Z();
extern "C" void impl__OnDrawRibbonKeyTip_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonBaseElement__VCRect__V__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z();
extern "C" void impl__OnDrawRibbonLabel_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonLabel__VCRect___Z();
extern "C" void impl__OnDrawRibbonLaunchButton_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonLaunchButton__PEAVCMFCRibbonPanel___Z();
extern "C" void impl__OnDrawRibbonMainPanelButtonBorder_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonButton___Z();
extern "C" void impl__OnDrawRibbonMainPanelFrame_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonMainPanel__VCRect___Z();
extern "C" void impl__OnDrawRibbonMenuCheckFrame_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonButton__VCRect___Z();
extern "C" void impl__OnDrawRibbonPanelCaption_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonPanel__VCRect___Z();
extern "C" void impl__OnDrawRibbonPanel_CMFCVisualManager__UEAAKPEAVCDC__PEAVCMFCRibbonPanel__VCRect__2_Z();
extern "C" void impl__OnDrawRibbonProgressBar_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonProgressBar__VCRect__2H_Z();
extern "C" void impl__OnDrawRibbonQuickAccessToolBarSeparator_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonSeparator__VCRect___Z();
extern "C" void impl__OnDrawRibbonRecentFilesFrame_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonMainPanel__VCRect___Z();
extern "C" void impl__OnDrawRibbonSliderChannel_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonSlider__VCRect___Z();
extern "C" void impl__OnDrawRibbonSliderThumb_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonSlider__VCRect__HHH_Z();
extern "C" void impl__OnDrawRibbonSliderZoomButton_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonSlider__VCRect__HHHH_Z();
extern "C" void impl__OnDrawRibbonStatusBarPane_CMFCVisualManager__UEAAKPEAVCDC__PEAVCMFCRibbonStatusBar__PEAVCMFCRibbonStatusBarPane___Z();
extern "C" void impl__OnDrawRibbonTabsFrame_CMFCVisualManager__UEAAKPEAVCDC__PEAVCMFCRibbonBar__VCRect___Z();
extern "C" void impl__OnDrawScrollButtons_CMFCVisualManager__UEAAXPEAVCDC__AEBVCRect__HHH_Z();
extern "C" void impl__OnDrawSeparator_CMFCVisualManager__UEAAXPEAVCDC__PEAVCBasePane__VCRect__H_Z();
extern "C" void impl__OnDrawShowAllMenuItems_CMFCVisualManager__UEAAXPEAVCDC__VCRect__W4AFX_BUTTON_STATE_1__Z();
extern "C" void impl__OnDrawSpinButtons_CMFCVisualManager__UEAAXPEAVCDC__VCRect__HHPEAVCMFCSpinButtonCtrl___Z();
extern "C" void impl__OnDrawSplitterBorder_CMFCVisualManager__UEAAXPEAVCDC__PEAVCSplitterWndEx__VCRect___Z();
extern "C" void impl__OnDrawSplitterBox_CMFCVisualManager__UEAAXPEAVCDC__PEAVCSplitterWndEx__AEAVCRect___Z();
extern "C" void impl__OnDrawStatusBarPaneBorder_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCStatusBar__VCRect__II_Z();
extern "C" void impl__OnDrawStatusBarProgress_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCStatusBar__VCRect__HHKKKH_Z();
extern "C" void impl__OnDrawStatusBarSizeBox_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCStatusBar__VCRect___Z();
extern "C" void impl__OnDrawTabCloseButton_CMFCVisualManager__UEAAXPEAVCDC__VCRect__PEBVCMFCBaseTabCtrl__HHH_Z();
extern "C" void impl__OnDrawTabContent_CMFCVisualManager__UEAAXPEAVCDC__VCRect__HHPEBVCMFCBaseTabCtrl__K_Z();
extern "C" void impl__OnDrawTabResizeBar_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCBaseTabCtrl__HVCRect__PEAVCBrush__PEAVCPen___Z();
extern "C" void impl__OnDrawTab_CMFCVisualManager__UEAAXPEAVCDC__VCRect__HHPEBVCMFCBaseTabCtrl___Z();
extern "C" void impl__OnDrawTabsButtonBorder_CMFCVisualManager__UEAAXPEAVCDC__AEAVCRect__PEAVCMFCButton__IPEAVCMFCBaseTabCtrl___Z();
extern "C" void impl__OnDrawTask_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCTasksPaneTask__PEAVCImageList__HH_Z();
extern "C" void impl__OnDrawTasksGroupAreaBorder_CMFCVisualManager__UEAAXPEAVCDC__VCRect__HH_Z();
extern "C" void impl__OnDrawTasksGroupCaption_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCTasksPaneTaskGroup__HHH_Z();
extern "C" void impl__OnDrawTasksGroupIcon_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCTasksPaneTaskGroup__HHHH_Z();
extern "C" void impl__OnDrawTearOffCaption_CMFCVisualManager__UEAAXPEAVCDC__VCRect__H_Z();
extern "C" void impl__OnDrawToolBoxFrame_CMFCVisualManager__UEAAXPEAVCDC__AEBVCRect___Z();
extern "C" void impl__OnEraseMDIClientArea_CMFCVisualManager__UEAAHPEAVCDC__VCRect___Z();
extern "C" void impl__OnErasePopupWindowButton_CMFCVisualManager__UEAAXPEAVCDC__VCRect__PEAVCMFCDesktopAlertWndButton___Z();
extern "C" void impl__OnEraseTabsArea_CMFCVisualManager__UEAAXPEAVCDC__VCRect__PEBVCMFCBaseTabCtrl___Z();
extern "C" void impl__OnEraseTabsButton_CMFCVisualManager__UEAAXPEAVCDC__VCRect__PEAVCMFCButton__PEAVCMFCBaseTabCtrl___Z();
extern "C" void impl__OnEraseTabsFrame_CMFCVisualManager__UEAAHPEAVCDC__VCRect__PEBVCMFCBaseTabCtrl___Z();
extern "C" void impl__OnFillAutoHideButtonBackground_CMFCVisualManager__UEAAXPEAVCDC__VCRect__PEAVCMFCAutoHideButton___Z();
extern "C" void impl__OnFillBarBackground_CMFCVisualManager__UEAAXPEAVCDC__PEAVCBasePane__VCRect__2H_Z();
extern "C" void impl__OnFillButtonInterior_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCToolBarButton__VCRect__W4AFX_BUTTON_STATE_1__Z();
extern "C" void impl__OnFillCaptionBarButton_CMFCVisualManager__UEAAKPEAVCDC__PEAVCMFCCaptionBar__VCRect__HHHHH_Z();
extern "C" void impl__OnFillCommandsListBackground_CMFCVisualManager__UEAAKPEAVCDC__VCRect__H_Z();
extern "C" void impl__OnFillHeaderCtrlBackground_CMFCVisualManager__UEAAXPEAVCMFCHeaderCtrl__PEAVCDC__VCRect___Z();
extern "C" void impl__OnFillMiniFrameCaption_CMFCVisualManager__UEAAKPEAVCDC__VCRect__PEAVCPaneFrameWnd__H_Z();
extern "C" void impl__OnFillOutlookBarCaption_CMFCVisualManager__UEAAXPEAVCDC__VCRect__AEAK_Z();
extern "C" void impl__OnFillOutlookPageButton_CMFCVisualManager__UEAAXPEAVCDC__AEBVCRect__HHAEAK_Z();
extern "C" void impl__OnFillPopupWindowBackground_CMFCVisualManager__UEAAXPEAVCDC__VCRect___Z();
extern "C" void impl__OnFillRibbonButton_CMFCVisualManager__UEAAKPEAVCDC__PEAVCMFCRibbonButton___Z();
extern "C" void impl__OnFillRibbonEdit_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonRichEditCtrl__VCRect__HHHAEAK33_Z();
extern "C" void impl__OnFillRibbonMainPanelButton_CMFCVisualManager__UEAAKPEAVCDC__PEAVCMFCRibbonButton___Z();
extern "C" void impl__OnFillRibbonMenuFrame_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonMainPanel__VCRect___Z();
extern "C" void impl__OnFillRibbonQuickAccessToolBarPopup_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonPanelMenuBar__VCRect___Z();
extern "C" void impl__OnFillSplitterBackground_CMFCVisualManager__UEAAXPEAVCDC__PEAVCSplitterWndEx__VCRect___Z();
extern "C" void impl__OnFillTab_CMFCVisualManager__UEAAXPEAVCDC__VCRect__PEAVCBrush__HHPEBVCMFCBaseTabCtrl___Z();
extern "C" void impl__OnFillTasksGroupInterior_CMFCVisualManager__UEAAXPEAVCDC__VCRect__H_Z();
extern "C" void impl__OnFillTasksPaneBackground_CMFCVisualManager__UEAAXPEAVCDC__VCRect___Z();
extern "C" void impl__OnFillToolTip_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCToolTipCtrl__VCRect__AEAK3_Z();
extern "C" void impl__OnHighlightMenuItem_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCToolBarMenuButton__VCRect__AEAK_Z();
extern "C" void impl__OnHighlightRarelyUsedMenuItems_CMFCVisualManager__UEAAXPEAVCDC__VCRect___Z();
extern "C" void impl__OnNcActivate_CMFCVisualManager__UEAAHPEAVCWnd__H_Z();
extern "C" void impl__OnNcPaint_CMFCVisualManager__UEAAHPEAVCWnd__AEBVCObList__VCRect___Z();
extern "C" void impl__OnSetWindowRegion_CMFCVisualManager__UEAAHPEAVCWnd__VCSize___Z();
extern "C" void impl__OnUpdateSystemColors_CMFCVisualManager__UEAAXXZ();
extern "C" void impl__RibbonCategoryColorToRGB_CMFCVisualManager__UEAAKW4AFX_RibbonCategoryColor___Z();
extern "C" void MS_ABI impl___1CMFCVisualManager__UEAA_XZ(void*);
static void* MS_ABI CMFCVisualManager_DeletingDtor(void* p, unsigned int flags) { impl___1CMFCVisualManager__UEAA_XZ(p); if (flags & 1) ::operator delete(p); return p; }
extern void* const g_retailVft_CMFCVisualManager[194] = {
    (void*)&impl__GetRuntimeClass_CMFCVisualManager__UEBAPEAUCRuntimeClass__XZ,   // 0 +0x0 0x184020
    (void*)&CMFCVisualManager_DeletingDtor,   // 1 +0x8 CMFCVisualManager::~CMFCVisualManager() [vector deleting]
    (void*)&vm27d0,   // 2 +0x10 inline RVA 0x27d0 void CObject::Serialize(CArchive &)
    (void*)&vm27d0,   // 3 +0x18 inline RVA 0x27d0 void CObject::AssertValid() const
    (void*)&vm27d0,   // 4 +0x20 inline RVA 0x27d0 void CObject::Dump(CDumpContext &) const
    (void*)&impl__DrawPushButton_CMFCBaseVisualManager__UEAAHPEAVCDC__VCRect__PEAVCMFCButton__I_Z,   // 5 +0x28 0x18fa40
    (void*)&impl__DrawStatusBarProgress_CMFCBaseVisualManager__UEAAHPEAVCDC__PEAVCMFCStatusBar__VCRect__HHKKKH_Z,   // 6 +0x30 0x18fb40
    (void*)&impl__DrawComboDropButton_CMFCBaseVisualManager__UEAAHPEAVCDC__VCRect__HHH_Z,   // 7 +0x38 0x18fd20
    (void*)&impl__DrawComboBorder_CMFCBaseVisualManager__UEAAHPEAVCDC__VCRect__HHH_Z,   // 8 +0x40 0x18fd90
    (void*)&impl__FillReBarPane_CMFCBaseVisualManager__UEAAXPEAVCDC__PEAVCBasePane__VCRect___Z,   // 9 +0x48 0x18fe40
    (void*)&impl__DrawCheckBox_CMFCBaseVisualManager__UEAAHPEAVCDC__VCRect__HHHH_Z,   // 10 +0x50 0x190010
    (void*)&impl__DrawRadioButton_CMFCBaseVisualManager__UEAAHPEAVCDC__VCRect__HHHH_Z,   // 11 +0x58 0x1900e0
    (void*)&impl__GetStandardWindowsTheme_CMFCBaseVisualManager__UEAA_AW4WinXpTheme_1_XZ,   // 12 +0x60 0x190180
    (void*)&vm71e0,   // 13 +0x68 inline RVA 0x71e0 BOOL CMFCVisualManager::IsWindowsThemingSupported() const
    (void*)&impl__OnUpdateSystemColors_CMFCVisualManager__UEAAXXZ,   // 14 +0x70 0x27d0
    (void*)&impl__OnFillBarBackground_CMFCVisualManager__UEAAXPEAVCDC__PEAVCBasePane__VCRect__2H_Z,   // 15 +0x78 0x1845c0
    (void*)&impl__OnDrawPaneBorder_CMFCVisualManager__UEAAXPEAVCDC__PEAVCBasePane__AEAVCRect___Z,   // 16 +0x80 0x1847e0
    (void*)&impl__OnDrawMenuBorder_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCPopupMenu__VCRect___Z,   // 17 +0x88 0x184a50
    (void*)&impl__OnDrawMenuShadow_CMFCVisualManager__UEAAXPEAVCDC__AEBVCRect__1HHHPEAVCBitmap__2H_Z,   // 18 +0x90 0x184b30
    (void*)&impl__OnDrawBarGripper_CMFCVisualManager__UEAAXPEAVCDC__VCRect__HPEAVCBasePane___Z,   // 19 +0x98 0x184470
    (void*)&impl__OnDrawSeparator_CMFCVisualManager__UEAAXPEAVCDC__PEAVCBasePane__VCRect__H_Z,   // 20 +0xa0 0x185140
    (void*)&impl__OnDrawMenuLabel_CMFCVisualManager__UEAAKPEAVCDC__VCRect___Z,   // 21 +0xa8 0x185270
    (void*)&impl__OnDrawPaneCaption_CMFCVisualManager__UEAAKPEAVCDC__PEAVCDockablePane__HVCRect__2_Z,   // 22 +0xb0 0x185360
    (void*)&impl__OnDrawCaptionButton_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCCaptionButton__HHHHH_Z,   // 23 +0xb8 0x185450
    (void*)&impl__OnDrawMenuSystemButton_CMFCVisualManager__UEAAXPEAVCDC__VCRect__IIH_Z,   // 24 +0xc0 0x187890
    (void*)&impl__OnDrawStatusBarPaneBorder_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCStatusBar__VCRect__II_Z,   // 25 +0xc8 0x187ca0
    (void*)&impl__GetStatusBarPaneTextColor_CMFCVisualManager__UEAAKPEAVCMFCStatusBar__PEAVCMFCStatusBarPaneInfo___Z,   // 26 +0xd0 0x18b870
    (void*)&impl__OnDrawStatusBarProgress_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCStatusBar__VCRect__HHKKKH_Z,   // 27 +0xd8 0x1889b0
    (void*)&impl__OnDrawStatusBarSizeBox_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCStatusBar__VCRect___Z,   // 28 +0xe0 0x188e80
    (void*)&impl__OnDrawComboDropButton_CMFCVisualManager__UEAAXPEAVCDC__VCRect__HHHPEAVCMFCToolBarComboBoxButton___Z,   // 29 +0xe8 0x187910
    (void*)&impl__OnDrawComboBorder_CMFCVisualManager__UEAAXPEAVCDC__VCRect__HHHPEAVCMFCToolBarComboBoxButton___Z,   // 30 +0xf0 0x187b80
    (void*)&impl__OnDrawEditBorder_CMFCVisualManager__UEAAXPEAVCDC__VCRect__HHPEAVCMFCToolBarEditBoxButton___Z,   // 31 +0xf8 0x188ff0
    (void*)&impl__OnDrawTearOffCaption_CMFCVisualManager__UEAAXPEAVCDC__VCRect__H_Z,   // 32 +0x100 0x187660
    (void*)&impl__OnDrawMenuResizeBar_CMFCVisualManager__UEAAXPEAVCDC__VCRect__H_Z,   // 33 +0x108 0x187730
    (void*)&impl__OnDrawMenuScrollButton_CMFCVisualManager__UEAAXPEAVCDC__VCRect__HHHH_Z,   // 34 +0x110 0x187780
    (void*)&impl__OnFillButtonInterior_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCToolBarButton__VCRect__W4AFX_BUTTON_STATE_1__Z,   // 35 +0x118 0x184bb0
    (void*)&impl__OnDrawButtonBorder_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCToolBarButton__VCRect__W4AFX_BUTTON_STATE_1__Z,   // 36 +0x120 0x184ff0
    (void*)&impl__OnDrawButtonSeparator_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCToolBarButton__VCRect__W4AFX_BUTTON_STATE_1_H_Z,   // 37 +0x128 0x1850d0
    (void*)&impl__OnHighlightMenuItem_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCToolBarMenuButton__VCRect__AEAK_Z,   // 38 +0x130 0x184d60
    (void*)&impl__GetHighlightedMenuItemTextColor_CMFCVisualManager__UEAAKPEAVCMFCToolBarMenuButton___Z,   // 39 +0x138 0x184db0
    (void*)&vm71e0,   // 40 +0x140 inline RVA 0x71e0 BOOL CMFCVisualManager::IsHighlightWholeMenuItem()
    (void*)&impl__GetMenuItemTextColor_CMFCVisualManager__UEAAKPEAVCMFCToolBarMenuButton__HH_Z,   // 41 +0x148 0x18b7c0
    (void*)&impl__OnHighlightRarelyUsedMenuItems_CMFCVisualManager__UEAAXPEAVCDC__VCRect___Z,   // 42 +0x150 0x184e10
    (void*)&impl__OnDrawMenuCheck_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCToolBarMenuButton__VCRect__HH_Z,   // 43 +0x158 0x184ed0
    (void*)&impl__OnDrawMenuItemButton_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCToolBarMenuButton__VCRect__HH_Z,   // 44 +0x160 0x184f20
    (void*)&vm183f50,   // 45 +0x168 inline RVA 0x183f50 void CMFCVisualManager::OnFillMenuImageRect(CDC *, CMFCToolBarButton *, CRect, CMFCVisualManager::AFX_BUTTON_STATE)
    (void*)&vm71e0,   // 46 +0x170 inline RVA 0x71e0 BOOL CMFCVisualManager::IsOwnerDrawMenuCheck()
    (void*)&impl__GetToolbarButtonTextColor_CMFCVisualManager__UEAAKPEAVCMFCToolBarButton__W4AFX_BUTTON_STATE_1__Z,   // 47 +0x178 0x188220
    (void*)&vm88a0,   // 48 +0x180 inline RVA 0x88a0 COLORREF CMFCVisualManager::GetToolbarDisabledColor() const
    (void*)&vm71e0,   // 49 +0x188 inline RVA 0x71e0 BOOL CMFCVisualManager::IsToolbarRoundShape(CMFCToolBar *)
    (void*)&impl__GetToolbarHighlightColor_CMFCVisualManager__UEAAKXZ,   // 50 +0x190 0x184d00
    (void*)&impl__GetToolbarDisabledTextColor_CMFCVisualManager__UEAAKXZ,   // 51 +0x198 0x184d30
    (void*)&vm71e0,   // 52 +0x1a0 inline RVA 0x71e0 int CMFCVisualManager::GetDockingPaneCaptionExtraHeight() const
    (void*)&impl__GetCaptionBarTextColor_CMFCVisualManager__UEAAKPEAVCMFCCaptionBar___Z,   // 53 +0x1a8 0x1885a0
    (void*)&impl__OnDrawCaptionBarInfoArea_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCCaptionBar__VCRect___Z,   // 54 +0x1b0 0x188700
    (void*)&impl__OnDrawCaptionBarBorder_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCCaptionBar__VCRect__KH_Z,   // 55 +0x1b8 0x1885f0
    (void*)&impl__OnFillCaptionBarButton_CMFCVisualManager__UEAAKPEAVCDC__PEAVCMFCCaptionBar__VCRect__HHHHH_Z,   // 56 +0x1c0 0x188810
    (void*)&impl__OnDrawCaptionBarButtonBorder_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCCaptionBar__VCRect__HHHHH_Z,   // 57 +0x1c8 0x1888d0
    (void*)&impl__OnFillOutlookPageButton_CMFCVisualManager__UEAAXPEAVCDC__AEBVCRect__HHAEAK_Z,   // 58 +0x1d0 0x188380
    (void*)&impl__OnDrawOutlookPageButtonBorder_CMFCVisualManager__UEAAXPEAVCDC__AEAVCRect__HH_Z,   // 59 +0x1d8 0x188400
    (void*)&impl__OnDrawOutlookBarSplitter_CMFCVisualManager__UEAAXPEAVCDC__VCRect___Z,   // 60 +0x1e0 0x18ae30
    (void*)&impl__OnFillOutlookBarCaption_CMFCVisualManager__UEAAXPEAVCDC__VCRect__AEAK_Z,   // 61 +0x1e8 0x18aee0
    (void*)&impl__OnEraseTabsArea_CMFCVisualManager__UEAAXPEAVCDC__VCRect__PEBVCMFCBaseTabCtrl___Z,   // 62 +0x1f0 0x185680
    (void*)&impl__OnDrawTab_CMFCVisualManager__UEAAXPEAVCDC__VCRect__HHPEBVCMFCBaseTabCtrl___Z,   // 63 +0x1f8 0x1856d0
    (void*)&impl__OnFillTab_CMFCVisualManager__UEAAXPEAVCDC__VCRect__PEAVCBrush__HHPEBVCMFCBaseTabCtrl___Z,   // 64 +0x200 0x186b00
    (void*)&impl__OnDrawTabContent_CMFCVisualManager__UEAAXPEAVCDC__VCRect__HHPEBVCMFCBaseTabCtrl__K_Z,   // 65 +0x208 0x186c80
    (void*)&impl__OnDrawTabCloseButton_CMFCVisualManager__UEAAXPEAVCDC__VCRect__PEBVCMFCBaseTabCtrl__HHH_Z,   // 66 +0x210 0x187040
    (void*)&impl__OnEraseTabsButton_CMFCVisualManager__UEAAXPEAVCDC__VCRect__PEAVCMFCButton__PEAVCMFCBaseTabCtrl___Z,   // 67 +0x218 0x185680
    (void*)&impl__OnDrawTabsButtonBorder_CMFCVisualManager__UEAAXPEAVCDC__AEAVCRect__PEAVCMFCButton__IPEAVCMFCBaseTabCtrl___Z,   // 68 +0x220 0x187170
    (void*)&impl__GetTabFrameColors_CMFCVisualManager__UEAAXPEBVCMFCBaseTabCtrl__AEAK11111AEAPEAVCBrush__2_Z,   // 69 +0x228 0x18a9d0
    (void*)&impl__OnEraseTabsFrame_CMFCVisualManager__UEAAHPEAVCDC__VCRect__PEBVCMFCBaseTabCtrl___Z,   // 70 +0x230 0x186c10
    (void*)&vm71e0,   // 71 +0x238 inline RVA 0x71e0 BOOL CMFCVisualManager::IsHighlightOneNoteTabs() const
    (void*)&vm71e0,   // 72 +0x240 inline RVA 0x71e0 BOOL CMFCVisualManager::AlwaysHighlight3DTabs() const
    (void*)&vm88a0,   // 73 +0x248 inline RVA 0x88a0 COLORREF CMFCVisualManager::GetTabTextColor(const CMFCBaseTabCtrl *, int, BOOL)
    (void*)&vm71e0,   // 74 +0x250 inline RVA 0x71e0 int CMFCVisualManager::GetTabHorzMargin(const CMFCBaseTabCtrl *)
    (void*)&impl__OnDrawTabResizeBar_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCBaseTabCtrl__HVCRect__PEAVCBrush__PEAVCPen___Z,   // 75 +0x258 0x187280
    (void*)&vm27d0,   // 76 +0x260 inline RVA 0x27d0 void CMFCVisualManager::AdjustTabTextRect(CRect &)
    (void*)&vm88a0,   // 77 +0x268 inline RVA 0x88a0 int CMFCVisualManager::GetMDITabsBordersSize()
    (void*)&vm88a0,   // 78 +0x270 inline RVA 0x88a0 int CMFCVisualManager::GetDockingTabsBordersSize()
    (void*)&vm3a60,   // 79 +0x278 inline RVA 0x3a60 BOOL CMFCVisualManager::IsDockingTabHasBorder()
    (void*)&impl__OnFillCommandsListBackground_CMFCVisualManager__UEAAKPEAVCDC__VCRect__H_Z,   // 80 +0x280 0x187320
    (void*)&impl__OnDrawMenuArrowOnCustomizeList_CMFCVisualManager__UEAAXPEAVCDC__VCRect__H_Z,   // 81 +0x288 0x1874a0
    (void*)&vm88e0,   // 82 +0x290 inline RVA 0x88e0 CSize CMFCVisualManager::GetButtonExtraBorder() const
    (void*)&vm88e0,   // 83 +0x298 inline RVA 0x88e0 CSize CMFCVisualManager::GetCaptionButtonExtraBorder() const
    (void*)&impl__OnFillMiniFrameCaption_CMFCVisualManager__UEAAKPEAVCDC__VCRect__PEAVCPaneFrameWnd__H_Z,   // 84 +0x2a0 0x187d80
    (void*)&impl__OnDrawMiniFrameBorder_CMFCVisualManager__UEAAXPEAVCDC__PEAVCPaneFrameWnd__VCRect__2_Z,   // 85 +0x2a8 0x187eb0
    (void*)&impl__OnDrawFloatingToolbarBorder_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCBaseToolBar__VCRect__2_Z,   // 86 +0x2b0 0x1880e0
    (void*)&impl__OnFillHeaderCtrlBackground_CMFCVisualManager__UEAAXPEAVCMFCHeaderCtrl__PEAVCDC__VCRect___Z,   // 87 +0x2b8 0x188c40
    (void*)&impl__OnDrawHeaderCtrlBorder_CMFCVisualManager__UEAAXPEAVCMFCHeaderCtrl__PEAVCDC__AEAVCRect__HH_Z,   // 88 +0x2c0 0x188cc0
    (void*)&impl__OnDrawHeaderCtrlSortArrow_CMFCVisualManager__UEAAXPEAVCMFCHeaderCtrl__PEAVCDC__AEAVCRect__H_Z,   // 89 +0x2c8 0x188e40
    (void*)&impl__OnDrawPropertySheetListItem_CMFCVisualManager__UEAAKPEAVCDC__PEAVCMFCPropertySheet__VCRect__HH_Z,   // 90 +0x2d0 0x18f2f0
    (void*)&impl__OnFillTasksPaneBackground_CMFCVisualManager__UEAAXPEAVCDC__VCRect___Z,   // 91 +0x2d8 0x189020
    (void*)&impl__OnDrawTasksGroupCaption_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCTasksPaneTaskGroup__HHH_Z,   // 92 +0x2e0 0x189070
    (void*)&impl__OnDrawTasksGroupIcon_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCTasksPaneTaskGroup__HHHH_Z,   // 93 +0x2e8 0x189520
    (void*)&impl__OnFillTasksGroupInterior_CMFCVisualManager__UEAAXPEAVCDC__VCRect__H_Z,   // 94 +0x2f0 0x27d0
    (void*)&impl__OnDrawTasksGroupAreaBorder_CMFCVisualManager__UEAAXPEAVCDC__VCRect__HH_Z,   // 95 +0x2f8 0x1895f0
    (void*)&impl__OnDrawTask_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCTasksPaneTask__PEAVCImageList__HH_Z,   // 96 +0x300 0x1896e0
    (void*)&impl__OnDrawScrollButtons_CMFCVisualManager__UEAAXPEAVCDC__AEBVCRect__HHH_Z,   // 97 +0x308 0x189b00
    (void*)&impl__OnDrawToolBoxFrame_CMFCVisualManager__UEAAXPEAVCDC__AEBVCRect___Z,   // 98 +0x310 0x189c50
    (void*)&impl__OnDrawPaneDivider_CMFCVisualManager__UEAAXPEAVCDC__PEAVCPaneDivider__VCRect__H_Z,   // 99 +0x318 0x189cd0
    (void*)&impl__OnDrawExpandingBox_CMFCVisualManager__UEAAXPEAVCDC__VCRect__HK_Z,   // 100 +0x320 0x18a6d0
    (void*)&impl__GetPropertyGridGroupColor_CMFCVisualManager__UEAAKPEAVCMFCPropertyGridCtrl___Z,   // 101 +0x328 0x18b700
    (void*)&impl__GetPropertyGridGroupTextColor_CMFCVisualManager__UEAAKPEAVCMFCPropertyGridCtrl___Z,   // 102 +0x330 0x18b760
    (void*)&impl__OnDrawSplitterBorder_CMFCVisualManager__UEAAXPEAVCDC__PEAVCSplitterWndEx__VCRect___Z,   // 103 +0x338 0x189e70
    (void*)&impl__OnDrawSplitterBox_CMFCVisualManager__UEAAXPEAVCDC__PEAVCSplitterWndEx__AEAVCRect___Z,   // 104 +0x340 0x189f60
    (void*)&impl__OnFillSplitterBackground_CMFCVisualManager__UEAAXPEAVCDC__PEAVCSplitterWndEx__VCRect___Z,   // 105 +0x348 0x189fe0
    (void*)&impl__OnDrawCheckBox_CMFCVisualManager__UEAAXPEAVCDC__VCRect__HHH_Z,   // 106 +0x350 0x18a030
    (void*)&impl__OnDrawCheckBoxEx_CMFCVisualManager__UEAAXPEAVCDC__VCRect__HHHH_Z,   // 107 +0x358 0x18a090
    (void*)&impl__OnDrawControlBorder_CMFCVisualManager__UEAAXPEAVCWnd___Z,   // 108 +0x360 0x18a7f0
    (void*)&vm71e0,   // 109 +0x368 inline RVA 0x71e0 BOOL CMFCVisualManager::HasOverlappedAutoHideButtons() const
    (void*)&impl__OnFillAutoHideButtonBackground_CMFCVisualManager__UEAAXPEAVCDC__VCRect__PEAVCMFCAutoHideButton___Z,   // 110 +0x370 0x185680
    (void*)&impl__OnDrawAutoHideButtonBorder_CMFCVisualManager__UEAAXPEAVCDC__VCRect__1PEAVCMFCAutoHideButton___Z,   // 111 +0x378 0x18ad00
    (void*)&impl__GetAutoHideButtonTextColor_CMFCVisualManager__UEAAKPEAVCMFCAutoHideButton___Z,   // 112 +0x380 0x18ae00
    (void*)&impl__OnDrawBrowseButton_CMFCVisualManager__UEAAHPEAVCDC__VCRect__PEAVCMFCEditBrowseCtrl__W4AFX_BUTTON_STATE_1_AEAK_Z,   // 113 +0x388 0x18af60
    (void*)&impl__OnDrawSpinButtons_CMFCVisualManager__UEAAXPEAVCDC__VCRect__HHPEAVCMFCSpinButtonCtrl___Z,   // 114 +0x390 0x18a360
    (void*)&vm71e0,   // 115 +0x398 inline RVA 0x71e0 BOOL CMFCVisualManager::DrawPushButtonWinXP(CDC *, CRect, CMFCButton *, UINT)
    (void*)&vm71e0,   // 116 +0x3a0 inline RVA 0x71e0 BOOL CMFCVisualManager::DrawComboDropButtonWinXP(CDC *, CRect, BOOL, BOOL, BOOL)
    (void*)&vm71e0,   // 117 +0x3a8 inline RVA 0x71e0 BOOL CMFCVisualManager::DrawComboBorderWinXP(CDC *, CRect, BOOL, BOOL, BOOL)
    (void*)&impl__GetSmartDockingBaseGuideColors_CMFCVisualManager__UEAAXAEAK0_Z,   // 118 +0x3b0 0x18b080
    (void*)&impl__GetSmartDockingHighlightToneColor_CMFCVisualManager__UEAAKXZ,   // 119 +0x3b8 0x18b0f0
    (void*)&vm3a60,   // 120 +0x3c0 inline RVA 0x3a60 AFX_SMARTDOCK_THEME CMFCVisualManager::GetSmartDockingTheme()
    (void*)&impl__OnFillPopupWindowBackground_CMFCVisualManager__UEAAXPEAVCDC__VCRect___Z,   // 121 +0x3c8 0x185680
    (void*)&impl__OnDrawPopupWindowBorder_CMFCVisualManager__UEAAXPEAVCDC__VCRect___Z,   // 122 +0x3d0 0x18b120
    (void*)&impl__OnDrawPopupWindowCaption_CMFCVisualManager__UEAAKPEAVCDC__VCRect__PEAVCMFCDesktopAlertWnd___Z,   // 123 +0x3d8 0x18b200
    (void*)&impl__OnErasePopupWindowButton_CMFCVisualManager__UEAAXPEAVCDC__VCRect__PEAVCMFCDesktopAlertWndButton___Z,   // 124 +0x3e0 0x18b2a0
    (void*)&impl__OnDrawPopupWindowButtonBorder_CMFCVisualManager__UEAAXPEAVCDC__VCRect__PEAVCMFCDesktopAlertWndButton___Z,   // 125 +0x3e8 0x18b3a0
    (void*)&vm71e0,   // 126 +0x3f0 inline RVA 0x71e0 BOOL CMFCVisualManager::IsDefaultWinXPPopupButton(CMFCDesktopAlertWndButton *) const
    (void*)&vm71e0,   // 127 +0x3f8 inline RVA 0x71e0 BOOL CMFCVisualManager::IsOwnerDrawCaption()
    (void*)&impl__OnSetWindowRegion_CMFCVisualManager__UEAAHPEAVCWnd__VCSize___Z,   // 128 +0x400 0x18ede0
    (void*)&impl__OnActivateApp_CMFCVisualManager__UEAAXPEAVCWnd__H_Z,   // 129 +0x408 0x27d0
    (void*)&impl__OnNcPaint_CMFCVisualManager__UEAAHPEAVCWnd__AEBVCObList__VCRect___Z,   // 130 +0x410 0x71e0
    (void*)&impl__OnNcActivate_CMFCVisualManager__UEAAHPEAVCWnd__H_Z,   // 131 +0x418 0x71e0
    (void*)&impl__GetNcBtnSize_CMFCVisualManager__UEBA_AVCSize__H_Z,   // 132 +0x420 0x88e0
    (void*)&impl__OnDrawRibbonTabsFrame_CMFCVisualManager__UEAAKPEAVCDC__PEAVCMFCRibbonBar__VCRect___Z,   // 133 +0x428 0x18c0b0
    (void*)&impl__OnDrawRibbonApplicationButton_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonButton___Z,   // 134 +0x430 0x18bf20
    (void*)&impl__OnDrawRibbonCategory_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonCategory__VCRect___Z,   // 135 +0x438 0x18c170
    (void*)&impl__OnDrawRibbonCategoryTab_CMFCVisualManager__UEAAKPEAVCDC__PEAVCMFCRibbonTab__H_Z,   // 136 +0x440 0x18c4f0
    (void*)&impl__OnDrawRibbonCategoryScroll_CMFCVisualManager__UEAAXPEAVCDC__PEAVCRibbonCategoryScroll___Z,   // 137 +0x448 0x18c340
    (void*)&impl__OnDrawRibbonPanel_CMFCVisualManager__UEAAKPEAVCDC__PEAVCMFCRibbonPanel__VCRect__2_Z,   // 138 +0x450 0x18c960
    (void*)&impl__OnDrawRibbonPanelCaption_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonPanel__VCRect___Z,   // 139 +0x458 0x18cb30
    (void*)&impl__OnDrawRibbonLaunchButton_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonLaunchButton__PEAVCMFCRibbonPanel___Z,   // 140 +0x460 0x18cce0
    (void*)&impl__OnDrawRibbonDefaultPaneButton_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonButton___Z,   // 141 +0x468 0x18cdd0
    (void*)&impl__OnDrawRibbonDefaultPaneButtonContext_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonButton___Z,   // 142 +0x470 0x18ce50
    (void*)&impl__OnDrawRibbonDefaultPaneButtonIndicator_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonButton__VCRect__HH_Z,   // 143 +0x478 0x18cf30
    (void*)&impl__OnFillRibbonButton_CMFCVisualManager__UEAAKPEAVCDC__PEAVCMFCRibbonButton___Z,   // 144 +0x480 0x18d090
    (void*)&impl__OnFillRibbonEdit_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonRichEditCtrl__VCRect__HHHAEAK33_Z,   // 145 +0x488 0x18d3e0
    (void*)&impl__OnDrawRibbonButtonBorder_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonButton___Z,   // 146 +0x490 0x18d560
    (void*)&impl__OnDrawRibbonMenuCheckFrame_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonButton__VCRect___Z,   // 147 +0x498 0x18d8e0
    (void*)&impl__OnFillRibbonMainPanelButton_CMFCVisualManager__UEAAKPEAVCDC__PEAVCMFCRibbonButton___Z,   // 148 +0x4a0 0x18d3a0
    (void*)&impl__OnDrawRibbonMainPanelButtonBorder_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonButton___Z,   // 149 +0x4a8 0x18d3c0
    (void*)&impl__OnDrawRibbonCaption_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonBar__VCRect__2_Z,   // 150 +0x4b0 0x18b8f0
    (void*)&vm71e0,   // 151 +0x4b8 inline RVA 0x71e0 int CMFCVisualManager::GetRibbonQuickAccessToolBarChevronOffset()
    (void*)&vm71e0,   // 152 +0x4c0 inline RVA 0x71e0 int CMFCVisualManager::GetRibbonQuickAccessToolBarRightMargin()
    (void*)&vm183f90,   // 153 +0x4c8 inline RVA 0x183f90 COLORREF CMFCVisualManager::GetRibbonQuickAccessToolBarTextColor(BOOL)
    (void*)&impl__OnDrawRibbonCaptionButton_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonCaptionButton___Z,   // 154 +0x4d0 0x18bc50
    (void*)&impl__OnDrawRibbonButtonsGroup_CMFCVisualManager__UEAAKPEAVCDC__PEAVCMFCRibbonButtonsGroup__VCRect___Z,   // 155 +0x4d8 0x88a0
    (void*)&impl__OnDrawDefaultRibbonImage_CMFCVisualManager__UEAAXPEAVCDC__VCRect__HHH_Z,   // 156 +0x4e0 0x18bd30
    (void*)&impl__OnDrawRibbonMainPanelFrame_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonMainPanel__VCRect___Z,   // 157 +0x4e8 0x18d990
    (void*)&impl__OnFillRibbonMenuFrame_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonMainPanel__VCRect___Z,   // 158 +0x4f0 0x18da70
    (void*)&impl__OnDrawRibbonRecentFilesFrame_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonMainPanel__VCRect___Z,   // 159 +0x4f8 0x18dac0
    (void*)&impl__OnDrawRibbonLabel_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonLabel__VCRect___Z,   // 160 +0x500 0x27d0
    (void*)&impl__OnDrawRibbonGalleryButton_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonGalleryIcon___Z,   // 161 +0x508 0x18db80
    (void*)&impl__OnDrawRibbonGalleryBorder_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonGallery__VCRect___Z,   // 162 +0x510 0x18dbe0
    (void*)&impl__RibbonCategoryColorToRGB_CMFCVisualManager__UEAAKW4AFX_RibbonCategoryColor___Z,   // 163 +0x518 0x18dc60
    (void*)&impl__OnDrawRibbonCategoryCaption_CMFCVisualManager__UEAAKPEAVCDC__PEAVCMFCRibbonContextCaption___Z,   // 164 +0x520 0x18dd80
    (void*)&impl__OnDrawRibbonStatusBarPane_CMFCVisualManager__UEAAKPEAVCDC__PEAVCMFCRibbonStatusBar__PEAVCMFCRibbonStatusBarPane___Z,   // 165 +0x528 0x18de40
    (void*)&impl__GetRibbonSliderColors_CMFCVisualManager__UEAAXPEAVCMFCRibbonSlider__HHHAEAK1_Z,   // 166 +0x530 0x18dfa0
    (void*)&impl__OnDrawRibbonSliderZoomButton_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonSlider__VCRect__HHHH_Z,   // 167 +0x538 0x18e0a0
    (void*)&impl__OnDrawRibbonSliderChannel_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonSlider__VCRect___Z,   // 168 +0x540 0x18e270
    (void*)&impl__OnDrawRibbonSliderThumb_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonSlider__VCRect__HHH_Z,   // 169 +0x548 0x18e350
    (void*)&impl__OnDrawRibbonProgressBar_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonProgressBar__VCRect__2H_Z,   // 170 +0x550 0x18e510
    (void*)&impl__OnFillRibbonQuickAccessToolBarPopup_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonPanelMenuBar__VCRect___Z,   // 171 +0x558 0x18e670
    (void*)&vm183fb0,   // 172 +0x560 inline RVA 0x183fb0 int CMFCVisualManager::GetRibbonPopupBorderSize(const CMFCRibbonPanelMenu *) const
    (void*)&impl__OnDrawRibbonQuickAccessToolBarSeparator_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonSeparator__VCRect___Z,   // 173 +0x568 0x18e6c0
    (void*)&vm71e0,   // 174 +0x570 inline RVA 0x71e0 BOOL CMFCVisualManager::IsLayeredRibbonKeyTip() const
    (void*)&impl__OnDrawRibbonKeyTip_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonBaseElement__VCRect__V__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z,   // 175 +0x578 0x18e790
    (void*)&impl__OnDrawRibbonCheckBoxOnList_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonCheckBox__VCRect__HH_Z,   // 176 +0x580 0x18e990
    (void*)&impl__GetRibbonHyperlinkTextColor_CMFCVisualManager__UEAAKPEAVCMFCRibbonLinkCtrl___Z,   // 177 +0x588 0x18ea20
    (void*)&impl__GetRibbonStatusBarTextColor_CMFCVisualManager__UEAAKPEAVCMFCRibbonStatusBar___Z,   // 178 +0x590 0x18ae00
    (void*)&impl__GetRibbonEditBackgroundColor_CMFCVisualManager__UEAAKPEAVCMFCRibbonRichEditCtrl__HHH_Z,   // 179 +0x598 0x18ead0
    (void*)&impl__OnDrawRibbonColorPaletteBox_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonColorButton__PEAVCMFCRibbonGalleryIcon__KVCRect__HHHHH_Z,   // 180 +0x5a0 0x18eb30
    (void*)&impl__DrawTextOnGlass_CMFCVisualManager__UEAAHPEAVCDC__V__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__VCRect__KHK_Z,   // 181 +0x5a8 0x18f1d0
    (void*)&impl__OnEraseMDIClientArea_CMFCVisualManager__UEAAHPEAVCDC__VCRect___Z,   // 182 +0x5b0 0x71e0
    (void*)&impl__GetToolTipInfo_CMFCVisualManager__UEAAHAEAVCMFCToolTipInfo__I_Z,   // 183 +0x5b8 0x18f0c0
    (void*)&impl__OnFillToolTip_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCToolTipCtrl__VCRect__AEAK3_Z,   // 184 +0x5c0 0x18f100
    (void*)&vmf3790,   // 185 +0x5c8 inline RVA 0xf3790 int CMFCVisualManager::GetMenuImageMargin() const
    (void*)&vm3a60,   // 186 +0x5d0 inline RVA 0x3a60 int CMFCVisualManager::GetPopupMenuGap() const
    (void*)&vm183fc0,   // 187 +0x5d8 inline RVA 0x183fc0 CRect CMFCVisualManager::GetMenuImageFrameOffset() const
    (void*)&vmf3790,   // 188 +0x5e0 inline RVA 0xf3790 int CMFCVisualManager::GetToolBarCustomizeButtonMargin() const
    (void*)&vm3a60,   // 189 +0x5e8 inline RVA 0x3a60 BOOL CMFCVisualManager::IsOffsetPressedButton() const
    (void*)&vm183fe0,   // 190 +0x5f0 inline RVA 0x183fe0 BOOL CMFCVisualManager::IsOfficeXPStyleMenus() const
    (void*)&vm183fb0,   // 191 +0x5f8 inline RVA 0x183fb0 int CMFCVisualManager::GetPopupMenuBorderSize() const
    (void*)&impl__GetShowAllMenuItemsHeight_CMFCVisualManager__UEAAHPEAVCDC__AEBVCSize___Z,   // 192 +0x600 0x18a9b0
    (void*)&impl__OnDrawShowAllMenuItems_CMFCVisualManager__UEAAXPEAVCDC__VCRect__W4AFX_BUTTON_STATE_1__Z,   // 193 +0x608 0x18a980
};

// Retail vftable of CMFCVisualManagerOfficeXP: mfc140u RVA 0x31d588, 200 slots.
extern "C" void impl__CreateGripperBrush_CMFCVisualManagerOfficeXP__MEAAXXZ();
extern "C" void impl__DrawCheckBox_CMFCBaseVisualManager__UEAAHPEAVCDC__VCRect__HHHH_Z();
extern "C" void impl__DrawComboBorder_CMFCBaseVisualManager__UEAAHPEAVCDC__VCRect__HHH_Z();
extern "C" void impl__DrawComboDropButton_CMFCBaseVisualManager__UEAAHPEAVCDC__VCRect__HHH_Z();
extern "C" void impl__DrawPushButton_CMFCBaseVisualManager__UEAAHPEAVCDC__VCRect__PEAVCMFCButton__I_Z();
extern "C" void impl__DrawRadioButton_CMFCBaseVisualManager__UEAAHPEAVCDC__VCRect__HHHH_Z();
extern "C" void impl__DrawStatusBarProgress_CMFCBaseVisualManager__UEAAHPEAVCDC__PEAVCMFCStatusBar__VCRect__HHKKKH_Z();
extern "C" void impl__DrawTextOnGlass_CMFCVisualManager__UEAAHPEAVCDC__V__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__VCRect__KHK_Z();
extern "C" void impl__ExtendMenuButton_CMFCVisualManagerOfficeXP__MEAAXPEAVCMFCToolBarMenuButton__AEAVCRect___Z();
extern "C" void impl__FillReBarPane_CMFCBaseVisualManager__UEAAXPEAVCDC__PEAVCBasePane__VCRect___Z();
extern "C" void impl__GetAutoHideButtonTextColor_CMFCVisualManagerOfficeXP__MEAAKPEAVCMFCAutoHideButton___Z();
extern "C" void impl__GetCaptionBarTextColor_CMFCVisualManager__UEAAKPEAVCMFCCaptionBar___Z();
extern "C" void impl__GetHighlightedMenuItemTextColor_CMFCVisualManagerOfficeXP__MEAAKPEAVCMFCToolBarMenuButton___Z();
extern "C" void impl__GetMenuItemTextColor_CMFCVisualManager__UEAAKPEAVCMFCToolBarMenuButton__HH_Z();
extern "C" void impl__GetNcBtnSize_CMFCVisualManager__UEBA_AVCSize__H_Z();
extern "C" void impl__GetPropertyGridGroupColor_CMFCVisualManagerOfficeXP__MEAAKPEAVCMFCPropertyGridCtrl___Z();
extern "C" void impl__GetPropertyGridGroupTextColor_CMFCVisualManagerOfficeXP__MEAAKPEAVCMFCPropertyGridCtrl___Z();
extern "C" void impl__GetRibbonEditBackgroundColor_CMFCVisualManager__UEAAKPEAVCMFCRibbonRichEditCtrl__HHH_Z();
extern "C" void impl__GetRibbonHyperlinkTextColor_CMFCVisualManager__UEAAKPEAVCMFCRibbonLinkCtrl___Z();
extern "C" void impl__GetRibbonSliderColors_CMFCVisualManagerOfficeXP__MEAAXPEAVCMFCRibbonSlider__HHHAEAK1_Z();
extern "C" void impl__GetRibbonStatusBarTextColor_CMFCVisualManager__UEAAKPEAVCMFCRibbonStatusBar___Z();
extern "C" void impl__GetRuntimeClass_CMFCVisualManagerOfficeXP__UEBAPEAUCRuntimeClass__XZ();
extern "C" void impl__GetShowAllMenuItemsHeight_CMFCVisualManager__UEAAHPEAVCDC__AEBVCSize___Z();
extern "C" void impl__GetSmartDockingBaseGuideColors_CMFCVisualManagerOfficeXP__MEAAXAEAK0_Z();
extern "C" void impl__GetSmartDockingHighlightToneColor_CMFCVisualManager__UEAAKXZ();
extern "C" void impl__GetStandardWindowsTheme_CMFCBaseVisualManager__UEAA_AW4WinXpTheme_1_XZ();
extern "C" void impl__GetStatusBarPaneTextColor_CMFCVisualManager__UEAAKPEAVCMFCStatusBar__PEAVCMFCStatusBarPaneInfo___Z();
extern "C" void impl__GetTabFrameColors_CMFCVisualManager__UEAAXPEBVCMFCBaseTabCtrl__AEAK11111AEAPEAVCBrush__2_Z();
extern "C" void impl__GetToolTipInfo_CMFCVisualManager__UEAAHAEAVCMFCToolTipInfo__I_Z();
extern "C" void impl__GetToolbarButtonTextColor_CMFCVisualManagerOfficeXP__MEAAKPEAVCMFCToolBarButton__W4AFX_BUTTON_STATE_CMFCVisualManager___Z();
extern "C" void impl__GetToolbarDisabledTextColor_CMFCVisualManager__UEAAKXZ();
extern "C" void impl__GetWindowColor_CMFCVisualManagerOfficeXP__MEBAKXZ();
extern "C" void impl__OnActivateApp_CMFCVisualManager__UEAAXPEAVCWnd__H_Z();
extern "C" void impl__OnDrawAutoHideButtonBorder_CMFCVisualManager__UEAAXPEAVCDC__VCRect__1PEAVCMFCAutoHideButton___Z();
extern "C" void impl__OnDrawBarGripper_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__VCRect__HPEAVCBasePane___Z();
extern "C" void impl__OnDrawBrowseButton_CMFCVisualManagerOfficeXP__MEAAHPEAVCDC__VCRect__PEAVCMFCEditBrowseCtrl__W4AFX_BUTTON_STATE_CMFCVisualManager__AEAK_Z();
extern "C" void impl__OnDrawButtonBorder_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCToolBarButton__VCRect__W4AFX_BUTTON_STATE_CMFCVisualManager___Z();
extern "C" void impl__OnDrawButtonSeparator_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCToolBarButton__VCRect__W4AFX_BUTTON_STATE_CMFCVisualManager__H_Z();
extern "C" void impl__OnDrawCaptionBarBorder_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCCaptionBar__VCRect__KH_Z();
extern "C" void impl__OnDrawCaptionBarButtonBorder_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCCaptionBar__VCRect__HHHHH_Z();
extern "C" void impl__OnDrawCaptionBarInfoArea_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCCaptionBar__VCRect___Z();
extern "C" void impl__OnDrawCaptionButtonIcon_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCCaptionButton__W4IMAGES_IDS_CMenuImages__HHVCPoint___Z();
extern "C" void impl__OnDrawCaptionButton_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCCaptionButton__HHHHH_Z();
extern "C" void impl__OnDrawCheckBoxEx_CMFCVisualManager__UEAAXPEAVCDC__VCRect__HHHH_Z();
extern "C" void impl__OnDrawCheckBox_CMFCVisualManager__UEAAXPEAVCDC__VCRect__HHH_Z();
extern "C" void impl__OnDrawComboBorder_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__VCRect__HHHPEAVCMFCToolBarComboBoxButton___Z();
extern "C" void impl__OnDrawComboDropButton_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__VCRect__HHHPEAVCMFCToolBarComboBoxButton___Z();
extern "C" void impl__OnDrawControlBorder_CMFCVisualManager__UEAAXPEAVCWnd___Z();
extern "C" void impl__OnDrawDefaultRibbonImage_CMFCVisualManager__UEAAXPEAVCDC__VCRect__HHH_Z();
extern "C" void impl__OnDrawEditBorder_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__VCRect__HHPEAVCMFCToolBarEditBoxButton___Z();
extern "C" void impl__OnDrawExpandingBox_CMFCVisualManager__UEAAXPEAVCDC__VCRect__HK_Z();
extern "C" void impl__OnDrawFloatingToolbarBorder_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCBaseToolBar__VCRect__2_Z();
extern "C" void impl__OnDrawHeaderCtrlBorder_CMFCVisualManager__UEAAXPEAVCMFCHeaderCtrl__PEAVCDC__AEAVCRect__HH_Z();
extern "C" void impl__OnDrawHeaderCtrlSortArrow_CMFCVisualManager__UEAAXPEAVCMFCHeaderCtrl__PEAVCDC__AEAVCRect__H_Z();
extern "C" void impl__OnDrawMenuArrowOnCustomizeList_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__VCRect__H_Z();
extern "C" void impl__OnDrawMenuBorder_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCPopupMenu__VCRect___Z();
extern "C" void impl__OnDrawMenuCheck_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCToolBarMenuButton__VCRect__HH_Z();
extern "C" void impl__OnDrawMenuItemButton_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCToolBarMenuButton__VCRect__HH_Z();
extern "C" void impl__OnDrawMenuLabel_CMFCVisualManagerOfficeXP__MEAAKPEAVCDC__VCRect___Z();
extern "C" void impl__OnDrawMenuResizeBar_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__VCRect__H_Z();
extern "C" void impl__OnDrawMenuScrollButton_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__VCRect__HHHH_Z();
extern "C" void impl__OnDrawMenuShadow_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__AEBVCRect__1HHHPEAVCBitmap__2H_Z();
extern "C" void impl__OnDrawMenuSystemButton_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__VCRect__IIH_Z();
extern "C" void impl__OnDrawMiniFrameBorder_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCPaneFrameWnd__VCRect__2_Z();
extern "C" void impl__OnDrawOutlookBarSplitter_CMFCVisualManager__UEAAXPEAVCDC__VCRect___Z();
extern "C" void impl__OnDrawOutlookPageButtonBorder_CMFCVisualManager__UEAAXPEAVCDC__AEAVCRect__HH_Z();
extern "C" void impl__OnDrawPaneBorder_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCBasePane__AEAVCRect___Z();
extern "C" void impl__OnDrawPaneCaption_CMFCVisualManagerOfficeXP__MEAAKPEAVCDC__PEAVCDockablePane__HVCRect__2_Z();
extern "C" void impl__OnDrawPaneDivider_CMFCVisualManager__UEAAXPEAVCDC__PEAVCPaneDivider__VCRect__H_Z();
extern "C" void impl__OnDrawPopupWindowBorder_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__VCRect___Z();
extern "C" void impl__OnDrawPopupWindowButtonBorder_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__VCRect__PEAVCMFCDesktopAlertWndButton___Z();
extern "C" void impl__OnDrawPopupWindowCaption_CMFCVisualManagerOfficeXP__MEAAKPEAVCDC__VCRect__PEAVCMFCDesktopAlertWnd___Z();
extern "C" void impl__OnDrawPropertySheetListItem_CMFCVisualManagerOfficeXP__MEAAKPEAVCDC__PEAVCMFCPropertySheet__VCRect__HH_Z();
extern "C" void impl__OnDrawRibbonApplicationButton_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonButton___Z();
extern "C" void impl__OnDrawRibbonButtonBorder_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCRibbonButton___Z();
extern "C" void impl__OnDrawRibbonButtonsGroup_CMFCVisualManager__UEAAKPEAVCDC__PEAVCMFCRibbonButtonsGroup__VCRect___Z();
extern "C" void impl__OnDrawRibbonCaptionButton_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonCaptionButton___Z();
extern "C" void impl__OnDrawRibbonCaption_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonBar__VCRect__2_Z();
extern "C" void impl__OnDrawRibbonCategoryCaption_CMFCVisualManager__UEAAKPEAVCDC__PEAVCMFCRibbonContextCaption___Z();
extern "C" void impl__OnDrawRibbonCategoryScroll_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCRibbonCategoryScroll___Z();
extern "C" void impl__OnDrawRibbonCategoryTab_CMFCVisualManager__UEAAKPEAVCDC__PEAVCMFCRibbonTab__H_Z();
extern "C" void impl__OnDrawRibbonCategory_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonCategory__VCRect___Z();
extern "C" void impl__OnDrawRibbonCheckBoxOnList_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonCheckBox__VCRect__HH_Z();
extern "C" void impl__OnDrawRibbonColorPaletteBox_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCRibbonColorButton__PEAVCMFCRibbonGalleryIcon__KVCRect__HHHHH_Z();
extern "C" void impl__OnDrawRibbonDefaultPaneButtonContext_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonButton___Z();
extern "C" void impl__OnDrawRibbonDefaultPaneButtonIndicator_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonButton__VCRect__HH_Z();
extern "C" void impl__OnDrawRibbonDefaultPaneButton_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonButton___Z();
extern "C" void impl__OnDrawRibbonGalleryBorder_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonGallery__VCRect___Z();
extern "C" void impl__OnDrawRibbonGalleryButton_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonGalleryIcon___Z();
extern "C" void impl__OnDrawRibbonKeyTip_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonBaseElement__VCRect__V__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z();
extern "C" void impl__OnDrawRibbonLabel_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonLabel__VCRect___Z();
extern "C" void impl__OnDrawRibbonLaunchButton_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonLaunchButton__PEAVCMFCRibbonPanel___Z();
extern "C" void impl__OnDrawRibbonMainPanelButtonBorder_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonButton___Z();
extern "C" void impl__OnDrawRibbonMainPanelFrame_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonMainPanel__VCRect___Z();
extern "C" void impl__OnDrawRibbonMenuCheckFrame_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCRibbonButton__VCRect___Z();
extern "C" void impl__OnDrawRibbonPanelCaption_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonPanel__VCRect___Z();
extern "C" void impl__OnDrawRibbonPanel_CMFCVisualManager__UEAAKPEAVCDC__PEAVCMFCRibbonPanel__VCRect__2_Z();
extern "C" void impl__OnDrawRibbonProgressBar_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonProgressBar__VCRect__2H_Z();
extern "C" void impl__OnDrawRibbonQuickAccessToolBarSeparator_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCRibbonSeparator__VCRect___Z();
extern "C" void impl__OnDrawRibbonRecentFilesFrame_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCRibbonMainPanel__VCRect___Z();
extern "C" void impl__OnDrawRibbonSliderChannel_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonSlider__VCRect___Z();
extern "C" void impl__OnDrawRibbonSliderThumb_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonSlider__VCRect__HHH_Z();
extern "C" void impl__OnDrawRibbonSliderZoomButton_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonSlider__VCRect__HHHH_Z();
extern "C" void impl__OnDrawRibbonStatusBarPane_CMFCVisualManagerOfficeXP__MEAAKPEAVCDC__PEAVCMFCRibbonStatusBar__PEAVCMFCRibbonStatusBarPane___Z();
extern "C" void impl__OnDrawRibbonTabsFrame_CMFCVisualManager__UEAAKPEAVCDC__PEAVCMFCRibbonBar__VCRect___Z();
extern "C" void impl__OnDrawScrollButtons_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__AEBVCRect__HHH_Z();
extern "C" void impl__OnDrawSeparator_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCBasePane__VCRect__H_Z();
extern "C" void impl__OnDrawShowAllMenuItems_CMFCVisualManager__UEAAXPEAVCDC__VCRect__W4AFX_BUTTON_STATE_1__Z();
extern "C" void impl__OnDrawSpinButtons_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__VCRect__HHPEAVCMFCSpinButtonCtrl___Z();
extern "C" void impl__OnDrawSplitterBorder_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCSplitterWndEx__VCRect___Z();
extern "C" void impl__OnDrawSplitterBox_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCSplitterWndEx__AEAVCRect___Z();
extern "C" void impl__OnDrawStatusBarPaneBorder_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCStatusBar__VCRect__II_Z();
extern "C" void impl__OnDrawStatusBarProgress_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCStatusBar__VCRect__HHKKKH_Z();
extern "C" void impl__OnDrawStatusBarSizeBox_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCStatusBar__VCRect___Z();
extern "C" void impl__OnDrawTabCloseButton_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__VCRect__PEBVCMFCBaseTabCtrl__HHH_Z();
extern "C" void impl__OnDrawTabContent_CMFCVisualManager__UEAAXPEAVCDC__VCRect__HHPEBVCMFCBaseTabCtrl__K_Z();
extern "C" void impl__OnDrawTabResizeBar_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCBaseTabCtrl__HVCRect__PEAVCBrush__PEAVCPen___Z();
extern "C" void impl__OnDrawTab_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__VCRect__HHPEBVCMFCBaseTabCtrl___Z();
extern "C" void impl__OnDrawTabsButtonBorder_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__AEAVCRect__PEAVCMFCButton__IPEAVCMFCBaseTabCtrl___Z();
extern "C" void impl__OnDrawTask_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCTasksPaneTask__PEAVCImageList__HH_Z();
extern "C" void impl__OnDrawTasksGroupAreaBorder_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__VCRect__HH_Z();
extern "C" void impl__OnDrawTasksGroupCaption_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCTasksPaneTaskGroup__HHH_Z();
extern "C" void impl__OnDrawTasksGroupIcon_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCTasksPaneTaskGroup__HHHH_Z();
extern "C" void impl__OnDrawTearOffCaption_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__VCRect__H_Z();
extern "C" void impl__OnDrawToolBoxFrame_CMFCVisualManager__UEAAXPEAVCDC__AEBVCRect___Z();
extern "C" void impl__OnEraseMDIClientArea_CMFCVisualManager__UEAAHPEAVCDC__VCRect___Z();
extern "C" void impl__OnErasePopupWindowButton_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__VCRect__PEAVCMFCDesktopAlertWndButton___Z();
extern "C" void impl__OnEraseTabsArea_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__VCRect__PEBVCMFCBaseTabCtrl___Z();
extern "C" void impl__OnEraseTabsButton_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__VCRect__PEAVCMFCButton__PEAVCMFCBaseTabCtrl___Z();
extern "C" void impl__OnEraseTabsFrame_CMFCVisualManager__UEAAHPEAVCDC__VCRect__PEBVCMFCBaseTabCtrl___Z();
extern "C" void impl__OnFillAutoHideButtonBackground_CMFCVisualManager__UEAAXPEAVCDC__VCRect__PEAVCMFCAutoHideButton___Z();
extern "C" void impl__OnFillBarBackground_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCBasePane__VCRect__2H_Z();
extern "C" void impl__OnFillButtonInterior_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCToolBarButton__VCRect__W4AFX_BUTTON_STATE_CMFCVisualManager___Z();
extern "C" void impl__OnFillCaptionBarButton_CMFCVisualManagerOfficeXP__MEAAKPEAVCDC__PEAVCMFCCaptionBar__VCRect__HHHHH_Z();
extern "C" void impl__OnFillCommandsListBackground_CMFCVisualManagerOfficeXP__MEAAKPEAVCDC__VCRect__H_Z();
extern "C" void impl__OnFillHeaderCtrlBackground_CMFCVisualManager__UEAAXPEAVCMFCHeaderCtrl__PEAVCDC__VCRect___Z();
extern "C" void impl__OnFillHighlightedArea_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__VCRect__PEAVCBrush__PEAVCMFCToolBarButton___Z();
extern "C" void impl__OnFillMiniFrameCaption_CMFCVisualManagerOfficeXP__MEAAKPEAVCDC__VCRect__PEAVCPaneFrameWnd__H_Z();
extern "C" void impl__OnFillOutlookBarCaption_CMFCVisualManager__UEAAXPEAVCDC__VCRect__AEAK_Z();
extern "C" void impl__OnFillOutlookPageButton_CMFCVisualManager__UEAAXPEAVCDC__AEBVCRect__HHAEAK_Z();
extern "C" void impl__OnFillPopupWindowBackground_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__VCRect___Z();
extern "C" void impl__OnFillRibbonButton_CMFCVisualManagerOfficeXP__MEAAKPEAVCDC__PEAVCMFCRibbonButton___Z();
extern "C" void impl__OnFillRibbonEdit_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonRichEditCtrl__VCRect__HHHAEAK33_Z();
extern "C" void impl__OnFillRibbonMainPanelButton_CMFCVisualManager__UEAAKPEAVCDC__PEAVCMFCRibbonButton___Z();
extern "C" void impl__OnFillRibbonMenuFrame_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCRibbonMainPanel__VCRect___Z();
extern "C" void impl__OnFillRibbonQuickAccessToolBarPopup_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonPanelMenuBar__VCRect___Z();
extern "C" void impl__OnFillSplitterBackground_CMFCVisualManager__UEAAXPEAVCDC__PEAVCSplitterWndEx__VCRect___Z();
extern "C" void impl__OnFillTab_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__VCRect__PEAVCBrush__HHPEBVCMFCBaseTabCtrl___Z();
extern "C" void impl__OnFillTasksGroupInterior_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__VCRect__H_Z();
extern "C" void impl__OnFillTasksPaneBackground_CMFCVisualManager__UEAAXPEAVCDC__VCRect___Z();
extern "C" void impl__OnFillToolTip_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCToolTipCtrl__VCRect__AEAK3_Z();
extern "C" void impl__OnHighlightMenuItem_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCToolBarMenuButton__VCRect__AEAK_Z();
extern "C" void impl__OnHighlightQuickCustomizeMenuButton_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCToolBarMenuButton__VCRect___Z();
extern "C" void impl__OnHighlightRarelyUsedMenuItems_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__VCRect___Z();
extern "C" void impl__OnNcActivate_CMFCVisualManager__UEAAHPEAVCWnd__H_Z();
extern "C" void impl__OnNcPaint_CMFCVisualManager__UEAAHPEAVCWnd__AEBVCObList__VCRect___Z();
extern "C" void impl__OnSetWindowRegion_CMFCVisualManager__UEAAHPEAVCWnd__VCSize___Z();
extern "C" void impl__OnUpdateSystemColors_CMFCVisualManagerOfficeXP__MEAAXXZ();
extern "C" void impl__RibbonCategoryColorToRGB_CMFCVisualManager__UEAAKW4AFX_RibbonCategoryColor___Z();
extern "C" void MS_ABI impl___1CMFCVisualManagerOfficeXP__UEAA_XZ(void*);
static void* MS_ABI CMFCVisualManagerOfficeXP_DeletingDtor(void* p, unsigned int flags) { impl___1CMFCVisualManagerOfficeXP__UEAA_XZ(p); if (flags & 1) ::operator delete(p); return p; }
extern void* const g_retailVft_CMFCVisualManagerOfficeXP[200] = {
    (void*)&impl__GetRuntimeClass_CMFCVisualManagerOfficeXP__UEBAPEAUCRuntimeClass__XZ,   // 0 +0x0 0x190710
    (void*)&CMFCVisualManagerOfficeXP_DeletingDtor,   // 1 +0x8 CMFCVisualManagerOfficeXP::~CMFCVisualManagerOfficeXP() [vector deleting]
    (void*)&vm27d0,   // 2 +0x10 inline RVA 0x27d0 void CObject::Serialize(CArchive &)
    (void*)&vm27d0,   // 3 +0x18 inline RVA 0x27d0 void CObject::AssertValid() const
    (void*)&vm27d0,   // 4 +0x20 inline RVA 0x27d0 void CObject::Dump(CDumpContext &) const
    (void*)&impl__DrawPushButton_CMFCBaseVisualManager__UEAAHPEAVCDC__VCRect__PEAVCMFCButton__I_Z,   // 5 +0x28 0x18fa40
    (void*)&impl__DrawStatusBarProgress_CMFCBaseVisualManager__UEAAHPEAVCDC__PEAVCMFCStatusBar__VCRect__HHKKKH_Z,   // 6 +0x30 0x18fb40
    (void*)&impl__DrawComboDropButton_CMFCBaseVisualManager__UEAAHPEAVCDC__VCRect__HHH_Z,   // 7 +0x38 0x18fd20
    (void*)&impl__DrawComboBorder_CMFCBaseVisualManager__UEAAHPEAVCDC__VCRect__HHH_Z,   // 8 +0x40 0x18fd90
    (void*)&impl__FillReBarPane_CMFCBaseVisualManager__UEAAXPEAVCDC__PEAVCBasePane__VCRect___Z,   // 9 +0x48 0x18fe40
    (void*)&impl__DrawCheckBox_CMFCBaseVisualManager__UEAAHPEAVCDC__VCRect__HHHH_Z,   // 10 +0x50 0x190010
    (void*)&impl__DrawRadioButton_CMFCBaseVisualManager__UEAAHPEAVCDC__VCRect__HHHH_Z,   // 11 +0x58 0x1900e0
    (void*)&impl__GetStandardWindowsTheme_CMFCBaseVisualManager__UEAA_AW4WinXpTheme_1_XZ,   // 12 +0x60 0x190180
    (void*)&vm71e0,   // 13 +0x68 inline RVA 0x71e0 BOOL CMFCVisualManager::IsWindowsThemingSupported() const
    (void*)&impl__OnUpdateSystemColors_CMFCVisualManagerOfficeXP__MEAAXXZ,   // 14 +0x70 0x1adae0
    (void*)&impl__OnFillBarBackground_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCBasePane__VCRect__2H_Z,   // 15 +0x78 0x1af130
    (void*)&impl__OnDrawPaneBorder_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCBasePane__AEAVCRect___Z,   // 16 +0x80 0x1aef00
    (void*)&impl__OnDrawMenuBorder_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCPopupMenu__VCRect___Z,   // 17 +0x88 0x1ae860
    (void*)&impl__OnDrawMenuShadow_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__AEBVCRect__1HHHPEAVCBitmap__2H_Z,   // 18 +0x90 0x1aebf0
    (void*)&impl__OnDrawBarGripper_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__VCRect__HPEAVCBasePane___Z,   // 19 +0x98 0x1ae430
    (void*)&impl__OnDrawSeparator_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCBasePane__VCRect__H_Z,   // 20 +0xa0 0x1af400
    (void*)&impl__OnDrawMenuLabel_CMFCVisualManagerOfficeXP__MEAAKPEAVCDC__VCRect___Z,   // 21 +0xa8 0x1b4820
    (void*)&impl__OnDrawPaneCaption_CMFCVisualManagerOfficeXP__MEAAKPEAVCDC__PEAVCDockablePane__HVCRect__2_Z,   // 22 +0xb0 0x1b02e0
    (void*)&impl__OnDrawCaptionButton_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCCaptionButton__HHHHH_Z,   // 23 +0xb8 0x1b0490
    (void*)&impl__OnDrawMenuSystemButton_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__VCRect__IIH_Z,   // 24 +0xc0 0x1b1280
    (void*)&impl__OnDrawStatusBarPaneBorder_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCStatusBar__VCRect__II_Z,   // 25 +0xc8 0x1b1390
    (void*)&impl__GetStatusBarPaneTextColor_CMFCVisualManager__UEAAKPEAVCMFCStatusBar__PEAVCMFCStatusBarPaneInfo___Z,   // 26 +0xd0 0x18b870
    (void*)&impl__OnDrawStatusBarProgress_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCStatusBar__VCRect__HHKKKH_Z,   // 27 +0xd8 0x1889b0
    (void*)&impl__OnDrawStatusBarSizeBox_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCStatusBar__VCRect___Z,   // 28 +0xe0 0x188e80
    (void*)&impl__OnDrawComboDropButton_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__VCRect__HHHPEAVCMFCToolBarComboBoxButton___Z,   // 29 +0xe8 0x1b1430
    (void*)&impl__OnDrawComboBorder_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__VCRect__HHHPEAVCMFCToolBarComboBoxButton___Z,   // 30 +0xf0 0x1b1680
    (void*)&impl__OnDrawEditBorder_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__VCRect__HHPEAVCMFCToolBarEditBoxButton___Z,   // 31 +0xf8 0x1b20d0
    (void*)&impl__OnDrawTearOffCaption_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__VCRect__H_Z,   // 32 +0x100 0x1b09d0
    (void*)&impl__OnDrawMenuResizeBar_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__VCRect__H_Z,   // 33 +0x108 0x1b0c50
    (void*)&impl__OnDrawMenuScrollButton_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__VCRect__HHHH_Z,   // 34 +0x110 0x1b0e30
    (void*)&impl__OnFillButtonInterior_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCToolBarButton__VCRect__W4AFX_BUTTON_STATE_CMFCVisualManager___Z,   // 35 +0x118 0x1af8d0
    (void*)&impl__OnDrawButtonBorder_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCToolBarButton__VCRect__W4AFX_BUTTON_STATE_CMFCVisualManager___Z,   // 36 +0x120 0x1af630
    (void*)&impl__OnDrawButtonSeparator_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCToolBarButton__VCRect__W4AFX_BUTTON_STATE_CMFCVisualManager__H_Z,   // 37 +0x128 0x1b3220
    (void*)&impl__OnHighlightMenuItem_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCToolBarMenuButton__VCRect__AEAK_Z,   // 38 +0x130 0x1afa70
    (void*)&impl__GetHighlightedMenuItemTextColor_CMFCVisualManagerOfficeXP__MEAAKPEAVCMFCToolBarMenuButton___Z,   // 39 +0x138 0x1afb30
    (void*)&vm3a60,   // 40 +0x140 inline RVA 0x3a60 BOOL CMFCVisualManagerOfficeXP::IsHighlightWholeMenuItem()
    (void*)&impl__GetMenuItemTextColor_CMFCVisualManager__UEAAKPEAVCMFCToolBarMenuButton__HH_Z,   // 41 +0x148 0x18b7c0
    (void*)&impl__OnHighlightRarelyUsedMenuItems_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__VCRect___Z,   // 42 +0x150 0x1afbf0
    (void*)&impl__OnDrawMenuCheck_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCToolBarMenuButton__VCRect__HH_Z,   // 43 +0x158 0x184ed0
    (void*)&impl__OnDrawMenuItemButton_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCToolBarMenuButton__VCRect__HH_Z,   // 44 +0x160 0x184f20
    (void*)&vm183f50,   // 45 +0x168 inline RVA 0x183f50 void CMFCVisualManager::OnFillMenuImageRect(CDC *, CMFCToolBarButton *, CRect, CMFCVisualManager::AFX_BUTTON_STATE)
    (void*)&vm71e0,   // 46 +0x170 inline RVA 0x71e0 BOOL CMFCVisualManager::IsOwnerDrawMenuCheck()
    (void*)&impl__GetToolbarButtonTextColor_CMFCVisualManagerOfficeXP__MEAAKPEAVCMFCToolBarButton__W4AFX_BUTTON_STATE_CMFCVisualManager___Z,   // 47 +0x178 0x1b1f50
    (void*)&vm88a0,   // 48 +0x180 inline RVA 0x88a0 COLORREF CMFCVisualManager::GetToolbarDisabledColor() const
    (void*)&vm71e0,   // 49 +0x188 inline RVA 0x71e0 BOOL CMFCVisualManager::IsToolbarRoundShape(CMFCToolBar *)
    (void*)&vme190,   // 50 +0x190 inline RVA 0xe190 COLORREF CMFCVisualManagerOfficeXP::GetToolbarHighlightColor()
    (void*)&impl__GetToolbarDisabledTextColor_CMFCVisualManager__UEAAKXZ,   // 51 +0x198 0x184d30
    (void*)&vm71e0,   // 52 +0x1a0 inline RVA 0x71e0 int CMFCVisualManager::GetDockingPaneCaptionExtraHeight() const
    (void*)&impl__GetCaptionBarTextColor_CMFCVisualManager__UEAAKPEAVCMFCCaptionBar___Z,   // 53 +0x1a8 0x1885a0
    (void*)&impl__OnDrawCaptionBarInfoArea_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCCaptionBar__VCRect___Z,   // 54 +0x1b0 0x1b4b60
    (void*)&impl__OnDrawCaptionBarBorder_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCCaptionBar__VCRect__KH_Z,   // 55 +0x1b8 0x1885f0
    (void*)&impl__OnFillCaptionBarButton_CMFCVisualManagerOfficeXP__MEAAKPEAVCDC__PEAVCMFCCaptionBar__VCRect__HHHHH_Z,   // 56 +0x1c0 0x1b48f0
    (void*)&impl__OnDrawCaptionBarButtonBorder_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCCaptionBar__VCRect__HHHHH_Z,   // 57 +0x1c8 0x1b4a40
    (void*)&impl__OnFillOutlookPageButton_CMFCVisualManager__UEAAXPEAVCDC__AEBVCRect__HHAEAK_Z,   // 58 +0x1d0 0x188380
    (void*)&impl__OnDrawOutlookPageButtonBorder_CMFCVisualManager__UEAAXPEAVCDC__AEAVCRect__HH_Z,   // 59 +0x1d8 0x188400
    (void*)&impl__OnDrawOutlookBarSplitter_CMFCVisualManager__UEAAXPEAVCDC__VCRect___Z,   // 60 +0x1e0 0x18ae30
    (void*)&impl__OnFillOutlookBarCaption_CMFCVisualManager__UEAAXPEAVCDC__VCRect__AEAK_Z,   // 61 +0x1e8 0x18aee0
    (void*)&impl__OnEraseTabsArea_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__VCRect__PEBVCMFCBaseTabCtrl___Z,   // 62 +0x1f0 0x1b0230
    (void*)&impl__OnDrawTab_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__VCRect__HHPEBVCMFCBaseTabCtrl___Z,   // 63 +0x1f8 0x1afc60
    (void*)&impl__OnFillTab_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__VCRect__PEAVCBrush__HHPEBVCMFCBaseTabCtrl___Z,   // 64 +0x200 0x1b00f0
    (void*)&impl__OnDrawTabContent_CMFCVisualManager__UEAAXPEAVCDC__VCRect__HHPEBVCMFCBaseTabCtrl__K_Z,   // 65 +0x208 0x186c80
    (void*)&impl__OnDrawTabCloseButton_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__VCRect__PEBVCMFCBaseTabCtrl__HHH_Z,   // 66 +0x210 0x1b16e0
    (void*)&impl__OnEraseTabsButton_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__VCRect__PEAVCMFCButton__PEAVCMFCBaseTabCtrl___Z,   // 67 +0x218 0x1b1790
    (void*)&impl__OnDrawTabsButtonBorder_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__AEAVCRect__PEAVCMFCButton__IPEAVCMFCBaseTabCtrl___Z,   // 68 +0x220 0x1b18d0
    (void*)&impl__GetTabFrameColors_CMFCVisualManager__UEAAXPEBVCMFCBaseTabCtrl__AEAK11111AEAPEAVCBrush__2_Z,   // 69 +0x228 0x18a9d0
    (void*)&impl__OnEraseTabsFrame_CMFCVisualManager__UEAAHPEAVCDC__VCRect__PEBVCMFCBaseTabCtrl___Z,   // 70 +0x230 0x186c10
    (void*)&vm71e0,   // 71 +0x238 inline RVA 0x71e0 BOOL CMFCVisualManager::IsHighlightOneNoteTabs() const
    (void*)&vm71e0,   // 72 +0x240 inline RVA 0x71e0 BOOL CMFCVisualManager::AlwaysHighlight3DTabs() const
    (void*)&vm88a0,   // 73 +0x248 inline RVA 0x88a0 COLORREF CMFCVisualManager::GetTabTextColor(const CMFCBaseTabCtrl *, int, BOOL)
    (void*)&vm71e0,   // 74 +0x250 inline RVA 0x71e0 int CMFCVisualManager::GetTabHorzMargin(const CMFCBaseTabCtrl *)
    (void*)&impl__OnDrawTabResizeBar_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCBaseTabCtrl__HVCRect__PEAVCBrush__PEAVCPen___Z,   // 75 +0x258 0x187280
    (void*)&vm27d0,   // 76 +0x260 inline RVA 0x27d0 void CMFCVisualManager::AdjustTabTextRect(CRect &)
    (void*)&vm88a0,   // 77 +0x268 inline RVA 0x88a0 int CMFCVisualManager::GetMDITabsBordersSize()
    (void*)&vm88a0,   // 78 +0x270 inline RVA 0x88a0 int CMFCVisualManager::GetDockingTabsBordersSize()
    (void*)&vm3a60,   // 79 +0x278 inline RVA 0x3a60 BOOL CMFCVisualManager::IsDockingTabHasBorder()
    (void*)&impl__OnFillCommandsListBackground_CMFCVisualManagerOfficeXP__MEAAKPEAVCDC__VCRect__H_Z,   // 80 +0x280 0x1b0730
    (void*)&impl__OnDrawMenuArrowOnCustomizeList_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__VCRect__H_Z,   // 81 +0x288 0x1b08c0
    (void*)&vm88e0,   // 82 +0x290 inline RVA 0x88e0 CSize CMFCVisualManager::GetButtonExtraBorder() const
    (void*)&vm88e0,   // 83 +0x298 inline RVA 0x88e0 CSize CMFCVisualManager::GetCaptionButtonExtraBorder() const
    (void*)&impl__OnFillMiniFrameCaption_CMFCVisualManagerOfficeXP__MEAAKPEAVCDC__VCRect__PEAVCPaneFrameWnd__H_Z,   // 84 +0x2a0 0x1b19c0
    (void*)&impl__OnDrawMiniFrameBorder_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCPaneFrameWnd__VCRect__2_Z,   // 85 +0x2a8 0x1b1b20
    (void*)&impl__OnDrawFloatingToolbarBorder_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCBaseToolBar__VCRect__2_Z,   // 86 +0x2b0 0x1b1d60
    (void*)&impl__OnFillHeaderCtrlBackground_CMFCVisualManager__UEAAXPEAVCMFCHeaderCtrl__PEAVCDC__VCRect___Z,   // 87 +0x2b8 0x188c40
    (void*)&impl__OnDrawHeaderCtrlBorder_CMFCVisualManager__UEAAXPEAVCMFCHeaderCtrl__PEAVCDC__AEAVCRect__HH_Z,   // 88 +0x2c0 0x188cc0
    (void*)&impl__OnDrawHeaderCtrlSortArrow_CMFCVisualManager__UEAAXPEAVCMFCHeaderCtrl__PEAVCDC__AEAVCRect__H_Z,   // 89 +0x2c8 0x188e40
    (void*)&impl__OnDrawPropertySheetListItem_CMFCVisualManagerOfficeXP__MEAAKPEAVCDC__PEAVCMFCPropertySheet__VCRect__HH_Z,   // 90 +0x2d0 0x1b4760
    (void*)&impl__OnFillTasksPaneBackground_CMFCVisualManager__UEAAXPEAVCDC__VCRect___Z,   // 91 +0x2d8 0x189020
    (void*)&impl__OnDrawTasksGroupCaption_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCTasksPaneTaskGroup__HHH_Z,   // 92 +0x2e0 0x1b2130
    (void*)&impl__OnDrawTasksGroupIcon_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCTasksPaneTaskGroup__HHHH_Z,   // 93 +0x2e8 0x189520
    (void*)&impl__OnFillTasksGroupInterior_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__VCRect__H_Z,   // 94 +0x2f0 0x1b24f0
    (void*)&impl__OnDrawTasksGroupAreaBorder_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__VCRect__HH_Z,   // 95 +0x2f8 0x27d0
    (void*)&impl__OnDrawTask_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCTasksPaneTask__PEAVCImageList__HH_Z,   // 96 +0x300 0x1b2580
    (void*)&impl__OnDrawScrollButtons_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__AEBVCRect__HHH_Z,   // 97 +0x308 0x1b29b0
    (void*)&impl__OnDrawToolBoxFrame_CMFCVisualManager__UEAAXPEAVCDC__AEBVCRect___Z,   // 98 +0x310 0x189c50
    (void*)&impl__OnDrawPaneDivider_CMFCVisualManager__UEAAXPEAVCDC__PEAVCPaneDivider__VCRect__H_Z,   // 99 +0x318 0x189cd0
    (void*)&impl__OnDrawExpandingBox_CMFCVisualManager__UEAAXPEAVCDC__VCRect__HK_Z,   // 100 +0x320 0x18a6d0
    (void*)&impl__GetPropertyGridGroupColor_CMFCVisualManagerOfficeXP__MEAAKPEAVCMFCPropertyGridCtrl___Z,   // 101 +0x328 0x1b34e0
    (void*)&impl__GetPropertyGridGroupTextColor_CMFCVisualManagerOfficeXP__MEAAKPEAVCMFCPropertyGridCtrl___Z,   // 102 +0x330 0x1b3590
    (void*)&impl__OnDrawSplitterBorder_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCSplitterWndEx__VCRect___Z,   // 103 +0x338 0x1b2ea0
    (void*)&impl__OnDrawSplitterBox_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCSplitterWndEx__AEAVCRect___Z,   // 104 +0x340 0x1b2f90
    (void*)&impl__OnFillSplitterBackground_CMFCVisualManager__UEAAXPEAVCDC__PEAVCSplitterWndEx__VCRect___Z,   // 105 +0x348 0x189fe0
    (void*)&impl__OnDrawCheckBox_CMFCVisualManager__UEAAXPEAVCDC__VCRect__HHH_Z,   // 106 +0x350 0x18a030
    (void*)&impl__OnDrawCheckBoxEx_CMFCVisualManager__UEAAXPEAVCDC__VCRect__HHHH_Z,   // 107 +0x358 0x18a090
    (void*)&impl__OnDrawControlBorder_CMFCVisualManager__UEAAXPEAVCWnd___Z,   // 108 +0x360 0x18a7f0
    (void*)&vm71e0,   // 109 +0x368 inline RVA 0x71e0 BOOL CMFCVisualManager::HasOverlappedAutoHideButtons() const
    (void*)&impl__OnFillAutoHideButtonBackground_CMFCVisualManager__UEAAXPEAVCDC__VCRect__PEAVCMFCAutoHideButton___Z,   // 110 +0x370 0x185680
    (void*)&impl__OnDrawAutoHideButtonBorder_CMFCVisualManager__UEAAXPEAVCDC__VCRect__1PEAVCMFCAutoHideButton___Z,   // 111 +0x378 0x18ad00
    (void*)&impl__GetAutoHideButtonTextColor_CMFCVisualManagerOfficeXP__MEAAKPEAVCMFCAutoHideButton___Z,   // 112 +0x380 0x1b31d0
    (void*)&impl__OnDrawBrowseButton_CMFCVisualManagerOfficeXP__MEAAHPEAVCDC__VCRect__PEAVCMFCEditBrowseCtrl__W4AFX_BUTTON_STATE_CMFCVisualManager__AEAK_Z,   // 113 +0x388 0x1b3010
    (void*)&impl__OnDrawSpinButtons_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__VCRect__HHPEAVCMFCSpinButtonCtrl___Z,   // 114 +0x390 0x1b2aa0
    (void*)&vm71e0,   // 115 +0x398 inline RVA 0x71e0 BOOL CMFCVisualManager::DrawPushButtonWinXP(CDC *, CRect, CMFCButton *, UINT)
    (void*)&vm71e0,   // 116 +0x3a0 inline RVA 0x71e0 BOOL CMFCVisualManager::DrawComboDropButtonWinXP(CDC *, CRect, BOOL, BOOL, BOOL)
    (void*)&vm71e0,   // 117 +0x3a8 inline RVA 0x71e0 BOOL CMFCVisualManager::DrawComboBorderWinXP(CDC *, CRect, BOOL, BOOL, BOOL)
    (void*)&impl__GetSmartDockingBaseGuideColors_CMFCVisualManagerOfficeXP__MEAAXAEAK0_Z,   // 118 +0x3b0 0x1b3200
    (void*)&impl__GetSmartDockingHighlightToneColor_CMFCVisualManager__UEAAKXZ,   // 119 +0x3b8 0x18b0f0
    (void*)&vm3a60,   // 120 +0x3c0 inline RVA 0x3a60 AFX_SMARTDOCK_THEME CMFCVisualManager::GetSmartDockingTheme()
    (void*)&impl__OnFillPopupWindowBackground_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__VCRect___Z,   // 121 +0x3c8 0x1b34b0
    (void*)&impl__OnDrawPopupWindowBorder_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__VCRect___Z,   // 122 +0x3d0 0x1b32c0
    (void*)&impl__OnDrawPopupWindowCaption_CMFCVisualManagerOfficeXP__MEAAKPEAVCDC__VCRect__PEAVCMFCDesktopAlertWnd___Z,   // 123 +0x3d8 0x1b3330
    (void*)&impl__OnErasePopupWindowButton_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__VCRect__PEAVCMFCDesktopAlertWndButton___Z,   // 124 +0x3e0 0x1b3390
    (void*)&impl__OnDrawPopupWindowButtonBorder_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__VCRect__PEAVCMFCDesktopAlertWndButton___Z,   // 125 +0x3e8 0x197900
    (void*)&vm71e0,   // 126 +0x3f0 inline RVA 0x71e0 BOOL CMFCVisualManager::IsDefaultWinXPPopupButton(CMFCDesktopAlertWndButton *) const
    (void*)&vm71e0,   // 127 +0x3f8 inline RVA 0x71e0 BOOL CMFCVisualManager::IsOwnerDrawCaption()
    (void*)&impl__OnSetWindowRegion_CMFCVisualManager__UEAAHPEAVCWnd__VCSize___Z,   // 128 +0x400 0x18ede0
    (void*)&impl__OnActivateApp_CMFCVisualManager__UEAAXPEAVCWnd__H_Z,   // 129 +0x408 0x27d0
    (void*)&impl__OnNcPaint_CMFCVisualManager__UEAAHPEAVCWnd__AEBVCObList__VCRect___Z,   // 130 +0x410 0x71e0
    (void*)&impl__OnNcActivate_CMFCVisualManager__UEAAHPEAVCWnd__H_Z,   // 131 +0x418 0x71e0
    (void*)&impl__GetNcBtnSize_CMFCVisualManager__UEBA_AVCSize__H_Z,   // 132 +0x420 0x88e0
    (void*)&impl__OnDrawRibbonTabsFrame_CMFCVisualManager__UEAAKPEAVCDC__PEAVCMFCRibbonBar__VCRect___Z,   // 133 +0x428 0x18c0b0
    (void*)&impl__OnDrawRibbonApplicationButton_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonButton___Z,   // 134 +0x430 0x18bf20
    (void*)&impl__OnDrawRibbonCategory_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonCategory__VCRect___Z,   // 135 +0x438 0x18c170
    (void*)&impl__OnDrawRibbonCategoryTab_CMFCVisualManager__UEAAKPEAVCDC__PEAVCMFCRibbonTab__H_Z,   // 136 +0x440 0x18c4f0
    (void*)&impl__OnDrawRibbonCategoryScroll_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCRibbonCategoryScroll___Z,   // 137 +0x448 0x1b3ed0
    (void*)&impl__OnDrawRibbonPanel_CMFCVisualManager__UEAAKPEAVCDC__PEAVCMFCRibbonPanel__VCRect__2_Z,   // 138 +0x450 0x18c960
    (void*)&impl__OnDrawRibbonPanelCaption_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonPanel__VCRect___Z,   // 139 +0x458 0x18cb30
    (void*)&impl__OnDrawRibbonLaunchButton_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonLaunchButton__PEAVCMFCRibbonPanel___Z,   // 140 +0x460 0x18cce0
    (void*)&impl__OnDrawRibbonDefaultPaneButton_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonButton___Z,   // 141 +0x468 0x18cdd0
    (void*)&impl__OnDrawRibbonDefaultPaneButtonContext_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonButton___Z,   // 142 +0x470 0x18ce50
    (void*)&impl__OnDrawRibbonDefaultPaneButtonIndicator_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonButton__VCRect__HH_Z,   // 143 +0x478 0x18cf30
    (void*)&impl__OnFillRibbonButton_CMFCVisualManagerOfficeXP__MEAAKPEAVCDC__PEAVCMFCRibbonButton___Z,   // 144 +0x480 0x1b35f0
    (void*)&impl__OnFillRibbonEdit_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonRichEditCtrl__VCRect__HHHAEAK33_Z,   // 145 +0x488 0x18d3e0
    (void*)&impl__OnDrawRibbonButtonBorder_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCRibbonButton___Z,   // 146 +0x490 0x1b3bd0
    (void*)&impl__OnDrawRibbonMenuCheckFrame_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCRibbonButton__VCRect___Z,   // 147 +0x498 0x1b4050
    (void*)&impl__OnFillRibbonMainPanelButton_CMFCVisualManager__UEAAKPEAVCDC__PEAVCMFCRibbonButton___Z,   // 148 +0x4a0 0x18d3a0
    (void*)&impl__OnDrawRibbonMainPanelButtonBorder_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonButton___Z,   // 149 +0x4a8 0x18d3c0
    (void*)&impl__OnDrawRibbonCaption_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonBar__VCRect__2_Z,   // 150 +0x4b0 0x18b8f0
    (void*)&vm71e0,   // 151 +0x4b8 inline RVA 0x71e0 int CMFCVisualManager::GetRibbonQuickAccessToolBarChevronOffset()
    (void*)&vm71e0,   // 152 +0x4c0 inline RVA 0x71e0 int CMFCVisualManager::GetRibbonQuickAccessToolBarRightMargin()
    (void*)&vm183f90,   // 153 +0x4c8 inline RVA 0x183f90 COLORREF CMFCVisualManager::GetRibbonQuickAccessToolBarTextColor(BOOL)
    (void*)&impl__OnDrawRibbonCaptionButton_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonCaptionButton___Z,   // 154 +0x4d0 0x18bc50
    (void*)&impl__OnDrawRibbonButtonsGroup_CMFCVisualManager__UEAAKPEAVCDC__PEAVCMFCRibbonButtonsGroup__VCRect___Z,   // 155 +0x4d8 0x88a0
    (void*)&impl__OnDrawDefaultRibbonImage_CMFCVisualManager__UEAAXPEAVCDC__VCRect__HHH_Z,   // 156 +0x4e0 0x18bd30
    (void*)&impl__OnDrawRibbonMainPanelFrame_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonMainPanel__VCRect___Z,   // 157 +0x4e8 0x18d990
    (void*)&impl__OnFillRibbonMenuFrame_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCRibbonMainPanel__VCRect___Z,   // 158 +0x4f0 0x1b40b0
    (void*)&impl__OnDrawRibbonRecentFilesFrame_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCRibbonMainPanel__VCRect___Z,   // 159 +0x4f8 0x1b40e0
    (void*)&impl__OnDrawRibbonLabel_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonLabel__VCRect___Z,   // 160 +0x500 0x27d0
    (void*)&impl__OnDrawRibbonGalleryButton_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonGalleryIcon___Z,   // 161 +0x508 0x18db80
    (void*)&impl__OnDrawRibbonGalleryBorder_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonGallery__VCRect___Z,   // 162 +0x510 0x18dbe0
    (void*)&impl__RibbonCategoryColorToRGB_CMFCVisualManager__UEAAKW4AFX_RibbonCategoryColor___Z,   // 163 +0x518 0x18dc60
    (void*)&impl__OnDrawRibbonCategoryCaption_CMFCVisualManager__UEAAKPEAVCDC__PEAVCMFCRibbonContextCaption___Z,   // 164 +0x520 0x18dd80
    (void*)&impl__OnDrawRibbonStatusBarPane_CMFCVisualManagerOfficeXP__MEAAKPEAVCDC__PEAVCMFCRibbonStatusBar__PEAVCMFCRibbonStatusBarPane___Z,   // 165 +0x528 0x1b4190
    (void*)&impl__GetRibbonSliderColors_CMFCVisualManagerOfficeXP__MEAAXPEAVCMFCRibbonSlider__HHHAEAK1_Z,   // 166 +0x530 0x1b4360
    (void*)&impl__OnDrawRibbonSliderZoomButton_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonSlider__VCRect__HHHH_Z,   // 167 +0x538 0x18e0a0
    (void*)&impl__OnDrawRibbonSliderChannel_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonSlider__VCRect___Z,   // 168 +0x540 0x18e270
    (void*)&impl__OnDrawRibbonSliderThumb_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonSlider__VCRect__HHH_Z,   // 169 +0x548 0x18e350
    (void*)&impl__OnDrawRibbonProgressBar_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonProgressBar__VCRect__2H_Z,   // 170 +0x550 0x18e510
    (void*)&impl__OnFillRibbonQuickAccessToolBarPopup_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonPanelMenuBar__VCRect___Z,   // 171 +0x558 0x18e670
    (void*)&vm183fb0,   // 172 +0x560 inline RVA 0x183fb0 int CMFCVisualManager::GetRibbonPopupBorderSize(const CMFCRibbonPanelMenu *) const
    (void*)&impl__OnDrawRibbonQuickAccessToolBarSeparator_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCRibbonSeparator__VCRect___Z,   // 173 +0x568 0x1b4440
    (void*)&vm71e0,   // 174 +0x570 inline RVA 0x71e0 BOOL CMFCVisualManager::IsLayeredRibbonKeyTip() const
    (void*)&impl__OnDrawRibbonKeyTip_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonBaseElement__VCRect__V__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z,   // 175 +0x578 0x18e790
    (void*)&impl__OnDrawRibbonCheckBoxOnList_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonCheckBox__VCRect__HH_Z,   // 176 +0x580 0x18e990
    (void*)&impl__GetRibbonHyperlinkTextColor_CMFCVisualManager__UEAAKPEAVCMFCRibbonLinkCtrl___Z,   // 177 +0x588 0x18ea20
    (void*)&impl__GetRibbonStatusBarTextColor_CMFCVisualManager__UEAAKPEAVCMFCRibbonStatusBar___Z,   // 178 +0x590 0x18ae00
    (void*)&impl__GetRibbonEditBackgroundColor_CMFCVisualManager__UEAAKPEAVCMFCRibbonRichEditCtrl__HHH_Z,   // 179 +0x598 0x18ead0
    (void*)&impl__OnDrawRibbonColorPaletteBox_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCRibbonColorButton__PEAVCMFCRibbonGalleryIcon__KVCRect__HHHHH_Z,   // 180 +0x5a0 0x1b4510
    (void*)&impl__DrawTextOnGlass_CMFCVisualManager__UEAAHPEAVCDC__V__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__VCRect__KHK_Z,   // 181 +0x5a8 0x18f1d0
    (void*)&impl__OnEraseMDIClientArea_CMFCVisualManager__UEAAHPEAVCDC__VCRect___Z,   // 182 +0x5b0 0x71e0
    (void*)&impl__GetToolTipInfo_CMFCVisualManager__UEAAHAEAVCMFCToolTipInfo__I_Z,   // 183 +0x5b8 0x18f0c0
    (void*)&impl__OnFillToolTip_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCToolTipCtrl__VCRect__AEAK3_Z,   // 184 +0x5c0 0x18f100
    (void*)&vm5da20,   // 185 +0x5c8 inline RVA 0x5da20 int CMFCVisualManagerOfficeXP::GetMenuImageMargin() const
    (void*)&vm71e0,   // 186 +0x5d0 inline RVA 0x71e0 int CMFCVisualManagerOfficeXP::GetPopupMenuGap() const
    (void*)&vm183fc0,   // 187 +0x5d8 inline RVA 0x183fc0 CRect CMFCVisualManager::GetMenuImageFrameOffset() const
    (void*)&vmf3790,   // 188 +0x5e0 inline RVA 0xf3790 int CMFCVisualManager::GetToolBarCustomizeButtonMargin() const
    (void*)&vm3a60,   // 189 +0x5e8 inline RVA 0x3a60 BOOL CMFCVisualManager::IsOffsetPressedButton() const
    (void*)&vm183fe0,   // 190 +0x5f0 inline RVA 0x183fe0 BOOL CMFCVisualManager::IsOfficeXPStyleMenus() const
    (void*)&vm183fb0,   // 191 +0x5f8 inline RVA 0x183fb0 int CMFCVisualManager::GetPopupMenuBorderSize() const
    (void*)&impl__GetShowAllMenuItemsHeight_CMFCVisualManager__UEAAHPEAVCDC__AEBVCSize___Z,   // 192 +0x600 0x18a9b0
    (void*)&impl__OnDrawShowAllMenuItems_CMFCVisualManager__UEAAXPEAVCDC__VCRect__W4AFX_BUTTON_STATE_1__Z,   // 193 +0x608 0x18a980
    (void*)&impl__OnHighlightQuickCustomizeMenuButton_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCToolBarMenuButton__VCRect___Z,   // 194 +0x610 0x1afba0
    (void*)&impl__OnDrawCaptionButtonIcon_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCCaptionButton__W4IMAGES_IDS_CMenuImages__HHVCPoint___Z,   // 195 +0x618 0x1b0670
    (void*)&impl__CreateGripperBrush_CMFCVisualManagerOfficeXP__MEAAXXZ,   // 196 +0x620 0x1b0f90
    (void*)&impl__ExtendMenuButton_CMFCVisualManagerOfficeXP__MEAAXPEAVCMFCToolBarMenuButton__AEAVCRect___Z,   // 197 +0x628 0x1b10d0
    (void*)&impl__GetWindowColor_CMFCVisualManagerOfficeXP__MEBAKXZ,   // 198 +0x630 0x1b31a0
    (void*)&impl__OnFillHighlightedArea_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__VCRect__PEAVCBrush__PEAVCMFCToolBarButton___Z,   // 199 +0x638 0x1b2e00
};

// Retail vftable of CMFCVisualManagerOffice2003: mfc140u RVA 0x31c770, 204 slots.
extern "C" void impl__CreateGripperBrush_CMFCVisualManagerOfficeXP__MEAAXXZ();
extern "C" void impl__DrawCheckBox_CMFCBaseVisualManager__UEAAHPEAVCDC__VCRect__HHHH_Z();
extern "C" void impl__DrawComboBorder_CMFCBaseVisualManager__UEAAHPEAVCDC__VCRect__HHH_Z();
extern "C" void impl__DrawComboDropButton_CMFCBaseVisualManager__UEAAHPEAVCDC__VCRect__HHH_Z();
extern "C" void impl__DrawCustomizeButton_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect__HW4AFX_BUTTON_STATE_CMFCVisualManager__HH_Z();
extern "C" void impl__DrawPushButton_CMFCBaseVisualManager__UEAAHPEAVCDC__VCRect__PEAVCMFCButton__I_Z();
extern "C" void impl__DrawRadioButton_CMFCBaseVisualManager__UEAAHPEAVCDC__VCRect__HHHH_Z();
extern "C" void impl__DrawStatusBarProgress_CMFCBaseVisualManager__UEAAHPEAVCDC__PEAVCMFCStatusBar__VCRect__HHKKKH_Z();
extern "C" void impl__DrawTextOnGlass_CMFCVisualManager__UEAAHPEAVCDC__V__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__VCRect__KHK_Z();
extern "C" void impl__ExtendMenuButton_CMFCVisualManagerOfficeXP__MEAAXPEAVCMFCToolBarMenuButton__AEAVCRect___Z();
extern "C" void impl__FillReBarPane_CMFCBaseVisualManager__UEAAXPEAVCDC__PEAVCBasePane__VCRect___Z();
extern "C" void impl__GetAutoHideButtonTextColor_CMFCVisualManagerOfficeXP__MEAAKPEAVCMFCAutoHideButton___Z();
extern "C" void impl__GetBaseThemeColor_CMFCVisualManagerOffice2003__UEAAKXZ();
extern "C" void impl__GetCaptionBarTextColor_CMFCVisualManager__UEAAKPEAVCMFCCaptionBar___Z();
extern "C" void impl__GetHighlightedMenuItemTextColor_CMFCVisualManagerOfficeXP__MEAAKPEAVCMFCToolBarMenuButton___Z();
extern "C" void impl__GetMenuItemTextColor_CMFCVisualManager__UEAAKPEAVCMFCToolBarMenuButton__HH_Z();
extern "C" void impl__GetNcBtnSize_CMFCVisualManager__UEBA_AVCSize__H_Z();
extern "C" void impl__GetPropertyGridGroupColor_CMFCVisualManagerOffice2003__UEAAKPEAVCMFCPropertyGridCtrl___Z();
extern "C" void impl__GetPropertyGridGroupTextColor_CMFCVisualManagerOffice2003__UEAAKPEAVCMFCPropertyGridCtrl___Z();
extern "C" void impl__GetRibbonEditBackgroundColor_CMFCVisualManager__UEAAKPEAVCMFCRibbonRichEditCtrl__HHH_Z();
extern "C" void impl__GetRibbonHyperlinkTextColor_CMFCVisualManager__UEAAKPEAVCMFCRibbonLinkCtrl___Z();
extern "C" void impl__GetRibbonSliderColors_CMFCVisualManagerOfficeXP__MEAAXPEAVCMFCRibbonSlider__HHHAEAK1_Z();
extern "C" void impl__GetRibbonStatusBarTextColor_CMFCVisualManager__UEAAKPEAVCMFCRibbonStatusBar___Z();
extern "C" void impl__GetRuntimeClass_CMFCVisualManagerOffice2003__UEBAPEAUCRuntimeClass__XZ();
extern "C" void impl__GetShowAllMenuItemsHeight_CMFCVisualManagerOffice2003__UEAAHPEAVCDC__AEBVCSize___Z();
extern "C" void impl__GetSmartDockingBaseGuideColors_CMFCVisualManagerOffice2003__UEAAXAEAK0_Z();
extern "C" void impl__GetSmartDockingHighlightToneColor_CMFCVisualManagerOffice2003__UEAAKXZ();
extern "C" void impl__GetStandardWindowsTheme_CMFCBaseVisualManager__UEAA_AW4WinXpTheme_1_XZ();
extern "C" void impl__GetStatusBarPaneTextColor_CMFCVisualManager__UEAAKPEAVCMFCStatusBar__PEAVCMFCStatusBarPaneInfo___Z();
extern "C" void impl__GetTabFrameColors_CMFCVisualManagerOffice2003__UEAAXPEBVCMFCBaseTabCtrl__AEAK11111AEAPEAVCBrush__2_Z();
extern "C" void impl__GetToolTipInfo_CMFCVisualManagerOffice2003__UEAAHAEAVCMFCToolTipInfo__I_Z();
extern "C" void impl__GetToolbarButtonTextColor_CMFCVisualManagerOfficeXP__MEAAKPEAVCMFCToolBarButton__W4AFX_BUTTON_STATE_CMFCVisualManager___Z();
extern "C" void impl__GetToolbarDisabledTextColor_CMFCVisualManager__UEAAKXZ();
extern "C" void impl__GetWindowColor_CMFCVisualManagerOffice2003__MEBAKXZ();
extern "C" void impl__IsToolbarRoundShape_CMFCVisualManagerOffice2003__UEAAHPEAVCMFCToolBar___Z();
extern "C" void impl__ModifyGlobalColors_CMFCVisualManagerOffice2003__MEAAXXZ();
extern "C" void impl__OnActivateApp_CMFCVisualManager__UEAAXPEAVCWnd__H_Z();
extern "C" void impl__OnDrawAutoHideButtonBorder_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect__1PEAVCMFCAutoHideButton___Z();
extern "C" void impl__OnDrawBarGripper_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect__HPEAVCBasePane___Z();
extern "C" void impl__OnDrawBrowseButton_CMFCVisualManagerOffice2003__UEAAHPEAVCDC__VCRect__PEAVCMFCEditBrowseCtrl__W4AFX_BUTTON_STATE_CMFCVisualManager__AEAK_Z();
extern "C" void impl__OnDrawButtonBorder_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__PEAVCMFCToolBarButton__VCRect__W4AFX_BUTTON_STATE_CMFCVisualManager___Z();
extern "C" void impl__OnDrawButtonSeparator_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCToolBarButton__VCRect__W4AFX_BUTTON_STATE_CMFCVisualManager__H_Z();
extern "C" void impl__OnDrawCaptionBarBorder_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__PEAVCMFCCaptionBar__VCRect__KH_Z();
extern "C" void impl__OnDrawCaptionBarButtonBorder_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCCaptionBar__VCRect__HHHHH_Z();
extern "C" void impl__OnDrawCaptionBarInfoArea_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCCaptionBar__VCRect___Z();
extern "C" void impl__OnDrawCaptionButtonIcon_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCCaptionButton__W4IMAGES_IDS_CMenuImages__HHVCPoint___Z();
extern "C" void impl__OnDrawCaptionButton_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCCaptionButton__HHHHH_Z();
extern "C" void impl__OnDrawCheckBoxEx_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect__HHHH_Z();
extern "C" void impl__OnDrawCheckBox_CMFCVisualManager__UEAAXPEAVCDC__VCRect__HHH_Z();
extern "C" void impl__OnDrawComboBorder_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect__HHHPEAVCMFCToolBarComboBoxButton___Z();
extern "C" void impl__OnDrawComboDropButton_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect__HHHPEAVCMFCToolBarComboBoxButton___Z();
extern "C" void impl__OnDrawControlBorder_CMFCVisualManagerOffice2003__UEAAXPEAVCWnd___Z();
extern "C" void impl__OnDrawDefaultRibbonImage_CMFCVisualManager__UEAAXPEAVCDC__VCRect__HHH_Z();
extern "C" void impl__OnDrawEditBorder_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__VCRect__HHPEAVCMFCToolBarEditBoxButton___Z();
extern "C" void impl__OnDrawExpandingBox_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect__HK_Z();
extern "C" void impl__OnDrawFloatingToolbarBorder_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCBaseToolBar__VCRect__2_Z();
extern "C" void impl__OnDrawHeaderCtrlBorder_CMFCVisualManagerOffice2003__UEAAXPEAVCMFCHeaderCtrl__PEAVCDC__AEAVCRect__HH_Z();
extern "C" void impl__OnDrawHeaderCtrlSortArrow_CMFCVisualManager__UEAAXPEAVCMFCHeaderCtrl__PEAVCDC__AEAVCRect__H_Z();
extern "C" void impl__OnDrawMenuArrowOnCustomizeList_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__VCRect__H_Z();
extern "C" void impl__OnDrawMenuBorder_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__PEAVCMFCPopupMenu__VCRect___Z();
extern "C" void impl__OnDrawMenuCheck_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCToolBarMenuButton__VCRect__HH_Z();
extern "C" void impl__OnDrawMenuItemButton_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCToolBarMenuButton__VCRect__HH_Z();
extern "C" void impl__OnDrawMenuLabel_CMFCVisualManagerOfficeXP__MEAAKPEAVCDC__VCRect___Z();
extern "C" void impl__OnDrawMenuResizeBar_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__VCRect__H_Z();
extern "C" void impl__OnDrawMenuScrollButton_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__VCRect__HHHH_Z();
extern "C" void impl__OnDrawMenuShadow_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__AEBVCRect__1HHHPEAVCBitmap__2H_Z();
extern "C" void impl__OnDrawMenuSystemButton_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__VCRect__IIH_Z();
extern "C" void impl__OnDrawMiniFrameBorder_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCPaneFrameWnd__VCRect__2_Z();
extern "C" void impl__OnDrawOutlookBarSplitter_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect___Z();
extern "C" void impl__OnDrawOutlookPageButtonBorder_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__AEAVCRect__HH_Z();
extern "C" void impl__OnDrawPaneBorder_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__PEAVCBasePane__AEAVCRect___Z();
extern "C" void impl__OnDrawPaneCaption_CMFCVisualManagerOffice2003__UEAAKPEAVCDC__PEAVCDockablePane__HVCRect__2_Z();
extern "C" void impl__OnDrawPaneDivider_CMFCVisualManager__UEAAXPEAVCDC__PEAVCPaneDivider__VCRect__H_Z();
extern "C" void impl__OnDrawPopupWindowBorder_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect___Z();
extern "C" void impl__OnDrawPopupWindowButtonBorder_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect__PEAVCMFCDesktopAlertWndButton___Z();
extern "C" void impl__OnDrawPopupWindowCaption_CMFCVisualManagerOffice2003__UEAAKPEAVCDC__VCRect__PEAVCMFCDesktopAlertWnd___Z();
extern "C" void impl__OnDrawPropertySheetListItem_CMFCVisualManagerOfficeXP__MEAAKPEAVCDC__PEAVCMFCPropertySheet__VCRect__HH_Z();
extern "C" void impl__OnDrawRibbonApplicationButton_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonButton___Z();
extern "C" void impl__OnDrawRibbonButtonBorder_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCRibbonButton___Z();
extern "C" void impl__OnDrawRibbonButtonsGroup_CMFCVisualManagerOffice2003__UEAAKPEAVCDC__PEAVCMFCRibbonButtonsGroup__VCRect___Z();
extern "C" void impl__OnDrawRibbonCaptionButton_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonCaptionButton___Z();
extern "C" void impl__OnDrawRibbonCaption_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonBar__VCRect__2_Z();
extern "C" void impl__OnDrawRibbonCategoryCaption_CMFCVisualManagerOffice2003__UEAAKPEAVCDC__PEAVCMFCRibbonContextCaption___Z();
extern "C" void impl__OnDrawRibbonCategoryScroll_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCRibbonCategoryScroll___Z();
extern "C" void impl__OnDrawRibbonCategoryTab_CMFCVisualManagerOffice2003__UEAAKPEAVCDC__PEAVCMFCRibbonTab__H_Z();
extern "C" void impl__OnDrawRibbonCategory_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonCategory__VCRect___Z();
extern "C" void impl__OnDrawRibbonCheckBoxOnList_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonCheckBox__VCRect__HH_Z();
extern "C" void impl__OnDrawRibbonColorPaletteBox_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCRibbonColorButton__PEAVCMFCRibbonGalleryIcon__KVCRect__HHHHH_Z();
extern "C" void impl__OnDrawRibbonDefaultPaneButtonContext_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonButton___Z();
extern "C" void impl__OnDrawRibbonDefaultPaneButtonIndicator_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonButton__VCRect__HH_Z();
extern "C" void impl__OnDrawRibbonDefaultPaneButton_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonButton___Z();
extern "C" void impl__OnDrawRibbonGalleryBorder_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonGallery__VCRect___Z();
extern "C" void impl__OnDrawRibbonGalleryButton_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonGalleryIcon___Z();
extern "C" void impl__OnDrawRibbonKeyTip_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonBaseElement__VCRect__V__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z();
extern "C" void impl__OnDrawRibbonLabel_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonLabel__VCRect___Z();
extern "C" void impl__OnDrawRibbonLaunchButton_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonLaunchButton__PEAVCMFCRibbonPanel___Z();
extern "C" void impl__OnDrawRibbonMainPanelButtonBorder_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonButton___Z();
extern "C" void impl__OnDrawRibbonMainPanelFrame_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonMainPanel__VCRect___Z();
extern "C" void impl__OnDrawRibbonMenuCheckFrame_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCRibbonButton__VCRect___Z();
extern "C" void impl__OnDrawRibbonPanelCaption_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonPanel__VCRect___Z();
extern "C" void impl__OnDrawRibbonPanel_CMFCVisualManager__UEAAKPEAVCDC__PEAVCMFCRibbonPanel__VCRect__2_Z();
extern "C" void impl__OnDrawRibbonProgressBar_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__PEAVCMFCRibbonProgressBar__VCRect__2H_Z();
extern "C" void impl__OnDrawRibbonQuickAccessToolBarSeparator_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__PEAVCMFCRibbonSeparator__VCRect___Z();
extern "C" void impl__OnDrawRibbonRecentFilesFrame_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCRibbonMainPanel__VCRect___Z();
extern "C" void impl__OnDrawRibbonSliderChannel_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__PEAVCMFCRibbonSlider__VCRect___Z();
extern "C" void impl__OnDrawRibbonSliderThumb_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__PEAVCMFCRibbonSlider__VCRect__HHH_Z();
extern "C" void impl__OnDrawRibbonSliderZoomButton_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__PEAVCMFCRibbonSlider__VCRect__HHHH_Z();
extern "C" void impl__OnDrawRibbonStatusBarPane_CMFCVisualManagerOffice2003__UEAAKPEAVCDC__PEAVCMFCRibbonStatusBar__PEAVCMFCRibbonStatusBarPane___Z();
extern "C" void impl__OnDrawRibbonTabsFrame_CMFCVisualManager__UEAAKPEAVCDC__PEAVCMFCRibbonBar__VCRect___Z();
extern "C" void impl__OnDrawScrollButtons_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__AEBVCRect__HHH_Z();
extern "C" void impl__OnDrawSeparator_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__PEAVCBasePane__VCRect__H_Z();
extern "C" void impl__OnDrawShowAllMenuItems_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect__W4AFX_BUTTON_STATE_CMFCVisualManager___Z();
extern "C" void impl__OnDrawSpinButtons_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__VCRect__HHPEAVCMFCSpinButtonCtrl___Z();
extern "C" void impl__OnDrawSplitterBorder_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCSplitterWndEx__VCRect___Z();
extern "C" void impl__OnDrawSplitterBox_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCSplitterWndEx__AEAVCRect___Z();
extern "C" void impl__OnDrawStatusBarPaneBorder_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__PEAVCMFCStatusBar__VCRect__II_Z();
extern "C" void impl__OnDrawStatusBarProgress_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__PEAVCMFCStatusBar__VCRect__HHKKKH_Z();
extern "C" void impl__OnDrawStatusBarSizeBox_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__PEAVCMFCStatusBar__VCRect___Z();
extern "C" void impl__OnDrawTabCloseButton_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__VCRect__PEBVCMFCBaseTabCtrl__HHH_Z();
extern "C" void impl__OnDrawTabContent_CMFCVisualManager__UEAAXPEAVCDC__VCRect__HHPEBVCMFCBaseTabCtrl__K_Z();
extern "C" void impl__OnDrawTabResizeBar_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCBaseTabCtrl__HVCRect__PEAVCBrush__PEAVCPen___Z();
extern "C" void impl__OnDrawTab_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect__HHPEBVCMFCBaseTabCtrl___Z();
extern "C" void impl__OnDrawTabsButtonBorder_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__AEAVCRect__PEAVCMFCButton__IPEAVCMFCBaseTabCtrl___Z();
extern "C" void impl__OnDrawTask_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__PEAVCMFCTasksPaneTask__PEAVCImageList__HH_Z();
extern "C" void impl__OnDrawTasksGroupAreaBorder_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect__HH_Z();
extern "C" void impl__OnDrawTasksGroupCaption_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__PEAVCMFCTasksPaneTaskGroup__HHH_Z();
extern "C" void impl__OnDrawTasksGroupIcon_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCTasksPaneTaskGroup__HHHH_Z();
extern "C" void impl__OnDrawTearOffCaption_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect__H_Z();
extern "C" void impl__OnDrawToolBoxFrame_CMFCVisualManager__UEAAXPEAVCDC__AEBVCRect___Z();
extern "C" void impl__OnEraseMDIClientArea_CMFCVisualManager__UEAAHPEAVCDC__VCRect___Z();
extern "C" void impl__OnErasePopupWindowButton_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect__PEAVCMFCDesktopAlertWndButton___Z();
extern "C" void impl__OnEraseTabsArea_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect__PEBVCMFCBaseTabCtrl___Z();
extern "C" void impl__OnEraseTabsButton_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect__PEAVCMFCButton__PEAVCMFCBaseTabCtrl___Z();
extern "C" void impl__OnEraseTabsFrame_CMFCVisualManagerOffice2003__UEAAHPEAVCDC__VCRect__PEBVCMFCBaseTabCtrl___Z();
extern "C" void impl__OnFillAutoHideButtonBackground_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect__PEAVCMFCAutoHideButton___Z();
extern "C" void impl__OnFillBarBackground_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__PEAVCBasePane__VCRect__2H_Z();
extern "C" void impl__OnFillButtonInterior_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__PEAVCMFCToolBarButton__VCRect__W4AFX_BUTTON_STATE_CMFCVisualManager___Z();
extern "C" void impl__OnFillCaptionBarButton_CMFCVisualManagerOfficeXP__MEAAKPEAVCDC__PEAVCMFCCaptionBar__VCRect__HHHHH_Z();
extern "C" void impl__OnFillCommandsListBackground_CMFCVisualManagerOffice2003__UEAAKPEAVCDC__VCRect__H_Z();
extern "C" void impl__OnFillHeaderCtrlBackground_CMFCVisualManagerOffice2003__UEAAXPEAVCMFCHeaderCtrl__PEAVCDC__VCRect___Z();
extern "C" void impl__OnFillHighlightedArea_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect__PEAVCBrush__PEAVCMFCToolBarButton___Z();
extern "C" void impl__OnFillMiniFrameCaption_CMFCVisualManagerOfficeXP__MEAAKPEAVCDC__VCRect__PEAVCPaneFrameWnd__H_Z();
extern "C" void impl__OnFillOutlookBarCaption_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect__AEAK_Z();
extern "C" void impl__OnFillOutlookPageButton_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__AEBVCRect__HHAEAK_Z();
extern "C" void impl__OnFillPopupWindowBackground_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect___Z();
extern "C" void impl__OnFillRibbonButton_CMFCVisualManagerOfficeXP__MEAAKPEAVCDC__PEAVCMFCRibbonButton___Z();
extern "C" void impl__OnFillRibbonEdit_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonRichEditCtrl__VCRect__HHHAEAK33_Z();
extern "C" void impl__OnFillRibbonMainPanelButton_CMFCVisualManager__UEAAKPEAVCDC__PEAVCMFCRibbonButton___Z();
extern "C" void impl__OnFillRibbonMenuFrame_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCRibbonMainPanel__VCRect___Z();
extern "C" void impl__OnFillRibbonQuickAccessToolBarPopup_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonPanelMenuBar__VCRect___Z();
extern "C" void impl__OnFillSplitterBackground_CMFCVisualManager__UEAAXPEAVCDC__PEAVCSplitterWndEx__VCRect___Z();
extern "C" void impl__OnFillTab_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect__PEAVCBrush__HHPEBVCMFCBaseTabCtrl___Z();
extern "C" void impl__OnFillTasksGroupInterior_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect__H_Z();
extern "C" void impl__OnFillTasksPaneBackground_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect___Z();
extern "C" void impl__OnFillToolTip_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCToolTipCtrl__VCRect__AEAK3_Z();
extern "C" void impl__OnHighlightMenuItem_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCToolBarMenuButton__VCRect__AEAK_Z();
extern "C" void impl__OnHighlightQuickCustomizeMenuButton_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__PEAVCMFCToolBarMenuButton__VCRect___Z();
extern "C" void impl__OnHighlightRarelyUsedMenuItems_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect___Z();
extern "C" void impl__OnNcActivate_CMFCVisualManager__UEAAHPEAVCWnd__H_Z();
extern "C" void impl__OnNcPaint_CMFCVisualManager__UEAAHPEAVCWnd__AEBVCObList__VCRect___Z();
extern "C" void impl__OnSetWindowRegion_CMFCVisualManager__UEAAHPEAVCWnd__VCSize___Z();
extern "C" void impl__OnUpdateSystemColors_CMFCVisualManagerOffice2003__UEAAXXZ();
extern "C" void impl__RibbonCategoryColorToRGB_CMFCVisualManager__UEAAKW4AFX_RibbonCategoryColor___Z();
extern "C" void MS_ABI impl___1CMFCVisualManagerOffice2003__UEAA_XZ(void*);
static void* MS_ABI CMFCVisualManagerOffice2003_DeletingDtor(void* p, unsigned int flags) { impl___1CMFCVisualManagerOffice2003__UEAA_XZ(p); if (flags & 1) ::operator delete(p); return p; }
extern void* const g_retailVft_CMFCVisualManagerOffice2003[204] = {
    (void*)&impl__GetRuntimeClass_CMFCVisualManagerOffice2003__UEBAPEAUCRuntimeClass__XZ,   // 0 +0x0 0x190720
    (void*)&CMFCVisualManagerOffice2003_DeletingDtor,   // 1 +0x8 CMFCVisualManagerOffice2003::~CMFCVisualManagerOffice2003() [vector deleting]
    (void*)&vm27d0,   // 2 +0x10 inline RVA 0x27d0 void CObject::Serialize(CArchive &)
    (void*)&vm27d0,   // 3 +0x18 inline RVA 0x27d0 void CObject::AssertValid() const
    (void*)&vm27d0,   // 4 +0x20 inline RVA 0x27d0 void CObject::Dump(CDumpContext &) const
    (void*)&impl__DrawPushButton_CMFCBaseVisualManager__UEAAHPEAVCDC__VCRect__PEAVCMFCButton__I_Z,   // 5 +0x28 0x18fa40
    (void*)&impl__DrawStatusBarProgress_CMFCBaseVisualManager__UEAAHPEAVCDC__PEAVCMFCStatusBar__VCRect__HHKKKH_Z,   // 6 +0x30 0x18fb40
    (void*)&impl__DrawComboDropButton_CMFCBaseVisualManager__UEAAHPEAVCDC__VCRect__HHH_Z,   // 7 +0x38 0x18fd20
    (void*)&impl__DrawComboBorder_CMFCBaseVisualManager__UEAAHPEAVCDC__VCRect__HHH_Z,   // 8 +0x40 0x18fd90
    (void*)&impl__FillReBarPane_CMFCBaseVisualManager__UEAAXPEAVCDC__PEAVCBasePane__VCRect___Z,   // 9 +0x48 0x18fe40
    (void*)&impl__DrawCheckBox_CMFCBaseVisualManager__UEAAHPEAVCDC__VCRect__HHHH_Z,   // 10 +0x50 0x190010
    (void*)&impl__DrawRadioButton_CMFCBaseVisualManager__UEAAHPEAVCDC__VCRect__HHHH_Z,   // 11 +0x58 0x1900e0
    (void*)&impl__GetStandardWindowsTheme_CMFCBaseVisualManager__UEAA_AW4WinXpTheme_1_XZ,   // 12 +0x60 0x190180
    (void*)&vm190600,   // 13 +0x68 inline RVA 0x190600 BOOL CMFCVisualManagerOffice2003::IsWindowsThemingSupported() const
    (void*)&impl__OnUpdateSystemColors_CMFCVisualManagerOffice2003__UEAAXXZ,   // 14 +0x70 0x192530
    (void*)&impl__OnFillBarBackground_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__PEAVCBasePane__VCRect__2H_Z,   // 15 +0x78 0x190d00
    (void*)&impl__OnDrawPaneBorder_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__PEAVCBasePane__AEAVCRect___Z,   // 16 +0x80 0x191730
    (void*)&impl__OnDrawMenuBorder_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__PEAVCMFCPopupMenu__VCRect___Z,   // 17 +0x88 0x193df0
    (void*)&impl__OnDrawMenuShadow_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__AEBVCRect__1HHHPEAVCBitmap__2H_Z,   // 18 +0x90 0x1aebf0
    (void*)&impl__OnDrawBarGripper_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect__HPEAVCBasePane___Z,   // 19 +0x98 0x1917c0
    (void*)&impl__OnDrawSeparator_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__PEAVCBasePane__VCRect__H_Z,   // 20 +0xa0 0x192170
    (void*)&impl__OnDrawMenuLabel_CMFCVisualManagerOfficeXP__MEAAKPEAVCDC__VCRect___Z,   // 21 +0xa8 0x1b4820
    (void*)&impl__OnDrawPaneCaption_CMFCVisualManagerOffice2003__UEAAKPEAVCDC__PEAVCDockablePane__HVCRect__2_Z,   // 22 +0xb0 0x196620
    (void*)&impl__OnDrawCaptionButton_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCCaptionButton__HHHHH_Z,   // 23 +0xb8 0x1b0490
    (void*)&impl__OnDrawMenuSystemButton_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__VCRect__IIH_Z,   // 24 +0xc0 0x1b1280
    (void*)&impl__OnDrawStatusBarPaneBorder_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__PEAVCMFCStatusBar__VCRect__II_Z,   // 25 +0xc8 0x196560
    (void*)&impl__GetStatusBarPaneTextColor_CMFCVisualManager__UEAAKPEAVCMFCStatusBar__PEAVCMFCStatusBarPaneInfo___Z,   // 26 +0xd0 0x18b870
    (void*)&impl__OnDrawStatusBarProgress_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__PEAVCMFCStatusBar__VCRect__HHKKKH_Z,   // 27 +0xd8 0x196480
    (void*)&impl__OnDrawStatusBarSizeBox_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__PEAVCMFCStatusBar__VCRect___Z,   // 28 +0xe0 0x1972e0
    (void*)&impl__OnDrawComboDropButton_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect__HHHPEAVCMFCToolBarComboBoxButton___Z,   // 29 +0xe8 0x193990
    (void*)&impl__OnDrawComboBorder_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect__HHHPEAVCMFCToolBarComboBoxButton___Z,   // 30 +0xf0 0x191b20
    (void*)&impl__OnDrawEditBorder_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__VCRect__HHPEAVCMFCToolBarEditBoxButton___Z,   // 31 +0xf8 0x1b20d0
    (void*)&impl__OnDrawTearOffCaption_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect__H_Z,   // 32 +0x100 0x193c70
    (void*)&impl__OnDrawMenuResizeBar_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__VCRect__H_Z,   // 33 +0x108 0x1b0c50
    (void*)&impl__OnDrawMenuScrollButton_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__VCRect__HHHH_Z,   // 34 +0x110 0x1b0e30
    (void*)&impl__OnFillButtonInterior_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__PEAVCMFCToolBarButton__VCRect__W4AFX_BUTTON_STATE_CMFCVisualManager___Z,   // 35 +0x118 0x191e90
    (void*)&impl__OnDrawButtonBorder_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__PEAVCMFCToolBarButton__VCRect__W4AFX_BUTTON_STATE_CMFCVisualManager___Z,   // 36 +0x120 0x1920a0
    (void*)&impl__OnDrawButtonSeparator_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCToolBarButton__VCRect__W4AFX_BUTTON_STATE_CMFCVisualManager__H_Z,   // 37 +0x128 0x1b3220
    (void*)&impl__OnHighlightMenuItem_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCToolBarMenuButton__VCRect__AEAK_Z,   // 38 +0x130 0x1afa70
    (void*)&impl__GetHighlightedMenuItemTextColor_CMFCVisualManagerOfficeXP__MEAAKPEAVCMFCToolBarMenuButton___Z,   // 39 +0x138 0x1afb30
    (void*)&vm3a60,   // 40 +0x140 inline RVA 0x3a60 BOOL CMFCVisualManagerOfficeXP::IsHighlightWholeMenuItem()
    (void*)&impl__GetMenuItemTextColor_CMFCVisualManager__UEAAKPEAVCMFCToolBarMenuButton__HH_Z,   // 41 +0x148 0x18b7c0
    (void*)&impl__OnHighlightRarelyUsedMenuItems_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect___Z,   // 42 +0x150 0x196e80
    (void*)&impl__OnDrawMenuCheck_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCToolBarMenuButton__VCRect__HH_Z,   // 43 +0x158 0x184ed0
    (void*)&impl__OnDrawMenuItemButton_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCToolBarMenuButton__VCRect__HH_Z,   // 44 +0x160 0x184f20
    (void*)&vm183f50,   // 45 +0x168 inline RVA 0x183f50 void CMFCVisualManager::OnFillMenuImageRect(CDC *, CMFCToolBarButton *, CRect, CMFCVisualManager::AFX_BUTTON_STATE)
    (void*)&vm71e0,   // 46 +0x170 inline RVA 0x71e0 BOOL CMFCVisualManager::IsOwnerDrawMenuCheck()
    (void*)&impl__GetToolbarButtonTextColor_CMFCVisualManagerOfficeXP__MEAAKPEAVCMFCToolBarButton__W4AFX_BUTTON_STATE_CMFCVisualManager___Z,   // 47 +0x178 0x1b1f50
    (void*)&vm190610,   // 48 +0x180 inline RVA 0x190610 COLORREF CMFCVisualManagerOffice2003::GetToolbarDisabledColor() const
    (void*)&impl__IsToolbarRoundShape_CMFCVisualManagerOffice2003__UEAAHPEAVCMFCToolBar___Z,   // 49 +0x188 0x190cd0
    (void*)&vme190,   // 50 +0x190 inline RVA 0xe190 COLORREF CMFCVisualManagerOfficeXP::GetToolbarHighlightColor()
    (void*)&impl__GetToolbarDisabledTextColor_CMFCVisualManager__UEAAKXZ,   // 51 +0x198 0x184d30
    (void*)&vm71e0,   // 52 +0x1a0 inline RVA 0x71e0 int CMFCVisualManager::GetDockingPaneCaptionExtraHeight() const
    (void*)&impl__GetCaptionBarTextColor_CMFCVisualManager__UEAAKPEAVCMFCCaptionBar___Z,   // 53 +0x1a8 0x1885a0
    (void*)&impl__OnDrawCaptionBarInfoArea_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCCaptionBar__VCRect___Z,   // 54 +0x1b0 0x1b4b60
    (void*)&impl__OnDrawCaptionBarBorder_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__PEAVCMFCCaptionBar__VCRect__KH_Z,   // 55 +0x1b8 0x1938a0
    (void*)&impl__OnFillCaptionBarButton_CMFCVisualManagerOfficeXP__MEAAKPEAVCDC__PEAVCMFCCaptionBar__VCRect__HHHHH_Z,   // 56 +0x1c0 0x1b48f0
    (void*)&impl__OnDrawCaptionBarButtonBorder_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCCaptionBar__VCRect__HHHHH_Z,   // 57 +0x1c8 0x1b4a40
    (void*)&impl__OnFillOutlookPageButton_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__AEBVCRect__HHAEAK_Z,   // 58 +0x1d0 0x191c50
    (void*)&impl__OnDrawOutlookPageButtonBorder_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__AEAVCRect__HH_Z,   // 59 +0x1d8 0x191dc0
    (void*)&impl__OnDrawOutlookBarSplitter_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect___Z,   // 60 +0x1e0 0x196a20
    (void*)&impl__OnFillOutlookBarCaption_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect__AEAK_Z,   // 61 +0x1e8 0x196bb0
    (void*)&impl__OnEraseTabsArea_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect__PEBVCMFCBaseTabCtrl___Z,   // 62 +0x1f0 0x193e90
    (void*)&impl__OnDrawTab_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect__HHPEBVCMFCBaseTabCtrl___Z,   // 63 +0x1f8 0x193ff0
    (void*)&impl__OnFillTab_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect__PEAVCBrush__HHPEBVCMFCBaseTabCtrl___Z,   // 64 +0x200 0x194850
    (void*)&impl__OnDrawTabContent_CMFCVisualManager__UEAAXPEAVCDC__VCRect__HHPEBVCMFCBaseTabCtrl__K_Z,   // 65 +0x208 0x186c80
    (void*)&impl__OnDrawTabCloseButton_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__VCRect__PEBVCMFCBaseTabCtrl__HHH_Z,   // 66 +0x210 0x1b16e0
    (void*)&impl__OnEraseTabsButton_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect__PEAVCMFCButton__PEAVCMFCBaseTabCtrl___Z,   // 67 +0x218 0x194c60
    (void*)&impl__OnDrawTabsButtonBorder_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__AEAVCRect__PEAVCMFCButton__IPEAVCMFCBaseTabCtrl___Z,   // 68 +0x220 0x194f10
    (void*)&impl__GetTabFrameColors_CMFCVisualManagerOffice2003__UEAAXPEBVCMFCBaseTabCtrl__AEAK11111AEAPEAVCBrush__2_Z,   // 69 +0x228 0x195490
    (void*)&impl__OnEraseTabsFrame_CMFCVisualManagerOffice2003__UEAAHPEAVCDC__VCRect__PEBVCMFCBaseTabCtrl___Z,   // 70 +0x230 0x194aa0
    (void*)&vm3a60,   // 71 +0x238 inline RVA 0x3a60 BOOL CMFCVisualManagerOffice2003::IsHighlightOneNoteTabs() const
    (void*)&vm71e0,   // 72 +0x240 inline RVA 0x71e0 BOOL CMFCVisualManager::AlwaysHighlight3DTabs() const
    (void*)&vm88a0,   // 73 +0x248 inline RVA 0x88a0 COLORREF CMFCVisualManager::GetTabTextColor(const CMFCBaseTabCtrl *, int, BOOL)
    (void*)&vm71e0,   // 74 +0x250 inline RVA 0x71e0 int CMFCVisualManager::GetTabHorzMargin(const CMFCBaseTabCtrl *)
    (void*)&impl__OnDrawTabResizeBar_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCBaseTabCtrl__HVCRect__PEAVCBrush__PEAVCPen___Z,   // 75 +0x258 0x187280
    (void*)&vm27d0,   // 76 +0x260 inline RVA 0x27d0 void CMFCVisualManager::AdjustTabTextRect(CRect &)
    (void*)&vm88a0,   // 77 +0x268 inline RVA 0x88a0 int CMFCVisualManager::GetMDITabsBordersSize()
    (void*)&vm88a0,   // 78 +0x270 inline RVA 0x88a0 int CMFCVisualManager::GetDockingTabsBordersSize()
    (void*)&vm71e0,   // 79 +0x278 inline RVA 0x71e0 BOOL CMFCVisualManagerOffice2003::IsDockingTabHasBorder()
    (void*)&impl__OnFillCommandsListBackground_CMFCVisualManagerOffice2003__UEAAKPEAVCDC__VCRect__H_Z,   // 80 +0x280 0x196260
    (void*)&impl__OnDrawMenuArrowOnCustomizeList_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__VCRect__H_Z,   // 81 +0x288 0x1b08c0
    (void*)&vm88e0,   // 82 +0x290 inline RVA 0x88e0 CSize CMFCVisualManager::GetButtonExtraBorder() const
    (void*)&vm88e0,   // 83 +0x298 inline RVA 0x88e0 CSize CMFCVisualManager::GetCaptionButtonExtraBorder() const
    (void*)&impl__OnFillMiniFrameCaption_CMFCVisualManagerOfficeXP__MEAAKPEAVCDC__VCRect__PEAVCPaneFrameWnd__H_Z,   // 84 +0x2a0 0x1b19c0
    (void*)&impl__OnDrawMiniFrameBorder_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCPaneFrameWnd__VCRect__2_Z,   // 85 +0x2a8 0x1b1b20
    (void*)&impl__OnDrawFloatingToolbarBorder_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCBaseToolBar__VCRect__2_Z,   // 86 +0x2b0 0x1b1d60
    (void*)&impl__OnFillHeaderCtrlBackground_CMFCVisualManagerOffice2003__UEAAXPEAVCMFCHeaderCtrl__PEAVCDC__VCRect___Z,   // 87 +0x2b8 0x196600
    (void*)&impl__OnDrawHeaderCtrlBorder_CMFCVisualManagerOffice2003__UEAAXPEAVCMFCHeaderCtrl__PEAVCDC__AEAVCRect__HH_Z,   // 88 +0x2c0 0x197450
    (void*)&impl__OnDrawHeaderCtrlSortArrow_CMFCVisualManager__UEAAXPEAVCMFCHeaderCtrl__PEAVCDC__AEAVCRect__H_Z,   // 89 +0x2c8 0x188e40
    (void*)&impl__OnDrawPropertySheetListItem_CMFCVisualManagerOfficeXP__MEAAKPEAVCDC__PEAVCMFCPropertySheet__VCRect__HH_Z,   // 90 +0x2d0 0x1b4760
    (void*)&impl__OnFillTasksPaneBackground_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect___Z,   // 91 +0x2d8 0x1956f0
    (void*)&impl__OnDrawTasksGroupCaption_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__PEAVCMFCTasksPaneTaskGroup__HHH_Z,   // 92 +0x2e0 0x1957e0
    (void*)&impl__OnDrawTasksGroupIcon_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCTasksPaneTaskGroup__HHHH_Z,   // 93 +0x2e8 0x189520
    (void*)&impl__OnFillTasksGroupInterior_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect__H_Z,   // 94 +0x2f0 0x195da0
    (void*)&impl__OnDrawTasksGroupAreaBorder_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect__HH_Z,   // 95 +0x2f8 0x195ea0
    (void*)&impl__OnDrawTask_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__PEAVCMFCTasksPaneTask__PEAVCImageList__HH_Z,   // 96 +0x300 0x195f40
    (void*)&impl__OnDrawScrollButtons_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__AEBVCRect__HHH_Z,   // 97 +0x308 0x196090
    (void*)&impl__OnDrawToolBoxFrame_CMFCVisualManager__UEAAXPEAVCDC__AEBVCRect___Z,   // 98 +0x310 0x189c50
    (void*)&impl__OnDrawPaneDivider_CMFCVisualManager__UEAAXPEAVCDC__PEAVCPaneDivider__VCRect__H_Z,   // 99 +0x318 0x189cd0
    (void*)&impl__OnDrawExpandingBox_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect__HK_Z,   // 100 +0x320 0x1970f0
    (void*)&impl__GetPropertyGridGroupColor_CMFCVisualManagerOffice2003__UEAAKPEAVCMFCPropertyGridCtrl___Z,   // 101 +0x328 0x1979f0
    (void*)&impl__GetPropertyGridGroupTextColor_CMFCVisualManagerOffice2003__UEAAKPEAVCMFCPropertyGridCtrl___Z,   // 102 +0x330 0x197a00
    (void*)&impl__OnDrawSplitterBorder_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCSplitterWndEx__VCRect___Z,   // 103 +0x338 0x1b2ea0
    (void*)&impl__OnDrawSplitterBox_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCSplitterWndEx__AEAVCRect___Z,   // 104 +0x340 0x1b2f90
    (void*)&impl__OnFillSplitterBackground_CMFCVisualManager__UEAAXPEAVCDC__PEAVCSplitterWndEx__VCRect___Z,   // 105 +0x348 0x189fe0
    (void*)&impl__OnDrawCheckBox_CMFCVisualManager__UEAAXPEAVCDC__VCRect__HHH_Z,   // 106 +0x350 0x18a030
    (void*)&impl__OnDrawCheckBoxEx_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect__HHHH_Z,   // 107 +0x358 0x197950
    (void*)&impl__OnDrawControlBorder_CMFCVisualManagerOffice2003__UEAAXPEAVCWnd___Z,   // 108 +0x360 0x196fa0
    (void*)&vm71e0,   // 109 +0x368 inline RVA 0x71e0 BOOL CMFCVisualManager::HasOverlappedAutoHideButtons() const
    (void*)&impl__OnFillAutoHideButtonBackground_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect__PEAVCMFCAutoHideButton___Z,   // 110 +0x370 0x196770
    (void*)&impl__OnDrawAutoHideButtonBorder_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect__1PEAVCMFCAutoHideButton___Z,   // 111 +0x378 0x196890
    (void*)&impl__GetAutoHideButtonTextColor_CMFCVisualManagerOfficeXP__MEAAKPEAVCMFCAutoHideButton___Z,   // 112 +0x380 0x1b31d0
    (void*)&impl__OnDrawBrowseButton_CMFCVisualManagerOffice2003__UEAAHPEAVCDC__VCRect__PEAVCMFCEditBrowseCtrl__W4AFX_BUTTON_STATE_CMFCVisualManager__AEAK_Z,   // 113 +0x388 0x196cc0
    (void*)&impl__OnDrawSpinButtons_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__VCRect__HHPEAVCMFCSpinButtonCtrl___Z,   // 114 +0x390 0x1b2aa0
    (void*)&vm190620,   // 115 +0x398 inline RVA 0x190620 BOOL CMFCVisualManagerOffice2003::DrawPushButtonWinXP(CDC *, CRect, CMFCButton *, UINT)
    (void*)&vm190650,   // 116 +0x3a0 inline RVA 0x190650 BOOL CMFCVisualManagerOffice2003::DrawComboDropButtonWinXP(CDC *, CRect, BOOL, BOOL, BOOL)
    (void*)&vm190690,   // 117 +0x3a8 inline RVA 0x190690 BOOL CMFCVisualManagerOffice2003::DrawComboBorderWinXP(CDC *, CRect, BOOL, BOOL, BOOL)
    (void*)&impl__GetSmartDockingBaseGuideColors_CMFCVisualManagerOffice2003__UEAAXAEAK0_Z,   // 118 +0x3b0 0x197160
    (void*)&impl__GetSmartDockingHighlightToneColor_CMFCVisualManagerOffice2003__UEAAKXZ,   // 119 +0x3b8 0x197230
    (void*)&vm3a60,   // 120 +0x3c0 inline RVA 0x3a60 AFX_SMARTDOCK_THEME CMFCVisualManager::GetSmartDockingTheme()
    (void*)&impl__OnFillPopupWindowBackground_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect___Z,   // 121 +0x3c8 0x1974b0
    (void*)&impl__OnDrawPopupWindowBorder_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect___Z,   // 122 +0x3d0 0x1975a0
    (void*)&impl__OnDrawPopupWindowCaption_CMFCVisualManagerOffice2003__UEAAKPEAVCDC__VCRect__PEAVCMFCDesktopAlertWnd___Z,   // 123 +0x3d8 0x1975d0
    (void*)&impl__OnErasePopupWindowButton_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect__PEAVCMFCDesktopAlertWndButton___Z,   // 124 +0x3e0 0x197750
    (void*)&impl__OnDrawPopupWindowButtonBorder_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect__PEAVCMFCDesktopAlertWndButton___Z,   // 125 +0x3e8 0x197900
    (void*)&vm71e0,   // 126 +0x3f0 inline RVA 0x71e0 BOOL CMFCVisualManager::IsDefaultWinXPPopupButton(CMFCDesktopAlertWndButton *) const
    (void*)&vm71e0,   // 127 +0x3f8 inline RVA 0x71e0 BOOL CMFCVisualManager::IsOwnerDrawCaption()
    (void*)&impl__OnSetWindowRegion_CMFCVisualManager__UEAAHPEAVCWnd__VCSize___Z,   // 128 +0x400 0x18ede0
    (void*)&impl__OnActivateApp_CMFCVisualManager__UEAAXPEAVCWnd__H_Z,   // 129 +0x408 0x27d0
    (void*)&impl__OnNcPaint_CMFCVisualManager__UEAAHPEAVCWnd__AEBVCObList__VCRect___Z,   // 130 +0x410 0x71e0
    (void*)&impl__OnNcActivate_CMFCVisualManager__UEAAHPEAVCWnd__H_Z,   // 131 +0x418 0x71e0
    (void*)&impl__GetNcBtnSize_CMFCVisualManager__UEBA_AVCSize__H_Z,   // 132 +0x420 0x88e0
    (void*)&impl__OnDrawRibbonTabsFrame_CMFCVisualManager__UEAAKPEAVCDC__PEAVCMFCRibbonBar__VCRect___Z,   // 133 +0x428 0x18c0b0
    (void*)&impl__OnDrawRibbonApplicationButton_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonButton___Z,   // 134 +0x430 0x18bf20
    (void*)&impl__OnDrawRibbonCategory_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonCategory__VCRect___Z,   // 135 +0x438 0x18c170
    (void*)&impl__OnDrawRibbonCategoryTab_CMFCVisualManagerOffice2003__UEAAKPEAVCDC__PEAVCMFCRibbonTab__H_Z,   // 136 +0x440 0x197a10
    (void*)&impl__OnDrawRibbonCategoryScroll_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCRibbonCategoryScroll___Z,   // 137 +0x448 0x1b3ed0
    (void*)&impl__OnDrawRibbonPanel_CMFCVisualManager__UEAAKPEAVCDC__PEAVCMFCRibbonPanel__VCRect__2_Z,   // 138 +0x450 0x18c960
    (void*)&impl__OnDrawRibbonPanelCaption_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonPanel__VCRect___Z,   // 139 +0x458 0x18cb30
    (void*)&impl__OnDrawRibbonLaunchButton_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonLaunchButton__PEAVCMFCRibbonPanel___Z,   // 140 +0x460 0x18cce0
    (void*)&impl__OnDrawRibbonDefaultPaneButton_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonButton___Z,   // 141 +0x468 0x18cdd0
    (void*)&impl__OnDrawRibbonDefaultPaneButtonContext_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonButton___Z,   // 142 +0x470 0x18ce50
    (void*)&impl__OnDrawRibbonDefaultPaneButtonIndicator_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonButton__VCRect__HH_Z,   // 143 +0x478 0x18cf30
    (void*)&impl__OnFillRibbonButton_CMFCVisualManagerOfficeXP__MEAAKPEAVCDC__PEAVCMFCRibbonButton___Z,   // 144 +0x480 0x1b35f0
    (void*)&impl__OnFillRibbonEdit_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonRichEditCtrl__VCRect__HHHAEAK33_Z,   // 145 +0x488 0x18d3e0
    (void*)&impl__OnDrawRibbonButtonBorder_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCRibbonButton___Z,   // 146 +0x490 0x1b3bd0
    (void*)&impl__OnDrawRibbonMenuCheckFrame_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCRibbonButton__VCRect___Z,   // 147 +0x498 0x1b4050
    (void*)&impl__OnFillRibbonMainPanelButton_CMFCVisualManager__UEAAKPEAVCDC__PEAVCMFCRibbonButton___Z,   // 148 +0x4a0 0x18d3a0
    (void*)&impl__OnDrawRibbonMainPanelButtonBorder_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonButton___Z,   // 149 +0x4a8 0x18d3c0
    (void*)&impl__OnDrawRibbonCaption_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonBar__VCRect__2_Z,   // 150 +0x4b0 0x18b8f0
    (void*)&vm71e0,   // 151 +0x4b8 inline RVA 0x71e0 int CMFCVisualManager::GetRibbonQuickAccessToolBarChevronOffset()
    (void*)&vm71e0,   // 152 +0x4c0 inline RVA 0x71e0 int CMFCVisualManager::GetRibbonQuickAccessToolBarRightMargin()
    (void*)&vm183f90,   // 153 +0x4c8 inline RVA 0x183f90 COLORREF CMFCVisualManager::GetRibbonQuickAccessToolBarTextColor(BOOL)
    (void*)&impl__OnDrawRibbonCaptionButton_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonCaptionButton___Z,   // 154 +0x4d0 0x18bc50
    (void*)&impl__OnDrawRibbonButtonsGroup_CMFCVisualManagerOffice2003__UEAAKPEAVCDC__PEAVCMFCRibbonButtonsGroup__VCRect___Z,   // 155 +0x4d8 0x197fc0
    (void*)&impl__OnDrawDefaultRibbonImage_CMFCVisualManager__UEAAXPEAVCDC__VCRect__HHH_Z,   // 156 +0x4e0 0x18bd30
    (void*)&impl__OnDrawRibbonMainPanelFrame_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonMainPanel__VCRect___Z,   // 157 +0x4e8 0x18d990
    (void*)&impl__OnFillRibbonMenuFrame_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCRibbonMainPanel__VCRect___Z,   // 158 +0x4f0 0x1b40b0
    (void*)&impl__OnDrawRibbonRecentFilesFrame_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCRibbonMainPanel__VCRect___Z,   // 159 +0x4f8 0x1b40e0
    (void*)&impl__OnDrawRibbonLabel_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonLabel__VCRect___Z,   // 160 +0x500 0x27d0
    (void*)&impl__OnDrawRibbonGalleryButton_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonGalleryIcon___Z,   // 161 +0x508 0x18db80
    (void*)&impl__OnDrawRibbonGalleryBorder_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonGallery__VCRect___Z,   // 162 +0x510 0x18dbe0
    (void*)&impl__RibbonCategoryColorToRGB_CMFCVisualManager__UEAAKW4AFX_RibbonCategoryColor___Z,   // 163 +0x518 0x18dc60
    (void*)&impl__OnDrawRibbonCategoryCaption_CMFCVisualManagerOffice2003__UEAAKPEAVCDC__PEAVCMFCRibbonContextCaption___Z,   // 164 +0x520 0x198100
    (void*)&impl__OnDrawRibbonStatusBarPane_CMFCVisualManagerOffice2003__UEAAKPEAVCDC__PEAVCMFCRibbonStatusBar__PEAVCMFCRibbonStatusBarPane___Z,   // 165 +0x528 0x1986e0
    (void*)&impl__GetRibbonSliderColors_CMFCVisualManagerOfficeXP__MEAAXPEAVCMFCRibbonSlider__HHHAEAK1_Z,   // 166 +0x530 0x1b4360
    (void*)&impl__OnDrawRibbonSliderZoomButton_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__PEAVCMFCRibbonSlider__VCRect__HHHH_Z,   // 167 +0x538 0x198250
    (void*)&impl__OnDrawRibbonSliderChannel_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__PEAVCMFCRibbonSlider__VCRect___Z,   // 168 +0x540 0x1984e0
    (void*)&impl__OnDrawRibbonSliderThumb_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__PEAVCMFCRibbonSlider__VCRect__HHH_Z,   // 169 +0x548 0x1985d0
    (void*)&impl__OnDrawRibbonProgressBar_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__PEAVCMFCRibbonProgressBar__VCRect__2H_Z,   // 170 +0x550 0x198860
    (void*)&impl__OnFillRibbonQuickAccessToolBarPopup_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonPanelMenuBar__VCRect___Z,   // 171 +0x558 0x18e670
    (void*)&vm183fb0,   // 172 +0x560 inline RVA 0x183fb0 int CMFCVisualManager::GetRibbonPopupBorderSize(const CMFCRibbonPanelMenu *) const
    (void*)&impl__OnDrawRibbonQuickAccessToolBarSeparator_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__PEAVCMFCRibbonSeparator__VCRect___Z,   // 173 +0x568 0x198930
    (void*)&vm71e0,   // 174 +0x570 inline RVA 0x71e0 BOOL CMFCVisualManager::IsLayeredRibbonKeyTip() const
    (void*)&impl__OnDrawRibbonKeyTip_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonBaseElement__VCRect__V__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z,   // 175 +0x578 0x18e790
    (void*)&impl__OnDrawRibbonCheckBoxOnList_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonCheckBox__VCRect__HH_Z,   // 176 +0x580 0x18e990
    (void*)&impl__GetRibbonHyperlinkTextColor_CMFCVisualManager__UEAAKPEAVCMFCRibbonLinkCtrl___Z,   // 177 +0x588 0x18ea20
    (void*)&impl__GetRibbonStatusBarTextColor_CMFCVisualManager__UEAAKPEAVCMFCRibbonStatusBar___Z,   // 178 +0x590 0x18ae00
    (void*)&impl__GetRibbonEditBackgroundColor_CMFCVisualManager__UEAAKPEAVCMFCRibbonRichEditCtrl__HHH_Z,   // 179 +0x598 0x18ead0
    (void*)&impl__OnDrawRibbonColorPaletteBox_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCRibbonColorButton__PEAVCMFCRibbonGalleryIcon__KVCRect__HHHHH_Z,   // 180 +0x5a0 0x1b4510
    (void*)&impl__DrawTextOnGlass_CMFCVisualManager__UEAAHPEAVCDC__V__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__VCRect__KHK_Z,   // 181 +0x5a8 0x18f1d0
    (void*)&impl__OnEraseMDIClientArea_CMFCVisualManager__UEAAHPEAVCDC__VCRect___Z,   // 182 +0x5b0 0x71e0
    (void*)&impl__GetToolTipInfo_CMFCVisualManagerOffice2003__UEAAHAEAVCMFCToolTipInfo__I_Z,   // 183 +0x5b8 0x198a90
    (void*)&impl__OnFillToolTip_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCToolTipCtrl__VCRect__AEAK3_Z,   // 184 +0x5c0 0x18f100
    (void*)&vm5da20,   // 185 +0x5c8 inline RVA 0x5da20 int CMFCVisualManagerOfficeXP::GetMenuImageMargin() const
    (void*)&vm71e0,   // 186 +0x5d0 inline RVA 0x71e0 int CMFCVisualManagerOfficeXP::GetPopupMenuGap() const
    (void*)&vm183fc0,   // 187 +0x5d8 inline RVA 0x183fc0 CRect CMFCVisualManager::GetMenuImageFrameOffset() const
    (void*)&vm3a60,   // 188 +0x5e0 inline RVA 0x3a60 int CMFCVisualManagerOffice2003::GetToolBarCustomizeButtonMargin() const
    (void*)&vm71e0,   // 189 +0x5e8 inline RVA 0x71e0 BOOL CMFCVisualManagerOffice2003::IsOffsetPressedButton() const
    (void*)&vm183fe0,   // 190 +0x5f0 inline RVA 0x183fe0 BOOL CMFCVisualManager::IsOfficeXPStyleMenus() const
    (void*)&vm183fb0,   // 191 +0x5f8 inline RVA 0x183fb0 int CMFCVisualManager::GetPopupMenuBorderSize() const
    (void*)&impl__GetShowAllMenuItemsHeight_CMFCVisualManagerOffice2003__UEAAHPEAVCDC__AEBVCSize___Z,   // 192 +0x600 0x193880
    (void*)&impl__OnDrawShowAllMenuItems_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect__W4AFX_BUTTON_STATE_CMFCVisualManager___Z,   // 193 +0x608 0x193720
    (void*)&impl__OnHighlightQuickCustomizeMenuButton_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__PEAVCMFCToolBarMenuButton__VCRect___Z,   // 194 +0x610 0x197390
    (void*)&impl__OnDrawCaptionButtonIcon_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCCaptionButton__W4IMAGES_IDS_CMenuImages__HHVCPoint___Z,   // 195 +0x618 0x1b0670
    (void*)&impl__CreateGripperBrush_CMFCVisualManagerOfficeXP__MEAAXXZ,   // 196 +0x620 0x1b0f90
    (void*)&impl__ExtendMenuButton_CMFCVisualManagerOfficeXP__MEAAXPEAVCMFCToolBarMenuButton__AEAVCRect___Z,   // 197 +0x628 0x1b10d0
    (void*)&impl__GetWindowColor_CMFCVisualManagerOffice2003__MEBAKXZ,   // 198 +0x630 0x196e50
    (void*)&impl__OnFillHighlightedArea_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect__PEAVCBrush__PEAVCMFCToolBarButton___Z,   // 199 +0x638 0x193480
    (void*)&impl__GetBaseThemeColor_CMFCVisualManagerOffice2003__UEAAKXZ,   // 200 +0x640 0x197340
    (void*)&impl__DrawCustomizeButton_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect__HW4AFX_BUTTON_STATE_CMFCVisualManager__HH_Z,   // 201 +0x648 0x190910
    (void*)&vm1906d0,   // 202 +0x650 inline RVA 0x1906d0 COLORREF CMFCVisualManagerOffice2003::GetHighlightMenuItemColor() const
    (void*)&impl__ModifyGlobalColors_CMFCVisualManagerOffice2003__MEAAXXZ,   // 203 +0x658 0x194f50
};

// Retail vftable of CMFCVisualManagerOffice2007: mfc140u RVA 0x31ce98, 205 slots.
extern "C" void impl__CleanUp_CMFCVisualManagerOffice2007__MEAAXXZ();
extern "C" void impl__CreateGripperBrush_CMFCVisualManagerOfficeXP__MEAAXXZ();
extern "C" void impl__DrawCheckBox_CMFCBaseVisualManager__UEAAHPEAVCDC__VCRect__HHHH_Z();
extern "C" void impl__DrawComboBorder_CMFCBaseVisualManager__UEAAHPEAVCDC__VCRect__HHH_Z();
extern "C" void impl__DrawComboDropButton_CMFCBaseVisualManager__UEAAHPEAVCDC__VCRect__HHH_Z();
extern "C" void impl__DrawCustomizeButton_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect__HW4AFX_BUTTON_STATE_CMFCVisualManager__HH_Z();
extern "C" void impl__DrawPushButton_CMFCBaseVisualManager__UEAAHPEAVCDC__VCRect__PEAVCMFCButton__I_Z();
extern "C" void impl__DrawRadioButton_CMFCBaseVisualManager__UEAAHPEAVCDC__VCRect__HHHH_Z();
extern "C" void impl__DrawStatusBarProgress_CMFCBaseVisualManager__UEAAHPEAVCDC__PEAVCMFCStatusBar__VCRect__HHKKKH_Z();
extern "C" void impl__DrawTextOnGlass_CMFCVisualManager__UEAAHPEAVCDC__V__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__VCRect__KHK_Z();
extern "C" void impl__ExtendMenuButton_CMFCVisualManagerOfficeXP__MEAAXPEAVCMFCToolBarMenuButton__AEAVCRect___Z();
extern "C" void impl__FillReBarPane_CMFCBaseVisualManager__UEAAXPEAVCDC__PEAVCBasePane__VCRect___Z();
extern "C" void impl__GetAutoHideButtonTextColor_CMFCVisualManagerOfficeXP__MEAAKPEAVCMFCAutoHideButton___Z();
extern "C" void impl__GetBaseThemeColor_CMFCVisualManagerOffice2003__UEAAKXZ();
extern "C" void impl__GetCaptionBarTextColor_CMFCVisualManagerOffice2007__UEAAKPEAVCMFCCaptionBar___Z();
extern "C" void impl__GetHighlightedMenuItemTextColor_CMFCVisualManagerOffice2007__UEAAKPEAVCMFCToolBarMenuButton___Z();
extern "C" void impl__GetMenuItemTextColor_CMFCVisualManagerOffice2007__UEAAKPEAVCMFCToolBarMenuButton__HH_Z();
extern "C" void impl__GetNcBtnSize_CMFCVisualManagerOffice2007__UEBA_AVCSize__H_Z();
extern "C" void impl__GetPropertyGridGroupColor_CMFCVisualManagerOffice2003__UEAAKPEAVCMFCPropertyGridCtrl___Z();
extern "C" void impl__GetPropertyGridGroupTextColor_CMFCVisualManagerOffice2003__UEAAKPEAVCMFCPropertyGridCtrl___Z();
extern "C" void impl__GetRibbonEditBackgroundColor_CMFCVisualManagerOffice2007__UEAAKPEAVCMFCRibbonRichEditCtrl__HHH_Z();
extern "C" void impl__GetRibbonHyperlinkTextColor_CMFCVisualManagerOffice2007__UEAAKPEAVCMFCRibbonLinkCtrl___Z();
extern "C" void impl__GetRibbonPopupBorderSize_CMFCVisualManagerOffice2007__UEBAHPEBVCMFCRibbonPanelMenu___Z();
extern "C" void impl__GetRibbonQuickAccessToolBarRightMargin_CMFCVisualManagerOffice2007__UEAAHXZ();
extern "C" void impl__GetRibbonSliderColors_CMFCVisualManagerOfficeXP__MEAAXPEAVCMFCRibbonSlider__HHHAEAK1_Z();
extern "C" void impl__GetRibbonStatusBarTextColor_CMFCVisualManagerOffice2007__UEAAKPEAVCMFCRibbonStatusBar___Z();
extern "C" void impl__GetRuntimeClass_CMFCVisualManagerOffice2007__UEBAPEAUCRuntimeClass__XZ();
extern "C" void impl__GetShowAllMenuItemsHeight_CMFCVisualManagerOffice2007__UEAAHPEAVCDC__AEBVCSize___Z();
extern "C" void impl__GetSmartDockingBaseGuideColors_CMFCVisualManagerOffice2003__UEAAXAEAK0_Z();
extern "C" void impl__GetSmartDockingHighlightToneColor_CMFCVisualManagerOffice2003__UEAAKXZ();
extern "C" void impl__GetSmartDockingTheme_CMFCVisualManagerOffice2007__UEAA_AW4AFX_SMARTDOCK_THEME__XZ();
extern "C" void impl__GetStandardWindowsTheme_CMFCBaseVisualManager__UEAA_AW4WinXpTheme_1_XZ();
extern "C" void impl__GetStatusBarPaneTextColor_CMFCVisualManagerOffice2007__UEAAKPEAVCMFCStatusBar__PEAVCMFCStatusBarPaneInfo___Z();
extern "C" void impl__GetTabFrameColors_CMFCVisualManagerOffice2007__UEAAXPEBVCMFCBaseTabCtrl__AEAK11111AEAPEAVCBrush__2_Z();
extern "C" void impl__GetTabHorzMargin_CMFCVisualManagerOffice2007__UEAAHPEBVCMFCBaseTabCtrl___Z();
extern "C" void impl__GetTabTextColor_CMFCVisualManagerOffice2007__UEAAKPEBVCMFCBaseTabCtrl__HH_Z();
extern "C" void impl__GetToolTipInfo_CMFCVisualManagerOffice2007__UEAAHAEAVCMFCToolTipInfo__I_Z();
extern "C" void impl__GetToolbarButtonTextColor_CMFCVisualManagerOffice2007__UEAAKPEAVCMFCToolBarButton__W4AFX_BUTTON_STATE_CMFCVisualManager___Z();
extern "C" void impl__GetWindowColor_CMFCVisualManagerOffice2003__MEBAKXZ();
extern "C" void impl__IsHighlightWholeMenuItem_CMFCVisualManagerOffice2007__UEAAHXZ();
extern "C" void impl__IsOwnerDrawMenuCheck_CMFCVisualManagerOffice2007__UEAAHXZ();
extern "C" void impl__IsToolbarRoundShape_CMFCVisualManagerOffice2003__UEAAHPEAVCMFCToolBar___Z();
extern "C" void impl__ModifyGlobalColors_CMFCVisualManagerOffice2003__MEAAXXZ();
extern "C" void impl__OnActivateApp_CMFCVisualManager__UEAAXPEAVCWnd__H_Z();
extern "C" void impl__OnDrawAutoHideButtonBorder_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect__1PEAVCMFCAutoHideButton___Z();
extern "C" void impl__OnDrawBarGripper_CMFCVisualManagerOffice2007__UEAAXPEAVCDC__VCRect__HPEAVCBasePane___Z();
extern "C" void impl__OnDrawBrowseButton_CMFCVisualManagerOffice2003__UEAAHPEAVCDC__VCRect__PEAVCMFCEditBrowseCtrl__W4AFX_BUTTON_STATE_CMFCVisualManager__AEAK_Z();
extern "C" void impl__OnDrawButtonBorder_CMFCVisualManagerOffice2007__UEAAXPEAVCDC__PEAVCMFCToolBarButton__VCRect__W4AFX_BUTTON_STATE_CMFCVisualManager___Z();
extern "C" void impl__OnDrawButtonSeparator_CMFCVisualManagerOffice2007__UEAAXPEAVCDC__PEAVCMFCToolBarButton__VCRect__W4AFX_BUTTON_STATE_CMFCVisualManager__H_Z();
extern "C" void impl__OnDrawCaptionBarBorder_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__PEAVCMFCCaptionBar__VCRect__KH_Z();
extern "C" void impl__OnDrawCaptionBarButtonBorder_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCCaptionBar__VCRect__HHHHH_Z();
extern "C" void impl__OnDrawCaptionBarInfoArea_CMFCVisualManagerOffice2007__UEAAXPEAVCDC__PEAVCMFCCaptionBar__VCRect___Z();
extern "C" void impl__OnDrawCaptionButtonIcon_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCCaptionButton__W4IMAGES_IDS_CMenuImages__HHVCPoint___Z();
extern "C" void impl__OnDrawCaptionButton_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCCaptionButton__HHHHH_Z();
extern "C" void impl__OnDrawCheckBoxEx_CMFCVisualManagerOffice2007__UEAAXPEAVCDC__VCRect__HHHH_Z();
extern "C" void impl__OnDrawCheckBox_CMFCVisualManager__UEAAXPEAVCDC__VCRect__HHH_Z();
extern "C" void impl__OnDrawComboBorder_CMFCVisualManagerOffice2007__UEAAXPEAVCDC__VCRect__HHHPEAVCMFCToolBarComboBoxButton___Z();
extern "C" void impl__OnDrawComboDropButton_CMFCVisualManagerOffice2007__UEAAXPEAVCDC__VCRect__HHHPEAVCMFCToolBarComboBoxButton___Z();
extern "C" void impl__OnDrawControlBorder_CMFCVisualManagerOffice2003__UEAAXPEAVCWnd___Z();
extern "C" void impl__OnDrawDefaultRibbonImage_CMFCVisualManagerOffice2007__UEAAXPEAVCDC__VCRect__HHH_Z();
extern "C" void impl__OnDrawEditBorder_CMFCVisualManagerOffice2007__UEAAXPEAVCDC__VCRect__HHPEAVCMFCToolBarEditBoxButton___Z();
extern "C" void impl__OnDrawExpandingBox_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect__HK_Z();
extern "C" void impl__OnDrawFloatingToolbarBorder_CMFCVisualManagerOffice2007__UEAAXPEAVCDC__PEAVCMFCBaseToolBar__VCRect__2_Z();
extern "C" void impl__OnDrawHeaderCtrlBorder_CMFCVisualManagerOffice2007__UEAAXPEAVCMFCHeaderCtrl__PEAVCDC__AEAVCRect__HH_Z();
extern "C" void impl__OnDrawHeaderCtrlSortArrow_CMFCVisualManager__UEAAXPEAVCMFCHeaderCtrl__PEAVCDC__AEAVCRect__H_Z();
extern "C" void impl__OnDrawMenuArrowOnCustomizeList_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__VCRect__H_Z();
extern "C" void impl__OnDrawMenuBorder_CMFCVisualManagerOffice2007__UEAAXPEAVCDC__PEAVCMFCPopupMenu__VCRect___Z();
extern "C" void impl__OnDrawMenuCheck_CMFCVisualManagerOffice2007__UEAAXPEAVCDC__PEAVCMFCToolBarMenuButton__VCRect__HH_Z();
extern "C" void impl__OnDrawMenuItemButton_CMFCVisualManagerOffice2007__UEAAXPEAVCDC__PEAVCMFCToolBarMenuButton__VCRect__HH_Z();
extern "C" void impl__OnDrawMenuLabel_CMFCVisualManagerOffice2007__UEAAKPEAVCDC__VCRect___Z();
extern "C" void impl__OnDrawMenuResizeBar_CMFCVisualManagerOffice2007__UEAAXPEAVCDC__VCRect__H_Z();
extern "C" void impl__OnDrawMenuScrollButton_CMFCVisualManagerOffice2007__UEAAXPEAVCDC__VCRect__HHHH_Z();
extern "C" void impl__OnDrawMenuShadow_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__AEBVCRect__1HHHPEAVCBitmap__2H_Z();
extern "C" void impl__OnDrawMenuSystemButton_CMFCVisualManagerOffice2007__UEAAXPEAVCDC__VCRect__IIH_Z();
extern "C" void impl__OnDrawMiniFrameBorder_CMFCVisualManagerOffice2007__UEAAXPEAVCDC__PEAVCPaneFrameWnd__VCRect__2_Z();
extern "C" void impl__OnDrawOutlookBarSplitter_CMFCVisualManagerOffice2007__UEAAXPEAVCDC__VCRect___Z();
extern "C" void impl__OnDrawOutlookPageButtonBorder_CMFCVisualManagerOffice2007__UEAAXPEAVCDC__AEAVCRect__HH_Z();
extern "C" void impl__OnDrawPaneBorder_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__PEAVCBasePane__AEAVCRect___Z();
extern "C" void impl__OnDrawPaneCaption_CMFCVisualManagerOffice2007__UEAAKPEAVCDC__PEAVCDockablePane__HVCRect__2_Z();
extern "C" void impl__OnDrawPaneDivider_CMFCVisualManager__UEAAXPEAVCDC__PEAVCPaneDivider__VCRect__H_Z();
extern "C" void impl__OnDrawPopupWindowBorder_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect___Z();
extern "C" void impl__OnDrawPopupWindowButtonBorder_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect__PEAVCMFCDesktopAlertWndButton___Z();
extern "C" void impl__OnDrawPopupWindowCaption_CMFCVisualManagerOffice2007__UEAAKPEAVCDC__VCRect__PEAVCMFCDesktopAlertWnd___Z();
extern "C" void impl__OnDrawPropertySheetListItem_CMFCVisualManagerOffice2007__UEAAKPEAVCDC__PEAVCMFCPropertySheet__VCRect__HH_Z();
extern "C" void impl__OnDrawRibbonApplicationButton_CMFCVisualManagerOffice2007__UEAAXPEAVCDC__PEAVCMFCRibbonButton___Z();
extern "C" void impl__OnDrawRibbonButtonBorder_CMFCVisualManagerOffice2007__UEAAXPEAVCDC__PEAVCMFCRibbonButton___Z();
extern "C" void impl__OnDrawRibbonButtonsGroup_CMFCVisualManagerOffice2007__UEAAKPEAVCDC__PEAVCMFCRibbonButtonsGroup__VCRect___Z();
extern "C" void impl__OnDrawRibbonCaptionButton_CMFCVisualManagerOffice2007__UEAAXPEAVCDC__PEAVCMFCRibbonCaptionButton___Z();
extern "C" void impl__OnDrawRibbonCaption_CMFCVisualManagerOffice2007__UEAAXPEAVCDC__PEAVCMFCRibbonBar__VCRect__2_Z();
extern "C" void impl__OnDrawRibbonCategoryCaption_CMFCVisualManagerOffice2007__UEAAKPEAVCDC__PEAVCMFCRibbonContextCaption___Z();
extern "C" void impl__OnDrawRibbonCategoryScroll_CMFCVisualManagerOffice2007__UEAAXPEAVCDC__PEAVCRibbonCategoryScroll___Z();
extern "C" void impl__OnDrawRibbonCategoryTab_CMFCVisualManagerOffice2007__UEAAKPEAVCDC__PEAVCMFCRibbonTab__H_Z();
extern "C" void impl__OnDrawRibbonCategory_CMFCVisualManagerOffice2007__UEAAXPEAVCDC__PEAVCMFCRibbonCategory__VCRect___Z();
extern "C" void impl__OnDrawRibbonCheckBoxOnList_CMFCVisualManagerOffice2007__UEAAXPEAVCDC__PEAVCMFCRibbonCheckBox__VCRect__HH_Z();
extern "C" void impl__OnDrawRibbonColorPaletteBox_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCRibbonColorButton__PEAVCMFCRibbonGalleryIcon__KVCRect__HHHHH_Z();
extern "C" void impl__OnDrawRibbonDefaultPaneButtonContext_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonButton___Z();
extern "C" void impl__OnDrawRibbonDefaultPaneButtonIndicator_CMFCVisualManagerOffice2007__UEAAXPEAVCDC__PEAVCMFCRibbonButton__VCRect__HH_Z();
extern "C" void impl__OnDrawRibbonDefaultPaneButton_CMFCVisualManagerOffice2007__UEAAXPEAVCDC__PEAVCMFCRibbonButton___Z();
extern "C" void impl__OnDrawRibbonGalleryBorder_CMFCVisualManagerOffice2007__UEAAXPEAVCDC__PEAVCMFCRibbonGallery__VCRect___Z();
extern "C" void impl__OnDrawRibbonGalleryButton_CMFCVisualManagerOffice2007__UEAAXPEAVCDC__PEAVCMFCRibbonGalleryIcon___Z();
extern "C" void impl__OnDrawRibbonKeyTip_CMFCVisualManagerOffice2007__UEAAXPEAVCDC__PEAVCMFCRibbonBaseElement__VCRect__V__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z();
extern "C" void impl__OnDrawRibbonLabel_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonLabel__VCRect___Z();
extern "C" void impl__OnDrawRibbonLaunchButton_CMFCVisualManagerOffice2007__UEAAXPEAVCDC__PEAVCMFCRibbonLaunchButton__PEAVCMFCRibbonPanel___Z();
extern "C" void impl__OnDrawRibbonMainPanelButtonBorder_CMFCVisualManagerOffice2007__UEAAXPEAVCDC__PEAVCMFCRibbonButton___Z();
extern "C" void impl__OnDrawRibbonMainPanelFrame_CMFCVisualManagerOffice2007__UEAAXPEAVCDC__PEAVCMFCRibbonMainPanel__VCRect___Z();
extern "C" void impl__OnDrawRibbonMenuCheckFrame_CMFCVisualManagerOffice2007__UEAAXPEAVCDC__PEAVCMFCRibbonButton__VCRect___Z();
extern "C" void impl__OnDrawRibbonPanelCaption_CMFCVisualManagerOffice2007__UEAAXPEAVCDC__PEAVCMFCRibbonPanel__VCRect___Z();
extern "C" void impl__OnDrawRibbonPanel_CMFCVisualManagerOffice2007__UEAAKPEAVCDC__PEAVCMFCRibbonPanel__VCRect__2_Z();
extern "C" void impl__OnDrawRibbonProgressBar_CMFCVisualManagerOffice2007__UEAAXPEAVCDC__PEAVCMFCRibbonProgressBar__VCRect__2H_Z();
extern "C" void impl__OnDrawRibbonQuickAccessToolBarSeparator_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__PEAVCMFCRibbonSeparator__VCRect___Z();
extern "C" void impl__OnDrawRibbonRecentFilesFrame_CMFCVisualManagerOffice2007__UEAAXPEAVCDC__PEAVCMFCRibbonMainPanel__VCRect___Z();
extern "C" void impl__OnDrawRibbonSliderChannel_CMFCVisualManagerOffice2007__UEAAXPEAVCDC__PEAVCMFCRibbonSlider__VCRect___Z();
extern "C" void impl__OnDrawRibbonSliderThumb_CMFCVisualManagerOffice2007__UEAAXPEAVCDC__PEAVCMFCRibbonSlider__VCRect__HHH_Z();
extern "C" void impl__OnDrawRibbonSliderZoomButton_CMFCVisualManagerOffice2007__UEAAXPEAVCDC__PEAVCMFCRibbonSlider__VCRect__HHHH_Z();
extern "C" void impl__OnDrawRibbonStatusBarPane_CMFCVisualManagerOffice2007__UEAAKPEAVCDC__PEAVCMFCRibbonStatusBar__PEAVCMFCRibbonStatusBarPane___Z();
extern "C" void impl__OnDrawRibbonTabsFrame_CMFCVisualManagerOffice2007__UEAAKPEAVCDC__PEAVCMFCRibbonBar__VCRect___Z();
extern "C" void impl__OnDrawScrollButtons_CMFCVisualManagerOffice2007__UEAAXPEAVCDC__AEBVCRect__HHH_Z();
extern "C" void impl__OnDrawSeparator_CMFCVisualManagerOffice2007__UEAAXPEAVCDC__PEAVCBasePane__VCRect__H_Z();
extern "C" void impl__OnDrawShowAllMenuItems_CMFCVisualManagerOffice2007__UEAAXPEAVCDC__VCRect__W4AFX_BUTTON_STATE_CMFCVisualManager___Z();
extern "C" void impl__OnDrawSpinButtons_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__VCRect__HHPEAVCMFCSpinButtonCtrl___Z();
extern "C" void impl__OnDrawSplitterBorder_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCSplitterWndEx__VCRect___Z();
extern "C" void impl__OnDrawSplitterBox_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCSplitterWndEx__AEAVCRect___Z();
extern "C" void impl__OnDrawStatusBarPaneBorder_CMFCVisualManagerOffice2007__UEAAXPEAVCDC__PEAVCMFCStatusBar__VCRect__II_Z();
extern "C" void impl__OnDrawStatusBarProgress_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__PEAVCMFCStatusBar__VCRect__HHKKKH_Z();
extern "C" void impl__OnDrawStatusBarSizeBox_CMFCVisualManagerOffice2007__UEAAXPEAVCDC__PEAVCMFCStatusBar__VCRect___Z();
extern "C" void impl__OnDrawTabCloseButton_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__VCRect__PEBVCMFCBaseTabCtrl__HHH_Z();
extern "C" void impl__OnDrawTabContent_CMFCVisualManager__UEAAXPEAVCDC__VCRect__HHPEBVCMFCBaseTabCtrl__K_Z();
extern "C" void impl__OnDrawTabResizeBar_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCBaseTabCtrl__HVCRect__PEAVCBrush__PEAVCPen___Z();
extern "C" void impl__OnDrawTab_CMFCVisualManagerOffice2007__UEAAXPEAVCDC__VCRect__HHPEBVCMFCBaseTabCtrl___Z();
extern "C" void impl__OnDrawTabsButtonBorder_CMFCVisualManagerOffice2007__UEAAXPEAVCDC__AEAVCRect__PEAVCMFCButton__IPEAVCMFCBaseTabCtrl___Z();
extern "C" void impl__OnDrawTask_CMFCVisualManagerOffice2007__UEAAXPEAVCDC__PEAVCMFCTasksPaneTask__PEAVCImageList__HH_Z();
extern "C" void impl__OnDrawTasksGroupAreaBorder_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect__HH_Z();
extern "C" void impl__OnDrawTasksGroupCaption_CMFCVisualManagerOffice2007__UEAAXPEAVCDC__PEAVCMFCTasksPaneTaskGroup__HHH_Z();
extern "C" void impl__OnDrawTasksGroupIcon_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCTasksPaneTaskGroup__HHHH_Z();
extern "C" void impl__OnDrawTearOffCaption_CMFCVisualManagerOffice2007__UEAAXPEAVCDC__VCRect__H_Z();
extern "C" void impl__OnDrawToolBoxFrame_CMFCVisualManager__UEAAXPEAVCDC__AEBVCRect___Z();
extern "C" void impl__OnEraseMDIClientArea_CMFCVisualManagerOffice2007__UEAAHPEAVCDC__VCRect___Z();
extern "C" void impl__OnErasePopupWindowButton_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect__PEAVCMFCDesktopAlertWndButton___Z();
extern "C" void impl__OnEraseTabsArea_CMFCVisualManagerOffice2007__UEAAXPEAVCDC__VCRect__PEBVCMFCBaseTabCtrl___Z();
extern "C" void impl__OnEraseTabsButton_CMFCVisualManagerOffice2007__UEAAXPEAVCDC__VCRect__PEAVCMFCButton__PEAVCMFCBaseTabCtrl___Z();
extern "C" void impl__OnEraseTabsFrame_CMFCVisualManagerOffice2007__UEAAHPEAVCDC__VCRect__PEBVCMFCBaseTabCtrl___Z();
extern "C" void impl__OnFillAutoHideButtonBackground_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect__PEAVCMFCAutoHideButton___Z();
extern "C" void impl__OnFillBarBackground_CMFCVisualManagerOffice2007__UEAAXPEAVCDC__PEAVCBasePane__VCRect__2H_Z();
extern "C" void impl__OnFillButtonInterior_CMFCVisualManagerOffice2007__UEAAXPEAVCDC__PEAVCMFCToolBarButton__VCRect__W4AFX_BUTTON_STATE_CMFCVisualManager___Z();
extern "C" void impl__OnFillCaptionBarButton_CMFCVisualManagerOffice2007__UEAAKPEAVCDC__PEAVCMFCCaptionBar__VCRect__HHHHH_Z();
extern "C" void impl__OnFillCommandsListBackground_CMFCVisualManagerOffice2003__UEAAKPEAVCDC__VCRect__H_Z();
extern "C" void impl__OnFillHeaderCtrlBackground_CMFCVisualManagerOffice2003__UEAAXPEAVCMFCHeaderCtrl__PEAVCDC__VCRect___Z();
extern "C" void impl__OnFillHighlightedArea_CMFCVisualManagerOffice2007__UEAAXPEAVCDC__VCRect__PEAVCBrush__PEAVCMFCToolBarButton___Z();
extern "C" void impl__OnFillMiniFrameCaption_CMFCVisualManagerOffice2007__UEAAKPEAVCDC__VCRect__PEAVCPaneFrameWnd__H_Z();
extern "C" void impl__OnFillOutlookBarCaption_CMFCVisualManagerOffice2007__UEAAXPEAVCDC__VCRect__AEAK_Z();
extern "C" void impl__OnFillOutlookPageButton_CMFCVisualManagerOffice2007__UEAAXPEAVCDC__AEBVCRect__HHAEAK_Z();
extern "C" void impl__OnFillPopupWindowBackground_CMFCVisualManagerOffice2007__UEAAXPEAVCDC__VCRect___Z();
extern "C" void impl__OnFillRibbonButton_CMFCVisualManagerOffice2007__UEAAKPEAVCDC__PEAVCMFCRibbonButton___Z();
extern "C" void impl__OnFillRibbonEdit_CMFCVisualManagerOffice2007__UEAAXPEAVCDC__PEAVCMFCRibbonRichEditCtrl__VCRect__HHHAEAK33_Z();
extern "C" void impl__OnFillRibbonMainPanelButton_CMFCVisualManagerOffice2007__UEAAKPEAVCDC__PEAVCMFCRibbonButton___Z();
extern "C" void impl__OnFillRibbonMenuFrame_CMFCVisualManagerOffice2007__UEAAXPEAVCDC__PEAVCMFCRibbonMainPanel__VCRect___Z();
extern "C" void impl__OnFillRibbonQuickAccessToolBarPopup_CMFCVisualManagerOffice2007__UEAAXPEAVCDC__PEAVCMFCRibbonPanelMenuBar__VCRect___Z();
extern "C" void impl__OnFillSplitterBackground_CMFCVisualManager__UEAAXPEAVCDC__PEAVCSplitterWndEx__VCRect___Z();
extern "C" void impl__OnFillTab_CMFCVisualManagerOffice2007__UEAAXPEAVCDC__VCRect__PEAVCBrush__HHPEBVCMFCBaseTabCtrl___Z();
extern "C" void impl__OnFillTasksGroupInterior_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect__H_Z();
extern "C" void impl__OnFillTasksPaneBackground_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect___Z();
extern "C" void impl__OnFillToolTip_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCToolTipCtrl__VCRect__AEAK3_Z();
extern "C" void impl__OnHighlightMenuItem_CMFCVisualManagerOffice2007__UEAAXPEAVCDC__PEAVCMFCToolBarMenuButton__VCRect__AEAK_Z();
extern "C" void impl__OnHighlightQuickCustomizeMenuButton_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__PEAVCMFCToolBarMenuButton__VCRect___Z();
extern "C" void impl__OnHighlightRarelyUsedMenuItems_CMFCVisualManagerOffice2007__UEAAXPEAVCDC__VCRect___Z();
extern "C" void impl__OnNcActivate_CMFCVisualManagerOffice2007__UEAAHPEAVCWnd__H_Z();
extern "C" void impl__OnNcPaint_CMFCVisualManagerOffice2007__UEAAHPEAVCWnd__AEBVCObList__VCRect___Z();
extern "C" void impl__OnSetWindowRegion_CMFCVisualManagerOffice2007__UEAAHPEAVCWnd__VCSize___Z();
extern "C" void impl__OnUpdateSystemColors_CMFCVisualManagerOffice2007__UEAAXXZ();
extern "C" void impl__RibbonCategoryColorToRGB_CMFCVisualManager__UEAAKW4AFX_RibbonCategoryColor___Z();
extern "C" void MS_ABI impl___1CMFCVisualManagerOffice2007__MEAA_XZ(void*);
static void* MS_ABI CMFCVisualManagerOffice2007_DeletingDtor(void* p, unsigned int flags) { impl___1CMFCVisualManagerOffice2007__MEAA_XZ(p); if (flags & 1) ::operator delete(p); return p; }
extern void* const g_retailVft_CMFCVisualManagerOffice2007[205] = {
    (void*)&impl__GetRuntimeClass_CMFCVisualManagerOffice2007__UEBAPEAUCRuntimeClass__XZ,   // 0 +0x0 0x199600
    (void*)&CMFCVisualManagerOffice2007_DeletingDtor,   // 1 +0x8 CMFCVisualManagerOffice2007::~CMFCVisualManagerOffice2007() [vector deleting]
    (void*)&vm27d0,   // 2 +0x10 inline RVA 0x27d0 void CObject::Serialize(CArchive &)
    (void*)&vm27d0,   // 3 +0x18 inline RVA 0x27d0 void CObject::AssertValid() const
    (void*)&vm27d0,   // 4 +0x20 inline RVA 0x27d0 void CObject::Dump(CDumpContext &) const
    (void*)&impl__DrawPushButton_CMFCBaseVisualManager__UEAAHPEAVCDC__VCRect__PEAVCMFCButton__I_Z,   // 5 +0x28 0x18fa40
    (void*)&impl__DrawStatusBarProgress_CMFCBaseVisualManager__UEAAHPEAVCDC__PEAVCMFCStatusBar__VCRect__HHKKKH_Z,   // 6 +0x30 0x18fb40
    (void*)&impl__DrawComboDropButton_CMFCBaseVisualManager__UEAAHPEAVCDC__VCRect__HHH_Z,   // 7 +0x38 0x18fd20
    (void*)&impl__DrawComboBorder_CMFCBaseVisualManager__UEAAHPEAVCDC__VCRect__HHH_Z,   // 8 +0x40 0x18fd90
    (void*)&impl__FillReBarPane_CMFCBaseVisualManager__UEAAXPEAVCDC__PEAVCBasePane__VCRect___Z,   // 9 +0x48 0x18fe40
    (void*)&impl__DrawCheckBox_CMFCBaseVisualManager__UEAAHPEAVCDC__VCRect__HHHH_Z,   // 10 +0x50 0x190010
    (void*)&impl__DrawRadioButton_CMFCBaseVisualManager__UEAAHPEAVCDC__VCRect__HHHH_Z,   // 11 +0x58 0x1900e0
    (void*)&impl__GetStandardWindowsTheme_CMFCBaseVisualManager__UEAA_AW4WinXpTheme_1_XZ,   // 12 +0x60 0x190180
    (void*)&vm190600,   // 13 +0x68 inline RVA 0x190600 BOOL CMFCVisualManagerOffice2003::IsWindowsThemingSupported() const
    (void*)&impl__OnUpdateSystemColors_CMFCVisualManagerOffice2007__UEAAXXZ,   // 14 +0x70 0x19b690
    (void*)&impl__OnFillBarBackground_CMFCVisualManagerOffice2007__UEAAXPEAVCDC__PEAVCBasePane__VCRect__2H_Z,   // 15 +0x78 0x1a4470
    (void*)&impl__OnDrawPaneBorder_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__PEAVCBasePane__AEAVCRect___Z,   // 16 +0x80 0x191730
    (void*)&impl__OnDrawMenuBorder_CMFCVisualManagerOffice2007__UEAAXPEAVCDC__PEAVCMFCPopupMenu__VCRect___Z,   // 17 +0x88 0x1a4b00
    (void*)&impl__OnDrawMenuShadow_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__AEBVCRect__1HHHPEAVCBitmap__2H_Z,   // 18 +0x90 0x1aebf0
    (void*)&impl__OnDrawBarGripper_CMFCVisualManagerOffice2007__UEAAXPEAVCDC__VCRect__HPEAVCBasePane___Z,   // 19 +0x98 0x1a4d10
    (void*)&impl__OnDrawSeparator_CMFCVisualManagerOffice2007__UEAAXPEAVCDC__PEAVCBasePane__VCRect__H_Z,   // 20 +0xa0 0x1a5090
    (void*)&impl__OnDrawMenuLabel_CMFCVisualManagerOffice2007__UEAAKPEAVCDC__VCRect___Z,   // 21 +0xa8 0x1acf90
    (void*)&impl__OnDrawPaneCaption_CMFCVisualManagerOffice2007__UEAAKPEAVCDC__PEAVCDockablePane__HVCRect__2_Z,   // 22 +0xb0 0x1a53e0
    (void*)&impl__OnDrawCaptionButton_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCCaptionButton__HHHHH_Z,   // 23 +0xb8 0x1b0490
    (void*)&impl__OnDrawMenuSystemButton_CMFCVisualManagerOffice2007__UEAAXPEAVCDC__VCRect__IIH_Z,   // 24 +0xc0 0x1a5ff0
    (void*)&impl__OnDrawStatusBarPaneBorder_CMFCVisualManagerOffice2007__UEAAXPEAVCDC__PEAVCMFCStatusBar__VCRect__II_Z,   // 25 +0xc8 0x1a5610
    (void*)&impl__GetStatusBarPaneTextColor_CMFCVisualManagerOffice2007__UEAAKPEAVCMFCStatusBar__PEAVCMFCStatusBarPaneInfo___Z,   // 26 +0xd0 0x1a7220
    (void*)&impl__OnDrawStatusBarProgress_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__PEAVCMFCStatusBar__VCRect__HHKKKH_Z,   // 27 +0xd8 0x196480
    (void*)&impl__OnDrawStatusBarSizeBox_CMFCVisualManagerOffice2007__UEAAXPEAVCDC__PEAVCMFCStatusBar__VCRect___Z,   // 28 +0xe0 0x1a56f0
    (void*)&impl__OnDrawComboDropButton_CMFCVisualManagerOffice2007__UEAAXPEAVCDC__VCRect__HHHPEAVCMFCToolBarComboBoxButton___Z,   // 29 +0xe8 0x1a5780
    (void*)&impl__OnDrawComboBorder_CMFCVisualManagerOffice2007__UEAAXPEAVCDC__VCRect__HHHPEAVCMFCToolBarComboBoxButton___Z,   // 30 +0xf0 0x1a5ae0
    (void*)&impl__OnDrawEditBorder_CMFCVisualManagerOffice2007__UEAAXPEAVCDC__VCRect__HHPEAVCMFCToolBarEditBoxButton___Z,   // 31 +0xf8 0x1a5be0
    (void*)&impl__OnDrawTearOffCaption_CMFCVisualManagerOffice2007__UEAAXPEAVCDC__VCRect__H_Z,   // 32 +0x100 0x1a5cc0
    (void*)&impl__OnDrawMenuResizeBar_CMFCVisualManagerOffice2007__UEAAXPEAVCDC__VCRect__H_Z,   // 33 +0x108 0x1a5dc0
    (void*)&impl__OnDrawMenuScrollButton_CMFCVisualManagerOffice2007__UEAAXPEAVCDC__VCRect__HHHH_Z,   // 34 +0x110 0x1a5f00
    (void*)&impl__OnFillButtonInterior_CMFCVisualManagerOffice2007__UEAAXPEAVCDC__PEAVCMFCToolBarButton__VCRect__W4AFX_BUTTON_STATE_CMFCVisualManager___Z,   // 35 +0x118 0x1a6180
    (void*)&impl__OnDrawButtonBorder_CMFCVisualManagerOffice2007__UEAAXPEAVCDC__PEAVCMFCToolBarButton__VCRect__W4AFX_BUTTON_STATE_CMFCVisualManager___Z,   // 36 +0x120 0x1a64a0
    (void*)&impl__OnDrawButtonSeparator_CMFCVisualManagerOffice2007__UEAAXPEAVCDC__PEAVCMFCToolBarButton__VCRect__W4AFX_BUTTON_STATE_CMFCVisualManager__H_Z,   // 37 +0x128 0x1a6650
    (void*)&impl__OnHighlightMenuItem_CMFCVisualManagerOffice2007__UEAAXPEAVCDC__PEAVCMFCToolBarMenuButton__VCRect__AEAK_Z,   // 38 +0x130 0x1a6730
    (void*)&impl__GetHighlightedMenuItemTextColor_CMFCVisualManagerOffice2007__UEAAKPEAVCMFCToolBarMenuButton___Z,   // 39 +0x138 0x1a73e0
    (void*)&impl__IsHighlightWholeMenuItem_CMFCVisualManagerOffice2007__UEAAHXZ,   // 40 +0x140 0x1a7200
    (void*)&impl__GetMenuItemTextColor_CMFCVisualManagerOffice2007__UEAAKPEAVCMFCToolBarMenuButton__HH_Z,   // 41 +0x148 0x1a7390
    (void*)&impl__OnHighlightRarelyUsedMenuItems_CMFCVisualManagerOffice2007__UEAAXPEAVCDC__VCRect___Z,   // 42 +0x150 0x1a67c0
    (void*)&impl__OnDrawMenuCheck_CMFCVisualManagerOffice2007__UEAAXPEAVCDC__PEAVCMFCToolBarMenuButton__VCRect__HH_Z,   // 43 +0x158 0x1a6850
    (void*)&impl__OnDrawMenuItemButton_CMFCVisualManagerOffice2007__UEAAXPEAVCDC__PEAVCMFCToolBarMenuButton__VCRect__HH_Z,   // 44 +0x160 0x1a69c0
    (void*)&vm183f50,   // 45 +0x168 inline RVA 0x183f50 void CMFCVisualManager::OnFillMenuImageRect(CDC *, CMFCToolBarButton *, CRect, CMFCVisualManager::AFX_BUTTON_STATE)
    (void*)&impl__IsOwnerDrawMenuCheck_CMFCVisualManagerOffice2007__UEAAHXZ,   // 46 +0x170 0x1a71f0
    (void*)&impl__GetToolbarButtonTextColor_CMFCVisualManagerOffice2007__UEAAKPEAVCMFCToolBarButton__W4AFX_BUTTON_STATE_CMFCVisualManager___Z,   // 47 +0x178 0x1a7290
    (void*)&vm190610,   // 48 +0x180 inline RVA 0x190610 COLORREF CMFCVisualManagerOffice2003::GetToolbarDisabledColor() const
    (void*)&impl__IsToolbarRoundShape_CMFCVisualManagerOffice2003__UEAAHPEAVCMFCToolBar___Z,   // 49 +0x188 0x190cd0
    (void*)&vme190,   // 50 +0x190 inline RVA 0xe190 COLORREF CMFCVisualManagerOfficeXP::GetToolbarHighlightColor()
    (void*)&vm198c80,   // 51 +0x198 inline RVA 0x198c80 COLORREF CMFCVisualManagerOffice2007::GetToolbarDisabledTextColor()
    (void*)&vm71e0,   // 52 +0x1a0 inline RVA 0x71e0 int CMFCVisualManager::GetDockingPaneCaptionExtraHeight() const
    (void*)&impl__GetCaptionBarTextColor_CMFCVisualManagerOffice2007__UEAAKPEAVCMFCCaptionBar___Z,   // 53 +0x1a8 0x1a3f50
    (void*)&impl__OnDrawCaptionBarInfoArea_CMFCVisualManagerOffice2007__UEAAXPEAVCDC__PEAVCMFCCaptionBar__VCRect___Z,   // 54 +0x1b0 0x1a3f90
    (void*)&impl__OnDrawCaptionBarBorder_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__PEAVCMFCCaptionBar__VCRect__KH_Z,   // 55 +0x1b8 0x1938a0
    (void*)&impl__OnFillCaptionBarButton_CMFCVisualManagerOffice2007__UEAAKPEAVCDC__PEAVCMFCCaptionBar__VCRect__HHHHH_Z,   // 56 +0x1c0 0x1ad040
    (void*)&impl__OnDrawCaptionBarButtonBorder_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCCaptionBar__VCRect__HHHHH_Z,   // 57 +0x1c8 0x1b4a40
    (void*)&impl__OnFillOutlookPageButton_CMFCVisualManagerOffice2007__UEAAXPEAVCDC__AEBVCRect__HHAEAK_Z,   // 58 +0x1d0 0x1a40a0
    (void*)&impl__OnDrawOutlookPageButtonBorder_CMFCVisualManagerOffice2007__UEAAXPEAVCDC__AEAVCRect__HH_Z,   // 59 +0x1d8 0x1a4230
    (void*)&impl__OnDrawOutlookBarSplitter_CMFCVisualManagerOffice2007__UEAAXPEAVCDC__VCRect___Z,   // 60 +0x1e0 0x1a42b0
    (void*)&impl__OnFillOutlookBarCaption_CMFCVisualManagerOffice2007__UEAAXPEAVCDC__VCRect__AEAK_Z,   // 61 +0x1e8 0x1a4420
    (void*)&impl__OnEraseTabsArea_CMFCVisualManagerOffice2007__UEAAXPEAVCDC__VCRect__PEBVCMFCBaseTabCtrl___Z,   // 62 +0x1f0 0x1a7500
    (void*)&impl__OnDrawTab_CMFCVisualManagerOffice2007__UEAAXPEAVCDC__VCRect__HHPEBVCMFCBaseTabCtrl___Z,   // 63 +0x1f8 0x1a7680
    (void*)&impl__OnFillTab_CMFCVisualManagerOffice2007__UEAAXPEAVCDC__VCRect__PEAVCBrush__HHPEBVCMFCBaseTabCtrl___Z,   // 64 +0x200 0x1a7ad0
    (void*)&impl__OnDrawTabContent_CMFCVisualManager__UEAAXPEAVCDC__VCRect__HHPEBVCMFCBaseTabCtrl__K_Z,   // 65 +0x208 0x186c80
    (void*)&impl__OnDrawTabCloseButton_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__VCRect__PEBVCMFCBaseTabCtrl__HHH_Z,   // 66 +0x210 0x1b16e0
    (void*)&impl__OnEraseTabsButton_CMFCVisualManagerOffice2007__UEAAXPEAVCDC__VCRect__PEAVCMFCButton__PEAVCMFCBaseTabCtrl___Z,   // 67 +0x218 0x1a7fa0
    (void*)&impl__OnDrawTabsButtonBorder_CMFCVisualManagerOffice2007__UEAAXPEAVCDC__AEAVCRect__PEAVCMFCButton__IPEAVCMFCBaseTabCtrl___Z,   // 68 +0x220 0x1a8220
    (void*)&impl__GetTabFrameColors_CMFCVisualManagerOffice2007__UEAAXPEBVCMFCBaseTabCtrl__AEAK11111AEAPEAVCBrush__2_Z,   // 69 +0x228 0x1a7420
    (void*)&impl__OnEraseTabsFrame_CMFCVisualManagerOffice2007__UEAAHPEAVCDC__VCRect__PEBVCMFCBaseTabCtrl___Z,   // 70 +0x230 0x1a7dd0
    (void*)&vm3a60,   // 71 +0x238 inline RVA 0x3a60 BOOL CMFCVisualManagerOffice2003::IsHighlightOneNoteTabs() const
    (void*)&vm198c40,   // 72 +0x240 inline RVA 0x198c40 BOOL CMFCVisualManagerOffice2007::AlwaysHighlight3DTabs() const
    (void*)&impl__GetTabTextColor_CMFCVisualManagerOffice2007__UEAAKPEBVCMFCBaseTabCtrl__HH_Z,   // 73 +0x248 0x1a7c70
    (void*)&impl__GetTabHorzMargin_CMFCVisualManagerOffice2007__UEAAHPEBVCMFCBaseTabCtrl___Z,   // 74 +0x250 0x1a7cf0
    (void*)&impl__OnDrawTabResizeBar_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCBaseTabCtrl__HVCRect__PEAVCBrush__PEAVCPen___Z,   // 75 +0x258 0x187280
    (void*)&vm198c60,   // 76 +0x260 inline RVA 0x198c60 void CMFCVisualManagerOffice2007::AdjustTabTextRect(CRect &)
    (void*)&vm88a0,   // 77 +0x268 inline RVA 0x88a0 int CMFCVisualManager::GetMDITabsBordersSize()
    (void*)&vm88a0,   // 78 +0x270 inline RVA 0x88a0 int CMFCVisualManager::GetDockingTabsBordersSize()
    (void*)&vm71e0,   // 79 +0x278 inline RVA 0x71e0 BOOL CMFCVisualManagerOffice2003::IsDockingTabHasBorder()
    (void*)&impl__OnFillCommandsListBackground_CMFCVisualManagerOffice2003__UEAAKPEAVCDC__VCRect__H_Z,   // 80 +0x280 0x196260
    (void*)&impl__OnDrawMenuArrowOnCustomizeList_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__VCRect__H_Z,   // 81 +0x288 0x1b08c0
    (void*)&vm88e0,   // 82 +0x290 inline RVA 0x88e0 CSize CMFCVisualManager::GetButtonExtraBorder() const
    (void*)&vm88e0,   // 83 +0x298 inline RVA 0x88e0 CSize CMFCVisualManager::GetCaptionButtonExtraBorder() const
    (void*)&impl__OnFillMiniFrameCaption_CMFCVisualManagerOffice2007__UEAAKPEAVCDC__VCRect__PEAVCPaneFrameWnd__H_Z,   // 84 +0x2a0 0x1a6c00
    (void*)&impl__OnDrawMiniFrameBorder_CMFCVisualManagerOffice2007__UEAAXPEAVCDC__PEAVCPaneFrameWnd__VCRect__2_Z,   // 85 +0x2a8 0x1a6d40
    (void*)&impl__OnDrawFloatingToolbarBorder_CMFCVisualManagerOffice2007__UEAAXPEAVCDC__PEAVCMFCBaseToolBar__VCRect__2_Z,   // 86 +0x2b0 0x1a6fb0
    (void*)&impl__OnFillHeaderCtrlBackground_CMFCVisualManagerOffice2003__UEAAXPEAVCMFCHeaderCtrl__PEAVCDC__VCRect___Z,   // 87 +0x2b8 0x196600
    (void*)&impl__OnDrawHeaderCtrlBorder_CMFCVisualManagerOffice2007__UEAAXPEAVCMFCHeaderCtrl__PEAVCDC__AEAVCRect__HH_Z,   // 88 +0x2c0 0x1a88e0
    (void*)&impl__OnDrawHeaderCtrlSortArrow_CMFCVisualManager__UEAAXPEAVCMFCHeaderCtrl__PEAVCDC__AEAVCRect__H_Z,   // 89 +0x2c8 0x188e40
    (void*)&impl__OnDrawPropertySheetListItem_CMFCVisualManagerOffice2007__UEAAKPEAVCDC__PEAVCMFCPropertySheet__VCRect__HH_Z,   // 90 +0x2d0 0x1acec0
    (void*)&impl__OnFillTasksPaneBackground_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect___Z,   // 91 +0x2d8 0x1956f0
    (void*)&impl__OnDrawTasksGroupCaption_CMFCVisualManagerOffice2007__UEAAXPEAVCDC__PEAVCMFCTasksPaneTaskGroup__HHH_Z,   // 92 +0x2e0 0x1a8270
    (void*)&impl__OnDrawTasksGroupIcon_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCTasksPaneTaskGroup__HHHH_Z,   // 93 +0x2e8 0x189520
    (void*)&impl__OnFillTasksGroupInterior_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect__H_Z,   // 94 +0x2f0 0x195da0
    (void*)&impl__OnDrawTasksGroupAreaBorder_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect__HH_Z,   // 95 +0x2f8 0x195ea0
    (void*)&impl__OnDrawTask_CMFCVisualManagerOffice2007__UEAAXPEAVCDC__PEAVCMFCTasksPaneTask__PEAVCImageList__HH_Z,   // 96 +0x300 0x1a87a0
    (void*)&impl__OnDrawScrollButtons_CMFCVisualManagerOffice2007__UEAAXPEAVCDC__AEBVCRect__HHH_Z,   // 97 +0x308 0x1a8820
    (void*)&impl__OnDrawToolBoxFrame_CMFCVisualManager__UEAAXPEAVCDC__AEBVCRect___Z,   // 98 +0x310 0x189c50
    (void*)&impl__OnDrawPaneDivider_CMFCVisualManager__UEAAXPEAVCDC__PEAVCPaneDivider__VCRect__H_Z,   // 99 +0x318 0x189cd0
    (void*)&impl__OnDrawExpandingBox_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect__HK_Z,   // 100 +0x320 0x1970f0
    (void*)&impl__GetPropertyGridGroupColor_CMFCVisualManagerOffice2003__UEAAKPEAVCMFCPropertyGridCtrl___Z,   // 101 +0x328 0x1979f0
    (void*)&impl__GetPropertyGridGroupTextColor_CMFCVisualManagerOffice2003__UEAAKPEAVCMFCPropertyGridCtrl___Z,   // 102 +0x330 0x197a00
    (void*)&impl__OnDrawSplitterBorder_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCSplitterWndEx__VCRect___Z,   // 103 +0x338 0x1b2ea0
    (void*)&impl__OnDrawSplitterBox_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCSplitterWndEx__AEAVCRect___Z,   // 104 +0x340 0x1b2f90
    (void*)&impl__OnFillSplitterBackground_CMFCVisualManager__UEAAXPEAVCDC__PEAVCSplitterWndEx__VCRect___Z,   // 105 +0x348 0x189fe0
    (void*)&impl__OnDrawCheckBox_CMFCVisualManager__UEAAXPEAVCDC__VCRect__HHH_Z,   // 106 +0x350 0x18a030
    (void*)&impl__OnDrawCheckBoxEx_CMFCVisualManagerOffice2007__UEAAXPEAVCDC__VCRect__HHHH_Z,   // 107 +0x358 0x1a8ab0
    (void*)&impl__OnDrawControlBorder_CMFCVisualManagerOffice2003__UEAAXPEAVCWnd___Z,   // 108 +0x360 0x196fa0
    (void*)&vm71e0,   // 109 +0x368 inline RVA 0x71e0 BOOL CMFCVisualManager::HasOverlappedAutoHideButtons() const
    (void*)&impl__OnFillAutoHideButtonBackground_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect__PEAVCMFCAutoHideButton___Z,   // 110 +0x370 0x196770
    (void*)&impl__OnDrawAutoHideButtonBorder_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect__1PEAVCMFCAutoHideButton___Z,   // 111 +0x378 0x196890
    (void*)&impl__GetAutoHideButtonTextColor_CMFCVisualManagerOfficeXP__MEAAKPEAVCMFCAutoHideButton___Z,   // 112 +0x380 0x1b31d0
    (void*)&impl__OnDrawBrowseButton_CMFCVisualManagerOffice2003__UEAAHPEAVCDC__VCRect__PEAVCMFCEditBrowseCtrl__W4AFX_BUTTON_STATE_CMFCVisualManager__AEAK_Z,   // 113 +0x388 0x196cc0
    (void*)&impl__OnDrawSpinButtons_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__VCRect__HHPEAVCMFCSpinButtonCtrl___Z,   // 114 +0x390 0x1b2aa0
    (void*)&vm190620,   // 115 +0x398 inline RVA 0x190620 BOOL CMFCVisualManagerOffice2003::DrawPushButtonWinXP(CDC *, CRect, CMFCButton *, UINT)
    (void*)&vm190650,   // 116 +0x3a0 inline RVA 0x190650 BOOL CMFCVisualManagerOffice2003::DrawComboDropButtonWinXP(CDC *, CRect, BOOL, BOOL, BOOL)
    (void*)&vm190690,   // 117 +0x3a8 inline RVA 0x190690 BOOL CMFCVisualManagerOffice2003::DrawComboBorderWinXP(CDC *, CRect, BOOL, BOOL, BOOL)
    (void*)&impl__GetSmartDockingBaseGuideColors_CMFCVisualManagerOffice2003__UEAAXAEAK0_Z,   // 118 +0x3b0 0x197160
    (void*)&impl__GetSmartDockingHighlightToneColor_CMFCVisualManagerOffice2003__UEAAKXZ,   // 119 +0x3b8 0x197230
    (void*)&impl__GetSmartDockingTheme_CMFCVisualManagerOffice2007__UEAA_AW4AFX_SMARTDOCK_THEME__XZ,   // 120 +0x3c0 0x1ad0d0
    (void*)&impl__OnFillPopupWindowBackground_CMFCVisualManagerOffice2007__UEAAXPEAVCDC__VCRect___Z,   // 121 +0x3c8 0x1acdd0
    (void*)&impl__OnDrawPopupWindowBorder_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect___Z,   // 122 +0x3d0 0x1975a0
    (void*)&impl__OnDrawPopupWindowCaption_CMFCVisualManagerOffice2007__UEAAKPEAVCDC__VCRect__PEAVCMFCDesktopAlertWnd___Z,   // 123 +0x3d8 0x1ace70
    (void*)&impl__OnErasePopupWindowButton_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect__PEAVCMFCDesktopAlertWndButton___Z,   // 124 +0x3e0 0x197750
    (void*)&impl__OnDrawPopupWindowButtonBorder_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect__PEAVCMFCDesktopAlertWndButton___Z,   // 125 +0x3e8 0x197900
    (void*)&vm71e0,   // 126 +0x3f0 inline RVA 0x71e0 BOOL CMFCVisualManager::IsDefaultWinXPPopupButton(CMFCDesktopAlertWndButton *) const
    (void*)&vm198bf0,   // 127 +0x3f8 inline RVA 0x198bf0 BOOL CMFCVisualManagerOffice2007::IsOwnerDrawCaption()
    (void*)&impl__OnSetWindowRegion_CMFCVisualManagerOffice2007__UEAAHPEAVCWnd__VCSize___Z,   // 128 +0x400 0x1a3b20
    (void*)&impl__OnActivateApp_CMFCVisualManager__UEAAXPEAVCWnd__H_Z,   // 129 +0x408 0x27d0
    (void*)&impl__OnNcPaint_CMFCVisualManagerOffice2007__UEAAHPEAVCWnd__AEBVCObList__VCRect___Z,   // 130 +0x410 0x1a3170
    (void*)&impl__OnNcActivate_CMFCVisualManagerOffice2007__UEAAHPEAVCWnd__H_Z,   // 131 +0x418 0x1a2310
    (void*)&impl__GetNcBtnSize_CMFCVisualManagerOffice2007__UEBA_AVCSize__H_Z,   // 132 +0x420 0x1a3d20
    (void*)&impl__OnDrawRibbonTabsFrame_CMFCVisualManagerOffice2007__UEAAKPEAVCDC__PEAVCMFCRibbonBar__VCRect___Z,   // 133 +0x428 0x1a98f0
    (void*)&impl__OnDrawRibbonApplicationButton_CMFCVisualManagerOffice2007__UEAAXPEAVCDC__PEAVCMFCRibbonButton___Z,   // 134 +0x430 0x1a9780
    (void*)&impl__OnDrawRibbonCategory_CMFCVisualManagerOffice2007__UEAAXPEAVCDC__PEAVCMFCRibbonCategory__VCRect___Z,   // 135 +0x438 0x1a9940
    (void*)&impl__OnDrawRibbonCategoryTab_CMFCVisualManagerOffice2007__UEAAKPEAVCDC__PEAVCMFCRibbonTab__H_Z,   // 136 +0x440 0x1a9ca0
    (void*)&impl__OnDrawRibbonCategoryScroll_CMFCVisualManagerOffice2007__UEAAXPEAVCDC__PEAVCRibbonCategoryScroll___Z,   // 137 +0x448 0x1a9b50
    (void*)&impl__OnDrawRibbonPanel_CMFCVisualManagerOffice2007__UEAAKPEAVCDC__PEAVCMFCRibbonPanel__VCRect__2_Z,   // 138 +0x450 0x1a9f30
    (void*)&impl__OnDrawRibbonPanelCaption_CMFCVisualManagerOffice2007__UEAAXPEAVCDC__PEAVCMFCRibbonPanel__VCRect___Z,   // 139 +0x458 0x1aa2f0
    (void*)&impl__OnDrawRibbonLaunchButton_CMFCVisualManagerOffice2007__UEAAXPEAVCDC__PEAVCMFCRibbonLaunchButton__PEAVCMFCRibbonPanel___Z,   // 140 +0x460 0x1aa450
    (void*)&impl__OnDrawRibbonDefaultPaneButton_CMFCVisualManagerOffice2007__UEAAXPEAVCDC__PEAVCMFCRibbonButton___Z,   // 141 +0x468 0x1ab5a0
    (void*)&impl__OnDrawRibbonDefaultPaneButtonContext_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonButton___Z,   // 142 +0x470 0x18ce50
    (void*)&impl__OnDrawRibbonDefaultPaneButtonIndicator_CMFCVisualManagerOffice2007__UEAAXPEAVCDC__PEAVCMFCRibbonButton__VCRect__HH_Z,   // 143 +0x478 0x1ab7e0
    (void*)&impl__OnFillRibbonButton_CMFCVisualManagerOffice2007__UEAAKPEAVCDC__PEAVCMFCRibbonButton___Z,   // 144 +0x480 0x1aa640
    (void*)&impl__OnFillRibbonEdit_CMFCVisualManagerOffice2007__UEAAXPEAVCDC__PEAVCMFCRibbonRichEditCtrl__VCRect__HHHAEAK33_Z,   // 145 +0x488 0x1ab900
    (void*)&impl__OnDrawRibbonButtonBorder_CMFCVisualManagerOffice2007__UEAAXPEAVCDC__PEAVCMFCRibbonButton___Z,   // 146 +0x490 0x1ab3f0
    (void*)&impl__OnDrawRibbonMenuCheckFrame_CMFCVisualManagerOffice2007__UEAAXPEAVCDC__PEAVCMFCRibbonButton__VCRect___Z,   // 147 +0x498 0x1ab530
    (void*)&impl__OnFillRibbonMainPanelButton_CMFCVisualManagerOffice2007__UEAAKPEAVCDC__PEAVCMFCRibbonButton___Z,   // 148 +0x4a0 0x1abc00
    (void*)&impl__OnDrawRibbonMainPanelButtonBorder_CMFCVisualManagerOffice2007__UEAAXPEAVCDC__PEAVCMFCRibbonButton___Z,   // 149 +0x4a8 0x1abcd0
    (void*)&impl__OnDrawRibbonCaption_CMFCVisualManagerOffice2007__UEAAXPEAVCDC__PEAVCMFCRibbonBar__VCRect__2_Z,   // 150 +0x4b0 0x1a8c10
    (void*)&vm198cb0,   // 151 +0x4b8 inline RVA 0x198cb0 int CMFCVisualManagerOffice2007::GetRibbonQuickAccessToolBarChevronOffset()
    (void*)&impl__GetRibbonQuickAccessToolBarRightMargin_CMFCVisualManagerOffice2007__UEAAHXZ,   // 152 +0x4c0 0x1a94d0
    (void*)&vm198cd0,   // 153 +0x4c8 inline RVA 0x198cd0 COLORREF CMFCVisualManagerOffice2007::GetRibbonQuickAccessToolBarTextColor(BOOL)
    (void*)&impl__OnDrawRibbonCaptionButton_CMFCVisualManagerOffice2007__UEAAXPEAVCDC__PEAVCMFCRibbonCaptionButton___Z,   // 154 +0x4d0 0x1a9500
    (void*)&impl__OnDrawRibbonButtonsGroup_CMFCVisualManagerOffice2007__UEAAKPEAVCDC__PEAVCMFCRibbonButtonsGroup__VCRect___Z,   // 155 +0x4d8 0x1a9610
    (void*)&impl__OnDrawDefaultRibbonImage_CMFCVisualManagerOffice2007__UEAAXPEAVCDC__VCRect__HHH_Z,   // 156 +0x4e0 0x1a96d0
    (void*)&impl__OnDrawRibbonMainPanelFrame_CMFCVisualManagerOffice2007__UEAAXPEAVCDC__PEAVCMFCRibbonMainPanel__VCRect___Z,   // 157 +0x4e8 0x1aba70
    (void*)&impl__OnFillRibbonMenuFrame_CMFCVisualManagerOffice2007__UEAAXPEAVCDC__PEAVCMFCRibbonMainPanel__VCRect___Z,   // 158 +0x4f0 0x1abaf0
    (void*)&impl__OnDrawRibbonRecentFilesFrame_CMFCVisualManagerOffice2007__UEAAXPEAVCDC__PEAVCMFCRibbonMainPanel__VCRect___Z,   // 159 +0x4f8 0x1abb50
    (void*)&impl__OnDrawRibbonLabel_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonLabel__VCRect___Z,   // 160 +0x500 0x27d0
    (void*)&impl__OnDrawRibbonGalleryButton_CMFCVisualManagerOffice2007__UEAAXPEAVCDC__PEAVCMFCRibbonGalleryIcon___Z,   // 161 +0x508 0x1abd20
    (void*)&impl__OnDrawRibbonGalleryBorder_CMFCVisualManagerOffice2007__UEAAXPEAVCDC__PEAVCMFCRibbonGallery__VCRect___Z,   // 162 +0x510 0x1abe30
    (void*)&impl__RibbonCategoryColorToRGB_CMFCVisualManager__UEAAKW4AFX_RibbonCategoryColor___Z,   // 163 +0x518 0x18dc60
    (void*)&impl__OnDrawRibbonCategoryCaption_CMFCVisualManagerOffice2007__UEAAKPEAVCDC__PEAVCMFCRibbonContextCaption___Z,   // 164 +0x520 0x1abee0
    (void*)&impl__OnDrawRibbonStatusBarPane_CMFCVisualManagerOffice2007__UEAAKPEAVCDC__PEAVCMFCRibbonStatusBar__PEAVCMFCRibbonStatusBarPane___Z,   // 165 +0x528 0x1abff0
    (void*)&impl__GetRibbonSliderColors_CMFCVisualManagerOfficeXP__MEAAXPEAVCMFCRibbonSlider__HHHAEAK1_Z,   // 166 +0x530 0x1b4360
    (void*)&impl__OnDrawRibbonSliderZoomButton_CMFCVisualManagerOffice2007__UEAAXPEAVCDC__PEAVCMFCRibbonSlider__VCRect__HHHH_Z,   // 167 +0x538 0x1ac150
    (void*)&impl__OnDrawRibbonSliderChannel_CMFCVisualManagerOffice2007__UEAAXPEAVCDC__PEAVCMFCRibbonSlider__VCRect___Z,   // 168 +0x540 0x1ac240
    (void*)&impl__OnDrawRibbonSliderThumb_CMFCVisualManagerOffice2007__UEAAXPEAVCDC__PEAVCMFCRibbonSlider__VCRect__HHH_Z,   // 169 +0x548 0x1ac2f0
    (void*)&impl__OnDrawRibbonProgressBar_CMFCVisualManagerOffice2007__UEAAXPEAVCDC__PEAVCMFCRibbonProgressBar__VCRect__2H_Z,   // 170 +0x550 0x1ac3b0
    (void*)&impl__OnFillRibbonQuickAccessToolBarPopup_CMFCVisualManagerOffice2007__UEAAXPEAVCDC__PEAVCMFCRibbonPanelMenuBar__VCRect___Z,   // 171 +0x558 0x1ac650
    (void*)&impl__GetRibbonPopupBorderSize_CMFCVisualManagerOffice2007__UEBAHPEBVCMFCRibbonPanelMenu___Z,   // 172 +0x560 0x1ac720
    (void*)&impl__OnDrawRibbonQuickAccessToolBarSeparator_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__PEAVCMFCRibbonSeparator__VCRect___Z,   // 173 +0x568 0x198930
    (void*)&vm198ce0,   // 174 +0x570 inline RVA 0x198ce0 BOOL CMFCVisualManagerOffice2007::IsLayeredRibbonKeyTip() const
    (void*)&impl__OnDrawRibbonKeyTip_CMFCVisualManagerOffice2007__UEAAXPEAVCDC__PEAVCMFCRibbonBaseElement__VCRect__V__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z,   // 175 +0x578 0x1ac830
    (void*)&impl__OnDrawRibbonCheckBoxOnList_CMFCVisualManagerOffice2007__UEAAXPEAVCDC__PEAVCMFCRibbonCheckBox__VCRect__HH_Z,   // 176 +0x580 0x1ac990
    (void*)&impl__GetRibbonHyperlinkTextColor_CMFCVisualManagerOffice2007__UEAAKPEAVCMFCRibbonLinkCtrl___Z,   // 177 +0x588 0x1acad0
    (void*)&impl__GetRibbonStatusBarTextColor_CMFCVisualManagerOffice2007__UEAAKPEAVCMFCRibbonStatusBar___Z,   // 178 +0x590 0x1acc20
    (void*)&impl__GetRibbonEditBackgroundColor_CMFCVisualManagerOffice2007__UEAAKPEAVCMFCRibbonRichEditCtrl__HHH_Z,   // 179 +0x598 0x1acbb0
    (void*)&impl__OnDrawRibbonColorPaletteBox_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCRibbonColorButton__PEAVCMFCRibbonGalleryIcon__KVCRect__HHHHH_Z,   // 180 +0x5a0 0x1b4510
    (void*)&impl__DrawTextOnGlass_CMFCVisualManager__UEAAHPEAVCDC__V__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__VCRect__KHK_Z,   // 181 +0x5a8 0x18f1d0
    (void*)&impl__OnEraseMDIClientArea_CMFCVisualManagerOffice2007__UEAAHPEAVCDC__VCRect___Z,   // 182 +0x5b0 0x1accc0
    (void*)&impl__GetToolTipInfo_CMFCVisualManagerOffice2007__UEAAHAEAVCMFCToolTipInfo__I_Z,   // 183 +0x5b8 0x1acd10
    (void*)&impl__OnFillToolTip_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCToolTipCtrl__VCRect__AEAK3_Z,   // 184 +0x5c0 0x18f100
    (void*)&vm5da20,   // 185 +0x5c8 inline RVA 0x5da20 int CMFCVisualManagerOfficeXP::GetMenuImageMargin() const
    (void*)&vm71e0,   // 186 +0x5d0 inline RVA 0x71e0 int CMFCVisualManagerOfficeXP::GetPopupMenuGap() const
    (void*)&vm183fc0,   // 187 +0x5d8 inline RVA 0x183fc0 CRect CMFCVisualManager::GetMenuImageFrameOffset() const
    (void*)&vm3a60,   // 188 +0x5e0 inline RVA 0x3a60 int CMFCVisualManagerOffice2003::GetToolBarCustomizeButtonMargin() const
    (void*)&vm71e0,   // 189 +0x5e8 inline RVA 0x71e0 BOOL CMFCVisualManagerOffice2003::IsOffsetPressedButton() const
    (void*)&vm183fe0,   // 190 +0x5f0 inline RVA 0x183fe0 BOOL CMFCVisualManager::IsOfficeXPStyleMenus() const
    (void*)&vm183fb0,   // 191 +0x5f8 inline RVA 0x183fb0 int CMFCVisualManager::GetPopupMenuBorderSize() const
    (void*)&impl__GetShowAllMenuItemsHeight_CMFCVisualManagerOffice2007__UEAAHPEAVCDC__AEBVCSize___Z,   // 192 +0x600 0x1a6bb0
    (void*)&impl__OnDrawShowAllMenuItems_CMFCVisualManagerOffice2007__UEAAXPEAVCDC__VCRect__W4AFX_BUTTON_STATE_CMFCVisualManager___Z,   // 193 +0x608 0x1a6b20
    (void*)&impl__OnHighlightQuickCustomizeMenuButton_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__PEAVCMFCToolBarMenuButton__VCRect___Z,   // 194 +0x610 0x197390
    (void*)&impl__OnDrawCaptionButtonIcon_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCCaptionButton__W4IMAGES_IDS_CMenuImages__HHVCPoint___Z,   // 195 +0x618 0x1b0670
    (void*)&impl__CreateGripperBrush_CMFCVisualManagerOfficeXP__MEAAXXZ,   // 196 +0x620 0x1b0f90
    (void*)&impl__ExtendMenuButton_CMFCVisualManagerOfficeXP__MEAAXPEAVCMFCToolBarMenuButton__AEAVCRect___Z,   // 197 +0x628 0x1b10d0
    (void*)&impl__GetWindowColor_CMFCVisualManagerOffice2003__MEBAKXZ,   // 198 +0x630 0x196e50
    (void*)&impl__OnFillHighlightedArea_CMFCVisualManagerOffice2007__UEAAXPEAVCDC__VCRect__PEAVCBrush__PEAVCMFCToolBarButton___Z,   // 199 +0x638 0x1a4990
    (void*)&impl__GetBaseThemeColor_CMFCVisualManagerOffice2003__UEAAKXZ,   // 200 +0x640 0x197340
    (void*)&impl__DrawCustomizeButton_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect__HW4AFX_BUTTON_STATE_CMFCVisualManager__HH_Z,   // 201 +0x648 0x190910
    (void*)&vm1906d0,   // 202 +0x650 inline RVA 0x1906d0 COLORREF CMFCVisualManagerOffice2003::GetHighlightMenuItemColor() const
    (void*)&impl__ModifyGlobalColors_CMFCVisualManagerOffice2003__MEAAXXZ,   // 203 +0x658 0x194f50
    (void*)&impl__CleanUp_CMFCVisualManagerOffice2007__MEAAXXZ,   // 204 +0x660 0x19abe0
};

// Retail vftable of CMFCVisualManagerVS2005: mfc140u RVA 0x31dbd0, 204 slots.
extern "C" void impl__CreateGripperBrush_CMFCVisualManagerOfficeXP__MEAAXXZ();
extern "C" void impl__DrawCheckBox_CMFCBaseVisualManager__UEAAHPEAVCDC__VCRect__HHHH_Z();
extern "C" void impl__DrawComboBorder_CMFCBaseVisualManager__UEAAHPEAVCDC__VCRect__HHH_Z();
extern "C" void impl__DrawComboDropButton_CMFCBaseVisualManager__UEAAHPEAVCDC__VCRect__HHH_Z();
extern "C" void impl__DrawCustomizeButton_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect__HW4AFX_BUTTON_STATE_CMFCVisualManager__HH_Z();
extern "C" void impl__DrawPushButton_CMFCBaseVisualManager__UEAAHPEAVCDC__VCRect__PEAVCMFCButton__I_Z();
extern "C" void impl__DrawRadioButton_CMFCBaseVisualManager__UEAAHPEAVCDC__VCRect__HHHH_Z();
extern "C" void impl__DrawStatusBarProgress_CMFCBaseVisualManager__UEAAHPEAVCDC__PEAVCMFCStatusBar__VCRect__HHKKKH_Z();
extern "C" void impl__DrawTextOnGlass_CMFCVisualManager__UEAAHPEAVCDC__V__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__VCRect__KHK_Z();
extern "C" void impl__ExtendMenuButton_CMFCVisualManagerOfficeXP__MEAAXPEAVCMFCToolBarMenuButton__AEAVCRect___Z();
extern "C" void impl__FillReBarPane_CMFCBaseVisualManager__UEAAXPEAVCDC__PEAVCBasePane__VCRect___Z();
extern "C" void impl__GetAutoHideButtonTextColor_CMFCVisualManagerOfficeXP__MEAAKPEAVCMFCAutoHideButton___Z();
extern "C" void impl__GetBaseThemeColor_CMFCVisualManagerOffice2003__UEAAKXZ();
extern "C" void impl__GetCaptionBarTextColor_CMFCVisualManager__UEAAKPEAVCMFCCaptionBar___Z();
extern "C" void impl__GetDockingTabsBordersSize_CMFCVisualManagerVS2005__UEAAHXZ();
extern "C" void impl__GetHighlightedMenuItemTextColor_CMFCVisualManagerOfficeXP__MEAAKPEAVCMFCToolBarMenuButton___Z();
extern "C" void impl__GetMenuItemTextColor_CMFCVisualManager__UEAAKPEAVCMFCToolBarMenuButton__HH_Z();
extern "C" void impl__GetNcBtnSize_CMFCVisualManager__UEBA_AVCSize__H_Z();
extern "C" void impl__GetPropertyGridGroupColor_CMFCVisualManagerVS2005__UEAAKPEAVCMFCPropertyGridCtrl___Z();
extern "C" void impl__GetPropertyGridGroupTextColor_CMFCVisualManagerOffice2003__UEAAKPEAVCMFCPropertyGridCtrl___Z();
extern "C" void impl__GetRibbonEditBackgroundColor_CMFCVisualManager__UEAAKPEAVCMFCRibbonRichEditCtrl__HHH_Z();
extern "C" void impl__GetRibbonHyperlinkTextColor_CMFCVisualManager__UEAAKPEAVCMFCRibbonLinkCtrl___Z();
extern "C" void impl__GetRibbonSliderColors_CMFCVisualManagerOfficeXP__MEAAXPEAVCMFCRibbonSlider__HHHAEAK1_Z();
extern "C" void impl__GetRibbonStatusBarTextColor_CMFCVisualManager__UEAAKPEAVCMFCRibbonStatusBar___Z();
extern "C" void impl__GetRuntimeClass_CMFCVisualManagerVS2005__UEBAPEAUCRuntimeClass__XZ();
extern "C" void impl__GetShowAllMenuItemsHeight_CMFCVisualManagerOffice2003__UEAAHPEAVCDC__AEBVCSize___Z();
extern "C" void impl__GetSmartDockingBaseGuideColors_CMFCVisualManagerOffice2003__UEAAXAEAK0_Z();
extern "C" void impl__GetSmartDockingHighlightToneColor_CMFCVisualManagerOffice2003__UEAAKXZ();
extern "C" void impl__GetStandardWindowsTheme_CMFCBaseVisualManager__UEAA_AW4WinXpTheme_1_XZ();
extern "C" void impl__GetStatusBarPaneTextColor_CMFCVisualManager__UEAAKPEAVCMFCStatusBar__PEAVCMFCStatusBarPaneInfo___Z();
extern "C" void impl__GetTabFrameColors_CMFCVisualManagerVS2005__UEAAXPEBVCMFCBaseTabCtrl__AEAK11111AEAPEAVCBrush__2_Z();
extern "C" void impl__GetToolTipInfo_CMFCVisualManagerOffice2003__UEAAHAEAVCMFCToolTipInfo__I_Z();
extern "C" void impl__GetToolbarButtonTextColor_CMFCVisualManagerOfficeXP__MEAAKPEAVCMFCToolBarButton__W4AFX_BUTTON_STATE_CMFCVisualManager___Z();
extern "C" void impl__GetToolbarDisabledTextColor_CMFCVisualManager__UEAAKXZ();
extern "C" void impl__GetWindowColor_CMFCVisualManagerOffice2003__MEBAKXZ();
extern "C" void impl__IsToolbarRoundShape_CMFCVisualManagerOffice2003__UEAAHPEAVCMFCToolBar___Z();
extern "C" void impl__ModifyGlobalColors_CMFCVisualManagerOffice2003__MEAAXXZ();
extern "C" void impl__OnActivateApp_CMFCVisualManager__UEAAXPEAVCWnd__H_Z();
extern "C" void impl__OnDrawAutoHideButtonBorder_CMFCVisualManagerVS2005__UEAAXPEAVCDC__VCRect__1PEAVCMFCAutoHideButton___Z();
extern "C" void impl__OnDrawBarGripper_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect__HPEAVCBasePane___Z();
extern "C" void impl__OnDrawBrowseButton_CMFCVisualManagerOffice2003__UEAAHPEAVCDC__VCRect__PEAVCMFCEditBrowseCtrl__W4AFX_BUTTON_STATE_CMFCVisualManager__AEAK_Z();
extern "C" void impl__OnDrawButtonBorder_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__PEAVCMFCToolBarButton__VCRect__W4AFX_BUTTON_STATE_CMFCVisualManager___Z();
extern "C" void impl__OnDrawButtonSeparator_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCToolBarButton__VCRect__W4AFX_BUTTON_STATE_CMFCVisualManager__H_Z();
extern "C" void impl__OnDrawCaptionBarBorder_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__PEAVCMFCCaptionBar__VCRect__KH_Z();
extern "C" void impl__OnDrawCaptionBarButtonBorder_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCCaptionBar__VCRect__HHHHH_Z();
extern "C" void impl__OnDrawCaptionBarInfoArea_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCCaptionBar__VCRect___Z();
extern "C" void impl__OnDrawCaptionButtonIcon_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCCaptionButton__W4IMAGES_IDS_CMenuImages__HHVCPoint___Z();
extern "C" void impl__OnDrawCaptionButton_CMFCVisualManagerVS2005__UEAAXPEAVCDC__PEAVCMFCCaptionButton__HHHHH_Z();
extern "C" void impl__OnDrawCheckBoxEx_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect__HHHH_Z();
extern "C" void impl__OnDrawCheckBox_CMFCVisualManager__UEAAXPEAVCDC__VCRect__HHH_Z();
extern "C" void impl__OnDrawComboBorder_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect__HHHPEAVCMFCToolBarComboBoxButton___Z();
extern "C" void impl__OnDrawComboDropButton_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect__HHHPEAVCMFCToolBarComboBoxButton___Z();
extern "C" void impl__OnDrawControlBorder_CMFCVisualManagerOffice2003__UEAAXPEAVCWnd___Z();
extern "C" void impl__OnDrawDefaultRibbonImage_CMFCVisualManager__UEAAXPEAVCDC__VCRect__HHH_Z();
extern "C" void impl__OnDrawEditBorder_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__VCRect__HHPEAVCMFCToolBarEditBoxButton___Z();
extern "C" void impl__OnDrawExpandingBox_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect__HK_Z();
extern "C" void impl__OnDrawFloatingToolbarBorder_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCBaseToolBar__VCRect__2_Z();
extern "C" void impl__OnDrawHeaderCtrlBorder_CMFCVisualManagerOffice2003__UEAAXPEAVCMFCHeaderCtrl__PEAVCDC__AEAVCRect__HH_Z();
extern "C" void impl__OnDrawHeaderCtrlSortArrow_CMFCVisualManager__UEAAXPEAVCMFCHeaderCtrl__PEAVCDC__AEAVCRect__H_Z();
extern "C" void impl__OnDrawMenuArrowOnCustomizeList_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__VCRect__H_Z();
extern "C" void impl__OnDrawMenuBorder_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__PEAVCMFCPopupMenu__VCRect___Z();
extern "C" void impl__OnDrawMenuCheck_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCToolBarMenuButton__VCRect__HH_Z();
extern "C" void impl__OnDrawMenuItemButton_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCToolBarMenuButton__VCRect__HH_Z();
extern "C" void impl__OnDrawMenuLabel_CMFCVisualManagerOfficeXP__MEAAKPEAVCDC__VCRect___Z();
extern "C" void impl__OnDrawMenuResizeBar_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__VCRect__H_Z();
extern "C" void impl__OnDrawMenuScrollButton_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__VCRect__HHHH_Z();
extern "C" void impl__OnDrawMenuShadow_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__AEBVCRect__1HHHPEAVCBitmap__2H_Z();
extern "C" void impl__OnDrawMenuSystemButton_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__VCRect__IIH_Z();
extern "C" void impl__OnDrawMiniFrameBorder_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCPaneFrameWnd__VCRect__2_Z();
extern "C" void impl__OnDrawOutlookBarSplitter_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect___Z();
extern "C" void impl__OnDrawOutlookPageButtonBorder_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__AEAVCRect__HH_Z();
extern "C" void impl__OnDrawPaneBorder_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__PEAVCBasePane__AEAVCRect___Z();
extern "C" void impl__OnDrawPaneCaption_CMFCVisualManagerVS2005__UEAAKPEAVCDC__PEAVCDockablePane__HVCRect__2_Z();
extern "C" void impl__OnDrawPaneDivider_CMFCVisualManager__UEAAXPEAVCDC__PEAVCPaneDivider__VCRect__H_Z();
extern "C" void impl__OnDrawPopupWindowBorder_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect___Z();
extern "C" void impl__OnDrawPopupWindowButtonBorder_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect__PEAVCMFCDesktopAlertWndButton___Z();
extern "C" void impl__OnDrawPopupWindowCaption_CMFCVisualManagerOffice2003__UEAAKPEAVCDC__VCRect__PEAVCMFCDesktopAlertWnd___Z();
extern "C" void impl__OnDrawPropertySheetListItem_CMFCVisualManagerOfficeXP__MEAAKPEAVCDC__PEAVCMFCPropertySheet__VCRect__HH_Z();
extern "C" void impl__OnDrawRibbonApplicationButton_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonButton___Z();
extern "C" void impl__OnDrawRibbonButtonBorder_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCRibbonButton___Z();
extern "C" void impl__OnDrawRibbonButtonsGroup_CMFCVisualManagerOffice2003__UEAAKPEAVCDC__PEAVCMFCRibbonButtonsGroup__VCRect___Z();
extern "C" void impl__OnDrawRibbonCaptionButton_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonCaptionButton___Z();
extern "C" void impl__OnDrawRibbonCaption_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonBar__VCRect__2_Z();
extern "C" void impl__OnDrawRibbonCategoryCaption_CMFCVisualManagerOffice2003__UEAAKPEAVCDC__PEAVCMFCRibbonContextCaption___Z();
extern "C" void impl__OnDrawRibbonCategoryScroll_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCRibbonCategoryScroll___Z();
extern "C" void impl__OnDrawRibbonCategoryTab_CMFCVisualManagerOffice2003__UEAAKPEAVCDC__PEAVCMFCRibbonTab__H_Z();
extern "C" void impl__OnDrawRibbonCategory_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonCategory__VCRect___Z();
extern "C" void impl__OnDrawRibbonCheckBoxOnList_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonCheckBox__VCRect__HH_Z();
extern "C" void impl__OnDrawRibbonColorPaletteBox_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCRibbonColorButton__PEAVCMFCRibbonGalleryIcon__KVCRect__HHHHH_Z();
extern "C" void impl__OnDrawRibbonDefaultPaneButtonContext_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonButton___Z();
extern "C" void impl__OnDrawRibbonDefaultPaneButtonIndicator_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonButton__VCRect__HH_Z();
extern "C" void impl__OnDrawRibbonDefaultPaneButton_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonButton___Z();
extern "C" void impl__OnDrawRibbonGalleryBorder_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonGallery__VCRect___Z();
extern "C" void impl__OnDrawRibbonGalleryButton_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonGalleryIcon___Z();
extern "C" void impl__OnDrawRibbonKeyTip_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonBaseElement__VCRect__V__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z();
extern "C" void impl__OnDrawRibbonLabel_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonLabel__VCRect___Z();
extern "C" void impl__OnDrawRibbonLaunchButton_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonLaunchButton__PEAVCMFCRibbonPanel___Z();
extern "C" void impl__OnDrawRibbonMainPanelButtonBorder_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonButton___Z();
extern "C" void impl__OnDrawRibbonMainPanelFrame_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonMainPanel__VCRect___Z();
extern "C" void impl__OnDrawRibbonMenuCheckFrame_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCRibbonButton__VCRect___Z();
extern "C" void impl__OnDrawRibbonPanelCaption_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonPanel__VCRect___Z();
extern "C" void impl__OnDrawRibbonPanel_CMFCVisualManager__UEAAKPEAVCDC__PEAVCMFCRibbonPanel__VCRect__2_Z();
extern "C" void impl__OnDrawRibbonProgressBar_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__PEAVCMFCRibbonProgressBar__VCRect__2H_Z();
extern "C" void impl__OnDrawRibbonQuickAccessToolBarSeparator_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__PEAVCMFCRibbonSeparator__VCRect___Z();
extern "C" void impl__OnDrawRibbonRecentFilesFrame_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCRibbonMainPanel__VCRect___Z();
extern "C" void impl__OnDrawRibbonSliderChannel_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__PEAVCMFCRibbonSlider__VCRect___Z();
extern "C" void impl__OnDrawRibbonSliderThumb_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__PEAVCMFCRibbonSlider__VCRect__HHH_Z();
extern "C" void impl__OnDrawRibbonSliderZoomButton_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__PEAVCMFCRibbonSlider__VCRect__HHHH_Z();
extern "C" void impl__OnDrawRibbonStatusBarPane_CMFCVisualManagerOffice2003__UEAAKPEAVCDC__PEAVCMFCRibbonStatusBar__PEAVCMFCRibbonStatusBarPane___Z();
extern "C" void impl__OnDrawRibbonTabsFrame_CMFCVisualManager__UEAAKPEAVCDC__PEAVCMFCRibbonBar__VCRect___Z();
extern "C" void impl__OnDrawScrollButtons_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__AEBVCRect__HHH_Z();
extern "C" void impl__OnDrawSeparator_CMFCVisualManagerVS2005__UEAAXPEAVCDC__PEAVCBasePane__VCRect__H_Z();
extern "C" void impl__OnDrawShowAllMenuItems_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect__W4AFX_BUTTON_STATE_CMFCVisualManager___Z();
extern "C" void impl__OnDrawSpinButtons_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__VCRect__HHPEAVCMFCSpinButtonCtrl___Z();
extern "C" void impl__OnDrawSplitterBorder_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCSplitterWndEx__VCRect___Z();
extern "C" void impl__OnDrawSplitterBox_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCSplitterWndEx__AEAVCRect___Z();
extern "C" void impl__OnDrawStatusBarPaneBorder_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__PEAVCMFCStatusBar__VCRect__II_Z();
extern "C" void impl__OnDrawStatusBarProgress_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__PEAVCMFCStatusBar__VCRect__HHKKKH_Z();
extern "C" void impl__OnDrawStatusBarSizeBox_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__PEAVCMFCStatusBar__VCRect___Z();
extern "C" void impl__OnDrawTabCloseButton_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__VCRect__PEBVCMFCBaseTabCtrl__HHH_Z();
extern "C" void impl__OnDrawTabContent_CMFCVisualManager__UEAAXPEAVCDC__VCRect__HHPEBVCMFCBaseTabCtrl__K_Z();
extern "C" void impl__OnDrawTabResizeBar_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCBaseTabCtrl__HVCRect__PEAVCBrush__PEAVCPen___Z();
extern "C" void impl__OnDrawTab_CMFCVisualManagerVS2005__UEAAXPEAVCDC__VCRect__HHPEBVCMFCBaseTabCtrl___Z();
extern "C" void impl__OnDrawTabsButtonBorder_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__AEAVCRect__PEAVCMFCButton__IPEAVCMFCBaseTabCtrl___Z();
extern "C" void impl__OnDrawTask_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__PEAVCMFCTasksPaneTask__PEAVCImageList__HH_Z();
extern "C" void impl__OnDrawTasksGroupAreaBorder_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect__HH_Z();
extern "C" void impl__OnDrawTasksGroupCaption_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__PEAVCMFCTasksPaneTaskGroup__HHH_Z();
extern "C" void impl__OnDrawTasksGroupIcon_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCTasksPaneTaskGroup__HHHH_Z();
extern "C" void impl__OnDrawTearOffCaption_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect__H_Z();
extern "C" void impl__OnDrawToolBoxFrame_CMFCVisualManagerVS2005__UEAAXPEAVCDC__AEBVCRect___Z();
extern "C" void impl__OnEraseMDIClientArea_CMFCVisualManager__UEAAHPEAVCDC__VCRect___Z();
extern "C" void impl__OnErasePopupWindowButton_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect__PEAVCMFCDesktopAlertWndButton___Z();
extern "C" void impl__OnEraseTabsArea_CMFCVisualManagerVS2005__UEAAXPEAVCDC__VCRect__PEBVCMFCBaseTabCtrl___Z();
extern "C" void impl__OnEraseTabsButton_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect__PEAVCMFCButton__PEAVCMFCBaseTabCtrl___Z();
extern "C" void impl__OnEraseTabsFrame_CMFCVisualManagerOffice2003__UEAAHPEAVCDC__VCRect__PEBVCMFCBaseTabCtrl___Z();
extern "C" void impl__OnFillAutoHideButtonBackground_CMFCVisualManagerVS2005__UEAAXPEAVCDC__VCRect__PEAVCMFCAutoHideButton___Z();
extern "C" void impl__OnFillBarBackground_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__PEAVCBasePane__VCRect__2H_Z();
extern "C" void impl__OnFillButtonInterior_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__PEAVCMFCToolBarButton__VCRect__W4AFX_BUTTON_STATE_CMFCVisualManager___Z();
extern "C" void impl__OnFillCaptionBarButton_CMFCVisualManagerOfficeXP__MEAAKPEAVCDC__PEAVCMFCCaptionBar__VCRect__HHHHH_Z();
extern "C" void impl__OnFillCommandsListBackground_CMFCVisualManagerOffice2003__UEAAKPEAVCDC__VCRect__H_Z();
extern "C" void impl__OnFillHeaderCtrlBackground_CMFCVisualManagerOffice2003__UEAAXPEAVCMFCHeaderCtrl__PEAVCDC__VCRect___Z();
extern "C" void impl__OnFillHighlightedArea_CMFCVisualManagerVS2005__UEAAXPEAVCDC__VCRect__PEAVCBrush__PEAVCMFCToolBarButton___Z();
extern "C" void impl__OnFillMiniFrameCaption_CMFCVisualManagerVS2005__UEAAKPEAVCDC__VCRect__PEAVCPaneFrameWnd__H_Z();
extern "C" void impl__OnFillOutlookBarCaption_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect__AEAK_Z();
extern "C" void impl__OnFillOutlookPageButton_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__AEBVCRect__HHAEAK_Z();
extern "C" void impl__OnFillPopupWindowBackground_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect___Z();
extern "C" void impl__OnFillRibbonButton_CMFCVisualManagerOfficeXP__MEAAKPEAVCDC__PEAVCMFCRibbonButton___Z();
extern "C" void impl__OnFillRibbonEdit_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonRichEditCtrl__VCRect__HHHAEAK33_Z();
extern "C" void impl__OnFillRibbonMainPanelButton_CMFCVisualManager__UEAAKPEAVCDC__PEAVCMFCRibbonButton___Z();
extern "C" void impl__OnFillRibbonMenuFrame_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCRibbonMainPanel__VCRect___Z();
extern "C" void impl__OnFillRibbonQuickAccessToolBarPopup_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonPanelMenuBar__VCRect___Z();
extern "C" void impl__OnFillSplitterBackground_CMFCVisualManager__UEAAXPEAVCDC__PEAVCSplitterWndEx__VCRect___Z();
extern "C" void impl__OnFillTab_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect__PEAVCBrush__HHPEBVCMFCBaseTabCtrl___Z();
extern "C" void impl__OnFillTasksGroupInterior_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect__H_Z();
extern "C" void impl__OnFillTasksPaneBackground_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect___Z();
extern "C" void impl__OnFillToolTip_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCToolTipCtrl__VCRect__AEAK3_Z();
extern "C" void impl__OnHighlightMenuItem_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCToolBarMenuButton__VCRect__AEAK_Z();
extern "C" void impl__OnHighlightQuickCustomizeMenuButton_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__PEAVCMFCToolBarMenuButton__VCRect___Z();
extern "C" void impl__OnHighlightRarelyUsedMenuItems_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect___Z();
extern "C" void impl__OnNcActivate_CMFCVisualManager__UEAAHPEAVCWnd__H_Z();
extern "C" void impl__OnNcPaint_CMFCVisualManager__UEAAHPEAVCWnd__AEBVCObList__VCRect___Z();
extern "C" void impl__OnSetWindowRegion_CMFCVisualManager__UEAAHPEAVCWnd__VCSize___Z();
extern "C" void impl__OnUpdateSystemColors_CMFCVisualManagerVS2005__UEAAXXZ();
extern "C" void impl__RibbonCategoryColorToRGB_CMFCVisualManager__UEAAKW4AFX_RibbonCategoryColor___Z();
extern "C" void MS_ABI impl___1CMFCVisualManagerVS2005__UEAA_XZ(void*);
static void* MS_ABI CMFCVisualManagerVS2005_DeletingDtor(void* p, unsigned int flags) { impl___1CMFCVisualManagerVS2005__UEAA_XZ(p); if (flags & 1) ::operator delete(p); return p; }
extern void* const g_retailVft_CMFCVisualManagerVS2005[204] = {
    (void*)&impl__GetRuntimeClass_CMFCVisualManagerVS2005__UEBAPEAUCRuntimeClass__XZ,   // 0 +0x0 0x1b4c50
    (void*)&CMFCVisualManagerVS2005_DeletingDtor,   // 1 +0x8 CMFCVisualManagerVS2005::~CMFCVisualManagerVS2005() [vector deleting]
    (void*)&vm27d0,   // 2 +0x10 inline RVA 0x27d0 void CObject::Serialize(CArchive &)
    (void*)&vm27d0,   // 3 +0x18 inline RVA 0x27d0 void CObject::AssertValid() const
    (void*)&vm27d0,   // 4 +0x20 inline RVA 0x27d0 void CObject::Dump(CDumpContext &) const
    (void*)&impl__DrawPushButton_CMFCBaseVisualManager__UEAAHPEAVCDC__VCRect__PEAVCMFCButton__I_Z,   // 5 +0x28 0x18fa40
    (void*)&impl__DrawStatusBarProgress_CMFCBaseVisualManager__UEAAHPEAVCDC__PEAVCMFCStatusBar__VCRect__HHKKKH_Z,   // 6 +0x30 0x18fb40
    (void*)&impl__DrawComboDropButton_CMFCBaseVisualManager__UEAAHPEAVCDC__VCRect__HHH_Z,   // 7 +0x38 0x18fd20
    (void*)&impl__DrawComboBorder_CMFCBaseVisualManager__UEAAHPEAVCDC__VCRect__HHH_Z,   // 8 +0x40 0x18fd90
    (void*)&impl__FillReBarPane_CMFCBaseVisualManager__UEAAXPEAVCDC__PEAVCBasePane__VCRect___Z,   // 9 +0x48 0x18fe40
    (void*)&impl__DrawCheckBox_CMFCBaseVisualManager__UEAAHPEAVCDC__VCRect__HHHH_Z,   // 10 +0x50 0x190010
    (void*)&impl__DrawRadioButton_CMFCBaseVisualManager__UEAAHPEAVCDC__VCRect__HHHH_Z,   // 11 +0x58 0x1900e0
    (void*)&impl__GetStandardWindowsTheme_CMFCBaseVisualManager__UEAA_AW4WinXpTheme_1_XZ,   // 12 +0x60 0x190180
    (void*)&vm190600,   // 13 +0x68 inline RVA 0x190600 BOOL CMFCVisualManagerOffice2003::IsWindowsThemingSupported() const
    (void*)&impl__OnUpdateSystemColors_CMFCVisualManagerVS2005__UEAAXXZ,   // 14 +0x70 0x1b4dc0
    (void*)&impl__OnFillBarBackground_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__PEAVCBasePane__VCRect__2H_Z,   // 15 +0x78 0x190d00
    (void*)&impl__OnDrawPaneBorder_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__PEAVCBasePane__AEAVCRect___Z,   // 16 +0x80 0x191730
    (void*)&impl__OnDrawMenuBorder_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__PEAVCMFCPopupMenu__VCRect___Z,   // 17 +0x88 0x193df0
    (void*)&impl__OnDrawMenuShadow_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__AEBVCRect__1HHHPEAVCBitmap__2H_Z,   // 18 +0x90 0x1aebf0
    (void*)&impl__OnDrawBarGripper_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect__HPEAVCBasePane___Z,   // 19 +0x98 0x1917c0
    (void*)&impl__OnDrawSeparator_CMFCVisualManagerVS2005__UEAAXPEAVCDC__PEAVCBasePane__VCRect__H_Z,   // 20 +0xa0 0x1b6570
    (void*)&impl__OnDrawMenuLabel_CMFCVisualManagerOfficeXP__MEAAKPEAVCDC__VCRect___Z,   // 21 +0xa8 0x1b4820
    (void*)&impl__OnDrawPaneCaption_CMFCVisualManagerVS2005__UEAAKPEAVCDC__PEAVCDockablePane__HVCRect__2_Z,   // 22 +0xb0 0x1b5330
    (void*)&impl__OnDrawCaptionButton_CMFCVisualManagerVS2005__UEAAXPEAVCDC__PEAVCMFCCaptionButton__HHHHH_Z,   // 23 +0xb8 0x1b5600
    (void*)&impl__OnDrawMenuSystemButton_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__VCRect__IIH_Z,   // 24 +0xc0 0x1b1280
    (void*)&impl__OnDrawStatusBarPaneBorder_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__PEAVCMFCStatusBar__VCRect__II_Z,   // 25 +0xc8 0x196560
    (void*)&impl__GetStatusBarPaneTextColor_CMFCVisualManager__UEAAKPEAVCMFCStatusBar__PEAVCMFCStatusBarPaneInfo___Z,   // 26 +0xd0 0x18b870
    (void*)&impl__OnDrawStatusBarProgress_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__PEAVCMFCStatusBar__VCRect__HHKKKH_Z,   // 27 +0xd8 0x196480
    (void*)&impl__OnDrawStatusBarSizeBox_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__PEAVCMFCStatusBar__VCRect___Z,   // 28 +0xe0 0x1972e0
    (void*)&impl__OnDrawComboDropButton_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect__HHHPEAVCMFCToolBarComboBoxButton___Z,   // 29 +0xe8 0x193990
    (void*)&impl__OnDrawComboBorder_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect__HHHPEAVCMFCToolBarComboBoxButton___Z,   // 30 +0xf0 0x191b20
    (void*)&impl__OnDrawEditBorder_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__VCRect__HHPEAVCMFCToolBarEditBoxButton___Z,   // 31 +0xf8 0x1b20d0
    (void*)&impl__OnDrawTearOffCaption_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect__H_Z,   // 32 +0x100 0x193c70
    (void*)&impl__OnDrawMenuResizeBar_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__VCRect__H_Z,   // 33 +0x108 0x1b0c50
    (void*)&impl__OnDrawMenuScrollButton_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__VCRect__HHHH_Z,   // 34 +0x110 0x1b0e30
    (void*)&impl__OnFillButtonInterior_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__PEAVCMFCToolBarButton__VCRect__W4AFX_BUTTON_STATE_CMFCVisualManager___Z,   // 35 +0x118 0x191e90
    (void*)&impl__OnDrawButtonBorder_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__PEAVCMFCToolBarButton__VCRect__W4AFX_BUTTON_STATE_CMFCVisualManager___Z,   // 36 +0x120 0x1920a0
    (void*)&impl__OnDrawButtonSeparator_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCToolBarButton__VCRect__W4AFX_BUTTON_STATE_CMFCVisualManager__H_Z,   // 37 +0x128 0x1b3220
    (void*)&impl__OnHighlightMenuItem_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCToolBarMenuButton__VCRect__AEAK_Z,   // 38 +0x130 0x1afa70
    (void*)&impl__GetHighlightedMenuItemTextColor_CMFCVisualManagerOfficeXP__MEAAKPEAVCMFCToolBarMenuButton___Z,   // 39 +0x138 0x1afb30
    (void*)&vm3a60,   // 40 +0x140 inline RVA 0x3a60 BOOL CMFCVisualManagerOfficeXP::IsHighlightWholeMenuItem()
    (void*)&impl__GetMenuItemTextColor_CMFCVisualManager__UEAAKPEAVCMFCToolBarMenuButton__HH_Z,   // 41 +0x148 0x18b7c0
    (void*)&impl__OnHighlightRarelyUsedMenuItems_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect___Z,   // 42 +0x150 0x196e80
    (void*)&impl__OnDrawMenuCheck_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCToolBarMenuButton__VCRect__HH_Z,   // 43 +0x158 0x184ed0
    (void*)&impl__OnDrawMenuItemButton_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCToolBarMenuButton__VCRect__HH_Z,   // 44 +0x160 0x184f20
    (void*)&vm183f50,   // 45 +0x168 inline RVA 0x183f50 void CMFCVisualManager::OnFillMenuImageRect(CDC *, CMFCToolBarButton *, CRect, CMFCVisualManager::AFX_BUTTON_STATE)
    (void*)&vm71e0,   // 46 +0x170 inline RVA 0x71e0 BOOL CMFCVisualManager::IsOwnerDrawMenuCheck()
    (void*)&impl__GetToolbarButtonTextColor_CMFCVisualManagerOfficeXP__MEAAKPEAVCMFCToolBarButton__W4AFX_BUTTON_STATE_CMFCVisualManager___Z,   // 47 +0x178 0x1b1f50
    (void*)&vm190610,   // 48 +0x180 inline RVA 0x190610 COLORREF CMFCVisualManagerOffice2003::GetToolbarDisabledColor() const
    (void*)&impl__IsToolbarRoundShape_CMFCVisualManagerOffice2003__UEAAHPEAVCMFCToolBar___Z,   // 49 +0x188 0x190cd0
    (void*)&vme190,   // 50 +0x190 inline RVA 0xe190 COLORREF CMFCVisualManagerOfficeXP::GetToolbarHighlightColor()
    (void*)&impl__GetToolbarDisabledTextColor_CMFCVisualManager__UEAAKXZ,   // 51 +0x198 0x184d30
    (void*)&vm71e0,   // 52 +0x1a0 inline RVA 0x71e0 int CMFCVisualManager::GetDockingPaneCaptionExtraHeight() const
    (void*)&impl__GetCaptionBarTextColor_CMFCVisualManager__UEAAKPEAVCMFCCaptionBar___Z,   // 53 +0x1a8 0x1885a0
    (void*)&impl__OnDrawCaptionBarInfoArea_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCCaptionBar__VCRect___Z,   // 54 +0x1b0 0x1b4b60
    (void*)&impl__OnDrawCaptionBarBorder_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__PEAVCMFCCaptionBar__VCRect__KH_Z,   // 55 +0x1b8 0x1938a0
    (void*)&impl__OnFillCaptionBarButton_CMFCVisualManagerOfficeXP__MEAAKPEAVCDC__PEAVCMFCCaptionBar__VCRect__HHHHH_Z,   // 56 +0x1c0 0x1b48f0
    (void*)&impl__OnDrawCaptionBarButtonBorder_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCCaptionBar__VCRect__HHHHH_Z,   // 57 +0x1c8 0x1b4a40
    (void*)&impl__OnFillOutlookPageButton_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__AEBVCRect__HHAEAK_Z,   // 58 +0x1d0 0x191c50
    (void*)&impl__OnDrawOutlookPageButtonBorder_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__AEAVCRect__HH_Z,   // 59 +0x1d8 0x191dc0
    (void*)&impl__OnDrawOutlookBarSplitter_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect___Z,   // 60 +0x1e0 0x196a20
    (void*)&impl__OnFillOutlookBarCaption_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect__AEAK_Z,   // 61 +0x1e8 0x196bb0
    (void*)&impl__OnEraseTabsArea_CMFCVisualManagerVS2005__UEAAXPEAVCDC__VCRect__PEBVCMFCBaseTabCtrl___Z,   // 62 +0x1f0 0x1b57d0
    (void*)&impl__OnDrawTab_CMFCVisualManagerVS2005__UEAAXPEAVCDC__VCRect__HHPEBVCMFCBaseTabCtrl___Z,   // 63 +0x1f8 0x1b5a30
    (void*)&impl__OnFillTab_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect__PEAVCBrush__HHPEBVCMFCBaseTabCtrl___Z,   // 64 +0x200 0x194850
    (void*)&impl__OnDrawTabContent_CMFCVisualManager__UEAAXPEAVCDC__VCRect__HHPEBVCMFCBaseTabCtrl__K_Z,   // 65 +0x208 0x186c80
    (void*)&impl__OnDrawTabCloseButton_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__VCRect__PEBVCMFCBaseTabCtrl__HHH_Z,   // 66 +0x210 0x1b16e0
    (void*)&impl__OnEraseTabsButton_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect__PEAVCMFCButton__PEAVCMFCBaseTabCtrl___Z,   // 67 +0x218 0x194c60
    (void*)&impl__OnDrawTabsButtonBorder_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__AEAVCRect__PEAVCMFCButton__IPEAVCMFCBaseTabCtrl___Z,   // 68 +0x220 0x194f10
    (void*)&impl__GetTabFrameColors_CMFCVisualManagerVS2005__UEAAXPEBVCMFCBaseTabCtrl__AEAK11111AEAPEAVCBrush__2_Z,   // 69 +0x228 0x1b64d0
    (void*)&impl__OnEraseTabsFrame_CMFCVisualManagerOffice2003__UEAAHPEAVCDC__VCRect__PEBVCMFCBaseTabCtrl___Z,   // 70 +0x230 0x194aa0
    (void*)&vm3a60,   // 71 +0x238 inline RVA 0x3a60 BOOL CMFCVisualManagerOffice2003::IsHighlightOneNoteTabs() const
    (void*)&vm71e0,   // 72 +0x240 inline RVA 0x71e0 BOOL CMFCVisualManager::AlwaysHighlight3DTabs() const
    (void*)&vm88a0,   // 73 +0x248 inline RVA 0x88a0 COLORREF CMFCVisualManager::GetTabTextColor(const CMFCBaseTabCtrl *, int, BOOL)
    (void*)&vm71e0,   // 74 +0x250 inline RVA 0x71e0 int CMFCVisualManager::GetTabHorzMargin(const CMFCBaseTabCtrl *)
    (void*)&impl__OnDrawTabResizeBar_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCBaseTabCtrl__HVCRect__PEAVCBrush__PEAVCPen___Z,   // 75 +0x258 0x187280
    (void*)&vm27d0,   // 76 +0x260 inline RVA 0x27d0 void CMFCVisualManager::AdjustTabTextRect(CRect &)
    (void*)&vm3a60,   // 77 +0x268 inline RVA 0x3a60 int CMFCVisualManagerVS2005::GetMDITabsBordersSize()
    (void*)&impl__GetDockingTabsBordersSize_CMFCVisualManagerVS2005__UEAAHXZ,   // 78 +0x270 0x1b6840
    (void*)&vm71e0,   // 79 +0x278 inline RVA 0x71e0 BOOL CMFCVisualManagerOffice2003::IsDockingTabHasBorder()
    (void*)&impl__OnFillCommandsListBackground_CMFCVisualManagerOffice2003__UEAAKPEAVCDC__VCRect__H_Z,   // 80 +0x280 0x196260
    (void*)&impl__OnDrawMenuArrowOnCustomizeList_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__VCRect__H_Z,   // 81 +0x288 0x1b08c0
    (void*)&vm88e0,   // 82 +0x290 inline RVA 0x88e0 CSize CMFCVisualManager::GetButtonExtraBorder() const
    (void*)&vm88e0,   // 83 +0x298 inline RVA 0x88e0 CSize CMFCVisualManager::GetCaptionButtonExtraBorder() const
    (void*)&impl__OnFillMiniFrameCaption_CMFCVisualManagerVS2005__UEAAKPEAVCDC__VCRect__PEAVCPaneFrameWnd__H_Z,   // 84 +0x2a0 0x1b68d0
    (void*)&impl__OnDrawMiniFrameBorder_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCPaneFrameWnd__VCRect__2_Z,   // 85 +0x2a8 0x1b1b20
    (void*)&impl__OnDrawFloatingToolbarBorder_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCBaseToolBar__VCRect__2_Z,   // 86 +0x2b0 0x1b1d60
    (void*)&impl__OnFillHeaderCtrlBackground_CMFCVisualManagerOffice2003__UEAAXPEAVCMFCHeaderCtrl__PEAVCDC__VCRect___Z,   // 87 +0x2b8 0x196600
    (void*)&impl__OnDrawHeaderCtrlBorder_CMFCVisualManagerOffice2003__UEAAXPEAVCMFCHeaderCtrl__PEAVCDC__AEAVCRect__HH_Z,   // 88 +0x2c0 0x197450
    (void*)&impl__OnDrawHeaderCtrlSortArrow_CMFCVisualManager__UEAAXPEAVCMFCHeaderCtrl__PEAVCDC__AEAVCRect__H_Z,   // 89 +0x2c8 0x188e40
    (void*)&impl__OnDrawPropertySheetListItem_CMFCVisualManagerOfficeXP__MEAAKPEAVCDC__PEAVCMFCPropertySheet__VCRect__HH_Z,   // 90 +0x2d0 0x1b4760
    (void*)&impl__OnFillTasksPaneBackground_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect___Z,   // 91 +0x2d8 0x1956f0
    (void*)&impl__OnDrawTasksGroupCaption_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__PEAVCMFCTasksPaneTaskGroup__HHH_Z,   // 92 +0x2e0 0x1957e0
    (void*)&impl__OnDrawTasksGroupIcon_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCTasksPaneTaskGroup__HHHH_Z,   // 93 +0x2e8 0x189520
    (void*)&impl__OnFillTasksGroupInterior_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect__H_Z,   // 94 +0x2f0 0x195da0
    (void*)&impl__OnDrawTasksGroupAreaBorder_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect__HH_Z,   // 95 +0x2f8 0x195ea0
    (void*)&impl__OnDrawTask_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__PEAVCMFCTasksPaneTask__PEAVCImageList__HH_Z,   // 96 +0x300 0x195f40
    (void*)&impl__OnDrawScrollButtons_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__AEBVCRect__HHH_Z,   // 97 +0x308 0x196090
    (void*)&impl__OnDrawToolBoxFrame_CMFCVisualManagerVS2005__UEAAXPEAVCDC__AEBVCRect___Z,   // 98 +0x310 0x1b6990
    (void*)&impl__OnDrawPaneDivider_CMFCVisualManager__UEAAXPEAVCDC__PEAVCPaneDivider__VCRect__H_Z,   // 99 +0x318 0x189cd0
    (void*)&impl__OnDrawExpandingBox_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect__HK_Z,   // 100 +0x320 0x1970f0
    (void*)&impl__GetPropertyGridGroupColor_CMFCVisualManagerVS2005__UEAAKPEAVCMFCPropertyGridCtrl___Z,   // 101 +0x328 0x1b6860
    (void*)&impl__GetPropertyGridGroupTextColor_CMFCVisualManagerOffice2003__UEAAKPEAVCMFCPropertyGridCtrl___Z,   // 102 +0x330 0x197a00
    (void*)&impl__OnDrawSplitterBorder_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCSplitterWndEx__VCRect___Z,   // 103 +0x338 0x1b2ea0
    (void*)&impl__OnDrawSplitterBox_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCSplitterWndEx__AEAVCRect___Z,   // 104 +0x340 0x1b2f90
    (void*)&impl__OnFillSplitterBackground_CMFCVisualManager__UEAAXPEAVCDC__PEAVCSplitterWndEx__VCRect___Z,   // 105 +0x348 0x189fe0
    (void*)&impl__OnDrawCheckBox_CMFCVisualManager__UEAAXPEAVCDC__VCRect__HHH_Z,   // 106 +0x350 0x18a030
    (void*)&impl__OnDrawCheckBoxEx_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect__HHHH_Z,   // 107 +0x358 0x197950
    (void*)&impl__OnDrawControlBorder_CMFCVisualManagerOffice2003__UEAAXPEAVCWnd___Z,   // 108 +0x360 0x196fa0
    (void*)&vm1b4c10,   // 109 +0x368 inline RVA 0x1b4c10 BOOL CMFCVisualManagerVS2005::HasOverlappedAutoHideButtons() const
    (void*)&impl__OnFillAutoHideButtonBackground_CMFCVisualManagerVS2005__UEAAXPEAVCDC__VCRect__PEAVCMFCAutoHideButton___Z,   // 110 +0x370 0x1b6160
    (void*)&impl__OnDrawAutoHideButtonBorder_CMFCVisualManagerVS2005__UEAAXPEAVCDC__VCRect__1PEAVCMFCAutoHideButton___Z,   // 111 +0x378 0x1b62f0
    (void*)&impl__GetAutoHideButtonTextColor_CMFCVisualManagerOfficeXP__MEAAKPEAVCMFCAutoHideButton___Z,   // 112 +0x380 0x1b31d0
    (void*)&impl__OnDrawBrowseButton_CMFCVisualManagerOffice2003__UEAAHPEAVCDC__VCRect__PEAVCMFCEditBrowseCtrl__W4AFX_BUTTON_STATE_CMFCVisualManager__AEAK_Z,   // 113 +0x388 0x196cc0
    (void*)&impl__OnDrawSpinButtons_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__VCRect__HHPEAVCMFCSpinButtonCtrl___Z,   // 114 +0x390 0x1b2aa0
    (void*)&vm190620,   // 115 +0x398 inline RVA 0x190620 BOOL CMFCVisualManagerOffice2003::DrawPushButtonWinXP(CDC *, CRect, CMFCButton *, UINT)
    (void*)&vm190650,   // 116 +0x3a0 inline RVA 0x190650 BOOL CMFCVisualManagerOffice2003::DrawComboDropButtonWinXP(CDC *, CRect, BOOL, BOOL, BOOL)
    (void*)&vm190690,   // 117 +0x3a8 inline RVA 0x190690 BOOL CMFCVisualManagerOffice2003::DrawComboBorderWinXP(CDC *, CRect, BOOL, BOOL, BOOL)
    (void*)&impl__GetSmartDockingBaseGuideColors_CMFCVisualManagerOffice2003__UEAAXAEAK0_Z,   // 118 +0x3b0 0x197160
    (void*)&impl__GetSmartDockingHighlightToneColor_CMFCVisualManagerOffice2003__UEAAKXZ,   // 119 +0x3b8 0x197230
    (void*)&vm3a60,   // 120 +0x3c0 inline RVA 0x3a60 AFX_SMARTDOCK_THEME CMFCVisualManager::GetSmartDockingTheme()
    (void*)&impl__OnFillPopupWindowBackground_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect___Z,   // 121 +0x3c8 0x1974b0
    (void*)&impl__OnDrawPopupWindowBorder_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect___Z,   // 122 +0x3d0 0x1975a0
    (void*)&impl__OnDrawPopupWindowCaption_CMFCVisualManagerOffice2003__UEAAKPEAVCDC__VCRect__PEAVCMFCDesktopAlertWnd___Z,   // 123 +0x3d8 0x1975d0
    (void*)&impl__OnErasePopupWindowButton_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect__PEAVCMFCDesktopAlertWndButton___Z,   // 124 +0x3e0 0x197750
    (void*)&impl__OnDrawPopupWindowButtonBorder_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect__PEAVCMFCDesktopAlertWndButton___Z,   // 125 +0x3e8 0x197900
    (void*)&vm71e0,   // 126 +0x3f0 inline RVA 0x71e0 BOOL CMFCVisualManager::IsDefaultWinXPPopupButton(CMFCDesktopAlertWndButton *) const
    (void*)&vm71e0,   // 127 +0x3f8 inline RVA 0x71e0 BOOL CMFCVisualManager::IsOwnerDrawCaption()
    (void*)&impl__OnSetWindowRegion_CMFCVisualManager__UEAAHPEAVCWnd__VCSize___Z,   // 128 +0x400 0x18ede0
    (void*)&impl__OnActivateApp_CMFCVisualManager__UEAAXPEAVCWnd__H_Z,   // 129 +0x408 0x27d0
    (void*)&impl__OnNcPaint_CMFCVisualManager__UEAAHPEAVCWnd__AEBVCObList__VCRect___Z,   // 130 +0x410 0x71e0
    (void*)&impl__OnNcActivate_CMFCVisualManager__UEAAHPEAVCWnd__H_Z,   // 131 +0x418 0x71e0
    (void*)&impl__GetNcBtnSize_CMFCVisualManager__UEBA_AVCSize__H_Z,   // 132 +0x420 0x88e0
    (void*)&impl__OnDrawRibbonTabsFrame_CMFCVisualManager__UEAAKPEAVCDC__PEAVCMFCRibbonBar__VCRect___Z,   // 133 +0x428 0x18c0b0
    (void*)&impl__OnDrawRibbonApplicationButton_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonButton___Z,   // 134 +0x430 0x18bf20
    (void*)&impl__OnDrawRibbonCategory_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonCategory__VCRect___Z,   // 135 +0x438 0x18c170
    (void*)&impl__OnDrawRibbonCategoryTab_CMFCVisualManagerOffice2003__UEAAKPEAVCDC__PEAVCMFCRibbonTab__H_Z,   // 136 +0x440 0x197a10
    (void*)&impl__OnDrawRibbonCategoryScroll_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCRibbonCategoryScroll___Z,   // 137 +0x448 0x1b3ed0
    (void*)&impl__OnDrawRibbonPanel_CMFCVisualManager__UEAAKPEAVCDC__PEAVCMFCRibbonPanel__VCRect__2_Z,   // 138 +0x450 0x18c960
    (void*)&impl__OnDrawRibbonPanelCaption_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonPanel__VCRect___Z,   // 139 +0x458 0x18cb30
    (void*)&impl__OnDrawRibbonLaunchButton_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonLaunchButton__PEAVCMFCRibbonPanel___Z,   // 140 +0x460 0x18cce0
    (void*)&impl__OnDrawRibbonDefaultPaneButton_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonButton___Z,   // 141 +0x468 0x18cdd0
    (void*)&impl__OnDrawRibbonDefaultPaneButtonContext_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonButton___Z,   // 142 +0x470 0x18ce50
    (void*)&impl__OnDrawRibbonDefaultPaneButtonIndicator_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonButton__VCRect__HH_Z,   // 143 +0x478 0x18cf30
    (void*)&impl__OnFillRibbonButton_CMFCVisualManagerOfficeXP__MEAAKPEAVCDC__PEAVCMFCRibbonButton___Z,   // 144 +0x480 0x1b35f0
    (void*)&impl__OnFillRibbonEdit_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonRichEditCtrl__VCRect__HHHAEAK33_Z,   // 145 +0x488 0x18d3e0
    (void*)&impl__OnDrawRibbonButtonBorder_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCRibbonButton___Z,   // 146 +0x490 0x1b3bd0
    (void*)&impl__OnDrawRibbonMenuCheckFrame_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCRibbonButton__VCRect___Z,   // 147 +0x498 0x1b4050
    (void*)&impl__OnFillRibbonMainPanelButton_CMFCVisualManager__UEAAKPEAVCDC__PEAVCMFCRibbonButton___Z,   // 148 +0x4a0 0x18d3a0
    (void*)&impl__OnDrawRibbonMainPanelButtonBorder_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonButton___Z,   // 149 +0x4a8 0x18d3c0
    (void*)&impl__OnDrawRibbonCaption_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonBar__VCRect__2_Z,   // 150 +0x4b0 0x18b8f0
    (void*)&vm71e0,   // 151 +0x4b8 inline RVA 0x71e0 int CMFCVisualManager::GetRibbonQuickAccessToolBarChevronOffset()
    (void*)&vm71e0,   // 152 +0x4c0 inline RVA 0x71e0 int CMFCVisualManager::GetRibbonQuickAccessToolBarRightMargin()
    (void*)&vm183f90,   // 153 +0x4c8 inline RVA 0x183f90 COLORREF CMFCVisualManager::GetRibbonQuickAccessToolBarTextColor(BOOL)
    (void*)&impl__OnDrawRibbonCaptionButton_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonCaptionButton___Z,   // 154 +0x4d0 0x18bc50
    (void*)&impl__OnDrawRibbonButtonsGroup_CMFCVisualManagerOffice2003__UEAAKPEAVCDC__PEAVCMFCRibbonButtonsGroup__VCRect___Z,   // 155 +0x4d8 0x197fc0
    (void*)&impl__OnDrawDefaultRibbonImage_CMFCVisualManager__UEAAXPEAVCDC__VCRect__HHH_Z,   // 156 +0x4e0 0x18bd30
    (void*)&impl__OnDrawRibbonMainPanelFrame_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonMainPanel__VCRect___Z,   // 157 +0x4e8 0x18d990
    (void*)&impl__OnFillRibbonMenuFrame_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCRibbonMainPanel__VCRect___Z,   // 158 +0x4f0 0x1b40b0
    (void*)&impl__OnDrawRibbonRecentFilesFrame_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCRibbonMainPanel__VCRect___Z,   // 159 +0x4f8 0x1b40e0
    (void*)&impl__OnDrawRibbonLabel_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonLabel__VCRect___Z,   // 160 +0x500 0x27d0
    (void*)&impl__OnDrawRibbonGalleryButton_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonGalleryIcon___Z,   // 161 +0x508 0x18db80
    (void*)&impl__OnDrawRibbonGalleryBorder_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonGallery__VCRect___Z,   // 162 +0x510 0x18dbe0
    (void*)&impl__RibbonCategoryColorToRGB_CMFCVisualManager__UEAAKW4AFX_RibbonCategoryColor___Z,   // 163 +0x518 0x18dc60
    (void*)&impl__OnDrawRibbonCategoryCaption_CMFCVisualManagerOffice2003__UEAAKPEAVCDC__PEAVCMFCRibbonContextCaption___Z,   // 164 +0x520 0x198100
    (void*)&impl__OnDrawRibbonStatusBarPane_CMFCVisualManagerOffice2003__UEAAKPEAVCDC__PEAVCMFCRibbonStatusBar__PEAVCMFCRibbonStatusBarPane___Z,   // 165 +0x528 0x1986e0
    (void*)&impl__GetRibbonSliderColors_CMFCVisualManagerOfficeXP__MEAAXPEAVCMFCRibbonSlider__HHHAEAK1_Z,   // 166 +0x530 0x1b4360
    (void*)&impl__OnDrawRibbonSliderZoomButton_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__PEAVCMFCRibbonSlider__VCRect__HHHH_Z,   // 167 +0x538 0x198250
    (void*)&impl__OnDrawRibbonSliderChannel_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__PEAVCMFCRibbonSlider__VCRect___Z,   // 168 +0x540 0x1984e0
    (void*)&impl__OnDrawRibbonSliderThumb_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__PEAVCMFCRibbonSlider__VCRect__HHH_Z,   // 169 +0x548 0x1985d0
    (void*)&impl__OnDrawRibbonProgressBar_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__PEAVCMFCRibbonProgressBar__VCRect__2H_Z,   // 170 +0x550 0x198860
    (void*)&impl__OnFillRibbonQuickAccessToolBarPopup_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonPanelMenuBar__VCRect___Z,   // 171 +0x558 0x18e670
    (void*)&vm183fb0,   // 172 +0x560 inline RVA 0x183fb0 int CMFCVisualManager::GetRibbonPopupBorderSize(const CMFCRibbonPanelMenu *) const
    (void*)&impl__OnDrawRibbonQuickAccessToolBarSeparator_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__PEAVCMFCRibbonSeparator__VCRect___Z,   // 173 +0x568 0x198930
    (void*)&vm71e0,   // 174 +0x570 inline RVA 0x71e0 BOOL CMFCVisualManager::IsLayeredRibbonKeyTip() const
    (void*)&impl__OnDrawRibbonKeyTip_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonBaseElement__VCRect__V__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z,   // 175 +0x578 0x18e790
    (void*)&impl__OnDrawRibbonCheckBoxOnList_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonCheckBox__VCRect__HH_Z,   // 176 +0x580 0x18e990
    (void*)&impl__GetRibbonHyperlinkTextColor_CMFCVisualManager__UEAAKPEAVCMFCRibbonLinkCtrl___Z,   // 177 +0x588 0x18ea20
    (void*)&impl__GetRibbonStatusBarTextColor_CMFCVisualManager__UEAAKPEAVCMFCRibbonStatusBar___Z,   // 178 +0x590 0x18ae00
    (void*)&impl__GetRibbonEditBackgroundColor_CMFCVisualManager__UEAAKPEAVCMFCRibbonRichEditCtrl__HHH_Z,   // 179 +0x598 0x18ead0
    (void*)&impl__OnDrawRibbonColorPaletteBox_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCRibbonColorButton__PEAVCMFCRibbonGalleryIcon__KVCRect__HHHHH_Z,   // 180 +0x5a0 0x1b4510
    (void*)&impl__DrawTextOnGlass_CMFCVisualManager__UEAAHPEAVCDC__V__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__VCRect__KHK_Z,   // 181 +0x5a8 0x18f1d0
    (void*)&impl__OnEraseMDIClientArea_CMFCVisualManager__UEAAHPEAVCDC__VCRect___Z,   // 182 +0x5b0 0x71e0
    (void*)&impl__GetToolTipInfo_CMFCVisualManagerOffice2003__UEAAHAEAVCMFCToolTipInfo__I_Z,   // 183 +0x5b8 0x198a90
    (void*)&impl__OnFillToolTip_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCToolTipCtrl__VCRect__AEAK3_Z,   // 184 +0x5c0 0x18f100
    (void*)&vm5da20,   // 185 +0x5c8 inline RVA 0x5da20 int CMFCVisualManagerOfficeXP::GetMenuImageMargin() const
    (void*)&vm71e0,   // 186 +0x5d0 inline RVA 0x71e0 int CMFCVisualManagerOfficeXP::GetPopupMenuGap() const
    (void*)&vm183fc0,   // 187 +0x5d8 inline RVA 0x183fc0 CRect CMFCVisualManager::GetMenuImageFrameOffset() const
    (void*)&vm3a60,   // 188 +0x5e0 inline RVA 0x3a60 int CMFCVisualManagerOffice2003::GetToolBarCustomizeButtonMargin() const
    (void*)&vm71e0,   // 189 +0x5e8 inline RVA 0x71e0 BOOL CMFCVisualManagerOffice2003::IsOffsetPressedButton() const
    (void*)&vm183fe0,   // 190 +0x5f0 inline RVA 0x183fe0 BOOL CMFCVisualManager::IsOfficeXPStyleMenus() const
    (void*)&vm183fb0,   // 191 +0x5f8 inline RVA 0x183fb0 int CMFCVisualManager::GetPopupMenuBorderSize() const
    (void*)&impl__GetShowAllMenuItemsHeight_CMFCVisualManagerOffice2003__UEAAHPEAVCDC__AEBVCSize___Z,   // 192 +0x600 0x193880
    (void*)&impl__OnDrawShowAllMenuItems_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect__W4AFX_BUTTON_STATE_CMFCVisualManager___Z,   // 193 +0x608 0x193720
    (void*)&impl__OnHighlightQuickCustomizeMenuButton_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__PEAVCMFCToolBarMenuButton__VCRect___Z,   // 194 +0x610 0x197390
    (void*)&impl__OnDrawCaptionButtonIcon_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCCaptionButton__W4IMAGES_IDS_CMenuImages__HHVCPoint___Z,   // 195 +0x618 0x1b0670
    (void*)&impl__CreateGripperBrush_CMFCVisualManagerOfficeXP__MEAAXXZ,   // 196 +0x620 0x1b0f90
    (void*)&impl__ExtendMenuButton_CMFCVisualManagerOfficeXP__MEAAXPEAVCMFCToolBarMenuButton__AEAVCRect___Z,   // 197 +0x628 0x1b10d0
    (void*)&impl__GetWindowColor_CMFCVisualManagerOffice2003__MEBAKXZ,   // 198 +0x630 0x196e50
    (void*)&impl__OnFillHighlightedArea_CMFCVisualManagerVS2005__UEAAXPEAVCDC__VCRect__PEAVCBrush__PEAVCMFCToolBarButton___Z,   // 199 +0x638 0x1b6740
    (void*)&impl__GetBaseThemeColor_CMFCVisualManagerOffice2003__UEAAKXZ,   // 200 +0x640 0x197340
    (void*)&impl__DrawCustomizeButton_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect__HW4AFX_BUTTON_STATE_CMFCVisualManager__HH_Z,   // 201 +0x648 0x190910
    (void*)&vm1906d0,   // 202 +0x650 inline RVA 0x1906d0 COLORREF CMFCVisualManagerOffice2003::GetHighlightMenuItemColor() const
    (void*)&impl__ModifyGlobalColors_CMFCVisualManagerOffice2003__MEAAXXZ,   // 203 +0x658 0x194f50
};

// Retail vftable of CMFCVisualManagerVS2008: mfc140u RVA 0x31e268, 205 slots.
extern "C" void impl__CreateGripperBrush_CMFCVisualManagerOfficeXP__MEAAXXZ();
extern "C" void impl__DrawCheckBox_CMFCBaseVisualManager__UEAAHPEAVCDC__VCRect__HHHH_Z();
extern "C" void impl__DrawComboBorder_CMFCBaseVisualManager__UEAAHPEAVCDC__VCRect__HHH_Z();
extern "C" void impl__DrawComboDropButton_CMFCBaseVisualManager__UEAAHPEAVCDC__VCRect__HHH_Z();
extern "C" void impl__DrawCustomizeButton_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect__HW4AFX_BUTTON_STATE_CMFCVisualManager__HH_Z();
extern "C" void impl__DrawPushButton_CMFCBaseVisualManager__UEAAHPEAVCDC__VCRect__PEAVCMFCButton__I_Z();
extern "C" void impl__DrawRadioButton_CMFCBaseVisualManager__UEAAHPEAVCDC__VCRect__HHHH_Z();
extern "C" void impl__DrawStatusBarProgress_CMFCBaseVisualManager__UEAAHPEAVCDC__PEAVCMFCStatusBar__VCRect__HHKKKH_Z();
extern "C" void impl__DrawTextOnGlass_CMFCVisualManager__UEAAHPEAVCDC__V__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__VCRect__KHK_Z();
extern "C" void impl__ExtendMenuButton_CMFCVisualManagerOfficeXP__MEAAXPEAVCMFCToolBarMenuButton__AEAVCRect___Z();
extern "C" void impl__FillReBarPane_CMFCBaseVisualManager__UEAAXPEAVCDC__PEAVCBasePane__VCRect___Z();
extern "C" void impl__GetAutoHideButtonTextColor_CMFCVisualManagerOfficeXP__MEAAKPEAVCMFCAutoHideButton___Z();
extern "C" void impl__GetBaseThemeColor_CMFCVisualManagerOffice2003__UEAAKXZ();
extern "C" void impl__GetCaptionBarTextColor_CMFCVisualManager__UEAAKPEAVCMFCCaptionBar___Z();
extern "C" void impl__GetDockingTabsBordersSize_CMFCVisualManagerVS2005__UEAAHXZ();
extern "C" void impl__GetHighlightedMenuItemTextColor_CMFCVisualManagerOfficeXP__MEAAKPEAVCMFCToolBarMenuButton___Z();
extern "C" void impl__GetMenuItemTextColor_CMFCVisualManager__UEAAKPEAVCMFCToolBarMenuButton__HH_Z();
extern "C" void impl__GetNcBtnSize_CMFCVisualManager__UEBA_AVCSize__H_Z();
extern "C" void impl__GetPropertyGridGroupColor_CMFCVisualManagerVS2005__UEAAKPEAVCMFCPropertyGridCtrl___Z();
extern "C" void impl__GetPropertyGridGroupTextColor_CMFCVisualManagerOffice2003__UEAAKPEAVCMFCPropertyGridCtrl___Z();
extern "C" void impl__GetRibbonEditBackgroundColor_CMFCVisualManager__UEAAKPEAVCMFCRibbonRichEditCtrl__HHH_Z();
extern "C" void impl__GetRibbonHyperlinkTextColor_CMFCVisualManager__UEAAKPEAVCMFCRibbonLinkCtrl___Z();
extern "C" void impl__GetRibbonSliderColors_CMFCVisualManagerOfficeXP__MEAAXPEAVCMFCRibbonSlider__HHHAEAK1_Z();
extern "C" void impl__GetRibbonStatusBarTextColor_CMFCVisualManager__UEAAKPEAVCMFCRibbonStatusBar___Z();
extern "C" void impl__GetRuntimeClass_CMFCVisualManagerVS2008__UEBAPEAUCRuntimeClass__XZ();
extern "C" void impl__GetShowAllMenuItemsHeight_CMFCVisualManagerOffice2003__UEAAHPEAVCDC__AEBVCSize___Z();
extern "C" void impl__GetSmartDockingBaseGuideColors_CMFCVisualManagerOffice2003__UEAAXAEAK0_Z();
extern "C" void impl__GetSmartDockingHighlightToneColor_CMFCVisualManagerOffice2003__UEAAKXZ();
extern "C" void impl__GetSmartDockingTheme_CMFCVisualManagerVS2008__UEAA_AW4AFX_SMARTDOCK_THEME__XZ();
extern "C" void impl__GetStandardWindowsTheme_CMFCBaseVisualManager__UEAA_AW4WinXpTheme_1_XZ();
extern "C" void impl__GetStatusBarPaneTextColor_CMFCVisualManager__UEAAKPEAVCMFCStatusBar__PEAVCMFCStatusBarPaneInfo___Z();
extern "C" void impl__GetTabFrameColors_CMFCVisualManagerVS2008__UEAAXPEBVCMFCBaseTabCtrl__AEAK11111AEAPEAVCBrush__2_Z();
extern "C" void impl__GetToolTipInfo_CMFCVisualManagerOffice2003__UEAAHAEAVCMFCToolTipInfo__I_Z();
extern "C" void impl__GetToolbarButtonTextColor_CMFCVisualManagerOfficeXP__MEAAKPEAVCMFCToolBarButton__W4AFX_BUTTON_STATE_CMFCVisualManager___Z();
extern "C" void impl__GetToolbarDisabledTextColor_CMFCVisualManager__UEAAKXZ();
extern "C" void impl__GetWindowColor_CMFCVisualManagerOffice2003__MEBAKXZ();
extern "C" void impl__IsToolbarRoundShape_CMFCVisualManagerOffice2003__UEAAHPEAVCMFCToolBar___Z();
extern "C" void impl__ModifyGlobalColors_CMFCVisualManagerOffice2003__MEAAXXZ();
extern "C" void impl__OnActivateApp_CMFCVisualManager__UEAAXPEAVCWnd__H_Z();
extern "C" void impl__OnDrawAutoHideButtonBorder_CMFCVisualManagerVS2008__UEAAXPEAVCDC__VCRect__1PEAVCMFCAutoHideButton___Z();
extern "C" void impl__OnDrawBarGripper_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect__HPEAVCBasePane___Z();
extern "C" void impl__OnDrawBrowseButton_CMFCVisualManagerOffice2003__UEAAHPEAVCDC__VCRect__PEAVCMFCEditBrowseCtrl__W4AFX_BUTTON_STATE_CMFCVisualManager__AEAK_Z();
extern "C" void impl__OnDrawButtonBorder_CMFCVisualManagerVS2008__UEAAXPEAVCDC__PEAVCMFCToolBarButton__VCRect__W4AFX_BUTTON_STATE_CMFCVisualManager___Z();
extern "C" void impl__OnDrawButtonSeparator_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCToolBarButton__VCRect__W4AFX_BUTTON_STATE_CMFCVisualManager__H_Z();
extern "C" void impl__OnDrawCaptionBarBorder_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__PEAVCMFCCaptionBar__VCRect__KH_Z();
extern "C" void impl__OnDrawCaptionBarButtonBorder_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCCaptionBar__VCRect__HHHHH_Z();
extern "C" void impl__OnDrawCaptionBarInfoArea_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCCaptionBar__VCRect___Z();
extern "C" void impl__OnDrawCaptionButtonIcon_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCCaptionButton__W4IMAGES_IDS_CMenuImages__HHVCPoint___Z();
extern "C" void impl__OnDrawCaptionButton_CMFCVisualManagerVS2005__UEAAXPEAVCDC__PEAVCMFCCaptionButton__HHHHH_Z();
extern "C" void impl__OnDrawCheckBoxEx_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect__HHHH_Z();
extern "C" void impl__OnDrawCheckBox_CMFCVisualManager__UEAAXPEAVCDC__VCRect__HHH_Z();
extern "C" void impl__OnDrawComboBorder_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect__HHHPEAVCMFCToolBarComboBoxButton___Z();
extern "C" void impl__OnDrawComboDropButton_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect__HHHPEAVCMFCToolBarComboBoxButton___Z();
extern "C" void impl__OnDrawControlBorder_CMFCVisualManagerOffice2003__UEAAXPEAVCWnd___Z();
extern "C" void impl__OnDrawDefaultRibbonImage_CMFCVisualManager__UEAAXPEAVCDC__VCRect__HHH_Z();
extern "C" void impl__OnDrawEditBorder_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__VCRect__HHPEAVCMFCToolBarEditBoxButton___Z();
extern "C" void impl__OnDrawExpandingBox_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect__HK_Z();
extern "C" void impl__OnDrawFloatingToolbarBorder_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCBaseToolBar__VCRect__2_Z();
extern "C" void impl__OnDrawHeaderCtrlBorder_CMFCVisualManagerOffice2003__UEAAXPEAVCMFCHeaderCtrl__PEAVCDC__AEAVCRect__HH_Z();
extern "C" void impl__OnDrawHeaderCtrlSortArrow_CMFCVisualManager__UEAAXPEAVCMFCHeaderCtrl__PEAVCDC__AEAVCRect__H_Z();
extern "C" void impl__OnDrawMenuArrowOnCustomizeList_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__VCRect__H_Z();
extern "C" void impl__OnDrawMenuBorder_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__PEAVCMFCPopupMenu__VCRect___Z();
extern "C" void impl__OnDrawMenuCheck_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCToolBarMenuButton__VCRect__HH_Z();
extern "C" void impl__OnDrawMenuItemButton_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCToolBarMenuButton__VCRect__HH_Z();
extern "C" void impl__OnDrawMenuLabel_CMFCVisualManagerOfficeXP__MEAAKPEAVCDC__VCRect___Z();
extern "C" void impl__OnDrawMenuResizeBar_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__VCRect__H_Z();
extern "C" void impl__OnDrawMenuScrollButton_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__VCRect__HHHH_Z();
extern "C" void impl__OnDrawMenuShadow_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__AEBVCRect__1HHHPEAVCBitmap__2H_Z();
extern "C" void impl__OnDrawMenuSystemButton_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__VCRect__IIH_Z();
extern "C" void impl__OnDrawMiniFrameBorder_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCPaneFrameWnd__VCRect__2_Z();
extern "C" void impl__OnDrawOutlookBarSplitter_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect___Z();
extern "C" void impl__OnDrawOutlookPageButtonBorder_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__AEAVCRect__HH_Z();
extern "C" void impl__OnDrawPaneBorder_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__PEAVCBasePane__AEAVCRect___Z();
extern "C" void impl__OnDrawPaneCaption_CMFCVisualManagerVS2008__UEAAKPEAVCDC__PEAVCDockablePane__HVCRect__2_Z();
extern "C" void impl__OnDrawPaneDivider_CMFCVisualManager__UEAAXPEAVCDC__PEAVCPaneDivider__VCRect__H_Z();
extern "C" void impl__OnDrawPopupWindowBorder_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect___Z();
extern "C" void impl__OnDrawPopupWindowButtonBorder_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect__PEAVCMFCDesktopAlertWndButton___Z();
extern "C" void impl__OnDrawPopupWindowCaption_CMFCVisualManagerOffice2003__UEAAKPEAVCDC__VCRect__PEAVCMFCDesktopAlertWnd___Z();
extern "C" void impl__OnDrawPropertySheetListItem_CMFCVisualManagerOfficeXP__MEAAKPEAVCDC__PEAVCMFCPropertySheet__VCRect__HH_Z();
extern "C" void impl__OnDrawRibbonApplicationButton_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonButton___Z();
extern "C" void impl__OnDrawRibbonButtonBorder_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCRibbonButton___Z();
extern "C" void impl__OnDrawRibbonButtonsGroup_CMFCVisualManagerOffice2003__UEAAKPEAVCDC__PEAVCMFCRibbonButtonsGroup__VCRect___Z();
extern "C" void impl__OnDrawRibbonCaptionButton_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonCaptionButton___Z();
extern "C" void impl__OnDrawRibbonCaption_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonBar__VCRect__2_Z();
extern "C" void impl__OnDrawRibbonCategoryCaption_CMFCVisualManagerOffice2003__UEAAKPEAVCDC__PEAVCMFCRibbonContextCaption___Z();
extern "C" void impl__OnDrawRibbonCategoryScroll_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCRibbonCategoryScroll___Z();
extern "C" void impl__OnDrawRibbonCategoryTab_CMFCVisualManagerOffice2003__UEAAKPEAVCDC__PEAVCMFCRibbonTab__H_Z();
extern "C" void impl__OnDrawRibbonCategory_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonCategory__VCRect___Z();
extern "C" void impl__OnDrawRibbonCheckBoxOnList_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonCheckBox__VCRect__HH_Z();
extern "C" void impl__OnDrawRibbonColorPaletteBox_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCRibbonColorButton__PEAVCMFCRibbonGalleryIcon__KVCRect__HHHHH_Z();
extern "C" void impl__OnDrawRibbonDefaultPaneButtonContext_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonButton___Z();
extern "C" void impl__OnDrawRibbonDefaultPaneButtonIndicator_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonButton__VCRect__HH_Z();
extern "C" void impl__OnDrawRibbonDefaultPaneButton_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonButton___Z();
extern "C" void impl__OnDrawRibbonGalleryBorder_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonGallery__VCRect___Z();
extern "C" void impl__OnDrawRibbonGalleryButton_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonGalleryIcon___Z();
extern "C" void impl__OnDrawRibbonKeyTip_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonBaseElement__VCRect__V__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z();
extern "C" void impl__OnDrawRibbonLabel_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonLabel__VCRect___Z();
extern "C" void impl__OnDrawRibbonLaunchButton_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonLaunchButton__PEAVCMFCRibbonPanel___Z();
extern "C" void impl__OnDrawRibbonMainPanelButtonBorder_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonButton___Z();
extern "C" void impl__OnDrawRibbonMainPanelFrame_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonMainPanel__VCRect___Z();
extern "C" void impl__OnDrawRibbonMenuCheckFrame_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCRibbonButton__VCRect___Z();
extern "C" void impl__OnDrawRibbonPanelCaption_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonPanel__VCRect___Z();
extern "C" void impl__OnDrawRibbonPanel_CMFCVisualManager__UEAAKPEAVCDC__PEAVCMFCRibbonPanel__VCRect__2_Z();
extern "C" void impl__OnDrawRibbonProgressBar_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__PEAVCMFCRibbonProgressBar__VCRect__2H_Z();
extern "C" void impl__OnDrawRibbonQuickAccessToolBarSeparator_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__PEAVCMFCRibbonSeparator__VCRect___Z();
extern "C" void impl__OnDrawRibbonRecentFilesFrame_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCRibbonMainPanel__VCRect___Z();
extern "C" void impl__OnDrawRibbonSliderChannel_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__PEAVCMFCRibbonSlider__VCRect___Z();
extern "C" void impl__OnDrawRibbonSliderThumb_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__PEAVCMFCRibbonSlider__VCRect__HHH_Z();
extern "C" void impl__OnDrawRibbonSliderZoomButton_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__PEAVCMFCRibbonSlider__VCRect__HHHH_Z();
extern "C" void impl__OnDrawRibbonStatusBarPane_CMFCVisualManagerOffice2003__UEAAKPEAVCDC__PEAVCMFCRibbonStatusBar__PEAVCMFCRibbonStatusBarPane___Z();
extern "C" void impl__OnDrawRibbonTabsFrame_CMFCVisualManager__UEAAKPEAVCDC__PEAVCMFCRibbonBar__VCRect___Z();
extern "C" void impl__OnDrawScrollButtons_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__AEBVCRect__HHH_Z();
extern "C" void impl__OnDrawSeparator_CMFCVisualManagerVS2005__UEAAXPEAVCDC__PEAVCBasePane__VCRect__H_Z();
extern "C" void impl__OnDrawShowAllMenuItems_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect__W4AFX_BUTTON_STATE_CMFCVisualManager___Z();
extern "C" void impl__OnDrawSpinButtons_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__VCRect__HHPEAVCMFCSpinButtonCtrl___Z();
extern "C" void impl__OnDrawSplitterBorder_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCSplitterWndEx__VCRect___Z();
extern "C" void impl__OnDrawSplitterBox_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCSplitterWndEx__AEAVCRect___Z();
extern "C" void impl__OnDrawStatusBarPaneBorder_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__PEAVCMFCStatusBar__VCRect__II_Z();
extern "C" void impl__OnDrawStatusBarProgress_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__PEAVCMFCStatusBar__VCRect__HHKKKH_Z();
extern "C" void impl__OnDrawStatusBarSizeBox_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__PEAVCMFCStatusBar__VCRect___Z();
extern "C" void impl__OnDrawTabCloseButton_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__VCRect__PEBVCMFCBaseTabCtrl__HHH_Z();
extern "C" void impl__OnDrawTabContent_CMFCVisualManager__UEAAXPEAVCDC__VCRect__HHPEBVCMFCBaseTabCtrl__K_Z();
extern "C" void impl__OnDrawTabResizeBar_CMFCVisualManagerVS2008__UEAAXPEAVCDC__PEAVCMFCBaseTabCtrl__HVCRect__PEAVCBrush__PEAVCPen___Z();
extern "C" void impl__OnDrawTab_CMFCVisualManagerVS2008__UEAAXPEAVCDC__VCRect__HHPEBVCMFCBaseTabCtrl___Z();
extern "C" void impl__OnDrawTabsButtonBorder_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__AEAVCRect__PEAVCMFCButton__IPEAVCMFCBaseTabCtrl___Z();
extern "C" void impl__OnDrawTask_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__PEAVCMFCTasksPaneTask__PEAVCImageList__HH_Z();
extern "C" void impl__OnDrawTasksGroupAreaBorder_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect__HH_Z();
extern "C" void impl__OnDrawTasksGroupCaption_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__PEAVCMFCTasksPaneTaskGroup__HHH_Z();
extern "C" void impl__OnDrawTasksGroupIcon_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCTasksPaneTaskGroup__HHHH_Z();
extern "C" void impl__OnDrawTearOffCaption_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect__H_Z();
extern "C" void impl__OnDrawToolBoxFrame_CMFCVisualManagerVS2005__UEAAXPEAVCDC__AEBVCRect___Z();
extern "C" void impl__OnEraseMDIClientArea_CMFCVisualManager__UEAAHPEAVCDC__VCRect___Z();
extern "C" void impl__OnErasePopupWindowButton_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect__PEAVCMFCDesktopAlertWndButton___Z();
extern "C" void impl__OnEraseTabsArea_CMFCVisualManagerVS2008__UEAAXPEAVCDC__VCRect__PEBVCMFCBaseTabCtrl___Z();
extern "C" void impl__OnEraseTabsButton_CMFCVisualManagerVS2008__UEAAXPEAVCDC__VCRect__PEAVCMFCButton__PEAVCMFCBaseTabCtrl___Z();
extern "C" void impl__OnEraseTabsFrame_CMFCVisualManagerVS2008__UEAAHPEAVCDC__VCRect__PEBVCMFCBaseTabCtrl___Z();
extern "C" void impl__OnFillAutoHideButtonBackground_CMFCVisualManagerVS2005__UEAAXPEAVCDC__VCRect__PEAVCMFCAutoHideButton___Z();
extern "C" void impl__OnFillBarBackground_CMFCVisualManagerVS2008__UEAAXPEAVCDC__PEAVCBasePane__VCRect__2H_Z();
extern "C" void impl__OnFillButtonInterior_CMFCVisualManagerVS2008__UEAAXPEAVCDC__PEAVCMFCToolBarButton__VCRect__W4AFX_BUTTON_STATE_CMFCVisualManager___Z();
extern "C" void impl__OnFillCaptionBarButton_CMFCVisualManagerOfficeXP__MEAAKPEAVCDC__PEAVCMFCCaptionBar__VCRect__HHHHH_Z();
extern "C" void impl__OnFillCommandsListBackground_CMFCVisualManagerVS2008__UEAAKPEAVCDC__VCRect__H_Z();
extern "C" void impl__OnFillHeaderCtrlBackground_CMFCVisualManagerOffice2003__UEAAXPEAVCMFCHeaderCtrl__PEAVCDC__VCRect___Z();
extern "C" void impl__OnFillHighlightedArea_CMFCVisualManagerVS2005__UEAAXPEAVCDC__VCRect__PEAVCBrush__PEAVCMFCToolBarButton___Z();
extern "C" void impl__OnFillMiniFrameCaption_CMFCVisualManagerVS2005__UEAAKPEAVCDC__VCRect__PEAVCPaneFrameWnd__H_Z();
extern "C" void impl__OnFillOutlookBarCaption_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect__AEAK_Z();
extern "C" void impl__OnFillOutlookPageButton_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__AEBVCRect__HHAEAK_Z();
extern "C" void impl__OnFillPopupWindowBackground_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect___Z();
extern "C" void impl__OnFillRibbonButton_CMFCVisualManagerOfficeXP__MEAAKPEAVCDC__PEAVCMFCRibbonButton___Z();
extern "C" void impl__OnFillRibbonEdit_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonRichEditCtrl__VCRect__HHHAEAK33_Z();
extern "C" void impl__OnFillRibbonMainPanelButton_CMFCVisualManager__UEAAKPEAVCDC__PEAVCMFCRibbonButton___Z();
extern "C" void impl__OnFillRibbonMenuFrame_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCRibbonMainPanel__VCRect___Z();
extern "C" void impl__OnFillRibbonQuickAccessToolBarPopup_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonPanelMenuBar__VCRect___Z();
extern "C" void impl__OnFillSplitterBackground_CMFCVisualManager__UEAAXPEAVCDC__PEAVCSplitterWndEx__VCRect___Z();
extern "C" void impl__OnFillTab_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect__PEAVCBrush__HHPEBVCMFCBaseTabCtrl___Z();
extern "C" void impl__OnFillTasksGroupInterior_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect__H_Z();
extern "C" void impl__OnFillTasksPaneBackground_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect___Z();
extern "C" void impl__OnFillToolTip_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCToolTipCtrl__VCRect__AEAK3_Z();
extern "C" void impl__OnHighlightMenuItem_CMFCVisualManagerVS2008__UEAAXPEAVCDC__PEAVCMFCToolBarMenuButton__VCRect__AEAK_Z();
extern "C" void impl__OnHighlightQuickCustomizeMenuButton_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__PEAVCMFCToolBarMenuButton__VCRect___Z();
extern "C" void impl__OnHighlightRarelyUsedMenuItems_CMFCVisualManagerVS2008__UEAAXPEAVCDC__VCRect___Z();
extern "C" void impl__OnNcActivate_CMFCVisualManager__UEAAHPEAVCWnd__H_Z();
extern "C" void impl__OnNcPaint_CMFCVisualManager__UEAAHPEAVCWnd__AEBVCObList__VCRect___Z();
extern "C" void impl__OnSetWindowRegion_CMFCVisualManager__UEAAHPEAVCWnd__VCSize___Z();
extern "C" void impl__OnUpdateSystemColors_CMFCVisualManagerVS2008__UEAAXXZ();
extern "C" void impl__RibbonCategoryColorToRGB_CMFCVisualManager__UEAAKW4AFX_RibbonCategoryColor___Z();
extern "C" void MS_ABI impl___1CMFCVisualManagerVS2008__UEAA_XZ(void*);
static void* MS_ABI CMFCVisualManagerVS2008_DeletingDtor(void* p, unsigned int flags) { impl___1CMFCVisualManagerVS2008__UEAA_XZ(p); if (flags & 1) ::operator delete(p); return p; }
extern void* const g_retailVft_CMFCVisualManagerVS2008[205] = {
    (void*)&impl__GetRuntimeClass_CMFCVisualManagerVS2008__UEBAPEAUCRuntimeClass__XZ,   // 0 +0x0 0x1b6a70
    (void*)&CMFCVisualManagerVS2008_DeletingDtor,   // 1 +0x8 CMFCVisualManagerVS2008::~CMFCVisualManagerVS2008() [vector deleting]
    (void*)&vm27d0,   // 2 +0x10 inline RVA 0x27d0 void CObject::Serialize(CArchive &)
    (void*)&vm27d0,   // 3 +0x18 inline RVA 0x27d0 void CObject::AssertValid() const
    (void*)&vm27d0,   // 4 +0x20 inline RVA 0x27d0 void CObject::Dump(CDumpContext &) const
    (void*)&impl__DrawPushButton_CMFCBaseVisualManager__UEAAHPEAVCDC__VCRect__PEAVCMFCButton__I_Z,   // 5 +0x28 0x18fa40
    (void*)&impl__DrawStatusBarProgress_CMFCBaseVisualManager__UEAAHPEAVCDC__PEAVCMFCStatusBar__VCRect__HHKKKH_Z,   // 6 +0x30 0x18fb40
    (void*)&impl__DrawComboDropButton_CMFCBaseVisualManager__UEAAHPEAVCDC__VCRect__HHH_Z,   // 7 +0x38 0x18fd20
    (void*)&impl__DrawComboBorder_CMFCBaseVisualManager__UEAAHPEAVCDC__VCRect__HHH_Z,   // 8 +0x40 0x18fd90
    (void*)&impl__FillReBarPane_CMFCBaseVisualManager__UEAAXPEAVCDC__PEAVCBasePane__VCRect___Z,   // 9 +0x48 0x18fe40
    (void*)&impl__DrawCheckBox_CMFCBaseVisualManager__UEAAHPEAVCDC__VCRect__HHHH_Z,   // 10 +0x50 0x190010
    (void*)&impl__DrawRadioButton_CMFCBaseVisualManager__UEAAHPEAVCDC__VCRect__HHHH_Z,   // 11 +0x58 0x1900e0
    (void*)&impl__GetStandardWindowsTheme_CMFCBaseVisualManager__UEAA_AW4WinXpTheme_1_XZ,   // 12 +0x60 0x190180
    (void*)&vm190600,   // 13 +0x68 inline RVA 0x190600 BOOL CMFCVisualManagerOffice2003::IsWindowsThemingSupported() const
    (void*)&impl__OnUpdateSystemColors_CMFCVisualManagerVS2008__UEAAXXZ,   // 14 +0x70 0x1b8100
    (void*)&impl__OnFillBarBackground_CMFCVisualManagerVS2008__UEAAXPEAVCDC__PEAVCBasePane__VCRect__2H_Z,   // 15 +0x78 0x1b6b20
    (void*)&impl__OnDrawPaneBorder_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__PEAVCBasePane__AEAVCRect___Z,   // 16 +0x80 0x191730
    (void*)&impl__OnDrawMenuBorder_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__PEAVCMFCPopupMenu__VCRect___Z,   // 17 +0x88 0x193df0
    (void*)&impl__OnDrawMenuShadow_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__AEBVCRect__1HHHPEAVCBitmap__2H_Z,   // 18 +0x90 0x1aebf0
    (void*)&impl__OnDrawBarGripper_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect__HPEAVCBasePane___Z,   // 19 +0x98 0x1917c0
    (void*)&impl__OnDrawSeparator_CMFCVisualManagerVS2005__UEAAXPEAVCDC__PEAVCBasePane__VCRect__H_Z,   // 20 +0xa0 0x1b6570
    (void*)&impl__OnDrawMenuLabel_CMFCVisualManagerOfficeXP__MEAAKPEAVCDC__VCRect___Z,   // 21 +0xa8 0x1b4820
    (void*)&impl__OnDrawPaneCaption_CMFCVisualManagerVS2008__UEAAKPEAVCDC__PEAVCDockablePane__HVCRect__2_Z,   // 22 +0xb0 0x1b7f70
    (void*)&impl__OnDrawCaptionButton_CMFCVisualManagerVS2005__UEAAXPEAVCDC__PEAVCMFCCaptionButton__HHHHH_Z,   // 23 +0xb8 0x1b5600
    (void*)&impl__OnDrawMenuSystemButton_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__VCRect__IIH_Z,   // 24 +0xc0 0x1b1280
    (void*)&impl__OnDrawStatusBarPaneBorder_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__PEAVCMFCStatusBar__VCRect__II_Z,   // 25 +0xc8 0x196560
    (void*)&impl__GetStatusBarPaneTextColor_CMFCVisualManager__UEAAKPEAVCMFCStatusBar__PEAVCMFCStatusBarPaneInfo___Z,   // 26 +0xd0 0x18b870
    (void*)&impl__OnDrawStatusBarProgress_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__PEAVCMFCStatusBar__VCRect__HHKKKH_Z,   // 27 +0xd8 0x196480
    (void*)&impl__OnDrawStatusBarSizeBox_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__PEAVCMFCStatusBar__VCRect___Z,   // 28 +0xe0 0x1972e0
    (void*)&impl__OnDrawComboDropButton_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect__HHHPEAVCMFCToolBarComboBoxButton___Z,   // 29 +0xe8 0x193990
    (void*)&impl__OnDrawComboBorder_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect__HHHPEAVCMFCToolBarComboBoxButton___Z,   // 30 +0xf0 0x191b20
    (void*)&impl__OnDrawEditBorder_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__VCRect__HHPEAVCMFCToolBarEditBoxButton___Z,   // 31 +0xf8 0x1b20d0
    (void*)&impl__OnDrawTearOffCaption_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect__H_Z,   // 32 +0x100 0x193c70
    (void*)&impl__OnDrawMenuResizeBar_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__VCRect__H_Z,   // 33 +0x108 0x1b0c50
    (void*)&impl__OnDrawMenuScrollButton_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__VCRect__HHHH_Z,   // 34 +0x110 0x1b0e30
    (void*)&impl__OnFillButtonInterior_CMFCVisualManagerVS2008__UEAAXPEAVCDC__PEAVCMFCToolBarButton__VCRect__W4AFX_BUTTON_STATE_CMFCVisualManager___Z,   // 35 +0x118 0x1b6f10
    (void*)&impl__OnDrawButtonBorder_CMFCVisualManagerVS2008__UEAAXPEAVCDC__PEAVCMFCToolBarButton__VCRect__W4AFX_BUTTON_STATE_CMFCVisualManager___Z,   // 36 +0x120 0x1b6e60
    (void*)&impl__OnDrawButtonSeparator_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCToolBarButton__VCRect__W4AFX_BUTTON_STATE_CMFCVisualManager__H_Z,   // 37 +0x128 0x1b3220
    (void*)&impl__OnHighlightMenuItem_CMFCVisualManagerVS2008__UEAAXPEAVCDC__PEAVCMFCToolBarMenuButton__VCRect__AEAK_Z,   // 38 +0x130 0x1b7060
    (void*)&impl__GetHighlightedMenuItemTextColor_CMFCVisualManagerOfficeXP__MEAAKPEAVCMFCToolBarMenuButton___Z,   // 39 +0x138 0x1afb30
    (void*)&vm3a60,   // 40 +0x140 inline RVA 0x3a60 BOOL CMFCVisualManagerOfficeXP::IsHighlightWholeMenuItem()
    (void*)&impl__GetMenuItemTextColor_CMFCVisualManager__UEAAKPEAVCMFCToolBarMenuButton__HH_Z,   // 41 +0x148 0x18b7c0
    (void*)&impl__OnHighlightRarelyUsedMenuItems_CMFCVisualManagerVS2008__UEAAXPEAVCDC__VCRect___Z,   // 42 +0x150 0x1b6d40
    (void*)&impl__OnDrawMenuCheck_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCToolBarMenuButton__VCRect__HH_Z,   // 43 +0x158 0x184ed0
    (void*)&impl__OnDrawMenuItemButton_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCToolBarMenuButton__VCRect__HH_Z,   // 44 +0x160 0x184f20
    (void*)&vm183f50,   // 45 +0x168 inline RVA 0x183f50 void CMFCVisualManager::OnFillMenuImageRect(CDC *, CMFCToolBarButton *, CRect, CMFCVisualManager::AFX_BUTTON_STATE)
    (void*)&vm71e0,   // 46 +0x170 inline RVA 0x71e0 BOOL CMFCVisualManager::IsOwnerDrawMenuCheck()
    (void*)&impl__GetToolbarButtonTextColor_CMFCVisualManagerOfficeXP__MEAAKPEAVCMFCToolBarButton__W4AFX_BUTTON_STATE_CMFCVisualManager___Z,   // 47 +0x178 0x1b1f50
    (void*)&vm190610,   // 48 +0x180 inline RVA 0x190610 COLORREF CMFCVisualManagerOffice2003::GetToolbarDisabledColor() const
    (void*)&impl__IsToolbarRoundShape_CMFCVisualManagerOffice2003__UEAAHPEAVCMFCToolBar___Z,   // 49 +0x188 0x190cd0
    (void*)&vme190,   // 50 +0x190 inline RVA 0xe190 COLORREF CMFCVisualManagerOfficeXP::GetToolbarHighlightColor()
    (void*)&impl__GetToolbarDisabledTextColor_CMFCVisualManager__UEAAKXZ,   // 51 +0x198 0x184d30
    (void*)&vm71e0,   // 52 +0x1a0 inline RVA 0x71e0 int CMFCVisualManager::GetDockingPaneCaptionExtraHeight() const
    (void*)&impl__GetCaptionBarTextColor_CMFCVisualManager__UEAAKPEAVCMFCCaptionBar___Z,   // 53 +0x1a8 0x1885a0
    (void*)&impl__OnDrawCaptionBarInfoArea_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCCaptionBar__VCRect___Z,   // 54 +0x1b0 0x1b4b60
    (void*)&impl__OnDrawCaptionBarBorder_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__PEAVCMFCCaptionBar__VCRect__KH_Z,   // 55 +0x1b8 0x1938a0
    (void*)&impl__OnFillCaptionBarButton_CMFCVisualManagerOfficeXP__MEAAKPEAVCDC__PEAVCMFCCaptionBar__VCRect__HHHHH_Z,   // 56 +0x1c0 0x1b48f0
    (void*)&impl__OnDrawCaptionBarButtonBorder_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCCaptionBar__VCRect__HHHHH_Z,   // 57 +0x1c8 0x1b4a40
    (void*)&impl__OnFillOutlookPageButton_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__AEBVCRect__HHAEAK_Z,   // 58 +0x1d0 0x191c50
    (void*)&impl__OnDrawOutlookPageButtonBorder_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__AEAVCRect__HH_Z,   // 59 +0x1d8 0x191dc0
    (void*)&impl__OnDrawOutlookBarSplitter_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect___Z,   // 60 +0x1e0 0x196a20
    (void*)&impl__OnFillOutlookBarCaption_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect__AEAK_Z,   // 61 +0x1e8 0x196bb0
    (void*)&impl__OnEraseTabsArea_CMFCVisualManagerVS2008__UEAAXPEAVCDC__VCRect__PEBVCMFCBaseTabCtrl___Z,   // 62 +0x1f0 0x1b72e0
    (void*)&impl__OnDrawTab_CMFCVisualManagerVS2008__UEAAXPEAVCDC__VCRect__HHPEBVCMFCBaseTabCtrl___Z,   // 63 +0x1f8 0x1b7810
    (void*)&impl__OnFillTab_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect__PEAVCBrush__HHPEBVCMFCBaseTabCtrl___Z,   // 64 +0x200 0x194850
    (void*)&impl__OnDrawTabContent_CMFCVisualManager__UEAAXPEAVCDC__VCRect__HHPEBVCMFCBaseTabCtrl__K_Z,   // 65 +0x208 0x186c80
    (void*)&impl__OnDrawTabCloseButton_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__VCRect__PEBVCMFCBaseTabCtrl__HHH_Z,   // 66 +0x210 0x1b16e0
    (void*)&impl__OnEraseTabsButton_CMFCVisualManagerVS2008__UEAAXPEAVCDC__VCRect__PEAVCMFCButton__PEAVCMFCBaseTabCtrl___Z,   // 67 +0x218 0x1b74a0
    (void*)&impl__OnDrawTabsButtonBorder_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__AEAVCRect__PEAVCMFCButton__IPEAVCMFCBaseTabCtrl___Z,   // 68 +0x220 0x194f10
    (void*)&impl__GetTabFrameColors_CMFCVisualManagerVS2008__UEAAXPEBVCMFCBaseTabCtrl__AEAK11111AEAPEAVCBrush__2_Z,   // 69 +0x228 0x1b8620
    (void*)&impl__OnEraseTabsFrame_CMFCVisualManagerVS2008__UEAAHPEAVCDC__VCRect__PEBVCMFCBaseTabCtrl___Z,   // 70 +0x230 0x1b76f0
    (void*)&vm3a60,   // 71 +0x238 inline RVA 0x3a60 BOOL CMFCVisualManagerOffice2003::IsHighlightOneNoteTabs() const
    (void*)&vm3a60,   // 72 +0x240 inline RVA 0x3a60 BOOL CMFCVisualManagerVS2008::AlwaysHighlight3DTabs() const
    (void*)&vm88a0,   // 73 +0x248 inline RVA 0x88a0 COLORREF CMFCVisualManager::GetTabTextColor(const CMFCBaseTabCtrl *, int, BOOL)
    (void*)&vm71e0,   // 74 +0x250 inline RVA 0x71e0 int CMFCVisualManager::GetTabHorzMargin(const CMFCBaseTabCtrl *)
    (void*)&impl__OnDrawTabResizeBar_CMFCVisualManagerVS2008__UEAAXPEAVCDC__PEAVCMFCBaseTabCtrl__HVCRect__PEAVCBrush__PEAVCPen___Z,   // 75 +0x258 0x1b8720
    (void*)&vm27d0,   // 76 +0x260 inline RVA 0x27d0 void CMFCVisualManager::AdjustTabTextRect(CRect &)
    (void*)&vm1b6a30,   // 77 +0x268 inline RVA 0x1b6a30 int CMFCVisualManagerVS2008::GetMDITabsBordersSize()
    (void*)&impl__GetDockingTabsBordersSize_CMFCVisualManagerVS2005__UEAAHXZ,   // 78 +0x270 0x1b6840
    (void*)&vm71e0,   // 79 +0x278 inline RVA 0x71e0 BOOL CMFCVisualManagerOffice2003::IsDockingTabHasBorder()
    (void*)&impl__OnFillCommandsListBackground_CMFCVisualManagerVS2008__UEAAKPEAVCDC__VCRect__H_Z,   // 80 +0x280 0x1b82e0
    (void*)&impl__OnDrawMenuArrowOnCustomizeList_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__VCRect__H_Z,   // 81 +0x288 0x1b08c0
    (void*)&vm88e0,   // 82 +0x290 inline RVA 0x88e0 CSize CMFCVisualManager::GetButtonExtraBorder() const
    (void*)&vm88e0,   // 83 +0x298 inline RVA 0x88e0 CSize CMFCVisualManager::GetCaptionButtonExtraBorder() const
    (void*)&impl__OnFillMiniFrameCaption_CMFCVisualManagerVS2005__UEAAKPEAVCDC__VCRect__PEAVCPaneFrameWnd__H_Z,   // 84 +0x2a0 0x1b68d0
    (void*)&impl__OnDrawMiniFrameBorder_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCPaneFrameWnd__VCRect__2_Z,   // 85 +0x2a8 0x1b1b20
    (void*)&impl__OnDrawFloatingToolbarBorder_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCBaseToolBar__VCRect__2_Z,   // 86 +0x2b0 0x1b1d60
    (void*)&impl__OnFillHeaderCtrlBackground_CMFCVisualManagerOffice2003__UEAAXPEAVCMFCHeaderCtrl__PEAVCDC__VCRect___Z,   // 87 +0x2b8 0x196600
    (void*)&impl__OnDrawHeaderCtrlBorder_CMFCVisualManagerOffice2003__UEAAXPEAVCMFCHeaderCtrl__PEAVCDC__AEAVCRect__HH_Z,   // 88 +0x2c0 0x197450
    (void*)&impl__OnDrawHeaderCtrlSortArrow_CMFCVisualManager__UEAAXPEAVCMFCHeaderCtrl__PEAVCDC__AEAVCRect__H_Z,   // 89 +0x2c8 0x188e40
    (void*)&impl__OnDrawPropertySheetListItem_CMFCVisualManagerOfficeXP__MEAAKPEAVCDC__PEAVCMFCPropertySheet__VCRect__HH_Z,   // 90 +0x2d0 0x1b4760
    (void*)&impl__OnFillTasksPaneBackground_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect___Z,   // 91 +0x2d8 0x1956f0
    (void*)&impl__OnDrawTasksGroupCaption_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__PEAVCMFCTasksPaneTaskGroup__HHH_Z,   // 92 +0x2e0 0x1957e0
    (void*)&impl__OnDrawTasksGroupIcon_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCTasksPaneTaskGroup__HHHH_Z,   // 93 +0x2e8 0x189520
    (void*)&impl__OnFillTasksGroupInterior_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect__H_Z,   // 94 +0x2f0 0x195da0
    (void*)&impl__OnDrawTasksGroupAreaBorder_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect__HH_Z,   // 95 +0x2f8 0x195ea0
    (void*)&impl__OnDrawTask_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__PEAVCMFCTasksPaneTask__PEAVCImageList__HH_Z,   // 96 +0x300 0x195f40
    (void*)&impl__OnDrawScrollButtons_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__AEBVCRect__HHH_Z,   // 97 +0x308 0x196090
    (void*)&impl__OnDrawToolBoxFrame_CMFCVisualManagerVS2005__UEAAXPEAVCDC__AEBVCRect___Z,   // 98 +0x310 0x1b6990
    (void*)&impl__OnDrawPaneDivider_CMFCVisualManager__UEAAXPEAVCDC__PEAVCPaneDivider__VCRect__H_Z,   // 99 +0x318 0x189cd0
    (void*)&impl__OnDrawExpandingBox_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect__HK_Z,   // 100 +0x320 0x1970f0
    (void*)&impl__GetPropertyGridGroupColor_CMFCVisualManagerVS2005__UEAAKPEAVCMFCPropertyGridCtrl___Z,   // 101 +0x328 0x1b6860
    (void*)&impl__GetPropertyGridGroupTextColor_CMFCVisualManagerOffice2003__UEAAKPEAVCMFCPropertyGridCtrl___Z,   // 102 +0x330 0x197a00
    (void*)&impl__OnDrawSplitterBorder_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCSplitterWndEx__VCRect___Z,   // 103 +0x338 0x1b2ea0
    (void*)&impl__OnDrawSplitterBox_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCSplitterWndEx__AEAVCRect___Z,   // 104 +0x340 0x1b2f90
    (void*)&impl__OnFillSplitterBackground_CMFCVisualManager__UEAAXPEAVCDC__PEAVCSplitterWndEx__VCRect___Z,   // 105 +0x348 0x189fe0
    (void*)&impl__OnDrawCheckBox_CMFCVisualManager__UEAAXPEAVCDC__VCRect__HHH_Z,   // 106 +0x350 0x18a030
    (void*)&impl__OnDrawCheckBoxEx_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect__HHHH_Z,   // 107 +0x358 0x197950
    (void*)&impl__OnDrawControlBorder_CMFCVisualManagerOffice2003__UEAAXPEAVCWnd___Z,   // 108 +0x360 0x196fa0
    (void*)&vm1b4c10,   // 109 +0x368 inline RVA 0x1b4c10 BOOL CMFCVisualManagerVS2005::HasOverlappedAutoHideButtons() const
    (void*)&impl__OnFillAutoHideButtonBackground_CMFCVisualManagerVS2005__UEAAXPEAVCDC__VCRect__PEAVCMFCAutoHideButton___Z,   // 110 +0x370 0x1b6160
    (void*)&impl__OnDrawAutoHideButtonBorder_CMFCVisualManagerVS2008__UEAAXPEAVCDC__VCRect__1PEAVCMFCAutoHideButton___Z,   // 111 +0x378 0x1b7c70
    (void*)&impl__GetAutoHideButtonTextColor_CMFCVisualManagerOfficeXP__MEAAKPEAVCMFCAutoHideButton___Z,   // 112 +0x380 0x1b31d0
    (void*)&impl__OnDrawBrowseButton_CMFCVisualManagerOffice2003__UEAAHPEAVCDC__VCRect__PEAVCMFCEditBrowseCtrl__W4AFX_BUTTON_STATE_CMFCVisualManager__AEAK_Z,   // 113 +0x388 0x196cc0
    (void*)&impl__OnDrawSpinButtons_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__VCRect__HHPEAVCMFCSpinButtonCtrl___Z,   // 114 +0x390 0x1b2aa0
    (void*)&vm190620,   // 115 +0x398 inline RVA 0x190620 BOOL CMFCVisualManagerOffice2003::DrawPushButtonWinXP(CDC *, CRect, CMFCButton *, UINT)
    (void*)&vm190650,   // 116 +0x3a0 inline RVA 0x190650 BOOL CMFCVisualManagerOffice2003::DrawComboDropButtonWinXP(CDC *, CRect, BOOL, BOOL, BOOL)
    (void*)&vm190690,   // 117 +0x3a8 inline RVA 0x190690 BOOL CMFCVisualManagerOffice2003::DrawComboBorderWinXP(CDC *, CRect, BOOL, BOOL, BOOL)
    (void*)&impl__GetSmartDockingBaseGuideColors_CMFCVisualManagerOffice2003__UEAAXAEAK0_Z,   // 118 +0x3b0 0x197160
    (void*)&impl__GetSmartDockingHighlightToneColor_CMFCVisualManagerOffice2003__UEAAKXZ,   // 119 +0x3b8 0x197230
    (void*)&impl__GetSmartDockingTheme_CMFCVisualManagerVS2008__UEAA_AW4AFX_SMARTDOCK_THEME__XZ,   // 120 +0x3c0 0x1ad0d0
    (void*)&impl__OnFillPopupWindowBackground_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect___Z,   // 121 +0x3c8 0x1974b0
    (void*)&impl__OnDrawPopupWindowBorder_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect___Z,   // 122 +0x3d0 0x1975a0
    (void*)&impl__OnDrawPopupWindowCaption_CMFCVisualManagerOffice2003__UEAAKPEAVCDC__VCRect__PEAVCMFCDesktopAlertWnd___Z,   // 123 +0x3d8 0x1975d0
    (void*)&impl__OnErasePopupWindowButton_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect__PEAVCMFCDesktopAlertWndButton___Z,   // 124 +0x3e0 0x197750
    (void*)&impl__OnDrawPopupWindowButtonBorder_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect__PEAVCMFCDesktopAlertWndButton___Z,   // 125 +0x3e8 0x197900
    (void*)&vm71e0,   // 126 +0x3f0 inline RVA 0x71e0 BOOL CMFCVisualManager::IsDefaultWinXPPopupButton(CMFCDesktopAlertWndButton *) const
    (void*)&vm71e0,   // 127 +0x3f8 inline RVA 0x71e0 BOOL CMFCVisualManager::IsOwnerDrawCaption()
    (void*)&impl__OnSetWindowRegion_CMFCVisualManager__UEAAHPEAVCWnd__VCSize___Z,   // 128 +0x400 0x18ede0
    (void*)&impl__OnActivateApp_CMFCVisualManager__UEAAXPEAVCWnd__H_Z,   // 129 +0x408 0x27d0
    (void*)&impl__OnNcPaint_CMFCVisualManager__UEAAHPEAVCWnd__AEBVCObList__VCRect___Z,   // 130 +0x410 0x71e0
    (void*)&impl__OnNcActivate_CMFCVisualManager__UEAAHPEAVCWnd__H_Z,   // 131 +0x418 0x71e0
    (void*)&impl__GetNcBtnSize_CMFCVisualManager__UEBA_AVCSize__H_Z,   // 132 +0x420 0x88e0
    (void*)&impl__OnDrawRibbonTabsFrame_CMFCVisualManager__UEAAKPEAVCDC__PEAVCMFCRibbonBar__VCRect___Z,   // 133 +0x428 0x18c0b0
    (void*)&impl__OnDrawRibbonApplicationButton_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonButton___Z,   // 134 +0x430 0x18bf20
    (void*)&impl__OnDrawRibbonCategory_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonCategory__VCRect___Z,   // 135 +0x438 0x18c170
    (void*)&impl__OnDrawRibbonCategoryTab_CMFCVisualManagerOffice2003__UEAAKPEAVCDC__PEAVCMFCRibbonTab__H_Z,   // 136 +0x440 0x197a10
    (void*)&impl__OnDrawRibbonCategoryScroll_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCRibbonCategoryScroll___Z,   // 137 +0x448 0x1b3ed0
    (void*)&impl__OnDrawRibbonPanel_CMFCVisualManager__UEAAKPEAVCDC__PEAVCMFCRibbonPanel__VCRect__2_Z,   // 138 +0x450 0x18c960
    (void*)&impl__OnDrawRibbonPanelCaption_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonPanel__VCRect___Z,   // 139 +0x458 0x18cb30
    (void*)&impl__OnDrawRibbonLaunchButton_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonLaunchButton__PEAVCMFCRibbonPanel___Z,   // 140 +0x460 0x18cce0
    (void*)&impl__OnDrawRibbonDefaultPaneButton_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonButton___Z,   // 141 +0x468 0x18cdd0
    (void*)&impl__OnDrawRibbonDefaultPaneButtonContext_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonButton___Z,   // 142 +0x470 0x18ce50
    (void*)&impl__OnDrawRibbonDefaultPaneButtonIndicator_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonButton__VCRect__HH_Z,   // 143 +0x478 0x18cf30
    (void*)&impl__OnFillRibbonButton_CMFCVisualManagerOfficeXP__MEAAKPEAVCDC__PEAVCMFCRibbonButton___Z,   // 144 +0x480 0x1b35f0
    (void*)&impl__OnFillRibbonEdit_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonRichEditCtrl__VCRect__HHHAEAK33_Z,   // 145 +0x488 0x18d3e0
    (void*)&impl__OnDrawRibbonButtonBorder_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCRibbonButton___Z,   // 146 +0x490 0x1b3bd0
    (void*)&impl__OnDrawRibbonMenuCheckFrame_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCRibbonButton__VCRect___Z,   // 147 +0x498 0x1b4050
    (void*)&impl__OnFillRibbonMainPanelButton_CMFCVisualManager__UEAAKPEAVCDC__PEAVCMFCRibbonButton___Z,   // 148 +0x4a0 0x18d3a0
    (void*)&impl__OnDrawRibbonMainPanelButtonBorder_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonButton___Z,   // 149 +0x4a8 0x18d3c0
    (void*)&impl__OnDrawRibbonCaption_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonBar__VCRect__2_Z,   // 150 +0x4b0 0x18b8f0
    (void*)&vm71e0,   // 151 +0x4b8 inline RVA 0x71e0 int CMFCVisualManager::GetRibbonQuickAccessToolBarChevronOffset()
    (void*)&vm71e0,   // 152 +0x4c0 inline RVA 0x71e0 int CMFCVisualManager::GetRibbonQuickAccessToolBarRightMargin()
    (void*)&vm183f90,   // 153 +0x4c8 inline RVA 0x183f90 COLORREF CMFCVisualManager::GetRibbonQuickAccessToolBarTextColor(BOOL)
    (void*)&impl__OnDrawRibbonCaptionButton_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonCaptionButton___Z,   // 154 +0x4d0 0x18bc50
    (void*)&impl__OnDrawRibbonButtonsGroup_CMFCVisualManagerOffice2003__UEAAKPEAVCDC__PEAVCMFCRibbonButtonsGroup__VCRect___Z,   // 155 +0x4d8 0x197fc0
    (void*)&impl__OnDrawDefaultRibbonImage_CMFCVisualManager__UEAAXPEAVCDC__VCRect__HHH_Z,   // 156 +0x4e0 0x18bd30
    (void*)&impl__OnDrawRibbonMainPanelFrame_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonMainPanel__VCRect___Z,   // 157 +0x4e8 0x18d990
    (void*)&impl__OnFillRibbonMenuFrame_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCRibbonMainPanel__VCRect___Z,   // 158 +0x4f0 0x1b40b0
    (void*)&impl__OnDrawRibbonRecentFilesFrame_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCRibbonMainPanel__VCRect___Z,   // 159 +0x4f8 0x1b40e0
    (void*)&impl__OnDrawRibbonLabel_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonLabel__VCRect___Z,   // 160 +0x500 0x27d0
    (void*)&impl__OnDrawRibbonGalleryButton_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonGalleryIcon___Z,   // 161 +0x508 0x18db80
    (void*)&impl__OnDrawRibbonGalleryBorder_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonGallery__VCRect___Z,   // 162 +0x510 0x18dbe0
    (void*)&impl__RibbonCategoryColorToRGB_CMFCVisualManager__UEAAKW4AFX_RibbonCategoryColor___Z,   // 163 +0x518 0x18dc60
    (void*)&impl__OnDrawRibbonCategoryCaption_CMFCVisualManagerOffice2003__UEAAKPEAVCDC__PEAVCMFCRibbonContextCaption___Z,   // 164 +0x520 0x198100
    (void*)&impl__OnDrawRibbonStatusBarPane_CMFCVisualManagerOffice2003__UEAAKPEAVCDC__PEAVCMFCRibbonStatusBar__PEAVCMFCRibbonStatusBarPane___Z,   // 165 +0x528 0x1986e0
    (void*)&impl__GetRibbonSliderColors_CMFCVisualManagerOfficeXP__MEAAXPEAVCMFCRibbonSlider__HHHAEAK1_Z,   // 166 +0x530 0x1b4360
    (void*)&impl__OnDrawRibbonSliderZoomButton_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__PEAVCMFCRibbonSlider__VCRect__HHHH_Z,   // 167 +0x538 0x198250
    (void*)&impl__OnDrawRibbonSliderChannel_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__PEAVCMFCRibbonSlider__VCRect___Z,   // 168 +0x540 0x1984e0
    (void*)&impl__OnDrawRibbonSliderThumb_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__PEAVCMFCRibbonSlider__VCRect__HHH_Z,   // 169 +0x548 0x1985d0
    (void*)&impl__OnDrawRibbonProgressBar_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__PEAVCMFCRibbonProgressBar__VCRect__2H_Z,   // 170 +0x550 0x198860
    (void*)&impl__OnFillRibbonQuickAccessToolBarPopup_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonPanelMenuBar__VCRect___Z,   // 171 +0x558 0x18e670
    (void*)&vm183fb0,   // 172 +0x560 inline RVA 0x183fb0 int CMFCVisualManager::GetRibbonPopupBorderSize(const CMFCRibbonPanelMenu *) const
    (void*)&impl__OnDrawRibbonQuickAccessToolBarSeparator_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__PEAVCMFCRibbonSeparator__VCRect___Z,   // 173 +0x568 0x198930
    (void*)&vm71e0,   // 174 +0x570 inline RVA 0x71e0 BOOL CMFCVisualManager::IsLayeredRibbonKeyTip() const
    (void*)&impl__OnDrawRibbonKeyTip_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonBaseElement__VCRect__V__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z,   // 175 +0x578 0x18e790
    (void*)&impl__OnDrawRibbonCheckBoxOnList_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonCheckBox__VCRect__HH_Z,   // 176 +0x580 0x18e990
    (void*)&impl__GetRibbonHyperlinkTextColor_CMFCVisualManager__UEAAKPEAVCMFCRibbonLinkCtrl___Z,   // 177 +0x588 0x18ea20
    (void*)&impl__GetRibbonStatusBarTextColor_CMFCVisualManager__UEAAKPEAVCMFCRibbonStatusBar___Z,   // 178 +0x590 0x18ae00
    (void*)&impl__GetRibbonEditBackgroundColor_CMFCVisualManager__UEAAKPEAVCMFCRibbonRichEditCtrl__HHH_Z,   // 179 +0x598 0x18ead0
    (void*)&impl__OnDrawRibbonColorPaletteBox_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCRibbonColorButton__PEAVCMFCRibbonGalleryIcon__KVCRect__HHHHH_Z,   // 180 +0x5a0 0x1b4510
    (void*)&impl__DrawTextOnGlass_CMFCVisualManager__UEAAHPEAVCDC__V__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__VCRect__KHK_Z,   // 181 +0x5a8 0x18f1d0
    (void*)&impl__OnEraseMDIClientArea_CMFCVisualManager__UEAAHPEAVCDC__VCRect___Z,   // 182 +0x5b0 0x71e0
    (void*)&impl__GetToolTipInfo_CMFCVisualManagerOffice2003__UEAAHAEAVCMFCToolTipInfo__I_Z,   // 183 +0x5b8 0x198a90
    (void*)&impl__OnFillToolTip_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCToolTipCtrl__VCRect__AEAK3_Z,   // 184 +0x5c0 0x18f100
    (void*)&vm5da20,   // 185 +0x5c8 inline RVA 0x5da20 int CMFCVisualManagerOfficeXP::GetMenuImageMargin() const
    (void*)&vm71e0,   // 186 +0x5d0 inline RVA 0x71e0 int CMFCVisualManagerOfficeXP::GetPopupMenuGap() const
    (void*)&vm1b6a10,   // 187 +0x5d8 inline RVA 0x1b6a10 CRect CMFCVisualManagerVS2008::GetMenuImageFrameOffset() const
    (void*)&vm3a60,   // 188 +0x5e0 inline RVA 0x3a60 int CMFCVisualManagerOffice2003::GetToolBarCustomizeButtonMargin() const
    (void*)&vm71e0,   // 189 +0x5e8 inline RVA 0x71e0 BOOL CMFCVisualManagerOffice2003::IsOffsetPressedButton() const
    (void*)&vm183fe0,   // 190 +0x5f0 inline RVA 0x183fe0 BOOL CMFCVisualManager::IsOfficeXPStyleMenus() const
    (void*)&vm183fb0,   // 191 +0x5f8 inline RVA 0x183fb0 int CMFCVisualManager::GetPopupMenuBorderSize() const
    (void*)&impl__GetShowAllMenuItemsHeight_CMFCVisualManagerOffice2003__UEAAHPEAVCDC__AEBVCSize___Z,   // 192 +0x600 0x193880
    (void*)&impl__OnDrawShowAllMenuItems_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect__W4AFX_BUTTON_STATE_CMFCVisualManager___Z,   // 193 +0x608 0x193720
    (void*)&impl__OnHighlightQuickCustomizeMenuButton_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__PEAVCMFCToolBarMenuButton__VCRect___Z,   // 194 +0x610 0x197390
    (void*)&impl__OnDrawCaptionButtonIcon_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCCaptionButton__W4IMAGES_IDS_CMenuImages__HHVCPoint___Z,   // 195 +0x618 0x1b0670
    (void*)&impl__CreateGripperBrush_CMFCVisualManagerOfficeXP__MEAAXXZ,   // 196 +0x620 0x1b0f90
    (void*)&impl__ExtendMenuButton_CMFCVisualManagerOfficeXP__MEAAXPEAVCMFCToolBarMenuButton__AEAVCRect___Z,   // 197 +0x628 0x1b10d0
    (void*)&impl__GetWindowColor_CMFCVisualManagerOffice2003__MEBAKXZ,   // 198 +0x630 0x196e50
    (void*)&impl__OnFillHighlightedArea_CMFCVisualManagerVS2005__UEAAXPEAVCDC__VCRect__PEAVCBrush__PEAVCMFCToolBarButton___Z,   // 199 +0x638 0x1b6740
    (void*)&impl__GetBaseThemeColor_CMFCVisualManagerOffice2003__UEAAKXZ,   // 200 +0x640 0x197340
    (void*)&impl__DrawCustomizeButton_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__VCRect__HW4AFX_BUTTON_STATE_CMFCVisualManager__HH_Z,   // 201 +0x648 0x190910
    (void*)&vm1906d0,   // 202 +0x650 inline RVA 0x1906d0 COLORREF CMFCVisualManagerOffice2003::GetHighlightMenuItemColor() const
    (void*)&impl__ModifyGlobalColors_CMFCVisualManagerOffice2003__MEAAXXZ,   // 203 +0x658 0x194f50
    (void*)&vm71e0,   // 204 +0x660 inline RVA 0x71e0 BOOL CMFCVisualManagerVS2008::IsMDITabsTopEdge()
};

// Retail vftable of CMFCVisualManagerWindows: mfc140u RVA 0x31e908, 200 slots.
extern "C" void impl__CreateGripperBrush_CMFCVisualManagerOfficeXP__MEAAXXZ();
extern "C" void impl__DrawCheckBox_CMFCBaseVisualManager__UEAAHPEAVCDC__VCRect__HHHH_Z();
extern "C" void impl__DrawComboBorder_CMFCBaseVisualManager__UEAAHPEAVCDC__VCRect__HHH_Z();
extern "C" void impl__DrawComboDropButton_CMFCBaseVisualManager__UEAAHPEAVCDC__VCRect__HHH_Z();
extern "C" void impl__DrawPushButton_CMFCBaseVisualManager__UEAAHPEAVCDC__VCRect__PEAVCMFCButton__I_Z();
extern "C" void impl__DrawRadioButton_CMFCBaseVisualManager__UEAAHPEAVCDC__VCRect__HHHH_Z();
extern "C" void impl__DrawStatusBarProgress_CMFCBaseVisualManager__UEAAHPEAVCDC__PEAVCMFCStatusBar__VCRect__HHKKKH_Z();
extern "C" void impl__DrawTextOnGlass_CMFCVisualManager__UEAAHPEAVCDC__V__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__VCRect__KHK_Z();
extern "C" void impl__ExtendMenuButton_CMFCVisualManagerOfficeXP__MEAAXPEAVCMFCToolBarMenuButton__AEAVCRect___Z();
extern "C" void impl__FillReBarPane_CMFCBaseVisualManager__UEAAXPEAVCDC__PEAVCBasePane__VCRect___Z();
extern "C" void impl__GetAutoHideButtonTextColor_CMFCVisualManagerOfficeXP__MEAAKPEAVCMFCAutoHideButton___Z();
extern "C" void impl__GetButtonExtraBorder_CMFCVisualManagerWindows__UEBA_AVCSize__XZ();
extern "C" void impl__GetCaptionBarTextColor_CMFCVisualManager__UEAAKPEAVCMFCCaptionBar___Z();
extern "C" void impl__GetCaptionButtonExtraBorder_CMFCVisualManagerWindows__UEBA_AVCSize__XZ();
extern "C" void impl__GetHighlightedMenuItemTextColor_CMFCVisualManagerWindows__UEAAKPEAVCMFCToolBarMenuButton___Z();
extern "C" void impl__GetMenuItemTextColor_CMFCVisualManager__UEAAKPEAVCMFCToolBarMenuButton__HH_Z();
extern "C" void impl__GetNcBtnSize_CMFCVisualManager__UEBA_AVCSize__H_Z();
extern "C" void impl__GetPropertyGridGroupColor_CMFCVisualManagerOfficeXP__MEAAKPEAVCMFCPropertyGridCtrl___Z();
extern "C" void impl__GetPropertyGridGroupTextColor_CMFCVisualManagerOfficeXP__MEAAKPEAVCMFCPropertyGridCtrl___Z();
extern "C" void impl__GetRibbonEditBackgroundColor_CMFCVisualManager__UEAAKPEAVCMFCRibbonRichEditCtrl__HHH_Z();
extern "C" void impl__GetRibbonHyperlinkTextColor_CMFCVisualManager__UEAAKPEAVCMFCRibbonLinkCtrl___Z();
extern "C" void impl__GetRibbonSliderColors_CMFCVisualManagerOfficeXP__MEAAXPEAVCMFCRibbonSlider__HHHAEAK1_Z();
extern "C" void impl__GetRibbonStatusBarTextColor_CMFCVisualManager__UEAAKPEAVCMFCRibbonStatusBar___Z();
extern "C" void impl__GetRuntimeClass_CMFCVisualManagerWindows__UEBAPEAUCRuntimeClass__XZ();
extern "C" void impl__GetShowAllMenuItemsHeight_CMFCVisualManager__UEAAHPEAVCDC__AEBVCSize___Z();
extern "C" void impl__GetSmartDockingBaseGuideColors_CMFCVisualManagerOfficeXP__MEAAXAEAK0_Z();
extern "C" void impl__GetSmartDockingHighlightToneColor_CMFCVisualManager__UEAAKXZ();
extern "C" void impl__GetStandardWindowsTheme_CMFCBaseVisualManager__UEAA_AW4WinXpTheme_1_XZ();
extern "C" void impl__GetStatusBarPaneTextColor_CMFCVisualManager__UEAAKPEAVCMFCStatusBar__PEAVCMFCStatusBarPaneInfo___Z();
extern "C" void impl__GetTabFrameColors_CMFCVisualManager__UEAAXPEBVCMFCBaseTabCtrl__AEAK11111AEAPEAVCBrush__2_Z();
extern "C" void impl__GetToolTipInfo_CMFCVisualManager__UEAAHAEAVCMFCToolTipInfo__I_Z();
extern "C" void impl__GetToolbarButtonTextColor_CMFCVisualManagerWindows__UEAAKPEAVCMFCToolBarButton__W4AFX_BUTTON_STATE_CMFCVisualManager___Z();
extern "C" void impl__GetToolbarDisabledTextColor_CMFCVisualManager__UEAAKXZ();
extern "C" void impl__GetWindowColor_CMFCVisualManagerOfficeXP__MEBAKXZ();
extern "C" void impl__IsDefaultWinXPPopupButton_CMFCVisualManagerWindows__UEBAHPEAVCMFCDesktopAlertWndButton___Z();
extern "C" void impl__OnActivateApp_CMFCVisualManager__UEAAXPEAVCWnd__H_Z();
extern "C" void impl__OnDrawAutoHideButtonBorder_CMFCVisualManager__UEAAXPEAVCDC__VCRect__1PEAVCMFCAutoHideButton___Z();
extern "C" void impl__OnDrawBarGripper_CMFCVisualManagerWindows__UEAAXPEAVCDC__VCRect__HPEAVCBasePane___Z();
extern "C" void impl__OnDrawBrowseButton_CMFCVisualManagerWindows__UEAAHPEAVCDC__VCRect__PEAVCMFCEditBrowseCtrl__W4AFX_BUTTON_STATE_CMFCVisualManager__AEAK_Z();
extern "C" void impl__OnDrawButtonBorder_CMFCVisualManagerWindows__UEAAXPEAVCDC__PEAVCMFCToolBarButton__VCRect__W4AFX_BUTTON_STATE_CMFCVisualManager___Z();
extern "C" void impl__OnDrawButtonSeparator_CMFCVisualManagerWindows__UEAAXPEAVCDC__PEAVCMFCToolBarButton__VCRect__W4AFX_BUTTON_STATE_CMFCVisualManager__H_Z();
extern "C" void impl__OnDrawCaptionBarBorder_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCCaptionBar__VCRect__KH_Z();
extern "C" void impl__OnDrawCaptionBarButtonBorder_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCCaptionBar__VCRect__HHHHH_Z();
extern "C" void impl__OnDrawCaptionBarInfoArea_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCCaptionBar__VCRect___Z();
extern "C" void impl__OnDrawCaptionButtonIcon_CMFCVisualManagerWindows__UEAAXPEAVCDC__PEAVCMFCCaptionButton__W4IMAGES_IDS_CMenuImages__HHVCPoint___Z();
extern "C" void impl__OnDrawCaptionButton_CMFCVisualManagerWindows__UEAAXPEAVCDC__PEAVCMFCCaptionButton__HHHHH_Z();
extern "C" void impl__OnDrawCheckBoxEx_CMFCVisualManagerWindows__UEAAXPEAVCDC__VCRect__HHHH_Z();
extern "C" void impl__OnDrawCheckBox_CMFCVisualManager__UEAAXPEAVCDC__VCRect__HHH_Z();
extern "C" void impl__OnDrawComboBorder_CMFCVisualManagerWindows__UEAAXPEAVCDC__VCRect__HHHPEAVCMFCToolBarComboBoxButton___Z();
extern "C" void impl__OnDrawComboDropButton_CMFCVisualManagerWindows__UEAAXPEAVCDC__VCRect__HHHPEAVCMFCToolBarComboBoxButton___Z();
extern "C" void impl__OnDrawControlBorder_CMFCVisualManagerWindows__UEAAXPEAVCWnd___Z();
extern "C" void impl__OnDrawDefaultRibbonImage_CMFCVisualManager__UEAAXPEAVCDC__VCRect__HHH_Z();
extern "C" void impl__OnDrawEditBorder_CMFCVisualManagerWindows__UEAAXPEAVCDC__VCRect__HHPEAVCMFCToolBarEditBoxButton___Z();
extern "C" void impl__OnDrawExpandingBox_CMFCVisualManagerWindows__UEAAXPEAVCDC__VCRect__HK_Z();
extern "C" void impl__OnDrawFloatingToolbarBorder_CMFCVisualManagerWindows__UEAAXPEAVCDC__PEAVCMFCBaseToolBar__VCRect__2_Z();
extern "C" void impl__OnDrawHeaderCtrlBorder_CMFCVisualManagerWindows__UEAAXPEAVCMFCHeaderCtrl__PEAVCDC__AEAVCRect__HH_Z();
extern "C" void impl__OnDrawHeaderCtrlSortArrow_CMFCVisualManagerWindows__UEAAXPEAVCMFCHeaderCtrl__PEAVCDC__AEAVCRect__H_Z();
extern "C" void impl__OnDrawMenuArrowOnCustomizeList_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__VCRect__H_Z();
extern "C" void impl__OnDrawMenuBorder_CMFCVisualManagerWindows__UEAAXPEAVCDC__PEAVCMFCPopupMenu__VCRect___Z();
extern "C" void impl__OnDrawMenuCheck_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCToolBarMenuButton__VCRect__HH_Z();
extern "C" void impl__OnDrawMenuItemButton_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCToolBarMenuButton__VCRect__HH_Z();
extern "C" void impl__OnDrawMenuLabel_CMFCVisualManagerOfficeXP__MEAAKPEAVCDC__VCRect___Z();
extern "C" void impl__OnDrawMenuResizeBar_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__VCRect__H_Z();
extern "C" void impl__OnDrawMenuScrollButton_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__VCRect__HHHH_Z();
extern "C" void impl__OnDrawMenuShadow_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__AEBVCRect__1HHHPEAVCBitmap__2H_Z();
extern "C" void impl__OnDrawMenuSystemButton_CMFCVisualManagerWindows__UEAAXPEAVCDC__VCRect__IIH_Z();
extern "C" void impl__OnDrawMiniFrameBorder_CMFCVisualManagerWindows__UEAAXPEAVCDC__PEAVCPaneFrameWnd__VCRect__2_Z();
extern "C" void impl__OnDrawOutlookBarSplitter_CMFCVisualManager__UEAAXPEAVCDC__VCRect___Z();
extern "C" void impl__OnDrawOutlookPageButtonBorder_CMFCVisualManagerWindows__UEAAXPEAVCDC__AEAVCRect__HH_Z();
extern "C" void impl__OnDrawPaneBorder_CMFCVisualManagerWindows__UEAAXPEAVCDC__PEAVCBasePane__AEAVCRect___Z();
extern "C" void impl__OnDrawPaneCaption_CMFCVisualManagerWindows__UEAAKPEAVCDC__PEAVCDockablePane__HVCRect__2_Z();
extern "C" void impl__OnDrawPaneDivider_CMFCVisualManager__UEAAXPEAVCDC__PEAVCPaneDivider__VCRect__H_Z();
extern "C" void impl__OnDrawPopupWindowBorder_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__VCRect___Z();
extern "C" void impl__OnDrawPopupWindowButtonBorder_CMFCVisualManagerWindows__UEAAXPEAVCDC__VCRect__PEAVCMFCDesktopAlertWndButton___Z();
extern "C" void impl__OnDrawPopupWindowCaption_CMFCVisualManagerOfficeXP__MEAAKPEAVCDC__VCRect__PEAVCMFCDesktopAlertWnd___Z();
extern "C" void impl__OnDrawPropertySheetListItem_CMFCVisualManagerOfficeXP__MEAAKPEAVCDC__PEAVCMFCPropertySheet__VCRect__HH_Z();
extern "C" void impl__OnDrawRibbonApplicationButton_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonButton___Z();
extern "C" void impl__OnDrawRibbonButtonBorder_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCRibbonButton___Z();
extern "C" void impl__OnDrawRibbonButtonsGroup_CMFCVisualManager__UEAAKPEAVCDC__PEAVCMFCRibbonButtonsGroup__VCRect___Z();
extern "C" void impl__OnDrawRibbonCaptionButton_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonCaptionButton___Z();
extern "C" void impl__OnDrawRibbonCaption_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonBar__VCRect__2_Z();
extern "C" void impl__OnDrawRibbonCategoryCaption_CMFCVisualManager__UEAAKPEAVCDC__PEAVCMFCRibbonContextCaption___Z();
extern "C" void impl__OnDrawRibbonCategoryScroll_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCRibbonCategoryScroll___Z();
extern "C" void impl__OnDrawRibbonCategoryTab_CMFCVisualManager__UEAAKPEAVCDC__PEAVCMFCRibbonTab__H_Z();
extern "C" void impl__OnDrawRibbonCategory_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonCategory__VCRect___Z();
extern "C" void impl__OnDrawRibbonCheckBoxOnList_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonCheckBox__VCRect__HH_Z();
extern "C" void impl__OnDrawRibbonColorPaletteBox_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCRibbonColorButton__PEAVCMFCRibbonGalleryIcon__KVCRect__HHHHH_Z();
extern "C" void impl__OnDrawRibbonDefaultPaneButtonContext_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonButton___Z();
extern "C" void impl__OnDrawRibbonDefaultPaneButtonIndicator_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonButton__VCRect__HH_Z();
extern "C" void impl__OnDrawRibbonDefaultPaneButton_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonButton___Z();
extern "C" void impl__OnDrawRibbonGalleryBorder_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonGallery__VCRect___Z();
extern "C" void impl__OnDrawRibbonGalleryButton_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonGalleryIcon___Z();
extern "C" void impl__OnDrawRibbonKeyTip_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonBaseElement__VCRect__V__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z();
extern "C" void impl__OnDrawRibbonLabel_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonLabel__VCRect___Z();
extern "C" void impl__OnDrawRibbonLaunchButton_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonLaunchButton__PEAVCMFCRibbonPanel___Z();
extern "C" void impl__OnDrawRibbonMainPanelButtonBorder_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonButton___Z();
extern "C" void impl__OnDrawRibbonMainPanelFrame_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonMainPanel__VCRect___Z();
extern "C" void impl__OnDrawRibbonMenuCheckFrame_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCRibbonButton__VCRect___Z();
extern "C" void impl__OnDrawRibbonPanelCaption_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonPanel__VCRect___Z();
extern "C" void impl__OnDrawRibbonPanel_CMFCVisualManager__UEAAKPEAVCDC__PEAVCMFCRibbonPanel__VCRect__2_Z();
extern "C" void impl__OnDrawRibbonProgressBar_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonProgressBar__VCRect__2H_Z();
extern "C" void impl__OnDrawRibbonQuickAccessToolBarSeparator_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCRibbonSeparator__VCRect___Z();
extern "C" void impl__OnDrawRibbonRecentFilesFrame_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCRibbonMainPanel__VCRect___Z();
extern "C" void impl__OnDrawRibbonSliderChannel_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonSlider__VCRect___Z();
extern "C" void impl__OnDrawRibbonSliderThumb_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonSlider__VCRect__HHH_Z();
extern "C" void impl__OnDrawRibbonSliderZoomButton_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonSlider__VCRect__HHHH_Z();
extern "C" void impl__OnDrawRibbonStatusBarPane_CMFCVisualManagerOfficeXP__MEAAKPEAVCDC__PEAVCMFCRibbonStatusBar__PEAVCMFCRibbonStatusBarPane___Z();
extern "C" void impl__OnDrawRibbonTabsFrame_CMFCVisualManager__UEAAKPEAVCDC__PEAVCMFCRibbonBar__VCRect___Z();
extern "C" void impl__OnDrawScrollButtons_CMFCVisualManagerWindows__UEAAXPEAVCDC__AEBVCRect__HHH_Z();
extern "C" void impl__OnDrawSeparator_CMFCVisualManagerWindows__UEAAXPEAVCDC__PEAVCBasePane__VCRect__H_Z();
extern "C" void impl__OnDrawShowAllMenuItems_CMFCVisualManager__UEAAXPEAVCDC__VCRect__W4AFX_BUTTON_STATE_1__Z();
extern "C" void impl__OnDrawSpinButtons_CMFCVisualManagerWindows__UEAAXPEAVCDC__VCRect__HHPEAVCMFCSpinButtonCtrl___Z();
extern "C" void impl__OnDrawSplitterBorder_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCSplitterWndEx__VCRect___Z();
extern "C" void impl__OnDrawSplitterBox_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCSplitterWndEx__AEAVCRect___Z();
extern "C" void impl__OnDrawStatusBarPaneBorder_CMFCVisualManagerWindows__UEAAXPEAVCDC__PEAVCMFCStatusBar__VCRect__II_Z();
extern "C" void impl__OnDrawStatusBarProgress_CMFCVisualManagerWindows__UEAAXPEAVCDC__PEAVCMFCStatusBar__VCRect__HHKKKH_Z();
extern "C" void impl__OnDrawStatusBarSizeBox_CMFCVisualManagerWindows__UEAAXPEAVCDC__PEAVCMFCStatusBar__VCRect___Z();
extern "C" void impl__OnDrawTabCloseButton_CMFCVisualManagerWindows__UEAAXPEAVCDC__VCRect__PEBVCMFCBaseTabCtrl__HHH_Z();
extern "C" void impl__OnDrawTabContent_CMFCVisualManager__UEAAXPEAVCDC__VCRect__HHPEBVCMFCBaseTabCtrl__K_Z();
extern "C" void impl__OnDrawTabResizeBar_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCBaseTabCtrl__HVCRect__PEAVCBrush__PEAVCPen___Z();
extern "C" void impl__OnDrawTab_CMFCVisualManagerWindows__UEAAXPEAVCDC__VCRect__HHPEBVCMFCBaseTabCtrl___Z();
extern "C" void impl__OnDrawTabsButtonBorder_CMFCVisualManagerWindows__UEAAXPEAVCDC__AEAVCRect__PEAVCMFCButton__IPEAVCMFCBaseTabCtrl___Z();
extern "C" void impl__OnDrawTask_CMFCVisualManagerWindows__UEAAXPEAVCDC__PEAVCMFCTasksPaneTask__PEAVCImageList__HH_Z();
extern "C" void impl__OnDrawTasksGroupAreaBorder_CMFCVisualManagerWindows__UEAAXPEAVCDC__VCRect__HH_Z();
extern "C" void impl__OnDrawTasksGroupCaption_CMFCVisualManagerWindows__UEAAXPEAVCDC__PEAVCMFCTasksPaneTaskGroup__HHH_Z();
extern "C" void impl__OnDrawTasksGroupIcon_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCTasksPaneTaskGroup__HHHH_Z();
extern "C" void impl__OnDrawTearOffCaption_CMFCVisualManagerWindows__UEAAXPEAVCDC__VCRect__H_Z();
extern "C" void impl__OnDrawToolBoxFrame_CMFCVisualManager__UEAAXPEAVCDC__AEBVCRect___Z();
extern "C" void impl__OnEraseMDIClientArea_CMFCVisualManager__UEAAHPEAVCDC__VCRect___Z();
extern "C" void impl__OnErasePopupWindowButton_CMFCVisualManagerWindows__UEAAXPEAVCDC__VCRect__PEAVCMFCDesktopAlertWndButton___Z();
extern "C" void impl__OnEraseTabsArea_CMFCVisualManagerWindows__UEAAXPEAVCDC__VCRect__PEBVCMFCBaseTabCtrl___Z();
extern "C" void impl__OnEraseTabsButton_CMFCVisualManagerWindows__UEAAXPEAVCDC__VCRect__PEAVCMFCButton__PEAVCMFCBaseTabCtrl___Z();
extern "C" void impl__OnEraseTabsFrame_CMFCVisualManagerWindows__UEAAHPEAVCDC__VCRect__PEBVCMFCBaseTabCtrl___Z();
extern "C" void impl__OnFillAutoHideButtonBackground_CMFCVisualManager__UEAAXPEAVCDC__VCRect__PEAVCMFCAutoHideButton___Z();
extern "C" void impl__OnFillBarBackground_CMFCVisualManagerWindows__UEAAXPEAVCDC__PEAVCBasePane__VCRect__2H_Z();
extern "C" void impl__OnFillButtonInterior_CMFCVisualManagerWindows__UEAAXPEAVCDC__PEAVCMFCToolBarButton__VCRect__W4AFX_BUTTON_STATE_CMFCVisualManager___Z();
extern "C" void impl__OnFillCaptionBarButton_CMFCVisualManagerOfficeXP__MEAAKPEAVCDC__PEAVCMFCCaptionBar__VCRect__HHHHH_Z();
extern "C" void impl__OnFillCommandsListBackground_CMFCVisualManagerWindows__UEAAKPEAVCDC__VCRect__H_Z();
extern "C" void impl__OnFillHeaderCtrlBackground_CMFCVisualManager__UEAAXPEAVCMFCHeaderCtrl__PEAVCDC__VCRect___Z();
extern "C" void impl__OnFillHighlightedArea_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__VCRect__PEAVCBrush__PEAVCMFCToolBarButton___Z();
extern "C" void impl__OnFillMenuImageRect_CMFCVisualManagerWindows__UEAAXPEAVCDC__PEAVCMFCToolBarButton__VCRect__W4AFX_BUTTON_STATE_CMFCVisualManager___Z();
extern "C" void impl__OnFillMiniFrameCaption_CMFCVisualManagerWindows__UEAAKPEAVCDC__VCRect__PEAVCPaneFrameWnd__H_Z();
extern "C" void impl__OnFillOutlookBarCaption_CMFCVisualManager__UEAAXPEAVCDC__VCRect__AEAK_Z();
extern "C" void impl__OnFillOutlookPageButton_CMFCVisualManagerWindows__UEAAXPEAVCDC__AEBVCRect__HHAEAK_Z();
extern "C" void impl__OnFillPopupWindowBackground_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__VCRect___Z();
extern "C" void impl__OnFillRibbonButton_CMFCVisualManagerOfficeXP__MEAAKPEAVCDC__PEAVCMFCRibbonButton___Z();
extern "C" void impl__OnFillRibbonEdit_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonRichEditCtrl__VCRect__HHHAEAK33_Z();
extern "C" void impl__OnFillRibbonMainPanelButton_CMFCVisualManager__UEAAKPEAVCDC__PEAVCMFCRibbonButton___Z();
extern "C" void impl__OnFillRibbonMenuFrame_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCRibbonMainPanel__VCRect___Z();
extern "C" void impl__OnFillRibbonQuickAccessToolBarPopup_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonPanelMenuBar__VCRect___Z();
extern "C" void impl__OnFillSplitterBackground_CMFCVisualManager__UEAAXPEAVCDC__PEAVCSplitterWndEx__VCRect___Z();
extern "C" void impl__OnFillTab_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__VCRect__PEAVCBrush__HHPEBVCMFCBaseTabCtrl___Z();
extern "C" void impl__OnFillTasksGroupInterior_CMFCVisualManagerWindows__UEAAXPEAVCDC__VCRect__H_Z();
extern "C" void impl__OnFillTasksPaneBackground_CMFCVisualManagerWindows__UEAAXPEAVCDC__VCRect___Z();
extern "C" void impl__OnFillToolTip_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCToolTipCtrl__VCRect__AEAK3_Z();
extern "C" void impl__OnHighlightMenuItem_CMFCVisualManagerWindows__UEAAXPEAVCDC__PEAVCMFCToolBarMenuButton__VCRect__AEAK_Z();
extern "C" void impl__OnHighlightQuickCustomizeMenuButton_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCToolBarMenuButton__VCRect___Z();
extern "C" void impl__OnHighlightRarelyUsedMenuItems_CMFCVisualManagerWindows__UEAAXPEAVCDC__VCRect___Z();
extern "C" void impl__OnNcActivate_CMFCVisualManager__UEAAHPEAVCWnd__H_Z();
extern "C" void impl__OnNcPaint_CMFCVisualManager__UEAAHPEAVCWnd__AEBVCObList__VCRect___Z();
extern "C" void impl__OnSetWindowRegion_CMFCVisualManager__UEAAHPEAVCWnd__VCSize___Z();
extern "C" void impl__OnUpdateSystemColors_CMFCVisualManagerWindows__UEAAXXZ();
extern "C" void impl__RibbonCategoryColorToRGB_CMFCVisualManager__UEAAKW4AFX_RibbonCategoryColor___Z();
extern "C" void MS_ABI impl___1CMFCVisualManagerWindows__UEAA_XZ(void*);
static void* MS_ABI CMFCVisualManagerWindows_DeletingDtor(void* p, unsigned int flags) { impl___1CMFCVisualManagerWindows__UEAA_XZ(p); if (flags & 1) ::operator delete(p); return p; }
extern void* const g_retailVft_CMFCVisualManagerWindows[200] = {
    (void*)&impl__GetRuntimeClass_CMFCVisualManagerWindows__UEBAPEAUCRuntimeClass__XZ,   // 0 +0x0 0x1b89d0
    (void*)&CMFCVisualManagerWindows_DeletingDtor,   // 1 +0x8 CMFCVisualManagerWindows::~CMFCVisualManagerWindows() [vector deleting]
    (void*)&vm27d0,   // 2 +0x10 inline RVA 0x27d0 void CObject::Serialize(CArchive &)
    (void*)&vm27d0,   // 3 +0x18 inline RVA 0x27d0 void CObject::AssertValid() const
    (void*)&vm27d0,   // 4 +0x20 inline RVA 0x27d0 void CObject::Dump(CDumpContext &) const
    (void*)&impl__DrawPushButton_CMFCBaseVisualManager__UEAAHPEAVCDC__VCRect__PEAVCMFCButton__I_Z,   // 5 +0x28 0x18fa40
    (void*)&impl__DrawStatusBarProgress_CMFCBaseVisualManager__UEAAHPEAVCDC__PEAVCMFCStatusBar__VCRect__HHKKKH_Z,   // 6 +0x30 0x18fb40
    (void*)&impl__DrawComboDropButton_CMFCBaseVisualManager__UEAAHPEAVCDC__VCRect__HHH_Z,   // 7 +0x38 0x18fd20
    (void*)&impl__DrawComboBorder_CMFCBaseVisualManager__UEAAHPEAVCDC__VCRect__HHH_Z,   // 8 +0x40 0x18fd90
    (void*)&impl__FillReBarPane_CMFCBaseVisualManager__UEAAXPEAVCDC__PEAVCBasePane__VCRect___Z,   // 9 +0x48 0x18fe40
    (void*)&impl__DrawCheckBox_CMFCBaseVisualManager__UEAAHPEAVCDC__VCRect__HHHH_Z,   // 10 +0x50 0x190010
    (void*)&impl__DrawRadioButton_CMFCBaseVisualManager__UEAAHPEAVCDC__VCRect__HHHH_Z,   // 11 +0x58 0x1900e0
    (void*)&impl__GetStandardWindowsTheme_CMFCBaseVisualManager__UEAA_AW4WinXpTheme_1_XZ,   // 12 +0x60 0x190180
    (void*)&vm190600,   // 13 +0x68 inline RVA 0x190600 BOOL CMFCVisualManagerWindows::IsWindowsThemingSupported() const
    (void*)&impl__OnUpdateSystemColors_CMFCVisualManagerWindows__UEAAXXZ,   // 14 +0x70 0x1b8b90
    (void*)&impl__OnFillBarBackground_CMFCVisualManagerWindows__UEAAXPEAVCDC__PEAVCBasePane__VCRect__2H_Z,   // 15 +0x78 0x1b9270
    (void*)&impl__OnDrawPaneBorder_CMFCVisualManagerWindows__UEAAXPEAVCDC__PEAVCBasePane__AEAVCRect___Z,   // 16 +0x80 0x1b94c0
    (void*)&impl__OnDrawMenuBorder_CMFCVisualManagerWindows__UEAAXPEAVCDC__PEAVCMFCPopupMenu__VCRect___Z,   // 17 +0x88 0x1ba170
    (void*)&impl__OnDrawMenuShadow_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__AEBVCRect__1HHHPEAVCBitmap__2H_Z,   // 18 +0x90 0x1aebf0
    (void*)&impl__OnDrawBarGripper_CMFCVisualManagerWindows__UEAAXPEAVCDC__VCRect__HPEAVCBasePane___Z,   // 19 +0x98 0x1b8e80
    (void*)&impl__OnDrawSeparator_CMFCVisualManagerWindows__UEAAXPEAVCDC__PEAVCBasePane__VCRect__H_Z,   // 20 +0xa0 0x1b9a90
    (void*)&impl__OnDrawMenuLabel_CMFCVisualManagerOfficeXP__MEAAKPEAVCDC__VCRect___Z,   // 21 +0xa8 0x1b4820
    (void*)&impl__OnDrawPaneCaption_CMFCVisualManagerWindows__UEAAKPEAVCDC__PEAVCDockablePane__HVCRect__2_Z,   // 22 +0xb0 0x1bc060
    (void*)&impl__OnDrawCaptionButton_CMFCVisualManagerWindows__UEAAXPEAVCDC__PEAVCMFCCaptionButton__HHHHH_Z,   // 23 +0xb8 0x1b9c40
    (void*)&impl__OnDrawMenuSystemButton_CMFCVisualManagerWindows__UEAAXPEAVCDC__VCRect__IIH_Z,   // 24 +0xc0 0x1ba030
    (void*)&impl__OnDrawStatusBarPaneBorder_CMFCVisualManagerWindows__UEAAXPEAVCDC__PEAVCMFCStatusBar__VCRect__II_Z,   // 25 +0xc8 0x1ba100
    (void*)&impl__GetStatusBarPaneTextColor_CMFCVisualManager__UEAAKPEAVCMFCStatusBar__PEAVCMFCStatusBarPaneInfo___Z,   // 26 +0xd0 0x18b870
    (void*)&impl__OnDrawStatusBarProgress_CMFCVisualManagerWindows__UEAAXPEAVCDC__PEAVCMFCStatusBar__VCRect__HHKKKH_Z,   // 27 +0xd8 0x196480
    (void*)&impl__OnDrawStatusBarSizeBox_CMFCVisualManagerWindows__UEAAXPEAVCDC__PEAVCMFCStatusBar__VCRect___Z,   // 28 +0xe0 0x1972e0
    (void*)&impl__OnDrawComboDropButton_CMFCVisualManagerWindows__UEAAXPEAVCDC__VCRect__HHHPEAVCMFCToolBarComboBoxButton___Z,   // 29 +0xe8 0x1ba230
    (void*)&impl__OnDrawComboBorder_CMFCVisualManagerWindows__UEAAXPEAVCDC__VCRect__HHHPEAVCMFCToolBarComboBoxButton___Z,   // 30 +0xf0 0x1ba2e0
    (void*)&impl__OnDrawEditBorder_CMFCVisualManagerWindows__UEAAXPEAVCDC__VCRect__HHPEAVCMFCToolBarEditBoxButton___Z,   // 31 +0xf8 0x1babe0
    (void*)&impl__OnDrawTearOffCaption_CMFCVisualManagerWindows__UEAAXPEAVCDC__VCRect__H_Z,   // 32 +0x100 0x1ba010
    (void*)&impl__OnDrawMenuResizeBar_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__VCRect__H_Z,   // 33 +0x108 0x1b0c50
    (void*)&impl__OnDrawMenuScrollButton_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__VCRect__HHHH_Z,   // 34 +0x110 0x1b0e30
    (void*)&impl__OnFillButtonInterior_CMFCVisualManagerWindows__UEAAXPEAVCDC__PEAVCMFCToolBarButton__VCRect__W4AFX_BUTTON_STATE_CMFCVisualManager___Z,   // 35 +0x118 0x1b94d0
    (void*)&impl__OnDrawButtonBorder_CMFCVisualManagerWindows__UEAAXPEAVCDC__PEAVCMFCToolBarButton__VCRect__W4AFX_BUTTON_STATE_CMFCVisualManager___Z,   // 36 +0x120 0x1b9920
    (void*)&impl__OnDrawButtonSeparator_CMFCVisualManagerWindows__UEAAXPEAVCDC__PEAVCMFCToolBarButton__VCRect__W4AFX_BUTTON_STATE_CMFCVisualManager__H_Z,   // 37 +0x128 0x1b99f0
    (void*)&impl__OnHighlightMenuItem_CMFCVisualManagerWindows__UEAAXPEAVCDC__PEAVCMFCToolBarMenuButton__VCRect__AEAK_Z,   // 38 +0x130 0x1b96c0
    (void*)&impl__GetHighlightedMenuItemTextColor_CMFCVisualManagerWindows__UEAAKPEAVCMFCToolBarMenuButton___Z,   // 39 +0x138 0x1b9780
    (void*)&vm1b8960,   // 40 +0x140 inline RVA 0x1b8960 BOOL CMFCVisualManagerWindows::IsHighlightWholeMenuItem()
    (void*)&impl__GetMenuItemTextColor_CMFCVisualManager__UEAAKPEAVCMFCToolBarMenuButton__HH_Z,   // 41 +0x148 0x18b7c0
    (void*)&impl__OnHighlightRarelyUsedMenuItems_CMFCVisualManagerWindows__UEAAXPEAVCDC__VCRect___Z,   // 42 +0x150 0x1b97f0
    (void*)&impl__OnDrawMenuCheck_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCToolBarMenuButton__VCRect__HH_Z,   // 43 +0x158 0x184ed0
    (void*)&impl__OnDrawMenuItemButton_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCToolBarMenuButton__VCRect__HH_Z,   // 44 +0x160 0x184f20
    (void*)&impl__OnFillMenuImageRect_CMFCVisualManagerWindows__UEAAXPEAVCDC__PEAVCMFCToolBarButton__VCRect__W4AFX_BUTTON_STATE_CMFCVisualManager___Z,   // 45 +0x168 0x1b98a0
    (void*)&vm71e0,   // 46 +0x170 inline RVA 0x71e0 BOOL CMFCVisualManager::IsOwnerDrawMenuCheck()
    (void*)&impl__GetToolbarButtonTextColor_CMFCVisualManagerWindows__UEAAKPEAVCMFCToolBarButton__W4AFX_BUTTON_STATE_CMFCVisualManager___Z,   // 47 +0x178 0x1b9660
    (void*)&vm88a0,   // 48 +0x180 inline RVA 0x88a0 COLORREF CMFCVisualManager::GetToolbarDisabledColor() const
    (void*)&vm71e0,   // 49 +0x188 inline RVA 0x71e0 BOOL CMFCVisualManager::IsToolbarRoundShape(CMFCToolBar *)
    (void*)&vme190,   // 50 +0x190 inline RVA 0xe190 COLORREF CMFCVisualManagerOfficeXP::GetToolbarHighlightColor()
    (void*)&impl__GetToolbarDisabledTextColor_CMFCVisualManager__UEAAKXZ,   // 51 +0x198 0x184d30
    (void*)&vm71e0,   // 52 +0x1a0 inline RVA 0x71e0 int CMFCVisualManagerWindows::GetDockingPaneCaptionExtraHeight() const
    (void*)&impl__GetCaptionBarTextColor_CMFCVisualManager__UEAAKPEAVCMFCCaptionBar___Z,   // 53 +0x1a8 0x1885a0
    (void*)&impl__OnDrawCaptionBarInfoArea_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCCaptionBar__VCRect___Z,   // 54 +0x1b0 0x1b4b60
    (void*)&impl__OnDrawCaptionBarBorder_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCCaptionBar__VCRect__KH_Z,   // 55 +0x1b8 0x1885f0
    (void*)&impl__OnFillCaptionBarButton_CMFCVisualManagerOfficeXP__MEAAKPEAVCDC__PEAVCMFCCaptionBar__VCRect__HHHHH_Z,   // 56 +0x1c0 0x1b48f0
    (void*)&impl__OnDrawCaptionBarButtonBorder_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCCaptionBar__VCRect__HHHHH_Z,   // 57 +0x1c8 0x1b4a40
    (void*)&impl__OnFillOutlookPageButton_CMFCVisualManagerWindows__UEAAXPEAVCDC__AEBVCRect__HHAEAK_Z,   // 58 +0x1d0 0x1ba980
    (void*)&impl__OnDrawOutlookPageButtonBorder_CMFCVisualManagerWindows__UEAAXPEAVCDC__AEAVCRect__HH_Z,   // 59 +0x1d8 0x1baa50
    (void*)&impl__OnDrawOutlookBarSplitter_CMFCVisualManager__UEAAXPEAVCDC__VCRect___Z,   // 60 +0x1e0 0x18ae30
    (void*)&impl__OnFillOutlookBarCaption_CMFCVisualManager__UEAAXPEAVCDC__VCRect__AEAK_Z,   // 61 +0x1e8 0x18aee0
    (void*)&impl__OnEraseTabsArea_CMFCVisualManagerWindows__UEAAXPEAVCDC__VCRect__PEBVCMFCBaseTabCtrl___Z,   // 62 +0x1f0 0x1bbbe0
    (void*)&impl__OnDrawTab_CMFCVisualManagerWindows__UEAAXPEAVCDC__VCRect__HHPEBVCMFCBaseTabCtrl___Z,   // 63 +0x1f8 0x1bb8f0
    (void*)&impl__OnFillTab_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__VCRect__PEAVCBrush__HHPEBVCMFCBaseTabCtrl___Z,   // 64 +0x200 0x1b00f0
    (void*)&impl__OnDrawTabContent_CMFCVisualManager__UEAAXPEAVCDC__VCRect__HHPEBVCMFCBaseTabCtrl__K_Z,   // 65 +0x208 0x186c80
    (void*)&impl__OnDrawTabCloseButton_CMFCVisualManagerWindows__UEAAXPEAVCDC__VCRect__PEBVCMFCBaseTabCtrl__HHH_Z,   // 66 +0x210 0x1bbb20
    (void*)&impl__OnEraseTabsButton_CMFCVisualManagerWindows__UEAAXPEAVCDC__VCRect__PEAVCMFCButton__PEAVCMFCBaseTabCtrl___Z,   // 67 +0x218 0x1ba3d0
    (void*)&impl__OnDrawTabsButtonBorder_CMFCVisualManagerWindows__UEAAXPEAVCDC__AEAVCRect__PEAVCMFCButton__IPEAVCMFCBaseTabCtrl___Z,   // 68 +0x220 0x1ba5a0
    (void*)&impl__GetTabFrameColors_CMFCVisualManager__UEAAXPEBVCMFCBaseTabCtrl__AEAK11111AEAPEAVCBrush__2_Z,   // 69 +0x228 0x18a9d0
    (void*)&impl__OnEraseTabsFrame_CMFCVisualManagerWindows__UEAAHPEAVCDC__VCRect__PEBVCMFCBaseTabCtrl___Z,   // 70 +0x230 0x1bbd90
    (void*)&vm71e0,   // 71 +0x238 inline RVA 0x71e0 BOOL CMFCVisualManager::IsHighlightOneNoteTabs() const
    (void*)&vm1b8980,   // 72 +0x240 inline RVA 0x1b8980 BOOL CMFCVisualManagerWindows::AlwaysHighlight3DTabs() const
    (void*)&vm88a0,   // 73 +0x248 inline RVA 0x88a0 COLORREF CMFCVisualManager::GetTabTextColor(const CMFCBaseTabCtrl *, int, BOOL)
    (void*)&vm71e0,   // 74 +0x250 inline RVA 0x71e0 int CMFCVisualManager::GetTabHorzMargin(const CMFCBaseTabCtrl *)
    (void*)&impl__OnDrawTabResizeBar_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCBaseTabCtrl__HVCRect__PEAVCBrush__PEAVCPen___Z,   // 75 +0x258 0x187280
    (void*)&vm27d0,   // 76 +0x260 inline RVA 0x27d0 void CMFCVisualManager::AdjustTabTextRect(CRect &)
    (void*)&vm88a0,   // 77 +0x268 inline RVA 0x88a0 int CMFCVisualManager::GetMDITabsBordersSize()
    (void*)&vm88a0,   // 78 +0x270 inline RVA 0x88a0 int CMFCVisualManager::GetDockingTabsBordersSize()
    (void*)&vm3a60,   // 79 +0x278 inline RVA 0x3a60 BOOL CMFCVisualManager::IsDockingTabHasBorder()
    (void*)&impl__OnFillCommandsListBackground_CMFCVisualManagerWindows__UEAAKPEAVCDC__VCRect__H_Z,   // 80 +0x280 0x1b9ec0
    (void*)&impl__OnDrawMenuArrowOnCustomizeList_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__VCRect__H_Z,   // 81 +0x288 0x1b08c0
    (void*)&impl__GetButtonExtraBorder_CMFCVisualManagerWindows__UEBA_AVCSize__XZ,   // 82 +0x290 0x1baa70
    (void*)&impl__GetCaptionButtonExtraBorder_CMFCVisualManagerWindows__UEBA_AVCSize__XZ,   // 83 +0x298 0x1baa90
    (void*)&impl__OnFillMiniFrameCaption_CMFCVisualManagerWindows__UEAAKPEAVCDC__VCRect__PEAVCPaneFrameWnd__H_Z,   // 84 +0x2a0 0x1ba6a0
    (void*)&impl__OnDrawMiniFrameBorder_CMFCVisualManagerWindows__UEAAXPEAVCDC__PEAVCPaneFrameWnd__VCRect__2_Z,   // 85 +0x2a8 0x1ba700
    (void*)&impl__OnDrawFloatingToolbarBorder_CMFCVisualManagerWindows__UEAAXPEAVCDC__PEAVCMFCBaseToolBar__VCRect__2_Z,   // 86 +0x2b0 0x1ba840
    (void*)&impl__OnFillHeaderCtrlBackground_CMFCVisualManager__UEAAXPEAVCMFCHeaderCtrl__PEAVCDC__VCRect___Z,   // 87 +0x2b8 0x188c40
    (void*)&impl__OnDrawHeaderCtrlBorder_CMFCVisualManagerWindows__UEAAXPEAVCMFCHeaderCtrl__PEAVCDC__AEAVCRect__HH_Z,   // 88 +0x2c0 0x197450
    (void*)&impl__OnDrawHeaderCtrlSortArrow_CMFCVisualManagerWindows__UEAAXPEAVCMFCHeaderCtrl__PEAVCDC__AEAVCRect__H_Z,   // 89 +0x2c8 0x1baab0
    (void*)&impl__OnDrawPropertySheetListItem_CMFCVisualManagerOfficeXP__MEAAKPEAVCDC__PEAVCMFCPropertySheet__VCRect__HH_Z,   // 90 +0x2d0 0x1b4760
    (void*)&impl__OnFillTasksPaneBackground_CMFCVisualManagerWindows__UEAAXPEAVCDC__VCRect___Z,   // 91 +0x2d8 0x1baca0
    (void*)&impl__OnDrawTasksGroupCaption_CMFCVisualManagerWindows__UEAAXPEAVCDC__PEAVCMFCTasksPaneTaskGroup__HHH_Z,   // 92 +0x2e0 0x1bacf0
    (void*)&impl__OnDrawTasksGroupIcon_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCTasksPaneTaskGroup__HHHH_Z,   // 93 +0x2e8 0x189520
    (void*)&impl__OnFillTasksGroupInterior_CMFCVisualManagerWindows__UEAAXPEAVCDC__VCRect__H_Z,   // 94 +0x2f0 0x1bb100
    (void*)&impl__OnDrawTasksGroupAreaBorder_CMFCVisualManagerWindows__UEAAXPEAVCDC__VCRect__HH_Z,   // 95 +0x2f8 0x1bb180
    (void*)&impl__OnDrawTask_CMFCVisualManagerWindows__UEAAXPEAVCDC__PEAVCMFCTasksPaneTask__PEAVCImageList__HH_Z,   // 96 +0x300 0x1bb220
    (void*)&impl__OnDrawScrollButtons_CMFCVisualManagerWindows__UEAAXPEAVCDC__AEBVCRect__HHH_Z,   // 97 +0x308 0x189b00
    (void*)&impl__OnDrawToolBoxFrame_CMFCVisualManager__UEAAXPEAVCDC__AEBVCRect___Z,   // 98 +0x310 0x189c50
    (void*)&impl__OnDrawPaneDivider_CMFCVisualManager__UEAAXPEAVCDC__PEAVCPaneDivider__VCRect__H_Z,   // 99 +0x318 0x189cd0
    (void*)&impl__OnDrawExpandingBox_CMFCVisualManagerWindows__UEAAXPEAVCDC__VCRect__HK_Z,   // 100 +0x320 0x1970f0
    (void*)&impl__GetPropertyGridGroupColor_CMFCVisualManagerOfficeXP__MEAAKPEAVCMFCPropertyGridCtrl___Z,   // 101 +0x328 0x1b34e0
    (void*)&impl__GetPropertyGridGroupTextColor_CMFCVisualManagerOfficeXP__MEAAKPEAVCMFCPropertyGridCtrl___Z,   // 102 +0x330 0x1b3590
    (void*)&impl__OnDrawSplitterBorder_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCSplitterWndEx__VCRect___Z,   // 103 +0x338 0x1b2ea0
    (void*)&impl__OnDrawSplitterBox_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCSplitterWndEx__AEAVCRect___Z,   // 104 +0x340 0x1b2f90
    (void*)&impl__OnFillSplitterBackground_CMFCVisualManager__UEAAXPEAVCDC__PEAVCSplitterWndEx__VCRect___Z,   // 105 +0x348 0x189fe0
    (void*)&impl__OnDrawCheckBox_CMFCVisualManager__UEAAXPEAVCDC__VCRect__HHH_Z,   // 106 +0x350 0x18a030
    (void*)&impl__OnDrawCheckBoxEx_CMFCVisualManagerWindows__UEAAXPEAVCDC__VCRect__HHHH_Z,   // 107 +0x358 0x197950
    (void*)&impl__OnDrawControlBorder_CMFCVisualManagerWindows__UEAAXPEAVCWnd___Z,   // 108 +0x360 0x196fa0
    (void*)&vm71e0,   // 109 +0x368 inline RVA 0x71e0 BOOL CMFCVisualManager::HasOverlappedAutoHideButtons() const
    (void*)&impl__OnFillAutoHideButtonBackground_CMFCVisualManager__UEAAXPEAVCDC__VCRect__PEAVCMFCAutoHideButton___Z,   // 110 +0x370 0x185680
    (void*)&impl__OnDrawAutoHideButtonBorder_CMFCVisualManager__UEAAXPEAVCDC__VCRect__1PEAVCMFCAutoHideButton___Z,   // 111 +0x378 0x18ad00
    (void*)&impl__GetAutoHideButtonTextColor_CMFCVisualManagerOfficeXP__MEAAKPEAVCMFCAutoHideButton___Z,   // 112 +0x380 0x1b31d0
    (void*)&impl__OnDrawBrowseButton_CMFCVisualManagerWindows__UEAAHPEAVCDC__VCRect__PEAVCMFCEditBrowseCtrl__W4AFX_BUTTON_STATE_CMFCVisualManager__AEAK_Z,   // 113 +0x388 0x1bb670
    (void*)&impl__OnDrawSpinButtons_CMFCVisualManagerWindows__UEAAXPEAVCDC__VCRect__HHPEAVCMFCSpinButtonCtrl___Z,   // 114 +0x390 0x1bb740
    (void*)&vm190620,   // 115 +0x398 inline RVA 0x190620 BOOL CMFCVisualManagerWindows::DrawPushButtonWinXP(CDC *, CRect, CMFCButton *, UINT)
    (void*)&vm190650,   // 116 +0x3a0 inline RVA 0x190650 BOOL CMFCVisualManagerWindows::DrawComboDropButtonWinXP(CDC *, CRect, BOOL, BOOL, BOOL)
    (void*)&vm190690,   // 117 +0x3a8 inline RVA 0x190690 BOOL CMFCVisualManagerWindows::DrawComboBorderWinXP(CDC *, CRect, BOOL, BOOL, BOOL)
    (void*)&impl__GetSmartDockingBaseGuideColors_CMFCVisualManagerOfficeXP__MEAAXAEAK0_Z,   // 118 +0x3b0 0x1b3200
    (void*)&impl__GetSmartDockingHighlightToneColor_CMFCVisualManager__UEAAKXZ,   // 119 +0x3b8 0x18b0f0
    (void*)&vm3a60,   // 120 +0x3c0 inline RVA 0x3a60 AFX_SMARTDOCK_THEME CMFCVisualManager::GetSmartDockingTheme()
    (void*)&impl__OnFillPopupWindowBackground_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__VCRect___Z,   // 121 +0x3c8 0x1b34b0
    (void*)&impl__OnDrawPopupWindowBorder_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__VCRect___Z,   // 122 +0x3d0 0x1b32c0
    (void*)&impl__OnDrawPopupWindowCaption_CMFCVisualManagerOfficeXP__MEAAKPEAVCDC__VCRect__PEAVCMFCDesktopAlertWnd___Z,   // 123 +0x3d8 0x1b3330
    (void*)&impl__OnErasePopupWindowButton_CMFCVisualManagerWindows__UEAAXPEAVCDC__VCRect__PEAVCMFCDesktopAlertWndButton___Z,   // 124 +0x3e0 0x1bbe30
    (void*)&impl__OnDrawPopupWindowButtonBorder_CMFCVisualManagerWindows__UEAAXPEAVCDC__VCRect__PEAVCMFCDesktopAlertWndButton___Z,   // 125 +0x3e8 0x1bbf10
    (void*)&impl__IsDefaultWinXPPopupButton_CMFCVisualManagerWindows__UEBAHPEAVCMFCDesktopAlertWndButton___Z,   // 126 +0x3f0 0x1bc040
    (void*)&vm71e0,   // 127 +0x3f8 inline RVA 0x71e0 BOOL CMFCVisualManager::IsOwnerDrawCaption()
    (void*)&impl__OnSetWindowRegion_CMFCVisualManager__UEAAHPEAVCWnd__VCSize___Z,   // 128 +0x400 0x18ede0
    (void*)&impl__OnActivateApp_CMFCVisualManager__UEAAXPEAVCWnd__H_Z,   // 129 +0x408 0x27d0
    (void*)&impl__OnNcPaint_CMFCVisualManager__UEAAHPEAVCWnd__AEBVCObList__VCRect___Z,   // 130 +0x410 0x71e0
    (void*)&impl__OnNcActivate_CMFCVisualManager__UEAAHPEAVCWnd__H_Z,   // 131 +0x418 0x71e0
    (void*)&impl__GetNcBtnSize_CMFCVisualManager__UEBA_AVCSize__H_Z,   // 132 +0x420 0x88e0
    (void*)&impl__OnDrawRibbonTabsFrame_CMFCVisualManager__UEAAKPEAVCDC__PEAVCMFCRibbonBar__VCRect___Z,   // 133 +0x428 0x18c0b0
    (void*)&impl__OnDrawRibbonApplicationButton_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonButton___Z,   // 134 +0x430 0x18bf20
    (void*)&impl__OnDrawRibbonCategory_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonCategory__VCRect___Z,   // 135 +0x438 0x18c170
    (void*)&impl__OnDrawRibbonCategoryTab_CMFCVisualManager__UEAAKPEAVCDC__PEAVCMFCRibbonTab__H_Z,   // 136 +0x440 0x18c4f0
    (void*)&impl__OnDrawRibbonCategoryScroll_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCRibbonCategoryScroll___Z,   // 137 +0x448 0x1b3ed0
    (void*)&impl__OnDrawRibbonPanel_CMFCVisualManager__UEAAKPEAVCDC__PEAVCMFCRibbonPanel__VCRect__2_Z,   // 138 +0x450 0x18c960
    (void*)&impl__OnDrawRibbonPanelCaption_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonPanel__VCRect___Z,   // 139 +0x458 0x18cb30
    (void*)&impl__OnDrawRibbonLaunchButton_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonLaunchButton__PEAVCMFCRibbonPanel___Z,   // 140 +0x460 0x18cce0
    (void*)&impl__OnDrawRibbonDefaultPaneButton_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonButton___Z,   // 141 +0x468 0x18cdd0
    (void*)&impl__OnDrawRibbonDefaultPaneButtonContext_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonButton___Z,   // 142 +0x470 0x18ce50
    (void*)&impl__OnDrawRibbonDefaultPaneButtonIndicator_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonButton__VCRect__HH_Z,   // 143 +0x478 0x18cf30
    (void*)&impl__OnFillRibbonButton_CMFCVisualManagerOfficeXP__MEAAKPEAVCDC__PEAVCMFCRibbonButton___Z,   // 144 +0x480 0x1b35f0
    (void*)&impl__OnFillRibbonEdit_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonRichEditCtrl__VCRect__HHHAEAK33_Z,   // 145 +0x488 0x18d3e0
    (void*)&impl__OnDrawRibbonButtonBorder_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCRibbonButton___Z,   // 146 +0x490 0x1b3bd0
    (void*)&impl__OnDrawRibbonMenuCheckFrame_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCRibbonButton__VCRect___Z,   // 147 +0x498 0x1b4050
    (void*)&impl__OnFillRibbonMainPanelButton_CMFCVisualManager__UEAAKPEAVCDC__PEAVCMFCRibbonButton___Z,   // 148 +0x4a0 0x18d3a0
    (void*)&impl__OnDrawRibbonMainPanelButtonBorder_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonButton___Z,   // 149 +0x4a8 0x18d3c0
    (void*)&impl__OnDrawRibbonCaption_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonBar__VCRect__2_Z,   // 150 +0x4b0 0x18b8f0
    (void*)&vm71e0,   // 151 +0x4b8 inline RVA 0x71e0 int CMFCVisualManager::GetRibbonQuickAccessToolBarChevronOffset()
    (void*)&vm71e0,   // 152 +0x4c0 inline RVA 0x71e0 int CMFCVisualManager::GetRibbonQuickAccessToolBarRightMargin()
    (void*)&vm183f90,   // 153 +0x4c8 inline RVA 0x183f90 COLORREF CMFCVisualManager::GetRibbonQuickAccessToolBarTextColor(BOOL)
    (void*)&impl__OnDrawRibbonCaptionButton_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonCaptionButton___Z,   // 154 +0x4d0 0x18bc50
    (void*)&impl__OnDrawRibbonButtonsGroup_CMFCVisualManager__UEAAKPEAVCDC__PEAVCMFCRibbonButtonsGroup__VCRect___Z,   // 155 +0x4d8 0x88a0
    (void*)&impl__OnDrawDefaultRibbonImage_CMFCVisualManager__UEAAXPEAVCDC__VCRect__HHH_Z,   // 156 +0x4e0 0x18bd30
    (void*)&impl__OnDrawRibbonMainPanelFrame_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonMainPanel__VCRect___Z,   // 157 +0x4e8 0x18d990
    (void*)&impl__OnFillRibbonMenuFrame_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCRibbonMainPanel__VCRect___Z,   // 158 +0x4f0 0x1b40b0
    (void*)&impl__OnDrawRibbonRecentFilesFrame_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCRibbonMainPanel__VCRect___Z,   // 159 +0x4f8 0x1b40e0
    (void*)&impl__OnDrawRibbonLabel_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonLabel__VCRect___Z,   // 160 +0x500 0x27d0
    (void*)&impl__OnDrawRibbonGalleryButton_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonGalleryIcon___Z,   // 161 +0x508 0x18db80
    (void*)&impl__OnDrawRibbonGalleryBorder_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonGallery__VCRect___Z,   // 162 +0x510 0x18dbe0
    (void*)&impl__RibbonCategoryColorToRGB_CMFCVisualManager__UEAAKW4AFX_RibbonCategoryColor___Z,   // 163 +0x518 0x18dc60
    (void*)&impl__OnDrawRibbonCategoryCaption_CMFCVisualManager__UEAAKPEAVCDC__PEAVCMFCRibbonContextCaption___Z,   // 164 +0x520 0x18dd80
    (void*)&impl__OnDrawRibbonStatusBarPane_CMFCVisualManagerOfficeXP__MEAAKPEAVCDC__PEAVCMFCRibbonStatusBar__PEAVCMFCRibbonStatusBarPane___Z,   // 165 +0x528 0x1b4190
    (void*)&impl__GetRibbonSliderColors_CMFCVisualManagerOfficeXP__MEAAXPEAVCMFCRibbonSlider__HHHAEAK1_Z,   // 166 +0x530 0x1b4360
    (void*)&impl__OnDrawRibbonSliderZoomButton_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonSlider__VCRect__HHHH_Z,   // 167 +0x538 0x18e0a0
    (void*)&impl__OnDrawRibbonSliderChannel_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonSlider__VCRect___Z,   // 168 +0x540 0x18e270
    (void*)&impl__OnDrawRibbonSliderThumb_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonSlider__VCRect__HHH_Z,   // 169 +0x548 0x18e350
    (void*)&impl__OnDrawRibbonProgressBar_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonProgressBar__VCRect__2H_Z,   // 170 +0x550 0x18e510
    (void*)&impl__OnFillRibbonQuickAccessToolBarPopup_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonPanelMenuBar__VCRect___Z,   // 171 +0x558 0x18e670
    (void*)&vm183fb0,   // 172 +0x560 inline RVA 0x183fb0 int CMFCVisualManager::GetRibbonPopupBorderSize(const CMFCRibbonPanelMenu *) const
    (void*)&impl__OnDrawRibbonQuickAccessToolBarSeparator_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCRibbonSeparator__VCRect___Z,   // 173 +0x568 0x1b4440
    (void*)&vm71e0,   // 174 +0x570 inline RVA 0x71e0 BOOL CMFCVisualManager::IsLayeredRibbonKeyTip() const
    (void*)&impl__OnDrawRibbonKeyTip_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonBaseElement__VCRect__V__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z,   // 175 +0x578 0x18e790
    (void*)&impl__OnDrawRibbonCheckBoxOnList_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonCheckBox__VCRect__HH_Z,   // 176 +0x580 0x18e990
    (void*)&impl__GetRibbonHyperlinkTextColor_CMFCVisualManager__UEAAKPEAVCMFCRibbonLinkCtrl___Z,   // 177 +0x588 0x18ea20
    (void*)&impl__GetRibbonStatusBarTextColor_CMFCVisualManager__UEAAKPEAVCMFCRibbonStatusBar___Z,   // 178 +0x590 0x18ae00
    (void*)&impl__GetRibbonEditBackgroundColor_CMFCVisualManager__UEAAKPEAVCMFCRibbonRichEditCtrl__HHH_Z,   // 179 +0x598 0x18ead0
    (void*)&impl__OnDrawRibbonColorPaletteBox_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCRibbonColorButton__PEAVCMFCRibbonGalleryIcon__KVCRect__HHHHH_Z,   // 180 +0x5a0 0x1b4510
    (void*)&impl__DrawTextOnGlass_CMFCVisualManager__UEAAHPEAVCDC__V__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__VCRect__KHK_Z,   // 181 +0x5a8 0x18f1d0
    (void*)&impl__OnEraseMDIClientArea_CMFCVisualManager__UEAAHPEAVCDC__VCRect___Z,   // 182 +0x5b0 0x71e0
    (void*)&impl__GetToolTipInfo_CMFCVisualManager__UEAAHAEAVCMFCToolTipInfo__I_Z,   // 183 +0x5b8 0x18f0c0
    (void*)&impl__OnFillToolTip_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCToolTipCtrl__VCRect__AEAK3_Z,   // 184 +0x5c0 0x18f100
    (void*)&vm5da20,   // 185 +0x5c8 inline RVA 0x5da20 int CMFCVisualManagerOfficeXP::GetMenuImageMargin() const
    (void*)&vm1b8950,   // 186 +0x5d0 inline RVA 0x1b8950 int CMFCVisualManagerWindows::GetPopupMenuGap() const
    (void*)&vm183fc0,   // 187 +0x5d8 inline RVA 0x183fc0 CRect CMFCVisualManager::GetMenuImageFrameOffset() const
    (void*)&vmf3790,   // 188 +0x5e0 inline RVA 0xf3790 int CMFCVisualManager::GetToolBarCustomizeButtonMargin() const
    (void*)&vm3a60,   // 189 +0x5e8 inline RVA 0x3a60 BOOL CMFCVisualManager::IsOffsetPressedButton() const
    (void*)&vm1b8990,   // 190 +0x5f0 inline RVA 0x1b8990 BOOL CMFCVisualManagerWindows::IsOfficeXPStyleMenus() const
    (void*)&vm183fb0,   // 191 +0x5f8 inline RVA 0x183fb0 int CMFCVisualManager::GetPopupMenuBorderSize() const
    (void*)&impl__GetShowAllMenuItemsHeight_CMFCVisualManager__UEAAHPEAVCDC__AEBVCSize___Z,   // 192 +0x600 0x18a9b0
    (void*)&impl__OnDrawShowAllMenuItems_CMFCVisualManager__UEAAXPEAVCDC__VCRect__W4AFX_BUTTON_STATE_1__Z,   // 193 +0x608 0x18a980
    (void*)&impl__OnHighlightQuickCustomizeMenuButton_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCToolBarMenuButton__VCRect___Z,   // 194 +0x610 0x1afba0
    (void*)&impl__OnDrawCaptionButtonIcon_CMFCVisualManagerWindows__UEAAXPEAVCDC__PEAVCMFCCaptionButton__W4IMAGES_IDS_CMenuImages__HHVCPoint___Z,   // 195 +0x618 0x1b9e60
    (void*)&impl__CreateGripperBrush_CMFCVisualManagerOfficeXP__MEAAXXZ,   // 196 +0x620 0x1b0f90
    (void*)&impl__ExtendMenuButton_CMFCVisualManagerOfficeXP__MEAAXPEAVCMFCToolBarMenuButton__AEAVCRect___Z,   // 197 +0x628 0x1b10d0
    (void*)&impl__GetWindowColor_CMFCVisualManagerOfficeXP__MEBAKXZ,   // 198 +0x630 0x1b31a0
    (void*)&impl__OnFillHighlightedArea_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__VCRect__PEAVCBrush__PEAVCMFCToolBarButton___Z,   // 199 +0x638 0x1b2e00
};

// Retail vftable of CMFCVisualManagerWindows7: mfc140u RVA 0x31ef80, 205 slots.
extern "C" void impl__CleanUp_CMFCVisualManagerWindows7__UEAAXXZ();
extern "C" void impl__CreateGripperBrush_CMFCVisualManagerOfficeXP__MEAAXXZ();
extern "C" void impl__DrawCheckBox_CMFCBaseVisualManager__UEAAHPEAVCDC__VCRect__HHHH_Z();
extern "C" void impl__DrawComboBorder_CMFCBaseVisualManager__UEAAHPEAVCDC__VCRect__HHH_Z();
extern "C" void impl__DrawComboDropButton_CMFCBaseVisualManager__UEAAHPEAVCDC__VCRect__HHH_Z();
extern "C" void impl__DrawNcBtn_CMFCVisualManagerWindows7__UEAAXPEAVCDC__AEBVCRect__IW4AFX_BUTTON_STATE_CMFCVisualManager__HHH_Z();
extern "C" void impl__DrawNcText_CMFCVisualManagerWindows7__UEAAXPEAVCDC__AEAVCRect__AEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__HHHHHK_Z();
extern "C" void impl__DrawPushButton_CMFCBaseVisualManager__UEAAHPEAVCDC__VCRect__PEAVCMFCButton__I_Z();
extern "C" void impl__DrawRadioButton_CMFCBaseVisualManager__UEAAHPEAVCDC__VCRect__HHHH_Z();
extern "C" void impl__DrawSeparator_CMFCVisualManagerWindows7__UEAAXPEAVCDC__AEBVCRect__AEAVCPen__2H_Z();
extern "C" void impl__DrawStatusBarProgress_CMFCBaseVisualManager__UEAAHPEAVCDC__PEAVCMFCStatusBar__VCRect__HHKKKH_Z();
extern "C" void impl__DrawTextOnGlass_CMFCVisualManager__UEAAHPEAVCDC__V__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__VCRect__KHK_Z();
extern "C" void impl__ExtendMenuButton_CMFCVisualManagerOfficeXP__MEAAXPEAVCMFCToolBarMenuButton__AEAVCRect___Z();
extern "C" void impl__FillReBarPane_CMFCBaseVisualManager__UEAAXPEAVCDC__PEAVCBasePane__VCRect___Z();
extern "C" void impl__GetAutoHideButtonTextColor_CMFCVisualManagerOfficeXP__MEAAKPEAVCMFCAutoHideButton___Z();
extern "C" void impl__GetButtonExtraBorder_CMFCVisualManagerWindows__UEBA_AVCSize__XZ();
extern "C" void impl__GetCaptionBarTextColor_CMFCVisualManager__UEAAKPEAVCMFCCaptionBar___Z();
extern "C" void impl__GetCaptionButtonExtraBorder_CMFCVisualManagerWindows__UEBA_AVCSize__XZ();
extern "C" void impl__GetHighlightedMenuItemTextColor_CMFCVisualManagerWindows__UEAAKPEAVCMFCToolBarMenuButton___Z();
extern "C" void impl__GetMenuItemTextColor_CMFCVisualManager__UEAAKPEAVCMFCToolBarMenuButton__HH_Z();
extern "C" void impl__GetNcBtnSize_CMFCVisualManager__UEBA_AVCSize__H_Z();
extern "C" void impl__GetPropertyGridGroupColor_CMFCVisualManagerOfficeXP__MEAAKPEAVCMFCPropertyGridCtrl___Z();
extern "C" void impl__GetPropertyGridGroupTextColor_CMFCVisualManagerOfficeXP__MEAAKPEAVCMFCPropertyGridCtrl___Z();
extern "C" void impl__GetRibbonEditBackgroundColor_CMFCVisualManagerWindows7__UEAAKPEAVCMFCRibbonRichEditCtrl__HHH_Z();
extern "C" void impl__GetRibbonHyperlinkTextColor_CMFCVisualManager__UEAAKPEAVCMFCRibbonLinkCtrl___Z();
extern "C" void impl__GetRibbonPopupBorderSize_CMFCVisualManagerWindows7__UEBAHPEBVCMFCRibbonPanelMenu___Z();
extern "C" void impl__GetRibbonSliderColors_CMFCVisualManagerOfficeXP__MEAAXPEAVCMFCRibbonSlider__HHHAEAK1_Z();
extern "C" void impl__GetRibbonStatusBarTextColor_CMFCVisualManager__UEAAKPEAVCMFCRibbonStatusBar___Z();
extern "C" void impl__GetRuntimeClass_CMFCVisualManagerWindows7__UEBAPEAUCRuntimeClass__XZ();
extern "C" void impl__GetShowAllMenuItemsHeight_CMFCVisualManager__UEAAHPEAVCDC__AEBVCSize___Z();
extern "C" void impl__GetSmartDockingBaseGuideColors_CMFCVisualManagerOfficeXP__MEAAXAEAK0_Z();
extern "C" void impl__GetSmartDockingHighlightToneColor_CMFCVisualManager__UEAAKXZ();
extern "C" void impl__GetStandardWindowsTheme_CMFCBaseVisualManager__UEAA_AW4WinXpTheme_1_XZ();
extern "C" void impl__GetStatusBarPaneTextColor_CMFCVisualManager__UEAAKPEAVCMFCStatusBar__PEAVCMFCStatusBarPaneInfo___Z();
extern "C" void impl__GetTabFrameColors_CMFCVisualManager__UEAAXPEBVCMFCBaseTabCtrl__AEAK11111AEAPEAVCBrush__2_Z();
extern "C" void impl__GetToolTipInfo_CMFCVisualManager__UEAAHAEAVCMFCToolTipInfo__I_Z();
extern "C" void impl__GetToolbarButtonTextColor_CMFCVisualManagerWindows__UEAAKPEAVCMFCToolBarButton__W4AFX_BUTTON_STATE_CMFCVisualManager___Z();
extern "C" void impl__GetToolbarDisabledTextColor_CMFCVisualManager__UEAAKXZ();
extern "C" void impl__GetWindowColor_CMFCVisualManagerOfficeXP__MEBAKXZ();
extern "C" void impl__IsDefaultWinXPPopupButton_CMFCVisualManagerWindows__UEBAHPEAVCMFCDesktopAlertWndButton___Z();
extern "C" void impl__IsHighlightWholeMenuItem_CMFCVisualManagerWindows7__UEAAHXZ();
extern "C" void impl__IsOwnerDrawMenuCheck_CMFCVisualManagerWindows7__UEAAHXZ();
extern "C" void impl__OnActivateApp_CMFCVisualManager__UEAAXPEAVCWnd__H_Z();
extern "C" void impl__OnDrawAutoHideButtonBorder_CMFCVisualManager__UEAAXPEAVCDC__VCRect__1PEAVCMFCAutoHideButton___Z();
extern "C" void impl__OnDrawBarGripper_CMFCVisualManagerWindows__UEAAXPEAVCDC__VCRect__HPEAVCBasePane___Z();
extern "C" void impl__OnDrawBrowseButton_CMFCVisualManagerWindows__UEAAHPEAVCDC__VCRect__PEAVCMFCEditBrowseCtrl__W4AFX_BUTTON_STATE_CMFCVisualManager__AEAK_Z();
extern "C" void impl__OnDrawButtonBorder_CMFCVisualManagerWindows7__UEAAXPEAVCDC__PEAVCMFCToolBarButton__VCRect__W4AFX_BUTTON_STATE_CMFCVisualManager___Z();
extern "C" void impl__OnDrawButtonSeparator_CMFCVisualManagerWindows__UEAAXPEAVCDC__PEAVCMFCToolBarButton__VCRect__W4AFX_BUTTON_STATE_CMFCVisualManager__H_Z();
extern "C" void impl__OnDrawCaptionBarBorder_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCCaptionBar__VCRect__KH_Z();
extern "C" void impl__OnDrawCaptionBarButtonBorder_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCCaptionBar__VCRect__HHHHH_Z();
extern "C" void impl__OnDrawCaptionBarInfoArea_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCCaptionBar__VCRect___Z();
extern "C" void impl__OnDrawCaptionButtonIcon_CMFCVisualManagerWindows__UEAAXPEAVCDC__PEAVCMFCCaptionButton__W4IMAGES_IDS_CMenuImages__HHVCPoint___Z();
extern "C" void impl__OnDrawCaptionButton_CMFCVisualManagerWindows__UEAAXPEAVCDC__PEAVCMFCCaptionButton__HHHHH_Z();
extern "C" void impl__OnDrawCheckBoxEx_CMFCVisualManagerWindows7__UEAAXPEAVCDC__VCRect__HHHH_Z();
extern "C" void impl__OnDrawCheckBox_CMFCVisualManager__UEAAXPEAVCDC__VCRect__HHH_Z();
extern "C" void impl__OnDrawComboBorder_CMFCVisualManagerWindows__UEAAXPEAVCDC__VCRect__HHHPEAVCMFCToolBarComboBoxButton___Z();
extern "C" void impl__OnDrawComboDropButton_CMFCVisualManagerWindows7__UEAAXPEAVCDC__VCRect__HHHPEAVCMFCToolBarComboBoxButton___Z();
extern "C" void impl__OnDrawControlBorder_CMFCVisualManagerWindows__UEAAXPEAVCWnd___Z();
extern "C" void impl__OnDrawDefaultRibbonImage_CMFCVisualManagerWindows7__UEAAXPEAVCDC__VCRect__HHH_Z();
extern "C" void impl__OnDrawEditBorder_CMFCVisualManagerWindows__UEAAXPEAVCDC__VCRect__HHPEAVCMFCToolBarEditBoxButton___Z();
extern "C" void impl__OnDrawExpandingBox_CMFCVisualManagerWindows__UEAAXPEAVCDC__VCRect__HK_Z();
extern "C" void impl__OnDrawFloatingToolbarBorder_CMFCVisualManagerWindows__UEAAXPEAVCDC__PEAVCMFCBaseToolBar__VCRect__2_Z();
extern "C" void impl__OnDrawHeaderCtrlBorder_CMFCVisualManagerWindows__UEAAXPEAVCMFCHeaderCtrl__PEAVCDC__AEAVCRect__HH_Z();
extern "C" void impl__OnDrawHeaderCtrlSortArrow_CMFCVisualManagerWindows__UEAAXPEAVCMFCHeaderCtrl__PEAVCDC__AEAVCRect__H_Z();
extern "C" void impl__OnDrawMenuArrowOnCustomizeList_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__VCRect__H_Z();
extern "C" void impl__OnDrawMenuBorder_CMFCVisualManagerWindows7__UEAAXPEAVCDC__PEAVCMFCPopupMenu__VCRect___Z();
extern "C" void impl__OnDrawMenuCheck_CMFCVisualManagerWindows7__UEAAXPEAVCDC__PEAVCMFCToolBarMenuButton__VCRect__HH_Z();
extern "C" void impl__OnDrawMenuItemButton_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCToolBarMenuButton__VCRect__HH_Z();
extern "C" void impl__OnDrawMenuLabel_CMFCVisualManagerWindows7__UEAAKPEAVCDC__VCRect___Z();
extern "C" void impl__OnDrawMenuResizeBar_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__VCRect__H_Z();
extern "C" void impl__OnDrawMenuScrollButton_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__VCRect__HHHH_Z();
extern "C" void impl__OnDrawMenuShadow_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__AEBVCRect__1HHHPEAVCBitmap__2H_Z();
extern "C" void impl__OnDrawMenuSystemButton_CMFCVisualManagerWindows__UEAAXPEAVCDC__VCRect__IIH_Z();
extern "C" void impl__OnDrawMiniFrameBorder_CMFCVisualManagerWindows__UEAAXPEAVCDC__PEAVCPaneFrameWnd__VCRect__2_Z();
extern "C" void impl__OnDrawOutlookBarSplitter_CMFCVisualManager__UEAAXPEAVCDC__VCRect___Z();
extern "C" void impl__OnDrawOutlookPageButtonBorder_CMFCVisualManagerWindows__UEAAXPEAVCDC__AEAVCRect__HH_Z();
extern "C" void impl__OnDrawPaneBorder_CMFCVisualManagerWindows__UEAAXPEAVCDC__PEAVCBasePane__AEAVCRect___Z();
extern "C" void impl__OnDrawPaneCaption_CMFCVisualManagerWindows__UEAAKPEAVCDC__PEAVCDockablePane__HVCRect__2_Z();
extern "C" void impl__OnDrawPaneDivider_CMFCVisualManager__UEAAXPEAVCDC__PEAVCPaneDivider__VCRect__H_Z();
extern "C" void impl__OnDrawPopupWindowBorder_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__VCRect___Z();
extern "C" void impl__OnDrawPopupWindowButtonBorder_CMFCVisualManagerWindows__UEAAXPEAVCDC__VCRect__PEAVCMFCDesktopAlertWndButton___Z();
extern "C" void impl__OnDrawPopupWindowCaption_CMFCVisualManagerOfficeXP__MEAAKPEAVCDC__VCRect__PEAVCMFCDesktopAlertWnd___Z();
extern "C" void impl__OnDrawPropertySheetListItem_CMFCVisualManagerOfficeXP__MEAAKPEAVCDC__PEAVCMFCPropertySheet__VCRect__HH_Z();
extern "C" void impl__OnDrawRadioButton_CMFCVisualManagerWindows7__UEAAXPEAVCDC__VCRect__HHHH_Z();
extern "C" void impl__OnDrawRibbonApplicationButton_CMFCVisualManagerWindows7__UEAAXPEAVCDC__PEAVCMFCRibbonButton___Z();
extern "C" void impl__OnDrawRibbonButtonBorder_CMFCVisualManagerWindows7__UEAAXPEAVCDC__PEAVCMFCRibbonButton___Z();
extern "C" void impl__OnDrawRibbonButtonsGroup_CMFCVisualManager__UEAAKPEAVCDC__PEAVCMFCRibbonButtonsGroup__VCRect___Z();
extern "C" void impl__OnDrawRibbonCaptionButton_CMFCVisualManagerWindows7__UEAAXPEAVCDC__PEAVCMFCRibbonCaptionButton___Z();
extern "C" void impl__OnDrawRibbonCaption_CMFCVisualManagerWindows7__UEAAXPEAVCDC__PEAVCMFCRibbonBar__VCRect__2_Z();
extern "C" void impl__OnDrawRibbonCategoryCaption_CMFCVisualManagerWindows7__UEAAKPEAVCDC__PEAVCMFCRibbonContextCaption___Z();
extern "C" void impl__OnDrawRibbonCategoryScroll_CMFCVisualManagerWindows7__UEAAXPEAVCDC__PEAVCRibbonCategoryScroll___Z();
extern "C" void impl__OnDrawRibbonCategoryTab_CMFCVisualManagerWindows7__UEAAKPEAVCDC__PEAVCMFCRibbonTab__H_Z();
extern "C" void impl__OnDrawRibbonCategory_CMFCVisualManagerWindows7__UEAAXPEAVCDC__PEAVCMFCRibbonCategory__VCRect___Z();
extern "C" void impl__OnDrawRibbonCheckBoxOnList_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonCheckBox__VCRect__HH_Z();
extern "C" void impl__OnDrawRibbonColorPaletteBox_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCRibbonColorButton__PEAVCMFCRibbonGalleryIcon__KVCRect__HHHHH_Z();
extern "C" void impl__OnDrawRibbonDefaultPaneButtonContext_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonButton___Z();
extern "C" void impl__OnDrawRibbonDefaultPaneButtonIndicator_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonButton__VCRect__HH_Z();
extern "C" void impl__OnDrawRibbonDefaultPaneButton_CMFCVisualManagerWindows7__UEAAXPEAVCDC__PEAVCMFCRibbonButton___Z();
extern "C" void impl__OnDrawRibbonGalleryBorder_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonGallery__VCRect___Z();
extern "C" void impl__OnDrawRibbonGalleryButton_CMFCVisualManagerWindows7__UEAAXPEAVCDC__PEAVCMFCRibbonGalleryIcon___Z();
extern "C" void impl__OnDrawRibbonKeyTip_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonBaseElement__VCRect__V__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z();
extern "C" void impl__OnDrawRibbonLabel_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonLabel__VCRect___Z();
extern "C" void impl__OnDrawRibbonLaunchButton_CMFCVisualManagerWindows7__UEAAXPEAVCDC__PEAVCMFCRibbonLaunchButton__PEAVCMFCRibbonPanel___Z();
extern "C" void impl__OnDrawRibbonMainPanelButtonBorder_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonButton___Z();
extern "C" void impl__OnDrawRibbonMainPanelFrame_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonMainPanel__VCRect___Z();
extern "C" void impl__OnDrawRibbonMenuCheckFrame_CMFCVisualManagerWindows7__UEAAXPEAVCDC__PEAVCMFCRibbonButton__VCRect___Z();
extern "C" void impl__OnDrawRibbonPanelCaption_CMFCVisualManagerWindows7__UEAAXPEAVCDC__PEAVCMFCRibbonPanel__VCRect___Z();
extern "C" void impl__OnDrawRibbonPanel_CMFCVisualManagerWindows7__UEAAKPEAVCDC__PEAVCMFCRibbonPanel__VCRect__2_Z();
extern "C" void impl__OnDrawRibbonProgressBar_CMFCVisualManagerWindows7__UEAAXPEAVCDC__PEAVCMFCRibbonProgressBar__VCRect__2H_Z();
extern "C" void impl__OnDrawRibbonQuickAccessToolBarSeparator_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCRibbonSeparator__VCRect___Z();
extern "C" void impl__OnDrawRibbonRecentFilesFrame_CMFCVisualManagerWindows7__UEAAXPEAVCDC__PEAVCMFCRibbonMainPanel__VCRect___Z();
extern "C" void impl__OnDrawRibbonSliderChannel_CMFCVisualManagerWindows7__UEAAXPEAVCDC__PEAVCMFCRibbonSlider__VCRect___Z();
extern "C" void impl__OnDrawRibbonSliderThumb_CMFCVisualManagerWindows7__UEAAXPEAVCDC__PEAVCMFCRibbonSlider__VCRect__HHH_Z();
extern "C" void impl__OnDrawRibbonSliderZoomButton_CMFCVisualManagerWindows7__UEAAXPEAVCDC__PEAVCMFCRibbonSlider__VCRect__HHHH_Z();
extern "C" void impl__OnDrawRibbonStatusBarPane_CMFCVisualManagerWindows7__UEAAKPEAVCDC__PEAVCMFCRibbonStatusBar__PEAVCMFCRibbonStatusBarPane___Z();
extern "C" void impl__OnDrawRibbonTabsFrame_CMFCVisualManagerWindows7__UEAAKPEAVCDC__PEAVCMFCRibbonBar__VCRect___Z();
extern "C" void impl__OnDrawScrollButtons_CMFCVisualManagerWindows__UEAAXPEAVCDC__AEBVCRect__HHH_Z();
extern "C" void impl__OnDrawSeparator_CMFCVisualManagerWindows__UEAAXPEAVCDC__PEAVCBasePane__VCRect__H_Z();
extern "C" void impl__OnDrawShowAllMenuItems_CMFCVisualManager__UEAAXPEAVCDC__VCRect__W4AFX_BUTTON_STATE_1__Z();
extern "C" void impl__OnDrawSpinButtons_CMFCVisualManagerWindows__UEAAXPEAVCDC__VCRect__HHPEAVCMFCSpinButtonCtrl___Z();
extern "C" void impl__OnDrawSplitterBorder_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCSplitterWndEx__VCRect___Z();
extern "C" void impl__OnDrawSplitterBox_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCSplitterWndEx__AEAVCRect___Z();
extern "C" void impl__OnDrawStatusBarPaneBorder_CMFCVisualManagerWindows__UEAAXPEAVCDC__PEAVCMFCStatusBar__VCRect__II_Z();
extern "C" void impl__OnDrawStatusBarProgress_CMFCVisualManagerWindows__UEAAXPEAVCDC__PEAVCMFCStatusBar__VCRect__HHKKKH_Z();
extern "C" void impl__OnDrawStatusBarSizeBox_CMFCVisualManagerWindows7__UEAAXPEAVCDC__PEAVCMFCStatusBar__VCRect___Z();
extern "C" void impl__OnDrawTabCloseButton_CMFCVisualManagerWindows__UEAAXPEAVCDC__VCRect__PEBVCMFCBaseTabCtrl__HHH_Z();
extern "C" void impl__OnDrawTabContent_CMFCVisualManager__UEAAXPEAVCDC__VCRect__HHPEBVCMFCBaseTabCtrl__K_Z();
extern "C" void impl__OnDrawTabResizeBar_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCBaseTabCtrl__HVCRect__PEAVCBrush__PEAVCPen___Z();
extern "C" void impl__OnDrawTab_CMFCVisualManagerWindows__UEAAXPEAVCDC__VCRect__HHPEBVCMFCBaseTabCtrl___Z();
extern "C" void impl__OnDrawTabsButtonBorder_CMFCVisualManagerWindows__UEAAXPEAVCDC__AEAVCRect__PEAVCMFCButton__IPEAVCMFCBaseTabCtrl___Z();
extern "C" void impl__OnDrawTask_CMFCVisualManagerWindows__UEAAXPEAVCDC__PEAVCMFCTasksPaneTask__PEAVCImageList__HH_Z();
extern "C" void impl__OnDrawTasksGroupAreaBorder_CMFCVisualManagerWindows__UEAAXPEAVCDC__VCRect__HH_Z();
extern "C" void impl__OnDrawTasksGroupCaption_CMFCVisualManagerWindows__UEAAXPEAVCDC__PEAVCMFCTasksPaneTaskGroup__HHH_Z();
extern "C" void impl__OnDrawTasksGroupIcon_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCTasksPaneTaskGroup__HHHH_Z();
extern "C" void impl__OnDrawTearOffCaption_CMFCVisualManagerWindows__UEAAXPEAVCDC__VCRect__H_Z();
extern "C" void impl__OnDrawToolBoxFrame_CMFCVisualManager__UEAAXPEAVCDC__AEBVCRect___Z();
extern "C" void impl__OnEraseMDIClientArea_CMFCVisualManager__UEAAHPEAVCDC__VCRect___Z();
extern "C" void impl__OnErasePopupWindowButton_CMFCVisualManagerWindows__UEAAXPEAVCDC__VCRect__PEAVCMFCDesktopAlertWndButton___Z();
extern "C" void impl__OnEraseTabsArea_CMFCVisualManagerWindows__UEAAXPEAVCDC__VCRect__PEBVCMFCBaseTabCtrl___Z();
extern "C" void impl__OnEraseTabsButton_CMFCVisualManagerWindows__UEAAXPEAVCDC__VCRect__PEAVCMFCButton__PEAVCMFCBaseTabCtrl___Z();
extern "C" void impl__OnEraseTabsFrame_CMFCVisualManagerWindows__UEAAHPEAVCDC__VCRect__PEBVCMFCBaseTabCtrl___Z();
extern "C" void impl__OnFillAutoHideButtonBackground_CMFCVisualManager__UEAAXPEAVCDC__VCRect__PEAVCMFCAutoHideButton___Z();
extern "C" void impl__OnFillBarBackground_CMFCVisualManagerWindows7__UEAAXPEAVCDC__PEAVCBasePane__VCRect__2H_Z();
extern "C" void impl__OnFillButtonInterior_CMFCVisualManagerWindows7__UEAAXPEAVCDC__PEAVCMFCToolBarButton__VCRect__W4AFX_BUTTON_STATE_CMFCVisualManager___Z();
extern "C" void impl__OnFillCaptionBarButton_CMFCVisualManagerOfficeXP__MEAAKPEAVCDC__PEAVCMFCCaptionBar__VCRect__HHHHH_Z();
extern "C" void impl__OnFillCommandsListBackground_CMFCVisualManagerWindows__UEAAKPEAVCDC__VCRect__H_Z();
extern "C" void impl__OnFillHeaderCtrlBackground_CMFCVisualManager__UEAAXPEAVCMFCHeaderCtrl__PEAVCDC__VCRect___Z();
extern "C" void impl__OnFillHighlightedArea_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__VCRect__PEAVCBrush__PEAVCMFCToolBarButton___Z();
extern "C" void impl__OnFillMenuImageRect_CMFCVisualManagerWindows7__UEAAXPEAVCDC__PEAVCMFCToolBarButton__VCRect__W4AFX_BUTTON_STATE_CMFCVisualManager___Z();
extern "C" void impl__OnFillMiniFrameCaption_CMFCVisualManagerWindows__UEAAKPEAVCDC__VCRect__PEAVCPaneFrameWnd__H_Z();
extern "C" void impl__OnFillOutlookBarCaption_CMFCVisualManager__UEAAXPEAVCDC__VCRect__AEAK_Z();
extern "C" void impl__OnFillOutlookPageButton_CMFCVisualManagerWindows__UEAAXPEAVCDC__AEBVCRect__HHAEAK_Z();
extern "C" void impl__OnFillPopupWindowBackground_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__VCRect___Z();
extern "C" void impl__OnFillRibbonButton_CMFCVisualManagerWindows7__UEAAKPEAVCDC__PEAVCMFCRibbonButton___Z();
extern "C" void impl__OnFillRibbonEdit_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonRichEditCtrl__VCRect__HHHAEAK33_Z();
extern "C" void impl__OnFillRibbonMainPanelButton_CMFCVisualManager__UEAAKPEAVCDC__PEAVCMFCRibbonButton___Z();
extern "C" void impl__OnFillRibbonMenuFrame_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCRibbonMainPanel__VCRect___Z();
extern "C" void impl__OnFillRibbonQuickAccessToolBarPopup_CMFCVisualManagerWindows7__UEAAXPEAVCDC__PEAVCMFCRibbonPanelMenuBar__VCRect___Z();
extern "C" void impl__OnFillSplitterBackground_CMFCVisualManager__UEAAXPEAVCDC__PEAVCSplitterWndEx__VCRect___Z();
extern "C" void impl__OnFillTab_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__VCRect__PEAVCBrush__HHPEBVCMFCBaseTabCtrl___Z();
extern "C" void impl__OnFillTasksGroupInterior_CMFCVisualManagerWindows__UEAAXPEAVCDC__VCRect__H_Z();
extern "C" void impl__OnFillTasksPaneBackground_CMFCVisualManagerWindows__UEAAXPEAVCDC__VCRect___Z();
extern "C" void impl__OnFillToolTip_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCToolTipCtrl__VCRect__AEAK3_Z();
extern "C" void impl__OnHighlightMenuItem_CMFCVisualManagerWindows7__UEAAXPEAVCDC__PEAVCMFCToolBarMenuButton__VCRect__AEAK_Z();
extern "C" void impl__OnHighlightQuickCustomizeMenuButton_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCToolBarMenuButton__VCRect___Z();
extern "C" void impl__OnHighlightRarelyUsedMenuItems_CMFCVisualManagerWindows__UEAAXPEAVCDC__VCRect___Z();
extern "C" void impl__OnNcActivate_CMFCVisualManagerWindows7__UEAAHPEAVCWnd__H_Z();
extern "C" void impl__OnNcPaint_CMFCVisualManagerWindows7__UEAAHPEAVCWnd__AEBVCObList__VCRect___Z();
extern "C" void impl__OnSetWindowRegion_CMFCVisualManager__UEAAHPEAVCWnd__VCSize___Z();
extern "C" void impl__OnUpdateSystemColors_CMFCVisualManagerWindows7__UEAAXXZ();
extern "C" void impl__RibbonCategoryColorToRGB_CMFCVisualManager__UEAAKW4AFX_RibbonCategoryColor___Z();
extern "C" void MS_ABI impl___1CMFCVisualManagerWindows7__UEAA_XZ(void*);
static void* MS_ABI CMFCVisualManagerWindows7_DeletingDtor(void* p, unsigned int flags) { impl___1CMFCVisualManagerWindows7__UEAA_XZ(p); if (flags & 1) ::operator delete(p); return p; }
extern void* const g_retailVft_CMFCVisualManagerWindows7[205] = {
    (void*)&impl__GetRuntimeClass_CMFCVisualManagerWindows7__UEBAPEAUCRuntimeClass__XZ,   // 0 +0x0 0x1bc2a0
    (void*)&CMFCVisualManagerWindows7_DeletingDtor,   // 1 +0x8 CMFCVisualManagerWindows7::~CMFCVisualManagerWindows7() [vector deleting]
    (void*)&vm27d0,   // 2 +0x10 inline RVA 0x27d0 void CObject::Serialize(CArchive &)
    (void*)&vm27d0,   // 3 +0x18 inline RVA 0x27d0 void CObject::AssertValid() const
    (void*)&vm27d0,   // 4 +0x20 inline RVA 0x27d0 void CObject::Dump(CDumpContext &) const
    (void*)&impl__DrawPushButton_CMFCBaseVisualManager__UEAAHPEAVCDC__VCRect__PEAVCMFCButton__I_Z,   // 5 +0x28 0x18fa40
    (void*)&impl__DrawStatusBarProgress_CMFCBaseVisualManager__UEAAHPEAVCDC__PEAVCMFCStatusBar__VCRect__HHKKKH_Z,   // 6 +0x30 0x18fb40
    (void*)&impl__DrawComboDropButton_CMFCBaseVisualManager__UEAAHPEAVCDC__VCRect__HHH_Z,   // 7 +0x38 0x18fd20
    (void*)&impl__DrawComboBorder_CMFCBaseVisualManager__UEAAHPEAVCDC__VCRect__HHH_Z,   // 8 +0x40 0x18fd90
    (void*)&impl__FillReBarPane_CMFCBaseVisualManager__UEAAXPEAVCDC__PEAVCBasePane__VCRect___Z,   // 9 +0x48 0x18fe40
    (void*)&impl__DrawCheckBox_CMFCBaseVisualManager__UEAAHPEAVCDC__VCRect__HHHH_Z,   // 10 +0x50 0x190010
    (void*)&impl__DrawRadioButton_CMFCBaseVisualManager__UEAAHPEAVCDC__VCRect__HHHH_Z,   // 11 +0x58 0x1900e0
    (void*)&impl__GetStandardWindowsTheme_CMFCBaseVisualManager__UEAA_AW4WinXpTheme_1_XZ,   // 12 +0x60 0x190180
    (void*)&vm190600,   // 13 +0x68 inline RVA 0x190600 BOOL CMFCVisualManagerWindows::IsWindowsThemingSupported() const
    (void*)&impl__OnUpdateSystemColors_CMFCVisualManagerWindows7__UEAAXXZ,   // 14 +0x70 0x1bd8a0
    (void*)&impl__OnFillBarBackground_CMFCVisualManagerWindows7__UEAAXPEAVCDC__PEAVCBasePane__VCRect__2H_Z,   // 15 +0x78 0x1c21d0
    (void*)&impl__OnDrawPaneBorder_CMFCVisualManagerWindows__UEAAXPEAVCDC__PEAVCBasePane__AEAVCRect___Z,   // 16 +0x80 0x1b94c0
    (void*)&impl__OnDrawMenuBorder_CMFCVisualManagerWindows7__UEAAXPEAVCDC__PEAVCMFCPopupMenu__VCRect___Z,   // 17 +0x88 0x1c0da0
    (void*)&impl__OnDrawMenuShadow_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__AEBVCRect__1HHHPEAVCBitmap__2H_Z,   // 18 +0x90 0x1aebf0
    (void*)&impl__OnDrawBarGripper_CMFCVisualManagerWindows__UEAAXPEAVCDC__VCRect__HPEAVCBasePane___Z,   // 19 +0x98 0x1b8e80
    (void*)&impl__OnDrawSeparator_CMFCVisualManagerWindows__UEAAXPEAVCDC__PEAVCBasePane__VCRect__H_Z,   // 20 +0xa0 0x1b9a90
    (void*)&impl__OnDrawMenuLabel_CMFCVisualManagerWindows7__UEAAKPEAVCDC__VCRect___Z,   // 21 +0xa8 0x1c4450
    (void*)&impl__OnDrawPaneCaption_CMFCVisualManagerWindows__UEAAKPEAVCDC__PEAVCDockablePane__HVCRect__2_Z,   // 22 +0xb0 0x1bc060
    (void*)&impl__OnDrawCaptionButton_CMFCVisualManagerWindows__UEAAXPEAVCDC__PEAVCMFCCaptionButton__HHHHH_Z,   // 23 +0xb8 0x1b9c40
    (void*)&impl__OnDrawMenuSystemButton_CMFCVisualManagerWindows__UEAAXPEAVCDC__VCRect__IIH_Z,   // 24 +0xc0 0x1ba030
    (void*)&impl__OnDrawStatusBarPaneBorder_CMFCVisualManagerWindows__UEAAXPEAVCDC__PEAVCMFCStatusBar__VCRect__II_Z,   // 25 +0xc8 0x1ba100
    (void*)&impl__GetStatusBarPaneTextColor_CMFCVisualManager__UEAAKPEAVCMFCStatusBar__PEAVCMFCStatusBarPaneInfo___Z,   // 26 +0xd0 0x18b870
    (void*)&impl__OnDrawStatusBarProgress_CMFCVisualManagerWindows__UEAAXPEAVCDC__PEAVCMFCStatusBar__VCRect__HHKKKH_Z,   // 27 +0xd8 0x196480
    (void*)&impl__OnDrawStatusBarSizeBox_CMFCVisualManagerWindows7__UEAAXPEAVCDC__PEAVCMFCStatusBar__VCRect___Z,   // 28 +0xe0 0x1c2310
    (void*)&impl__OnDrawComboDropButton_CMFCVisualManagerWindows7__UEAAXPEAVCDC__VCRect__HHHPEAVCMFCToolBarComboBoxButton___Z,   // 29 +0xe8 0x1c4310
    (void*)&impl__OnDrawComboBorder_CMFCVisualManagerWindows__UEAAXPEAVCDC__VCRect__HHHPEAVCMFCToolBarComboBoxButton___Z,   // 30 +0xf0 0x1ba2e0
    (void*)&impl__OnDrawEditBorder_CMFCVisualManagerWindows__UEAAXPEAVCDC__VCRect__HHPEAVCMFCToolBarEditBoxButton___Z,   // 31 +0xf8 0x1babe0
    (void*)&impl__OnDrawTearOffCaption_CMFCVisualManagerWindows__UEAAXPEAVCDC__VCRect__H_Z,   // 32 +0x100 0x1ba010
    (void*)&impl__OnDrawMenuResizeBar_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__VCRect__H_Z,   // 33 +0x108 0x1b0c50
    (void*)&impl__OnDrawMenuScrollButton_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__VCRect__HHHH_Z,   // 34 +0x110 0x1b0e30
    (void*)&impl__OnFillButtonInterior_CMFCVisualManagerWindows7__UEAAXPEAVCDC__PEAVCMFCToolBarButton__VCRect__W4AFX_BUTTON_STATE_CMFCVisualManager___Z,   // 35 +0x118 0x1c1fa0
    (void*)&impl__OnDrawButtonBorder_CMFCVisualManagerWindows7__UEAAXPEAVCDC__PEAVCMFCToolBarButton__VCRect__W4AFX_BUTTON_STATE_CMFCVisualManager___Z,   // 36 +0x120 0x1c2130
    (void*)&impl__OnDrawButtonSeparator_CMFCVisualManagerWindows__UEAAXPEAVCDC__PEAVCMFCToolBarButton__VCRect__W4AFX_BUTTON_STATE_CMFCVisualManager__H_Z,   // 37 +0x128 0x1b99f0
    (void*)&impl__OnHighlightMenuItem_CMFCVisualManagerWindows7__UEAAXPEAVCDC__PEAVCMFCToolBarMenuButton__VCRect__AEAK_Z,   // 38 +0x130 0x1c0ee0
    (void*)&impl__GetHighlightedMenuItemTextColor_CMFCVisualManagerWindows__UEAAKPEAVCMFCToolBarMenuButton___Z,   // 39 +0x138 0x1b9780
    (void*)&impl__IsHighlightWholeMenuItem_CMFCVisualManagerWindows7__UEAAHXZ,   // 40 +0x140 0x1bcf50
    (void*)&impl__GetMenuItemTextColor_CMFCVisualManager__UEAAKPEAVCMFCToolBarMenuButton__HH_Z,   // 41 +0x148 0x18b7c0
    (void*)&impl__OnHighlightRarelyUsedMenuItems_CMFCVisualManagerWindows__UEAAXPEAVCDC__VCRect___Z,   // 42 +0x150 0x1b97f0
    (void*)&impl__OnDrawMenuCheck_CMFCVisualManagerWindows7__UEAAXPEAVCDC__PEAVCMFCToolBarMenuButton__VCRect__HH_Z,   // 43 +0x158 0x1c0c30
    (void*)&impl__OnDrawMenuItemButton_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCToolBarMenuButton__VCRect__HH_Z,   // 44 +0x160 0x184f20
    (void*)&impl__OnFillMenuImageRect_CMFCVisualManagerWindows7__UEAAXPEAVCDC__PEAVCMFCToolBarButton__VCRect__W4AFX_BUTTON_STATE_CMFCVisualManager___Z,   // 45 +0x168 0x1c1f30
    (void*)&impl__IsOwnerDrawMenuCheck_CMFCVisualManagerWindows7__UEAAHXZ,   // 46 +0x170 0x1bcf40
    (void*)&impl__GetToolbarButtonTextColor_CMFCVisualManagerWindows__UEAAKPEAVCMFCToolBarButton__W4AFX_BUTTON_STATE_CMFCVisualManager___Z,   // 47 +0x178 0x1b9660
    (void*)&vm88a0,   // 48 +0x180 inline RVA 0x88a0 COLORREF CMFCVisualManager::GetToolbarDisabledColor() const
    (void*)&vm71e0,   // 49 +0x188 inline RVA 0x71e0 BOOL CMFCVisualManager::IsToolbarRoundShape(CMFCToolBar *)
    (void*)&vme190,   // 50 +0x190 inline RVA 0xe190 COLORREF CMFCVisualManagerOfficeXP::GetToolbarHighlightColor()
    (void*)&impl__GetToolbarDisabledTextColor_CMFCVisualManager__UEAAKXZ,   // 51 +0x198 0x184d30
    (void*)&vm71e0,   // 52 +0x1a0 inline RVA 0x71e0 int CMFCVisualManagerWindows::GetDockingPaneCaptionExtraHeight() const
    (void*)&impl__GetCaptionBarTextColor_CMFCVisualManager__UEAAKPEAVCMFCCaptionBar___Z,   // 53 +0x1a8 0x1885a0
    (void*)&impl__OnDrawCaptionBarInfoArea_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCCaptionBar__VCRect___Z,   // 54 +0x1b0 0x1b4b60
    (void*)&impl__OnDrawCaptionBarBorder_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCCaptionBar__VCRect__KH_Z,   // 55 +0x1b8 0x1885f0
    (void*)&impl__OnFillCaptionBarButton_CMFCVisualManagerOfficeXP__MEAAKPEAVCDC__PEAVCMFCCaptionBar__VCRect__HHHHH_Z,   // 56 +0x1c0 0x1b48f0
    (void*)&impl__OnDrawCaptionBarButtonBorder_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCCaptionBar__VCRect__HHHHH_Z,   // 57 +0x1c8 0x1b4a40
    (void*)&impl__OnFillOutlookPageButton_CMFCVisualManagerWindows__UEAAXPEAVCDC__AEBVCRect__HHAEAK_Z,   // 58 +0x1d0 0x1ba980
    (void*)&impl__OnDrawOutlookPageButtonBorder_CMFCVisualManagerWindows__UEAAXPEAVCDC__AEAVCRect__HH_Z,   // 59 +0x1d8 0x1baa50
    (void*)&impl__OnDrawOutlookBarSplitter_CMFCVisualManager__UEAAXPEAVCDC__VCRect___Z,   // 60 +0x1e0 0x18ae30
    (void*)&impl__OnFillOutlookBarCaption_CMFCVisualManager__UEAAXPEAVCDC__VCRect__AEAK_Z,   // 61 +0x1e8 0x18aee0
    (void*)&impl__OnEraseTabsArea_CMFCVisualManagerWindows__UEAAXPEAVCDC__VCRect__PEBVCMFCBaseTabCtrl___Z,   // 62 +0x1f0 0x1bbbe0
    (void*)&impl__OnDrawTab_CMFCVisualManagerWindows__UEAAXPEAVCDC__VCRect__HHPEBVCMFCBaseTabCtrl___Z,   // 63 +0x1f8 0x1bb8f0
    (void*)&impl__OnFillTab_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__VCRect__PEAVCBrush__HHPEBVCMFCBaseTabCtrl___Z,   // 64 +0x200 0x1b00f0
    (void*)&impl__OnDrawTabContent_CMFCVisualManager__UEAAXPEAVCDC__VCRect__HHPEBVCMFCBaseTabCtrl__K_Z,   // 65 +0x208 0x186c80
    (void*)&impl__OnDrawTabCloseButton_CMFCVisualManagerWindows__UEAAXPEAVCDC__VCRect__PEBVCMFCBaseTabCtrl__HHH_Z,   // 66 +0x210 0x1bbb20
    (void*)&impl__OnEraseTabsButton_CMFCVisualManagerWindows__UEAAXPEAVCDC__VCRect__PEAVCMFCButton__PEAVCMFCBaseTabCtrl___Z,   // 67 +0x218 0x1ba3d0
    (void*)&impl__OnDrawTabsButtonBorder_CMFCVisualManagerWindows__UEAAXPEAVCDC__AEAVCRect__PEAVCMFCButton__IPEAVCMFCBaseTabCtrl___Z,   // 68 +0x220 0x1ba5a0
    (void*)&impl__GetTabFrameColors_CMFCVisualManager__UEAAXPEBVCMFCBaseTabCtrl__AEAK11111AEAPEAVCBrush__2_Z,   // 69 +0x228 0x18a9d0
    (void*)&impl__OnEraseTabsFrame_CMFCVisualManagerWindows__UEAAHPEAVCDC__VCRect__PEBVCMFCBaseTabCtrl___Z,   // 70 +0x230 0x1bbd90
    (void*)&vm71e0,   // 71 +0x238 inline RVA 0x71e0 BOOL CMFCVisualManager::IsHighlightOneNoteTabs() const
    (void*)&vm1b8980,   // 72 +0x240 inline RVA 0x1b8980 BOOL CMFCVisualManagerWindows::AlwaysHighlight3DTabs() const
    (void*)&vm88a0,   // 73 +0x248 inline RVA 0x88a0 COLORREF CMFCVisualManager::GetTabTextColor(const CMFCBaseTabCtrl *, int, BOOL)
    (void*)&vm71e0,   // 74 +0x250 inline RVA 0x71e0 int CMFCVisualManager::GetTabHorzMargin(const CMFCBaseTabCtrl *)
    (void*)&impl__OnDrawTabResizeBar_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCBaseTabCtrl__HVCRect__PEAVCBrush__PEAVCPen___Z,   // 75 +0x258 0x187280
    (void*)&vm27d0,   // 76 +0x260 inline RVA 0x27d0 void CMFCVisualManager::AdjustTabTextRect(CRect &)
    (void*)&vm88a0,   // 77 +0x268 inline RVA 0x88a0 int CMFCVisualManager::GetMDITabsBordersSize()
    (void*)&vm88a0,   // 78 +0x270 inline RVA 0x88a0 int CMFCVisualManager::GetDockingTabsBordersSize()
    (void*)&vm3a60,   // 79 +0x278 inline RVA 0x3a60 BOOL CMFCVisualManager::IsDockingTabHasBorder()
    (void*)&impl__OnFillCommandsListBackground_CMFCVisualManagerWindows__UEAAKPEAVCDC__VCRect__H_Z,   // 80 +0x280 0x1b9ec0
    (void*)&impl__OnDrawMenuArrowOnCustomizeList_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__VCRect__H_Z,   // 81 +0x288 0x1b08c0
    (void*)&impl__GetButtonExtraBorder_CMFCVisualManagerWindows__UEBA_AVCSize__XZ,   // 82 +0x290 0x1baa70
    (void*)&impl__GetCaptionButtonExtraBorder_CMFCVisualManagerWindows__UEBA_AVCSize__XZ,   // 83 +0x298 0x1baa90
    (void*)&impl__OnFillMiniFrameCaption_CMFCVisualManagerWindows__UEAAKPEAVCDC__VCRect__PEAVCPaneFrameWnd__H_Z,   // 84 +0x2a0 0x1ba6a0
    (void*)&impl__OnDrawMiniFrameBorder_CMFCVisualManagerWindows__UEAAXPEAVCDC__PEAVCPaneFrameWnd__VCRect__2_Z,   // 85 +0x2a8 0x1ba700
    (void*)&impl__OnDrawFloatingToolbarBorder_CMFCVisualManagerWindows__UEAAXPEAVCDC__PEAVCMFCBaseToolBar__VCRect__2_Z,   // 86 +0x2b0 0x1ba840
    (void*)&impl__OnFillHeaderCtrlBackground_CMFCVisualManager__UEAAXPEAVCMFCHeaderCtrl__PEAVCDC__VCRect___Z,   // 87 +0x2b8 0x188c40
    (void*)&impl__OnDrawHeaderCtrlBorder_CMFCVisualManagerWindows__UEAAXPEAVCMFCHeaderCtrl__PEAVCDC__AEAVCRect__HH_Z,   // 88 +0x2c0 0x197450
    (void*)&impl__OnDrawHeaderCtrlSortArrow_CMFCVisualManagerWindows__UEAAXPEAVCMFCHeaderCtrl__PEAVCDC__AEAVCRect__H_Z,   // 89 +0x2c8 0x1baab0
    (void*)&impl__OnDrawPropertySheetListItem_CMFCVisualManagerOfficeXP__MEAAKPEAVCDC__PEAVCMFCPropertySheet__VCRect__HH_Z,   // 90 +0x2d0 0x1b4760
    (void*)&impl__OnFillTasksPaneBackground_CMFCVisualManagerWindows__UEAAXPEAVCDC__VCRect___Z,   // 91 +0x2d8 0x1baca0
    (void*)&impl__OnDrawTasksGroupCaption_CMFCVisualManagerWindows__UEAAXPEAVCDC__PEAVCMFCTasksPaneTaskGroup__HHH_Z,   // 92 +0x2e0 0x1bacf0
    (void*)&impl__OnDrawTasksGroupIcon_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCTasksPaneTaskGroup__HHHH_Z,   // 93 +0x2e8 0x189520
    (void*)&impl__OnFillTasksGroupInterior_CMFCVisualManagerWindows__UEAAXPEAVCDC__VCRect__H_Z,   // 94 +0x2f0 0x1bb100
    (void*)&impl__OnDrawTasksGroupAreaBorder_CMFCVisualManagerWindows__UEAAXPEAVCDC__VCRect__HH_Z,   // 95 +0x2f8 0x1bb180
    (void*)&impl__OnDrawTask_CMFCVisualManagerWindows__UEAAXPEAVCDC__PEAVCMFCTasksPaneTask__PEAVCImageList__HH_Z,   // 96 +0x300 0x1bb220
    (void*)&impl__OnDrawScrollButtons_CMFCVisualManagerWindows__UEAAXPEAVCDC__AEBVCRect__HHH_Z,   // 97 +0x308 0x189b00
    (void*)&impl__OnDrawToolBoxFrame_CMFCVisualManager__UEAAXPEAVCDC__AEBVCRect___Z,   // 98 +0x310 0x189c50
    (void*)&impl__OnDrawPaneDivider_CMFCVisualManager__UEAAXPEAVCDC__PEAVCPaneDivider__VCRect__H_Z,   // 99 +0x318 0x189cd0
    (void*)&impl__OnDrawExpandingBox_CMFCVisualManagerWindows__UEAAXPEAVCDC__VCRect__HK_Z,   // 100 +0x320 0x1970f0
    (void*)&impl__GetPropertyGridGroupColor_CMFCVisualManagerOfficeXP__MEAAKPEAVCMFCPropertyGridCtrl___Z,   // 101 +0x328 0x1b34e0
    (void*)&impl__GetPropertyGridGroupTextColor_CMFCVisualManagerOfficeXP__MEAAKPEAVCMFCPropertyGridCtrl___Z,   // 102 +0x330 0x1b3590
    (void*)&impl__OnDrawSplitterBorder_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCSplitterWndEx__VCRect___Z,   // 103 +0x338 0x1b2ea0
    (void*)&impl__OnDrawSplitterBox_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCSplitterWndEx__AEAVCRect___Z,   // 104 +0x340 0x1b2f90
    (void*)&impl__OnFillSplitterBackground_CMFCVisualManager__UEAAXPEAVCDC__PEAVCSplitterWndEx__VCRect___Z,   // 105 +0x348 0x189fe0
    (void*)&impl__OnDrawCheckBox_CMFCVisualManager__UEAAXPEAVCDC__VCRect__HHH_Z,   // 106 +0x350 0x18a030
    (void*)&impl__OnDrawCheckBoxEx_CMFCVisualManagerWindows7__UEAAXPEAVCDC__VCRect__HHHH_Z,   // 107 +0x358 0x1c2d40
    (void*)&impl__OnDrawControlBorder_CMFCVisualManagerWindows__UEAAXPEAVCWnd___Z,   // 108 +0x360 0x196fa0
    (void*)&vm71e0,   // 109 +0x368 inline RVA 0x71e0 BOOL CMFCVisualManager::HasOverlappedAutoHideButtons() const
    (void*)&impl__OnFillAutoHideButtonBackground_CMFCVisualManager__UEAAXPEAVCDC__VCRect__PEAVCMFCAutoHideButton___Z,   // 110 +0x370 0x185680
    (void*)&impl__OnDrawAutoHideButtonBorder_CMFCVisualManager__UEAAXPEAVCDC__VCRect__1PEAVCMFCAutoHideButton___Z,   // 111 +0x378 0x18ad00
    (void*)&impl__GetAutoHideButtonTextColor_CMFCVisualManagerOfficeXP__MEAAKPEAVCMFCAutoHideButton___Z,   // 112 +0x380 0x1b31d0
    (void*)&impl__OnDrawBrowseButton_CMFCVisualManagerWindows__UEAAHPEAVCDC__VCRect__PEAVCMFCEditBrowseCtrl__W4AFX_BUTTON_STATE_CMFCVisualManager__AEAK_Z,   // 113 +0x388 0x1bb670
    (void*)&impl__OnDrawSpinButtons_CMFCVisualManagerWindows__UEAAXPEAVCDC__VCRect__HHPEAVCMFCSpinButtonCtrl___Z,   // 114 +0x390 0x1bb740
    (void*)&vm190620,   // 115 +0x398 inline RVA 0x190620 BOOL CMFCVisualManagerWindows::DrawPushButtonWinXP(CDC *, CRect, CMFCButton *, UINT)
    (void*)&vm190650,   // 116 +0x3a0 inline RVA 0x190650 BOOL CMFCVisualManagerWindows::DrawComboDropButtonWinXP(CDC *, CRect, BOOL, BOOL, BOOL)
    (void*)&vm190690,   // 117 +0x3a8 inline RVA 0x190690 BOOL CMFCVisualManagerWindows::DrawComboBorderWinXP(CDC *, CRect, BOOL, BOOL, BOOL)
    (void*)&impl__GetSmartDockingBaseGuideColors_CMFCVisualManagerOfficeXP__MEAAXAEAK0_Z,   // 118 +0x3b0 0x1b3200
    (void*)&impl__GetSmartDockingHighlightToneColor_CMFCVisualManager__UEAAKXZ,   // 119 +0x3b8 0x18b0f0
    (void*)&vm3a60,   // 120 +0x3c0 inline RVA 0x3a60 AFX_SMARTDOCK_THEME CMFCVisualManager::GetSmartDockingTheme()
    (void*)&impl__OnFillPopupWindowBackground_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__VCRect___Z,   // 121 +0x3c8 0x1b34b0
    (void*)&impl__OnDrawPopupWindowBorder_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__VCRect___Z,   // 122 +0x3d0 0x1b32c0
    (void*)&impl__OnDrawPopupWindowCaption_CMFCVisualManagerOfficeXP__MEAAKPEAVCDC__VCRect__PEAVCMFCDesktopAlertWnd___Z,   // 123 +0x3d8 0x1b3330
    (void*)&impl__OnErasePopupWindowButton_CMFCVisualManagerWindows__UEAAXPEAVCDC__VCRect__PEAVCMFCDesktopAlertWndButton___Z,   // 124 +0x3e0 0x1bbe30
    (void*)&impl__OnDrawPopupWindowButtonBorder_CMFCVisualManagerWindows__UEAAXPEAVCDC__VCRect__PEAVCMFCDesktopAlertWndButton___Z,   // 125 +0x3e8 0x1bbf10
    (void*)&impl__IsDefaultWinXPPopupButton_CMFCVisualManagerWindows__UEBAHPEAVCMFCDesktopAlertWndButton___Z,   // 126 +0x3f0 0x1bc040
    (void*)&vm71e0,   // 127 +0x3f8 inline RVA 0x71e0 BOOL CMFCVisualManager::IsOwnerDrawCaption()
    (void*)&impl__OnSetWindowRegion_CMFCVisualManager__UEAAHPEAVCWnd__VCSize___Z,   // 128 +0x400 0x18ede0
    (void*)&impl__OnActivateApp_CMFCVisualManager__UEAAXPEAVCWnd__H_Z,   // 129 +0x408 0x27d0
    (void*)&impl__OnNcPaint_CMFCVisualManagerWindows7__UEAAHPEAVCWnd__AEBVCObList__VCRect___Z,   // 130 +0x410 0x1c4760
    (void*)&impl__OnNcActivate_CMFCVisualManagerWindows7__UEAAHPEAVCWnd__H_Z,   // 131 +0x418 0x1c45f0
    (void*)&impl__GetNcBtnSize_CMFCVisualManager__UEBA_AVCSize__H_Z,   // 132 +0x420 0x88e0
    (void*)&impl__OnDrawRibbonTabsFrame_CMFCVisualManagerWindows7__UEAAKPEAVCDC__PEAVCMFCRibbonBar__VCRect___Z,   // 133 +0x428 0x88a0
    (void*)&impl__OnDrawRibbonApplicationButton_CMFCVisualManagerWindows7__UEAAXPEAVCDC__PEAVCMFCRibbonButton___Z,   // 134 +0x430 0x1c2c40
    (void*)&impl__OnDrawRibbonCategory_CMFCVisualManagerWindows7__UEAAXPEAVCDC__PEAVCMFCRibbonCategory__VCRect___Z,   // 135 +0x438 0x1c1960
    (void*)&impl__OnDrawRibbonCategoryTab_CMFCVisualManagerWindows7__UEAAKPEAVCDC__PEAVCMFCRibbonTab__H_Z,   // 136 +0x440 0x1c1ca0
    (void*)&impl__OnDrawRibbonCategoryScroll_CMFCVisualManagerWindows7__UEAAXPEAVCDC__PEAVCRibbonCategoryScroll___Z,   // 137 +0x448 0x1c1b50
    (void*)&impl__OnDrawRibbonPanel_CMFCVisualManagerWindows7__UEAAKPEAVCDC__PEAVCMFCRibbonPanel__VCRect__2_Z,   // 138 +0x450 0x1c15b0
    (void*)&impl__OnDrawRibbonPanelCaption_CMFCVisualManagerWindows7__UEAAXPEAVCDC__PEAVCMFCRibbonPanel__VCRect___Z,   // 139 +0x458 0x1c1800
    (void*)&impl__OnDrawRibbonLaunchButton_CMFCVisualManagerWindows7__UEAAXPEAVCDC__PEAVCMFCRibbonLaunchButton__PEAVCMFCRibbonPanel___Z,   // 140 +0x460 0x1c2f50
    (void*)&impl__OnDrawRibbonDefaultPaneButton_CMFCVisualManagerWindows7__UEAAXPEAVCDC__PEAVCMFCRibbonButton___Z,   // 141 +0x468 0x1c4050
    (void*)&impl__OnDrawRibbonDefaultPaneButtonContext_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonButton___Z,   // 142 +0x470 0x18ce50
    (void*)&impl__OnDrawRibbonDefaultPaneButtonIndicator_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonButton__VCRect__HH_Z,   // 143 +0x478 0x18cf30
    (void*)&impl__OnFillRibbonButton_CMFCVisualManagerWindows7__UEAAKPEAVCDC__PEAVCMFCRibbonButton___Z,   // 144 +0x480 0x1c31d0
    (void*)&impl__OnFillRibbonEdit_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonRichEditCtrl__VCRect__HHHAEAK33_Z,   // 145 +0x488 0x18d3e0
    (void*)&impl__OnDrawRibbonButtonBorder_CMFCVisualManagerWindows7__UEAAXPEAVCDC__PEAVCMFCRibbonButton___Z,   // 146 +0x490 0x1c2e10
    (void*)&impl__OnDrawRibbonMenuCheckFrame_CMFCVisualManagerWindows7__UEAAXPEAVCDC__PEAVCMFCRibbonButton__VCRect___Z,   // 147 +0x498 0x1c3e60
    (void*)&impl__OnFillRibbonMainPanelButton_CMFCVisualManager__UEAAKPEAVCDC__PEAVCMFCRibbonButton___Z,   // 148 +0x4a0 0x18d3a0
    (void*)&impl__OnDrawRibbonMainPanelButtonBorder_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonButton___Z,   // 149 +0x4a8 0x18d3c0
    (void*)&impl__OnDrawRibbonCaption_CMFCVisualManagerWindows7__UEAAXPEAVCDC__PEAVCMFCRibbonBar__VCRect__2_Z,   // 150 +0x4b0 0x1c0fa0
    (void*)&vm1bc260,   // 151 +0x4b8 inline RVA 0x1bc260 int CMFCVisualManagerWindows7::GetRibbonQuickAccessToolBarChevronOffset()
    (void*)&vm71e0,   // 152 +0x4c0 inline RVA 0x71e0 int CMFCVisualManagerWindows7::GetRibbonQuickAccessToolBarRightMargin()
    (void*)&vm183f90,   // 153 +0x4c8 inline RVA 0x183f90 COLORREF CMFCVisualManager::GetRibbonQuickAccessToolBarTextColor(BOOL)
    (void*)&impl__OnDrawRibbonCaptionButton_CMFCVisualManagerWindows7__UEAAXPEAVCDC__PEAVCMFCRibbonCaptionButton___Z,   // 154 +0x4d0 0x1c1470
    (void*)&impl__OnDrawRibbonButtonsGroup_CMFCVisualManager__UEAAKPEAVCDC__PEAVCMFCRibbonButtonsGroup__VCRect___Z,   // 155 +0x4d8 0x88a0
    (void*)&impl__OnDrawDefaultRibbonImage_CMFCVisualManagerWindows7__UEAAXPEAVCDC__VCRect__HHH_Z,   // 156 +0x4e0 0x1c2b90
    (void*)&impl__OnDrawRibbonMainPanelFrame_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonMainPanel__VCRect___Z,   // 157 +0x4e8 0x18d990
    (void*)&impl__OnFillRibbonMenuFrame_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCRibbonMainPanel__VCRect___Z,   // 158 +0x4f0 0x1b40b0
    (void*)&impl__OnDrawRibbonRecentFilesFrame_CMFCVisualManagerWindows7__UEAAXPEAVCDC__PEAVCMFCRibbonMainPanel__VCRect___Z,   // 159 +0x4f8 0x1c4230
    (void*)&impl__OnDrawRibbonLabel_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonLabel__VCRect___Z,   // 160 +0x500 0x27d0
    (void*)&impl__OnDrawRibbonGalleryButton_CMFCVisualManagerWindows7__UEAAXPEAVCDC__PEAVCMFCRibbonGalleryIcon___Z,   // 161 +0x508 0x1c2390
    (void*)&impl__OnDrawRibbonGalleryBorder_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonGallery__VCRect___Z,   // 162 +0x510 0x18dbe0
    (void*)&impl__RibbonCategoryColorToRGB_CMFCVisualManager__UEAAKW4AFX_RibbonCategoryColor___Z,   // 163 +0x518 0x18dc60
    (void*)&impl__OnDrawRibbonCategoryCaption_CMFCVisualManagerWindows7__UEAAKPEAVCDC__PEAVCMFCRibbonContextCaption___Z,   // 164 +0x520 0x1c24a0
    (void*)&impl__OnDrawRibbonStatusBarPane_CMFCVisualManagerWindows7__UEAAKPEAVCDC__PEAVCMFCRibbonStatusBar__PEAVCMFCRibbonStatusBarPane___Z,   // 165 +0x528 0x1c25b0
    (void*)&impl__GetRibbonSliderColors_CMFCVisualManagerOfficeXP__MEAAXPEAVCMFCRibbonSlider__HHHAEAK1_Z,   // 166 +0x530 0x1b4360
    (void*)&impl__OnDrawRibbonSliderZoomButton_CMFCVisualManagerWindows7__UEAAXPEAVCDC__PEAVCMFCRibbonSlider__VCRect__HHHH_Z,   // 167 +0x538 0x1c26f0
    (void*)&impl__OnDrawRibbonSliderChannel_CMFCVisualManagerWindows7__UEAAXPEAVCDC__PEAVCMFCRibbonSlider__VCRect___Z,   // 168 +0x540 0x1c2890
    (void*)&impl__OnDrawRibbonSliderThumb_CMFCVisualManagerWindows7__UEAAXPEAVCDC__PEAVCMFCRibbonSlider__VCRect__HHH_Z,   // 169 +0x548 0x1c2900
    (void*)&impl__OnDrawRibbonProgressBar_CMFCVisualManagerWindows7__UEAAXPEAVCDC__PEAVCMFCRibbonProgressBar__VCRect__2H_Z,   // 170 +0x550 0x1c29b0
    (void*)&impl__OnFillRibbonQuickAccessToolBarPopup_CMFCVisualManagerWindows7__UEAAXPEAVCDC__PEAVCMFCRibbonPanelMenuBar__VCRect___Z,   // 171 +0x558 0x1c3ed0
    (void*)&impl__GetRibbonPopupBorderSize_CMFCVisualManagerWindows7__UEBAHPEBVCMFCRibbonPanelMenu___Z,   // 172 +0x560 0x1c3f50
    (void*)&impl__OnDrawRibbonQuickAccessToolBarSeparator_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCRibbonSeparator__VCRect___Z,   // 173 +0x568 0x1b4440
    (void*)&vm71e0,   // 174 +0x570 inline RVA 0x71e0 BOOL CMFCVisualManager::IsLayeredRibbonKeyTip() const
    (void*)&impl__OnDrawRibbonKeyTip_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonBaseElement__VCRect__V__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z,   // 175 +0x578 0x18e790
    (void*)&impl__OnDrawRibbonCheckBoxOnList_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCRibbonCheckBox__VCRect__HH_Z,   // 176 +0x580 0x18e990
    (void*)&impl__GetRibbonHyperlinkTextColor_CMFCVisualManager__UEAAKPEAVCMFCRibbonLinkCtrl___Z,   // 177 +0x588 0x18ea20
    (void*)&impl__GetRibbonStatusBarTextColor_CMFCVisualManager__UEAAKPEAVCMFCRibbonStatusBar___Z,   // 178 +0x590 0x18ae00
    (void*)&impl__GetRibbonEditBackgroundColor_CMFCVisualManagerWindows7__UEAAKPEAVCMFCRibbonRichEditCtrl__HHH_Z,   // 179 +0x598 0x1c4540
    (void*)&impl__OnDrawRibbonColorPaletteBox_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCRibbonColorButton__PEAVCMFCRibbonGalleryIcon__KVCRect__HHHHH_Z,   // 180 +0x5a0 0x1b4510
    (void*)&impl__DrawTextOnGlass_CMFCVisualManager__UEAAHPEAVCDC__V__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__VCRect__KHK_Z,   // 181 +0x5a8 0x18f1d0
    (void*)&impl__OnEraseMDIClientArea_CMFCVisualManager__UEAAHPEAVCDC__VCRect___Z,   // 182 +0x5b0 0x71e0
    (void*)&impl__GetToolTipInfo_CMFCVisualManager__UEAAHAEAVCMFCToolTipInfo__I_Z,   // 183 +0x5b8 0x18f0c0
    (void*)&impl__OnFillToolTip_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCToolTipCtrl__VCRect__AEAK3_Z,   // 184 +0x5c0 0x18f100
    (void*)&vm5da20,   // 185 +0x5c8 inline RVA 0x5da20 int CMFCVisualManagerOfficeXP::GetMenuImageMargin() const
    (void*)&vm1b8950,   // 186 +0x5d0 inline RVA 0x1b8950 int CMFCVisualManagerWindows::GetPopupMenuGap() const
    (void*)&vm183fc0,   // 187 +0x5d8 inline RVA 0x183fc0 CRect CMFCVisualManager::GetMenuImageFrameOffset() const
    (void*)&vmf3790,   // 188 +0x5e0 inline RVA 0xf3790 int CMFCVisualManager::GetToolBarCustomizeButtonMargin() const
    (void*)&vm3a60,   // 189 +0x5e8 inline RVA 0x3a60 BOOL CMFCVisualManager::IsOffsetPressedButton() const
    (void*)&vm1b8990,   // 190 +0x5f0 inline RVA 0x1b8990 BOOL CMFCVisualManagerWindows::IsOfficeXPStyleMenus() const
    (void*)&vm183fb0,   // 191 +0x5f8 inline RVA 0x183fb0 int CMFCVisualManager::GetPopupMenuBorderSize() const
    (void*)&impl__GetShowAllMenuItemsHeight_CMFCVisualManager__UEAAHPEAVCDC__AEBVCSize___Z,   // 192 +0x600 0x18a9b0
    (void*)&impl__OnDrawShowAllMenuItems_CMFCVisualManager__UEAAXPEAVCDC__VCRect__W4AFX_BUTTON_STATE_1__Z,   // 193 +0x608 0x18a980
    (void*)&impl__OnHighlightQuickCustomizeMenuButton_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCToolBarMenuButton__VCRect___Z,   // 194 +0x610 0x1afba0
    (void*)&impl__OnDrawCaptionButtonIcon_CMFCVisualManagerWindows__UEAAXPEAVCDC__PEAVCMFCCaptionButton__W4IMAGES_IDS_CMenuImages__HHVCPoint___Z,   // 195 +0x618 0x1b9e60
    (void*)&impl__CreateGripperBrush_CMFCVisualManagerOfficeXP__MEAAXXZ,   // 196 +0x620 0x1b0f90
    (void*)&impl__ExtendMenuButton_CMFCVisualManagerOfficeXP__MEAAXPEAVCMFCToolBarMenuButton__AEAVCRect___Z,   // 197 +0x628 0x1b10d0
    (void*)&impl__GetWindowColor_CMFCVisualManagerOfficeXP__MEBAKXZ,   // 198 +0x630 0x1b31a0
    (void*)&impl__OnFillHighlightedArea_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__VCRect__PEAVCBrush__PEAVCMFCToolBarButton___Z,   // 199 +0x638 0x1b2e00
    (void*)&impl__DrawSeparator_CMFCVisualManagerWindows7__UEAAXPEAVCDC__AEBVCRect__AEAVCPen__2H_Z,   // 200 +0x640 0x1a3d70
    (void*)&impl__DrawNcBtn_CMFCVisualManagerWindows7__UEAAXPEAVCDC__AEBVCRect__IW4AFX_BUTTON_STATE_CMFCVisualManager__HHH_Z,   // 201 +0x648 0x1bcf80
    (void*)&impl__DrawNcText_CMFCVisualManagerWindows7__UEAAXPEAVCDC__AEAVCRect__AEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__HHHHHK_Z,   // 202 +0x650 0x1bd190
    (void*)&impl__CleanUp_CMFCVisualManagerWindows7__UEAAXXZ,   // 203 +0x658 0x1bd3a0
    (void*)&impl__OnDrawRadioButton_CMFCVisualManagerWindows7__UEAAXPEAVCDC__VCRect__HHHH_Z,   // 204 +0x660 0x1c2dc0
};

// Retail vftable of CMFCControlRenderer: mfc140u RVA 0x2e30b0, 13 slots.
extern "C" void impl__CleanUp_CMFCControlRenderer__UEAAXXZ();
extern "C" void impl__Create_CMFCControlRenderer__UEAAHAEBVCMFCControlRendererInfo__H_Z();
extern "C" void impl__DrawFrame_CMFCControlRenderer__UEAAXPEAVCDC__VCRect__IE_Z();
extern "C" void impl__Draw_CMFCControlRenderer__UEAAXPEAVCDC__VCRect__IE_Z();
extern "C" void impl__FillInterior_CMFCControlRenderer__UEAAXPEAVCDC__VCRect__IE_Z();
extern "C" void impl__FillInterior_CMFCControlRenderer__UEAAXPEAVCDC__VCRect__W4ImageAlignHorz_CMFCToolBarImages__W4ImageAlignVert_5_IE_Z();
extern "C" void impl__GetRuntimeClass_CMFCControlRenderer__UEBAPEAUCRuntimeClass__XZ();
extern "C" void impl__Mirror_CMFCControlRenderer__UEAAXXZ();
extern "C" void impl__OnSysColorChange_CMFCControlRenderer__UEAAXXZ();
extern "C" void MS_ABI impl___1CMFCControlRenderer__UEAA_XZ(void*);
static void* MS_ABI CMFCControlRenderer_DeletingDtor(void* p, unsigned int flags) { impl___1CMFCControlRenderer__UEAA_XZ(p); if (flags & 1) ::operator delete(p); return p; }
extern void* const g_retailVft_CMFCControlRenderer[13] = {
    (void*)&impl__GetRuntimeClass_CMFCControlRenderer__UEBAPEAUCRuntimeClass__XZ,   // 0 +0x0 0x320b0
    (void*)&CMFCControlRenderer_DeletingDtor,   // 1 +0x8 CMFCControlRenderer::~CMFCControlRenderer() [vector deleting]
    (void*)&vm27d0,   // 2 +0x10 inline RVA 0x27d0 void CObject::Serialize(CArchive &)
    (void*)&vm27d0,   // 3 +0x18 inline RVA 0x27d0 void CObject::AssertValid() const
    (void*)&vm27d0,   // 4 +0x20 inline RVA 0x27d0 void CObject::Dump(CDumpContext &) const
    (void*)&impl__Create_CMFCControlRenderer__UEAAHAEBVCMFCControlRendererInfo__H_Z,   // 5 +0x28 0x32190
    (void*)&impl__Draw_CMFCControlRenderer__UEAAXPEAVCDC__VCRect__IE_Z,   // 6 +0x30 0x32480
    (void*)&impl__DrawFrame_CMFCControlRenderer__UEAAXPEAVCDC__VCRect__IE_Z,   // 7 +0x38 0x32520
    (void*)&impl__FillInterior_CMFCControlRenderer__UEAAXPEAVCDC__VCRect__W4ImageAlignHorz_CMFCToolBarImages__W4ImageAlignVert_5_IE_Z,   // 8 +0x40 0x32a60
    (void*)&impl__FillInterior_CMFCControlRenderer__UEAAXPEAVCDC__VCRect__IE_Z,   // 9 +0x48 0x32b90
    (void*)&impl__OnSysColorChange_CMFCControlRenderer__UEAAXXZ,   // 10 +0x50 0x32be0
    (void*)&impl__Mirror_CMFCControlRenderer__UEAAXXZ,   // 11 +0x58 0x323c0
    (void*)&impl__CleanUp_CMFCControlRenderer__UEAAXXZ,   // 12 +0x60 0x323f0
};

// Retail vftable of CAnimationVariable: mfc140u RVA 0x2dae28, 2 slots.
extern "C" void impl__Create_CAnimationVariable__UEAAHPEAUIUIAnimationManager___Z();
extern "C" void MS_ABI impl___1CAnimationVariable__UEAA_XZ(void*);
static void* MS_ABI CAnimationVariable_DeletingDtor(void* p, unsigned int flags) { impl___1CAnimationVariable__UEAA_XZ(p); if (flags & 1) ::operator delete(p); return p; }
extern void* const g_retailVft_CAnimationVariable[2] = {
    (void*)&CAnimationVariable_DeletingDtor,   // 0 +0x0 CAnimationVariable::~CAnimationVariable() [vector deleting]
    (void*)&impl__Create_CAnimationVariable__UEAAHPEAUIUIAnimationManager___Z,   // 1 +0x8 0x3d10
};
