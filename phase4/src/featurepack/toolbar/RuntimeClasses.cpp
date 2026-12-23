// RuntimeClasses — OpenMFC implementation.
// Sources: global_mfc_toolbars_rtti.cpp, global_toolbar_buttons_rtti.cpp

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
extern "C" CObject* MS_ABI impl__CreateObject_CMFCDropDownToolBar__SAPEAVCObject__XZ();
static CRuntimeClass* AFXAPI _openmfc_gb_CMFCDropDownToolBar() { return CMFCToolBar::GetThisClass(); }
CRuntimeClass classCMFCDropDownToolBar = {"CMFCDropDownToolBar", 4944, 0x00000001,
    &impl__CreateObject_CMFCDropDownToolBar__SAPEAVCObject__XZ, &_openmfc_gb_CMFCDropDownToolBar, nullptr, nullptr};
MFC_TOOLBARS_DESC(CMFCPrintPreviewToolBar, 4944, 0xFFFF, CMFCToolBar::GetThisClass());
#undef MFC_TOOLBARS_DESC

#define MFC_TOOLBARS_GETTERS(Cls, GetThisSym, GetRtSym) \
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
#define TOOLBAR_BUTTONS_DESC_CREATE(Cls, Size, Schema, BaseDesc) \
extern "C" CObject* MS_ABI impl__CreateObject_##Cls##__SAPEAVCObject__XZ(); \
    static CRuntimeClass* AFXAPI _openmfc_gb_##Cls() { return (BaseDesc); } \
    CRuntimeClass class##Cls = { #Cls, (Size), (Schema), &impl__CreateObject_##Cls##__SAPEAVCObject__XZ, &_openmfc_gb_##Cls, nullptr, nullptr }
TOOLBAR_BUTTONS_DESC(CMFCToolBarButton, 136, 0x80000001, &CObject::classCObject);
TOOLBAR_BUTTONS_DESC(CMFCToolBarComboBoxButton, 336, 0x00000001, CMFCToolBarButton::GetThisClass());
TOOLBAR_BUTTONS_DESC(CHelpComboBoxButton, 344, 0x80000001, &classCMFCToolBarComboBoxButton);
TOOLBAR_BUTTONS_DESC(CMFCToolBarMenuButton, 296, 0x80000001, CMFCToolBarButton::GetThisClass());
extern "C" CObject* AFXAPI impl__CreateObject_CMFCColorMenuButton__SAPEAVCObject__XZ();
static CRuntimeClass* AFXAPI _openmfc_gb_CMFCColorMenuButton() { return CMFCToolBarMenuButton::GetThisClass(); }
CRuntimeClass classCMFCColorMenuButton = { "CMFCColorMenuButton", 416, 0x80000001,
    &impl__CreateObject_CMFCColorMenuButton__SAPEAVCObject__XZ, &_openmfc_gb_CMFCColorMenuButton, nullptr, nullptr };
extern "C" CObject* AFXAPI impl__CreateObject_CMFCCustomizeButton__SAPEAVCObject__XZ();
CRuntimeClass classCMFCCustomizeButton = {
    "CMFCCustomizeButton", 408, 0x80000001, &impl__CreateObject_CMFCCustomizeButton__SAPEAVCObject__XZ,
    &CMFCToolBarMenuButton::GetThisClass, nullptr, nullptr
};
TOOLBAR_BUTTONS_DESC(CMFCCustomizeMenuButton, 328, 0xFFFF, CMFCToolBarMenuButton::GetThisClass());
extern "C" CObject* MS_ABI impl__CreateObject_CMFCDropDownToolbarButton__SAPEAVCObject__XZ();
static CRuntimeClass* AFXAPI _openmfc_gb_CMFCDropDownToolbarButton() { return CMFCToolBarButton::GetThisClass(); }
CRuntimeClass classCMFCDropDownToolbarButton = {"CMFCDropDownToolbarButton", 176, 0x80000001,
    &impl__CreateObject_CMFCDropDownToolbarButton__SAPEAVCObject__XZ, &_openmfc_gb_CMFCDropDownToolbarButton, nullptr, nullptr};
