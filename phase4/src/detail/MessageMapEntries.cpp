// Message maps of the library's window classes: which exported function
// handles which message. The entries are in the order of the original maps.
//
// A handler is an exported function that takes the object as its first
// argument, which is the calling convention of a member function. AFX_PMSG
// cannot name such a function, so the tables here store a plain pointer in the
// place of the member function pointer.

#include "detail/MessageMapEntries.h"
#include "openmfc/afxmfc.h"
#include "openmfc/afxdb.h"

extern "C" {
void PrintSetup();
void impl__CreateDocumentWindow_CMDIFrameWndEx__UEAAPEAVCMDIChildWndEx__PEB_WPEAVCObject___Z();
void impl__HandleInitDialog_CBasePane__IEAA_J_K_J_Z();
void impl__HandleInitDialog_CPaneDialog__QEAA_J_K_J_Z();
void impl__OShowTooltipsWithKeys_CMFCToolBarsOptionsPropertyPage__IEAAXXZ();
void impl__OnActivateApp_CFrameWndEx__QEAAXHK_Z();
void impl__OnActivateApp_CMDIFrameWndEx__IEAAXHK_Z();
void impl__OnActivate_CFrameWndEx__QEAAXIPEAVCWnd__H_Z();
void impl__OnActivate_CMDIFrameWndEx__IEAAXIPEAVCWnd__H_Z();
void impl__OnActivate_CMFCPropertyPage__IEAAXIPEAVCWnd__H_Z();
void impl__OnActivate_CMFCWindowsManagerDialog__IEAAXXZ();
void impl__OnAdd_CMFCRibbonCustomizePropertyPage__IEAAXXZ();
void impl__OnAfterActivatePage_CMFCPropertySheet__IEAA_J_K_J_Z();
void impl__OnAfterTaskbarActivate_CMDIFrameWndEx__IEAA_J_K_J_Z();
void impl__OnAppExit_CWinApp__IEAAXXZ();
void impl__OnAssign_CMFCRibbonKeyboardCustomizeDialog__IEAAXXZ();
void impl__OnAssign_CMFCToolBarsKeyboardPropertyPage__IEAAXXZ();
void impl__OnBack_CMFCTasksPane__IEAAXXZ();
void impl__OnCancelMode_CMFCEditBrowseCtrl__IEAAXXZ();
void impl__OnCancelMode_CMFCHeaderCtrl__IEAAXXZ();
void impl__OnCancelMode_CMFCOutlookBarTabCtrl__IEAAXXZ();
void impl__OnCancelMode_CMFCPropertyGridCtrl__IEAAXXZ();
void impl__OnCancelMode_CMFCRibbonBar__IEAAXXZ();
void impl__OnCancelMode_CMFCSpinButtonCtrl__IEAAXXZ();
void impl__OnCancelMode_CMFCTasksPane__IEAAXXZ();
void impl__OnCancelMode_CSplitterWnd__IEAAXXZ();
void impl__OnCancel_CCommonDialog__MEAAXXZ();
void impl__OnCascade_CMFCWindowsManagerDialog__IEAAXXZ();
void impl__OnChangeVisualManager_CFrameWndEx__QEAA_J_K_J_Z();
void impl__OnChangeVisualManager_CMDIFrameWndEx__IEAA_J_K_J_Z();
void impl__OnChange_CMFCToolBarComboBoxEdit__IEAAXXZ();
void impl__OnChar_CMFCMaskedEdit__IEAAXIII_Z();
void impl__OnChar_CMFCPropertyGridCtrl__IEAAXIII_Z();
void impl__OnClear_CMFCMaskedEdit__IEAAXXZ();
void impl__OnCloseCombo_CMFCPropertyGridCtrl__IEAAXXZ();
void impl__OnClose_CFrameWndEx__QEAAXXZ();
void impl__OnClose_CMDIFrameWndEx__IEAAXXZ();
void impl__OnClose_CMFCTasksPane__IEAAXXZ();
void impl__OnClose_CMFCToolBarsCustomizeDialog__IEAAXXZ();
void impl__OnClose_CMFCWindowsManagerDialog__IEAAXXZ();
void impl__OnClose_CSmartDockingHighlighterWnd__IEAAXXZ();
void impl__OnColumnClick_CMFCListCtrl__IEAAXPEAUtagNMHDR__PEA_J_Z();
void impl__OnComboKillFocus_CMFCPropertyGridCtrl__IEAAXXZ();
void impl__OnCommandHelp_CMDIFrameWnd__IEAA_J_K_J_Z();
void impl__OnCompositionChanged_CFrameWndEx__QEAAXXZ();
void impl__OnCompositionChanged_CMDIFrameWndEx__IEAAXXZ();
void impl__OnContextHelp_CMDIFrameWndEx__IEAAXXZ();
void impl__OnContextMenu_CDockSite__IEAAXPEAVCWnd__VCPoint___Z();
void impl__OnContextMenu_CMDIFrameWndEx__IEAAXPEAVCWnd__VCPoint___Z();
void impl__OnContextMenu_CMFCPrintPreviewToolBar__IEAAXPEAVCWnd__VCPoint___Z();
void impl__OnContextMenu_CMFCRibbonPanelMenuBar__IEAAXPEAVCWnd__VCPoint___Z();
void impl__OnContextMenu_CMFCShellListCtrl__IEAAXPEAVCWnd__VCPoint___Z();
void impl__OnContextMenu_CMFCShellTreeCtrl__IEAAXPEAVCWnd__VCPoint___Z();
void impl__OnContextMenu_CMFCToolBarComboBoxEdit__IEAAXPEAVCWnd__VCPoint___Z();
void impl__OnContextMenu_CMFCToolBarEditCtrl__IEAAXPEAVCWnd__VCPoint___Z();
void impl__OnCopy_CMFCKeyMapDialog__IEAAXXZ();
void impl__OnCreate_CFrameWndEx__QEAAHPEAUtagCREATESTRUCTW___Z();
void impl__OnCreate_CMDIChildWnd__IEAAHPEAUtagCREATESTRUCTW___Z();
void impl__OnCreate_CMDIFrameWndEx__IEAAHPEAUtagCREATESTRUCTW___Z();
void impl__OnCreate_CMFCColorPopupMenu__IEAAHPEAUtagCREATESTRUCTW___Z();
void impl__OnCreate_CMFCHeaderCtrl__IEAAHPEAUtagCREATESTRUCTW___Z();
void impl__OnCreate_CMFCListCtrl__IEAAHPEAUtagCREATESTRUCTW___Z();
void impl__OnCreate_CMFCMaskedEdit__IEAAHPEAUtagCREATESTRUCTW___Z();
void impl__OnCreate_CMFCMenuBar__IEAAHPEAUtagCREATESTRUCTW___Z();
void impl__OnCreate_CMFCOutlookBarTabCtrl__IEAAHPEAUtagCREATESTRUCTW___Z();
void impl__OnCreate_CMFCPropertyGridCtrl__IEAAHPEAUtagCREATESTRUCTW___Z();
void impl__OnCreate_CMFCRibbonBar__IEAAHPEAUtagCREATESTRUCTW___Z();
void impl__OnCreate_CMFCRibbonPanelMenuBar__IEAAHPEAUtagCREATESTRUCTW___Z();
void impl__OnCreate_CMFCShellListCtrl__IEAAHPEAUtagCREATESTRUCTW___Z();
void impl__OnCreate_CMFCShellTreeCtrl__IEAAHPEAUtagCREATESTRUCTW___Z();
void impl__OnCreate_CMFCStatusBar__IEAAHPEAUtagCREATESTRUCTW___Z();
void impl__OnCreate_CMFCTasksPane__IEAAHPEAUtagCREATESTRUCTW___Z();
void impl__OnCreate_CMFCToolBarsCustomizeDialog__IEAAHPEAUtagCREATESTRUCTW___Z();
void impl__OnCreate_CMFCToolTipCtrl__IEAAHPEAUtagCREATESTRUCTW___Z();
void impl__OnCreate_CPreviewViewEx__IEAAHPEAUtagCREATESTRUCTW___Z();
void impl__OnCreate_CToolBarCtrl__IEAAHPEAUtagCREATESTRUCTW___Z();
void impl__OnCtlColor_CMFCPropertyGridCtrl__IEAAPEAUHBRUSH____PEAVCDC__PEAVCWnd__I_Z();
void impl__OnCtlColor_COlePropertyPage__IEAAPEAUHBRUSH____PEAVCDC__PEAVCWnd__I_Z();
void impl__OnCustomDraw_CMFCListCtrl__IEAAXPEAUtagNMHDR__PEA_J_Z();
void impl__OnCustomizeKeyboard_CMFCRibbonCustomizePropertyPage__IEAAXXZ();
void impl__OnDateTimeChange_CMFCToolBarDateTimeCtrlImpl__IEAAXPEAUtagNMHDR__PEA_J_Z();
void impl__OnDateTimeCloseUp_CMFCToolBarDateTimeCtrlImpl__IEAAXPEAUtagNMHDR__PEA_J_Z();
void impl__OnDateTimeDropDown_CMFCToolBarDateTimeCtrlImpl__IEAAXPEAUtagNMHDR__PEA_J_Z();
void impl__OnDblClk_CMFCShellListCtrl__IEAAXPEAUtagNMHDR__PEA_J_Z();
void impl__OnDblclkList_COutlookOptionsDlg__IEAAXXZ();
void impl__OnDeleteitem_CMFCShellListCtrl__IEAAXPEAUtagNMHDR__PEA_J_Z();
void impl__OnDeleteitem_CMFCShellTreeCtrl__IEAAXPEAUtagNMHDR__PEA_J_Z();
void impl__OnDestroy_CDockSite__IEAAXXZ();
void impl__OnDestroy_CFrameWndEx__QEAAXXZ();
void impl__OnDestroy_CMDIChildWnd__IEAAXXZ();
void impl__OnDestroy_CMDIFrameWndEx__IEAAXXZ();
void impl__OnDestroy_CMDIFrameWnd__IEAAXXZ();
void impl__OnDestroy_CMFCKeyMapDialog__IEAAXXZ();
void impl__OnDestroy_CMFCPrintPreviewToolBar__IEAAXXZ();
void impl__OnDestroy_CMFCPropertyGridCtrl__IEAAXXZ();
void impl__OnDestroy_CMFCRibbonBar__IEAAXXZ();
void impl__OnDestroy_CMFCRibbonKeyTip__IEAAXXZ();
void impl__OnDestroy_CMFCRibbonPanelMenuBar__IEAAXXZ();
void impl__OnDestroy_CMFCRibbonPanelMenu__IEAAXXZ();
void impl__OnDestroy_CMFCShellListCtrl__IEAAXXZ();
void impl__OnDestroy_CMFCShellTreeCtrl__IEAAXXZ();
void impl__OnDestroy_CMFCStatusBar__IEAAXXZ();
void impl__OnDestroy_CMFCTasksPane__IEAAXXZ();
void impl__OnDisplayChange_CSplitterWnd__IEAAXXZ();
void impl__OnDown_CMFCRibbonCustomizePropertyPage__IEAAXXZ();
void impl__OnDrawItem_CMFCWindowsManagerDialog__IEAAXHPEAUtagDRAWITEMSTRUCT___Z();
void impl__OnDropDown_CSplitButton__IEAAXPEAUtagNMHDR__PEA_J_Z();
void impl__OnEditKillFocus_CMFCPropertyGridCtrl__IEAAXXZ();
void impl__OnEraseBkgnd_CDockSite__IEAAHPEAVCDC___Z();
void impl__OnEraseBkgnd_CMFCHeaderCtrl__IEAAHPEAVCDC___Z();
void impl__OnEraseBkgnd_CMFCListCtrl__IEAAHPEAVCDC___Z();
void impl__OnEraseBkgnd_CMFCOutlookBarTabCtrl__IEAAHPEAVCDC___Z();
void impl__OnEraseBkgnd_CMFCPreviewCtrlImpl__QEAAHPEAVCDC___Z();
void impl__OnEraseBkgnd_CMFCPropertyGridToolTipCtrl__IEAAHPEAVCDC___Z();
void impl__OnEraseBkgnd_CMFCPropertyPage__IEAAHPEAVCDC___Z();
void impl__OnEraseBkgnd_CMFCReBar__IEAAHPEAVCDC___Z();
void impl__OnEraseBkgnd_CMFCRibbonBar__IEAAHPEAVCDC___Z();
void impl__OnEraseBkgnd_CMFCRibbonKeyTip__IEAAHPEAVCDC___Z();
void impl__OnEraseBkgnd_CMFCShadowWnd__IEAAHPEAVCDC___Z();
void impl__OnEraseBkgnd_CMFCSpinButtonCtrl__IEAAHPEAVCDC___Z();
void impl__OnEraseBkgnd_CMFCTasksPane__IEAAHPEAVCDC___Z();
void impl__OnEraseBkgnd_CMFCToolBarsCommandsListBox__IEAAHPEAVCDC___Z();
void impl__OnEraseBkgnd_CMFCToolTipCtrl__IEAAHPEAVCDC___Z();
void impl__OnEraseBkgnd_COleResizeBar__IEAAHPEAVCDC___Z();
void impl__OnEraseBkgnd_CPaneDialog__QEAAHPEAVCDC___Z();
void impl__OnEraseBkgnd_CPaneTrackingWnd__IEAAHPEAVCDC___Z();
void impl__OnEraseBkgnd_CPreviewViewEx__IEAAHPEAVCDC___Z();
void impl__OnEraseBkgnd_CReBar__IEAAHPEAVCDC___Z();
void impl__OnEraseBkgnd_CScreenWnd__IEAAHPEAVCDC___Z();
void impl__OnEraseBkgnd_CSmartDockingHighlighterWnd__IEAAHPEAVCDC___Z();
void impl__OnExitSizeMove_CFrameWndEx__QEAAXXZ();
void impl__OnExitSizeMove_CMDIFrameWndEx__IEAAXXZ();
void impl__OnFileClose_CDocument__IEAAXXZ();
void impl__OnFileSaveAs_CDocument__IEAAXXZ();
void impl__OnFileSaveCopyAs_COleServerDoc__IEAAXXZ();
void impl__OnFileSave_CDocument__IEAAXXZ();
void impl__OnFileUpdate_COleServerDoc__IEAAXXZ();
void impl__OnForward_CMFCTasksPane__IEAAXXZ();
void impl__OnGetDispInfo_CMFCPropertySheet__IEAAXPEAUtagNMHDR__PEA_J_Z();
void impl__OnGetDlgCode_CMFCPropertyGridCtrl__IEAAIXZ();
void impl__OnGetFont_CMFCPropertyGridCtrl__IEAAPEAUHFONT____XZ();
void impl__OnGetFont_CMFCRibbonBar__IEAAPEAUHFONT____XZ();
void impl__OnGetFont_CMFCStatusBar__IEAAPEAUHFONT____XZ();
void impl__OnGetFont_CMFCTasksPane__IEAAPEAUHFONT____XZ();
void impl__OnGetMinMaxInfo_CFrameWndEx__QEAAXPEAUtagMINMAXINFO___Z();
void impl__OnGetMinMaxInfo_CMDIFrameWndEx__IEAAXPEAUtagMINMAXINFO___Z();
void impl__OnGetObject_CBasePane__IEAA_J_K_J_Z();
void impl__OnGetObject_CMFCPropertyGridCtrl__IEAA_J_K_J_Z();
void impl__OnGetTextLength_CMFCMaskedEdit__IEAAIXZ();
void impl__OnGetTextLength_CMFCStatusBar__IEAAIXZ();
void impl__OnGetTextLength_CStatusBar__IEAAIXZ();
void impl__OnGetText_CMFCMaskedEdit__IEAAHHPEA_W_Z();
void impl__OnGetText_CMFCStatusBar__IEAAHHPEA_W_Z();
void impl__OnGetText_CStatusBar__IEAAHHPEA_W_Z();
void impl__OnHScroll_CSplitterWnd__IEAAXIIPEAVCScrollBar___Z();
void impl__OnHeaderEndTrack_CMFCPropertyGridCtrl__IEAAXPEAUtagNMHDR__PEA_J_Z();
void impl__OnHeaderItemChanged_CMFCPropertyGridCtrl__IEAAXPEAUtagNMHDR__PEA_J_Z();
void impl__OnHeaderTrack_CMFCPropertyGridCtrl__IEAAXPEAUtagNMHDR__PEA_J_Z();
void impl__OnHeightChange_CMFCReBar__IEAAXPEAUtagNMHDR__PEA_J_Z();
void impl__OnHeightChange_CReBar__IEAAXPEAUtagNMHDR__PEA_J_Z();
void impl__OnHelpHitTest_CBasePane__IEAA_J_K_J_Z();
void impl__OnHelpInfo_CCommonDialog__IEAAHPEAUtagHELPINFO___Z();
void impl__OnHelpInfo_CMFCToolBarsCustomizeDialog__IEAAHPEAUtagHELPINFO___Z();
void impl__OnHelpInfo_CMFCWindowsManagerDialog__IEAAHPEAUtagHELPINFO___Z();
void impl__OnHome_CMFCTasksPane__IEAAXXZ();
void impl__OnIdleUpdateCmdUI_CBasePane__IEAA_J_K_J_Z();
void impl__OnIdleUpdateCmdUI_CFrameWndEx__QEAA_J_K_J_Z();
void impl__OnIdleUpdateCmdUI_CMDIFrameWndEx__IEAA_J_K_J_Z();
void impl__OnIdleUpdateCmdUI_CMDIFrameWnd__IEAAXXZ();
void impl__OnIdleUpdateCmdUI_CMFCTasksPaneToolBar__IEAA_J_K_J_Z();
void impl__OnInitControl_CMFCEditBrowseCtrl__IEAA_J_K_J_Z();
void impl__OnInitControl_CMFCMaskedEdit__IEAA_J_K_J_Z();
void impl__OnInitControl_CMFCPropertyGridCtrl__IEAA_J_K_J_Z();
void impl__OnInitControl_CMFCShellListCtrl__IEAA_J_K_J_Z();
void impl__OnInitControl_CMFCShellTreeCtrl__IEAA_J_K_J_Z();
void impl__OnItemchangedListViews_CMFCMousePropertyPage__IEAAXPEAUtagNMHDR__PEA_J_Z();
void impl__OnItemexpanding_CMFCShellTreeCtrl__IEAAXPEAUtagNMHDR__PEA_J_Z();
void impl__OnKeyDown_CMFCDropDownListBox__IEAAXIII_Z();
void impl__OnKeyDown_CMFCMaskedEdit__IEAAXIII_Z();
void impl__OnKeyDown_CMFCPropertyGridCtrl__IEAAXIII_Z();
void impl__OnKeyDown_CMFCRibbonPanelMenu__IEAAXIII_Z();
void impl__OnKeyDown_CSplitterWnd__IEAAXIII_Z();
void impl__OnKillFocus_CMFCPropertyGridCtrl__IEAAXPEAVCWnd___Z();
void impl__OnKillFocus_CMFCRibbonBar__IEAAXPEAVCWnd___Z();
void impl__OnKillFocus_CMFCToolBarComboBoxEdit__IEAAXPEAVCWnd___Z();
void impl__OnKillFocus_CMFCToolBarEditCtrl__IEAAXPEAVCWnd___Z();
void impl__OnLButtonDblClk_CMFCMenuBar__IEAAXIVCPoint___Z();
void impl__OnLButtonDblClk_CMFCPropertyGridCtrl__IEAAXIVCPoint___Z();
void impl__OnLButtonDblClk_CMFCRibbonBar__IEAAXIVCPoint___Z();
void impl__OnLButtonDblClk_CMFCRibbonPanelMenuBar__IEAAXIVCPoint___Z();
void impl__OnLButtonDblClk_CMFCStatusBar__IEAAXIVCPoint___Z();
void impl__OnLButtonDblClk_CPaneDialog__QEAAXIVCPoint___Z();
void impl__OnLButtonDblClk_CSplitterWnd__IEAAXIVCPoint___Z();
void impl__OnLButtonDown_CFrameWndEx__QEAAXIVCPoint___Z();
void impl__OnLButtonDown_CMDIFrameWndEx__IEAAXIVCPoint___Z();
void impl__OnLButtonDown_CMFCEditBrowseCtrl__IEAAXIVCPoint___Z();
void impl__OnLButtonDown_CMFCHeaderCtrl__IEAAXIVCPoint___Z();
void impl__OnLButtonDown_CMFCMenuBar__IEAAXIVCPoint___Z();
void impl__OnLButtonDown_CMFCOutlookBarTabCtrl__IEAAXIVCPoint___Z();
void impl__OnLButtonDown_CMFCPropertyGridCtrl__IEAAXIVCPoint___Z();
void impl__OnLButtonDown_CMFCRibbonBar__IEAAXIVCPoint___Z();
void impl__OnLButtonDown_CMFCRibbonPanelMenuBar__IEAAXIVCPoint___Z();
void impl__OnLButtonDown_CMFCRibbonPanelMenu__IEAAXIVCPoint___Z();
void impl__OnLButtonDown_CMFCSpinButtonCtrl__IEAAXIVCPoint___Z();
void impl__OnLButtonDown_CMFCTasksPane__IEAAXIVCPoint___Z();
void impl__OnLButtonDown_CMFCToolBarsCommandsListBox__IEAAXIVCPoint___Z();
void impl__OnLButtonDown_COleResizeBar__IEAAXIVCPoint___Z();
void impl__OnLButtonDown_CPaneDialog__QEAAXIVCPoint___Z();
void impl__OnLButtonDown_CScreenWnd__IEAAXIVCPoint___Z();
void impl__OnLButtonDown_CSplitterWnd__IEAAXIVCPoint___Z();
void impl__OnLButtonUp_CFrameWndEx__QEAAXIVCPoint___Z();
void impl__OnLButtonUp_CMDIFrameWndEx__IEAAXIVCPoint___Z();
void impl__OnLButtonUp_CMFCEditBrowseCtrl__IEAAXIVCPoint___Z();
void impl__OnLButtonUp_CMFCHeaderCtrl__IEAAXIVCPoint___Z();
void impl__OnLButtonUp_CMFCMaskedEdit__IEAAXIVCPoint___Z();
void impl__OnLButtonUp_CMFCOutlookBarTabCtrl__IEAAXIVCPoint___Z();
void impl__OnLButtonUp_CMFCPropertyGridCtrl__IEAAXIVCPoint___Z();
void impl__OnLButtonUp_CMFCRibbonBar__IEAAXIVCPoint___Z();
void impl__OnLButtonUp_CMFCRibbonPanelMenuBar__IEAAXIVCPoint___Z();
void impl__OnLButtonUp_CMFCSpinButtonCtrl__IEAAXIVCPoint___Z();
void impl__OnLButtonUp_CMFCTasksPane__IEAAXIVCPoint___Z();
void impl__OnLButtonUp_CSplitterWnd__IEAAXIVCPoint___Z();
void impl__OnLargeIcons_CMFCToolBarsOptionsPropertyPage__IEAAXXZ();
void impl__OnMDIActivate_CMDIChildWnd__IEAAXHPEAVCWnd__0_Z();
void impl__OnMDIWindowCmd_CMDIFrameWnd__IEAAHI_Z();
void impl__OnMenuChar_CFrameWndEx__QEAA_JIIPEAVCMenu___Z();
void impl__OnMenuChar_CMDIFrameWndEx__IEAA_JIIPEAVCMenu___Z();
void impl__OnMenuChar_CMDIFrameWnd__IEAA_JIIPEAVCMenu___Z();
void impl__OnMinimize_CMFCWindowsManagerDialog__IEAAXXZ();
void impl__OnMouseActivate_CMDIChildWnd__IEAAHPEAVCWnd__II_Z();
void impl__OnMouseActivate_CMFCRibbonKeyTip__IEAAHPEAVCWnd__II_Z();
void impl__OnMouseLeave_CMFCHeaderCtrl__IEAAXXZ();
void impl__OnMouseLeave_CMFCPropertySheetListBox__AEAAXXZ();
void impl__OnMouseLeave_CMFCRibbonBar__IEAAXXZ();
void impl__OnMouseLeave_CMFCRibbonPanelMenuBar__IEAAXXZ();
void impl__OnMouseLeave_CMFCSpinButtonCtrl__IEAAXXZ();
void impl__OnMouseLeave_CMFCToolBarComboBoxEdit__IEAAXXZ();
void impl__OnMouseLeave_CMFCToolBarEditCtrl__IEAAXXZ();
void impl__OnMouseMove_CFrameWndEx__QEAAXIVCPoint___Z();
void impl__OnMouseMove_CMDIFrameWndEx__IEAAXIVCPoint___Z();
void impl__OnMouseMove_CMFCEditBrowseCtrl__IEAAXIVCPoint___Z();
void impl__OnMouseMove_CMFCHeaderCtrl__IEAAXIVCPoint___Z();
void impl__OnMouseMove_CMFCOutlookBarTabCtrl__IEAAXIVCPoint___Z();
void impl__OnMouseMove_CMFCPropertyGridCtrl__IEAAXIVCPoint___Z();
void impl__OnMouseMove_CMFCPropertySheetListBox__AEAAXIVCPoint___Z();
void impl__OnMouseMove_CMFCRibbonBar__IEAAXIVCPoint___Z();
void impl__OnMouseMove_CMFCRibbonPanelMenuBar__IEAAXIVCPoint___Z();
void impl__OnMouseMove_CMFCSpinButtonCtrl__IEAAXIVCPoint___Z();
void impl__OnMouseMove_CMFCTasksPane__IEAAXIVCPoint___Z();
void impl__OnMouseMove_CMFCToolBarComboBoxEdit__IEAAXIVCPoint___Z();
void impl__OnMouseMove_CMFCToolBarEditCtrl__IEAAXIVCPoint___Z();
void impl__OnMouseMove_CScreenWnd__IEAAXIVCPoint___Z();
void impl__OnMouseMove_CSplitterWnd__IEAAXIVCPoint___Z();
void impl__OnMouseWheel_CMFCPropertyGridCtrl__IEAAHIFVCPoint___Z();
void impl__OnMouseWheel_CMFCRibbonBar__IEAAHIFVCPoint___Z();
void impl__OnMouseWheel_CMFCRibbonPanelMenu__IEAAHIFVCPoint___Z();
void impl__OnMouseWheel_CMFCTasksPane__IEAAHIFVCPoint___Z();
void impl__OnMouseWheel_CSplitterWnd__IEAAHIFVCPoint___Z();
void impl__OnMoveDown_COutlookOptionsDlg__IEAAXXZ();
void impl__OnMoveUp_COutlookOptionsDlg__IEAAXXZ();
void impl__OnNcActivate_CFrameWndEx__QEAAHH_Z();
void impl__OnNcActivate_CMDIChildWnd__IEAAHH_Z();
void impl__OnNcActivate_CMDIFrameWndEx__IEAAHH_Z();
void impl__OnNcActivate_CMFCPropertyPage__IEAAHH_Z();
void impl__OnNcCalcSize_CFrameWndEx__QEAAXHPEAUtagNCCALCSIZE_PARAMS___Z();
void impl__OnNcCalcSize_CMDIFrameWndEx__IEAAXHPEAUtagNCCALCSIZE_PARAMS___Z();
void impl__OnNcCalcSize_CMFCEditBrowseCtrl__IEAAXHPEAUtagNCCALCSIZE_PARAMS___Z();
void impl__OnNcCalcSize_CMFCOutlookBarToolBar__QEAAXHPEAUtagNCCALCSIZE_PARAMS___Z();
void impl__OnNcCalcSize_CMFCPropertyGridCtrl__IEAAXHPEAUtagNCCALCSIZE_PARAMS___Z();
void impl__OnNcCalcSize_CMFCReBar__IEAAXHPEAUtagNCCALCSIZE_PARAMS___Z();
void impl__OnNcCalcSize_CReBar__IEAAXHPEAUtagNCCALCSIZE_PARAMS___Z();
void impl__OnNcCalcSize_CStatusBar__IEAAXHPEAUtagNCCALCSIZE_PARAMS___Z();
void impl__OnNcCreate_CMDIChildWnd__IEAAHPEAUtagCREATESTRUCTW___Z();
void impl__OnNcCreate_CMFCReBar__IEAAHPEAUtagCREATESTRUCTW___Z();
void impl__OnNcCreate_CReBar__IEAAHPEAUtagCREATESTRUCTW___Z();
void impl__OnNcCreate_CSplitterWnd__IEAAHPEAUtagCREATESTRUCTW___Z();
void impl__OnNcDestroy_CDockSite__IEAAXXZ();
void impl__OnNcDestroy_CMFCOutlookBarPaneAdapter__IEAAXXZ();
void impl__OnNcDestroy_CMFCPreviewCtrlImpl__QEAAXXZ();
void impl__OnNcHitTest_CFrameWndEx__QEAA_JVCPoint___Z();
void impl__OnNcHitTest_CMDIFrameWndEx__IEAA_JVCPoint___Z();
void impl__OnNcHitTest_CMFCEditBrowseCtrl__IEAA_JVCPoint___Z();
void impl__OnNcHitTest_CMFCRibbonStatusBar__IEAA_JVCPoint___Z();
void impl__OnNcHitTest_CMFCStatusBar__IEAA_JVCPoint___Z();
void impl__OnNcHitTest_CStatusBar__IEAA_JVCPoint___Z();
void impl__OnNcLButtonDblClk_CMFCEditBrowseCtrl__IEAAXIVCPoint___Z();
void impl__OnNcMouseMove_CFrameWndEx__QEAAXIVCPoint___Z();
void impl__OnNcMouseMove_CMDIFrameWndEx__IEAAXIVCPoint___Z();
void impl__OnNcMouseMove_CMFCEditBrowseCtrl__IEAAXIVCPoint___Z();
void impl__OnNcPaint_CFrameWndEx__QEAAXXZ();
void impl__OnNcPaint_CMDIFrameWndEx__IEAAXXZ();
void impl__OnNcPaint_CMFCEditBrowseCtrl__IEAAXXZ();
void impl__OnNcPaint_CMFCPropertyGridCtrl__IEAAXXZ();
void impl__OnNcPaint_CMFCReBar__IEAAXXZ();
void impl__OnNcPaint_CMFCTasksPaneFrameWnd__IEAAXXZ();
void impl__OnNcPaint_CReBar__IEAAXXZ();
void impl__OnNcPaint_CStatusBar__IEAAXXZ();
void impl__OnNeedTipText_CMFCPropertyGridCtrl__IEAAHIPEAUtagNMHDR__PEA_J_Z();
void impl__OnNeedTipText_CMFCRibbonBar__IEAAHIPEAUtagNMHDR__PEA_J_Z();
void impl__OnNeedTipText_CMFCRibbonPanelMenuBar__IEAAHIPEAUtagNMHDR__PEA_J_Z();
void impl__OnNeedTipText_CMFCTasksPaneFrameWnd__IEAAHIPEAUtagNMHDR__PEA_J_Z();
void impl__OnNeedTipText_CMFCTasksPane__IEAAHIPEAUtagNMHDR__PEA_J_Z();
void impl__OnNoDblcliick_CMFCMousePropertyPage__IEAAXXZ();
void impl__OnOpenRecentFile_CWinApp__IEAAHI_Z();
void impl__OnOther_CMFCTasksPane__IEAAXXZ();
void impl__OnPaint_CAutoHideDockSite__IEAAXXZ();
void impl__OnPaint_CBasePane__IEAAXXZ();
void impl__OnPaint_CDockSite__IEAAXXZ();
void impl__OnPaint_CMFCHeaderCtrl__IEAAXXZ();
void impl__OnPaint_CMFCOutlookBarTabCtrl__IEAAXXZ();
void impl__OnPaint_CMFCPreviewCtrlImpl__QEAAXXZ();
void impl__OnPaint_CMFCPropertyGridCtrl__IEAAXXZ();
void impl__OnPaint_CMFCPropertyGridToolTipCtrl__IEAAXXZ();
void impl__OnPaint_CMFCRibbonBar__IEAAXXZ();
void impl__OnPaint_CMFCRibbonKeyTip__IEAAXXZ();
void impl__OnPaint_CMFCRibbonStatusBar__IEAAXXZ();
void impl__OnPaint_CMFCSpinButtonCtrl__IEAAXXZ();
void impl__OnPaint_CMFCTasksPane__IEAAXXZ();
void impl__OnPaint_CMFCToolBarComboBoxEdit__IEAAXXZ();
void impl__OnPaint_CMFCToolTipCtrl__IEAAXXZ();
void impl__OnPaint_COleResizeBar__IEAAXXZ();
void impl__OnPaint_CPaneTrackingWnd__IEAAXXZ();
void impl__OnPaint_CSmartDockingHighlighterWnd__IEAAXXZ();
void impl__OnPaint_CSplitterWnd__IEAAXXZ();
void impl__OnPaint_CStatusBar__IEAAXXZ();
void impl__OnPaneCheck_CFrameWndEx__QEAAHI_Z();
void impl__OnPaneCheck_CMDIFrameWndEx__IEAAHI_Z();
void impl__OnPaste_CMFCMaskedEdit__IEAAXXZ();
void impl__OnPop_CMFCToolTipCtrl__IEAAXPEAUtagNMHDR__PEA_J_Z();
void impl__OnPostPreviewFrame_CFrameWndEx__QEAA_J_K_J_Z();
void impl__OnPostRecalcLayout_CMFCRibbonBar__IEAA_J_K_J_Z();
void impl__OnPowerBroadcast_CFrameWndEx__QEAAII_J_Z();
void impl__OnPowerBroadcast_CMDIFrameWndEx__IEAAII_J_Z();
void impl__OnPrintClient_CBasePane__IEAA_JPEAVCDC__I_Z();
void impl__OnPrintClient_CMFCPropertyGridCtrl__IEAA_JPEAVCDC__I_Z();
void impl__OnPrintClient_CPaneDialog__QEAA_JPEAVCDC__I_Z();
void impl__OnPrintClient_CSplitterWnd__IEAA_JPEAVCDC__I_Z();
void impl__OnPrint_CMFCKeyMapDialog__IEAAXXZ();
void impl__OnRButtonDown_CMFCEditBrowseCtrl__IEAAXIVCPoint___Z();
void impl__OnRButtonDown_CMFCPropertyGridCtrl__IEAAXIVCPoint___Z();
void impl__OnRButtonDown_CMFCShellTreeCtrl__IEAAXIVCPoint___Z();
void impl__OnRecalcParent_CMFCReBar__IEAAXXZ();
void impl__OnRecalcParent_CReBar__IEAAXXZ();
void impl__OnRemove_CMFCRibbonCustomizePropertyPage__IEAAXXZ();
void impl__OnRemove_CMFCRibbonKeyboardCustomizeDialog__IEAAXXZ();
void impl__OnRemove_CMFCToolBarsKeyboardPropertyPage__IEAAXXZ();
void impl__OnResetAll_CMFCRibbonKeyboardCustomizeDialog__IEAAXXZ();
void impl__OnResetAll_CMFCToolBarsKeyboardPropertyPage__IEAAXXZ();
void impl__OnResetUsageData_CMFCToolBarsOptionsPropertyPage__IEAAXXZ();
void impl__OnReset_COutlookOptionsDlg__IEAAXXZ();
void impl__OnSave_CMFCWindowsManagerDialog__IEAAXXZ();
void impl__OnSelchangeCategory_CMFCKeyMapDialog__IEAAXXZ();
void impl__OnSelchangeCategory_CMFCRibbonKeyboardCustomizeDialog__IEAAXXZ();
void impl__OnSelchangeCategory_CMFCToolBarsCommandsPropertyPage__IEAAXXZ();
void impl__OnSelchangeCategory_CMFCToolBarsKeyboardPropertyPage__IEAAXXZ();
void impl__OnSelchangeCommandsList_CMFCRibbonCustomizePropertyPage__IEAAXXZ();
void impl__OnSelchangeCommandsList_CMFCRibbonKeyboardCustomizeDialog__IEAAXXZ();
void impl__OnSelchangeCommandsList_CMFCToolBarsKeyboardPropertyPage__IEAAXXZ();
void impl__OnSelchangeCurrentKeysList_CMFCRibbonKeyboardCustomizeDialog__IEAAXXZ();
void impl__OnSelchangeCurrentKeysList_CMFCToolBarsKeyboardPropertyPage__IEAAXXZ();
void impl__OnSelchangeListOfCommands_CMFCMousePropertyPage__IEAAXXZ();
void impl__OnSelchangeList_CMFCWindowsManagerDialog__IEAAXXZ();
void impl__OnSelchangeQATCommands_CMFCRibbonCustomizePropertyPage__IEAAXXZ();
void impl__OnSelchangeUserTools_CMFCToolBarsCommandsPropertyPage__IEAAXXZ();
void impl__OnSelchangeViewType_CMFCKeyMapDialog__IEAAXXZ();
void impl__OnSelchangeViewType_CMFCRibbonKeyboardCustomizeDialog__IEAAXXZ();
void impl__OnSelchangeViewType_CMFCToolBarsKeyboardPropertyPage__IEAAXXZ();
void impl__OnSelchange_COutlookOptionsDlg__IEAAXXZ();
void impl__OnSelectCombo_CMFCPropertyGridCtrl__IEAAXXZ();
void impl__OnSelectList_CMFCPropertySheet__IEAAXXZ();
void impl__OnSelectTree_CMFCPropertySheet__IEAAXPEAUtagNMHDR__PEA_J_Z();
void impl__OnSelendokCategoryCombo_CMFCRibbonCustomizePropertyPage__IEAAXXZ();
void impl__OnSetCursor_CMFCOutlookBarTabCtrl__IEAAHPEAVCWnd__II_Z();
void impl__OnSetCursor_CMFCOutlookBarToolBar__QEAAHPEAVCWnd__II_Z();
void impl__OnSetCursor_CMFCPropertyGridCtrl__IEAAHPEAVCWnd__II_Z();
void impl__OnSetCursor_CMFCRibbonBar__IEAAHPEAVCWnd__II_Z();
void impl__OnSetCursor_CMFCTasksPane__IEAAHPEAVCWnd__II_Z();
void impl__OnSetCursor_COleResizeBar__IEAAHPEAVCWnd__II_Z();
void impl__OnSetCursor_CSplitterWnd__IEAAHPEAVCWnd__II_Z();
void impl__OnSetFocusR_CMFCMaskedEdit__IEAAXXZ();
void impl__OnSetFocus_CMFCMenuBar__IEAAXPEAVCWnd___Z();
void impl__OnSetFocus_CMFCPropertyGridCtrl__IEAAXPEAVCWnd___Z();
void impl__OnSetFocus_CMFCRibbonBar__IEAAXPEAVCWnd___Z();
void impl__OnSetFocus_CMFCToolBarComboBoxEdit__IEAAXPEAVCWnd___Z();
void impl__OnSetFocus_CMFCToolBarEditCtrl__IEAAXPEAVCWnd___Z();
void impl__OnSetFont_CMFCHeaderCtrl__IEAAXPEAVCFont__H_Z();
void impl__OnSetFont_CMFCPropertyGridCtrl__IEAAXPEAVCFont__H_Z();
void impl__OnSetFont_CMFCPropertyGridToolTipCtrl__IEAAXPEAVCFont__H_Z();
void impl__OnSetFont_CMFCRibbonBar__IEAAXPEAVCFont__H_Z();
void impl__OnSetFont_CMFCStatusBar__IEAAXPEAVCFont__H_Z();
void impl__OnSetFont_CMFCTasksPane__IEAAXPEAVCFont__H_Z();
void impl__OnSetIcon_CBasePane__IEAAPEAUHICON____HPEAU2__Z();
void impl__OnSetMinHeight_CStatusBar__IEAA_J_K_J_Z();
void impl__OnSetText_CFrameWndEx__QEAAHPEB_W_Z();
void impl__OnSetText_CMDIFrameWndEx__IEAAHPEB_W_Z();
void impl__OnSetText_CMFCMaskedEdit__IEAAHPEB_W_Z();
void impl__OnSetText_CMFCStatusBar__IEAAHPEB_W_Z();
void impl__OnSetText_CMFCTasksPane__IEAAHPEB_W_Z();
void impl__OnSetText_CStatusBar__IEAAHPEB_W_Z();
void impl__OnSettingChange_CBasePane__IEAAXIPEB_W_Z();
void impl__OnSettingChange_CMFCMenuBar__IEAAXIPEB_W_Z();
void impl__OnSettingChange_CMFCPropertySheet__IEAAXIPEB_W_Z();
void impl__OnSettingChange_CMFCRibbonBar__IEAAXIPEB_W_Z();
void impl__OnSettingChange_CMFCStatusBar__IEAAXIPEB_W_Z();
void impl__OnSettingChange_CMFCTasksPane__IEAAXIPEB_W_Z();
void impl__OnShowBand_CMFCReBar__IEAA_J_K_J_Z();
void impl__OnShowBand_CReBar__IEAA_J_K_J_Z();
void impl__OnShowMenusDelay_CMFCToolBarsOptionsPropertyPage__IEAAXXZ();
void impl__OnShowRecentlyUsedMenus_CMFCToolBarsOptionsPropertyPage__IEAAXXZ();
void impl__OnShowTooltips_CMFCToolBarsOptionsPropertyPage__IEAAXXZ();
void impl__OnShowWindow_CMFCRibbonBar__IEAAXHI_Z();
void impl__OnShowWindow_CMFCRibbonStatusBar__IEAAXHI_Z();
void impl__OnShowWindow_CMFCStatusBar__IEAAXHI_Z();
void impl__OnShow_CMFCToolTipCtrl__IEAAXPEAUtagNMHDR__PEA_J_Z();
void impl__OnSizeParent_COleResizeBar__IEAA_J_K_J_Z();
void impl__OnSize_CBasePane__IEAAXIHH_Z();
void impl__OnSize_CDockSite__IEAAXIHH_Z();
void impl__OnSize_CDockablePaneAdapter__IEAAXIHH_Z();
void impl__OnSize_CFrameWndEx__QEAAXIHH_Z();
void impl__OnSize_CMDIChildWnd__IEAAXIHH_Z();
void impl__OnSize_CMDIFrameWndEx__IEAAXIHH_Z();
void impl__OnSize_CMDIFrameWnd__IEAAXIHH_Z();
void impl__OnSize_CMFCKeyMapDialog__IEAAXIHH_Z();
void impl__OnSize_CMFCListCtrl__IEAAXIHH_Z();
void impl__OnSize_CMFCOutlookBarTabCtrl__IEAAXIHH_Z();
void impl__OnSize_CMFCPreviewCtrlImpl__QEAAXIHH_Z();
void impl__OnSize_CMFCPropertyGridCtrl__IEAAXIHH_Z();
void impl__OnSize_CMFCRibbonBar__IEAAXIHH_Z();
void impl__OnSize_CMFCRibbonPanelMenuBar__IEAAXIHH_Z();
void impl__OnSize_CMFCRibbonStatusBar__IEAAXIHH_Z();
void impl__OnSize_CMFCShadowWnd__IEAAXIHH_Z();
void impl__OnSize_CMFCStatusBar__IEAAXIHH_Z();
void impl__OnSize_CMFCTasksPane__IEAAXIHH_Z();
void impl__OnSize_COleResizeBar__IEAAXIHH_Z();
void impl__OnSize_CPreviewViewEx__IEAAXIHH_Z();
void impl__OnSize_CSplitterWnd__IEAAXIHH_Z();
void impl__OnSize_CStatusBar__IEAAXIHH_Z();
void impl__OnSizing_CFrameWndEx__QEAAXIPEAUtagRECT___Z();
void impl__OnSizing_CMFCRibbonBar__IEAAXIPEAUtagRECT___Z();
void impl__OnSpinDeltaPos_CMFCPropertyGridCtrl__IEAAXPEAUtagNMHDR__PEA_J_Z();
void impl__OnStyleChanged_CMFCListCtrl__IEAAXHPEAUtagSTYLESTRUCT___Z();
void impl__OnStyleChanged_CMFCPropertyGridCtrl__IEAAXHPEAUtagSTYLESTRUCT___Z();
void impl__OnStyleChanged_CMFCStatusBar__IEAAXHPEAUtagSTYLESTRUCT___Z();
void impl__OnSysColorChange_CFrameWndEx__QEAAXXZ();
void impl__OnSysColorChange_CMDIFrameWndEx__IEAAXXZ();
void impl__OnSysColorChange_CMFCListCtrl__IEAAXXZ();
void impl__OnSysColorChange_CMFCPropertySheet__IEAAXXZ();
void impl__OnSysColorChange_CMFCRibbonBar__IEAAXXZ();
void impl__OnSysCommand_CMFCRibbonBar__IEAAXI_J_Z();
void impl__OnSysCommand_CMFCRibbonStatusBar__IEAAXI_J_Z();
void impl__OnSysCommand_CMFCStatusBar__IEAAXI_J_Z();
void impl__OnSysCommand_CSplitterWnd__IEAAXI_J_Z();
void impl__OnTilehorz_CMFCWindowsManagerDialog__IEAAXXZ();
void impl__OnTilevert_CMFCWindowsManagerDialog__IEAAXXZ();
void impl__OnTimer_CMFCMenuBar__IEAAX_K_Z();
void impl__OnTimer_CMFCRibbonBar__IEAAX_K_Z();
void impl__OnTimer_CMFCRibbonPanelMenuBar__IEAAX_K_Z();
void impl__OnTimer_CMFCStatusBar__IEAAX_K_Z();
void impl__OnTimer_CMFCTasksPane__IEAAX_K_Z();
void impl__OnToolTipText_CMDIChildWnd__IEAAHIPEAUtagNMHDR__PEA_J_Z();
void impl__OnToolbarCommand_CMFCOutlookBarTabCtrl__IEAAXI_Z();
void impl__OnToolbarContextMenu_CFrameWndEx__QEAA_J_K_J_Z();
void impl__OnToolbarContextMenu_CMDIFrameWndEx__IEAA_J_K_J_Z();
void impl__OnToolbarCreateNew_CFrameWndEx__QEAA_J_K_J_Z();
void impl__OnToolbarCreateNew_CMDIFrameWndEx__IEAA_J_K_J_Z();
void impl__OnToolbarDelete_CFrameWndEx__QEAA_J_K_J_Z();
void impl__OnToolbarDelete_CMDIFrameWndEx__IEAA_J_K_J_Z();
void impl__OnToolbarReset_CMFCRibbonCustomizePropertyPage__IEAAXXZ();
void impl__OnUp_CMFCRibbonCustomizePropertyPage__IEAAXXZ();
void impl__OnUpdateBack_CMFCTasksPane__IEAAXPEAVCCmdUI___Z();
void impl__OnUpdateClose_CMFCTasksPane__IEAAXPEAVCCmdUI___Z();
void impl__OnUpdateFileExit_COleServerDoc__IEAAXPEAVCCmdUI___Z();
void impl__OnUpdateFileUpdate_COleServerDoc__IEAAXPEAVCCmdUI___Z();
void impl__OnUpdateForward_CMFCTasksPane__IEAAXPEAVCCmdUI___Z();
void impl__OnUpdateMDIWindowCmd_CMDIFrameWnd__IEAAXPEAVCCmdUI___Z();
void impl__OnUpdateNewShortcutKey_CMFCRibbonKeyboardCustomizeDialog__IEAAXXZ();
void impl__OnUpdateNewShortcutKey_CMFCToolBarsKeyboardPropertyPage__IEAAXXZ();
void impl__OnUpdatePaneMenu_CFrameWndEx__QEAAXPEAVCCmdUI___Z();
void impl__OnUpdatePaneMenu_CMDIFrameWndEx__IEAAXPEAVCCmdUI___Z();
void impl__OnUpdatePreviewNumPage_CPreviewViewEx__IEAAXPEAVCCmdUI___Z();
void impl__OnUpdateRecentFileMenu_CWinApp__IEAAXPEAVCCmdUI___Z();
void impl__OnUpdateRecordFirst_COleDBRecordView__IEAAXPEAVCCmdUI___Z();
void impl__OnUpdateRecordLast_COleDBRecordView__IEAAXPEAVCCmdUI___Z();
void impl__OnUpdateShadows_CMFCRibbonStatusBar__IEAA_J_K_J_Z();
void impl__OnUpdateSpin_CMFCPropertyGridCtrl__IEAA_J_K_J_Z();
void impl__OnUpdateToolTips_CMFCRibbonBar__IEAA_J_K_J_Z();
void impl__OnUpdateToolTips_CMFCRibbonPanelMenuBar__IEAA_J_K_J_Z();
void impl__OnUpdateToolbarCommand_CMFCOutlookBarTabCtrl__IEAAXPEAVCCmdUI___Z();
void impl__OnUseDblcliick_CMFCMousePropertyPage__IEAAXXZ();
void impl__OnVScroll_CMFCPropertyGridCtrl__IEAAXIIPEAVCScrollBar___Z();
void impl__OnVScroll_CMFCRibbonPanelMenuBar__IEAAXIIPEAVCScrollBar___Z();
void impl__OnVScroll_CMFCTasksPane__IEAAXIIPEAVCScrollBar___Z();
void impl__OnVScroll_CSplitterWnd__IEAAXIIPEAVCScrollBar___Z();
void impl__OnWindowHelp_CMFCWindowsManagerDialog__IEAAXXZ();
void impl__OnWindowNew_CMDIFrameWndEx__IEAAXXZ();
void impl__OnWindowNew_CMDIFrameWnd__IEAAXXZ();
void impl__OnWindowPosChanged_CFrameWndEx__QEAAXPEAUtagWINDOWPOS___Z();
void impl__OnWindowPosChanged_CMDIFrameWndEx__IEAAXPEAUtagWINDOWPOS___Z();
void impl__OnWindowPosChanging_CMDIChildWnd__IEAAXPEAUtagWINDOWPOS___Z();
void impl__OnWindowPosChanging_CPaneDialog__QEAAXPEAUtagWINDOWPOS___Z();
void impl__OnWindowPosChanging_CStatusBar__IEAAXPEAUtagWINDOWPOS___Z();
void impl__get_accHelpTopic_CBasePane__UEAAJPEAPEA_WUtagVARIANT__PEAJ_Z();
void impl__get_accHelp_CMFCPropertyGridCtrl__UEAAJUtagVARIANT__PEAPEA_W_Z();
extern UINT impl__AFX_WM_AFTER_TASKBAR_ACTIVATE__3IA;
extern UINT impl__AFX_WM_CHANGEVISUALMANAGER__3IA;
extern UINT impl__AFX_WM_CREATETOOLBAR__3IA;
extern UINT impl__AFX_WM_DELETETOOLBAR__3IA;
extern UINT impl__AFX_WM_POSTRECALCLAYOUT__3IA;
extern UINT impl__AFX_WM_POSTSETPREVIEWFRAME__3IA;
extern UINT impl__AFX_WM_TOOLBARMENU__3IA;
extern UINT impl__AFX_WM_UPDATETOOLTIPS__3IA;
}

