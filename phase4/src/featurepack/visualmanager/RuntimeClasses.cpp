// RuntimeClasses — OpenMFC implementation.
// Sources: global_mfc_misc_ctrls_rtti.cpp, global_tabctrl_renderer_list_rtti.cpp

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

#define MFC_MISC_CTRLS_GETTERS(Cls, GetThisSym, GetRtSym) \
    extern "C" CRuntimeClass* MS_ABI GetThisSym() { return Cls::GetThisClass(); } \
    extern "C" CRuntimeClass* MS_ABI GetRtSym(const void*) { return Cls::GetThisClass(); }
// Symbol: ?GetThisClass@CMFCVisualManagerVS2008@@SAPEAUCRuntimeClass@@XZ
// Symbol: ?GetRuntimeClass@CMFCVisualManagerVS2008@@UEBAPEAUCRuntimeClass@@XZ
MFC_MISC_CTRLS_GETTERS(CMFCVisualManagerVS2008,
           impl__GetThisClass_CMFCVisualManagerVS2008__SAPEAUCRuntimeClass__XZ,
           impl__GetRuntimeClass_CMFCVisualManagerVS2008__UEBAPEAUCRuntimeClass__XZ)
#undef MFC_MISC_CTRLS_GETTERS
#define TABCTRL_RENDERER_LIST_GETTERS(Cls, GetThisSym, GetRtSym) \
    extern "C" CRuntimeClass* MS_ABI GetThisSym() { return Cls::GetThisClass(); } \
    extern "C" CRuntimeClass* MS_ABI GetRtSym(const void*) { return Cls::GetThisClass(); }
// Symbol: ?GetThisClass@CMFCControlRenderer@@SAPEAUCRuntimeClass@@XZ
// Symbol: ?GetRuntimeClass@CMFCControlRenderer@@UEBAPEAUCRuntimeClass@@XZ
TABCTRL_RENDERER_LIST_GETTERS(CMFCControlRenderer,
           impl__GetThisClass_CMFCControlRenderer__SAPEAUCRuntimeClass__XZ,
           impl__GetRuntimeClass_CMFCControlRenderer__UEBAPEAUCRuntimeClass__XZ)
// Symbol: ?GetThisClass@CMFCShadowRenderer@@SAPEAUCRuntimeClass@@XZ
// Symbol: ?GetRuntimeClass@CMFCShadowRenderer@@UEBAPEAUCRuntimeClass@@XZ
TABCTRL_RENDERER_LIST_GETTERS(CMFCShadowRenderer,
           impl__GetThisClass_CMFCShadowRenderer__SAPEAUCRuntimeClass__XZ,
           impl__GetRuntimeClass_CMFCShadowRenderer__UEBAPEAUCRuntimeClass__XZ)
#undef TABCTRL_RENDERER_LIST_GETTERS
