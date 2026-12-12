// RuntimeClasses — OpenMFC implementation.
// Sources: global_mfc_toolbars_rtti.cpp, global_popupmenu_button_rtti.cpp, global_propgrid_rtti.cpp, global_ribbon_elements_rtti.cpp, global_ribbon_panels_rtti.cpp, global_toolbar_buttons_rtti.cpp

// OpenMFC: RTTI getters (GetThisClass / GetRuntimeClass) for 11 classes.
// File-internal CRuntimeClass descriptors; real m_nObjectSize / m_wSchema harvested
// from mfc140u.dll (tools/harvest). GetRuntimeClass returns the static descriptor
// directly (no self-dispatch). // Symbol: markers auto-exclude the weak stubs.
// Named global_*_rtti.cpp so build_phase4.sh's shard glob compiles it.

#include "openmfc/afxmfc.h"

#ifdef __GNUC__
  #define MS_ABI __attribute__((ms_abi))
#else
  #define MS_ABI
#endif

// m_lpszClassName, m_nObjectSize, m_wSchema, m_pfnCreateObject,
// m_pfnGetBaseClass, m_pNextClass, m_pClassInit.
#define MFC_TOOLBARS_DESC(Cls, Size, Schema, BaseDesc) \
    static CRuntimeClass* AFXAPI _openmfc_gb_##Cls() { return (BaseDesc); } \
    CRuntimeClass class##Cls = { #Cls, (Size), (Schema), nullptr, &_openmfc_gb_##Cls, nullptr, nullptr }
MFC_TOOLBARS_DESC(CMFCBaseToolBar, 1016, 0xFFFF, &CPane::classCPane);
MFC_TOOLBARS_DESC(CMFCToolBar, 4944, 0x80000001, &classCMFCBaseToolBar);
MFC_TOOLBARS_DESC(CMFCPopupMenuBar, 5152, 0x00000001, &classCMFCToolBar);
MFC_TOOLBARS_DESC(CMFCColorBar, 5384, 0x00000001, &classCMFCPopupMenuBar);
MFC_TOOLBARS_DESC(CMFCDropDownToolBar, 4944, 0x00000001, &classCMFCToolBar);
MFC_TOOLBARS_DESC(CMFCMenuBar, 5056, 0x80000001, &classCMFCToolBar);
MFC_TOOLBARS_DESC(CMFCOutlookBarPane, 11112, 0x00000001, &classCMFCToolBar);
MFC_TOOLBARS_DESC(CMFCOutlookBarToolBar, 5008, 0xFFFF, &classCMFCToolBar);
MFC_TOOLBARS_DESC(CMFCPrintPreviewToolBar, 4944, 0xFFFF, &classCMFCToolBar);
MFC_TOOLBARS_DESC(CMFCRibbonPanelMenuBar, 5520, 0xFFFF, &classCMFCPopupMenuBar);
MFC_TOOLBARS_DESC(CMFCTasksPaneToolBar, 4960, 0x00000001, &classCMFCToolBar);
#undef MFC_TOOLBARS_DESC