TOOLBAR_BUTTONS_DESC(CMFCOutlookBarPaneButton, 160, 0x00000001, CMFCToolBarButton::GetThisClass());
extern "C" CObject* MS_ABI impl__CreateObject_CMFCRibbonGalleryMenuButton__SAPEAVCObject__XZ();
CRuntimeClass classCMFCRibbonGalleryMenuButton = {
    "CMFCRibbonGalleryMenuButton", 1568, 0xFFFF,
    &impl__CreateObject_CMFCRibbonGalleryMenuButton__SAPEAVCObject__XZ,
    &CMFCToolBarMenuButton::GetThisClass, nullptr, nullptr
};
extern "C" CObject* MS_ABI impl__CreateObject_CMFCShowAllButton__SAPEAVCObject__XZ();
CRuntimeClass classCMFCShowAllButton = { "CMFCShowAllButton", 296, 0xFFFF,
    &impl__CreateObject_CMFCShowAllButton__SAPEAVCObject__XZ, &CMFCToolBarMenuButton::GetThisClass, nullptr, nullptr };
extern "C" CObject* AFXAPI impl__CreateObject_CMFCToolBarColorButton__SAPEAVCObject__XZ();
static CRuntimeClass* AFXAPI _openmfc_gb_CMFCToolBarColorButton() { return CMFCToolBarButton::GetThisClass(); }
CRuntimeClass classCMFCToolBarColorButton = { "CMFCToolBarColorButton", 176, 0x00000001,
    &impl__CreateObject_CMFCToolBarColorButton__SAPEAVCObject__XZ, &_openmfc_gb_CMFCToolBarColorButton, nullptr, nullptr };
TOOLBAR_BUTTONS_DESC(CMFCToolBarEditBoxButton, 176, 0x00000001, CMFCToolBarButton::GetThisClass());
TOOLBAR_BUTTONS_DESC_CREATE(CMFCToolBarSpinEditBoxButton, 440, 0x00000001, &classCMFCToolBarEditBoxButton);
TOOLBAR_BUTTONS_DESC(CTasksPaneHistoryButton, 360, 0x00000001, CMFCToolBarMenuButton::GetThisClass());
TOOLBAR_BUTTONS_DESC(CTasksPaneMenuButton, 304, 0x00000001, CMFCToolBarMenuButton::GetThisClass());
TOOLBAR_BUTTONS_DESC(CTasksPaneNavigateButton, 136, 0x00000001, CMFCToolBarButton::GetThisClass());
#undef TOOLBAR_BUTTONS_DESC

