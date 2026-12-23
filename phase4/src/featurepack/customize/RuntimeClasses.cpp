// RuntimeClasses — OpenMFC implementation.
// Sources: global_mfc_misc_ctrls_rtti.cpp, global_oleresidual_rtti.cpp, global_toolbar_buttons_rtti.cpp, global_toolbar_customize_rtti.cpp

#include "detail/COleControlModuleSupport.h"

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
#define MFC_MISC_CTRLS_DESC_CREATE(Cls, Size, Schema, BaseDesc) \
extern "C" CObject* MS_ABI impl__CreateObject_##Cls##__SAPEAVCObject__XZ(); \
    static CRuntimeClass* AFXAPI _openmfc_gb_##Cls() { return (BaseDesc); } \
    CRuntimeClass class##Cls = { #Cls, (Size), (Schema), &impl__CreateObject_##Cls##__SAPEAVCObject__XZ, &_openmfc_gb_##Cls, nullptr, nullptr }
MFC_MISC_CTRLS_DESC_CREATE(CMFCMousePropertyPage, 1072, 0xFFFF, &CPropertyPage::classCPropertyPage);
#undef MFC_MISC_CTRLS_DESC

#define MFC_MISC_CTRLS_GETTERS(Cls, GetThisSym, GetRtSym) \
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
extern CRuntimeClass classCMFCCustomizeButton;

