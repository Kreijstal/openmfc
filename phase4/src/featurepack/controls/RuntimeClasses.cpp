// RuntimeClasses — OpenMFC implementation.
// Sources: global_deferred_rtti.cpp, global_mfc_dialogs_ctrls_rtti.cpp, global_mfc_misc_ctrls_rtti.cpp, global_mfc_toolbars_rtti.cpp, global_popupmenu_button_rtti.cpp, global_ribbon_elements_rtti.cpp, global_tabctrl_renderer_list_rtti.cpp, global_toolbar_buttons_rtti.cpp, global_toolbar_vslistbox_rtti.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/DeferredRttiSupport.h"

// OpenMFC: RTTI getters (GetThisClass / GetRuntimeClass) for 9 classes.
// File-internal CRuntimeClass descriptors; real m_nObjectSize / m_wSchema harvested
// from mfc140u.dll (tools/harvest). GetRuntimeClass returns the static descriptor
// directly (no self-dispatch). // Symbol: markers auto-exclude the weak stubs.
// Named global_*_rtti.cpp so build_phase4.sh's shard glob compiles it.

#include "openmfc/afx.h"
#include "openmfc/afxmfc.h"
#include "openmfc/afxwin.h"

#ifdef __GNUC__
  #define MS_ABI __attribute__((ms_abi))
#else
  #define MS_ABI
#endif

// m_lpszClassName, m_nObjectSize, m_wSchema, m_pfnCreateObject,
// m_pfnGetBaseClass, m_pNextClass, m_pClassInit.
#define MFC_DIALOGS_CTRLS_DESC(Cls, Size, Schema, BaseDesc) \
    static CRuntimeClass* AFXAPI _openmfc_gb_##Cls() { return (BaseDesc); } \
    CRuntimeClass class##Cls = { #Cls, (Size), (Schema), nullptr, &_openmfc_gb_##Cls, nullptr, nullptr }
extern "C" CObject* MS_ABI impl__CreateObject_CMFCCaptionBar__SAPEAVCObject__XZ();
CRuntimeClass classCMFCCaptionBar = {"CMFCCaptionBar", 1720, 0xFFFF,
    &impl__CreateObject_CMFCCaptionBar__SAPEAVCObject__XZ, &CPane::GetThisClass, nullptr, nullptr};
MFC_DIALOGS_CTRLS_DESC(CMFCColorPropertySheet, 408, 0xFFFF, &CPropertySheet::classCPropertySheet);
extern "C" CObject* MS_ABI impl__CreateObject_CMFCCustomColorsPropertyPage__SAPEAVCObject__XZ();
CRuntimeClass classCMFCCustomColorsPropertyPage = {"CMFCCustomColorsPropertyPage", 1072, 0xFFFF,
    &impl__CreateObject_CMFCCustomColorsPropertyPage__SAPEAVCObject__XZ, &CPropertyPage::GetThisClass, nullptr, nullptr};
extern "C" CObject* MS_ABI impl__CreateObject_CMFCDesktopAlertDialog__SAPEAVCObject__XZ();
CRuntimeClass classCMFCDesktopAlertDialog = {"CMFCDesktopAlertDialog", 3776, 0xFFFF,
    &impl__CreateObject_CMFCDesktopAlertDialog__SAPEAVCObject__XZ, &CDialogEx::GetThisClass, nullptr, nullptr};
MFC_DIALOGS_CTRLS_DESC(CMFCDesktopAlertWnd, 6160, 0xFFFF, &CWnd::classCWnd);
extern "C" CObject* MS_ABI impl__CreateObject_CMFCDropDownFrame__SAPEAVCObject__XZ();
static CRuntimeClass* AFXAPI _openmfc_gb_CMFCDropDownFrame() { return &CMiniFrameWnd::classCMiniFrameWnd; }
CRuntimeClass classCMFCDropDownFrame = {"CMFCDropDownFrame", 5488, 0x80000001,
    &impl__CreateObject_CMFCDropDownFrame__SAPEAVCObject__XZ, &_openmfc_gb_CMFCDropDownFrame, nullptr, nullptr};
