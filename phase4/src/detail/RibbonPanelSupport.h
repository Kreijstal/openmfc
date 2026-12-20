#pragma once

#include "detail/RibbonElementSideState.h"
class CMFCRibbonPanelMenu;
class CMFCRibbonDefaultPanelButton;

CMFCRibbonButton* OpenMfcNewDefaultPanelButton(CMFCRibbonPanel*, HICON);
CMFCRibbonButton* OpenMfcNewLaunchButton(CMFCRibbonPanel*);
CMFCRibbonButton* OpenMfcPanelLaunchButton(const CMFCRibbonPanel*);
void OpenMfcAttachPanelMenu(CMFCRibbonPanel*, CMFCRibbonPanelMenuBar*,
                            CMFCRibbonBaseElement* = nullptr, CMFCRibbonGallery* = nullptr);
CMFCRibbonGallery* OpenMfcPanelPalette(const CMFCRibbonPanel*);
int OpenMfcPanelScrollOffset(const CMFCRibbonPanel*);
bool OpenMfcPanelCanScrollDown(const CMFCRibbonPanel*);
CMFCPopupMenu* OpenMfcShowRibbonButtonPopup(CMFCRibbonBaseElement*, const RibbonElementArray&, bool);
bool OpenMfcRibbonMenuMode(CMFCRibbonPanelMenuBar*);
bool OpenMfcRibbonFloatyMode(CMFCRibbonPanelMenuBar*);
void OpenMfcSetRibbonMenuMode(CMFCRibbonPanelMenuBar*, bool);
CMFCPopupMenu* OpenMfcShowPanelPopup(CMFCRibbonPanel*, CWnd*, CMFCRibbonBaseElement*, RECT);

extern "C" {
void MS_ABI impl__CopyFrom_CMFCRibbonPanel__MEAAXAEAV1__Z(CMFCRibbonPanel*, CMFCRibbonPanel&);
void MS_ABI impl__RemoveAll_CMFCRibbonPanel__QEAAXXZ(CMFCRibbonPanel*);
void MS_ABI impl__DoPaint_CMFCRibbonPanel__MEAAXPEAVCDC___Z(CMFCRibbonPanel*, CDC*);
CWnd* MS_ABI impl__GetParentWnd_CMFCRibbonPanel__MEBAPEAVCWnd__XZ(const CMFCRibbonPanel*);
CMFCRibbonPanelMenu* MS_ABI impl__ShowPopup_CMFCRibbonPanel__QEAAPEAVCMFCRibbonPanelMenu__PEAVCMFCRibbonDefaultPanelButton___Z(
    CMFCRibbonPanel*, CMFCRibbonDefaultPanelButton*);
void MS_ABI impl__AddButton_CMFCRibbonButtonsGroup__QEAAXPEAVCMFCRibbonBaseElement___Z(
    CMFCRibbonButtonsGroup*, CMFCRibbonBaseElement*);
void MS_ABI impl__SetImages_CMFCRibbonButtonsGroup__QEAAXPEAVCMFCToolBarImages__00_Z(
    CMFCRibbonButtonsGroup*, CMFCToolBarImages*, CMFCToolBarImages*, CMFCToolBarImages*);
}