#define TOOLBAR_BUTTONS_GETTERS(Cls, GetThisSym, GetRtSym) \
    extern "C" CRuntimeClass* MS_ABI GetThisSym() { return &class##Cls; } \
    extern "C" CRuntimeClass* MS_ABI GetRtSym(const void*) { return &class##Cls; }

// OpenMFC: RTTI getters (GetThisClass / GetRuntimeClass) for 8 classes.
// File-internal CRuntimeClass descriptors; real m_nObjectSize / m_wSchema harvested
// from mfc140u.dll (tools/harvest). GetRuntimeClass returns the static descriptor
// directly (no self-dispatch). // Symbol: markers auto-exclude the weak stubs.
// Named global_*_rtti.cpp so build_phase4.sh's shard glob compiles it.

#include "openmfc/afxwin.h"
#include "openmfc/afxmfc.h"

#ifdef __GNUC__
  #define MS_ABI __attribute__((ms_abi))
#else
  #define MS_ABI
#endif

// m_lpszClassName, m_nObjectSize, m_wSchema, m_pfnCreateObject,
// m_pfnGetBaseClass, m_pNextClass, m_pClassInit.
#define TOOLBAR_CUSTOMIZE_DESC(Cls, Size, Schema, BaseDesc) \
    static CRuntimeClass* AFXAPI _openmfc_gb_##Cls() { return (BaseDesc); } \
    CRuntimeClass class##Cls = { #Cls, (Size), (Schema), nullptr, &_openmfc_gb_##Cls, nullptr, nullptr }
#define TOOLBAR_CUSTOMIZE_DESC_CREATE(Cls, Size, Schema, BaseDesc) \
extern "C" CObject* MS_ABI impl__CreateObject_##Cls##__SAPEAVCObject__XZ(); \
    static CRuntimeClass* AFXAPI _openmfc_gb_##Cls() { return (BaseDesc); } \
    CRuntimeClass class##Cls = { #Cls, (Size), (Schema), &impl__CreateObject_##Cls##__SAPEAVCObject__XZ, &_openmfc_gb_##Cls, nullptr, nullptr }
TOOLBAR_CUSTOMIZE_DESC_CREATE(CMFCToolBarsCommandsPropertyPage, 848, 0xFFFF, &CPropertyPage::classCPropertyPage);
TOOLBAR_CUSTOMIZE_DESC(CMFCToolBarsCustomizeDialog, 3512, 0xFFFF, &CPropertySheet::classCPropertySheet);
TOOLBAR_CUSTOMIZE_DESC_CREATE(CMFCToolBarsKeyboardPropertyPage, 2552, 0xFFFF, &CPropertyPage::classCPropertyPage);
extern "C" CObject* MS_ABI impl__CreateObject_CMFCToolBarsListPropertyPage__SAPEAVCObject__XZ();
static CRuntimeClass* AFXAPI ListPageBaseClass() { return &CPropertyPage::classCPropertyPage; }
CRuntimeClass classCMFCToolBarsListPropertyPage = { "CMFCToolBarsListPropertyPage", 0x718, 0xffff,
    impl__CreateObject_CMFCToolBarsListPropertyPage__SAPEAVCObject__XZ, ListPageBaseClass, nullptr, nullptr };
extern "C" CObject* MS_ABI impl__CreateObject_CMFCToolBarsMenuPropertyPage__SAPEAVCObject__XZ();
static CRuntimeClass* AFXAPI MenuPageBaseClass() { return &CPropertyPage::classCPropertyPage; }
CRuntimeClass classCMFCToolBarsMenuPropertyPage = { "CMFCToolBarsMenuPropertyPage", 0xac0, 0xffff,
    impl__CreateObject_CMFCToolBarsMenuPropertyPage__SAPEAVCObject__XZ, MenuPageBaseClass, nullptr, nullptr };
TOOLBAR_CUSTOMIZE_DESC_CREATE(CMFCToolBarsOptionsPropertyPage, 1992, 0xFFFF, &CPropertyPage::classCPropertyPage);
#undef TOOLBAR_CUSTOMIZE_DESC

#define TOOLBAR_CUSTOMIZE_GETTERS(Cls, GetThisSym, GetRtSym) \
    extern "C" CRuntimeClass* MS_ABI GetThisSym() { return &class##Cls; } \
    extern "C" CRuntimeClass* MS_ABI GetRtSym(const void*) { return &class##Cls; }

#define MFC_MISC_CTRLS_GETTERS(Cls, GetThisSym, GetRtSym) \
    extern "C" CRuntimeClass* MS_ABI GetThisSym() { return &class##Cls; } \
    extern "C" CRuntimeClass* MS_ABI GetRtSym(const void*) { return &class##Cls; }
// Symbol: ?GetThisClass@CMFCMousePropertyPage@@SAPEAUCRuntimeClass@@XZ
// Symbol: ?GetRuntimeClass@CMFCMousePropertyPage@@UEBAPEAUCRuntimeClass@@XZ
MFC_MISC_CTRLS_GETTERS(CMFCMousePropertyPage,
           impl__GetThisClass_CMFCMousePropertyPage__SAPEAUCRuntimeClass__XZ,
           impl__GetRuntimeClass_CMFCMousePropertyPage__UEBAPEAUCRuntimeClass__XZ)
#undef MFC_MISC_CTRLS_GETTERS
#define OR_GETTERS(Cls, GetThisSym, GetRtSym) \
    extern "C" CRuntimeClass* MS_ABI GetThisSym() { return &class##Cls; } \
    extern "C" CRuntimeClass* MS_ABI GetRtSym(const void*) { return &class##Cls; }
// Symbol: ?GetThisClass@CMouseManager@@SAPEAUCRuntimeClass@@XZ
// Symbol: ?GetRuntimeClass@CMouseManager@@UEBAPEAUCRuntimeClass@@XZ
OR_GETTERS(CMouseManager,
           impl__GetThisClass_CMouseManager__SAPEAUCRuntimeClass__XZ,
           impl__GetRuntimeClass_CMouseManager__UEBAPEAUCRuntimeClass__XZ)

// SDK factories and archives must both use the registered serial descriptor.
// Symbol: ?GetThisClass@CUserTool@@SAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CUserTool__SAPEAUCRuntimeClass__XZ() {
    return CUserTool::GetThisClass();
}
// Symbol: ?GetRuntimeClass@CUserTool@@UEBAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetRuntimeClass_CUserTool__UEBAPEAUCRuntimeClass__XZ(const CUserTool*) {
    return CUserTool::GetThisClass();
}

#undef OR_GETTERS

//=============================================================================
// COleControlModule lifecycle methods
// Both delegate to CWinApp (non-virtual qualified call to avoid vtable recursion).
//=============================================================================

BOOL COleControlModule::InitInstance() { return CWinApp::InitInstance(); }
#undef OR_GETTERS
#define TOOLBAR_BUTTONS_GETTERS(Cls, GetThisSym, GetRtSym) \
    extern "C" CRuntimeClass* MS_ABI GetThisSym() { return &class##Cls; } \
    extern "C" CRuntimeClass* MS_ABI GetRtSym(const void*) { return &class##Cls; }
// Symbol: ?GetThisClass@CMFCCustomizeButton@@SAPEAUCRuntimeClass@@XZ
// Symbol: ?GetRuntimeClass@CMFCCustomizeButton@@UEBAPEAUCRuntimeClass@@XZ
TOOLBAR_BUTTONS_GETTERS(CMFCCustomizeButton,
           impl__GetThisClass_CMFCCustomizeButton__SAPEAUCRuntimeClass__XZ,
           impl__GetRuntimeClass_CMFCCustomizeButton__UEBAPEAUCRuntimeClass__XZ)
#undef TOOLBAR_BUTTONS_GETTERS
#define TOOLBAR_CUSTOMIZE_GETTERS(Cls, GetThisSym, GetRtSym) \
    extern "C" CRuntimeClass* MS_ABI GetThisSym() { return &class##Cls; } \
    extern "C" CRuntimeClass* MS_ABI GetRtSym(const void*) { return &class##Cls; }
// Symbol: ?GetThisClass@CMFCToolBarsCommandsPropertyPage@@SAPEAUCRuntimeClass@@XZ
// Symbol: ?GetRuntimeClass@CMFCToolBarsCommandsPropertyPage@@UEBAPEAUCRuntimeClass@@XZ
TOOLBAR_CUSTOMIZE_GETTERS(CMFCToolBarsCommandsPropertyPage,
           impl__GetThisClass_CMFCToolBarsCommandsPropertyPage__SAPEAUCRuntimeClass__XZ,
           impl__GetRuntimeClass_CMFCToolBarsCommandsPropertyPage__UEBAPEAUCRuntimeClass__XZ)
// Symbol: ?GetThisClass@CMFCToolBarsCustomizeDialog@@SAPEAUCRuntimeClass@@XZ
// Symbol: ?GetRuntimeClass@CMFCToolBarsCustomizeDialog@@UEBAPEAUCRuntimeClass@@XZ
TOOLBAR_CUSTOMIZE_GETTERS(CMFCToolBarsCustomizeDialog,
           impl__GetThisClass_CMFCToolBarsCustomizeDialog__SAPEAUCRuntimeClass__XZ,
           impl__GetRuntimeClass_CMFCToolBarsCustomizeDialog__UEBAPEAUCRuntimeClass__XZ)
// Symbol: ?GetThisClass@CMFCToolBarsKeyboardPropertyPage@@SAPEAUCRuntimeClass@@XZ
// Symbol: ?GetRuntimeClass@CMFCToolBarsKeyboardPropertyPage@@UEBAPEAUCRuntimeClass@@XZ
TOOLBAR_CUSTOMIZE_GETTERS(CMFCToolBarsKeyboardPropertyPage,
           impl__GetThisClass_CMFCToolBarsKeyboardPropertyPage__SAPEAUCRuntimeClass__XZ,
           impl__GetRuntimeClass_CMFCToolBarsKeyboardPropertyPage__UEBAPEAUCRuntimeClass__XZ)
// Symbol: ?GetThisClass@CMFCToolBarsListPropertyPage@@SAPEAUCRuntimeClass@@XZ
// Symbol: ?GetRuntimeClass@CMFCToolBarsListPropertyPage@@UEBAPEAUCRuntimeClass@@XZ
TOOLBAR_CUSTOMIZE_GETTERS(CMFCToolBarsListPropertyPage,
           impl__GetThisClass_CMFCToolBarsListPropertyPage__SAPEAUCRuntimeClass__XZ,
           impl__GetRuntimeClass_CMFCToolBarsListPropertyPage__UEBAPEAUCRuntimeClass__XZ)
// Symbol: ?GetThisClass@CMFCToolBarsMenuPropertyPage@@SAPEAUCRuntimeClass@@XZ
// Symbol: ?GetRuntimeClass@CMFCToolBarsMenuPropertyPage@@UEBAPEAUCRuntimeClass@@XZ
TOOLBAR_CUSTOMIZE_GETTERS(CMFCToolBarsMenuPropertyPage,
           impl__GetThisClass_CMFCToolBarsMenuPropertyPage__SAPEAUCRuntimeClass__XZ,
           impl__GetRuntimeClass_CMFCToolBarsMenuPropertyPage__UEBAPEAUCRuntimeClass__XZ)
// Symbol: ?GetThisClass@CMFCToolBarsOptionsPropertyPage@@SAPEAUCRuntimeClass@@XZ
// Symbol: ?GetRuntimeClass@CMFCToolBarsOptionsPropertyPage@@UEBAPEAUCRuntimeClass@@XZ
TOOLBAR_CUSTOMIZE_GETTERS(CMFCToolBarsOptionsPropertyPage,
           impl__GetThisClass_CMFCToolBarsOptionsPropertyPage__SAPEAUCRuntimeClass__XZ,
           impl__GetRuntimeClass_CMFCToolBarsOptionsPropertyPage__UEBAPEAUCRuntimeClass__XZ)
#undef TOOLBAR_CUSTOMIZE_GETTERS
#undef TOOLBAR_CUSTOMIZE_GETTERS