#define MFC_TOOLBARS_GETTERS(Cls, GetThisSym, GetRtSym) \
    extern "C" CRuntimeClass* MS_ABI GetThisSym() { return &class##Cls; } \
    extern "C" CRuntimeClass* MS_ABI GetRtSym(const void*) { return &class##Cls; }

// OpenMFC: RTTI getters (GetThisClass / GetRuntimeClass) for 9 classes.
// File-internal CRuntimeClass descriptors; real m_nObjectSize / m_wSchema harvested
// from mfc140u.dll (tools/harvest). GetRuntimeClass returns the static descriptor
// directly (no self-dispatch). // Symbol: markers auto-exclude the weak stubs.
// Named global_*_rtti.cpp so build_phase4.sh's shard glob compiles it.

#include "openmfc/afxmfc.h"
#include "openmfc/afxwin.h"

#ifdef __GNUC__
  #define MS_ABI __attribute__((ms_abi))
#else
  #define MS_ABI
#endif

// m_lpszClassName, m_nObjectSize, m_wSchema, m_pfnCreateObject,
// m_pfnGetBaseClass, m_pNextClass, m_pClassInit.
#define POPUPMENU_BUTTON_DESC(Cls, Size, Schema, BaseDesc) \
    static CRuntimeClass* AFXAPI _openmfc_gb_##Cls() { return (BaseDesc); } \
    CRuntimeClass class##Cls = { #Cls, (Size), (Schema), nullptr, &_openmfc_gb_##Cls, nullptr, nullptr }
POPUPMENU_BUTTON_DESC(CMFCPopupMenu, 6600, 0x80000001, &CMiniFrameWnd::classCMiniFrameWnd);
POPUPMENU_BUTTON_DESC(CMFCColorPopupMenu, 11992, 0xFFFF, &classCMFCPopupMenu);
POPUPMENU_BUTTON_DESC(CMFCDropDownListBox, 6640, 0xFFFF, &classCMFCPopupMenu);
POPUPMENU_BUTTON_DESC(CMFCRibbonPanelMenu, 12128, 0xFFFF, &classCMFCPopupMenu);
extern "C" void* impl__CreateObject_CMFCRibbonMiniToolBar__SAPEAVCObject__XZ();
static CObject* AFXAPI RibbonMiniToolBarRuntimeFactory() {
    return static_cast<CObject*>(impl__CreateObject_CMFCRibbonMiniToolBar__SAPEAVCObject__XZ());
}
static CRuntimeClass* AFXAPI _openmfc_gb_CMFCRibbonMiniToolBar() { return &classCMFCRibbonPanelMenu; }
CRuntimeClass classCMFCRibbonMiniToolBar={"CMFCRibbonMiniToolBar",12144,0xffff,&RibbonMiniToolBarRuntimeFactory,&_openmfc_gb_CMFCRibbonMiniToolBar,nullptr,nullptr};
POPUPMENU_BUTTON_DESC(CMFCButton, 2848, 0xFFFF, &CButton::classCButton);
POPUPMENU_BUTTON_DESC(CMFCColorButton, 3016, 0xFFFF, &classCMFCButton);
POPUPMENU_BUTTON_DESC(CMFCLinkCtrl, 2880, 0xFFFF, &classCMFCButton);
POPUPMENU_BUTTON_DESC(CMFCMenuButton, 2888, 0xFFFF, &classCMFCButton);
#undef POPUPMENU_BUTTON_DESC

#define POPUPMENU_BUTTON_GETTERS(Cls, GetThisSym, GetRtSym) \
    extern "C" CRuntimeClass* MS_ABI GetThisSym() { return &class##Cls; } \
    extern "C" CRuntimeClass* MS_ABI GetRtSym(const void*) { return &class##Cls; }

// OpenMFC: RTTI getters (GetThisClass / GetRuntimeClass) for 9 classes.
// File-internal CRuntimeClass descriptors; real m_nObjectSize / m_wSchema harvested
// from mfc140u.dll (tools/harvest). GetRuntimeClass returns the static descriptor
// directly (no self-dispatch). // Symbol: markers auto-exclude the weak stubs.
// Named global_*_rtti.cpp so build_phase4.sh's shard glob compiles it.

#include "openmfc/afx.h"
#include "openmfc/afxwin.h"
#include "openmfc/afxmfc.h"

#ifdef __GNUC__
  #define MS_ABI __attribute__((ms_abi))
#else
  #define MS_ABI
#endif

// m_lpszClassName, m_nObjectSize, m_wSchema, m_pfnCreateObject,
// m_pfnGetBaseClass, m_pNextClass, m_pClassInit.
#define PROPGRID_DESC(Cls, Size, Schema, BaseDesc) \
    static CRuntimeClass* AFXAPI _openmfc_gb_##Cls() { return (BaseDesc); } \
    CRuntimeClass class##Cls = { #Cls, (Size), (Schema), nullptr, &_openmfc_gb_##Cls, nullptr, nullptr }
PROPGRID_DESC(CMFCPropertyGridProperty, 352, 0xFFFF, &CObject::classCObject);
PROPGRID_DESC(CMFCPropertyGridColorProperty, 440, 0xFFFF, &classCMFCPropertyGridProperty);
PROPGRID_DESC(CMFCPropertyGridFileProperty, 384, 0xFFFF, &classCMFCPropertyGridProperty);
PROPGRID_DESC(CMFCPropertyGridFontProperty, 552, 0xFFFF, &classCMFCPropertyGridProperty);
PROPGRID_DESC(CMFCPropertyPage, 384, 0xFFFF, &CPropertyPage::classCPropertyPage);
PROPGRID_DESC(CMFCRibbonCustomizePropertyPage, 7376, 0xFFFF, &classCMFCPropertyPage);
PROPGRID_DESC(CMFCPropertySheet, 29232, 0xFFFF, &CPropertySheet::classCPropertySheet);
PROPGRID_DESC(CMFCRibbonCustomizeDialog, 29240, 0xFFFF, &classCMFCPropertySheet);
PROPGRID_DESC(CMFCPropertyGridCtrl, 1720, 0xFFFF, &CWnd::classCWnd);
#undef PROPGRID_DESC

#define PROPGRID_GETTERS(Cls, GetThisSym, GetRtSym) \
    extern "C" CRuntimeClass* MS_ABI GetThisSym() { return &class##Cls; } \
    extern "C" CRuntimeClass* MS_ABI GetRtSym(const void*) { return &class##Cls; }

// OpenMFC: RTTI getters (GetThisClass / GetRuntimeClass) for 32 classes.
// File-internal CRuntimeClass descriptors; real m_nObjectSize / m_wSchema harvested
// from mfc140u.dll (tools/harvest). GetRuntimeClass returns the static descriptor
// directly (no self-dispatch). // Symbol: markers auto-exclude the weak stubs.
// Named global_*_rtti.cpp so build_phase4.sh's shard glob compiles it.

#include "openmfc/afxmfc.h"

#ifdef __GNUC__
  #define MS_ABI __attribute__((ms_abi))
#else
  #define MS_ABI
#endif

// m_lpszClassName, m_nObjectSize, m_wSchema, m_pfnCreateObject,
// m_pfnGetBaseClass, m_pNextClass, m_pClassInit.
#define RIBBON_ELEMENTS_DESC(Cls, Size, Schema, BaseDesc) \
    static CRuntimeClass* AFXAPI _openmfc_gb_##Cls() { return (BaseDesc); } \
    CRuntimeClass class##Cls = { #Cls, (Size), (Schema), nullptr, &_openmfc_gb_##Cls, nullptr, nullptr }
#define RIBBON_CONCRETE_DESC(Cls, Size, Schema, BaseDesc) \
    static CRuntimeClass* AFXAPI _openmfc_gb_##Cls() { return (BaseDesc); } \
    static CObject* PASCAL _openmfc_create_##Cls() { return new Cls(); } \
    CRuntimeClass class##Cls = { #Cls, (Size), (Schema), &_openmfc_create_##Cls, &_openmfc_gb_##Cls, nullptr, nullptr }
RIBBON_ELEMENTS_DESC(CMFCBaseAccessibleObject, 160, 0xFFFF, &CCmdTarget::classCCmdTarget);
RIBBON_ELEMENTS_DESC(CMFCRibbonBaseElement, 384, 0xFFFF, &classCMFCBaseAccessibleObject);
RIBBON_CONCRETE_DESC(CMFCRibbonButton, 624, 0xFFFF, &classCMFCRibbonBaseElement);
RIBBON_CONCRETE_DESC(CMFCRibbonApplicationButton, 1440, 0xFFFF, &classCMFCRibbonButton);
RIBBON_CONCRETE_DESC(CMFCRibbonButtonsGroup, 1648, 0xFFFF, &classCMFCRibbonBaseElement);
RIBBON_CONCRETE_DESC(CMFCRibbonCaptionButton, 632, 0xFFFF, &classCMFCRibbonButton);
RIBBON_CONCRETE_DESC(CMFCRibbonCheckBox, 624, 0xFFFF, &classCMFCRibbonButton);
RIBBON_CONCRETE_DESC(CMFCRibbonGallery, 1272, 0xFFFF, &classCMFCRibbonButton);
RIBBON_CONCRETE_DESC(CMFCRibbonColorButton, 1496, 0xFFFF, &classCMFCRibbonGallery);
// Retail descriptor 0x302c78 uses the internal color-menu factory (0xf3b50).
extern "C" CObject* MS_ABI impl__CreateObject_CMFCRibbonColorMenuButton__SAPEAVCObject__XZ();
static CRuntimeClass* AFXAPI _openmfc_gb_CMFCRibbonColorMenuButton() { return &classCMFCRibbonButton; }
CRuntimeClass classCMFCRibbonColorMenuButton={"CMFCRibbonColorMenuButton",640,0xffff,&impl__CreateObject_CMFCRibbonColorMenuButton__SAPEAVCObject__XZ,&_openmfc_gb_CMFCRibbonColorMenuButton,nullptr,nullptr};
RIBBON_CONCRETE_DESC(CMFCRibbonEdit, 688, 0xFFFF, &classCMFCRibbonButton);
static CRuntimeClass* AFXAPI _openmfc_gb_CMFCRibbonComboBox() { return &classCMFCRibbonEdit; }
static CObject* AFXAPI CreateRibbonCombo() { auto* p=new CMFCRibbonComboBox(0,FALSE); p->m_nWidth=p->m_nWidthFloaty=0; return p; }
CRuntimeClass classCMFCRibbonComboBox = {
    "CMFCRibbonComboBox", sizeof(CMFCRibbonComboBox), 0xFFFF, CreateRibbonCombo,
    &_openmfc_gb_CMFCRibbonComboBox, nullptr, nullptr
};
RIBBON_CONCRETE_DESC(CMFCRibbonContextCaption, 640, 0xFFFF, &classCMFCRibbonButton);
extern "C" CObject* MS_ABI impl__CreateObject_CMFCRibbonDefaultPanelButton__SAPEAVCObject__XZ();
static CRuntimeClass* AFXAPI _openmfc_gb_CMFCRibbonDefaultPanelButton() {return &classCMFCRibbonButton;}
CRuntimeClass classCMFCRibbonDefaultPanelButton={"CMFCRibbonDefaultPanelButton",640,0xffff,&impl__CreateObject_CMFCRibbonDefaultPanelButton__SAPEAVCObject__XZ,&_openmfc_gb_CMFCRibbonDefaultPanelButton,nullptr,nullptr};
static CRuntimeClass* AFXAPI _openmfc_gb_CMFCRibbonFontComboBox() { return &classCMFCRibbonComboBox; }
static CObject* AFXAPI CreateRibbonFontCombo() { return new CMFCRibbonFontComboBox(); }
CRuntimeClass classCMFCRibbonFontComboBox = {
    "CMFCRibbonFontComboBox", sizeof(CMFCRibbonFontComboBox), 0xFFFF, CreateRibbonFontCombo,
    &_openmfc_gb_CMFCRibbonFontComboBox, nullptr, nullptr
};
RIBBON_CONCRETE_DESC(CMFCRibbonGalleryIcon, 656, 0xFFFF, &classCMFCRibbonButton);
RIBBON_CONCRETE_DESC(CMFCRibbonLabel, 624, 0xFFFF, &classCMFCRibbonButton);
extern "C" CObject* impl__CreateObject_CMFCRibbonLaunchButton__SAPEAVCObject__XZ();
static CRuntimeClass* AFXAPI _openmfc_gb_CMFCRibbonLaunchButton() {return &classCMFCRibbonButton;}
CRuntimeClass classCMFCRibbonLaunchButton={"CMFCRibbonLaunchButton",632,0xffff,&impl__CreateObject_CMFCRibbonLaunchButton__SAPEAVCObject__XZ,&_openmfc_gb_CMFCRibbonLaunchButton,nullptr,nullptr};
RIBBON_CONCRETE_DESC(CMFCRibbonLinkCtrl, 632, 0xFFFF, &classCMFCRibbonButton);
// Retail descriptor 0x307428 points at the main-panel button factory.
extern "C" CObject* MS_ABI impl__CreateObject_CMFCRibbonMainPanelButton__SAPEAVCObject__XZ();
static CRuntimeClass* AFXAPI _openmfc_gb_CMFCRibbonMainPanelButton() {return &classCMFCRibbonButton;}
CRuntimeClass classCMFCRibbonMainPanelButton={"CMFCRibbonMainPanelButton",624,0xffff,&impl__CreateObject_CMFCRibbonMainPanelButton__SAPEAVCObject__XZ,&_openmfc_gb_CMFCRibbonMainPanelButton,nullptr,nullptr};
RIBBON_CONCRETE_DESC(CMFCRibbonProgressBar, 408, 0xFFFF, &classCMFCRibbonBaseElement);
extern "C" CObject* impl__CreateObject_CMFCRibbonQuickAccessCustomizeButton__SAPEAVCObject__XZ();
static CRuntimeClass* AFXAPI _openmfc_gb_CMFCRibbonQuickAccessCustomizeButton() {return &classCMFCRibbonButton;}
CRuntimeClass classCMFCRibbonQuickAccessCustomizeButton={"CMFCRibbonQuickAccessCustomizeButton",672,0xffff,&impl__CreateObject_CMFCRibbonQuickAccessCustomizeButton__SAPEAVCObject__XZ,&_openmfc_gb_CMFCRibbonQuickAccessCustomizeButton,nullptr,nullptr};
RIBBON_CONCRETE_DESC(CMFCRibbonQuickAccessToolBar, 1744, 0xFFFF, &classCMFCRibbonButtonsGroup);
// Retail dynamic factory 0x10f2e0 constructs the recent-files group.
extern "C" void* MS_ABI impl__CreateObject_CMFCRibbonRecentFilesList__SAPEAVCObject__XZ();
static CObject* AFXAPI CreateRibbonRecentFilesList() {
    return static_cast<CObject*>(impl__CreateObject_CMFCRibbonRecentFilesList__SAPEAVCObject__XZ());
}
static CRuntimeClass* AFXAPI _openmfc_gb_CMFCRibbonRecentFilesList() { return &classCMFCRibbonButtonsGroup; }
CRuntimeClass classCMFCRibbonRecentFilesList={"CMFCRibbonRecentFilesList",1648,0xffff,&CreateRibbonRecentFilesList,&_openmfc_gb_CMFCRibbonRecentFilesList,nullptr,nullptr};
RIBBON_CONCRETE_DESC(CMFCRibbonSeparator, 392, 0xFFFF, &classCMFCRibbonBaseElement);
RIBBON_CONCRETE_DESC(CMFCRibbonSlider, 480, 0xFFFF, &classCMFCRibbonBaseElement);
extern "C" CObject* impl__CreateObject_CMFCRibbonStatusBarCustomizeButton__SAPEAVCObject__XZ();
static CRuntimeClass* AFXAPI _openmfc_gb_CMFCRibbonStatusBarCustomizeButton() {return &classCMFCRibbonButton;}
CRuntimeClass classCMFCRibbonStatusBarCustomizeButton={"CMFCRibbonStatusBarCustomizeButton",624,0xffff,&impl__CreateObject_CMFCRibbonStatusBarCustomizeButton__SAPEAVCObject__XZ,&_openmfc_gb_CMFCRibbonStatusBarCustomizeButton,nullptr,nullptr};
RIBBON_CONCRETE_DESC(CMFCRibbonStatusBarPane, 1072, 0xFFFF, &classCMFCRibbonButton);
RIBBON_ELEMENTS_DESC(CMFCRibbonTab, 400, 0xFFFF, &classCMFCRibbonBaseElement);
extern "C" CObject* impl__CreateObject_CMFCRibbonTabsGroup__SAPEAVCObject__XZ();
static CRuntimeClass* AFXAPI _openmfc_gb_CMFCRibbonTabsGroup() {return &classCMFCRibbonButtonsGroup;}
CRuntimeClass classCMFCRibbonTabsGroup={"CMFCRibbonTabsGroup",1648,0xffff,&impl__CreateObject_CMFCRibbonTabsGroup__SAPEAVCObject__XZ,&_openmfc_gb_CMFCRibbonTabsGroup,nullptr,nullptr};
RIBBON_CONCRETE_DESC(CMFCRibbonUndoButton, 1352, 0xFFFF, &classCMFCRibbonGallery);
extern "C" CObject* MS_ABI impl__CreateObject_CRibbonUndoLabel__SAPEAVCObject__XZ();
static CRuntimeClass* AFXAPI _openmfc_gb_CRibbonUndoLabel() { return &classCMFCRibbonButton; }
CRuntimeClass classCRibbonUndoLabel = { "CRibbonUndoLabel", 624, 0xFFFF,
    &impl__CreateObject_CRibbonUndoLabel__SAPEAVCObject__XZ, &_openmfc_gb_CRibbonUndoLabel, nullptr, nullptr };
#undef RIBBON_ELEMENTS_DESC

#define RIBBON_ELEMENTS_GETTERS(Cls, GetThisSym, GetRtSym) \
    extern "C" CRuntimeClass* MS_ABI GetThisSym() { return &class##Cls; } \
    extern "C" CRuntimeClass* MS_ABI GetRtSym(const void*) { return &class##Cls; }

// OpenMFC: RTTI getters (GetThisClass / GetRuntimeClass) for 4 classes.
// File-internal CRuntimeClass descriptors; real m_nObjectSize / m_wSchema harvested
// from mfc140u.dll (tools/harvest). GetRuntimeClass returns the static descriptor
// directly (no self-dispatch). // Symbol: markers auto-exclude the weak stubs.
// Named global_*_rtti.cpp so build_phase4.sh's shard glob compiles it.

#include "openmfc/afx.h"
#include "openmfc/afxwin.h"
#include "openmfc/afxmfc.h"

#ifdef __GNUC__
  #define MS_ABI __attribute__((ms_abi))
#else
  #define MS_ABI
#endif

// m_lpszClassName, m_nObjectSize, m_wSchema, m_pfnCreateObject,
// m_pfnGetBaseClass, m_pNextClass, m_pClassInit.
#define RIBBON_PANELS_DESC(Cls, Size, Schema, BaseDesc) \
    static CRuntimeClass* AFXAPI _openmfc_gb_##Cls() { return (BaseDesc); } \
    CRuntimeClass class##Cls = { #Cls, (Size), (Schema), nullptr, &_openmfc_gb_##Cls, nullptr, nullptr }
RIBBON_PANELS_DESC(CMFCRibbonCustomizeCategory, 72, 0xFFFF, &CObject::classCObject);
extern "C" CObject* impl__CreateObject_CMFCRibbonMainPanel__SAPEAVCObject__XZ();
static CRuntimeClass* AFXAPI _openmfc_gb_CMFCRibbonMainPanel() { return &CMFCRibbonPanel::classCMFCRibbonPanel; }
CRuntimeClass classCMFCRibbonMainPanel={"CMFCRibbonMainPanel",1832,0xffff,&impl__CreateObject_CMFCRibbonMainPanel__SAPEAVCObject__XZ,&_openmfc_gb_CMFCRibbonMainPanel,nullptr,nullptr};
RIBBON_PANELS_DESC(CMFCRibbonRichEditCtrl, 264, 0xFFFF, &CRichEditCtrl::classCRichEditCtrl);
RIBBON_PANELS_DESC(CMFCRibbonStatusBar, 8728, 0xFFFF, &CMFCRibbonBar::classCMFCRibbonBar);
#undef RIBBON_PANELS_DESC

#define RIBBON_PANELS_GETTERS(Cls, GetThisSym, GetRtSym) \
    extern "C" CRuntimeClass* MS_ABI GetThisSym() { return &class##Cls; } \
    extern "C" CRuntimeClass* MS_ABI GetRtSym(const void*) { return &class##Cls; }

// OpenMFC: RTTI getters (GetThisClass / GetRuntimeClass) for 23 classes.
// File-internal CRuntimeClass descriptors; real m_nObjectSize / m_wSchema harvested
// from mfc140u.dll (tools/harvest). GetRuntimeClass returns the static descriptor
// directly (no self-dispatch). // Symbol: markers auto-exclude the weak stubs.
// Named global_*_rtti.cpp so build_phase4.sh's shard glob compiles it.

#include "openmfc/afx.h"
#include "openmfc/afxmfc.h"

#ifdef __GNUC__
  #define MS_ABI __attribute__((ms_abi))
#else
  #define MS_ABI
#endif

// m_lpszClassName, m_nObjectSize, m_wSchema, m_pfnCreateObject,
// m_pfnGetBaseClass, m_pNextClass, m_pClassInit.
#define TOOLBAR_BUTTONS_DESC(Cls, Size, Schema, BaseDesc) \
    static CRuntimeClass* AFXAPI _openmfc_gb_##Cls() { return (BaseDesc); } \
    CRuntimeClass class##Cls = { #Cls, (Size), (Schema), nullptr, &_openmfc_gb_##Cls, nullptr, nullptr }
TOOLBAR_BUTTONS_DESC(CMFCToolBarButton, 136, 0x80000001, &CObject::classCObject);
TOOLBAR_BUTTONS_DESC(CMFCToolBarComboBoxButton, 336, 0x00000001, &classCMFCToolBarButton);
TOOLBAR_BUTTONS_DESC(CHelpComboBoxButton, 344, 0x80000001, &classCMFCToolBarComboBoxButton);
TOOLBAR_BUTTONS_DESC(CMFCToolBarMenuButton, 296, 0x80000001, &classCMFCToolBarButton);
TOOLBAR_BUTTONS_DESC(CMFCColorMenuButton, 416, 0x80000001, &classCMFCToolBarMenuButton);
TOOLBAR_BUTTONS_DESC(CMFCCustomizeButton, 408, 0x80000001, &classCMFCToolBarMenuButton);
TOOLBAR_BUTTONS_DESC(CMFCCustomizeMenuButton, 328, 0xFFFF, &classCMFCToolBarMenuButton);
TOOLBAR_BUTTONS_DESC(CMFCDropDownToolbarButton, 176, 0x80000001, &classCMFCToolBarButton);
TOOLBAR_BUTTONS_DESC(CMFCOutlookBarPaneButton, 160, 0x00000001, &classCMFCToolBarButton);
// Retail descriptor 0x308818 uses the gallery-menu factory (0x114d10).
extern "C" void* MS_ABI impl__CreateObject_CMFCRibbonGalleryMenuButton__SAPEAVCObject__XZ();
static CObject* AFXAPI RibbonGalleryMenuRuntimeFactory() {
    return static_cast<CObject*>(impl__CreateObject_CMFCRibbonGalleryMenuButton__SAPEAVCObject__XZ());
}
static CRuntimeClass* AFXAPI _openmfc_gb_CMFCRibbonGalleryMenuButton() { return &classCMFCToolBarMenuButton; }
CRuntimeClass classCMFCRibbonGalleryMenuButton={"CMFCRibbonGalleryMenuButton",1568,0xffff,&RibbonGalleryMenuRuntimeFactory,&_openmfc_gb_CMFCRibbonGalleryMenuButton,nullptr,nullptr};
TOOLBAR_BUTTONS_DESC(CMFCShowAllButton, 296, 0xFFFF, &classCMFCToolBarMenuButton);
TOOLBAR_BUTTONS_DESC(CMFCToolBarColorButton, 176, 0x00000001, &classCMFCToolBarButton);
TOOLBAR_BUTTONS_DESC(CMFCToolBarDateTimeCtrl, 168, 0x00000001, &classCMFCToolBarButton);
TOOLBAR_BUTTONS_DESC(CMFCToolBarEditBoxButton, 176, 0x00000001, &classCMFCToolBarButton);
TOOLBAR_BUTTONS_DESC(CMFCToolBarFontComboBox, 352, 0x00000001, &classCMFCToolBarComboBoxButton);
TOOLBAR_BUTTONS_DESC(CMFCToolBarFontSizeComboBox, 344, 0x00000001, &classCMFCToolBarComboBoxButton);
TOOLBAR_BUTTONS_DESC(CMFCToolBarMenuButtonsButton, 144, 0xFFFF, &classCMFCToolBarButton);
TOOLBAR_BUTTONS_DESC(CMFCToolBarSpinEditBoxButton, 440, 0x00000001, &classCMFCToolBarEditBoxButton);
TOOLBAR_BUTTONS_DESC(CMFCToolBarSystemMenuButton, 312, 0x80000001, &classCMFCToolBarMenuButton);
TOOLBAR_BUTTONS_DESC(COutlookCustomizeButton, 408, 0xFFFF, &classCMFCCustomizeButton);
TOOLBAR_BUTTONS_DESC(CTasksPaneHistoryButton, 360, 0x00000001, &classCMFCToolBarMenuButton);
TOOLBAR_BUTTONS_DESC(CTasksPaneMenuButton, 304, 0x00000001, &classCMFCToolBarMenuButton);
TOOLBAR_BUTTONS_DESC(CTasksPaneNavigateButton, 136, 0x00000001, &classCMFCToolBarButton);
#undef TOOLBAR_BUTTONS_DESC

#define TOOLBAR_BUTTONS_GETTERS(Cls, GetThisSym, GetRtSym) \
    extern "C" CRuntimeClass* MS_ABI GetThisSym() { return &class##Cls; } \
    extern "C" CRuntimeClass* MS_ABI GetRtSym(const void*) { return &class##Cls; }

#define MFC_TOOLBARS_GETTERS(Cls, GetThisSym, GetRtSym) \
    extern "C" CRuntimeClass* MS_ABI GetThisSym() { return &class##Cls; } \
    extern "C" CRuntimeClass* MS_ABI GetRtSym(const void*) { return &class##Cls; }
// Symbol: ?GetThisClass@CMFCRibbonPanelMenuBar@@SAPEAUCRuntimeClass@@XZ
// Symbol: ?GetRuntimeClass@CMFCRibbonPanelMenuBar@@UEBAPEAUCRuntimeClass@@XZ
MFC_TOOLBARS_GETTERS(CMFCRibbonPanelMenuBar,
           impl__GetThisClass_CMFCRibbonPanelMenuBar__SAPEAUCRuntimeClass__XZ,
           impl__GetRuntimeClass_CMFCRibbonPanelMenuBar__UEBAPEAUCRuntimeClass__XZ)
#undef MFC_TOOLBARS_GETTERS
#define POPUPMENU_BUTTON_GETTERS(Cls, GetThisSym, GetRtSym) \
    extern "C" CRuntimeClass* MS_ABI GetThisSym() { return &class##Cls; } \
    extern "C" CRuntimeClass* MS_ABI GetRtSym(const void*) { return &class##Cls; }
// Symbol: ?GetThisClass@CMFCRibbonPanelMenu@@SAPEAUCRuntimeClass@@XZ
// Symbol: ?GetRuntimeClass@CMFCRibbonPanelMenu@@UEBAPEAUCRuntimeClass@@XZ
POPUPMENU_BUTTON_GETTERS(CMFCRibbonPanelMenu,
           impl__GetThisClass_CMFCRibbonPanelMenu__SAPEAUCRuntimeClass__XZ,
           impl__GetRuntimeClass_CMFCRibbonPanelMenu__UEBAPEAUCRuntimeClass__XZ)
// Symbol: ?GetThisClass@CMFCRibbonMiniToolBar@@SAPEAUCRuntimeClass@@XZ
// Symbol: ?GetRuntimeClass@CMFCRibbonMiniToolBar@@UEBAPEAUCRuntimeClass@@XZ
POPUPMENU_BUTTON_GETTERS(CMFCRibbonMiniToolBar,
           impl__GetThisClass_CMFCRibbonMiniToolBar__SAPEAUCRuntimeClass__XZ,
           impl__GetRuntimeClass_CMFCRibbonMiniToolBar__UEBAPEAUCRuntimeClass__XZ)
#undef POPUPMENU_BUTTON_GETTERS
#define PROPGRID_GETTERS(Cls, GetThisSym, GetRtSym) \
    extern "C" CRuntimeClass* MS_ABI GetThisSym() { return &class##Cls; } \
    extern "C" CRuntimeClass* MS_ABI GetRtSym(const void*) { return &class##Cls; }
// Symbol: ?GetThisClass@CMFCRibbonCustomizePropertyPage@@SAPEAUCRuntimeClass@@XZ
// Symbol: ?GetRuntimeClass@CMFCRibbonCustomizePropertyPage@@UEBAPEAUCRuntimeClass@@XZ
PROPGRID_GETTERS(CMFCRibbonCustomizePropertyPage,
           impl__GetThisClass_CMFCRibbonCustomizePropertyPage__SAPEAUCRuntimeClass__XZ,
           impl__GetRuntimeClass_CMFCRibbonCustomizePropertyPage__UEBAPEAUCRuntimeClass__XZ)
// Symbol: ?GetThisClass@CMFCRibbonCustomizeDialog@@SAPEAUCRuntimeClass@@XZ
// Symbol: ?GetRuntimeClass@CMFCRibbonCustomizeDialog@@UEBAPEAUCRuntimeClass@@XZ
PROPGRID_GETTERS(CMFCRibbonCustomizeDialog,
           impl__GetThisClass_CMFCRibbonCustomizeDialog__SAPEAUCRuntimeClass__XZ,
           impl__GetRuntimeClass_CMFCRibbonCustomizeDialog__UEBAPEAUCRuntimeClass__XZ)
#undef PROPGRID_GETTERS
#define RIBBON_ELEMENTS_GETTERS(Cls, GetThisSym, GetRtSym) \
    extern "C" CRuntimeClass* MS_ABI GetThisSym() { return &class##Cls; } \
    extern "C" CRuntimeClass* MS_ABI GetRtSym(const void*) { return &class##Cls; }
// Symbol: ?GetThisClass@CMFCRibbonBaseElement@@SAPEAUCRuntimeClass@@XZ
// Symbol: ?GetRuntimeClass@CMFCRibbonBaseElement@@UEBAPEAUCRuntimeClass@@XZ
RIBBON_ELEMENTS_GETTERS(CMFCRibbonBaseElement,
           impl__GetThisClass_CMFCRibbonBaseElement__SAPEAUCRuntimeClass__XZ,
           impl__GetRuntimeClass_CMFCRibbonBaseElement__UEBAPEAUCRuntimeClass__XZ)
// Symbol: ?GetThisClass@CMFCRibbonButton@@SAPEAUCRuntimeClass@@XZ
// Symbol: ?GetRuntimeClass@CMFCRibbonButton@@UEBAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCRibbonButton__SAPEAUCRuntimeClass__XZ() {return &classCMFCRibbonButton;}
extern "C" CRuntimeClass* MS_ABI impl__GetRuntimeClass_CMFCRibbonButton__UEBAPEAUCRuntimeClass__XZ(const void*) {return &classCMFCRibbonButton;}
// Symbol: ?GetThisClass@CMFCRibbonApplicationButton@@SAPEAUCRuntimeClass@@XZ
// Symbol: ?GetRuntimeClass@CMFCRibbonApplicationButton@@UEBAPEAUCRuntimeClass@@XZ
RIBBON_ELEMENTS_GETTERS(CMFCRibbonApplicationButton,
           impl__GetThisClass_CMFCRibbonApplicationButton__SAPEAUCRuntimeClass__XZ,
           impl__GetRuntimeClass_CMFCRibbonApplicationButton__UEBAPEAUCRuntimeClass__XZ)
// Symbol: ?GetThisClass@CMFCRibbonButtonsGroup@@SAPEAUCRuntimeClass@@XZ
// Symbol: ?GetRuntimeClass@CMFCRibbonButtonsGroup@@UEBAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCRibbonButtonsGroup__SAPEAUCRuntimeClass__XZ() {return &classCMFCRibbonButtonsGroup;}
extern "C" CRuntimeClass* MS_ABI impl__GetRuntimeClass_CMFCRibbonButtonsGroup__UEBAPEAUCRuntimeClass__XZ(const void*) {return &classCMFCRibbonButtonsGroup;}
// Symbol: ?GetThisClass@CMFCRibbonCaptionButton@@SAPEAUCRuntimeClass@@XZ
// Symbol: ?GetRuntimeClass@CMFCRibbonCaptionButton@@UEBAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCRibbonCaptionButton__SAPEAUCRuntimeClass__XZ() {return &classCMFCRibbonCaptionButton;}
extern "C" CRuntimeClass* MS_ABI impl__GetRuntimeClass_CMFCRibbonCaptionButton__UEBAPEAUCRuntimeClass__XZ(const void*) {return &classCMFCRibbonCaptionButton;}
// Symbol: ?GetThisClass@CMFCRibbonCheckBox@@SAPEAUCRuntimeClass@@XZ
// Symbol: ?GetRuntimeClass@CMFCRibbonCheckBox@@UEBAPEAUCRuntimeClass@@XZ
RIBBON_ELEMENTS_GETTERS(CMFCRibbonCheckBox,
           impl__GetThisClass_CMFCRibbonCheckBox__SAPEAUCRuntimeClass__XZ,
           impl__GetRuntimeClass_CMFCRibbonCheckBox__UEBAPEAUCRuntimeClass__XZ)
// Symbol: ?GetThisClass@CMFCRibbonGallery@@SAPEAUCRuntimeClass@@XZ
// Symbol: ?GetRuntimeClass@CMFCRibbonGallery@@UEBAPEAUCRuntimeClass@@XZ
RIBBON_ELEMENTS_GETTERS(CMFCRibbonGallery,
           impl__GetThisClass_CMFCRibbonGallery__SAPEAUCRuntimeClass__XZ,
           impl__GetRuntimeClass_CMFCRibbonGallery__UEBAPEAUCRuntimeClass__XZ)
// Symbol: ?GetThisClass@CMFCRibbonColorButton@@SAPEAUCRuntimeClass@@XZ
// Symbol: ?GetRuntimeClass@CMFCRibbonColorButton@@UEBAPEAUCRuntimeClass@@XZ
RIBBON_ELEMENTS_GETTERS(CMFCRibbonColorButton,
           impl__GetThisClass_CMFCRibbonColorButton__SAPEAUCRuntimeClass__XZ,
           impl__GetRuntimeClass_CMFCRibbonColorButton__UEBAPEAUCRuntimeClass__XZ)
// Symbol: ?GetThisClass@CMFCRibbonColorMenuButton@@SAPEAUCRuntimeClass@@XZ
// Symbol: ?GetRuntimeClass@CMFCRibbonColorMenuButton@@UEBAPEAUCRuntimeClass@@XZ
RIBBON_ELEMENTS_GETTERS(CMFCRibbonColorMenuButton,
           impl__GetThisClass_CMFCRibbonColorMenuButton__SAPEAUCRuntimeClass__XZ,
           impl__GetRuntimeClass_CMFCRibbonColorMenuButton__UEBAPEAUCRuntimeClass__XZ)
// Symbol: ?GetThisClass@CMFCRibbonEdit@@SAPEAUCRuntimeClass@@XZ
// Symbol: ?GetRuntimeClass@CMFCRibbonEdit@@UEBAPEAUCRuntimeClass@@XZ
RIBBON_ELEMENTS_GETTERS(CMFCRibbonEdit,
           impl__GetThisClass_CMFCRibbonEdit__SAPEAUCRuntimeClass__XZ,
           impl__GetRuntimeClass_CMFCRibbonEdit__UEBAPEAUCRuntimeClass__XZ)
// Symbol: ?GetThisClass@CMFCRibbonComboBox@@SAPEAUCRuntimeClass@@XZ
// Symbol: ?GetRuntimeClass@CMFCRibbonComboBox@@UEBAPEAUCRuntimeClass@@XZ
RIBBON_ELEMENTS_GETTERS(CMFCRibbonComboBox,
           impl__GetThisClass_CMFCRibbonComboBox__SAPEAUCRuntimeClass__XZ,
           impl__GetRuntimeClass_CMFCRibbonComboBox__UEBAPEAUCRuntimeClass__XZ)
// Symbol: ?GetThisClass@CMFCRibbonContextCaption@@SAPEAUCRuntimeClass@@XZ
// Symbol: ?GetRuntimeClass@CMFCRibbonContextCaption@@UEBAPEAUCRuntimeClass@@XZ
RIBBON_ELEMENTS_GETTERS(CMFCRibbonContextCaption,
           impl__GetThisClass_CMFCRibbonContextCaption__SAPEAUCRuntimeClass__XZ,
           impl__GetRuntimeClass_CMFCRibbonContextCaption__UEBAPEAUCRuntimeClass__XZ)
// Symbol: ?GetThisClass@CMFCRibbonDefaultPanelButton@@SAPEAUCRuntimeClass@@XZ
// Symbol: ?GetRuntimeClass@CMFCRibbonDefaultPanelButton@@UEBAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCRibbonDefaultPanelButton__SAPEAUCRuntimeClass__XZ() {return &classCMFCRibbonDefaultPanelButton;}
extern "C" CRuntimeClass* MS_ABI impl__GetRuntimeClass_CMFCRibbonDefaultPanelButton__UEBAPEAUCRuntimeClass__XZ(const void*) {return &classCMFCRibbonDefaultPanelButton;}
// Symbol: ?GetThisClass@CMFCRibbonFontComboBox@@SAPEAUCRuntimeClass@@XZ
// Symbol: ?GetRuntimeClass@CMFCRibbonFontComboBox@@UEBAPEAUCRuntimeClass@@XZ
RIBBON_ELEMENTS_GETTERS(CMFCRibbonFontComboBox,
           impl__GetThisClass_CMFCRibbonFontComboBox__SAPEAUCRuntimeClass__XZ,
           impl__GetRuntimeClass_CMFCRibbonFontComboBox__UEBAPEAUCRuntimeClass__XZ)
// Symbol: ?GetThisClass@CMFCRibbonGalleryIcon@@SAPEAUCRuntimeClass@@XZ
// Symbol: ?GetRuntimeClass@CMFCRibbonGalleryIcon@@UEBAPEAUCRuntimeClass@@XZ
RIBBON_ELEMENTS_GETTERS(CMFCRibbonGalleryIcon,
           impl__GetThisClass_CMFCRibbonGalleryIcon__SAPEAUCRuntimeClass__XZ,
           impl__GetRuntimeClass_CMFCRibbonGalleryIcon__UEBAPEAUCRuntimeClass__XZ)
// Symbol: ?GetThisClass@CMFCRibbonLabel@@SAPEAUCRuntimeClass@@XZ
// Symbol: ?GetRuntimeClass@CMFCRibbonLabel@@UEBAPEAUCRuntimeClass@@XZ
RIBBON_ELEMENTS_GETTERS(CMFCRibbonLabel,
           impl__GetThisClass_CMFCRibbonLabel__SAPEAUCRuntimeClass__XZ,
           impl__GetRuntimeClass_CMFCRibbonLabel__UEBAPEAUCRuntimeClass__XZ)
// Symbol: ?GetThisClass@CMFCRibbonLaunchButton@@SAPEAUCRuntimeClass@@XZ
// Symbol: ?GetRuntimeClass@CMFCRibbonLaunchButton@@UEBAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCRibbonLaunchButton__SAPEAUCRuntimeClass__XZ() {return &classCMFCRibbonLaunchButton;}
extern "C" CRuntimeClass* MS_ABI impl__GetRuntimeClass_CMFCRibbonLaunchButton__UEBAPEAUCRuntimeClass__XZ(const void*) {return &classCMFCRibbonLaunchButton;}
// Symbol: ?GetThisClass@CMFCRibbonLinkCtrl@@SAPEAUCRuntimeClass@@XZ
// Symbol: ?GetRuntimeClass@CMFCRibbonLinkCtrl@@UEBAPEAUCRuntimeClass@@XZ
RIBBON_ELEMENTS_GETTERS(CMFCRibbonLinkCtrl,
           impl__GetThisClass_CMFCRibbonLinkCtrl__SAPEAUCRuntimeClass__XZ,
           impl__GetRuntimeClass_CMFCRibbonLinkCtrl__UEBAPEAUCRuntimeClass__XZ)
// Symbol: ?GetThisClass@CMFCRibbonMainPanelButton@@SAPEAUCRuntimeClass@@XZ
// Symbol: ?GetRuntimeClass@CMFCRibbonMainPanelButton@@UEBAPEAUCRuntimeClass@@XZ
RIBBON_ELEMENTS_GETTERS(CMFCRibbonMainPanelButton,
           impl__GetThisClass_CMFCRibbonMainPanelButton__SAPEAUCRuntimeClass__XZ,
           impl__GetRuntimeClass_CMFCRibbonMainPanelButton__UEBAPEAUCRuntimeClass__XZ)
// Symbol: ?GetThisClass@CMFCRibbonProgressBar@@SAPEAUCRuntimeClass@@XZ
// Symbol: ?GetRuntimeClass@CMFCRibbonProgressBar@@UEBAPEAUCRuntimeClass@@XZ
RIBBON_ELEMENTS_GETTERS(CMFCRibbonProgressBar,
           impl__GetThisClass_CMFCRibbonProgressBar__SAPEAUCRuntimeClass__XZ,
           impl__GetRuntimeClass_CMFCRibbonProgressBar__UEBAPEAUCRuntimeClass__XZ)
// Symbol: ?GetThisClass@CMFCRibbonQuickAccessCustomizeButton@@SAPEAUCRuntimeClass@@XZ
// Symbol: ?GetRuntimeClass@CMFCRibbonQuickAccessCustomizeButton@@UEBAPEAUCRuntimeClass@@XZ
RIBBON_ELEMENTS_GETTERS(CMFCRibbonQuickAccessCustomizeButton,
           impl__GetThisClass_CMFCRibbonQuickAccessCustomizeButton__SAPEAUCRuntimeClass__XZ,
           impl__GetRuntimeClass_CMFCRibbonQuickAccessCustomizeButton__UEBAPEAUCRuntimeClass__XZ)
// Symbol: ?GetThisClass@CMFCRibbonQuickAccessToolBar@@SAPEAUCRuntimeClass@@XZ
// Symbol: ?GetRuntimeClass@CMFCRibbonQuickAccessToolBar@@UEBAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCRibbonQuickAccessToolBar__SAPEAUCRuntimeClass__XZ() {return &classCMFCRibbonQuickAccessToolBar;}
extern "C" CRuntimeClass* MS_ABI impl__GetRuntimeClass_CMFCRibbonQuickAccessToolBar__UEBAPEAUCRuntimeClass__XZ(const void*) {return &classCMFCRibbonQuickAccessToolBar;}
// Symbol: ?GetThisClass@CMFCRibbonRecentFilesList@@SAPEAUCRuntimeClass@@XZ
// Symbol: ?GetRuntimeClass@CMFCRibbonRecentFilesList@@UEBAPEAUCRuntimeClass@@XZ
RIBBON_ELEMENTS_GETTERS(CMFCRibbonRecentFilesList,
           impl__GetThisClass_CMFCRibbonRecentFilesList__SAPEAUCRuntimeClass__XZ,
           impl__GetRuntimeClass_CMFCRibbonRecentFilesList__UEBAPEAUCRuntimeClass__XZ)
// Symbol: ?GetThisClass@CMFCRibbonSeparator@@SAPEAUCRuntimeClass@@XZ
// Symbol: ?GetRuntimeClass@CMFCRibbonSeparator@@UEBAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCRibbonSeparator__SAPEAUCRuntimeClass__XZ() {return &classCMFCRibbonSeparator;}
extern "C" CRuntimeClass* MS_ABI impl__GetRuntimeClass_CMFCRibbonSeparator__UEBAPEAUCRuntimeClass__XZ(const void*) {return &classCMFCRibbonSeparator;}
// Symbol: ?GetThisClass@CMFCRibbonSlider@@SAPEAUCRuntimeClass@@XZ
// Symbol: ?GetRuntimeClass@CMFCRibbonSlider@@UEBAPEAUCRuntimeClass@@XZ
RIBBON_ELEMENTS_GETTERS(CMFCRibbonSlider,
           impl__GetThisClass_CMFCRibbonSlider__SAPEAUCRuntimeClass__XZ,
           impl__GetRuntimeClass_CMFCRibbonSlider__UEBAPEAUCRuntimeClass__XZ)
// Symbol: ?GetThisClass@CMFCRibbonStatusBarCustomizeButton@@SAPEAUCRuntimeClass@@XZ
// Symbol: ?GetRuntimeClass@CMFCRibbonStatusBarCustomizeButton@@UEBAPEAUCRuntimeClass@@XZ
RIBBON_ELEMENTS_GETTERS(CMFCRibbonStatusBarCustomizeButton,
           impl__GetThisClass_CMFCRibbonStatusBarCustomizeButton__SAPEAUCRuntimeClass__XZ,
           impl__GetRuntimeClass_CMFCRibbonStatusBarCustomizeButton__UEBAPEAUCRuntimeClass__XZ)
// Symbol: ?GetThisClass@CMFCRibbonStatusBarPane@@SAPEAUCRuntimeClass@@XZ
// Symbol: ?GetRuntimeClass@CMFCRibbonStatusBarPane@@UEBAPEAUCRuntimeClass@@XZ
RIBBON_ELEMENTS_GETTERS(CMFCRibbonStatusBarPane,
           impl__GetThisClass_CMFCRibbonStatusBarPane__SAPEAUCRuntimeClass__XZ,
           impl__GetRuntimeClass_CMFCRibbonStatusBarPane__UEBAPEAUCRuntimeClass__XZ)
// Symbol: ?GetThisClass@CMFCRibbonTab@@SAPEAUCRuntimeClass@@XZ
// Symbol: ?GetRuntimeClass@CMFCRibbonTab@@UEBAPEAUCRuntimeClass@@XZ
RIBBON_ELEMENTS_GETTERS(CMFCRibbonTab,
           impl__GetThisClass_CMFCRibbonTab__SAPEAUCRuntimeClass__XZ,
           impl__GetRuntimeClass_CMFCRibbonTab__UEBAPEAUCRuntimeClass__XZ)
// Symbol: ?GetThisClass@CMFCRibbonTabsGroup@@SAPEAUCRuntimeClass@@XZ
// Symbol: ?GetRuntimeClass@CMFCRibbonTabsGroup@@UEBAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCRibbonTabsGroup__SAPEAUCRuntimeClass__XZ() {return &classCMFCRibbonTabsGroup;}
extern "C" CRuntimeClass* MS_ABI impl__GetRuntimeClass_CMFCRibbonTabsGroup__UEBAPEAUCRuntimeClass__XZ(const void*) {return &classCMFCRibbonTabsGroup;}
// Symbol: ?GetThisClass@CMFCRibbonUndoButton@@SAPEAUCRuntimeClass@@XZ
// Symbol: ?GetRuntimeClass@CMFCRibbonUndoButton@@UEBAPEAUCRuntimeClass@@XZ
RIBBON_ELEMENTS_GETTERS(CMFCRibbonUndoButton,
           impl__GetThisClass_CMFCRibbonUndoButton__SAPEAUCRuntimeClass__XZ,
           impl__GetRuntimeClass_CMFCRibbonUndoButton__UEBAPEAUCRuntimeClass__XZ)
// Symbol: ?GetThisClass@CRibbonUndoLabel@@SAPEAUCRuntimeClass@@XZ
// Symbol: ?GetRuntimeClass@CRibbonUndoLabel@@UEBAPEAUCRuntimeClass@@XZ
RIBBON_ELEMENTS_GETTERS(CRibbonUndoLabel,
           impl__GetThisClass_CRibbonUndoLabel__SAPEAUCRuntimeClass__XZ,
           impl__GetRuntimeClass_CRibbonUndoLabel__UEBAPEAUCRuntimeClass__XZ)
#undef RIBBON_ELEMENTS_GETTERS
#undef RIBBON_ELEMENTS_GETTERS
#define RIBBON_PANELS_GETTERS(Cls, GetThisSym, GetRtSym) \
    extern "C" CRuntimeClass* MS_ABI GetThisSym() { return &class##Cls; } \
    extern "C" CRuntimeClass* MS_ABI GetRtSym(const void*) { return &class##Cls; }
// Symbol: ?GetThisClass@CMFCRibbonCustomizeCategory@@SAPEAUCRuntimeClass@@XZ
// Symbol: ?GetRuntimeClass@CMFCRibbonCustomizeCategory@@UEBAPEAUCRuntimeClass@@XZ
RIBBON_PANELS_GETTERS(CMFCRibbonCustomizeCategory,
           impl__GetThisClass_CMFCRibbonCustomizeCategory__SAPEAUCRuntimeClass__XZ,
           impl__GetRuntimeClass_CMFCRibbonCustomizeCategory__UEBAPEAUCRuntimeClass__XZ)
// Symbol: ?GetThisClass@CMFCRibbonMainPanel@@SAPEAUCRuntimeClass@@XZ
// Symbol: ?GetRuntimeClass@CMFCRibbonMainPanel@@UEBAPEAUCRuntimeClass@@XZ
RIBBON_PANELS_GETTERS(CMFCRibbonMainPanel,
           impl__GetThisClass_CMFCRibbonMainPanel__SAPEAUCRuntimeClass__XZ,
           impl__GetRuntimeClass_CMFCRibbonMainPanel__UEBAPEAUCRuntimeClass__XZ)
// Symbol: ?GetThisClass@CMFCRibbonRichEditCtrl@@SAPEAUCRuntimeClass@@XZ
// Symbol: ?GetRuntimeClass@CMFCRibbonRichEditCtrl@@UEBAPEAUCRuntimeClass@@XZ
RIBBON_PANELS_GETTERS(CMFCRibbonRichEditCtrl,
           impl__GetThisClass_CMFCRibbonRichEditCtrl__SAPEAUCRuntimeClass__XZ,
           impl__GetRuntimeClass_CMFCRibbonRichEditCtrl__UEBAPEAUCRuntimeClass__XZ)
// Symbol: ?GetThisClass@CMFCRibbonStatusBar@@SAPEAUCRuntimeClass@@XZ
// Symbol: ?GetRuntimeClass@CMFCRibbonStatusBar@@UEBAPEAUCRuntimeClass@@XZ
RIBBON_PANELS_GETTERS(CMFCRibbonStatusBar,
           impl__GetThisClass_CMFCRibbonStatusBar__SAPEAUCRuntimeClass__XZ,
           impl__GetRuntimeClass_CMFCRibbonStatusBar__UEBAPEAUCRuntimeClass__XZ)
#undef RIBBON_PANELS_GETTERS
#undef RIBBON_PANELS_GETTERS
#define TOOLBAR_BUTTONS_GETTERS(Cls, GetThisSym, GetRtSym) \
    extern "C" CRuntimeClass* MS_ABI GetThisSym() { return &class##Cls; } \
    extern "C" CRuntimeClass* MS_ABI GetRtSym(const void*) { return &class##Cls; }
// Symbol: ?GetThisClass@CMFCRibbonGalleryMenuButton@@SAPEAUCRuntimeClass@@XZ
// Symbol: ?GetRuntimeClass@CMFCRibbonGalleryMenuButton@@UEBAPEAUCRuntimeClass@@XZ
TOOLBAR_BUTTONS_GETTERS(CMFCRibbonGalleryMenuButton,
           impl__GetThisClass_CMFCRibbonGalleryMenuButton__SAPEAUCRuntimeClass__XZ,
           impl__GetRuntimeClass_CMFCRibbonGalleryMenuButton__UEBAPEAUCRuntimeClass__XZ)
#undef TOOLBAR_BUTTONS_GETTERS