MFC_DIALOGS_CTRLS_DESC(CMFCEditBrowseCtrl, 336, 0xFFFF, &CEdit::classCEdit);
MFC_DIALOGS_CTRLS_DESC(CMFCMaskedEdit, 296, 0xFFFF, &CEdit::classCEdit);
#undef MFC_DIALOGS_CTRLS_DESC

#define MFC_DIALOGS_CTRLS_GETTERS(Cls, GetThisSym, GetRtSym) \
    extern "C" CRuntimeClass* MS_ABI GetThisSym() { return &class##Cls; } \
    extern "C" CRuntimeClass* MS_ABI GetRtSym(const void*) { return &class##Cls; }

// OpenMFC: RTTI getters (GetThisClass / GetRuntimeClass) for 7 classes.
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
#define MFC_MISC_CTRLS_DESC(Cls, Size, Schema, BaseDesc) \
    static CRuntimeClass* AFXAPI _openmfc_gb_##Cls() { return (BaseDesc); } \
    CRuntimeClass class##Cls = { #Cls, (Size), (Schema), nullptr, &_openmfc_gb_##Cls, nullptr, nullptr }
MFC_MISC_CTRLS_DESC(CMFCPreviewCtrlImpl, 264, 0xFFFF, &CWnd::classCWnd);
MFC_MISC_CTRLS_DESC(CMFCReBar, 1040, 0xFFFF, &CPane::classCPane);
MFC_MISC_CTRLS_DESC(CMFCShellTreeCtrl, 256, 0xFFFF, &CTreeCtrl::classCTreeCtrl);
extern "C" CObject* MS_ABI impl__CreateObject_CMFCStandardColorsPropertyPage__SAPEAVCObject__XZ();
CRuntimeClass classCMFCStandardColorsPropertyPage = {"CMFCStandardColorsPropertyPage", 1048, 0xFFFF,
    &impl__CreateObject_CMFCStandardColorsPropertyPage__SAPEAVCObject__XZ, &CPropertyPage::GetThisClass, nullptr, nullptr};
static CRuntimeClass& classCMFCStatusBar = CMFCStatusBar::classCMFCStatusBar;
#undef MFC_MISC_CTRLS_DESC

#define MFC_MISC_CTRLS_GETTERS(Cls, GetThisSym, GetRtSym) \
    extern "C" CRuntimeClass* MS_ABI GetThisSym() { return &class##Cls; } \
    extern "C" CRuntimeClass* MS_ABI GetRtSym(const void*) { return &class##Cls; }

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
extern "C" CObject* AFXAPI impl__CreateObject_CMFCColorBar__SAPEAVCObject__XZ();
static CRuntimeClass* AFXAPI _openmfc_gb_CMFCColorBar() { return CMFCPopupMenuBar::GetThisClass(); }
CRuntimeClass classCMFCColorBar = { "CMFCColorBar", 5384, 0x00000001,
    &impl__CreateObject_CMFCColorBar__SAPEAVCObject__XZ, &_openmfc_gb_CMFCColorBar, nullptr, nullptr };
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
POPUPMENU_BUTTON_DESC(CMFCColorPopupMenu, 11992, 0xFFFF, CMFCPopupMenu::GetThisClass());
POPUPMENU_BUTTON_DESC(CMFCDropDownListBox, 6640, 0xFFFF, CMFCPopupMenu::GetThisClass());
POPUPMENU_BUTTON_DESC(CMFCColorButton, 3016, 0xFFFF, &CMFCButton::classCMFCButton);
POPUPMENU_BUTTON_DESC(CMFCLinkCtrl, 2880, 0xFFFF, &CMFCButton::classCMFCButton);
#undef POPUPMENU_BUTTON_DESC

#define POPUPMENU_BUTTON_GETTERS(Cls, GetThisSym, GetRtSym) \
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
RIBBON_ELEMENTS_DESC(CMFCBaseAccessibleObject, 160, 0xFFFF, &CCmdTarget::classCCmdTarget);
#undef RIBBON_ELEMENTS_DESC

#define RIBBON_ELEMENTS_GETTERS(Cls, GetThisSym, GetRtSym) \
    extern "C" CRuntimeClass* MS_ABI GetThisSym() { return &class##Cls; } \
    extern "C" CRuntimeClass* MS_ABI GetRtSym(const void*) { return &class##Cls; }

// OpenMFC: RTTI getters (GetThisClass / GetRuntimeClass) for 9 classes.
// File-internal CRuntimeClass descriptors; real m_nObjectSize / m_wSchema harvested
// from mfc140u.dll (tools/harvest). GetRuntimeClass returns the static descriptor
// directly (no self-dispatch). // Symbol: markers auto-exclude the weak stubs.
// Named global_*_rtti.cpp so build_phase4.sh's shard glob compiles it.

#include "openmfc/afx.h"
#include "openmfc/afxmfc.h"
#include "openmfc/afxwin.h"

#ifdef __GNUC__
  #define MS_ABI __attribute__((ms_abi))
#else
  #define MS_ABI
#endif

// m_lpszClassName, m_nObjectSize, m_wSchema, m_pfnCreateObject,
// m_pfnGetBaseClass, m_pNextClass, m_pClassInit.
#define TABCTRL_RENDERER_LIST_DESC(Cls, Size, Schema, BaseDesc) \
    static CRuntimeClass* AFXAPI _openmfc_gb_##Cls() { return (BaseDesc); } \
    CRuntimeClass class##Cls = { #Cls, (Size), (Schema), nullptr, &_openmfc_gb_##Cls, nullptr, nullptr }
TABCTRL_RENDERER_LIST_DESC(CMFCListCtrl, 576, 0xFFFF, &CListCtrl::classCListCtrl);
TABCTRL_RENDERER_LIST_DESC(CMFCShellListCtrl, 632, 0xFFFF, &classCMFCListCtrl);
#undef TABCTRL_RENDERER_LIST_DESC

#define TABCTRL_RENDERER_LIST_GETTERS(Cls, GetThisSym, GetRtSym) \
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
extern CRuntimeClass classCMFCShowAllButton;

#define TOOLBAR_BUTTONS_GETTERS(Cls, GetThisSym, GetRtSym) \
    extern "C" CRuntimeClass* MS_ABI GetThisSym() { return &class##Cls; } \
    extern "C" CRuntimeClass* MS_ABI GetRtSym(const void*) { return &class##Cls; }

#define OPENMFC_APPCORE_IMPL
#include "openmfc/afxmfc.h"
#include "openmfc/afxole.h"

#include <cstring>

#ifdef __GNUC__
  #define MS_ABI __attribute__((ms_abi))
#else
  #define MS_ABI
#endif








#define DEF_GETTERS(Cls, GT, GRC) \
    extern "C" CRuntimeClass* MS_ABI GT() { return &class##Cls; } \
    extern "C" CRuntimeClass* MS_ABI GRC(const void*) { return &class##Cls; }
// Symbol: ?GetThisClass@CMFCHeaderCtrl@@SAPEAUCRuntimeClass@@XZ
// Symbol: ?GetRuntimeClass@CMFCHeaderCtrl@@UEBAPEAUCRuntimeClass@@XZ
DEF_GETTERS(CMFCHeaderCtrl,
            impl__GetThisClass_CMFCHeaderCtrl__SAPEAUCRuntimeClass__XZ,
            impl__GetRuntimeClass_CMFCHeaderCtrl__UEBAPEAUCRuntimeClass__XZ)
#undef DEF_GETTERS
#undef DEF_GETTERS
#define MFC_DIALOGS_CTRLS_GETTERS(Cls, GetThisSym, GetRtSym) \
    extern "C" CRuntimeClass* MS_ABI GetThisSym() { return &class##Cls; } \
    extern "C" CRuntimeClass* MS_ABI GetRtSym(const void*) { return &class##Cls; }
// Symbol: ?GetThisClass@CMFCCaptionBar@@SAPEAUCRuntimeClass@@XZ
// Symbol: ?GetRuntimeClass@CMFCCaptionBar@@UEBAPEAUCRuntimeClass@@XZ
MFC_DIALOGS_CTRLS_GETTERS(CMFCCaptionBar,
           impl__GetThisClass_CMFCCaptionBar__SAPEAUCRuntimeClass__XZ,
           impl__GetRuntimeClass_CMFCCaptionBar__UEBAPEAUCRuntimeClass__XZ)
// Symbol: ?GetThisClass@CMFCColorPropertySheet@@SAPEAUCRuntimeClass@@XZ
// Symbol: ?GetRuntimeClass@CMFCColorPropertySheet@@UEBAPEAUCRuntimeClass@@XZ
MFC_DIALOGS_CTRLS_GETTERS(CMFCColorPropertySheet,
           impl__GetThisClass_CMFCColorPropertySheet__SAPEAUCRuntimeClass__XZ,
           impl__GetRuntimeClass_CMFCColorPropertySheet__UEBAPEAUCRuntimeClass__XZ)
// Symbol: ?GetThisClass@CMFCCustomColorsPropertyPage@@SAPEAUCRuntimeClass@@XZ
// Symbol: ?GetRuntimeClass@CMFCCustomColorsPropertyPage@@UEBAPEAUCRuntimeClass@@XZ
MFC_DIALOGS_CTRLS_GETTERS(CMFCCustomColorsPropertyPage,
           impl__GetThisClass_CMFCCustomColorsPropertyPage__SAPEAUCRuntimeClass__XZ,
           impl__GetRuntimeClass_CMFCCustomColorsPropertyPage__UEBAPEAUCRuntimeClass__XZ)
// Symbol: ?GetThisClass@CMFCDesktopAlertDialog@@SAPEAUCRuntimeClass@@XZ
// Symbol: ?GetRuntimeClass@CMFCDesktopAlertDialog@@UEBAPEAUCRuntimeClass@@XZ
MFC_DIALOGS_CTRLS_GETTERS(CMFCDesktopAlertDialog,
           impl__GetThisClass_CMFCDesktopAlertDialog__SAPEAUCRuntimeClass__XZ,
           impl__GetRuntimeClass_CMFCDesktopAlertDialog__UEBAPEAUCRuntimeClass__XZ)
// Symbol: ?GetThisClass@CMFCDesktopAlertWnd@@SAPEAUCRuntimeClass@@XZ
// Symbol: ?GetRuntimeClass@CMFCDesktopAlertWnd@@UEBAPEAUCRuntimeClass@@XZ
MFC_DIALOGS_CTRLS_GETTERS(CMFCDesktopAlertWnd,
           impl__GetThisClass_CMFCDesktopAlertWnd__SAPEAUCRuntimeClass__XZ,
           impl__GetRuntimeClass_CMFCDesktopAlertWnd__UEBAPEAUCRuntimeClass__XZ)
// Symbol: ?GetThisClass@CMFCDropDownFrame@@SAPEAUCRuntimeClass@@XZ
// Symbol: ?GetRuntimeClass@CMFCDropDownFrame@@UEBAPEAUCRuntimeClass@@XZ
MFC_DIALOGS_CTRLS_GETTERS(CMFCDropDownFrame,
           impl__GetThisClass_CMFCDropDownFrame__SAPEAUCRuntimeClass__XZ,
           impl__GetRuntimeClass_CMFCDropDownFrame__UEBAPEAUCRuntimeClass__XZ)
// Symbol: ?GetThisClass@CMFCEditBrowseCtrl@@SAPEAUCRuntimeClass@@XZ
// Symbol: ?GetRuntimeClass@CMFCEditBrowseCtrl@@UEBAPEAUCRuntimeClass@@XZ
MFC_DIALOGS_CTRLS_GETTERS(CMFCEditBrowseCtrl,
           impl__GetThisClass_CMFCEditBrowseCtrl__SAPEAUCRuntimeClass__XZ,
           impl__GetRuntimeClass_CMFCEditBrowseCtrl__UEBAPEAUCRuntimeClass__XZ)
// Symbol: ?GetThisClass@CMFCMaskedEdit@@SAPEAUCRuntimeClass@@XZ
// Symbol: ?GetRuntimeClass@CMFCMaskedEdit@@UEBAPEAUCRuntimeClass@@XZ
MFC_DIALOGS_CTRLS_GETTERS(CMFCMaskedEdit,
           impl__GetThisClass_CMFCMaskedEdit__SAPEAUCRuntimeClass__XZ,
           impl__GetRuntimeClass_CMFCMaskedEdit__UEBAPEAUCRuntimeClass__XZ)
#undef MFC_DIALOGS_CTRLS_GETTERS
#undef MFC_DIALOGS_CTRLS_GETTERS
#define MFC_MISC_CTRLS_GETTERS(Cls, GetThisSym, GetRtSym) \
    extern "C" CRuntimeClass* MS_ABI GetThisSym() { return &class##Cls; } \
    extern "C" CRuntimeClass* MS_ABI GetRtSym(const void*) { return &class##Cls; }
// Symbol: ?GetThisClass@CMFCPreviewCtrlImpl@@SAPEAUCRuntimeClass@@XZ
// Symbol: ?GetRuntimeClass@CMFCPreviewCtrlImpl@@UEBAPEAUCRuntimeClass@@XZ
MFC_MISC_CTRLS_GETTERS(CMFCPreviewCtrlImpl,
           impl__GetThisClass_CMFCPreviewCtrlImpl__SAPEAUCRuntimeClass__XZ,
           impl__GetRuntimeClass_CMFCPreviewCtrlImpl__UEBAPEAUCRuntimeClass__XZ)
// Symbol: ?GetThisClass@CMFCReBar@@SAPEAUCRuntimeClass@@XZ
// Symbol: ?GetRuntimeClass@CMFCReBar@@UEBAPEAUCRuntimeClass@@XZ
MFC_MISC_CTRLS_GETTERS(CMFCReBar,
           impl__GetThisClass_CMFCReBar__SAPEAUCRuntimeClass__XZ,
           impl__GetRuntimeClass_CMFCReBar__UEBAPEAUCRuntimeClass__XZ)
// Symbol: ?GetThisClass@CMFCShellTreeCtrl@@SAPEAUCRuntimeClass@@XZ
// Symbol: ?GetRuntimeClass@CMFCShellTreeCtrl@@UEBAPEAUCRuntimeClass@@XZ
MFC_MISC_CTRLS_GETTERS(CMFCShellTreeCtrl,
           impl__GetThisClass_CMFCShellTreeCtrl__SAPEAUCRuntimeClass__XZ,
           impl__GetRuntimeClass_CMFCShellTreeCtrl__UEBAPEAUCRuntimeClass__XZ)
// Symbol: ?GetThisClass@CMFCStandardColorsPropertyPage@@SAPEAUCRuntimeClass@@XZ
// Symbol: ?GetRuntimeClass@CMFCStandardColorsPropertyPage@@UEBAPEAUCRuntimeClass@@XZ
MFC_MISC_CTRLS_GETTERS(CMFCStandardColorsPropertyPage,
           impl__GetThisClass_CMFCStandardColorsPropertyPage__SAPEAUCRuntimeClass__XZ,
           impl__GetRuntimeClass_CMFCStandardColorsPropertyPage__UEBAPEAUCRuntimeClass__XZ)
// Symbol: ?GetThisClass@CMFCStatusBar@@SAPEAUCRuntimeClass@@XZ
// Symbol: ?GetRuntimeClass@CMFCStatusBar@@UEBAPEAUCRuntimeClass@@XZ
MFC_MISC_CTRLS_GETTERS(CMFCStatusBar,
           impl__GetThisClass_CMFCStatusBar__SAPEAUCRuntimeClass__XZ,
           impl__GetRuntimeClass_CMFCStatusBar__UEBAPEAUCRuntimeClass__XZ)
#undef MFC_MISC_CTRLS_GETTERS
#define MFC_TOOLBARS_GETTERS(Cls, GetThisSym, GetRtSym) \
    extern "C" CRuntimeClass* MS_ABI GetThisSym() { return &class##Cls; } \
    extern "C" CRuntimeClass* MS_ABI GetRtSym(const void*) { return &class##Cls; }
// Symbol: ?GetThisClass@CMFCColorBar@@SAPEAUCRuntimeClass@@XZ
// Symbol: ?GetRuntimeClass@CMFCColorBar@@UEBAPEAUCRuntimeClass@@XZ
MFC_TOOLBARS_GETTERS(CMFCColorBar,
           impl__GetThisClass_CMFCColorBar__SAPEAUCRuntimeClass__XZ,
           impl__GetRuntimeClass_CMFCColorBar__UEBAPEAUCRuntimeClass__XZ)
#undef MFC_TOOLBARS_GETTERS
#define POPUPMENU_BUTTON_GETTERS(Cls, GetThisSym, GetRtSym) \
    extern "C" CRuntimeClass* MS_ABI GetThisSym() { return &class##Cls; } \
    extern "C" CRuntimeClass* MS_ABI GetRtSym(const void*) { return &class##Cls; }
// Symbol: ?GetThisClass@CMFCColorPopupMenu@@SAPEAUCRuntimeClass@@XZ
// Symbol: ?GetRuntimeClass@CMFCColorPopupMenu@@UEBAPEAUCRuntimeClass@@XZ
POPUPMENU_BUTTON_GETTERS(CMFCColorPopupMenu,
           impl__GetThisClass_CMFCColorPopupMenu__SAPEAUCRuntimeClass__XZ,
           impl__GetRuntimeClass_CMFCColorPopupMenu__UEBAPEAUCRuntimeClass__XZ)
// Symbol: ?GetThisClass@CMFCDropDownListBox@@SAPEAUCRuntimeClass@@XZ
// Symbol: ?GetRuntimeClass@CMFCDropDownListBox@@UEBAPEAUCRuntimeClass@@XZ
POPUPMENU_BUTTON_GETTERS(CMFCDropDownListBox,
           impl__GetThisClass_CMFCDropDownListBox__SAPEAUCRuntimeClass__XZ,
           impl__GetRuntimeClass_CMFCDropDownListBox__UEBAPEAUCRuntimeClass__XZ)
// Symbol: ?GetThisClass@CMFCButton@@SAPEAUCRuntimeClass@@XZ
// Symbol: ?GetRuntimeClass@CMFCButton@@UEBAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCButton__SAPEAUCRuntimeClass__XZ() {
    return CMFCButton::GetThisClass();
}
extern "C" CRuntimeClass* MS_ABI impl__GetRuntimeClass_CMFCButton__UEBAPEAUCRuntimeClass__XZ(const void*) {
    return CMFCButton::GetThisClass();
}
// Symbol: ?GetThisClass@CMFCColorButton@@SAPEAUCRuntimeClass@@XZ
// Symbol: ?GetRuntimeClass@CMFCColorButton@@UEBAPEAUCRuntimeClass@@XZ
POPUPMENU_BUTTON_GETTERS(CMFCColorButton,
           impl__GetThisClass_CMFCColorButton__SAPEAUCRuntimeClass__XZ,
           impl__GetRuntimeClass_CMFCColorButton__UEBAPEAUCRuntimeClass__XZ)
// Symbol: ?GetThisClass@CMFCLinkCtrl@@SAPEAUCRuntimeClass@@XZ
// Symbol: ?GetRuntimeClass@CMFCLinkCtrl@@UEBAPEAUCRuntimeClass@@XZ
POPUPMENU_BUTTON_GETTERS(CMFCLinkCtrl,
           impl__GetThisClass_CMFCLinkCtrl__SAPEAUCRuntimeClass__XZ,
           impl__GetRuntimeClass_CMFCLinkCtrl__UEBAPEAUCRuntimeClass__XZ)
#undef POPUPMENU_BUTTON_GETTERS
#define RIBBON_ELEMENTS_GETTERS(Cls, GetThisSym, GetRtSym) \
    extern "C" CRuntimeClass* MS_ABI GetThisSym() { return &class##Cls; } \
    extern "C" CRuntimeClass* MS_ABI GetRtSym(const void*) { return &class##Cls; }
// Symbol: ?GetThisClass@CMFCBaseAccessibleObject@@SAPEAUCRuntimeClass@@XZ
// Symbol: ?GetRuntimeClass@CMFCBaseAccessibleObject@@UEBAPEAUCRuntimeClass@@XZ
RIBBON_ELEMENTS_GETTERS(CMFCBaseAccessibleObject,
           impl__GetThisClass_CMFCBaseAccessibleObject__SAPEAUCRuntimeClass__XZ,
           impl__GetRuntimeClass_CMFCBaseAccessibleObject__UEBAPEAUCRuntimeClass__XZ)
#undef RIBBON_ELEMENTS_GETTERS
#define TABCTRL_RENDERER_LIST_GETTERS(Cls, GetThisSym, GetRtSym) \
    extern "C" CRuntimeClass* MS_ABI GetThisSym() { return &class##Cls; } \
    extern "C" CRuntimeClass* MS_ABI GetRtSym(const void*) { return &class##Cls; }
// Symbol: ?GetThisClass@CMFCListCtrl@@SAPEAUCRuntimeClass@@XZ
// Symbol: ?GetRuntimeClass@CMFCListCtrl@@UEBAPEAUCRuntimeClass@@XZ
TABCTRL_RENDERER_LIST_GETTERS(CMFCListCtrl,
           impl__GetThisClass_CMFCListCtrl__SAPEAUCRuntimeClass__XZ,
           impl__GetRuntimeClass_CMFCListCtrl__UEBAPEAUCRuntimeClass__XZ)
// Symbol: ?GetThisClass@CMFCShellListCtrl@@SAPEAUCRuntimeClass@@XZ
// Symbol: ?GetRuntimeClass@CMFCShellListCtrl@@UEBAPEAUCRuntimeClass@@XZ
TABCTRL_RENDERER_LIST_GETTERS(CMFCShellListCtrl,
           impl__GetThisClass_CMFCShellListCtrl__SAPEAUCRuntimeClass__XZ,
           impl__GetRuntimeClass_CMFCShellListCtrl__UEBAPEAUCRuntimeClass__XZ)
#undef TABCTRL_RENDERER_LIST_GETTERS
#define TOOLBAR_BUTTONS_GETTERS(Cls, GetThisSym, GetRtSym) \
    extern "C" CRuntimeClass* MS_ABI GetThisSym() { return &class##Cls; } \
    extern "C" CRuntimeClass* MS_ABI GetRtSym(const void*) { return &class##Cls; }
// Symbol: ?GetThisClass@CMFCShowAllButton@@SAPEAUCRuntimeClass@@XZ
// Symbol: ?GetRuntimeClass@CMFCShowAllButton@@UEBAPEAUCRuntimeClass@@XZ
TOOLBAR_BUTTONS_GETTERS(CMFCShowAllButton,
           impl__GetThisClass_CMFCShowAllButton__SAPEAUCRuntimeClass__XZ,
           impl__GetRuntimeClass_CMFCShowAllButton__UEBAPEAUCRuntimeClass__XZ)
#undef TOOLBAR_BUTTONS_GETTERS
// Implemented in dlgcommon.cpp; this unit had a second, unlinked copy.
// Symbol: ?GetThisClass@CVSListBox@@SAPEAUCRuntimeClass@@XZ
// Implemented in dlgcommon.cpp; this unit had a second, unlinked copy.
// Symbol: ?GetRuntimeClass@CVSListBox@@UEBAPEAUCRuntimeClass@@XZ
// Implemented in dlgcommon.cpp; this unit had a second, unlinked copy.
// Symbol: ?GetThisClass@CVSListBoxBase@@SAPEAUCRuntimeClass@@XZ
// Implemented in dlgcommon.cpp; this unit had a second, unlinked copy.
// Symbol: ?GetRuntimeClass@CVSListBoxBase@@UEBAPEAUCRuntimeClass@@XZ
// Implemented in dlgcommon.cpp; this unit had a second, unlinked copy.
// Symbol: ?GetThisClass@CVSListBoxEditCtrl@@SAPEAUCRuntimeClass@@XZ
// Implemented in dlgcommon.cpp; this unit had a second, unlinked copy.
// Symbol: ?GetRuntimeClass@CVSListBoxEditCtrl@@UEBAPEAUCRuntimeClass@@XZ
