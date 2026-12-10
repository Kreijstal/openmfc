#pragma once
// Complete retail primary vftables, generated from the shipping DLL and headers.
#define OPENMFC_CONTROL_VFT(Class) extern void* const g_retailVft_##Class[]
OPENMFC_CONTROL_VFT(CMFCButton);
OPENMFC_CONTROL_VFT(CMFCTasksPaneTaskGroup);
OPENMFC_CONTROL_VFT(CMFCTasksPaneTask);
OPENMFC_CONTROL_VFT(CMFCTasksPane);
OPENMFC_CONTROL_VFT(CVSListBoxBase);
OPENMFC_CONTROL_VFT(CVSListBoxEditCtrl);
OPENMFC_CONTROL_VFT(CVSListBox);
OPENMFC_CONTROL_VFT(CMFCDesktopAlertWndButton);
OPENMFC_CONTROL_VFT(CMFCDesktopAlertWnd);
OPENMFC_CONTROL_VFT(CMFCHeaderCtrl);
OPENMFC_CONTROL_VFT(CMFCPropertyGridProperty);
OPENMFC_CONTROL_VFT(CMFCPropertyGridCtrl);
OPENMFC_CONTROL_VFT(CMFCStatusBar);
OPENMFC_CONTROL_VFT(CCheckListBox);
OPENMFC_CONTROL_VFT(CDragListBox);
OPENMFC_CONTROL_VFT(CSplitButton);
OPENMFC_CONTROL_VFT(CTagManager);
OPENMFC_CONTROL_VFT(CShellManager);
OPENMFC_CONTROL_VFT(CMFCEditBrowseCtrl);
OPENMFC_CONTROL_VFT(CMFCPropertyGridToolTipCtrl);
OPENMFC_CONTROL_VFT(CMFCTasksPaneToolBar);
#undef OPENMFC_CONTROL_VFT
inline void InstallControlVft(void* object, void* const* table) { *static_cast<void* const**>(object) = table; }

extern void* const g_retailVft_CDockablePane[234];

extern void* const g_retailVft_CEdit[91];

extern void* const g_retailVft_CComboBox[96];

extern void* const g_retailVft_CMFCMaskedEdit[92];

extern void* const g_retailVft_CMFCSpinButtonCtrl[94];

extern void* const g_retailVft_CMFCPropertyGridColorProperty[50];

extern void* const g_retailVft_CMFCVisualManager[194];

extern void* const g_retailVft_CTasksPaneNavigateButton[53];

extern void* const g_retailVft_CTasksPaneMenuButton[65];

extern void* const g_retailVft_CTasksPaneHistoryButton[65];

extern void* const g_retailVft_CMFCToolBarsListCheckBox[99];

extern void* const g_retailVft_CStdioFile[27];
