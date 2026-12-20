// Runtime classes shared by the ribbon C++ objects and the exported SDK accessors.
#include "openmfc/afxmfc.h"

#ifdef __GNUC__
#define MS_ABI __attribute__((ms_abi))
#else
#define MS_ABI
#endif

extern CRuntimeClass classCMFCBaseAccessibleObject;
extern CRuntimeClass classCMFCPopupMenu;
extern CRuntimeClass classCMFCPopupMenuBar;
extern CRuntimeClass classCMFCPropertyPage;
extern CRuntimeClass classCMFCPropertySheet;
extern CRuntimeClass classCMFCRibbonGalleryMenuButton;

// Public classes expose their descriptor through GetThisClass and their vtable.
// Internal implementations use the exported accessors from their overrides.
#define RIBBON_CLASS(Cls, Size, Base, Create) \
    CRuntimeClass* AFXAPI Cls::_GetBaseClass() { return Base; } \
    CRuntimeClass Cls::class##Cls = {#Cls, Size, 0xffff, Create, &Cls::_GetBaseClass, nullptr, nullptr}; \
    static CRuntimeClass& class##Cls = Cls::class##Cls
#define RIBBON_INTERNAL_CLASS(Cls, Size, Base, Create) \
    static CRuntimeClass* AFXAPI RibbonBase_##Cls() { return Base; } \
    CRuntimeClass class##Cls = {#Cls, Size, 0xffff, Create, &RibbonBase_##Cls, nullptr, nullptr}