#define TOOLBAR_BUTTONS_GETTERS(Cls, GetThisSym, GetRtSym) \
    extern "C" CRuntimeClass* MS_ABI GetThisSym() { return &class##Cls; } \
    extern "C" CRuntimeClass* MS_ABI GetRtSym(const void*) { return &class##Cls; }

#define MFC_TOOLBARS_GETTERS(Cls, GetThisSym, GetRtSym) \
    extern "C" CRuntimeClass* MS_ABI GetThisSym() { return &class##Cls; } \
    extern "C" CRuntimeClass* MS_ABI GetRtSym(const void*) { return &class##Cls; }
// Symbol: ?GetThisClass@CMFCBaseToolBar@@SAPEAUCRuntimeClass@@XZ
// Symbol: ?GetRuntimeClass@CMFCBaseToolBar@@UEBAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCBaseToolBar__SAPEAUCRuntimeClass__XZ() {
    return CMFCBaseToolBar::GetThisClass();
}
extern "C" CRuntimeClass* MS_ABI impl__GetRuntimeClass_CMFCBaseToolBar__UEBAPEAUCRuntimeClass__XZ(const void*) {
    return CMFCBaseToolBar::GetThisClass();
}
// Symbol: ?GetThisClass@CMFCToolBar@@SAPEAUCRuntimeClass@@XZ
// Symbol: ?GetRuntimeClass@CMFCToolBar@@UEBAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCToolBar__SAPEAUCRuntimeClass__XZ() {
    return CMFCToolBar::GetThisClass();
}
extern "C" CRuntimeClass* MS_ABI impl__GetRuntimeClass_CMFCToolBar__UEBAPEAUCRuntimeClass__XZ(const void*) {
    return CMFCToolBar::GetThisClass();
}
// Symbol: ?GetThisClass@CMFCDropDownToolBar@@SAPEAUCRuntimeClass@@XZ
// Symbol: ?GetRuntimeClass@CMFCDropDownToolBar@@UEBAPEAUCRuntimeClass@@XZ
MFC_TOOLBARS_GETTERS(CMFCDropDownToolBar,
           impl__GetThisClass_CMFCDropDownToolBar__SAPEAUCRuntimeClass__XZ,
           impl__GetRuntimeClass_CMFCDropDownToolBar__UEBAPEAUCRuntimeClass__XZ)
// Symbol: ?GetThisClass@CMFCPrintPreviewToolBar@@SAPEAUCRuntimeClass@@XZ
// Symbol: ?GetRuntimeClass@CMFCPrintPreviewToolBar@@UEBAPEAUCRuntimeClass@@XZ
MFC_TOOLBARS_GETTERS(CMFCPrintPreviewToolBar,
           impl__GetThisClass_CMFCPrintPreviewToolBar__SAPEAUCRuntimeClass__XZ,
           impl__GetRuntimeClass_CMFCPrintPreviewToolBar__UEBAPEAUCRuntimeClass__XZ)
#undef MFC_TOOLBARS_GETTERS
#define TOOLBAR_BUTTONS_GETTERS(Cls, GetThisSym, GetRtSym) \
    extern "C" CRuntimeClass* MS_ABI GetThisSym() { return &class##Cls; } \
    extern "C" CRuntimeClass* MS_ABI GetRtSym(const void*) { return &class##Cls; }
// Symbol: ?GetThisClass@CMFCToolBarButton@@SAPEAUCRuntimeClass@@XZ
// Symbol: ?GetRuntimeClass@CMFCToolBarButton@@UEBAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCToolBarButton__SAPEAUCRuntimeClass__XZ() {
    return CMFCToolBarButton::GetThisClass();
}
extern "C" CRuntimeClass* MS_ABI impl__GetRuntimeClass_CMFCToolBarButton__UEBAPEAUCRuntimeClass__XZ(const void*) {
    return CMFCToolBarButton::GetThisClass();
}
// Symbol: ?GetThisClass@CMFCToolBarComboBoxButton@@SAPEAUCRuntimeClass@@XZ
// Symbol: ?GetRuntimeClass@CMFCToolBarComboBoxButton@@UEBAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCToolBarComboBoxButton__SAPEAUCRuntimeClass__XZ() {
    return CMFCToolBarComboBoxButton::GetThisClass();
}
extern "C" CRuntimeClass* MS_ABI impl__GetRuntimeClass_CMFCToolBarComboBoxButton__UEBAPEAUCRuntimeClass__XZ(const void*) {
    return CMFCToolBarComboBoxButton::GetThisClass();
}
// Symbol: ?GetThisClass@CHelpComboBoxButton@@SAPEAUCRuntimeClass@@XZ
// Symbol: ?GetRuntimeClass@CHelpComboBoxButton@@UEBAPEAUCRuntimeClass@@XZ
TOOLBAR_BUTTONS_GETTERS(CHelpComboBoxButton,
           impl__GetThisClass_CHelpComboBoxButton__SAPEAUCRuntimeClass__XZ,
           impl__GetRuntimeClass_CHelpComboBoxButton__UEBAPEAUCRuntimeClass__XZ)
// Symbol: ?GetThisClass@CMFCToolBarMenuButton@@SAPEAUCRuntimeClass@@XZ
// Symbol: ?GetRuntimeClass@CMFCToolBarMenuButton@@UEBAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCToolBarMenuButton__SAPEAUCRuntimeClass__XZ() {
    return CMFCToolBarMenuButton::GetThisClass();
}
extern "C" CRuntimeClass* MS_ABI impl__GetRuntimeClass_CMFCToolBarMenuButton__UEBAPEAUCRuntimeClass__XZ(const void*) {
    return CMFCToolBarMenuButton::GetThisClass();
}
// Symbol: ?GetThisClass@CMFCDropDownToolbarButton@@SAPEAUCRuntimeClass@@XZ
// Symbol: ?GetRuntimeClass@CMFCDropDownToolbarButton@@UEBAPEAUCRuntimeClass@@XZ
TOOLBAR_BUTTONS_GETTERS(CMFCDropDownToolbarButton,
           impl__GetThisClass_CMFCDropDownToolbarButton__SAPEAUCRuntimeClass__XZ,
           impl__GetRuntimeClass_CMFCDropDownToolbarButton__UEBAPEAUCRuntimeClass__XZ)
// Symbol: ?GetThisClass@CMFCToolBarColorButton@@SAPEAUCRuntimeClass@@XZ
// Symbol: ?GetRuntimeClass@CMFCToolBarColorButton@@UEBAPEAUCRuntimeClass@@XZ
TOOLBAR_BUTTONS_GETTERS(CMFCToolBarColorButton,
           impl__GetThisClass_CMFCToolBarColorButton__SAPEAUCRuntimeClass__XZ,
           impl__GetRuntimeClass_CMFCToolBarColorButton__UEBAPEAUCRuntimeClass__XZ)
// Symbol: ?GetThisClass@CMFCToolBarDateTimeCtrl@@SAPEAUCRuntimeClass@@XZ
// Symbol: ?GetRuntimeClass@CMFCToolBarDateTimeCtrl@@UEBAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCToolBarDateTimeCtrl__SAPEAUCRuntimeClass__XZ() {
    return CMFCToolBarDateTimeCtrl::GetThisClass();
}
extern "C" CRuntimeClass* MS_ABI impl__GetRuntimeClass_CMFCToolBarDateTimeCtrl__UEBAPEAUCRuntimeClass__XZ(const void*) {
    return CMFCToolBarDateTimeCtrl::GetThisClass();
}
// Symbol: ?GetThisClass@CMFCToolBarEditBoxButton@@SAPEAUCRuntimeClass@@XZ
// Symbol: ?GetRuntimeClass@CMFCToolBarEditBoxButton@@UEBAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCToolBarEditBoxButton__SAPEAUCRuntimeClass__XZ() {
    return CMFCToolBarEditBoxButton::GetThisClass();
}
extern "C" CRuntimeClass* MS_ABI impl__GetRuntimeClass_CMFCToolBarEditBoxButton__UEBAPEAUCRuntimeClass__XZ(const void*) {
    return CMFCToolBarEditBoxButton::GetThisClass();
}
// Symbol: ?GetThisClass@CMFCToolBarFontComboBox@@SAPEAUCRuntimeClass@@XZ
// Symbol: ?GetRuntimeClass@CMFCToolBarFontComboBox@@UEBAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCToolBarFontComboBox__SAPEAUCRuntimeClass__XZ() {
    return CMFCToolBarFontComboBox::GetThisClass();
}
extern "C" CRuntimeClass* MS_ABI impl__GetRuntimeClass_CMFCToolBarFontComboBox__UEBAPEAUCRuntimeClass__XZ(const void*) {
    return CMFCToolBarFontComboBox::GetThisClass();
}
// Symbol: ?GetThisClass@CMFCToolBarFontSizeComboBox@@SAPEAUCRuntimeClass@@XZ
// Symbol: ?GetRuntimeClass@CMFCToolBarFontSizeComboBox@@UEBAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCToolBarFontSizeComboBox__SAPEAUCRuntimeClass__XZ() {
    return CMFCToolBarFontSizeComboBox::GetThisClass();
}
extern "C" CRuntimeClass* MS_ABI impl__GetRuntimeClass_CMFCToolBarFontSizeComboBox__UEBAPEAUCRuntimeClass__XZ(const void*) {
    return CMFCToolBarFontSizeComboBox::GetThisClass();
}
// Symbol: ?GetThisClass@CMFCToolBarMenuButtonsButton@@SAPEAUCRuntimeClass@@XZ
// Symbol: ?GetRuntimeClass@CMFCToolBarMenuButtonsButton@@UEBAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCToolBarMenuButtonsButton__SAPEAUCRuntimeClass__XZ() {
    return CMFCToolBarMenuButtonsButton::GetThisClass();
}
extern "C" CRuntimeClass* MS_ABI impl__GetRuntimeClass_CMFCToolBarMenuButtonsButton__UEBAPEAUCRuntimeClass__XZ(const void*) {
    return CMFCToolBarMenuButtonsButton::GetThisClass();
}
// Symbol: ?GetThisClass@CMFCToolBarSpinEditBoxButton@@SAPEAUCRuntimeClass@@XZ
// Symbol: ?GetRuntimeClass@CMFCToolBarSpinEditBoxButton@@UEBAPEAUCRuntimeClass@@XZ
TOOLBAR_BUTTONS_GETTERS(CMFCToolBarSpinEditBoxButton,
           impl__GetThisClass_CMFCToolBarSpinEditBoxButton__SAPEAUCRuntimeClass__XZ,
           impl__GetRuntimeClass_CMFCToolBarSpinEditBoxButton__UEBAPEAUCRuntimeClass__XZ)
// Symbol: ?GetThisClass@CMFCToolBarSystemMenuButton@@SAPEAUCRuntimeClass@@XZ
// Symbol: ?GetRuntimeClass@CMFCToolBarSystemMenuButton@@UEBAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCToolBarSystemMenuButton__SAPEAUCRuntimeClass__XZ() {
    return CMFCToolBarSystemMenuButton::GetThisClass();
}
extern "C" CRuntimeClass* MS_ABI impl__GetRuntimeClass_CMFCToolBarSystemMenuButton__UEBAPEAUCRuntimeClass__XZ(const void*) {
    return CMFCToolBarSystemMenuButton::GetThisClass();
}
#undef TOOLBAR_BUTTONS_GETTERS