namespace openmfc::message_maps {
namespace {
constexpr UINT updateUI = static_cast<UINT>(CN_UPDATE_COMMAND_UI);
constexpr UINT reflected = 0xbc00;   // WM_REFLECT_BASE
constexpr UINT wmCommandhelp = 0x365;
constexpr UINT wmHelphittest = 0x366;
constexpr UINT wmIdleupdatecmdui = 0x363;
constexpr UINT wmMfcInitctrl = 0x37c;
constexpr UINT wmRecalcparent = 0x368;
constexpr UINT wmSizeparent = 0x361;
}

// Handlers that forward to a virtual function, which an application may override.
extern "C" {
void DrawReflectedItem(CListBox* list, DRAWITEMSTRUCT* item) { list->DrawItem(item); }
void MeasureReflectedItem(CListBox* list, MEASUREITEMSTRUCT* item) { list->MeasureItem(item); }
BOOL MoveRecord(CRecordView* view, UINT command) { return view->OnMove(command); }
LRESULT HandleByDefault(CWnd* window) { return window->Default(); }
BOOL ReturnFalse(CWnd*) { return FALSE; }
void TaskPaneOk(::CMFCTasksPane* pane) { pane->OnOK(); }
void TaskPaneCancel(::CMFCTasksPane* pane) { pane->OnCancel(); }
}

extern const Entry CAutoHideDockSite[] = {
    {WM_PAINT, 0, 0, 0, AfxSig_v_v_v, impl__OnPaint_CAutoHideDockSite__IEAAXXZ},
    {}
};

extern const Entry CBasePane[] = {
    {WM_PAINT, 0, 0, 0, AfxSig_v_v_v, impl__OnPaint_CBasePane__IEAAXXZ},
    {WM_ERASEBKGND, 0, 0, 0, AfxSig_b_D_v, impl__get_accHelpTopic_CBasePane__UEAAJPEAPEA_WUtagVARIANT__PEAJ_Z},
    {WM_SIZE, 0, 0, 0, AfxSig_v_u_ii, impl__OnSize_CBasePane__IEAAXIHH_Z},
    {WM_SETTINGCHANGE, 0, 0, 0, AfxSig_v_u_cs, impl__OnSettingChange_CBasePane__IEAAXIPEB_W_Z},
    {wmIdleupdatecmdui, 0, 0, 0, AfxSig_l_w_l, impl__OnIdleUpdateCmdUI_CBasePane__IEAA_J_K_J_Z},
    {wmHelphittest, 0, 0, 0, AfxSig_l_w_l, impl__OnHelpHitTest_CBasePane__IEAA_J_K_J_Z},
    {WM_INITDIALOG, 0, 0, 0, AfxSig_l_w_l, impl__HandleInitDialog_CBasePane__IEAA_J_K_J_Z},
    {WM_SETICON, 0, 0, 0, AfxSig_h_b_h, impl__OnSetIcon_CBasePane__IEAAPEAUHICON____HPEAU2__Z},
    {WM_GETOBJECT, 0, 0, 0, AfxSig_l_w_l, impl__OnGetObject_CBasePane__IEAA_J_K_J_Z},
    {WM_PRINTCLIENT, 0, 0, 0, AfxSig_l_D_u, impl__OnPrintClient_CBasePane__IEAA_JPEAVCDC__I_Z},
    {}
};

extern const Entry CCommonDialog[] = {
    {WM_HELP, 0, 0, 0, AfxSig_b_v_HELPINFO, impl__OnHelpInfo_CCommonDialog__IEAAHPEAUtagHELPINFO___Z},
    {WM_PAINT, 0, 0, 0, AfxSig_v_v_v, impl__OnCancel_CCommonDialog__MEAAXXZ},
    {}
};

extern const Entry CDockSite[] = {
    {WM_PAINT, 0, 0, 0, AfxSig_v_v_v, impl__OnPaint_CDockSite__IEAAXXZ},
    {WM_SIZE, 0, 0, 0, AfxSig_v_u_ii, impl__OnSize_CDockSite__IEAAXIHH_Z},
    {WM_ERASEBKGND, 0, 0, 0, AfxSig_b_D_v, impl__OnEraseBkgnd_CDockSite__IEAAHPEAVCDC___Z},
    {WM_CONTEXTMENU, 0, 0, 0, AfxSig_v_W_p, impl__OnContextMenu_CDockSite__IEAAXPEAVCWnd__VCPoint___Z},
    {WM_NCDESTROY, 0, 0, 0, AfxSig_v_v_v, impl__OnNcDestroy_CDockSite__IEAAXXZ},
    {WM_DESTROY, 0, 0, 0, AfxSig_v_v_v, impl__OnDestroy_CDockSite__IEAAXXZ},
    {}
};

extern const Entry CDockablePaneAdapter[] = {
    {WM_SIZE, 0, 0, 0, AfxSig_v_u_ii, impl__OnSize_CDockablePaneAdapter__IEAAXIHH_Z},
    {}
};

extern const Entry CDocument[] = {
    {WM_COMMAND, 0, 0xe102, 0xe102, AfxSigCmd_v, impl__OnFileClose_CDocument__IEAAXXZ},
    {WM_COMMAND, 0, 0xe103, 0xe103, AfxSigCmd_v, impl__OnFileSave_CDocument__IEAAXXZ},
    {WM_COMMAND, 0, 0xe104, 0xe104, AfxSigCmd_v, impl__OnFileSaveAs_CDocument__IEAAXXZ},
    {}
};

extern const Entry CDummyDockablePane[] = {
    {WM_ERASEBKGND, 0, 0, 0, AfxSig_b_D_v, ReturnFalse},
    {}
};

extern const Entry CFrameWndEx[] = {
    {WM_MENUCHAR, 0, 0, 0, AfxSig_l_uu_M, impl__OnMenuChar_CFrameWndEx__QEAA_JIIPEAVCMenu___Z},
    {WM_ACTIVATE, 0, 0, 0, AfxSig_ACTIVATE, impl__OnActivate_CFrameWndEx__QEAAXIPEAVCWnd__H_Z},
    {WM_CLOSE, 0, 0, 0, AfxSig_v_v_v, impl__OnClose_CFrameWndEx__QEAAXXZ},
    {WM_DESTROY, 0, 0, 0, AfxSig_v_v_v, impl__OnDestroy_CFrameWndEx__QEAAXXZ},
    {WM_SIZING, 0, 0, 0, AfxSig_SIZING, impl__OnSizing_CFrameWndEx__QEAAXIPEAUtagRECT___Z},
    {WM_SIZE, 0, 0, 0, AfxSig_v_u_ii, impl__OnSize_CFrameWndEx__QEAAXIHH_Z},
    {WM_GETMINMAXINFO, 0, 0, 0, AfxSig_v_v_s, impl__OnGetMinMaxInfo_CFrameWndEx__QEAAXPEAUtagMINMAXINFO___Z},
    {WM_NCPAINT, 0, 0, 0, AfxSig_v_v_v, impl__OnNcPaint_CFrameWndEx__QEAAXXZ},
    {WM_NCACTIVATE, 0, 0, 0, AfxSig_b_b_v, impl__OnNcActivate_CFrameWndEx__QEAAHH_Z},
    {WM_CREATE, 0, 0, 0, AfxSig_i_v_s, impl__OnCreate_CFrameWndEx__QEAAHPEAUtagCREATESTRUCTW___Z},
    {WM_NCMOUSEMOVE, 0, 0, 0, AfxSig_v_u_p, impl__OnNcMouseMove_CFrameWndEx__QEAAXIVCPoint___Z},
    {WM_NCHITTEST, 0, 0, 0, AfxSig_l_p, impl__OnNcHitTest_CFrameWndEx__QEAA_JVCPoint___Z},
    {WM_NCCALCSIZE, 0, 0, 0, AfxSig_v_b_NCCALCSIZEPARAMS, impl__OnNcCalcSize_CFrameWndEx__QEAAXHPEAUtagNCCALCSIZE_PARAMS___Z},
    {WM_LBUTTONUP, 0, 0, 0, AfxSig_v_u_p, impl__OnLButtonUp_CFrameWndEx__QEAAXIVCPoint___Z},
    {WM_MOUSEMOVE, 0, 0, 0, AfxSig_v_u_p, impl__OnMouseMove_CFrameWndEx__QEAAXIVCPoint___Z},
    {WM_LBUTTONDOWN, 0, 0, 0, AfxSig_v_u_p, impl__OnLButtonDown_CFrameWndEx__QEAAXIVCPoint___Z},
    {WM_WINDOWPOSCHANGED, 0, 0, 0, AfxSig_v_v_WINDOWPOS, impl__OnWindowPosChanged_CFrameWndEx__QEAAXPEAUtagWINDOWPOS___Z},
    {WM_ACTIVATEAPP, 0, 0, 0, AfxSig_v_u_u, impl__OnActivateApp_CFrameWndEx__QEAAXHK_Z},
    {WM_SYSCOLORCHANGE, 0, 0, 0, AfxSig_v_v_v, impl__OnSysColorChange_CFrameWndEx__QEAAXXZ},
    {WM_EXITSIZEMOVE, 0, 0, 0, AfxSig_v_v_v, impl__OnExitSizeMove_CFrameWndEx__QEAAXXZ},
    {WM_POWERBROADCAST, 0, 0, 0, AfxSig_u_u_l, impl__OnPowerBroadcast_CFrameWndEx__QEAAII_J_Z},
    {WM_DWMCOMPOSITIONCHANGED, 0, 0, 0, AfxSig_v_v_v, impl__OnCompositionChanged_CFrameWndEx__QEAAXXZ},
    {wmIdleupdatecmdui, 0, 0, 0, AfxSig_l_w_l, impl__OnIdleUpdateCmdUI_CFrameWndEx__QEAA_J_K_J_Z},
    {WM_SETTEXT, 0, 0, 0, AfxSig_i_v_S, impl__OnSetText_CFrameWndEx__QEAAHPEB_W_Z},
    {WM_COMMAND, updateUI, 0xe801, 0xe801, AfxSigCmdUI, impl__OnUpdatePaneMenu_CFrameWndEx__QEAAXPEAVCCmdUI___Z},
    {WM_COMMAND, 0, 0xe801, 0xe801, AfxSigCmd_EX, impl__OnPaneCheck_CFrameWndEx__QEAAHI_Z},
    {WM_COMMAND, updateUI, 0xe800, 0xe800, AfxSigCmdUI, impl__OnUpdatePaneMenu_CFrameWndEx__QEAAXPEAVCCmdUI___Z},
    {WM_COMMAND, 0, 0xe800, 0xe800, AfxSigCmd_EX, impl__OnPaneCheck_CFrameWndEx__QEAAHI_Z},
    {WM_COMMAND, updateUI, 0xe804, 0xe804, AfxSigCmdUI, impl__OnUpdatePaneMenu_CFrameWndEx__QEAAXPEAVCCmdUI___Z},
    {WM_COMMAND, 0, 0xe804, 0xe804, AfxSigCmd_EX, impl__OnPaneCheck_CFrameWndEx__QEAAHI_Z},
    {0xc000, 0, 0, 0, &impl__AFX_WM_TOOLBARMENU__3IA, impl__OnToolbarContextMenu_CFrameWndEx__QEAA_J_K_J_Z},
    {0xc000, 0, 0, 0, &impl__AFX_WM_CHANGEVISUALMANAGER__3IA, impl__OnChangeVisualManager_CFrameWndEx__QEAA_J_K_J_Z},
    {0xc000, 0, 0, 0, &impl__AFX_WM_POSTSETPREVIEWFRAME__3IA, impl__OnPostPreviewFrame_CFrameWndEx__QEAA_J_K_J_Z},
    {0xc000, 0, 0, 0, &impl__AFX_WM_CREATETOOLBAR__3IA, impl__OnToolbarCreateNew_CFrameWndEx__QEAA_J_K_J_Z},
    {0xc000, 0, 0, 0, &impl__AFX_WM_DELETETOOLBAR__3IA, impl__OnToolbarDelete_CFrameWndEx__QEAA_J_K_J_Z},
    {}
};

extern const Entry CMDIChildWnd[] = {
    {WM_MOUSEACTIVATE, 0, 0, 0, AfxSig_i_W_uu, impl__OnMouseActivate_CMDIChildWnd__IEAAHPEAVCWnd__II_Z},
    {WM_NCACTIVATE, 0, 0, 0, AfxSig_b_b_v, impl__OnNcActivate_CMDIChildWnd__IEAAHH_Z},
    {WM_MDIACTIVATE, 0, 0, 0, AfxSig_MDIACTIVATE, impl__OnMDIActivate_CMDIChildWnd__IEAAXHPEAVCWnd__0_Z},
    {WM_SIZE, 0, 0, 0, AfxSig_v_u_ii, impl__OnSize_CMDIChildWnd__IEAAXIHH_Z},
    {WM_WINDOWPOSCHANGING, 0, 0, 0, AfxSig_v_v_WINDOWPOS, impl__OnWindowPosChanging_CMDIChildWnd__IEAAXPEAUtagWINDOWPOS___Z},
    {WM_NCCREATE, 0, 0, 0, AfxSig_i_v_s, impl__OnNcCreate_CMDIChildWnd__IEAAHPEAUtagCREATESTRUCTW___Z},
    {WM_CREATE, 0, 0, 0, AfxSig_i_v_s, impl__OnCreate_CMDIChildWnd__IEAAHPEAUtagCREATESTRUCTW___Z},
    {WM_DESTROY, 0, 0, 0, AfxSig_v_v_v, impl__OnDestroy_CMDIChildWnd__IEAAXXZ},
    {WM_NOTIFY, 0xfdee, 0, 0xffff, AfxSigNotify_EX, impl__OnToolTipText_CMDIChildWnd__IEAAHIPEAUtagNMHDR__PEA_J_Z},
    {WM_NOTIFY, 0xfdf8, 0, 0xffff, AfxSigNotify_EX, impl__OnToolTipText_CMDIChildWnd__IEAAHIPEAUtagNMHDR__PEA_J_Z},
    {}
};

extern const Entry CMDIFrameWnd[] = {
    {wmIdleupdatecmdui, 0, 0, 0, AfxSig_v_v_v, impl__OnIdleUpdateCmdUI_CMDIFrameWnd__IEAAXXZ},
    {WM_COMMAND, updateUI, 0xe131, 0xe131, AfxSigCmdUI, impl__OnUpdateMDIWindowCmd_CMDIFrameWnd__IEAAXPEAVCCmdUI___Z},
    {WM_COMMAND, updateUI, 0xe132, 0xe132, AfxSigCmdUI, impl__OnUpdateMDIWindowCmd_CMDIFrameWnd__IEAAXPEAVCCmdUI___Z},
    {WM_COMMAND, updateUI, 0xe133, 0xe133, AfxSigCmdUI, impl__OnUpdateMDIWindowCmd_CMDIFrameWnd__IEAAXPEAVCCmdUI___Z},
    {WM_COMMAND, updateUI, 0xe134, 0xe134, AfxSigCmdUI, impl__OnUpdateMDIWindowCmd_CMDIFrameWnd__IEAAXPEAVCCmdUI___Z},
    {WM_SIZE, 0, 0, 0, AfxSig_v_u_ii, impl__OnSize_CMDIFrameWnd__IEAAXIHH_Z},
    {WM_COMMAND, 0, 0xe131, 0xe131, AfxSigCmd_EX, impl__OnMDIWindowCmd_CMDIFrameWnd__IEAAHI_Z},
    {WM_COMMAND, 0, 0xe132, 0xe132, AfxSigCmd_EX, impl__OnMDIWindowCmd_CMDIFrameWnd__IEAAHI_Z},
    {WM_COMMAND, 0, 0xe133, 0xe133, AfxSigCmd_EX, impl__OnMDIWindowCmd_CMDIFrameWnd__IEAAHI_Z},
    {WM_COMMAND, 0, 0xe134, 0xe134, AfxSigCmd_EX, impl__OnMDIWindowCmd_CMDIFrameWnd__IEAAHI_Z},
    {WM_COMMAND, updateUI, 0xe130, 0xe130, AfxSigCmdUI, impl__OnUpdateMDIWindowCmd_CMDIFrameWnd__IEAAXPEAVCCmdUI___Z},
    {WM_COMMAND, 0, 0xe130, 0xe130, AfxSigCmd_v, impl__OnWindowNew_CMDIFrameWnd__IEAAXXZ},
    {WM_DESTROY, 0, 0, 0, AfxSig_v_v_v, impl__OnDestroy_CMDIFrameWnd__IEAAXXZ},
    {wmCommandhelp, 0, 0, 0, AfxSig_l_w_l, impl__OnCommandHelp_CMDIFrameWnd__IEAA_J_K_J_Z},
    {WM_MENUCHAR, 0, 0, 0, AfxSig_l_uu_M, impl__OnMenuChar_CMDIFrameWnd__IEAA_JIIPEAVCMenu___Z},
    {}
};

extern const Entry CMDIFrameWndEx[] = {
    {WM_MENUCHAR, 0, 0, 0, AfxSig_l_uu_M, impl__OnMenuChar_CMDIFrameWndEx__IEAA_JIIPEAVCMenu___Z},
    {WM_WINDOWPOSCHANGED, 0, 0, 0, AfxSig_v_v_WINDOWPOS, impl__OnWindowPosChanged_CMDIFrameWndEx__IEAAXPEAUtagWINDOWPOS___Z},
    {WM_ACTIVATE, 0, 0, 0, AfxSig_ACTIVATE, impl__OnActivate_CMDIFrameWndEx__IEAAXIPEAVCWnd__H_Z},
    {WM_CLOSE, 0, 0, 0, AfxSig_v_v_v, impl__OnClose_CMDIFrameWndEx__IEAAXXZ},
    {WM_DESTROY, 0, 0, 0, AfxSig_v_v_v, impl__OnDestroy_CMDIFrameWndEx__IEAAXXZ},
    {WM_CREATE, 0, 0, 0, AfxSig_i_v_s, impl__OnCreate_CMDIFrameWndEx__IEAAHPEAUtagCREATESTRUCTW___Z},
    {WM_SIZE, 0, 0, 0, AfxSig_v_u_ii, impl__OnSize_CMDIFrameWndEx__IEAAXIHH_Z},
    {WM_GETMINMAXINFO, 0, 0, 0, AfxSig_v_v_s, impl__OnGetMinMaxInfo_CMDIFrameWndEx__IEAAXPEAUtagMINMAXINFO___Z},
    {WM_CONTEXTMENU, 0, 0, 0, AfxSig_v_W_p, impl__OnContextMenu_CMDIFrameWndEx__IEAAXPEAVCWnd__VCPoint___Z},
    {WM_NCPAINT, 0, 0, 0, AfxSig_v_v_v, impl__OnNcPaint_CMDIFrameWndEx__IEAAXXZ},
    {WM_NCACTIVATE, 0, 0, 0, AfxSig_b_b_v, impl__OnNcActivate_CMDIFrameWndEx__IEAAHH_Z},
    {WM_NCMOUSEMOVE, 0, 0, 0, AfxSig_v_u_p, impl__OnNcMouseMove_CMDIFrameWndEx__IEAAXIVCPoint___Z},
    {WM_NCHITTEST, 0, 0, 0, AfxSig_l_p, impl__OnNcHitTest_CMDIFrameWndEx__IEAA_JVCPoint___Z},
    {WM_NCCALCSIZE, 0, 0, 0, AfxSig_v_b_NCCALCSIZEPARAMS, impl__OnNcCalcSize_CMDIFrameWndEx__IEAAXHPEAUtagNCCALCSIZE_PARAMS___Z},
    {WM_LBUTTONUP, 0, 0, 0, AfxSig_v_u_p, impl__OnLButtonUp_CMDIFrameWndEx__IEAAXIVCPoint___Z},
    {WM_MOUSEMOVE, 0, 0, 0, AfxSig_v_u_p, impl__OnMouseMove_CMDIFrameWndEx__IEAAXIVCPoint___Z},
    {WM_LBUTTONDOWN, 0, 0, 0, AfxSig_v_u_p, impl__OnLButtonDown_CMDIFrameWndEx__IEAAXIVCPoint___Z},
    {WM_ACTIVATEAPP, 0, 0, 0, AfxSig_v_u_u, impl__OnActivateApp_CMDIFrameWndEx__IEAAXHK_Z},
    {WM_SYSCOLORCHANGE, 0, 0, 0, AfxSig_v_v_v, impl__OnSysColorChange_CMDIFrameWndEx__IEAAXXZ},
    {WM_EXITSIZEMOVE, 0, 0, 0, AfxSig_v_v_v, impl__OnExitSizeMove_CMDIFrameWndEx__IEAAXXZ},
    {WM_DWMCOMPOSITIONCHANGED, 0, 0, 0, AfxSig_v_v_v, impl__OnCompositionChanged_CMDIFrameWndEx__IEAAXXZ},
    {WM_POWERBROADCAST, 0, 0, 0, AfxSig_u_u_l, impl__OnPowerBroadcast_CMDIFrameWndEx__IEAAII_J_Z},
    {wmIdleupdatecmdui, 0, 0, 0, AfxSig_l_w_l, impl__OnIdleUpdateCmdUI_CMDIFrameWndEx__IEAA_J_K_J_Z},
    {WM_SETTEXT, 0, 0, 0, AfxSig_i_v_S, impl__OnSetText_CMDIFrameWndEx__IEAAHPEB_W_Z},
    {WM_COMMAND, 0, 0xe145, 0xe145, AfxSigCmd_v, impl__OnContextHelp_CMDIFrameWndEx__IEAAXXZ},
    {WM_COMMAND, updateUI, 0xe801, 0xe801, AfxSigCmdUI, impl__OnUpdatePaneMenu_CMDIFrameWndEx__IEAAXPEAVCCmdUI___Z},
    {WM_COMMAND, 0, 0xe801, 0xe801, AfxSigCmd_EX, impl__OnPaneCheck_CMDIFrameWndEx__IEAAHI_Z},
    {WM_COMMAND, updateUI, 0xe800, 0xe800, AfxSigCmdUI, impl__OnUpdatePaneMenu_CMDIFrameWndEx__IEAAXPEAVCCmdUI___Z},
    {WM_COMMAND, 0, 0xe800, 0xe800, AfxSigCmd_EX, impl__OnPaneCheck_CMDIFrameWndEx__IEAAHI_Z},
    {WM_COMMAND, updateUI, 0xe804, 0xe804, AfxSigCmdUI, impl__OnUpdatePaneMenu_CMDIFrameWndEx__IEAAXPEAVCCmdUI___Z},
    {WM_COMMAND, 0, 0xe804, 0xe804, AfxSigCmd_EX, impl__OnPaneCheck_CMDIFrameWndEx__IEAAHI_Z},
    {WM_COMMAND, 0, 0xe130, 0xe130, AfxSigCmd_v, impl__OnWindowNew_CMDIFrameWndEx__IEAAXXZ},
    {0xc000, 0, 0, 0, &impl__AFX_WM_TOOLBARMENU__3IA, impl__OnToolbarContextMenu_CMDIFrameWndEx__IEAA_J_K_J_Z},
    {0xc000, 0, 0, 0, &impl__AFX_WM_CHANGEVISUALMANAGER__3IA, impl__OnChangeVisualManager_CMDIFrameWndEx__IEAA_J_K_J_Z},
    {0xc000, 0, 0, 0, &impl__AFX_WM_POSTSETPREVIEWFRAME__3IA, impl__CreateDocumentWindow_CMDIFrameWndEx__UEAAPEAVCMDIChildWndEx__PEB_WPEAVCObject___Z},
    {0xc000, 0, 0, 0, &impl__AFX_WM_CREATETOOLBAR__3IA, impl__OnToolbarCreateNew_CMDIFrameWndEx__IEAA_J_K_J_Z},
    {0xc000, 0, 0, 0, &impl__AFX_WM_DELETETOOLBAR__3IA, impl__OnToolbarDelete_CMDIFrameWndEx__IEAA_J_K_J_Z},
    {0xc000, 0, 0, 0, &impl__AFX_WM_AFTER_TASKBAR_ACTIVATE__3IA, impl__OnAfterTaskbarActivate_CMDIFrameWndEx__IEAA_J_K_J_Z},
    {}
};

extern const Entry CMFCColorPopupMenu[] = {
    {WM_CREATE, 0, 0, 0, AfxSig_i_v_s, impl__OnCreate_CMFCColorPopupMenu__IEAAHPEAUtagCREATESTRUCTW___Z},
    {}
};

extern const Entry CMFCDropDownListBox[] = {
    {WM_KEYDOWN, 0, 0, 0, AfxSig_v_u_uu, impl__OnKeyDown_CMFCDropDownListBox__IEAAXIII_Z},
    {}
};

extern const Entry CMFCEditBrowseCtrl[] = {
    {WM_LBUTTONUP, 0, 0, 0, AfxSig_v_u_p, impl__OnLButtonUp_CMFCEditBrowseCtrl__IEAAXIVCPoint___Z},
    {WM_MOUSEMOVE, 0, 0, 0, AfxSig_v_u_p, impl__OnMouseMove_CMFCEditBrowseCtrl__IEAAXIVCPoint___Z},
    {WM_NCCALCSIZE, 0, 0, 0, AfxSig_v_b_NCCALCSIZEPARAMS, impl__OnNcCalcSize_CMFCEditBrowseCtrl__IEAAXHPEAUtagNCCALCSIZE_PARAMS___Z},
    {WM_NCPAINT, 0, 0, 0, AfxSig_v_v_v, impl__OnNcPaint_CMFCEditBrowseCtrl__IEAAXXZ},
    {WM_NCHITTEST, 0, 0, 0, AfxSig_l_p, impl__OnNcHitTest_CMFCEditBrowseCtrl__IEAA_JVCPoint___Z},
    {WM_NCLBUTTONDBLCLK, 0, 0, 0, AfxSig_v_u_p, impl__OnNcLButtonDblClk_CMFCEditBrowseCtrl__IEAAXIVCPoint___Z},
    {WM_NCMOUSEMOVE, 0, 0, 0, AfxSig_v_u_p, impl__OnNcMouseMove_CMFCEditBrowseCtrl__IEAAXIVCPoint___Z},
    {WM_CANCELMODE, 0, 0, 0, AfxSig_v_v_v, impl__OnCancelMode_CMFCEditBrowseCtrl__IEAAXXZ},
    {WM_LBUTTONDOWN, 0, 0, 0, AfxSig_v_u_p, impl__OnLButtonDown_CMFCEditBrowseCtrl__IEAAXIVCPoint___Z},
    {WM_RBUTTONDOWN, 0, 0, 0, AfxSig_v_u_p, impl__OnRButtonDown_CMFCEditBrowseCtrl__IEAAXIVCPoint___Z},
    {WM_RBUTTONUP, 0, 0, 0, AfxSig_v_u_p, impl__OnRButtonDown_CMFCEditBrowseCtrl__IEAAXIVCPoint___Z},
    {wmMfcInitctrl, 0, 0, 0, AfxSig_l_w_l, impl__OnInitControl_CMFCEditBrowseCtrl__IEAA_J_K_J_Z},
    {}
};

extern const Entry CMFCHeaderCtrl[] = {
    {WM_ERASEBKGND, 0, 0, 0, AfxSig_b_D_v, impl__OnEraseBkgnd_CMFCHeaderCtrl__IEAAHPEAVCDC___Z},
    {WM_PAINT, 0, 0, 0, AfxSig_v_v_v, impl__OnPaint_CMFCHeaderCtrl__IEAAXXZ},
    {WM_LBUTTONDOWN, 0, 0, 0, AfxSig_v_u_p, impl__OnLButtonDown_CMFCHeaderCtrl__IEAAXIVCPoint___Z},
    {WM_LBUTTONUP, 0, 0, 0, AfxSig_v_u_p, impl__OnLButtonUp_CMFCHeaderCtrl__IEAAXIVCPoint___Z},
    {WM_MOUSEMOVE, 0, 0, 0, AfxSig_v_u_p, impl__OnMouseMove_CMFCHeaderCtrl__IEAAXIVCPoint___Z},
    {WM_CANCELMODE, 0, 0, 0, AfxSig_v_v_v, impl__OnCancelMode_CMFCHeaderCtrl__IEAAXXZ},
    {WM_CREATE, 0, 0, 0, AfxSig_i_v_s, impl__OnCreate_CMFCHeaderCtrl__IEAAHPEAUtagCREATESTRUCTW___Z},
    {WM_MOUSELEAVE, 0, 0, 0, AfxSig_v_v_v, impl__OnMouseLeave_CMFCHeaderCtrl__IEAAXXZ},
    {WM_SETFONT, 0, 0, 0, AfxSig_v_F_b, impl__OnSetFont_CMFCHeaderCtrl__IEAAXPEAVCFont__H_Z},
    {}
};

extern const Entry CMFCKeyMapDialog[] = {
    {WM_SIZE, 0, 0, 0, AfxSig_v_u_ii, impl__OnSize_CMFCKeyMapDialog__IEAAXIHH_Z},
    {WM_DESTROY, 0, 0, 0, AfxSig_v_v_v, impl__OnDestroy_CMFCKeyMapDialog__IEAAXXZ},
    {WM_COMMAND, 1, 0x4102, 0x4102, AfxSigCmd_v, impl__OnSelchangeViewType_CMFCKeyMapDialog__IEAAXXZ},
    {WM_COMMAND, 1, 0x40d9, 0x40d9, AfxSigCmd_v, impl__OnSelchangeCategory_CMFCKeyMapDialog__IEAAXXZ},
    {WM_COMMAND, 0, 0x425f, 0x425f, AfxSigCmd_v, impl__OnCopy_CMFCKeyMapDialog__IEAAXXZ},
    {WM_COMMAND, 0, 0x425e, 0x425e, AfxSigCmd_v, impl__OnPrint_CMFCKeyMapDialog__IEAAXXZ},
    {}
};

extern const Entry CMFCListCtrl[] = {
    {WM_CREATE, 0, 0, 0, AfxSig_i_v_s, impl__OnCreate_CMFCListCtrl__IEAAHPEAUtagCREATESTRUCTW___Z},
    {WM_ERASEBKGND, 0, 0, 0, AfxSig_b_D_v, impl__OnEraseBkgnd_CMFCListCtrl__IEAAHPEAVCDC___Z},
    {WM_SYSCOLORCHANGE, 0, 0, 0, AfxSig_v_v_v, impl__OnSysColorChange_CMFCListCtrl__IEAAXXZ},
    {WM_SIZE, 0, 0, 0, AfxSig_v_u_ii, impl__OnSize_CMFCListCtrl__IEAAXIHH_Z},
    {WM_STYLECHANGED, 0, 0, 0, AfxSig_v_w_l, impl__OnStyleChanged_CMFCListCtrl__IEAAXHPEAUtagSTYLESTRUCT___Z},
    {reflected + WM_NOTIFY, 0xfff4, 0, 0, AfxSigNotify_v, impl__OnCustomDraw_CMFCListCtrl__IEAAXPEAUtagNMHDR__PEA_J_Z},
    {reflected + WM_NOTIFY, 0xff94, 0, 0, AfxSigNotify_v, impl__OnColumnClick_CMFCListCtrl__IEAAXPEAUtagNMHDR__PEA_J_Z},
    {}
};

extern const Entry CMFCMaskedEdit[] = {
    {WM_CHAR, 0, 0, 0, AfxSig_v_u_uu, impl__OnChar_CMFCMaskedEdit__IEAAXIII_Z},
    {WM_KEYDOWN, 0, 0, 0, AfxSig_v_u_uu, impl__OnKeyDown_CMFCMaskedEdit__IEAAXIII_Z},
    {WM_LBUTTONUP, 0, 0, 0, AfxSig_v_u_p, impl__OnLButtonUp_CMFCMaskedEdit__IEAAXIVCPoint___Z},
    {WM_CREATE, 0, 0, 0, AfxSig_i_v_s, impl__OnCreate_CMFCMaskedEdit__IEAAHPEAUtagCREATESTRUCTW___Z},
    {reflected + WM_COMMAND, 0x100, 0, 0, AfxSigCmd_v, impl__OnSetFocusR_CMFCMaskedEdit__IEAAXXZ},
    {WM_CUT, 0, 0, 0, AfxSig_v_v_v, impl__OnClear_CMFCMaskedEdit__IEAAXXZ},
    {WM_CLEAR, 0, 0, 0, AfxSig_v_v_v, impl__OnClear_CMFCMaskedEdit__IEAAXXZ},
    {WM_PASTE, 0, 0, 0, AfxSig_v_v_v, impl__OnPaste_CMFCMaskedEdit__IEAAXXZ},
    {WM_SETTEXT, 0, 0, 0, AfxSig_i_v_S, impl__OnSetText_CMFCMaskedEdit__IEAAHPEB_W_Z},
    {WM_GETTEXT, 0, 0, 0, AfxSig_i_i_s, impl__OnGetText_CMFCMaskedEdit__IEAAHHPEA_W_Z},
    {WM_GETTEXTLENGTH, 0, 0, 0, AfxSig_u_v_v, impl__OnGetTextLength_CMFCMaskedEdit__IEAAIXZ},
    {wmMfcInitctrl, 0, 0, 0, AfxSig_l_w_l, impl__OnInitControl_CMFCMaskedEdit__IEAA_J_K_J_Z},
    {}
};

extern const Entry CMFCMenuBar[] = {
    {WM_CREATE, 0, 0, 0, AfxSig_i_v_s, impl__OnCreate_CMFCMenuBar__IEAAHPEAUtagCREATESTRUCTW___Z},
    {WM_LBUTTONDOWN, 0, 0, 0, AfxSig_v_u_p, impl__OnLButtonDown_CMFCMenuBar__IEAAXIVCPoint___Z},
    {WM_SETFOCUS, 0, 0, 0, AfxSig_v_W_v, impl__OnSetFocus_CMFCMenuBar__IEAAXPEAVCWnd___Z},
    {WM_TIMER, 0, 0, 0, AfxSig_v_up_v, impl__OnTimer_CMFCMenuBar__IEAAX_K_Z},
    {WM_LBUTTONDBLCLK, 0, 0, 0, AfxSig_v_u_p, impl__OnLButtonDblClk_CMFCMenuBar__IEAAXIVCPoint___Z},
    {WM_SETTINGCHANGE, 0, 0, 0, AfxSig_v_u_cs, impl__OnSettingChange_CMFCMenuBar__IEAAXIPEB_W_Z},
    {}
};

extern const Entry CMFCMousePropertyPage[] = {
    {WM_COMMAND, 0, 0x40f8, 0x40f8, AfxSigCmd_v, impl__OnNoDblcliick_CMFCMousePropertyPage__IEAAXXZ},
    {WM_COMMAND, 0, 0x40f9, 0x40f9, AfxSigCmd_v, impl__OnUseDblcliick_CMFCMousePropertyPage__IEAAXXZ},
    {WM_COMMAND, 1, 0x40fa, 0x40fa, AfxSigCmd_v, impl__OnSelchangeListOfCommands_CMFCMousePropertyPage__IEAAXXZ},
    {WM_NOTIFY, 0xff9b, 0x40f7, 0x40f7, AfxSigNotify_v, impl__OnItemchangedListViews_CMFCMousePropertyPage__IEAAXPEAUtagNMHDR__PEA_J_Z},
    {}
};

extern const Entry CMFCOutlookBarPaneAdapter[] = {
    {WM_NCDESTROY, 0, 0, 0, AfxSig_v_v_v, impl__OnNcDestroy_CMFCOutlookBarPaneAdapter__IEAAXXZ},
    {}
};

extern const Entry CMFCOutlookBarTabCtrl[] = {
    {WM_SIZE, 0, 0, 0, AfxSig_v_u_ii, impl__OnSize_CMFCOutlookBarTabCtrl__IEAAXIHH_Z},
    {WM_PAINT, 0, 0, 0, AfxSig_v_v_v, impl__OnPaint_CMFCOutlookBarTabCtrl__IEAAXXZ},
    {WM_SETCURSOR, 0, 0, 0, AfxSig_b_W_uu, impl__OnSetCursor_CMFCOutlookBarTabCtrl__IEAAHPEAVCWnd__II_Z},
    {WM_ERASEBKGND, 0, 0, 0, AfxSig_b_D_v, impl__OnEraseBkgnd_CMFCOutlookBarTabCtrl__IEAAHPEAVCDC___Z},
    {WM_CREATE, 0, 0, 0, AfxSig_i_v_s, impl__OnCreate_CMFCOutlookBarTabCtrl__IEAAHPEAUtagCREATESTRUCTW___Z},
    {WM_LBUTTONDOWN, 0, 0, 0, AfxSig_v_u_p, impl__OnLButtonDown_CMFCOutlookBarTabCtrl__IEAAXIVCPoint___Z},
    {WM_LBUTTONUP, 0, 0, 0, AfxSig_v_u_p, impl__OnLButtonUp_CMFCOutlookBarTabCtrl__IEAAXIVCPoint___Z},
    {WM_MOUSEMOVE, 0, 0, 0, AfxSig_v_u_p, impl__OnMouseMove_CMFCOutlookBarTabCtrl__IEAAXIVCPoint___Z},
    {WM_CANCELMODE, 0, 0, 0, AfxSig_v_v_v, impl__OnCancelMode_CMFCOutlookBarTabCtrl__IEAAXXZ},
    {WM_COMMAND, 0, 0xf200, 0xf20a, AfxSigCmd_RANGE, impl__OnToolbarCommand_CMFCOutlookBarTabCtrl__IEAAXI_Z},
    {WM_COMMAND, updateUI, 0xf200, 0xf20a, AfxSigCmdUI, impl__OnUpdateToolbarCommand_CMFCOutlookBarTabCtrl__IEAAXPEAVCCmdUI___Z},
    {}
};

extern const Entry CMFCOutlookBarToolBar[] = {
    {WM_SETCURSOR, 0, 0, 0, AfxSig_b_W_uu, impl__OnSetCursor_CMFCOutlookBarToolBar__QEAAHPEAVCWnd__II_Z},
    {WM_NCCALCSIZE, 0, 0, 0, AfxSig_v_b_NCCALCSIZEPARAMS, impl__OnNcCalcSize_CMFCOutlookBarToolBar__QEAAXHPEAUtagNCCALCSIZE_PARAMS___Z},
    {WM_NCPAINT, 0, 0, 0, AfxSig_v_v_v, impl__OnNcCalcSize_CMFCOutlookBarToolBar__QEAAXHPEAUtagNCCALCSIZE_PARAMS___Z},
    {}
};

extern const Entry CMFCPreviewCtrlImpl[] = {
    {WM_NCDESTROY, 0, 0, 0, AfxSig_v_v_v, impl__OnNcDestroy_CMFCPreviewCtrlImpl__QEAAXXZ},
    {WM_PAINT, 0, 0, 0, AfxSig_v_v_v, impl__OnPaint_CMFCPreviewCtrlImpl__QEAAXXZ},
    {WM_ERASEBKGND, 0, 0, 0, AfxSig_b_D_v, impl__OnEraseBkgnd_CMFCPreviewCtrlImpl__QEAAHPEAVCDC___Z},
    {WM_SIZE, 0, 0, 0, AfxSig_v_u_ii, impl__OnSize_CMFCPreviewCtrlImpl__QEAAXIHH_Z},
    {}
};

extern const Entry CMFCPrintPreviewToolBar[] = {
    {WM_CONTEXTMENU, 0, 0, 0, AfxSig_v_W_p, impl__OnContextMenu_CMFCPrintPreviewToolBar__IEAAXPEAVCWnd__VCPoint___Z},
    {WM_DESTROY, 0, 0, 0, AfxSig_v_v_v, impl__OnDestroy_CMFCPrintPreviewToolBar__IEAAXXZ},
    {}
};

extern const Entry CMFCPropertyGridCtrl[] = {
    {WM_CREATE, 0, 0, 0, AfxSig_i_v_s, impl__OnCreate_CMFCPropertyGridCtrl__IEAAHPEAUtagCREATESTRUCTW___Z},
    {WM_SIZE, 0, 0, 0, AfxSig_v_u_ii, impl__OnSize_CMFCPropertyGridCtrl__IEAAXIHH_Z},
    {WM_PAINT, 0, 0, 0, AfxSig_v_v_v, impl__OnPaint_CMFCPropertyGridCtrl__IEAAXXZ},
    {WM_ERASEBKGND, 0, 0, 0, AfxSig_b_D_v, impl__get_accHelp_CMFCPropertyGridCtrl__UEAAJUtagVARIANT__PEAPEA_W_Z},
    {WM_LBUTTONDOWN, 0, 0, 0, AfxSig_v_u_p, impl__OnLButtonDown_CMFCPropertyGridCtrl__IEAAXIVCPoint___Z},
    {WM_CANCELMODE, 0, 0, 0, AfxSig_v_v_v, impl__OnCancelMode_CMFCPropertyGridCtrl__IEAAXXZ},
    {WM_KILLFOCUS, 0, 0, 0, AfxSig_v_W_v, impl__OnKillFocus_CMFCPropertyGridCtrl__IEAAXPEAVCWnd___Z},
    {WM_GETDLGCODE, 0, 0, 0, AfxSig_u_v_v, impl__OnGetDlgCode_CMFCPropertyGridCtrl__IEAAIXZ},
    {WM_VSCROLL, 0, 0, 0, AfxSig_SCROLL, impl__OnVScroll_CMFCPropertyGridCtrl__IEAAXIIPEAVCScrollBar___Z},
    {WM_MOUSEWHEEL, 0, 0, 0, AfxSig_MOUSEWHEEL, impl__OnMouseWheel_CMFCPropertyGridCtrl__IEAAHIFVCPoint___Z},
    {WM_LBUTTONDBLCLK, 0, 0, 0, AfxSig_v_u_p, impl__OnLButtonDblClk_CMFCPropertyGridCtrl__IEAAXIVCPoint___Z},
    {WM_SETCURSOR, 0, 0, 0, AfxSig_b_W_uu, impl__OnSetCursor_CMFCPropertyGridCtrl__IEAAHPEAVCWnd__II_Z},
    {WM_KEYDOWN, 0, 0, 0, AfxSig_v_u_uu, impl__OnKeyDown_CMFCPropertyGridCtrl__IEAAXIII_Z},
    {WM_CHAR, 0, 0, 0, AfxSig_v_u_uu, impl__OnChar_CMFCPropertyGridCtrl__IEAAXIII_Z},
    {WM_SETFOCUS, 0, 0, 0, AfxSig_v_W_v, impl__OnSetFocus_CMFCPropertyGridCtrl__IEAAXPEAVCWnd___Z},
    {0x19, 0, 0, 0, AfxSig_CTLCOLOR, impl__OnCtlColor_CMFCPropertyGridCtrl__IEAAPEAUHBRUSH____PEAVCDC__PEAVCWnd__I_Z},
    {WM_DESTROY, 0, 0, 0, AfxSig_v_v_v, impl__OnDestroy_CMFCPropertyGridCtrl__IEAAXXZ},
    {WM_MOUSEMOVE, 0, 0, 0, AfxSig_v_u_p, impl__OnMouseMove_CMFCPropertyGridCtrl__IEAAXIVCPoint___Z},
    {WM_LBUTTONUP, 0, 0, 0, AfxSig_v_u_p, impl__OnLButtonUp_CMFCPropertyGridCtrl__IEAAXIVCPoint___Z},
    {WM_NCCALCSIZE, 0, 0, 0, AfxSig_v_b_NCCALCSIZEPARAMS, impl__OnNcCalcSize_CMFCPropertyGridCtrl__IEAAXHPEAUtagNCCALCSIZE_PARAMS___Z},
    {WM_NCPAINT, 0, 0, 0, AfxSig_v_v_v, impl__OnNcPaint_CMFCPropertyGridCtrl__IEAAXXZ},
    {WM_RBUTTONDOWN, 0, 0, 0, AfxSig_v_u_p, impl__OnRButtonDown_CMFCPropertyGridCtrl__IEAAXIVCPoint___Z},
    {WM_STYLECHANGED, 0, 0, 0, AfxSig_v_w_l, impl__OnStyleChanged_CMFCPropertyGridCtrl__IEAAXHPEAUtagSTYLESTRUCT___Z},
    {WM_SETFONT, 0, 0, 0, AfxSig_v_F_b, impl__OnSetFont_CMFCPropertyGridCtrl__IEAAXPEAVCFont__H_Z},
    {WM_GETFONT, 0, 0, 0, AfxSig_h_v_v, impl__OnGetFont_CMFCPropertyGridCtrl__IEAAPEAUHFONT____XZ},
    {0x465, 0, 0, 0, AfxSig_l_w_l, impl__OnUpdateSpin_CMFCPropertyGridCtrl__IEAA_J_K_J_Z},
    {WM_GETOBJECT, 0, 0, 0, AfxSig_l_w_l, impl__OnGetObject_CMFCPropertyGridCtrl__IEAA_J_K_J_Z},
    {wmMfcInitctrl, 0, 0, 0, AfxSig_l_w_l, impl__OnInitControl_CMFCPropertyGridCtrl__IEAA_J_K_J_Z},
    {WM_NOTIFY, 0xfebf, 1, 1, AfxSigNotify_v, impl__OnHeaderItemChanged_CMFCPropertyGridCtrl__IEAAXPEAUtagNMHDR__PEA_J_Z},
    {WM_NOTIFY, 0xfeb8, 1, 1, AfxSigNotify_v, impl__OnHeaderTrack_CMFCPropertyGridCtrl__IEAAXPEAUtagNMHDR__PEA_J_Z},
    {WM_NOTIFY, 0xfeb9, 1, 1, AfxSigNotify_v, impl__OnHeaderEndTrack_CMFCPropertyGridCtrl__IEAAXPEAUtagNMHDR__PEA_J_Z},
    {WM_NOTIFY, 0xfd2e, 3, 3, AfxSigNotify_v, impl__OnSpinDeltaPos_CMFCPropertyGridCtrl__IEAAXPEAUtagNMHDR__PEA_J_Z},
    {WM_NOTIFY, 0xfdee, 0, 0xffff, AfxSigNotify_EX, impl__OnNeedTipText_CMFCPropertyGridCtrl__IEAAHIPEAUtagNMHDR__PEA_J_Z},
    {WM_COMMAND, 0x200, 3, 3, AfxSigCmd_v, impl__OnEditKillFocus_CMFCPropertyGridCtrl__IEAAXXZ},
    {WM_COMMAND, 9, 3, 3, AfxSigCmd_v, impl__OnSelectCombo_CMFCPropertyGridCtrl__IEAAXXZ},
    {WM_COMMAND, 8, 3, 3, AfxSigCmd_v, impl__OnCloseCombo_CMFCPropertyGridCtrl__IEAAXXZ},
    {WM_COMMAND, 4, 3, 3, AfxSigCmd_v, impl__OnComboKillFocus_CMFCPropertyGridCtrl__IEAAXXZ},
    {WM_PRINTCLIENT, 0, 0, 0, AfxSig_l_D_u, impl__OnPrintClient_CMFCPropertyGridCtrl__IEAA_JPEAVCDC__I_Z},
    {}
};

extern const Entry CMFCPropertyGridToolTipCtrl[] = {
    {WM_ERASEBKGND, 0, 0, 0, AfxSig_b_D_v, impl__OnEraseBkgnd_CMFCPropertyGridToolTipCtrl__IEAAHPEAVCDC___Z},
    {WM_PAINT, 0, 0, 0, AfxSig_v_v_v, impl__OnPaint_CMFCPropertyGridToolTipCtrl__IEAAXXZ},
    {WM_SETFONT, 0, 0, 0, AfxSig_v_F_b, impl__OnSetFont_CMFCPropertyGridToolTipCtrl__IEAAXPEAVCFont__H_Z},
    {}
};

extern const Entry CMFCPropertyPage[] = {
    {WM_ACTIVATE, 0, 0, 0, AfxSig_ACTIVATE, impl__OnActivate_CMFCPropertyPage__IEAAXIPEAVCWnd__H_Z},
    {WM_NCACTIVATE, 0, 0, 0, AfxSig_b_b_v, impl__OnNcActivate_CMFCPropertyPage__IEAAHH_Z},
    {WM_ERASEBKGND, 0, 0, 0, AfxSig_b_D_v, impl__OnEraseBkgnd_CMFCPropertyPage__IEAAHPEAVCDC___Z},
    {}
};

extern const Entry CMFCPropertySheet[] = {
    {WM_SYSCOLORCHANGE, 0, 0, 0, AfxSig_v_v_v, impl__OnSysColorChange_CMFCPropertySheet__IEAAXXZ},
    {WM_SETTINGCHANGE, 0, 0, 0, AfxSig_v_u_cs, impl__OnSettingChange_CMFCPropertySheet__IEAAXIPEB_W_Z},
    {0x7e9, 0, 0, 0, AfxSig_l_w_l, impl__OnAfterActivatePage_CMFCPropertySheet__IEAA_J_K_J_Z},
    {WM_NOTIFY, 0xfe6e, 0x65, 0x65, AfxSigNotify_v, impl__OnSelectTree_CMFCPropertySheet__IEAAXPEAUtagNMHDR__PEA_J_Z},
    {WM_NOTIFY, 0xfe3d, 0x65, 0x65, AfxSigNotify_v, impl__OnSelectTree_CMFCPropertySheet__IEAAXPEAUtagNMHDR__PEA_J_Z},
    {WM_NOTIFY, 0xfe6d, 0x65, 0x65, AfxSigNotify_v, impl__OnGetDispInfo_CMFCPropertySheet__IEAAXPEAUtagNMHDR__PEA_J_Z},
    {WM_NOTIFY, 0xfe3c, 0x65, 0x65, AfxSigNotify_v, impl__OnGetDispInfo_CMFCPropertySheet__IEAAXPEAUtagNMHDR__PEA_J_Z},
    {WM_COMMAND, 1, 0x67, 0x67, AfxSigCmd_v, impl__OnSelectList_CMFCPropertySheet__IEAAXXZ},
    {}
};

extern const Entry CMFCPropertySheetListBox[] = {
    {reflected + WM_DRAWITEM, 0, 0, 0, AfxSig_v_v_s, DrawReflectedItem},
    {reflected + WM_MEASUREITEM, 0, 0, 0, AfxSig_v_v_s, MeasureReflectedItem},
    {WM_MOUSEMOVE, 0, 0, 0, AfxSig_v_u_p, impl__OnMouseMove_CMFCPropertySheetListBox__AEAAXIVCPoint___Z},
    {WM_MOUSELEAVE, 0, 0, 0, AfxSig_v_v_v, impl__OnMouseLeave_CMFCPropertySheetListBox__AEAAXXZ},
    {}
};

extern const Entry CMFCReBar[] = {
    {WM_NCCREATE, 0, 0, 0, AfxSig_i_v_s, impl__OnNcCreate_CMFCReBar__IEAAHPEAUtagCREATESTRUCTW___Z},
    {WM_PAINT, 0, 0, 0, AfxSig_v_v_v, impl__OnEraseBkgnd_CMFCReBar__IEAAHPEAVCDC___Z},
    {WM_NCCALCSIZE, 0, 0, 0, AfxSig_v_b_NCCALCSIZEPARAMS, impl__OnNcCalcSize_CMFCReBar__IEAAXHPEAUtagNCCALCSIZE_PARAMS___Z},
    {WM_ERASEBKGND, 0, 0, 0, AfxSig_b_D_v, impl__OnEraseBkgnd_CMFCReBar__IEAAHPEAVCDC___Z},
    {WM_NCPAINT, 0, 0, 0, AfxSig_v_v_v, impl__OnNcPaint_CMFCReBar__IEAAXXZ},
    {WM_LBUTTONDOWN, 0, 0, 0, AfxSig_v_u_p, impl__OnEraseBkgnd_CMFCReBar__IEAAHPEAVCDC___Z},
    {WM_LBUTTONUP, 0, 0, 0, AfxSig_v_u_p, impl__OnEraseBkgnd_CMFCReBar__IEAAHPEAVCDC___Z},
    {WM_MOUSEMOVE, 0, 0, 0, AfxSig_v_u_p, impl__OnEraseBkgnd_CMFCReBar__IEAAHPEAVCDC___Z},
    {0x423, 0, 0, 0, AfxSig_l_w_l, impl__OnShowBand_CMFCReBar__IEAA_J_K_J_Z},
    {wmRecalcparent, 0, 0, 0, AfxSig_v_v_v, impl__OnRecalcParent_CMFCReBar__IEAAXXZ},
    {reflected + WM_NOTIFY, 0xfcc1, 0, 0, AfxSigNotify_v, impl__OnHeightChange_CMFCReBar__IEAAXPEAUtagNMHDR__PEA_J_Z},
    {reflected + WM_NOTIFY, 0xfcbc, 0, 0, AfxSigNotify_v, impl__OnHeightChange_CMFCReBar__IEAAXPEAUtagNMHDR__PEA_J_Z},
    {}
};

extern const Entry CMFCRibbonBar[] = {
    {WM_CREATE, 0, 0, 0, AfxSig_i_v_s, impl__OnCreate_CMFCRibbonBar__IEAAHPEAUtagCREATESTRUCTW___Z},
    {WM_SIZE, 0, 0, 0, AfxSig_v_u_ii, impl__OnSize_CMFCRibbonBar__IEAAXIHH_Z},
    {WM_PAINT, 0, 0, 0, AfxSig_v_v_v, impl__OnPaint_CMFCRibbonBar__IEAAXXZ},
    {WM_LBUTTONDOWN, 0, 0, 0, AfxSig_v_u_p, impl__OnLButtonDown_CMFCRibbonBar__IEAAXIVCPoint___Z},
    {WM_LBUTTONUP, 0, 0, 0, AfxSig_v_u_p, impl__OnLButtonUp_CMFCRibbonBar__IEAAXIVCPoint___Z},
    {WM_MOUSEMOVE, 0, 0, 0, AfxSig_v_u_p, impl__OnMouseMove_CMFCRibbonBar__IEAAXIVCPoint___Z},
    {WM_CANCELMODE, 0, 0, 0, AfxSig_v_v_v, impl__OnCancelMode_CMFCRibbonBar__IEAAXXZ},
    {WM_LBUTTONDBLCLK, 0, 0, 0, AfxSig_v_u_p, impl__OnLButtonDblClk_CMFCRibbonBar__IEAAXIVCPoint___Z},
    {WM_DESTROY, 0, 0, 0, AfxSig_v_v_v, impl__OnDestroy_CMFCRibbonBar__IEAAXXZ},
    {WM_SIZING, 0, 0, 0, AfxSig_SIZING, impl__OnSizing_CMFCRibbonBar__IEAAXIPEAUtagRECT___Z},
    {WM_MOUSEWHEEL, 0, 0, 0, AfxSig_MOUSEWHEEL, impl__OnMouseWheel_CMFCRibbonBar__IEAAHIFVCPoint___Z},
    {WM_SETTINGCHANGE, 0, 0, 0, AfxSig_v_u_cs, impl__OnSettingChange_CMFCRibbonBar__IEAAXIPEB_W_Z},
    {WM_TIMER, 0, 0, 0, AfxSig_v_up_v, impl__OnTimer_CMFCRibbonBar__IEAAX_K_Z},
    {WM_SYSCOLORCHANGE, 0, 0, 0, AfxSig_v_v_v, impl__OnSysColorChange_CMFCRibbonBar__IEAAXXZ},
    {WM_ERASEBKGND, 0, 0, 0, AfxSig_b_D_v, impl__OnEraseBkgnd_CMFCRibbonBar__IEAAHPEAVCDC___Z},
    {WM_SYSCOMMAND, 0, 0, 0, AfxSig_v_w_l, impl__OnSysCommand_CMFCRibbonBar__IEAAXI_J_Z},
    {WM_SETCURSOR, 0, 0, 0, AfxSig_b_W_uu, impl__OnSetCursor_CMFCRibbonBar__IEAAHPEAVCWnd__II_Z},
    {WM_SETFOCUS, 0, 0, 0, AfxSig_v_W_v, impl__OnSetFocus_CMFCRibbonBar__IEAAXPEAVCWnd___Z},
    {WM_KILLFOCUS, 0, 0, 0, AfxSig_v_W_v, impl__OnKillFocus_CMFCRibbonBar__IEAAXPEAVCWnd___Z},
    {WM_SHOWWINDOW, 0, 0, 0, AfxSig_v_u_u, impl__OnShowWindow_CMFCRibbonBar__IEAAXHI_Z},
    {WM_SETFONT, 0, 0, 0, AfxSig_v_F_b, impl__OnSetFont_CMFCRibbonBar__IEAAXPEAVCFont__H_Z},
    {WM_GETFONT, 0, 0, 0, AfxSig_h_v_v, impl__OnGetFont_CMFCRibbonBar__IEAAPEAUHFONT____XZ},
    {WM_MOUSELEAVE, 0, 0, 0, AfxSig_v_v_v, impl__OnMouseLeave_CMFCRibbonBar__IEAAXXZ},
    {WM_NOTIFY, 0xfdee, 0, 0xffff, AfxSigNotify_EX, impl__OnNeedTipText_CMFCRibbonBar__IEAAHIPEAUtagNMHDR__PEA_J_Z},
    {0xc000, 0, 0, 0, &impl__AFX_WM_UPDATETOOLTIPS__3IA, impl__OnUpdateToolTips_CMFCRibbonBar__IEAA_J_K_J_Z},
    {0xc000, 0, 0, 0, &impl__AFX_WM_POSTRECALCLAYOUT__3IA, impl__OnPostRecalcLayout_CMFCRibbonBar__IEAA_J_K_J_Z},
    {}
};

extern const Entry CMFCRibbonCommandsListBox[] = {
    {reflected + WM_DRAWITEM, 0, 0, 0, AfxSig_v_v_s, DrawReflectedItem},
    {reflected + WM_MEASUREITEM, 0, 0, 0, AfxSig_v_v_s, MeasureReflectedItem},
    {}
};

extern const Entry CMFCRibbonCustomizePropertyPage[] = {
    {WM_COMMAND, 0, 0x42b3, 0x42b3, AfxSigCmd_v, impl__OnAdd_CMFCRibbonCustomizePropertyPage__IEAAXXZ},
    {WM_COMMAND, 0, 0x4106, 0x4106, AfxSigCmd_v, impl__OnRemove_CMFCRibbonCustomizePropertyPage__IEAAXXZ},
    {WM_COMMAND, 0, 0x4281, 0x4281, AfxSigCmd_v, impl__OnUp_CMFCRibbonCustomizePropertyPage__IEAAXXZ},
    {WM_COMMAND, 0, 0x4282, 0x4282, AfxSigCmd_v, impl__OnDown_CMFCRibbonCustomizePropertyPage__IEAAXXZ},
    {WM_COMMAND, 0, 0x40e5, 0x40e5, AfxSigCmd_v, impl__OnToolbarReset_CMFCRibbonCustomizePropertyPage__IEAAXXZ},
    {WM_COMMAND, 0, 0x42b7, 0x42b7, AfxSigCmd_v, impl__OnCustomizeKeyboard_CMFCRibbonCustomizePropertyPage__IEAAXXZ},
    {WM_COMMAND, 9, 0x40d9, 0x40d9, AfxSigCmd_v, impl__OnSelendokCategoryCombo_CMFCRibbonCustomizePropertyPage__IEAAXXZ},
    {WM_COMMAND, 1, 0x42b5, 0x42b5, AfxSigCmd_v, impl__OnSelchangeQATCommands_CMFCRibbonCustomizePropertyPage__IEAAXXZ},
    {WM_COMMAND, 1, 0x4101, 0x4101, AfxSigCmd_v, impl__OnSelchangeCommandsList_CMFCRibbonCustomizePropertyPage__IEAAXXZ},
    {WM_COMMAND, 2, 0x4101, 0x4101, AfxSigCmd_v, impl__OnAdd_CMFCRibbonCustomizePropertyPage__IEAAXXZ},
    {WM_COMMAND, 2, 0x42b5, 0x42b5, AfxSigCmd_v, impl__OnRemove_CMFCRibbonCustomizePropertyPage__IEAAXXZ},
    {}
};

extern const Entry CMFCRibbonKeyTip[] = {
    {WM_PAINT, 0, 0, 0, AfxSig_v_v_v, impl__OnPaint_CMFCRibbonKeyTip__IEAAXXZ},
    {WM_ERASEBKGND, 0, 0, 0, AfxSig_b_D_v, impl__OnEraseBkgnd_CMFCRibbonKeyTip__IEAAHPEAVCDC___Z},
    {WM_DESTROY, 0, 0, 0, AfxSig_v_v_v, impl__OnDestroy_CMFCRibbonKeyTip__IEAAXXZ},
    {WM_MOUSEACTIVATE, 0, 0, 0, AfxSig_i_W_uu, impl__OnMouseActivate_CMFCRibbonKeyTip__IEAAHPEAVCWnd__II_Z},
    {}
};

extern const Entry CMFCRibbonKeyboardCustomizeDialog[] = {
    {WM_COMMAND, 0, 0x4105, 0x4105, AfxSigCmd_v, impl__OnAssign_CMFCRibbonKeyboardCustomizeDialog__IEAAXXZ},
    {WM_COMMAND, 0, 0x4106, 0x4106, AfxSigCmd_v, impl__OnRemove_CMFCRibbonKeyboardCustomizeDialog__IEAAXXZ},
    {WM_COMMAND, 0, 0x4107, 0x4107, AfxSigCmd_v, impl__OnResetAll_CMFCRibbonKeyboardCustomizeDialog__IEAAXXZ},
    {WM_COMMAND, 1, 0x40d9, 0x40d9, AfxSigCmd_v, impl__OnSelchangeCategory_CMFCRibbonKeyboardCustomizeDialog__IEAAXXZ},
    {WM_COMMAND, 1, 0x4101, 0x4101, AfxSigCmd_v, impl__OnSelchangeCommandsList_CMFCRibbonKeyboardCustomizeDialog__IEAAXXZ},
    {WM_COMMAND, 1, 0x4103, 0x4103, AfxSigCmd_v, impl__OnSelchangeCurrentKeysList_CMFCRibbonKeyboardCustomizeDialog__IEAAXXZ},
    {WM_COMMAND, 1, 0x4102, 0x4102, AfxSigCmd_v, impl__OnSelchangeViewType_CMFCRibbonKeyboardCustomizeDialog__IEAAXXZ},
    {WM_COMMAND, 0x400, 0x4104, 0x4104, AfxSigCmd_v, impl__OnUpdateNewShortcutKey_CMFCRibbonKeyboardCustomizeDialog__IEAAXXZ},
    {}
};

extern const Entry CMFCRibbonPanelMenu[] = {
    {WM_KEYDOWN, 0, 0, 0, AfxSig_v_u_uu, impl__OnKeyDown_CMFCRibbonPanelMenu__IEAAXIII_Z},
    {WM_MOUSEWHEEL, 0, 0, 0, AfxSig_MOUSEWHEEL, impl__OnMouseWheel_CMFCRibbonPanelMenu__IEAAHIFVCPoint___Z},
    {WM_LBUTTONDOWN, 0, 0, 0, AfxSig_v_u_p, impl__OnLButtonDown_CMFCRibbonPanelMenu__IEAAXIVCPoint___Z},
    {WM_DESTROY, 0, 0, 0, AfxSig_v_v_v, impl__OnDestroy_CMFCRibbonPanelMenu__IEAAXXZ},
    {}
};

extern const Entry CMFCRibbonPanelMenuBar[] = {
    {WM_MOUSEMOVE, 0, 0, 0, AfxSig_v_u_p, impl__OnMouseMove_CMFCRibbonPanelMenuBar__IEAAXIVCPoint___Z},
    {WM_LBUTTONUP, 0, 0, 0, AfxSig_v_u_p, impl__OnLButtonUp_CMFCRibbonPanelMenuBar__IEAAXIVCPoint___Z},
    {WM_LBUTTONDOWN, 0, 0, 0, AfxSig_v_u_p, impl__OnLButtonDown_CMFCRibbonPanelMenuBar__IEAAXIVCPoint___Z},
    {WM_CREATE, 0, 0, 0, AfxSig_i_v_s, impl__OnCreate_CMFCRibbonPanelMenuBar__IEAAHPEAUtagCREATESTRUCTW___Z},
    {WM_DESTROY, 0, 0, 0, AfxSig_v_v_v, impl__OnDestroy_CMFCRibbonPanelMenuBar__IEAAXXZ},
    {WM_SIZE, 0, 0, 0, AfxSig_v_u_ii, impl__OnSize_CMFCRibbonPanelMenuBar__IEAAXIHH_Z},
    {WM_TIMER, 0, 0, 0, AfxSig_v_up_v, impl__OnTimer_CMFCRibbonPanelMenuBar__IEAAX_K_Z},
    {WM_CONTEXTMENU, 0, 0, 0, AfxSig_v_W_p, impl__OnContextMenu_CMFCRibbonPanelMenuBar__IEAAXPEAVCWnd__VCPoint___Z},
    {WM_VSCROLL, 0, 0, 0, AfxSig_SCROLL, impl__OnVScroll_CMFCRibbonPanelMenuBar__IEAAXIIPEAVCScrollBar___Z},
    {WM_LBUTTONDBLCLK, 0, 0, 0, AfxSig_v_u_p, impl__OnLButtonDblClk_CMFCRibbonPanelMenuBar__IEAAXIVCPoint___Z},
    {WM_MOUSELEAVE, 0, 0, 0, AfxSig_v_v_v, impl__OnMouseLeave_CMFCRibbonPanelMenuBar__IEAAXXZ},
    {0xc000, 0, 0, 0, &impl__AFX_WM_UPDATETOOLTIPS__3IA, impl__OnUpdateToolTips_CMFCRibbonPanelMenuBar__IEAA_J_K_J_Z},
    {WM_NOTIFY, 0xfdee, 0, 0xffff, AfxSigNotify_EX, impl__OnNeedTipText_CMFCRibbonPanelMenuBar__IEAAHIPEAUtagNMHDR__PEA_J_Z},
    {}
};

extern const Entry CMFCRibbonStatusBar[] = {
    {WM_SIZE, 0, 0, 0, AfxSig_v_u_ii, impl__OnSize_CMFCRibbonStatusBar__IEAAXIHH_Z},
    {WM_SYSCOMMAND, 0, 0, 0, AfxSig_v_w_l, impl__OnSysCommand_CMFCRibbonStatusBar__IEAAXI_J_Z},
    {WM_PAINT, 0, 0, 0, AfxSig_v_v_v, impl__OnPaint_CMFCRibbonStatusBar__IEAAXXZ},
    {WM_NCHITTEST, 0, 0, 0, AfxSig_l_p, impl__OnNcHitTest_CMFCRibbonStatusBar__IEAA_JVCPoint___Z},
    {0x465, 0, 0, 0, AfxSig_l_w_l, impl__OnUpdateShadows_CMFCRibbonStatusBar__IEAA_J_K_J_Z},
    {WM_SHOWWINDOW, 0, 0, 0, AfxSig_v_u_u, impl__OnShowWindow_CMFCRibbonStatusBar__IEAAXHI_Z},
    {}
};

extern const Entry CMFCShadowWnd[] = {
    {WM_ERASEBKGND, 0, 0, 0, AfxSig_b_D_v, impl__OnEraseBkgnd_CMFCShadowWnd__IEAAHPEAVCDC___Z},
    {WM_SIZE, 0, 0, 0, AfxSig_v_u_ii, impl__OnSize_CMFCShadowWnd__IEAAXIHH_Z},
    {}
};

extern const Entry CMFCShellListCtrl[] = {
    {WM_CREATE, 0, 0, 0, AfxSig_i_v_s, impl__OnCreate_CMFCShellListCtrl__IEAAHPEAUtagCREATESTRUCTW___Z},
    {WM_CONTEXTMENU, 0, 0, 0, AfxSig_v_W_p, impl__OnContextMenu_CMFCShellListCtrl__IEAAXPEAVCWnd__VCPoint___Z},
    {WM_DESTROY, 0, 0, 0, AfxSig_v_v_v, impl__OnDestroy_CMFCShellListCtrl__IEAAXXZ},
    {reflected + WM_NOTIFY, 0xff99, 0, 0, AfxSigNotify_v, impl__OnDeleteitem_CMFCShellListCtrl__IEAAXPEAUtagNMHDR__PEA_J_Z},
    {reflected + WM_NOTIFY, 0xfffd, 0, 0, AfxSigNotify_v, impl__OnDblClk_CMFCShellListCtrl__IEAAXPEAUtagNMHDR__PEA_J_Z},
    {reflected + WM_NOTIFY, 0xfffc, 0, 0, AfxSigNotify_v, impl__OnDblClk_CMFCShellListCtrl__IEAAXPEAUtagNMHDR__PEA_J_Z},
    {wmMfcInitctrl, 0, 0, 0, AfxSig_l_w_l, impl__OnInitControl_CMFCShellListCtrl__IEAA_J_K_J_Z},
    {}
};

extern const Entry CMFCShellTreeCtrl[] = {
    {WM_CREATE, 0, 0, 0, AfxSig_i_v_s, impl__OnCreate_CMFCShellTreeCtrl__IEAAHPEAUtagCREATESTRUCTW___Z},
    {WM_CONTEXTMENU, 0, 0, 0, AfxSig_v_W_p, impl__OnContextMenu_CMFCShellTreeCtrl__IEAAXPEAVCWnd__VCPoint___Z},
    {WM_RBUTTONDOWN, 0, 0, 0, AfxSig_v_u_p, impl__OnRButtonDown_CMFCShellTreeCtrl__IEAAXIVCPoint___Z},
    {WM_DESTROY, 0, 0, 0, AfxSig_v_v_v, impl__OnDestroy_CMFCShellTreeCtrl__IEAAXXZ},
    {reflected + WM_NOTIFY, 0xfe3a, 0, 0, AfxSigNotify_v, impl__OnItemexpanding_CMFCShellTreeCtrl__IEAAXPEAUtagNMHDR__PEA_J_Z},
    {reflected + WM_NOTIFY, 0xfe36, 0, 0, AfxSigNotify_v, impl__OnDeleteitem_CMFCShellTreeCtrl__IEAAXPEAUtagNMHDR__PEA_J_Z},
    {wmMfcInitctrl, 0, 0, 0, AfxSig_l_w_l, impl__OnInitControl_CMFCShellTreeCtrl__IEAA_J_K_J_Z},
    {}
};

extern const Entry CMFCSpinButtonCtrl[] = {
    {WM_PAINT, 0, 0, 0, AfxSig_v_v_v, impl__OnPaint_CMFCSpinButtonCtrl__IEAAXXZ},
    {WM_LBUTTONDOWN, 0, 0, 0, AfxSig_v_u_p, impl__OnLButtonDown_CMFCSpinButtonCtrl__IEAAXIVCPoint___Z},
    {WM_LBUTTONUP, 0, 0, 0, AfxSig_v_u_p, impl__OnLButtonUp_CMFCSpinButtonCtrl__IEAAXIVCPoint___Z},
    {WM_CANCELMODE, 0, 0, 0, AfxSig_v_v_v, impl__OnCancelMode_CMFCSpinButtonCtrl__IEAAXXZ},
    {WM_MOUSEMOVE, 0, 0, 0, AfxSig_v_u_p, impl__OnMouseMove_CMFCSpinButtonCtrl__IEAAXIVCPoint___Z},
    {WM_ERASEBKGND, 0, 0, 0, AfxSig_b_D_v, impl__OnEraseBkgnd_CMFCSpinButtonCtrl__IEAAHPEAVCDC___Z},
    {WM_MOUSELEAVE, 0, 0, 0, AfxSig_v_v_v, impl__OnMouseLeave_CMFCSpinButtonCtrl__IEAAXXZ},
    {}
};

extern const Entry CMFCStatusBar[] = {
    {WM_NCHITTEST, 0, 0, 0, AfxSig_l_p, impl__OnNcHitTest_CMFCStatusBar__IEAA_JVCPoint___Z},
    {WM_SYSCOMMAND, 0, 0, 0, AfxSig_v_w_l, impl__OnSysCommand_CMFCStatusBar__IEAAXI_J_Z},
    {WM_SIZE, 0, 0, 0, AfxSig_v_u_ii, impl__OnSize_CMFCStatusBar__IEAAXIHH_Z},
    {WM_SETTINGCHANGE, 0, 0, 0, AfxSig_v_u_cs, impl__OnSettingChange_CMFCStatusBar__IEAAXIPEB_W_Z},
    {WM_LBUTTONDBLCLK, 0, 0, 0, AfxSig_v_u_p, impl__OnLButtonDblClk_CMFCStatusBar__IEAAXIVCPoint___Z},
    {WM_TIMER, 0, 0, 0, AfxSig_v_up_v, impl__OnTimer_CMFCStatusBar__IEAAX_K_Z},
    {WM_DESTROY, 0, 0, 0, AfxSig_v_v_v, impl__OnDestroy_CMFCStatusBar__IEAAXXZ},
    {WM_CREATE, 0, 0, 0, AfxSig_i_v_s, impl__OnCreate_CMFCStatusBar__IEAAHPEAUtagCREATESTRUCTW___Z},
    {WM_SETFONT, 0, 0, 0, AfxSig_v_F_b, impl__OnSetFont_CMFCStatusBar__IEAAXPEAVCFont__H_Z},
    {WM_GETFONT, 0, 0, 0, AfxSig_h_v_v, impl__OnGetFont_CMFCStatusBar__IEAAPEAUHFONT____XZ},
    {WM_SETTEXT, 0, 0, 0, AfxSig_i_v_S, impl__OnSetText_CMFCStatusBar__IEAAHPEB_W_Z},
    {WM_GETTEXT, 0, 0, 0, AfxSig_i_i_s, impl__OnGetText_CMFCStatusBar__IEAAHHPEA_W_Z},
    {WM_GETTEXTLENGTH, 0, 0, 0, AfxSig_u_v_v, impl__OnGetTextLength_CMFCStatusBar__IEAAIXZ},
    {WM_STYLECHANGED, 0, 0, 0, AfxSig_v_w_l, impl__OnStyleChanged_CMFCStatusBar__IEAAXHPEAUtagSTYLESTRUCT___Z},
    {WM_SHOWWINDOW, 0, 0, 0, AfxSig_v_u_u, impl__OnShowWindow_CMFCStatusBar__IEAAXHI_Z},
    {}
};

extern const Entry CMFCTasksPane[] = {
    {WM_CREATE, 0, 0, 0, AfxSig_i_v_s, impl__OnCreate_CMFCTasksPane__IEAAHPEAUtagCREATESTRUCTW___Z},
    {WM_SIZE, 0, 0, 0, AfxSig_v_u_ii, impl__OnSize_CMFCTasksPane__IEAAXIHH_Z},
    {WM_SETTINGCHANGE, 0, 0, 0, AfxSig_v_u_cs, impl__OnSettingChange_CMFCTasksPane__IEAAXIPEB_W_Z},
    {WM_SETCURSOR, 0, 0, 0, AfxSig_b_W_uu, impl__OnSetCursor_CMFCTasksPane__IEAAHPEAVCWnd__II_Z},
    {WM_MOUSEMOVE, 0, 0, 0, AfxSig_v_u_p, impl__OnMouseMove_CMFCTasksPane__IEAAXIVCPoint___Z},
    {WM_LBUTTONUP, 0, 0, 0, AfxSig_v_u_p, impl__OnLButtonUp_CMFCTasksPane__IEAAXIVCPoint___Z},
    {WM_CANCELMODE, 0, 0, 0, AfxSig_v_v_v, impl__OnCancelMode_CMFCTasksPane__IEAAXXZ},
    {WM_LBUTTONDOWN, 0, 0, 0, AfxSig_v_u_p, impl__OnLButtonDown_CMFCTasksPane__IEAAXIVCPoint___Z},
    {WM_VSCROLL, 0, 0, 0, AfxSig_SCROLL, impl__OnVScroll_CMFCTasksPane__IEAAXIIPEAVCScrollBar___Z},
    {WM_PAINT, 0, 0, 0, AfxSig_v_v_v, impl__OnPaint_CMFCTasksPane__IEAAXXZ},
    {WM_ERASEBKGND, 0, 0, 0, AfxSig_b_D_v, impl__OnEraseBkgnd_CMFCTasksPane__IEAAHPEAVCDC___Z},
    {WM_DESTROY, 0, 0, 0, AfxSig_v_v_v, impl__OnDestroy_CMFCTasksPane__IEAAXXZ},
    {WM_MOUSEWHEEL, 0, 0, 0, AfxSig_MOUSEWHEEL, impl__OnMouseWheel_CMFCTasksPane__IEAAHIFVCPoint___Z},
    {WM_TIMER, 0, 0, 0, AfxSig_v_up_v, impl__OnTimer_CMFCTasksPane__IEAAX_K_Z},
    {WM_COMMAND, 0, 1, 1, AfxSigCmd_v, TaskPaneOk},
    {WM_COMMAND, 0, 2, 2, AfxSigCmd_v, TaskPaneCancel},
    {WM_SETFONT, 0, 0, 0, AfxSig_v_F_b, impl__OnSetFont_CMFCTasksPane__IEAAXPEAVCFont__H_Z},
    {WM_GETFONT, 0, 0, 0, AfxSig_h_v_v, impl__OnGetFont_CMFCTasksPane__IEAAPEAUHFONT____XZ},
    {WM_SETTEXT, 0, 0, 0, AfxSig_i_v_S, impl__OnSetText_CMFCTasksPane__IEAAHPEB_W_Z},
    {WM_NOTIFY, 0xfdee, 0, 0xffff, AfxSigNotify_EX, impl__OnNeedTipText_CMFCTasksPane__IEAAHIPEAUtagNMHDR__PEA_J_Z},
    {WM_COMMAND, 0, 0x427c, 0x427c, AfxSigCmd_v, impl__OnBack_CMFCTasksPane__IEAAXXZ},
    {WM_COMMAND, 0, 0x427d, 0x427d, AfxSigCmd_v, impl__OnForward_CMFCTasksPane__IEAAXXZ},
    {WM_COMMAND, 0, 0x427e, 0x427e, AfxSigCmd_v, impl__OnHome_CMFCTasksPane__IEAAXXZ},
    {WM_COMMAND, 0, 0x427f, 0x427f, AfxSigCmd_v, impl__OnClose_CMFCTasksPane__IEAAXXZ},
    {WM_COMMAND, 0, 0x4280, 0x4280, AfxSigCmd_v, impl__OnOther_CMFCTasksPane__IEAAXXZ},
    {WM_COMMAND, updateUI, 0x427c, 0x427c, AfxSigCmdUI, impl__OnUpdateBack_CMFCTasksPane__IEAAXPEAVCCmdUI___Z},
    {WM_COMMAND, updateUI, 0x427d, 0x427d, AfxSigCmdUI, impl__OnUpdateForward_CMFCTasksPane__IEAAXPEAVCCmdUI___Z},
    {WM_COMMAND, updateUI, 0x427f, 0x427f, AfxSigCmdUI, impl__OnUpdateClose_CMFCTasksPane__IEAAXPEAVCCmdUI___Z},
    {}
};

extern const Entry CMFCTasksPaneFrameWnd[] = {
    {WM_NCPAINT, 0, 0, 0, AfxSig_v_v_v, impl__OnNcPaint_CMFCTasksPaneFrameWnd__IEAAXXZ},
    {WM_NOTIFY, 0xfdee, 0, 0xffff, AfxSigNotify_EX, impl__OnNeedTipText_CMFCTasksPaneFrameWnd__IEAAHIPEAUtagNMHDR__PEA_J_Z},
    {}
};

extern const Entry CMFCTasksPaneToolBar[] = {
    {wmIdleupdatecmdui, 0, 0, 0, AfxSig_l_w_l, impl__OnIdleUpdateCmdUI_CMFCTasksPaneToolBar__IEAA_J_K_J_Z},
    {}
};

extern const Entry CMFCToolBarComboBoxEdit[] = {
    {WM_SETFOCUS, 0, 0, 0, AfxSig_v_W_v, impl__OnSetFocus_CMFCToolBarComboBoxEdit__IEAAXPEAVCWnd___Z},
    {WM_KILLFOCUS, 0, 0, 0, AfxSig_v_W_v, impl__OnKillFocus_CMFCToolBarComboBoxEdit__IEAAXPEAVCWnd___Z},
    {WM_MOUSEMOVE, 0, 0, 0, AfxSig_v_u_p, impl__OnMouseMove_CMFCToolBarComboBoxEdit__IEAAXIVCPoint___Z},
    {WM_CONTEXTMENU, 0, 0, 0, AfxSig_v_W_p, impl__OnContextMenu_CMFCToolBarComboBoxEdit__IEAAXPEAVCWnd__VCPoint___Z},
    {WM_PAINT, 0, 0, 0, AfxSig_v_v_v, impl__OnPaint_CMFCToolBarComboBoxEdit__IEAAXXZ},
    {WM_MOUSELEAVE, 0, 0, 0, AfxSig_v_v_v, impl__OnMouseLeave_CMFCToolBarComboBoxEdit__IEAAXXZ},
    {reflected + WM_COMMAND, 0x300, 0, 0, AfxSigCmd_v, impl__OnChange_CMFCToolBarComboBoxEdit__IEAAXXZ},
    {}
};

extern const Entry CMFCToolBarDateTimeCtrlImpl[] = {
    {reflected + WM_NOTIFY, 0xfd09, 0, 0, AfxSigNotify_v, impl__OnDateTimeChange_CMFCToolBarDateTimeCtrlImpl__IEAAXPEAUtagNMHDR__PEA_J_Z},
    {reflected + WM_NOTIFY, 0xfd0e, 0, 0, AfxSigNotify_v, impl__OnDateTimeDropDown_CMFCToolBarDateTimeCtrlImpl__IEAAXPEAUtagNMHDR__PEA_J_Z},
    {reflected + WM_NOTIFY, 0xfd0f, 0, 0, AfxSigNotify_v, impl__OnDateTimeCloseUp_CMFCToolBarDateTimeCtrlImpl__IEAAXPEAUtagNMHDR__PEA_J_Z},
    {}
};

extern const Entry CMFCToolBarEditCtrl[] = {
    {WM_SETFOCUS, 0, 0, 0, AfxSig_v_W_v, impl__OnSetFocus_CMFCToolBarEditCtrl__IEAAXPEAVCWnd___Z},
    {WM_KILLFOCUS, 0, 0, 0, AfxSig_v_W_v, impl__OnKillFocus_CMFCToolBarEditCtrl__IEAAXPEAVCWnd___Z},
    {WM_MOUSEMOVE, 0, 0, 0, AfxSig_v_u_p, impl__OnMouseMove_CMFCToolBarEditCtrl__IEAAXIVCPoint___Z},
    {WM_CONTEXTMENU, 0, 0, 0, AfxSig_v_W_p, impl__OnContextMenu_CMFCToolBarEditCtrl__IEAAXPEAVCWnd__VCPoint___Z},
    {WM_MOUSELEAVE, 0, 0, 0, AfxSig_v_v_v, impl__OnMouseLeave_CMFCToolBarEditCtrl__IEAAXXZ},
    {}
};

extern const Entry CMFCToolBarsCommandsListBox[] = {
    {WM_LBUTTONDOWN, 0, 0, 0, AfxSig_v_u_p, impl__OnLButtonDown_CMFCToolBarsCommandsListBox__IEAAXIVCPoint___Z},
    {WM_ERASEBKGND, 0, 0, 0, AfxSig_b_D_v, impl__OnEraseBkgnd_CMFCToolBarsCommandsListBox__IEAAHPEAVCDC___Z},
    {}
};

extern const Entry CMFCToolBarsCommandsPropertyPage[] = {
    {WM_COMMAND, 1, 0x40da, 0x40da, AfxSigCmd_v, impl__OnSelchangeUserTools_CMFCToolBarsCommandsPropertyPage__IEAAXXZ},
    {WM_COMMAND, 1, 0x40d9, 0x40d9, AfxSigCmd_v, impl__OnSelchangeCategory_CMFCToolBarsCommandsPropertyPage__IEAAXXZ},
    {}
};

extern const Entry CMFCToolBarsCustomizeDialog[] = {
    {WM_CREATE, 0, 0, 0, AfxSig_i_v_s, impl__OnCreate_CMFCToolBarsCustomizeDialog__IEAAHPEAUtagCREATESTRUCTW___Z},
    {WM_HELP, 0, 0, 0, AfxSig_b_v_HELPINFO, impl__OnHelpInfo_CMFCToolBarsCustomizeDialog__IEAAHPEAUtagHELPINFO___Z},
    {WM_CLOSE, 0, 0, 0, AfxSig_v_v_v, impl__OnClose_CMFCToolBarsCustomizeDialog__IEAAXXZ},
    {}
};

extern const Entry CMFCToolBarsKeyboardPropertyPage[] = {
    {WM_COMMAND, 0, 0x4105, 0x4105, AfxSigCmd_v, impl__OnAssign_CMFCToolBarsKeyboardPropertyPage__IEAAXXZ},
    {WM_COMMAND, 0, 0x4106, 0x4106, AfxSigCmd_v, impl__OnRemove_CMFCToolBarsKeyboardPropertyPage__IEAAXXZ},
    {WM_COMMAND, 0, 0x4107, 0x4107, AfxSigCmd_v, impl__OnResetAll_CMFCToolBarsKeyboardPropertyPage__IEAAXXZ},
    {WM_COMMAND, 1, 0x40d9, 0x40d9, AfxSigCmd_v, impl__OnSelchangeCategory_CMFCToolBarsKeyboardPropertyPage__IEAAXXZ},
    {WM_COMMAND, 1, 0x4102, 0x4102, AfxSigCmd_v, impl__OnSelchangeViewType_CMFCToolBarsKeyboardPropertyPage__IEAAXXZ},
    {WM_COMMAND, 1, 0x4101, 0x4101, AfxSigCmd_v, impl__OnSelchangeCommandsList_CMFCToolBarsKeyboardPropertyPage__IEAAXXZ},
    {WM_COMMAND, 1, 0x4103, 0x4103, AfxSigCmd_v, impl__OnSelchangeCurrentKeysList_CMFCToolBarsKeyboardPropertyPage__IEAAXXZ},
    {WM_COMMAND, 0x400, 0x4104, 0x4104, AfxSigCmd_v, impl__OnUpdateNewShortcutKey_CMFCToolBarsKeyboardPropertyPage__IEAAXXZ},
    {}
};

extern const Entry CMFCToolBarsOptionsPropertyPage[] = {
    {WM_COMMAND, 0, 0x410c, 0x410c, AfxSigCmd_v, impl__OShowTooltipsWithKeys_CMFCToolBarsOptionsPropertyPage__IEAAXXZ},
    {WM_COMMAND, 0, 0x410b, 0x410b, AfxSigCmd_v, impl__OnShowTooltips_CMFCToolBarsOptionsPropertyPage__IEAAXXZ},
    {WM_COMMAND, 0, 0x4111, 0x4111, AfxSigCmd_v, impl__OnResetUsageData_CMFCToolBarsOptionsPropertyPage__IEAAXXZ},
    {WM_COMMAND, 0, 0x410f, 0x410f, AfxSigCmd_v, impl__OnShowRecentlyUsedMenus_CMFCToolBarsOptionsPropertyPage__IEAAXXZ},
    {WM_COMMAND, 0, 0x4110, 0x4110, AfxSigCmd_v, impl__OnShowMenusDelay_CMFCToolBarsOptionsPropertyPage__IEAAXXZ},
    {WM_COMMAND, 0, 0x410d, 0x410d, AfxSigCmd_v, impl__OnLargeIcons_CMFCToolBarsOptionsPropertyPage__IEAAXXZ},
    {}
};

extern const Entry CMFCToolTipCtrl[] = {
    {WM_PAINT, 0, 0, 0, AfxSig_v_v_v, impl__OnPaint_CMFCToolTipCtrl__IEAAXXZ},
    {WM_CREATE, 0, 0, 0, AfxSig_i_v_s, impl__OnCreate_CMFCToolTipCtrl__IEAAHPEAUtagCREATESTRUCTW___Z},
    {WM_ERASEBKGND, 0, 0, 0, AfxSig_b_D_v, impl__OnEraseBkgnd_CMFCToolTipCtrl__IEAAHPEAVCDC___Z},
    {reflected + WM_NOTIFY, 0xfdf7, 0, 0, AfxSigNotify_v, impl__OnShow_CMFCToolTipCtrl__IEAAXPEAUtagNMHDR__PEA_J_Z},
    {reflected + WM_NOTIFY, 0xfdf6, 0, 0, AfxSigNotify_v, impl__OnPop_CMFCToolTipCtrl__IEAAXPEAUtagNMHDR__PEA_J_Z},
    {}
};

extern const Entry CMFCWindowsManagerDialog[] = {
    {WM_DRAWITEM, 0, 0, 0, AfxSig_OWNERDRAW, impl__OnDrawItem_CMFCWindowsManagerDialog__IEAAXHPEAUtagDRAWITEMSTRUCT___Z},
    {WM_HELP, 0, 0, 0, AfxSig_b_v_HELPINFO, impl__OnHelpInfo_CMFCWindowsManagerDialog__IEAAHPEAUtagHELPINFO___Z},
    {WM_COMMAND, 0, 0x4218, 0x4218, AfxSigCmd_v, impl__OnActivate_CMFCWindowsManagerDialog__IEAAXXZ},
    {WM_COMMAND, 0, 0x4219, 0x4219, AfxSigCmd_v, impl__OnSave_CMFCWindowsManagerDialog__IEAAXXZ},
    {WM_COMMAND, 0, 0x421a, 0x421a, AfxSigCmd_v, impl__OnClose_CMFCWindowsManagerDialog__IEAAXXZ},
    {WM_COMMAND, 0, 0x421e, 0x421e, AfxSigCmd_v, impl__OnCascade_CMFCWindowsManagerDialog__IEAAXXZ},
    {WM_COMMAND, 0, 0x421c, 0x421c, AfxSigCmd_v, impl__OnTilehorz_CMFCWindowsManagerDialog__IEAAXXZ},
    {WM_COMMAND, 0, 0x4220, 0x4220, AfxSigCmd_v, impl__OnTilevert_CMFCWindowsManagerDialog__IEAAXXZ},
    {WM_COMMAND, 0, 0x421d, 0x421d, AfxSigCmd_v, impl__OnMinimize_CMFCWindowsManagerDialog__IEAAXXZ},
    {WM_COMMAND, 0, 0xe146, 0xe146, AfxSigCmd_v, impl__OnWindowHelp_CMFCWindowsManagerDialog__IEAAXXZ},
    {WM_COMMAND, 1, 0x421b, 0x421b, AfxSigCmd_v, impl__OnSelchangeList_CMFCWindowsManagerDialog__IEAAXXZ},
    {WM_COMMAND, 2, 0x421b, 0x421b, AfxSigCmd_v, impl__OnActivate_CMFCWindowsManagerDialog__IEAAXXZ},
    {}
};

extern const Entry COleDBRecordView[] = {
    {WM_COMMAND, 0, 0xe900, 0xe900, AfxSigCmd_EX, MoveRecord},
    {WM_COMMAND, updateUI, 0xe900, 0xe900, AfxSigCmdUI, impl__OnUpdateRecordFirst_COleDBRecordView__IEAAXPEAVCCmdUI___Z},
    {WM_COMMAND, 0, 0xe903, 0xe903, AfxSigCmd_EX, MoveRecord},
    {WM_COMMAND, updateUI, 0xe903, 0xe903, AfxSigCmdUI, impl__OnUpdateRecordFirst_COleDBRecordView__IEAAXPEAVCCmdUI___Z},
    {WM_COMMAND, 0, 0xe902, 0xe902, AfxSigCmd_EX, MoveRecord},
    {WM_COMMAND, updateUI, 0xe902, 0xe902, AfxSigCmdUI, impl__OnUpdateRecordLast_COleDBRecordView__IEAAXPEAVCCmdUI___Z},
    {WM_COMMAND, 0, 0xe901, 0xe901, AfxSigCmd_EX, MoveRecord},
    {WM_COMMAND, updateUI, 0xe901, 0xe901, AfxSigCmdUI, impl__OnUpdateRecordLast_COleDBRecordView__IEAAXPEAVCCmdUI___Z},
    {}
};

extern const Entry COlePropertyPage[] = {
    {0x19, 0, 0, 0, AfxSig_CTLCOLOR, impl__OnCtlColor_COlePropertyPage__IEAAPEAUHBRUSH____PEAVCDC__PEAVCWnd__I_Z},
    {}
};

extern const Entry COleResizeBar[] = {
    {WM_ERASEBKGND, 0, 0, 0, AfxSig_b_D_v, impl__OnEraseBkgnd_COleResizeBar__IEAAHPEAVCDC___Z},
    {WM_PAINT, 0, 0, 0, AfxSig_v_v_v, impl__OnPaint_COleResizeBar__IEAAXXZ},
    {WM_SIZE, 0, 0, 0, AfxSig_v_u_ii, impl__OnSize_COleResizeBar__IEAAXIHH_Z},
    {WM_SETCURSOR, 0, 0, 0, AfxSig_b_W_uu, impl__OnSetCursor_COleResizeBar__IEAAHPEAVCWnd__II_Z},
    {WM_LBUTTONDOWN, 0, 0, 0, AfxSig_v_u_p, impl__OnLButtonDown_COleResizeBar__IEAAXIVCPoint___Z},
    {wmSizeparent, 0, 0, 0, AfxSig_l_w_l, impl__OnSizeParent_COleResizeBar__IEAA_J_K_J_Z},
    {}
};

extern const Entry COleServerDoc[] = {
    {WM_COMMAND, 0, 0xe10a, 0xe10a, AfxSigCmd_v, impl__OnFileUpdate_COleServerDoc__IEAAXXZ},
    {WM_COMMAND, 0, 0xe10b, 0xe10b, AfxSigCmd_v, impl__OnFileSaveCopyAs_COleServerDoc__IEAAXXZ},
    {WM_COMMAND, updateUI, 0xe141, 0xe141, AfxSigCmdUI, impl__OnUpdateFileExit_COleServerDoc__IEAAXPEAVCCmdUI___Z},
    {WM_COMMAND, updateUI, 0xe10a, 0xe10a, AfxSigCmdUI, impl__OnUpdateFileUpdate_COleServerDoc__IEAAXPEAVCCmdUI___Z},
    {}
};

extern const Entry COutlookOptionsDlg[] = {
    {WM_COMMAND, 1, 0x421b, 0x421b, AfxSigCmd_v, impl__OnSelchange_COutlookOptionsDlg__IEAAXXZ},
    {WM_COMMAND, 2, 0x421b, 0x421b, AfxSigCmd_v, impl__OnDblclkList_COutlookOptionsDlg__IEAAXXZ},
    {WM_COMMAND, 0, 0x4282, 0x4282, AfxSigCmd_v, impl__OnMoveDown_COutlookOptionsDlg__IEAAXXZ},
    {WM_COMMAND, 0, 0x4281, 0x4281, AfxSigCmd_v, impl__OnMoveUp_COutlookOptionsDlg__IEAAXXZ},
    {WM_COMMAND, 0, 0x40e5, 0x40e5, AfxSigCmd_v, impl__OnReset_COutlookOptionsDlg__IEAAXXZ},
    {}
};

extern const Entry CPaneDialog[] = {
    {WM_ERASEBKGND, 0, 0, 0, AfxSig_b_D_v, impl__OnEraseBkgnd_CPaneDialog__QEAAHPEAVCDC___Z},
    {WM_LBUTTONDBLCLK, 0, 0, 0, AfxSig_v_u_p, impl__OnLButtonDblClk_CPaneDialog__QEAAXIVCPoint___Z},
    {WM_LBUTTONDOWN, 0, 0, 0, AfxSig_v_u_p, impl__OnLButtonDown_CPaneDialog__QEAAXIVCPoint___Z},
    {WM_WINDOWPOSCHANGING, 0, 0, 0, AfxSig_v_v_WINDOWPOS, impl__OnWindowPosChanging_CPaneDialog__QEAAXPEAUtagWINDOWPOS___Z},
    {WM_INITDIALOG, 0, 0, 0, AfxSig_l_w_l, impl__HandleInitDialog_CPaneDialog__QEAA_J_K_J_Z},
    {WM_PRINTCLIENT, 0, 0, 0, AfxSig_l_D_u, impl__OnPrintClient_CPaneDialog__QEAA_JPEAVCDC__I_Z},
    {}
};

extern const Entry CPaneTrackingWnd[] = {
    {WM_ERASEBKGND, 0, 0, 0, AfxSig_b_D_v, impl__OnEraseBkgnd_CPaneTrackingWnd__IEAAHPEAVCDC___Z},
    {WM_PAINT, 0, 0, 0, AfxSig_v_v_v, impl__OnPaint_CPaneTrackingWnd__IEAAXXZ},
    {}
};

extern const Entry CPreviewViewEx[] = {
    {WM_CREATE, 0, 0, 0, AfxSig_i_v_s, impl__OnCreate_CPreviewViewEx__IEAAHPEAUtagCREATESTRUCTW___Z},
    {WM_SIZE, 0, 0, 0, AfxSig_v_u_ii, impl__OnSize_CPreviewViewEx__IEAAXIHH_Z},
    {WM_ERASEBKGND, 0, 0, 0, AfxSig_b_D_v, impl__OnEraseBkgnd_CPreviewViewEx__IEAAHPEAVCDC___Z},
    {WM_COMMAND, updateUI, 0xe301, 0xe301, AfxSigCmdUI, impl__OnUpdatePreviewNumPage_CPreviewViewEx__IEAAXPEAVCCmdUI___Z},
    {}
};

extern const Entry CPrintDialog[] = {
    {WM_COMMAND, 0, 0x400, 0x400, AfxSigCmd_v, PrintSetup},
    {}
};

extern const Entry CReBar[] = {
    {WM_NCCREATE, 0, 0, 0, AfxSig_i_v_s, impl__OnNcCreate_CReBar__IEAAHPEAUtagCREATESTRUCTW___Z},
    {WM_PAINT, 0, 0, 0, AfxSig_v_v_v, impl__OnEraseBkgnd_CReBar__IEAAHPEAVCDC___Z},
    {WM_NCCALCSIZE, 0, 0, 0, AfxSig_v_b_NCCALCSIZEPARAMS, impl__OnNcCalcSize_CReBar__IEAAXHPEAUtagNCCALCSIZE_PARAMS___Z},
    {WM_ERASEBKGND, 0, 0, 0, AfxSig_b_D_v, impl__OnEraseBkgnd_CReBar__IEAAHPEAVCDC___Z},
    {WM_NCPAINT, 0, 0, 0, AfxSig_v_v_v, impl__OnNcPaint_CReBar__IEAAXXZ},
    {reflected + WM_NOTIFY, 0xfcc1, 0, 0, AfxSigNotify_v, impl__OnHeightChange_CReBar__IEAAXPEAUtagNMHDR__PEA_J_Z},
    {reflected + WM_NOTIFY, 0xfcbc, 0, 0, AfxSigNotify_v, impl__OnHeightChange_CReBar__IEAAXPEAUtagNMHDR__PEA_J_Z},
    {0x423, 0, 0, 0, AfxSig_l_w_l, impl__OnShowBand_CReBar__IEAA_J_K_J_Z},
    {wmRecalcparent, 0, 0, 0, AfxSig_v_v_v, impl__OnRecalcParent_CReBar__IEAAXXZ},
    {}
};

extern const Entry CScreenWnd[] = {
    {WM_MOUSEMOVE, 0, 0, 0, AfxSig_v_u_p, impl__OnMouseMove_CScreenWnd__IEAAXIVCPoint___Z},
    {WM_LBUTTONDOWN, 0, 0, 0, AfxSig_v_u_p, impl__OnLButtonDown_CScreenWnd__IEAAXIVCPoint___Z},
    {WM_SETCURSOR, 0, 0, 0, AfxSig_b_W_uu, HandleByDefault},
    {WM_ERASEBKGND, 0, 0, 0, AfxSig_b_D_v, impl__OnEraseBkgnd_CScreenWnd__IEAAHPEAVCDC___Z},
    {}
};

extern const Entry CSmartDockingHighlighterWnd[] = {
    {WM_PAINT, 0, 0, 0, AfxSig_v_v_v, impl__OnPaint_CSmartDockingHighlighterWnd__IEAAXXZ},
    {WM_CLOSE, 0, 0, 0, AfxSig_v_v_v, impl__OnClose_CSmartDockingHighlighterWnd__IEAAXXZ},
    {WM_ERASEBKGND, 0, 0, 0, AfxSig_b_D_v, impl__OnEraseBkgnd_CSmartDockingHighlighterWnd__IEAAHPEAVCDC___Z},
    {}
};

extern const Entry CSplitButton[] = {
    {reflected + WM_NOTIFY, 0xfb20, 0, 0, AfxSigNotify_v, impl__OnDropDown_CSplitButton__IEAAXPEAUtagNMHDR__PEA_J_Z},
    {}
};

extern const Entry CSplitterWnd[] = {
    {WM_SETCURSOR, 0, 0, 0, AfxSig_b_W_uu, impl__OnSetCursor_CSplitterWnd__IEAAHPEAVCWnd__II_Z},
    {WM_MOUSEMOVE, 0, 0, 0, AfxSig_v_u_p, impl__OnMouseMove_CSplitterWnd__IEAAXIVCPoint___Z},
    {WM_PAINT, 0, 0, 0, AfxSig_v_v_v, impl__OnPaint_CSplitterWnd__IEAAXXZ},
    {WM_LBUTTONDOWN, 0, 0, 0, AfxSig_v_u_p, impl__OnLButtonDown_CSplitterWnd__IEAAXIVCPoint___Z},
    {WM_LBUTTONDBLCLK, 0, 0, 0, AfxSig_v_u_p, impl__OnLButtonDblClk_CSplitterWnd__IEAAXIVCPoint___Z},
    {WM_LBUTTONUP, 0, 0, 0, AfxSig_v_u_p, impl__OnLButtonUp_CSplitterWnd__IEAAXIVCPoint___Z},
    {WM_KEYDOWN, 0, 0, 0, AfxSig_v_u_uu, impl__OnKeyDown_CSplitterWnd__IEAAXIII_Z},
    {WM_SIZE, 0, 0, 0, AfxSig_v_u_ii, impl__OnSize_CSplitterWnd__IEAAXIHH_Z},
    {WM_HSCROLL, 0, 0, 0, AfxSig_SCROLL, impl__OnHScroll_CSplitterWnd__IEAAXIIPEAVCScrollBar___Z},
    {WM_VSCROLL, 0, 0, 0, AfxSig_SCROLL, impl__OnVScroll_CSplitterWnd__IEAAXIIPEAVCScrollBar___Z},
    {WM_NCCREATE, 0, 0, 0, AfxSig_i_v_s, impl__OnNcCreate_CSplitterWnd__IEAAHPEAUtagCREATESTRUCTW___Z},
    {WM_SYSCOMMAND, 0, 0, 0, AfxSig_v_w_l, impl__OnSysCommand_CSplitterWnd__IEAAXI_J_Z},
    {WM_CANCELMODE, 0, 0, 0, AfxSig_v_v_v, impl__OnCancelMode_CSplitterWnd__IEAAXXZ},
    {WM_DISPLAYCHANGE, 0, 0, 0, AfxSig_v_v_v, impl__OnDisplayChange_CSplitterWnd__IEAAXXZ},
    {WM_SETTINGCHANGE, 0, 0, 0, AfxSig_v_v_v, impl__OnDisplayChange_CSplitterWnd__IEAAXXZ},
    {WM_SETTINGCHANGE, 0, 0, 0, AfxSig_v_v_v, impl__OnDisplayChange_CSplitterWnd__IEAAXXZ},
    {WM_PRINTCLIENT, 0, 0, 0, AfxSig_l_D_u, impl__OnPrintClient_CSplitterWnd__IEAA_JPEAVCDC__I_Z},
    {WM_MOUSEWHEEL, 0, 0, 0, AfxSig_MOUSEWHEEL, impl__OnMouseWheel_CSplitterWnd__IEAAHIFVCPoint___Z},
    {}
};

extern const Entry CStatusBar[] = {
    {WM_NCHITTEST, 0, 0, 0, AfxSig_l_p, impl__OnNcHitTest_CStatusBar__IEAA_JVCPoint___Z},
    {WM_NCPAINT, 0, 0, 0, AfxSig_v_v_v, impl__OnNcPaint_CStatusBar__IEAAXXZ},
    {WM_PAINT, 0, 0, 0, AfxSig_v_v_v, impl__OnPaint_CStatusBar__IEAAXXZ},
    {WM_NCCALCSIZE, 0, 0, 0, AfxSig_v_b_NCCALCSIZEPARAMS, impl__OnNcCalcSize_CStatusBar__IEAAXHPEAUtagNCCALCSIZE_PARAMS___Z},
    {WM_SIZE, 0, 0, 0, AfxSig_v_u_ii, impl__OnSize_CStatusBar__IEAAXIHH_Z},
    {WM_WINDOWPOSCHANGING, 0, 0, 0, AfxSig_v_v_WINDOWPOS, impl__OnWindowPosChanging_CStatusBar__IEAAXPEAUtagWINDOWPOS___Z},
    {WM_SETTEXT, 0, 0, 0, AfxSig_i_v_S, impl__OnSetText_CStatusBar__IEAAHPEB_W_Z},
    {WM_GETTEXT, 0, 0, 0, AfxSig_i_i_s, impl__OnGetText_CStatusBar__IEAAHHPEA_W_Z},
    {WM_GETTEXTLENGTH, 0, 0, 0, AfxSig_u_v_v, impl__OnGetTextLength_CStatusBar__IEAAIXZ},
    {0x408, 0, 0, 0, AfxSig_l_w_l, impl__OnSetMinHeight_CStatusBar__IEAA_J_K_J_Z},
    {}
};

extern const Entry CToolBarCtrl[] = {
    {WM_CREATE, 0, 0, 0, AfxSig_i_v_s, impl__OnCreate_CToolBarCtrl__IEAAHPEAUtagCREATESTRUCTW___Z},
    {}
};

extern const Entry CWinApp[] = {
    {WM_COMMAND, 0, 0xe141, 0xe141, AfxSigCmd_v, impl__OnAppExit_CWinApp__IEAAXXZ},
    {WM_COMMAND, updateUI, 0xe110, 0xe110, AfxSigCmdUI, impl__OnUpdateRecentFileMenu_CWinApp__IEAAXPEAVCCmdUI___Z},
    {WM_COMMAND, 0, 0xe110, 0xe11f, AfxSigCmd_EX, impl__OnOpenRecentFile_CWinApp__IEAAHI_Z},
    {}
};

} // namespace openmfc::message_maps