#define RIBBON_CREATABLE(Descriptor, Cls, Size, Base) \
    extern "C" CObject* MS_ABI impl__CreateObject_##Cls##__SAPEAVCObject__XZ(); \
    Descriptor(Cls, Size, Base, &impl__CreateObject_##Cls##__SAPEAVCObject__XZ)

RIBBON_INTERNAL_CLASS(CMFCRibbonPanelMenuBar, 5520, &classCMFCPopupMenuBar, nullptr);
RIBBON_INTERNAL_CLASS(CMFCRibbonPanelMenu, 12128, &classCMFCPopupMenu, nullptr);
RIBBON_CREATABLE(RIBBON_INTERNAL_CLASS, CMFCRibbonMiniToolBar, 12144, &classCMFCRibbonPanelMenu);
RIBBON_CREATABLE(RIBBON_INTERNAL_CLASS, CMFCRibbonCustomizePropertyPage, 7376, &classCMFCPropertyPage);
RIBBON_INTERNAL_CLASS(CMFCRibbonCustomizeDialog, 29240, &classCMFCPropertySheet, nullptr);
RIBBON_CLASS(CMFCRibbonBaseElement, 384, &classCMFCBaseAccessibleObject, nullptr);
RIBBON_CREATABLE(RIBBON_CLASS, CMFCRibbonPanel, 1784, &classCMFCBaseAccessibleObject);
RIBBON_CREATABLE(RIBBON_CLASS, CMFCRibbonCategory, 2864, &classCMFCBaseAccessibleObject);
RIBBON_CREATABLE(RIBBON_CLASS, CMFCRibbonButton, 624, &classCMFCRibbonBaseElement);
RIBBON_CREATABLE(RIBBON_INTERNAL_CLASS, CMFCRibbonApplicationButton, 1440, &classCMFCRibbonButton);
RIBBON_CREATABLE(RIBBON_CLASS, CMFCRibbonButtonsGroup, 1648, &classCMFCRibbonBaseElement);
RIBBON_CREATABLE(RIBBON_INTERNAL_CLASS, CMFCRibbonCaptionButton, 632, &classCMFCRibbonButton);
RIBBON_CREATABLE(RIBBON_CLASS, CMFCRibbonCheckBox, 624, &classCMFCRibbonButton);
RIBBON_CREATABLE(RIBBON_CLASS, CMFCRibbonGallery, 1272, &classCMFCRibbonButton);
RIBBON_CREATABLE(RIBBON_INTERNAL_CLASS, CMFCRibbonColorButton, 1496, &classCMFCRibbonGallery);
RIBBON_CREATABLE(RIBBON_INTERNAL_CLASS, CMFCRibbonColorMenuButton, 640, &classCMFCRibbonButton);
RIBBON_CREATABLE(RIBBON_CLASS, CMFCRibbonEdit, 688, &classCMFCRibbonButton);
RIBBON_CREATABLE(RIBBON_INTERNAL_CLASS, CMFCRibbonComboBox, 816, &classCMFCRibbonEdit);
RIBBON_CREATABLE(RIBBON_INTERNAL_CLASS, CMFCRibbonContextCaption, 640, &classCMFCRibbonButton);
RIBBON_CREATABLE(RIBBON_INTERNAL_CLASS, CMFCRibbonDefaultPanelButton, 640, &classCMFCRibbonButton);
RIBBON_CREATABLE(RIBBON_INTERNAL_CLASS, CMFCRibbonFontComboBox, 840, &classCMFCRibbonComboBox);
RIBBON_CREATABLE(RIBBON_INTERNAL_CLASS, CMFCRibbonGalleryIcon, 656, &classCMFCRibbonButton);
RIBBON_CREATABLE(RIBBON_CLASS, CMFCRibbonLabel, 624, &classCMFCRibbonButton);
RIBBON_CREATABLE(RIBBON_INTERNAL_CLASS, CMFCRibbonLaunchButton, 632, &classCMFCRibbonButton);
RIBBON_CREATABLE(RIBBON_INTERNAL_CLASS, CMFCRibbonLinkCtrl, 632, &classCMFCRibbonButton);
RIBBON_CREATABLE(RIBBON_INTERNAL_CLASS, CMFCRibbonMainPanelButton, 624, &classCMFCRibbonButton);
RIBBON_CREATABLE(RIBBON_CLASS, CMFCRibbonProgressBar, 408, &classCMFCRibbonBaseElement);
RIBBON_CREATABLE(RIBBON_INTERNAL_CLASS, CMFCRibbonQuickAccessCustomizeButton, 672, &classCMFCRibbonButton);
RIBBON_CREATABLE(RIBBON_INTERNAL_CLASS, CMFCRibbonQuickAccessToolBar, 1744, &classCMFCRibbonButtonsGroup);
RIBBON_CREATABLE(RIBBON_INTERNAL_CLASS, CMFCRibbonRecentFilesList, 1648, &classCMFCRibbonButtonsGroup);
RIBBON_CREATABLE(RIBBON_CLASS, CMFCRibbonSeparator, 392, &classCMFCRibbonBaseElement);
RIBBON_CREATABLE(RIBBON_CLASS, CMFCRibbonSlider, 480, &classCMFCRibbonBaseElement);
RIBBON_CREATABLE(RIBBON_INTERNAL_CLASS, CMFCRibbonStatusBarCustomizeButton, 624, &classCMFCRibbonButton);
RIBBON_CREATABLE(RIBBON_CLASS, CMFCRibbonStatusBarPane, 1072, &classCMFCRibbonButton);
RIBBON_CLASS(CMFCRibbonTab, 400, &classCMFCRibbonBaseElement, nullptr);
RIBBON_CREATABLE(RIBBON_INTERNAL_CLASS, CMFCRibbonTabsGroup, 1648, &classCMFCRibbonButtonsGroup);
RIBBON_CREATABLE(RIBBON_INTERNAL_CLASS, CMFCRibbonUndoButton, 1352, &classCMFCRibbonGallery);
RIBBON_CREATABLE(RIBBON_INTERNAL_CLASS, CRibbonUndoLabel, 624, &classCMFCRibbonButton);
RIBBON_INTERNAL_CLASS(CMFCRibbonCustomizeCategory, 72, &CObject::classCObject, nullptr);
RIBBON_CREATABLE(RIBBON_INTERNAL_CLASS, CMFCRibbonMainPanel, 1832, &CMFCRibbonPanel::classCMFCRibbonPanel);
RIBBON_INTERNAL_CLASS(CMFCRibbonRichEditCtrl, 264, &CRichEditCtrl::classCRichEditCtrl, nullptr);
RIBBON_CLASS(CMFCRibbonStatusBar, 8728, &CMFCRibbonBar::classCMFCRibbonBar, nullptr);

#undef RIBBON_CREATABLE
#undef RIBBON_INTERNAL_CLASS
#undef RIBBON_CLASS

#define RIBBON_GETTERS(Cls, GetThisSym, GetRtSym) \
    extern "C" CRuntimeClass* MS_ABI GetThisSym() { return &class##Cls; } \
    extern "C" CRuntimeClass* MS_ABI GetRtSym(const void*) { return &class##Cls; }

// Symbol: ?GetThisClass@CMFCRibbonPanelMenuBar@@SAPEAUCRuntimeClass@@XZ
// Symbol: ?GetRuntimeClass@CMFCRibbonPanelMenuBar@@UEBAPEAUCRuntimeClass@@XZ
RIBBON_GETTERS(CMFCRibbonPanelMenuBar,
           impl__GetThisClass_CMFCRibbonPanelMenuBar__SAPEAUCRuntimeClass__XZ,
           impl__GetRuntimeClass_CMFCRibbonPanelMenuBar__UEBAPEAUCRuntimeClass__XZ)
// Symbol: ?GetThisClass@CMFCRibbonPanelMenu@@SAPEAUCRuntimeClass@@XZ
// Symbol: ?GetRuntimeClass@CMFCRibbonPanelMenu@@UEBAPEAUCRuntimeClass@@XZ
RIBBON_GETTERS(CMFCRibbonPanelMenu,
           impl__GetThisClass_CMFCRibbonPanelMenu__SAPEAUCRuntimeClass__XZ,
           impl__GetRuntimeClass_CMFCRibbonPanelMenu__UEBAPEAUCRuntimeClass__XZ)
// Symbol: ?GetThisClass@CMFCRibbonMiniToolBar@@SAPEAUCRuntimeClass@@XZ
// Symbol: ?GetRuntimeClass@CMFCRibbonMiniToolBar@@UEBAPEAUCRuntimeClass@@XZ
RIBBON_GETTERS(CMFCRibbonMiniToolBar,
           impl__GetThisClass_CMFCRibbonMiniToolBar__SAPEAUCRuntimeClass__XZ,
           impl__GetRuntimeClass_CMFCRibbonMiniToolBar__UEBAPEAUCRuntimeClass__XZ)
// Symbol: ?GetThisClass@CMFCRibbonCustomizePropertyPage@@SAPEAUCRuntimeClass@@XZ
// Symbol: ?GetRuntimeClass@CMFCRibbonCustomizePropertyPage@@UEBAPEAUCRuntimeClass@@XZ
RIBBON_GETTERS(CMFCRibbonCustomizePropertyPage,
           impl__GetThisClass_CMFCRibbonCustomizePropertyPage__SAPEAUCRuntimeClass__XZ,
           impl__GetRuntimeClass_CMFCRibbonCustomizePropertyPage__UEBAPEAUCRuntimeClass__XZ)
// Symbol: ?GetThisClass@CMFCRibbonCustomizeDialog@@SAPEAUCRuntimeClass@@XZ
// Symbol: ?GetRuntimeClass@CMFCRibbonCustomizeDialog@@UEBAPEAUCRuntimeClass@@XZ
RIBBON_GETTERS(CMFCRibbonCustomizeDialog,
           impl__GetThisClass_CMFCRibbonCustomizeDialog__SAPEAUCRuntimeClass__XZ,
           impl__GetRuntimeClass_CMFCRibbonCustomizeDialog__UEBAPEAUCRuntimeClass__XZ)
// Symbol: ?GetThisClass@CMFCRibbonBaseElement@@SAPEAUCRuntimeClass@@XZ
// Symbol: ?GetRuntimeClass@CMFCRibbonBaseElement@@UEBAPEAUCRuntimeClass@@XZ
RIBBON_GETTERS(CMFCRibbonBaseElement,
           impl__GetThisClass_CMFCRibbonBaseElement__SAPEAUCRuntimeClass__XZ,
           impl__GetRuntimeClass_CMFCRibbonBaseElement__UEBAPEAUCRuntimeClass__XZ)
// Symbol: ?GetThisClass@CMFCRibbonButton@@SAPEAUCRuntimeClass@@XZ
// Symbol: ?GetRuntimeClass@CMFCRibbonButton@@UEBAPEAUCRuntimeClass@@XZ
RIBBON_GETTERS(CMFCRibbonButton,
           impl__GetThisClass_CMFCRibbonButton__SAPEAUCRuntimeClass__XZ,
           impl__GetRuntimeClass_CMFCRibbonButton__UEBAPEAUCRuntimeClass__XZ)
// Symbol: ?GetThisClass@CMFCRibbonApplicationButton@@SAPEAUCRuntimeClass@@XZ
// Symbol: ?GetRuntimeClass@CMFCRibbonApplicationButton@@UEBAPEAUCRuntimeClass@@XZ
RIBBON_GETTERS(CMFCRibbonApplicationButton,
           impl__GetThisClass_CMFCRibbonApplicationButton__SAPEAUCRuntimeClass__XZ,
           impl__GetRuntimeClass_CMFCRibbonApplicationButton__UEBAPEAUCRuntimeClass__XZ)
// Symbol: ?GetThisClass@CMFCRibbonButtonsGroup@@SAPEAUCRuntimeClass@@XZ
// Symbol: ?GetRuntimeClass@CMFCRibbonButtonsGroup@@UEBAPEAUCRuntimeClass@@XZ
RIBBON_GETTERS(CMFCRibbonButtonsGroup,
           impl__GetThisClass_CMFCRibbonButtonsGroup__SAPEAUCRuntimeClass__XZ,
           impl__GetRuntimeClass_CMFCRibbonButtonsGroup__UEBAPEAUCRuntimeClass__XZ)
// Symbol: ?GetThisClass@CMFCRibbonCaptionButton@@SAPEAUCRuntimeClass@@XZ
// Symbol: ?GetRuntimeClass@CMFCRibbonCaptionButton@@UEBAPEAUCRuntimeClass@@XZ
RIBBON_GETTERS(CMFCRibbonCaptionButton,
           impl__GetThisClass_CMFCRibbonCaptionButton__SAPEAUCRuntimeClass__XZ,
           impl__GetRuntimeClass_CMFCRibbonCaptionButton__UEBAPEAUCRuntimeClass__XZ)
// Symbol: ?GetThisClass@CMFCRibbonCheckBox@@SAPEAUCRuntimeClass@@XZ
// Symbol: ?GetRuntimeClass@CMFCRibbonCheckBox@@UEBAPEAUCRuntimeClass@@XZ
RIBBON_GETTERS(CMFCRibbonCheckBox,
           impl__GetThisClass_CMFCRibbonCheckBox__SAPEAUCRuntimeClass__XZ,
           impl__GetRuntimeClass_CMFCRibbonCheckBox__UEBAPEAUCRuntimeClass__XZ)
// Symbol: ?GetThisClass@CMFCRibbonGallery@@SAPEAUCRuntimeClass@@XZ
// Symbol: ?GetRuntimeClass@CMFCRibbonGallery@@UEBAPEAUCRuntimeClass@@XZ
RIBBON_GETTERS(CMFCRibbonGallery,
           impl__GetThisClass_CMFCRibbonGallery__SAPEAUCRuntimeClass__XZ,
           impl__GetRuntimeClass_CMFCRibbonGallery__UEBAPEAUCRuntimeClass__XZ)
// Symbol: ?GetThisClass@CMFCRibbonColorButton@@SAPEAUCRuntimeClass@@XZ
// Symbol: ?GetRuntimeClass@CMFCRibbonColorButton@@UEBAPEAUCRuntimeClass@@XZ
RIBBON_GETTERS(CMFCRibbonColorButton,
           impl__GetThisClass_CMFCRibbonColorButton__SAPEAUCRuntimeClass__XZ,
           impl__GetRuntimeClass_CMFCRibbonColorButton__UEBAPEAUCRuntimeClass__XZ)
// Symbol: ?GetThisClass@CMFCRibbonColorMenuButton@@SAPEAUCRuntimeClass@@XZ
// Symbol: ?GetRuntimeClass@CMFCRibbonColorMenuButton@@UEBAPEAUCRuntimeClass@@XZ
RIBBON_GETTERS(CMFCRibbonColorMenuButton,
           impl__GetThisClass_CMFCRibbonColorMenuButton__SAPEAUCRuntimeClass__XZ,
           impl__GetRuntimeClass_CMFCRibbonColorMenuButton__UEBAPEAUCRuntimeClass__XZ)
// Symbol: ?GetThisClass@CMFCRibbonEdit@@SAPEAUCRuntimeClass@@XZ
// Symbol: ?GetRuntimeClass@CMFCRibbonEdit@@UEBAPEAUCRuntimeClass@@XZ
RIBBON_GETTERS(CMFCRibbonEdit,
           impl__GetThisClass_CMFCRibbonEdit__SAPEAUCRuntimeClass__XZ,
           impl__GetRuntimeClass_CMFCRibbonEdit__UEBAPEAUCRuntimeClass__XZ)
// Symbol: ?GetThisClass@CMFCRibbonComboBox@@SAPEAUCRuntimeClass@@XZ
// Symbol: ?GetRuntimeClass@CMFCRibbonComboBox@@UEBAPEAUCRuntimeClass@@XZ
RIBBON_GETTERS(CMFCRibbonComboBox,
           impl__GetThisClass_CMFCRibbonComboBox__SAPEAUCRuntimeClass__XZ,
           impl__GetRuntimeClass_CMFCRibbonComboBox__UEBAPEAUCRuntimeClass__XZ)
// Symbol: ?GetThisClass@CMFCRibbonContextCaption@@SAPEAUCRuntimeClass@@XZ
// Symbol: ?GetRuntimeClass@CMFCRibbonContextCaption@@UEBAPEAUCRuntimeClass@@XZ
RIBBON_GETTERS(CMFCRibbonContextCaption,
           impl__GetThisClass_CMFCRibbonContextCaption__SAPEAUCRuntimeClass__XZ,
           impl__GetRuntimeClass_CMFCRibbonContextCaption__UEBAPEAUCRuntimeClass__XZ)
// Symbol: ?GetThisClass@CMFCRibbonDefaultPanelButton@@SAPEAUCRuntimeClass@@XZ
// Symbol: ?GetRuntimeClass@CMFCRibbonDefaultPanelButton@@UEBAPEAUCRuntimeClass@@XZ
RIBBON_GETTERS(CMFCRibbonDefaultPanelButton,
           impl__GetThisClass_CMFCRibbonDefaultPanelButton__SAPEAUCRuntimeClass__XZ,
           impl__GetRuntimeClass_CMFCRibbonDefaultPanelButton__UEBAPEAUCRuntimeClass__XZ)
// Symbol: ?GetThisClass@CMFCRibbonFontComboBox@@SAPEAUCRuntimeClass@@XZ
// Symbol: ?GetRuntimeClass@CMFCRibbonFontComboBox@@UEBAPEAUCRuntimeClass@@XZ
RIBBON_GETTERS(CMFCRibbonFontComboBox,
           impl__GetThisClass_CMFCRibbonFontComboBox__SAPEAUCRuntimeClass__XZ,
           impl__GetRuntimeClass_CMFCRibbonFontComboBox__UEBAPEAUCRuntimeClass__XZ)
// Symbol: ?GetThisClass@CMFCRibbonGalleryIcon@@SAPEAUCRuntimeClass@@XZ
// Symbol: ?GetRuntimeClass@CMFCRibbonGalleryIcon@@UEBAPEAUCRuntimeClass@@XZ
RIBBON_GETTERS(CMFCRibbonGalleryIcon,
           impl__GetThisClass_CMFCRibbonGalleryIcon__SAPEAUCRuntimeClass__XZ,
           impl__GetRuntimeClass_CMFCRibbonGalleryIcon__UEBAPEAUCRuntimeClass__XZ)
// Symbol: ?GetThisClass@CMFCRibbonLabel@@SAPEAUCRuntimeClass@@XZ
// Symbol: ?GetRuntimeClass@CMFCRibbonLabel@@UEBAPEAUCRuntimeClass@@XZ
RIBBON_GETTERS(CMFCRibbonLabel,
           impl__GetThisClass_CMFCRibbonLabel__SAPEAUCRuntimeClass__XZ,
           impl__GetRuntimeClass_CMFCRibbonLabel__UEBAPEAUCRuntimeClass__XZ)
// Symbol: ?GetThisClass@CMFCRibbonLaunchButton@@SAPEAUCRuntimeClass@@XZ
// Symbol: ?GetRuntimeClass@CMFCRibbonLaunchButton@@UEBAPEAUCRuntimeClass@@XZ
RIBBON_GETTERS(CMFCRibbonLaunchButton,
           impl__GetThisClass_CMFCRibbonLaunchButton__SAPEAUCRuntimeClass__XZ,
           impl__GetRuntimeClass_CMFCRibbonLaunchButton__UEBAPEAUCRuntimeClass__XZ)
// Symbol: ?GetThisClass@CMFCRibbonLinkCtrl@@SAPEAUCRuntimeClass@@XZ
// Symbol: ?GetRuntimeClass@CMFCRibbonLinkCtrl@@UEBAPEAUCRuntimeClass@@XZ
RIBBON_GETTERS(CMFCRibbonLinkCtrl,
           impl__GetThisClass_CMFCRibbonLinkCtrl__SAPEAUCRuntimeClass__XZ,
           impl__GetRuntimeClass_CMFCRibbonLinkCtrl__UEBAPEAUCRuntimeClass__XZ)
// Symbol: ?GetThisClass@CMFCRibbonMainPanelButton@@SAPEAUCRuntimeClass@@XZ
// Symbol: ?GetRuntimeClass@CMFCRibbonMainPanelButton@@UEBAPEAUCRuntimeClass@@XZ
RIBBON_GETTERS(CMFCRibbonMainPanelButton,
           impl__GetThisClass_CMFCRibbonMainPanelButton__SAPEAUCRuntimeClass__XZ,
           impl__GetRuntimeClass_CMFCRibbonMainPanelButton__UEBAPEAUCRuntimeClass__XZ)
// Symbol: ?GetThisClass@CMFCRibbonProgressBar@@SAPEAUCRuntimeClass@@XZ
// Symbol: ?GetRuntimeClass@CMFCRibbonProgressBar@@UEBAPEAUCRuntimeClass@@XZ
RIBBON_GETTERS(CMFCRibbonProgressBar,
           impl__GetThisClass_CMFCRibbonProgressBar__SAPEAUCRuntimeClass__XZ,
           impl__GetRuntimeClass_CMFCRibbonProgressBar__UEBAPEAUCRuntimeClass__XZ)
// Symbol: ?GetThisClass@CMFCRibbonQuickAccessCustomizeButton@@SAPEAUCRuntimeClass@@XZ
// Symbol: ?GetRuntimeClass@CMFCRibbonQuickAccessCustomizeButton@@UEBAPEAUCRuntimeClass@@XZ
RIBBON_GETTERS(CMFCRibbonQuickAccessCustomizeButton,
           impl__GetThisClass_CMFCRibbonQuickAccessCustomizeButton__SAPEAUCRuntimeClass__XZ,
           impl__GetRuntimeClass_CMFCRibbonQuickAccessCustomizeButton__UEBAPEAUCRuntimeClass__XZ)
// Symbol: ?GetThisClass@CMFCRibbonQuickAccessToolBar@@SAPEAUCRuntimeClass@@XZ
// Symbol: ?GetRuntimeClass@CMFCRibbonQuickAccessToolBar@@UEBAPEAUCRuntimeClass@@XZ
RIBBON_GETTERS(CMFCRibbonQuickAccessToolBar,
           impl__GetThisClass_CMFCRibbonQuickAccessToolBar__SAPEAUCRuntimeClass__XZ,
           impl__GetRuntimeClass_CMFCRibbonQuickAccessToolBar__UEBAPEAUCRuntimeClass__XZ)
// Symbol: ?GetThisClass@CMFCRibbonRecentFilesList@@SAPEAUCRuntimeClass@@XZ
// Symbol: ?GetRuntimeClass@CMFCRibbonRecentFilesList@@UEBAPEAUCRuntimeClass@@XZ
RIBBON_GETTERS(CMFCRibbonRecentFilesList,
           impl__GetThisClass_CMFCRibbonRecentFilesList__SAPEAUCRuntimeClass__XZ,
           impl__GetRuntimeClass_CMFCRibbonRecentFilesList__UEBAPEAUCRuntimeClass__XZ)
// Symbol: ?GetThisClass@CMFCRibbonSeparator@@SAPEAUCRuntimeClass@@XZ
// Symbol: ?GetRuntimeClass@CMFCRibbonSeparator@@UEBAPEAUCRuntimeClass@@XZ
RIBBON_GETTERS(CMFCRibbonSeparator,
           impl__GetThisClass_CMFCRibbonSeparator__SAPEAUCRuntimeClass__XZ,
           impl__GetRuntimeClass_CMFCRibbonSeparator__UEBAPEAUCRuntimeClass__XZ)
// Symbol: ?GetThisClass@CMFCRibbonSlider@@SAPEAUCRuntimeClass@@XZ
// Symbol: ?GetRuntimeClass@CMFCRibbonSlider@@UEBAPEAUCRuntimeClass@@XZ
RIBBON_GETTERS(CMFCRibbonSlider,
           impl__GetThisClass_CMFCRibbonSlider__SAPEAUCRuntimeClass__XZ,
           impl__GetRuntimeClass_CMFCRibbonSlider__UEBAPEAUCRuntimeClass__XZ)
// Symbol: ?GetThisClass@CMFCRibbonStatusBarCustomizeButton@@SAPEAUCRuntimeClass@@XZ
// Symbol: ?GetRuntimeClass@CMFCRibbonStatusBarCustomizeButton@@UEBAPEAUCRuntimeClass@@XZ
RIBBON_GETTERS(CMFCRibbonStatusBarCustomizeButton,
           impl__GetThisClass_CMFCRibbonStatusBarCustomizeButton__SAPEAUCRuntimeClass__XZ,
           impl__GetRuntimeClass_CMFCRibbonStatusBarCustomizeButton__UEBAPEAUCRuntimeClass__XZ)
// Symbol: ?GetThisClass@CMFCRibbonStatusBarPane@@SAPEAUCRuntimeClass@@XZ
// Symbol: ?GetRuntimeClass@CMFCRibbonStatusBarPane@@UEBAPEAUCRuntimeClass@@XZ
RIBBON_GETTERS(CMFCRibbonStatusBarPane,
           impl__GetThisClass_CMFCRibbonStatusBarPane__SAPEAUCRuntimeClass__XZ,
           impl__GetRuntimeClass_CMFCRibbonStatusBarPane__UEBAPEAUCRuntimeClass__XZ)
// Symbol: ?GetThisClass@CMFCRibbonTab@@SAPEAUCRuntimeClass@@XZ
// Symbol: ?GetRuntimeClass@CMFCRibbonTab@@UEBAPEAUCRuntimeClass@@XZ
RIBBON_GETTERS(CMFCRibbonTab,
           impl__GetThisClass_CMFCRibbonTab__SAPEAUCRuntimeClass__XZ,
           impl__GetRuntimeClass_CMFCRibbonTab__UEBAPEAUCRuntimeClass__XZ)
// Symbol: ?GetThisClass@CMFCRibbonTabsGroup@@SAPEAUCRuntimeClass@@XZ
// Symbol: ?GetRuntimeClass@CMFCRibbonTabsGroup@@UEBAPEAUCRuntimeClass@@XZ
RIBBON_GETTERS(CMFCRibbonTabsGroup,
           impl__GetThisClass_CMFCRibbonTabsGroup__SAPEAUCRuntimeClass__XZ,
           impl__GetRuntimeClass_CMFCRibbonTabsGroup__UEBAPEAUCRuntimeClass__XZ)
// Symbol: ?GetThisClass@CMFCRibbonUndoButton@@SAPEAUCRuntimeClass@@XZ
// Symbol: ?GetRuntimeClass@CMFCRibbonUndoButton@@UEBAPEAUCRuntimeClass@@XZ
RIBBON_GETTERS(CMFCRibbonUndoButton,
           impl__GetThisClass_CMFCRibbonUndoButton__SAPEAUCRuntimeClass__XZ,
           impl__GetRuntimeClass_CMFCRibbonUndoButton__UEBAPEAUCRuntimeClass__XZ)
// Symbol: ?GetThisClass@CRibbonUndoLabel@@SAPEAUCRuntimeClass@@XZ
// Symbol: ?GetRuntimeClass@CRibbonUndoLabel@@UEBAPEAUCRuntimeClass@@XZ
RIBBON_GETTERS(CRibbonUndoLabel,
           impl__GetThisClass_CRibbonUndoLabel__SAPEAUCRuntimeClass__XZ,
           impl__GetRuntimeClass_CRibbonUndoLabel__UEBAPEAUCRuntimeClass__XZ)
// Symbol: ?GetThisClass@CMFCRibbonCustomizeCategory@@SAPEAUCRuntimeClass@@XZ
// Symbol: ?GetRuntimeClass@CMFCRibbonCustomizeCategory@@UEBAPEAUCRuntimeClass@@XZ
RIBBON_GETTERS(CMFCRibbonCustomizeCategory,
           impl__GetThisClass_CMFCRibbonCustomizeCategory__SAPEAUCRuntimeClass__XZ,
           impl__GetRuntimeClass_CMFCRibbonCustomizeCategory__UEBAPEAUCRuntimeClass__XZ)
// Symbol: ?GetThisClass@CMFCRibbonMainPanel@@SAPEAUCRuntimeClass@@XZ
// Symbol: ?GetRuntimeClass@CMFCRibbonMainPanel@@UEBAPEAUCRuntimeClass@@XZ
RIBBON_GETTERS(CMFCRibbonMainPanel,
           impl__GetThisClass_CMFCRibbonMainPanel__SAPEAUCRuntimeClass__XZ,
           impl__GetRuntimeClass_CMFCRibbonMainPanel__UEBAPEAUCRuntimeClass__XZ)
// Symbol: ?GetThisClass@CMFCRibbonRichEditCtrl@@SAPEAUCRuntimeClass@@XZ
// Symbol: ?GetRuntimeClass@CMFCRibbonRichEditCtrl@@UEBAPEAUCRuntimeClass@@XZ
RIBBON_GETTERS(CMFCRibbonRichEditCtrl,
           impl__GetThisClass_CMFCRibbonRichEditCtrl__SAPEAUCRuntimeClass__XZ,
           impl__GetRuntimeClass_CMFCRibbonRichEditCtrl__UEBAPEAUCRuntimeClass__XZ)
// Symbol: ?GetThisClass@CMFCRibbonStatusBar@@SAPEAUCRuntimeClass@@XZ
// Symbol: ?GetRuntimeClass@CMFCRibbonStatusBar@@UEBAPEAUCRuntimeClass@@XZ
RIBBON_GETTERS(CMFCRibbonStatusBar,
           impl__GetThisClass_CMFCRibbonStatusBar__SAPEAUCRuntimeClass__XZ,
           impl__GetRuntimeClass_CMFCRibbonStatusBar__UEBAPEAUCRuntimeClass__XZ)
// Symbol: ?GetThisClass@CMFCRibbonGalleryMenuButton@@SAPEAUCRuntimeClass@@XZ
// Symbol: ?GetRuntimeClass@CMFCRibbonGalleryMenuButton@@UEBAPEAUCRuntimeClass@@XZ
RIBBON_GETTERS(CMFCRibbonGalleryMenuButton,
           impl__GetThisClass_CMFCRibbonGalleryMenuButton__SAPEAUCRuntimeClass__XZ,
           impl__GetRuntimeClass_CMFCRibbonGalleryMenuButton__UEBAPEAUCRuntimeClass__XZ)

#undef RIBBON_GETTERS
